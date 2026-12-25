"""The audit's measure of the original maps, for the tools that draw new ones: a map is right when every pair of neighbouring
quarter tiles also meets somewhere in FireRed or Emerald."""
import collections, functools, os, subprocess, sys
import numpy as np
from mapkit import ROOT, BASE, NP, NT, Tileset, base as original_file
sys.path.insert(0, os.path.join(ROOT, 'tools/saga'))
import audit

BASE_DIR = os.path.join(ROOT, 'tools/saga/.cache/base'); PICKLE = os.path.join(ROOT, 'tools/saga/.cache/measures.pickle'); LAWN = (1, 8, 9, 16, 17)

@functools.lru_cache(None)
def measures():
    """{True: FireRed, False: Emerald}. Kept in .cache; made (about twenty seconds) when it is not there."""
    import pickle
    if not os.path.exists(BASE_DIR+'/src/data/tilesets/headers.h'):
        os.makedirs(BASE_DIR, exist_ok=True); a = subprocess.Popen(['git', '-C', ROOT, 'archive', BASE, 'data/layouts', 'data/tilesets', 'data/maps', 'src/data/tilesets'], stdout=subprocess.PIPE); subprocess.check_call(['tar', 'x', '-C', BASE_DIR], stdin=a.stdout)
    if not os.path.exists(PICKLE):
        P = audit.Project(BASE_DIR); M = {k: audit.Measure(P, k) for k in (True, False)}; learn(M[True]); f = f'{PICKLE}{os.getpid()}'
        for m in M.values(): del m.P
        with open(f, 'wb') as h: pickle.dump({k: m.__dict__ for k, m in M.items()}, h)
        os.replace(f, PICKLE)
    with open(PICKLE, 'rb') as h: D = pickle.load(h)
    M = {k: object.__new__(audit.Measure) for k in D}
    for k, m in M.items(): m.__dict__ = D[k]
    return M

def learn(M):
    """What else is right: plain grass of any grain where grass was, and every building of the originals standing on grass."""
    from original import BUILDINGS, building
    import remix; M.over = set()
    ts = Sketch(); v = View(ts); G = M.quads(v, np.array([LAWN])); lawn = sorted({int(i) for i in G.ravel()}); edges = [{M.edges(i)[k] for i in lawn} for k in range(4)]
    def same(S, i, j):
        a, b = {p for p, q in S if q in edges[j]}, {q for p, q in S if p in edges[i]}; S |= {(p, q) for p in a for q in edges[j]} | {(p, q) for p in edges[i] for q in b} | {(p, q) for p in edges[i] for q in edges[j]}
    same(M.H, 1, 0); same(M.V, 3, 2)
    for k in BUILDINGS:
        for low in [1, 277]+[remix.copy_(ts, 'SAFFRON_CITY', n, False) for n in (745, 748)]:
            ids = building(ts, k, low)[0]; M.pairs(M.quads(v, np.pad(ids, 1, constant_values=low)), M.H, M.V)
        M.over |= {M.edges(int(i))[2] for i in M.quads(v, ids)[0]}  # a building hides what is behind it
    # plans may be mirrored
    row = lambda b: np.frombuffer(b, 'uint8').reshape(-1, 3)[::-1].tobytes(); M.H |= {(b, a) for a, b in M.H}; M.V |= {(row(a), row(b)) for a, b in M.V}
    for q in list(M.quarters): M.quarter(np.ascontiguousarray(q[:, ::-1]))
    same(M.H, 1, 0); same(M.V, 3, 2); M.found.clear(); M.sorts.clear(); M.met.clear()

class Sketch(Tileset):
    """A tileset without limits, never saved: for measuring a map before it is packed."""
    def __init__(self):
        self.name = 'sketch'; self.tiles = [np.zeros((8, 8), int)]; self.meta = [[0]*8]; self.attr = [0]; self.pmeta, self.pattr = primary(); self.pal = {}; self.origin = {}; self.seen = {self.tiles[0].tobytes(): 0}; self.made = {(tuple(m), a): n for n, (m, a) in reversed(list(enumerate(zip(self.pmeta, self.pattr))))}; self.stock = {}
    def colours(self, pal, origin):
        for i, p in self.pal.items():
            if p == pal: self.origin.setdefault(origin, i); return i
        i = 7+len(self.pal); self.pal[i] = pal; self.origin[origin] = i; return i
    def tile(self, a):
        for f, b in ((0, a), (1024, a[:, ::-1]), (2048, a[::-1]), (3072, a[::-1, ::-1])):
            i = self.seen.get(np.ascontiguousarray(b).tobytes())
            if i is not None: return self.number(i) | f
        self.tiles.append(a.copy()); self.seen[a.tobytes()] = len(self.tiles)-1; return self.number(len(self.tiles)-1)
    def number(self, i): return NT+i % 384 | i//384 << 20  # numbers that do not fit in ten bits go on above the palette
    def pixels(self, e): i = (e & 1023)-NT+(e >> 20)*384; return self.tiles[i] if i < len(self.tiles) else self.tiles[0]
    def opaque(self, e): return not 508 <= (e & 1023) < 512 and bool((self.pixels(e) if (e & 1023) >= NT else shared()[0][e & 1023]).all())
    def add(self, entries, attr):
        k = (tuple(entries), attr)
        if k not in self.made: self.meta.append(list(entries)); self.attr.append(attr); self.made[k] = len(self.meta)-1+NP
        return self.made[k]

@functools.lru_cache(None)
def primary():
    import struct
    return [list(m) for m in struct.iter_unpack('<8H', original_file('data/tilesets/primary/general_frlg/metatiles.bin'))], list(struct.unpack('<640I', original_file('data/tilesets/primary/general_frlg/metatile_attributes.bin')))
@functools.lru_cache(None)
def shared():
    import io
    from PIL import Image
    im = np.array(Image.open(io.BytesIO(original_file('data/tilesets/primary/general_frlg/tiles.png')))) & 15; h = im.shape[0]//8
    pal = [np.array(list(map(int, original_file(f'data/tilesets/primary/general_frlg/palettes/{i:02}.pal').split()[3:51]))).reshape(16, 3) for i in range(7)]
    return im[:h*8].reshape(h, 8, -1, 8).swapaxes(1, 2).reshape(-1, 8, 8), pal

class View:
    """A tileset that is still being drawn (mapkit.Tileset), as the audit wants it."""
    frlg = True
    def __init__(self, ts): self.ts = ts; self.cache = {}
    def image(self, n):
        if n not in self.cache:
            tiles, pal = shared(); ts = self.ts; far = getattr(ts, 'pixels', None); out = np.zeros((16, 16, 3), 'uint8')
            for k, v in enumerate(ts.entry(n)[0]):
                t = v & 1023; p = v >> 12 & 255; c = tiles[t] if t < NT else far(v) if far else ts.tiles[t-NT] if t-NT < len(ts.tiles) else np.zeros((8, 8), int); c = c[:, ::-1] if v & 1024 else c; c = c[::-1] if v & 2048 else c
                q = pal[p] if p < 7 else np.array(ts.pal.get(p, [(0, 0, 0)]*16)); y, x = k % 4//2*8, k % 2*8; m = c > 0; out[y:y+8, x:x+8][m] = q[c][m]
            self.cache[n] = out
        return self.cache[n]

def seams(ts, ids):
    """(x, y, across): places, in quarter tiles, where a picture meets its right (0) or lower (1) neighbour as no original map does."""
    return measures()[True].seams(View(ts), ids)[0]
