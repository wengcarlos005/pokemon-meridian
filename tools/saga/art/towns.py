"""Towns on the ground plan of an original FireRed town: its streets, fences, shores and cliffs stay, mirrored or not, its houses
give way to those of the region, and what is left over becomes gardens."""
import numpy as np
import remix
from remix import Remix, PIECES, finish, walk, openings
from johto import BUILDINGS, size
from world import Bad

# name: original map, window, single cells or areas to clear besides the buildings
PLANS = {
 'viridian': ('VIRIDIAN_CITY', (0, 0, 48, 40)), 'pewter': ('PEWTER_CITY', (0, 0, 48, 40)), 'cerulean': ('CERULEAN_CITY', (0, 0, 48, 40)), 'lavender': ('LAVENDER_TOWN', (0, 0, 24, 20)),
 'vermilion': ('VERMILION_CITY', (0, 0, 48, 40)), 'celadon': ('CELADON_CITY', (0, 0, 60, 40)), 'fuchsia': ('FUCHSIA_CITY', (0, 0, 48, 40)), 'cinnabar': ('CINNABAR_ISLAND', (0, 0, 24, 20)), 'saffron': ('SAFFRON_CITY', (2, 6, 64, 50)),
 'one': ('ONE_ISLAND', (0, 0, 24, 20)), 'two': ('TWO_ISLAND', (0, 0, 48, 20)), 'three': ('THREE_ISLAND', (0, 0, 48, 40)), 'four': ('FOUR_ISLAND', (0, 0, 48, 40)), 'five': ('FIVE_ISLAND', (0, 0, 24, 20)), 'six': ('SIX_ISLAND', (0, 0, 24, 20)), 'seven': ('SEVEN_ISLAND', (0, 0, 24, 20)),
 'indigo': ('INDIGO_PLATEAU_EXTERIOR', (0, 0, 24, 20)),
}
for k, v in PLANS.items(): PIECES['town_'+k] = v
NATURE = set(range(0, 40)) | set(range(104, 251)) | set(range(258, 312)) | {317, 318, 319} | set(range(355, 380)) | set(range(400, 450))
OWN = dict(celadon=range(720, 726), saffron=[780, 781, 796, 797, 798], indigo=[711, 712, 721, 722, 729, 730], vermilion=[657, 658, 659])  # fountains, statues, benches: no houses

def houses(R, own=()):
    """Cells of buildings: solid and neither nature nor fence, in groups at least four wide and three tall."""
    from original import source
    s = source(str(R.src[0, 0])); g = R.chars(); beh = R.behaviour(); doors = np.isin(beh, list(remix.HOLES))
    m = ((R.col > 0) & (g == '#') & ~np.isin(R.n, list(NATURE | set(own)))) | doors; h, w = m.shape; seen = np.zeros_like(m); out = []
    for y in range(h):
        for x in range(w):
            if not m[y, x] or seen[y, x]: continue
            cells, todo = [], [(x, y)]; seen[y, x] = True
            while todo:
                a, b = todo.pop(); cells.append((a, b))
                for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                    c, d = a+i, b+j
                    if 0 <= c < w and 0 <= d < h and m[d, c] and not seen[d, c]: seen[d, c] = True; todo.append((c, d))
            xs, ys = [c for c, _ in cells], [d for _, d in cells]
            if max(xs)-min(xs) >= 2 and max(ys)-min(ys) >= 2 or min(xs) == 0 or min(ys) == 0 or max(xs) == w-1: out.append(cells)
    return out

VERBOSE = 0; s_ = str
HOUSES = 'pallet viridian pewter vermilion sevii celadon grey beige violet pink blue beach red green yellow hatch brown saffron flats hall inn'.split()
SAND_ = [*range(211, 214), *range(219, 222), *range(227, 230), 258, 259, 260, 261, 277, *range(479, 482), *range(485, 488), 490, 491]; STONE_ = [*range(357, 360), *range(365, 368), *range(373, 376), 405, 406, 413, 414]; PIER = dict(vermilion=(23, 37))
GRASS = (1, 8, 9, 16, 17); LAWN = set(GRASS) | {4, 13} | set(range(189, 207)); FULL = (220, 198, 366)
KEEP = {'fuchsia': [(x, y) for a, b, c, d in ((4, 6, 20, 12), (30, 6, 45, 12), (32, 12, 45, 17), (7, 16, 20, 24)) for x in range(a, c) for y in range(b, d)], 'four': [(0, 30)], 'six': [(2, 2)], 'seven': [(0, 15)], 'two': [(1, 15)], 'saffron': [(12, 4), (54, 34)], 'vermilion': [(22, 35)]}
ALSO = {'vermilion': [(11, 14, 16, 18)], 'celadon': [(24, 16, 30, 20)], 'three': [(3, 3, 9, 7), (11, 3, 17, 7)], 'saffron': [(41, 5, 48, 9)]}
LOOK = dict(w='vermilion cinnabar five seven one four', R='pewter one two four seven lavender indigo', I='one pewter two four lavender', T='viridian pewter cerulean celadon fuchsia saffron three six lavender two')

def cleared(plan, flip):
    """The plan without its houses: (Remix, where they stood)."""
    R = Remix('town_'+plan, False); keep = KEEP.get(plan, []); spots = []; name = PLANS[plan][0]; vals, num = np.unique(R.n[R.col == 0], return_counts=True); usual = {int(v) for v, c in zip(vals, num) if c > 60}
    groups = [q for q in houses(R, OWN.get(plan, ())) if not any(c in q for c in keep) and len(q) < 220]; groups += [[(x, y) for y in range(b, d) for x in range(a, c)] for a, b, c, d in ALSO.get(plan, [])]
    for q in groups:
        x0, x1, y0, y1 = min(x for x, _ in q), max(x for x, _ in q), min(y for _, y in q), max(y for _, y in q); ring = [int(R.n[y1+1, x]) for x in range(x0, x1+1) if y1+1 < R.h and R.col[y1+1, x] == 0]; most = max(ring, key=ring.count) if ring else 1
        round_ = [int(R.n[y, x]) for y in range(max(y0, 0), min(y1+2, R.h)) for x in range(max(x0-1, 0), min(x1+2, R.w)) if (x, y) not in q and R.col[y, x] == 0]
        if sum(v in SAND_ or v in remix.SHORE for v in round_) > .3*max(len(round_), 1): most = 220
        ground = most if most in FULL or most >= 640 and most in usual else 1; box = set(q) | {(x, y) for y in range(max(y0-1, 0), y1+1) for x in range(x0, x1+1) if int(R.n[y, x]) not in NATURE | set(OWN.get(plan, ())) or (x, y) in q}
        if ground == 1: box |= {(x, y) for y in range(y0, min(y1+3, R.h)) for x in range(max(x0-1, 0), min(x1+2, R.w)) if R.n[y, x] >= 640 and int(R.n[y, x]) not in usual and R.new[y, x] == ' ' and (y > y1 and R.col[y, x] == 0)}
        for x, y in box:
            R.col[y, x], R.el[y, x] = 0, int(R.el[y1+1, (x0+x1)//2]) if y1+1 < R.h and R.col[y1+1, (x0+x1)//2] == 0 else 3
            if ground == 1 and y > y1 and np.isin(R.n[y, max(x-2, 0):x+3], STONE_).any(): R.new[y, x] = 'o'
            elif ground == 1: R.new[y, x] = '.'; R.yard[y, x] = True
            elif ground == 220: R.new[y, x] = 's'
            else: R.n[y, x] = ground
        spots.append((x0, y0, x1+1, y1+1))
    sand = np.isin(R.n, SAND_); many = sum(np.roll(sand, *a) for a in ((1, 0), (-1, 0), (1, 1), (-1, 1))) >= 1; R.new[(R.new == ' ') & sand & many] = 's'; R.new[(R.new == ' ') & np.isin(R.n, STONE_)] = 'o'  # roads get a rounded edge where a house stood beside them
    for y, x in zip(*np.nonzero(np.isin(R.n, (2, 3, 352, 360, 407, 415)) & (R.new == ' '))): R.new[y, x] = '.'; R.col[y, x] = 0; R.el[y, x] = 3  # signs
    if flip:
        for k in ('n', 'col', 'el', 'src', 'new', 'yard'): setattr(R, k, getattr(R, k)[:, ::-1].copy())
        R.flip[:] = True; spots = [(R.w-c, b, R.w-a, d) for a, b, c, d in spots]
    return R, spots

def build(plan, flip, wanted, sides, rng, pier=False, fill=3, boards=False):
    """wanted: (kind, destination or None). Raises ValueError if this plan cannot hold them."""
    R, spots = cleared(plan, flip); R.town = True; R.boards = 'NSWE' if boards else ''; R.build, R.prop, R.dead = [], [], []; h, w = R.h, R.w; stood = np.zeros((h, w), bool); foot = set()
    for a, b, c, d in spots: stood[b:d, a:c] = True; foot |= {(x, d) for x in range(a, c)}
    from original import source
    s = source(PLANS[plan][0]); near = np.zeros((h, w), bool)
    for q in sides: near[dict(N=np.s_[:8], S=np.s_[-8:], W=np.s_[:, :9], E=np.s_[:, -9:])[q]] = True
    for y, x in zip(*np.nonzero(near & (R.new == ' ') & (R.n >= 640))):  # the neighbour sees this part with its own tiles
        if any(a.any() and p > 6 for a, p, *_ in s.art(int(R.n[y, x]))[0]): R.new[y, x] = '.'; R.col[y, x] = 0; R.el[y, x] = 3
    g = R.chars(); beh = R.behaviour(); open_ = (R.col == 0) & ~np.isin(beh, list(remix.LEDGE)+list(remix.HOLES)) & np.isin(g, ('.', 's', ',')); free = open_ & (stood | np.isin(R.n, list(LAWN)) | (R.new == '.') | (R.new == 's') & stood); taken = np.zeros((h, w), bool); hall = np.zeros((h, w), bool)
    lo = dict(W=9, E=9, N=7, S=7); x_lo, x_hi, y_lo, y_hi = 9 if 'W' in sides else 1, w-(9 if 'E' in sides else 1), 7 if 'N' in sides else 0, h-(7 if 'S' in sides else 2); fronts = []
    def place(kind, dest, least):
        bw, bh = size(kind); dx = BUILDINGS[kind][0]; best = None; dy = BUILDINGS[kind][1]
        for b in range(max(y_lo, 0)+bh, y_hi+1):
            for a in range(x_lo, x_hi-bw+1):
                s = np.s_[b-bh:b, a:a+bw]
                if not free[s].all() or taken[s].any() or hall[s].any(): continue
                over = stood[s].mean()
                if over < least: continue
                door = (a+(dx if dx is not None else bw//2), b)
                if b+1 >= h or not (open_[b:b+2, door[0]]).all() or taken[b:b+2, door[0]].any() or len(set(R.el[s].ravel()) | {R.el[b, door[0]]}) > 1: continue
                side = taken[max(b-bh, 0):b, max(a-1, 0):a+bw+1].any(); score = over*8+(2.5 if (a, b) in foot or (a+bw-1, b) in foot else 0)-(1.2 if side else 0)+rng.random()*2
                if best is None or score > best[0]: best = score, a, b, door
        if best is None: return False
        _, a, b, door = best; taken[b-bh:b, a:a+bw] = True; hall[b:b+2, max(door[0]-1, 0):door[0]+2] = True
        if dest: R.build.append((kind, door[0], b, dest)); fronts.append(door)
        else: 
            R.prop.append((kind, door[0] if dx is not None else a, b))
            if dx is not None: R.dead.append((door[0], b-bh+dy))
        return True
    def hew(kind, dest):
        """A clearing in the woods, for a building too large for what was there."""
        bw, bh = size(kind); dx, dy = BUILDINGS[kind][:2]; best = None; wood = open_ | (g == 'T')
        for b in range(max(y_lo, 1)+bh, min(y_hi, h-4)+1):
            for a in range(max(x_lo, 2), min(x_hi, w-2)-bw+1):
                s = np.s_[b-bh:b, a:a+bw]; f = np.s_[b:b+2, max(a, 0):a+bw]
                if not wood[s].all() or not wood[f].all() or taken[s].any() or taken[f].any() or hall[s].any() or not open_[f].any(): continue
                if len({int(e) for e, o in zip(R.el[b-bh:b+2, a:a+bw].ravel(), open_[b-bh:b+2, a:a+bw].ravel()) if o}) != 1: continue
                k = open_[s].mean()*6+open_[f].mean()*8+rng.random()
                if best is None or k > best[0]: best = k, a, b
        if best is None: return False
        _, a, b = best; box = np.s_[b-bh:b+2, a:a+bw]; e = int(next(e for e, o in zip(R.el[box].ravel(), open_[box].ravel()) if o)); tree = (g == 'T') & (R.new == ' '); ring = np.zeros((h, w), bool); ring[max(b-bh-2, 0):b+4, max(a-2, 0):a+bw+2] = True; R.new[ring & tree] = 'T'
        cut = np.zeros((h, w), bool); cut[box] = True; cut &= tree; R.new[cut] = '.'; R.col[cut] = 0; R.el[cut] = e; door = (a+(dx if dx is not None else bw//2), b); taken[b-bh:b, a:a+bw] = True; hall[b:b+2, max(door[0]-1, 0):door[0]+2] = True; open_[cut] = True; g[cut] = '.'
        R.build.append((kind, door[0], b, dest)); fronts.append(door); return True
    todo = sorted(wanted, key=lambda k: -size(k[0])[0]*size(k[0])[1]-(500 if k[1] else 0))
    for kind, dest in todo:
        if not place(kind, dest, .45) and not place(kind, dest, 0) and dest and not hew(kind, dest): raise ValueError(f'no room for {kind}')
    small = [k for k, d in wanted if k in HOUSES]
    for i in range(fill if small else 0): place(small[i % len(small)], None, .8)
    R.new[taken] = 'H'; R.col[taken] = 1; R.yard[taken] = False
    if pier:
        g = R.chars(); beh = R.behaviour(); far = walk(R, fronts[0], g, beh); c = [(abs(x-w//2)+abs(y-h)*.5, x, y) for x, y in far if (x+1, y) in far and y+5 < h and y > 2 and (x, y-1) in far and (g[y+1:y+6, x:x+2] == 'w').all()]
        q = PIER.get(plan); q = q and (w-1-q[0] if flip else q[0], q[1])
        if q and (q[0], q[1]-1) in far: R.pier = q; c = None
        elif not c: raise ValueError('no shore')
        if c: _, x, y = min(c); s = np.s_[y+1:y+5, x:x+2]; R.new[s] = '='; R.col[s] = 0; R.el[s] = R.el[y, x]; R.pier = (x, y+4)
    finish(R, sides, rng, fronts); return R

def town(v, sides, used, rng, boards):
    """The first plan, among those that suit the place and were seen least, that works."""
    wanted = [(t.partition('>')[0], t.partition('>')[2] or None) for r in v['rows'] for t in r.split() if t.partition('>')[0] in BUILDINGS]; fill = v.get('fill', 'T'); names = v['map'].split() if 'map' in v else None; why = []
    if not names:
        fit = LOOK[fill].split(); names = sorted((used.get(k, 0)*10+used.get(k+f, 0)*6+rng.random()*4+(0 if k in fit else 130), k+f) for k in PLANS for f in ('', "'")); names = [n for _, n in names]
    for n in names:
        k = n.rstrip("'")
        for t in range(3):
            try: return n, build(k, n.endswith("'"), wanted, sides, np.random.default_rng([int(rng.integers(1 << 30)), t]), bool(v.get('pier')), v.get('extra', 3), boards or fill == 'w')
            except ValueError as e: why.append(f'{n}: {e}')
        if VERBOSE: print('  ', v['name'], s_(sides), why[-1])
    raise Bad('; '.join(why))

def strip(R):
    """Removes the scenery that uses the rarest of the extra palettes. False when there is none left."""
    from original import source
    use = {}
    for y, x in zip(*np.nonzero((R.new == ' ') & (R.n >= 640))):
        s = source(str(R.src[y, x]))
        for a, p, *_ in s.art(int(R.n[y, x]))[0]:
            if a.any() and p > 6: use.setdefault(p, set()).add((y, x))
    if not use: return False
    for y, x in min(use.values(), key=len): R.new[y, x] = '.'; R.col[y, x] = 0; R.el[y, x] = 3
    return True
