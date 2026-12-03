#!/usr/bin/env python3
"""Draws the Pixel Sampler store banner (720x320 PNG).

This is the variant chosen for the v1.0 store listing (April 2026):
"Pixel" in a plain bold sans, "Sampler" in a bold serif whose letters step
through a cyan-to-violet gradient (a nod to "sampling"), gray subtext, three
badges, two mock watch screens (font list and color list) and a strip of
Pebble palette colors along the bottom edge.

Requires Pillow and the Liberation fonts (fonts-liberation on Debian/Ubuntu).
Other fonts work but will change the spacing.

Usage: python3 make_banner_720x320.py [output.png]
"""
import sys
from PIL import Image, ImageDraw, ImageFont

SANS_BOLD = "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"
SANS_REG = "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"
SERIF_BOLD = "/usr/share/fonts/truetype/liberation/LiberationSerif-Bold.ttf"

W, H = 720, 320
BG = (10, 11, 14)            # near-black background
SURFACE = (20, 22, 28)       # mock watch screen background
BORDER = (40, 45, 56)        # rule and badge outlines
WHITE = (225, 230, 240)      # "Pixel" and highlighted rows
GRAY = (100, 110, 126)       # tagline
SUBTEXT = (130, 140, 158)    # descriptor line, kept light enough to read
GRID = (16, 18, 23)          # faint 48 px background grid

# Bottom strip: a run through the Pebble palette.
SPECTRUM = [
    (0, 0, 0), (0, 0, 170), (0, 0, 255), (85, 0, 255), (170, 0, 255), (255, 0, 170),
    (255, 0, 0), (255, 85, 0), (255, 170, 0), (255, 255, 0), (170, 255, 0), (0, 255, 0),
    (0, 255, 170), (0, 255, 255), (0, 170, 255), (85, 170, 255), (170, 85, 255), (255, 85, 255),
]

# One color per letter of "Sampler": cyan through blue to magenta-violet.
SAMPLER_COLORS = [
    (0, 240, 255), (0, 200, 255), (40, 160, 255), (100, 120, 255),
    (150, 80, 255), (190, 50, 255), (220, 0, 200),
]


def font(path, size):
    return ImageFont.truetype(path, size)


def font_list_screen(w, h):
    """Mock of the app's font list with one row highlighted."""
    img = Image.new("RGB", (w, h), SURFACE)
    d = ImageDraw.Draw(img)
    f = font(SANS_REG, 11)
    rows = ["Bitham 42 Bold", "Bitham 42 Light", "Gothic 14", "Gothic 14 Bold",
            "Gothic 18", "Gothic 18 Bold", "Gothic 24", "LECO 32 Bold", "LECO 38 Bold"]
    rh = h // len(rows)
    for i, name in enumerate(rows):
        y = i * rh
        if i == 3:
            d.rectangle([0, y, w, y + rh], fill=(35, 65, 95))
        d.text((6, y + 3), name, font=f, fill=WHITE if i == 3 else (165, 170, 182))
    return img


def color_list_screen(w, h):
    """Mock of the app's color list: swatch plus name, one row highlighted."""
    img = Image.new("RGB", (w, h), SURFACE)
    d = ImageDraw.Draw(img)
    f = font(SANS_REG, 10)
    rows = [((0, 0, 255), "Blue"), ((85, 0, 255), "ElecUltramar..."),
            ((0, 255, 255), "Cyan"), ((0, 255, 0), "Green"),
            ((160, 255, 160), "MintGreen"), ((255, 170, 0), "ChromeYellow"),
            ((255, 0, 0), "Red"), ((255, 0, 170), "FashionMagen..."),
            ((170, 0, 255), "VividViolet")]
    rh = h // len(rows)
    for i, (col, name) in enumerate(rows):
        y = i * rh
        if i == 2:
            d.rectangle([0, y, w, y + rh], fill=(35, 65, 95))
        d.rounded_rectangle([4, y + 3, 17, y + 16], radius=2, fill=col)
        d.rounded_rectangle([4, y + 3, 17, y + 16], radius=2, outline=(55, 60, 70), width=1)
        d.text((20, y + 4), name, font=f, fill=WHITE if i == 2 else (165, 170, 182))
    return img


def paste_screen(canvas, x, y, content):
    """Draws a simple watch bezel and pastes a mock screen inside it."""
    d = ImageDraw.Draw(canvas)
    w, h = content.size
    d.rounded_rectangle([x - 5, y - 5, x + w + 5, y + h + 5], radius=8, fill=(28, 31, 38))
    d.rounded_rectangle([x - 1, y - 1, x + w + 1, y + h + 1], radius=3, fill=(18, 21, 27))
    canvas.paste(content, (x, y))


def main(out):
    b = Image.new("RGB", (W, H), BG)
    d = ImageDraw.Draw(b)
    for x in range(0, W, 48):
        d.line([(x, 0), (x, H)], fill=GRID, width=1)
    for y in range(0, H, 48):
        d.line([(0, y), (W, y)], fill=GRID, width=1)
    seg = W // len(SPECTRUM)
    for i, col in enumerate(SPECTRUM):
        d.rectangle([i * seg, H - 7, (i + 1) * seg, H], fill=col)

    tx, ty = 40, 22
    f_pixel, f_sampler = font(SANS_BOLD, 68), font(SERIF_BOLD, 68)
    d.text((tx, ty), "Pixel", font=f_pixel, fill=WHITE)
    pb = d.textbbox((tx, ty), "Pixel", font=f_pixel)
    sy = ty + (pb[3] - pb[1]) + 2
    lx = tx
    for ch, col in zip("Sampler", SAMPLER_COLORS):
        d.text((lx, sy), ch, font=f_sampler, fill=col)
        cb = d.textbbox((lx, sy), ch, font=f_sampler)
        lx += (cb[2] - cb[0]) - 1  # tighten letter spacing by 1 px
    sb = d.textbbox((tx, sy), "Sampler", font=f_sampler)

    # Subtext sits well below the title so the two never overlap.
    rule_y = sb[3] + 14
    d.line([(tx, rule_y), (360, rule_y)], fill=BORDER, width=1)
    d.text((tx, rule_y + 10), "Fonts · Colors · Platform", font=font(SANS_REG, 17), fill=GRAY)
    d.text((tx, rule_y + 34), "The Pebble developer's reference.", font=font(SANS_REG, 13), fill=SUBTEXT)
    f_badge, bx, by = font(SANS_REG, 12), tx, rule_y + 60
    for badge in ["7 platforms", "25 fonts", "64 colors"]:
        bw = d.textbbox((0, 0), badge, font=f_badge)[2] + 18
        d.rounded_rectangle([bx, by, bx + bw, by + 20], radius=6, fill=(22, 26, 32), outline=BORDER, width=1)
        d.text((bx + 9, by + 3), badge, font=f_badge, fill=(120, 130, 148))
        bx += bw + 8

    paste_screen(b, 406, 28, font_list_screen(136, 162))
    paste_screen(b, 558, 44, color_list_screen(136, 162))
    b.save(out)


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "store-banner-720x320.png")
