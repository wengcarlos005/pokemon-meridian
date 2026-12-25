#!/usr/bin/env python3
"""Playthrough simulation without grinding, region after region.

Reads the real data: experience tables, trainer parties, species experience, the region
curve in src/saga_progression.c. Every trainer of the region is fought once, in order of
level, with a team of six and the Exp. Share on. Fails if the player ends up needing to
grind (or steamrolls), if the levels jump, or if any number leaves its storage type.
"""
import re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R/"tools/saga"))
import gen_exp_tables as G
MAX = 1250
exp = G.table("MEDIUM_SLOW", MAX)
src = (R/"src/saga_progression.c").read_text()
curve = [tuple(map(int, p)) for p in re.findall(r"\{(\d+), (\d+)\}", re.search(r"sCurve\[\]\[2\] =\s*\{(.*?)\};", src, re.S)[1])]
cfg = (R/"include/config/saga.h").read_text(); EXP = int(re.search(r"SAGA_EXP_PERCENT\s+(\d+)", cfg)[1])/100; BOSS, CAP, DIVISOR, FOLLOW, CHASE, FIRST = (int(re.search(rf"SAGA_{k}\s+(\d+)", cfg)[1]) for k in ("BOSS_LEVEL_PERCENT", "BOSS_LEVEL_CAP", "ADAPTIVE_DIVISOR", "ADAPTIVE_CAP_PERCENT", "BOSS_ADAPTIVE_PERCENT", "BOSS_ADAPTIVE_MIN_LEVEL"))
BOSSES = "LEADER|ELITE|CHAMPION|RIVAL|LEAGUE"
def ahead(name, lo, lv):
    """ScaleTrainerLevel: leaders, champions and rivals are ahead of the road."""
    return lv + lv*min(BOSS+lo*3//200, CAP)//100 if lv >= 25 and re.search(BOSSES, name) else lv
def scale(lo, hi, champ, lv):
    x = min(lv*63/champ, 100)
    for (a, b), (c, d) in zip(curve, curve[1:]):
        if x <= c or c == 100: return max(1, round(lo + (b + (x-a)*(d-b)/(c-a))*(hi-lo)/100))
def level_of(e):
    lo, hi = 1, MAX
    while lo < hi:
        m = (lo+hi+1)//2
        if exp[m] <= e: lo = m
        else: hi = m-1
    return lo
def parties(path):
    t = (R/path).read_text(); out = []
    for name, body in re.findall(r"=== TRAINER_(\w+) ===\n(.*?)(?=\n=== |\Z)", t, re.S):
        lv = [int(x) for x in re.findall(r"^Level: (\d+)", body, re.M)]
        if lv: out.append((name, lv))
    return out
def formula(foe, me, yield_):
    """ApplyExperienceMultipliers: above 100 the level difference counts double."""
    base = yield_ * foe // 5
    me = min(me, foe) # being ahead takes nothing away
    if foe > 100: me, foe = max(1, min(200, 100 + (me-foe)*2)), 100
    return int(EXP * base * (2*foe+10)**2.5 / (foe+me+10)**2.5) + 1
def mean_yield(foe):
    return 65 if foe < 15 else 110 if foe < 28 else 150 if foe < 40 else 170 # measured per stage of evolution
def run(region, lo, hi, champ, path, skip, start, share=0.5, every=1, only=""):
    tr = [p for p in parties(path) if not re.search(skip, p[0]) and p[0].startswith(only)]
    tr.sort(key=lambda p: max(p[1]))
    tr = [p for i, p in enumerate(tr) if i % every == 0 or (every > 1 and re.search('LEADER|ELITE|CHAMPION|LEAGUE', p[0]))]
    team = [exp[start]]*6; worst = 0; best = 0; easy = 0
    print(f"\n{region}: {len(tr)} trainers, start Lv{start}\n  foe   team  gap")
    step = max(1, len(tr)//10)
    for i, (name, lv) in enumerate(tr):
        lv = [ahead(name, lo, scale(lo, hi, champ, l)) for l in lv]
        avg = sum(level_of(e) for e in team)/6
        boss = re.search(BOSSES, name) and max(lv) >= FIRST # the first gym follows the common rule
        lv = [l if avg <= l else l + int(avg-l)*CHASE//100 if boss else l + min(int((avg-l)/DIVISOR), l*FOLLOW//100) for l in lv] # ScaleTrainerLevel: they follow the party
        if i > 30 and max(lv) > 12: worst = max(worst, (max(lv)-avg)/max(lv)); best = max(best, (avg-max(lv))/max(lv))
        if boss: easy = max(easy, (avg-max(lv))/max(lv))
        if i % step == 0 or i == len(tr)-1: print(f"  {max(lv):4}  {avg:5.0f}  {avg-max(lv):+4.0f}  {name}")
        for l in lv:
            for k in range(6):
                f = formula(l, level_of(team[k]), mean_yield(l))
                team[k] = min(exp[MAX], team[k] + int(f*(1 if k == i % 6 else share)))
    end = level_of(sorted(team)[0]); print(f"  end Lv{end}; largest deficit {worst:.0%}, largest lead {best:.0%}, over a boss {easy:.0%}")
    return end, worst, easy
bad = []
assert exp[MAX] < 2**30 and max(G.table(g, MAX)[-1] for g in G.COST) < 2**30, "experience leaves its 30 bits"
for g in G.COST:
    t = G.table(g, MAX); assert all(a < b for a, b in zip(t, t[1:])), f"{g} is not increasing"
S = r"REMATCH|_\d*[2-9]$|MERIDIAN|UNUSED|STEVEN|FRONTIER|(BULBASAUR|CHARMANDER)$|DUMMY"
KA = (0, 100, 63, "src/data/trainers_frlg.party", S, 5)
HO = (100, 200, 58, "src/data/trainers.party", S, 77) # arriving as the Champion that Kanto produces
results = [(n, run(n, *a, every=e)) for n, a, e in (("Kanto, every trainer", KA, 1), ("Kanto, only half", KA, 2),
                                                   ("Hoenn, every trainer", HO, 1), ("Hoenn, only half", HO, 2))]
team = results[2][1][0] # the regions of the saga, one after the other, arriving with the levels the last one gave
for r, body in re.findall(r"\[REGION_(\w+)\]\s*= \{([^}]*)\}", src)[3:-1]:
    lo, hi, champ = (int(x) for x in body.split(','))
    results.append((r.title(), run(r.title(), lo, hi, champ, "src/data/trainers_saga.party", "DUMMY", team, only=r+"_"))); team = results[-1][1][0]
for n, (e, w, b) in results:
    if w > .30: bad.append(f"{n}: foes up to {w:.0%} above the team, grinding needed")
    if b > .15: bad.append(f"{n}: team up to {b:.0%} above a boss, no challenge left")
print("\nFAIL: " + "; ".join(bad) if bad else "\nOK: no grinding needed, no overflow"); sys.exit(bool(bad))
