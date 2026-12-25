#!/usr/bin/env python3
"""The region maps of START > MAPA (src/saga_map.c): one page for each region, all in the look of the original ones.
Kanto, the Sevii Islands and Hoenn are the original pictures. The others are drawn here, from where the towns stand
(28x15 cells of 8 dots) and the roads between them; every road is checked against the connections of the real maps.
Writes graphics/saga/regionmap/* and src/data/saga_region_maps.h.   usage: regionmap.py [PREVIEW.png]"""
import json, os, re, sys, zlib
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../..'))
p = lambda *a: os.path.join(ROOT, *a)
OLD, OUT = p('graphics/pokenav/region_map'), p('graphics/saga/regionmap')
W, H, OX, OY = 28, 15, 1, 2     # cells of the grid, and where it starts on the screen
os.makedirs(OUT, exist_ok=True)

# towns: cell (saves know the towns visited by this order: new ones go to the end). roads: the way from town to town ('~' first: by sea). land: outlines of the region, in cells.
# isles: x, y, radius. peaks: x, y, height. The rest of the land grows around the towns and the roads.
REGIONS = dict(
 Orange=dict(
  towns=dict(Valencia=(3, 12), Mikan=(9, 12), Navel=(9, 4), Trovita=(21, 4), Kumquat=(21, 12), Pomelo=(13, 12)),
  roads=dict(Coral='~ Valencia Mikan', Tangelo='~ Mikan Navel', Mandarin='~ Navel Trovita', Sunburst='~ Trovita Kumquat', Pinkan='~ Kumquat Pomelo'),
  isles=[(9, 8, 1.6), (15, 4, 1.3), (21, 8, 1.2), (17, 12, 1.2), (5, 7, .7), (15, 8, .8), (25, 9, .6), (25, 3, .8), (3, 3, .6), (13, 1, .5), (6, 14, .5)], town=1.1),
 Johto=dict(
  towns=dict(NewBark=(22, 10), Cherrygrove=(18, 10), Violet=(14, 6), Azalea=(9, 12), Goldenrod=(9, 8), Ecruteak=(9, 3), Olivine=(4, 3), Cianwood=(2, 10), Mahogany=(16, 3), Blackthorn=(22, 3)),
  roads=dict(Route29='NewBark Cherrygrove', Route31='Cherrygrove 18,6 Violet', Route33='Violet 14,12 Azalea', Route35='Azalea Goldenrod', Route37='Goldenrod Ecruteak', Route38='Ecruteak Olivine', Route42='Ecruteak Mahogany', Route44='Mahogany Blackthorn', Route45='Blackthorn NewBark', SilverPath='NewBark 26,10'),
  land=[[(2.5, 1.5), (7, .6), (11, -1), (31, -1), (31, 11.9), (22, 11.6), (17.5, 11.6), (16, 13.6), (12, 14.2), (8, 13.8), (7.2, 10), (7.6, 6.2), (4.6, 5)]], isles=[(1.6, 11.4, 1.2), (5.2, 7.6, .7)], peaks=[(13.5, 1, 1.5), (19.5, 1.2, 2), (25, 6, 2.4), (11.7, 9, .8), (19, 7.7, .8)], lakes=[(17.2, 1.2, .9)]),
 Sinnoh=dict(
  towns=dict(Sandgem=(6, 12), Jubilife=(6, 8), Oreburgh=(10, 8), Eterna=(6, 4), Hearthome=(14, 8), Veilstone=(19, 8), Pastoria=(19, 12), Canalave=(2, 8), Snowpoint=(11, 0), Sunyshore=(24, 12), Liga=(24, 6)),
  roads=dict(Rota202='Sandgem Jubilife', Rota203='Jubilife Oreburgh', Rota204='Jubilife Eterna', Rota208='Oreburgh Hearthome', Rota209='Hearthome Veilstone', Rota214='Veilstone Pastoria', Rota212='Pastoria 14,12 Hearthome', Rota218='~ Jubilife Canalave', Rota216='Eterna 6,2 11,2 Snowpoint', Rota222='Pastoria Sunyshore', Rota223='~ Sunyshore Liga'),
  land=[[(4.6, 1.5), (8, .8), (9.8, -1), (13, -1), (14.5, 1.6), (18, 2.2), (21, 4), (21.6, 8), (21, 11), (22, 13.4), (17, 14), (14.6, 13.6), (12.6, 11.4), (10, 12), (8.6, 13.6), (5, 13.8), (4.4, 10), (4.4, 6)], [(.8, 6), (2.6, 6), (3.2, 10), (1.6, 10.6)]],
  isles=[(1.4, 3, 1), (20.6, .6, 1.4), (17.6, .2, .6)], peaks=[(12, 3.4, 2.4), (12, 5.6, 2.8), (12.2, 7, 1.8), (12, 10.2, 1.8), (17, 5.4, 1), (24.4, 5, 1.6)], lakes=[(17, 10.2, .9), (3.9, 11.4, .5), (8.7, 5.6, .5)]),
 Hisui=dict(
  towns=dict(Jubileu=(10, 13), Coracao=(10, 9), Grande=(4, 9), Solaceon=(16, 9), Lago=(16, 13), Celestica=(10, 5), Ginkgo=(4, 5), Neve=(18, 5), Templo=(10, 1)),
  roads=dict(Campos1='Jubileu Coracao', Campos2='Coracao Grande', Charco1='Coracao Solaceon', Charco2='Solaceon Lago', Coronet1='Coracao Celestica', Costa1='Celestica Ginkgo', Gelo1='Celestica Neve', Coronet2='Celestica Templo'),
  land=[[(4.6, 2), (8, .8), (9.4, -1), (13, -1), (15, 1.4), (19, 2), (22.4, 4), (22.8, 8), (21.6, 11), (22, 13.6), (17, 14.6), (14, 13.8), (12, 14.6), (7.6, 14.4), (6, 12), (2.6, 11), (2, 7), (2.6, 3.4)]],
  isles=[(1.4, 2.4, .9), (21.4, .8, 1.3), (25, 7, .8), (25.4, 12, .7)], peaks=[(11.8, 3, 2.6), (12, 6.8, 2.6), (12.4, 11, 1.6), (7, 3.2, 1.2), (19.4, 7.4, 1)], lakes=[(18.6, 11.8, 1), (6.2, 11, .6)]),
 Unova=dict(
  towns=dict(Nuvema=(22, 14), Striaton=(22, 11), Nacrene=(17, 11), Castelia=(12, 11), Nimbasa=(12, 7), Driftveil=(6, 7), Mistralton=(6, 5), Icirrus=(6, 3), Opelucid=(12, 3), Undella=(19, 3), Liga=(12, 0)),
  roads=dict(Rota1='Nuvema Striaton', Rota3='Striaton Nacrene', PonteFlecha='~ Nacrene Castelia', Rota4='Castelia Nimbasa', Rota5='Nimbasa Driftveil', Rota6='Driftveil Mistralton', Rota7='Mistralton Icirrus', Rota8='Icirrus Opelucid', Rota11='Opelucid Undella', Rota10='Opelucid Liga', Rota9='Nimbasa Opelucid'),
  land=[[(4, 1.4), (9.5, 1.6), (10.4, -1), (14.4, -1), (15.4, 1.4), (20, 1), (21.8, 4), (20.4, 7.6), (15, 8), (14, 12.6), (11, 13), (10, 9), (8.8, 8.4), (8.4, 5.4), (7.8, 9.4), (4, 9), (3.6, 5)], [(15.8, 10), (19, 8.8), (25, 9.4), (25.6, 13), (24, 16), (20.6, 15.6), (20, 13), (16.4, 12.8)]],
  isles=[(2, 11, 1), (1.4, 5, .5)], peaks=[(9.6, 4.2, 1), (5, 2.6, 1.6), (14.4, 1.4, 2), (17, 5.6, 1.6), (22.4, 12.6, .6)], lakes=[]),
 Kalos=dict(
  towns=dict(Aquacorde=(13, 14), Santalune=(13, 10), Lumiose=(13, 6), Cyllage=(5, 6), Shalour=(5, 2), Coumarine=(9, 2), Laverre=(13, 2), Anistar=(19, 6), Couriway=(19, 10), Snowbelle=(24, 10), Liga=(24, 5)),
  roads=dict(Rota3='Aquacorde Santalune', Rota4='Santalune Lumiose', Rota5='Lumiose Cyllage', Rota11='Cyllage Shalour', Rota12='Shalour Coumarine', Rota13='Coumarine Laverre', Rota14='Laverre Lumiose', Rota16='Lumiose Anistar', Rota18='Anistar Couriway', Rota19='Couriway Snowbelle', Rota21='Snowbelle Liga'),
  land=[[(3, .6), (6, .8), (8.6, .6), (11, 1.2), (13.4, -1), (17, .8), (19, 3.4), (23, 2.6), (27, 4), (26, 7.4), (27, 11.6), (23, 12.6), (20, 12.2), (18, 14), (15.6, 16), (10.6, 16), (10, 12.6), (6.6, 12), (5, 8.6), (2.6, 7.6), (3.4, 4)]],
  isles=[(1.6, 11.6, .7), (21.5, .2, .7)], peaks=[(7.6, 4.2, 1.4), (22, 8, 2), (24.4, 7.4, 2.2), (16.4, 11.4, 1.2), (9, 9.4, 1)], lakes=[(16.4, 3.8, .7)]),
 Alola=dict(
  towns=dict(Iki=(3, 14), Hauoli=(3, 11), Heahea=(9, 11), Paniola=(9, 8), Konikoni=(9, 5), Malie=(16, 5), Tapu=(16, 9), Po=(20, 9), Seafolk=(16, 2), Lanakila=(22, 2), Liga=(22, 0)),
  roads=dict(Rota1='Iki Hauoli', Rota2='~ Hauoli Heahea', Rota5='Heahea Paniola', Rota8='Paniola Konikoni', Rota10='~ Konikoni Malie', Rota12='Malie Tapu', Rota17='Tapu Po', Rota13='~ Malie Seafolk', Canion='Seafolk Lanakila', Rota15='Lanakila Liga'),
  land=[[(2, 9.6), (4.4, 10), (5, 13), (4.6, 16), (1.4, 16), (1.6, 12)], [(8, 3.6), (10.6, 4), (11.4, 7.4), (10.8, 11.6), (9, 12.8), (7.4, 11), (7.6, 7)], [(14.6, 4), (18, 4), (21, 6), (22.6, 9), (21, 11), (16.6, 11.2), (14.6, 9)], [(15, 1), (19, .8), (21, -1), (24, -1), (24.4, 3), (19, 3.2), (15, 3)]],
  isles=[(6.3, 5.4, .5), (13, 13, 1.1), (25.6, 13, .6)], peaks=[(10.4, 6.4, 1.4), (18.6, 6.8, 2.4), (22.6, .6, 2.4), (2.6, 12.6, .9)], lakes=[], town=1.2),
 Galar=dict(
  towns=dict(Postwick=(14, 14), Motostoke=(14, 11), Turffield=(9, 11), Hulbury=(9, 8), Hammerlocke=(14, 6), Stow=(8, 6), Ballonlea=(8, 3), Circhester=(20, 6), Spikemuth=(20, 2), Wyndon=(14, 1)),
  roads=dict(Rota1='Postwick Motostoke', Rota3='Motostoke Turffield', Rota5='Turffield Hulbury', Selvagem='Motostoke Hammerlocke', Rota6='Hammerlocke Stow', Bosque='Stow Ballonlea', Rota8='Hammerlocke Circhester', Rota9='Circhester Spikemuth', Rota10='Hammerlocke Wyndon'),
  land=[[(12.4, -1), (16, -.8), (17, 1.6), (21.4, .8), (22.4, 4), (21.6, 7.8), (18, 8.6), (17.6, 11.6), (18.6, 14), (16.6, 16), (11, 16), (9.6, 13), (7, 12.6), (7.2, 8.4), (6.2, 7), (6.6, 2), (9.4, 1.8), (11, 3.4)]],
  isles=[(23.6, 12, 1.5), (3, 3.4, 1.2), (25.4, 9.4, .6), (3.6, 9, .5)], peaks=[(12, 4.4, 1.4), (17.4, 4, 2.4), (18.6, 2.6, 1.4), (11.4, 9, .8)], lakes=[(12.2, 9.2, .7), (15.9, 9.3, .7)]),
 Paldea=dict(
  towns=dict(Poco=(14, 14), Mesagoza=(14, 10), Cortondo=(8, 10), Artazon=(20, 10), Levincia=(20, 6), Cascarrafa=(8, 6), Porto=(3, 6), Medali=(11, 6), Montenevera=(11, 2), Alfornada=(8, 13), Liga=(14, 7)),
  roads=dict(Sul1='Poco Mesagoza', Sul2='Mesagoza Cortondo', Sul3='Mesagoza Artazon', Leste1='Artazon Levincia', Oeste1='Cortondo Cascarrafa', Oeste2='Cascarrafa Porto', Oeste3='Cascarrafa Medali', Glaseado='Medali Montenevera', Sul6='Cortondo Alfornada', Cratera='Mesagoza Liga'),
  land=[[(2, 4), (4, 1.4), (9, -.4), (15, -.6), (20, .8), (23.6, 4), (24, 9), (22, 12), (17.6, 12.6), (15.6, 16), (12.6, 16), (11.4, 13.4), (9.4, 14.8), (6.4, 14.4), (5, 11.4), (2.2, 9.6), (1.4, 6.6)]],
  isles=[(25.8, 11.6, .6), (3, 13.4, .7)], peaks=[(12.6, 3, 2.2), (9.4, 2.6, 1.8), (16, 2.6, 1.6), (6, 12.4, 1), (17, 7, .8)], lakes=[(5.2, 8.2, .8), (19, 3.6, .6)]),
)
PAGES = [  # name in C, title, region, the original picture and its table of places
 ('Kanto', 'KANTO', 'KANTO', 'map_kanto', 'kanto'), ('Sevii123', 'ILHAS SEVII 1 A 3', 'KANTO', 'map_sevii_123', 'sevii123'), ('Sevii45', 'ILHAS SEVII 4 E 5', 'KANTO', 'map_sevii_45', 'sevii45'), ('Sevii67', 'ILHAS SEVII 6 E 7', 'KANTO', 'map_sevii_67', 'sevii67'),
 ('Orange', 'ILHAS LARANJA', 'ORANGE', None, None), ('Johto', 'JOHTO', 'JOHTO', None, None), ('Hoenn', 'HOENN', 'HOENN', 'map', ''), ('Sinnoh', 'SINNOH', 'SINNOH', None, None), ('Hisui', 'HISUI', 'HISUI', None, None),
 ('Unova', 'UNOVA', 'UNOVA', None, None), ('Kalos', 'KALOS', 'KALOS', None, None), ('Alola', 'ALOLA', 'ALOLA', None, None), ('Galar', 'GALAR', 'GALAR', None, None), ('Paldea', 'PALDEA', 'PALDEA', None, None)]

# ---------------------------------------------------------------- the original pictures
def original(name):
    a = np.array(Image.open(f'{OLD}/{name}.png')); t = a.reshape(a.shape[0]//8, 8, -1, 8).swapaxes(1, 2).reshape(-1, 8, 8)
    pal = np.array([list(map(int, l.split())) for l in open(f'{OLD}/{name}.pal').read().splitlines()[3:]])
    m = np.frombuffer(open(f'{OLD}/{name}.bin', 'rb').read(), 'u1').reshape(64, 64)[:20, :30]
    full = np.zeros((256, 3), int); full[112:112+len(pal)] = pal
    return np.block([[full[t[n]][:, :, c] for n in r] for r in m]) if False else np.concatenate([np.concatenate([full[t[n]] for n in r], 1) for r in m])

kanto, hoenn = original('map_kanto'), original('map')
SEA = np.tile(kanto[150:152, :8], (80, 30, 1))                 # two shades, line by line
def cell(im, x, y, grow=1): return im[(y+OY)*8-grow:(y+OY+1)*8+grow, (x+OX)*8-grow:(x+OX+1)*8+grow]
def icon(im, x, y):
    """The ball of a town, cut out: rows of the round shape are the ones the picture has around its middle."""
    c = cell(im, x, y).copy(); shape = np.ones((10, 10), bool)
    for i, n in enumerate((2, 1)):  shape[i, :n] = shape[i, 10-n:] = shape[9-i, :n] = shape[9-i, 10-n:] = False
    return c, shape

# ---------------------------------------------------------------- drawing
hexa = lambda s: np.array([[int(c[i:i+2], 16) for i in (0, 2, 4)] for c in s.split()])
GREEN = hexa('108000 18a010 40b810 70d828 a8f050 d8f890')      # from the coast to the mountain tops
LANDS = dict(Green=GREEN, Snow=hexa('90a8b8 b0c8d8 c8e0f0 e0f0f8 f0f8f8 f8f8f8'), Gold=hexa('b08838 c8a048 d8b860 e8d080 f0e098 f8f0b8'), Autumn=hexa('688018 809820 98a830 b0b840 c8c858 e8e890'), Moss=hexa('106038 207848 389058 50a868 78c080 a8d8a0'))
TAN, BRIDGE, WATER = hexa('d89800 e8a800 f0b838 f0c850 f8d870 f8e8a0'), hexa('d8d098 e0d8a8'), hexa('58a0e0 60a8e8')

def noise(seed, step):
    r = np.random.default_rng(seed); g = r.random((160//step+3, 240//step+3)); y, x = np.mgrid[:160, :240]/step
    i, j = y.astype(int), x.astype(int); u, v = y-i, x-j; u, v = u*u*(3-2*u), v*v*(3-2*v)
    return (g[i, j]*(1-u)+g[i+1, j]*u)*(1-v)+(g[i, j+1]*(1-u)+g[i+1, j+1]*u)*v
def inside(poly):
    y, x = np.mgrid[:160, :240]+.5; x, y = x/8-OX, y/8-OY; m = np.zeros((160, 240), bool); q = [(a, b) for a, b in poly]
    for (a, b), (c, d) in zip(q, q[1:]+q[:1]): m ^= ((b > y) != (d > y)) & (x < (c-a)*(y-b)/((d-b) or 1e-9)+a)
    return m
def distance(m):
    """Dots to the nearest one outside m."""
    out = np.where(m, 0., 0.); left = m.copy(); n = 0
    while left.any() and n < 60:
        q = np.pad(left, 1, mode='edge'); keep = q[1:-1, 1:-1] & q[:-2, 1:-1] & q[2:, 1:-1] & q[1:-1, :-2] & q[1:-1, 2:]
        if n % 2: keep &= q[:-2, :-2] & q[2:, 2:] & q[:-2, 2:] & q[2:, :-2]
        n += 1; out[left] = n; left = keep
    return out

def ways(D):
    """road -> its cells, from town to town."""
    out = {}
    for k, s in D['roads'].items():
        sea = s[0] == '~'; pts = [D['towns'].get(w) or tuple(map(int, w.split(','))) for w in s.lstrip('~ ').split()]; c = [pts[0]]
        for a, b in zip(pts, pts[1:]):
            assert (a[0] == b[0]) != (a[1] == b[1]), ('not straight', k, a, b)
            while c[-1] != b: x, y = c[-1]; c.append((x+np.sign(b[0]-x).item(), y+np.sign(b[1]-y).item()))
        c = [q for q in c if q not in D['towns'].values()]; assert c, ('no room', k); out[k] = (sea, c)
    cells = [q for _, c in out.values() for q in c]+list(D['towns'].values()); assert len(set(cells)) == len(cells), 'two places on one cell'
    assert all(0 <= x < W and 0 <= y < H for x, y in cells)
    return out

def draw(name, D, mood, gym):
    seed = zlib.crc32(name.encode()); R = ways(D); y, x = np.mgrid[:160, :240]+.5; cx, cy = x/8-OX, y/8-OY
    near = lambda a, b, r: np.hypot(cx-a-.5, cy-b-.5)-r
    field = np.full((160, 240), 9.)
    for q in D['towns'].values(): field = np.minimum(field, near(*q, D.get('town', 1.15)))
    for sea, c in R.values():
        if not sea:
            for q in c: field = np.minimum(field, near(*q, .95))
    for a, b, r in D.get('isles', ()): field = np.minimum(field, near(a, b, r))
    for poly in D.get('land', ()):
        m = inside([(a+.5, b+.5) for a, b in poly]); field = np.minimum(field, np.where(m, -distance(m), distance(~m))/8)
    rough = (noise(seed, 9)-.5)*1.1+(noise(seed+1, 4)-.5)*.7
    for a, b, r in D.get('lakes', ()): field = np.maximum(field, -near(a, b, r))
    land = field+rough*.8 < 0
    for q in D['towns'].values(): land |= near(*q, .72) < 0
    # height: rises from the coast, more around the peaks
    h = np.minimum(distance(land)/7, 1.6)+(noise(seed+2, 16)-.35)*2.4+(noise(seed+3, 7)-.5)*1.1
    for a, b, k in D.get('peaks', ()): h += 1.35*k*np.exp(-(near(a, b, 0)/1.5)**2)
    h = np.where(distance(land) <= 2, 0, np.clip(h, 0, 5)).astype(int)
    # the land has the look of the nearest place
    kind = np.zeros((160, 240), int); best = np.full((160, 240), 2.3); looks = list(LANDS)
    for k, q in [(k, q) for k, q in D['towns'].items()]+[(k, q) for k, (_, c) in R.items() for q in c]:
        i = looks.index(mood[k]) if mood[k] in looks else 0
        d = near(*q, 0)+(noise(seed+20+i, 13)-.5)*2.2+(noise(seed+30+i, 5)-.5)*1.1; m = d < best; best[m] = d[m]; kind[m] = i
    im = np.where(land[..., None], np.array([LANDS[k] for k in looks])[kind, h], SEA)
    for sea, c in R.values():
        for a, b in c:
            s = np.s_[(b+OY)*8:(b+OY+1)*8, (a+OX)*8:(a+OX+1)*8]; stripes = np.indices((8, 8))[0] // 1 % 2
            im[s] = np.where(land[s][..., None], TAN[h[s]], (WATER if sea else BRIDGE)[stripes])
            if sea: im[s] = np.where(land[s][..., None], np.array([LANDS[k] for k in looks])[kind[s], h[s]], WATER[stripes])
    for k, (a, b) in D['towns'].items():
        c, shape = icon(kanto, 4, 4) if k in gym else icon(hoenn, 5, 3); cell(im, a, b)[shape] = c[shape]
    return im, R

# ---------------------------------------------------------------- the real maps
maps = {}
for g in json.load(open(p('data/maps/map_groups.json')))['group_order'][76:]:
    for i, n in enumerate(json.load(open(p('data/maps/map_groups.json')))[g]): m = json.load(open(p('data/maps', n, 'map.json'))); m['num'] = i; maps[m['id']] = m
def facts(name):
    """map numbers, moods and gyms of a region, and which places touch"""
    mine = {m['name'].split('_', 1)[1]: m for m in maps.values() if m['name'].startswith(name+'_')}
    out = {k: m for k, m in mine.items() if m['map_type'] != 'MAP_TYPE_INDOOR'}
    links = {frozenset((k, maps[c['map']]['name'].split('_', 1)[1])) for k, m in out.items() for c in m.get('connections') or ()}
    gym = {k for k in out if any(o.startswith(k+'_Gym') for o in mine)}
    if name == 'Johto': mood = {k: 'Snow' if k == 'Route44' else 'Green' for k in out}; gym = set(REGIONS[name]['towns'])-{'NewBark', 'Cherrygrove'}
    else:
        sys.path[:0] = [p('tools/saga/art'), p('tools/saga/art/regiondata'), p('tools/saga')]
        D = __import__(name.lower()).REGION; mood = {k: v.get('mood') or ('Gold' if v.get('biome') == 'desert' else 'Green') for k, v in D['places'].items()}
        if name == 'Hisui': mood = {k: v if v in ('Snow', 'Moss') else 'Green' for k, v in mood.items()}
    return out, mood, gym, links

def badges():
    out = {}
    for name in REGIONS: out[name] = [l[0] for l in __import__('johto_data').LEADERS] if name == 'Johto' else [l['town'] for l in __import__(name.lower()).REGION['leaders']]
    return out
def ring():
    """The mark of a town where Fly can land: golden corners, wide and narrow."""
    a = np.zeros((32, 16), 'u1')
    for f, e in ((0, 1), (1, 2)):
        for x, y in [(e, e), (e+1, e), (e+2, e), (e, e+1), (e, e+2)]:
            for u in (x, 15-x):
                for v in (y, 15-y): a[f*16+v, u] = 1
        g = a[f*16:f*16+16]; q = np.pad(g, 1); near = (q[:-2, 1:-1] | q[2:, 1:-1] | q[1:-1, :-2] | q[1:-1, 2:]) > 0; g[near & (g == 0)] = 2
    o = Image.fromarray(a, 'P'); o.putpalette([0, 0, 0, 255, 222, 66, 90, 57, 0]+[0]*39); o.save(f'{OUT}/fly.png', bits=4)

def check(name, D, R, out, links):
    assert set(D['towns']) | set(R) == set(out), (name, set(D['towns']) | set(R) ^ set(out))
    at = {q: k for k, q in D['towns'].items()} | {q: k for k, (_, c) in R.items() for q in c}; seen = set()
    for k, s in D['roads'].items():
        for w in s.lstrip('~ ').split():
            if w in D['towns']: seen.add(frozenset((k, w)))
    assert seen == links, (name, 'roads that are not connected, or are missing', seen ^ links)
    return at

# ---------------------------------------------------------------- writing
def save(name, im):
    im = (im >> 3).astype(int); key = im[..., 0] | im[..., 1] << 5 | im[..., 2] << 10
    colours = [0]+sorted(set(key.ravel().tolist())); assert len(colours) <= 224, len(colours)
    ix = np.searchsorted(colours[1:], key).astype('u1')+1
    t = ix.reshape(20, 8, 30, 8).swapaxes(1, 2).reshape(-1, 64); tiles, order = {bytes(64): 0}, []
    for q in t: order.append(tiles.setdefault(q.tobytes(), len(tiles)))
    n = -(-len(tiles)//16)*16; sheet = np.frombuffer(b''.join(tiles)+bytes(64*(n-len(tiles))), 'u1').reshape(n//16, 16, 8, 8).swapaxes(1, 2).reshape(-1, 128)
    rgb = [(c & 31, c >> 5 & 31, c >> 10) for c in colours]; rgb = [tuple(v << 3 | v >> 2 for v in c) for c in rgb]
    o = Image.fromarray(sheet, 'P'); o.putpalette([v for c in rgb+[(0, 0, 0)]*(256-len(rgb)) for v in c]); o.save(f'{OUT}/{name}.png')
    open(f'{OUT}/{name}.pal', 'w', newline='').write(f'JASC-PAL\r\n0100\r\n{len(rgb)}\r\n'+''.join('%d %d %d\r\n' % c for c in rgb))
    m = np.zeros((20, 32), '<u2'); m[:, :30] = np.array(order).reshape(20, 30); m.tofile(f'{OUT}/{name}.bin')
    return len(tiles), len(rgb)

def main():
    out = ['// Generated by tools/saga/art/regionmap.py']; table = []; shots = []; ring()
    sys.path[:0] = [p('tools/saga/art'), p('tools/saga/art/regiondata'), p('tools/saga')]; BADGES = badges()
    for name, title, region, old, layout in PAGES:
        low = name.lower()
        if old:
            im = original(old)
            if name != 'Hoenn':      # the button that led to the next picture
                b = (np.abs(im-[248, 216, 48]).sum(-1) < 60) & (np.indices((160, 240))[1] > 165) & (np.indices((160, 240))[0] > 110)
                if b.any(): ys, xs = np.nonzero(b); s = np.s_[ys.min()-3:ys.max()+4, xs.min()-3:xs.max()+4]; im[s] = SEA[s]
            t = open(p('src/data/region_map', f'region_map_layout{"_"+layout if layout else ""}.h')).read()
            grid = re.findall(r'MAPSEC_\w+', t[t.index('= {'):] if '= {' in t else t[t.index('='):]); assert len(grid) == W*H, (name, len(grid)); spots = None; group = 0
        else:
            real, mood, gym, links = facts(name); D = REGIONS[name]; im, R = draw(name, D, mood, gym); at = check(name, D, R, real, links)
            grid = [str(real[at[x, y]]['num']+1) if (x, y) in at else '0' for y in range(H) for x in range(W)]
            spots = [(real[k]['num'], *q, bit, BADGES[name].index(k) if k in BADGES[name] else 255) for bit, (k, q) in enumerate(D['towns'].items())]+[(real[k]['num'], *c[len(c)//2], 255, 255) for k, (_, c) in R.items()]; assert len(D['towns']) <= 16; group = f'MAP_GROUP({next(iter(real.values()))["id"]})'
        n, c = save(low, im); shots.append(im); print(f'{name}: {n} tiles, {c} colours')
        f = f'graphics/saga/regionmap/{low}'
        out += [f'static const u32 sMap{name}_Gfx[] = INCGFX_U32("{f}.png", ".8bpp.smol");', f'static const u32 sMap{name}_Tilemap[] = INCGFX_U32("{f}.bin", ".smolTM");', f'static const u16 sMap{name}_Pal[] = INCGFX_U16("{f}.pal", ".gbapal");',
                f'static const u8 sMap{name}_Title[] = _("{title}");', f'static const u8 sMap{name}_Grid[MAP_ROWS][MAP_COLUMNS] =', '{']+['    {'+', '.join(grid[r*W:r*W+W])+'},' for r in range(H)]+['};']
        if spots: out += [f'static const struct SagaMapSpot sMap{name}_Spots[] = {{'+', '.join('{%d, %d, %d, %d, %d}' % s for s in sorted(spots))+'};']
        table += [f'    {{sMap{name}_Gfx, sMap{name}_Tilemap, sMap{name}_Pal, sMap{name}_Title, sMap{name}_Grid, {f"sMap{name}_Spots" if spots else "NULL"}, sizeof(sMap{name}_Pal), REGION_{region}, {f"REGION_MAP_{name.upper()}" if old else 0}, {group}, {len(spots or ())}}},']
    out += ['', 'static const struct SagaMapPage sPages[] =', '{']+table+['};']
    open(p('src/data/saga_region_maps.h'), 'w').write('\n'.join(out)+'\n')
    if len(sys.argv) > 1:
        k = 2; o = Image.new('RGB', (3*(240*k+8), -(-len(shots)//3)*(160*k+8)))
        for i, im in enumerate(shots): o.paste(Image.fromarray(im.astype('u1')).resize((240*k, 160*k), 0), (i % 3*(240*k+8), i//3*(160*k+8)))
        o.save(sys.argv[1])
if __name__ == '__main__': main()
