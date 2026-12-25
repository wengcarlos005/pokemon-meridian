"""Towns on the ground plan of an original FireRed town: its streets, fences, shores and cliffs stay, mirrored or not, its houses
give way to those of the region, and what is left over becomes gardens."""
import collections
import numpy as np
import remix, lots
import ground as G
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
VERBOSE = 0; s_ = str
HOUSES = 'pallet viridian pewter vermilion sevii celadon grey beige violet pink blue beach red green yellow hatch brown saffron flats hall inn'.split()
PIER = dict(vermilion=(23, 34), five=(12, 14), four=(10, 28), two=(10, 8))
GRASS = (1, 8, 9, 16, 17); LAWN = set(GRASS) | {4, 13} | set(range(189, 208))
LOOK = dict(w='vermilion cinnabar five seven four', R='pewter two four seven lavender indigo viridian', I='pewter two lavender indigo six', T='viridian pewter cerulean celadon fuchsia saffron three six lavender')

def cleared(plan, flip, sides='NSWE'):
    """The plan without its houses: (Remix, where they stood)."""
    R = Remix("town_"+plan, False); R.first = R.n.copy(); was = {}; spots = lots.homes(plan)
    for v, c, e in zip(R.n.ravel().tolist(), R.col.ravel().tolist(), R.el.ravel().tolist()): was.setdefault(v, collections.Counter())[c, e] += 1
    for x0, y0, x1, y1, c in lots.cells(plan):
        s = np.s_[y0:y1, x0:x1]
        if c[0].isdigit():
            q = [int(v) for v in c.rstrip("'").split('/')]; k = q[0]; R.n[s] = k; R.new[s] = ' '; R.flip[s] = c[-1] == "'"; k = 299 if 461 <= k <= 463 and 299 in was else 627 if 461 <= k <= 463 else k; R.col[s], R.el[s] = was[k].most_common(1)[0][0] if k in was else (0, 3) if k in (*LAWN, 306, 307, 308) else (1, 0)
            if len(q) > 1: R.n[y0:y1, x0+(x0+1) % 2:x1:2] = q[1]
        else: R.new[s] = c; R.col[s], R.el[s] = (1, 0) if c in 'TB' else (0, 3); R.yard[s] = c == '.'
    for y, x in zip(*np.nonzero(np.isin(R.n, (2, 3, 352, 360, 353, 361)) & (R.new == ' '))): R.new[y, x] = '.'; R.col[y, x] = 0; R.el[y, x] = 3  # signs, letter boxes
    def lay(s, ids=None, solid=0, el=3):  # ids: shared metatiles of the originals; without them lawn
        R.new[s] = '.' if ids is None else ' '; R.col[s] = solid; R.el[s] = 0 if solid else el; R.flip[s] = False; R.yard[s] = ids is None
        if ids is not None: R.n[s] = ids; R.src[s] = 'PALLET_TOWN'
    if plan == 'cerulean':  # the ledge above Route 5, which is not here: nobody could come back from below it
        lay(np.s_[35:40, 15:29])
    if plan == 'saffron':  # the same above Route 6
        lay(np.s_[23, :4], 231, 1); lay(np.s_[24, :4]); R.new[25:29, :4] = 'T'; R.col[25:29, :4] = 1; R.el[25:29, :4] = 0; R.yard[25:29, :4] = False
    if plan == 'cinnabar' and 'N' not in sides:  # the shore that Route 21 hides
        for k in ('n', 'col', 'el', 'src', 'new', 'yard', 'first', 'flip'): v = getattr(R, k); setattr(R, k, np.vstack([v[:1], v[:1], v]))
        R.h += 2; spots = [(a, b+2, c, d+2) for a, b, c, d in spots]; lay(np.s_[0, :], 299, 0, 1); lay(np.s_[1, :5], 299, 0, 1); lay(np.s_[1, 17:], 299, 0, 1)
        lay(np.s_[1, 5:16], [306]+[307]*9+[308]); lay(np.s_[1, 16], 297, 0, 1); lay(np.s_[2, 16], 298, 0, 1); lay(np.s_[2, 7:16]); lay(np.s_[2:4, 5:7])
    if flip:
        for k in ('n', 'col', 'el', 'src', 'new', 'yard', 'first'): setattr(R, k, getattr(R, k)[:, ::-1].copy())
        R.flip = ~R.flip[:, ::-1]; spots = [(R.w-c, b, R.w-a, d) for a, b, c, d in spots]
    return G.touch(R), spots

def build(plan, flip, wanted, sides, rng, pier=False, fill=3, boards=False):
    """wanted: (kind, destination or None). Raises ValueError if this plan cannot hold them."""
    R, spots = cleared(plan, flip, sides); R.town = True; R.boards = 'NSWE' if boards else ''; R.build, R.prop, R.dead = [], [], []; h, w = R.h, R.w; stood = np.zeros((h, w), bool); foot = set()
    for a, b, c, d in spots: stood[b:d, a:c] = True; foot |= {(x, d) for x in range(a, c)}
    if plan == 'vermilion' and 'S' in sides and not pier:  # the way out to the south takes the place of the ship's gangway
        f = np.zeros((h, w), bool); f[32:, 17:29] = (R.n[32:, 17:29] if not flip else R.n[32:, w-29:w-17][:, ::-1]) >= 640; f[34:, 21:26] = True; f = f[:, ::-1] if flip else f
        R.n[f] = 299; R.new[f] = ' '; R.col[f] = 0; R.el[f] = 1; R.src[f] = 'PALLET_TOWN'; R.flip[f] = False; R.n[33, (w-25 if flip else 22):][:3] = 461, 462, 463; nub = np.s_[31:34, w-25 if flip else 24]; R.n[nub] = 462, 299, 299; R.src[nub] = 'PALLET_TOWN'; R.flip[nub] = False; R.col[nub] = 0; R.el[nub] = 1
    from original import source
    s = source(PLANS[plan][0]); near = np.zeros((h, w), bool)
    for q in sides: near[dict(N=np.s_[:8], S=np.s_[-8:], W=np.s_[:, :9], E=np.s_[:, -9:])[q]] = True
    for y, x in zip(*np.nonzero(near & (R.new == ' ') & (R.n >= 640))):  # the neighbour sees this part with its own tiles
        if any(a.any() and p > 6 and remix.recolour(a, s.palette(p))[0] > 22 for a, p, *_ in s.art(int(R.n[y, x]))[0]): R.new[y, x] = '.'; R.col[y, x] = 0; R.el[y, x] = 3
    g = R.chars(); beh = R.behaviour(); cls = G.classes(R); open_ = (R.col == 0) & ~np.isin(beh, list(remix.LEDGE)+list(remix.HOLES)) & np.isin(g, list(G.OPEN)); free = open_ & (stood | np.isin(R.n, list(LAWN)) | np.isin(R.new, ('.', 'p', 'm')) | (cls == 'z') & stood) & ~np.isin(cls, list('sdok')) & ~(np.isin(R.n, (306, 307, 308)) & (R.new == ' ')); free[1:] &= g[:-1] != 'w'; road = np.isin(cls, list('szdokp')); taken = np.zeros((h, w), bool); hall = np.zeros((h, w), bool)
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
                if b+1 >= h or (g[b:b+2, a:a+bw] == 'T').any() or not (open_[b:b+2, door[0]]).all() or taken[b:b+2, door[0]].any() or len(set(R.el[s].ravel()) | {R.el[b, door[0]]}) > 1: continue
                side = taken[max(b-bh, 0):b, max(a-1, 0):a+bw+1].any(); score = over*8+2*road[b:b+3, door[0]].any()+(2.5 if (a, b) in foot or (a+bw-1, b) in foot else 0)-(1.2 if side else 0)+rng.random()*2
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
        bw, bh = size(kind); dx, dy = BUILDINGS[kind][:2]; best = None; wood = (open_ | (g == 'T')) & ~np.isin(cls, list('sdok')); front = open_ | (g == 'T')
        for b in range(max(y_lo, 1)+bh, min(y_hi, h-4)+1):
            for a in range(max(x_lo, 2), min(x_hi, w-2)-bw+1):
                s = np.s_[b-bh:b, a:a+bw]; f = np.s_[b:b+2, max(a, 0):a+bw]
                if not wood[s].all() or not front[f].all() or taken[s].any() or taken[f].any() or hall[s].any() or not open_[f].any(): continue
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
    for q in [q for q in R.build if q[3] == '-']: R.build.remove(q); R.prop.append(q[:3]); R.dead.append((q[1], q[2]-size(q[0])[1]+BUILDINGS[q[0]][1]))  # a landmark nobody enters, but which has to be there
    small = [k for k, d in wanted if k in HOUSES]
    if plan == 'saffron': small = small[:2] or ['saffron']; fill = 9
    for i in range(fill if small else 0): place(small[i % len(small)], None, .8)
    R.new[taken] = 'H'; R.col[taken] = 1; R.yard[taken] = False
    if plan == 'saffron':  # darker slabs around the buildings
        for a, b, c, d in [(int(q[1])-(BUILDINGS[q[0]][0] or 0) if len(q) == 4 or BUILDINGS[q[0]][0] is not None else q[1], q[2]-size(q[0])[1], size(q[0])[0], q[2]) for q in R.build+R.prop]:
            for k, (l, t, e) in enumerate(((1, 1, 1), (2, 2, 0))):
                s = np.s_[max(b+t, 0):d+e, max(a-l, 0):a+c+l]; R.new[s] = np.where(R.new[s] == 'p', 'q', R.new[s])
    R.under = np.full((h, w), '.'); cls = G.classes(R)
    for q in R.build+R.prop:  # what they stand on
        bw, bh = size(q[0]); a, b = q[1]-(BUILDINGS[q[0]][0] or 0), q[2]; c = collections.Counter(cls[b, a:a+bw].tolist()+cls[b-bh:b, [max(a-1, 0), min(a+bw, w-1)]].ravel().tolist()).most_common(1)[0]
        if c[0] in 'pqz' and cls[b, q[1]] in 'pqz': R.under[b-bh:b, a:a+bw] = c[0]
    if plan == 'lavender':  # flagstones before the doors
        for a, b in fronts+[(x, y) for k, x, y in R.prop if BUILDINGS[k][0] is not None]:
            s = np.s_[b:b+2, a-1:a+2]
            if (R.new[s] == '.').all() and R.new[s].shape == (2, 3): R.n[s] = ((354, 355, 356), (370, 371, 372)); R.new[s] = ' '; R.src[s] = 'PALLET_TOWN'; R.flip[s] = False; R.yard[s] = False
    if pier:
        g = R.chars(); beh = R.behaviour(); far = walk(R, fronts[0], g, beh); c = [(abs(x-w//2)+abs(y-h)*.5, x, y) for x, y in far if (x+1, y) in far and y+5 < h and y > 2 and (x, y-1) in far and (g[y+1:y+6, x:x+2] == 'w').all()]
        q = PIER.get(plan); q = q and (w-1-q[0] if flip else q[0], q[1])
        if q and (q[0], q[1]-1) in far: R.pier = q; c = None
        elif not c: raise ValueError('no shore')
        if c: _, x, y = min(c); s = np.s_[y+1:y+5, x:x+2]; R.new[s] = '='; R.col[s] = 0; R.el[s] = R.el[y, x]; R.pier = (x, y+4)
    for x, y in fronts+[(x, y) for k, x, y in R.prop if BUILDINGS[k][0] is not None]: R.yard[y:y+2, max(x-1, 0):x+2] = False  # no tree before a door
    finish(R, sides, rng, fronts); return R

def town(v, sides, used, rng, boards):
    """The first plan, among those that suit the place and were seen least, that works."""
    wanted = [(t.partition('>')[0], t.partition('>')[2] or None) for r in v['rows'] for t in r.split() if t.partition('>')[0] in BUILDINGS]; fill = v.get('fill', 'T'); names = v['map'].split() if 'map' in v else None; why = []
    if not names:
        fit = LOOK[fill].split(); names = sorted((used.get(k, 0)*10+used.get(k+f, 0)*6+rng.random()*4+(0 if k in fit else 130), k+f) for k in lots.LOTS if k != 'one' for f in ('', "'")); names = [n for _, n in names]
    for n in names:
        k = n.rstrip("'")
        for t in range(3):
            try: return n, build(k, n.endswith("'"), wanted, sides, np.random.default_rng([int(rng.integers(1 << 30)), t]), bool(v.get('pier')), v.get('extra', 3), boards or fill == 'w')
            except ValueError as e: why.append(f'{n}: {e}')
        if VERBOSE: print('  ', v['name'], s_(sides), why[-1])
    raise Bad('; '.join(why))

def spare(R):
    """Takes away the closed houses of one kind, when a map has too many different ones. False when there is none to spare."""
    use = {k for k, *_ in R.build}; extra = [k for k, *_ in R.prop if k not in use]
    if not extra: return False
    k = min(set(extra), key=lambda v: (extra.count(v), v)); bw, bh = size(k); dx, dy = BUILDINGS[k][:2]
    for q, x, y in [q for q in R.prop if q[0] == k]:
        s = np.s_[y-bh:y, x-(dx or 0):x-(dx or 0)+bw]; R.new[s] = R.under[s]; R.col[s] = 0; R.el[s] = R.el[y, x]; R.dead = [d for d in R.dead if d != (x, y-bh+dy)]
    R.prop = [q for q in R.prop if q[0] != k]; return True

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
