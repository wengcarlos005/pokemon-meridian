#!/usr/bin/env python3
"""The teams the game really makes for its trainers, read from the running ROM: levels, items, moves, stats.

teams.py list > LIST      then: sweep ROM SYM 1 teams LIST > OUT      then: teams.py show OUT [NAME...]
Without names, a summary by region and the teams that break a rule."""
import collections, json, re, subprocess, sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
REGIONS = ['JOHTO', 'ORANGE', 'SINNOH', 'UNOVA', 'KALOS', 'ALOLA', 'GALAR', 'PALDEA', 'HISUI']

CC = ['arm-none-eabi-gcc', '-w', '-mthumb', '-march=armv4t', '-mabi=apcs-gnu', '-iquote', 'include', '-Wno-trigraphs', '-DMODERN=1', '-DTESTING=0', '-DFIRERED', '-DSAGA=1', '-std=gnu17', '-x', 'c', '-', '-o', '-']

def values(header, prefix):
    """Names of the constants by value, worked out by the compiler of the game."""
    top = f'#include "global.h"\n#include "constants/{header}.h"\n'; run = lambda src, *o: subprocess.run([*CC, *o], input=src, capture_output=True, text=True, cwd=R)
    keys = sorted(set(re.findall(rf'\b{prefix}_[A-Z0-9_]+\b', run(top, '-E', '-dD').stdout))); out = {}
    for again in range(3):
        a = run(top+'void f(void)'+'{'+''.join(f'\nasm volatile("@@{k} %c0"::"i"({k}));' for k in keys)+'}', '-S', '-O1', '-fmax-errors=0')
        if not a.returncode: break
        lines = {int(x)-4 for x in re.findall(r'<stdin>:(\d+):\d+: (?:error|warning)', a.stderr)}; keys = [k for i, k in enumerate(keys) if i not in lines]
    else: sys.exit(a.stderr[:1500])
    for k, v in re.findall(r'@@(\w+) #?(-?\d+)', a.stdout): out.setdefault(int(v), k[len(prefix)+1:])
    return out

def trainers():
    names = values('opponents', 'TRAINER'); used = set()
    for f in ('trainers_frlg', 'trainers', 'trainers_saga'): used |= set(re.findall(r'=== TRAINER_(\w+) ===', (R/f'src/data/{f}.party').read_text()))
    return {i: n for i, n in names.items() if n in used and n != 'NONE'}

def region(n):
    for r in REGIONS:
        if n.startswith(r+'_'): return r
    return None

def main():
    T = trainers()
    if sys.argv[1] == 'list':
        G = json.load(open(R/'data/maps/map_groups.json')); first = {}
        for g, k in enumerate(G['group_order']): first[k.replace('gMapGroup_', '').upper()] = (g, 0)
        order = sorted(T, key=lambda i: (region(T[i]) or '', i))
        for i in order: print(i, *first[region(T[i]) or 'JOHTO'])
        return
    sp, it, mv = values('species', 'SPECIES'), values('items', 'ITEM'), values('moves', 'MOVE'); size = collections.defaultdict(list); bad = []; want = sys.argv[3:]
    hoenn = set(re.findall(r'=== TRAINER_(\w+) ===', (R/'src/data/trainers.party').read_text()))
    for l in open(sys.argv[2]):
        w = l.split()
        if not w or w[0] != 'TEAM': continue
        n = T[int(w[1])]
        if w[2] == 'FAIL': bad.append((n, 'was not made')); continue
        v = list(map(int, w[2:])); team = [v[i*14:i*14+14] for i in range(6)]; team = [t for t in team if t[0]]
        size[region(n) or ('HOENN' if n in hoenn else 'KANTO')].append((n, team))
        for t in team:
            m = [x for x in t[3:7] if x]
            if not m: bad.append((n, sp[t[0]], 'has no moves'))
            if len(m) != len(set(m)): bad.append((n, sp[t[0]], 'repeats a move', [mv[x] for x in m]))
        if len({t[0] for t in team}) != len(team) and team[0][1] >= 100: pass
        if n in want or any(x.endswith('*') and n.startswith(x[:-1]) for x in want):
            print(f'{n}  tier {team[-1][13]}')
            for t in team: print(f'   {sp[t[0]]:18} Lv{t[1]:<5}@ {it[t[2]] if t[2] else "-":16} {" / ".join(mv[x] for x in t[3:7] if x):70} {t[7:13]}')
    if want: return
    for r, L in size.items():
        a = [t for _, team in L for t in team]; print(f'{r:7} {len(L):4} trainers, {len(a)/len(L):.1f} Pokemon each, {sum(1 for t in a if t[2])/len(a):4.0%} hold something, tiers', dict(sorted(collections.Counter(team[-1][13] for _, team in L if team).items())))
    print(len(bad), 'problems'); [print('  ', *b) for b in bad[:40]]
if __name__ == '__main__': main()
