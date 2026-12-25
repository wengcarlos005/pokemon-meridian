#!/usr/bin/env python3
"""Generates Johto from johto_data.py: two tilesets, the maps with their events, scripts, trainers and encounters.
Every map is walked before it is written: ports, doors, people and items must all be within reach."""
import copy, json, os, re, sys
from mapkit import *
import mapkit
from original import BUILDINGS, building, borrow, cliffs, size, source, door_table
from halls import HALLS
import rooms as plans
from johto_data import *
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

def stock(ts, kind, ground=None, low=1):
    """ground, low: the kind of ground it stands on when that is not grass, and its metatile."""
    key = f'{kind}@{ground}' if ground else kind
    if key not in ts.stock: ts.stock[key] = building(ts, kind, low)
    return ts.stock[key]

class JMap(Map):
    """Buildings on a map; what it stands on comes from remix.RMap."""
    def place(self, kind, x, y, dest):
        """Puts a building with its door in column x; y is the first row below it."""
        ids, col, el, _ = stock(self.ts, kind, *self.ground(x, y)); dx, dy = BUILDINGS[kind][:2]; h, w = ids.shape; s = np.s_[y-h:y, x-(dx or 0):x-(dx or 0)+w]
        self.id[s], self.col[s], self.el[s] = ids, col, np.where(col == 0, 3, el)  # a porch is as high as the street
        if dest is not None: self.doors[dest] = (x, y-h+dy)

    def ground(self, x, y): return ()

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
    d['warp_events'] = [warp(x, y, CONST(town), i) for x, y in exits]; d['object_events'] = people; maps[key] = d

def edge(m, s): return m.id[dict(N=np.s_[:7], S=np.s_[-7:], W=np.s_[:, :8], E=np.s_[:, -8:])[s]]

def dress(m, seed, spots):
    """Flowers, tufts, pebbles... spots: cells to leave plain."""
    rows = np.array([list(r) for r in m.rows]); tree = rows == 'T'; below = np.zeros_like(tree); below[:-1] = tree[1:]; land = m.id.copy()
    free = (m.col == 0) | (rows == 'w'); m.id = np.where(free & ~below, texture.scatter(land, seed, tree, rows == 'w', spots), m.id)

problems = []; places = {}
def check(ok, *what):
    if not ok: problems.append(what)

def build(preview=None):
    """The terrain comes from johto_land.py; here it gets its people, in the order that saves know."""
    from johto_land import Land
    land = Land(LINKS).build(); problems.extend(land.problems); done.update(land.m); rng = np.random.default_rng(29)
    conn = {k: [] for k in MAPS}; back = dict(N='S', S='N', E='W', W='E'); name = dict(N='up', S='down', E='right', W='left')
    for a, side, b in LINKS:
        off = done[a].port[side]-done[b].port[back[side]]
        conn[a].append(dict(map=CONST(b), offset=off, direction=name[side])); conn[b].append(dict(map=CONST(a), offset=-off, direction=name[back[side]]))
    for k, m in done.items():
        spec, P = MAPS[k], land.plan[k]; kind = spec.get('kind', 'ROUTE'); scripts[k] = ''; d = header(k, LAYOUT(k), SEC(k), spec['music'], kind, conn[k] or None); maps[k] = d; used = set()
        cell = lambda s: dict(N=(m.port[s], 0), S=(m.port[s], m.h-1), E=(m.w-1, m.port[s]), W=(0, m.port[s]))[s]
        start = cell(next(iter(m.port))) if m.port else next((x, y+1) for x, y in m.doors.values()); far = m.reach(start); road = m.road
        for side in m.port: check(cell(side) in far, k, 'port', side)
        def put(c, *w): check(c in far and c not in used, k, 'cell', c, *w); used.add(c); return c
        for dest, (x, y) in m.doors.items():
            check((x, y+1) in far, k, 'door', dest); d['warp_events'].append(warp(x, y, CONST(f'{k}_{dest}'), 1 if dest in ('Center', 'Mart') else 0)); used |= {(x, y+1), (x, y+2), (x-1, y+1), (x+1, y+1)}
        for side in m.port:  # nobody waits on the doorstep of a map
            x, y = cell(side); used |= {(x+i, y+j) for i in (0, 1) for j in (0, 1)}
        around = lambda c, r=1: sum((c[0]+a, c[1]+b) in far for a in range(-r, r+1) for b in range(-r, r+1))
        def beside(limit=3):
            """Ground right beside a road, where people stand without blocking anybody."""
            ok = lambda c, e, n: c not in used and m.grid[c[1], c[0]] in '.fpqmzsd' and e < c[0] < m.w-e-1 and e < c[1] < m.h-e-1 and around(c) >= n and not any(abs(c[0]-u[0])+abs(c[1]-u[1]) < limit for u in used)
            by = lambda c: any((c[0]+a, c[1]+b) in road for a, b in ((0, 1), (0, -1), (1, 0), (-1, 0)))
            return sorted([c for c in far if c not in road and by(c) and ok(c, 3, 6)] or [c for c in far if ok(c, 2, 8)] or [c for c in far if ok(c, 2, 6)])
        def pick(cs, what, near=None):
            check(bool(cs), k, 'no room for', what)
            if cs: return put(min(cs, key=near) if near else cs[int(rng.integers(0, len(cs)))], what)
        def sign(x, y, script):
            d['bg_events'].append(dict(type='sign', x=int(x), y=int(y), elevation=0, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY', script=script))
        if P.dead:
            q = f'{NAME(k)}_EventScript_Locked'; scripts[k] += f'{q}::\n\tmsgbox Regions_Text_Locked, MSGBOX_SIGN\n\tend\n\n'
            for x, y in P.dead: sign(x, y, q); m.col[y, x] = 1
        for i, (x, y, s) in enumerate(spec.get('sign', ())):
            # a gym's sign and a tower's stand by them, the others where the traveller comes in
            what = next((v for w, v in (('GYM', 'Gym'), ('RADIO', 'Radio'), ('TIN TOWER', 'Tin')) if w in s.split('\\n')[0]), None); aim = m.doors[what] if what else P.dead[0] if 'SPROUT' in s else start
            if s.startswith('SPROUT'): d['bg_events'].pop(next(j for j, e in enumerate(d['bg_events']) if (e['x'], e['y']) == tuple(map(int, aim))))
            script = talk(k, f'Sign{i+1}', s); scripts[k] = scripts[k].replace(f'Sign{i+1}_Text, MSGBOX_NPC', f'Sign{i+1}_Text, MSGBOX_SIGN')
            if s.startswith('SPROUT'): sign(*aim, script); continue
            free = lambda c, n: c in far and c not in used and c not in road and 2 < c[0] < m.w-3 and 2 < c[1] < m.h-3 and (c[0], c[1]+1) in far and around(c) >= n
            lawn = [c for c in far if int(m.id[c[1], c[0]]) in (1, 8, 9, 16, 17)]; flat = lambda c: (tuple(m.set.entry(int(m.id[c[1], c[0]]))[0][:4]+m.set.pmeta[3][4:]), m.set.pattr[3]) in getattr(m.set, 'made', {}) and not any(m.set.entry(int(m.id[c[1], c[0]]))[0][4:])
            paved = [c for c in far if m.grid[c[1], c[0]] in 'pq' and 9 <= c[0] < m.w-9 and 8 <= c[1] < m.h-8 and flat(c)]
            c = pick([c for c in lawn if free(c, 9)] or [c for c in lawn if free(c, 7)] or [c for c in paved if free(c, 9)], 'sign', lambda c: (abs(c[0]-aim[0])+abs(c[1]-aim[1])+3*any(abs(c[0]-u[0])+abs(c[1]-u[1]) < 2 for u in used), c))
            if c:
                from regions import sign_on
                m.id[c[1], c[0]] = 3 if c in lawn else sign_on(m.set, int(m.id[c[1], c[0]])); m.col[c[1], c[0]], m.el[c[1], c[0]] = 1, 0; far = m.reach(start); sign(*c, script)
        for side, (badge, tag) in spec.get('gates', {}).items():  # tag: the letter in its flag and script, which never change
            x, y = cell(side); blocks = [(x, y), (x, y+1)] if side in 'EW' else [(x, y), (x+1, y)]
            f = f'FLAG_SAGA_JOHTO_GATE_{k.upper()}_{tag}'; flags.append(f); s = talk(k, f'Gate{tag}', f"Sorry! The road ahead shook apart last\\nnight. The crew only lets strong\\pTRAINERS through: {badge} JOHTO BADGE{'S' if badge > 1 else ''}.")
            step = dict(E=(-1, 0), W=(1, 0), N=(0, 1), S=(0, -1))[side]; d.setdefault('_gates', []).append((f, badge))
            for bx, by in blocks: d['object_events'].append(obj('WORKER_M', bx+step[0], by+step[1], s, f, 'MOVEMENT_TYPE_FACE_'+dict(E='LEFT', W='RIGHT', N='DOWN', S='UP')[side])); used.add((bx+step[0], by+step[1]))
        for i, (gfx, x, y, s) in enumerate(spec.get('npc', ())):
            tag = s if s in ('Boat', 'Ferry') else f'Npc{i+1}'; script = {'Boat': 'Johto_EventScript_Boat', 'Ferry': f'Johto_EventScript_Ferry{k}'}.get(s) or talk(k, tag, s)
            if tag in ('Boat', 'Ferry'): x, y = P.pier; places[k] = put((x, y-1), 'boat'); c = x, y; used.add(c)
            elif gfx == 'ROCKET_M': dx, dy = m.doors['Radio']; c = pick([c for c in far if c not in used and around(c) >= 6 and abs(c[0]-dx) > 1], 'guard', lambda c: (abs(c[0]-dx)+2*abs(c[1]-dy-1), c))
            else: c = pick(beside(), 'npc')
            if c: d['object_events'].append(obj(gfx, *c, script, 'FLAG_SAGA_JOHTO_RADIO_FREED' if gfx == 'ROCKET_M' else '0', 'MOVEMENT_TYPE_FACE_UP' if tag in ('Boat', 'Ferry') else 'MOVEMENT_TYPE_FACE_DOWN' if gfx == 'ROCKET_M' else 'MOVEMENT_TYPE_LOOK_AROUND'))
        for t, x, y, who in SILVER:
            if t == k:
                xy = pick(beside(), 'rival', lambda c: (abs(c[0]-m.w/2)+abs(c[1]-m.h/2), c)); c = trainer(who); s = f'{NAME(k)}_EventScript_Silver'; f = f'FLAG_SAGA_JOHTO_{who["key"]}'; flags.append(f)
                scripts[k] += f'{s}::\n\tlock\n\tfaceplayer\n\ttrainerbattle_no_intro {c}, {s}_Lose\n\tmsgbox {s}_After, MSGBOX_DEFAULT\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tremoveobject VAR_LAST_TALKED\n\tsetflag {f}\n\tfadescreen FADE_FROM_BLACK\n\trelease\n\tend\n\n'.replace('\ttrainerbattle_no', f'\tmsgbox {s}_Intro, MSGBOX_DEFAULT\n\ttrainerbattle_no')+text(s+'_Intro', who['intro'])+text(s+'_Lose', who['lose'])+text(s+'_After', who['after'])
                if xy: d['object_events'].append(obj('BLUE', *xy, s, f))
        # trainers stand beside the path, looking at it
        cells = []
        for (x0, y0), (x1, y1) in P.walk:
            n = max(abs(x1-x0), abs(y1-y0))
            for i in range(n):
                cx, cy = x0+(x1-x0)*i//n, y0+(y1-y0)*i//n; cells += [((cx, cy-1), 'DOWN'), ((cx, cy+2), 'UP')] if y0 == y1 else [((cx-1, cy), 'RIGHT'), ((cx+2, cy), 'LEFT')]
        rows = ROUTE.get(k, ())
        for i, r in enumerate(rows):
            goal = len(cells)*(i+1)//(len(rows)+1); inner = lambda c: c in far and c not in P.path and c not in used and 2 < c[1] < m.h-3 and 2 < c[0] < m.w-3
            cs = [(abs(j-goal), c, mv) for j, (c, mv) in enumerate(cells) if inner(c) and m.grid[c[1], c[0]] in '.fs' and not any(abs(c[0]-u[0])+abs(c[1]-u[1]) < 4 for u in used)] or [(abs(j-goal), c, mv) for j, (c, mv) in enumerate(cells) if inner(c)]
            check(bool(cs), k, 'no room for trainer', i); s, _ = simple_trainer(k, grunt(k, i, r))
            if cs: _, c, mv = min(cs); put(c); d['object_events'].append(obj(r[1], *c, s, move='MOVEMENT_TYPE_FACE_'+mv, sight=3))
        away = lambda c: (-min(abs(c[0]-a)+abs(c[1]-b) for a, b in list(road) or [start]), c)
        def corner(what): return pick([c for c in far if sum((c[0]+i, c[1]+j) in far for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0))) > 1 and m.grid[c[1], c[0]] in '.f,s' and c not in road and not any(abs(c[0]-u[0])+abs(c[1]-u[1]) < 3 for u in used) and 2 < c[0] < m.w-3 and 2 < c[1] < m.h-3], what, away)
        if 'item' in spec:
            c = corner('item'); f = f'FLAG_SAGA_JOHTO_ITEM_{k.upper()}'; flags.append(f); s = f'{NAME(k)}_EventScript_Item'; scripts[k] += f'{s}::\n\tfinditem ITEM_{spec["item"]}\n\tend\n\n'
            if c: d['object_events'].append(obj('ITEM_BALL', *c, s, f))
        if 'legend' in spec:
            c = corner('legend')
            if c: d['object_events'].append(legend(k, spec['legend'][0], *c))
        if 'wild' in spec:
            sp, lo, hi = spec['wild']; sp = sp.split(); mons = [dict(min_level=lo+j % 3, max_level=max(lo+j % 3, hi-(j % 2)), species='SPECIES_'+sp[(0, 1, 0, 1, 2, 2, 0, 1, 2, 3, 3, 3)[j]]) for j in range(12)]
            e = dict(map=CONST(k), base_label='s'+NAME(k), land_mons=dict(encounter_rate=16, mons=mons)); wild.append(e)
        else: e = dict(map=CONST(k), base_label='s'+NAME(k))
        if (m.grid == 'w').any():
            lo = SEA[0] if 'wild' not in spec else spec['wild'][1]; mon = lambda s, b=0: dict(min_level=max(2, lo-1+b), max_level=max(3, lo+2+b), species='SPECIES_'+s)
            e['water_mons'] = dict(encounter_rate=4, mons=[mon(SEA[1][i]) for i in (0, 0, 1, 1, 2)]); e['fishing_mons'] = dict(encounter_rate=30, mons=[mon(SEA[2][i]) for i in (0, 0, 0, 1, 1, 1, 2, 2, 3, 3)])
            if e not in wild: wild.append(e)
        if k == 'NewBark': scripts[k] += f'{NAME(k)}_OnTransition::\n\tsetflag FLAG_SAGA_JOHTO_STARTED\n\tsetrespawn HEAL_LOCATION_JOHTO_NEW_BARK\n\tend\n\n'
        # nobody may stand in the way
        keep = m.col.copy()
        for o in d['object_events']:
            if o['flag'] == '0' or 'ITEM' in o['flag']: m.col[o['y'], o['x']] = 1
        open_ = m.reach(start); m.col = keep
        for s in m.port: check(cell(s) in open_, k, 'somebody stands in the way to', s)
        for dest, (x, y) in m.doors.items(): check((x, y+1) in open_, k, 'somebody closes the door', dest)
        for o in d['object_events']: check(any((o['x']+a, o['y']+b) in open_ for a, b in ((0, 1), (0, -1), (1, 0), (-1, 0))), k, 'nobody can reach', o['x'], o['y'], o['graphics_id'])
    for n, (k, m) in enumerate(done.items()): dress(m, n+71, {(e['x'], e['y']) for e in maps[k]['bg_events']})
    if preview:
        os.makedirs(preview, exist_ok=True)
        for k, m in done.items(): m.preview(f'{preview}/johto_{k}.png', 1, dict(Plain='frlg').get(land.mood(k), land.mood(k).lower()))
        land.overview(preview)
    town_sets.extend(land.sets); moods_.update({k: land.mood(k) for k in done}); fills.update({k: land.places[k].get('fill') or land.plan[k].fill if land.places[k]['t'] != 'town' else land.places[k].get('fill', 'T') for k in done})
    interiors(); halls(preview)
    for w in problems: print('PROBLEM', *w)
    if not problems: emit()
moods_, fills = {}, {}
SEA = (22, ('TENTACOOL', 'MANTINE', 'CHINCHOU'), ('MAGIKARP', 'GOLDEEN', 'CORSOLA', 'QWILFISH'))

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

def guards(h):
    """Two trainers against the walls of the room, looking across it, who leave the way open."""
    keep = h.col.copy()
    for c, share in (('1', .7), ('2', .45)):
        far = h.reach(h.door); best = []
        for x, y in far:
            d = 1 if x < h.w/2 else -1; back = (x-d, y) not in far
            if not back or not all((x+d*i, y) in far for i in (1, 2, 3)) or not h.spots['L'][1]+3 < y < h.door[1]-3: continue
            best.append((abs(y-share*h.h), x if c == '1' else -x, x, y))
        for _, _, x, y in sorted(best):
            h.col[y, x] = 1; left = h.reach(h.door); ok = h.spots['L'] in left and (x+(1 if x < h.w/2 else -1), y) in left
            if ok and not any(abs(y-v[1]) < 3 for k, v in h.spots.items() if k != 'L'): h.spots[c] = (x, y); break
            h.col[y, x] = keep[y, x]
        else: h.col = keep; return False
    h.col = keep; return True
def halls(preview):
    rooms.update({key: plan() for key, plan in HALLS.items()})
    for i, (key, plan) in enumerate(dict(Goldenrod_Gym=plans.parlour, Olivine_Gym=plans.foundry, Mahogany_Gym=plans.frozen, Blackthorn_Gym=plans.den, SilverPath_Will=plans.ghosts, SilverPath_Bruno=plans.stones).items()):
        for t in range(200):  # the first plan with an open way and room for its trainers
            h = plan(np.random.default_rng([i, t])); far = h.reach(h.door)
            if h.spots['L'] not in far: continue
            if key.endswith('_Gym') and not guards(h): continue
            rooms[key] = h; break
        else: check(False, key, 'no plan')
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
            d = header(key, LAYOUT(key), SEC(k), 'MUS_RG_VICTORY_ROAD', 'INDOOR'); d['object_events'] = [obj(t['gfx'], lx, ly, s)]; d['warp_events'] = [warp(x, y, CONST(k), list(done[k].doors).index('Will')) for x, y in m.exits]; maps[key] = d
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

COMMON = lambda: '''@ Generated by tools/saga/art/johto.py. Edit johto_data.py and run it again.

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
	warp MAP_JOHTO_NEW_BARK, @HALL@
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
	warp MAP_JOHTO_CIANWOOD, @Cianwood@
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
	warp MAP_JOHTO_OLIVINE, @Olivine@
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
    mood_symbol = lambda k: 'gTileset_General_Frlg' if k == 'Plain' else f'gTileset_General_{k}'
    for key, m in list(done.items())+layouts:
        d = f'data/layouts/{NAME(key)}'; os.makedirs(p(d), exist_ok=True); sea = 0
        if key in done:
            extra = dict(primary_tileset=mood_symbol(moods_[key]), secondary_tileset=m.set.symbol, layout_version='frlg'); fill = [28, 29, 20, 21] if fills[key] == 'T' else [299]*4 if fills[key] == 'w' else [int(m.id[0, 0])]*4; sea = (fills[key] == 'w') << 12
        else: extra = dict(primary_tileset=m.src.primary, secondary_tileset=m.src.secondary, layout_version='frlg' if m.src.frlg else 'emerald'); fill = m.src.border
        with open(p(d, 'border.bin'), 'wb') as f: f.write(struct.pack('<4H', *[v & 1023 | 1 << 10 | sea for v in fill]))
        with open(p(d, 'map.bin'), 'wb') as f: f.write((m.id | m.col << 10 | m.el << 12).astype('<u2').tobytes())
        L['layouts'].append(dict(id=LAYOUT(key), name=NAME(key)+'_Layout', width=int(m.w), height=int(m.h), border_width=2, border_height=2, border_filepath=d+'/border.bin', blockdata_filepath=d+'/map.bin', **extra))
    jdump('data/layouts/layouts.json', L)
    order = list(MAPS)+[k for k in maps if k not in MAPS]
    G = json.loads(read('data/maps/map_groups.json')); g = 'gMapGroup_Johto'; old = G.get(g, []); new = [NAME(k) for k in order]
    if g not in G['group_order']: G['group_order'].append(g)
    G[g] = old+[n for n in new if n not in old]; assert set(old) <= set(new), 'map numbers are in saves: never remove one'; jdump('data/maps/map_groups.json', G)
    for k in order:
        d = dict(maps[k]); d.pop('_gates', None); jdump(f'data/maps/{NAME(k)}/map.json', d)
        head = f'{NAME(k)}_MapScripts::\n'+(f'\tmap_script MAP_SCRIPT_ON_TRANSITION, {NAME(k)}_OnTransition\n' if f'{NAME(k)}_OnTransition::' in scripts[k] else '')+'\t.byte 0\n\n'
        write(f'data/maps/{NAME(k)}/scripts.inc', head+scripts[k])
    at = lambda c: f'{int(c[0])}, {int(c[1])}'; hall = done['NewBark'].doors['Lab']; common = COMMON().replace('@HALL@', at((hall[0], hall[1]+1)))
    for k in ('Cianwood', 'Olivine'): common = common.replace(f'@{k}@', at(places[k]))
    write('data/scripts/johto.inc', common); f = 'data/maps/SSMeridian_Deck/scripts.inc'; write(f, re.sub(r'(warp MAP_JOHTO_NEW_BARK, )\d+, \d+', lambda q: q[1]+at(places['NewBark']), read(f)))
    stand = {}
    for k in MAPS: stand[k] = next(((x, y+1) for x, y in done[k].doors.values()), None) or done[k].walk[len(done[k].walk)//2][0]
    for k in maps:
        if k not in MAPS: w = maps[k]['warp_events'][0]; stand[k] = (w['x'], w['y']-1)
    write('data/scripts/johto_test.inc', '@ Generated by tools/saga/art/johto.py: one jump per map, for tools/saga/run.sh. Not in release builds.\n\n'+''.join(f'Saga_Test_J_{k}::\n\twarp {CONST(k)}, {x}, {y}\n\twaitstate\n\tend\n\n' for k, (x, y) in stand.items()))
    section('data/event_scripts.s', '@ Johto (tools/saga/art/johto.py)', '@ Johto end', '\t.include "data/scripts/johto.inc"\n'+''.join(f'\t.include "data/maps/{NAME(k)}/scripts.inc"\n' for k in order), '#ifndef NDEBUG\n\t.include "data/scripts/saga_test.inc"')
    S = json.loads(read('src/data/region_map/region_map_sections.json')); have = {s['id'] for s in S['map_sections']}
    S['map_sections'] += [dict(id=SEC(k), name=MAPS[k]['sec'], x=0, y=0, width=1, height=1) for k in MAPS if SEC(k) not in have]; jdump('src/data/region_map/region_map_sections.json', S)
    H = json.loads(read('src/data/heal_locations.json')); have = {h['id']: h for h in H['heal_locations']}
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
    b, e, sets = '// Johto begin (tools/saga/art/johto.py)', '// Johto end', town_sets
    section('src/data/tilesets/graphics.h', b, e, '\n'.join(f'const u32 gTilesetTiles_{s.symbol[9:]}[] = INCGFX_U32("{s.dir}tiles.png", ".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_{s.symbol[9:]}[][16] =\n{{\n'+''.join(f'    INCGFX_U16("{s.dir}palettes/{i:02}.pal", ".gbapal"),\n' for i in range(16))+'};\n' for s in sets))
    section('src/data/tilesets/metatiles.h', b, e, '\n'.join(f'const u16 gMetatiles_{s.symbol[9:]}[] = INCBIN_U16("{s.dir}metatiles.bin");\nconst u16 gMetatileAttributes_{s.symbol[9:]}[] = INCBIN_U16("{s.dir}metatile_attributes.bin");' for s in sets))
    section('src/data/tilesets/headers.h', b, e, '\n'.join(f'const struct Tileset {s.symbol} =\n{{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_{s.symbol[9:]},\n    .palettes = gTilesetPalettes_{s.symbol[9:]},\n    .metatiles = gMetatiles_{s.symbol[9:]},\n    .metatileAttributes = gMetatileAttributes_{s.symbol[9:]},\n    .callback = NULL,\n}};\n' for s in sets))
    section('include/tilesets.h', b, e, ''.join(f'extern const struct Tileset {s.symbol};\n' for s in sets))
    pals, rows = {}, ''  # the originals' door animations, with their colours at this set's palette numbers
    for t in town_sets:
        for kind, (ids, _, _, door) in sorted(t.stock.items()):
            kind = kind.split('@')[0]
            if not door or (door[0].secondary, door[1]) not in door_table() : continue
            s, n = door; snd, tiles, pal = door_table()[s.secondary, n]; dx, dy = BUILDINGS[kind][:2]
            pal = [t.origin.get((s.secondary, v), v) if v >= s.npal else v for v in pal]; name = pals.setdefault(tuple(pal), f'sDoorAnimPalettes_Johto_{len(pals)}')
            rows += f'    {{\n        .metatileNum = 0x{int(ids[dy, dx]):03X},\n        .tileset = &{t.symbol},\n        .sound = {snd},\n        .size = DOOR_SIZE_1x1,\n        .tiles = {tiles},\n        .palettes = {name}\n    }},\n'
    write('src/data/saga_doors.h', '// Generated by tools/saga/art/johto.py\n#ifdef SAGA_DOOR_TILES\n'+''.join(f'static const u8 {n}[] = {{{", ".join(map(str, v))}}};\n' for v, n in pals.items())+'#else\n'+rows+'#endif\n')
    print(len(maps), 'maps', len(trainers), 'trainers', len(flags)+2, 'flags')

if __name__ == '__main__': build(sys.argv[1] if len(sys.argv) > 1 else None)
