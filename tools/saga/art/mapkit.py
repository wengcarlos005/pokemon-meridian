"""Builds maps from text blueprints. Terrain borders are worked out quarter tile by quarter tile, and every new
combination is appended to the map's secondary tileset, so existing metatile ids never move."""
import functools, json, os, struct, subprocess
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../..'))
BASE = 'expansion-1.18.0'    # branch with the untouched base project

@functools.lru_cache(None)
def base(path): return subprocess.check_output(['git', '-C', ROOT, 'show', f'{BASE}:{path}'])
def write_pal(path, pal):
    with open(os.path.join(ROOT, path), 'w', newline='') as f:
        f.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c) for c in pal))

NP, NT = 640, 640            # metatiles / tiles in the primary set
BEHAVIOUR_WARP_DOOR = 0x69
# terrain on grass or water: rows of 3 (top-left .. bottom-right), then inner corners NW NE SW SE
SAND = dict(grass=(211, 212, 213, 219, 220, 221, 227, 228, 229), grass_in=(258, 259, 260, 261),
            water=(268, 269, 270, 276, 277, 278, 284, 285, 286), water_in=(293, 294, 301, 302))
WATER = dict(grass=(290, 291, 292, 298, 299, 300, 298, 299, 300), grass_in=(305, 304, 299, 299))
POND = dict(grass=(421, 422, 423, 429, 430, 431, 429, 430, 431), grass_in=(430, 430, 430, 430))
MOWED = dict(grass=(189, 190, 191, 197, 198, 199, 205, 206, 206), grass_in=(195, 196, 203, 204))
STONE = dict(grass=(357, 358, 359, 365, 366, 367, 373, 374, 375), grass_in=(413, 414, 405, 406))


class Tileset:
    """A secondary set that starts empty and grows as maps ask for metatiles. Palettes 7 to 11 are handed out on demand."""
    def __init__(self, name, palettes):
        self.name = name; self.dir = f'data/tilesets/secondary/{name}/'; os.makedirs(os.path.join(ROOT, self.dir, 'palettes'), exist_ok=True)
        self.tiles = [np.zeros((8, 8), int)]; self.meta = [[0]*8]; self.attr = [0]
        self.pmeta = [list(m) for m in struct.iter_unpack('<8H', base('data/tilesets/primary/general_frlg/metatiles.bin'))]
        self.pattr = list(struct.unpack('<640I', base('data/tilesets/primary/general_frlg/metatile_attributes.bin')))
        self.pal = dict(palettes); self.origin = {}; self.seen = {self.tiles[0].tobytes(): 0}; self.made = {}; self.stock = {}

    def colours(self, pal, origin):
        """Slot of a palette, added if the set does not have it yet."""
        for i, p in self.pal.items():
            if p == pal: self.origin.setdefault(origin, i); return i
        i = next((i for i in range(7, 13) if i not in self.pal), None); assert i, 'no palette left'
        self.pal[i] = pal; self.origin[origin] = i; return i

    def tile(self, a):
        """Tile entry (id and flips) for an 8x8 index image, reusing equal or mirrored tiles."""
        for f, b in ((0, a), (1024, a[:, ::-1]), (2048, a[::-1]), (3072, a[::-1, ::-1])):
            i = self.seen.get(np.ascontiguousarray(b).tobytes())
            if i is not None: return (i+NT) | f
        assert len(self.tiles) < 384, 'secondary tileset is full'
        self.tiles.append(a.copy()); self.seen[a.tobytes()] = len(self.tiles)-1
        return len(self.tiles)-1+NT

    def opaque(self, e):
        n = e & 1023
        if 508 <= n < 512: return False  # flowers: their picture in the file is a placeholder, the frames that move have holes
        if n >= NT: return bool(self.tiles[n-NT].all())
        if not hasattr(Tileset, 'shared'):
            import io
            Tileset.shared = np.array(Image.open(io.BytesIO(base('data/tilesets/primary/general_frlg/tiles.png')))) & 15
        return bool(Tileset.shared[n//16*8:n//16*8+8, n % 16*8:n % 16*8+8].all())

    def entry(self, n): return (self.pmeta[n], self.pattr[n]) if n < NP else (self.meta[n-NP], self.attr[n-NP])

    def add(self, entries, attr):
        k = (tuple(entries), attr)
        if k not in self.made:
            for n in range(NP):
                if tuple(self.pmeta[n]) == k[0] and self.pattr[n] == attr: self.made[k] = n; return n
            self.meta.append(list(entries)); self.attr.append(attr); self.made[k] = len(self.meta)-1+NP
            assert len(self.meta) <= 384
        return self.made[k]

    def save(self):
        n = len(self.tiles); h = (n+15)//16*8; a = np.zeros((h, 128), 'uint8')
        for i, t in enumerate(self.tiles): a[i//16*8:i//16*8+8, i % 16*8:i % 16*8+8] = t
        im = Image.fromarray(a, 'P'); im.putpalette([v for i in range(16) for v in (i*17,)*3])
        d = os.path.join(ROOT, self.dir); im.save(d+'tiles.png', bits=4)
        with open(d+'metatiles.bin', 'wb') as f: f.write(b''.join(struct.pack('<8H', *m) for m in self.meta))
        with open(d+'metatile_attributes.bin', 'wb') as f: f.write(struct.pack(f'<{len(self.attr)}I', *self.attr))
        for i in range(16): write_pal(f'{self.dir}palettes/{i:02}.pal', self.pal.get(i, [(0, 0, 0)]*16))
        print(self.name, len(self.tiles), 'tiles', len(self.meta), 'metatiles')


class Map:
    """rows: T tree  . grass  , tall grass  f flowers  s sand  m mowed grass  o stone  w water  = pier  ^ ledge  B bush  S sign"""
    def __init__(self, ts, rows, seed=1):
        assert len({len(r) for r in rows}) == 1, [len(r) for r in rows]
        self.ts, self.rows = ts, rows; self.h, self.w = len(rows), len(rows[0])
        self.id = np.zeros((self.h, self.w), int); self.col = np.zeros((self.h, self.w), int); self.el = np.full((self.h, self.w), 3)
        self.rng = np.random.default_rng(seed); self.terrain()

    def at(self, x, y): return self.rows[min(max(y, 0), self.h-1)][min(max(x, 0), self.w-1)]

    def kind(self, c): return {'s': 'sand', '=': 'pier', 'w': 'water', 'm': 'mowed', 'o': 'stone'}.get(c, 'grass')

    def blob(self, x, y, me, sets):
        """Each quarter takes its look from its own two neighbours and the diagonal between them."""
        q, top = [], []
        def side(dx, dy):  # two kinds of road meet with a rounded end each and a thread of grass between them
            k = self.kind(self.at(x+dx, y+dy)); return 'grass' if k != me and {k, me} <= {'sand', 'stone', 'mowed'} else k
        def other(k): return k != me and (k in sets) and k
        for j, dy in ((0, -1), (1, 1)):
            for i, dx in ((0, -1), (1, 1)):
                v, h, d = other(side(0, dy)), other(side(dx, 0)), other(side(dx, dy))
                k = v or h or d or next(iter(sets)); s = sets[k]
                n = s[k][(j*2 if v else 1)*3 + (i*2 if h else 1)] if v or h or not d else s[k+'_in'][j*2+i]
                e = self.ts.entry(n)[0]; q.append(e[j*2+i]); top.append(e[4+j*2+i])
        return q+top

    def ponds(self):
        """Water that touches neither a beach, a pier nor the edge of the map."""
        out, seen = set(), set()
        for y in range(self.h):
            for x in range(self.w):
                if self.rows[y][x] != 'w' or (x, y) in seen: continue
                body, todo, sea = {(x, y)}, [(x, y)], False
                while todo:
                    a, b = todo.pop(); sea |= a in (0, self.w-1) or b in (0, self.h-1)
                    for c, d in ((a+1, b), (a-1, b), (a, b+1), (a, b-1)):
                        k = self.at(c, d); sea |= k in 's='
                        if k == 'w' and 0 <= c < self.w and 0 <= d < self.h and (c, d) not in body: body.add((c, d)); todo.append((c, d))
                seen |= body; out |= set() if sea else body
        return out

    def terrain(self):
        ts = self.ts; calm = self.ponds()
        for y in range(self.h):
            for x in range(self.w):
                c = self.at(x, y); k = self.kind(c); n, col, el = 1, 0, 3
                if k == 'sand': n = ts.add(self.blob(x, y, 'sand', {'grass': SAND, 'water': SAND}), 0x21)
                elif k == 'mowed': n = ts.add(self.blob(x, y, 'mowed', {'grass': MOWED}), 0)
                elif k == 'stone': n = ts.add(self.blob(x, y, 'stone', {'grass': STONE}), 0)
                elif k == 'water': n, el = ts.add(self.blob(x, y, 'water', {'grass': POND if (x, y) in calm else WATER}), 0x22000410 if (x, y) in calm else 0x22000415), 1
                elif k == 'pier': n = 445 if self.at(x-1, y) != '=' else 447 if self.at(x+1, y) != '=' else 446
                elif c == 'T':  # two columns; the upper cell of the pair is the middle of the tree, the lower its foot
                    run = 0
                    while y-run-1 >= 0 and self.at(x, y-run-1) == 'T': run += 1
                    left = self.left(x, y); low = (y - self.origin(x, y)) % 2
                    nb = self.at(x-1 if left else x+1, y) == 'T'
                    if low: n = ((20, 21) if nb else (22, 23))[not left] if self.at(x, y+1) == 'T' and y+1 < self.h else ((36, 37) if nb else (38, 39))[not left]
                    else: n = ((28, 29) if nb else (30, 31))[not left]
                    if low and y+1 == self.h: n = ((20, 21) if nb else (22, 23))[not left]
                    col, el = 1, 0
                elif c == ',': n = 13
                elif c == 'f': n = 4
                elif c == 'B': n, col, el = 5, 1, 0
                elif c == 'S': n, col, el = 3, 1, 0
                elif c == '^':
                    n = 176 if self.at(x-1, y) != '^' else 177 if self.at(x+1, y) != '^' else 135; col, el = 1, 0
                else:
                    n = int(self.rng.choice([1, 1, 1, 8, 9, 17, 16]))
                    if self.at(x, y-1) == 'w' and y: n = 307
                if c != 'T' and self.at(x, y+1) == 'T' and y+1 < self.h:  # the tip of the tree below reaches this cell
                    tip = ts.pmeta[14 if self.left(x, y+1) else 15][4:]
                    e, a = ts.entry(n)
                    low = [v if t and v and ts.opaque(v) else b for b, v, t in zip(e[:4], e[4:], tip)]  # a border tile that hides its ground can be the ground
                    n = ts.add(low+[t or v for t, v in zip(tip, e[4:])], a & ~0x60000000)
                self.id[y, x], self.col[y, x], self.el[y, x] = n, col, el

    def origin(self, x, y):
        while y > 0 and self.at(x, y-1) == 'T': y -= 1
        return y
    def left(self, x, y):
        k = 0
        while x-k-1 >= 0 and self.at(x-k-1, y) == 'T': k += 1
        return k % 2 == 0

    def stamp(self, ids, x, y, solid=lambda x, y: True):
        for j in range(ids.shape[0]):
            for i in range(ids.shape[1]):
                self.id[y+j, x+i] = ids[j, i]
                if solid(i, j): self.col[y+j, x+i], self.el[y+j, x+i] = 1, 0

    def save(self, layout_id, border=None):
        p = os.path.join(ROOT, 'data/layouts/layouts.json')
        with open(p, encoding='utf-8') as f: t = json.load(f)
        l = next(v for v in t['layouts'] if v.get('id') == layout_id); l['width'], l['height'] = self.w, self.h
        with open(p, 'w', encoding='utf-8') as f: json.dump(t, f, indent=2, ensure_ascii=False); f.write('\n')
        v = self.id | self.col << 10 | self.el << 12
        with open(os.path.join(ROOT, l['blockdata_filepath']), 'wb') as f: f.write(v.astype('<u2').tobytes())

    def reach(self, start, water=False):
        """Cells that can be walked to from start (ledges only downwards)."""
        seen, todo = {start}, [start]
        while todo:
            x, y = todo.pop()
            for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                a, b = x+dx, y+dy
                if 0 <= a < self.w and 0 <= b < self.h and self.rows[b][a] == '^' and dy == 1: b += 1
                if not (0 <= a < self.w and 0 <= b < self.h) or (a, b) in seen or self.col[b, a]: continue
                if self.rows[b][a] == 'w' and not water: continue
                seen.add((a, b)); todo.append((a, b))
        return seen

    def preview(self, path, scale=2, mood='frlg'):
        ts = self.ts; now = list(struct.iter_unpack('<8H', open(os.path.join(ROOT, 'data/tilesets/primary/general_frlg/metatiles.bin'), 'rb').read())); prim = np.array(Image.open(os.path.join(ROOT, 'data/tilesets/primary/general_frlg/tiles.png'))) & 15
        def pal(f):
            v = open(os.path.join(ROOT, f)).read().split()[3:]; return np.array(list(map(int, v[:48]))).reshape(16, 3)
        P = {i: pal(f'data/tilesets/primary/general_{mood}/palettes/{i:02}.pal') for i in range(7)}; P.update({i: np.zeros((16, 3), int) for i in range(7, 13)}); P.update({i: np.array(p) for i, p in ts.pal.items()})
        def picture(n):
            q = ts.entry(n)[0]; o = np.zeros((16, 16, 3), 'uint8')
            for k, e in enumerate(q if any(q) or q is ts.meta[0] else now[n]):
                n = e & 1023; a = prim[n//16*8:n//16*8+8, n % 16*8:n % 16*8+8] if n < NT else ts.tiles[n-NT] if n-NT < len(ts.tiles) else np.zeros((8, 8), int)
                if e & 1024: a = a[:, ::-1]
                if e & 2048: a = a[::-1]
                c = P[min(e >> 12, 12)][a]; Y, X = (k % 4)//2*8, k % 2*8; m = (a > 0) | (k < 4); o[Y:Y+8, X:X+8][m] = c[m]
            return o
        ids, at = np.unique(self.id, return_inverse=True); o = np.array([picture(int(n)) for n in ids])[at.reshape(self.id.shape)].transpose(0, 2, 1, 3, 4).reshape(self.h*16, self.w*16, 3)
        im = Image.fromarray(o); im.resize((im.width*scale, im.height*scale), 0).save(path)
