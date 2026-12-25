"""Routes made from the original outdoor maps of FireRed: a stretch of one, or two of them joined where they look alike, mirrored
or not, without their buildings, and with other woods, grass and flowers."""
import functools
import numpy as np
from original import source, borrow
from mapkit import Map, NP
import ground as G
from johto import JMap

# name: original map, window (left, top, right, bottom; right and bottom out), what to remove: (left, top, right, bottom, what grows there)
PIECES = {
 'r1': ('ROUTE1', (0, 0, 24, 40)), 'r2s': ('ROUTE2', (0, 53, 24, 80)), 'r6': ('ROUTE6', (0, 8, 24, 40), (17, 10, 23, 16, '.')), 'r5': ('ROUTE5', (12, 0, 36, 32), (20, 20, 26, 27, '.'), (29, 27, 34, 33, '.')),
 'r12': ('ROUTE12', (0, 26, 24, 80)), 'kindle': ('ONE_ISLAND_KINDLE_ROAD', (0, 60, 24, 118)), 'forest': ('VIRIDIAN_FOREST', (0, 11, 54, 62), (3, 11, 8, 13, '.')), 'r23a': ('ROUTE23', (0, 16, 24, 78), (2, 16, 22, 19, '.')), 'r23b': ('ROUTE23', (0, 118, 24, 152)),
 'r3': ('ROUTE3', (0, 0, 84, 20)), 'r4': ('ROUTE4', (47, 0, 108, 20)), 'r8': ('ROUTE8', (8, 0, 72, 20), (12, 2, 17, 6, '.'), (12, 1, 16, 2, 121)), 'r9': ('ROUTE9', (0, 0, 72, 20)), 'r11': ('ROUTE11', (0, 0, 57, 20), (4, 3, 10, 8, '.')), 'r15': ('ROUTE15', (17, 0, 72, 20), (19, 9, 20, 10, 177), (20, 9, 22, 10, '.'), (22, 9, 23, 10, 176)),
 'r7': ('ROUTE7', (0, 0, 24, 20), (14, 7, 24, 13, '.'), (5, 11, 11, 16, '.')), 'bond': ('THREE_ISLAND_BOND_BRIDGE', (12, 0, 84, 20), (12, 4, 15, 7, 'T')), 'r24': ('ROUTE24', (0, 0, 24, 40)), 'sevault': ('SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE', (0, 0, 24, 40)),
 'r13': ('ROUTE13', (0, 0, 72, 20)), 'r16': ('ROUTE16', (0, 0, 48, 20), (20, 2, 28, 15, '.'), (9, 2, 14, 7, '.')), 'r18': ('ROUTE18', (0, 0, 60, 20), (41, 6, 49, 11, 's')), 'r14': ('ROUTE14', (0, 0, 24, 60)),
 'safn': ('SAFARI_ZONE_NORTH_FRLG', (0, 0, 57, 40), (42, 5, 47, 9, '.')), 'safw': ('SAFARI_ZONE_WEST', (0, 0, 48, 36), (10, 2, 16, 7, '.'), (18, 15, 23, 19, '.')), 'safc': ('SAFARI_ZONE_CENTER', (0, 0, 51, 36), (28, 22, 33, 27, '.'), (22, 30, 30, 36, 's')),
 'ruin': ('SIX_ISLAND_RUIN_VALLEY', (0, 0, 48, 40)), 'brink': ('TWO_ISLAND_CAPE_BRINK', (0, 0, 24, 40), (10, 13, 17, 17, '.')), 'meadow': ('FIVE_ISLAND_MEADOW', (0, 0, 24, 40), (8, 17, 15, 22, '.'), (0, 6, 2, 10, '.')), 'safe': ('SAFARI_ZONE_EAST', (0, 0, 54, 35), (39, 11, 44, 16, '.')),
 'berry': ('THREE_ISLAND_BERRY_FOREST', (0, 0, 57, 47)), 'r25': ('ROUTE25', (0, 0, 72, 20), (48, 1, 55, 5, '.')), 'canyon': ('SEVEN_ISLAND_SEVAULT_CANYON', (0, 0, 24, 58)), 'r2n': ('ROUTE2', (10, 0, 24, 42), (10, 0, 12, 14, 'T'), (10, 14, 11, 15, '.'), (16, 39, 22, 42, '.')),
}
TREE = set(range(20, 24)) | set(range(28, 32)) | set(range(36, 40)) | {250, 251}; LEFT = {20, 22, 28, 30, 36, 38, 250}; TOP = set(range(28, 32)) | {250, 251}; MB_SWAP = {0x38: 0x39, 0x39: 0x38}
LEDGE = {0x3B: (0, 1), 0x38: (1, 0), 0x39: (-1, 0), 0x3A: (0, -1)}; WATER = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x19, 0x1A, 0x1B, 0x50, 0x51, 0x52, 0x53}; HOLES = {0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x71}

class Remix:
    """Cells of an original map: which metatile of which source, mirrored or not, and characters for what was redrawn."""
    def __init__(self, piece, flip=False):
        name, (x0, y0, x1, y1), *gone = PIECES[piece]; s = source(name); cut = np.s_[y0:y1, x0:x1]; self.n = s.id[cut].copy(); self.col = s.col[cut].copy(); self.el = s.el[cut].copy(); self.src = np.full(self.n.shape, name, object); self.new = np.full(self.n.shape, ' '); self.yard = np.zeros(self.n.shape, bool)
        if piece == 'r11':  # the road to the south, without the tops of the trees around the map
            for n, k in ((666, 217), (667, 217), (668, 218), (665, 216)): q = self.n == n; self.n[q] = k; self.src[q] = 'PALLET_TOWN'
        for a, b, c, d, what in gone:
            if isinstance(what, int): q = np.s_[b-y0:d-y0, a-x0:c-x0]; self.n[q] = what; self.src[q] = 'PALLET_TOWN'; self.col[q] = 1; self.el[q] = 0; continue  # an original shared metatile
            self.new[b-y0:d-y0, a-x0:c-x0] = what; self.yard[b-y0:d-y0, a-x0:c-x0] = what == '.'; self.col[b-y0:d-y0, a-x0:c-x0] = what == 'T'; self.el[b-y0:d-y0, a-x0:c-x0] = 0 if what == 'T' else 3
        self.flip = np.full(self.n.shape, flip)
        if flip:
            for k in ('n', 'col', 'el', 'src', 'new', 'yard'): setattr(self, k, getattr(self, k)[:, ::-1])
        self.shape_()
    def shape_(self): self.h, self.w = self.n.shape
    def cut(self, s):
        r = object.__new__(Remix)
        for k in ('n', 'col', 'el', 'src', 'new', 'flip', 'yard'): setattr(r, k, getattr(self, k)[s].copy())
        r.shape_(); return r
    def join(self, o, axis):
        r = object.__new__(Remix)
        for k in ('n', 'col', 'el', 'src', 'new', 'flip', 'yard'): setattr(r, k, np.concatenate([getattr(self, k), getattr(o, k)], axis))
        r.shape_(); return r
    def reach(self, start): return set(walk(self, start))
    def behaviour(self):
        out = np.zeros(self.n.shape, int); names, at = np.unique(self.src, return_inverse=True); at = at.reshape(self.n.shape)
        for i, name in enumerate(names): m = at == i; out[m] = habits(str(name))[self.n[m]]
        f = self.flip; a = out.copy(); out[(a == 0x38) & f] = 0x39; out[(a == 0x39) & f] = 0x38; out[self.new != ' '] = 0; out[self.new == ','] = 2; out[np.isin(self.new, ('s', 'z'))] = 0x21; out[self.new == 'w'] = 0x15; return out
    def chars(self):
        b = self.behaviour(); g = np.full(self.n.shape, '.'); g[self.col > 0] = '#'; g[np.isin(b, list(LEDGE))] = '^'; g[np.isin(b, list(WATER))] = 'w'; g[(b == 2) & (self.col == 0)] = ','; g[(b == 0x21) & (self.col == 0)] = 's'
        g[np.isin(self.n, list(TREE)) & (self.new == ' ') & (self.col > 0)] = 'T'; g[(self.n >= 104) & (self.n <= 125) & (self.new == ' ') & (self.col > 0)] = 'R'; m = self.new != ' '; g[m] = self.new[m]; return g

@functools.lru_cache(None)
def habits(name):
    """The behaviour of every metatile that the map uses."""
    s = source(name); a = [int(v) & 0x1FF for v in s.sets[0][3][:640]]; b = [int(v) & 0x1FF for v in s.sets[1][3]]; return np.array(a+[0]*(640-len(a))+b+[0]*(384-len(b)))

def walk(R, start, g=None, beh=None, ignore=False):
    """Cells within reach, minding ledges and heights. ignore: ledges can be climbed (with their cost), for looking for a way."""
    g = R.chars() if g is None else g; beh = R.behaviour() if beh is None else beh; h, w = R.h, R.w; seen = {start: None}; todo = [start]
    solid = np.isin(g, ('#', 'T', 'R', 'w', 'H'))
    for x, y in todo:
        for d in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            a, b = x+d[0], y+d[1]
            if not (0 <= a < w and 0 <= b < h): continue
            if beh[b, a] in LEDGE:
                if LEDGE[beh[b, a]] != d: continue
                a, b = a+d[0], b+d[1]
                if not (0 <= a < w and 0 <= b < h) or beh[b, a] in LEDGE: continue
            if (a, b) in seen or solid[b, a]: continue
            e, f = R.el[y, x], R.el[b, a]
            if e not in (0, 15) and f not in (0, 15) and e != f: continue
            seen[a, b] = (x, y); todo.append((a, b))
    return seen

def openings(R, side, g=None):
    """Runs of cells through which a side can be crossed."""
    g = R.chars() if g is None else g; line = dict(N=g[0], S=g[-1], W=g[:, 0], E=g[:, -1])[side]; out, run = [], []
    for i, c in enumerate(list(line)+['#']):
        if c in '#TRwH^': 
            if len(run) >= 2: out.append(run)
            run = []
        else: run.append(i)
    return out
def parity(R, side):
    """Where the trees of an edge start, so the neighbour's stand in line with them."""
    n = R.n; ok = (R.new == ' ') & np.isin(n, list(TREE)); k = np.s_[:4] if side in 'N' else np.s_[-4:]; v = [0, 0]
    if side in 'NS':
        for y, x in zip(*np.nonzero(ok[k])): v[(x+(int(n[k][y, x]) in LEFT) == x+1) == (not R.flip[k][y, x]) and x % 2 or (0 if ((int(n[k][y, x]) in LEFT) != R.flip[k][y, x]) else (x+1) % 2)] += 1
    else:
        q = np.s_[:, :4] if side == 'W' else np.s_[:, -4:]
        for y, x in zip(*np.nonzero(ok[q])): v[y % 2 if int(n[q][y, x]) in TOP else (y+1) % 2] += 1
    return 0 if v[0] >= v[1] else 1

def lines(R, axis):
    """Per line across the axis: a code for each cell, whether it is hard to redraw (cliffs, water, fences, ledges) and its half of a tree."""
    key = R.n*2+R.flip+(np.array([ord(c) for c in R.new.ravel()]).reshape(R.new.shape)-32)*4096; g = R.chars(); hard = np.isin(g, ('R', 'w', '#', '^')); n, f = R.n, R.flip
    left = np.isin(n, list(LEFT)) ^ f; top = np.isin(n, list(TOP)); tree = g == 'T'; side, end = (np.where(tree, left+1, 0), np.where(tree, top+1, 0)) if not axis else (np.where(tree, top+1, 0), np.where(tree, left+1, 0))
    return tuple(v.T if axis else v for v in (key, hard, side, end, np.isin(g, list(G.OPEN+'^'))))
def seams(A, B, axis, lo, hi):
    """Best places to pass from A to B: (difference, cells of A, first cell of B)."""
    if (A.h if axis else A.w) != (B.h if axis else B.w): return []
    (ka, ha, sa, ea, oa), (kb, hb, sb, eb, ob) = lines(A, axis), lines(B, axis); I, J = np.arange(6, len(ka)-1), np.arange(1, len(kb)-6)
    if not len(I) or not len(J): return []
    e = lambda x, y: x[I][:, None] == y[J][None]; same = (ka[I-1][:, None] == kb[J-1][None]) | e(ka, kb); any_ = ha[I-1][:, None] | hb[J][None]; p, q = sa[I-1][:, None], sb[J][None]
    cost = (any_ & ~same).sum(2)+4*((p > 0) & (q > 0) & (p != q)).sum(2)+4*(ea[I-1] == 2).sum(1)[:, None]+4*(eb[J] == 1).sum(1)[None]+30*((oa[I-1][:, None] & ob[J][None]).sum(2) < 3)
    size = I[:, None]+len(kb)-J[None]; cost = cost+999*((size < lo) | (size > hi) | (size % 2 > 0)); o = np.argsort(cost, None)[:40]; return [(int(cost.ravel()[k]), int(I[k//len(J)]), int(J[k % len(J)])) for k in o]
def heal(R, at, axis):
    """Redraws woods, sand and grass on both sides of a seam."""
    g = R.chars(); s = np.s_[:, max(at-3, 0):at+3] if axis else np.s_[max(at-3, 0):at+3]; c = G.classes(R)[s]; m = np.isin(g[s], ('T', '.', ',', 's')) & (R.new[s] == ' ') & (R.n[s] < 640); R.new[s] = np.where(m, np.where(np.isin(c, list(G.SETS)), c, g[s]), R.new[s]); return R

class Route:
    """A finished route for regions.py: a Remix with its ports, and the grid that places people."""
    pass
def fits(names, sides): return not (names[0].startswith('r23b') and 'N' not in sides)
def compose(names, sides, rng, limit=(36, 66), dead=False):
    """names: one piece, or two to join. A trailing ' mirrors the piece."""
    parts = [Remix(n.rstrip("'"), n.endswith("'")) for n in names]; last = parts[-1]
    if not fits(names, sides): raise ValueError('a gate without its way out')
    if names[-1].startswith('r12') and 'S' not in sides: s = np.s_[46:]; pier = np.isin(last.n[s], (755, 757, 764)); last.n[s][pier] = 299; last.col[s][pier] = 0; last.el[s][pier] = 1  # the jetty ends at the crossing
    options = [parts[0]] if len(parts) == 1 else []
    if len(parts) == 2:
        A, B = parts; axis = int(A.h == B.h and (A.w != B.w or bool(set(sides) & {'E', 'W'}))); best = [q for q in seams(A, B, axis, *limit) if q[0] <= 3][:10]
        for d, i, j in best: options.append((A.cut(np.s_[:, :i]) if axis else A.cut(np.s_[:i])).join(B.cut(np.s_[:, j:]) if axis else B.cut(np.s_[j:]), axis)); options[-1].seam = d; heal(options[-1], i, axis)
    why = 'no seam'
    for R in options:
        try: finish(R, sides, rng)
        except ValueError as e: why = str(e); continue
        old = (R.new == ' ') & np.isin(R.n, (2, 3)); R.new[old] = '.'; R.col[old] = 0; R.el[old] = 3; return R  # their signs spoke of other places
    raise ValueError(f'{names} {sides}: {why}')

def finish(R, sides, rng, stops=()):
    """stops: more cells every exit must lead to (the doors of a town)."""
    beh = R.behaviour(); hole = np.isin(beh, list(HOLES)); R.col[hole] = 1; runs = {}; g = R.chars(); ports = {}
    for s in sides: runs[s] = openings(R, s, g)
    for s in sides:
        if not runs[s]:
            carve(R, s, g, beh, [((v, 0) if t == 'N' else (v, R.h-1) if t == 'S' else (0, v) if t == 'W' else (R.w-1, v)) for t in sides for run in runs[t] for v in run]); beh = R.behaviour(); g = R.chars(); runs[s] = openings(R, s, g)
            if not runs[s]: raise ValueError(f'nothing opens to {s}')
    cell = lambda s, v: dict(N=(v, 0), S=(v, R.h-1), W=(0, v), E=(R.w-1, v))[s]; order = list(sides)
    # the openings that can be walked between
    first = None if order else ((0, 0), [], walk(R, stops[0], g, beh))  # an island: nothing but the sea around it
    for run in runs[order[0]] if order else ():
        far = walk(R, cell(order[0], run[len(run)//2]), g, beh); score = sum(any(cell(s, v) in far for r in runs[s] for v in r) for s in order[1:])
        if first is None or (score, len(run)) > first[0]: first = (score, len(run)), run, far
    if order: ports[order[0]] = first[1]
    if len(order) > 1 and first[0][0] < len(order)-1:  # climb some ledge or cut a way
        pass
    def deep(s, v):  # how far the way in goes straight on
        for d in range(8):
            if any({'N': (i, d), 'S': (i, R.h-1-d), 'W': (d, i), 'E': (R.w-1-d, i)}[s] not in first[2] for i in (v, v+1)): return d
        return 8
    for s in order[1:]:
        rs = [r for r in runs[s] if any(cell(s, v) in first[2] for v in r)] or runs[s]; ports[s] = max(rs, key=lambda r: (max(deep(s, v) for v in r[:-1]), len(r)))
    def choose(s, run):
        p = parity(R, s); c = [v for v in run[:-1] if v % 2 == p] or run[:-1]
        return min(c, key=lambda v: (-deep(s, v), abs(v+.5-(run[0]+run[-1])/2)))
    R.port = {s: choose(s, r) for s, r in ports.items()}
    ends = [cell(s, R.port[s]) for s in order]+list(stops)
    if len(ends) == 1: ends = ends*1
    for _ in range(12):
        near = {a: walk(R, a, g, beh) for a in ends}; bad = next(((a, b) for a in ends for b in ends if a != b and b not in near[a]), None)
        if not bad: break
        if not gap(R, *bad, g, beh): raise ValueError('no way between the exits')
        beh = R.behaviour(); g = R.chars()
    else: raise ValueError('too many ledges')
    road = set(); inner = g.copy()  # nobody strolls along the edge of the map
    for s in sides:
        L = R.w if s in 'NS' else R.h; line = [v for v in range(L) if not R.port[s] <= v <= R.port[s]+1]
        for d in (0, 1): inner[dict(N=(d, line), S=(R.h-1-d, line), W=(line, d), E=(line, R.w-1-d))[s]] = '#'
    for a in ends:
        prev = walk(R, a, inner, beh); prev = prev if all(e in prev for e in ends) else walk(R, a, g, beh)
        for b in ends:
            if a == b: continue
            c = b
            while c is not None: road.add(c); c = prev[c]
    close(R, sides, g, road); beh = R.behaviour(); g = R.chars(); far = walk(R, ends[0], g, beh)
    if any(e not in far for e in ends): raise ValueError('closing the edges closed the way')
    R.path = []
    for a, b in ([(ends[0], e) for e in ends[1:]] or [(ends[0], max(far, key=lambda c: abs(c[0]-ends[0][0])+abs(c[1]-ends[0][1])))]):
        prev = walk(R, a, g, beh); c = b; way = []
        while c is not None: way.append(c); c = prev[c]
        R.path += way[::-1]
    change(R, rng, set(R.path), g); R.walk = []; R.build, R.prop, R.dead = getattr(R, 'build', []), getattr(R, 'prop', []), getattr(R, 'dead', []); q = list(R.chars()[0])+list(R.chars()[-1])+list(R.chars()[:, 0])+list(R.chars()[:, -1]); R.fill = max('TRw', key=q.count); a = R.path[0]
    for p, c, n in zip(R.path, R.path[1:], R.path[2:]):  # straight stretches
        if (c[0]-p[0], c[1]-p[1]) != (n[0]-c[0], n[1]-c[1]): R.walk.append((a, c)); a = c
    R.walk.append((a, R.path[-1])); return R

def gap(R, a, b, g, beh):
    """Opens the ledges on the shortest way from a to b."""
    import heapq
    dist = {a: 0}; prev = {a: None}; q = [(0, a)]; solid = np.isin(g, ('#', 'T', 'R', 'w', 'H'))
    while q:
        d, (x, y) = heapq.heappop(q)
        if (x, y) == b: break
        if d > dist[x, y]: continue
        for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            c = x+i, y+j
            if not (0 <= c[0] < R.w and 0 <= c[1] < R.h) or solid[c[1], c[0]]: 
                if not (0 <= c[0] < R.w and 0 <= c[1] < R.h) or g[c[1], c[0]] != '^': continue
            e, f = R.el[y, x], R.el[c[1], c[0]]
            if g[c[1], c[0]] != '^' and e not in (0, 15) and f not in (0, 15) and e != f: continue
            k = d+1+(12 if g[c[1], c[0]] == '^' else 0)
            if k < dist.get(c, 1e9): dist[c] = k; prev[c] = (x, y); heapq.heappush(q, (k, c))
    if b not in prev: return False
    c = b; done = False
    while c is not None:
        x, y = c
        if g[y, x] == '^':
            k = beh[y, x]; done = True
            for i in ((-1, 0, 1) if k in (0x3B, 0x3A) else (0,)):
                if 0 <= x+i < R.w and beh[y, x+i] in LEDGE: R.new[y, x+i] = '.'; R.col[y, x+i] = 0; R.el[y, x+i] = 3
            if k == 0x3B:  # rounded ends where the ledge was cut
                if x-2 >= 0 and beh[y, x-2] == 0x3B and R.new[y, x-2] == ' ': R.new[y, x-2] = ')'
                if x+2 < R.w and beh[y, x+2] == 0x3B and R.new[y, x+2] == ' ': R.new[y, x+2] = '('
        c = prev[c]
    return done

def carve(R, side, g, beh, starts):
    """Opens a way through the woods of an edge that has none."""
    far = set()
    for c in starts:
        if c not in far: far |= set(walk(R, c, g, beh))
    if not far:
        free = [(x, y) for y in range(2, R.h-2) for x in range(2, R.w-2) if g[y, x] in G.OPEN]
        while free: 
            w = set(walk(R, free[len(free)//2], g, beh)); far = max(far, w, key=len); free = [c for c in free if c not in w]
            if len(far) > R.w*R.h/5: break
    L = R.w if side in 'NS' else R.h; at = lambda v, d: dict(N=(v, d), S=(v, R.h-1-d), W=(d, v), E=(R.w-1-d, v))[side]; best = None
    for v in range(parity(R, side)+2, L-3, 2):
        for d in range(1, 16):
            a, b = at(v, d), at(v+1, d); q = [g[y, x] for x, y in (a, b)]
            if a in far and b in far: break
            if any(c == 'R' or c == 'w' and side not in getattr(R, 'boards', '') or c in '#H' and d > 0 and R.n[a[1], a[0]] >= 640 for c in q): d = 99; break
        else: continue
        if d == 99 or g[at(v, 0)[1], at(v, 0)[0]] not in 'T.w': continue
        k = d*3+abs(v-L/2)/4
        if best is None or k < best[0]: best = k, v, d
    if best is None: raise ValueError(f'no way out to {side}')
    _, v, d = best; d += d % 2
    for k in range(d):
        for i in (0, 1): x, y = at(v+i, k); R.new[y, x] = '=' if g[y, x] == 'w' else R.new[y, x] if g[y, x] != 'T' and k else '.'; R.col[y, x] = 0; R.el[y, x] = 3
    for k in range(d+2):
        for i in (-2, -1, 2, 3):
            x, y = at(v+i, k)
            if 0 <= x < R.w and 0 <= y < R.h and g[y, x] == 'T': R.new[y, x] = 'T'
    for i in (0, 1):  # the row beyond the cut
        for k in (d, d+1):
            x, y = at(v+i, k)
            if g[y, x] == 'T': R.new[y, x] = 'T'

def close(R, sides, g, road=()):
    """Trees along the edges that lead nowhere, and beside the exits that are too wide."""
    for s in 'NSWE':
        L = R.w if s in 'NS' else R.h; keep = set()
        if s in sides: v = R.port[s]; keep = set(range(v-1, v+3))
        stub(R, s, keep, road)
        p = parity(R, s); 
        for v in range(p, L-1, 2):
            if {v, v+1} & keep: continue
            box = dict(N=np.s_[0:2, v:v+2], S=np.s_[R.h-2:R.h, v:v+2], W=np.s_[v:v+2, 0:2], E=np.s_[v:v+2, R.w-2:R.w])[s]; line = dict(N=np.s_[0, v:v+2], S=np.s_[-1, v:v+2], W=np.s_[v:v+2, 0], E=np.s_[v:v+2, -1])[s]
            if np.isin(g[line], ('#', 'T', 'R', 'w', 'H')).all(): continue
            hit = lambda q: any((x, y) in road for y in range(*q[0].indices(R.h)) for x in range(*q[1].indices(R.w))) if isinstance(q[0], slice) and isinstance(q[1], slice) else False
            thin = dict(N=(slice(0, 1), slice(v, v+2)), S=(slice(R.h-1, R.h), slice(v, v+2)), W=(slice(v, v+2), slice(0, 1)), E=(slice(v, v+2), slice(R.w-1, R.w)))[s]
            if hit(thin): continue
            q = np.s_[max(v-2, 0):v+4]; shore = g[dict(N=(0, q), S=(-1, q), W=(q, 0), E=(q, -1))[s]]
            beach = np.isin(G.classes(R)[line], ('s', 'z')).any() and (shore == 'w').any()
            if beach: continue  # the neighbour's woods end the beach
            if (shore == 'w').any() and getattr(R, 'town', 0): R.col[line] = 1; R.el[line] = 0; continue
            if np.isin(g[box], list(G.OPEN+'^#')).all() and not hit(box): R.new[box] = 'T'; R.col[box] = 1; R.el[box] = 0
            elif not (g[line] == 'H').any(): R.new[line] = 'B'; R.col[line] = 1; R.el[line] = 0

def stub(R, s, keep, road):
    """A road that leads to an edge without an exit goes no further than the last crossing."""
    c = G.classes(R); at = lambda v, d: dict(N=(d, v), S=(R.h-1-d, v), W=(v, d), E=(v, R.w-1-d))[s]; L, D = (R.w, R.h) if s in 'NS' else (R.h, R.w); v = 0
    while v < L:
        if c[at(v, 0)] not in 'szdok': v += 1; continue
        e = v
        while e < L and c[at(e, 0)] in 'szdok': e += 1
        built = any(0 <= i < L and R.new[at(i, 0)] == ' ' and R.n[at(i, 0)] >= NP for i in (v-1, e))
        if not built and not set(range(v, e)) & keep and e-v <= 6:
            for d in range(D//2):
                if any(c[at(i, d)] not in 'szdok' for i in range(v, e)) or v and c[at(v-1, d)] in 'szdokw' or e < L and c[at(e, d)] in 'szdokw' or any(at(i, d)[::-1] in road for i in range(v, e)): break
                for i in range(v, e): y, x = at(i, d); R.new[y, x] = '.'; R.col[y, x] = 0; R.el[y, x] = 3
        v = e

def change(R, rng, path, g):
    """Small changes away from the road: tufts of tall grass, flowers, a tree or two."""
    near = {(x+a, y+b) for x, y in path for a in (-1, 0, 1, 2) for b in (-1, 0, 1, 2)}; plain = (R.new == ' ') & (R.col == 0) & np.isin(R.n, (1, 8, 9, 16, 17)) & (R.src != ''); area = R.w*R.h/900
    ys, xs = np.nonzero(R.yard & (R.new == '.'))
    if len(ys):  # where a building stood: a garden
        for y in range(ys.min(), ys.max(), 2):
            for x in range(xs.min(), xs.max(), 2):
                s = np.s_[y:y+2, x:x+2]
                if not (R.yard[s] & (R.new[s] == '.')).all(): continue
                if (x//2+y//2) % 2 and rng.random() < .75 and not any((a, b) in near for a in (x, x+1) for b in (y, y+1)): R.new[s] = 'T'; R.col[s] = 1; R.el[s] = 0
                else: R.new[y+rng.integers(2), x+rng.integers(2)] = 'f'
    for _ in range(int(60*area)):
        kind = rng.choice(list('fffT' if getattr(R, 'town', 0) else ',,ffT')); w, h = {',': (int(rng.integers(3, 7)), int(rng.integers(2, 5))), 'f': (int(rng.integers(3, 6)), 2), 'T': (2, 2)}[kind]; x, y = int(rng.integers(2, R.w-w-2)), int(rng.integers(2, R.h-h-2)); s = np.s_[y:y+h, x:x+w]
        if not plain[y-1:y+h+1, x-1:x+w+1].all() or (kind == 'T' and any((a, b) in near for a in range(x-1, x+3) for b in range(y-1, y+3))): continue
        if rng.random() > .5: continue
        if kind == 'f':
            for b in range(y, y+h):
                for a in range(x, x+w):
                    if (a+b) % 2 == 0: R.new[b, a] = 'f'
        else: R.new[s] = kind
        if kind == 'T': R.col[s] = 1; R.el[s] = 0
        plain[s] = False

def rows_(R):
    """What each cell is for those drawn anew beside it."""
    g = R.chars(); c = G.classes(R); under = getattr(R, 'under', None)
    if under is not None: g = np.where(g == 'H', under, g); c = np.where((c == ' ') & np.isin(under, list(G.SETS)+list(G.SAFFRON)), under, c)
    g = np.where(np.isin(g, ('R', '#', '(', ')', 'H', '^')), '.', g); g[c != ' '] = c[c != ' ']; g[(c == ' ') & np.isin(g, ('s',))] = '.'; return [''.join(r) for r in g]

class RMap(Map):
    """A Remix drawn in a tileset. Same interface as world.WMap."""
    def __init__(self, ts, R, seed, exact=False):
        """exact: with every colour of the original, for measuring; a finished map has to share its colours."""
        self.exact = exact; self.R = R; self.w, self.h = R.w, R.h; self.grid = R.chars(); self.port = R.port; self.walk = R.walk; self.road = {(x+a, y+b) for x, y in R.path for a in (0, 1) for b in (0, 1)}; self.build, self.doors, self.plan = [], {}, R; self.col, self.el = R.col.copy(), R.el.copy(); self.id = np.zeros_like(R.n); self.beh = R.behaviour(); self.ts = ts; self.seed = seed
        self.rows = rows_(R)
        if not exact: self.fill(ts, edge=True)
    def refresh(self):
        R = self.R; self.grid = R.chars(); self.col, self.el = R.col.copy(), R.el.copy(); self.beh = R.behaviour(); self.rows = rows_(R)
    def fill(self, ts, edge=False):
        """edge: only what the neighbours see."""
        mix = getattr(self.R, 'mix', {}); tips = getattr(self.R, 'tip', None)
        m = Map.__new__(Map); m.ts, m.rows, m.w, m.h, m.seed = ts, self.rows, self.w, self.h, self.seed; m.cells = np.array([list(r) for r in self.rows]); R = self.R; m.part = getattr(R, 'part', {}); cache = {}; plain = frozenset() if self.exact else self.plain()
        for y in range(self.h):
            for x in range(self.w):
                near = any((s == 'N' and y < 8 or s == 'S' and y >= self.h-8 or s == 'W' and x < 9 or s == 'E' and x >= self.w-9) for s in R.port)
                if edge and not near: continue
                if self.exact: near = False
                c = R.new[y, x]
                if (y, x) in mix:
                    q, f = mix[y, x]; n = ts.add([ts.pmeta[i][k] for k, i in enumerate(q)]+[ts.pmeta[i][4+k] for k, i in enumerate(q)], {'sand': 0x21}.get(f, ts.pattr[q[3]]))
                elif c == ' ':
                    k = R.src[y, x], int(R.n[y, x]), bool(R.flip[y, x]), bool(edge or near) or bool(plain & hues(R.src[y, x], int(R.n[y, x])))
                    if k not in cache: cache[k] = copy_(ts, *k)
                    n = cache[k]
                else: n = redraw(m, ts, x, y, self.rows[y][x] if c == 'H' else c, edge or near or bool(plain & hues('SAFFRON_CITY', 745)))
                if tips is not None and tips[y, x] or tips is None and c != 'T' and y+1 < self.h and R.new[y+1, x] == 'T':  # the tip of a new tree
                    tip = ts.pmeta[14 if (tips[y, x] == 1 if tips is not None else m.left(x, y+1)) else 15][4:]; e, a = ts.entry(n); low = [v if t and v and ts.opaque(v) else b for b, v, t in zip(e[:4], e[4:], tip)]; n = ts.add(low+[t or v for t, v in zip(tip, e[4:])], a & ~0x60000000)
                self.id[y, x] = n
    def plain(self):
        """The extra palettes that the neighbours see too: what uses them is drawn with the shared colours in the whole map."""
        R = self.R; out = set(); h, w = R.h, R.w
        for s in R.port:
            q = dict(N=np.s_[:8], S=np.s_[-8:], W=np.s_[:, :9], E=np.s_[:, -9:])[s]
            for n, src, c in {(int(n), src, c) for n, src, c in zip(R.n[q].ravel(), R.src[q].ravel(), R.new[q].ravel())}:
                if c == ' ' and n >= NP: out |= hues(src, n)
                elif c in G.SAFFRON: out |= hues('SAFFRON_CITY', 745)
        return out
    def finish(self, ts):
        self.ts = ts; self.fill(ts)
        low = self.id.copy(); self.id[:] = -1
        for b in self.plan.build+[(*b, None) for b in self.plan.prop]: JMap.place(self, *b)
        self.id = np.where(self.id < 0, low, self.id)
    def ground(self, x, y):
        """What the building with its door at x, y stands on, when it is not grass."""
        c = getattr(self.R, 'under', np.full((1, 1), '.')); c = str(c[y-1, x]) if c.size > 1 else '.'
        return () if c == '.' else (c, 277 if c == 'z' else copy_(self.ts, 'SAFFRON_CITY', dict(p=745, q=748)[c], False))
    def reach(self, start, water=False):
        g = np.where(self.col > 0, '#', np.where(self.grid == 'w', 'w', '.')); g[self.grid == '^'] = '^'; return set(walk(self.R, start, g, self.beh))

def redraw(m, ts, x, y, c, edge=False):
    if c == 'T':
        left = m.left(x, y); low = (y-m.origin(x, y)) % 2; nb = m.at(x-1 if left else x+1, y) == 'T'
        if low: return ((20, 21) if nb else (22, 23))[not left] if m.at(x, y+1) == 'T' and y+1 < m.h else ((36, 37) if nb else (38, 39))[not left]
        return ((28, 29) if nb else (30, 31))[not left]
    if c == '=': return (445 if m.at(x, y-1) == 'w' else 453)+(0 if m.at(x-1, y) == 'w' else 2 if m.at(x+1, y) == 'w' else 1)
    if c == 'w' and m.at(x, y-1) == '=': return 461 if m.at(x-1, y-1) == 'w' else 463 if m.at(x+1, y-1) == 'w' else 462
    if c in G.SETS or c in G.SAFFRON:
        q = [G.pick(c, k, i) for i, k in enumerate(m.part.get((y, x)) or G.quarters(m.cells, y, x, c))]
        if c in G.SAFFRON: q = [copy_(ts, 'SAFFRON_CITY', n, False, edge) for n in q]
        if len(set(q)) == 1: return q[0]
        e = [ts.entry(n)[0] for n in q]; return ts.add([e[i][i] for i in range(4)]+[e[i][4+i] for i in range(4)], G.ATTR.get(c, 0))
    if c == 'w': e = [ts.entry(n)[0] for n in [{(1, 1): (290, 292), (1, 0): (291, 291), (0, 1): (298, 300), (0, 0): (299, 299)}[int(i < 2 and m.at(x, y-1) not in 'w='), int(m.at(x+(-1, 1)[i % 2], y) not in 'w=')][i % 2] for i in range(4)]]; return ts.add([e[i][i] for i in range(4)]+[e[i][4+i] for i in range(4)], ts.pattr[299])
    if c == '.' and y and m.at(x, y-1) == 'w': return 306 if m.at(x-1, y) == 'w' else 308 if m.at(x+1, y) == 'w' else 307
    return {',': 13, 'f': 4, 'B': 5, '(': 176, ')': 177}.get(c) or (1, 1, 1, 8, 9, 17, 16)[(x*7919+y*104729+(x*y+m.seed)*31+(x ^ y)*17) % 97 % 7]  # by its place, so that it is the same in every pass

@functools.lru_cache(None)
def hues(name, n):
    """The extra palettes a metatile uses."""
    if n < NP: return frozenset()
    s = source(name); return frozenset(tuple(map(tuple, s.palette(p))) for t, p, *_ in s.art(n)[0] if t.any() and p > 6)

@functools.lru_cache(None)
def shared_():
    s = source('PALLET_TOWN'); return [np.array(s.palette(p), float) for p in range(7)]
def recolour(t, pal):
    """(difference, palette, tile): the tile drawn with one of the shared palettes, the closest."""
    c = np.array(pal, float); used = [i for i in np.unique(t) if i]; best = None
    for p, q in enumerate(shared_()):
        d = ((c[used][:, None]-q[None, 1:])**2*(.3, .59, .11)).sum(2); k = d.argmin(1); e = float(np.sqrt(d.min(1))@[(t == i).sum() for i in used]/max((t > 0).sum(), 1))
        if best is None or e < best[0]: best = e, p, dict(zip(used, k+1))
    e, p, m = best; o = np.zeros_like(t)
    for a, b in m.items(): o[t == a] = b
    return e, p, o

def copy_(ts, name, n, flip, edge=False):
    """edge: seen from the next map, so only the shared colours will do."""
    if flip and n >= NP and n in mirrors(name): n, flip = mirrors(name)[n], False
    s = source(name); parts, attr = s.art(n)
    if n < NP:
        if not flip: return n
        if n in mirrors(): return mirrors()[n]
        e = [int(v) for v in s.sets[0][2][n]]
    else:
        e = []
        for t, p, f, num in parts:
            if not t.any(): e.append(0); continue
            if p > 6 and (edge or len(ts.pal) > 5 and s.palette(p) not in ts.pal.values()):
                d, q, o = recolour(t, s.palette(p))
                if edge or d < 22: e.append((ts.tile(o) ^ f) | q << 12); continue
            pal = p if p < 7 else ts.colours(s.palette(p), (s.secondary, p)); e.append((num | f if num < NP else ts.tile(t) ^ f) | pal << 12)
    if flip: e = [v ^ 0x400 if v & 1023 else v for v in (e[1], e[0], e[3], e[2], e[5], e[4], e[7], e[6])]; b = attr & 0x1FF; attr = attr & ~0x1FF | MB_SWAP.get(b, b)
    return ts.add(e, attr)

PAIRS = {n: m for a, b in ((14, 15), (11, 12), (18, 19), (214, 215), (180, 181), (266, 267), (28, 29), (30, 31), (250, 251), (36, 37), (38, 39), (20, 21), (22, 23), (104, 106), (112, 114), (120, 122), (178, 179), (123, 125), (131, 132), (133, 134), (141, 142), (176, 177),
         (192, 193), (200, 201), (290, 292), (298, 300), (288, 289), (296, 297), (304, 305), (306, 308), (459, 460), (467, 468), (272, 273), (280, 281), (421, 423), (429, 431), (445, 447), (453, 455), (461, 463), (244, 245), (239, 238), (247, 246), (236, 237), (252, 253), (309, 310), (240, 241), (232, 233), (234, 235),
         (242, 243), (248, 249), (317, 319), *[(v[i], v[i+2]) for v in G.SETS.values() for i in (0, 3, 6)], *[(v[i], v[i+1]) for v in G.SETS.values() for i in (9, 11)]) for n, m in ((a, b), (b, a))}
PAIRS.update({n: n for n in (1, 8, 9, 16, 17, 2, 3, 4, 5, 10, 13, 113, 105, 121, 124, 135, 231, 230, 291, 299, 307, 446, 454, 462, 422, 430, 318, 441, 449, 457, 358, 366, 374, 212, 220, 228, 209, 217, 225, 190, 198, 206, 470, 277, 486)})

OWN = dict(ROUTE12={n: n for n in (764, 765, 772, 773)}, ROUTE23={653: 654, 654: 653, 645: 646, 646: 645}, VERMILION_CITY={732: 734, 734: 732, 733: 733})  # planks; walls

def pictures(name, ids):
    s = source(name); P = np.zeros((len(ids), 16, 16, 3)); at = []
    for j, n in enumerate(ids):
        parts, attr = s.art(n); at.append(attr & 0x1FF)
        for i, (t, p, f, _) in enumerate(parts):
            t = t[:, ::-1] if f & 0x400 else t; t = t[::-1] if f & 0x800 else t; y, x = i % 4//2*8, i % 2*8; m = t > 0; P[j, y:y+8, x:x+8][m] = np.array(s.palette(p), float)[t][m]
    q = P.mean(3).reshape(len(ids), 2, 8, 2, 8); return P.reshape(len(ids), 8, 2, 8, 2, 3).mean((2, 4)), np.array(at), np.stack([np.abs(np.diff(q, axis=2)).mean((2, 4)), np.abs(np.diff(q, axis=4)).mean((2, 4))], 3)

@functools.lru_cache(None)
def mirrors(name='PALLET_TOWN'):
    """Metatiles that are another one's reflection, but for the grain of the grass and rock: the light and the waves stay as they
    are when a map is turned round."""
    second = name != 'PALLET_TOWN'; ids = list(range(NP))
    if second: ids = sorted({int(n) for n in np.unique(source(name).id) if n >= NP})
    if not ids: return {}
    Q, at, T = pictures(name, ids); F = Q[:, :, ::-1]; best = {}
    for j in range(len(ids)):
        want = MB_SWAP.get(at[j], at[j]); d = np.abs(Q-F[j]).mean((1, 2, 3))+np.abs(T-T[j][:, ::-1]).mean((1, 2, 3))+1e6*(at != want); d[j] -= 1; best[j] = int(d.argmin()), float(d.min())
    out = {ids[j]: ids[m] for j, (m, d) in best.items() if d < (34 if second else 26) and (best[m][0] == j or d < 6)}
    out.update(PAIRS if not second else OWN.get(name, {}))
    return out

# ---------------------------------------------------------------- choosing
SUIT = dict(meadow='r1 r2s r6 r5 r7 r16 r15 r8 r25 r14 r4 r11', woods='forest r11 r2s r2n r14 r15 r6 r1', mountain='r3 r9 r4 canyon sevault ruin r24', canyon='r3 r9 sevault canyon ruin kindle r24', coast='r14 r13 r18 r25 kindle r24 r12 bond brink',
            bridge='r12 r13 bond kindle r18 meadow', desert='r9 r3 r8 kindle r15', ice='r3 r4 r9 r1 r2s r24 r16', wild='forest r11 ruin safc r14 r12', jungle='forest r11 bond r6 r2n r14', city='r5 r8 r23b r15 r16 r23a r6', road='r8 r15 r5 r16 r18')
@functools.lru_cache(None)
def joins():
    import json, os
    from mapkit import ROOT
    f = os.path.join(ROOT, 'tools/saga/art/regiondata/joins.json')
    if not os.path.exists(f): survey(f)
    return json.load(open(f))
def _pairs(p):
    out = []; a, b = p
    for n in ([a], [a+"'"]) if a == b else [[a+x, b+y] for x in ('', "'") for y in ('', "'")]:
        A = Remix(a); B = Remix(b)
        if len(n) == 2 and (A.h != B.h and A.w != B.w): continue
        for s in ('NS', 'EW', 'EN', 'NW', 'ES', 'SW', 'ENW', 'ESW', 'ENS', 'NSW', 'N', 'S', 'E', 'W'):
            if len(n) == 2 and len(s) == 1: continue
            try: R = compose(n, s, np.random.default_rng(1)); out.append((s, getattr(R, 'seam', 0), n, R.w, R.h, len(walk(R, R.path[0]))))
            except ValueError: pass
    return out
def survey(path):
    """Every piece, and pair of pieces, that makes a route between each choice of sides."""
    import json, itertools
    from multiprocessing import Pool
    out = {}
    with Pool(4) as p:
        for r in p.imap(_pairs, itertools.product(PIECES, repeat=2), 8):
            for s, c, n, w, h, far in r:
                if (w+15)*(h+14) <= 10240 and far > w*h*.16 and max(w, h) >= 32: out.setdefault(s, []).append((c, n))
    json.dump(out, open(path, 'w'))
def choose(sides, biome, used, rng):
    """The routes that fit, the least seen first."""
    fit = SUIT[biome].split(); c = []
    for seam, n in joins()[''.join(sorted(sides))]:
        k = [x.rstrip("'") for x in n]; m = sum(x in fit for x in k)
        if m and fits(n, sides): c.append((sum(used.get(x, 0) for x in k)*12/len(k)+used.get(' '.join(k), 0)*30+(0 if m == len(k) else 9)+seam+rng.random()*5-(2 if len(k) > 1 else 0), n))
    return [n for _, n in sorted(c)]
if __name__ == '__main__':
    import os; from mapkit import ROOT
    survey(os.path.join(ROOT, 'tools/saga/art/regiondata/joins.json')); print({k: len(v) for k, v in joins().items()})

def outside(ids):
    """What a map shows beyond its edge, four metatiles, and whether it is water: more of what stands along that edge."""
    e = np.concatenate([ids[:2].ravel(), ids[-2:].ravel(), ids[:, :2].ravel(), ids[:, -2:].ravel()]); has = lambda *r: int(np.isin(e, [n for a, b in r for n in range(a, b)]).sum())
    tree, sea, rock = has((20, 24), (28, 32), (36, 40)), has((272, 274), (280, 282), (299, 300), (459, 461), (464, 465), (466, 469), (473, 474)), has((104, 107), (112, 115), (120, 123))
    return ([299]*4, True) if sea > max(tree, rock) else ([113]*4, False) if rock > tree else ([28, 29, 20, 21], False)
