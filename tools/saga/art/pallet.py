#!/usr/bin/env python3
"""Pallet Town as a seaside village: lab on the lawn, two cottages, a lighthouse, a pier and a bay."""
import sys
from mapkit import *
from models import *
from build_general import GROUND

OUT, R0, W0 = 1, 2, 7   # palette slots: outline, 5 roof, 5 wall, 2 glass, 2 wood
def building_palette(roof, wall, glass=((62, 122, 170), (150, 214, 236)), wood=((110, 66, 48), (166, 106, 68))):
    def ramp5(a, b): return [tuple(int(a[i]+(b[i]-a[i])*k/4) for i in range(3)) for k in range(5)]
    r = ramp5(*roof)
    return [(0, 0, 0), (40, 44, 66)] + [r[0], r[1], r[3], r[4], GROUND[14]] + ramp5(*wall) + list(glass) + list(wood)
RAMPS = {0: [2, 2, 3, 3, 4, 4, 5], 1: [7, 8, 9, 10, 11, 11], 2: [12, 12, 13, 13], 3: [14, 14, 15, 15], 4: [7, 8, 9, 10], 5: [2, 4, 5]}

def model(scene, w, h, oy, height, tiles=True):
    m, s, c, sh = render(scene, w, h, 0, oy, height)
    y, x = np.mgrid[0:h, 0:w]
    lit = s
    if tiles:  # roof tiles: a dark line under each course, joints half a tile apart
        k = (y+2) % 5; s = np.where(m == 0, s - .13*(k == 4) + .07*(k == 0) - .10*((x + (y+2)//5 % 2*4) % 8 == 0)*(k != 4), s)
    im = ramp(m, s, RAMPS, .2, .95)
    if tiles: im = np.where((m == 0) & (im > 2) & (s < lit), im-1, im)
    im = outline(im, OUT)
    return np.where((im == 0) & (sh > .4) & (y > 40), 6, im)

def door_frames(img, x, y, path, leaf_colours=(14, 15)):
    """Door animation: the leaf slides into the wall. img[y:y+16, x:x+16] is the closed door."""
    out = np.zeros((48, 16), 'uint8'); d = img[y:y+16, x:x+16]
    leaf = np.isin(d, leaf_colours); cols = np.where(leaf.any(0))[0]
    for f, k in enumerate((3, 7, 12)):
        o = d.copy(); o[leaf] = 1; keep = max(0, len(cols)-k)
        for i in range(keep): o[:, cols[i]] = np.where(leaf[:, cols[i]], d[:, cols[min(i+k, len(cols)-1)]], o[:, cols[i]])
        out[f*16:f*16+16] = o
    im = Image.fromarray(out, 'P'); im.putpalette([v for i in range(16) for v in (i*17,)*3]); im.save(os.path.join(ROOT, path), bits=4)

PALLET = '''
TTTTTTssTTTTTTTTTTTTTTTT
TTTTTTssTTTTTTTTTTTTTTTT
TT..f.ss...f.LLLLLLL..TT
TT....ss.....LLLLLLL.fTT
TTf...ss.f...LLLLLLL..TT
TT....ss.....LLLLLLL..TT
TT.f..ssS...SLLLLLLL..TT
TT....ssssssssssssss..TT
TT....ssssssssssssss..TT
TTAAAAA.ss..CCCCC...f.TT
TTAAAAA.ss..CCCCC..f..TT
TTAAAAA.ss..CCCCC.....TT
TTAAAAA.ss..CCCCC.HHH.TT
TTAAAAASssSSCCCCC.HHH.TT
TT.ssssssssssssss.HHH.TT
TT.ssssssssssssss.HHH.TT
TT.sssssssss..f...HHH.TT
TTsssssssssssssss.HHH.TT
TTsssssssssssssssssssssT
TTsssssssssssssssssssssT
TTwwwwss==sswwwwwwwwwwTT
TTwwwwww==wwwwwwwwwwwwTT
TTwwwwww==wwwwwwwwwwwwTT
TTwwwwwwwwwwwwwwwwwwwwTT
TTTTwwwwwwwwwwwwwwwwTTTT
TTTTTTwwwwwwTTTTTTTTTTTT
'''.split()

def build(ts):
    ts.pal[9] = building_palette(((128, 44, 52), (250, 142, 104)), ((120, 118, 142), (252, 246, 232)))
    ts.pal[10] = building_palette(((32, 86, 104), (110, 204, 196)), ((132, 122, 134), (255, 244, 214)))
    ts.pal[12] = building_palette(((66, 60, 118), (150, 150, 224)), ((120, 118, 142), (250, 240, 226)))
    rows = [r.replace('sT', 'TT') if r.endswith('sT') else r for r in PALLET]
    m = Map(ts, [''.join('.' if c in 'LACH' else c for c in r) for r in rows], 3)
    door = 0x20000000 | BEHAVIOUR_WARP_DOOR << 24 & 0xff000000
    red = model(cottage, 80, 80, 0, 60); blue = red
    labp = model(lab, 112, 80, 0, 62, False); light = model(lighthouse, 48, 96, 0, 84, False)
    def place(img, pal, x, y, doorcell, slot):
        ids = ts.picture(img, pal, 1, top=lambda i, j: j == 0)
        m.stamp(ids, x, y, solid=lambda i, j: ((img[j*16:j*16+16, i*16:i*16+16] > 0) & (img[j*16:j*16+16, i*16:i*16+16] != 6)).sum() > 30 and j > 0)
        if doorcell:
            i, j = doorcell; n = ids[j, i]
            if slot is None: ts.attr[n-NP] = ts.attr[675-NP]
            else:  # the door keeps the metatile id its animation is tied to
                ts.meta[slot-NP] = list(ts.meta[n-NP]); m.id[y+j, x+i] = slot
            m.el[y+j, x+i] = 0; m.col[y+j, x+i] = 1
    place(red, 9, 2, 9, (2, 4), 675); place(labp, 10, 13, 2, (3, 4), 720); place(light, 9, 18, 12, None, None)
    ids = ts.picture(red, 12, 1, top=lambda i, j: j == 0)
    m.stamp(ids, 12, 9, solid=lambda i, j: j > 0)
    ts.attr[ids[4, 2]-NP] = ts.attr[675-NP]
    door_frames(red, 32, 64, 'graphics/door_anims/pallet.png'); door_frames(labp, 48, 64, 'graphics/door_anims/oaks_lab.png')
    return m

ROUTE1 = """
TTTTTTTTTTssssTTTTTTTTTTTT
TTTTTTTTTTssssTTTTTTTTTTTT
TT..,,,,..ssss..f..wwwwwTT
TT..,,,,..ssss....wwwwwwTT
TT..,,,,..sssssss.wwwwwwTT
TT.f......sssssss..wwww.TT
TT^^^^^^......sssf......TT
TT............sss..,,,,.TT
TTTT..ssssssssssss.,,,,.TT
TTTT..ssssssssssss.,,,,.TT
TT....sss......f...,,,,.TT
TT.f..sss..TTTT.........TT
TT....sss..TTTT^^^^^^^^^TT
TT,,,.sss............f..TT
TT,,,.sssssssssssss.....TT
TT,,,.sssssssssssss..,,,TT
TT,,,...........sss..,,,TT
TT^^^^^^^^^^....sss..,,,TT
TT.....f......TTsss..,,,TT
TTwwww....,,,,TTsss.....TT
TTwwwww...,,,,..sss..f..TT
TTwwwww...,,,,..sss^^^^^TT
TTwwwww.f.......sss.....TT
TT.www..sssssssssss.TTTTTT
TT......sssssssssss.TTTTTT
TT.,,,..sss.....f.......TT
TT.,,,..sss..,,,,,,..f..TT
TT.,,,..sss..,,,,,,.....TT
TT......sss^^^^^^^^^^^^^TT
TT^^^^..sss.............TT
TT..f..Ssss..TTTTTT..f..TT
TT....ssss...TTTTTT.....TT
TTTTTTssTTTTTTTTTTTTTTTTTT
TTTTTTssTTTTTTTTTTTTTTTTTT
""".split()

def route1(ts): return Map(ts, ROUTE1, 7)

if __name__ == '__main__':
    ts = Tileset('pallet_town_frlg'); m, r = build(ts), route1(ts); ts.save()
    m.save('LAYOUT_PALLET_TOWN'); r.save('LAYOUT_ROUTE1')
    a, b = m.reach((4, 14)), r.reach((6, 33))
    for w in ((16, 7), (14, 14), (7, 0), (9, 22)): assert w in a, w
    for w in ((10, 0), (13, 0), (14, 15)): assert w in b, w
    assert (6, 33) in r.reach((10, 0))
    if len(sys.argv) > 1: m.preview(sys.argv[1]+'/p.png'); r.preview(sys.argv[1]+'/r.png')
