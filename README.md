# Pixel Sampler

A developer reference app for Pebble. Browse the system fonts (a curated set of
25, or 23 on older platforms), the full 64-color palette, and hardware platform details — all on your wrist.

**Released:** [Pixel Sampler on the Pebble Appstore](https://apps.repebble.com/pixel-sampler_62bf6209f6d2473b895d2f03) · v1.0 (April 13, 2026) · Tools & Utilities

> **Contributors and AI collaborators:**
> Read [`PROJECT_CONTEXT.md`](PROJECT_CONTEXT.md) before making any code changes.
> It contains the full implementation reference, architecture, build rules,
> known traps, and where work left off.

---

## What it does

**Fonts** — Scrollable list of the system fonts by name (a curated set: Gothic 09
and the two Bitham Light subset fonts aren't in it yet). Select any font
for a full-screen specimen page with five sample strings covering time, digits,
alpha, prose, and symbols. UP/DOWN scrolls the specimen; at the boundary it
advances to the next or previous font automatically.

**Colors** — The full 64-color Pebble palette in spectrum order. Each row
shows a color swatch and name. Select any color for a full-screen preview
filled with that color, overlaid with the GColor constant name, hex code, and
2-bit RGB channel values. Text color adapts automatically for contrast.
UP/DOWN navigates colors without returning to the list.

**Platform** — Scrollable info screen showing the current device's platform
codename, watch model, screen dimensions, shape, color depth, and health
sensor capabilities.

Use SELECT to open a section or item, UP/DOWN to browse or scroll, and BACK to
return; the list returns to the item you were viewing. Pixel Sampler is a
watchapp, not a watchface. It needs no phone settings, data or web connection.

---

## Design philosophy

Pixel Sampler is a utility, not a showcase. Every screen answers a developer
question: *what does this font look like? what is this color called? what can
this platform do?* Decisions favour information density and navigational speed,
and every screen should look as finished on round watches as on rectangular ones.
The watch is the reference; the phone stays in your pocket.

---

## Platform support

All 7 Pebble platforms supported:

| Platform | Model              | Screen  | Shape | Color    | Touch | Health / HR          |
|----------|--------------------|---------|-------|----------|-------|----------------------|
| aplite   | Classic / Steel    | 144×168 | Rect  | B&W      | No    | None                 |
| basalt   | Time / Time Steel  | 144×168 | Rect  | 64-color | No    | Steps/Sleep/Cal      |
| chalk    | Time Round         | 180×180 | Round | 64-color | No    | Steps/Sleep/Cal      |
| diorite  | Pebble 2           | 144×168 | Rect  | B&W      | No    | Steps/Sleep/Cal + HR |
| flint    | Pebble 2 Duo       | 144×168 | Rect  | B&W      | No    | Steps/Sleep/Cal      |
| emery    | Pebble Time 2      | 200×228 | Rect  | 64-color | Yes   | Steps/Sleep/Cal + HR |
| gabbro   | Pebble Round 2     | 260×260 | Round | 64-color | Yes   | Steps/Sleep*         |

LECO 60 fonts are only available on emery and gabbro.  
Diorite heart rate: Pebble 2 HR only, not the SE.  
\* Gabbro calories are not in the manufacturer's specs and have not been checked
on a device yet. The touch screens are secondary input; Pixel Sampler uses buttons.

---

## Notes

- "Bitham Med Numbers", "LECO" and "Roboto Bold 49" fonts only contain digits
  and punctuation. Alphabetic sample strings show placeholder glyphs — this is
  correct behavior and is intentionally informative. One exception: the LECO
  "AM/PM" variants also carry the few letters needed for AM and PM, which the
  samples don't show yet.
- B&W platforms (aplite, diorite, flint) show the four colors the SDK accepts
  there. The screens are 1-bit, so the two grays are drawn as dither patterns,
  not real gray.
- Long samples and color names break onto a new line without an added hyphen,
  so what you see is exactly the sample or the SDK identifier (2026-12-09).
- Store screenshots are on the [store listing](https://apps.repebble.com/pixel-sampler_62bf6209f6d2473b895d2f03);
  the banner and icons are in [`docs/images/`](docs/images/).

---

## Building

Install the current Pebble SDK and run `pebble build` from a clean checkout; the
app builds for all seven platforms. Build rules and known traps (including the
CloudPebble menu-icon step) are in `PROJECT_CONTEXT.md`.

---

## Status

v1.0 is the released version. No v1.1 is in progress; candidate ideas and open
questions are in `PROJECT_CONTEXT.md`.

---

## Related projects

[TallBoy](https://github.com/SterlingEly/TallBoy) ·
[Radium 2](https://github.com/SterlingEly/Radium2) ·
[Bar Graph 2](https://github.com/SterlingEly/BarGraph2) ·
[Monogram](https://github.com/SterlingEly/Monogram) (deferred)

---

## Attribution

Design & concept: Sterling Ely  
Implementation: Sterling Ely + Claude (Anthropic), 2026

## License

Copyright © 2026 Sterling Ely.

- **Code** (the C source and the build files) is licensed under the GNU General Public License, version 3 or (at your option) any later version. The full text is in [`LICENSE`](LICENSE).
- **Images and written material** (icons, screenshots and the Markdown documents) are licensed under [Creative Commons Attribution-ShareAlike 4.0 International](https://creativecommons.org/licenses/by-sa/4.0/) (CC BY-SA 4.0).

Both licenses let anyone share and adapt the work, as long as they credit the author and release their version under the same terms.
