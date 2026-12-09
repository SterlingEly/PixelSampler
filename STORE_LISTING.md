# Pixel Sampler — Store Listing

**Live listing:** https://apps.repebble.com/pixel-sampler_62bf6209f6d2473b895d2f03
(v1.0, published April 13, 2026)

The text below is the live v1.0 copy. Keep it as is. Changes for a future release
go in a "NEXT RELEASE (DRAFT)" block at the end, structured on the live Radium 2
listing (https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926).

Store art: banner and icons in `docs/images/`.

## Title
Pixel Sampler

## Tagline
Fonts · Colors · Platform — all on your wrist.

## Description

The Pebble developer's on-wrist reference.

Building a Pebble app and need to check what LECO 38 Bold looks like, or grab
the hex code for GColorVividCerulean? Stop switching windows. Pixel Sampler
puts everything you need right on your watch.

**Fonts** — Browse all 25 Pebble system fonts (23 on older platforms). Select
any font for a scrollable specimen page with sample strings: time, digits,
letters, text, symbols. UP/DOWN navigates between fonts — when you hit the
bottom of one specimen, the next font loads automatically.

**Colors** — The full 64-color Pebble palette in spectrum order. Each row shows
a color swatch and name. Select any color to see the full screen filled with it,
along with the GColor constant name, hex code, and 2-bit RGB channel values.
UP/DOWN scrolls through all colors without going back to the list. B&W platforms
show the 4 actual gray levels.

**Platform** — Your current device at a glance: platform codename, watch model,
screen dimensions, shape, color depth, and health capabilities.

All 7 Pebble platforms supported: Aplite, Basalt, Chalk, Diorite, Emery,
Flint, Gabbro.

## Category
Tools & Utilities

## Keywords
pebble developer, font reference, color palette, design tool, utility

## Changelog

### v1.0
- Initial release
- 25 system fonts (23 on older platforms), scrollable specimen view
- 64-color palette with spectrum ordering, full-screen color detail
- Platform info screen
- All 7 Pebble platforms

---

## NEXT RELEASE (DRAFT) — not live

Changes to the live copy for the next release (2026-12-09; not published):
- **Fonts:** "Browse all 25 Pebble system fonts (23 on older platforms)" becomes "Browse 25 Pebble system fonts (23 on older platforms)", unless the three missing ones (Gothic 09, the two Bitham Light subset fonts) are added first.
- **Colors:** "B&W platforms show the 4 actual gray levels" becomes "Black & white platforms show the four colors the SDK accepts there; the two grays are dither patterns on those screens."
- **Credits:** add the line the sibling listings carry: "Implementation: Sterling Ely + Claude (Anthropic), 2026", as in the README.
- **Release notes:** long samples and color names no longer get an added hyphen when they wrap.

