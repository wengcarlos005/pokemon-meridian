"""Colour variants of the outdoor palettes: the same tiles under another climate."""
import colorsys, os
from mapkit import ROOT, write_pal

def shift(hue=0, sat=1, val=1, warm=0):
    def f(h, s, v): return (h+hue/360) % 1, min(s*sat, 1), min(v*val, 1)
    return f
def snow(h, s, v): return 210/360, max(0, .30*(1-v)+.03), min(1, .42+.62*v)
MOODS = dict(Cool=shift(12, .88, .97), Bright=shift(-8, 1.05, 1.06), Tropic=shift(11, 1.12, 1.03), Moss=shift(-14, .82, .92), Gold=shift(-32, .95, 1.03), Autumn=shift(-58, .95, 1.0), Snow=snow)

def make():
    src = 'data/tilesets/primary/general_frlg/palettes/'
    for name, f in MOODS.items():
        d = f'data/tilesets/primary/general_{name.lower()}/palettes/'; os.makedirs(os.path.join(ROOT, d), exist_ok=True)
        for i in range(16):
            pal = [tuple(map(int, l.split())) for l in open(os.path.join(ROOT, src, f'{i:02}.pal')).read().split('\n')[3:19]]; out = []
            for n, c in enumerate(pal):
                h, s, v = colorsys.rgb_to_hsv(*(x/255 for x in c))
                if n and i < 7 and 62 <= h*360 <= 175 and s > .18: c = tuple(int(round(x*255)) for x in colorsys.hsv_to_rgb(*f(h, s, v)))
                out.append(c)
            write_pal(f'{d}{i:02}.pal', out)

SYMBOL = lambda n: f'gTileset_General_{n}'
def graphics(): return '\n'.join(f'const u16 ALIGNED(4) gTilesetPalettes_General_{n}[][16] =\n{{\n'+''.join(f'    INCGFX_U16("data/tilesets/primary/general_{n.lower()}/palettes/{i:02}.pal", ".gbapal"),\n' for i in range(16))+'};\n' for n in MOODS)
def headers(): return '\n'.join(f'const struct Tileset gTileset_General_{n} =\n{{\n    .isCompressed = TRUE,\n    .isSecondary = FALSE,\n    .tiles = gTilesetTiles_General_Frlg,\n    .palettes = gTilesetPalettes_General_{n},\n    .metatiles = gMetatiles_General_Frlg,\n    .metatileAttributes = gMetatileAttributes_General_Frlg,\n    .callback = InitTilesetAnim_General_Frlg,\n}};\n' for n in MOODS)
if __name__ == '__main__': make()
