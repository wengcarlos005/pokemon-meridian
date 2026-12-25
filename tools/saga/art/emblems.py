#!/usr/bin/env python3
"""The 64x64 emblems that open each great power in battle, and the skies behind them."""
import os
import numpy as np
from PIL import Image, ImageDraw
from mapkit import ROOT
g = lambda *a: os.path.join(ROOT, 'graphics', *a)
K = 8; N = 64
Y, X = (np.mgrid[0:N*K, 0:N*K]+.5)/K-32


def lerp(stops, t):
    t = np.clip(t, 0, 1)
    return np.stack([np.interp(t, [s[0] for s in stops], [s[1][c] for s in stops]) for c in range(3)], -1)


def finish(shape, color, name, edge=(28, 16, 56), halo=(255, 255, 255), colors=13):
    small = lambda m: np.array(Image.fromarray((m*255).astype('uint8')).resize((N, N), Image.BOX)) > 120
    rgb = np.stack([np.array(Image.fromarray(np.clip(np.where(shape, color[..., c], 128), 0, 255).astype('uint8')).resize((N, N), Image.BOX)) for c in range(3)], -1)
    m = small(shape)
    def grow(a):
        p = np.pad(a, 1)
        return (p | np.roll(p, 1, 0) | np.roll(p, -1, 0) | np.roll(p, 1, 1) | np.roll(p, -1, 1))[1:-1, 1:-1]
    q = Image.fromarray(np.where(m[..., None], rgb, rgb[m].mean(0)).astype('uint8')).quantize(colors, method=Image.MAXCOVERAGE, dither=Image.Dither.NONE)
    a = np.array(q)+3; a[~m] = 0
    ring = grow(m) & ~m; a[ring] = 1
    outer = grow(grow(m)) & ~grow(m); a[outer] = 2
    im = Image.fromarray(a.astype('uint8'), 'P')
    im.putpalette((list((0, 0, 0)+edge+halo)+q.getpalette()[:colors*3]+[0]*48)[:48]); im.save(g('saga', name), bits=4)


# Mega Evolution: the symbol of the games. A leaf bent like an S, two bars across it and a triangle at each end.
def curve(points):  # through every point
    P = [points[0]]+points+[points[-1]]; out = []
    for a, b, c, d in zip(P, P[1:], P[2:], P[3:]):
        for t in np.linspace(0, 1, 12, endpoint=False):
            out.append(tuple(.5*(2*b[k]+(c[k]-a[k])*t+(2*a[k]-5*b[k]+4*c[k]-d[k])*t*t+(3*b[k]-a[k]-3*c[k]+d[k])*t**3) for k in (0, 1)))
    return out+[points[-1]]


TOP, END = (200, 0), (138, 436)
left = [TOP, (118, 40), (36, 98), (1, 160), (14, 214), (56, 268), (106, 318), (134, 368), END]
right = [END, (212, 402), (292, 342), (326, 260), (307, 205), (256, 148), (211, 98), (191, 46), TOP]
holes = [[(98, 83), (155, 50), (181, 123)], [(98, 306-6), (243, 343), (175, 383)],
         curve([(66, 104), (160, 157), (254, 196)])+[(283, 240)]+curve([(236, 228), (156, 199), (43, 135)]),
         curve([(35, 178), (145, 238), (286, 281)])+[(273, 312)]+curve([(145, 264), (60, 216), (35, 178)])]
holes[1][0] = (145, 306)
size = X.shape[0]; scale = size/64*58/436
at = lambda pts: [(x*scale+size/2-163*scale, y*scale+size/2-218*scale) for x, y in pts]
leaf = Image.new('L', (size, size)); pen = ImageDraw.Draw(leaf); pen.polygon(at(curve(left)+curve(right)), fill=255); leaf = np.array(leaf) > 0
cut = Image.new('L', (size, size)); pen = ImageDraw.Draw(cut)
for h in holes:
    pen.polygon(at(h), fill=255)
cut = np.array(cut) > 0
rain = lerp([(0, (255, 88, 176)), (.2, (176, 112, 255)), (.4, (64, 176, 255)), (.58, (48, 224, 192)), (.76, (112, 232, 72)), (1, (255, 232, 56))], (Y+29)/58)
finish(leaf, np.where(cut[..., None], (28, 16, 56), rain), 'emblem_mega.png')

def area(*shapes):  # shapes in dots from the middle of the picture
    im = Image.new('L', (N*K, N*K)); pen = ImageDraw.Draw(im)
    for pts in shapes:
        pen.polygon([((x+32)*K, (y+32)*K) for x, y in pts], fill=255)
    return np.array(im) > 0


both = lambda pts: (pts, [(-x, y) for x, y in pts])

# Dynamax: the symbol of the games. A crown of three points that closes like a V, and two legs swept outwards.
disc = np.hypot(X, Y-1) < 25
crown = area(curve([(-28, -25), (-19, -20), (-9, -10), (0, 4)])+curve([(0, 4), (9, -10), (19, -20), (28, -25)])
             + curve([(28, -25), (17, -26), (8, -19)])+[(0, -30)]+curve([(-8, -19), (-17, -26), (-28, -25)]))
legs = area(*both(curve([(-4, 3), (-15, 7), (-24, 16), (-29, 29)])+curve([(-29, 29), (-19, 23), (-9, 18), (-2, 7)])))
glow = lerp([(0, (255, 136, 160)), (.45, (240, 40, 104)), (1, (136, 8, 80))], (Y+26)/52)
white = lerp([(0, (255, 255, 255)), (.6, (255, 240, 246)), (1, (255, 192, 216))], (Y+30)/60)
mark = crown | legs
fat = area(); d_ = 1.5  # a dark line keeps the mark apart from the disc
for dx in range(-12, 13, 3):
    for dy in range(-12, 13, 3):
        if dx*dx+dy*dy <= 150:
            fat = fat | np.roll(mark, (dy, dx), (0, 1))
col = np.where(fat[..., None], (96, 0, 56), glow); col = np.where(mark[..., None], white, col)
finish(disc | mark, col, 'emblem_dynamax.png', edge=(72, 0, 40))

# Z-Move: the symbol of the games. A roof over a dark gem, and the Z that crosses it.
roof = area(curve([(-30, -8), (-17, -19), (0, -30)])+curve([(0, -30), (17, -19), (30, -8)])+curve([(30, -8), (15, -14), (0, -17), (-15, -14), (-30, -8)]))
gem = area([(-24, 8), (0, -7), (24, 8), (0, 23)])
zed = area([(-18, -9), (19, -9), (2, 16), (15, 17), (21, 27), (-21, 27), (-3, 2), (-13, 1)])
gold = lerp([(0, (255, 255, 224)), (.4, (255, 236, 88)), (.75, (255, 196, 32)), (1, (240, 136, 16))], (Y+30)/58)
col = np.where((X+Y*.6 < 2)[..., None], (84, 72, 104), (48, 40, 68)); col = np.where((roof | zed)[..., None], gold, col)
finish(roof | gem | zed, col, 'emblem_z.png', edge=(64, 36, 16))


def sky(name, light, stops):
    """A sky 64 dots wide that repeats, 20 rows tall. light: 0-1 for each dot."""
    H, W = 160, 64
    y, x = np.mgrid[0:H, 0:W]
    bayer = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]])
    a = 1+np.clip(light(x, y)*14+(bayer[y % 4, x % 4]+.5)/16-.5, 0, 14).round().astype('uint8')
    tiles, index = [np.zeros((8, 8), 'uint8')], {}
    cells = np.zeros((32, 32), '<u2')
    for r in range(20):
        for c in range(8):
            t = a[r*8:r*8+8, c*8:c*8+8]; k = t.tobytes()
            if k not in index:
                index[k] = len(tiles); tiles.append(t)
            cells[r, c::8] = index[k]
    for r in range(20, 32):  # below the text box, never seen
        cells[r] = cells[39-r]
    rows = -(-len(tiles)//16); sheet = np.zeros((rows*8, 128), 'uint8')
    for i, t in enumerate(tiles):
        sheet[i//16*8:i//16*8+8, i % 16*8:i % 16*8+8] = t
    im = Image.fromarray(sheet, 'P')
    im.putpalette([0, 0, 0]+[int(v) for i in range(15) for v in lerp(stops, i/14)]); im.save(g('saga', name+'.png'), bits=4)
    (cells | 0x2000).tofile(g('saga', name+'.bin'))
    return len(tiles)


P = 2*np.pi/64
def aurora(x, y):
    v = .34+.16*np.cos((y-58)/112*np.pi*1.6)
    for k, (row, amp, bend) in enumerate(((24, 8, 1), (56, 11, 1), (90, 8, 1))):  # ribbons of light
        d = np.abs(y-row-amp*np.sin(P*bend*x+k*1.9)); v = v+np.exp(-(d/(8+2*(k % 2)))**2)*(.36+.12*np.sin(P*x+k*2.3))
    r = np.random.default_rng(3)
    for _ in range(16):  # stars
        a, b = r.integers(0, 64), r.integers(0, 112); v = np.where((np.abs(x-a)+np.abs(y-b)) < 1+r.integers(0, 2), 1, v)
    return np.clip(v, 0, 1)


def storm(x, y):
    v = np.zeros(x.shape)
    for k, (f, h, s) in enumerate(((1, 17, .3), (2, 11, 1.7), (3, 7, 4.1), (4, 5, 2.2))):
        v = v+np.sin(P*f*x+s+1.6*np.sin(y/h+s))*np.cos(y/h*1.3+s*2)/(k+1.4)
    v = .42+.3*v
    return np.clip(v+.35*np.exp(-((y-104)/22.)**2), 0, 1)


print('sky tiles', sky('sky_mega', aurora, [(0, (24, 12, 72)), (.3, (88, 32, 152)), (.55, (216, 64, 176)), (.78, (255, 168, 152)), (.92, (160, 248, 240)), (1, (255, 255, 255))]),
      sky('sky_dynamax', storm, [(0, (32, 0, 24)), (.35, (112, 8, 56)), (.65, (208, 32, 88)), (.88, (255, 112, 136)), (1, (255, 208, 208))]))

# The band behind the trainer: lines of speed, 64 dots wide, repeats
rnd = np.random.default_rng(8); band = np.full((64, 64), 1, 'uint8')
for row in range(3, 61):
    if rnd.random() < .62:
        a_, n, tone = rnd.integers(0, 64), rnd.integers(12, 52), rnd.integers(2, 6)
        band[row, (a_+np.arange(n)) % 64] = tone; band[row, (a_+n+np.arange(3)) % 64] = 6
band[:3] = [[7], [7], [2]]; band[61:] = [[2], [7], [7]]
im = Image.fromarray(band, 'P')
im.putpalette([0, 0, 0, 28, 20, 84, 44, 40, 132, 60, 72, 184, 84, 120, 224, 136, 184, 248, 240, 248, 255, 255, 224, 96]+[0]*24); im.save(g('saga/cutin.png'), bits=4)
