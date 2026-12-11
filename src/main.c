// ============================================================
// Pixel Sampler — main.c  (app version 1.0, see package.json)
//
// What this is: a Pebble watchapp (not a watchface) that works as
// an on-wrist reference for developers. It shows every system
// font, the 64-color palette and the hardware facts of the watch
// it runs on, so you can check them without leaving the watch.
//
// How it fits together: this one file is the whole app. There is
// no phone-side JavaScript, no settings page, no persisted storage
// and no message keys. Six windows are created once at startup:
//
//   main menu ──┬── font list ──── font detail (specimen page)
//               ├── color list ─── color detail (full-screen swatch)
//               └── platform info
//
// Key ideas a reader needs:
//   * Everything that differs per watch is decided at compile time
//     with PBL_* macros. The SDK builds one binary per platform, so
//     each binary carries only its own font list, palette size,
//     round-screen insets and platform text.
//   * Round screens (chalk, gabbro) clip the corners. Custom layers
//     here do not follow the curve; they use a fixed horizontal
//     inset and top padding chosen to clear the circle near the
//     top of the screen (see ROUND_INSET). MenuLayer rows handle
//     the circle themselves.
//   * Detail windows remember which item is open
//     (s_current_font / s_current_color). UP/DOWN steps through
//     items without going back, and on BACK the list is moved to
//     the item you were viewing.
//
// Platforms: aplite, basalt, chalk, diorite, emery, flint, gabbro.
// ============================================================

#include <pebble.h>

// ------------------------------------------------------------
// Round-screen geometry (pixels)
//
// ROUND_TOP_PAD: how far below the top edge the first line of
//   text starts, so it is not cut off by the circle.
// ROUND_INSET: left and right margin for custom-drawn text. It is
//   how far the circle's edge sits in from the screen edge at the
//   ROUND_TOP_PAD row: inset = r - sqrt(r^2 - (r - pad)^2).
//     chalk  (Time Round, 180x180, r=90):  pad 26 -> ~27, used 30
//     gabbro (Round 2,    260x260, r=130): pad 36 -> ~40, used 40
//   A fixed margin was chosen over text that follows the curve,
//   which Pebble's TextLayer cannot do. Text that scrolls above
//   the top row or near the bottom edge can still clip; that is
//   accepted.
// Rectangular platforms use 0 for both.
// The values were set by eye on emulator screenshots (April 2026);
// the formula above explains them, it did not produce them.
// ------------------------------------------------------------
#if defined(PBL_PLATFORM_GABBRO)
#  define ROUND_INSET    40
#  define ROUND_TOP_PAD  36
#elif defined(PBL_ROUND)
#  define ROUND_INSET    30
#  define ROUND_TOP_PAD  26
#else
#  define ROUND_INSET     0
#  define ROUND_TOP_PAD   0
#endif

// ============================================================
// FONT TABLE
// One row per system font: the display name shown in the list and
// header, and the SDK font key used to load it.
// Order: alphabetical by family, then by size.
// The two LECO 60 fonts exist only in the emery and gabbro SDK
// headers; on other platforms the keys are undefined and the
// build fails, so they sit behind a platform guard. That is why
// those two watches list 25 fonts and the rest list 23.
// ============================================================
typedef struct { const char *name; const char *key; } SamplerFont;

static const SamplerFont s_fonts[] = {
  { "Bitham 30 Black",        FONT_KEY_BITHAM_30_BLACK            },
  { "Bitham 34 Med Numbers",  FONT_KEY_BITHAM_34_MEDIUM_NUMBERS   },
  { "Bitham 42 Bold",         FONT_KEY_BITHAM_42_BOLD             },
  { "Bitham 42 Light",        FONT_KEY_BITHAM_42_LIGHT            },
  { "Bitham 42 Med Numbers",  FONT_KEY_BITHAM_42_MEDIUM_NUMBERS   },
  { "Droid Serif 28 Bold",    FONT_KEY_DROID_SERIF_28_BOLD        },
  { "Gothic 14",              FONT_KEY_GOTHIC_14                  },
  { "Gothic 14 Bold",         FONT_KEY_GOTHIC_14_BOLD             },
  { "Gothic 18",              FONT_KEY_GOTHIC_18                  },
  { "Gothic 18 Bold",         FONT_KEY_GOTHIC_18_BOLD             },
  { "Gothic 24",              FONT_KEY_GOTHIC_24                  },
  { "Gothic 24 Bold",         FONT_KEY_GOTHIC_24_BOLD             },
  { "Gothic 28",              FONT_KEY_GOTHIC_28                  },
  { "Gothic 28 Bold",         FONT_KEY_GOTHIC_28_BOLD             },
  { "LECO 20 Bold",           FONT_KEY_LECO_20_BOLD_NUMBERS       },
  { "LECO 26 Bold AM/PM",     FONT_KEY_LECO_26_BOLD_NUMBERS_AM_PM },
  { "LECO 28 Light",          FONT_KEY_LECO_28_LIGHT_NUMBERS      },
  { "LECO 32 Bold",           FONT_KEY_LECO_32_BOLD_NUMBERS       },
  { "LECO 36 Bold",           FONT_KEY_LECO_36_BOLD_NUMBERS       },
  { "LECO 38 Bold",           FONT_KEY_LECO_38_BOLD_NUMBERS       },
  { "LECO 42",                FONT_KEY_LECO_42_NUMBERS            },
#if defined(PBL_PLATFORM_EMERY) || defined(PBL_PLATFORM_GABBRO)
  { "LECO 60 AM/PM",          FONT_KEY_LECO_60_NUMBERS_AM_PM      },
  { "LECO 60 Bold AM/PM",     FONT_KEY_LECO_60_BOLD_NUMBERS_AM_PM },
#endif
  { "Roboto Bold 49",         FONT_KEY_ROBOTO_BOLD_SUBSET_49      },
  { "Roboto Condensed 21",    FONT_KEY_ROBOTO_CONDENSED_21        },
};
#define NUM_FONTS ((int)(sizeof(s_fonts) / sizeof(s_fonts[0])))

// Five sample strings shown on each specimen page: a time, all
// digits, mixed-case letters, a short phrase and symbols.
// "Bitham ... Med Numbers", "LECO ..." and "Roboto Bold 49" are
// digit subsets: letters they lack draw as placeholder boxes.
// That is intended, because it shows which glyphs a font has.
static const char *s_samples[] = {
  "09:42", "0123456789", "AaBbCcDd", "The quick fox", "!@#$%&*()",
};
#define NUM_SAMPLES 5

// ============================================================
// COLOR TABLE
// Each entry holds the SDK constant name (shown on screen), its
// hex value, the three 2-bit channel values (0-3 each, mapping to
// 0/85/170/255) and the packed GColor used for drawing.
//
// Color builds list all 64 colors in a hand-ordered spectrum
// (grays, blues, violets, reds, oranges and yellows, greens,
// teals, cyans, blue-purples) rather than SDK or numeric order,
// so neighbors in the list look related. B&W builds (aplite,
// diorite, flint) list only the four gray levels those screens
// can show.
//
// Length of the "GColor" prefix that the color list leaves off.
#define GCOLOR_PREFIX_LEN 6

// PC() builds an entry and packs the GColor byte as 0b11rrggbb:
// the top two bits are alpha, always fully opaque.
// ============================================================
typedef struct {
  const char *name;
  const char *hex;
  uint8_t     r, g, b;
  GColor      color;
} SamplerColor;

#define PC(nm, hx, r2, g2, b2) \
  { nm, hx, r2, g2, b2, \
    { .argb = (uint8_t)(0b11000000 | ((r2) << 4) | ((g2) << 2) | (b2)) } }

#if defined(PBL_COLOR)
static const SamplerColor s_colors[] = {
  // Grays
  PC("GColorBlack",                "#000000", 0,0,0),
  PC("GColorDarkGray",             "#555555", 1,1,1),
  PC("GColorLightGray",            "#aaaaaa", 2,2,2),
  PC("GColorWhite",                "#ffffff", 3,3,3),
  // Blues
  PC("GColorOxfordBlue",           "#000055", 0,0,1),
  PC("GColorDukeBlue",             "#0000aa", 0,0,2),
  PC("GColorBlue",                 "#0000ff", 0,0,3),
  // Blue-violet
  PC("GColorElectricUltramarine",  "#5500ff", 1,0,3),
  PC("GColorIndigo",               "#5500aa", 1,0,2),
  PC("GColorImperialPurple",       "#550055", 1,0,1),
  // Violets
  PC("GColorVividViolet",          "#aa00ff", 2,0,3),
  PC("GColorPurple",               "#aa00aa", 2,0,2),
  PC("GColorJazzberryJam",         "#aa0055", 2,0,1),
  // Dark reds
  PC("GColorBulgarianRose",        "#550000", 1,0,0),
  PC("GColorDarkCandyAppleRed",    "#aa0000", 2,0,0),
  // Reds / pinks
  PC("GColorRed",                  "#ff0000", 3,0,0),
  PC("GColorFolly",                "#ff0055", 3,0,1),
  PC("GColorFashionMagenta",       "#ff00aa", 3,0,2),
  PC("GColorMagenta",              "#ff00ff", 3,0,3),
  PC("GColorShockingPink",         "#ff55ff", 3,1,3),
  PC("GColorBrilliantRose",        "#ff55aa", 3,1,2),
  PC("GColorSunsetOrange",         "#ff5555", 3,1,1),
  PC("GColorOrange",               "#ff5500", 3,1,0),
  // Yellows / warm
  PC("GColorChromeYellow",         "#ffaa00", 3,2,0),
  PC("GColorRajah",                "#ffaa55", 3,2,1),
  PC("GColorMelon",                "#ffaaaa", 3,2,2),
  PC("GColorRichBrilliantLavender","#ffaaff", 3,2,3),
  PC("GColorYellow",               "#ffff00", 3,3,0),
  PC("GColorIcterine",             "#ffff55", 3,3,1),
  PC("GColorPastelYellow",         "#ffffaa", 3,3,2),
  // Olive / army
  PC("GColorArmyGreen",            "#555500", 1,1,0),
  PC("GColorLimerick",             "#aaaa00", 2,2,0),
  PC("GColorBrass",                "#aaaa55", 2,2,1),
  // Greens
  PC("GColorSpringBud",            "#aaff00", 2,3,0),
  PC("GColorInchworm",             "#aaff55", 2,3,1),
  PC("GColorKellyGreen",           "#55aa00", 1,2,0),
  PC("GColorBrightGreen",          "#55ff00", 1,3,0),
  PC("GColorDarkGreen",            "#005500", 0,1,0),
  PC("GColorIslamicGreen",         "#00aa00", 0,2,0),
  PC("GColorGreen",                "#00ff00", 0,3,0),
  PC("GColorScreaminGreen",        "#55ff55", 1,3,1),
  PC("GColorMayGreen",             "#55aa55", 1,2,1),
  PC("GColorMalachite",            "#00ff55", 0,3,1),
  PC("GColorMediumAquamarine",     "#55ffaa", 1,3,2),
  PC("GColorMintGreen",            "#aaffaa", 2,3,2),
  // Teals
  PC("GColorJaegerGreen",          "#00aa55", 0,2,1),
  PC("GColorMidnightGreen",        "#005555", 0,1,1),
  PC("GColorMediumSpringGreen",    "#00ffaa", 0,3,2),
  // Cyans / light blues
  PC("GColorElectricBlue",         "#55ffff", 1,3,3),
  PC("GColorCeleste",              "#aaffff", 2,3,3),
  PC("GColorCyan",                 "#00ffff", 0,3,3),
  PC("GColorTiffanyBlue",          "#00aaaa", 0,2,2),
  PC("GColorCadetBlue",            "#55aaaa", 1,2,2),
  PC("GColorVividCerulean",        "#00aaff", 0,2,3),
  PC("GColorPictonBlue",           "#55aaff", 1,2,3),
  PC("GColorBabyBlueEyes",         "#aaaaff", 2,2,3),   // with the light blues since 2026-12-09 (was among the olives)
  PC("GColorBlueMoon",             "#0055ff", 0,1,3),
  PC("GColorCobaltBlue",           "#0055aa", 0,1,2),
  // Blue-purples
  PC("GColorLiberty",              "#5555aa", 1,1,2),
  PC("GColorVeryLightBlue",        "#5555ff", 1,1,3),
  PC("GColorLavenderIndigo",       "#aa55ff", 2,1,3),
  PC("GColorPurpureus",            "#aa55aa", 2,1,2),
  PC("GColorRoseVale",             "#aa5555", 2,1,1),
  PC("GColorWindsorTan",           "#aa5500", 2,1,0),
};
#define NUM_COLORS ((int)(sizeof(s_colors) / sizeof(s_colors[0])))
#else
static const SamplerColor s_colors[] = {
  PC("GColorBlack",    "#000000", 0,0,0),
  PC("GColorDarkGray", "#555555", 1,1,1),
  PC("GColorLightGray","#aaaaaa", 2,2,2),
  PC("GColorWhite",    "#ffffff", 3,3,3),
};
#define NUM_COLORS 4
#endif  // PBL_COLOR
// The palette is split by PBL_COLOR, rather than one table with an
// unused 64-color half, because the SDK builds with -Werror and an
// unused static const array is a build error on B&W platforms.

// ============================================================
// STATE
// Windows live for the whole app run. Layers inside a window are
// created in its load handler and destroyed in its unload handler.
// s_current_font / s_current_color are the item open in the detail
// window; the lists set them on SELECT, the detail windows change
// them on UP/DOWN.
// ============================================================
static Window    *s_main_window;
static MenuLayer *s_main_menu;

static Window      *s_font_window;
static MenuLayer   *s_font_menu;
static Window      *s_font_detail_window;
static Layer       *s_font_header_bg;    // full-width black fill for header
static TextLayer   *s_font_header_layer; // inset font name label
static ScrollLayer *s_font_scroll_layer;
static Layer       *s_font_canvas_layer;
static int          s_current_font = 0;
static int16_t      s_font_canvas_h = 0;   // int16_t because GSize uses it

static Window    *s_color_window;
static MenuLayer *s_color_menu;
static Window    *s_color_detail_window;
static Layer     *s_color_fill_layer;
static TextLayer *s_color_info_layer;
static int        s_current_color = 0;

static Window      *s_platform_window;
static ScrollLayer *s_platform_scroll;
static TextLayer   *s_platform_text_layer;

// ============================================================
// HELPERS
// ============================================================

// Decides whether the overlay text on a full-screen color should be
// black (light background) or white (dark background), by picking
// whichever of the two has more contrast with the color, as WCAG
// measures contrast.
//
// Relative luminance L (0 to 1) weights the linear channels
// 0.2126 R + 0.7152 G + 0.0722 B. A 2-bit channel 0..3 stands for
// 0, 85, 170 or 255, and LINEAR_10K holds those four values already
// linearised (the sRGB curve), scaled by 10000. Black text has
// contrast (L + 0.05) / 0.05 and white text 1.05 / (L + 0.05), so
// black wins when (L + 0.05)^2 > 0.05 * 1.05, about L > 0.179.
// Everything is scaled by 10000 and kept in 32-bit integers: L10k is
// at most 10000, so the largest product here is about 1.1e8.
//
// Until 2026-12-09 this was a rough weighted sum of the channels
// (r*2 + g*5 + b >= 9), which picked the weaker text on seven colors:
// black on Liberty, VeryLightBlue, RoseVale and WindsorTan, and white
// on Red, Folly and FashionMagenta.
static const int32_t LINEAR_10K[4] = { 0, 908, 4020, 10000 };
static bool color_is_light(const SamplerColor *c) {
  int32_t l10k = (2126 * LINEAR_10K[c->r] + 7152 * LINEAR_10K[c->g]
                  + 722 * LINEAR_10K[c->b]) / 10000;
  return (l10k + 500) * (l10k + 500) > 500 * 10500;
}

// ============================================================
// FONT DETAIL WINDOW
//
// Layout:
//   [0 .. FONT_HDR_H)   Black header strip (bg Layer + text TextLayer)
//   [FONT_HDR_H .. h)   ScrollLayer containing canvas Layer
//
// UP/DOWN: scroll within specimen page; at boundaries, advance
//          to the prev/next font and reset scroll to top.
//
// Header sizes (pixels):
//   Rect:  20 px tall, label at y=3.
//   Round: ROUND_TOP_PAD + 12 tall, so the label sits below the
//          circle's top edge. The label's box starts at
//          ROUND_TOP_PAD - 4: Gothic 14 Bold draws its letters a
//          few pixels below the top of its box, so moving the box
//          up 4 moved the visible text up about 2, which centered
//          it in the strip the way the rect header looks.
//
// On round screens the header is two layers: a full-width black
// Layer, then a narrower, inset TextLayer on top. One black
// TextLayer at the inset width left white corners showing on
// chalk; a full-width one ran the text into the curve.
// ============================================================
#if defined(PBL_ROUND)
#  define FONT_HDR_H     (ROUND_TOP_PAD + 12)
#  define FONT_HDR_TXT_Y (ROUND_TOP_PAD - 4)
#else
#  define FONT_HDR_H     20
#  define FONT_HDR_TXT_Y 3
#endif

// Specimen page spacing (pixels):
//   FONT_PAD        margin at the top and bottom of the page and
//                   (plus ROUND_INSET) at the sides.
//   FONT_LINE_GAP   added twice per sample: once to the measured
//                   text height and once after it.
//   FONT_LINE_EXTRA added to each sample's draw box so descenders
//                   are not clipped.
//
// Known mismatch: compute_font_canvas_h() also adds FONT_LINE_EXTRA
// to each line's advance, which font_canvas_draw() does not. The
// page is therefore 20 px (5 x 4) taller than its content: blank
// space at the bottom, and one more DOWN press before the next
// font loads. Nothing is clipped. Left as it is for now; see
// PROJECT_CONTEXT.md, current state and next steps.
#define FONT_PAD      6
#define FONT_LINE_GAP 4
#define FONT_LINE_EXTRA 4

// Row height shared by both font list and color list.
#define LIST_ROW_H 34

// ============================================================
// LINE BREAKS WITHOUT ADDED HYPHENS
// When one word is wider than its box, Pebble's word wrap breaks
// it with a hyphen of its own: "0123456789" in Bitham 30 Black
// came out as "012345-" / "6789", and the color name
// "GColorMediumAquamarine" as "GColorMediumA-" / "quamarine". A
// reference app has to show text exactly as it is, so the samples
// and the color names go through hard_break() first. It copies the
// text and puts a newline before the first character of a word
// that would no longer fit on the line. Spaces are left to the
// normal word wrap, which breaks there without adding anything.
// Every piece then fits its line, so the wrapper never needs a
// hyphen. (The texts here are plain ASCII: one byte, one glyph.)
// ============================================================

// Width of `text` drawn on one line in `font`, in pixels.
static int text_width(const char *text, GFont font) {
  return graphics_text_layout_get_content_size(text, font,
    GRect(0, 0, 2000, 400), GTextOverflowModeWordWrap,
    GTextAlignmentLeft).w;
}

// Copies `text` into `out` (`out_len` bytes, always terminated),
// adding a newline wherever a word must break to fit `width`.
static void hard_break(const char *text, GFont font, int width,
                       char *out, size_t out_len) {
  size_t n     = 0;  // bytes written to out
  size_t piece = 0;  // where the current piece of a word starts in out
  for (const char *p = text; *p && n + 2 < out_len; p++) {
    out[n++] = *p;
    out[n]   = '\0';
    if (*p == ' ' || *p == '\n') { piece = n; continue; }
    // Too wide with this character, and it isn't the piece's only
    // one: put a newline in its place and start a new piece with it.
    if (n - piece > 1 && text_width(out + piece, font) > width) {
      out[n - 1] = '\n';
      out[n++]   = *p;
      out[n]     = '\0';
      piece      = n - 1;
    }
  }
  out[n] = '\0';
}

// Held-button repeat interval for UP/DOWN in both detail windows (ms).
#define CLICK_REPEAT_MS 150

// Fills the header strip black, edge to edge.
static void font_header_bg_draw(Layer *layer, GContext *ctx) {
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, layer_get_bounds(layer), 0, GCornerNone);
}

// Declared here because the click handlers below call it before
// its definition.
static void font_detail_reload(void);

// Draws the five sample strings for s_current_font into the
// scrolling canvas, with a light gray rule between them. Each
// sample is measured first so long strings wrap and the next one
// starts below the actual text height.
static void font_canvas_draw(Layer *layer, GContext *ctx) {
  const SamplerFont *f       = &s_fonts[s_current_font];
  GFont              specimen = fonts_get_system_font(f->key);
  GRect              bounds   = layer_get_bounds(layer);
  int                w        = bounds.size.w;
  int                pad      = FONT_PAD + ROUND_INSET;
  int                y        = FONT_PAD;

  char               text[40];  // a sample with its line breaks (samples are under 16 chars)

  graphics_context_set_text_color(ctx, GColorBlack);
  for (int i = 0; i < NUM_SAMPLES; i++) {
    hard_break(s_samples[i], specimen, w - 2*pad, text, sizeof(text));
    GSize sz = graphics_text_layout_get_content_size(
      text, specimen, GRect(0, 0, w - 2*pad, 1000),
      GTextOverflowModeWordWrap, GTextAlignmentLeft);
    int lh = sz.h + FONT_LINE_GAP;
    if (lh < 14) lh = 14;  // floor so a tiny or empty measure still gets a row
    graphics_draw_text(ctx, text, specimen,
      GRect(pad, y, w - 2*pad, lh + FONT_LINE_EXTRA),
      GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
    y += lh + FONT_LINE_GAP;
    if (i < NUM_SAMPLES - 1) {
      graphics_context_set_stroke_color(ctx, GColorLightGray);
      graphics_draw_line(ctx, GPoint(pad, y), GPoint(w - pad, y));
      y += 3;  // space below the rule
    }
  }
}

// Returns the canvas height for s_current_font, so the ScrollLayer
// knows how far it can scroll. It repeats font_canvas_draw()'s
// measurements, except that it also adds FONT_LINE_EXTRA to each
// advance (see the note at FONT_LINE_EXTRA).
static int16_t compute_font_canvas_h(int w) {
  const SamplerFont *f       = &s_fonts[s_current_font];
  GFont              specimen = fonts_get_system_font(f->key);
  int                pad      = FONT_PAD + ROUND_INSET;
  int                y        = FONT_PAD;
  char               text[40];  // as in font_canvas_draw()
  for (int i = 0; i < NUM_SAMPLES; i++) {
    hard_break(s_samples[i], specimen, w - 2*pad, text, sizeof(text));
    GSize sz = graphics_text_layout_get_content_size(
      text, specimen, GRect(0, 0, w - 2*pad, 1000),
      GTextOverflowModeWordWrap, GTextAlignmentLeft);
    int lh = sz.h + FONT_LINE_GAP;
    if (lh < 14) lh = 14;
    y += lh + FONT_LINE_GAP + FONT_LINE_EXTRA;  // see FONT_LINE_EXTRA note
    if (i < NUM_SAMPLES - 1) y += 3;
  }
  return (int16_t)(y + FONT_PAD);
}

// Shows s_current_font after UP/DOWN changed it: new header text,
// new canvas height, scrolled back to the top. The canvas is at
// least as tall as the visible area so short pages still fill it.
static void font_detail_reload(void) {
  text_layer_set_text(s_font_header_layer, s_fonts[s_current_font].name);
  Layer *root  = window_get_root_layer(s_font_detail_window);
  GRect  b     = layer_get_bounds(root);
  int    w     = b.size.w;
  int    vis_h = b.size.h - FONT_HDR_H;
  s_font_canvas_h = compute_font_canvas_h(w);
  if (s_font_canvas_h < vis_h) s_font_canvas_h = (int16_t)vis_h;
  layer_set_frame(s_font_canvas_layer, GRect(0, 0, w, s_font_canvas_h));
  scroll_layer_set_content_size(s_font_scroll_layer, GSize(w, s_font_canvas_h));
  scroll_layer_set_content_offset(s_font_scroll_layer, GPointZero, false);
  layer_mark_dirty(s_font_canvas_layer);
}

// UP and DOWN first scroll the page. Only when the page is already
// at its top (UP) or bottom (DOWN) do they move to the previous or
// next font, so a long specimen is never skipped. The ScrollLayer's
// own scroll handlers do the normal scrolling. The repeat interval
// (CLICK_REPEAT_MS) lets a held button run through the list quickly.
static void font_detail_up(ClickRecognizerRef r, void *ctx) {
  GPoint off = scroll_layer_get_content_offset(s_font_scroll_layer);
  if (off.y >= 0) {
    // Already at top of page: go to previous font
    if (s_current_font > 0) { s_current_font--; font_detail_reload(); }
  } else {
    scroll_layer_scroll_up_click_handler(r, (void *)s_font_scroll_layer);
  }
}

static void font_detail_down(ClickRecognizerRef r, void *ctx) {
  GPoint off   = scroll_layer_get_content_offset(s_font_scroll_layer);
  Layer *root  = window_get_root_layer(s_font_detail_window);
  int    vis_h = layer_get_bounds(root).size.h - FONT_HDR_H;
  if (-off.y + vis_h >= s_font_canvas_h) {
    // Already at bottom of page: go to next font
    if (s_current_font < NUM_FONTS - 1) { s_current_font++; font_detail_reload(); }
  } else {
    scroll_layer_scroll_down_click_handler(r, (void *)s_font_scroll_layer);
  }
}

static void font_detail_click_config(void *ctx) {
  window_single_repeating_click_subscribe(BUTTON_ID_UP,   CLICK_REPEAT_MS, font_detail_up);
  window_single_repeating_click_subscribe(BUTTON_ID_DOWN, CLICK_REPEAT_MS, font_detail_down);
}

static void font_detail_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  GRect  b    = layer_get_bounds(root);
  int    w    = b.size.w;
  int    h    = b.size.h;

  // Full-width black strip; on round screens it fills the corners
  // either side of the narrower label.
  s_font_header_bg = layer_create(GRect(0, 0, w, FONT_HDR_H));
  layer_set_update_proc(s_font_header_bg, font_header_bg_draw);
  layer_add_child(root, s_font_header_bg);

  // One-line font name, centered, with "..." if it does not fit.
  // Inset 2 px more than ROUND_INSET so it clears the curve.
  int txt_x = ROUND_INSET + 2;
  int txt_w = w - 2 * (ROUND_INSET + 2);
  s_font_header_layer = text_layer_create(
    GRect(txt_x, FONT_HDR_TXT_Y, txt_w, FONT_HDR_H - FONT_HDR_TXT_Y));
  text_layer_set_background_color(s_font_header_layer, GColorClear);
  text_layer_set_text_color(s_font_header_layer, GColorWhite);
  text_layer_set_font(s_font_header_layer,
    fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD));
  text_layer_set_text_alignment(s_font_header_layer, GTextAlignmentCenter);
  text_layer_set_overflow_mode(s_font_header_layer,
    GTextOverflowModeTrailingEllipsis);
  text_layer_set_text(s_font_header_layer, s_fonts[s_current_font].name);
  layer_add_child(root, text_layer_get_layer(s_font_header_layer));

  // ScrollLayer below the header, holding the specimen canvas.
  int vis_h = h - FONT_HDR_H;
  s_font_canvas_h = compute_font_canvas_h(w);
  if (s_font_canvas_h < vis_h) s_font_canvas_h = (int16_t)vis_h;

  s_font_scroll_layer = scroll_layer_create(GRect(0, FONT_HDR_H, w, vis_h));
  scroll_layer_set_content_size(s_font_scroll_layer, GSize(w, s_font_canvas_h));
  layer_add_child(root, scroll_layer_get_layer(s_font_scroll_layer));

  s_font_canvas_layer = layer_create(GRect(0, 0, w, s_font_canvas_h));
  layer_set_update_proc(s_font_canvas_layer, font_canvas_draw);
  scroll_layer_add_child(s_font_scroll_layer, s_font_canvas_layer);

  window_set_click_config_provider(window, font_detail_click_config);
}

static void font_detail_unload(Window *window) {
  layer_destroy(s_font_header_bg);
  text_layer_destroy(s_font_header_layer);
  layer_destroy(s_font_canvas_layer);
  scroll_layer_destroy(s_font_scroll_layer);
  // Move the font list to the font that was open, so BACK lands
  // where you were rather than where you started.
  MenuIndex idx = { 0, (uint16_t)s_current_font };
  menu_layer_set_selected_index(s_font_menu, idx, MenuRowAlignCenter, false);
}

// ============================================================
// FONT LIST WINDOW
// Every font name in Gothic 14, one per LIST_ROW_H row, cut with
// "..." if too long. The names are drawn in one small font rather
// than in their own fonts or with menu_cell_basic_draw's large
// title, which were both tried (April 2026): own-font rows were
// uneven and many did not fit; the large title truncated most
// names on round screens. Gothic 14 matches the color list.
// ============================================================
static uint16_t font_menu_num_rows(MenuLayer *ml, uint16_t s, void *c) {
  return (uint16_t)NUM_FONTS;
}
static int16_t font_menu_cell_h(MenuLayer *ml, MenuIndex *i, void *c) {
  return LIST_ROW_H;
}
static void font_menu_draw_row(GContext *ctx, const Layer *cell,
                               MenuIndex *idx, void *c) {
  GRect b     = layer_get_bounds(cell);
  bool  hi    = menu_cell_layer_is_highlighted(cell);
  int   inset = ROUND_INSET + 4;
  graphics_context_set_text_color(ctx, hi ? GColorWhite : GColorBlack);
  // 18 px box, vertically centered: Gothic 14's glyphs plus its
  // line spacing. Inset 4 px more than ROUND_INSET from each side.
  graphics_draw_text(ctx, s_fonts[idx->row].name,
    fonts_get_system_font(FONT_KEY_GOTHIC_14),
    GRect(inset, (b.size.h - 18) / 2, b.size.w - 2 * inset, 18),
    GTextOverflowModeTrailingEllipsis, GTextAlignmentLeft, NULL);
}
static void font_menu_select(MenuLayer *ml, MenuIndex *idx, void *c) {
  s_current_font = idx->row;
  window_stack_push(s_font_detail_window, true);
}
static void font_window_load(Window *w) {
  Layer *root = window_get_root_layer(w);
  s_font_menu = menu_layer_create(layer_get_bounds(root));
  menu_layer_set_callbacks(s_font_menu, NULL, (MenuLayerCallbacks){
    .get_num_rows   = font_menu_num_rows,
    .get_cell_height = font_menu_cell_h,
    .draw_row       = font_menu_draw_row,
    .select_click   = font_menu_select,
  });
  menu_layer_set_click_config_onto_window(s_font_menu, w);
  layer_add_child(root, menu_layer_get_layer(s_font_menu));
}
static void font_window_unload(Window *w) { menu_layer_destroy(s_font_menu); }

// ============================================================
// COLOR DETAIL WINDOW
// The whole screen filled with the selected color, with its SDK
// name, hex value and 2-bit channels centered on top in black or
// white (whichever reads better, see color_is_light()).
// UP/DOWN steps through colors without going back to the list;
// BACK returns to the list at the color you were viewing.
// ============================================================
static void color_detail_refresh(void);

// Fills the window with the current color.
static void color_fill_draw(Layer *layer, GContext *ctx) {
  const SamplerColor *c = &s_colors[s_current_color];
#if defined(PBL_COLOR)
  graphics_context_set_fill_color(ctx, c->color);
#else
  // B&W builds: the table holds only grays, so the red channel
  // alone gives the gray level.
  GColor f = (c->r == 0) ? GColorBlack :
             (c->r == 1) ? GColorDarkGray :
             (c->r == 2) ? GColorLightGray : GColorWhite;
  graphics_context_set_fill_color(ctx, f);
#endif
  graphics_fill_rect(ctx, layer_get_bounds(layer), 0, GCornerNone);
}

static void color_detail_refresh(void) {
  const SamplerColor *c = &s_colors[s_current_color];
  // The name goes through hard_break() so a long one, like
  // GColorMediumAquamarine, splits over two lines with no hyphen
  // added (see LINE BREAKS WITHOUT ADDED HYPHENS).
  GRect box  = layer_get_bounds(text_layer_get_layer(s_color_info_layer));
  char  name[40];
  hard_break(c->name, fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD),
             box.size.w, name, sizeof(name));
  // The longest text is "GColorRichBrilliantLavender\n#ffaaff\nR:3  G:2  B:3",
  // about 51 characters plus a line break or two, so 80 bytes cannot
  // overflow. static so the TextLayer can keep pointing at it after
  // this function returns.
  static char buf[80];
  snprintf(buf, sizeof(buf), "%s\n%s\nR:%d  G:%d  B:%d",
           name, c->hex, (int)c->r, (int)c->g, (int)c->b);
  text_layer_set_text(s_color_info_layer, buf);
  text_layer_set_background_color(s_color_info_layer, GColorClear);
  text_layer_set_text_color(s_color_info_layer,
    color_is_light(c) ? GColorBlack : GColorWhite);
  layer_mark_dirty(s_color_fill_layer);
}

// UP/DOWN move to the previous or next color and stop at the ends
// (no wrap-around). Held buttons repeat every CLICK_REPEAT_MS.
static void color_detail_up(ClickRecognizerRef r, void *c) {
  if (s_current_color > 0) { s_current_color--; color_detail_refresh(); }
}
static void color_detail_down(ClickRecognizerRef r, void *c) {
  if (s_current_color < NUM_COLORS - 1) { s_current_color++; color_detail_refresh(); }
}
static void color_detail_click_config(void *c) {
  window_single_repeating_click_subscribe(BUTTON_ID_UP,   CLICK_REPEAT_MS, color_detail_up);
  window_single_repeating_click_subscribe(BUTTON_ID_DOWN, CLICK_REPEAT_MS, color_detail_down);
}

static void color_detail_load(Window *window) {
  Layer *root   = window_get_root_layer(window);
  GRect  bounds = layer_get_bounds(root);

  s_color_fill_layer = layer_create(bounds);
  layer_set_update_proc(s_color_fill_layer, color_fill_draw);
  layer_add_child(root, s_color_fill_layer);

  // Info text box: 72 px tall (three lines of Gothic 14 Bold, with
  // room for the long names to wrap), vertically centered, with an
  // 8 px margin plus ROUND_INSET on each side.
  int   inset   = ROUND_INSET + 8;
  int   info_h  = 72;
  GRect info_rect = GRect(inset, (bounds.size.h - info_h) / 2,
                          bounds.size.w - 2 * inset, info_h);
  s_color_info_layer = text_layer_create(info_rect);
  text_layer_set_font(s_color_info_layer,
    fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD));
  text_layer_set_text_alignment(s_color_info_layer, GTextAlignmentCenter);
  text_layer_set_overflow_mode(s_color_info_layer, GTextOverflowModeWordWrap);
  layer_add_child(root, text_layer_get_layer(s_color_info_layer));

  window_set_click_config_provider(window, color_detail_click_config);
  color_detail_refresh();
}

static void color_detail_unload(Window *window) {
  layer_destroy(s_color_fill_layer);
  text_layer_destroy(s_color_info_layer);
  // Move the color list to the color that was open.
  MenuIndex idx = { 0, (uint16_t)s_current_color };
  menu_layer_set_selected_index(s_color_menu, idx, MenuRowAlignCenter, false);
}

// ============================================================
// COLOR LIST WINDOW
// One color per LIST_ROW_H row: a swatch on the left, the name on
// the right in Gothic 14, cut with "..." if too long (for example
// "ElectricUltramarine" on round screens, which wrapped onto a
// second line before ellipsis was used).
// The swatch is 16 px on round screens to leave the name more
// room, 20 px on rect. The outline turns white on the highlighted
// row so a black swatch stays visible.
// ============================================================
static uint16_t color_menu_num_rows(MenuLayer *ml, uint16_t s, void *c) {
  return (uint16_t)NUM_COLORS;
}
static int16_t color_menu_cell_h(MenuLayer *ml, MenuIndex *i, void *c) {
  return LIST_ROW_H;
}
static void color_menu_draw_row(GContext *ctx, const Layer *cell,
                                MenuIndex *idx, void *c) {
  const SamplerColor *sc     = &s_colors[idx->row];
  GRect               bounds = layer_get_bounds(cell);
  bool                hi     = menu_cell_layer_is_highlighted(cell);
  int                 inset  = ROUND_INSET;
  int                 sw     = (inset > 0) ? 16 : 20;  // swatch size
  int                 sy     = (bounds.size.h - sw) / 2;
  int                 sx     = inset + 4;
  GRect               swatch = GRect(sx, sy, sw, sw);

#if defined(PBL_COLOR)
  graphics_context_set_fill_color(ctx, sc->color);
  graphics_fill_rect(ctx, swatch, 2, GCornersAll);
  graphics_context_set_stroke_color(ctx, hi ? GColorWhite : GColorDarkGray);
  graphics_context_set_stroke_width(ctx, 1);
  graphics_draw_round_rect(ctx, swatch, 2);
#else
  GColor f = (sc->r == 0) ? GColorBlack :
             (sc->r == 1) ? GColorDarkGray :
             (sc->r == 2) ? GColorLightGray : GColorWhite;
  graphics_context_set_fill_color(ctx, f);
  graphics_fill_rect(ctx, swatch, 0, GCornerNone);
  graphics_context_set_stroke_color(ctx, hi ? GColorWhite : GColorBlack);
  graphics_draw_rect(ctx, swatch);
#endif

  int tx = sx + sw + 5;
  int tw = bounds.size.w - tx - inset - 2;
  graphics_context_set_text_color(ctx, hi ? GColorWhite : GColorBlack);
  // Skip the "GColor" prefix: every name has it, and the detail
  // screen still shows the full constant name.
  graphics_draw_text(ctx, sc->name + GCOLOR_PREFIX_LEN,
    fonts_get_system_font(FONT_KEY_GOTHIC_14),
    GRect(tx, sy - 1, tw, bounds.size.h),
    GTextOverflowModeTrailingEllipsis, GTextAlignmentLeft, NULL);
}
static void color_menu_select(MenuLayer *ml, MenuIndex *idx, void *c) {
  s_current_color = idx->row;
  window_stack_push(s_color_detail_window, true);
}
static void color_window_load(Window *w) {
  Layer *root  = window_get_root_layer(w);
  s_color_menu = menu_layer_create(layer_get_bounds(root));
  menu_layer_set_callbacks(s_color_menu, NULL, (MenuLayerCallbacks){
    .get_num_rows    = color_menu_num_rows,
    .get_cell_height = color_menu_cell_h,
    .draw_row        = color_menu_draw_row,
    .select_click    = color_menu_select,
  });
  menu_layer_set_click_config_onto_window(s_color_menu, w);
  layer_add_child(root, menu_layer_get_layer(s_color_menu));
}
static void color_window_unload(Window *w) { menu_layer_destroy(s_color_menu); }

// ============================================================
// PLATFORM WINDOW
// A scrolling page of facts about the watch the app is running on.
// The text is fixed per platform at compile time; nothing is read
// from the watch at run time.
//
// Health and heart-rate facts, checked April 2026 against the
// Rebble hardware table, old Pebble support articles and the Core
// Devices announcements for the 2026 watches:
//   Aplite  (Classic / Steel)  — no health API
//   Basalt  (Time / Steel)     — steps, sleep, calories; no HR
//                                (HR only ever via a smartstrap)
//   Chalk   (Time Round)       — steps, sleep, calories; no HR
//   Diorite (Pebble 2)         — steps, sleep, calories; HR on the
//                                Pebble 2 HR, not the SE
//   Flint   (Pebble 2 Duo)     — steps, sleep, calories; no HR
//   Emery   (Time 2)           — steps, sleep, calories, HR
//   Gabbro  (Round 2)          — steps and sleep; no HR. Calories
//                                are not in Core Devices' specs.
//                                The SDK does build gabbro with
//                                PBL_HEALTH, so whether a real
//                                Round 2 reports calories is still
//                                to be checked on a device.
// ============================================================
static void platform_window_load(Window *window) {
  Layer *root   = window_get_root_layer(window);
  GRect  bounds = layer_get_bounds(root);
  // Longest platform text is about 180 characters; 512 is ample.
  // static so the TextLayer can keep pointing at it.
  static char info[512];

#if defined(PBL_PLATFORM_APLITE)
  snprintf(info, sizeof(info),
    "Aplite\nPebble Classic / Steel\n"
    "\nScreen\n144 x 168 px\n"
    "\nShape\nRectangle\n"
    "\nColor\nBlack & White\n"
    "\nHealth\nNone");
#elif defined(PBL_PLATFORM_BASALT)
  snprintf(info, sizeof(info),
    "Basalt\nPebble Time / Steel\n"
    "\nScreen\n144 x 168 px\n"
    "\nShape\nRectangle\n"
    "\nColor\n64-color\n"
    "\nHealth\nSteps, Sleep,\nCalories (no HR)");
#elif defined(PBL_PLATFORM_CHALK)
  snprintf(info, sizeof(info),
    "Chalk\nPebble Time Round\n"
    "\nScreen\n180 x 180 px\n"
    "\nShape\nRound\n"
    "\nColor\n64-color\n"
    "\nHealth\nSteps, Sleep,\nCalories (no HR)");
#elif defined(PBL_PLATFORM_DIORITE)
  snprintf(info, sizeof(info),
    "Diorite\nPebble 2\n"
    "\nScreen\n144 x 168 px\n"
    "\nShape\nRectangle\n"
    "\nColor\nBlack & White\n"
    "\nHealth\nSteps, Sleep,\nCalories, HR\n(not SE model)");
#elif defined(PBL_PLATFORM_FLINT)
  snprintf(info, sizeof(info),
    "Flint\nPebble 2 Duo\n"
    "\nScreen\n144 x 168 px\n"
    "\nShape\nRectangle\n"
    "\nColor\nBlack & White\n"
    "\nHealth\nSteps, Sleep,\nCalories (no HR)");
#elif defined(PBL_PLATFORM_EMERY)
  snprintf(info, sizeof(info),
    "Emery\nPebble Time 2\n"
    "\nScreen\n200 x 228 px\n"
    "\nShape\nRectangle\n"
    "\nColor\n64-color\n"
    "\nHealth\nSteps, Sleep,\nCalories, HR\n"
    "\n* LECO 60 only on\n  Emery / Gabbro");
#elif defined(PBL_PLATFORM_GABBRO)
  snprintf(info, sizeof(info),
    "Gabbro\nPebble Round 2\n"
    "\nScreen\n260 x 260 px\n"
    "\nShape\nRound\n"
    "\nColor\n64-color\n"
    "\nHealth\nSteps, Sleep\n(no HR)\n"
    "\n* LECO 60 only on\n  Emery / Gabbro");
#else
  snprintf(info, sizeof(info), "Unknown platform");
#endif

  // Size the text box to the measured text so the ScrollLayer scrolls
  // exactly as far as needed: 6 px side margin (plus ROUND_INSET),
  // 4 px below ROUND_TOP_PAD at the top, 24 px spare at the bottom.
  // The page is never shorter than the screen.
  int   hpad      = ROUND_INSET + 6;
  int   top_pad   = ROUND_TOP_PAD + 4;
  int   text_w    = bounds.size.w - 2 * hpad;
  GFont font      = fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
  GSize sz        = graphics_text_layout_get_content_size(
    info, font, GRect(0, 0, text_w, 2000),
    GTextOverflowModeWordWrap, GTextAlignmentLeft);
  int   content_h = top_pad + sz.h + 24;
  if (content_h < bounds.size.h) content_h = bounds.size.h;

  s_platform_scroll = scroll_layer_create(bounds);
  scroll_layer_set_content_size(s_platform_scroll,
    GSize(bounds.size.w, content_h));
  scroll_layer_set_click_config_onto_window(s_platform_scroll, window);
  layer_add_child(root, scroll_layer_get_layer(s_platform_scroll));

  s_platform_text_layer = text_layer_create(
    GRect(hpad, top_pad, text_w, content_h - top_pad));
  text_layer_set_font(s_platform_text_layer, font);
  text_layer_set_overflow_mode(s_platform_text_layer, GTextOverflowModeWordWrap);
  text_layer_set_text(s_platform_text_layer, info);
  scroll_layer_add_child(s_platform_scroll,
    text_layer_get_layer(s_platform_text_layer));
}
static void platform_window_unload(Window *w) {
  text_layer_destroy(s_platform_text_layer);
  scroll_layer_destroy(s_platform_scroll);
}

// ============================================================
// MAIN MENU WINDOW
// Three entries: Fonts, Colors, Platform. MenuLayer's built-in row
// drawing is used here because it already handles round screens.
// The Colors subtitle says "B&W + 2 dithers" on B&W watches: those
// screens are 1-bit, so the SDK's two grays are drawn as dither
// patterns, not real gray (the color list shows them as checkerboards).
// ============================================================
static uint16_t main_menu_num_rows(MenuLayer *ml, uint16_t s, void *c) {
  return 3;
}
static void main_menu_draw_row(GContext *ctx, const Layer *cell,
                               MenuIndex *idx, void *c) {
  static const char *titles[]   = { "Fonts", "Colors", "Platform" };
  static const char *subtitles[] = {
    "System font specimen",
#if defined(PBL_COLOR)
    "64-color palette",
#else
    "B&W + 2 dithers",
#endif
    "Device info",
  };
  menu_cell_basic_draw(ctx, cell, titles[idx->row], subtitles[idx->row], NULL);
}
static void main_menu_select(MenuLayer *ml, MenuIndex *idx, void *c) {
  switch (idx->row) {
    case 0: window_stack_push(s_font_window,     true); break;
    case 1: window_stack_push(s_color_window,    true); break;
    case 2: window_stack_push(s_platform_window, true); break;
  }
}
static void main_window_load(Window *w) {
  Layer *root = window_get_root_layer(w);
  s_main_menu = menu_layer_create(layer_get_bounds(root));
  menu_layer_set_callbacks(s_main_menu, NULL, (MenuLayerCallbacks){
    .get_num_rows = main_menu_num_rows,
    .draw_row     = main_menu_draw_row,
    .select_click = main_menu_select,
  });
  menu_layer_set_click_config_onto_window(s_main_menu, w);
  layer_add_child(root, menu_layer_get_layer(s_main_menu));
}
static void main_window_unload(Window *w) { menu_layer_destroy(s_main_menu); }

// ============================================================
// APP LIFECYCLE
// All six windows are created once in init() and destroyed in
// deinit(). Pushing and popping them only runs their load and
// unload handlers, which build and free the layers. Keeping the
// windows (rather than creating one per push) is what lets the
// lists and detail windows share s_current_font / s_current_color.
// There are no timers, tick or service subscriptions to cancel.
// ============================================================

// Creates a window with its load/unload handlers.
static Window *make_window(WindowHandler load, WindowHandler unload) {
  Window *w = window_create();
  window_set_window_handlers(w, (WindowHandlers){ .load = load, .unload = unload });
  return w;
}

static void init(void) {
  s_main_window         = make_window(main_window_load,     main_window_unload);
  s_font_window         = make_window(font_window_load,     font_window_unload);
  s_font_detail_window  = make_window(font_detail_load,     font_detail_unload);
  s_color_window        = make_window(color_window_load,    color_window_unload);
  s_color_detail_window = make_window(color_detail_load,    color_detail_unload);
  s_platform_window     = make_window(platform_window_load, platform_window_unload);
  window_stack_push(s_main_window, true);
}

// Windows are destroyed in the reverse of the order they stack in: each
// detail window before the list it opens from, and the main menu last.
// Destroying a loaded window runs its unload handler, so a list's menu
// is never torn down while a window above it may still be on screen.
// (Before 2026-12-09 the lists went first, so font_detail_unload could
// read a font menu that was already destroyed.)
//
// Two log lines are not this app's and need no fix here:
//  - Round (chalk, gabbro) logs "animation.c> Animation ... does not
//    exist" twice whenever any window is popped with BACK, and so at
//    exit. The firmware's round window transition does this: a minimal
//    app whose second window holds only a TextLayer logs the same two
//    lines, and rectangular watches log none. Only popping without the
//    slide animation would avoid it.
//  - Aplite reports "Still allocated <24B>" at exit. The same minimal
//    app reports the same 24 bytes, so it belongs to the firmware too.)
static void deinit(void) {
  window_destroy(s_color_detail_window);
  window_destroy(s_font_detail_window);
  window_destroy(s_platform_window);
  window_destroy(s_color_window);
  window_destroy(s_font_window);
  window_destroy(s_main_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
