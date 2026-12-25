#!/usr/bin/env python3
"""Walks through every map on paper, with the rules of the engine, and reports what a player would run into.

walkaudit.py [--all] [NAME_PART ...]
What the untouched maps of the base project do too is not reported (--all shows it). Kinds:
  object  somebody outside the map, inside a wall, on water without swimming, on a door or on top of somebody else
  sign    a sign, a trigger or a hidden item that cannot be reached
  warp    a door that leads nowhere, does not open (the tile under it is no door) or puts the player inside a wall
  cut     two ways out of the same map that are not joined, even with Surf, Cut, Strength, Rock Smash and Waterfall
  surf    the same, but joined by water: right only where the story gives Surf before
  trap    ground that can be entered but not left
  join    a border between two maps that cannot be crossed, or that is not the same seen from both sides
  edge    an open side of a map without a neighbour: the player would walk against nothing"""
import collections, functools, json, os, re, sys
import numpy as np
HERE = os.path.abspath(os.path.join(os.path.dirname(__file__), '../..')); sys.path.insert(0, os.path.join(HERE, 'tools/saga')); sys.path.insert(0, os.path.join(HERE, 'tools/saga/art'))
from audit import Project, load
MB = {}; n = 0
for l in open(HERE+'/include/constants/metatile_behaviors.h'):
    m = re.match(r'\s*MB_(\w+)\s*(?:=\s*(\w+))?\s*,', l)
    if m: n = int(m[2], 0) if m[2] and m[2][0].isdigit() else n; MB[m[1]] = n; n += 1
ids = lambda *a: {v for k, v in MB.items() if any(re.fullmatch(p, k) for p in a)}
D = dict(S=(0, 1), N=(0, -1), W=(-1, 0), E=(1, 0)); BACK = dict(S='N', N='S', W='E', E='W'); FULL = dict(S='SOUTH', N='NORTH', W='WEST', E='EAST')
NOT = {}
for d, w in FULL.items():
    NOT[d] = {v for k, v in MB.items() if k.startswith('IMPASSABLE_') and re.search(w+r'(?![A-Z])|'+w+r'(?=EAST|WEST)' if w in ('NORTH', 'SOUTH') else w, k)}  # cannot be left towards d
JUMP = {MB['JUMP_'+w]: d for d, w in FULL.items()}
WATER = ids('POND_WATER', 'INTERIOR_DEEP_WATER', 'DEEP_WATER', 'WATERFALL', 'SOOTOPOLIS_DEEP_WATER', 'OCEAN_WATER', 'UNUSED_SOOTOPOLIS_DEEP_WATER.*', 'NO_SURFACING', 'SEAWEED.*', 'FAST_WATER', 'CYCLING_ROAD_WATER', '.*WARD_CURRENT')
DOOR = ids('ANIMATED_DOOR', 'PETALBURG_GYM_DOOR', 'WATER_DOOR'); STEP = DOOR | ids('NON_ANIMATED_DOOR', 'LADDER', '.*ESCALATOR', 'LAVARIDGE_GYM_.*WARP', 'AQUA_HIDEOUT_WARP', 'MT_PYRE_HOLE', 'MOSSDEEP_GYM_WARP', 'CABLE.*WARP', 'DEEP_SOUTH_WARP', '.*STAIR_WARP', 'BATTLE_PYRAMID_WARP', 'CRACKED_FLOOR_HOLE', 'SKY_PILLAR_CLOSED_DOOR', 'CLOSED_SOOTOPOLIS_DOOR', 'SECRET_BASE.*', 'TRICK_HOUSE.*', 'SHOAL_CAVE_ENTRANCE')
ARROW = {v: d for d, w in FULL.items() for v in ids(f'(WATER_)?{w}_ARROW_WARP')}
CLEAR = {'OBJ_EVENT_GFX_CUTTABLE_TREE', 'OBJ_EVENT_GFX_BREAKABLE_ROCK', 'OBJ_EVENT_GFX_PUSHABLE_BOULDER'}

class Place:
    def __init__(self, P, n):
        self.P, self.n = P, n; d = self.d = load(P.maps[n]); l = P.layouts[d['layout']]; self.id, self.col, self.el = P.blocks(d['layout']); self.h, self.w = self.id.shape
        v = P.view(l['primary_tileset'], l['secondary_tileset']); t = {k: v.attr(k)[0] for k in np.unique(self.id).tolist()}; self.beh = np.vectorize(t.get)(self.id)
        src = P.maps.get(d.get('shared_events_map') or ''); e = load(src) if src else d; self.obj, self.warps = e.get('object_events') or [], e.get('warp_events') or []; self.cues, self.signs = e.get('coord_events') or [], e.get('bg_events') or []
        self.joins = d.get('connections') or []; self.still = {(int(o['x']), int(o['y'])) for o in self.obj if self.fixed(o)}
    def fixed(self, o): return False
    inside = lambda s, x, y: 0 <= x < s.w and 0 <= y < s.h
    def step(self, x, y, z, d, surf):
        """Where a step towards d ends: a state, 'out' over the border, or None."""
        a, b = x+D[d][0], y+D[d][1]; here = self.beh[y, x]
        if here in NOT[d]: return None
        if not self.inside(a, b): return 'out'
        m = self.beh[b, a]
        if m in NOT[BACK[d]]: return None
        if m in JUMP:
            if JUMP[m] != d: return None
            a, b = a+D[d][0], b+D[d][1]
            return (a, b, int(self.el[b, a]) or z) if self.inside(a, b) and not self.col[b, a] else 'out' if not self.inside(a, b) else None
        if self.col[b, a]: return None
        e = int(self.el[b, a]); wet = m in WATER
        if wet and not surf: return None
        if e not in (0, 15) and z not in (0, 15) and e != z and not (surf and 1 in (e, z) and 3 in (e, z)): return None
        return a, b, z if e == 15 else e
    def flood(self, todo, surf):
        seen = set(todo); todo = list(todo); out = set()
        while todo:
            s = todo.pop()
            for d in D:
                t = self.step(*s, d, surf)
                if t == 'out': out.add((s[0], s[1], d))
                elif t and t not in seen: seen.add(t); todo.append(t)
        return seen, out
    def landing(self, w):
        """Where the player stands after coming in through a warp."""
        x, y = int(w['x']), int(w['y'])
        if not self.inside(x, y): return None
        m = self.beh[y, x]
        if m in DOOR or m in ids('NON_ANIMATED_DOOR') and self.col[y, x]: y += 1
        return (x, y, int(self.el[y, x])) if self.inside(x, y) and not (self.col[y, x] and m in DOOR) else None

class Walk:
    def __init__(self, root):
        self.P = Project(root); self.by = {}; self.places = {}
        for n in self.P.maps: self.by[re.search(r'"id": "(\w+)"', open(self.P.maps[n]).read())[1]] = n
    def place(self, n):
        if n not in self.places: self.places[n] = Place(self.P, n)
        return self.places[n]
    def over(self, p, x, y, d):
        """The cell of the neighbour beyond a border cell: (map, x, y), or None."""
        for c in p.joins:
            k = {'S': 'down', 'N': 'up', 'W': 'left', 'E': 'right'}[d]
            if c['direction'] != k or c['map'] not in self.by: continue
            q = self.place(self.by[c['map']]); o = int(c['offset']); a, b = (x-o, 0 if d == 'S' else q.h-1) if d in 'SN' else (0 if d == 'E' else q.w-1, y-o)
            if q.inside(a, b): return q, a, b
    def check(self, n):
        p = self.place(n); bad = []; say = lambda kind, *a: bad.append((kind, ' '.join(map(str, a)))); at = collections.defaultdict(list)
        for i, o in enumerate(p.obj):
            if o.get('type') == 'clone': continue
            x, y = int(o['x']), int(o['y']); g = o['graphics_id'][14:]
            if not p.inside(x, y): say('object', i, g, (x, y), 'outside'); continue
            m = p.beh[y, x]
            if p.col[y, x] and 'BERRY' not in g: say('object', i, g, (x, y), 'in a wall', p.id[y, x])
            if m in WATER and not re.search('SWIM|TUBER|TRUCK|KYOGRE|LAPRAS|SUBMARINE|SS_|BOAT|BALL|SPECIES|SEAGALLOP|INVISIBLE|VAR|WAILMER|SEALEO|SURF|SAILBOAT', g): say('object', i, g, (x, y), 'on water')
            at[x, y].append((i, g, o.get('flag', '0')))
            if any((int(w['x']), int(w['y'])) == (x, y) for w in p.warps): say('object', i, g, (x, y), 'on a door')
        for c, l in at.items():
            if len(l) > 1 and (sum(f in ('0', 0) for *_, f in l) > 1 or len({f for *_, f in l}) == 1): say('object', [i for i, *_ in l], c, 'one on top of the other')
        starts = []; exits = {}
        for i, w in enumerate(p.warps):
            x, y = int(w['x']), int(w['y']); to = w['dest_map']
            if not p.inside(x, y): say('warp', i, (x, y), 'outside'); continue
            m = p.beh[y, x]; works = m in STEP or m in ARROW or to in ('MAP_DYNAMIC',)
            if works and int(w['elevation']) not in (0, int(p.el[y, x])): say('warp', i, (x, y), 'never opens: elevation', w['elevation'], 'on ground of elevation', int(p.el[y, x]))
            alike = [i for i, v in enumerate(p.warps) if v['dest_map'] == to and abs(int(v['x'])-x)+abs(int(v['y'])-y) in (1, 2) and p.inside(int(v['x']), int(v['y'])) and (p.beh[int(v['y']), int(v['x'])] in STEP or p.beh[int(v['y']), int(v['x'])] in ARROW)]
            if not works and not alike: say('warp', i, (x, y), 'no door here: tile', p.id[y, x], 'behaviour', m, 'to', to)
            if to in self.by:
                q = self.place(self.by[to]); k = str(w['dest_warp_id'])
                if k.isdigit():
                    if int(k) >= len(q.warps): say('warp', i, (x, y), 'leads to a door that does not exist', to, k)
                    else:
                        l = q.landing(q.warps[int(k)])
                        if l is None or q.col[l[1], l[0]] and q.beh[l[1], l[0]] not in STEP and q.beh[l[1], l[0]] not in ARROW: say('warp', i, (x, y), 'puts the player in a wall of', to, l)
                        elif self.by.get(q.warps[int(k)]['dest_map']) != n and q.warps[int(k)]['dest_map'] != 'MAP_DYNAMIC' and works: say('warp', i, (x, y), 'does not come back:', to, k, 'goes to', q.warps[int(k)]['dest_map'])
            elif to != 'MAP_DYNAMIC': say('warp', i, (x, y), 'to a map that does not exist', to)
            l = p.landing(w)
            if l and works: starts.append((f'warp {i} {x},{y}', [l]))
        for c in p.joins:
            if c['direction'] in ('dive', 'emerge') or c['map'] not in self.by: continue
            d = dict(down='S', up='N', left='W', right='E')[c['direction']]; q = self.place(self.by[c['map']]); o = int(c['offset'])
            if not any(k['map'] == p.d['id'] and int(k['offset']) == -o and k['direction'] == dict(S='up', N='down', W='right', E='left')[d] for k in q.joins): say('join', c['direction'], c['map'], 'the neighbour does not agree')
            line = [(x, p.h-1 if d == 'S' else 0) for x in range(p.w)] if d in 'SN' else [(0 if d == 'W' else p.w-1, y) for y in range(p.h)]; ways, walls = [], []
            for x, y in line:
                t = self.over(p, x, y, d)
                if not t or t[0] is not q or p.col[y, x]: continue
                a, b = t[1:]; ok = not q.col[b, a] and p.beh[y, x] not in NOT[d] and q.beh[b, a] not in NOT[BACK[d]] and (p.beh[y, x] in WATER) == (q.beh[b, a] in WATER) and (int(p.el[y, x]) == int(q.el[b, a]) or {int(p.el[y, x]), int(q.el[b, a])} & {0, 15})
                (ways if ok else walls).append((x, y))
            if not ways: say('join', c['direction'], c['map'], 'cannot be crossed')
            elif all(p.beh[y, x] in WATER for x, y in ways): say('surf', c['direction'], c['map'], 'only by water')
            if walls and any(p.beh[y, x] not in WATER and q.beh[self.over(p, x, y, d)[2], self.over(p, x, y, d)[1]] not in WATER for x, y in walls): say('edge', c['direction'], c['map'], 'open here, wall there', len(walls), walls[:4])
            if ways: starts.append((c['direction'], [(x, y, int(p.el[y, x])) for x, y in ways]))
        f = {k: (p.flood(s, False), p.flood(s, True)) for k, s in starts}; reach = lambda a, b, i: any(s in f[a][i][0] for s in dict(starts)[b])
        if starts:
            group = [];  # ways out joined to each other
            for i, name in ((1, 'cut'), (0, 'surf')):
                left = [k for k, _ in starts]; sets = []
                while left:
                    k = left.pop(0); g = [k]+[b for b in left if reach(k, b, i) or reach(b, k, i)]; left = [b for b in left if b not in g]; sets.append(g)
                    for b in g:
                        if b != k and not (reach(k, b, i) and reach(b, k, i)) and i == 1: say('oneway', k, 'and', b)
                if len(sets) > 1 and sets != group: say(name, 'apart:', ' | '.join(', '.join(g[:4]) for g in sets[:5]))
                group = sets
            home = {s for _, l in starts for s in l}; seen = set().union(*(f[k][1][0] for k in f)); back = collections.defaultdict(set)
            for s in seen:
                for d in D:
                    t = p.step(*s, d, True)
                    if t and t != 'out': back[t].add(s)
            ok = set(home & seen); todo = list(ok)
            while todo:
                for s in back[todo.pop()]:
                    if s not in ok: ok.add(s); todo.append(s)
            lost = {s[:2] for s in seen-ok}-{s[:2] for s in ok}
            if lost: say('trap', len(lost), 'cells, as', sorted(lost)[:4])
            out = {(x, y, d) for k in f for x, y, d in f[k][1][1] if not self.over(p, x, y, d) and p.beh[y, x] not in ARROW and p.beh[y, x] not in WATER}
            if out and p.d['map_type'] not in ('MAP_TYPE_INDOOR', 'MAP_TYPE_NONE', 'MAP_TYPE_UNDERGROUND'): say('edge', 'open without a neighbour', len(out), sorted(out)[:4])
            near = lambda x, y: any(s[:2] == (x+a, y+b) for a, b in ((0, 0), (0, 1), (0, -1), (1, 0), (-1, 0), (0, 2), (2, 0), (-2, 0)) for s in cells.get((x+a, y+b), ())); cells = collections.defaultdict(list)
            for s in seen: cells[s[:2]].append(s)
            for i, s in enumerate(p.signs):
                if not near(int(s['x']), int(s['y'])) and s.get('type') != 'secret_base': say('sign', i, (s['x'], s['y']), s.get('script') or s.get('item'), 'out of reach')
            for i, o in enumerate(p.obj):
                if o.get('type') != 'clone' and not near(int(o['x']), int(o['y'])) and o.get('script') not in ('0x0', 'NULL', None): say('sign', 'object', i, o['graphics_id'][14:], (o['x'], o['y']), 'out of reach')
        return bad

def run(root, names):
    import multiprocessing; W = Walk(root); todo = [n for n in W.P.maps if not names or any(k in n for k in names)]
    global CHECK; CHECK = W.check
    with multiprocessing.get_context('fork').Pool(4) as pool: return dict(zip(todo, pool.map(_one, todo, 16)))
def _one(n): return CHECK(n)

def main():
    a = sys.argv[1:]; every = '--all' in a; a = [x for x in a if x != '--all']; from measure import measures, BASE_DIR
    new = run(HERE, a); old = {} if every else run(BASE_DIR, a); c = collections.Counter()
    for n, l in new.items():
        for k, t in l:
            if (k, t) not in old.get(n, ()): c[k] += 1; print(f'{k:7} {n:34} {t}')
    print('\n'+', '.join(f'{k} {v}' for k, v in c.most_common()), 'in', len(new), 'maps')
if __name__ == '__main__': main()
