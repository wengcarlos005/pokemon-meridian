#!/usr/bin/env python3
"""Generates Johto from johto_data.py: two tilesets, the maps with their events, scripts, trainers and encounters.
Every map is walked before it is written: ports, doors, people and items must all be within reach."""
import copy, json, os, re, sys
from mapkit import *
import mapkit
from original import BUILDINGS, building, borrow, cliffs, size, source, door_table
from halls import HALLS
from johto_data import *
from kanto_data import KANTO
import texture

NAME = lambda k: 'Johto_'+k
CONST = lambda k: 'MAP_JOHTO_'+re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', k).upper().replace('__', '_')
LAYOUT = lambda k: CONST(k).replace('MAP_', 'LAYOUT_')
p = lambda *a: os.path.join(ROOT, *a)
def write(path, text):
    os.makedirs(os.path.dirname(p(path)), exist_ok=True)
    with open(p(path), 'w', encoding='utf-8') as f: f.write(text)
def read(path):
    with open(p(path), encoding='utf-8') as f: return f.read()

CLIFF_PAL = 1  # the shared palette that draws the cliffs

def stock(ts, kind):
    if kind not in ts.stock: ts.stock[kind] = building(ts, kind)
    return ts.stock[kind]

class JMap(Map):
    def __init__(self, ts, spec, seed):
        w, h = spec['size']; g = np.full((h, w), spec.get('fill', 'T')); self.spec = spec
        def rect(c, x0, y0, x1, y1): g[y0:y1, x0:x1] = c
        for r in spec['open']: rect('.', *r)
        for k, c in (('trees', 'T'), ('rocks', 'R'), ('ice', 'I')):
            for r in spec.get(k, ()): assert not any(v % 2 for v in r), r; rect(c, *r)
        for c, *r in spec['rect']:
            if c == 'f':  # flowers grow two by two, not in rows
                x0, y0, x1, y1 = r; y, x = np.mgrid[y0:y1, x0:x1]; g[y0:y1, x0:x1][(x+y) % 2 == 0] = 'f'
            else: rect(c, *r)
        self.walk = []
        for c, pts in spec['path']:
            for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
                a, b, e, f = min(x0, x1), min(y0, y1), max(x0, x1)+2, max(y0, y1)+2
                if x1 >= w-1 or x0 >= w-1: e = w
                rect(c, a, b, min(e, w), min(f, h)); self.walk.append(((x0, y0), (x1, y1)))
        self.build = [b for b in spec.get('build', ())]
        for kind, x, y, dest in self.build+[(*b, None) for b in spec.get('prop', ())]:
            iw, ih = size(kind); dx = BUILDINGS[kind][0] or 0; a = g[y-ih:y, x-dx:x-dx+iw]
            assert a.shape == (ih, iw) and np.isin(a, ('.', 'f')).all(), (spec['sec'], kind, x, y, a)
            a[...] = '.'
        if spec.get('kind', 'ROUTE') == 'ROUTE':
            for side, (wall, road) in spec.get('ends', {}).items():  # the last steps of a route already look like the town it leads to
                a = g[dict(N=np.s_[:8], S=np.s_[-8:], W=np.s_[:, :8], E=np.s_[:, -8:])[side]]; a[np.isin(a, ('R', 'I', 'T')) if wall != 'T' else np.isin(a, ('R', 'I'))] = wall
                if wall == 'R' and spec.get('fill') == 'I':  # a pair of trees between the ice and the bare rock
                    a = g[dict(N=np.s_[6:8], S=np.s_[-8:-6], W=np.s_[:, 6:8], E=np.s_[:, -8:-6])[side]]; a[a == 'R'] = 'T'
                a = g[dict(N=np.s_[:5], S=np.s_[-5:], W=np.s_[:, :5], E=np.s_[:, -5:])[side]]; a[np.isin(a, ('s', 'o', 'm'))] = road
        self.grid = g; self.rocks = np.isin(g, ('R', 'I')); rows = [''.join('.' if c in 'RI' else c for c in r) for r in g]
        super().__init__(ts, rows, seed); self.paint_rocks()

    def finish(self, ts):
        self.ts = ts; self.doors = {}
        for b in self.build+[(*b, None) for b in self.spec.get('prop', ())]: self.place(*b)

    def place(self, kind, x, y, dest):
        """Puts a building with its door in column x; y is the first row below it."""
        ids, col, el, _ = stock(self.ts, kind); dx, dy = BUILDINGS[kind][:2]; h, w = ids.shape; s = np.s_[y-h:y, x-(dx or 0):x-(dx or 0)+w]
        self.id[s], self.col[s], self.el[s] = ids, col, el
        if dest is not None: self.doors[dest] = (x, y-h+dy)

    def paint_rocks(self):
        for y, x in zip(*np.nonzero(self.rocks)):
            if not hasattr(self, 'cliff'): self.cliff = cliffs(self.rocks)
            n = int(self.cliff[y, x])
            if self.grid[y, x] == 'I':
                e, a = self.ts.entry(n); n = self.ts.add([v & 0xFFF | ICE << 12 if v >> 12 == CLIFF_PAL else v for v in e], a)
            self.id[y, x] = n
        self.col[self.rocks] = 1; self.el[self.rocks] = 0
ICE = 12
ICE_COLOURS = [(238, 238, 246), (205, 230, 238), (180, 205, 238), (123, 180, 230), (90, 156, 197), (74, 115, 172)]  # Seafoam Islands

# ---------------------------------------------------------------- writing the game's files
def obj(gfx, x, y, script, flag='0', move='MOVEMENT_TYPE_FACE_DOWN', sight=0, local=None):
    o = dict(type='object', graphics_id='OBJ_EVENT_GFX_'+gfx, x=int(x), y=int(y), elevation=3, movement_type=move, movement_range_x=1, movement_range_y=1,
             trainer_type='TRAINER_TYPE_NORMAL' if sight else 'TRAINER_TYPE_NONE', trainer_sight_or_berry_tree_id=str(sight), script=script, flag=flag)
    return dict(local_id=local, **o) if local else o
def text(label, s):
    parts = re.split(r'(?<=\\n)|(?<=\\p)|(?<=\\l)', s); return f'{label}::\n'+''.join(f'\t.string "{t}"\n' for t in parts[:-1])+f'\t.string "{parts[-1]}$"\n\n'
def header(key, layout, sec, music, kind, conn=None, **k):
    out = kind != 'INDOOR'
    d = dict(id=CONST(key), name=NAME(key), layout=layout, music=music, region='REGION_JOHTO', region_map_section=sec, requires_flash=False, weather='WEATHER_SNOW' if key == 'Route44' else 'WEATHER_SUNNY' if out else 'WEATHER_NONE',
             map_type='MAP_TYPE_'+kind, allow_cycling=out, allow_escaping=False, allow_running=True, show_map_name=out, floor_number=0, battle_scene='MAP_BATTLE_SCENE_NORMAL', connections=conn)
    return dict(d, object_events=[], warp_events=[], coord_events=[], bg_events=[], **k)
def warp(x, y, dest, i, el=0): return dict(x=int(x), y=int(y), elevation=el, dest_map=dest, dest_warp_id=str(i))

SEC = lambda k: 'MAPSEC_JOHTO_'+MAPS[k]['sec'].replace(' ', '_').replace('.', '')
trainers = []; done = {}; scripts = {}; maps = {}; layouts = []; flags = []; wild = []; heals = []; tests = []
def trainer(t):
    const = 'TRAINER_JOHTO_'+t['key'].upper(); assert const not in [a for a, _ in trainers], const
    party = ''
    for m in t['team'].split(';'):
        m, _, item = m.partition(' @ '); sp, lv = m.rsplit(' ', 1); party += f'\n{sp}'+(f' @ {item}' if item else '')+f'\nLevel: {lv}\n'
    smart = 'Smart Trainer / Smart Switching' if t['items'] or t['cls'].split()[0] in ('Leader', 'Elite', 'Champion', 'Rival') else 'Basic Trainer'
    trainers.append((const, f"=== {const} ===\nName: {t['name']}\nClass: {t['cls']}\nPic: {t['pic']}\nGender: {t['sex']}\nMusic: {t['music']}\n"+(f"Items: {t['items']}\n" if t['items'] else '')+f"Double Battle: No\nAI: {smart}\n{party}"))
    return const
PIC = {'Hiker Frlg': 'Hiker Frlg', 'Channeler Frlg': 'Channeler Frlg', 'Team Rocket Frlg': 'Rocket Grunt M Frlg', 'Cooltrainer Frlg': 'Cooltrainer M Frlg', 'Psychic Frlg': 'Psychic M Frlg'}
def grunt(where, i, row):
    cls, gfx, name, team = row[:4]; intro = row[4] if len(row) > 4 else "The LEADER is just ahead. First, me!"
    lady = gfx in ('ROCKET_F', 'COOLTRAINER_F', 'LASS_FRLG', 'BEAUTY_FRLG', 'CHANNELER', 'PICNICKER_FRLG')
    pic = 'Rocket Grunt F Frlg' if gfx == 'ROCKET_F' else 'Cooltrainer F Frlg' if gfx == 'COOLTRAINER_F' else PIC.get(cls, cls)
    return T(f'{where}_{i+1}', cls, pic, gfx, name, team, intro, "You're the real thing!", "The road ahead is yours.", 'Female' if lady else 'Male', 'Cute' if lady else 'Serious')
def simple_trainer(key, t):
    c = trainer(t); s = f'{NAME(key)}_EventScript_{t["key"]}'
    scripts[key] += f'{s}::\n\ttrainerbattle_single {c}, {s}_Intro, {s}_Lose\n\tmsgbox {s}_After, MSGBOX_AUTOCLOSE\n\tend\n\n'+text(s+'_Intro', t['intro'])+text(s+'_Lose', t['lose'])+text(s+'_After', t['after'])
    return s, c
def talk(key, tag, s):
    n = f'{NAME(key)}_EventScript_{tag}'; scripts[key] += f'{n}::\n\tmsgbox {n}_Text, MSGBOX_NPC\n\tend\n\n'+text(n+'_Text', s); return n

def interior(key, layout, exits, town, sec, music, people):
    d = header(key, layout, sec, music, 'INDOOR'); i = [k for k in done[town].doors].index(key.split('_', 1)[1])
    d['warp_events'] = [warp(x, y, CONST(town), i, 3) for x, y in exits]; d['object_events'] = people; maps[key] = d

def redraw(kanto, preview):
    """New shapes for existing maps: moves their events to the places listed in kanto_data.py."""
    for k, m in kanto.items():
        v = KANTO[k]; f = f'data/maps/{k}/map.json'; d = json.loads(read(f))
        for n, (x, y) in m.doors.items(): d['warp_events'][n].update(x=int(x), y=int(y))
        for kind in ('object_events', 'coord_events', 'bg_events'):
            assert len(d[kind]) == len(v[kind]), (k, kind)
            for e, (x, y) in zip(d[kind], v[kind]): e.update(x=x, y=y)
        for i, (x, y) in enumerate(v['bg_events']):
            if i not in v.get('doors_with_text', ()): check(m.col[y, x] == 0 and m.grid[y, x] in '.f', k, 'sign', x, y); m.id[y, x], m.col[y, x], m.el[y, x] = 3, 1, 0
        far = m.reach(v['start'])
        for x, y in v['exits']+v['object_events']+v['coord_events']+[(x, y+1) for x, y in m.doors.values()]: check((x, y) in far, k, 'cell', x, y)
        jdump(f, d); emit_redraw.append((k, v, m))
        for other, local, x, y in v.get('clones', ()):
            g = f'data/maps/{other}/map.json'; c = json.loads(read(g))
            for e in c['object_events']:
                if e.get('target_local_id') == local: e.update(x=x, y=y)
            jdump(g, c)
        if preview: m.preview(f'{preview}/k_{k}.png', 1)
emit_redraw = []

def edge(m, s): return m.id[dict(N=np.s_[:7], S=np.s_[-7:], W=np.s_[:, :8], E=np.s_[:, -8:])[s]]

def dress(m, seed, spots):
    """Flowers, tufts, pebbles... and the shadow of the houses. spots: cells to leave plain."""
    rows = np.array([list(r) for r in m.rows]); tree = rows == 'T'; below = np.zeros_like(tree); below[:-1] = tree[1:]; land = m.id.copy(); house = np.isin(m.id, [n for k in m.ts.stock.values() for n in np.unique(k[0]) if n not in texture.PLAIN]) & (rows == '.') & (m.col == 1)
    for y in range(m.h):
        for x in range(1, m.w):
            if house[y, x-1] and not house[y, x] and m.col[y, x] == 0 and int(m.id[y, x]) in texture.PLAIN: land[y, x] = texture.SHADOW[0 if not y or not house[y-1, x-1] else 1]
    free = (m.col == 0) | (rows == 'w'); m.id = np.where(free & ~below, texture.scatter(land, seed, tree, rows == 'w', spots), m.id)

def share(maps):
    """A map seen from a neighbour is drawn with the neighbour's secondary set, so what lies near such an edge moves to free places
    of the primary set, which both load."""
    G = 'data/tilesets/primary/general_frlg/'; meta = [list(m) for m in struct.iter_unpack('<8H', base(G+'metatiles.bin'))]; attr = list(struct.unpack('<640I', base(G+'metatile_attributes.bin')))
    used = set()
    for l in json.loads(read('data/layouts/layouts.json'))['layouts']:
        if l.get('primary_tileset') == 'gTileset_General_Frlg' and l['id'] not in [v['layout'] for _, v, _ in emit_redraw]:
            for f in (l['blockdata_filepath'], l['border_filepath']):
                with open(p(f), 'rb') as h: used |= {v & 1023 for v, in struct.iter_unpack('<H', h.read())}
    used |= {int(v, 16) for v in re.findall(r'#define METATILE_General\w+\s+(0x[0-9A-F]+)', read('include/constants/metatile_labels.h'))}|set(sum((list(t) for t in (SAND, WATER, MOWED, STONE) if isinstance(t, tuple)), []))
    for m, _ in maps: used |= {int(v) for v in np.unique(m.id) if v < NP}
    # places taken by an earlier run are free again: only what this function writes uses them
    slots = f'tools/saga/art/shared_metatiles.json'; old = json.loads(read(slots)) if os.path.exists(p(slots)) else []
    free = [n for n in range(1, NP) if (n not in used or n in old) and n not in texture.RESERVED]; moved = {}
    for m, sides in maps:
        y, x = np.mgrid[0:m.h, 0:m.w]; near = np.zeros_like(m.id, bool)
        for s in sides: near |= dict(N=y < 7, S=y >= m.h-7, W=x < 8, E=x >= m.w-8)[s]
        for n in np.unique(m.id[near & (m.id >= NP)]):
            if n in moved: continue
            assert n < common, ('building too close to the edge', n); e, a = m.ts.entry(int(n)); assert all((t & 1023) < 640 and t >> 12 < 7 for t in e), ('building too close to the edge', n)
            moved[int(n)] = k = free.pop(0); meta[k], attr[k] = e, a
    for m, _ in maps:
        for n, k in moved.items(): m.id[m.id == n] = k
    texture.metatiles(meta, attr); texture.write_tiles()
    with open(p(G+'metatiles.bin'), 'wb') as f: f.write(b''.join(struct.pack('<8H', *m) for m in meta))
    with open(p(G+'metatile_attributes.bin'), 'wb') as f: f.write(struct.pack('<640I', *attr))
    jdump(slots, sorted(moved.values())); print('shared', len(moved), 'metatiles;', len(free), 'places left')

problems = []; common = 0
# Five building palettes fit in a set: which set each town uses (A: Pallet, lab, lighthouse).
SETS = dict(Violet='B', Ecruteak='B', Blackthorn='B', Goldenrod='C', Azalea='D', ViridianCity_Frlg='D', Olivine='E', SilverPath='E')
def check(ok, *what):
    if not ok: problems.append(what)

def build(preview=None):
    global common
    # Neighbours show each other's edges, so everything common to both sets has the same number in both.
    for a, s, b in LINKS:
        for k, side, o in ((a, s, b), (b, dict(N='S', S='N', E='W', W='E')[s], a)):
            if MAPS[k].get('kind', 'ROUTE') == 'ROUTE': MAPS[k].setdefault('ends', {})[side] = (MAPS[o].get('fill', 'T'), MAPS[o]['path'][0][0])
    ice = list(source('PALLET_TOWN').palette(CLIFF_PAL)); ice[9:15] = ICE_COLOURS
    town = Tileset('johto_a_frlg', {ICE: ice}); order = list(MAPS)
    for n, k in enumerate(order): done[k] = JMap(town, MAPS[k], n+11)
    kanto = {k: JMap(town, v, n+41) for n, (k, v) in enumerate(KANTO.items())}
    from pallet import PALLET, ROUTE1
    first = Map(town, [''.join('.' if c in 'LACH' else c for c in r) for r in ([r.replace('sT', 'TT') if r.endswith('sT') else r for r in PALLET])], 3), Map(town, ROUTE1, 7)
    print('terrain', len(town.tiles), len(town.meta))
    for b in ('center', 'mart', 'gym'): stock(town, b)  # drawn with shared art: the same everywhere
    common = NP+len(town.meta); sets = {}
    for q in 'ABCDE':
        sets[q] = Tileset(f'johto_{q.lower()}_frlg', town.pal)
        for f in ('tiles', 'meta', 'attr', 'seen', 'made'): setattr(sets[q], f, copy.deepcopy(getattr(town, f)))
    town = sets['A']; kinds = lambda spec: [b[0] for b in spec.get('build', ())]+[b[0] for b in spec.get('prop', ())]
    for b in ('pallet', 'lab', 'lighthouse'): stock(town, b)
    for k, m in {**done, **kanto}.items():
        m.set = SETS.get(k, 'A')
        for b in kinds(MAPS.get(k) or KANTO[k]): stock(sets[m.set], b)
    print({q: (len(t.tiles), len(t.meta), sorted(t.stock), ' '.join(k for k in {**done, **kanto} if {**done, **kanto}[k].set == q)) for q, t in sets.items()})
    for k, m in {**done, **kanto}.items(): m.finish(sets[m.set])
    redraw(kanto, preview); m, r = first; m.doors = {}; m.set = r.set = 'A'; m.ts = town
    for kind, x, y in (('pallet', 4, 14), ('pallet', 14, 14), ('lab', 16, 7), ('lighthouse', 19, 17)): JMap.place(m, kind, x, y, None)
    for w in ((16, 7), (14, 14), (7, 0), (9, 22)): check(w in m.reach((4, 14)), 'Pallet', w)
    for w in ((10, 0), (13, 0), (14, 15)): check(w in r.reach((6, 33)), 'Route1', w)
    emit_redraw.extend([('PalletTown_Frlg', dict(layout='LAYOUT_PALLET_TOWN', foreign='S'), m), ('Route1_Frlg', dict(layout='LAYOUT_ROUTE1', foreign=''), r)])
    if preview: m.preview(f'{preview}/k_Pallet.png', 1)
    if problems: sys.exit('\n'.join(map(str, problems)))
    share([(m, v['foreign']) for _, v, m in emit_redraw])
    conn = {k: [] for k in MAPS}; back = dict(N='S', S='N', E='W', W='E'); name = dict(N='up', S='down', E='right', W='left')
    for a, side, b in LINKS:
        off = MAPS[a]['port'][side]-MAPS[b]['port'][back[side]]
        conn[a].append(dict(map=CONST(b), offset=off, direction=name[side])); conn[b].append(dict(map=CONST(a), offset=-off, direction=name[back[side]]))
    for a, side, b in LINKS:  # neighbours draw each other's edge with their own set
        for k, s in ((a, side), (b, back[side])): check(done[a].set == done[b].set or (edge(done[k], s) < common).all(), k, 'landmark too close to the edge', s)
    def cell(k, side):
        v = MAPS[k]['port'][side]; m = done[k]; return dict(N=(v, 0), S=(v, m.h-1), E=(m.w-1, v), W=(0, v))[side]
    for k, m in done.items():
        spec = MAPS[k]; kind = spec.get('kind', 'ROUTE'); scripts[k] = ''; d = header(k, LAYOUT(k), SEC(k), spec['music'], kind, conn[k] or None); maps[k] = d; used = set()
        start = cell(k, next(iter(spec['port']))) if spec['port'] else (12, 13); far = m.reach(start)
        for side in spec['port']: check(cell(k, side) in far, k, 'port', side)
        def put(x, y): check((x, y) in far and (x, y) not in used, k, 'cell', x, y); used.add((x, y)); return x, y
        for dest, (x, y) in m.doors.items():
            check((x, y+1) in far, k, 'door', dest); d['warp_events'].append(warp(x, y, CONST(f'{k}_{dest}'), 1 if dest in ('Center', 'Mart') else 0)); used.add((x, y+1))
        for i, (x, y, s) in enumerate(spec.get('sign', ())):
            check(m.col[y, x] == 0 and m.grid[y, x] in '.f,', k, 'sign', x, y); m.id[y, x], m.col[y, x], m.el[y, x] = 3, 1, 0
            d['bg_events'].append(dict(type='sign', x=x, y=y, elevation=0, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY', script=talk(k, f'Sign{i+1}', s)))
            scripts[k] = scripts[k].replace(f'Sign{i+1}_Text, MSGBOX_NPC', f'Sign{i+1}_Text, MSGBOX_SIGN')
        far = m.reach(start)
        for side, badge in spec.get('gates', {}).items():
            x, y = cell(k, side); blocks = [(x, y), (x, y+1)] if side in 'EW' else [(x, y), (x+1, y)]
            f = f'FLAG_SAGA_JOHTO_GATE_{k.upper()}_{side}'; flags.append(f); s = talk(k, f'Gate{side}', f"Sorry! The road ahead shook apart last\\nnight. The crew only lets strong\\pTRAINERS through: {badge} JOHTO BADGE{'S' if badge > 1 else ''}.")
            step = dict(E=(-1, 0), W=(1, 0), N=(0, 1), S=(0, -1))[side]; d.setdefault('_gates', []).append((f, badge))
            for bx, by in blocks: d['object_events'].append(obj('WORKER_M', bx+step[0], by+step[1], s, f, dict(E='MOVEMENT_TYPE_FACE_LEFT', W='MOVEMENT_TYPE_FACE_RIGHT', N='MOVEMENT_TYPE_FACE_DOWN', S='MOVEMENT_TYPE_FACE_UP')[side])); used.add((bx+step[0], by+step[1]))
        for i, (gfx, x, y, s) in enumerate(spec.get('npc', ())):
            put(x, y); tag = s if s in ('Boat', 'Ferry') else f'Npc{i+1}'
            script = {'Boat': 'Johto_EventScript_Boat', 'Ferry': f'Johto_EventScript_Ferry{k}'}.get(s) or talk(k, tag, s)
            d['object_events'].append(obj(gfx, x, y, script, 'FLAG_SAGA_JOHTO_RADIO_FREED' if gfx == 'ROCKET_M' else '0', 'MOVEMENT_TYPE_FACE_UP' if tag == 'Boat' or tag == 'Ferry' else 'MOVEMENT_TYPE_FACE_DOWN'))
        for t, x, y, who in SILVER:
            if t == k:
                put(x, y); c = trainer(who); s = f'{NAME(k)}_EventScript_Silver'; f = f'FLAG_SAGA_JOHTO_{who["key"]}'; flags.append(f)
                scripts[k] += f'{s}::\n\tlock\n\tfaceplayer\n\ttrainerbattle_no_intro {c}, {s}_Lose\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tremoveobject VAR_LAST_TALKED\n\tsetflag {f}\n\tfadescreen FADE_FROM_BLACK\n\trelease\n\tend\n\n'.replace('\ttrainerbattle_no', f'\tmsgbox {s}_Intro, MSGBOX_DEFAULT\n\ttrainerbattle_no')+text(s+'_Intro', who['intro'])+text(s+'_Lose', who['lose'])+text(s+'_After', who['after'])
                d['object_events'].append(obj('BLUE', x, y, s, f))
        # trainers stand beside the path, looking at it
        cells = []
        for (x0, y0), (x1, y1) in m.walk:
            n = max(abs(x1-x0), abs(y1-y0))
            for i in range(n):
                cx, cy = x0+(x1-x0)*i//n, y0+(y1-y0)*i//n
                for (tx, ty), mv in (((cx, cy-1), 'DOWN'), ((cx, cy+2), 'UP')) if y0 == y1 else (((cx-1, cy), 'RIGHT'), ((cx+2, cy), 'LEFT')): cells.append((tx, ty, mv))
        rows = ROUTE.get(k, ())
        for i, r in enumerate(rows):
            ok = lambda c: (c[0], c[1]) in far and m.grid[c[1], c[0]] in '.f' and not any(abs(c[0]-u[0])+abs(c[1]-u[1]) < 3 for u in used)
            goal = len(cells)*(i+1)//(len(rows)+1); c = min((c for c in cells if ok(c)), key=lambda c: abs(cells.index(c)-goal)); put(c[0], c[1])
            s, _ = simple_trainer(k, grunt(k, i, r)); d['object_events'].append(obj(r[1], c[0], c[1], s, move='MOVEMENT_TYPE_FACE_'+c[2], sight=3))
        if 'item' in spec:  # the farthest corner
            path = [(x, y) for y in range(m.h) for x in range(m.w) if m.grid[y, x] in 'smo']
            x, y = max((c for c in far if m.grid[c[1], c[0]] in '.f' and c not in used), key=lambda c: (min(abs(c[0]-a)+abs(c[1]-b) for a, b in path), c)); put(x, y)
            f = f'FLAG_SAGA_JOHTO_ITEM_{k.upper()}'; flags.append(f); s = f'{NAME(k)}_EventScript_Item'; scripts[k] += f'{s}::\n\tfinditem ITEM_{spec["item"]}\n\tend\n\n'; d['object_events'].append(obj('ITEM_BALL', x, y, s, f))
        if 'legend' in spec: d['object_events'].append(legend(k, *spec['legend'])); put(*spec['legend'][1:])
        if 'wild' in spec:
            sp, lo, hi = spec['wild']; sp = sp.split(); mons = [dict(min_level=lo+j % 3, max_level=max(lo+j % 3, hi-(j % 2)), species='SPECIES_'+sp[(0, 1, 0, 1, 2, 2, 0, 1, 2, 3, 3, 3)[j]]) for j in range(12)]
            wild.append(dict(map=CONST(k), base_label='s'+NAME(k), land_mons=dict(encounter_rate=16, mons=mons)))
        if k == 'NewBark': scripts[k] += f'{NAME(k)}_OnTransition::\n\tsetflag FLAG_SAGA_JOHTO_STARTED\n\tsetrespawn HEAL_LOCATION_JOHTO_NEW_BARK\n\tend\n\n'
        if preview: m.preview(f'{preview}/j_{k}.png', 1)
    for n, (k, m) in enumerate(list(done.items())+[(k, m) for k, _, m in emit_redraw]): dress(m, n+71, {(e['x'], e['y']) for e in maps[k]['bg_events']} if k in maps else set())
    if preview:
        for k, m in done.items(): m.preview(f'{preview}/j_{k}.png', 1)
    town_sets.extend(sets.values())
    interiors(); halls(preview)
    for w in problems: print('PROBLEM', *w)
    if not problems: emit()

def legend(k, sp, x, y):
    s = f'{NAME(k)}_EventScript_{sp.title()}'; f = f'FLAG_SAGA_JOHTO_HIDE_{sp}'; flags.append(f); lv = dict(CELEBI=40, RAIKOU=42, ENTEI=42, SUICUNE=42, LUGIA=50, HO_OH=50)[sp]
    need = 8 if sp in ('LUGIA', 'HO_OH', 'CELEBI') else 4
    scripts[k] += f'''{s}::
	lock
	faceplayer
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, {need}, {s}_Asleep
	setwildbattle SPECIES_{sp}, {lv}
	waitse
	playmoncry SPECIES_{sp}, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, {s}_Stays
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, {s}_Stays
	setflag {f}
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

{s}_Stays::
	release
	end

{s}_Asleep::
	msgbox {s}_Text, MSGBOX_DEFAULT
	release
	end

'''+text(f'{s}_Text', f"It looks through you, listening to\\nsomething far away.\\pPerhaps with {need} JOHTO BADGES it\\nwould notice you.")
    return obj(f'SPECIES({sp})', x, y, s, f)

rooms = {}
def interiors():
    for k, m in done.items():
        for dest in m.doors:
            key = f'{k}_{dest}'; n = NAME(key); scripts.setdefault(key, ''); sec = SEC(k)
            if dest == 'Center':
                h = f'HEAL_LOCATION_JOHTO_{CONST(k)[10:]}'; x, y = m.doors[dest]; local = f'LOCALID_JOHTO_{CONST(k)[10:]}_NURSE'
                heals.append(dict(id=h, map=CONST(k), x=int(x), y=int(y)+1, respawn_map=CONST(key), respawn_npc=local))
                scripts[key] = f'{n}_OnTransition::\n\tsetrespawn {h}\n\tend\n\n{n}_EventScript_Nurse::\n\tlock\n\tfaceplayer\n\tcall EventScript_PkmnCenterNurse_Frlg\n\trelease\n\tend\n\n'
                interior(key, 'LAYOUT_POKEMON_CENTER_1F_FRLG', [(6, 8), (7, 8), (8, 8)], k, sec, 'MUS_RG_POKE_CENTER', [obj('NURSE_FRLG', 7, 2, n+'_EventScript_Nurse', local=local)])
            elif dest == 'Mart': interior(key, 'LAYOUT_MART_FRLG', [(3, 7), (4, 7), (5, 7)], k, sec, 'MUS_RG_POKE_CENTER', [obj('CLERK', 2, 3, 'Johto_EventScript_Clerk', move='MOVEMENT_TYPE_FACE_RIGHT')])
            elif dest == 'Lab': interior(key, 'LAYOUT_PALLET_TOWN_PROFESSOR_OAKS_LAB', [(6, 12), (7, 12), (5, 12)], k, sec, 'MUS_RG_OAK_LAB', [obj('SCIENTIST', 6, 3, 'Johto_EventScript_Elm')])
            elif key in FOLK: interior(key, 'LAYOUT_HOUSE1_FRLG', [(4, 7)], k, sec, 'MUS_RG_PEWTER', [obj(FOLK[key][0], 4, 4, talk(key, 'Resident', FOLK[key][1]))])

def halls(preview):
    rooms.update({key: plan() for key, plan in HALLS.items()})
    for key, m in rooms.items():
        layouts.append((key, m)); k, dest = key.split('_'); n = NAME(key); scripts.setdefault(key, ''); far = m.reach(m.door); spots = m.spots
        for c, xy in spots.items(): check(xy in far, key, c)
        lx, ly = spots['L']; people = []; music = 'MUS_RG_GYM'
        lead = next((x for x in LEADERS if x[0] == k), None) if dest == 'Gym' else None
        for c in '12':
            if c in spots:
                x, y = spots[c]; s, _ = simple_trainer(key, grunt(f'{k}_{dest}', int(c)-1, GYM[k][int(c)-1] if lead else RADIO[int(c)-1]))
                people.append(obj((GYM[k] if lead else RADIO)[int(c)-1][1], x, y, s, 'FLAG_SAGA_JOHTO_RADIO_FREED' if not lead else '0', move='MOVEMENT_TYPE_FACE_'+('RIGHT' if x < m.w/2 else 'LEFT'), sight=4))
        if lead: people.append(obj(lead[3]['gfx'], lx, ly, leader(key, k, *lead[1:]))); interior(key, LAYOUT(key), m.exits, k, SEC(k), music, people)
        elif dest == 'Radio':
            s = f'{n}_EventScript_Archer'; c = trainer(ARCHER); f = 'FLAG_SAGA_JOHTO_RADIO_FREED'; flags.append(f)
            scripts[key] += f'{s}::\n\tlock\n\tfaceplayer\n\tmsgbox {s}_Intro, MSGBOX_DEFAULT\n\ttrainerbattle_no_intro {c}, {s}_Lose\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tsetflag {f}\n\tremoveobject 1\n\tremoveobject 2\n\tremoveobject 3\n\tfadescreen FADE_FROM_BLACK\n\tgiveitem ITEM_MASTER_BALL\n\trelease\n\tend\n\n'+text(s+'_Intro', ARCHER['intro'])+text(s+'_Lose', ARCHER['lose'])+text(s+'_After', ARCHER['after'])
            people.append(obj('ROCKET_M', lx, ly, s, f)); interior(key, LAYOUT(key), m.exits, k, SEC(k), 'MUS_RG_ROCKET_HIDEOUT', people)
        elif dest == 'Tin': people.append(legend(key, 'HO_OH', lx, ly)); interior(key, LAYOUT(key), m.exits, k, SEC(k), 'MUS_RG_POKE_TOWER', people)
        else:
            q = LEAGUE.index(dest); t = ELITE[q]; s = f'{n}_EventScript_{t["key"]}'; c = trainer(t); flag = f'FLAG_SAGA_JOHTO_BEAT_{dest.upper()}'; flags.append(flag)
            win = f'\tsetflag {flag}\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\tcloseme\n'.replace('closeme\n', 'closemessage\n')+(f'\twarp {CONST("SilverPath_"+LEAGUE[q+1])}, {rooms["SilverPath_"+LEAGUE[q+1]].door[0]}, {rooms["SilverPath_"+LEAGUE[q+1]].door[1]-1}\n\twaitstate\n\trelease\n\tend\n\n' if q < 4 else '\tgoto Johto_EventScript_HallOfFame\n\n')
            gate = '\tcallnative Saga_CountJohtoBadges\n\tgoto_if_lt VAR_RESULT, 8, Johto_EventScript_NeedBadges\n' if q == 0 else ''
            scripts[key] += f'{s}::\n\tlock\n\tfaceplayer\n{gate}\tmsgbox {s}_Intro, MSGBOX_DEFAULT\n\tcleartrainerflag {c}\n\ttrainerbattle_no_intro {c}, {s}_Lose\n{win}'+text(s+'_Intro', t['intro'])+text(s+'_Lose', t['lose'])+text(s+'_After', t['after'])
            d = header(key, LAYOUT(key), SEC(k), 'MUS_RG_VICTORY_ROAD', 'INDOOR'); d['object_events'] = [obj(t['gfx'], lx, ly, s)]; d['warp_events'] = [warp(x, y, CONST(k), list(done[k].doors).index('Will'), 3) for x, y in m.exits]; maps[key] = d
        if preview: m.preview(f'{preview}/h_{key}.png', 1)

def leader(key, k, badge, prize, t):
    s = f'{NAME(key)}_EventScript_{t["key"]}'; c = trainer(t); i = [x[0] for x in LEADERS].index(k)+1
    order = {'Violet': 1, 'Azalea': 2, 'Goldenrod': 3, 'Ecruteak': 4, 'Cianwood': 5, 'Olivine': 6, 'Mahogany': 7, 'Blackthorn': 8}[k]; assert order == i
    gate = f'\tcallnative Saga_CountJohtoBadges\n\tgoto_if_lt VAR_RESULT, {i-1}, Johto_EventScript_NotYet\n' if i > 1 else ''
    opened = ''.join(f'\tsetflag {f}\n' for m in maps.values() for f, b in m.get('_gates', ()) if b == i)
    scripts[key] += f'''{s}::
	lock
	faceplayer
	goto_if_set FLAG_BADGE0{i}_GET, {s}_Beaten
{gate}	msgbox {s}_Intro, MSGBOX_DEFAULT
	cleartrainerflag {c}
	trainerbattle_no_intro {c}, {s}_Lose
	setflag FLAG_BADGE0{i}_GET
{opened}	message {s}_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_{prize}
{s}_Beaten::
	msgbox {s}_After, MSGBOX_DEFAULT
	release
	end

'''+text(s+'_Intro', t['intro'])+text(s+'_Lose', t['lose'])+text(s+'_After', t['after'])+text(s+'_Badge', f"{{PLAYER}} received the {badge}BADGE\\nfrom {t['name']}!")
    return s

COMMON = '''@ Generated by tools/saga/art/johto.py. Edit johto_data.py and run it again.

Johto_EventScript_NotYet::
	msgbox Johto_Text_NotYet, MSGBOX_DEFAULT
	release
	end

Johto_EventScript_NeedBadges::
	msgbox Johto_Text_NeedBadges, MSGBOX_DEFAULT
	release
	end

Johto_EventScript_HallOfFame::
	setflag FLAG_SYS_GAME_CLEAR
	playfanfare MUS_OBTAIN_BADGE
	msgbox Johto_Text_HallOfFame, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	fadescreen FADE_TO_WHITE
	delay 60
	warp MAP_JOHTO_NEW_BARK, 14, 12
	waitstate
	release
	end

Johto_EventScript_Boat::
	lock
	faceplayer
	msgbox Johto_Text_Boat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Johto_EventScript_End
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_SS_MERIDIAN_DECK, 10, 9
	waitstate
	release
	end

Johto_EventScript_FerryOlivine::
	lock
	faceplayer
	msgbox Johto_Text_ToCianwood, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Johto_EventScript_End
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_JOHTO_CIANWOOD, 12, 17
	waitstate
	release
	end

Johto_EventScript_FerryCianwood::
	lock
	faceplayer
	msgbox Johto_Text_ToOlivine, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Johto_EventScript_End
	closemessage
	playse SE_SHIP
	waitse
	warp MAP_JOHTO_OLIVINE, 16, 23
	waitstate
	release
	end

Johto_EventScript_End::
	closemessage
	release
	end

Johto_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Johto_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
Johto_Mart_Items::
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

Johto_EventScript_Elm::
	lock
	faceplayer
	goto_if_set FLAG_SAGA_JOHTO_GOT_STARTER, Johto_EventScript_ElmAfter
	msgbox Johto_Text_Elm, MSGBOX_DEFAULT
	message Johto_Text_ElmChoose
	waitmessage
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, Johto_Text_Chikorita, Johto_Text_Cyndaquil, Johto_Text_Totodile, Saga_Text_OptExit
	switch VAR_RESULT
	case 0, Johto_EventScript_Chikorita
	case 1, Johto_EventScript_Cyndaquil
	case 2, Johto_EventScript_Totodile
	goto Johto_EventScript_End
Johto_EventScript_Chikorita::
	givemon SPECIES_CHIKORITA, 205
	goto Johto_EventScript_GotStarter
Johto_EventScript_Cyndaquil::
	givemon SPECIES_CYNDAQUIL, 205
	goto Johto_EventScript_GotStarter
Johto_EventScript_Totodile::
	givemon SPECIES_TOTODILE, 205
Johto_EventScript_GotStarter::
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Johto_EventScript_NoRoom
	setflag FLAG_SAGA_JOHTO_GOT_STARTER
	playfanfare MUS_OBTAIN_ITEM
	msgbox Johto_Text_GotStarter, MSGBOX_DEFAULT
Johto_EventScript_ElmAfter::
	msgbox Johto_Text_ElmAfter, MSGBOX_DEFAULT
	release
	end
Johto_EventScript_NoRoom::
	msgbox Johto_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

'''+text('Johto_Text_NotYet', "You carry too few JOHTO BADGES for\\nme. Follow the road, then return.")+text('Johto_Text_NeedBadges', "WILL: Only a TRAINER with all eight\\nJOHTO BADGES may stand here.")+text('Johto_Text_HallOfFame', "LANCE: {PLAYER}, CHAMPION of JOHTO!\\pYour name and your POKéMON will be\\nremembered in this hall forever.")+text('Johto_Text_Boat', "The S.S. MERIDIAN is anchored in the\\nbay. Shall I row you out?")+text('Johto_Text_ToCianwood', "I sail to CIANWOOD, across the sea.\\nComing aboard?")+text('Johto_Text_ToOlivine', "Back to OLIVINE before the tide\\nturns?")+text('Johto_Text_Elm', "ELM: Oh! You're the one LINDEN wrote\\nabout! KANTO, then HOENN…\\pSince the MERIDIANS shook, JOHTO's\\nradios play a song nobody wrote.\\pTEAM ROCKET is behind it, I'm sure.\\nPlease, take a partner from here.")+text('Johto_Text_ElmChoose', "ELM: Which one will go with you?$".rstrip('$'))+text('Johto_Text_Chikorita', 'CHIKORITA')+text('Johto_Text_Cyndaquil', 'CYNDAQUIL')+text('Johto_Text_Totodile', 'TOTODILE')+text('Johto_Text_GotStarter', "It jumped into your arms!")+text('Johto_Text_ElmAfter', "ELM: Go west through CHERRYGROVE to\\nVIOLET. Eight GYMS open the road\\pto LANCE.")+text('Johto_Text_NoRoom', "ELM: You have no room left for\\nanother POKéMON!")

def jdump(path, d): write(path, json.dumps(d, indent=2, ensure_ascii=False)+'\n')
def section(path, begin, end, body, before=None):
    """Replaces what this tool wrote last time between two marker lines, or inserts it."""
    t = read(path); block = begin+'\n'+body.rstrip('\n')+'\n'+end+'\n'
    if begin in t: a, b = t.index(begin), t.index(end)+len(end)+1; t = t[:a]+block+t[b:]
    elif before: assert t.count(before) == 1, (path, before); t = t.replace(before, block+before)
    else: t = t.rstrip('\n')+'\n\n'+block
    write(path, t)

town_sets = []
def emit():
    for s in town_sets: s.save()
    L = json.loads(read('data/layouts/layouts.json')); L['layouts'] = [l for l in L['layouts'] if not l.get('id', '').startswith('LAYOUT_JOHTO_')]
    for key, m in list(done.items())+layouts:
        d = f'data/layouts/{NAME(key)}'; os.makedirs(p(d), exist_ok=True)
        extra = dict(primary_tileset='gTileset_General_Frlg', secondary_tileset=f'gTileset_Johto{m.set}', layout_version='frlg') if key in done else dict(primary_tileset=m.src.primary, secondary_tileset=m.src.secondary, layout_version='frlg' if m.src.frlg else 'emerald')
        fill = m.src.border if key not in done else [28, 29, 20, 21] if MAPS[key].get('fill') not in ('R', 'I') else [int(m.id[0, 0])]*4
        with open(p(d, 'border.bin'), 'wb') as f: f.write(struct.pack('<4H', *[v & 1023 | 1 << 10 for v in fill]))
        L['layouts'].append(dict(id=LAYOUT(key), name=NAME(key)+'_Layout', width=m.w, height=m.h, border_width=2, border_height=2, border_filepath=d+'/border.bin', blockdata_filepath=d+'/map.bin', **extra))
    for k, v, m in emit_redraw:
        l = next(l for l in L['layouts'] if l.get('id') == v['layout']); l.update(secondary_tileset=f'gTileset_Johto{m.set}', width=m.w, height=m.h)
        with open(p(l['border_filepath']), 'wb') as f: f.write(struct.pack('<4H', *[t | 1 << 10 for t in (28, 29, 20, 21)]))
    jdump('data/layouts/layouts.json', L)
    for k, v, m in emit_redraw: m.save(v['layout'])
    for key, m in list(done.items())+layouts: m.save(LAYOUT(key))
    order = list(MAPS)+[k for k in maps if k not in MAPS]
    G = json.loads(read('data/maps/map_groups.json')); g = 'gMapGroup_Johto'; old = G.get(g, []); new = [NAME(k) for k in order]
    if g not in G['group_order']: G['group_order'].append(g)
    G[g] = old+[n for n in new if n not in old]; assert set(old) <= set(new), 'map numbers are in saves: never remove one'; jdump('data/maps/map_groups.json', G)
    for k in order:
        d = dict(maps[k]); d.pop('_gates', None); jdump(f'data/maps/{NAME(k)}/map.json', d)
        head = f'{NAME(k)}_MapScripts::\n'+(f'\tmap_script MAP_SCRIPT_ON_TRANSITION, {NAME(k)}_OnTransition\n' if f'{NAME(k)}_OnTransition::' in scripts[k] else '')+'\t.byte 0\n\n'
        write(f'data/maps/{NAME(k)}/scripts.inc', head+scripts[k])
    write('data/scripts/johto.inc', COMMON)
    stand = {}
    for k in MAPS: stand[k] = next(((x, y+1) for x, y in done[k].doors.values()), None) or done[k].walk[len(done[k].walk)//2][0]
    for k in maps:
        if k not in MAPS: w = maps[k]['warp_events'][0]; stand[k] = (w['x'], w['y']-1)
    write('data/scripts/johto_test.inc', '@ Generated by tools/saga/art/johto.py: one jump per map, for tools/saga/run.sh. Not in release builds.\n\n'+''.join(f'Saga_Test_J_{k}::\n\twarp {CONST(k)}, {x}, {y}\n\twaitstate\n\tend\n\n' for k, (x, y) in stand.items()))
    section('data/event_scripts.s', '@ Johto (tools/saga/art/johto.py)', '@ Johto end', '\t.include "data/scripts/johto.inc"\n'+''.join(f'\t.include "data/maps/{NAME(k)}/scripts.inc"\n' for k in order), '#ifndef NDEBUG\n\t.include "data/scripts/saga_test.inc"')
    S = json.loads(read('src/data/region_map/region_map_sections.json')); have = {s['id'] for s in S['map_sections']}
    S['map_sections'] += [dict(id=SEC(k), name=MAPS[k]['sec'], x=0, y=0, width=1, height=1) for k in MAPS if SEC(k) not in have]; jdump('src/data/region_map/region_map_sections.json', S)
    H = json.loads(read('src/data/heal_locations.json')); have = {h['id']: h for h in H['heal_locations']}
    for _, v, _ in emit_redraw:
        if 'heal' in v: have[v['heal']['id']].update(v['heal'])
    for h in heals: have[h['id']].update(h) if h['id'] in have else H['heal_locations'].append(h)
    jdump('src/data/heal_locations.json', H)
    W = json.loads(read('src/data/wild_encounters.json')); E = W['wild_encounter_groups'][0]; E['encounters'] = [e for e in E['encounters'] if not e['map'].startswith('MAP_JOHTO_')]+wild; jdump('src/data/wild_encounters.json', W)
    # flags and trainers live in saves: their numbers are kept from the previous run and new ones go to the end
    def numbered(path, names, line):
        t = read(path); a = t.find('// Johto begin'); old = re.findall(r'#define (\w+)', t[a:t.index('// Johto end')]) if a >= 0 else []
        old = [o for o in old if o.startswith(('FLAG_', 'TRAINER_'))]; full = old+[n for n in dict.fromkeys(names) if n not in old]; return ''.join(line(i, n) for i, n in enumerate(full)), len(full)
    body, n = numbered('include/constants/saga_flags.h', ['FLAG_SAGA_JOHTO_STARTED', 'FLAG_SAGA_JOHTO_GOT_STARTER']+flags, lambda i, n: f'#define {n:<43} (SAGA_STORY_FLAGS_START + 0x{0x31+i:02X})\n'); assert 0x31+n <= 0x53, n
    section('include/constants/saga_flags.h', '// Johto begin', '// Johto end', body, '#define SAGA_FLAGS_COUNT')
    names = [c for c, _ in trainers]; body, n = numbered('include/constants/saga_opponents.h', names, lambda i, n: f'#define {n:<43} (SAGA_TRAINERS_START + {5+i})\n')
    section('include/constants/saga_opponents.h', '// Johto begin', '// Johto end', body, '#define SAGA_OLD_TRAINERS_COUNT'); t = read('include/constants/saga_opponents.h'); write('include/constants/saga_opponents.h', re.sub(r'(#define SAGA_OLD_TRAINERS_COUNT\s+)\d+', rf'\g<1>{5+n}', t)); assert 5+n <= 128
    section('src/data/trainers_saga.party', '/* Johto begin (tools/saga/art/johto.py) */', '/* Johto end */', '\n'.join(b for _, b in trainers))
    pals, rows = {}, ''  # the originals' door animations, with their colours at this set's palette numbers
    for t in town_sets:
        for kind, (ids, _, _, door) in sorted(t.stock.items()):
            if not door or (door[0].secondary, door[1]) not in door_table() : continue
            s, n = door; snd, tiles, pal = door_table()[s.secondary, n]; dx, dy = BUILDINGS[kind][:2]
            pal = [v if v < 7 else t.origin[s.secondary, v] for v in pal]; name = pals.setdefault(tuple(pal), f'sDoorAnimPalettes_Johto_{len(pals)}')
            rows += f'    {{\n        .metatileNum = 0x{int(ids[dy, dx]):03X},\n        .tileset = &gTileset_Johto{t.name[6].upper()},\n        .sound = {snd},\n        .size = DOOR_SIZE_1x1,\n        .tiles = {tiles},\n        .palettes = {name}\n    }},\n'
    write('src/data/saga_doors.h', '// Generated by tools/saga/art/johto.py\n#ifdef SAGA_DOOR_TILES\n'+''.join(f'static const u8 {n}[] = {{{", ".join(map(str, v))}}};\n' for v, n in pals.items())+'#else\n'+rows+'#endif\n')
    print(len(maps), 'maps', len(trainers), 'trainers', len(flags)+2, 'flags')

if __name__ == '__main__': build(sys.argv[1] if len(sys.argv) > 1 else None)
