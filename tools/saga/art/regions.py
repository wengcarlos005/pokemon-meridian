#!/usr/bin/env python3
"""Generates the regions after Johto from regiondata/*.py: maps, events, scripts, trainers, encounters and tilesets.
usage: regions.py [PREVIEW_DIR] [region ...]   (previews only the named regions, but always writes them all)
Every map is walked before it is written. Numbers that end up in saves (maps, flags, trainers) only ever grow."""
import copy, importlib, json, os, re, struct, sys
import numpy as np
import johto, mapkit, moods, texture
from johto import stock, obj, warp, write, read, p, jdump, section, CLIFF_PAL, ICE, ICE_COLOURS
from mapkit import Tileset, ROOT
from original import BUILDINGS, source, door_table
from world import town, route, blend, WMap, Bad
from rooms import room
import towns as plans_, remix, mend
sys.path.insert(0, os.path.join(ROOT, 'tools/saga')); sys.path.insert(0, os.path.join(ROOT, 'tools/saga/art/regiondata'))
from pt import lay_out
import common, tales

ORDER = ['orange', 'sinnoh', 'unova', 'kalos', 'alola', 'galar', 'paldea', 'hisui']
BANK = dict(sinnoh=0, unova=1, kalos=2, alola=3, galar=4, paldea=5, orange=6, hisui=7)
BAND = dict(sinnoh=(300, 400, 66), unova=(400, 500, 59), kalos=(500, 600, 68), alola=(600, 700, 60), galar=(700, 850, 65), paldea=(850, 1050, 62), orange=(85, 135, 58), hisui=(1050, 1200, 62))
CURVE = [(0, 0), (20, 20), (40, 44), (63, 90), (75, 97), (100, 100)]
snake = lambda k: re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', k).upper().replace('__', '_')
BACK = dict(N='S', S='N', E='W', W='E')
def T(label, s): return f'{label}::\n'+''.join(f'\t.string "{l}"\n' for l in lay_out(s))+'\n'
SPECIES = set(re.findall(r'\bSPECIES_(\w+)', read('include/constants/species.h')))
ITEMS = set(re.findall(r'\bITEM_(\w+)', read('include/constants/items.h')))
def sp(s): s = s.strip().upper().replace(' ', '_').replace('-', '_').replace('.', '').replace("'", ''); assert s in SPECIES, ('species', s); return s
def it(s): s = s.strip().upper().replace(' ', '_').replace("'", ''); assert s in ITEMS, ('item', s); return s
def frac(n, gyms): return .10+.74*n/gyms   # strength of a place, by the badges needed to be there

# original houses: layout, exits, and which look goes inside which building
HOUSES = [('LAYOUT_HOUSE1_FRLG', [(4, 7)]), ('LAYOUT_HOUSE3_FRLG', [(4, 7)]), ('LAYOUT_HOUSE2_FRLG', [(4, 7), (3, 7), (5, 7)]), ('LAYOUT_HOUSE5_FRLG', [(4, 7), (3, 7), (5, 7)]), ('LAYOUT_HOUSE1', [(3, 8), (4, 8)]), ('LAYOUT_HOUSE2', [(3, 7), (4, 7)]),
          ('LAYOUT_HOUSE3', [(3, 7), (4, 7)]), ('LAYOUT_HOUSE4', [(3, 8), (4, 8)]), ('LAYOUT_RUSTBORO_CITY_HOUSE', [(5, 8), (6, 8)]), ('LAYOUT_SOOTOPOLIS_CITY_HOUSE1', [(3, 6), (4, 6)]), ('LAYOUT_SOOTOPOLIS_CITY_HOUSE2', [(3, 6), (4, 6)]), ('LAYOUT_SOOTOPOLIS_CITY_HOUSE3', [(3, 6), (4, 6)]),
          ('LAYOUT_FORTREE_CITY_HOUSE1', [(3, 5), (4, 5)]), ('LAYOUT_FORTREE_CITY_HOUSE2', [(3, 5), (4, 5)]), ('LAYOUT_PACIFIDLOG_TOWN_HOUSE1', [(4, 8), (5, 8)]), ('LAYOUT_PACIFIDLOG_TOWN_HOUSE2', [(4, 8), (5, 8)])]
LABS = [('LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB', [(6, 12), (7, 12)]), ('LAYOUT_PALLET_TOWN_PROFESSOR_OAKS_LAB', [(6, 12), (7, 12), (5, 12)])]
def inside(layout, door):
    """Free cells of an original room, by walking distance from its door."""
    s = source(layout[7:]); d = {door: 0}; todo = [door]
    for x, y in todo:
        for a, b in ((x, y-1), (x-1, y), (x+1, y), (x, y+1)):
            if 0 <= a < s.w and 0 <= b < s.h and (a, b) not in d and not s.col[b, a]: d[a, b] = d[x, y]+1; todo.append((a, b))
    return s, d
def spots(layout, exits, n, rng, avoid=()):
    """n cells where somebody can stand without closing the way to the rest of the room."""
    s, d = inside(layout, exits[0]); out = []
    def closed(cells):
        seen, todo = {exits[0]}, [exits[0]]
        while todo:
            x, y = todo.pop()
            for a, b in ((x, y-1), (x-1, y), (x+1, y), (x, y+1)):
                if (a, b) in d and (a, b) not in seen and (a, b) not in cells: seen.add((a, b)); todo.append((a, b))
        return len(d)-len(seen)-len(cells) > 0
    cells = [c for c in d if d[c] >= 2 and c not in exits and all(abs(c[0]-a)+abs(c[1]-b) > 1 for a, b in avoid)]
    for _ in range(n):
        ok = [c for c in cells if all(abs(c[0]-o[0])+abs(c[1]-o[1]) > 1 for o in out) and not closed(set(out+[c])) and (s.el[c[1], c[0]] in (0, 3))]
        assert ok, (layout, n); goal = 3+int(rng.integers(0, 3)); out.append(min(ok, key=lambda c: (abs(d[c]-goal), int(rng.integers(0, 99)))))
    return out

# The leaders who fight two against two.
PAIRS = {'LUANA', 'CANDICE', 'DRAYDEN', 'OLYMPIA', 'HAPU', 'RAIHAN', 'RYME', 'KAMADO'}
def sign_on(ts, n):
    """The original wooden sign on another flat ground."""
    return ts.add(ts.entry(n)[0][:4]+ts.pmeta[3][4:], ts.pattr[3])

class Region:
    def __init__(self, key):
        self.key = key; self.d = importlib.import_module(key); D = self.D = self.d.REGION; self.name = key.title(); self.bank = BANK[key]; self.const = key.upper(); self.gyms = len(D['leaders']); self.champ = BAND[key][2]
        self.trainers, self.flags, self.scripts, self.maps, self.layouts, self.wild, self.heals, self.problems, self.gates = [], [], {}, {}, [], [], [], [], {}
        self.rng = np.random.default_rng(self.bank+500); self.places = D['places']; self.names = {}; self.order = list(self.places); self.tales = [dict(t) for t in tales.TALES.get(key, ())]; self.trans = {}; self.halls_ = []
        self.links = [tuple(l.split()) for l in D['links'].split(';')]; self.pool = common.trainer_pool(np.random.default_rng(self.bank+70)); self.tips = list(common.TIPS); self.rng.shuffle(self.tips); self.lines = list(common.WORKERS); self.rng.shuffle(self.lines)
    def __getstate__(self): return {k: v for k, v in self.__dict__.items() if k != 'd'}
    def __setstate__(self, v): self.__dict__ = v; self.d = importlib.import_module(self.key)
    NAME = lambda s, k: f'{s.name}_{k}'
    CONST = lambda s, k: f'MAP_{s.const}_{snake(k)}'
    LAYOUT = lambda s, k: f'LAYOUT_{s.const}_{snake(k)}'
    def flag(self, tag): f = f'FLAG_{self.const}_{tag.upper()}'; assert f not in self.flags, f; self.flags.append(f); return f
    def level(self, f): return max(4, round(self.champ*f))
    def real(self, f):
        """The level a gift must have to be like the rest at that point of the region."""
        lo, hi, _ = BAND[self.key]; x = f*63; i = next(i for i in range(1, 6) if x <= CURVE[i][0]); (a, b), (c, e) = CURVE[i-1], CURVE[i]; return round(lo+(b+(x-a)*(e-b)/(c-a))/100*(hi-lo))+2

    # ---------------------------------------------------------------- trainers
    def trainer(self, key, cls, pic, name, sex, music, team, level, items='', spread=1):
        c = f'TRAINER_{self.const}_'+re.sub(r'\W+', '', snake(key)); assert c not in [a for a, _ in self.trainers], c; assert len(name) <= 10, name; party = ''; team = team if isinstance(team, list) else team.split(','); n = len(team)
        for i, m in enumerate(team):
            m, *marks = m.strip().split('!'); m, _, item = m.partition('@'); lv = level-(0 if i == n-1 else 1+(n-2-i)//2*spread); species = sp(m)
            party += f'\n{species.replace("_", " ").title() if 0 else "SPECIES_"+species}'+(f' @ ITEM_{it(item)}' if item else '')+f'\nLevel: {max(lv, 3)}\n'
            for k in marks:
                if k in 'DG': party += 'Dynamax Level: 10\n'+('Gigantamax: Yes\n' if k == 'G' else '')
                elif k[0] == 'T': party += f'Tera Type: {k[2:]}\n'
        smart = 'Smart Trainer / Smart Switching' if items or cls.split()[0] in ('Leader', 'Elite', 'Champion', 'Rival') else 'Basic Trainer'
        self.trainers.append((c, f'=== {c} ===\nName: {name}\nClass: {cls}\nPic: {pic}\nGender: {sex}\nMusic: {music}\n'+(f'Items: {items}\n' if items else '')+f'Double Battle: {"Yes" if name in PAIRS else "No"}\nAI: {smart}\n{party}')); return c
    def talk(self, key, tag, s, kind='MSGBOX_NPC'):
        n = f'{self.NAME(key)}_EventScript_{tag}'; self.scripts[key] += f'{n}::\n\tmsgbox {n}_Text, {kind}\n\tend\n\n'+T(n+'_Text', s); return n
    def passer(self, key, tag, kind, team, level, sight=3):
        """A trainer from the common pool with a team of this region."""
        t = self.pool.take(kind); c = self.trainer(f'{key}_{tag}', t['cls'], t['pic'], t['name'], t['sex'], t['music'], team, level); s = f'{self.NAME(key)}_EventScript_{tag}'
        self.scripts[key] += f'{s}::\n\ttrainerbattle_single {c}, {s}_Intro, {s}_Lose\n\tmsgbox {s}_After, MSGBOX_AUTOCLOSE\n\tend\n\n'+T(s+'_Intro', t['intro'])+T(s+'_Lose', t['lose'])+T(s+'_After', t['after']); return s, t['gfx']
    def team(self, n, size, foreign=True):
        """Species of this region for a stage of the journey; sometimes one that came from far away."""
        pools = self.D['pools']; i = min(int(n/self.gyms*len(pools)), len(pools)-1); pool = pools[i].split(); out = [str(s) for s in self.rng.choice(pool, min(size, len(pool)), replace=False)]
        if foreign and self.rng.random() < .4: out[int(self.rng.integers(0, len(out)))] = str(self.rng.choice(common.FOREIGN[self.key][min(i, 2)].split()))
        return out

    # ---------------------------------------------------------------- maps
    def header(self, key, layout, place, music, kind, conn=None, weather=None):
        out = kind != 'INDOOR'; self.names[key] = self.places[place]['name']
        return dict(id=self.CONST(key), name=self.NAME(key), layout=layout, music=music, region='REGION_'+self.const, region_map_section='MAPSEC_SAGA_'+self.const, requires_flash=False, weather='WEATHER_'+(weather or ('SUNNY' if out else 'NONE')), map_type='MAP_TYPE_'+kind,
                    allow_cycling=out, allow_escaping=False, allow_running=True, show_map_name=out, floor_number=0, battle_scene='MAP_BATTLE_SCENE_NORMAL', connections=conn, object_events=[], warp_events=[], coord_events=[], bg_events=[])
    def plans(self):
        """Layouts that can be walked, neighbours sharing the look of their edge."""
        sides = {k: {} for k in self.places}; self.near = {k: {} for k in self.places}
        for a, s, b in self.links: sides[a][s] = sides[b][BACK[s]] = None; self.near[a][s] = b; self.near[b][BACK[s]] = a
        self.plan = {}; wrong = []
        for i, (k, v) in enumerate(self.places.items()):
            if v['t'] != 'town': self.plan[k] = self.remix(k, v, sides[k], i); continue
            try: self.plan[k] = self.town(k, v, sides[k], i)
            except SystemExit as e: wrong.append(str(e)[:260])
        if wrong: raise SystemExit('\n'.join(wrong))
    def known(self):
        """The plans chosen so far, in every region."""
        import glob
        B = {}
        for f in sorted(glob.glob(p('tools/saga/art/regiondata/routes/*.json'))):
            try: B.update(json.load(open(f)))
            except ValueError: pass  # another region's, being written at this moment
        return B
    def keep(self, B):
        f = p(f'tools/saga/art/regiondata/routes/{self.key}.json')
        with open(f+'~', 'w') as h: json.dump({k: v for k, v in B.items() if k.startswith(self.key+'.')}, h, indent=0)
        os.replace(f+'~', f)
    def town(self, k, v, sides, i):
        """A town on an original plan, chosen the same way (regiondata/routes)."""
        B = self.known(); key = f'{self.key}.{k}'; s = ''.join(sorted(sides)); rng = np.random.default_rng([self.bank, i, v.get('seed', 0), 9]); used = {}
        for q, (_, n) in B.items():
            if q != key and q.split('.')[1] in self.places and len(n) == 1: n = n[0]; here = 4 if q.startswith(self.key+'.') else 1; used[n.rstrip("'")] = used.get(n.rstrip("'"), 0)+here; used[n] = used.get(n, 0)+here
        v = dict(v, pier=k == self.D['start'] or v.get('pier')); wish = v.get('map') or (B[key][1][0] if B.get(key, [0])[0] == s else None)
        try: n, P = plans_.town(dict(v, map=wish) if wish else v, s, used, rng, v.get('boards', False))
        except Bad as e:
            if not wish: raise SystemExit(f'{self.key} {k}: {e}')
            n, P = plans_.town({a: b for a, b in v.items() if a != 'map'}, s, used, rng, v.get('boards', False))
        B[key] = [s, [n]]; self.keep(B); P.key = k; mend.mend(P, 11+i); return P
    def remix(self, k, v, sides, i):
        """A route out of the original ones. What was chosen stays chosen (regiondata/routes)."""
        B = self.known(); key = f'{self.key}.{k}'; s = ''.join(sorted(sides)); rng = np.random.default_rng([self.bank, i, v.get('seed', 0)]); used = {}
        if 'map' in v: B[key] = [s, v['map'].split()]
        if B.get(key, [0])[0] != s:
            for q in B.values():
                for n in [x.rstrip("'") for x in q[1]]+[' '.join(x.rstrip("'") for x in q[1])]: used[n] = used.get(n, 0)+1
            B[key] = [s, remix.choose(s, v['biome'], used, rng)[0]]; self.keep(B)
        P = remix.compose(B[key][1], s, rng); P.key = k; mend.mend(P, 11+i); return P
    def draw(self, common_ts):
        """Terrain first, the same in every set; then the buildings, packed into as few sets as they fit."""
        self.m = {k: remix.RMap(common_ts, P, 11+i) for i, (k, P) in enumerate(self.plan.items())}
    def pack(self, base):
        self.sets = []; kinds = lambda P: {b[0] for b in P.build+P.prop}
        def add(k, fill):
            """Puts a map in the first set where it fits, or in a new one."""
            mood = self.mood(k)
            for s in self.sets:
                if s.mood != mood: continue
                t = copy.deepcopy(s)
                try: fill(t)
                except AssertionError: continue
                s.__dict__ = t.__dict__; self.m[k].set = s; return
            n = len(self.sets)+1; s = copy.deepcopy(base); s.mood = mood; s.name = f'{self.key}_{n}_frlg'; s.symbol = f'gTileset_{self.name}{n}'; s.dir = f'data/tilesets/secondary/{s.name}/'; os.makedirs(p(s.dir, 'palettes'), exist_ok=True)
            while True:  # what does not fit goes, the rarest colours first
                t = copy.deepcopy(s)
                try: fill(t)
                except AssertionError as e:
                    P = self.plan[k]
                    if not (P.prop and plans_.spare(P)) and not plans_.strip(P): raise SystemExit(f'{self.key} {k}: {e}')
                    print('  ', k, 'has less than planned'); mend.mend(P, 11); self.m[k].refresh(); continue
                s = t; break
            self.sets.append(s); self.m[k].set = s
        def houses(k):
            def f(t):
                m = self.m[k]; m.finish(t); n = [int(i) for i, c in zip(m.id.ravel(), m.grid.ravel()) if c in 'pq' and i >= 0 and not any(t.entry(int(i))[0][4:])]
                if len(n) > 300: sign_on(t, max(set(n), key=n.count))  # a paved town needs its signs on the pavement
            return f
        towns = [k for k in self.plan if self.places[k]['t'] == 'town']
        for k in sorted(towns, key=lambda k: -len(kinds(self.plan[k]))): add(k, houses(k))
        for k in self.plan:
            if k not in towns: add(k, self.m[k].fill)
        for k, m in self.m.items(): m.finish(m.set)
        for s in self.sets: moods.paint(s, s.mood)
    def mood(self, k): return self.places[k].get('mood', self.D['mood'])
    def check(self, ok, *what):
        if not ok: self.problems.append((self.key,)+what)

    def outdoors(self):
        conn = {k: [] for k in self.places}; way = dict(N='up', S='down', E='right', W='left')
        for a, s, b in self.links:
            o = self.plan[a].port[s]-self.plan[b].port[BACK[s]]; conn[a].append(dict(map=self.CONST(b), offset=o, direction=way[s])); conn[b].append(dict(map=self.CONST(a), offset=-o, direction=way[BACK[s]]))
        for k in self.places: self.scripts[k] = ''
        for k, m in self.m.items(): self.outdoor(k, m, conn[k])
    def outdoor(self, k, m, conn):
        v, P = self.places[k], self.plan[k]; n = v['n']; kind = 'TOWN' if v['t'] == 'town' and not v.get('gym') else 'CITY' if v['t'] == 'town' else 'ROUTE'; f = frac(n, self.gyms)
        d = self.header(k, self.LAYOUT(k), k, v.get('music') or (common.TOWN_MUSIC if v['t'] == 'town' else common.ROUTE_MUSIC)[self.order.index(k) % 9], kind, conn or None, v.get('weather')); self.maps[k] = d
        start = P.walk[0][0]; far = m.reach(start); used = set(); road = getattr(m, 'road', None) or {(x, y) for y in range(m.h) for x in range(m.w) if m.grid[y, x] in 'smo='}
        cell = lambda s: dict(N=(P.port[s], 0), S=(P.port[s], m.h-1), E=(m.w-1, P.port[s]), W=(0, P.port[s]))[s]
        for s in P.port: self.check(cell(s) in far, k, 'port', s)
        def put(c, *w): self.check(c in far and c not in used, k, 'cell', c, *w); used.add(c); return c
        for dest, (x, y) in m.doors.items():
            self.check((x, y+1) in far, k, 'door', dest); d['warp_events'].append(warp(x, y, self.CONST(f'{k}_{dest}'), 1 if dest in ('Center', 'Mart') else 0)); used |= {(x, y+1), (x, y+2), (x-1, y+1), (x+1, y+1)}
        if P.dead:
            s = f'{self.NAME(k)}_EventScript_Locked'; self.scripts[k] += f'{s}::\n\tmsgbox Regions_Text_Locked, MSGBOX_SIGN\n\tend\n\n'
            for x, y in P.dead: d['bg_events'].append(dict(type='sign', x=int(x), y=int(y), elevation=0, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY', script=s)); m.col[y, x] = 1
        def side_cells(limit=2):
            """Grass right beside a road, where people stand without blocking anybody."""
            near = lambda c, m_, n: c not in used and m.grid[c[1], c[0]] in '.fpqmzsd' and m_ < c[0] < m.w-m_-1 and m_ < c[1] < m.h-m_-1 and sum((c[0]+a, c[1]+b) in far for a in (-1, 0, 1) for b in (-1, 0, 1)) >= n and not any(abs(c[0]-u[0])+abs(c[1]-u[1]) < limit for u in used)
            by = lambda c: any((c[0]+a, c[1]+b) in road for a, b in ((0, 1), (0, -1), (1, 0), (-1, 0)))
            return [c for c in far if c not in road and m.grid[c[1], c[0]] in '.fpqmz' and by(c) and near(c, 3, 6)] or [c for c in far if near(c, 2, 9)]
        def pick(cs, what, near=None):
            self.check(bool(cs), k, 'no room for', what)
            if not cs: return None
            cs = sorted(cs); c = min(cs, key=near) if near else cs[int(self.rng.integers(0, len(cs)))]; return put(c, what)
        # signs: where the traveller comes in
        for i, s in enumerate(v.get('sign', ())):
            lawn = [c for c in far if int(m.id[c[1], c[0]]) in (1, 8, 9, 16, 17) and c not in used and c not in road and (c[0], c[1]+1) in far]; beside = set(side_cells())  # it is drawn on grass
            free = lambda n: [c for c in lawn if 2 < c[0] < m.w-3 and 2 < c[1] < m.h-3 and sum((c[0]+a, c[1]+b) in far for a in (-1, 0, 1) for b in (-1, 0, 1)) >= n]
            flat = lambda n: (tuple(m.set.entry(n)[0][:4]+m.set.pmeta[3][4:]), m.set.pattr[3]) in getattr(m.set, 'made', {}) and not any(m.set.entry(n)[0][4:])
            paved = [c for c in far if m.grid[c[1], c[0]] in 'pq' and 9 <= c[0] < m.w-9 and 8 <= c[1] < m.h-8 and c not in used and (c[0], c[1]+1) in far and flat(int(m.id[c[1], c[0]]))]
            c = pick([c for c in lawn if c in beside] or free(9) or free(7) or [c for c in paved if c in beside] or paved, 'sign', (lambda c: abs(c[0]-start[0])+abs(c[1]-start[1])) if i == 0 else None)
            if c:
                m.id[c[1], c[0]] = 3 if c in lawn else sign_on(m.set, int(m.id[c[1], c[0]])); m.col[c[1], c[0]], m.el[c[1], c[0]] = 1, 0; far = m.reach(start); d['bg_events'].append(dict(type='sign', x=c[0], y=c[1], elevation=0, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY', script=self.talk(k, f'Sign{i+1}', s, 'MSGBOX_SIGN')))
        # roads that open with a badge, or when the villains are gone
        for s, other in self.near[k].items():
            o = self.places[other]; g = o.get('gate')
            if g is None or o['n'] < n or (o['n'] == n and self.order.index(other) < self.order.index(k)): continue
            x, y = cell(s); step = dict(E=(-1, 0), W=(1, 0), N=(0, 1), S=(0, -1))[s]; blocks = [(x, y), (x, y+1)] if s in 'EW' else [(x, y), (x+1, y)]
            if str(g).startswith('tale:'): z = self.tale_of(g[5:]); fl = self.tale_flag(z['key']); t = v.get('gate_text') or o.get('gate_text') or z['wall']; gfx = o.get('gate_gfx', 'WORKER_M')
            elif g == 'villain': fl = self.villain_flag(); t = self.D['villain']['gate']; gfx = self.D['villain']['gfx']
            else: fl = f'FLAG_{self.const}_GATE_{other.upper()}'; fl in self.flags or self.gates.setdefault(g, []).append(self.flag(f'GATE_{other}')); t = self.lines[len(self.gates) % len(self.lines)].format(n=g, s='S' if g > 1 else '', S='s' if g > 1 else ''); gfx = 'WORKER_M'
            if isinstance(g, int): n_ = f'{self.NAME(k)}_EventScript_Gate{s}'; self.scripts[k] += f'{n_}::\n\tlock\n\tfaceplayer\n\tcallnative Saga_CountBadgesHere\n\tgoto_if_ge VAR_RESULT, {g}, {n_}_Open\n\tmsgbox {n_}_Text, MSGBOX_DEFAULT\n\trelease\n\tend\n\n{n_}_Open::\n\tsetflag {fl}\n\tgoto Regions_EventScript_GateOpens\n\n'+T(n_+'_Text', t); t = n_
            else: t = self.talk(k, f'Gate{s}', t)
            for bx, by in blocks: c = (bx+step[0], by+step[1]); used.add(c); d['object_events'].append(obj(gfx, *c, t, fl, 'MOVEMENT_TYPE_FACE_'+dict(E='LEFT', W='RIGHT', N='DOWN', S='UP')[s]))
        if k == self.D['start']:
            x, y = P.pier; c = put((x, y-1), 'boat'); d['object_events'].append(obj('SAILOR_FRLG', x, y, 'Regions_EventScript_Boat', move='MOVEMENT_TYPE_FACE_UP')); used.add((x, y)); self.arrival = c
            self.scripts[k] += f'{self.NAME(k)}_OnTransition::\n\tsetflag FLAG_{self.const}_STARTED\n\tsetrespawn HEAL_LOCATION_{self.const}_{snake(k)}\n\tend\n\n'
        # somebody to fight for old times' sake
        for i, (where, who) in enumerate(self.D.get('rival', {}).get('at', ())):
            if where == k: self.rival(k, d, i, who, f, pick(side_cells(), 'rival', lambda c: abs(c[0]-m.w/2)+abs(c[1]-m.h/2)))
        for i, (gfx, s) in enumerate(v.get('npc', ())):
            c = pick(side_cells(3), 'npc'); bad = self.D.get('villain', {}).get('gfx') == gfx
            if c: d['object_events'].append(obj(gfx, *c, self.talk(k, f'Npc{i+1}', s), self.villain_flag() if bad else '0', 'MOVEMENT_TYPE_'+('FACE_DOWN' if i % 2 or bad else 'LOOK_AROUND')))
        for i, (mon, s) in enumerate(v.get('pet', ())):
            near_ = side_cells(3) or side_cells(2) or side_cells(1)
            if not near_: print('  ', k, 'has no room for its', mon); continue
            c = pick(near_, 'pet'); mon = sp(mon); n_ = f'{self.NAME(k)}_EventScript_Pet{i+1}'
            self.scripts[k] += f'{n_}::\n\tlock\n\tfaceplayer\n\twaitse\n\tplaymoncry SPECIES_{mon}, CRY_MODE_NORMAL\n\tmsgbox {n_}_Text, MSGBOX_DEFAULT\n\twaitmoncry\n\trelease\n\tend\n\n'+T(n_+'_Text', s)
            if c: d['object_events'].append(obj(f'SPECIES({mon})', *c, n_, move='MOVEMENT_TYPE_LOOK_AROUND'))
        if v['t'] != 'town':  # trainers beside the path, looking at it
            count = v.get('trainers', 3 if m.w*m.h < 1500 else 4); cells = []
            for (x0, y0), (x1, y1) in P.walk:
                q = max(abs(x1-x0), abs(y1-y0))
                for i in range(q):
                    cx, cy = x0+(x1-x0)*i//q, y0+(y1-y0)*i//q
                    cells += [((cx, cy-1), 'DOWN'), ((cx, cy+2), 'UP')] if y0 == y1 else [((cx-1, cy), 'RIGHT'), ((cx+2, cy), 'LEFT')]
            for i in range(count):
                ok = lambda c: c in far and m.grid[c[1], c[0]] in '.fs' and c not in P.path and not any(abs(c[0]-u[0])+abs(c[1]-u[1]) < 4 for u in used) and 2 < c[1] < m.h-3 and 2 < c[0] < m.w-3
                goal = len(cells)*(i+1)//(count+1); cs = [(abs(j-goal), c, mv) for j, (c, mv) in enumerate(cells) if ok(c)] or [(abs(j-goal), c, mv) for j, (c, mv) in enumerate(cells) if c in far and c not in P.path and c not in used and 2 < c[1] < m.h-3 and 2 < c[0] < m.w-3]; self.check(bool(cs), k, 'trainer', i)
                if not cs: continue
                _, c, mv = min(cs); used.add(c); s, gfx = self.passer(k, f'T{i+1}', common.WHO.get(v['biome'], 'road'), self.team(n, 2+(n > self.gyms*.3)+(i == count-1)), self.level(f*.93))
                d['object_events'].append(obj(gfx, *c, s, move='MOVEMENT_TYPE_FACE_'+mv, sight=3))
        away = lambda c: (-min(abs(c[0]-a)+abs(c[1]-b) for a, b in list(road) or [start]), c)
        def corner(what): return pick([c for c in far if sum((c[0]+i, c[1]+j) in far for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0))) > 1 and m.grid[c[1], c[0]] in '.f,s' and c not in road and not any(abs(c[0]-u[0])+abs(c[1]-u[1]) < 3 for u in used) and 2 < c[0] < m.w-3 and 2 < c[1] < m.h-3], what, away)
        if 'den' in v:
            c = corner('den')
            if c: d['object_events'].append(obj('METEORITE', *c, f'Saga_EventScript_Den{v["den"]}', move='MOVEMENT_TYPE_NONE'))
        if 'legend' in v: c = corner('legend'); d['object_events'].append(self.legend(k, v['legend'], c))
        for i, item in enumerate(v.get('items', ())):
            c = corner('item'); fl = self.flag(f'ITEM_{k}_{i+1}'); s = f'{self.NAME(k)}_EventScript_Item{i+1}'; self.scripts[k] += f'{s}::\n\tfinditem ITEM_{it(item)}\n\tend\n\n'
            if c: d['object_events'].append(obj('ITEM_BALL', *c, s, fl))
        if 'wild' in v:
            w = [sp(s) for s in v['wild'].split()]; lv = self.level(f*.86); slot = lambda j, t: 'SPECIES_'+t[min((0, 1, 0, 1, 2, 2, 3, 3, 4, 4, 5, 5)[j], len(t)-1) if len(t) < 7 else j % len(t)]
            e = dict(map=self.CONST(k), base_label='s'+self.NAME(k), land_mons=dict(encounter_rate=16, mons=[dict(min_level=max(2, lv-1+j % 2), max_level=max(3, lv+j % 3), species=slot(j, w)) for j in range(12)]))
            if (m.grid == 'w').any():
                q = [sp(s) for s in (v.get('sea') or self.D['sea'][min(2, int(n/self.gyms*3))]).split()]; mon = lambda s, b=0: dict(min_level=max(2, lv-1+b), max_level=max(3, lv+1+b), species='SPECIES_'+s)
                e['water_mons'] = dict(encounter_rate=4, mons=[mon(q[min(i, len(q)-1)]) for i in (0, 0, 1, 1, 2)]); e['fishing_mons'] = dict(encounter_rate=30, mons=[mon(q[min(i, len(q)-1)]) for i in (0, 0, 0, 1, 1, 1, 2, 2, 3, 3)])
            self.wild.append(e)
        self.tell(k, d, m, f, side_cells, far, used, road, pick, corner)
        # nobody may stand in the way
        keep = m.col.copy()
        for o in d['object_events']:
            if (o['flag'] == '0' or 'ITEM' in o['flag']) and not o.get('_tale'): m.col[o['y'], o['x']] = 1
        open_ = m.reach(start); m.col = keep
        for s in P.port: self.check(cell(s) in open_ or s in 'NSEW' and (cell(s)[0]+(s in 'NS'), cell(s)[1]+(s in 'EW')) in open_, k, 'somebody stands in the way to', s)
        for dest, (x, y) in m.doors.items(): self.check((x, y+1) in open_, k, 'somebody closes the door', dest)
        for o in d['object_events']: self.check(any((o['x']+a, o['y']+b) in open_ for a, b in ((0, 1), (0, -1), (1, 0), (-1, 0))), k, 'nobody can reach', o['x'], o['y'], o['graphics_id'])
    # ---------------------------------------------------------------- the story, told by people who show up when it is their turn
    def tale_flag(self, key):
        self.tale_of(key); f = f'FLAG_{self.const}_TALE_{key.upper()}'
        if f not in self.flags: self.flags.append(f)
        return f
    def tale_of(self, key): return next(t for t in self.tales if t['key'] == key)
    def due(self, t, no):
        """Jumps to `no` while it is too early for a tale."""
        need = t.get('need', 0); return ''.join(f'\tgoto_if_unset {self.villain_flag() if a == "villain" else self.tale_flag(a)}, {no}\n' for a in t.get('prev', '').split())+(f'\tgoto_if_unset FLAG_SYS_GAME_CLEAR, {no}\n' if need > self.gyms else f'\tcallnative Saga_CountBadgesHere\n\tgoto_if_lt VAR_RESULT, {need}, {no}\n' if need else '')
    def foes(self, s, t, f):
        """The battles of a tale, each fought until it is won."""
        go = say = ''
        for i, e in enumerate(t.get('foes', ())):
            c = self.trainer(f'TALE_{t["key"]}'+(f'_{i+1}' if i else ''), e.get('cls') or e['pic'], e['pic'], e['name'], e['sex'], e.get('music') or e['sex'], e['team'], self.level(min(f+e.get('up', .03), 1.12)), 'Hyper Potion' if f > .3 else ''); q = f'{s}_F{i+1}'
            go += f'\tgoto_if_defeated {c}, {q}\n'+(f'\tmsgbox {q}_Intro, MSGBOX_DEFAULT\n' if e.get('intro') else '')+f'\ttrainerbattle_no_intro {c}, {q}_Lose\n{q}::\n'; say += (T(q+'_Intro', e['intro']) if e.get('intro') else '')+T(q+'_Lose', e['lose'])
        return go, say
    def gives(self, s, t, f):
        go = say = ''
        for i in t.get('items', '').split(): i, _, n = i.partition(':'); go += f'\tgiveitem ITEM_{it(i)}{", "+n if n else ""}\n\tgoto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull\n'
        for j, m in enumerate(t.get('mons', '').split()):
            m, _, hold = m.partition('@'); go += f'\tgivemon SPECIES_{sp(m)}, {self.real(min(f, .9))}'+(f', ITEM_{it(hold)}' if hold else '')+f'\n\tgoto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom\n\tplayfanfare MUS_OBTAIN_ITEM\n\tmessage {s}_Got{j}\n\twaitmessage\n\twaitfanfare\n'; say += T(f'{s}_Got{j}', f'{{PLAYER}} recebeu {sp(m).split("_")[0]}!')
        return go, say
    def tell(self, k, d, m, f0, side_cells, far, used, road, pick, corner):
        """Everything of the story that happens in this place."""
        mine = [t for t in self.tales if t['at'] == k]; lines = []
        for n, t in enumerate(mine):
            t['told'] = True; key = t['key']; s = f'{self.NAME(k)}_EventScript_Tale{key}'; fl = self.tale_flag(key); f = max(f0, frac(min(t.get('need', 0), self.gyms), self.gyms)) if t.get('need', 0) <= self.gyms else 1.0; stay = t.get('stay') or 'hall' in t or 'ask' in t or 'rift' in t
            mid = lambda c: abs(c[0]-m.w/2)+abs(c[1]-m.h/2)
            if 'rift' in t: c = corner('rift '+key); gfx = t.get('gfx', 'METEORITE')
            else: gfx = t['gfx']; near = [c for q in ((3, 2, 1) if self.places[k]['t'] == 'town' else (2, 1)) for c in side_cells(q)]; c = pick(near[:max(12, len(near))], 'tale '+key, mid if n % 2 == 0 else None)
            if not c: continue
            if 'rift' in t: self.rift(k, s, t, fl, f); d['object_events'].append(dict(obj(gfx, *c, s, move='MOVEMENT_TYPE_NONE' if gfx == 'METEORITE' else 'MOVEMENT_TYPE_LOOK_AROUND'), _tale=1)); continue
            hide = f'FLAG_TEMP_{0x14+n:X}'; self.check(n < 9, k, 'too many tales'); no = f'{self.NAME(k)}_Hide{key}'
            if t.get('need') or t.get('prev') or not stay:
                lines.append(f'\tcall {self.NAME(k)}_Show{key}\n'); self.scripts[k] += f'{self.NAME(k)}_Show{key}::\n'+('' if stay else f'\tgoto_if_set {fl}, {no}\n')+self.due(t, no)+f'\tclearflag {hide}\n\treturn\n\n{no}::\n\tsetflag {hide}\n\treturn\n\n'
            else: hide = '0'
            go, say = self.foes(s, t, f); g, w = self.gives(s, t, f); out = f'{s}::\n\tlock\n\tfaceplayer\n'+(f'\tgoto_if_set {fl}, {s}_Done\n' if stay else '')
            if 'ask' in t:  # something to bring or to show
                kind, what, *much = t['ask'].split(':'); much = much[0] if much else '1'
                out += f'\tmsgbox {s}_Text, MSGBOX_DEFAULT\n'+(f'\tcheckspecies SPECIES_{sp(what)}\n\tgoto_if_eq VAR_RESULT, FALSE, {s}_Later\n' if kind == 'mon' else f'\tcheckitem ITEM_{it(what)}, {much}\n\tgoto_if_eq VAR_RESULT, FALSE, {s}_Later\n' if kind == 'item' else 1/0)+f'\tmsgbox {s}_Mid, MSGBOX_DEFAULT\n{go}{g}'+(f'\tremoveitem ITEM_{it(what)}, {much}\n' if kind == 'item' and not t.get('keep') else '')+f'\tsetflag {fl}\n{s}_Done::\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\trelease\n\tend\n\n{s}_Later::\n\tmsgbox {s}_LaterText, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                say += T(s+'_Mid', t['mid'])+T(s+'_LaterText', t['later'])+T(s+'_After', t['after'])
            elif 'hall' in t:
                out += f'\tmsgbox {s}_Text, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, Regions_EventScript_End\n\tgoto {s}_Go\n{s}_Done::\n\tmsgbox {s}_Again, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, Regions_EventScript_End\n{s}_Go::\n\tclosemessage\n\tsetdynamicwarp {self.CONST(k)}, @BACK@\n\twarp @HALL@\n\twaitstate\n\trelease\n\tend\n\n'
                back = next(((c[0]+a, c[1]+b) for a, b in ((0, 1), (1, 0), (-1, 0), (0, -1)) if (c[0]+a, c[1]+b) in far and (c[0]+a, c[1]+b) not in used), None); self.check(back, k, 'no way back from', key); out = out.replace('@BACK@', '%d, %d' % (back or (0, 0))); used.add(back); say += T(s+'_Again', t.get('again', t['text'])); self.halls_.append((k, t, f, fl))
            else:
                out += f'\tmsgbox {s}_Text, MSGBOX_DEFAULT\n{go}{g}'+(f'\tplaymoncry SPECIES_{sp(t["cry"])}, CRY_MODE_ENCOUNTER\n' if 'cry' in t else '')+(f'\tsetflag {fl}\n{s}_Done::\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\trelease\n\tend\n\n' if stay else f'\tmsgbox {s}_After, MSGBOX_DEFAULT\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tremoveobject VAR_LAST_TALKED\n\tsetflag {fl}\n\tfadescreen FADE_FROM_BLACK\n\trelease\n\tend\n\n'); say += T(s+'_After', t['after'])
            self.scripts[k] += out+T(s+'_Text', t['text'])+say+w; d['object_events'].append(dict(obj(gfx, *c, s, hide, 'MOVEMENT_TYPE_'+('FACE_DOWN' if n % 2 else 'LOOK_AROUND')), _tale=1))
        if lines: self.trans.setdefault(k, []).extend(lines)
    def rift(self, k, s, t, fl, f):
        """One spot where a list of Pokemon can be met, one after the other. Whoever faints is there again the next time."""
        mons = t['rift'].split(); lv = self.level(min(1.05, f+.05)); out = f'{s}::\n\tlock\n'+self.due(t, s+'_Asleep')
        for i, m in enumerate(mons): out += f'\tgoto_if_unset {self.flag(f"RIFT_{sp(m)}")}, {s}_{i}\n'
        out += f'\tmsgbox {s}_Empty, MSGBOX_DEFAULT\n\trelease\n\tend\n\n{s}_Asleep::\n\tmsgbox {s}_Hint, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
        for i, m in enumerate(mons):
            m = sp(m); out += f'{s}_{i}::\n\tbufferspeciesname STR_VAR_1, SPECIES_{m}\n\tmsgbox {s}_Text, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, Regions_EventScript_End\n\tclosemessage\n\tsetwildbattle SPECIES_{m}, {lv}\n\tplaymoncry SPECIES_{m}, CRY_MODE_ENCOUNTER\n\twaitmoncry\n\tplaybgm MUS_RG_ENCOUNTER_GYM_LEADER, 0\n\tspecial BattleSetup_StartLegendaryBattle\n\twaitstate\n\tspecialvar VAR_RESULT, GetBattleOutcome\n\tgoto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses\n\tsetflag FLAG_{self.const}_RIFT_{m}\n'+(f'\tsetflag {fl}\n' if i == len(mons)-1 else '')+'\trelease\n\tend\n\n'
        self.scripts[k] += out+T(s+'_Text', t['text'])+T(s+'_Hint', t['hint'])+T(s+'_Empty', t['after'])
    def chambers(self):
        """The rooms where the great moments happen. The one who leads there stays outside, to go again."""
        for k, t, f, fl in self.halls_:
            H = t['hall']; key = f'{k}_{t["key"]}'; self.scripts.setdefault(key, ''); crew = H.get('crew', ()); h = self.hall(key, H['plan'], 2 if crew else 0); n = self.NAME(key); s = n+'_EventScript_Boss'; people = []
            for i, e in enumerate(crew[:2]):
                x, y = h.spots[str(i+1)]; c = self.trainer(f'{t["key"]}_G{i+1}', e.get('cls') or e['pic'], e['pic'], e['name'], e['sex'], e.get('music') or e['sex'], e['team'], self.level(min(f, 1.1))); q = f'{n}_EventScript_G{i+1}'
                self.scripts[key] += f'{q}::\n\ttrainerbattle_single {c}, {q}_Intro, {q}_Lose\n\tmsgbox {q}_After, MSGBOX_AUTOCLOSE\n\tend\n\n'+T(q+'_Intro', e['intro'])+T(q+'_Lose', e['lose'])+T(q+'_After', e['after']); people.append(obj(e['gfx'], x, y, q, fl, 'MOVEMENT_TYPE_FACE_'+('RIGHT' if x < h.w/2 else 'LEFT'), 4))
            L = h.spots['L']; free = [(x, y) for y in range(h.h) for x in range(h.w) if not h.col[y, x] and (x, y) not in h.exits]; seen = {h.door[:2] if h.door else h.exits[0]}; near = sorted((abs(x-L[0])+abs(y-L[1]), y, x) for x, y in free if (x, y) != L and (x, y) not in h.spots.values())
            if H.get('text'):
                go, say = self.foes(s, dict(key=t['key'], foes=H.get('boss', ())), f); g, w = self.gives(s, H, f); b = (H.get('boss') or [{}])[0]
                self.scripts[key] += f'{s}::\n\tlock\n\tfaceplayer\n\tmsgbox {s}_Text, MSGBOX_DEFAULT\n{go}{g}\tmsgbox {s}_After, MSGBOX_DEFAULT\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tremoveobject VAR_LAST_TALKED\n'+''.join(f'\tremoveobject {i+1}\n' for i in range(len(crew)))+f'\tsetflag {fl}\n\tfadescreen FADE_FROM_BLACK\n\trelease\n\tend\n\n'+T(s+'_Text', H['text'])+say+w+T(s+'_After', H['after']); people.append(obj(H.get('gfx') or b['gfx'], *L, s, fl))
            for spec in H.get('legends', ()):
                c = next(((x, y) for q, y, x in near if q >= 2 and all(abs(x-o['x'])+abs(y-o['y']) > 1 for o in people) and h.reach_with([(o['x'], o['y']) for o in people]+[(x, y)], L if H.get('text') else None)), None) if (H.get('text') or people) else L; self.check(c, key, 'no room for', spec[0])
                if c: people.append(self.legend(key, spec, c))
            for i, (gfx, words) in enumerate(H.get('people', ())):
                c = next(((x, y) for q, y, x in near if q >= 2 and all(abs(x-o['x'])+abs(y-o['y']) > 1 for o in people) and h.reach_with([(o['x'], o['y']) for o in people]+[(x, y)], L)), None); self.check(c, key, 'no room for', gfx)
                if c: people.append(obj(gfx, *c, self.talk(key, f'P{i+1}', words)))
            d = self.header(key, self.LAYOUT(key), k, H.get('music', 'MUS_RG_VICTORY_ROAD'), 'INDOOR', weather=H.get('weather')); d['object_events'] = people; d['warp_events'] = [dict(warp(x, y, 'MAP_DYNAMIC', 'WARP_ID_DYNAMIC')) for x, y in h.exits]; self.maps[key] = d
            door = h.door or h.exits[0]; self.scripts[k] = self.scripts[k].replace('@HALL@', f'{self.CONST(key)}, {door[0]}, {door[1]-1}', 1)
    def villain_flag(self):
        f = f'FLAG_{self.const}_VILLAIN_GONE'
        if f not in self.flags: self.flags.append(f)
        return f
    def rival(self, k, d, i, who, f, c):
        R = self.D['rival']; s = f'{self.NAME(k)}_EventScript_Rival'; tr = self.trainer(f'RIVAL_{i+1}', R['cls'], R['pic'], R['name'], R['sex'], R['music'], who['team'], self.level(f*1.02), 'Hyper Potion' if i else ''); fl = self.flag(f'RIVAL_{i+1}'); gift = who.get('gift')
        self.scripts[k] += f'{s}::\n\tlock\n\tfaceplayer\n\tmsgbox {s}_Intro, MSGBOX_DEFAULT\n\ttrainerbattle_no_intro {tr}, {s}_Lose\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n'+(f'\tgiveitem ITEM_{it(gift)}\n' if gift else '')+f'\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tremoveobject VAR_LAST_TALKED\n\tsetflag {fl}\n\tfadescreen FADE_FROM_BLACK\n\trelease\n\tend\n\n'+T(s+'_Intro', who['intro'])+T(s+'_Lose', who['lose'])+T(s+'_After', who['after'])
        if c: d['object_events'].append(obj(R['gfx'], *c, s, fl))
    def legend(self, k, spec, c):
        mon, need, words = spec[:3]; mon = sp(mon); s = f'{self.NAME(k)}_EventScript_Legend{mon.title()}'; fl = self.flag(f'HIDE_{mon}'); lv = self.level(min(1.0, frac(need if not isinstance(need, str) else spec[3] if len(spec) > 3 else self.gyms, self.gyms)+.05)); tale = need[5:] if isinstance(need, str) else None; test = f'\tgoto_if_unset {self.tale_flag(tale)}, {s}_Asleep\n' if tale else f'\tgoto_if_unset FLAG_SYS_GAME_CLEAR, {s}_Asleep\n' if need > self.gyms else f'\tcallnative Saga_CountBadgesHere\n\tgoto_if_lt VAR_RESULT, {need}, {s}_Asleep\n'
        self.scripts[k] += f'''{s}::
	lock
	faceplayer
{test}	setwildbattle SPECIES_{mon}, {lv}
	waitse
	playmoncry SPECIES_{mon}, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, {s}_Fainted
	setflag {fl}
	release
	end

{s}_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag {fl}
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

{s}_Asleep::
	msgbox {s}_Text, MSGBOX_DEFAULT
	release
	end

'''+T(f'{s}_Text', words if tale else words+' / '+('Talvez ele desperte para quem for CAMPEÃO daqui.' if need > self.gyms else f'Talvez ele repare em você com {need} INSÍGNIA'+('S' if need > 1 else '')+' desta região.'))
        return obj(f'SPECIES({mon})', *c, s, fl)

    # ---------------------------------------------------------------- interiors
    def interior(self, key, place, layout, exits, music, people):
        d = self.header(key, layout, place, music, 'INDOOR'); i = list(self.m[place].doors).index(key.split('_', 1)[1]) if key.split('_', 1)[1] in self.m[place].doors else 0; d['warp_events'] = [warp(x, y, self.CONST(place), i) for x, y in exits]; d['object_events'] = people; self.maps[key] = d
    def interiors(self):
        leaders = {l['town']: (i+1, l) for i, l in enumerate(self.D['leaders'])}; house = int(self.rng.integers(0, 16)); L = self.D['start']
        for k, m in self.m.items():
            v = self.places[k]; homes = list(v.get('home', ())); f = frac(v['n'], self.gyms)
            for dest in m.doors:
                key = f'{k}_{dest}'; n = self.NAME(key); self.scripts.setdefault(key, '')
                if dest == 'Center':
                    h = f'HEAL_LOCATION_{self.const}_{snake(k)}'; x, y = m.doors[dest]; local = f'LOCALID_{self.const}_{snake(k)}_NURSE'; self.heals.append(dict(id=h, map=self.CONST(k), x=int(x), y=int(y)+1, respawn_map=self.CONST(key), respawn_npc=local))
                    self.scripts[key] = f'{n}_OnTransition::\n\tsetrespawn {h}\n\tend\n\n{n}_EventScript_Nurse::\n\tlock\n\tfaceplayer\n\tcall EventScript_PkmnCenterNurse_Frlg\n\trelease\n\tend\n\n'; ex = [(6, 8), (7, 8), (8, 8)]
                    c = spots('LAYOUT_POKEMON_CENTER_1F_FRLG', [(7, 8)], 2, self.rng, [(7, 4), (7, 3), (7, 5), (7, 6), (7, 7)]); people = [obj('NURSE_FRLG', 7, 2, n+'_EventScript_Nurse', local=local)]; guest = v.get('guest')
                    people.append(obj(*((guest[0], *c[0], self.gift(key, 'Guest', guest[1], f)) if guest and isinstance(guest[1], dict) else (common.PEOPLE[int(self.rng.integers(0, len(common.PEOPLE)))], *c[0], self.talk(key, 'Guest', self.tips.pop())))))
                    if self.tips: people.append(obj(common.PEOPLE[int(self.rng.integers(0, len(common.PEOPLE)))], *c[1], self.talk(key, 'Guest2', self.tips.pop())))
                    self.interior(key, k, 'LAYOUT_POKEMON_CENTER_1F_FRLG', ex, 'MUS_RG_POKE_CENTER', people)
                elif dest == 'Mart':
                    c = spots('LAYOUT_MART_FRLG', [(4, 7)], 1, self.rng, [(2, 3), (3, 3), (4, 3)]); self.interior(key, k, 'LAYOUT_MART_FRLG', [(3, 7), (4, 7), (5, 7)], 'MUS_RG_POKE_CENTER', [obj('CLERK', 2, 3, 'Regions_EventScript_Clerk', move='MOVEMENT_TYPE_FACE_RIGHT'), obj('GENTLEMAN_FRLG', *c[0], f'{self.name}_EventScript_Specialties')])
                elif dest == 'Lab':
                    lay, ex = LABS[self.bank % 2]; self.interior(key, k, lay, ex, 'MUS_RG_OAK_LAB', [obj(self.D['prof']['gfx'], *spots(lay, ex, 1, np.random.default_rng(4))[0], f'{self.name}_EventScript_Professor')]); s, dist = inside(lay, ex[0])
                    o = self.maps[key]['object_events'][0]; cx, cy = min((c for c in dist if c[1] <= 6 and (c[0], c[1]+1) in dist), key=lambda c: (abs(c[0]-6), abs(c[1]-4))); o.update(x=cx, y=cy)
                elif dest == 'Gym': i, l = leaders.pop(k); self.gym(key, k, i, l)
                elif dest == 'Base': self.base(key, k)
                elif dest == 'E1': self.league(k)
                else:
                    self.check(bool(homes), k, 'nobody lives in', dest)
                    if not homes: continue
                    r = homes.pop(0); lay, ex = HOUSES[house % 16]; house += 5; gfx, what, *pet = r; c = spots(lay, ex, 1+bool(pet), self.rng); s = self.gift(key, 'Resident', what, f) if isinstance(what, dict) else self.talk(key, 'Resident', what); people = [obj(gfx, *c[0], s, move='MOVEMENT_TYPE_LOOK_AROUND')]
                    if pet: mon = sp(pet[0]); s = f'{n}_EventScript_Pet'; self.scripts[key] += f'{s}::\n\tlock\n\tfaceplayer\n\tplaymoncry SPECIES_{mon}, CRY_MODE_NORMAL\n\tmsgbox {s}_Text, MSGBOX_DEFAULT\n\twaitmoncry\n\trelease\n\tend\n\n'+T(s+'_Text', mon.replace('_', ' ')+': '+common.CRIES[int(self.rng.integers(0, len(common.CRIES)))]); people.append(obj(f'SPECIES({mon})', *c[1], s))
                    self.interior(key, k, lay, ex, 'MUS_RG_PEWTER' if lay.endswith('FRLG') else 'MUS_LITTLEROOT', people)
            self.check(not homes, k, 'homeless', len(homes))
        self.check(not leaders, 'leaders without a gym', list(leaders))
    def gift(self, key, tag, g, f):
        """Somebody who gives a Pokemon or an item, once. g: mon or item, text, after, need (badges)."""
        s = f'{self.NAME(key)}_EventScript_{tag}'; fl = self.flag(f'GIFT_{key}'); need = g.get('need', 0)
        give = f'\tgivemon SPECIES_{sp(g["mon"])}, {self.real(f)}'+(f', ITEM_{it(g["hold"])}' if 'hold' in g else '')+'\n\tgoto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom\n' if 'mon' in g else f'\tgiveitem ITEM_{it(g["item"])}\n\tgoto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull\n'
        if 'mon' in g: give += f'\tplayfanfare MUS_OBTAIN_ITEM\n\tmessage {s}_Got\n\twaitmessage\n\twaitfanfare\n'
        self.scripts[key] += f'{s}::\n\tlock\n\tfaceplayer\n\tgoto_if_set {fl}, {s}_Done\n'+(f'\tcallnative Saga_CountBadgesHere\n\tgoto_if_lt VAR_RESULT, {need}, {s}_Later\n' if need else '')+f'\tmsgbox {s}_Text, MSGBOX_DEFAULT\n{give}\tsetflag {fl}\n{s}_Done::\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'+T(s+'_Text', g['text'])+T(s+'_After', g['after'])
        if 'mon' in g: self.scripts[key] += T(s+'_Got', f'{{PLAYER}} recebeu {sp(g["mon"]).split("_")[0]}!')
        if need: self.scripts[key] += f'{s}_Later::\n\tmsgbox {s}_LaterText, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'+T(s+'_LaterText', g.get('later', 'Eu tenho um presente para alguém forte.')+f' / Volte com {need} INSÍGNIA'+('S' if need > 1 else '')+' daqui.')
        return s
    def hall(self, key, plan, trainers): h = room(plan, self.bank*37+len(self.layouts)+3, trainers); self.layouts.append((key, h)); return h
    def crowd(self, key, h, teams, kinds, level, flag='0', sight=4):
        out = []
        for i, t in enumerate(teams):
            x, y = h.spots[str(i+1)]; s, gfx = self.passer(key, f'T{i+1}', kinds, t, level); out.append(obj(gfx, x, y, s, flag, 'MOVEMENT_TYPE_FACE_'+('RIGHT' if x < h.w/2 else 'LEFT'), sight))
        return out
    def gym(self, key, k, i, l):
        h = self.hall(key, l['plan'], 2); s = f'{self.NAME(key)}_EventScript_Leader'; lv = self.level(frac(i-1, self.gyms)+.07); c = self.trainer('LEADER_'+l['name'], l.get('cls', 'Leader Frlg'), l['pic'], l['name'], l.get('sex', 'Male'), 'Intense', l['team'], lv, 'Hyper Potion / Hyper Potion')
        pals = l['pals'].split(); people = self.crowd(key, h, [[str(x) for x in self.rng.choice(pals, 2, replace=False)] for _ in range(2)], l.get('crew', 'gym'), lv-3); opened = '\t@GATES%d@\n' % i
        gate = f'\tcallnative Saga_CountBadgesHere\n\tgoto_if_lt VAR_RESULT, {i-1}, Regions_EventScript_NotYet\n' if i > 1 else ''; gate += f'\tgoto_if_unset {self.villain_flag()}, {s}_Busy\n' if l.get('villain') else ''
        self.scripts[key] += f'{s}::\n\tlock\n\tfaceplayer\n\tgoto_if_set FLAG_BADGE0{i}_GET, {s}_Beaten\n{gate}\tmsgbox {s}_Intro, MSGBOX_DEFAULT\n\tcleartrainerflag {c}\n\ttrainerbattle_no_intro {c}, {s}_Lose\n\tsetflag FLAG_BADGE0{i}_GET\n{opened}\tmessage {s}_Badge\n\twaitmessage\n\tplayfanfare MUS_OBTAIN_BADGE\n\twaitfanfare\n\tgiveitem ITEM_{it(l["prize"])}\n{s}_Beaten::\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
        if l.get('villain'): self.scripts[key] += f'{s}_Busy::\n\tmsgbox {s}_BusyText, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'+T(s+'_BusyText', l['villain'])
        for a, b in (('Intro', l['intro']+(' / Aqui a luta é em dupla: dois contra dois!' if l['name'] in PAIRS else '')), ('Lose', l['lose']), ('After', l['after']), ('Badge', f'{{PLAYER}} recebeu a INSÍGNIA {l["badge"]} de {l["name"]}!')): self.scripts[key] += T(f'{s}_{a}', b)
        people.append(obj(l['gfx'], *h.spots['L'], s)); self.interior(key, k, self.LAYOUT(key), h.exits, 'MUS_RG_GYM' if self.bank % 2 else 'MUS_GYM', people)
    def base(self, key, k):
        V = self.D['villain']; h = self.hall(key, V['plan'], 2); s = f'{self.NAME(key)}_EventScript_Boss'; fl = self.villain_flag(); need = V.get('need', 0); f = frac(max(self.places[k]['n'], need), self.gyms); people = []
        for i, t in enumerate(V['grunts']):
            x, y = h.spots[str(i+1)]; c = self.trainer(f'GRUNT_{i+1}', V['cls'], t['pic'], t['name'], t['sex'], V['music'], t['team'], self.level(f+.02)); q = f'{self.NAME(key)}_EventScript_Grunt{i+1}'
            self.scripts[key] += f'{q}::\n\ttrainerbattle_single {c}, {q}_Intro, {q}_Lose\n\tmsgbox {q}_After, MSGBOX_AUTOCLOSE\n\tend\n\n'+T(q+'_Intro', t['intro'])+T(q+'_Lose', t['lose'])+T(q+'_After', t['after']); people.append(obj(t['gfx'], x, y, q, fl, 'MOVEMENT_TYPE_FACE_'+('RIGHT' if x < h.w/2 else 'LEFT'), 0 if need else 4))
        B = V['boss']; c = self.trainer('BOSS', B['cls'], B['pic'], B['name'], B.get('sex', 'Male'), V['music'], B['team'], self.level(f+.06), 'Hyper Potion / Hyper Potion')
        self.scripts[key] += f'{s}::\n\tlock\n\tfaceplayer\n'+(f'\tcallnative Saga_CountBadgesHere\n\tgoto_if_lt VAR_RESULT, {need}, Regions_EventScript_NotYet\n' if need else '')+f'\tmsgbox {s}_Intro, MSGBOX_DEFAULT\n\ttrainerbattle_no_intro {c}, {s}_Lose\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tsetflag {fl}\n\tremoveobject 1\n\tremoveobject 2\n\tremoveobject 3\n\tfadescreen FADE_FROM_BLACK\n\tgiveitem ITEM_{it(B["prize"])}\n\trelease\n\tend\n\n'+T(s+'_Intro', B['intro'])+T(s+'_Lose', B['lose'])+T(s+'_After', B['after'])
        people.append(obj(B['gfx'], *h.spots['L'], s, fl)); self.interior(key, k, self.LAYOUT(key), h.exits, 'MUS_RG_ROCKET_HIDEOUT' if self.bank % 2 else 'MUS_AQUA_MAGMA_HIDEOUT', people)
    def league(self, k):
        E = self.D['league']; halls = [self.hall(f'{k}_E{i+1}', e['plan'], 0) for i, e in enumerate(E)]
        for i, (e, h) in enumerate(zip(E, halls)):
            key = f'{k}_E{i+1}'; self.scripts.setdefault(key, ''); s = f'{self.NAME(key)}_EventScript_Master'; last = i == len(E)-1; lv = self.level(1.0 if last else .88+.02*i); fl = self.flag(f'BEAT_E{i+1}')
            c = self.trainer('LEAGUE_'+e['name'], 'Champion Frlg' if last else 'Elite Four Frlg', e['pic'], e['name'], e.get('sex', 'Male'), 'Intense', e['team'], lv, 'Full Restore / Full Restore')
            nxt = halls[i+1].door if not last else None; go = f'\tclosemessage\n\twarp {self.CONST(f"{k}_E{i+2}")}, {nxt[0]}, {nxt[1]-1}\n\twaitstate\n\trelease\n\tend\n\n' if not last else f'\tgoto {self.name}_EventScript_HallOfFame\n\n'
            gate = f'\tcallnative Saga_CountBadgesHere\n\tgoto_if_lt VAR_RESULT, {self.gyms}, Regions_EventScript_NeedBadges\n' if i == 0 else ''; wait = self.D.get('league_after') if i == 0 else None
            if wait: gate += f'\tgoto_if_unset {self.tale_flag(wait[0])}, {s}_Wait\n'; self.scripts[key] += f'{s}_Wait::\n\tmsgbox {s}_WaitText, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'+T(s+'_WaitText', wait[1])
            self.scripts[key] += f'{s}::\n\tlock\n\tfaceplayer\n{gate}\tmsgbox {s}_Intro, MSGBOX_DEFAULT\n\tcleartrainerflag {c}\n\ttrainerbattle_no_intro {c}, {s}_Lose\n\tsetflag {fl}\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n{go}'+T(s+'_Intro', e['intro'])+T(s+'_Lose', e['lose'])+T(s+'_After', e['after'])
            d = self.header(key, self.LAYOUT(key), k, 'MUS_RG_VICTORY_ROAD' if self.bank % 2 else 'MUS_VICTORY_ROAD', 'INDOOR'); d['object_events'] = [obj(e['gfx'], *h.spots['L'], s)]; d['warp_events'] = [warp(x, y, self.CONST(k), list(self.m[k].doors).index('E1')) for x, y in h.exits]; self.maps[key] = d

    def common_script(self):
        D, N, C = self.D, self.name, self.const; P = D['prof']; st = [sp(s) for s in D['starters']]; got = self.flag('GOT_STARTER'); lv = self.real(.09); door = self.m[D['start']].doors['Lab']; opts = ', '.join(f'{N}_Text_{s.title()}' for s in st)
        gear = f'\tcall Saga_EventScript_Gear{D["gear"]}\n' if 'gear' in D else ''
        shop = ''.join(f'\t.2byte ITEM_{it(i)}\n' for i in D['shop'].split()); prize = ''.join(f'\tgiveitem ITEM_{it(i)}\n' for i in D.get('crown', '').split())
        return f'''@ Generated by tools/saga/art/regions.py from regiondata/{self.key}.py

{N}_EventScript_Specialties::
	lock
	faceplayer
	message {N}_Text_Specialties
	waitmessage
	pokemart {N}_Specialties
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
{N}_Specialties::
{shop}	pokemartlistend

{N}_EventScript_Professor::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, {N}_EventScript_ProfessorChampion
	goto_if_set {got}, {N}_EventScript_ProfessorAfter
	msgbox {N}_Text_Professor, MSGBOX_DEFAULT
	message {N}_Text_Choose
	waitmessage
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, {opts}, Saga_Text_OptExit
	switch VAR_RESULT
	case 0, {N}_EventScript_Starter0
	case 1, {N}_EventScript_Starter1
	case 2, {N}_EventScript_Starter2
	goto Regions_EventScript_End
'''+''.join(f'{N}_EventScript_Starter{i}::\n\tgivemon SPECIES_{s}, {lv}\n\tgoto {N}_EventScript_GotStarter\n' for i, s in enumerate(st))+f'''{N}_EventScript_GotStarter::
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	setflag {got}
	playfanfare MUS_OBTAIN_ITEM
	msgbox Regions_Text_GotStarter, MSGBOX_DEFAULT
{N}_EventScript_ProfessorAfter::
{gear}	msgbox {N}_Text_ProfessorAfter, MSGBOX_DEFAULT
	release
	end
{N}_EventScript_ProfessorChampion::
	msgbox {N}_Text_ProfessorChampion, MSGBOX_DEFAULT
	release
	end

{N}_EventScript_HallOfFame::
	goto_if_set FLAG_SYS_GAME_CLEAR, {N}_EventScript_Crowned
	setflag FLAG_SYS_GAME_CLEAR
	playfanfare MUS_OBTAIN_BADGE
	msgbox {N}_Text_Crown, MSGBOX_DEFAULT
{prize}{N}_EventScript_Crowned::
	msgbox {N}_Text_HallOfFame, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	fadescreen FADE_TO_WHITE
	delay 60
	warp {self.CONST(D['start'])}, {door[0]}, {door[1]+1}
	waitstate
	release
	end

'''+''.join(T(f'{N}_Text_{a}', b) for a, b in [*((s.title(), s) for s in st), ('Specialties', D['shoptext']), ('Professor', P['intro']), ('Choose', P['name']+': Qual deles vai com você?'), ('ProfessorAfter', P['after']), ('ProfessorChampion', P['champion']), ('Crown', D['crowntext']), ('HallOfFame', f'O seu nome e o dos seus POKéMON ficam para sempre no HALL DA FAMA de {D["title"]}!')])

    def build(self, preview):
        ice = list(source('PALLET_TOWN').palette(CLIFF_PAL)); ice[9:15] = ICE_COLOURS; self.plans(); base = Tileset(f'{self.key}_1_frlg', {}); self.draw(base)
        n = len(base.meta)
        for b in ('center', 'mart', 'gym'): stock(base, b)
        self.pack(base); print(self.key, len(self.m), 'maps', n, 'terrain metatiles;', [(len(s.tiles), len(s.meta), ' '.join(sorted(s.stock))) for s in self.sets])
        limit = 640+n
        for a, s, b in self.links:  # a neighbour's edge is drawn with one's own set: only terrain may lie there
            for k, q in ((a, s), (b, BACK[s])): self.check(self.m[a].set is self.m[b].set or (johto.edge(self.m[k], q) < limit).all() or all(int(v) < limit or (self.m[a].set.entry(int(v)) == self.m[b].set.entry(int(v)) if int(v)-640 < min(len(self.m[a].set.meta), len(self.m[b].set.meta)) else False) for v in np.unique(johto.edge(self.m[k], q))), k, 'building too close to the edge', q)
        self.outdoors()
        for n, (k, m) in enumerate(self.m.items()): johto.dress(m, self.bank*100+n+71, {(e['x'], e['y']) for e in self.maps[k]['bg_events']})
        self.interiors(); self.chambers(); self.script = self.common_script()
        for k, l in self.trans.items():
            n = f'{self.NAME(k)}_OnTransition'; l = ''.join(l)
            if f'{n}::\n' in self.scripts[k]: self.scripts[k] = self.scripts[k].replace(f'{n}::\n', f'{n}::\n{l}', 1)
            else: self.scripts[k] = f'{n}::\n{l}\tend\n\n'+self.scripts[k]
        for t in self.tales: self.check(t.get('told'), 'tale not told', t['key'], t['at'])
        for k in self.scripts:
            for i in range(1, 9): self.scripts[k] = self.scripts[k].replace(f'\t@GATES{i}@\n', ''.join(f'\tsetflag {f}\n' for f in self.gates.get(i, ())))
        self.check(len(self.trainers) <= 128, 'too many trainers', len(self.trainers)); self.check(len(self.flags) <= 115, 'too many flags', len(self.flags))
        if preview:
            for k, m in self.m.items(): m.preview(f'{preview}/{self.key}_{k}.png', 1, dict(Plain='frlg').get(self.mood(k), self.mood(k).lower()))
            for k, h in self.layouts: h.preview(f'{preview}/hall_{self.key}_{k}.png')
            self.overview(preview)
        print(' ', len(self.maps), 'maps', len(self.trainers), 'trainers', len(self.flags), 'flags')

    def overview(self, preview):
        """The whole region in one picture, every map where its connections put it."""
        from PIL import Image
        at = {self.order[0]: (0, 0)}; todo = [self.order[0]]
        for a in todo:
            A = self.m[a]
            for s, b in self.near[a].items():
                if b in at: continue
                B = self.m[b]; o = A.port[s]-B.port[BACK[s]]; x, y = at[a]; at[b] = dict(N=(x+o, y-B.h), S=(x+o, y+A.h), E=(x+A.w, y+o), W=(x-B.w, y+o))[s]; todo.append(b)
        x0, y0 = min(x for x, y in at.values()), min(y for x, y in at.values()); w, h = max(at[k][0]+self.m[k].w for k in at)-x0, max(at[k][1]+self.m[k].h for k in at)-y0; o = Image.new('RGB', (w*16, h*16), (40, 0, 40))
        for k, (x, y) in at.items(): o.paste(Image.open(f'{preview}/{self.key}_{k}.png'), ((x-x0)*16, (y-y0)*16))
        o.save(f'{preview}/{self.key}.png'); o.thumbnail((1900, 1900)); o.save(f'{preview}/{self.key}_small.png')

    def emit(self, L, G, H, W):
        for s in self.sets: s.save()
        for key, m in list(self.m.items())+self.layouts:
            d = f'data/layouts/{self.NAME(key)}'; os.makedirs(p(d), exist_ok=True); v = self.places.get(key) if key in self.m else None
            if v: extra = dict(primary_tileset=mood_symbol(v.get('mood', self.D['mood'])), secondary_tileset=m.set.symbol, layout_version='frlg'); f = v.get('fill') or self.plan[key].fill if v['t'] != 'town' else v.get('fill', 'T'); fill, sea = remix.outside(m.id)
            else: extra = dict(primary_tileset=m.src.primary, secondary_tileset=m.src.secondary, layout_version='frlg' if m.src.frlg else 'emerald'); fill = m.src.border
            el = 1 << 12 if v and sea else 0
            with open(p(d, 'border.bin'), 'wb') as h: h.write(struct.pack('<4H', *[x & 1023 | 1 << 10 | el for x in fill]))
            L['layouts'].append(dict(id=self.LAYOUT(key), name=self.NAME(key)+'_Layout', width=int(m.w), height=int(m.h), border_width=2, border_height=2, border_filepath=d+'/border.bin', blockdata_filepath=d+'/map.bin', **extra))
            with open(p(d, 'map.bin'), 'wb') as h: h.write((m.id | m.col << 10 | m.el << 12).astype('<u2').tobytes())
        order = list(self.places)+[k for k in self.maps if k not in self.places]; g = f'gMapGroup_{self.name}'; old = G.get(g, []); new = [self.NAME(k) for k in order]
        if g not in G['group_order']: G['group_order'].append(g)
        G[g] = old+[n for n in new if n not in old]; assert set(old) <= set(new), ('map numbers are in saves: never remove one', set(old)-set(new)); self.group = G[g]; self.stand = {}
        for k in order:
            for o in self.maps[k]['object_events']: o.pop('_tale', None)
            jdump(f'data/maps/{self.NAME(k)}/map.json', self.maps[k]); write(f'data/maps/{self.NAME(k)}/scripts.inc', f'{self.NAME(k)}_MapScripts::\n'+(f'\tmap_script MAP_SCRIPT_ON_TRANSITION, {self.NAME(k)}_OnTransition\n' if f'{self.NAME(k)}_OnTransition::' in self.scripts[k] else '')+'\t.byte 0\n\n'+self.scripts[k])
            if k in self.m: x, y = next(((x, y+1) for x, y in self.m[k].doors.values()), None) or self.plan[k].walk[len(self.plan[k].walk)//2][0]
            else: w = self.maps[k]['warp_events'][0]; x, y = w['x'], w['y']-1
            self.stand[k] = int(x), int(y)
        write(f'data/scripts/saga_{self.key}.inc', self.script); H['heal_locations'] = [h for h in H['heal_locations'] if h['map'] != 'x']; have = {h['id']: h for h in H['heal_locations']}
        for h in self.heals: have[h['id']].update(h) if h['id'] in have else H['heal_locations'].append(h)
        W['encounters'] += self.wild

mood_symbol = lambda m: 'gTileset_General_Frlg' if m == 'Plain' else moods.SYMBOL(m)
def numbered(path, key, names, line, first=0):
    t = read(path) if os.path.exists(p(path)) else ''; a = t.find(f'// {key} begin'); old = re.findall(r'#define (\w+)', t[a:t.index(f'// {key} end')]) if a >= 0 else []
    return ''.join(line(i, n) for i, n in enumerate(old+[n for n in dict.fromkeys(names) if n not in old]))

def one(a): r = Region(a[0]); r.build(a[1]); return r
def main():
    args = sys.argv[1:]; preview = args.pop(0) if args and '/' in args[0] else None; have = [k for k in ORDER if os.path.exists(p(f'tools/saga/art/regiondata/{k}.py'))]; R = []
    if args: have = [k for k in have if k in args]
    if preview: os.makedirs(preview, exist_ok=True)
    import multiprocessing
    with multiprocessing.get_context('fork').Pool(min(4, os.cpu_count())) as pool: R = pool.map(one, [(k, preview) for k in have], 1)
    bad = [x for r in R for x in r.problems]
    for x in bad: print('PROBLEM', *x)
    if bad or args: sys.exit(1 if bad else 0)
    moods.make(); L = json.loads(read('data/layouts/layouts.json')); mine = tuple(f'LAYOUT_{r.const}_' for r in R); L['layouts'] = [l for l in L['layouts'] if not l.get('id', '').startswith(mine)]
    G = json.loads(read('data/maps/map_groups.json')); H = json.loads(read('src/data/heal_locations.json')); W = json.loads(read('src/data/wild_encounters.json')); E = W['wild_encounter_groups'][0]; E['encounters'] = [e for e in E['encounters'] if not e['map'].startswith(tuple(f'MAP_{r.const}_' for r in R))]
    for r in R: r.emit(L, G, H, E)
    import original; original.save_extra()
    jdump('data/layouts/layouts.json', L); jdump('data/maps/map_groups.json', G); jdump('src/data/heal_locations.json', H); jdump('src/data/wild_encounters.json', W)
    flags = '// Generated by tools/saga/art/regions.py. Saves use these numbers: they never move.\n'; foes = flags
    for r in R:
        flags += f'// {r.name} begin\n'+numbered('include/constants/saga_region_flags.h', r.name, [f'FLAG_{r.const}_STARTED']+r.flags, lambda i, n: f'#define {n:<43} SAGA_REGION_FLAG({r.bank}, 0x{0x89+i:02X})\n')+f'// {r.name} end\n'
        foes += f'// {r.name} begin\n'+numbered('include/constants/saga_region_opponents.h', r.name, [c for c, _ in r.trainers], lambda i, n: f'#define {n:<43} (SAGA_REGION_TRAINERS_START + {r.bank*128+i})\n')+f'// {r.name} end\n'
    write('include/constants/saga_region_flags.h', flags); write('include/constants/saga_region_opponents.h', foes)
    section('src/data/trainers_saga.party', '/* Regions begin (tools/saga/art/regions.py) */', '/* Regions end */', '\n'.join(b for r in R for _, b in r.trainers))
    write('data/scripts/saga_regions.inc', common.SCRIPT+''.join(T(a, b) for a, b in common.TEXTS.items()))
    write('data/scripts/saga_regions_test.inc', '@ Generated by tools/saga/art/regions.py: one jump per map, for tools/saga/run.sh. Not in release builds.\n\n'+''.join(f'Saga_Test_R_{r.name}_{k}::\n\twarp {r.CONST(k)}, {x}, {y}\n\twaitstate\n\tend\n\n' for r in R for k, (x, y) in r.stand.items()))
    play = ''; scenes = []
    for r in R:
        for u in r.tales:
            tag = f'{r.name}_{u["key"]}'; f = r.tale_flag(u['key']); need = u.get('need', 0); hall = f'{u["at"]}_{u["key"]}' if 'hall' in u else None
            play += f'Saga_Test_T_{tag}::\n'+''.join(f'\tsetflag FLAG_BADGE0{i}_GET\n' for i in range(1, min(need, r.gyms)+1))+('\tsetflag FLAG_SYS_GAME_CLEAR\n' if need > r.gyms else '')+''.join(f'\tsetflag {r.villain_flag() if a == "villain" else r.tale_flag(a)}\n' for a in u.get('prev', '').split())
            ask = u.get('ask', '').split(':'); play += (f'\tadditem ITEM_{ask[1]}, {(ask+["1"])[2]}\n' if ask[0] == 'item' else '')+f'\trelease\n\tend\n\nSaga_Test_C_{tag}::\n\tsetvar VAR_RESULT, 0\n\tgoto_if_unset {f}, Saga_Test_C_End\n\tsetvar VAR_RESULT, 1\n\tend\n\n'
            for k in (hall,) if hall else (u['at'],):
                end = f'EventScript_Boss' if hall else f'EventScript_Tale{u["key"]}'; o = next((i, o) for i, o in enumerate(r.maps[k]['object_events']) if o['script'].endswith(end)); g = G['group_order'].index(f'gMapGroup_{r.name}')
                if 'rift' not in u and ask[0] != 'mon': x, y = r.stand[k]; scenes.append(f'{g} {r.group.index(r.NAME(k))} {o[1]["x"]} {o[1]["y"]+1} {o[0]+1} Saga_Test_T_{tag} Saga_Test_C_{tag} {o[1]["script"]}')
    write('data/scripts/saga_regions_test.inc', read('data/scripts/saga_regions_test.inc')+'Saga_Test_C_End::\n\tend\n\n'+play); write('tools/saga/tales.txt', '\n'.join(scenes)+'\n')
    section('data/event_scripts.s', '@ Regions (tools/saga/art/regions.py)', '@ Regions end', '\t.include "data/scripts/saga_regions.inc"\n'+''.join(f'\t.include "data/scripts/saga_{r.key}.inc"\n'+''.join(f'\t.include "data/maps/{n}/scripts.inc"\n' for n in r.group) for r in R)+'#ifndef NDEBUG\n\t.include "data/scripts/saga_regions_test.inc"\n#endif', '#ifndef NDEBUG\n\t.include "data/scripts/saga_test.inc"')
    # names of the places, by map number
    names = {}; body = ''; rows = ''
    for r in R:
        inv = {r.NAME(k): v for k, v in r.names.items()}
        for n in r.group: names.setdefault((r.name, inv[n]), f'sPlace_{r.name}{len(names)}')
    for (rg, n), s in names.items(): body += f'static const u8 {s}[] = _("{n}");\n'
    for r in R:
        inv = {r.NAME(k): v for k, v in r.names.items()}; body += f'static const u8 *const sPlaces_{r.name}[] =\n{{\n'+''.join(f'    {names[r.name, inv[n]]}, // {n}\n' for n in r.group)+'};\n'; rows += f'    {{sPlaces_{r.name}, MAP_GROUP({r.CONST(r.order[0])}), ARRAY_COUNT(sPlaces_{r.name})}},\n'
    write('src/data/saga_places.h', '// Generated by tools/saga/art/regions.py\n'+body+'static const struct SagaPlaces sSagaPlaces[] =\n{\n'+rows+'};\n')
    sets = [s for r in R for s in r.sets]; b, e = '// Regions begin (tools/saga/art/regions.py)', '// Regions end'
    section('src/data/tilesets/graphics.h', b, e, moods.graphics()+'\n'+'\n'.join(f'const u32 gTilesetTiles_{s.symbol[9:]}[] = INCGFX_U32("{s.dir}tiles.png", ".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_{s.symbol[9:]}[][16] =\n{{\n'+''.join(f'    INCGFX_U16("{s.dir}palettes/{i:02}.pal", ".gbapal"),\n' for i in range(16))+'};\n' for s in sets))
    section('src/data/tilesets/metatiles.h', b, e, '\n'.join(f'const u16 gMetatiles_{s.symbol[9:]}[] = INCBIN_U16("{s.dir}metatiles.bin");\nconst u16 gMetatileAttributes_{s.symbol[9:]}[] = INCBIN_U16("{s.dir}metatile_attributes.bin");' for s in sets))
    section('src/data/tilesets/headers.h', b, e, moods.headers()+'\n'+'\n'.join(f'const struct Tileset {s.symbol} =\n{{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_{s.symbol[9:]},\n    .palettes = gTilesetPalettes_{s.symbol[9:]},\n    .metatiles = gMetatiles_{s.symbol[9:]},\n    .metatileAttributes = gMetatileAttributes_{s.symbol[9:]},\n    .callback = NULL,\n}};\n' for s in sets))
    section('include/tilesets.h', b, e, ''.join(f'extern const struct Tileset {s.symbol};\n' for s in sets)+''.join(f'extern const struct Tileset {moods.SYMBOL(m)};\n' for m in moods.MOODS), 'extern const struct Tileset gTileset_JohtoA;')
    pals, rows = {}, ''
    for t in sets:
        for kind, (ids, _, _, door) in sorted(t.stock.items()):
            kind = kind.split('@')[0]
            if not door or (door[0].secondary, door[1]) not in door_table(): continue
            s, n = door; snd, tiles, pal = door_table()[s.secondary, n]; dx, dy = BUILDINGS[kind][:2]; pal = [t.origin.get((s.secondary, v), v) if v >= s.npal else v for v in pal]; name = pals.setdefault(tuple(pal), f'sDoorAnimPalettes_Regions_{len(pals)}')
            rows += f'    {{\n        .metatileNum = 0x{int(ids[dy, dx]):03X},\n        .tileset = &{t.symbol},\n        .sound = {snd},\n        .size = DOOR_SIZE_1x1,\n        .tiles = {tiles},\n        .palettes = {name}\n    }},\n'
    write('src/data/saga_doors_regions.h', '// Generated by tools/saga/art/regions.py\n#ifdef SAGA_DOOR_TILES\n'+''.join(f'static const u8 {n}[] = {{{", ".join(map(str, v))}}};\n' for v, n in pals.items())+'#else\n'+rows+'#endif\n')
    captain(R)

def captain(R):
    """The ports of the S.S. Meridian, one for each region, open to the Champion of the one before."""
    s, add, case = '', '', ''
    for r in R:
        N = r.name; x, y = r.arrival; before = r.D['after']; add += f'\tsetvar VAR_0x8004, REGION_{before}\n\tcallnative Saga_IsChampionOf\n\tcall_if_eq VAR_RESULT, TRUE, Captain_EventScript_Offer{N}\n'; case += f'\tcase REGION_{r.const}, Captain_EventScript_To{N}\n'
        s += f'Captain_EventScript_Offer{N}::\n\tdynmultipush Captain_Text_{N}, REGION_{r.const}\n\treturn\n\nCaptain_EventScript_To{N}::\n\tgoto_if_set FLAG_{r.const}_STARTED, Captain_EventScript_Sail{N}\n\tmsgbox Captain_Text_First{N}, MSGBOX_DEFAULT\nCaptain_EventScript_Sail{N}::\n\tcall SSMeridian_EventScript_Sail\n\twarp {r.CONST(r.D["start"])}, {x}, {y}\n\twaitstate\n\trelease\n\tend\n\n'+T(f'Captain_Text_{N}', r.D['title'])+T(f'Captain_Text_First{N}', r.D['captain'])
    write('data/scripts/saga_captain.inc', '@ Generated by tools/saga/art/regions.py\n\nCaptain_EventScript_OfferAll::\n'+add+'\treturn\n\nCaptain_EventScript_Go::\n'+case+'\tgoto SSMeridian_EventScript_Release\n\n'+s)

if __name__ == '__main__': main()
