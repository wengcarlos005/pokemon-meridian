#!/usr/bin/env python3
"""The moving texture behind the menus, and the holes in the menu pictures that let it show. Safe to run again."""
import os
import numpy as np
from PIL import Image
from mapkit import ROOT
g = lambda *a: os.path.join(ROOT, 'graphics', *a)

# 64x64, repeats on every side. 1-4 a soft wave, 5 light part of the ball, 6 its line, 7 sparkle
N = 64
y, x = np.mgrid[0:N, 0:N]
bayer = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]])
wave = np.sin((x+y)*2*np.pi/N) * .75 + .25*np.sin((x-y)*4*np.pi/N)
t = 1 + np.clip((wave+1)/2*3 + (bayer[y % 4, x % 4]+.5)/16 - .5 + .5, 0, 3).astype(int)
for cx, cy in ((16, 16), (48, 48)):
    a, b = x-cx+.5, y-cy+.5
    r = np.hypot(a, b); u, v = (a+b)*.7071, (b-a)*.7071  # tilted 45 degrees, along the drift
    t = np.where(r < 11, 5, t)
    t = np.where((r < 11) & (np.abs(v) < 1.2) | (r < 4.6), 6, t)
    t = np.where(r < 2.9, 5, t)
    t = np.where((r >= 10) & (r < 11.2), 6, t)
for cx, cy in ((48, 16), (16, 48)):
    a, b = np.abs(x-cx), np.abs(y-cy)
    t = np.where((a*b == 0) & (a+b < 5) | (a+b < 3), 7, t)
im = Image.fromarray(t.astype('uint8'), 'P')
im.putpalette([0, 0, 0] + [c for k in range(1, 16) for c in (k*17,)*3])
im.save(g('saga/menu_backdrop.png'), bits=4)


def holes(png, bins, index):
    """Makes some colours of the tiles used by the given tilemaps transparent."""
    im = Image.open(png); pal, a = im.getpalette(), np.array(im)
    for n in {int(e) & 1023 for b in bins for e in np.frombuffer(open(b, 'rb').read(), '<u2')}:
        Y, X = n // (a.shape[1]//8)*8, n % (a.shape[1]//8)*8
        c = a[Y:Y+8, X:X+8]
        c[np.isin(c & 15, index)] &= 0xF0
    return a, pal


def save(a, pal, png):
    im = Image.fromarray(a, 'P'); im.putpalette(pal); im.save(png, bits=8 if a.max() > 15 else 4)


a, pal = holes(g('bag/menu.png'), [g('bag/menu.bin')], (12, 13)); save(a, pal, g('bag/menu.png'))
a, pal = holes(g('party_menu/bg.png'), [g('party_menu/bg.bin')], (3, 4, 5))
swap = {(139, 156, 41): (40, 74, 132), (205, 213, 123): (74, 114, 172), (180, 180, 90): (58, 94, 152)}  # the empty places
for i in range(0, len(pal), 3):
    pal[i:i+3] = swap.get(tuple(pal[i:i+3]), pal[i:i+3])
save(a, pal, g('party_menu/bg.png'))

# APERTE START, drawn dot by dot: letters of 6x9 with a two-dot stroke
FONT = {'A': '.####.|##..##|##..##|##..##|######|##..##|##..##|##..##|##..##', 'P': '#####.|##..##|##..##|##..##|#####.|##....|##....|##....|##....',
        'E': '######|##....|##....|##....|#####.|##....|##....|##....|######', 'R': '#####.|##..##|##..##|##..##|#####.|####..|##.##.|##..##|##..##',
        'T': '######|..##..|..##..|..##..|..##..|..##..|..##..|..##..|..##..', 'S': '.####.|##..##|##....|##....|.####.|....##|....##|##..##|.####.'}
c = np.zeros((16, 96), 'uint8'); X = 5
for ch in 'APERTE START':
    if ch == ' ':
        X += 5; continue
    for j, row in enumerate(FONT[ch].split('|')):
        for i, p in enumerate(row):
            if p == '#':
                c[3+j, X+i] = 1 if j < 5 else 3
    X += 7
m = c > 0; edge = np.zeros_like(m)
for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0), (1, 1), (1, -1), (-1, 1), (-1, -1), (2, 0), (2, 1), (2, -1)):
    edge |= np.roll(m, (dy, dx), (0, 1))
c[edge & ~m] = 2
save(c, [0, 0, 0, 255, 255, 255, 40, 30, 84, 255, 222, 140]+[0]*36, g('saga/press_start.png'))
# glint: three 8x8 pictures side by side
k = np.zeros((8, 24), 'uint8')
for f, n in enumerate((1, 2, 3)):
    for i in range(-n, n+1):
        k[4, f*8+4+i] = k[4+i, f*8+4] = 1 if abs(i) < 2 else 2
save(k, [0, 0, 0, 255, 255, 255, 255, 236, 190]+[0]*39, g('saga/glint.png'))
