# Pixel Sampler — images

Images that belong to the app: store artwork and the menu icon. Moved here from `assets/` on 2026-12-03.

| File | Made | What it shows | Provenance |
|---|---|---|---|
| `store-banner-720x320.png` | 2026-04 | Store banner, 720×320. "Pixel" in white sans, "Sampler" in a cyan-to-violet serif gradient, the tagline "Fonts · Colors · Platform" and two mock watch screens (font list, color list). | Generated in Python/Pillow; this variant was chosen for the v1.0 listing. Rebuild with `docs/store-art/make_banner_720x320.py`. |
| `store-icon-144x144.jpg` | 2026-04 | Store icon: pixel-art watch on a wrist, rainbow screen reading "LECO 38 Bold" with a "pebble" wordmark. | Hand cleanup (Photoshop) of a pixel-art icon from the Pebble side; its original source is not recorded. These copies are JPEG data; replace them with the original PNG exports if they turn up. |
| `store-icon-80x80.jpg` | 2026-04 | Same icon at 80×80. | As above. |
| `store-icon-48x48.jpg` | 2026-04 | Same icon at 48×48. | As above. |
| `menu-icon-25x25.png` | 2026-12 | 25×25 black-and-white swatch grid (3×3 squares: solid, 50% checker, empty), for the watch's app menu. | Redrawn 2026-12-03 in Python/Pillow to the April 2026 design; the April file was damaged. The released v1.0 store build carries the original. CloudPebble does not import it from GitHub; add it by hand under Resources → Image → menu icon. |

## Notes

- The old `assets/banner.png` (470×320) and `assets/icon_25x25.png` were committed as base64 text, not image data, by an April 2026 push through a GitHub connector. The menu icon opened as a PNG but its pixel data was damaged (it drew as noise); it was redrawn on 2026-12-03 (above). The banner did not decode and was dropped; the 720×320 banner replaced it for the store anyway.
- Store screenshots are on the [Repebble listing](https://apps.repebble.com/pixel-sampler_62bf6209f6d2473b895d2f03) and are not copied here.
