"""Which palette entries paint window panes on each outdoor map: panes.py MAP..."""
import json, os, re, struct, sys, collections
from PIL import Image
from texture import PANES
maps = {l['name'].replace('_Layout', ''): l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'name' in l}

def load(name, kind):
    src = open('src/data/tilesets/headers.h').read(); g = re.search(name + r' =\n\{.*?\.tiles = (\w+)', src, re.S)[1]
    d = re.search(g + r'\[\] = INC\w+\("([^"]+)/tiles', open('src/data/tilesets/graphics.h').read())[1]
    im = Image.open(d+'/tiles.png'); w = im.width//8; px = im.load()
    pal = [[tuple(map(int, l.split())) for l in open(f'{d}/palettes/{i:02}.pal').read().split('\n')[3:19]] for i in range(13)]
    m = open(d+'/metatiles.bin', 'rb').read()
    return (lambda i: [px[i % w*8+x, i//w*8+y] & 15 for y in range(8) for x in range(8)] if i < w*(im.height//8) else []), pal, struct.unpack(f'<{len(m)//2}H', m)

if __name__ == '__main__':
    for n in sys.argv[1:]:
        l = maps[n]; P = load(l['primary_tileset'], 'primary'); Q = load(l['secondary_tileset'], 'secondary')
        b = open(l['blockdata_filepath'], 'rb').read(); C = collections.Counter()
        for v in struct.unpack(f'<{len(b)//2}H', b):
            mt = v & 1023; src, k = (P, mt) if mt < 640 else (Q, mt-640)
            for t in src[2][k*8:k*8+8]:
                ti, p = t & 1023, t >> 12; ts = P[0](ti) if ti < 640 else Q[0](ti-640); pl = (P if p < 7 else Q)[1][p]
                for c in set(ts):
                    if c and pl[c] in PANES: C[p, c] += ts.count(c)
        print(n, l['secondary_tileset'], *(f'{p}:{c}={v}' for (p, c), v in sorted(C.items()) if v > 8))
