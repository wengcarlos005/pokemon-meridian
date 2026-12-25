#!/usr/bin/env python3
"""Adds the Portuguese letters that the original fonts lack (ã õ Ã Õ), out of their own ñ, Ñ, a, o, À and Ò."""
import re
import warnings
from pathlib import Path
from PIL import Image

warnings.filterwarnings("ignore")
ROOT = Path(__file__).resolve().parents[3]
NAMES = {"normal": "Normal", "small": "Small", "narrow": "Narrow", "narrower": "Narrower", "short": "Short",
         "short_narrow": "ShortNarrow", "short_narrower": "ShortNarrower", "small_narrow": "SmallNarrow", "small_narrower": "SmallNarrower"}
# code: (accented letter for the body, its accent-free size reference, letter with the tilde)
NEW = {0x69: (0x17, 0x29), 0x6A: (0x23, 0x29), 0x6B: (0x02, 0x14), 0x6C: (0x0E, 0x14)}


def cell(img, code):
    x, y = code % 16 * 16, code // 16 * 16
    return (x, y, x + 16, y + 16)


def rows(img, code, ink):
    c = img.crop(cell(img, code))
    return [[c.getpixel((x, y)) for x in range(16)] for y in range(16)]


def split(letter, ink):
    """First row under the accent: the accent and the letter are parted by the row with the least ink between them."""
    used = [sum(v == ink for v in r) for r in letter]
    top = next(i for i, n in enumerate(used) if n)
    return min(range(top + 1, top + 4), key=lambda i: (used[i], i))


src = ROOT / "src/fonts.c"
text = src.read_text()
for name, sym in NAMES.items():
    path = ROOT / f"graphics/fonts/latin_{name}.png"
    img = Image.open(path)
    ink = img.getpixel((0xD5 % 16 * 16, 0xD5 // 16 * 16))
    flat = [v for r in rows(img, 0xD5, 0) for v in r]
    pal = img.getpalette()
    ink = min(set(flat), key=lambda v: sum(pal[v * 3:v * 3 + 3]))
    m = re.search(rf"gFont{sym}LatinGlyphWidths\[\] = \{{(.*?)\}};", text, re.S)
    widths = [int(w) for w in re.findall(r"\d+", m[1])]
    for code, (body, tilde) in NEW.items():
        b, t = rows(img, body, ink), rows(img, tilde, ink)
        sb, st = split(b, ink), split(t, ink)
        out = [row[:] for row in b]
        for y in range(sb):
            out[y] = t[y - sb + st][:] if 0 <= y - sb + st < st else b[0][:]
        out[sb] = b[sb] if sum(v == ink for v in b[sb]) == 0 else b[sb]
        x0, y0 = cell(img, code)[:2]
        for y in range(16):
            for x in range(16):
                img.putpixel((x0 + x, y0 + y), out[y][x])
        widths[code] = widths[body]
    img.save(path)
    body = "".join("    " + "".join(f"{w:2}, " if i % 16 < 15 else f"{w:2},\n" for i, w in enumerate(widths[r:r + 16], r)) for r in range(0, len(widths), 16))
    text = text[:m.start(1)] + "\n" + body + text[m.end(1):]
src.write_text(text)
