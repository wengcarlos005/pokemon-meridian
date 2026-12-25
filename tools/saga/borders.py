#!/usr/bin/env python3
"""Chooses what every outdoor map of the saga shows beyond its edge, and measures the edges that do not match it.

The border of a layout is one block of 2x2 metatiles, so it is chosen from the sides the player can see and that
no other map continues: trees, sea or rock, whichever goes on with more of them. It is what the player sees next to
the cells that ContinueEdge() in src/fieldmap.c cannot continue by themselves. borders.py [--check]"""
import sys
import numpy as np
from walkaudit import Walk, HERE, WATER
MINE = ('Johto_', 'Sinnoh_', 'Unova_', 'Kalos_', 'Alola_', 'Galar_', 'Paldea_', 'Hisui_', 'Orange_')
SEA = {272, 273, 280, 281, 299, 459, 460, 464, 466, 467, 468, 473}
KINDS = {'trees': [28, 29, 20, 21], 'sea': [299]*4, 'rock': [113]*4}
TREES = {*range(20, 24), *range(28, 32), *range(36, 40), 14, 15}; ROCK = {*range(104, 108), *range(112, 116), *range(120, 124), 143, 130}

def seen_edge(W, n):
    """The cells of the edge that are visible from where the player can stand, without the sides that have a neighbour there."""
    p = W.place(n); see = np.zeros((p.h, p.w), bool)
    for y, x in np.argwhere(p.col == 0): see[max(0, y-5):y+6, max(0, x-7):x+8] = True
    beyond = {}
    for c in p.d.get('connections') or []:
        q = W.place(W.byconst[c['map']]); size = q.w if c['direction'] in ('up', 'down') else q.h; beyond.setdefault(c['direction'], []).append(range(c['offset'], c['offset']+size))
    out = []
    for y in range(p.h):
        for x in range(p.w):
            for side, on, k in (('up', y == 0, x), ('down', y == p.h-1, x), ('left', x == 0, y), ('right', x == p.w-1, y)):
                if on and see[y, x] and not any(k in r for r in beyond.get(side, [])): out.append((side, x, y))
    return p, out

def main():
    W = Walk(HERE); W.byconst = {}
    import json
    for n in W.P.maps: W.byconst[json.load(open(f'{HERE}/data/maps/{n}/map.json'))['id']] = n
    total = 0; LOOSE = {}
    for n in W.P.maps:
        if not n.startswith(MINE): continue
        p, edge = seen_edge(W, n)
        if p.d['map_type'] in ('MAP_TYPE_INDOOR', 'MAP_TYPE_UNDERGROUND'): continue
        l = W.P.layouts[p.d['layout']]; v = W.P.view(l['primary_tileset'], l['secondary_tileset'])
        kind = lambda i: 'sea' if int(v.attr(i)[0]) in WATER else 'trees' if i in TREES else 'rock' if i in ROCK else 'other'
        c = {k: 0 for k in (*KINDS, 'other')}; per = {}
        for side, x, y in edge: k = kind(int(p.id[y, x])); c[k] += 1; LOOSE.setdefault(int(p.id[y, x]), []).append((n, x, y)) if k == 'other' or k == 'sea' and int(p.id[y, x]) not in SEA else None; per.setdefault(side, {}).setdefault(k, 0); per[side][k] += 1
        best = max(KINDS, key=lambda k: c[k]); el = 1 << 12 if best == 'sea' else 0
        if '--check' not in sys.argv: open(f"{HERE}/{l['border_filepath']}", 'wb').write(np.array([i | 1 << 10 | el for i in KINDS[best]], '<u2').tobytes())
        bad = {s: {k: m for k, m in d.items() if k != best} for s, d in per.items()}; bad = {s: d for s, d in bad.items() if sum(d.values()) > 3}
        total += sum(sum(d.values()) for d in bad.values())
        if bad and '-v' in sys.argv: print(f'{n:22} {best:6}', bad)
    print(total, 'visible cells of an edge that the border alone would not continue')
    for i, w in sorted(LOOSE.items(), key=lambda t: -len(t[1])): print(i, len(w), len({a[0] for a in w}), w[0])
if __name__ == '__main__': main()
