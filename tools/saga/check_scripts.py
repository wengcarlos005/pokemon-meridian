#!/usr/bin/env python3
"""Reads every branch of the event scripts and reports what would stop the game or do nothing.

The unified cartridge joins two games, and a constant that only one of them has is defined as 0 for
the other. A script that uses it still compiles. This finds those, plus actors and maps that do not exist.
Run it after `make`; exits with 1 when it finds something."""
import json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WRITES = "setvar copyvar addvar subvar setflag clearflag".split()
READS = """checkflag goto_if_set goto_if_unset call_if_set call_if_unset goto_if_eq goto_if_ne goto_if_lt goto_if_gt
goto_if_le goto_if_ge call_if_eq call_if_ne call_if_lt call_if_gt call_if_le call_if_ge switch map_script_2 compare
specialvar""".split()
ITEMS = "giveitem additem removeitem finditem checkitem checkitemspace".split()
MONS = "givemon setwildbattle createmon giveegg bufferspeciesname showmonpic playmoncry".split()
# argument that holds the constant
ARG = {**{c: 0 for c in WRITES + READS + ITEMS + MONS}, "bufferspeciesname": 1,
       **{f"trainerbattle_{k}": 0 for k in "single double no_intro no_intro_no_whiteout earlyrival rematch".split()}}
ACTORS = "applymovement removeobject addobject setobjectxy setobjectxyperm turnobject setobjectmovementtype showobjectat hideobjectat copyobjectxytoperm".split()
# Switched off by include/config, or unused maps of Ruby and Sapphire: vanilla never sets their flag either
IGNORE = {"EventScript_PkmnCenterNurse_TakeAndHealPkmn", "EventScript_UseSingleSpray", "CaveOfOrigin_1F_OnTransition", *(f"CaveOfOrigin_UnusedRubySapphireMap{i}_OnTransition" for i in (1, 2, 3))}


ENUMS = {}


def value(text):
    for _ in range(4):
        text = re.sub(r"\b[A-Za-z_]\w*\b", lambda m: f"({ENUMS[m[0]]})" if m[0] in ENUMS else m[0], text)
    text = re.sub(r"\b0+(\d)", r"\1", text.strip())
    if not re.fullmatch(r"[\s\d()xXa-fA-F+*/|&<>-]+", text):
        return None
    try:
        return eval(text, {"__builtins__": {}})
    except Exception:
        return None


def expanded():
    cmd = "tools/preproc/preproc -s data/event_scripts.s charmap.txt | arm-none-eabi-cpp -iquote include -Wno-trigraphs " \
          "-DMODERN=1 -DTESTING=0 -DFIRERED -DSAGA=1 -std=gnu17 -I include - | tools/preproc/preproc -ie data/event_scripts.s charmap.txt"
    return subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True, check=True).stdout.splitlines()


def main():
    maps = {p.parent.name: json.loads(p.read_text()) for p in ROOT.glob("data/maps/*/map.json")}
    by_len = sorted(maps, key=len, reverse=True)
    found, label, owner, skip, macro = [], "?", None, [], False
    lines = expanded()
    ENUMS.update(re.findall(r"\.equiv (\w+), ([^;]+)", "\n".join(lines)))
    for line in lines:
        text = line.strip()
        if text.startswith((".macro", ".endm")):
            macro = text.startswith(".macro")
        if macro:
            continue
        if m := re.match(r"\.if\s+(.*)", text):       # .if FOO != 0 around code for a missing var
            c = re.fullmatch(r"(.+?)\s*!=\s*0\s*(?:@.*)?", m[1])
            skip.append(bool(c) and value(c[1]) == 0)
            continue
        if text.startswith(".endif") and skip:
            skip.pop()
            continue
        if any(skip):
            continue
        if m := re.match(r"(\w+)::?", line):
            label = m[1]
            owner = next((n for n in by_len if label.startswith(n + "_")), None)
            continue
        m = re.match(r"(\w+)\s+(.*)", text)
        if not m or label in IGNORE:
            continue
        op, args = m[1], [a.strip() for a in m[2].split("@")[0].split(",")]
        if op in ARG and len(args) > ARG[op] and value(args[ARG[op]]) == 0:
            found.append(f"{label}: {op} on a constant that is 0 ({text})")
        if op in ACTORS and owner and len(args) == {"applymovement": 2}.get(op, len(args)):
            who = value(args[0])
            count = len(maps[owner].get("object_events") or [])
            if who is not None and (who == 0 or count < who < 0xF0 and who != 127):
                found.append(f"{label}: {op} on actor {who}, but {owner} has {count}")
    for line in dict.fromkeys(found):
        print(line)
    print(f"{len(set(found))} problems")
    sys.exit(bool(found))


main()
