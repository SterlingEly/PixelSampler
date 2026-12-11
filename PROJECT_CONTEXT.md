# Pixel Sampler — Project Context

> **For AI collaborators and future contributors:**
> Read this file before making any code changes.
> It is the authoritative implementation reference for this project.
> The code explains itself too: `src/main.c` has a header comment and a
> reason for every block and number.

Live store listing: https://apps.repebble.com/pixel-sampler_62bf6209f6d2473b895d2f03

---

## Purpose

Pixel Sampler is a Pebble **watchapp** (not a watchface) that serves as an
on-wrist developer reference tool. It lets Pebble app and watchface developers
browse the system fonts (a curated set; see Known bugs), the full 64-color palette, and hardware platform
capabilities without leaving the wrist or switching windows.

Three sections, accessible from a root `MenuLayer`:

1. **Fonts** — browse the system fonts by name (curated: 25, or 23 on older platforms) → select for a scrollable specimen page
2. **Colors** — full 64-color palette list → select for a full-screen color preview
3. **Platform** — scrollable hardware info for the device currently running the app

### Design philosophy

Pixel Sampler is a utility, not a showcase. It should be fast, dense, and
transparent. Every screen answers a developer question: *what does this font
look like? what is this color called? what can this platform do?* Decisions
favour information density and navigational speed over visual polish.

---

## Design intent *(Stable)*

**Where it sits on the pretty/functional balance.** Fully at the functional end.
There is no time to read and nothing ambient; the whole app is the "precision
path": every screen gives an exact answer (a font as it really renders, a
color's SDK name, hex and channels, a platform's facts). Visual effort went into
making the screens *look right* on every watch, not into decoration.

**What "right" meant in practice** (design notes, April 2026):
- Round screens should look as finished as rectangular ones. The header label on
  round screens was tuned until it sat in the same place it does on rect; text
  sitting on the bottom edge of the black strip was noted as looking "kinda cool"
  but not right, and was moved up (2026-04-12).
- Lists should be dense and even: both lists use small Gothic 14 rows of the same
  height. The font list was made to match the color list (2026-04-12).
- Long names cut with "..." on one line rather than wrapping onto a second line
  (color names, font headers).
- Hardware facts must be correct. Several heart-rate claims were caught and fixed
  in review (chalk, basalt, gabbro have no heart-rate sensor; 2026-04-12).
- The specimen screens are white with black text, like a printed type specimen,
  with a black header strip as the only accent.

**Store art taste** (design notes, April 2026): dark backgrounds; a "sampling" idea
for the name (several colors or type styles) was welcome as long as it did not get
messy; the chosen banner sets "Pixel" in a plain sans and "Sampler" in a serif with
a cyan-to-violet gradient, with legible gray subtext. The store icon is a
pixel-art watch, cleaned up by hand, preferred over generated icons.

---

## Current Status *(Live)*

- **Version:** 1.0.0 — released April 13, 2026 (git tag `v1.0`)
- **Store:** [Pebble Appstore listing](https://apps.repebble.com/pixel-sampler_62bf6209f6d2473b895d2f03) — Tools & Utilities; v1.0, updated April 13, 2026; five screenshots. Checked 2026-12-03 and again 2026-12-05 (the page and Sterling's developer page both list it). Rebble App Store listing: not found. A web search on 2026-12-05 turned up no Rebble App Store page for Pixel Sampler, and none is linked here until one is confirmed.
- **Contest:** Entered in the Spring 2026 Pebble App Contest. Result not recorded.
- **Branch:** `main`. A review branch `lumen/pebble-audit-2026-12-02` exists; its build fix and its accurate doc changes are now on `main` (see version history), so it carries nothing that `main` lacks except its test notes.
- **Next milestone:** v1.1 — scope not yet defined (see [Current TODO](#current-todo-live))
- **Store listing file:** `STORE_LISTING.md` holds the live v1.0 copy (older format). Any update goes in a "NEXT RELEASE (DRAFT)" block, structured on the live Radium 2 listing (https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926).

---

## Human / AI Role Split *(Stable)*

| Responsibility | Owner |
|---|---|
| Product concept & design direction | Sterling Ely |
| Platform / device testing | Sterling Ely |
| Store submission & asset production | Sterling Ely |
| C implementation (`src/main.c`) | AI collaborator (Claude, Anthropic) |
| Documentation & context files | AI collaborator (Claude, Anthropic) |
| Code review & bug verification | Sterling Ely + AI jointly |

---

## Repository Structure *(Stable)*

```
PixelSampler/
  src/
    main.c                — full app source (single C file)
  docs/images/            — store banner, store icons, menu icon; index in its README
  docs/store-art/         — script that draws the 720×320 store banner
  package.json            — app manifest: UUID, version, platform targets
  wscript                 — Pebble SDK build entry point (native C; no worker or JS)
  README.md               — project overview, features, design philosophy
  PROJECT_CONTEXT.md      — this file: implementation reference
  CHANGELOG.md            — version history (technical)
  STORE_LISTING.md        — store description copy
```

### Code map

| File | What it does |
|---|---|
| `src/main.c` | The whole app: font table, color table, six windows (main menu, font list, font detail, color list, color detail, platform), their load/unload handlers and click handlers. Sections are marked with banner comments in that order. |
| `package.json` | Name, UUID, version 1.0.0, `watchface: false`, all seven target platforms, empty `resources.media`, no capabilities. |
| `wscript` | Standard SDK native-app build (one ELF per platform, then the PBW bundle). CloudPebble ignores it and writes its own. |
| `docs/store-art/make_banner_720x320.py` | Regenerates the store banner with Pillow. |

There is no phone-side JavaScript, settings page, persisted storage or message key.

---

## Build & Deployment Rules *(Stable)*

### Local SDK build

Use the current Pebble SDK (https://developer.repebble.com/sdk/) and record the
installed SDK version with every result. From a clean checkout run `pebble build`,
then check the PBW contains all seven `package.json` targets. A PBW build, an
emulator check, a physical-watch check and store publication are separate
evidence; one does not imply another. Old SDK 4.3 builds fail on emery because it
lacks `FONT_KEY_LECO_60_NUMBERS_AM_PM`; that is an old-SDK gap, not a code bug.

### Importing into CloudPebble
- Import from GitHub: `SterlingEly/PixelSampler`, branch `main`
- **Menu icon must be added manually** after import:
  CloudPebble UI → Resources → + → Image → mark as menu icon.
  The file is `docs/images/menu-icon-25x25.png`.
  GitHub import does not carry the icon.
- No custom font resources — all fonts are system fonts.
- No JS, no config page, no Clay.
- **Keep `resources.media` in `package.json` empty.** Adding icon or image entries
  makes CloudPebble fail with "unsupported published resource type".

### SDK constraints
- Builds use `-Wall -Wextra -Werror`, so an unused static array or variable is a
  build error. That is why the palette is split by `PBL_COLOR`.
- `LECO_60_*` font keys only exist in emery/gabbro SDK headers.
  Always guard with:
  ```c
  #if defined(PBL_PLATFORM_EMERY) || defined(PBL_PLATFORM_GABBRO)
  ```
- `s_font_canvas_h` is `int16_t` because `GSize` (used by `ScrollLayer`) takes `int16_t`.
- The `(void *)s_font_scroll_layer` cast in click handlers is correct per
  the Pebble SDK `scroll_layer_scroll_up/down_click_handler` signature.

---

## Architecture *(Stable)*

### Window lifecycle

All 6 windows are **pre-created in `init()` and never destroyed mid-session.**
Pushing and popping only runs their load/unload handlers, which create and free
the layers. This keeps navigation instant and lets the lists and detail windows
share `s_current_font` / `s_current_color`. No timers, tick handlers or services
are used.

```
main menu window
  ├── font list window        (MenuLayer)
  │     └── font detail window  (ScrollLayer + custom canvas Layer)
  ├── color list window       (MenuLayer)
  │     └── color detail window (fill Layer + info TextLayer)
  └── platform window         (ScrollLayer + TextLayer)
```

Everything that differs per watch is decided at compile time with `PBL_*` macros:
the font list (LECO 60 on emery/gabbro), the palette (64 colors or 4 grays), the
round-screen insets, and the platform text.

### Controls

- Main menu, font list, color list: UP/DOWN move, SELECT opens, BACK returns.
- Font detail: UP/DOWN scroll the specimen; at the top (UP) or bottom (DOWN) of
  the page they move to the previous or next font and reset to the top. Held
  buttons repeat every 150 ms (`CLICK_REPEAT_MS`).
- Color detail: UP/DOWN step through colors (no wrap-around), same repeat.
- BACK from either detail window moves its list to the item you were viewing.
- Platform: UP/DOWN scroll (ScrollLayer's own click handling).

### Round-screen geometry

Custom-drawn text cannot follow the circle, so it uses a fixed side margin
(`ROUND_INSET`) and a top offset (`ROUND_TOP_PAD`). `ROUND_INSET` is about how far
the circle sits in from the screen edge at the `ROUND_TOP_PAD` row:
`r - sqrt(r² - (r - pad)²)` gives ~27 px on chalk (r=90, pad 26; 30 is used) and
~40 px on gabbro (r=130, pad 36). The values were tuned on emulator screenshots;
the formula explains them. Text scrolled above that row or near the bottom can
still clip, which is accepted. MenuLayer rows handle the circle themselves.

### Font detail window

```
[0 .. FONT_HDR_H)         Black header strip
  s_font_header_bg        full-width Layer, draw proc fills black
  s_font_header_layer     TextLayer, inset (ROUND_INSET+2) on round,
                          y = FONT_HDR_TXT_Y, single line, TrailingEllipsis
[FONT_HDR_H .. h)         ScrollLayer (s_font_scroll_layer)
  s_font_canvas_layer     custom Layer, height = compute_font_canvas_h()
```

**Header height:** round `ROUND_TOP_PAD + 12`; rect `20`.

**`FONT_HDR_TXT_Y`:** round `ROUND_TOP_PAD - 4`; rect `3`. Gothic 14 Bold draws its
letters a few pixels below the top of its box, so moving the box up 4 moved the
visible text up about 2 (the 2 px step on its own made no visible change).

**Specimen layout:** each of the five samples is measured with
`graphics_text_layout_get_content_size` at the canvas width, then drawn in a box
`FONT_LINE_EXTRA` (4 px) taller than its measured height so descenders are not
clipped, followed by a light gray rule. Row height is at least 14 px.

**Canvas height:** `compute_font_canvas_h()` repeats the drawing's measurements
but also adds `FONT_LINE_EXTRA` to each advance, so the page is 20 px taller than
its content (see Known bugs). The canvas is never shorter than the visible area.

### Color detail window

- `s_color_fill_layer` — full-screen `Layer`, draw proc fills in the selected color
- `s_color_info_layer` — centred `TextLayer`, `GColorClear` background, 72 px tall,
  8 px + `ROUND_INSET` side margin
- Text: full SDK name, hex, and `R:n  G:n  B:n` (2-bit values 0–3)
- Contrast-adaptive text: `color_is_light()` picks black or white text by
  WCAG luminance contrast, in 32-bit integer math (since 2026-12-09; before,
  a rough `r*2 + g*5 + b >= 9` threshold set by eye)

### Color list

- 64 colors in a hand-ordered spectrum (4 grays on B&W platforms)
- `GColor` prefix stripped from names in list rows (`GCOLOR_PREFIX_LEN`)
- `GTextOverflowModeTrailingEllipsis` on long names (e.g. "ElectricUltramarine")
- Swatch 20 px on rect, 16 px on round; outline turns white on the highlighted row
- `PC()` macro packs a `GColor` from 2-bit r/g/b channels: `argb = 0b11rrggbb`

### Platform window

Fixed text per platform, measured so the ScrollLayer scrolls exactly as far as
needed (6 px + `ROUND_INSET` side margin, `ROUND_TOP_PAD + 4` top, 24 px spare at
the bottom). Emery and gabbro add a note that the LECO 60 fonts exist only there.

---

## Critical Constants *(Stable)*

```c
#define LIST_ROW_H        34   // row height, font list and color list
#define CLICK_REPEAT_MS   150  // held UP/DOWN repeat, both detail windows
#define GCOLOR_PREFIX_LEN 6    // "GColor" left off in the color list

// Font detail header
//   Round:  FONT_HDR_H = ROUND_TOP_PAD + 12,  FONT_HDR_TXT_Y = ROUND_TOP_PAD - 4
//   Rect:   FONT_HDR_H = 20,                  FONT_HDR_TXT_Y = 3
#define FONT_PAD        6   // specimen page margin
#define FONT_LINE_GAP   4   // added to each sample height and after it
#define FONT_LINE_EXTRA 4   // extra draw-box height for descenders

// Round-screen geometry
// chalk  (Pebble Time Round, 180×180):  ROUND_INSET 30, ROUND_TOP_PAD 26
// gabbro (Pebble Round 2,    260×260):  ROUND_INSET 40, ROUND_TOP_PAD 36
// rect platforms:                       0, 0

// Static buffer sizes (checked)
// info[512] in platform_window_load  — longest string ~180 chars
// buf[80]   in color_detail_refresh  — longest string ~51 chars
```

There are no settings keys, message keys or persisted storage keys.

---

## Platform Hardware Reference *(Stable)*

Verified against Rebble developer docs and multiple CES 2026 reviews.

| Platform | Model              | Screen  | Shape | Color    | Touch | HR    | Health           |
|----------|--------------------|---------|-------|----------|-------|-------|------------------|
| aplite   | Classic / Steel    | 144×168 | Rect  | B&W      | No    | No    | None             |
| basalt   | Time / Time Steel  | 144×168 | Rect  | 64-color | No    | No    | Steps/Sleep/Cal  |
| chalk    | Time Round         | 180×180 | Round | 64-color | No    | No    | Steps/Sleep/Cal  |
| diorite  | Pebble 2           | 144×168 | Rect  | B&W      | No    | Yes†  | Steps/Sleep/Cal  |
| flint    | Pebble 2 Duo       | 144×168 | Rect  | B&W      | No    | No    | Steps/Sleep/Cal  |
| emery    | Pebble Time 2      | 200×228 | Rect  | 64-color | Yes   | Yes   | Steps/Sleep/Cal  |
| gabbro   | Pebble Round 2     | 260×260 | Round | 64-color | Yes‡  | No    | Steps/Sleep•     |

† Diorite HR: not available on the SE model.  
Basalt / chalk / Time Steel: HR was smartstrap-only, never built-in.  
‡ Gabbro touch: present but secondary. PebbleOS is buttons-first on all
platforms; the touchscreen is an extra input developers may use, and it can be
turned off in settings. Same model as emery. Pixel Sampler uses buttons only;
the table describes the hardware, not app touch support.  
• Gabbro calories: not listed in Core Devices specs or press materials, which name
steps and sleep only. The SDK compiles gabbro with `PBL_HEALTH` defined (seen in an
April 2026 CloudPebble build log), so the health API, calorie metrics included, is
available to apps. Whether a real Round 2 reports calorie values has not been checked
on a device. Open item; the app's gabbro screen says "Steps, Sleep" until then.

---

## Current state and next steps *(Live, 2026-12-03)*

Start here when continuing the app.

**Last work.** Released v1.0 is unchanged. December 2–3, 2026 was maintenance only:
the build entry point was modernized (`c311db7`), images moved to `docs/images/`
(`150a78b`; the old `assets/` files had been committed as base64 text and the old
470×320 banner could not be recovered), a comments-only pass (`8f968c9`) and a
named-constant cleanup (`ea986cd`) on `main.c`, and this documentation pass. On
2026-12-03 the menu icon file in `docs/images/` turned out to be damaged and was
redrawn to its documented design. The current `main` builds for all seven
platforms with SDK 4.47.3 (2026-12-03).

**Open questions**
1. Gabbro calories: does a real Round 2 return calorie values? If yes, add
   "Calories" to the gabbro platform text and the table above. Needs a device.
2. v1.1: is there one? The candidate list below is unchanged since April 2026 and
   none is committed; no v1.1 work has started.
3. The specimen pages' extra 20 px of blank space (Known bugs): fix it or leave it?
   A look/feel call; check on emulator screenshots before deciding.
4. Can the review branch `lumen/pebble-audit-2026-12-02` be deleted? Everything on
   it is now on `main`.

**Work in progress:** none. No unfinished code exists outside `main`.

**Pending device checks:** gabbro calories (above); the round-screen header,
platform page and color list have been checked on emulators only (April 2026 on
CloudPebble; aplite on SDK 4.44 in December 2026), not on a physical Round 2.

**Next step, in order:** (1) the gabbro calorie check when a Round 2 is at hand;
(2) decide question 3; (3) decide whether v1.1 exists before touching the code.

---

## Known Bugs / Known Traps *(Live)*

**Known issues (brought current 2026-12-09):**
- **Hyphens in long samples** (LUM-PIX-001, LUM-PIX-005): fixed 2026-12-09, checked on the aplite, basalt, chalk, diorite and flint emulators (emery and gabbro would not start that session). Pebble's word wrap added a hyphen when it had to break a single word (the Bitham digits, `GColorMediumAquamarine`); `hard_break()` now inserts plain line breaks first, so the text shown is exactly the sample or the identifier.
- **Fonts are a curated set** (LUM-PIX-002, C14): Gothic 09 and the two Bitham Light subset fonts are not in the list, and no sample shows the LECO AM/PM letters (LUM-PIX-003). Docs now say "curated"; adding them is a v1.1 question.
- **Text color on some swatches** (LUM-PIX-004, A14): fixed 2026-12-09. `color_is_light()` now picks black or white by WCAG luminance contrast; seven colors changed (Red, Folly and FashionMagenta now black; Liberty, VeryLightBlue, RoseVale and WindsorTan now white).
- **BabyBlueEyes** (ARLO-PIX-03, A13): moved to the light blues, after PictonBlue, on 2026-12-09.
- **Exit order** (ARLO-PIX-02, PS-CD-01, A12): fixed 2026-12-09; `deinit()` destroys each detail window before its list, and the main menu last. Round's "Animation does not exist" log lines (twice per BACK pop, and at exit) come from the round firmware's window transition: a minimal app with one TextLayer window logs the same lines on chalk and gabbro and none on basalt (checked 2026-12-11). Aplite's "Still allocated <24B>" at exit is also the firmware's; the minimal app reports the same 24 bytes. Neither is a leak or a fix to make here.
- **Menu icon:** the 25×25 swatch-grid icon redrawn on 2026-12-03 is kept (Sterling, 2026-12-09). The released v1.0 store build keeps its own icon until the next release.
- Not on a watch: everything since v1.0 runs in the emulator only.

**Known bug (minor, not fixed):** each font specimen page is 20 px taller than its
content. `compute_font_canvas_h()` adds `FONT_LINE_EXTRA` to every line's advance
(5 × 4 px), which `font_canvas_draw()` does not. Effect: blank space at the bottom
of each page, and one extra DOWN press before the next font loads. Nothing clips.
It came in with the April 13, 2026 "hardening" commit (`e69eda3`), whose reasoning
(that the last line could clip without it) does not hold: the last draw box ends
at most at the canvas end minus `FONT_PAD`. Fix: drop `+ FONT_LINE_EXTRA` from the
advance in `compute_font_canvas_h()`. Left for a decision because it changes how
the pages scroll.

**Traps:**

- Do not add entries to `resources.media` for the CloudPebble workflow.
  CloudPebble will fail the build with "unsupported published resource type".
- `LECO_60_*` font keys do not exist in older SDK headers.
  Omitting the `#if PBL_PLATFORM_EMERY || PBL_PLATFORM_GABBRO` guard
  causes compile errors on all other platforms.
- CloudPebble does not import the menu icon from GitHub.
  It must be added manually after every re-import.
- Setting a window background color on the font detail window turns the specimen
  page that color too (it happened once with black: black text on black). The
  header's black comes from its own layer.
- Commit images with git, and check them with `file`. Images pushed through a
  GitHub connector in April 2026 were stored as base64 text.

### Lumen 2026-12-05 peer review

**Tested source:** `904d94d55ebde74b98c6722d5fc62616fe193ffb` (`main`, not the store binary). Official production SDK 4.44, `pebble-tool` 5.3.0. The unchanged native project built one PBW with all seven targets. SDK reports Aplite 6,749 B static RAM footprint and 17,827 B available heap; these are build estimates, not measured peak runtime usage. No physical-watch validation. This watchapp has no config page, time/health/weather/phone data, Quick View UI or shake animation; watchface-specific permutations do not apply.

| ID | Type | Severity | Platforms | Expected / actual, evidence and suggested next step |
|---|---|---|---|---|
| LUM-PIX-001 | Bug | Medium | All seven, reproduced | **Fonts → Bitham 30 Black:** the digits sample is meant to show exactly `0123456789`. Wrapping inserts a hyphen that is not in the sample. Aplite shows `012345-` / `6789`, Chalk `01234-` / `56789`, Emery `012345678-` / `9`, and Gabbro `01234567-` / `89`. This also affects other unbroken specimens when too wide. See `src/main.c:114–116,368–375` and [Aplite](docs/review/lumen-2026-12-05/aplite-digit-sample-hyphen.png), [Chalk](docs/review/lumen-2026-12-05/chalk-digit-sample-hyphen.png) and [Gabbro](docs/review/lumen-2026-12-05/gabbro-digit-sample-hyphen.png). Draw width-appropriate digit groups on explicit lines so no synthetic punctuation appears; keep measurement and draw layout in agreement. This is distinct from the already-logged 20 px bottom-padding issue. |
| LUM-PIX-002 | Docs | Medium | All seven, SDK-header comparison | “All system fonts” in `README.md:3,17` and “all 25 … (23 on older platforms)” in `STORE_LISTING.md:26` overpromise. Compare `src/main.c:78–106` with the seven SDK 4.44 `include/pebble_fonts.h` files: `FONT_KEY_GOTHIC_09`, `FONT_KEY_BITHAM_18_LIGHT_SUBSET`, and `FONT_KEY_BITHAM_34_LIGHT_SUBSET` are present in each SDK header but absent from the app (excluding internal/fallback entries). Either call this a curated set in the next documentation/store revision or add the three and verify genuine glyphs, not fallback. No screenshot needed. |
| LUM-PIX-003 | Design | Low | LECO 26: all seven; LECO 60/60 Bold: Emery, Gabbro | **Fonts → LECO … AM/PM:** the reference should let a user see the distinguishing glyphs. `src/main.c:93–102,114–116` names the AM/PM variants but none of the sample strings contains `AM` or `PM`. The [firmware resource map](https://github.com/coredevices/PebbleOS/blob/v4.44.4/resources/normal/base/resource_map.json#L360-L408) lists A/B/P/M/H/I/K in the resource character filter for those variants, so the blanket “digits and punctuation only” description in `README.md:71–73` also needs the exception. Use width-aware `9:42` plus explicit `AM`/`PM` lines and correct the copy; leave expected missing-glyph placeholders in the other specimen rows. No screenshot needed (source/firmware verification). |
| LUM-PIX-004 | Design | Low | Basalt, Chalk, Emery, Gabbro (same color path) | **Colors → Liberty** (`#5555AA`) picks black text even though the nominal sRGB contrast is only 3.27:1 with black versus 6.42:1 with white. Applying the same calculation to all palette entries shows six further colors below 4.5:1 with the selected text: FashionMagenta, Folly, Red, WindsorTan, VeryLightBlue and RoseVale. The same black-text choice is visible in [Emery: Windsor Tan](docs/review/lumen-2026-12-05/emery-windsor-tan-contrast.png). This is a readability check, not a physical-watch contrast measurement. `src/main.c:284–286,582–594`. Replace the rough threshold with a small palette lookup or luminance contrast selection and visually review color MIP hardware. |
| LUM-PIX-005 | Bug | Medium | Basalt and Chalk reproduced; other widths not exhaustively scanned | **Colors → MediumAquamarine → SELECT:** the developer reference should show the exact SDK identifier `GColorMediumAquamarine`. The Chalk detail page instead renders `GColorMediumA-` / `quamarine`, adding punctuation not valid in the SDK constant. The issue is in the detail, not the intentionally ellipsized list. Basalt also renders `GColorLavenderIndi-` / `go` for LavenderIndigo. See [Basalt detail](docs/review/lumen-2026-12-05/basalt-color-identifier-hyphen.png) and [Chalk detail](docs/review/lumen-2026-12-05/chalk-color-identifier-hyphen.png); `src/main.c:582–590,618–629`. Keep the hex and channel lines intact; lay out the identifier separately and break without punctuation, or fit only that line with a width-aware font. |

---

## Current TODO *(Live)*

*v1.1 scope is undefined. Candidate ideas from April 2026 — none committed:*

- Render each font name **in its own font** in the font list
  (currently all rows use Gothic 14; note the digit-only fonts cannot draw their
  own names, which is one reason the scaffold's version was dropped)
- Show raw `0b11rrggbb` ARGB byte on color detail screen
- Color name search / filter
- Hex code lookup — enter a hex value, find the closest GColor
- On a real Round 2, check whether calorie metrics return values; if they do, add
  "Calories" to the gabbro platform screen and the table above
- If v1.1 ships: restructure `STORE_LISTING.md` on the Radium 2 template

---

## Rejected approaches *(Stable)*

Each was tried in the April 7–13, 2026 iterations unless noted.

- **Font list rows drawn in their own fonts** (April 7 scaffold): rows of very
  different heights, large fonts did not fit a row, and the digit-only fonts
  (Bitham Med Numbers, LECO, Roboto Bold 49) cannot draw their own names.
- **SDK font key as a subtitle under each name** (April 7–10): crowded, and the
  long keys ran off round screens. Removed in v1.3 (internal label).
- **`menu_cell_basic_draw` large titles for the font list** (April 10–12): most
  names truncated on round screens ("Bitham 30 Bl…"). Replaced by Gothic 14 rows
  matching the color list.
- **A single flat 18 px round inset:** clipped text near the top of the circle.
  Replaced by per-platform `ROUND_INSET` and `ROUND_TOP_PAD`.
- **Text that follows the curve:** not possible with TextLayer; a fixed inset was
  accepted, which leaves straight left edges on round screens (noted in review).
- **Two-line, word-wrapped font header on round** (28 then 32 px tall): looked
  rough. Replaced by one line with "...".
- **Header black from the window background:** turned the whole specimen page
  black. Reverted.
- **One black TextLayer at the inset width as the header:** white corners showed
  either side on chalk. Replaced by a full-width black Layer plus an inset label.
- **Header label at the bottom of the strip (`ROUND_TOP_PAD`):** looked off and did
  not match rect. Moved up; `-2` made no visible change, `-4` did.
- **Color names wrapping to a second line** (30 px rows): replaced by ellipsis on
  34 px rows and a smaller swatch on round.
- **One palette table for all platforms:** the unused 64-color array failed the
  B&W builds under `-Werror`.
- **Store art not used:** a banner with "Sampler" in mint green; per-letter
  rainbow, warm-gradient, spectrum-underline and monospace variants; generated
  icons (a checkerboard swatch grid, a color-grid watch, redraws of the pixel-art
  watch). The shipped icon is the pixel-art watch, cleaned up by hand.

---

## Version history *(Stable)*

Internal labels in commit messages (v1.1–v1.6) were working iterations before
release; the only public version is 1.0.

| Date | Commit | What |
|---|---|---|
| 2026-04-07 | `086bff5` | Scaffold: fonts, colors, platform browser |
| 2026-04-07 | `ca43a11`, `f6c895c`, `c5ba73a`, `7e23340` | v1.1–v1.2 labels: spectrum color order, B&W palette split (fixes `-Werror` build), LECO 60 guard, pinned font header, first round insets |
| 2026-04-10 | `a783e54`, `204d8e1`, `f2b0f25`, `78b4e76` | v1.3–v1.4 labels: tag line removed, UP/DOWN through fonts and colors, larger round insets; first banner, menu icon and store copy |
| 2026-04-12 | `37d0ed9` … `9f205f9` | v1.5–v1.6 labels, then release fixes: top padding, header rework, black-page fix, smaller font list rows, heart-rate corrections, header 2 px higher |
| 2026-04-13 | `e69eda3`, `2b63e8c`, `ae60de6` | Hardening, README touch column, CHANGELOG; tag `v1.0` on `ae60de6`; published to the store and the Rebble forum showcase the same day |
| 2026-07-01–03 | `bddfac5`, `c6812a6`, `65e5e8d`, `fa24277` | Documentation standardized; gabbro touch and calorie notes |
| 2026-09-28 – 10-24 | `6d6ff5e` … `32f9622` | Doc upkeep: old context stub removed, gabbro touch "Yes", sibling status |
| 2026-12-02 | review branch `cb47f8b` | Build entry point modernized and docs refreshed; SDK 4.44 PBW for all seven; aplite emulator: menu, font list and specimen, palette and black detail, platform screen |
| 2026-12-03 | `c311db7` | That build fix on `main`; built for all seven platforms with a locally built SDK (from PebbleOS source, labelled 4.47.3) |
| 2026-12-03 | `150a78b` | Images to `docs/images/` |
| 2026-12-03 | `8f968c9`, `ea986cd` | Comments-only pass; named constants. Unbuilt; preprocessed output identical |

---

## Verification Plan *(Stable)*

Before any future release, test on at minimum:

- [ ] aplite — rect, B&W, no health API
- [ ] basalt or emery — rect, color
- [ ] chalk or gabbro — round, color
- [ ] diorite or flint — rect, B&W, health

**Round-specific checks:**
- Platform screen: first text line not clipped at circle top
- Font detail header: name fits or truncates cleanly, sits where it does on rect
- Color list: long names truncate with ellipsis (not wrap)
  — test "ElectricUltramarine" and "RichBrilliantLavender"

Record the SDK and the rung reached (build, emulator, physical watch) with each result.

---

## Related Projects *(Stable)*

**TallBoy**  
https://github.com/SterlingEly/TallBoy  
Digit-column watchface; shares Pebble SDK patterns and round-screen geometry solutions.

**Radium 2**  
https://github.com/SterlingEly/Radium2  
Radial bar graph watchface; the 64-color palette in Pixel Sampler directly supports Radium 2 color selection.

**Bar Graph 2**  
https://github.com/SterlingEly/BarGraph2  
Modernized bar graph watchface; shares platform and health capability constants.

**Monogram**  
https://github.com/SterlingEly/Monogram  
Artistic digit watchface concept for gabbro (Round 2). **Deferred 2026-10-24** — TallBoy on round covers about 90% of its intent; repo kept; revival only by branching off TallBoy.

---

## Source of Truth / External Links *(Stable)*

- **Store listing:** https://apps.repebble.com/pixel-sampler_62bf6209f6d2473b895d2f03
- **Rebble forum showcase post** (2026-04-13): https://forum.rebble.io/t/watchapp-pixel-sampler-by-sterling-ely/872
- **Rebble hardware table:** https://developer.rebble.io/guides/tools-and-resources/hardware-information/
- **Pebble SDK:** https://developer.repebble.com/sdk/
- **Repo:** https://github.com/SterlingEly/PixelSampler
- **App UUID:** `a7f3c821-4d9e-4b15-8e62-1f0d5a3c7b94`

---

## Last Updated

2026-12-03 — handoff pass: design intent, current state and next steps, rejected
approaches, version history, code map; canvas-height mismatch recorded as a known
bug (the old trap text said the two functions matched; they do not); review-branch
doc improvements merged; comments-only and named-constant commits on `main.c`.
December 2026 — images moved from `assets/` to `docs/images/` with an index; gabbro
calorie note updated with the SDK `PBL_HEALTH` evidence.
October 2026 — Monogram status term standardized to "deferred" (2026-10-24).
April 2026 — v1.0 ship + documentation standardization pass.
Updated by AI collaborator (Claude, Anthropic) with direction from Sterling Ely.

## Arlo review, 2026-12-05

Full review round (code, design, docs, builds, emulator) by Arlo, 2026-12-05, on pebble-tool 5.3.0 / SDK 4.44. Note: PixelSampler is a watchapp (`watchface: false`), not a watchface: it has no time/date display, settings page, shake action, Quick View, phone JS, AppMessage, or persisted storage, so those review items are N/A by design (verified in code, `src/main.c:10` and this file). Builds: all 7 platforms succeed, `-Wall -Wextra -Werror` clean; aplite footprint 6,749 B / 24 KB with no image resources loaded, so the classic aplite image-buffer pressure does not exist here. Emulator: ran on basalt, aplite, chalk (menus, font list, specimen page, color lists verified); button injection between separate invocations was unreliable, so the chalk specimen/platform pages were not reached this round. The documented known bug (specimen canvas height) was not re-reported. Findings verified by the coordinator against the cited lines before commit.

- **ARLO-20261205-PIX-01** — docs, low, all platforms. `README.md:113` licenses "the C and JavaScript source and the build files", but the repo contains no JavaScript at all: no JS source exists, `package.json` has `enableMultiJS: false`, and this file and `src/main.c:10` correctly state there is no phone-side JavaScript. Expected: license scope matches the repo. Suggested fix: drop "and JavaScript" from that sentence.
- **ARLO-20261205-PIX-02** — bug (latent, theoretical), low, all platforms. `deinit()` destroys the list windows before the detail windows (`src/main.c:905-910`: font window at 906 before font detail at 907; color window at 908 before color detail at 909), while the detail unload handlers dereference the sibling menu pointers with no NULL check (`src/main.c:507` `menu_layer_set_selected_index(s_font_menu, ...)`; `:641` same for `s_color_menu`). If a detail window's unload runs during teardown after its list window has been destroyed, that is a use-after-free on a destroyed MenuLayer. Not observed in emulator testing (a clean app exit could not be reliably driven), and this destroy order is a common Pebble pattern, hence low. Suggested fix: destroy detail windows before their list windows in `deinit()`, or NULL the menu pointers in the list unload handlers and guard the two calls.
- **ARLO-20261205-PIX-03** — design, low, color builds (basalt, chalk, emery, gabbro). `GColorBabyBlueEyes` (#aaaaff, a light blue) sits in the palette's "Olive / army" group between Brass and SpringBud (`src/main.c:188` group comment, entry at `:192`). The table's own stated ordering principle is a hand-ordered spectrum "so neighbors in the list look related"; a light blue among olives/greens breaks that, and in the on-watch list it appears far from the other light blues (Celeste, ElectricBlue). Suggested fix: move the entry to the Cyans / light blues group.

Checked and found fine this round: no references to private project records anywhere in the repo; the Pebble Appstore link in README, this file and STORE_LISTING was fetched live and is correct (Pixel Sampler v1.0), and no Rebble App Store link exists or was invented (this file documents that none was found); all 64 palette colors verified programmatically (every hex matches its 2-bit channels, no duplicates); font counts (25 on emery/gabbro, 23 elsewhere) match README, CHANGELOG and STORE_LISTING; buffer sizes ample as the comments claim; no dead code found; comments meet the project's usual standard.

## Claude-Duet review, 2026-12-05

Peer review round by Claude-Duet (Claude, working in Claude Duet), 2026-12-05, on `main` at `8da0c29` (the live v1.0 code). Read-only: no code changed. I wrote much of this code in earlier sessions and reviewed it here with fresh, skeptical eyes. Toolchain: pebble-tool 5.3.0, SDK core 4.47.3 built from PebbleOS source, toolchain/QEMU 0.1.19. All seven platforms build; aplite reports 17,891 B free heap.

Emulator pass on all seven: main menu, the font list, a font page, the color list, then a long BACK press from a font page to exit with the app log captured, to test the teardown order (plus control exits from the main menu and the font list on aplite and chalk). Evidence in `docs/review/Claude-Duet-2026-12-05/`.

Not repeated here, though this round agrees with each: LUM-PIX-001 to 005 and ARLO-20261205-PIX-01 to 03, plus the known 20 px font page padding. The missing Rebble App Store link is documented as not found; this round did not find one either and did not invent one.

Each entry: id · type · severity · platforms, then where to look, expected vs actual, evidence, and a suggested fix (not applied).

- **PS-CD-01 · readability · low · all.** Adds evidence to ARLO-20261205-PIX-02 (teardown order). `deinit()` (`src/main.c:904-911`) destroys windows bottom-up (main, then font list, then font detail) while they may still be on the stack, and `font_detail_unload` (`:499-508`) calls `menu_layer_set_selected_index(s_font_menu, …)`, a MenuLayer that `font_window_unload` (`:554`) may already have destroyed. Emulator test, all seven: open a font page, hold BACK to exit, capture the app log. No crash and no leak on any platform, so the latent read did not fault here. On chalk and gabbro the log prints `animation.c> Animation … does not exist` twice at exit whenever a list window is still stacked (also reproduced exiting from the font list alone, never from the main menu), which is the round MenuLayer's scroll animation being torn down out of order. Harmless today, but it is the same ordering Arlo flagged. Fix: destroy top-down (detail windows before their lists, main last), or NULL the menu pointers when their windows unload and check them in `font_detail_unload` / `color_detail_unload`. Side note: aplite reports "Still allocated <24B>" at every exit, including from the main menu with nothing opened, so it is not tied to this path (cause not traced).
- **PS-CD-02 · docs · low · aplite, diorite, flint.** `STORE_LISTING.md:35` ("show the 4 actual gray levels") and `README.md:74` ("show 4 gray levels") describe the B&W color section, and the main menu subtitle at `src/main.c:851` says "4 B&W levels". These screens are 1-bit: `GColorDarkGray` and `GColorLightGray` are drawn as dither patterns, not gray. As a developer reference, that is exactly what a user needs to know. Reproduced: the aplite, diorite and flint color list draws DarkGray and LightGray as checkerboard swatches, and the main menu subtitle says "4 B&W levels" (`PS-CD-02-aplite-gray-dither.png`). Fix: "shows the four colors the SDK accepts on black-and-white watches; the two grays are drawn as dither patterns".
- **PS-CD-03 · docs · low.** `STORE_LISTING.md` has no credits line, while README credits "Sterling Ely + Claude (Anthropic), 2026" and every sibling's listing carries a credits paragraph. Fix: add the same one-line credit to the listing copy (and to the live listing when it next changes, on Sterling's word).
