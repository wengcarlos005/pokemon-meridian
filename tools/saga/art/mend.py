"""Repairs a map made of original pieces where they were cut, joined or built over: whole trees only, and at every other place
that no original map shows, the borders that belong there. measure.py says which places those are."""
import numpy as np
from mapkit import NP
from measure import Sketch, View, measures, primary

r = lambda *a: [n for x in a for n in (range(x[0], x[1]+1) if isinstance(x, tuple) else [x])]
FAMILY = dict(lawn=r(1, 8, 9, 16, 17, (306, 308)), tall=[10, 13], sand=r((211, 213), (219, 221), (227, 229), (258, 261), (268, 270), (276, 278), (284, 286), 293, 294, 301, 302, 256, 257, (469, 471), 478, (485, 491), 504, 505, (507, 510), 512, 514, 517, 518, (520, 522), (524, 526), 528, 529, 536, 537, (576, 579), (584, 587), 592, 593, (600, 604), (608, 612)),
              dirt=r((208, 210), (216, 218), (224, 226), 254, 255, 262, 263), mowed=r((189, 191), 195, 196, (197, 199), (202, 207)), stone=r((357, 359), (365, 367), (373, 375), 405, 406, 413, 414), cobble=r((440, 444), (448, 452), (456, 458)), cliff=r((104, 109), (112, 115), 117, (120, 125), 178, 179, 186, 187),
              sea=r(272, 273, (288, 292), (296, 300), 304, 305, 472, 473, 474, 480, 481, 482, (464, 466), (513, 516), (544, 547)), pond=r((416, 418), (421, 426), (429, 436), 419, 420, (427, 428), (548, 550)), ledge=[135, 176, 177])
OF = {n: k for k, v in FAMILY.items() for n in v}; OF.update({14: 'lawn', 15: 'lawn', 11: 'tall', 12: 'tall'})
CHAR = {'.': 'lawn', ',': 'tall', 's': 'sand', 'z': 'sand', 'd': 'dirt', 'k': 'cobble', 'o': 'stone', 'm': 'mowed', '(': 'ledge', ')': 'ledge'}
MID = {28: 0, 29: 1, 30: 0, 31: 1, 250: 0, 251: 1}; FOOT = {20: 0, 21: 1, 22: 0, 23: 1, 36: 0, 37: 1, 38: 0, 39: 1}
ALIAS = {('ROUTE14', 744): 37}  # a tree with a bush beside it
HALF = {('ROUTE1', 698): 1, ('ROUTE1', 690): 0}  # half a tree with a fence before the other

def family(R, y, x):
    c = R.new[y, x]
    if c != ' ': return CHAR.get(c)
    return OF.get(int(R.n[y, x]))

def put(R, y, x, n, solid=None):
    """An original shared metatile in place of what is there."""
    R.n[y, x] = n; R.src[y, x] = 'PALLET_TOWN'; R.flip[y, x] = False; R.new[y, x] = ' '; R.mix.pop((y, x), None)
    if solid is not None: R.col[y, x] = solid; R.el[y, x] = 0 if solid else 3

def trees(R, g):
    """Every tree is two cells wide and two high, with its tip on the cell above."""
    h, w = R.h, R.w; half = np.array([[HALF.get((str(s), int(n)), -1) if c == ' ' else -1 for s, n, c in zip(*q)] for q in zip(R.src, R.n, R.new)]); wood = (g == 'T') | (half >= 0); part = np.full((h, w), -1); loose = set()
    for y, x in zip(*np.nonzero(wood)):
        n = int(R.n[y, x])
        if half[y, x] >= 0: part[y, x] = half[y, x] ^ int(R.flip[y, x]); continue
        if R.new[y, x] == ' ' and (n in MID or n in FOOT): part[y, x] = (n in FOOT)*2+((MID.get(n, FOOT.get(n))) ^ int(R.flip[y, x]))
        else: loose.add((y, x))
    old = part.copy()
    for y, x in zip(*np.nonzero(part >= 0)):
        k = part[y, x]; t, l = y-k//2, x-k % 2
        if any(0 <= t+a < h and 0 <= l+b < w and old[t+a, l+b] != a*2+b for a in (0, 1) for b in (0, 1)): loose.add((y, x))
    for c in loose: part[c] = -1
    fresh = set(loose)
    def fits(t, l, out):
        cells = [(t+a, l+b) for a in (0, 1) for b in (0, 1)]; inside = [c for c in cells if 0 <= c[0] < h and 0 <= c[1] < w]
        return (len(inside) == 4 or out) and all(c in loose for c in inside)
    def claim(t, l):
        for a in (0, 1):
            for b in (0, 1):
                if 0 <= t+a < h and 0 <= l+b < w: part[t+a, l+b] = a*2+b; loose.discard((t+a, l+b))
    for out in (0, 1):
        for y, x in sorted(loose):
            if (y, x) not in loose: continue
            c = [(sum(0 <= y-a+i < h and 0 <= x-b+j < w and part[y-a+i, x-b+j] == k for i, j, k in ((-1, 0, 2), (-1, 1, 3), (2, 0, 0), (2, 1, 1), (0, -1, 1), (0, 2, 0))), -a, -b) for a in (0, 1) for b in (0, 1) if fits(y-a, x-b, out)]
            if c: _, a, b = max(c) if out else max(c, key=lambda v: (v[1] == 0 and v[2] == 0, v)); claim(y+a, x+b)
    for y, x in loose: put(R, y, x, 5, 1); R.new[y, x] = 'B'
    R.tree = part; at = lambda y, x: part[y, x] if 0 <= y < h and 0 <= x < w else None
    for y, x in zip(*np.nonzero(part >= 0)):
        k = part[y, x]; side = x+1 if k % 2 else x-1; nb = not 0 <= side < w or part[y, side] >= 0
        if k > 1: under = at(y+1, x) == k-2 or y+1 == h and int(R.n[y, x]) in range(20, 24); n = (20 if nb else 22)+k-2 if under else (36 if nb else 38)+k-2
        else: n = (28 if nb else 30)+k
        by = 0 <= side < w and (R.new[y, side] != ' ' or (y, side) in fresh) and int(R.n[y, x]) not in (250, 251)
        if (y, x) in fresh or by or int(R.n[y, x]) != n and ((int(R.n[y, x]) in range(36, 40)) != (n in range(36, 40))): put(R, y, x, n, 1)
    # tips: 1 where the cell must show one it does not have
    R.tip = np.zeros((h, w), int)
    for y in range(h-1):
        for x in range(w):
            k = part[y+1, x]
            if k in (0, 1):
                if part[y, x] == k+2: continue
                if (y+1, x) in fresh or R.new[y, x] != ' ' or part[y, x] >= 0 or (y, x) in fresh: R.tip[y, x] = k+1
            elif R.new[y, x] == ' ' and int(R.n[y, x]) in (11, 12, 14, 15): put(R, y, x, 13 if R.n[y, x] < 13 else 1)

class Table:
    """The quarter tiles each family can use."""
    def __init__(self):
        M = self.M = measures()[True]; v = View(Sketch()); self.quarter = {}; self.option = {}
        for f, ids in FAMILY.items():
            self.option[f] = []
            for k in range(4):
                seen, out = set(), []
                for n in ids:
                    i = M.find(v.image(n)[k//2*8:k//2*8+8, k % 2*8:k % 2*8+8].copy())
                    if i >= 0 and i not in seen: seen.add(i); out.append((i, n))
                self.option[f].append(out)
        self.green = {}
    def lawn(self, i):
        """Which pixels of a quarter tile are plants or water."""
        if i not in self.green: q = self.M.quarters[self.M.sorts[i][0]].astype(int); self.green[i] = (q[..., 1] > q[..., 0]+20) | (q[..., 2] > q[..., 0]+20)
        return self.green[i]
TABLE = None

def quads(ts, ids): return measures()[True].quads(View(ts), ids, measures()[True].find)

def borders(R, q, rounds=8):
    """Chooses, for the cells with a wrong border, the quarters that meet all their neighbours."""
    global TABLE
    if TABLE is None: TABLE = Table()
    M = TABLE.M; h, w = R.h, R.w; no = lambda a, b, up: a >= 0 and b >= 0 and not M.meet(int(a), int(b), up)
    def wrong():
        out = set()
        for y, x in np.argwhere((q[:, :-1] >= 0) & (q[:, 1:] >= 0)).tolist():
            if not M.meet(int(q[y, x]), int(q[y, x+1]), 0): out |= {(y//2, x//2), (y//2, (x+1)//2)}
        for y, x in np.argwhere((q[:-1] >= 0) & (q[1:] >= 0)).tolist():
            if not M.meet(int(q[y, x]), int(q[y+1, x]), 1): out |= {(y//2, x//2), ((y+1)//2, x//2)}
        return out
    todo = wrong()
    for _ in range(rounds):
        changed = set()
        for y, x in sorted(todo):
            f = family(R, y, x)
            if f is None or R.tip[y, x]: continue
            Y, X = y*2, x*2; here = [int(q[Y+k//2, X+k % 2]) for k in range(4)]; opt = [[(here[k], None)]+[o for o in TABLE.option[f][k] if o[0] != here[k]] for k in range(4)]; E = []
            for k in range(4):
                a, b = Y+k//2, X+k % 2; up = q[a-1, b] if k < 2 and a else q[a+1, b] if k > 1 and a+1 < 2*h else -1; side = q[a, b-1] if k % 2 == 0 and b else q[a, b+1] if k % 2 and b+1 < 2*w else -1
                E.append(np.array([(no(up, i, 1) if k < 2 else no(i, up, 1))+(no(side, i, 0) if k % 2 == 0 else no(i, side, 0))+(0 if n is None else .02)+(4*float((TABLE.lawn(i) != TABLE.lawn(here[k])).mean()) if f == 'cliff' and n is not None and here[k] >= 0 else 0) for i, n in opt[k]], float))
            P = lambda a, b, up: np.array([[no(i, j, up)+(.05 if m != n else 0) for j, n in opt[b]] for i, m in opt[a]], float)
            H, L, V, W = P(0, 1, 0), P(2, 3, 0), P(0, 2, 1), P(1, 3, 1)
            A = E[0][:, None, None]+E[1][None, :, None]+H[:, :, None]+W[None]; B = E[2][None, :, None]+V[:, :, None]+L[None]; a1, b1 = A.argmin(1), B.argmin(1); T = A.min(1)+B.min(1)+E[3][None]
            now = E[0][0]+E[1][0]+E[2][0]+E[3][0]+H[0, 0]+L[0, 0]+V[0, 0]+W[0, 0]; i, l = np.unravel_index(T.argmin(), T.shape)
            if T[i, l] > now-.5: continue
            pick_ = (i, a1[i, l], b1[i, l], l); ids = []
            old = R.mix.get((y, x)) or ([int(R.n[y, x])]*4 if R.new[y, x] == ' ' and not R.flip[y, x] and R.n[y, x] < NP else None)
            for k, j in enumerate(pick_):
                n = opt[k][j][1]
                if n is None: n = next((n for i_, n in TABLE.option[f][k] if i_ == here[k]), None) or (old and old[k])
                ids.append(n)
            if None in ids: continue
            for k, j in enumerate(pick_): q[Y+k//2, X+k % 2] = opt[k][j][0]
            solid = bool(R.col[y, x]); el = int(R.el[y, x]); put(R, y, x, ids[0]); R.col[y, x], R.el[y, x] = solid, el
            if len(set(ids)) > 1: R.mix[y, x] = tuple(ids), f
            changed.add((y, x))
        if not changed: break
        todo = wrong()
    return todo

def mend(R, seed):
    """R: a finished remix.Remix. Returns how many cells still show something no original shows."""
    import remix
    import ground
    R.mix = {}
    for (s, n), k in ALIAS.items(): m = (R.src == s) & (R.n == n) & (R.new == ' '); R.n[m] = k; R.src[m] = 'PALLET_TOWN'
    under = np.zeros((R.h, R.w), bool); under[1:] = (R.new[:-1] == '=') & (R.new[1:] == ' ') & np.isin(R.n[1:], (299, 627)); R.new[under] = 'w'  # the foot of a pier
    ground.thin(R); ground.touch(R); trees(R, R.chars()); ts = Sketch(); m = remix.RMap(ts, R, seed, True); m.finish(ts); q = quads(ts, m.id); return borders(R, q)
