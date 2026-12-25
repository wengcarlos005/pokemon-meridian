#!/usr/bin/env python3
"""Pallet Town, Route 1 and Viridian City: the originals with small changes, drawn with the original metatiles only.
People, doors and scripts stay where the original scripts expect them.  usage: kanto.py   (always starts from the untouched originals)"""
import json, os, struct, subprocess
import numpy as np
from mapkit import ROOT, BASE
p = lambda *a: os.path.join(ROOT, *a)
def original(path): return subprocess.run(['git', '-C', ROOT, 'show', f'{BASE}:{path}'], capture_output=True, check=True).stdout
def blocks(name, w): return np.frombuffer(original(f'data/layouts/{name}/map.bin'), '<u2').reshape(-1, w).astype(int)

VIRIDIAN = blocks('ViridianCity_Frlg', 48); POND = VIRIDIAN[26:32, 11:17]; ROUTE = blocks('Route1_Frlg', 24); PALLET = blocks('PalletTown_Frlg', 24)
LAWN = 1 | 3 << 12
def pond(m, x, y, w, h):
    """Water with its banks; the last row is the grass below it."""
    for j in range(h):
        for i in range(w): m[y+j, x+i] = POND[0 if j == 0 else 5 if j == h-1 else 1, 0 if i == 0 else 5 if i == w-1 else 1]
def flowers(m, *cells):
    for x, y in cells: assert m[y, x] & 1023 in (1, 4, 8, 9, 16, 17), (x, y, m[y, x] & 1023); m[y, x] = m[y, x] & ~1023 | 4
def tree(m, x, y):
    """x, y: its middle, on the left. Only its tip can be walked behind."""
    assert x % 2 == 0; m[y-1, x:x+2] = m[y-1, x:x+2] & ~1023 | np.array([14, 15]); m[y, x:x+2] = np.array([30, 31]) | 1 << 10; m[y+1, x:x+2] = np.array([38, 39]) | 1 << 10

def draw():
    pond(ROUTE, 2, 6, 6, 4); tree(ROUTE, 2, 12); flowers(ROUTE, (4, 13), (5, 12), (6, 13), (12, 12), (17, 19), (19, 19), (7, 31), (16, 33))
    pond(VIRIDIAN, 34, 23, 4, 4); flowers(VIRIDIAN, (33, 23), (33, 25), (38, 24), (38, 26), (8, 20), (9, 21), (10, 20), (7, 21), (11, 21), (12, 20))
    flowers(PALLET, (4, 5), (13, 5), (7, 14), (9, 14), (3, 18), (5, 18), (12, 19), (14, 19), (16, 19))
    return dict(PalletTown_Frlg=PALLET, Route1_Frlg=ROUTE, ViridianCity_Frlg=VIRIDIAN)

def main():
    L = json.load(open(p('data/layouts/layouts.json'))); O = {l['id']: l for l in json.loads(original('data/layouts/layouts.json'))['layouts'] if l.get('id')}
    for name, m in draw().items():
        f = next(i for i, l in enumerate(L['layouts']) if l.get('blockdata_filepath') == f'data/layouts/{name}/map.bin'); L['layouts'][f] = O[L['layouts'][f]['id']]
        open(p(f'data/layouts/{name}/map.bin'), 'wb').write(m.astype('<u2').tobytes()); open(p(f'data/layouts/{name}/border.bin'), 'wb').write(original(f'data/layouts/{name}/border.bin'))
    json.dump(L, open(p('data/layouts/layouts.json'), 'w'), indent=2, ensure_ascii=False); open(p('data/layouts/layouts.json'), 'a').write('\n')
    for k in ('PalletTown_Frlg', 'Route1_Frlg', 'ViridianCity_Frlg', 'Route2_Frlg', 'Route21_North_Frlg'):
        f = f'data/maps/{k}/map.json'; d = json.load(open(p(f))); o = json.loads(original(f))
        for kind in ('object_events', 'warp_events', 'coord_events', 'bg_events'):
            assert len(d[kind]) == len(o[kind]), (k, kind)
            for a, b in zip(d[kind], o[kind]): a.update(x=b['x'], y=b['y'])
        json.dump(d, open(p(f), 'w'), indent=2, ensure_ascii=False); open(p(f), 'a').write('\n')
    H = json.load(open(p('src/data/heal_locations.json'))); O = {h['id']: h for h in json.loads(original('src/data/heal_locations.json'))['heal_locations']}
    for h in H['heal_locations']:
        if h['id'] in ('HEAL_LOCATION_PALLET_TOWN', 'HEAL_LOCATION_VIRIDIAN_CITY'): h.update({k: O[h['id']][k] for k in ('x', 'y')})
    json.dump(H, open(p('src/data/heal_locations.json'), 'w'), indent=2, ensure_ascii=False); open(p('src/data/heal_locations.json'), 'a').write('\n')

if __name__ == '__main__': main()
