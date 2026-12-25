"""The kinds of ground of the original outdoor maps, and how each one ends against the others: nine metatiles, and four for the
corners that point inwards. A cell takes each of its quarters from what lies on that side."""
import numpy as np

# top row, middle row, bottom row; then the inner corners: top left, top right, bottom left, bottom right
SETS = dict(s=(211, 212, 213, 219, 220, 221, 227, 228, 229, 258, 259, 260, 261), z=(469, 470, 471, 477, 277, 479, 485, 486, 487, 488, 489, 490, 491),
            d=(208, 209, 210, 216, 217, 218, 224, 225, 226, 254, 255, 262, 263), m=(189, 190, 191, 197, 198, 199, 205, 206, 207, 195, 196, 203, 204),
            o=(357, 358, 359, 365, 366, 367, 373, 374, 375, 413, 414, 405, 406), k=(440, 441, 442, 448, 449, 450, 456, 457, 458, 443, 444, 451, 452))
SAFFRON = dict(p=(745,)*13, q=(739, 740, 741, 747, 748, 749, 755, 756, 757, 748, 748, 748, 748))  # only in Saffron's own set
CLASS = {n: c for c, v in SETS.items() for n in v}
EXTRA = {('VERMILION_CITY', n): 'z' for n in (647, 642)}
CLASS.update({n: 'z' for n in (268, 269, 270, 276, 278, 284, 285, 286, 293, 294, 301, 302, 256, 257, 505, 507, 508)})
OPEN = '.s,zdmokpq'  # characters one can walk on
ATTR = dict(s=0x21, z=0x21)
# what a quarter of each metatile shows: does the ground end above/below it, beside it, or only at the corner
SLICE = {}
for c, v in SETS.items():
    for i, n in enumerate(v):
        if i < 9: r, k = divmod(i, 3); SLICE[n] = tuple(((r == 0) if q < 2 else (r == 2), (k == 0) if q % 2 == 0 else (k == 2), False) for q in range(4))
        else: SLICE[n] = tuple((False, False, q == i-9) for q in range(4))

def classes(R):
    """The ground of each cell; ' ' for everything that is not one of these."""
    g = np.full(R.n.shape, ' ')
    for n in np.unique(R.n):
        c = CLASS.get(int(n))
        if c: g[(R.n == n) & (R.new == ' ')] = c
    for (s, n), c in EXTRA.items(): g[(R.n == n) & (R.new == ' ') & (R.src == s)] = c
    beh = R.behaviour(); g[np.isin(beh, (0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x19, 0x1A, 0x1B, 0x50, 0x51, 0x52, 0x53)) | (R.new == 'w')] = 'w'
    g[R.new == '='] = '='; m = np.isin(R.new, list(SETS)+list(SAFFRON)); g[m] = R.new[m]; return g

def same(a, b, dy=0):
    """Does ground a go on, without a border, into b (which lies dy below it)."""
    if a == b or a in 'pq' and b == 'p': return a != 'q' or b == 'q'
    if b == '=' and a in 'szdok': return True
    if a in 'szd' and b == 'w': return True  # the shore brings its own bank
    return {a, b} == {'s', 'z'} or a == 'k' and b in 'sz' and dy > 0 or a in 'sz' and b == 'k' and dy < 0

def quarters(g, y, x, c):
    """(above or below, beside, only the corner) for each quarter of the cell."""
    h, w = g.shape; at = lambda i, j: g[min(max(y+i, 0), h-1), min(max(x+j, 0), w-1)]; out = []
    for q in range(4):
        dy, dx = 2*(q//2)-1, 2*(q % 2)-1; v, u = not same(c, at(dy, 0), dy), not same(c, at(0, dx)); out.append((v, u, not v and not u and not same(c, at(dy, dx), dy)))
    return tuple(out)

def pick(c, k, q):
    """The metatile that has this quarter."""
    v, u, d = k; t = SETS.get(c) or SAFFRON[c]
    return t[9+q] if d else t[(q//2*6 if v else 3)+(q % 2*2 if u else 1)]

def thin(R):
    """Road left one cell wide by a cut. What the original already had so narrow stays."""
    new = (R.new != ' ') | (R.n != getattr(R, 'first', R.n)); new = np.pad(new, 1); new = sum(np.roll(new, (a, b), (0, 1)) for a in (-1, 0, 1) for b in (-1, 0, 1))[1:-1, 1:-1] > 0
    for _ in range(6):
        g = classes(R); road = np.isin(g, list('szdok')); p = np.pad(road | (R.new == ' ') & (R.n >= 640) & (R.col == 0), 1); full = p[:-1, :-1] & p[1:, :-1] & p[:-1, 1:] & p[1:, 1:]; ok = full[:-1, :-1] | full[1:, :-1] | full[:-1, 1:] | full[1:, 1:]; h, w = road.shape; edge = np.zeros_like(road); edge[[0, -1]] = True; edge[:, [0, -1]] = True
        c = road & ~ok & ~edge & new
        if not c.any(): return
        R.new[c] = '.'; R.col[c] = 0; new |= np.pad(c, 1)[:-2, 1:-1] | np.pad(c, 1)[2:, 1:-1] | np.pad(c, 1)[1:-1, :-2] | np.pad(c, 1)[1:-1, 2:]

def touch(R, rounds=2):
    """Original ground beside something that changed is drawn anew where its border is no longer right. The rest of it stays."""
    h, w = R.n.shape; R.part = getattr(R, 'part', {})
    for _ in range(rounds):
        g = classes(R); new = R.new != ' '; new |= R.n != getattr(R, 'first', R.n); n = 0; near = np.pad(new, 1); near = sum(np.roll(near, (a, b), (0, 1)) for a in (-1, 0, 1) for b in (-1, 0, 1))[1:-1, 1:-1] > 0; at = lambda y, x: 0 <= y < h and 0 <= x < w and new[y, x]
        for y, x in zip(*np.nonzero(near & (R.new == ' ') & np.isin(g, list(SETS)))):
            k = SLICE.get(int(R.n[y, x]))
            if k is None: continue
            if R.flip[y, x]: k = tuple(k[q ^ 1] for q in range(4))
            f = quarters(g, y, x, g[y, x]); out = list(k)
            for q in range(4):
                dy, dx = 2*(q//2)-1, 2*(q % 2)-1; v, u, d = at(y+dy, x), at(y, x+dx), at(y+dy, x+dx)
                if v or u or d: a, b = f[q][0] if v else k[q][0], f[q][1] if u else k[q][1]; out[q] = a, b, not a and not b and (f[q][2] if d or v or u else k[q][2])
            if tuple(out) != k: R.new[y, x] = g[y, x]; R.part[y, x] = tuple(out); n += 1
        if not n: break
    return R
