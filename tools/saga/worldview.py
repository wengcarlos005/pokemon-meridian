#!/usr/bin/env python3
"""Draws neighbouring outdoor maps side by side, as the player sees them: worldview.py START_MAP OUT.png [SCALE_DIVISOR]
`seams OUT.png` draws only the strips around each connection instead."""
import functools, glob, json, os, re, struct, sys
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../..'))
p = lambda *a: os.path.join(ROOT, *a)
LAYOUTS = {l['id']: l for l in json.load(open(p('data/layouts/layouts.json')))['layouts'] if l.get('id')}
MAPS = {}
for f in glob.glob(p('data/maps/*/map.json')):
    d = json.load(open(f)); MAPS[d['id']] = d


@functools.lru_cache(None)
def folders():
    t = open(p('src/data/tilesets/headers.h')).read()
    g = open(p('src/data/tilesets/graphics.h')).read()
    where = dict(re.findall(r'(gTilesetTiles_\w+)\[\] = INC\w+\("data/tilesets/([^"]+)/tiles', g))
    return {n: where.get(re.search(r'\.tiles = (\w+)', b)[1]) for n, b in re.findall(r'struct Tileset (\w+) =\s*\{(.*?)\};', t, re.S)}


@functools.lru_cache(None)
def tileset(name):
    d = p('data/tilesets', folders()[name])
    im = np.array(Image.open(d + '/tiles.png').convert('P') if False else Image.open(d + '/tiles.png')) & 15
    h = im.shape[0] // 8
    tiles = im[:h*8].reshape(h, 8, -1, 8).swapaxes(1, 2).reshape(-1, 8, 8)
    pals = [np.array(list(map(int, open(f'{d}/palettes/{i:02}.pal').read().split()[3:51]))).reshape(16, 3) for i in range(16)]
    meta = list(struct.iter_unpack('<8H', open(d + '/metatiles.bin', 'rb').read()))
    return tiles, pals, meta


@functools.lru_cache(None)
def sheet(prim, sec):
    frlg = 'Frlg' in prim
    nt, nm, npal = (640, 640, 7) if frlg else (512, 512, 6)
    a, b = tileset(prim), tileset(sec)
    pal = a[1][:npal] + b[1][npal:]
    cache = {}

    def metatile(n):
        if n in cache:
            return cache[n]
        out = np.zeros((16, 16, 3), 'uint8')
        src = a[2] if n < nm else b[2]
        i = n if n < nm else n - nm
        for k, e in enumerate(src[i] if i < len(src) else ()):
            t = e & 1023
            s = a[0] if t < nt else b[0]
            t = t if t < nt else t - nt
            if t >= len(s):
                continue
            c = s[t][:, ::-1] if e & 1024 else s[t]
            c = c[::-1] if e & 2048 else c
            y, x = k % 4 // 2 * 8, k % 2 * 8
            m = (c > 0) | (k < 4)
            out[y:y+8, x:x+8][m] = pal[min(e >> 12, 15)][c][m]
        cache[n] = out
        return out
    return metatile


@functools.lru_cache(None)
def draw(map_id):
    l = LAYOUTS[MAPS[map_id]['layout']]
    w, h = l['width'], l['height']
    v = np.frombuffer(open(p(l['blockdata_filepath']), 'rb').read(), '<u2')[:w*h].reshape(h, w) & 1023
    m = sheet(l['primary_tileset'], l['secondary_tileset'])
    return np.block([[[m(int(n))] for n in r] for r in v]) if False else np.concatenate([np.concatenate([m(int(n)) for n in r], 1) for r in v])


def place(start):
    at, todo = {start: (0, 0)}, [start]
    while todo:
        k = todo.pop(0)
        x, y = at[k]
        h, w = (s // 16 for s in draw(k).shape[:2])
        for c in MAPS[k].get('connections') or ():
            n = c['map']
            if n in at or c['direction'] not in ('up', 'down', 'left', 'right'):
                continue
            nh, nw = (s // 16 for s in draw(n).shape[:2])
            o = int(c['offset'])
            at[n] = {'up': (x+o, y-nh), 'down': (x+o, y+h), 'left': (x-nw, y+o), 'right': (x+w, y+o)}[c['direction']]
            todo.append(n)
    return at


def world(start):
    at = place(start)
    x0, y0 = min(x for x, _ in at.values()), min(y for _, y in at.values())
    x1 = max(x + draw(k).shape[1]//16 for k, (x, _) in at.items())
    y1 = max(y + draw(k).shape[0]//16 for k, (_, y) in at.items())
    out = np.zeros(((y1-y0)*16, (x1-x0)*16, 3), 'uint8')
    for k, (x, y) in at.items():
        a = draw(k)
        Y, X = (y-y0)*16, (x-x0)*16
        out[Y:Y+a.shape[0], X:X+a.shape[1]] = a
    return out, at, (x0, y0)


def seams(start):
    """(name a, name b, picture 20x14 cells) for each connection, centred on the part the player can cross."""
    out, at, (x0, y0) = world(start)
    done = []
    for k, (x, y) in at.items():
        h, w = (s // 16 for s in draw(k).shape[:2])
        for c in MAPS[k].get('connections') or ():
            n = c['map']
            if c['direction'] not in ('down', 'right') or n not in at:
                continue
            nx, ny = at[n]
            nh, nw = (s // 16 for s in draw(n).shape[:2])
            cx, cy = ((max(x, nx)+min(x+w, nx+nw))//2, ny) if c['direction'] == 'down' else (nx, (max(y, ny)+min(y+h, ny+nh))//2)
            X, Y = (cx-x0-11)*16, (cy-y0-8)*16
            X, Y = min(max(X, 0), out.shape[1]-352), min(max(Y, 0), out.shape[0]-256)
            done.append((k, n, out[Y:Y+256, X:X+352]))
    return done


if __name__ == '__main__':
    start, path = sys.argv[1:3]
    if len(sys.argv) > 3 and sys.argv[3] == 'seams':
        s = seams(start)
        cols = 4
        im = np.zeros(((len(s)+cols-1)//cols*264, cols*360, 3), 'uint8')
        for i, (a, b, pic) in enumerate(s):
            print(i, a, b)
            im[i//cols*264:i//cols*264+pic.shape[0], i % cols*360:i % cols*360+pic.shape[1]] = pic
        Image.fromarray(im).save(path)
    else:
        a, at, o = world(start)
        im = Image.fromarray(a)
        d = int(sys.argv[3]) if len(sys.argv) > 3 else 4
        im.resize((im.width//d, im.height//d), Image.BOX).save(path)
        print(im.size, {k: (x-o[0], y-o[1]) for k, (x, y) in at.items()})
