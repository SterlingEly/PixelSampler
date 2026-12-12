# Changelog — Pixel Sampler

## Unreleased

### AGENTS.md for coding agents (2026-12-12; docs only)
- New `AGENTS.md`: a short entry point for AI coding agents, following the open AGENTS.md convention. It points to `PROJECT_CONTEXT.md`, the build and test commands and the store listings, and states the working rules. No code change.

### Log lines traced (2026-12-11; emulator only)
- **Round "Animation does not exist" lines are the watch's, not the app's.** Chalk and gabbro log `animation.c> Animation ... does not exist` twice each time a window is popped with BACK, and so at exit. A minimal test app with one extra window holding only a TextLayer logs the same two lines on chalk and gabbro, and none on basalt, so the round firmware's window slide causes them. The only way around them is popping without the slide, which is worse than two harmless log lines, so the app is unchanged.
- **Aplite "Still allocated <24B>" at exit is the firmware's too:** the same minimal app reports the same 24 bytes. No leak in Pixel Sampler.
- The `deinit()` comment and PROJECT_CONTEXT now say this.

### Cleanups (2026-12-09; built 7/7, emulator only)
- **Overlay text by contrast:** the color detail picks black or white text by WCAG luminance contrast instead of a rough brightness threshold. Seven colors now get the stronger of the two: black on Red, Folly and FashionMagenta; white on Liberty, VeryLightBlue, RoseVale and WindsorTan.
- **BabyBlueEyes** moved from the olives to the light blues, after PictonBlue.
- **Exit order:** each detail window is destroyed before the list it opens from, and the main menu last. A detail page no longer reads its list's menu after that menu is gone. Round's "Animation does not exist" log lines are unchanged: they come from the firmware's round window transition, not this app (see below).

### No added hyphens, docs pass (2026-12-09; built 7/7, emulator only)
- **Long samples and color names break cleanly:** Pebble's word wrap added a hyphen when it had to break one long word, so the Bitham 30 Black digits read `012345-` / `6789` and the color detail read `GColorMediumA-` / `quamarine`, which isn't a real identifier. A new `hard_break()` puts a plain line break before the character that would overflow, and the specimen pages measure the same broken text they draw. Checked on the aplite, basalt, chalk, diorite and flint emulators (the digits page, and three long color names on the color watches). The emery and gabbro emulators would not start in this session, so those two are built but not yet looked at; the fix is the same code on every platform.
- **B&W menu subtitle:** "B&W + 2 dithers" instead of "4 B&W levels"; the two grays are dither patterns on those 1-bit screens.
- **Docs:** the font list is called a curated set (three SDK fonts aren't in it); the LECO AM/PM exception; the B&W grays are dithers; the license line no longer names JavaScript (there is none); a credits line in the store draft; the redrawn menu icon is kept (Sterling, 2026-12-09).

### License (2026-12-03)
- Added `LICENSE`: the code is GPL-3.0-or-later. Images and written material are CC BY-SA 4.0. Details in the README's "License" section.

No change to what the app does or shows.

- Build: `wscript` replaced with the current SDK native-app template so local
  builds work again (2026-12-03). CloudPebble builds were not affected.
- Repo: images moved from `assets/` to `docs/images/` with an index. The old
  files had been committed as base64 text; the old 470×320 banner could not be
  recovered (2026-12-03).
- Repo: the menu icon in `docs/images/` was itself damaged (the PNG data did not
  decode), so it was redrawn to its documented design: a 25×25 black-and-white
  3×3 swatch grid (2026-12-03). The icon in the released v1.0 store build is
  unaffected.
- Code: comments throughout `main.c` explaining what each part does and why;
  a stale comment claiming the specimen height calculation matched the drawing
  was corrected (2026-12-03).
- Code: named constants `CLICK_REPEAT_MS` and `GCOLOR_PREFIX_LEN` replace repeated
  numbers (2026-12-03).
- Docs: design intent, rejected approaches, version history, code map and
  current state added to `PROJECT_CONTEXT.md`; store link added to README and
  `STORE_LISTING.md` (2026-12-03).


## v1.0 — April 2026

Initial release. The Pebble developer's on-wrist reference — browse all system
fonts, the full 64-color palette, and hardware platform info across all 7 platforms.

**Fonts**
- 25 system fonts (23 on aplite/basalt/chalk/diorite/flint; LECO 60 pair
  exclusive to emery/gabbro)
- Scrollable specimen view per font with 5 sample strings: time, digits,
  alpha, prose, symbols
- UP/DOWN scrolls within specimen; at boundary advances to next/previous font
- Font list uses Gothic 14 at 34px rows, matching color list density

**Colors**
- Full 64-color Pebble palette in spectrum order (4 grays on B&W platforms)
- Full-screen color detail: GColor name, hex code, 2-bit RGB channel values
- Contrast-adaptive overlay text (black or white based on luminance heuristic)
- UP/DOWN navigates colors without returning to list; back restores list position

**Platform**
- Scrollable hardware info: codename, model, screen size, shape, color depth,
  health and HR capabilities
- Health data verified against Rebble developer docs and legacy Pebble support
  articles: chalk/basalt/flint have no HR; diorite and emery have HR;
  gabbro has steps/sleep only

**Round-screen support (chalk/gabbro)**
- Platform-specific ROUND_INSET (30px chalk, 40px gabbro) narrows the text
  column on round screens; text right at the top and bottom of the circle can
  still clip, which is accepted
- ROUND_TOP_PAD offsets first text row below the circular boundary
- Font detail header: full-width black bg layer + inset single-line label
  with trailing ellipsis truncation

**Platforms:** aplite · basalt · chalk · diorite · emery · flint · gabbro
