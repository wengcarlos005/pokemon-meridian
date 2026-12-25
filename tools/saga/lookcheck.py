#!/usr/bin/env python3
"""Compares what the game draws with what every outdoor map of the saga should look like, cell by cell.

lookcheck.py list DIR > LIST        then: sweep ROM SYM 4 shots LIST
lookcheck.py check DIR              reports the cells that differ and writes DIR/<map>.png with both pictures side by side
Water and flowers move, and people cover the ground: those cells are left out."""
import collections, json, os, sys
import numpy as np
from PIL import Image
from walkaudit import Walk, HERE, WATER
from audit import draw
MINE = ('Johto_', 'Sinnoh_', 'Unova_', 'Kalos_', 'Alola_', 'Galar_', 'Paldea_', 'Hisui_', 'Orange_', 'PalletTown_Frlg', 'Route1_Frlg', 'ViridianCity_Frlg'); FLOWER = range(508, 512)

def main():
    W = Walk(HERE); mode, out = sys.argv[1:3]; G = json.load(open(HERE+'/data/maps/map_groups.json')); num = {n: (i, j) for i, g in enumerate(G['group_order']) for j, n in enumerate(G[g])}; total = collections.Counter()
    for n in W.P.maps:
        if not n.startswith(MINE): continue
        p = W.place(n)
        if p.d['map_type'] in ('MAP_TYPE_INDOOR', 'MAP_TYPE_UNDERGROUND'): continue
        spots = [(x, y) for y in range(4, p.h+4, 9) for x in range(7, p.w+7, 14)]; spots = sorted({(min(x, p.w-1), min(y, p.h-1)) for x, y in spots})
        if mode == 'list':
            for x, y in spots: print(*num[n], x, y, f'{out}/{n}_{x}_{y}.raw')
            continue
        l = W.P.layouts[p.d['layout']]; v = W.P.view(l['primary_tileset'], l['secondary_tileset']); want = draw(v, p.id).astype(int)
        moving = {k for k in np.unique(p.id).tolist() if int(v.attr(k)[0]) in WATER or any(int(e) & 1023 in FLOWER or 416 <= int(e) & 1023 < 508 for e in v.entry(k))}; skip = np.isin(p.id, list(moving))
        for o in p.obj: x, y = int(o['x']), int(o['y']); skip[max(y-3, 0):y+3, max(x-2, 0):x+3] = True
        worst = []
        for x, y in spots:
            f = f'{out}/{n}_{x}_{y}.raw'
            if not os.path.exists(f): continue
            got = np.fromfile(f, 'uint8').reshape(160, 240, 4)[:, :, :3].astype(int); left, top = x*16-112, y*16-72
            for b in range(max(0, -(-top//16)), min(p.h, (top+160)//16)):
                for a in range(max(0, -(-left//16)), min(p.w, (left+240)//16)):
                    if skip[b, a] or abs(a-x) < 2 and abs(b-y) < 3: continue
                    g = got[b*16-top:b*16-top+16, a*16-left:a*16-left+16]; w = want[b*16:b*16+16, a*16:a*16+16]; total['cells'] += 1
                    d = np.abs(g-w).max(axis=2) > 48
                    if d.sum() > 12: worst.append((int(d.sum()), a, b, int(p.id[b, a]), g, w))
        if worst:
            worst.sort(key=lambda t: -t[0]); c = collections.Counter(t[3] for t in worst); total['bad'] += len(worst); print(f'{n:24} {len(worst):4} cells differ; metatiles', dict(c.most_common(6)), 'as at', worst[0][1:3])
            o = Image.new('RGB', (min(len(worst), 24)*36, 72))
            for i, t in enumerate(worst[:24]): o.paste(Image.fromarray(t[4].astype('uint8')).resize((32, 32), 0), (i*36, 0)); o.paste(Image.fromarray(t[5].astype('uint8')).resize((32, 32), 0), (i*36, 36))
            o.save(f'{out}/{n}.png')
    if mode == 'check': print(dict(total))
if __name__ == '__main__': main()
