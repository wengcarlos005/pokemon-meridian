#!/usr/bin/env python3
"""Kanto and Hoenn, reshaped: stretches of ground are replaced by stretches of other original maps that fit there.

reshape.py [NAME_PART ...]        always starts from the untouched originals, always gives the same maps

A change is kept only when
  - every metatile meets its new neighbours as somewhere in the original games;
  - doors, people, signs, items, triggers and what scripts touch keep their ground, trainers their view and scenes their floor;
  - from every door, border, person and sign the same places can be reached as before, on foot and by water, with and without
    those who block the way (so Cut, Strength, Surf and sleeping Pokemon still matter), and no way becomes much shorter;
  - nobody can get stuck, and the tall grass is about as much as it was."""
import collections, copy, functools, glob, json, os, re, sys, zlib
import numpy as np, time
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import dijkstra
from mapkit import ROOT
from measure import measures, BASE_DIR
sys.path.insert(0, os.path.join(ROOT, 'tools/saga'))
from walkaudit import Walk, MB, WATER, STEP, ARROW, JUMP, NOT, D, ids as kinds

OUT = os.path.join(ROOT, 'data/layouts')
GROUPS = ('gMapGroup_TownsAndRoutes', 'gMapGroup_TownsAndRoutes_Frlg')
MORE = ('PetalburgWoods', 'JaggedPass', 'ViridianForest_Frlg', 'SafariZone_Northwest', 'SafariZone_North', 'SafariZone_Southwest', 'SafariZone_South', 'SafariZone_Northeast', 'SafariZone_Southeast',
        'SafariZone_Center_Frlg', 'SafariZone_East_Frlg', 'SafariZone_North_Frlg', 'SafariZone_West_Frlg', 'ThreeIsland_BerryForest_Frlg', 'SixIsland_PatternBush_Frlg')
SKIP = {'PalletTown_Frlg', 'Route1_Frlg', 'ViridianCity_Frlg',      # drawn by hand, kanto.py
        'SaffronCity_Connection_Frlg', 'SootopolisCity',            # another picture of the city; one that changes with the story
        'Route130'}                                                 # its other layout is Mirage Island
GRASS = kinds('TALL_GRASS', 'LONG_GRASS', 'ASHGRASS', 'CYCLING_ROAD_PULL_DOWN_GRASS'); PLAIN = kinds('NORMAL', 'TALL_GRASS', 'LONG_GRASS', 'SHORT_GRASS', 'SAND', 'ASHGRASS', 'FOOTPRINTS', 'PUDDLE', 'POND_WATER', 'OCEAN_WATER', 'DEEP_WATER', 'INTERIOR_DEEP_WATER', 'SHALLOW_WATER', 'LONG_GRASS_SOUTH_EDGE', 'DEEP_SAND', 'MOUNTAIN_TOP') | set(JUMP)
DIVE = kinds('DEEP_WATER', 'INTERIOR_DEEP_WATER')

W = Walk(BASE_DIR); P = W.P
names = lambda: [n for g in GROUPS for n in json.load(open(os.path.join(ROOT, 'data/maps/map_groups.json')))[g] if n not in SKIP and not n.startswith('Underwater')]+list(MORE)

@functools.lru_cache(None)
def place(n): return W.place(n)
def layout(n): return P.layouts[place(n).d['layout']]
def frlg(n): return 'Frlg' in layout(n)['primary_tileset']

@functools.lru_cache(None)
def sources(kin):
    """Outdoor maps of the originals drawn with the same primary set."""
    G = json.load(open(BASE_DIR+'/data/maps/map_groups.json')); out = []
    for g in GROUPS:
        for n in G[g]:
            if frlg(n) == kin and place(n).id.size > 1 and not n.startswith('Underwater'): out.append(n)
    return out+[n for n in MORE if frlg(n) == kin]

def busy(p):
    """Cells of buildings and of what only makes sense where it is."""
    b = ~np.isin(p.beh, list(PLAIN)); todo = [(int(w['x']), int(w['y'])) for w in p.warps if p.inside(int(w['x']), int(w['y']))]
    for s in p.signs+p.warps:
        x, y = int(s['x']), int(s['y'])
        if p.inside(x, y): b[y, x] = True
    nm = 640 if 'Frlg' in P.layouts[p.d['layout']]['primary_tileset'] else 512; seen = set(todo)  # a building: walls of the secondary set joined to its door
    while todo:
        x, y = todo.pop(); b[y, x] = True
        for a, c in ((x+1, y), (x-1, y), (x, y+1), (x, y-1)):
            if p.inside(a, c) and (a, c) not in seen and p.id[c, a] >= nm and p.col[c, a]: seen.add((a, c)); todo.append((a, c))
    return b

@functools.lru_cache(None)
def pool(kin, second):
    """(maps side by side, which cells may be copied, which pairs of metatiles meet in the originals)"""
    nm = 640 if kin else 512; H = np.zeros((1024, 1024)); V = np.zeros((1024, 1024)); maps = []; bad = set()
    for n in sources(kin):
        p = place(n); own = layout(n)['secondary_tileset'] == second; b = busy(p); i = p.id; good = ~b & (own | (i < nm))
        for a, c, T in ((i[:, :-1], i[:, 1:], H), (i[:-1], i[1:], V)):
            k = own | ((a < nm) & (c < nm)); np.add.at(T, (a[k], c[k]), 1)
        maps.append((n, p, good))
    often = lambda T: (T > 0) & ((T >= .012*T.sum(0, keepdims=True)) | (T >= .012*T.sum(1, keepdims=True)) | (T > 5))  # a pair seen once among hundreds is a trick of that one place
    return maps, often(H), often(V)

SCRIPTS = None
def fixed(n, p=None):
    """(cells that stay as they are, cells that must stay open ground)"""
    global SCRIPTS
    p = p or place(n); keep = np.zeros(p.id.shape, bool); floor = np.zeros(p.id.shape, bool)
    def mark(m, x, y, r=0, ry=None):
        ry = r if ry is None else ry; m[max(0, y-ry):max(0, y+ry+1), max(0, x-r):max(0, x+r+1)] = True
    keep |= busy(p); keep[:2] = keep[-2:] = True; keep[:, :2] = keep[:, -2:] = True
    for e in p.obj+p.warps+p.cues+p.signs: mark(keep, int(e['x']), int(e['y']), 1)
    for e in p.warps: mark(keep, int(e['x']), int(e['y'])+1, 1)
    text = ''.join(open(f).read() for f in (f'{ROOT}/data/maps/{n}/scripts.inc', f'{BASE_DIR}/data/maps/{n}/scripts.inc') if os.path.exists(f))
    for a, b in re.findall(r'(?:setobjectxy(?:perm)? \w+,|setmetatile|opendoor|closedoor) (\d+), (\d+)', text): mark(keep, int(a), int(b), 1)
    if SCRIPTS is None: SCRIPTS = '\n'.join(open(f).read() for f in glob.glob(f'{ROOT}/data/**/*.inc', recursive=True) if 'layouts' not in f)
    for a, b in re.findall(r'(?:warp|setdynamicwarp|setescapewarp|setdivewarp|setholewarp)\w* '+p.d['id']+r', (\d+), (\d+)', SCRIPTS): mark(keep, int(a), int(b), 1)
    for h in json.load(open(f'{ROOT}/src/data/heal_locations.json'))['heal_locations']:
        if h.get('map') == p.d['id'] and not getattr(p, 'settled', False): mark(keep, int(h['x']), int(h['y']), 1, 2)
    for e in p.cues: mark(floor, int(e['x']), int(e['y']), 8, 6)
    moved = set(re.findall(r'applymovement (\w+),', text))
    for i, o in enumerate(p.obj, 1):
        x, y = int(o['x']), int(o['y'])
        if moved & {str(i), o.get('local_id')}: mark(floor, x, y, 7, 5)
        r = str(o.get('trainer_sight_or_berry_tree_id') or 0)
        if o.get('trainer_type', 'TRAINER_TYPE_NONE') != 'TRAINER_TYPE_NONE' and r.isdigit(): mark(floor, x, y, int(r), 0); mark(floor, x, y, 0, int(r))
    for c in p.joins:  # the border with a neighbour
        d = c['direction']
        if d in ('dive', 'emerge'): keep |= np.isin(p.beh, list(DIVE)); continue
        q = W.place(W.by[c['map']]) if c['map'] in W.by else None
        if q is None: continue
        o = int(c['offset']); s = slice(max(0, o-1), o+(q.w if d in ('up', 'down') else q.h)+1); keep[{'up': (0, s), 'down': (-1, s), 'left': (s, 0), 'right': (s, -1)}[d]] = True
    if n == 'Route119': keep |= np.isin(p.beh, list(WATER))  # Feebas counts the water from the top
    return keep, floor & (p.col == 0)

class Ways:
    """Who reaches whom."""
    def __init__(self, p):
        self.p = p; self.h, self.w = p.id.shape; wall = np.zeros(p.id.shape, bool); spots = set()
        for o in p.obj:
            x, y = int(o['x']), int(o['y'])
            if p.inside(x, y): wall[y, x] = True; spots |= {(x+a, y+b) for a, b in D.values()}
        for s in p.signs: spots |= {(int(s['x'])+a, int(s['y'])+b) for a, b in ((0, 0), (0, 1), (0, -1), (1, 0), (-1, 0))}
        for w in p.warps: spots |= {(int(w['x'])+a, int(w['y'])+b) for a, b in ((0, 0), (0, 1), (0, -1), (1, 0), (-1, 0))}
        for c in p.cues: spots.add((int(c['x']), int(c['y'])))
        self.wall = wall; ways = []; col = p.col
        for line in ([(x, 0) for x in range(self.w)], [(x, self.h-1) for x in range(self.w)], [(0, y) for y in range(self.h)], [(self.w-1, y) for y in range(self.h)]):  # one spot per opening of a border
            for i, (x, y) in enumerate(line):
                if not col[y, x] and (i == 0 or col[line[i-1][1], line[i-1][0]] or (p.beh[y, x] in WATER) != (p.beh[line[i-1][1], line[i-1][0]] in WATER)): ways.append((x, y))
        spots = sorted({(x, y) for x, y in spots if p.inside(x, y) and not col[y, x]})[:70]; self.ends = len(ways); self.spots = np.array([y*self.w+x for x, y in ways+spots], int).reshape(-1); self.first = self.look(p.id, p.col, p.el, p.beh)
    def graph(self, col, el, beh, surf, wall):
        h, w = self.h, self.w; N = h*w; at = np.arange(N).reshape(h, w); solid = col > 0; solid = solid | self.wall if wall else solid; wet = np.isin(beh, list(WATER)); A, B = [], []
        for d, (dx, dy) in D.items():
            ys, xs = slice(max(0, -dy), h-max(0, dy)), slice(max(0, -dx), w-max(0, dx)); yt, xt = slice(max(0, dy), h-max(0, -dy)), slice(max(0, dx), w-max(0, -dx))
            a, b = (ys, xs), (yt, xt); back = {'S': 'N', 'N': 'S', 'W': 'E', 'E': 'W'}[d]
            e, f = el[a], el[b]; ok = ~solid[a] & ~solid[b] & ~np.isin(beh[a], list(NOT[d])) & ~np.isin(beh[b], list(NOT[back])) & ((e == f) | np.isin(e, (0, 15)) | np.isin(f, (0, 15)) | (surf & (wet[a] ^ wet[b]))) & ~np.isin(beh[b], list(JUMP))
            if not surf: ok &= ~wet[b]
            A.append(at[a][ok]); B.append(at[b][ok])
            j = [m for m, k in JUMP.items() if k == d]
            for y, x in np.argwhere(np.isin(beh, j)).tolist():
                y0, x0, y1, x1 = y-dy, x-dx, y+dy, x+dx
                if 0 <= y0 < h and 0 <= x0 < w and 0 <= y1 < h and 0 <= x1 < w and not solid[y0, x0] and not solid[y1, x1]: A.append([at[y0, x0]]); B.append([at[y1, x1]])
        A, B = np.concatenate(A), np.concatenate(B); return csr_matrix((np.ones(len(A), 'int8'), (A, B)), (N, N))
    def look(self, ids, col, el, beh):
        out = []
        for surf in (False, True):
            for wall in (False, True): out.append(dijkstra(self.graph(col, el, beh, surf, wall), unweighted=True, indices=self.spots) if len(self.spots) else np.zeros((0, self.h*self.w)))
        return out
    def same(self, ids, col, el, beh):
        for k, (surf, wall) in enumerate(((True, False), (False, True), (False, False), (True, True))):
            a = self.first[surf*2+wall]; g = self.graph(col, el, beh, surf, wall); b = dijkstra(g, unweighted=True, indices=self.spots); s = self.spots; u, v = a[:, s], b[:, s]
            if (np.isfinite(u) != np.isfinite(v)).any(): return False
            f = np.isfinite(u) & (u > 12); e = f[:self.ends, :self.ends]
            if (v[:self.ends, :self.ends][e] < u[:self.ends, :self.ends][e]*.85).any() or (v[f] > u[f]*1.6+12).any(): return False
            if not k:
                seen = np.isfinite(b).any(0); back = np.isfinite(dijkstra(g.T, unweighted=True, indices=s, min_only=True)); was = np.isfinite(a).any(0)
                if (seen & ~back).any(): return False
                if seen.sum() < was.sum()*.72: return False
        return True

LAWN = {True: [1, 8, 9, 16, 17], False: [1]}
KINDS = ('object_events', 'warp_events', 'coord_events', 'bg_events')
def extra(n):
    """What the saga added to a map of the originals: the events after the original ones."""
    a, b = place(n).d, json.load(open(f'{ROOT}/data/maps/{n}/map.json')); return [(b.get(k) or [])[len(a.get(k) or []):] for k in KINDS]

@functools.lru_cache(None)
def tight(kin, second):
    """Pairs of metatiles that hardly ever stand apart: (left, right), (upper, lower)."""
    H, V = np.zeros((1024, 1024)), np.zeros((1024, 1024)); nm = 640 if kin else 512
    for s in sources(kin):
        i = place(s).id; own = layout(s)['secondary_tileset'] == second
        for a, b, T in ((i[:, :-1], i[:, 1:], H), (i[:-1], i[1:], V)): k = own | (a < nm) & (b < nm); np.add.at(T, (a[k], b[k]), 1)
    f = lambda T: (T >= .25*np.maximum(T.sum(1, keepdims=True), 1)) & (T >= .25*np.maximum(T.sum(0, keepdims=True), 1)) & (T > 0)
    usual, _, n, _ = stock(kin, second); part = (usual[:, 0] > 0) | rare(kin, second); part = part[:, None] & part[None]; return f(H) & part, f(V) & part  # the grain of a lawn is no object

@functools.lru_cache(None)
def rare(kin, second):
    """Metatiles seen a few times in each map that has them: parts of buildings, not of the ground or the woods."""
    n, m = np.zeros(1024), np.zeros(1024); nm = 640 if kin else 512
    for s in sources(kin):
        u, c = np.unique(place(s).id, return_counts=True); k = (u < nm) | (layout(s)['secondary_tileset'] == second); n[u[k]] += c[k]; m[u[k]] += 1
    return (n <= 14*np.maximum(m, 1)) & (n <= 400)

@functools.lru_cache(None)
def stock(kin, second):
    """(what each metatile usually is: collision, height and behaviour; how common it is; which ones may mend a gap)"""
    nm = 640 if kin else 512; seen = [collections.Counter() for _ in range(1024)]; b = np.zeros(1024, int)
    for s in sources(kin):
        p = place(s); own = layout(s)['secondary_tileset'] == second
        for i, c, e, m in zip(p.id.ravel().tolist(), p.col.ravel().tolist(), p.el.ravel().tolist(), p.beh.ravel().tolist()):
            if i < nm or own: seen[i][c, e] += 1; b[i] = m
    usual = np.array([c.most_common(1)[0][0] if c else (1, 0) for c in seen]); n = np.array([sum(c.values()) for c in seen]); return usual, b, n, (n > 0) & ~rare(kin, second) & np.isin(b, list(PLAIN))

def whole(hole, ids, firm, TH, TV):
    """Grows a hole until it cuts no tree, lamp or house in two; False when it would have to take something that stays."""
    todo = [tuple(c) for c in np.argwhere(hole).tolist()]; n = len(todo); h, w = ids.shape
    while todo:
        y, x = todo.pop()
        for v, u, t in ((y, x+1, 0), (y, x-1, 0), (y+1, x, 1), (y-1, x, 1)):
            if not (0 <= v < h and 0 <= u < w) or hole[v, u]: continue
            if (TV[ids[min(y, v), x], ids[max(y, v), x]] if t else TH[ids[y, min(x, u)], ids[y, max(x, u)]]):
                if firm[v, u]: return False
                hole[v, u] = True; todo.append((v, u)); n += 1
                if n > 420: return False
    return True

def mend(p, hole, like, kin, second, H, V, rng, grass=True, tries=3, also=None):
    """Fills the cells of hole so that every pair of neighbours is one of the originals. like: what each had better be, -1 for plain ground."""
    usual, b, n, may = stock(kin, second)
    if not grass: may = may & ~np.isin(b, list(GRASS))
    h, w = p.id.shape; cells = [tuple(c) for c in np.argwhere(hole).tolist()]; pop = n/n.max(); ground = np.where(may & (usual[:, 0] == 0) & ~np.isin(b, list(WATER)+list(JUMP)), pop, pop*.02)
    ways = ((0, 1, H), (0, -1, H.T), (1, 0, V), (-1, 0, V.T)); start = {}
    for y, x in cells:
        d = may.copy()
        if like[y, x] >= 0: d[like[y, x]] = True
        if also is not None and also[y, x] >= 0: d[also[y, x]] = True
        for dy, dx, T in ways:
            v, u = y+dy, x+dx
            if 0 <= v < h and 0 <= u < w and not hole[v, u]: d &= T[:, p.id[v, u]]
        if not d.any(): FAIL[tuple(int(p.id[y+dy, x+dx]) if not hole[y+dy, x+dx] else -1 for dy, dx, _ in ways)] += 1; return False
        start[y, x] = d
    def spread(dom, todo):
        while todo:
            y, x = todo.pop()
            for dy, dx, T in ways:
                k = (y+dy, x+dx)
                if k not in dom: continue
                a = T[dom[y, x]].any(0) & dom[k]
                if a.sum() < dom[k].sum():
                    if not a.any(): return False
                    dom[k] = a; todo.append(k)
        return True
    for _ in range(tries):
        dom = dict(start); left = set(cells); good = spread(dom, list(cells))
        if not good: return False
        while left and good:
            k = min(left, key=lambda k: (dom[k].sum(), k)); left.discard(k); c = np.flatnonzero(dom[k])
            while True:
                e = ground[c]**1.5+1e-9; q = like[k]
                if q >= 0: e = e*.05+np.where(c == q, 5., 0)
                if also is not None and also[k] >= 0: e = e+np.where(c == also[k], .6, 0)
                i = int(rng.choice(c, p=e/e.sum())); new = dict(dom); o = np.zeros(1024, bool); o[i] = True; new[k] = o
                if spread(new, [k]): dom = new; break
                c = c[c != i]
                if not len(c): good = False; break
        if good:
            for k in cells: i = int(np.flatnonzero(dom[k])[0]); p.id[k] = i; p.col[k], p.el[k] = usual[i]; p.beh[k] = b[i]
            return True
    return False

@functools.lru_cache(None)
def beside(kin, second):
    """What may stand beside a house: any ground whose edge, pixel by pixel, meets such a wall somewhere in the originals."""
    m = measures()[kin]; usual, b, n, may = stock(kin, second); l = next(layout(s) for s in sources(kin) if layout(s)['secondary_tileset'] == second); v = P.view(l['primary_tileset'], second); H, V = np.zeros((1024, 1024), bool), np.zeros((1024, 1024), bool)
    part = np.flatnonzero(rare(kin, second) & (n > 0)); ground = np.flatnonzero(may & (n > 20)); q = {i: m.quads(v, np.array([[i]])) for i in map(int, [*part, *ground])}; e = {i: [[m.edges(int(k)) for k in r] for r in z] for i, z in q.items() if (z >= 0).all()}
    for i in map(int, part):
        for g in map(int, ground):
            if i not in e or g not in e: continue
            A, G = e[i], e[g]
            H[i, g] = all((A[y][1][1], G[y][0][0]) in m.H for y in (0, 1)); H[g, i] = all((G[y][1][1], A[y][0][0]) in m.H for y in (0, 1))
            V[i, g] = all((A[1][x][3], G[0][x][2]) in m.V for x in (0, 1)); V[g, i] = all((G[1][x][3], A[0][x][2]) in m.V for x in (0, 1))
    return H, V

FAIL = collections.Counter()
WHY = collections.Counter()
TOWN = lambda n: n.replace('_Frlg', '').endswith(('City', 'Town', 'Island'))
STAY = {'LilycoveCity'}   # houses built into cliffs: they stay where they are
AGAIN = {'Route116': 3}   # maps whose first draw left something out of reach: another one

def landmarks(n):
    """Fountains, bicycles, boats, houses without a door: solid metatiles seen a few times only. A town keeps all it has."""
    p = place(n); r = rare(frlg(n), layout(n)['secondary_tileset']); c = np.bincount(p.id[p.col > 0], minlength=1024); return np.where(r, c, 0)

def settle(n):
    """The best of a few draws: the one that moves most houses without a seam the original did not have."""
    l = layout(n); m = measures()[frlg(n)]; v = P.view(l['primary_tileset'], l['secondary_tileset']); r = draw_(n, 1); best = (r[0], copy.copy(r[0]), []); best[1].obj, best[1].warps, best[1].cues, best[1].signs = ([dict(e) for e in a]+[dict(e) for e in b] for a, b in zip((r[0].obj, r[0].warps, r[0].cues, r[0].signs), extra(n)))
    if not TOWN(n) or n in STAY: return best
    base = len(m.seams(v, r[0].id)[0]); marks = landmarks(n); size = lambda r: sum(len(g) for g in r[2])+(r[1].id != r[0].id).mean(); t = time.time()
    for seed in range(1, 25):
        if seed > 1: r = draw_(n, seed)
        if r[2] and size(r) > size(best) and len(m.seams(v, r[1].id)[0]) <= base and np.maximum(marks-np.bincount(r[1].id[r[1].col > 0], minlength=1024), 0).sum() <= 2: best = r
        if time.time()-t > 30: break
    return best

def draw_(n, seed):
    """(the original, the same with houses moved, [(rectangle, dx, dy)]). A house goes with its door, sign and neighbours; what stood where
    it goes comes to its old place."""
    w0 = place(n); p = copy.copy(w0); p.id, p.col, p.el, p.beh = (z.astype(int).copy() for z in (w0.id, w0.col, w0.el, w0.beh)); more = extra(n)
    p.obj, p.warps, p.cues, p.signs = ([dict(e) for e in l]+[dict(e) for e in m] for l, m in zip((w0.obj, w0.warps, w0.cues, w0.signs), more)); moves = []; h, w = p.id.shape
    l = layout(n); kin = frlg(n); maps, H, V = pool(kin, l['secondary_tileset']); H, V = H.copy(), V.copy(); lawn = LAWN[kin]
    for T in (H, V): T[lawn] = T[lawn].any(0); T[:, lawn] = T[:, lawn].any(1)[:, None]
    if not TOWN(n) or n in STAY: return w0, p, moves
    h2, v2 = beside(kin, l['secondary_tileset']); H |= h2; V |= v2
    rng = np.random.default_rng(zlib.crc32(n.encode())+seed); nm = 640 if kin else 512; ext = {(int(e['x']), int(e['y'])) for m in more for e in m}; done = []
    text = open(f'{BASE_DIR}/data/maps/{n}/scripts.inc').read(); moved = set(re.findall(r'applymovement (\w+),', text)); points = {(int(a), int(b)) for a, b in re.findall(r'(?:setobjectxy(?:perm)? \w+,|setmetatile|opendoor|closedoor) (\d+), (\d+)', text)}
    for a, b in re.findall(r'(?:warp|setdynamicwarp|setescapewarp|setdivewarp|setholewarp)\w* '+p.d['id']+r', (\d+), (\d+)', '\n'.join(open(f).read() for f in glob.glob(f'{ROOT}/data/**/*.inc', recursive=True) if 'layouts' not in f)): points.add((int(a), int(b)))
    for i, o in enumerate(p.obj, 1):
        if moved & {str(i), o.get('local_id')}: points.add((int(o['x']), int(o['y'])))
    scene = np.zeros(p.id.shape, bool)
    for e in p.cues: x, y = int(e['x']), int(e['y']); scene[max(0, y-5):y+6, max(0, x-6):x+7] = True
    scene &= p.col == 0
    TH, TV = tight(kin, l['secondary_tileset']); special = rare(kin, l['secondary_tileset']); houses = []
    for q in p.warps:
        x, y = int(q['x']), int(q['y'])
        if not p.inside(x, y) or p.beh[y, x] not in STEP or any((x, y) in c for c in houses): continue
        c = {(x, y)}; todo = [(x, y)]; foot = y
        while todo:
            x, y = todo.pop()
            for a, b in ((x+1, y), (x-1, y), (x, y+1), (x, y-1)):
                if p.inside(a, b) and (a, b) not in c and b <= foot and special[p.id[b, a]] and (p.col[b, a] or b < foot-1) and (TH[p.id[y, min(x, a)], p.id[y, max(x, a)]] if b == y else TV[p.id[min(y, b), x], p.id[max(y, b), x]]): c.add((a, b)); todo.append((a, b))
        if len(c) < 5: continue
        houses.append(c)
    def links(o):
        """Which ends of the map and doors reach which events."""
        out = []; W_ = Ways(o); N = o.id.size; cells = [[(int(e['x'])+a, int(e['y'])+b) for a, b in ((0, 0), (0, 1), (0, -1), (1, 0), (-1, 0))] for e in o.warps+o.signs+o.obj]
        for a in W_.first: f = np.isfinite(a[:W_.ends]).reshape(W_.ends, h, w); out.append(np.array([[any(o.inside(x, y) and f[k, y, x] for x, y in c) for c in cells] for k in range(W_.ends)]))
        return np.array(out)
    base = links(p); evs = lambda: p.obj+p.warps+p.cues+p.signs
    moved_ = set()
    for k in rng.permutation(len(houses)):
        c = houses[k]; xs, ys = [a for a, _ in c], [b for _, b in c]
        for grow in ((1, 1, 1, 2), (1, 0, 1, 2), (0, 1, 0, 1), (0, 0, 0, 1)):
            x0, y0, x1, y1 = min(xs)-grow[0], min(ys)-grow[1], max(xs)+grow[2]+1, max(ys)+grow[3]+1; a, b = x1-x0, y1-y0; R = (slice(y0, y1), slice(x0, x1))
            if x0 < 1 or y0 < 0 or x1 > w-1 or y1 > h-1 or a > 18 or b > 14: WHY['size'] += 1; continue
            inside = lambda x, y, x0=x0, y0=y0: x0 <= x < x0+a and y0 <= y < y0+b
            if any(inside(*q) for q in points | ext): WHY['points'] += 1; continue
            keep = np.zeros(p.id.shape, bool)
            for e in evs(): t_ = int(any(e is v for v in p.warps)); keep[max(0, int(e['y'])):int(e['y'])+1+t_, max(0, int(e['x'])-t_):int(e['x'])+1+t_] |= not inside(int(e['x']), int(e['y']))
            for q in points | ext: keep[max(0, q[1]-1):q[1]+2, max(0, q[0]-1):q[0]+2] = True
            for o in houses:
                if o is not c:
                    for q in o: keep[q[1], q[0]] = True
            keep |= scene; solid = {(x-x0, y-y0) for x, y in c}|{(int(e['x'])-x0, int(e['y'])-y0) for e in p.signs+p.warps if inside(int(e['x']), int(e['y']))}
            spots = [(X, Y) for Y in range(2, h-2-b+1) for X in range(2, w-2-a+1) if abs(X-x0)+abs(Y-y0) >= 3]; ok = False
            for z in rng.permutation(len(spots))[:400]:
                X, Y = spots[z]; T = (slice(Y, Y+b), slice(X, X+a))
                if keep[T].any(): WHY['keep'] += 1; continue
                was = (p.beh[T] >= 0) & np.isin(p.beh[T], list(WATER))
                if was.mean() > .25: continue
                o = copy.copy(p); o.id, o.col, o.el, o.beh = (getattr(p, z).copy() for z in ('id', 'col', 'el', 'beh')); hole = np.zeros(p.id.shape, bool)
                for x, y in solid: hole[y0+y, x0+x] = True
                hole[max(y0, 2):y1, max(2, x0-1):x1+1] = True; e_ = int(z) % 3; hole[max(0, Y-1-e_):Y+b+1+e_, max(0, X-1-e_):X+a+1+e_] = True; hole &= ~keep; hole[:2] = hole[-2:] = False; hole[:, :2] = hole[:, -2:] = False
                firm = keep.copy(); firm[:2] = firm[-2:] = True; firm[:, :2] = firm[:, -2:] = True
                if not whole(hole, p.id, firm, TH, TV): WHY['cut'] += 1; continue
                for x, y in solid:
                    hole[Y+y, X+x] = False
                    for k_ in ('id', 'col', 'el', 'beh'): getattr(o, k_)[Y+y, X+x] = getattr(p, k_)[y0+y, x0+x]
                like = o.id.copy(); like[y0:y1, x0:x1] = np.where(hole[y0:y1, x0:x1], -1, like[y0:y1, x0:x1])
                also = np.full(p.id.shape, -1)
                for y in range(max(-1, -y0), min(b+1, h-y0)):
                    for x in range(max(-1, -x0), min(a+1, w-x0)):
                        if 0 <= Y+y < h and 0 <= X+x < w: also[Y+y, X+x] = p.id[y0+y, x0+x]
                if not mend(o, hole, like, kin, l['secondary_tileset'], H, V, rng, False, also=also): WHY['seam'] += 1; continue
                sh = lambda l: [dict(e, x=int(e['x'])+X-x0, y=int(e['y'])+Y-y0) if inside(int(e['x']), int(e['y'])) else dict(e) for e in l]
                o.obj, o.warps, o.cues, o.signs = map(sh, (p.obj, p.warps, p.cues, p.signs))
                if (links(o) != base).any(): WHY['ways'] += 1; continue
                ok = True; break
            if ok:
                p = o; moves.append([((x0, y0, a, b), X-x0, Y-y0)]); moved_.add(int(k)); houses[k] = {(x+X-x0, y+Y-y0) for x, y in c}; break
    def box(c): xs, ys = [x for x, _ in c], [y for _, y in c]; return min(xs), min(ys), max(xs)-min(xs)+1, max(ys)-min(ys)+1
    pairs = [(i, j) for i in range(len(houses)) for j in range(i)]; swapped = set()
    for z in rng.permutation(len(pairs)):  # houses of about the same size change places
        i, j = pairs[z]
        if {i, j} & swapped: continue
        B = [box(houses[i]), box(houses[j])]; near = [(x0-1, y0-1, a+2, b+3) for x0, y0, a, b in B]
        if abs(B[0][2]-B[1][2]) > 2 or abs(B[0][3]-B[1][3]) > 2: continue
        if B[0][2:] == B[1][2:] and (p.id[B[0][1]:B[0][1]+B[0][3], B[0][0]:B[0][0]+B[0][2]] == p.id[B[1][1]:B[1][1]+B[1][3], B[1][0]:B[1][0]+B[1][2]]).mean() > .8: continue  # nobody would see it
        def within(r, e): return r[0] <= int(e[0]) < r[0]+r[2] and r[1] <= int(e[1]) < r[1]+r[3]
        if any(within((x0, y0, a, b+1), q) for (x0, y0, a, b) in B for q in points | ext): WHY['swap points'] += 1; continue
        if any(within((x0, y0, a, b+1), (e['x'], e['y'])) for (x0, y0, a, b) in B for e in p.obj+p.cues): WHY['swap people'] += 1; continue
        done_ = False
        for shift in ((0, 0), (1, -1), (0, -1), (1, 0), (-1, 1), (0, 1), (-1, 0)):
            to = [(B[1][0]+shift[0], B[1][1]+B[1][3]-B[0][3]), (B[0][0]+shift[1], B[0][1]+B[0][3]-B[1][3])]
            if any(not (1 <= X and 0 <= Y and X+B[k][2] < w and Y+B[k][3] < h) for k, (X, Y) in enumerate(to)): continue
            firm = np.zeros(p.id.shape, bool); both = houses[i] | houses[j]
            for e in evs():
                if (int(e['x']), int(e['y'])) not in both and p.inside(int(e['x']), int(e['y'])): firm[int(e['y']), int(e['x'])] = True
            for o in houses:
                if not o & both:
                    for x, y in o: firm[y, x] = True
            o = copy.copy(p); o.id, o.col, o.el, o.beh = (getattr(p, k).copy() for k in ('id', 'col', 'el', 'beh')); hole = np.zeros(p.id.shape, bool); put = {}; also = np.full(p.id.shape, -1)
            for x, y in both: hole[y, x] = True
            for k, c in enumerate((houses[i], houses[j])):
                for x, y in c: put[x-B[k][0]+to[k][0], y-B[k][1]+to[k][1]] = (y, x)
                X, Y = to[k]; hole[max(0, Y-1):Y+B[k][3]+2, max(0, X-1):X+B[k][2]+1] = True; dx, dy = X-B[k][0], Y-B[k][1]
                for y in range(max(0, B[k][1]-1), min(h, B[k][1]+B[k][3]+2)):
                    for x in range(max(0, B[k][0]-1), min(w, B[k][0]+B[k][2]+1)):
                        if 0 <= y+dy < h and 0 <= x+dx < w: also[y+dy, x+dx] = p.id[y, x]
            if any(firm[y, x] for x, y in put): WHY['swap firm'] += 1; continue
            hole &= ~firm; edge = np.ones(p.id.shape, bool); edge[1:-1, 1:-1] = False
            if (hole & edge & (p.col == 0)).any() or not whole(hole, p.id, firm, TH, TV): WHY['swap cut'] += 1; continue
            for (x, y), (v, u) in put.items():
                hole[y, x] = False
                for k_ in ('id', 'col', 'el', 'beh'): getattr(o, k_)[y, x] = getattr(p, k_)[v, u]
            like = p.id.copy()
            for x, y in both: like[y, x] = -1
            if not mend(o, hole, like, kin, l['secondary_tileset'], H, V, rng, False, also=also): WHY['swap seam'] += 1; continue
            if (scene & (o.col > 0)).sum() > 6: WHY['swap scene'] += 1; continue
            group = [((B[k][0], B[k][1], B[k][2], B[k][3]+1), to[k][0]-B[k][0], to[k][1]-B[k][1]) for k in (0, 1)]
            def go(e):
                for r, dx, dy in group:
                    if within(r, (e['x'], e['y'])) and (int(e['x']), int(e['y'])) in both: return dict(e, x=int(e['x'])+dx, y=int(e['y'])+dy)
                return dict(e)
            if any(within(r, (e['x'], e['y'])) and (int(e['x']), int(e['y'])) not in both for r, *_ in group for e in evs()): WHY['swap sign'] += 1; break
            o.obj, o.warps, o.cues, o.signs = ([go(e) for e in q] for q in (p.obj, p.warps, p.cues, p.signs))
            if (links(o) != base).any(): WHY['swap ways'] += 1; continue
            done_ = True; break
        if done_:
            p = o; moves.append(group); swapped |= {i, j}; houses[i], houses[j] = ({(x-B[k][0]+to[k][0], y-B[k][1]+to[k][1]) for x, y in c} for k, c in enumerate((houses[i], houses[j])))
    p.settled = bool(moves); return w0, p, moves

def move_events(n, moves):
    f = f'{ROOT}/data/maps/{n}/map.json'; d = json.load(open(f)); o = place(n).d; old = {}
    def where(x, y):
        for group in moves:
            for (x0, y0, a, b), dx, dy in group:
                if x0 <= x < x0+a and y0 <= y < y0+b: x, y = x+dx, y+dy; break
        return x, y
    dump = lambda f, d: open(f, 'w').write(json.dumps(d, indent=2, ensure_ascii=False)+'\n'); was = json.dumps(d)
    for k in KINDS:
        for a, b in zip(d.get(k) or [], o.get(k) or []): a['x'], a['y'] = where(int(b['x']), int(b['y']))
    if json.dumps(d) != was: dump(f, d)
    f = f'{ROOT}/src/data/heal_locations.json'; d = json.load(open(f)); o = {h['id']: h for h in json.load(open(HEAL))['heal_locations']}; was = json.dumps(d)
    for h in d['heal_locations']:
        if h.get('map') == place(n).d['id'] and h['id'] in o: h['x'], h['y'] = where(int(o[h['id']]['x']), int(o[h['id']]['y']))
    if json.dumps(d) != was: dump(f, d)
HEAL = os.path.join(ROOT, 'tools/saga/.cache/heal_locations.json')
if not os.path.exists(HEAL): from mapkit import base as _b; open(HEAL, 'wb').write(_b('src/data/heal_locations.json'))

def kind(p_beh, col, ids): return np.where(np.isin(p_beh, list(GRASS)), 2, np.where(np.isin(p_beh, list(WATER)), 3, np.where(col > 0, 1, 0)))

def joined(i, r, hole, H, V):
    """The sides of a rectangle that touch cells that stay must fit as they are."""
    (ys, xs) = r; h, w = i.shape; f = ~hole
    for x, d in ((xs.start, -1), (xs.stop-1, 1)):
        if 0 <= x+d < w:
            k = f[ys, x+d]; a, b = (i[ys, x], i[ys, x+d]) if d > 0 else (i[ys, x+d], i[ys, x])
            if not H[a[k], b[k]].all(): return False
    for y, d in ((ys.start, -1), (ys.stop-1, 1)):
        if 0 <= y+d < h:
            k = f[y+d, xs]; a, b = (i[y, xs], i[y+d, xs]) if d > 0 else (i[y+d, xs], i[y, xs])
            if not V[a[k], b[k]].all(): return False
    return True

def reshape(n, goal=.42, tries=9000):
    was_, p, moves = settle(n); l = layout(n); kin = frlg(n); maps, H, V = pool(kin, l['secondary_tileset']); keep, floor = fixed(n, p); rng = np.random.default_rng(zlib.crc32(n.encode())+AGAIN.get(n, 0))
    if TOWN(n): keep |= (landmarks(n) > 0)[p.id] | np.isin(p.beh, list(WATER))
    v = P.view(l['primary_tileset'], l['secondary_tileset']); ids, col, el, beh = p.id.astype(int).copy(), p.col.astype(int).copy(), p.el.astype(int).copy(), p.beh.copy(); ways = Ways(p); h, w = ids.shape
    first = kind(beh, col, ids); grass = (first == 2).sum(); lines = lambda k: (k[1:] != k[:-1]).sum()+(k[:, 1:] != k[:, :-1]).sum(); most = lines(first)*1.12+6; used = {m: np.zeros(q.id.shape, 'int16') for m, q, _ in maps}; made = np.zeros(ids.shape, bool); m0 = measures()[kin]; free = ~keep; made_n = 0
    own = [t for t in maps if layout(t[0])['secondary_tileset'] == l['secondary_tileset']]
    sizes = [(16, 12), (12, 10), (10, 8), (8, 8), (12, 6), (6, 10), (6, 6), (4, 6), (6, 4), (4, 4)]
    for t in range(tries):
        if t % 50 == 0 and (kind(beh, col, ids) != first)[free].mean() > goal: break
        a, b = sizes[min(len(sizes)-1, int(t/tries*len(sizes)*.8+rng.integers(0, 4)))]; a, b = min(a, w), min(b, h); x, y = int(rng.integers(0, w-a+1)), int(rng.integers(0, h-b+1)); r = (slice(y, y+b), slice(x, x+a))
        if keep[r].any(): continue
        was = (kind(beh[r], col[r], ids[r]) != first[r]).mean()
        if t % 3 == 0 and t < tries*.8:  # something that does not fit by itself, with a seam of one cell mended around it
            pick = maps if rng.random() < .4 else own; s, q, good = pick[int(rng.integers(0, len(pick)))]; qh, qw = q.id.shape
            if qh <= b or qw <= a: continue
            Y, X = int(rng.integers(0, qh-b)), int(rng.integers(0, qw-a)); f = (slice(Y, Y+b), slice(X, X+a))
            if not good[f].all() or used[s][f].mean() > .5 or (q.col[f][floor[r]] > 0).any() or (np.isin(q.beh[f], list(JUMP)) & floor[r]).any(): continue
            k = kind(q.beh[f], q.col[f], q.id[f])
            if (k != first[r]).mean() < was+.12 or (not grass and (k == 2).any()) or len(np.unique(k)) < 2: continue
            o = copy.copy(p); o.id, o.col, o.el, o.beh = (z.copy() for z in (ids, col, el, beh)); hole = np.zeros(ids.shape, bool); hole[max(0, y-1):y+b+1, max(0, x-1):x+a+1] = True; hole[r] = False; hole &= ~keep; like = ids.copy()
            for z, g in zip((o.id, o.col, o.el, o.beh), (q.id, q.col, q.el, q.beh)): z[r] = g[f]
            if not joined(o.id, r, hole, H, V) or not mend(o, hole, like, kin, l['secondary_tileset'], H, V, rng, bool(grass), 1) or (floor & (o.col > 0)).any(): continue
            take = (o.id, o.col, o.el, o.beh); d = 1
        else: take = None
        best = None; order = maps if rng.random() < .5 else own
        for m in rng.permutation(len(order))[:14] if take is None else ():
            s, q, good = order[m]; qh, qw = q.id.shape
            if qh < b or qw < a: continue
            Y, X = qh-b+1, qw-a+1; ok = np.ones((Y, X), bool); i = q.id
            for j in range(b):  # the sides
                if x: ok &= H[ids[y+j, x-1]][i[j:j+Y, :X]]
                if x+a < w: ok &= H[:, ids[y+j, x+a]][i[j:j+Y, a-1:a-1+X]]
                if not ok.any(): break
            if not ok.any(): continue
            for k in range(a):
                if y: ok &= V[ids[y-1, x+k]][i[:Y, k:k+X]]
                if y+b < h: ok &= V[:, ids[y+b, x+k]][i[b-1:b-1+Y, k:k+X]]
                if not ok.any(): break
            if not ok.any(): continue
            c = np.argwhere(ok)
            for Y, X in c[rng.permutation(len(c))[:12]].tolist():
                f = (slice(Y, Y+b), slice(X, X+a))
                if not good[f].all() or used[s][f].mean() > .5: continue
                k = kind(q.beh[f], q.col[f], q.id[f]); o = kind(beh[r], col[r], ids[r]); d = (k != first[r]).mean()-was+.12*(q.id[f] != ids[r]).mean()+.2*len(np.unique(q.id[f]))/30-.3*used[s][f].mean()
                if (q.col[f][floor[r]] > 0).any() or (np.isin(q.beh[f], list(JUMP)) & floor[r]).any(): continue
                if (k == o).mean() > .93 and (q.id[f] == ids[r]).mean() > .7: continue
                if (k != first[r]).mean() < was+(.02 if t < tries*.7 else .06): continue
                if best is None or d > best[0]: best = (d, s, q, f)
        if take: N = list(take)
        elif best is None: continue
        else:
            d, s, q, f = best; N = [z.copy() for z in (ids, col, el, beh)]
            for z, o in zip(N, (q.id, q.col, q.el, q.beh)): z[r] = o[f]
        g = np.isin(N[3], list(GRASS)).sum()
        if not grass*.7-6 <= g <= (grass*1.35+14 if grass else 0) or lines(kind(N[3], N[1], N[0])) > most: continue
        # walkable cells that touch must be on the same level
        A = np.pad(N[1] == 0, 1); E = np.pad(N[2], 1); bump = 0
        for dy, dx in ((0, 1), (1, 0)):
            e, u = E[:-1, :-1], E[dy:h+1+dy, dx:w+1+dx]; bump += (A[:-1, :-1] & A[dy:h+1+dy, dx:w+1+dx] & (e != u) & ~np.isin(e, (0, 15)) & ~np.isin(u, (0, 15)) & ~(np.minimum(e, u) == 1)).sum()
        if t == 0 or not hasattr(ways, 'bump'):
            A0 = np.pad(col == 0, 1); E0 = np.pad(el, 1); ways.bump = sum((A0[:-1, :-1] & A0[dy:h+1+dy, dx:w+1+dx] & (E0[:-1, :-1] != E0[dy:h+1+dy, dx:w+1+dx]) & ~np.isin(E0[:-1, :-1], (0, 15)) & ~np.isin(E0[dy:h+1+dy, dx:w+1+dx], (0, 15)) & ~(np.minimum(E0[:-1, :-1], E0[dy:h+1+dy, dx:w+1+dx]) == 1)).sum() for dy, dx in ((0, 1), (1, 0)))
        if bump > ways.bump or not ways.same(*N): continue
        ids, col, el, beh = N; made[r] = True; used[s][f] += 1; made_n += 1
    last = kind(beh, col, ids); new = (last != kind(was_.beh, was_.col, was_.id)).mean(); return ids | col << 10 | el << 12, moves, dict(moves=len(moves), changed=float((ids != was_.id).mean()), shape=float(new), free=float(free.mean()), patches=made_n, seams=len(m0.seams(v, ids)[0])-len(m0.seams(v, was_.id)[0]))

def job(n):
    return (n, *reshape(n))
def main():
    import multiprocessing; todo = [n for n in names() if not sys.argv[1:] or any(a in n for a in sys.argv[1:])]; todo.sort(key=lambda n: -place(n).id.size); measures()
    for n in todo: assert frlg(n) in (True, False)
    live = {l['id']: l for l in json.load(open(ROOT+'/data/layouts/layouts.json'))['layouts'] if l.get('id')}
    with multiprocessing.get_context('fork').Pool(4) as pool_:
        for n, m, moves, r in pool_.imap_unordered(job, todo):
            l = live[place(n).d['layout']]; assert (l['height'], l['width']) == m.shape, n
            open(os.path.join(ROOT, l['blockdata_filepath']), 'wb').write(m.astype('<u2').tobytes()); move_events(n, moves); print('%-36s houses %d  changed %3d%%  shape %3d%%  free %3d%%  patches %2d  seams %+d' % (n, r['moves'], r['changed']*100, r['shape']*100, r['free']*100, r['patches'], r['seams']), flush=True)
if __name__ == '__main__': main()
