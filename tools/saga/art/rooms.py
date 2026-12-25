"""Rooms for the gyms, leagues and hideouts after Johto: every plan can be drawn many times with other obstacles, and is only
accepted when the way to its leader is open. A few rooms are the originals of Kanto and Hoenn, for the player to remember."""
import numpy as np
import halls
from halls import Hall, at, bar, league
from original import source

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
def parlour(r):
    f = ((0, 4), (1, 17), (1, 17)); W = [((0, y), (1, y), (10, y)) for y in range(3)]
    return Hall('RUSTBORO_CITY_GYM', W+[f]*17+[((0, 4), (1, 17), (1, 17))], [((3, 1, 7, 3), [(3, 1)]), ((2, 17, 2, 18), [(2, 17), (9, 17)]), ((5, 19, 6, 19), [(5, 20)])]
        + bar(((3, 5), (3, 6), (3, 7)), ((5, 5), (5, 6), (5, 7)), ((7, 14), (7, 9), (7, 10)), runs(r, 12, (5, 9, 13))), 12, (5, 2), None, None, (5, 20), [(5, 20), (6, 20)])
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
    return Hall('VIRIDIAN_CITY_GYM', [((8, 0), (8, 0), (8, 0)), ((8, 1), (8, 1), (8, 1)), ((8, 2), (8, 2), (8, 2))]+[f]*15+[((0, 22), (9, 22), (9, 22)), ((9, 23),)*3], [
        ((1, 1, 3, 3), [(6, 1)]), ((2, 0, 2, 0), [(7, 0)]), ((15, 19, 15, 20), [(5, 16), (9, 16)]), ((16, 22, 18, 23), [(6, 18)])]+bar(((5, 15), (5, 16)), ((9, 15), (9, 16)), ((13, 15), (13, 16)), runs(r, 15, (5, 8, 11, 14))), 15, (7, 2), None, None, (7, 18), [(6, 18), (7, 18), (8, 18)])
def frozen(r): return league('POKEMON_LEAGUE_LORELEIS_ROOM', 15, ((0, 5), (9, 5), (12, 5), ((0, 3), (9, 3), (12, 3))), (2, 7, 3, 9), hall=dict(at=at(6, 2, 10)+pick(r, (9, 12, 15), range(1, 12), twin=6), L=(6, 5)))
def den(r): return league('POKEMON_LEAGUE_LANCES_ROOM', 15, ((0, 8), (9, 8), (12, 8), ((0, 6), (9, 6), (12, 6))), (2, 10, 3, 12), 3, dict(at=at(6, 2, 10)+pick(r, (9, 12, 15), range(1, 12), twin=6), L=(6, 5)))
def ghosts(r): return league('POKEMON_LEAGUE_AGATHAS_ROOM', 9, ((0, 5), (9, 5), (12, 5), ((0, 3), (9, 3), (12, 3))), (2, 7, 3, 9), hall=dict(at=at(6, 2, 10)+pick(r, (9,), range(1, 12), twin=6), L=(6, 5)))
def stones(r): return league('POKEMON_LEAGUE_BRUNOS_ROOM', 11, ((0, 5), (9, 5), (12, 5), ((0, 3), (9, 3), (12, 3))), (2, 7, 3, 9), hall=dict(at=at(6, 2, 10)+pick(r, (9, 12), range(1, 12), twin=6), L=(6, 5)))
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
def crown(r): return Hall('EVER_GRANDE_CITY_CHAMPIONS_ROOM', list(range(13)), (), None, (6, 5), None, None, (6, 12), [(5, 12), (6, 12), (7, 12)])
def psychic(r):
    s = source('SAFFRON_CITY_GYM'); L, M, R = 10, 14, 18; row = lambda y: ((L, y), (11, y), (R, y)); rows = [row(0), row(1), row(2)]+[row(11)]*13+[row(21), row(22), row(23)]
    lamp = pick(r, (7, 10, 13), range(1, 10), twin=5); return Hall('SAFFRON_CITY_GYM', rows, [((11, 0, 11, 1), [(1, 0)]), ((17, 0, 17, 1), [(9, 0)]), ((13, 11, 16, 11), [(3, 4)]), ((12, 19, 12, 20), lamp+[(3, 17-1), (7, 17-1)]), ((13, 23, 15, 23), [(4, 18)])], 11, (5, 3), None, None, (5, 18), [(4, 18), (5, 18), (6, 18)])
def pool(r): return Hall('CERULEAN_CITY_GYM', list(range(20)), (), None, (8, 6), None, None, (8, 18), [(7, 18), (8, 18), (9, 18)])
def electric(r):
    f = (5, 18); s = [((4, 18, 4, 18), [(x, y) for x in range(3, 7) for y in range(5, 17)]+[(x, y) for x in range(0, 10) for y in range(8, 12)]+[(x, y) for x in range(0, 7) for y in range(12, 17)])]
    p = (3, 6, 3, 7); return Hall('MAUVILLE_CITY_GYM', list(range(21)), s+[(p, pick(r, (9, 12), range(0, 9), 5))], None, (4, 1), None, None, (4, 20), [(4, 20), (5, 20)])
def maze(r): return Hall('DEWFORD_TOWN_GYM', list(range(28)), (), None, (3, 3), None, None, (5, 27), [(5, 27), (6, 27)])
def hedge(r): return Hall('FORTREE_CITY_GYM', list(range(25)), (), None, (15, 2), None, None, (15, 24), [(15, 24), (16, 24)])
def forge(r):
    f = ((9, 11), (9, 11), (16, 11)); hole = (12, 12, 12, 12); h = Hall('LAVARIDGE_TOWN_GYM_1F', [((9, 0),)*3, ((9, 0),)*3, ((9, 1),)*3]+[f]*15, [((11, 9, 15, 10), [(4, 3)]), (hole, pick(r, (7, 10, 13), range(0, 13), 5)), ((10, 14, 10, 15), [(4, 14), (8, 14)]), ((13, 18, 14, 18), [(6, 17)])], 13, (6, 3), None, None, (6, 17), [(6, 17), (7, 17)])
    n = int(source('LAVARIDGE_TOWN_GYM_1F').id[12, 12]); h.col[h.id == n] = 1; return h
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
            c = min(cs, key=lambda c: (abs(c[1]-goal)+abs(abs(c[0]-mid)-3)*.6, c)); h.spots[str(i+1)] = c; busy.add(c)
            left = far-{c}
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
