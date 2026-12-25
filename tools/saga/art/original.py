"""Buildings, cliffs and rooms cut out of the original FireRed and Emerald maps that ship with the base project.
Everything is read from the base branch, never from files this tool has written."""
import json, os, re, struct, functools
import numpy as np
from mapkit import base, NP

@functools.lru_cache(None)
def layouts(): return {l['id']: l for l in json.loads(base('data/layouts/layouts.json'))['layouts'] if l.get('id')}
@functools.lru_cache(None)
def _text(path): return base(path).decode()

def tileset_dir(name):
    if name in ('gTileset_General', 'gTileset_Building'): return f'data/tilesets/primary/{name[9:].lower()}/'
    symbol = re.search(rf'const struct Tileset {name}\b.*?\.tiles = (\w+)', _text('src/data/tilesets/headers.h'), re.S)[1]
    return re.search(symbol+r'\[\][^"]*"([^"]+)/tiles', _text('src/data/tilesets/graphics.h'))[1]+'/'

@functools.lru_cache(None)
def tileset(name, frlg):
    import io
    from PIL import Image
    d = tileset_dir(name); a = np.array(Image.open(io.BytesIO(base(d+'tiles.png')))).astype(int) & 15; h, w = a.shape
    pal = [[tuple(map(int, l.split())) for l in base(f'{d}palettes/{i:02}.pal').decode().split('\n')[3:19]] for i in range(16)]
    meta = np.frombuffer(base(d+'metatiles.bin'), '<u2').reshape(-1, 8); attr = np.frombuffer(base(d+'metatile_attributes.bin'), '<u4' if frlg else '<u2')
    return a.reshape(h//8, 8, w//8, 8).swapaxes(1, 2).reshape(-1, 8, 8), pal, meta, attr

EXTRA = {}  # secondary tileset: {metatile: (entries, attributes)}: what the new rooms put in places the original left empty
def extra(src, make):
    """Metatiles of the interior `src` that the originals never needed. make: name -> (entries, attributes). Returns name -> number."""
    s = source(src); d = EXTRA.setdefault(s.secondary, {}); names = EXTRA_NAMES.setdefault(s.secondary, {}); size = len(s.sets[1][2]); blank = [n+s.np for n in range(size) if not s.sets[1][2][n].any()][::-1] if s.frlg else [n+s.np for n in range(size, 512)]
    for k, v in make.items():
        if k not in names: names[k] = blank[len(names)]; d[names[k]] = v
    return {k: names[k] for k in make}
EXTRA_NAMES = {}
def save_extra():
    import os
    from mapkit import ROOT
    for name, d in EXTRA.items():
        p = tileset_dir(name); m = bytearray(base(p+'metatiles.bin')); a = bytearray(base(p+'metatile_attributes.bin'))
        w = 4 if len(a)*4 >= len(m) else 2  # the two games write attributes in different sizes
        for n, (e, attr) in sorted(d.items()): k = n-(640 if w == 4 else 512); m[k*16:k*16+16] = struct.pack('<8H', *e); a[k*w:k*w+w] = struct.pack('<I' if w == 4 else '<H', attr)
        open(os.path.join(ROOT, p, 'metatiles.bin'), 'wb').write(m); open(os.path.join(ROOT, p, 'metatile_attributes.bin'), 'wb').write(a)

class Source:
    """One original map: ids, collision and elevation by cell, and the art behind each id."""
    def __init__(self, layout):
        l = layouts()['LAYOUT_'+layout]; self.w, self.h = l['width'], l['height']; self.frlg = l.get('layout_version') == 'frlg'
        self.primary, self.secondary = l['primary_tileset'], l['secondary_tileset']; self.np = 640 if self.frlg else 512; self.npal = 7 if self.frlg else 6
        v = np.frombuffer(base(l['blockdata_filepath']), '<u2')[:self.w*self.h].reshape(self.h, self.w).astype(int)
        self.block, self.id, self.col, self.el = v, v & 1023, v >> 10 & 3, v >> 12
        self.border = struct.unpack('<4H', base(l['border_filepath'])[:8]); self.sets = [tileset(t, self.frlg) for t in (self.primary, self.secondary)]
    def art(self, n):
        """Eight (pixels, palette number, flips, tile number) and the attributes of metatile n."""
        n = int(n); s, k = self.sets[n >= self.np], n-(n >= self.np)*self.np; out = []; new = EXTRA.get(self.secondary, {}).get(n)
        for e in new[0] if new else s[2][k]:
            t, p = int(e) & 1023, int(e) >> 12; tiles = self.sets[t >= self.np][0]; i = t-(t >= self.np)*self.np
            out.append((tiles[i] if i < len(tiles) else np.zeros((8, 8), int), p, int(e) & 0xC00, t))
        a = new[1] if new else int(s[3][k]); return out, a if self.frlg else (a & 0xFF) | (a >> 12 & 3) << 29
    def palette(self, p): return self.sets[p >= self.npal][1][p]
source = functools.lru_cache(None)(Source)

# name: door column, door row (from the top), then the pieces, top to bottom: (map, left, top, right, bottom), ends included
BUILDINGS = {
 'center':    (2, 4, ('VIRIDIAN_CITY', 24, 22, 28, 26)),
 'mart':      (2, 3, ('VIRIDIAN_CITY', 34, 16, 37, 19)),
 'gym':       (3, 4, ('PEWTER_CITY', 12, 12, 18, 16)),
 'lab':       (3, 4, ('PALLET_TOWN', 13, 9, 19, 13)),
 'pallet':    (1, 4, ('PALLET_TOWN', 5, 3, 9, 7)),
 'viridian':  (1, 3, ('VIRIDIAN_CITY', 24, 8, 28, 11)),
 'school':    (1, 3, ('VIRIDIAN_CITY', 24, 15, 28, 18)),
 'pewter':    (1, 3, ('PEWTER_CITY', 32, 8, 36, 11)),
 'vermilion': (1, 3, ('VERMILION_CITY', 18, 14, 21, 17)),
 'sevii':     (1, 3, ('FOUR_ISLAND', 24, 11, 28, 14)),
 'celadon':   (1, 4, ('CELADON_CITY', 40, 25, 43, 29)),
 'store':     (2, 9, ('CELADON_CITY', 9, 5, 17, 14)),
 'silph':     (4, 8, ('SAFFRON_CITY', 29, 16, 37, 21), ('SAFFRON_CITY', 29, 28, 37, 30)),
 'tower':     (3, 9, ('ROUTE10', 15, 72, 21, 77), ('LAVENDER_TOWN', 15, 3, 21, 6)),
 'museum':    (5, 6, ('PEWTER_CITY', 12, 0, 22, 7)),
 'lighthouse':(None, None, ('SLATEPORT_CITY', 32, 51, 33, 54)),
 # used by the regions after Johto
 'devon':     (4, 8, ('RUSTBORO_CITY', 7, 7, 16, 15)),
 'gym_e':     (3, 4, ('RUSTBORO_CITY', 24, 15, 29, 19)),
 'grey':      (2, 4, ('RUSTBORO_CITY', 31, 15, 35, 19)),
 'beige':     (3, 4, ('RUSTBORO_CITY', 24, 30, 30, 34)),
 'hall':      (4, 5, ('RUSTBORO_CITY', 9, 25, 17, 30)),
 'flats':     (2, 8, ('RUSTBORO_CITY', 3, 43, 9, 51)),
 'contest':   (2, 4, ('SLATEPORT_CITY', 8, 8, 12, 12)),
 'harbor':    (3, 5, ('SLATEPORT_CITY', 25, 7, 31, 12)),
 'violet':    (1, 3, ('SLATEPORT_CITY', 4, 16, 7, 19)),
 'fanclub':   (2, 4, ('SLATEPORT_CITY', 2, 22, 6, 26)),
 'casino':    (3, 3, ('MAUVILLE_CITY', 5, 10, 11, 14)),
 'pink':      (1, 3, ('MAUVILLE_CITY', 18, 11, 21, 14)),
 'dept':      (4, 6, ('LILYCOVE_CITY', 23, 0, 31, 6)),
 'arena':     (3, 6, ('LILYCOVE_CITY', 20, 18, 26, 24)),
 'blue':      (1, 3, ('LILYCOVE_CITY', 35, 3, 38, 6)),
 'inn':       (1, 4, ('LILYCOVE_CITY', 36, 20, 41, 24)),
 'beach':     (1, 3, ('DEWFORD_TOWN', 7, 5, 10, 8)),
 'red':       (1, 3, ('LAVARIDGE_TOWN', 11, 12, 14, 15)),
 'green':     (1, 3, ('VERDANTURF_TOWN', 0, 11, 3, 14)),
 'yellow':    (1, 3, ('FALLARBOR_TOWN', 0, 3, 3, 6)),
 'hatch':     (1, 3, ('MOSSDEEP_CITY', 27, 6, 30, 9)),
 'space':     (4, 7, ('MOSSDEEP_CITY', 60, 8, 68, 15)),
 'league':    (5, 5, ('EVER_GRANDE_CITY', 13, 0, 23, 6)),
 'plateau':   (5, 6, ('INDIGO_PLATEAU_EXTERIOR', 6, 0, 16, 6)),
 'network':   (3, 5, ('ONE_ISLAND', 11, 0, 17, 5)),
 'brown':     (1, 3, ('OLDALE_TOWN', 4, 4, 7, 7)),
 'saffron':   (1, 4, ('SAFFRON_CITY', 21, 10, 24, 14)),
 'dojo':      (3, 4, ('SAFFRON_CITY', 37, 8, 42, 12)),
 'mansion':   (3, 3, ('CINNABAR_ISLAND', 5, 0, 11, 3)),
 'dome':      (3, 3, ('CINNABAR_ISLAND', 5, 6, 11, 9)),
}
def size(kind):
    r = BUILDINGS[kind][2:]; return r[0][3]-r[0][1]+1, sum(b-t+1 for _, _, t, _, b in r)

SCENERY = [*range(10, 40), *range(104, 206), *range(268, 303), 2, 3]  # trees, cliffs, lawns, shores and signs
@functools.lru_cache(None)
def ground(layout):
    """Numbers of the tiles that belong to the ground and scenery around the buildings of a map, not to the buildings."""
    s = source(layout); out = set(); inside = np.zeros_like(s.id, bool)
    for _, _, *parts in BUILDINGS.values():
        for l, x0, y0, x1, y1 in parts:
            if l == layout: inside[y0:y1+1, x0:x1+1] = True
    around = set(np.unique(s.id[~inside & (s.col == 0)]).tolist())
    for n in around | set(SCENERY if s.frlg else ()):
        a, _ = s.art(n)
        if n in SCENERY or not any(t.any() for t, *_ in a[4:]): out |= {num for t, p, f, num in a if t.any()}
    return out

@functools.lru_cache(None)
def pooled(kind):
    """A tileset has room for few palettes, so a building's sparse ones are put together: (tileset, number) -> (palette, new
    number of each colour). The palette of the door stays as it is, for the door animation."""
    dx, dy, *parts = BUILDINGS[kind]; use = {}; keep = set(); out = {}
    if dx is not None:
        l, x0, _, _, y1 = parts[-1]; s = source(l); d = door_table().get((s.secondary, int(s.id[y1-(size(kind)[1]-1-dy), x0+dx])))
        if d: keep = {(s.secondary, p) for p in d[2]}
    for l, x0, y0, x1, y1 in parts:
        s = source(l)
        for n in np.unique(s.id[y0:y1+1, x0:x1+1]):
            art = s.art(int(n))[0]; low = kind != 'lighthouse'
            for k, (t, p, f, _) in enumerate(art):
                if t.any() and _ not in ground(l) and not (s.frlg and p < 7) and (low or k > 3): use.setdefault((s.secondary, p), (s.palette(p), set()))[1].update(np.unique(t[t > 0]).tolist())
    pools = []
    for key, (pal, idx) in sorted(use.items(), key=lambda v: -len(v[1][1])):
        if key in keep: continue
        col = {pal[i] for i in idx}; pool = next((q for q in pools if len(q[0] | col) <= 15), None)
        if pool: pool[0].update(col); pool[1].append(key)
        else: pools.append((set(col), [key]))
    for col, keys in pools:
        if len(keys) == 1: continue
        new = [(0, 0, 0)]+sorted(col); new += [(0, 0, 0)]*(16-len(new))
        for key in keys: out[key] = new, np.array([0]+[new.index(c, 1) if i in use[key][1] else 0 for i, c in enumerate(use[key][0]) if i])
    return out

def borrow(ts, src, n, scenery, pools, bare=False, low=1):
    """The same metatile in tileset `ts` standing on grass (or on metatile `low`), copying the pixels and colours it needs."""
    parts, attr = src.art(n); out = []; grass = ts.entry(low)[0]; cut = [t.any() and num in scenery for t, _, _, num in parts]
    if n in (2, 3) or not any(t.any() and not c for (t, *_), c in zip(parts, cut)): return low
    if bare: cut[:4] = [True]*4
    if not any(cut) and src.frlg and n < NP: return n
    for k, (t, p, flip, number) in enumerate(parts):
        if cut[k]: out.append(grass[k] if k < 4 else 0); continue
        if not t.any(): out.append(0); continue
        pool = pools.get((src.secondary, p))
        if pool: out.append(ts.tile(pool[1][t]) ^ flip | ts.colours(pool[0], (src.secondary, p, 'pool')) << 12); continue
        pal = p if src.frlg and p < 7 else ts.colours(src.palette(p), (src.secondary, p))
        out.append((number | flip if src.frlg and number < NP else ts.tile(t) ^ flip) | pal << 12)
    return ts.add(out, attr)

def building(ts, kind, low=1):
    """Metatile ids, collision and elevation of a building, and the original of its door."""
    dx, dy, *parts = BUILDINGS[kind]; ids, col, el = [], [], []
    for layout, l, t, r, b in parts:
        s = source(layout)
        for y in range(t, b+1):
            ids.append([borrow(ts, s, int(n), ground(layout), pooled(kind), kind == 'lighthouse', low) for n in s.id[y, l:r+1]]); col.append(s.col[y, l:r+1]); el.append(s.el[y, l:r+1])
    ids, col, el = np.array(ids), np.array(col), np.array(el); door = None; col[ids == low], el[ids == low] = 0, 3
    if dx is not None:
        layout, l, t, r, b = parts[-1]; s = source(layout); door = s, int(s.id[b-(len(ids)-1-dy), l+dx]); col[dy, dx] = 0
        for y in range(len(ids)):
            for x in range(ids.shape[1]):
                if (y, x) != (dy, dx) and ts.entry(ids[y, x])[1] & 0x1FF == 0x69: col[y, x] = 1  # a second entrance stays shut
    return ids, col, el, door

def cliffs(rock):
    """Original cliff metatiles for a mask of rock cells: an outer edge, and a second step two cells further in."""
    h, w = rock.shape; out = np.zeros((h, w), int)
    def level(mask, table, inner):
        m = np.pad(mask, 1, mode='edge')
        for y in range(h):
            for x in range(w):
                if not mask[y, x]: continue
                n, s, e, o = (not m[y, x+1]), (not m[y+2, x+1]), (not m[y+1, x+2]), (not m[y+1, x])
                r, c = 0 if n else 2 if s else 1, 0 if o else 2 if e else 1
                if (r, c) != (1, 1): out[y, x] = table[r][c]
                else:
                    corner = [i for d, i in (((0, 0), 187), ((0, 2), 186), ((2, 0), 179), ((2, 2), 178)) if not m[y+d[0], x+d[1]]]
                    if corner: out[y, x] = corner[0]
                    elif not inner: out[y, x] = 113
    level(rock, ((104, 105, 106), (112, 113, 114), (120, 121, 122)), False)
    m = np.pad(rock, 2, mode='edge'); core = np.ones_like(rock)
    for dy in range(-2, 3):
        for dx in range(-2, 3): core &= m[2+dy:2+dy+h, 2+dx:2+dx+w]
    # only steps wide enough to read as a step
    keep = np.zeros_like(core)
    for y in range(h-2):
        for x in range(w-2):
            if core[y:y+3, x:x+3].all(): keep[y:y+3, x:x+3] = True
    level(keep, ((107, 108, 109), (115, 113, 117), (123, 124, 125)), True); return out

# ---- doors: which animation the base project plays for a door metatile
@functools.lru_cache(None)
def door_table():
    t = _text('src/field_door.c'); labels = dict(re.findall(r'#define (METATILE_\w+)\s+(0x[0-9A-Fa-f]+)', _text('include/constants/metatile_labels.h')))
    pal = {n: [int(v) for v in b.split(',') if v.strip()] for n, b in re.findall(r'(sDoorAnimPalettes_\w+)\[\] = \{([^}]*)\}', t)}
    return {(ts, int(labels[m], 16)): (snd, tiles, pal[p]) for m, ts, snd, tiles, p in re.findall(r'\.metatileNum = (METATILE_\w+),\s*\.tileset = &(\w+),\s*\.sound = (\w+),\s*\.size = DOOR_SIZE_1x1,\s*\.tiles = (\w+),\s*\.palettes = (\w+)', t) if m in labels}
