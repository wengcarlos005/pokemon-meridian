"""The outdoor maps of Johto on the ground plans of the original games, made like those of the later regions (regions.py).
johto.py puts its people, signs and scripts on them.  usage: johto_land.py PREVIEW_DIR"""
import copy, os, sys
import numpy as np
import regions, moods, towns
from regions import Region, BACK

def town(name, n, rows, **k): return dict(k, t='town', name=name, n=n, rows=rows)
def route(name, n, biome, **k): return dict(k, t='route', name=name, n=n, biome=biome)
PLACES = dict(
    NewBark=town('NEW BARK TOWN', 0, ['lab>Lab center>Center', 'pallet'], fill='w', pier=True, map="vermilion'"),
    Route29=route('ROUTE 29', 0, 'meadow', map="r11"),
    Cherrygrove=town('CHERRYGROVE CITY', 0, ['center>Center mart>Mart', 'pallet'], fill='w', map="cinnabar'"),
    Route31=route('ROUTE 31', 0, 'woods', map="r1 r2s'"),
    Violet=town('VIOLET CITY', 1, ['gym>Gym tower>-', 'center>Center mart>Mart pewter>House'], map="pewter"),
    Route33=route('ROUTE 33', 1, 'mountain', map="r3"),
    Azalea=town('AZALEA TOWN', 1, ['gym>Gym center>Center', 'mart>Mart school>House'], map="three' cerulean'"),
    Route35=route('ILEX FOREST', 2, 'jungle', mood='Moss', map="forest"),
    Goldenrod=town('GOLDENROD CITY', 2, ['store>Tower silph>Radio', 'gym>Gym center>Center mart>Mart celadon>House celadon>House2'], map="saffron'"),
    Route37=route('ROUTE 37', 3, 'woods', mood='Autumn', map="r14 r1'"),
    Ecruteak=town('ECRUTEAK CITY', 3, ['tower>Tin gym>Gym', 'center>Center mart>Mart sevii>House'], mood='Autumn', map="celadon'"),
    Route38=route('ROUTE 38', 4, 'meadow', mood='Autumn', map="r16' r7"),
    Olivine=town('OLIVINE CITY', 4, ['gym>Gym center>Center', 'mart>Mart vermilion>House lighthouse'], fill='w', pier=True, map="vermilion"),
    Cianwood=town('CIANWOOD CITY', 4, ['gym>Gym center>Center', 'beach'], fill='w', pier=True, map="four'"),
    Route42=route('ROUTE 42', 6, 'mountain', map="r4'"),
    Mahogany=town('MAHOGANY TOWN', 6, ['gym>Gym', 'mart>Mart center>Center'], map="fuchsia'"),
    Route44=route('ICE PATH', 7, 'ice', mood='Snow', map="r9"),
    Blackthorn=town('BLACKTHORN CITY', 7, ['gym>Gym center>Center', 'mart>Mart pewter>House'], fill='R', mood='Cool', map="three"),
    Route45=route('ROUTE 45', 8, 'canyon', map="kindle"),
    SilverPath=town('SILVER PATH', 8, ['league>Will', 'center>Center'], fill='R', grass=True, map="cerulean'"),
)

class Land(Region):
    def __init__(self, links):
        import types
        self.key, self.name, self.const, self.bank, self.gyms = 'johto', 'Johto', 'JOHTO', 8, 8; self.places = PLACES; self.order = list(PLACES)
        self.d = types.SimpleNamespace(); self.D = dict(start='NewBark', mood='Plain'); self.links = links; self.problems = []; self.maps = {}
    def build(self):
        self.plans()
        for k, v in self.places.items():
            if v.get('grass'): meadow(self.plan[k])
        base = regions.Tileset('johto_1_frlg', {}); self.draw(base); n = len(base.meta)
        for b in ('center', 'mart', 'gym'): regions.stock(base, b)
        self.pack(base); self.limit = regions.mapkit.NP+n
        print('johto', len(self.m), 'maps', n, 'terrain metatiles;', [(len(s.tiles), len(s.meta), s.mood, ' '.join(sorted(s.stock))) for s in self.sets])
        for a, s, b in self.links:
            for k, q, o in ((a, s, b), (b, BACK[s], a)):
                A, B = self.m[a].set, self.m[b].set; e = regions.johto.edge(self.m[k], q)
                bad = [int(v) for v in np.unique(e) if v >= self.limit and A is not B and not (int(v)-640 < min(len(A.meta), len(B.meta)) and A.entry(int(v)) == B.entry(int(v)))]
                self.check(not bad, k, 'building too close to the edge', q, bad[:4])
        for k, m in self.m.items(): m.port = self.plan[k].port; m.walk = self.plan[k].walk
        return self

    def remix(self, k, v, sides, i):
        """As in the other regions, but going down the list until a choice works."""
        from remix import compose, choose; from mend import mend
        B = self.known(); key = f'johto.{k}'; s = ''.join(sorted(sides)); rng = np.random.default_rng([self.bank, i, v.get('seed', 0)]); used = {}
        if 'map' in v: names = [v['map'].split()]
        elif B.get(key, [0])[0] == s: names = [B[key][1]]
        else:
            for q in B.values():
                for n in [x.rstrip("'") for x in q[1]]+[' '.join(x.rstrip("'") for x in q[1])]: used[n] = used.get(n, 0)+(5 if q in [b for a, b in B.items() if a.startswith('johto.')] else 1)
            names = choose(s, v['biome'], used, rng)
        for n in names:
            try: P = compose(n, s, rng)
            except ValueError: continue
            B[key] = [s, n]; self.keep(B); P.key = k; mend(P, 11+i); return P
        raise SystemExit(f'johto {k}: nothing fits')

def meadow(R, least=3):
    """Tall grass on the open lawns of a town plan, away from its doors and its road."""
    near = {(x+a, y+b) for x, y in R.path for a in (-1, 0, 1, 2) for b in (-1, 0, 1, 2)}
    lawn = (R.col == 0) & ((R.new == ' ') & np.isin(R.n, (1, 8, 9, 16, 17)) | np.isin(R.new, ('.', 'f'))); lawn[-1:] = lawn[:2] = False
    for x, y in near:
        if 0 <= x < R.w and 0 <= y < R.h: lawn[y, x] = False
    for k, x, y, *_ in R.build+R.prop: lawn[max(y-1, 0):y+3, max(x-2, 0):x+3] = False
    rng = np.random.default_rng(5); done = 0
    for _ in range(4000):
        w, h = int(rng.integers(3, 7)), int(rng.integers(2, 5)); x, y = int(rng.integers(2, R.w-w-2)), int(rng.integers(2, R.h-h-2))
        if lawn[y:y+h, x:x+w].all() and len(set(R.el[y:y+h, x:x+w].ravel().tolist())) == 1: R.new[y:y+h, x:x+w] = ','; R.yard[y:y+h, x:x+w] = False; lawn[y-1:y+h+1, x-1:x+w+1] = False; done += w*h
        if done > 110: break
    print('  tall grass', done)

if __name__ == '__main__':
    from johto_data import LINKS
    L = Land(LINKS).build(); out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    for k, m in L.m.items(): m.preview(f'{out}/johto_{k}.png', 1, dict(Plain='frlg').get(L.mood(k), L.mood(k).lower()))
    L.overview(out)
    for w in L.problems: print('PROBLEM', *w)
