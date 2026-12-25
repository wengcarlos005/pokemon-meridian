#!/usr/bin/env python3
"""Can the Pokedex be completed, and can everybody Mega Evolve?  dexcheck.py [-v]

Pokedex: what can be met or received (wild Pokemon, gifts, battles started by scripts, trades, fossils, the tables of src/saga_*.c),
then everything that evolves or hatches from it, counting only the evolution items that can be obtained.
Mega: for every Mega Evolution, whether its stone and its Pokemon can be obtained. Gigantamax and Primal too."""
import collections, glob, json, os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '../..')); read = lambda f: open(os.path.join(R, f), encoding='utf-8').read(); files = lambda *p: [f for q in p for f in glob.glob(os.path.join(R, q), recursive=True)]
info = '\n'.join(open(f).read() for f in sorted(files('src/data/pokemon/species_info/gen_*_families.h')))
dex, evo = {}, collections.defaultdict(list)
macro = {}
def tail(s):
    """The form a macro pastes: SCATTERBUG_POLAR grows into SPEWPA_ and POLAR."""
    return s.split('_', 2)[2] if s.count('_') > 1 else ''
for m in re.finditer(r'^[ \t]*#define[ \t]+(\w+)((?:[^\n]*\\\n)*[^\n]*)', info, re.M): macro[m[1]] = m[0]
for m in re.finditer(r'^    \[(SPECIES_\w+)\] *= *(?:\n    \{(.*?)\n    \},?|[^\n]*)', info, re.S | re.M):
    b, seen = m[0], set()
    while (more := {w for w in re.findall(r'\b([A-Z][A-Z0-9_]+)\b', b) if w in macro}-seen): seen |= more; b += ''.join('\n'+macro[w] for w in more)
    b += '\n'; n = re.search(r'natDexNum = (NATIONAL_DEX_\w+)', b); dex[m[1]] = n[1] if n else None
    e = re.search(r'\.evolutions = EVOLUTION\((.*?)\),?\s*(?:\\\s*)?\n', b, re.S)
    if e:
        own = [w for w in re.findall(r'SPECIES_\w+', m[0].split('\n')[0]) if w != m[1]] or [m[1]]
        e = {1: re.sub(r'(SPECIES_\w+_) ?##\w+', lambda x: x[1]+tail(m[1]), e[1])}
        for t in re.finditer(r'\{(EVO_\w+),\s*(\w+),\s*(\w+)((?:[^{}]|\{[^{}]*\})*)\}', e[1]): evo[m[1]].append((t[1], t[2], t[3] if t[3].startswith('SPECIES') else own[-1], re.findall(r'IF_\w+[^{}]*', t[4])))
order = re.findall(r'^\s*(NATIONAL_DEX_\w+)', read('include/constants/pokedex.h'), re.M)[1:]
alias = dict(re.findall(r'^\s*#?(?:define )?\s*(SPECIES_\w+)\s*=?\s+(SPECIES_\w+)\b', re.sub(r'=', ' = ', read('include/constants/species.h')), re.M)); full = lambda s: alias.get(s, s)
strip = lambda t: re.sub(r'^\s*@.*$|//[^\n]*', '', t, flags=re.M)
SKIP = ('debug.inc', 'saga_test', 'regions_test', 'script_cmd', 'gift_', 'battle_frontier', 'apprentice')
scripts = [f for f in files('data/scripts/*.inc', 'data/maps/*/*.inc') if not any(k in os.path.basename(f) for k in SKIP) and 'BattleFrontier' not in f and '_Prototype' not in f]
have = collections.defaultdict(set)
for g in json.loads(read('src/data/wild_encounters.json'))['wild_encounter_groups']:
    for e in g['encounters']:
        for k, v in e.items():
            if isinstance(v, dict) and 'mons' in v:
                for x in v['mons']: have[full(x['species'])].add('wild '+e.get('map', g['label'])[4:])
for f in scripts:
    for l in strip(open(f).read()).split('\n'):
        if re.match(r'\s*(givemon|setwildbattle|seteventmon|giveegg|createmon|setvar VAR_TEMP_\w+, SPECIES|setvar VAR_0x800\w, SPECIES)', l):
            for s in re.findall(r'SPECIES_\w+', l): have[full(s)].add('gift '+os.path.relpath(f, R+'/data'))
for f in ('src/roamer.c', 'src/data/trade.h', 'src/saga_starters.c', 'src/saga_dens.c', 'src/saga_quests.c', 'src/data/saga_quests.h', 'src/data/saga_rifts.h', 'src/starter_choose.c'):
    if os.path.exists(os.path.join(R, f)):
        t = strip(read(f))
        if 'trade.h' in f: t = '\n'.join(l for l in t.split('\n') if 'requestedSpecies' not in l)
        for s in re.findall(r'SPECIES_\w+', t): have[full(s)].add(f)
items = collections.defaultdict(set)
for f in scripts+files('data/maps/*/map.json'):
    t = strip(open(f).read())
    for l in t.split('\n'):
        if re.search(r'giveitem|finditem|additem|\.2byte ITEM|setvar VAR_\w+, ITEM|"item":|adddecoration|trainer_sight_or_berry_tree_id": "ITEM', l):
            for i in re.findall(r'\bITEM_\w+', l): items[i].add(os.path.relpath(f, R+'/data'))
for f in ('src/saga_quests.c', 'src/data/saga_quests.h', 'src/saga_challenge.c', 'src/saga_starters.c'):
    if os.path.exists(os.path.join(R, f)):
        for i in re.findall(r'\bITEM_\w+', strip(read(f))): items[i].add(f)
for g in re.findall(r'item(?:Common|Rare) = (ITEM_\w+)', info): items[g].add('held by wild Pokemon')

egg = {}
for a, l in list(evo.items()):
    for m, p, b, c in l: egg.setdefault(full(b), full(a))
got = set(have); why = collections.defaultdict(list); todo = list(got)
egg['SPECIES_MANAPHY'] = 'SPECIES_PHIONE'
def can(a, m, p, b, c):
    need = []
    if p.startswith('ITEM_') and p not in items: need.append(p)
    for k in c: need += [i for i in re.findall(r'\bITEM_\w+', k) if i not in items]
    return need
while todo:
    a = todo.pop()
    for m, p, b, c in evo.get(a, []):
        b = full(b); need = can(a, m, p, b, c)
        if m == 'EVO_NONE' or m == 'EVO_TRADE': continue   # nobody has to own two consoles
        if need: why[b].append(need); continue
        if b not in got: got.add(b); todo.append(b)
    p = egg.get(a)
    if p and p not in got: got.add(p); todo.append(p)
nums = {dex.get(s) for s in got}; missing = [n for n in order if n not in nums]; verbose = '-v' in sys.argv
print(f'Pokedex: {len(order)-len(missing)} of {len(order)} can be obtained'); by = {}
for s, n in dex.items(): by.setdefault(n, s)
base = [n for n in missing if by.get(n) not in egg or dex.get(egg[by[n]]) not in missing]
print('missing families:', ' '.join(n[13:] for n in base))
if verbose: print('blocked by items:', {dex.get(b, b): w for b, w in why.items() if dex.get(b) in missing})
form = read('src/data/pokemon/form_change_tables.h'); bad = []; total = 0
for t, body in re.findall(r's(\w+?)FormChangeTable\[\] =?\s*\{(.*?)\n\}', form, re.S):
    pass
tables = dict(re.findall(r'(\w+)\[\] =\s*\{(.*?)\n\};', form, re.S)); user = collections.defaultdict(list)
for s in dex:
    m = re.search(r'^    \['+s+r'\] = *\n    \{(?:(?!\n    \},).)*?\.formChangeTable = (\w+)', info, re.S | re.M)
    if m: user[m[1]].append(s)
for t, body in tables.items():
    for kind, to, what in re.findall(r'\{FORM_CHANGE_BATTLE_(MEGA_EVOLUTION_ITEM|MEGA_EVOLUTION_MOVE|PRIMAL_REVERSION|GIGANTAMAX),\s*(SPECIES_\w+)(?:,\s*(\w+))?', body):
        total += 1; n = dex.get(full(to)) or dex.get(full(to.split('_MEGA')[0])); note = []
        if what.startswith('ITEM') and what not in items: note.append(what)
        if n and n not in nums: note.append(n)
        if note: bad.append((to[8:], note))
print(f'Mega, Primal and Gigantamax: {total-len(bad)} of {total} possible'); print('  not yet:', bad if verbose else [b for b, _ in bad])
use = {p for l in evo.values() for m, p, b, c in l if p.startswith('ITEM')} | {i for l in evo.values() for *_, c in l for k in c for i in re.findall(r'\bITEM_\w+', k)}
print('evolution items nobody gives:', sorted(use-set(items)))
if verbose: print('special conditions:', {(a[8:], b[8:]): c for a, l in evo.items() for m, p, b, c in l if any(re.match('IF_(IN_MAP|REGION|MIN_BEAUTY|BAG|TRADE|IN_MAPSEC)', k) for k in c)})
sys.exit(bool(missing or bad))
