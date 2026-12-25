#!/usr/bin/env python3
"""Small things that grow and lie on the ground of the original tiles: flowers, tufts, pebbles, shells, lily pads, the shadow
of houses. They use free tiles and free metatiles of the shared FireRed set, so every outdoor map there can show them and no
original tile changes. Run it alone to scatter them over the original Kanto maps; johto.py uses them for the redrawn ones.
Running it again gives the same result."""
import json, os, struct, sys
import numpy as np
from PIL import Image
from mapkit import ROOT, base, write_pal

G = 'data/tilesets/primary/general_frlg/'
VIOLET = (180, 139, 230)     # entry 7 of palette 0, which no original tile uses
COVERED = 0x20000000         # both layers below the player
FIRST_SLOT, SLOTS = 552, 28
FREE_TILES = [*range(482, 505), *range(516, 528), *range(532, 544)]

ART = {  # name: (palette, 8 rows)
 'violet':  (0, '........ ..77.... .7977... ..77.77. ..3.7797 .2F3.77. ..3.23F. ........'),
 'orange':  (0, '........ .AA..... AA9A..AA .AA..A9A .3...AA. 2F3..3.. .3..2F3. ........'),
 'yellow':  (4, '........ ..D..... .DFD..D. ..D..DFD ......D. .D...... DFD..... .D......'),
 'white':   (2, '........ ..1..... .1A1..1. ..1..1A1 ......1. .1...... 1A1..... .1......'),
 'stem':    (0, '........ ........ ........ ..3..... ..2F..3. ......2F ........ ...3....'),
 'tuft':    (0, '........ ..3...3. .33..33. .323.323 3223.223 .323323. ..3F33.. ...FF...'),
 'blades':  (0, '........ ........ ...F.... .F.F..F. .FEF.FE. ..EF.E.. ........ ........'),
 'clover':  (0, '........ ..EE.... .EDDE... ..EE.EE. ....EDDE .EE..EE. EDDE.... .EE.....'),
 'pebble':  (1, '........ ........ ..33.... .3224... .3244.33 ..44.324 ......44 ........'),
 'mush':    (2, '........ ..CD.... .C1DD... CDD1DE.. .E8AE.CD ..9A.C1D ..99..A. ........'),
 'leaf':    (0, '........ .A...... AA9..... .A...A.. ....A9A. ..B..A.. .BAB.... ..B.....'),
 'shell':   (2, '........ ........ ..AAA... .A1A1A.. .BA1AB.. ..BAB... ...B.... ........'),
 'star':    (2, '........ ...B.... ..BAB... BBAAABB. .BAAAB.. ..BABB.. .BB..B.. ........'),
 'dust':    (5, '........ ........ .B...... ....C... ........ ..C....B .....B.. ........'),
 'moss':    (0, '........ .D...... DED..... .D...... .....D.. ....DED. .....DD. ........'),
 'crack':   (1, '........ ..3..... ..33.... ....3... ....33.. ......3. .....3.. ........'),
 'lily':    (0, '........ ..1222.. .122.23. 12222..3 1222223. .322233. ..3333.. ........'),
 'bloom':   (0, '........ ..1212.. .127723. 12797723 12277223 .322233. ..3333.. ........'),
}
GRASS, SAND, STONE, POND = 1, 220, 366, 430
# name: (ground metatile, one drawing per quarter: name, or None; f = mirrored)
DECOR = {
 'grass': [(GRASS, 'violet', None, 'blades', 'violet f'), (GRASS, None, 'orange', 'orange f', None), (GRASS, 'yellow', 'stem', None, 'yellow f'), (GRASS, 'white', None, 'stem', 'white f'),
           (GRASS, None, 'tuft', 'blades', None), (GRASS, 'tuft f', None, None, 'tuft'), (GRASS, 'clover', 'clover f', None, 'clover'), (GRASS, None, 'clover', 'clover f', 'blades'),
           (GRASS, None, 'pebble', None, 'blades'), (GRASS, 'blades', 'blades f', 'blades f', 'blades')],
 'shade': [(GRASS, 'mush', None, 'blades', 'clover'), (GRASS, None, 'leaf', 'leaf f', None), (GRASS, 'leaf', 'tuft', None, 'leaf f')],
 'sand':  [(SAND, 'dust', None, None, 'dust f'), (SAND, None, 'dust f', 'pebble', None), (SAND, 'dust', 'blades', None, None)],
 'beach': [(SAND, None, 'shell', None, 'dust'), (SAND, 'dust', None, 'star', None)],
 'stone': [(STONE, 'moss', None, None, 'crack'), (STONE, None, 'crack f', 'moss f', None)],
 'pond':  [(POND, 'lily', None, None, 'bloom'), (POND, None, 'bloom f', 'lily f', None), (POND, None, 'lily', None, None)],
}
SLOT, _n = {}, FIRST_SLOT
for _k, _v in DECOR.items():
    SLOT[_k] = list(range(_n, _n+len(_v))); _n += len(_v)
SHADOW = [_n, _n+1]          # right of a house: top cell, other cells
RESERVED = list(range(FIRST_SLOT, FIRST_SLOT+SLOTS)); assert _n+2 <= FIRST_SLOT+SLOTS
PLAIN = {1, 8, 9, 16, 17}    # the original plain grass


def pixels(text): return np.array([[0 if c == '.' else int(c, 16) for c in r] for r in text.split()])


def tiles():
    """Sheet of the shared set with the new drawings, and the tile number of each."""
    import io
    im = np.array(Image.open(io.BytesIO(base(G+'tiles.png')))) & 15; at, free = {}, iter(FREE_TILES)
    def put(n, a): im[n//16*8:n//16*8+8, n % 16*8:n % 16*8+8] = a
    def get(n): return im[n//16*8:n//16*8+8, n % 16*8:n % 16*8+8]
    for k, (_, t) in ART.items(): at[k] = next(free); put(at[k], pixels(t))
    dark = {12: 13, 13: 14, 14: 15, 15: 15}
    y, x = np.mgrid[0:8, 0:8]
    for k, n in (('shade_a', 0x24C), ('shade_b', 0x25C)):
        g = get(n); d = np.vectorize(lambda v: dark.get(v, v))(g); at[k] = next(free); put(at[k], np.where(x < 6, d, g))
        if k == 'shade_a': at['shade_top'] = next(free); put(at['shade_top'], np.where(x < np.minimum(y, 6), d, g))
    return im, at


def metatiles(meta, attr):
    """Adds the new metatiles to the lists of the shared set."""
    _, at = tiles()
    for k, rows in DECOR.items():
        for n, (ground, *q) in zip(SLOT[k], rows):
            top = [0 if d is None else at[d.split()[0]] | ART[d.split()[0]][0] << 12 | (1024 if d.endswith(' f') else 0) for d in q]
            meta[n] = list(meta[ground][:4])+top; attr[n] = attr[ground] & ~0x60000000 | COVERED
    g = meta[GRASS]
    meta[SHADOW[0]] = [at['shade_top'], g[1], at['shade_b'], g[3], 0, 0, 0, 0]; meta[SHADOW[1]] = [at['shade_a'], g[1], at['shade_b'], g[3], 0, 0, 0, 0]
    for n in SHADOW: attr[n] = attr[GRASS]


def write_tiles():
    im, _ = tiles(); a = Image.fromarray(im.astype('uint8'), 'P'); a.putpalette([v for i in range(16) for v in (i*17,)*3]); a.save(os.path.join(ROOT, G, 'tiles.png'), bits=4)
    pal = [tuple(map(int, l.split())) for l in base(G+'palettes/00.pal').decode().split('\n')[3:19]]; pal[7] = VIOLET; write_pal(G+'palettes/00.pal', pal)


def field(h, w, seed):
    """Smooth noise from 0 to 1: things grow in patches."""
    r = np.random.default_rng(seed); g = r.random((h//5+3, w//5+3)); y, x = np.mgrid[0:h, 0:w]/5; j, i = y.astype(int), x.astype(int); v, u = y-j, x-i
    return (g[j, i]*(1-u)+g[j, i+1]*u)*(1-v)+(g[j+1, i]*(1-u)+g[j+1, i+1]*u)*v


def scatter(ids, seed, trees, water, skip=()):
    """Changes some plain cells. trees and water: masks of the cells that hold them."""
    h, w = ids.shape; r = np.random.default_rng(seed); patch, kind = field(h, w, seed), field(h, w, seed+1); out = ids.copy()
    near = lambda m, d: any(m[max(y-d, 0):y+d+1, max(x-d, 0):x+d+1].flat)
    for y in range(h):
        for x in range(w):
            n, dice = int(ids[y, x]), r.random()
            if (x, y) in skip: continue
            if n in PLAIN:
                if dice > .04+.34*max(patch[y, x]-.42, 0)/.58: continue
                if near(trees, 1) and r.random() < .5: group = SLOT['shade']; i = int(r.integers(len(group)))
                else: group = SLOT['grass']; i = int(kind[y, x]*2.2*len(group)+r.integers(3)) % len(group)
                out[y, x] = group[i]
            elif n == SAND and dice < .10: g = SLOT['beach' if near(water, 2) and dice < .05 else 'sand']; out[y, x] = g[int(r.integers(len(g)))]
            elif n == STONE and dice < .09: out[y, x] = SLOT['stone'][int(r.integers(2))]
            elif n == POND and dice < .13: out[y, x] = SLOT['pond'][int(r.integers(3))]
    return out


def undo(ids):
    back = {n: DECOR[k][i][0] for k, s in SLOT.items() for i, n in enumerate(s)}
    return np.vectorize(lambda v: back.get(v, v))(ids)


def original_maps():
    with open(os.path.join(ROOT, G, 'metatile_attributes.bin'), 'rb') as f: attr = struct.unpack('<640I', f.read())
    water = {n for n in range(640) if attr[n] & 0x1FF in (0x10, 0x15, 0x12)}; total = 0
    for l in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json'), encoding='utf-8'))['layouts']:
        if l.get('primary_tileset') != 'gTileset_General_Frlg' or l['secondary_tileset'].startswith('gTileset_Johto'): continue
        f = os.path.join(ROOT, l['blockdata_filepath'])
        with open(f, 'rb') as h: v = np.frombuffer(h.read(), '<u2').copy()
        n = l['width']*l['height']; g = v[:n].reshape(l['height'], l['width']); ids = undo(g & 1023); walk = (g >> 10 & 3) == 0
        new = np.where(walk, scatter(ids, l['width']*1009+l['height']*31+len(l['id']), np.isin(ids, range(14, 48)) & ~walk, np.isin(ids, list(water))), ids)
        total += int((new != ids).sum()); v[:n] = ((g & 0xFC00) | new).astype('<u2').ravel()
        with open(f, 'wb') as h: h.write(v.tobytes())
    print(total, 'cells of the original maps')


PANES = {(172, 230, 255), (115, 189, 246), (156, 205, 246), (98, 156, 238), (57, 123, 222), (74, 148, 205), (41, 115, 172), (106, 139, 205), (172, 213, 230), (222, 246, 255)}

def windows():
    """Marks the colours of window panes, so they light up at night (see docs/tutorials/dns.md)."""
    top = os.path.join(ROOT, 'data/tilesets/secondary'); n = 0
    for d in sorted(os.listdir(top)):
        if not d.endswith('_frlg'): continue
        for i in range(7, 13):
            f = f'{top}/{d}/palettes/{i:02}.pal'
            if not os.path.exists(f): continue
            pal = [tuple(map(int, l.split())) for l in open(f).read().split('\n')[3:19]]; lit = [k for k in range(1, 16) if pal[k] in PANES]
            if len(lit) < 2: continue
            with open(f[:-3]+'pla', 'w') as h: h.write('# window panes (tools/saga/art/texture.py)\n'+''.join(f'{k}\n' for k in lit))
            os.utime(f); n += 1
    print(n, 'palettes with windows')


if __name__ == '__main__': write_tiles(); original_maps(); windows()
