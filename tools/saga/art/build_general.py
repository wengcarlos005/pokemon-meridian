#!/usr/bin/env python3
"""Redraws the outdoor tiles every Kanto map shares, and moves the outdoor palettes to the new colours.
Always starts from the base project's art (git tag/branch BASE), so it can be run again after a change."""
import colorsys, io, os, subprocess, sys
import numpy as np
from PIL import Image
from models import *

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../..'))
BASE = 'expansion-1.18.0'
G = 'data/tilesets/primary/general_frlg/'
OUTDOOR = '''berry_forest celadon_city cerulean_city cinnabar_island fuchsia_city indigo_plateau island_harbor lavender_town
 mt_ember navel_rock pallet_town pewter_city saffron_city sevii_islands_123 sevii_islands_45 sevii_islands_67 vermilion_city
 viridian_city viridian_forest ss_anne'''.split()

def base(path): return subprocess.check_output(['git', '-C', ROOT, 'show', f'{BASE}:{path}'])
def read_pal(path):
    v = base(path).split()[3:]; return [tuple(map(int, v[i:i+3])) for i in range(0, 48, 3)]
def write_pal(path, pal):
    with open(os.path.join(ROOT, path), 'w', newline='') as f:
        f.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c) for c in pal))

def recolour(c):
    """Mint greens become meadow greens, ink blues become sea blues, purple browns become sandstone."""
    if c == (255, 0, 255): return c
    h, l, s = colorsys.rgb_to_hls(*[v/255 for v in c]); d = h*360
    if s < .08: return c
    if 128 <= d <= 172:   h, s, l = (104+(d-128)*.35)/360, min(1, s*.92+.06), l*.93
    elif 80 <= d < 128:   h, s = (d*.55+52)/360, s*.85
    elif 200 <= d <= 232 and s > .4: h, s, l = (d-14)/360, min(1, s*1.02), min(1, l*1.05)
    elif (d <= 24 or d >= 340) and s < .32: h, s, l = 26/360, s*.95+.04, l*1.04
    return tuple(int(round(v*255)) for v in colorsys.hls_to_rgb(h, min(l, 1), min(s, 1)))

# palette 0: foliage 6 (outline) 4 3 7 2 1 (light), ground 15 14 13 8 12 (light)
FOLIAGE = {6: (26, 58, 58), 4: (32, 88, 66), 3: (48, 122, 70), 7: (82, 156, 74), 2: (128, 192, 82), 1: (188, 228, 112)}
GROUND = {15: (66, 142, 84), 14: (94, 170, 88), 13: (124, 196, 104), 8: (150, 212, 122), 12: (182, 228, 146)}
LEAF = [4, 3, 7, 7, 2, 2, 1]
SYM = np.array([0, 1., .75]); SYM /= np.linalg.norm(SYM)
N = 0  # transparent

def symmetric_tree(p):
    x = np.abs(p[0]-16); q = (x, p[1], p[2]); cz = 25.
    d = sphere(q, (0, 18, cz), 9.8)
    for a, y, r, R in ((0.1, 12.5, 8.6, 6.2), (1.0, 12, 8.2, 6.2), (1.57, 12, 7.6, 6), (.5, 21, 6.2, 5.6), (1.57, 21.5, 5.2, 5.4), (0, 27, 1.5, 5.4)):
        d = np.minimum(d, sphere(q, (r*np.cos(a), y, cz+r*.8*np.sin(a)), R))
    d = d + noise(q, 1.25, 1.2)*.45
    t = cylinder(p, (16, cz), 3, 0, 9, 2.3)
    return np.minimum(d*.85, t), np.where(d < t, 0, 1)

def thin_tree(p):
    x = np.abs(p[0]-8); q = (x, p[1], p[2]); cz = 9.
    d = ellipsoid(q, (0, 15, cz), (6.6, 12, 6))
    for y, r in ((9, 4), (14, 4.2), (19, 3.2)): d = np.minimum(d, sphere(q, (3.4, y, cz+2), r))
    d = d + noise(q, 1.4, .8)*.4
    t = cylinder(p, (8, cz), 2, 0, 6)
    return np.minimum(d*.6, t), np.where(d*.6 < t, 0, 1)

def draw(scene, w, h, oy, height=60, light=SYM):
    m, s, c, sh = render(scene, w, h, 0, oy, height, light=light)
    return outline(ramp(m, s, {0: LEAF, 1: [6, 5, 5]}, .2, .92), 6)

def ellipse(w, h, cx, cy, rx, ry, inner, outer):
    y, x = np.mgrid[0:h, 0:w]; k = ((x+.5-cx)/rx)**2 + ((y+.5-cy)/ry)**2
    return np.where(k < .55, inner, np.where(k < 1, outer, 0))

def over(a, b): return np.where(b > 0, b, a)
def quad(img, x, y): return img[y*8:y*8+8, x*8:x*8+8]

def grass(seed, tufts):
    r = np.random.default_rng(seed); g = np.full((16, 16), 13)
    for x, y in tufts:
        for dx, dy, c in ((0, 0, 14), (1, -1, 14), (2, 0, 14), (3, -1, 14), (4, 0, 14), (1, 0, 8), (3, 0, 8)):
            g[(y+dy) % 16, (x+dx) % 16] = c
    for _ in range(3): g[r.integers(16), r.integers(16)] = 8
    return g

def tall_grass():
    g = np.full((16, 16), 14)
    for row in range(4):
        for k in range(4):
            cx = k*4 + (row % 2)*2 + 1; y = row*4 + 3
            for dx, top, c in ((-1, 2, 3), (0, 4, 2), (1, 3, 7), (2, 1, 4)):
                for j in range(top+1): g[(y-j) % 16, (cx+dx) % 16] = 1 if (dx == 0 and j == top) else c
            g[y, (cx-1) % 16] = g[y, (cx+2) % 16] = 4
    return g

def main():
    src = Image.open(io.BytesIO(base(G+'tiles.png'))); assert src.mode == 'P'
    px = np.array(src).astype(int)
    def put(n, a): px[n//16*8:n//16*8+8, n%16*8:n%16*8+8] = a
    plain = grass(1, []); g1, g2, g3 = grass(2, [(2, 5)]), grass(3, [(9, 12)]), grass(4, [(6, 4), (10, 13)])
    for i, g in ((588, g1), (590, g2), (620, g3), (622, plain)):
        for k, (x, y) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))): put(i + (k & 1) + (k >> 1)*16, quad(g, x, y))
    tg = tall_grass()
    for i, (x, y) in {68: (0, 0), 69: (1, 0), 84: (0, 1), 85: (1, 1)}.items(): put(i, quad(tg, x, y))

    # Wide tree: 32x48, rows tip / middle / low. The low row also carries the tip of the tree in front.
    T = draw(symmetric_tree, 32, 48, -13)
    shadow = ellipse(32, 48, 16, 40, 15.5, 7.5, 15, 14)
    floor = np.full((48, 32), 13); floor[16:] = 14
    floor[16:32, 6:26] = 15
    ground = over(np.full((48, 32), 13), shadow); body = over(ground, T)
    tip, mid, low = T[:16], T[16:32], body[32:]
    gap = over(over(np.full((16, 32), 13), np.where(np.abs(np.mgrid[0:16, 0:32][1]-15.5) < 14, 14, 0)), mid)
    fronted = over(low, tip)
    for ids, img in (((6, 7, 8, None, 22, 23, 24, 56), tip), ((9, None, None, None, None, None, None, None), tip),
                     ((38, 39, 40, None, 54, 55, None, None), mid), ((41, None, None, 26, 57, None, None, 42), gap),
                     ((70, 71, None, 72, 86, 87, None, 88), low), ((73, None, None, 58, 25, None, None, 10), low),
                     ((None,)*4 + (89, None, None, 74), low), ((64, 65, 66, 67, 80, 81, 82, 83), fronted)):
        for k, n in enumerate(ids):
            if n is not None: put(n, quad(img, k % 4, k // 4))
    # Slim tree, 16 wide, only the left half is stored
    S = draw(thin_tree, 16, 40, -16)
    sg = over(np.full((40, 16), 13), ellipse(16, 40, 8, 25, 8, 5, 15, 14)); sb = over(sg, S)
    put(11, S[0:8, :8]); put(27, S[8:16, :8]); put(43, S[16:24, :8]); put(91, over(sb[8:16], S[8:16])[:, :8] if False else S[8:16, :8])
    put(90, over(S[16:24], S[0:8])[:, :8]); put(59, sb[16:24, :8]); put(75, sb[24:32, :8])
    B = over(ellipse(16, 16, 8, 11, 8, 5, 15, 14), draw(lambda p: bush((np.abs(p[0]-8)+8, p[1], p[2])), 16, 16, 0))
    m = base(G+'metatiles.bin'); e = np.frombuffer(m, '<u2').reshape(-1, 8)
    for k in range(8):
        n = e[5][k] & 1023
        if n and n not in (588, 589, 590, 591, 604, 605, 606, 607, 620, 621, 622, 623, 636, 637, 638, 639):
            q = quad(B, k % 2, (k % 4)//2); put(n, over(np.full((8, 8), 13), q) if k < 4 else q)
    out = Image.fromarray(px.astype('uint8'), 'P'); out.putpalette(src.getpalette()); out.save(os.path.join(ROOT, G, 'tiles.png'), bits=4)

    for i in range(7):
        p = [recolour(c) for c in read_pal(f'{G}palettes/{i:02}.pal')]
        if i == 0:
            for k, c in {**FOLIAGE, **GROUND, 5: (120, 84, 68)}.items(): p[k] = c
        write_pal(f'{G}palettes/{i:02}.pal', p)
    exact = {c: GROUND[k] for k, c in enumerate(read_pal(f'{G}palettes/00.pal')) if k in GROUND}
    for d in OUTDOOR:
        for i in range(7, 13):
            f = f'data/tilesets/secondary/{d}_frlg/palettes/{i:02}.pal'
            write_pal(f, [exact.get(c) or recolour(c) for c in read_pal(f)])
    for i in range(1, 7):  # grass shades that other shared palettes repeat
        f = f'{G}palettes/{i:02}.pal'; b = read_pal(f)
        write_pal(f, [exact.get(c) or recolour(c) for c in b])

if __name__ == '__main__': main()
