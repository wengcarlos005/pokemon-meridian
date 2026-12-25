"""Lays out towns and routes from short descriptions. Everything but buildings sits on a grid of 2x2 cells, which keeps
trees and cliffs whole. A layout is only accepted when every door and road can be walked to."""
import numpy as np
from johto import JMap, BUILDINGS, size
from mapkit import Map

GROUND = '.,fs mo='
class Bad(Exception): pass
even = lambda v: int(v)//2*2
up = lambda v: (int(v)+1)//2*2

class WMap(JMap):
    """A map from a grid of characters (see mapkit.Map), with its buildings: (kind, door column, street row, destination)."""
    def __init__(self, ts, plan, seed):
        self.plan = plan; self.build = plan.build; self.spec = dict(prop=plan.prop); self.grid = plan.g; self.port = plan.port; self.walk = plan.walk
        self.rocks = np.isin(plan.g, ('R', 'I')); Map.__init__(self, ts, [''.join('.' if c in 'RI' else c for c in r) for r in plan.g], seed); self.paint_rocks()

class Plan:
    def __init__(self, w, h, fill):
        self.w, self.h, self.fill = w, h, fill; self.g = np.full((h, w), fill); self.build, self.prop, self.port, self.walk, self.dead = [], [], {}, [], []
    def rect(self, c, x0, y0, x1, y1, over=None):
        a = self.g[max(y0, 0):max(y1, 0), max(x0, 0):max(x1, 0)]
        if over is None: a[...] = c
        else: a[np.isin(a, list(over))] = c
    def road(self, c, pts, over=None):
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            self.rect(c, min(x0, x1), min(y0, y1), max(x0, x1)+2, max(y0, y1)+2, over); self.walk.append(((x0, y0), (x1, y1)))
    def flowers(self, x0, y0, x1, y1):
        for y in range(max(y0, 0), min(y1, self.h)):
            for x in range(max(x0, 0), min(x1, self.w)):
                if (x+y) % 2 == 0 and self.g[y, x] == '.': self.g[y, x] = 'f'
    def reach(self, start):
        """Walkable cells before the tiles exist: buildings, signs and wild scenery block."""
        solid = np.isin(self.g, ('T', 'R', 'I', 'w', 'B', 'S'))
        for kind, x, y, *_ in self.build+self.prop:
            iw, ih = size(kind); dx = BUILDINGS[kind][0] or 0; solid[y-ih:y, x-dx:x-dx+iw] = True
        seen, todo = {start}, [start]
        while todo:
            x, y = todo.pop()
            for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                a, b = x+dx, y+dy
                if 0 <= a < self.w and 0 <= b < self.h and self.g[b, a] == '^':
                    if dy != 1: continue
                    b += 1
                if 0 <= a < self.w and 0 <= b < self.h and (a, b) not in seen and not solid[b, a]: seen.add((a, b)); todo.append((a, b))
        return seen

DECOR = {'~': (6, 4), '*': (4, 3), 'T': (4, 4), '_': (4, 1), '|': (4, 1), '%': (6, 5), 'w': (8, 6), 'R': (6, 4)}
def town(spec, rng):
    """rows: streets from north to south. Tokens: model>Place (a building), model (closed), | road to the street above (or the
    north exit), ~ pond, w lake, * flowers, T trees, % tree garden, R rocks, _ gap. sides: exits, with the street for E and W."""
    fill, road = spec.get('fill', 'T'), spec.get('road', 's'); sides = spec.get('sides', {}); coast = spec.get('coast', ''); rows = []
    for n, r in enumerate(spec['rows']):
        items = []; r = r.split()
        if '|' not in r and (n or 'N' in sides): r.insert(int(rng.integers(1, len(r))) if len(r) > 1 else 1, '|')
        for t in r:
            kind, _, dest = t.partition('>'); items.append((kind, dest or None, size(kind) if kind in BUILDINGS else DECOR[kind]))
        rows.append(items)
    gap = spec.get('gap', 1); need = [sum(s[0] for *_, s in r)+gap*(len(r)-1) for r in rows]; inner = up(max(need)+4+int(rng.integers(0, 3))); land = 0 if fill == 'w' else 4
    left = 14 if 'W' in coast else 6 if fill == 'w' else 4; right = 14 if 'E' in coast else 6 if fill == 'w' else 4; w = left+inner+right; top = 12 if 'N' in coast else 6 if fill == 'w' else 4
    placed, y, streets, links = [], top, [], []
    for n, r in enumerate(rows):
        tall = max([s[1] for k, _, s in r if k != '|'] or [1]); street = up(y+tall+(1 if n else 2)); slack = inner-4-need[n]; x = left+2; extra = np.zeros(len(r)+1, int)
        for i in rng.integers(0, len(r)+1, slack): extra[i] += 1
        for i, (k, dest, (sw, sh)) in enumerate(r):
            x += int(extra[i])
            if k == '|': cx = up(x+1); links.append((n, cx)); x = max(x+sw, cx+2)+gap; continue
            placed.append((k, dest, x, street, sw, sh)); x += sw+gap
        if x > left+inner+2: raise Bad('row too wide')
        streets.append(street); y = street+2
    tail = spec.get('tail', 4); ground = up(y+tail); bottom = 14 if 'S' in coast else 6 if fill == 'w' else 4; h = ground+bottom
    P = Plan(w, h, fill); g = P.g; P.rect('.', left, top, left+inner, ground)
    if 'S' in coast: P.rect('.', left, ground, left+inner, ground+2); P.rect('s', left, ground, left+inner, ground+4); P.rect('w', 0 if spec.get('sea') else left, ground+4, w if spec.get('sea') else left+inner, h)
    if 'N' in coast: P.rect('w', left, 0, left+inner, top-4); P.rect('s', left, top-4, left+inner, top)
    if 'E' in coast: P.rect('s', left+inner, top, left+inner+4, ground); P.rect('w', left+inner+4, 0 if spec.get('sea') else top, w, h if 'S' in coast or spec.get('sea') else ground)
    if 'W' in coast: P.rect('s', left-4, top, left, ground); P.rect('w', 0, 0 if spec.get('sea') else top, left-4, h if 'S' in coast or spec.get('sea') else ground)
    if fill == 'w':  # an island: a beach all around with rounded corners
        P.rect('s', left-2, top-2, left+inner+2, ground+2); P.rect('.', left, top, left+inner, ground)
        for cx in ():
            for cy in (top-2, ground): P.rect('w', cx, cy, cx+2, cy+2)
    # streets reach their doors, their links and the exits
    span = [[] for _ in rows]
    for k, dest, x, street, sw, sh in placed:
        if k in BUILDINGS and dest: span[streets.index(street)].append(x+BUILDINGS[k][0])
    south = None
    if 'S' in sides or 'S' in coast:
        c = [v for v in span[-1]] or [w//2]; south = even(rng.choice(c)); span[-1].append(south)
    for n, cx in links:
        span[n].append(cx)
        if n: span[n-1].append(cx)
    for s in 'EW':
        if s in sides: span[sides[s] if sides[s] is not None else len(rows)//2].append(w-2 if s == 'E' else 0)
    for n, xs in enumerate(span):
        if not xs: xs.append(left+2)
        P.road(road, [(even(min(xs)), streets[n]), (even(max(xs)), streets[n])])
    for n, cx in links:
        if n: P.road(road, [(cx, streets[n-1]), (cx, streets[n])])
        elif 'N' in sides: P.road(road, [(cx, 0), (cx, streets[0])]); P.port['N'] = cx
    if 'N' in sides and 'N' not in P.port: raise Bad('no north road')
    if 'S' in sides: P.road(road, [(south, streets[-1]), (south, h-2)]); P.port['S'] = south
    elif 'S' in coast: P.road(road, [(south, streets[-1]), (south, ground+1)]); P.rect('=', south, ground+2, south+2, h-6); P.walk.append(((south, ground+2), (south, h-8))); P.pier = (south, h-7)
    elif fill == 'w' and spec.get('pier', True): south = even(np.mean(span[-1])); P.road(road, [(south, streets[-1]), (south, ground)]); P.rect('=', south, ground, south+2, h-2); P.pier = (south, h-3)
    for s in 'EW':
        if s in sides: P.port[s] = streets[sides[s] if sides[s] is not None else len(rows)//2]
    P.streets = streets; busy = np.isin(g, (road, '=')); busy |= g == 'w'; taken = np.zeros((h, w), bool)
    for k, dest, x, street, sw, sh in placed:
        y0 = street-sh; block = np.s_[y0:street, x:x+sw]
        if k in BUILDINGS:
            if np.isin(g[block], (road, 'w', '=')).any(): raise Bad('road through a building')
            dx = BUILDINGS[k][0]; (P.build if dest else P.prop).append((k, x+(dx or 0), street, dest)[:4 if dest else 3]); taken[y0:street, x:x+sw] = True
            if dx is not None and not dest: P.dead.append((x+dx, y0+BUILDINGS[k][1]))
    def clear(x0, y0, x1, y1): return not (busy[y0:y1, x0:x1].any() or taken[y0:y1, x0:x1].any())
    for k, dest, x, street, sw, sh in placed:
        if k in BUILDINGS: continue
        y0 = street-sh; ex, ey = up(x), even(y0)
        if k in '~w':
            y1, x1 = ey+even(sh-1), ex+even(sw-1)
            if clear(ex, ey, x1, y1): P.rect('w', ex, ey, x1, y1); P.flowers(ex-1, y1, x1+1, y1+1); taken[ey:y1, ex:x1] = True
        elif k == '*':
            if clear(x, y0, x+sw, y0+sh): P.flowers(x, y0, x+sw, y0+sh)
        elif k in 'TR':
            x1, y1 = ex+even(sw-1), ey+even(sh)
            if y1 >= street: y1 -= 2
            if clear(ex, ey, x1, y1): P.rect(k if fill != 'R' else 'T', ex, ey, x1, y1); taken[ey:y1, ex:x1] = True
        elif k == '%':
            for cx in range(ex, ex+even(sw), 4):
                if clear(cx, ey, cx+2, ey+2): P.rect('T', cx, ey, cx+2, ey+2); taken[ey:ey+2, cx:cx+2] = True
            P.flowers(x, y0+2, x+sw, y0+4)
    # a border that is not a ruler, and flowers by the doors
    near = busy | taken; near = near | np.roll(near, 1, 0) | np.roll(near, -1, 0) | np.roll(near, 1, 1) | np.roll(near, -1, 1); near |= np.roll(near, 1, 0); wall = fill if fill != 'w' else 'T'
    for cy in range(top, ground, 2):
        for cx in range(left, left+inner, 2):
            edge = cx in (left, left+inner-2) or cy == top
            if fill == 'w': edge = edge and (cx, cy) not in ((left, top), (left+inner-2, top))
            if (edge and rng.random() < .55 or rng.random() < .035) and (g[cy:cy+2, cx:cx+2] == '.').all() and not near[cy:cy+2, cx:cx+2].any(): P.rect('T' if rng.random() < .8 or wall == 'T' else wall, cx, cy, cx+2, cy+2)
    for k, x, y, *dest in P.build+P.prop:
        iw, ih = size(k); x0 = x-(BUILDINGS[k][0] or 0)
        if rng.random() < .6: P.flowers(x0-2, y-1, x0, y)
        if rng.random() < .6: P.flowers(x0+iw, y-1, x0+iw+2, y)
    for _ in range(3): x, y = int(rng.integers(left, left+inner-3)), int(rng.integers(top, ground-2)); P.flowers(x, y, x+int(rng.integers(3, 6)), y+2)
    if spec.get('grass'):
        for _ in range(4): x, y = int(rng.integers(left, left+inner-4)), int(rng.integers(top, ground-3)); P.rect(',', x, y, x+5, y+3, '.')
    return P

def biome(kind):
    B = dict(fill='T', road='s', open='.', rx=(2, 5), ry=(2, 4), grass=(5, 9), pond=.5, clump=.5, flower=.6, wide=.6, rough='T')
    B.update({'meadow': dict(rx=(3, 6), ry=(2, 5), flower=1, wide=.9), 'woods': dict(road='.', rx=(2, 3), ry=(1, 3), grass=(8, 13), pond=.25, clump=.2, wide=.35, flower=.3),
      'mountain': dict(fill='R', rx=(2, 4), wide=.5, pond=.2), 'canyon': dict(fill='R', road='o', rx=(2, 4), wide=.35, pond=0, flower=.2, rough='R'), 'coast': dict(rx=(2, 4), wide=.8), 'bridge': dict(fill='w', road='=', rx=(2, 3), ry=(2, 3), wide=0, pond=0),
      'desert': dict(fill='R', road='s', open='s', wide=.9, pond=.15, flower=0, clump=.7, rough='R', rx=(3, 6)), 'ice': dict(fill='I', road='s', rx=(2, 4), wide=.6, pond=.4, flower=0, rough='T'), 'wild': dict(rx=(4, 8), ry=(3, 6), wide=1, pond=1, clump=1, grass=(14, 20)),
      'jungle': dict(road='s', rx=(2, 4), ry=(2, 3), pond=.8, grass=(8, 12), wide=.45, flower=1), 'city': dict(road='o', wide=1, flower=1, grass=(3, 5))}[kind]); return B

def route(spec, sides, rng):
    B = biome(spec['biome']); B.update(spec.get('tune', {})); s = ''.join(sorted(sides)); coast = spec.get('coast', '')
    if len(s) == 1: s += dict(N='S', S='N', E='W', W='E')[s]
    tall = set(s) == {'N', 'S'}; flat = set(s) == {'E', 'W'}; big = spec['biome'] == 'wild'
    W, H = spec.get('size') or ((18, 27) if tall else (30, 16) if flat else (22, 21)); W += int(rng.integers(-1, 2)); H += int(rng.integers(-1, 2))
    if big and not spec.get('size'): W, H = W+5, H+5
    P = Plan(W*2, H*2, B['fill']); g = P.g; lo, hi = 3, W-4; to, bo = 3, H-4; sea = 6
    if 'E' in coast: hi -= sea
    if 'W' in coast: lo += sea
    if 'S' in coast: bo -= sea-1
    if 'N' in coast: to += sea-1
    def at(side):
        v = int(rng.integers(lo+1, hi-1)) if side in 'NS' else int(rng.integers(to+1, bo-1)); return dict(N=(v, 0), S=(v, H-1), W=(0, v), E=(W-1, v))[side]
    ends = {k: at(k) for k in s}; a, b = (ends[k] for k in s[:2]); n = spec.get('turns', 3); mids = []
    for i in range(1, n+1):
        t = i/(n+1); swing = (i % 2)*2-1
        if tall: x = (hi if swing > 0 else lo)+int(rng.integers(-3, 4)); y = a[1]+(b[1]-a[1])*t
        elif flat: x = a[0]+(b[0]-a[0])*t; y = (bo if swing > 0 else to)+int(rng.integers(-2, 3))
        else: x = a[0]+(b[0]-a[0])*t+int(rng.integers(-3, 4)); y = a[1]+(b[1]-a[1])*t+int(rng.integers(-3, 4))
        mids.append((min(max(int(x), lo), hi), min(max(int(y), to), bo)))
    def inside(q, side): x, y = q; return dict(N=(x, to), S=(x, bo), W=(lo, y), E=(hi, y))[side]
    pts = [a, inside(a, s[0])]+mids+[inside(b, s[1]), b]; cells = []; way = []
    for i, ((x0, y0), (x1, y1)) in enumerate(zip(pts, pts[1:])):
        across = i % 2 if tall else (i+1) % 2
        if i == 0: across = s[0] in 'EW'
        if i == len(pts)-2: across = s[1] in 'EW'
        c = (x1, y0) if across else (x0, y1); way += [((x0, y0), c), (c, (x1, y1))]
    for k in s[2:]:  # a third way out
        q = ends[k]; j = inside(q, k); m = mids[len(mids)//2]; way += [(q, j), (j, (m[0], j[1])), ((m[0], j[1]), m)]
    way = [v for v in way if v[0] != v[1]]
    for (x0, y0), (x1, y1) in way: cells += [(x, y) for x in range(min(x0, x1), max(x0, x1)+1) for y in range(min(y0, y1), max(y0, y1)+1)]
    keep = set(cells); f = lambda c, x0, y0, x1, y1, over=None: P.rect(c, x0*2, y0*2, x1*2, y1*2, over); land = B['open']; rooms = []
    if coast:  # sea on one side, behind a beach
        if 'E' in coast: f('w', W-sea, 0, W, H); f('s', W-sea-2, 0, W-sea, H)
        if 'W' in coast: f('w', 0, 0, sea, H); f('s', sea, 0, sea+2, H)
        if 'S' in coast: f('w', 0, H-sea, W, H); f('s', 0, H-sea-1, W, H-sea)
        if 'N' in coast: f('w', 0, 0, W, sea); f('s', 0, sea, W, sea+1)
    soft = B['fill']
    centres = [inside(a, s[0])]+mids+[inside(b, s[1])]
    if spec['biome'] == 'bridge': centres = mids
    def span(r): return int(rng.integers(r[0], r[1]+1))
    for cx, cy in centres:
        x0, x1, y0, y1 = max(cx-span(B['rx']), 2), min(cx+span(B['rx'])+1, W-2), max(cy-span(B['ry']), 2), min(cy+span(B['ry'])+1, H-2); rooms.append((x0, y0, x1, y1))
        if soft == 'w': f('s', x0-1, y0-1, x1+1, y1+1, 'w'); f('.', x0, y0, x1, y1)
        else: f(land, x0, y0, x1, y1, soft)
    for x, y in cells:
        if rng.random() < B['wide'] and 1 < x < W-2 and 1 < y < H-2: f(land, max(x-1, 2), max(y-1, 2), min(x+2, W-2), min(y+2, H-2), soft)
        f(land, x, y, x+1, y+1, soft) if soft != 'w' else None
    # a detour with something at its end
    x, y = mids[int(rng.integers(0, len(mids)))]; dx = 1 if x < W/2 else -1; far = [(x+dx*i, y) for i in range(0, 5+int(rng.integers(0, 3))) if 2 < x+dx*i < W-3]
    if far and soft != 'w':
        for c in far: f(land, *c, c[0]+1, c[1]+1, soft)
        ex, ey = far[-1]; f(land, max(ex-1, 2), max(ey-1, 2), min(ex+3, W-2), min(ey+2, H-2), soft); rooms.append((max(ex-1, 2), max(ey-1, 2), min(ex+3, W-2), min(ey+2, H-2)))
    guard = {(x+i, y+j) for x, y in keep for i in (-1, 0, 1) for j in (-1, 0, 1)}
    def free(x0, y0, x1, y1, ring=0): return x0-ring >= 1 and y0-ring >= 1 and x1+ring < W and y1+ring < H and all((x, y) not in keep for x in range(x0-ring, x1+ring) for y in range(y0-ring, y1+ring)) and np.isin(g[(y0-ring)*2:(y1+ring)*2, (x0-ring)*2:(x1+ring)*2], (land, '.')).all()
    for x0, y0, x1, y1 in rooms:
        for _ in range(12):  # a pond or a clump of trees where there is space
            pw, ph = int(rng.integers(2, 4)), int(rng.integers(2, 3)) if not big else int(rng.integers(2, 5))
            if big: pw += 2
            if x1-pw <= x0 or y1-ph <= y0: break
            px, py = int(rng.integers(x0, x1-pw+1)), int(rng.integers(y0, y1-ph+1))
            if free(px, py, px+pw, py+ph, 1):
                if rng.random() < B['pond']: f('w', px, py, px+pw, py+ph); P.flowers(px*2-1, (py+ph)*2, (px+pw)*2+1, (py+ph)*2+1) if land == '.' else None
                elif rng.random() < B['clump']: f(B['rough'], px, py, px+pw-1, py+ph-1)
                break
    for x, y in {(int(rng.integers(2, W-2)), int(rng.integers(2, H-2))) for _ in range(W*H//25)}:
        if free(x, y, x+1, y+1) and (x, y) not in guard and soft != 'w': f(B['rough'] if B['rough'] == 'T' else 'T' if land == '.' else 'T', x, y, x+1, y+1)
    tufts, tries, goal = 0, 0, span(B['grass'])
    while tufts < goal and tries < 200:
        tries += 1; x0, y0, x1, y1 = rooms[int(rng.integers(0, len(rooms)))]; tw, th = int(rng.integers(4, 9)), int(rng.integers(3, 6)); x, y = int(rng.integers(x0*2, max(x1*2-tw, x0*2)+1)), int(rng.integers(y0*2, max(y1*2-th, y0*2)+1)); a_ = g[y:y+th, x:x+tw]
        if (a_ == land).mean() > .6: a_[a_ == land] = ','; tufts += 1
    over = (land, 'f', ',') if B['road'] != '.' else ()
    for (x0, y0), (x1, y1) in way:
        p0, p1 = (x0*2, y0*2), (x1*2, y1*2)
        if B['road'] == '=':
            q = [(min(x0, x1)*2, min(y0, y1)*2), (max(x0, x1)*2+2, max(y0, y1)*2+2)]; P.rect('=', *q[0], *q[1], 'w'); P.rect('s', *q[0], *q[1], '.f,'); P.walk.append((p0, p1))
        elif B['road'] == '.': P.rect('.', min(p0[0], p1[0]), min(p0[1], p1[1]), max(p0[0], p1[0])+2, max(p0[1], p1[1])+2, (soft,)); P.walk.append((p0, p1))
        else: P.road(B['road'], [p0, p1], over)
    for _ in range(int(6*B['flower'])): x0, y0, x1, y1 = rooms[int(rng.integers(0, len(rooms)))]; x, y = int(rng.integers(x0*2, x1*2)), int(rng.integers(y0*2, y1*2)); P.flowers(x, y, x+int(rng.integers(3, 6)), y+int(rng.integers(2, 4)))
    if soft == 'T' and rng.random() < .7:  # a ledge to jump
        for _ in range(40):
            x0, y0, x1, y1 = rooms[int(rng.integers(0, len(rooms)))]; x, y, n = int(rng.integers(x0*2, x1*2)), int(rng.integers(y0*2+1, y1*2)), int(rng.integers(4, 8))
            if x+n < W*2-4 and y+2 < H*2 and np.isin(g[y-1:y+2, x-1:x+n+1], ('.', ',', 'f')).all(): g[y, x:x+n] = '^'; break
    for k in sides: P.port[k] = ends[k][0]*2 if k in 'NS' else ends[k][1]*2
    P.start = ends[s[0]][0]*2, ends[s[0]][1]*2; return P

def blend(P, side, Q, back, depth=3):
    """The last steps of P towards Q already have Q's woods, rocks and water: neighbours see each other's edge."""
    a = {'N': lambda i, v: (i, v), 'S': lambda i, v: (P.h//2-1-i, v), 'W': lambda i, v: (v, i), 'E': lambda i, v: (v, P.w//2-1-i)}[side]; n = (P.w if side in 'NS' else P.h)//2; m = (Q.w if side in 'NS' else Q.h)//2
    off = (P.port[side]-Q.port[back])//2
    for v in range(n):
        q = v-off
        if not 0 <= q < m: continue
        y, x = dict(N=(0, q), S=(Q.h//2-1, q), W=(q, 0), E=(q, Q.w//2-1))[back]; c = Q.g[y*2, x*2]
        if c not in 'TRIws': continue
        for i in range(depth-(0 if c != 'w' else v % 2)):
            j, k = a(i, v); cell = P.g[j*2:j*2+2, k*2:k*2+2]
            if np.isin(cell, ('T', 'R', 'I', 'w', 's')).all() and not any(min(p[0], q_[0]) <= k*2 <= max(p[0], q_[0]) and min(p[1], q_[1]) <= j*2 <= max(p[1], q_[1]) for p, q_ in P.walk): cell[...] = c
