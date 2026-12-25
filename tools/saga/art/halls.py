"""Gyms, league rooms and towers of Johto: new floor plans put together from pieces of the original interiors."""
import numpy as np
from mapkit import Map
from original import source

class Hall(Map):
    """rows: per row either a whole row of the source, or (left, middle, right) cells with the middle repeated.
    stamps: ((x0, y0, x1, y1) of the source, ends included, [places]); a fifth number names another source map."""
    def __init__(self, src, rows, stamps=(), width=None, L=None, t1=None, t2=None, door=None, exits=None):
        s = self.src = source(src); self.w = width or s.w; self.h = len(rows); cell = lambda x, y, s=s: s.block[y, x]
        v = np.zeros((self.h, self.w), int)
        for y, r in enumerate(rows):
            if isinstance(r, int): v[y] = s.block[r, :self.w]
            else: v[y] = [cell(*r[0])]+[cell(*r[1])]*(self.w-2)+[cell(*r[2])]
        for (x0, y0, x1, y1, *other), places in stamps:
            o = source(other[0]) if other else s; assert (o.primary, o.secondary) == (s.primary, s.secondary)
            for x, y in places: v[y:y+y1-y0+1, x:x+x1-x0+1] = o.block[y0:y1+1, x0:x1+1]
        self.id, self.col, self.el = v & 1023, v >> 10 & 3, v >> 12; self.rows = ['.'*self.w]*self.h; self.wet()
        self.spots = {k: p for k, p in zip('L12', (L, t1, t2)) if p}; self.door = door; self.exits = [door]+[e for e in exits or () if e != door]  # the first is where the town door leads: the middle of the mat
        self.col[door[1], door[0]] = 0; self.el[door[1], door[0]] = 3
    def wet(self):
        """Water is only for swimmers."""
        beh = {int(n): self.src.art(int(n))[1] & 0x1FF for n in np.unique(self.id)}; self.rows = [''.join('w' if self.el[y, x] == 1 and beh[int(self.id[y, x])] in range(0x10, 0x18) else '.' for x in range(self.w)) for y in range(self.h)]
    def reach_with(self, taken, near=None):
        """Whether everybody in `taken` can still be spoken to, and nothing gets walled in, with all of them standing there."""
        whole = self.reach(self.door); keep = self.col.copy()
        for x, y in taken: self.col[y, x] = 1
        now = self.reach(self.door); self.col = keep; beside = lambda c: any((c[0]+a, c[1]+b) in now for a, b in ((0, 1), (0, -1), (1, 0), (-1, 0)))
        return whole-now <= set(taken) and all(beside(c) for c in taken) and (near is None or beside(near))
    def preview(self, path, scale=1):
        from PIL import Image
        o = np.zeros((self.h*16, self.w*16, 3), 'uint8')
        for y in range(self.h):
            for x in range(self.w):
                for k, (t, p, f, _) in enumerate(self.src.art(int(self.id[y, x]))[0]):
                    if f & 1024: t = t[:, ::-1]
                    if f & 2048: t = t[::-1]
                    q = o[y*16+(k % 4)//2*8:, x*16+k % 2*8:][:8, :8]; m = (t > 0) | (k < 4); q[m] = np.array(self.src.palette(min(p, 12)), 'uint8')[t][m]
        for c, (x, y) in {**self.spots, 'D': self.door}.items(): o[y*16+5:y*16+11, x*16+5:x*16+11] = dict(L=(255, 0, 0), D=(0, 0, 255)).get(c, (255, 0, 255))
        im = Image.fromarray(o); im.resize((im.width*scale, im.height*scale), 0).save(path)

def at(y, *xs): return [(x, y) for x in xs]
def bar(l, m, r, runs):
    """Low walls: (x0, x1, y) with an end piece on each side. l, m, r are columns of source cells, top to bottom."""
    out = []
    for x0, x1, y in runs: out += [((*c, *c), [(x, y+j)]) for x in range(x0, x1+1) for j, c in enumerate(l if x == x0 else r if x == x1 else m)]
    return out

def dojo():
    f = ((0, 9), (3, 9), (12, 9)); w = [((0, y), (3, y), (12, y)) for y in range(4)]
    return Hall('SAFFRON_CITY_DOJO', w+[f]*13+[((0, 14), (2, 14), (12, 14)), ((0, 15), (3, 15), (12, 15))], [
        ((1, 3, 1, 3), [(1, 3)]), ((1, 9, 1, 9), [(1, y) for y in range(4, 18)]), ((5, 1, 7, 3), [(6, 1)]), ((2, 1, 2, 2), [(3, 1)]), ((10, 1, 10, 2), [(11, 1)]),
        ((4, 7, 8, 11), [(5, 4)]), ((4, 7, 8, 7), [(1, 11), (9, 11)]), ((4, 9, 8, 9), [(1, 12), (9, 12)]), ((4, 11, 8, 11), [(1, 13), (9, 13)]),
        ((3, 12, 4, 14), at(8, 2, 11)+at(14, 5, 9)), ((5, 14, 7, 15), [(6, 17)])], 15, (7, 5), (3, 12), (11, 12), (7, 17), [(6, 17), (7, 17), (8, 17)])

def garden():
    g = ((0, 5), (2, 5), (12, 5)); tree = (5, 7, 5, 8)
    return Hall('CELADON_CITY_GYM', [((0, y), (2, y), (12, y)) for y in range(3)]+[g]*13+[((0, y), (2, y), (12, y)) for y in (15, 17, 18, 19)], [
        ((1, 0, 1, 2), [(1, 0)]), ((11, 0, 11, 2), [(13, 0)]), ((1, 5, 1, 5), [(1, y) for y in range(3, 16)]), ((1, 15, 1, 15), [(1, 16)]), ((1, 17, 1, 18), [(1, 17)]), ((4, 0, 8, 1), [(5, 0)]),
        ((5, 9, 7, 9), [(6, 10)]), ((2, 10, 10, 14), [(3, 11)]), ((5, 15, 7, 15), [(6, 16)]), (tree, at(5, 2, 3, 4, 5, 6, 8, 9, 10, 11, 12)+at(8, 2, 3, 4, 6, 7, 8, 9, 10, 12, 13)), ((1, 3, 1, 4), at(8, 1)), ((4, 5, 4, 5), at(4, 5, 9)+at(7, 3, 11)),
        ((4, 15, 4, 16), [(5, 16)]), ((8, 15, 8, 16), [(9, 16)]), ((5, 18, 7, 19), [(6, 18)])], 15, (7, 4), (4, 11), (10, 7), (7, 18), [(6, 18), (7, 18), (8, 18)])

def parlour():
    f = ((0, 4), (1, 17), (1, 17)); W = [((0, y), (1, y), (10, y)) for y in range(3)]
    return Hall('RUSTBORO_CITY_GYM', W+[f]*17+[((0, 4), (1, 17), (1, 17))], [
        ((3, 1, 7, 3), [(3, 1)]), ((2, 17, 2, 18), [(2, 17), (9, 17)]), ((5, 19, 6, 19), [(5, 20)])]
        + bar(((3, 5), (3, 6), (3, 7)), ((5, 5), (5, 6), (5, 7)), ((7, 14), (7, 9), (7, 10)), [(1, 4, 5), (7, 10, 5), (2, 9, 9), (0, 3, 13), (8, 11, 13)])
        , 12, (5, 2), (3, 8), (8, 12), (5, 20), [(5, 20), (6, 20)])

def graves():
    o = 'POKEMON_TOWER_7F'; gold, violet = (5, 12, 5, 12, o), (5, 9, 5, 9, o)
    clear = [((10, 8, 10, 8), [(x, y) for y in range(8, 16) for x in range(15, 21) if (y, x) not in ((13, 20), (14, 20), (15, 19), (15, 20))]+[(15, 16)]), ((11, 1, 11, 1), [(20, 7)]), ((9, 2, 9, 4, o), [(8, 3)]), ((13, 2, 13, 4, o), [(14, 3)])]
    return Hall('POKEMON_TOWER_1F', list(range(20)), clear+[
        (violet, at(6, 6, 7, 9, 10, 11, 12, 13, 15, 16)+at(8, 3, 4, 5, 7, 8, 9, 10, 14, 15, 17, 18, 19)+at(12, 3, 4, 6, 7, 15, 16, 18, 19)),
        (gold, at(10, 5, 6, 7, 9, 10, 11, 12, 13, 15, 16, 17)+at(14, 4, 5, 6, 8, 9, 10, 12, 13, 14, 16, 17, 18)+at(16, 7, 8, 14, 15))], 22, (11, 4), (13, 9), (9, 13), (11, 18))

def quarry():
    f = ((0, 5), (2, 5), (12, 5)); rock = (3, 7, 3, 7)
    return Hall('PEWTER_CITY_GYM', [((0, y), (2, y), (12, y)) for y in range(3)]+[((0, 4), (4, 3), (12, 4))]+[f]*11+[((0, 12), (2, 12), (12, 12)), ((0, 13), (2, 13), (12, 13)), ((0, 14), (2, 14), (12, 14)), ((0, 15), (2, 15), (12, 15))], [
        ((1, 0, 1, 2), [(1, 0)]), ((11, 0, 11, 2), [(13, 0)]), ((1, 7, 1, 7), [(1, y) for y in range(4, 15)]), ((6, 0, 6, 1), [(7, 0)]), ((4, 1, 5, 1), [(5, 1)]), ((7, 1, 8, 1), [(8, 1)]),
        ((4, 5, 8, 7), [(5, 5)]), (rock, at(4, 4, 10)+at(8, 2, 3, 4, 10, 11, 12)+at(10, 3, 5, 6, 7, 8, 9, 11)+at(12, 2, 4, 5, 9, 10, 12)+at(14, 3, 6, 8, 11)),
        ((4, 11, 4, 12), [(5, 14)]), ((8, 11, 8, 12), [(9, 14)]), ((5, 14, 7, 15), [(6, 17)])], 15, (7, 5), (2, 9), (12, 11), (7, 17), [(6, 17), (7, 17), (8, 17)])

def foundry():
    f = ((0, 13), (10, 13), (10, 13))
    return Hall('VIRIDIAN_CITY_GYM', [((8, 0), (8, 0), (8, 0)), ((8, 1), (8, 1), (8, 1)), ((8, 2), (8, 2), (8, 2))]+[f]*15+[((0, 22), (9, 22), (9, 22)), ((9, 23),)*3], [
        ((1, 1, 3, 3), [(6, 1)]), ((2, 0, 2, 0), [(7, 0)]), ((15, 19, 15, 20), [(5, 16), (9, 16)]), ((16, 22, 18, 23), [(6, 18)])]
        + bar(((5, 15), (5, 16)), ((9, 15), (9, 16)), ((13, 15), (13, 16)), [(0, 4, 5), (10, 14, 5), (3, 11, 8), (0, 5, 11), (9, 14, 11), (4, 10, 14)]), 15, (7, 2), (2, 7), (12, 10), (7, 18), [(6, 18), (7, 18), (8, 18)])

MAT = 19
def league(src, floor, cells, pillar, y0=0, hall=None):
    """A league hall `floor` rows deep between the two walls. cells: left, middle and right floor, and the shaded row under the wall."""
    l, m, r, top = cells; s = source(src); gap = [(4, y0+2), (8, y0+2)]
    rows = [y0, y0+1, y0+2, top]+[(l, m, r)]*(floor-1)+[y0+10, y0+11, y0+12]; hall = hall or {}
    st = [((*gap[0], *gap[0]), [(2, 2)]), ((*gap[1], *gap[1]), [(10, 2)]), ((5, y0+3, 7, y0+3), [(5, 3)]), ((4, y0+4, 8, y0+9), [(4, 4)])]+[(q, [(x+q[0]-pillar[0], y-2+q[1]-pillar[1]) for x, y in hall.get('at', ())]) for q in ((pillar[0], pillar[1], pillar[0], pillar[3]), (pillar[2], pillar[1]+1, pillar[2], pillar[3]))]
    h = Hall(src, rows, st, 13, hall.get('L', (6, 5)), hall.get('t1'), hall.get('t2'), (6, floor+5)); h.col[floor+4, 6] = 0; h.el[floor+3:floor+6, 6] = 3; h.col[floor+3, 6] = 0; h.id[floor+5, 6] = MAT
    return h
def frozen():
    return league('POKEMON_LEAGUE_LORELEIS_ROOM', 15, ((0, 5), (9, 5), (12, 5), ((0, 3), (9, 3), (12, 3))), (2, 7, 3, 9), hall=dict(at=at(6, 2, 10)+at(9, 2, 10)+at(12, 1, 3, 9, 11)+at(15, 2, 4, 8, 10)+at(17, 0, 6, 11), t1=(4, 12), t2=(9, 16), L=(6, 5)))
def den():
    return league('POKEMON_LEAGUE_LANCES_ROOM', 15, ((0, 8), (9, 8), (12, 8), ((0, 6), (9, 6), (12, 6))), (2, 10, 3, 12), 3, dict(at=at(6, 2, 10)+at(9, 1, 11)+at(12, 2, 4, 8, 10)+at(15, 1, 3, 5, 7, 9, 11)+at(17, 2, 10), t1=(4, 13), t2=(9, 16), L=(6, 5)))

def studio():
    f = ((0, 9), (2, 9), (10, 9)); drum = (1, 10, 1, 10)
    h = Hall('VERMILION_CITY_GYM', list(range(9))+[f]*13+[((0, 19), (2, 19), (10, 19)), ((0, 20), (2, 20), (10, 20))], [
        (drum, at(10, 0, 1, 2, 3, 7, 8, 9, 10)+at(12, 2, 3, 4, 5, 6, 7, 8)+at(14, 0, 1, 4, 5, 6, 9, 10)+at(16, 2, 3, 7, 8)), ((3, 16, 3, 17), [(3, 18)]), ((7, 16, 7, 17), [(7, 18)]), ((4, 19, 6, 20), [(4, 22)])],
        11, (5, 2), (2, 11), (8, 15), (5, 22), [(4, 22), (5, 22), (6, 22)])
    h.id[6, 3:8] = (0x293, 0x294, 0x281, 0x295, 0x296); h.id[7, 3:8] = (0x29B, 0x29C, 0x281, 0x29D, 0x29E); h.col[6:8, 4:7] = 0; h.el[6:8, 4:7] = 3
    return h

def summit(): return Hall('NAVEL_ROCK_SUMMIT', list(range(25)), (), None, (9, 13), None, None, (10, 18))
def ninja():
    f = ((0, 15), (1, 15), (14, 15))
    return Hall('FUCHSIA_CITY_GYM', [0, 1, ((0, 2), (2, 2), (14, 2))]+[f]*12+[((0, 20), (1, 20), (14, 20)), ((0, 21), (1, 21), (14, 21)), 22], [
        ((6, 12, 8, 14), [(6, 4)]), ((4, 18, 4, 19), at(4, 4, 10)+at(8, 2, 12)+at(12, 4, 10)), ((6, 21, 8, 22), [(6, 16)])], 15, (7, 5), None, None, (7, 16), [(6, 16), (7, 16), (8, 16)])
def ghosts(): return league('POKEMON_LEAGUE_AGATHAS_ROOM', 9, ((0, 5), (9, 5), (12, 5), ((0, 3), (9, 3), (12, 3))), (2, 7, 3, 9), hall=dict(at=at(5, 2, 10)+at(8, 1, 11)+at(11, 2, 10)))
def stones(): return league('POKEMON_LEAGUE_BRUNOS_ROOM', 11, ((0, 5), (9, 5), (12, 5), ((0, 3), (9, 3), (12, 3))), (2, 7, 3, 9), hall=dict(at=at(6, 1, 11)+at(9, 2, 10)+at(12, 1, 3, 9, 11)))
def ruins():
    h = Hall('EVER_GRANDE_CITY_PHOEBES_ROOM', list(range(14)), (), None, (6, 5), None, None, (6, 13), [(6, 13), (7, 13)]); h.id[13, 6:8] = 6, 7; return h
def throne(): return Hall('POKEMON_LEAGUE_CHAMPIONS_ROOM', list(range(16))+[19], (), None, (6, 8), None, None, (6, 16))

HALLS = {'Violet_Gym': dojo, 'Azalea_Gym': garden, 'Goldenrod_Gym': parlour, 'Ecruteak_Gym': graves, 'Cianwood_Gym': quarry, 'Olivine_Gym': foundry, 'Mahogany_Gym': frozen, 'Blackthorn_Gym': den,
         'Goldenrod_Radio': studio, 'Ecruteak_Tin': summit, 'SilverPath_Will': ghosts, 'SilverPath_Koga': ninja, 'SilverPath_Bruno': stones, 'SilverPath_Karen': ruins, 'SilverPath_Lance': throne}

if __name__ == '__main__':
    import sys
    from PIL import Image
    ims = []
    for k, f in HALLS.items():
        h = f(); far = h.reach(h.door); bad = [c for c, p in h.spots.items() if p not in far]; print(k, h.w, h.h, 'unreachable', bad) if bad else None
        h.preview(sys.argv[1]+f'/{k}.png'); ims.append(Image.open(sys.argv[1]+f'/{k}.png'))
    x = y = m = 0; o = Image.new('RGB', (1000, 2100), (60, 60, 60))
    for i in ims:
        if x+i.width > 1000: x, y, m = 0, y+m+8, 0
        o.paste(i, (x, y)); x += i.width+8; m = max(m, i.height)
    o.crop((0, 0, 1000, y+m)).resize((2000, (y+m)*2), 0).save(sys.argv[1]+'/halls.png')
