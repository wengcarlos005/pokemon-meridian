#!/usr/bin/env python3
"""Lists the borders and doors between maps for `sweep ... cross LIST`: crossings.py [NAME_PART ...] > LIST
Without names: every map of the saga, with the maps around them."""
import json, sys
from walkaudit import Walk, HERE, WATER, STEP, ARROW, D, load
KEY = dict(E=16, W=32, N=64, S=128); MINE = ('Johto_', 'Sinnoh_', 'Unova_', 'Kalos_', 'Alola_', 'Galar_', 'Paldea_', 'Hisui_', 'Orange_', 'PalletTown_Frlg', 'Route1_Frlg', 'ViridianCity_Frlg')

def main():
    names = sys.argv[1:] or MINE; W = Walk(HERE); G = json.load(open(HERE+'/data/maps/map_groups.json')); num = {n: (i, j) for i, g in enumerate(G['group_order']) for j, n in enumerate(G[g])}
    for n in W.P.maps:
        if not n.startswith(tuple(names)): continue
        p = W.place(n); full = {(int(o['x']), int(o['y'])) for o in p.obj if str(o.get('flag', '0')) == '0' and o.get('type') != 'clone'}
        for c in p.joins:
            if c['direction'] in ('dive', 'emerge'): continue
            d = dict(down='S', up='N', left='W', right='E')[c['direction']]; q = W.place(W.by[c['map']]); dx, dy = D[d]; ways = []
            for x, y in [(x, p.h-1 if d == 'S' else 0) for x in range(p.w)] if d in 'SN' else [(0 if d == 'W' else p.w-1, y) for y in range(p.h)]:
                t = W.over(p, x, y, d)
                if t and t[0] is q and not p.col[y, x] and not q.col[t[2], t[1]] and not {int(p.beh[y, x]), int(q.beh[t[2], t[1]])} & WATER and (x, y) not in full: ways.append((x, y, t[1], t[2]))
            if ways: x, y, a, b = ways[len(ways)//2]; print(*num[n], x, y, KEY[d], *num[q.n], a, b, 3, f'{n} {c["direction"]} {q.n}')
        for i, w in enumerate(p.warps):
            q = W.by.get(w['dest_map']); k = str(w['dest_warp_id'])
            if not q or not k.isdigit() or not p.inside(int(w['x']), int(w['y'])) or p.d['map_type'] in ('MAP_TYPE_INDOOR', 'MAP_TYPE_UNDERGROUND'): continue
            x, y = int(w['x']), int(w['y']); q = W.place(q); l = q.landing(q.warps[int(k)]); m = int(p.beh[y, x])
            if l is None or m not in STEP: continue
            print(*num[n], x, y+1, KEY['N'], *num[q.n], l[0], l[1], 1, f'{n} door {i} {q.n}')
if __name__ == '__main__': main()
