#!/usr/bin/env python3
"""New places for the wild Pokemon of Kanto and Hoenn, and new teams for their trainers.  mix.py wild|trainers   (each applied once)

Wild: the first routes are written by hand (FIRST); every other place trades its families for others of the same region and habitat, and
no family of the region is left out. Only Pokemon of the region live in the grass: foreign ones belong to trainers.
Trainers: each family becomes another of any region that shares a type and has about the same strength. A trainer keeps its choice in
every rematch, keeps what its lines talk about, and leaders, rivals and bosses keep their ace and their starters.
Afterwards: dexcheck.py (the Pokedex must stay complete) and balance_sim.py."""
import collections, glob, json, re, subprocess, sys, zlib
from pathlib import Path
R = Path(__file__).resolve().parents[2]; read = lambda f: (R/f).read_text(encoding='utf-8')
def species():
    """What the built ROM knows of every species: stats, types, evolutions."""
    import teams; top = '#include "global.h"\n#include "pokemon.h"\n'
    names, types = teams.values('species', 'SPECIES'), teams.values('pokemon', 'TYPE'); methods = teams.values('pokemon', 'EVO')
    ask = dict(size='sizeof(struct SpeciesInfo)', types='offsetof(struct SpeciesInfo, types)', evo='offsetof(struct SpeciesInfo, evolutions)', step='sizeof(struct Evolution)', goal='offsetof(struct Evolution, targetSpecies)')
    a = subprocess.run([*teams.CC, '-S'], input=top+'void f(void){'+''.join(f'asm volatile("@@{k} %c0\\n"::"i"({v}));' for k, v in ask.items())+'}', capture_output=True, text=True, cwd=R)
    o = {k: int(v) for k, v in re.findall(r'@@(\w+) #?(\d+)', a.stdout)}; assert len(o) == len(ask), a.stderr[:800]
    rom = (R/'pokesaga.gba').read_bytes(); base, size = (int(x, 16) for x in re.search(r'^(\w+) (\w+) \w gSpeciesInfo$', subprocess.run(['arm-none-eabi-nm', '-S', R/'pokesaga.elf'], capture_output=True, text=True).stdout, re.M).groups()); base -= 0x8000000
    u16 = lambda p: int.from_bytes(rom[p:p+2], 'little'); u32 = lambda p: int.from_bytes(rom[p:p+4], 'little'); out = {}
    for i, n in names.items():
        p = base+i*o['size']; e = u32(p+o['evo']); evo = []
        if not i or i >= size//o["size"] or not rom[p] or p+o['size'] > len(rom): continue
        while e and u16(e-0x8000000) != 0xFFFF:
            q = e-0x8000000; evo.append((methods.get(u16(q), '?'), u16(q+2), u32(q+o['goal']) if o['step'] > 12 or o['goal'] % 4 == 0 and o['step'] == 12 else u16(q+o['goal']))); e += o['step']
        out[n] = dict(rate=rom[p+o['types']+2], dex=n if n in no else max((d for d in order if n.startswith(d+'_')), key=len, default=n), bst=sum(rom[p:p+6]), types=[types[rom[p+o['types']+j]] for j in (0, 1)], evo=[(m, x, names[y & 0xFFFF]) for m, x, y in evo if y & 0xFFFF in names])
    odd = {n for n, b in re.findall(r'^    \[SPECIES_(\w+)\] *= *\n    \{(.*?)\n    \},?', '\n'.join(open(f, encoding='utf-8').read() for f in glob.glob(str(R/'src/data/pokemon/species_info/gen_*_families.h'))), re.S | re.M) if re.search(r'\.is\w+ = TRUE', b)}
    for n in out: out[n]['odd'] = n in odd
    return out
order = re.findall(r'^\s*NATIONAL_DEX_(\w+)', read('include/constants/pokedex.h'), re.M)[1:]; no = {n: i+1 for i, n in enumerate(order)}; S = {n: s for n, s in species().items() if s['dex'] in no}
pre = {b: a for a, s in S.items() for _, _, b in s['evo'] if b in S}
BABY = set('PICHU CLEFFA IGGLYBUFF TOGEPI TYROGUE SMOOCHUM ELEKID MAGBY AZURILL WYNAUT BUDEW CHINGLING BONSLY MIME_JR HAPPINY MUNCHLAX RIOLU MANTYKE TOXEL'.split())
def root(s):
    while pre.get(s, 'PICHU') not in BABY: s = pre[s]
    return s
def stage(s): return stage(pre[s])+1 if s in pre else 0
def grown(fam, level, pick=0, last=0):
    """The member of the family that is usually met at this level. In the grass (last = the end of the region's Pokedex) only what grows by level."""
    s = fam
    while S[s]['evo']:
        opts = [(p if m in ('LEVEL', 'EVENT_INTERRUPTED') and p else 28+14*stage(s), b) for m, p, b in S[s]['evo'] if b in S and not S[b]['odd'] and b == S[b]['dex'] and (not last or no[b] <= last and m in ('LEVEL', 'EVENT_INTERRUPTED') and p)]
        opts = [o for o in opts if o[0] <= level]
        if not opts: break
        s = opts[pick % len(opts)][1]
    return s
def adult(f): return grown(f, 100)
h = lambda *k: zlib.crc32('/'.join(map(str, k)).encode())

# the most common first
FIRST = dict(
    ROUTE1='MEOWTH SPEAROW NIDORAN_M NIDORAN_F VULPIX GROWLITHE', ROUTE22='DODUO ODDISH SANDSHREW EKANS POLIWAG ABRA', ROUTE2='BELLSPROUT JIGGLYPUFF VENONAT MEOWTH EXEGGCUTE PIKACHU',
    VIRIDIAN_FOREST='PARAS VENONAT WEEDLE ODDISH PIKACHU PINSIR', ROUTE3='MANKEY CATERPIE DROWZEE MACHOP FARFETCHD RATTATA', MT_MOON='CUBONE DIGLETT MACHOP CLEFAIRY ONIX MAGNEMITE',
    ROUTE4='GROWLITHE VULPIX KOFFING PIDGEY GRIMER TANGELA', SEAFOAM_ISLANDS='SEEL SWINUB SNEASEL GOLDUCK DELIBIRD JYNX', MT_EMBER='SLUGMA GROWLITHE VULPIX RHYHORN PONYTA MAGMAR', MT_EMBER_RUBY_PATH='SLUGMA RHYHORN HOUNDOUR MAGMAR', ROUTE24='PONYTA EXEGGCUTE GASTLY PIDGEY SLOWPOKE EEVEE', ROUTE25='TANGELA DROWZEE GASTLY PONYTA FARFETCHD ABRA',
    ROUTE5='PSYDUCK PIDGEY RHYHORN GROWLITHE LICKITUNG EEVEE', ROUTE6='VOLTORB RATTATA JIGGLYPUFF KOFFING MAGNEMITE PORYGON', ROUTE11='SLOWPOKE KRABBY VOLTORB DODUO RHYHORN ELECTABUZZ',
    ROUTE101='TAILLOW SEEDOT WHISMUR ELECTRIKE SKITTY RALTS', ROUTE102='SHROOMISH SPINDA MEDITITE ROSELIA MAKUHITA RALTS', ROUTE103='NUMEL PLUSLE MINUN SWABLU SHUPPET ABSOL',
    ROUTE104='SLAKOTH LOTAD CACNEA WURMPLE ZIGZAGOON TRAPINCH', PETALBURG_WOODS='NINCADA VOLBEAT ILLUMISE SEEDOT KECLEON TROPIUS', ROUTE116='NINCADA SANDSHREW SPOINK POOCHYENA ZANGOOSE SEVIPER',
    RUSTURF_TUNNEL='ARON MAKUHITA BALTOY WHISMUR', GRANITE_CAVE='NOSEPASS SABLEYE MAWILE LUNATONE SOLROCK BAGON', ROUTE110='DUSKULL CACNEA VOLTORB ZIGZAGOON PLUSLE SNORUNT', ROUTE117='SWABLU SPOINK PIKACHU SKITTY VOLBEAT WOBBUFFET')
FIRST_WATER = dict(ROUTE22='KRABBY STARYU HORSEA PSYDUCK SHELLDER', VIRIDIAN_CITY='HORSEA SLOWPOKE KRABBY', PALLET_TOWN='STARYU SHELLDER SEEL', ROUTE102='CARVANHA BARBOACH', ROUTE103='SPHEAL STARYU LUVDISC', ROUTE104='CORPHISH HORSEA WAILMER', PETALBURG_CITY='BARBOACH CARVANHA')
PATTERN = {4: [0, 1, 0, 2, 1, 3, 2, 3, 0, 1, 2, 3], 5: [0, 1, 0, 2, 1, 3, 2, 3, 4, 2, 4, 3], 6: [0, 1, 0, 2, 1, 3, 2, 3, 4, 2, 5, 4]}
KEEP = re.compile(r'TANOBY|ALTERING|UNDERWATER|SKY_PILLAR|MT_PYRE_\dF|MIRAGE_TOWER|ARTISAN|POKEMON_TOWER|DIGLETTS|CERULEAN_CAVE|DESERT_UNDERPASS|LOST_CAVE')
THEME = re.compile('SEAFOAM|ICEFALL|SHOAL|POWER_PLANT|MAUVILLE_|MT_EMBER|MANSION|FIERY|MAGMA_HIDEOUT|KINDLE|SEAFLOOR|MT_PYRE'); LAST = dict(K=251, H=386)
place = lambda m: re.sub(r'(_(B\d+F|\dF|\dR)(_.*)?|_ROOM.*|_STEVENS_ROOM|_ENTRANCE|_EXTERIOR|_SUMMIT.*|_NORTH|_SOUTH)$', '', m)

def wild():
    f = 'src/data/wild_encounters.json'; W = json.loads(read(f)); E = W['wild_encounter_groups'][0]['encounters']; E = E[:[e['map'] for e in E].index('MAP_JOHTO_NEW_BARK')]
    hoenn = True; region = {}
    for e in E: region[id(e)] = 'K' if re.search('FireRed|LeafGreen', e['base_label']) else 'H'
    pool, homes = collections.defaultdict(lambda: collections.defaultdict(list)), collections.defaultdict(set)
    kinds = [('land_mons', 'land'), ('water_mons', 'water'), ('fishing_mons', 'water')]
    sp = lambda x: x['species'][8:]
    for e in E:
        for k, kind in kinds:
            for x in e.get(k, {}).get('mons', []):
                r = root(sp(x)); homes[r].add(place(e['map'][4:]))
                pool[region[id(e)], kind][r].append(x['min_level'])
    used, trade = collections.Counter(), {}
    for e in E:   # what the first routes give counts as used
        m = place(e['map'][4:])
        for T in (FIRST, FIRST_WATER):
            for s in T.get(m, '').split(): used[root(s)] += 1
    def other(reg, kind, m, old, taken):
        key = (reg, kind, m, old)
        if key not in trade:
            here = {root(sp(x)) for e in E if place(e['map'][4:]) == m and region[id(e)] == reg for k, q in kinds if q == kind for x in e.get(k, {}).get('mons', [])}
            now = {v for (a, b, c, d), v in trade.items() if (a, b, c) == (reg, kind, m)}; low = min(pool[reg, kind][old])
            def cost(n):
                a, b = S[adult(n)], S[adult(old)]
                easy = lambda s: S[s]['rate']
                return (n in now)*1000 + (easy(n) <= 60 < 100 <= easy(old))*70 + (n == 'UNOWN')*5000 + (kind == 'water' and 'WATER' not in S[n]['types']+a['types'])*3000 + (n in here)*60 + used[n]*25 + abs(a['bst']-b['bst'])/6 - (150 if THEME.search(m) else 30)*len(set(a['types'])&set(b['types'])) + max(0, min(pool[reg, kind][n])-low)*1.5 + h(*key, n)%12
            trade[key] = min(sorted(pool[reg, kind]), key=cost); used[trade[key]] += 1
        return trade[key]
    first = E[:]; first.sort(key=lambda e: min([x['min_level'] for k, _ in kinds for x in e.get(k, {}).get('mons', [])] or [99]))
    for e in first:
        m = place(e['map'][4:])
        if KEEP.search(e['map']): continue
        for k, kind in kinds:
            M = e.get(k, {}).get('mons'); hand = (FIRST if k == 'land_mons' else FIRST_WATER if k == 'water_mons' else {}).get(m)
            if not M: continue
            for i, x in enumerate(M):
                if hand:
                    l = hand.split(); n = l[PATTERN[len(l)][i] if k == 'land_mons' else i % len(l)]
                elif sp(x) in ('MAGIKARP', 'FEEBAS', 'UNOWN') or kind == 'water' and 'WATER' not in S[sp(x)]['types']: continue
                else: n = other(region[id(e)], kind, m, root(sp(x)), None)
                x['_'] = grown(root(n), x['max_level'], i, LAST[region[id(e)]])
    for e in E:
        for k, _ in kinds:
            for x in e.get(k, {}).get('mons', []):
                if '_' in x: x['species'] = 'SPECIES_'+x.pop('_')
    (R/f).write_text(json.dumps(W, indent=2, ensure_ascii=False)+'\n')

BOSS = re.compile(r'^Class: .*(Leader|Elite Four|Champion|Rival|Boss|Magma Admin|Aqua Admin)', re.M); STARTERS = set('BULBASAUR CHARMANDER SQUIRTLE TREECKO TORCHIC MUDKIP'.split())
ACTORS = re.compile('RIVAL|BRENDAN|MAY_|WALLY|STEVEN|RED|LEAF|GARY')
def trainers():
    texts = {}; spoken = collections.defaultdict(str)
    for d in ('data/maps', 'data/scripts', 'data/text'):
        for f in (R/d).rglob('*.inc'):
            t = f.read_text(encoding='utf-8')
            for m in re.finditer(r'^(\w+)::?.*\n((?:\s*\.string.*\n)+)', t, re.M): texts[m[1]] = m[2]
    for d in ('data/maps', 'data/scripts'):
        for f in (R/d).rglob('*.inc'):
            L = f.read_text(encoding='utf-8').split('\n')
            for i, l in enumerate(L):
                for t in re.findall(r'\bTRAINER_(\w+)', l):
                    for w in re.findall(r'\b\w+\b', '\n'.join(L[i:i+8])): spoken[re.sub(r'_\d+$', '', t)] += texts.get(w, '')
    F = [n for n, s in S.items() if n == root(n) and n == s['dex'] and not s['odd'] and n not in BABY and n not in STARTERS]
    legend = lambda n: S[adult(n)]['bst'] >= 580 and not S[n]['evo'] or S[n]['odd']
    F = [n for n in F if not legend(n)]; count = collections.Counter(); total = kept = 0
    name = lambda n: n.replace('_', ' ').title()
    for path in ('src/data/trainers_frlg.party', 'src/data/trainers.party'):
        out = []; T = re.split(r'(?=^=== TRAINER_)', read(path), flags=re.M)
        for t in T:
            m = re.match(r'=== TRAINER_(\w+) ===', t)
            if not m: out.append(t); continue
            key = re.sub(r'_\d+$', '', m[1]); actor = ACTORS.search(m[1]); key = actor[0] if actor else key; boss = BOSS.search(t); P = re.split(r'\n\s*\n', t.rstrip('\n')); taken = set(); team = []
            for i in range(1, len(P)):
                o = re.match(r"([^@(\n]+)", P[i])[1].strip().upper().replace(' ', '_'); team += set(S[o]['types']) if o in S else []
            theme = next((x for x, n in collections.Counter(team+['ICE']*('LORELEI' in m[1])).most_common(1) if boss and not actor and n*2 >= len(P)-1), None)
            for i in range(1, len(P)):
                l = P[i].split('\n'); w = re.match(r"([^@(]+?)( \([MF]\))?( @ .*)?$", l[0]); old = w[1].strip().upper().replace(' ', '_').replace('.', '').replace("'", '') if w else ''
                if old not in S: print('?', m[1], l[0]); continue
                total += 1; r = root(old); lv = int(re.search(r'^Level: (\d+)', P[i], re.M)[1])
                said = spoken[re.sub(r'_\d+$', '', m[1])]
                if r in STARTERS or re.search(r'\b'+old.split('_')[0]+r'\b', said) or m[1].startswith(('WALLY',)) and r == 'RALTS' or 'TATE_AND' in m[1] and r in ('LUNATONE', 'SOLROCK') or boss and not actor and (i == len(P)-1 or i % 2 == 0) or S[old]['bst'] >= 580: kept += 1; taken.add(r); continue
                def cost(n):
                    a, b = S[grown(n, lv)], S[old]; same = set(a['types'])&set(b['types'])
                    foreign = no[S[n]['dex']] > (151 if 'frlg' in path else 386)
                    return (n in taken)*1000 + (not same)*200 + (theme is not None and theme not in a['types'])*400 - 25*(a['types'][0] == b['types'][0]) + abs(a['bst']-b['bst'])*(1 if a['bst'] > b['bst'] else .6)/3 + abs(S[adult(n)]['bst']-S[adult(r)]['bst'])/10 - 20*foreign + count[n]*1.2 + h(key, r, n)%30 + (n == r)*500
                n = r2 = memo.get((key, r)) or min(F, key=cost)
                if n in taken: n = min(F, key=cost)
                memo.setdefault((key, r), n)
                if r2 == n: pass
                count[n] += 1; taken.add(n); new = grown(n, lv, h(key, n))
                keep = [x for x in l[1:] if re.match(r'(Level|IVs|EVs|Ball|Shiny|Happiness)', x)]
                P[i] = '\n'.join([name(new)+(w[3] or '')]+keep)
            out.append('\n\n'.join(P)+'\n\n')
        (R/path).write_text(''.join(out).rstrip('\n')+'\n')
    print(total, 'Pokemon,', kept, 'kept,', len(count), 'families')
memo = {}
if __name__ == '__main__': {'wild': wild, 'trainers': trainers}[sys.argv[1]]()
