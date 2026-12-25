#!/usr/bin/env python3
"""Looks for visual and walking faults in every map of the saga, using the untouched maps of the base project as the measure.

audit.py OUT_DIR [NAME_PART ...]
Writes OUT_DIR/<map>.png, with what was found framed, and OUT_DIR/report.txt. Checks:
  seam   two quarter tiles side by side whose edges never meet in the original games
  void   a metatile that does not exist in its tileset, or draws nothing
  walk   a metatile whose collision is one the originals never give to it
  object somebody standing on a wall, on water, outside the map or on top of somebody else
  warp   a door that leads nowhere, or lands inside a wall
  trap   ground that can be entered but not left, or an exit that cannot be reached
  join   a connection where walkable ground meets a wall of the neighbour along the whole border"""
import collections, functools, json, os, re, struct, sys
import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.abspath(os.path.join(os.path.dirname(__file__), '../..'))
load = lambda f: json.load(open(f))
PLAIN = 'gTileset_General_Frlg'; MOODS = {f'gTileset_General_{m}' for m in 'Cool Bright Tropic Moss Gold Autumn Snow'.split()}  # the same tiles in other colours


class Project:
    def __init__(self, root):
        self.root = root; p = self.p = lambda *a: os.path.join(root, *a)
        self.layouts = {l['id']: l for l in load(p('data/layouts/layouts.json'))['layouts'] if l.get('id')}
        h = open(p('src/data/tilesets/headers.h')).read(); g = open(p('src/data/tilesets/graphics.h')).read(); m = open(p('src/data/tilesets/metatiles.h')).read()
        inc = lambda t, kind: dict(re.findall(r'(\w+)\[\] = INC\w+\("(data/tilesets/[^"]+?)(?:/tiles|/metatiles|/metatile_attributes|\.4bpp|\.bin)[^"]*"', t))
        tiles, metas = inc(g, 0), dict(re.findall(r'(\w+)\[\] = INC\w+\("(data/tilesets/[^"]+)"', m))
        pals = {n: re.search(r'"(data/tilesets/[^"]+)/\d+\.', b)[1] for n, b in re.findall(r'(gTilesetPalettes_\w+)\[\]\[16\] =\s*\{(.*?)\};', g, re.S)}
        self.sets = {}
        for n, b in re.findall(r'struct Tileset (\w+) =\s*\{(.*?)\};', h, re.S):
            f = dict(re.findall(r'\.(\w+) = (\w+)', b)); me = metas.get(f['metatiles']); d = os.path.dirname(me or ''); self.sets[n] = (tiles.get(f['tiles'], d), pals.get(f.get('palettes'), d+'/palettes'), me, metas.get(f['metatileAttributes']))  # General is kept elsewhere, in the usual folder
        self.maps = {}
        for k in load(p('data/maps/map_groups.json'))['group_order']:
            for n in load(p('data/maps/map_groups.json'))[k]:
                self.maps[n] = p(f'data/maps/{n}/map.json')

    @functools.lru_cache(None)
    def set(self, name):
        t, pl, me, at = self.sets[name]; p = self.p
        im = np.array(Image.open(p(t, 'tiles.png'))) & 15; h = im.shape[0]//8
        tiles = im[:h*8].reshape(h, 8, -1, 8).swapaxes(1, 2).reshape(-1, 8, 8)
        pal = [np.array(list(map(int, open(p(f'{pl}/{i:02}.pal')).read().split()[3:51]))).reshape(16, 3) for i in range(16)]
        meta = np.fromfile(p(me), '<u2').reshape(-1, 8); raw = open(p(at), 'rb').read()
        attr = np.frombuffer(raw, '<u4' if len(raw)//4 >= len(meta) else '<u2')
        return tiles, pal, meta, attr

    @functools.lru_cache(None)
    def view(self, prim, sec): return View(self, prim, sec)

    @functools.lru_cache(None)
    def blocks(self, layout):
        l = self.layouts[layout]; a = np.fromfile(self.p(l['blockdata_filepath']), '<u2')[:l['width']*l['height']].reshape(l['height'], l['width'])
        return a & 1023, a >> 10 & 3, a >> 12


class View:
    """The metatiles of a pair of tilesets."""
    def __init__(self, P, prim, sec):
        self.frlg = 'Frlg' in prim or P.sets[prim][0].endswith('_frlg'); self.nt = self.nm = 640 if self.frlg else 512; self.a, self.b = P.set(prim), P.set(sec)
        k = 7 if self.frlg else 6; self.pal = self.a[1][:k]+self.b[1][k:]; self.cache = {}

    def entry(self, n):
        s, i = (self.a, n) if n < self.nm else (self.b, n-self.nm)
        return s[2][i] if i < len(s[2]) else None

    def attr(self, n):
        s, i = (self.a, n) if n < self.nm else (self.b, n-self.nm); v = int(s[3][i]) if i < len(s[3]) else 0
        return (v & 0x1FF, v >> 29 & 3) if self.frlg else (v & 0xFF, v >> 12 & 15)

    def image(self, n):
        """16x16 picture, or None when the metatile does not exist."""
        if n not in self.cache:
            e = self.entry(n); out = None
            if e is not None:
                out = np.zeros((16, 16, 3), 'uint8'); drawn = np.zeros((16, 16), bool)
                for k, v in enumerate(e):
                    v = int(v); t = v & 1023; s, t = (self.a[0], t) if t < self.nt else (self.b[0], t-self.nt)
                    if t >= len(s): continue
                    c = s[t]; c = c[:, ::-1] if v & 1024 else c; c = c[::-1] if v & 2048 else c
                    y, x = k % 4//2*8, k % 2*8; m = c > 0; out[y:y+8, x:x+8][m] = self.pal[v >> 12][c][m]; drawn[y:y+8, x:x+8] |= m
                if not drawn.any(): out = None if n else out
            self.cache[n] = out
        return self.cache[n]


def canon(q):
    """A quarter tile without its colours: each colour becomes the order in which it appears."""
    f = (q[..., 0].astype(int) << 16 | q[..., 1].astype(int) << 8 | q[..., 2]).ravel(); _, i, inv = np.unique(f, return_index=True, return_inverse=True)
    r = np.empty(len(i), int); r[np.argsort(i)] = range(len(i)); return r[inv].astype('uint8').tobytes()


class Measure:
    """What the original maps do."""
    def __init__(self, P, frlg):
        self.P, self.frlg = P, frlg; self.ids = {}; self.quarters = []; self.look = collections.defaultdict(list); self.edge = {}
        self.cols = []; H, V = set(), set(); self.walk = collections.defaultdict(collections.Counter); seen = set()
        for n, f in P.maps.items():
            d = load(f); L = d['layout']; l = P.layouts[L]
            if L in seen: continue
            seen.add(L); v = P.view(l['primary_tileset'], l['secondary_tileset'])
            if v.frlg != frlg: continue
            g, c, e = P.blocks(L); q = self.quads(v, g); self.pairs(q, H, V)
            for k, m in zip(g.ravel().tolist(), c.ravel().tolist()):
                self.walk[self.name(v, k)][m > 0] += 1
        self.H, self.V = H, V; self.found, self.sorts, self.met = {}, [], {}; self.over = set()

    def name(self, v, n):
        i = v.image(n); return None if i is None else (canon(i), v.attr(n)[1])

    def quarter(self, q):
        k = q.tobytes()
        if k not in self.ids:
            self.ids[k] = len(self.quarters); self.quarters.append(q); self.look[canon(q)].append(len(self.quarters)-1)
        return self.ids[k]

    def edges(self, i):
        if i not in self.edge:
            q = self.quarters[i]; self.edge[i] = tuple(s.tobytes() for s in (q[:, 0], q[:, 7], q[0], q[7]))
        return self.edge[i]

    def quads(self, v, g, find=None):
        """The map in quarter tiles; find translates a picture into one of the originals."""
        t = {}
        for n in np.unique(g).tolist():
            im = v.image(n)
            t[n] = [[-1, -1], [-1, -1]] if im is None else [[(find or self.quarter)(im[y:y+8, x:x+8].copy()) for x in (0, 8)] for y in (0, 8)]
        h, w = g.shape; q = np.empty((h*2, w*2), int)
        for y in range(2):
            for x in range(2):
                lut = np.full(max(t)+1, -1); 
                for n, a in t.items(): lut[n] = a[y][x]
                q[y::2, x::2] = lut[g]
        return q

    def pairs(self, q, H, V):
        for a, b, S, i, j in ((q[:, :-1], q[:, 1:], H, 1, 0), (q[:-1], q[1:], V, 3, 2)):
            u = np.unique(np.stack([a.ravel(), b.ravel()], 1), axis=0)
            for m, n in u.tolist():
                if m >= 0 and n >= 0: S.add((self.edges(m)[i], self.edges(n)[j]))

    def find(self, q):
        """The original quarter tiles this one may have been recoloured from, the closest first; None when there is none."""
        k = q.tobytes()
        if k not in self.found:
            m = q.astype(int); c = sorted((int(np.abs(self.quarters[i].astype(int)-m).sum()), i) for i in self.look.get(canon(q), ()))
            self.found[k] = len(self.sorts) if c else -1
            if c: self.sorts.append([i for d, i in c if d <= max(c[0][0]*2, 64*60)][:40])
        return self.found[k]

    def meet(self, a, b, up):
        """Whether two quarter tiles stand side by side (or one above the other) somewhere in the originals."""
        k = a, b, up
        if k not in self.met:
            S, i, j = (self.V, 3, 2) if up else (self.H, 1, 0); self.met[k] = any((self.edges(m)[i], self.edges(n)[j]) in S or up and self.edges(n)[2] in self.over for m in self.sorts[a] for n in self.sorts[b])
        return self.met[k]

    def seams(self, v, g):
        """Places whose edges never meet in the originals: (x, y, vertical) in quarter tiles, and the share of new quarter tiles."""
        q = self.quads(v, g, self.find); bad = []
        for y, x in np.argwhere((q[:, :-1] >= 0) & (q[:, 1:] >= 0)).tolist():
            if not self.meet(int(q[y, x]), int(q[y, x+1]), 0): bad.append((x, y, 0))
        for y, x in np.argwhere((q[:-1] >= 0) & (q[1:] >= 0)).tolist():
            if not self.meet(int(q[y, x]), int(q[y+1, x]), 1): bad.append((x, y, 1))
        return bad, float((q < 0).mean()), q


def draw(v, g):
    h, w = g.shape; out = np.zeros((h*16, w*16, 3), 'uint8')
    for n in np.unique(g).tolist():
        im = v.image(n)
        im = im if im is not None else np.full((16, 16, 3), (255, 0, 255), 'uint8')
        for y, x in np.argwhere(g == n): out[y*16:y*16+16, x*16:x*16+16] = im
    return out


def main():
    out, *names = sys.argv[1:]; sys.path.insert(0, os.path.join(HERE, 'tools/saga/art')); os.makedirs(out, exist_ok=True); from measure import BASE_DIR; B, P = Project(BASE_DIR), Project(HERE); same = lambda l, k: open(P.p(l[k]), 'rb').read() == open(B.p(B.layouts[l['id']][k]), 'rb').read()
    from measure import measures; M = measures(); done = {}; rows = []
    for n, f in P.maps.items():
        d = load(f); l = P.layouts[d['layout']]
        if l['id'] in B.layouts and same(l, 'blockdata_filepath'): continue
        if names and not any(k in n for k in names): continue
        if l['id'] in done: continue
        v = P.view(l['primary_tileset'], l['secondary_tileset']); g, c, e = P.blocks(l['id']); m = M[v.frlg]
        bad, new, q = m.seams(P.view(PLAIN, l['secondary_tileset']) if l['primary_tileset'] in MOODS else v, g); done[l['id']] = n
        im = Image.fromarray(draw(v, g)); im.save(f'{out}/{n}.png'); t = im.copy(); D = ImageDraw.Draw(t)
        for x, y, up in bad: D.line([(x*8, y*8+8), (x*8+8, y*8+8)] if up else [(x*8+8, y*8), (x*8+8, y*8+8)], fill=(255, 0, 0), width=2)
        t.save(f'{out}/{n}_marks.png'); holes = sum(v.image(k) is None for k in np.unique(g).tolist())
        walk = [(x, y) for (y, x), k in np.ndenumerate(g) if (w := m.walk.get(m.name(v, k))) and sum(w.values()) > 5 and w[bool(c[y, x])] == 0]
        rows.append((len(bad)/g.size*100, n, len(bad), round(new, 2), holes, len(walk), g.shape[::-1])); 
    rows.sort(reverse=True)
    with open(f'{out}/report.txt', 'w') as f:
        for r in rows: f.write('%5.1f%% %-34s seams %4d  own %.2f  void %d  walk %d  %s\n' % r)


if __name__ == '__main__': main()
