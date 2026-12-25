"""Rooms for the gyms, leagues and hideouts after Johto: every plan can be drawn many times with other obstacles, and is only
accepted when the way to its leader is open. A few rooms are the originals of Kanto and Hoenn, for the player to remember."""
import numpy as np
import halls
from halls import Hall, at, bar, league
from original import source, extra

def pick(r, rows, xs, keep=3, twin=None):
    """Some cells of each row, mirrored around `twin` when it is given."""
    out = []
    for y in rows:
        if twin is None: out += at(y, *sorted(int(v) for v in r.choice(xs, len(xs)-keep-int(r.integers(0, 3)), replace=False)))
        else:
            half = [x for x in xs if x < twin]; c = [int(v) for v in r.choice(half, int(r.integers(1, max(2, len(half)-1))), replace=False)]; out += at(y, *c, *[2*twin-x for x in c])
            if r.random() < .5: out += at(y, twin)
    return out
def runs(r, w, ys):
    """Low walls across a room w cells wide, each with a way through."""
    out = []
    for y in ys:
        a = int(r.integers(1, w-4)); 
        if a >= 2: out.append((0, a-1, y))
        if a+3 <= w-2: out.append((a+3, w-1, y))
    return out

def dojo(r): return halls.dojo()
def garden(r):
    g = ((0, 5), (2, 5), (12, 5)); tree = (5, 7, 5, 8)
    return Hall('CELADON_CITY_GYM', [((0, y), (2, y), (12, y)) for y in range(3)]+[g]*13+[((0, y), (2, y), (12, y)) for y in (15, 17, 18, 19)], [
        ((1, 0, 1, 2), [(1, 0)]), ((11, 0, 11, 2), [(13, 0)]), ((1, 5, 1, 5), [(1, y) for y in range(3, 16)]), ((1, 15, 1, 15), [(1, 16)]), ((1, 17, 1, 18), [(1, 17)]), ((4, 0, 8, 1), [(5, 0)]),
        ((5, 15, 7, 15), [(6, 16)]), (tree, pick(r, (5, 8, 11), range(2, 13), 3)), ((4, 15, 4, 16), [(5, 16)]), ((8, 15, 8, 16), [(9, 16)]), ((5, 18, 7, 19), [(6, 18)])], 15, (7, 4), None, None, (7, 18), [(6, 18), (7, 18), (8, 18)])
def blocks(h, s, put, runs, left):
    """Raised walls. s: the pieces: cap over the wall (or None), top, middle, front, each (left, middle, right); beside it (first cell, others), under it (first, others, after the end)."""
    cap, top, mid, front, beside, under, over = s; w = h.w
    for a, b, t, f in runs:
        for x in range(a, b+1):
            k = 0 if x == a else 2 if x == b else 1
            if cap: put(x, t-1, cap[k], 0)
            for y in range(t, f+1): put(x, y, (top if y == t else front if y == f else mid)[k], 1)
            put(x, f+1, left if x == 0 else under[0] if x == a else under[1], 0)
        if b < w-1:
            for y in range(t, f+1): put(b+1, y, beside[y > t], 0)
            put(b+1, f+1, under[2], 0)
def putter(h):
    def put(x, y, n, solid): h.id[y, x] = n; h.col[y, x] = solid; h.el[y, x] = 0 if solid else 3
    return put
def ways(r, w, rows, tall):
    """Walls across the room, each with a way through that is not under the one before."""
    out = []; last = None
    for y in rows:
        while 1:
            a = int(r.integers(0, w-2))
            if last is None or abs(a-last) >= 3: break
        last = a; f = y+tall-1
        if a >= 2: out.append((0, a-1, y, f))
        if a+3 <= w-2: out.append((a+3, w-1, y, f))
    return out
def parlour(r):
    h = Hall('RUSTBORO_CITY_GYM', [0, 1, 2, 3]+[18]*13+[17, 18, 19], [((4, 18, 4, 18), [(x, y) for x in (2, 3, 8, 9) for y in range(4, 17)])], None, (5, 2), None, None, (5, 19), [(5, 19), (6, 19)])
    blocks(h, (None, (536, 537, 538), (544, 545, 546), (552, 553, 554), (559, 534), (567, 515, 516), None), putter(h), ways(r, 11, (5, 9, 13), 3 if r.random() < .5 else 2), 514); return h
def graves(r):
    o = 'POKEMON_TOWER_7F'; gold, violet = (5, 12, 5, 12, o), (5, 9, 5, 9, o)
    clear = [((10, 8, 10, 8), [(x, y) for y in range(8, 16) for x in range(15, 21) if (y, x) not in ((13, 20), (14, 20), (15, 19), (15, 20))]+[(15, 16)]), ((11, 1, 11, 1), [(20, 7)]), ((9, 2, 9, 4, o), [(8, 3)]), ((13, 2, 13, 4, o), [(14, 3)])]
    return Hall('POKEMON_TOWER_1F', list(range(20)), clear+[(violet, pick(r, (6, 8, 12), range(4, 19), 5)), (gold, pick(r, (10, 14), range(5, 18), 4))], 22, (11, 4), None, None, (11, 18))
def quarry(r):
    f = ((0, 5), (2, 5), (12, 5)); rock = (3, 7, 3, 7)
    return Hall('PEWTER_CITY_GYM', [((0, y), (2, y), (12, y)) for y in range(3)]+[((0, 4), (4, 3), (12, 4))]+[f]*11+[((0, 12), (2, 12), (12, 12)), ((0, 13), (2, 13), (12, 13)), ((0, 14), (2, 14), (12, 14)), ((0, 15), (2, 15), (12, 15))], [
        ((1, 0, 1, 2), [(1, 0)]), ((11, 0, 11, 2), [(13, 0)]), ((1, 7, 1, 7), [(1, y) for y in range(4, 15)]), ((6, 0, 6, 1), [(7, 0)]), ((4, 1, 5, 1), [(5, 1)]), ((7, 1, 8, 1), [(8, 1)]),
        ((4, 5, 8, 7), [(5, 5)]), (rock, pick(r, (8, 10, 12), range(2, 13), 4)), ((4, 11, 4, 12), [(5, 14)]), ((8, 11, 8, 12), [(9, 14)]), ((5, 14, 7, 15), [(6, 17)])], 15, (7, 5), None, None, (7, 17), [(6, 17), (7, 17), (8, 17)])
def foundry(r):
    f = ((0, 13), (10, 13), (10, 13))
    h = Hall('VIRIDIAN_CITY_GYM', [((8, 0), (8, 0), (8, 0)), ((8, 1), (8, 1), (8, 1)), ((0, 12), (8, 2), (8, 2))]+[f]*15+[((0, 22), (9, 22), (9, 22)), ((9, 23),)*3], [
        ((1, 1, 3, 3), [(6, 1)]), ((2, 0, 2, 0), [(7, 0)]), ((15, 19, 15, 20), [(5, 16), (9, 16)]), ((16, 22, 18, 23), [(6, 18)])], 15, (7, 2), None, None, (7, 18), [(6, 18), (7, 18), (8, 18)])
    blocks(h, ((658, 659, 660), (666, 667, 668), None, (674, 675, 676), (646, 646), (643, 644, 645), None), putter(h), ways(r, 15, (5, 9, 13), 2), 642); return h
def columns(src, y0=0):
    """The pieces of a column in a league room, and three that the originals never needed: a column with no other behind it, the shadow in front of the last one, and the floor of the way out."""
    s = source(src); at_ = lambda x, y: int(s.id[y0+y, x]); p = dict(plain=at_(1, 5), tip=at_(2, 7), mid=at_(2, 8), foot=at_(2, 9), side=at_(3, 9), after=at_(3, 7), left=at_(1, 9)); e = lambda n: [int(v) for v in s.sets[1][2][n-640]]
    new = extra(src, {src+'tip': (e(p['plain'])[:4]+e(p['tip'])[4:], s.art(p['tip'])[1]), src+'shade': (e(p['tip'])[:4]+[0]*4, s.art(p['after'])[1]), src+'out': (e(p['plain']), s.art(halls.MAT)[1])})
    return dict(p, **{k[len(src):]+'1': n for k, n in new.items()})
for q in ('LORELEIS', 'BRUNOS', 'AGATHAS'): columns(f'POKEMON_LEAGUE_{q}_ROOM')  # always in this order: saved maps know them by number
columns('POKEMON_LEAGUE_LANCES_ROOM', 3)
def colonnade(r, src, y0=0, depth=3):
    """A league room as it is in the original, and beyond its field a hall of the same columns."""
    c = columns(src, y0); plain, tip, mid, foot, side, after, left, alone, shade = (c[k] for k in 'plain tip mid foot side after left tip1 shade1'.split())
    n = 3*depth; h = Hall(src, [y0+y for y in range(10)]+[y0+9]*n+[y0+10, y0+11, y0+12], [((1, y0+5, 1, y0+5), [(x, y) for x in range(1, 12) for y in range(10, 10+n)])], 13, (6, 5), None, None, (6, n+12)); put = putter(h)
    last = None
    for x in (2, 10): put(x, 10, shade, 0); put(x+1, 10, after, 0)
    for y in range(12, 10+n, 3):
        sets = [q for q in ((2, 10), (4, 8), (2, 6, 10), (2, 4, 8, 10), (4, 6, 8)) if q != last]; last = sets[int(r.integers(0, len(sets)))]
        for x in last:
            put(x, y-2, tip if h.id[y-2, x] == shade else alone, 0); put(x, y-1, mid, 1); put(x, y, foot, 1); put(x+1, y, side, 0)
            if left != plain: put(x-1, y, left, 0)
            if y+1 < 10+n: put(x, y+1, shade, 0); put(x+1, y+1, after, 0)
    h.col[n+11, 6] = h.col[n+10, 6] = 0; h.el[n+10:n+13, 6] = 3; h.id[n+12, 6] = c['out1']; return h
def frozen(r): return colonnade(r, 'POKEMON_LEAGUE_LORELEIS_ROOM')
def den(r): return colonnade(r, 'POKEMON_LEAGUE_LANCES_ROOM', 3)
def ghosts(r): return colonnade(r, 'POKEMON_LEAGUE_AGATHAS_ROOM', 0, 2)
def stones(r): return colonnade(r, 'POKEMON_LEAGUE_BRUNOS_ROOM', 0, 2)
def studio(r):
    f = ((0, 9), (2, 9), (10, 9)); drum = (1, 10, 1, 10)
    h = Hall('VERMILION_CITY_GYM', list(range(9))+[f]*13+[((0, 19), (2, 19), (10, 19)), ((0, 20), (2, 20), (10, 20))], [
        (drum, pick(r, (10, 12, 14, 16), range(0, 11), 4)), ((3, 16, 3, 17), [(3, 18)]), ((7, 16, 7, 17), [(7, 18)]), ((4, 19, 6, 20), [(4, 22)])], 11, (5, 2), None, None, (5, 22), [(4, 22), (5, 22), (6, 22)])
    h.id[6, 3:8] = (0x293, 0x294, 0x281, 0x295, 0x296); h.id[7, 3:8] = (0x29B, 0x29C, 0x281, 0x29D, 0x29E); h.col[6:8, 4:7] = 0; h.el[6:8, 4:7] = 3
    return h
def ninja(r):
    f = ((0, 15), (1, 15), (14, 15))
    return Hall('FUCHSIA_CITY_GYM', [0, 1, ((0, 2), (2, 2), (14, 2))]+[f]*12+[((0, 20), (1, 20), (14, 20)), ((0, 21), (1, 21), (14, 21)), 22], [((6, 12, 8, 14), [(6, 4)]), ((4, 18, 4, 19), pick(r, (8, 11), range(2, 13), 7)), ((6, 21, 8, 22), [(6, 16)])], 15, (7, 5), None, None, (7, 16), [(6, 16), (7, 16), (8, 16)])
def summit(r): return halls.summit()
def throne(r): return halls.throne()

def court(name, twice=True):
    def f(r):
        rows = list(range(10))+(list(range(4, 10)) if twice else [])+[10, 11, 12, 13]; h = Hall(f'EVER_GRANDE_CITY_{name}_ROOM', rows, (), None, (6, 5), None, None, (6, len(rows)-1), [(6, len(rows)-1), (7, len(rows)-1)]); h.id[-1, 6:8] = 6, 7
        h.col[4:-1, 6] = 0; return h
    return f
def crown(r):
    c = 'EVER_GRANDE_CITY_CHAMPIONS_ROOM'; s = source(c); n = int(s.id[12, 6]); out = extra(c, {c+'out': ([int(v) for v in s.sets[1][2][n-s.np]], int(s.sets[1][3][n-s.np]) & ~0xFF | 0x65)})[c+'out']  # the original has no way back
    h = Hall(c, list(range(13)), (), None, (6, 5), None, None, (6, 12), [(5, 12), (6, 12), (7, 12)]); h.id[12, 6] = out; return h
crown(None)  # its new piece has to be known here, not only in the processes that draw the regions
def psychic(r):
    s = source('SAFFRON_CITY_GYM'); full = lambda y: [(9+x, y) for x in range(11)]; ys = [8, 9, 10, 11, 13, 13]+[13]*9+[19, 20, 21, 22, 23]
    h = Hall('SAFFRON_CITY_GYM', [((9, y), (12, y), (19, y)) for y in ys], [((9, y, 19, y), [(0, i)]) for i, y in enumerate(ys)]+[((12, 13, 12, 13), [(9, ys.index(20))])], 11, (5, 3), None, None, (5, 19), [(4, 19), (5, 19), (6, 19)])
    lamp = [int(v) for v in s.id[19:21, 12]]; put = putter(h)
    for y in (7, 10, 13):
        for x in sorted(int(v) for v in r.choice((2, 3, 4), int(r.integers(1, 3)), replace=False)):
            for i in (x, 10-x): put(i, y, lamp[0], 1); put(i, y+1, lamp[1], 1)
    return h
def pool(r): return Hall('CERULEAN_CITY_GYM', list(range(20)), (), None, (8, 6), None, None, (8, 18), [(7, 18), (8, 18), (9, 18)])
def electric(r):
    h = Hall('MAUVILLE_CITY_GYM', list(range(21)), (), None, (5, 2), None, None, (4, 20), [(4, 20), (5, 20)]); put = putter(h); wall = [(x, y) for x in (7, 8, 9) for y in (12, 13, 14)]
    for y in range(4, 17):  # the barriers and their switches are gone
        for x in range(10):
            if y < 9 and not 3 <= x <= (8 if y == 8 else 6) or (x, y) in wall or int(h.id[y, x]) in (514, 591, 516) or y == 8 and x > 6: continue
            put(x, y, 516 if x == 3 and y < 9 else 522, 0)
    for y in (10, 13):
        for x in sorted(int(v) for v in r.choice([x for x in range(0, 10 if y == 10 else 7, 2)], 4 if y == 10 else 2, replace=False)): put(x, y, 528, 1); put(x, y+1, 536, 1)
    return h
def maze(r): return Hall('DEWFORD_TOWN_GYM', list(range(28)), (), None, (3, 3), None, None, (5, 27), [(5, 27), (6, 27)])
def hedge(r): return Hall('FORTREE_CITY_GYM', list(range(25)), (), None, (15, 2), None, None, (15, 24), [(15, 24), (16, 24)])
def forge(r):
    w = 15; n = 18; f = ((16, 11), (12, 11), (16, 11)); c = w//2; s = source('LAVARIDGE_TOWN_GYM_1F'); h = Hall('LAVARIDGE_TOWN_GYM_1F', [((0, 0), (1, 0), (16, 0)), ((16, 8), (1, 1), (16, 1)), ((16, 2), (13, 2), (16, 2))]+[f]*(n-3), [
        ((13, 7, 13, 8), [(c, 0)]), ((12, 2, 12, 2), [(1, 2)]), ((11, 9, 15, 10), [(c-2, 2)]), ((11, 11, 11, 11), [(1, y) for y in range(3, n)]), ((13, 18, 14, 18), [(c, n-1)])], w, (c, 3), None, None, (c, n-1), [(c, n-1), (c+1, n-1)]); put = putter(h); h.id[0, 0] = 516
    sides = []
    for x, d in ((3, 1), (w-4, 0)):  # walls beside the platform, with a statue at the end
        y1 = 6+int(r.integers(0, 4)); put(x, 0, 516, 1); sides.append((x, y1))
        for y in range(1, y1): put(x, y, 524, 1)
        put(x, y1, 533, 1); put(x, y1+1, 543, 1); put(x, y1+2, 528, 0)
        put(x+1, 2, 513, 0) if x+1 < c-2 else None
        for y in range(3, y1+2): put(x+1, y, 521, 0)
        put(x+1, y1+2, 520, 0)
    free = [(x, y) for y in range(5, n-2) for x in range(2, w-1) if h.id[y, x] == 520]
    for i in r.permutation(len(free)):
        x, y = free[i]
        if all(h.id[y+b, x+a] in (520, 521, 524) for a in (-1, 0, 1) for b in (-1, 0, 1)) and (h.id == 530).sum() < 14 and x not in (c, c+1): put(x, y, 530, 1)
    return h
def tatami(r):
    return Hall('PETALBURG_CITY_GYM', list(range(8))+list(range(16, 21))*2+list(range(108, 112)), (), None, (4, 2), None, None, (4, 21), [(4, 21), (5, 21)])

PLANS = dict(dojo=dojo, garden=garden, parlour=parlour, graves=graves, quarry=quarry, foundry=foundry, frozen=frozen, den=den, ghosts=ghosts, stones=stones, studio=studio, ninja=ninja, summit=summit, throne=throne, crown=crown,
             dragon=court('DRAKES'), glacier=court('GLACIAS'), dusk=court('PHOEBES'), arena=court('SIDNEYS'), psychic=psychic, pool=pool, electric=electric, maze=maze, forge=forge, tatami=tatami)

def room(plan, seed, trainers=2):
    """A room of the plan with room for its trainers: h.spots has L (the leader) and 1, 2..."""
    for n in range(200):
        r = np.random.default_rng([seed, n]); h = PLANS[plan](r); far = h.reach(h.door); L = h.spots['L']
        near = [(L[0]+a, L[1]+b) for a, b in ((0, 1), (0, 2), (1, 0), (-1, 0))]
        if L not in far and not any(c in far for c in near): continue
        h.front = next(c for c in near if c in far) if L not in far else L; h.spots = {'L': L}; ok = True
        lo, hi = sorted((L[1], h.door[1])); busy = {L, h.door}
        for i in range(trainers):
            goal = hi-(hi-lo)*(i+1)/(trainers+1); mid = h.door[0]; side = -1 if (i+seed) % 2 else 1
            cs = [c for c in far if (h.id == h.id[c[1], c[0]]).sum() >= 8 and c not in busy and c not in h.exits and abs(c[1]-goal) <= 3 and (c[0]-mid)*side >= 1 and abs(c[1]-L[1])+abs(c[0]-L[0]) > 2]
            if not cs: ok = False; break
            def clear(c):  # nobody may close the way
                keep = h.col.copy()
                for k in (*h.spots.values(), c): h.col[k[1], k[0]] = 1
                o = h.reach(h.door); h.col = keep; return any(k in o for k in near)
            c = next((c for c in sorted(cs, key=lambda c: (abs(c[1]-goal)+abs(abs(c[0]-mid)-3)*.6, c)) if clear(c)), None)
            if not c: ok = False; break
            h.spots[str(i+1)] = c; busy.add(c)
        if not ok: continue
        # nobody may close the way
        keep = h.col.copy()
        for k in h.spots.values(): h.col[k[1], k[0]] = 1
        open_ = h.reach(h.door); h.col = keep
        if any((L[0]+a, L[1]+b) in open_ for a, b in ((0, 1), (0, 2), (1, 0), (-1, 0))): return h
    raise AssertionError((plan, seed, 'no way through'))

if __name__ == '__main__':
    import sys
    from PIL import Image
    ims = []
    for k in PLANS:
        for s in ((1, 2) if k not in ('throne', 'summit', 'crown', 'pool', 'maze', 'hedge', 'dojo') else (1,)):
            try: h = room(k, s, 2 if k not in ('throne', 'summit', 'crown') else 0)
            except Exception as e: print(k, s, repr(e)[:200]); h = PLANS[k](np.random.default_rng(1))
            f = f'{sys.argv[1]}/{k}{s}.png'; h.preview(f); ims.append(Image.open(f))
    x = y = m = 0; o = Image.new('RGB', (2000, 2600), (60, 60, 60))
    for i in ims:
        if x+i.width > 2000: x, y, m = 0, y+m+8, 0
        o.paste(i, (x, y)); x += i.width+8; m = max(m, i.height)
    o.crop((0, 0, 2000, y+m)).save(sys.argv[1]+'/rooms.png')
