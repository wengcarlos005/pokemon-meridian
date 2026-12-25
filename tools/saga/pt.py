#!/usr/bin/env python3
"""Portuguese text of the game.

  pt.py                 writes the translations of tools/saga/pt/*.txt into the scripts and sources
  pt.py dump PATTERN    prints what is still in English, in the same format, for files matching PATTERN
  pt.py status          how much is translated

Format, one text per line:  Label: text / next page of the text box
Lines are broken here by the real width of the letters, so translations are written without \\n.
A line "= English text => text" translates every text that says exactly that.
In battle messages {A} {D} {S} {E} are the attacker, defender, scripting and effect battlers; {Aa}… their abilities;
{T} {t}, {U} {u}, {V} {v} the attacker's, defender's and effect battler's team (capital: first word of the sentence);
{1} {2} {3} the buffers, {M} the move, {I} the item; and ~NAME stands for STRINGID_NAME.
Label[160]: is for windows that are 160 pixels wide and do not scroll; two spaces there leave an empty line.
A label ending in ! is written as it is, with its own \\n \\p (menus and other small windows).
pt/c.pairs is for every other string of the C sources: after "@ file", lines "English => Portuguese" exactly as in the code."""
import re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PT = ROOT / "tools/saga/pt"
BOX = 208                                    # pixels of a line of the text box
VARS = {"PLAYER": 42, "RIVAL": 42, "KUN": 0, "PKMN": 16, "POKEBLOCK": 48}
SCRIPT = re.compile(r'^(\w+)::?[^\n]*\n((?:[ \t]*(?:@[^\n]*)?\n)*(?:[ \t]*\.string[ \t]+"(?:[^"\\]|\\.)*"[^\n]*\n)+)', re.M)
STRING = re.compile(r'\.string[ \t]+"((?:[^"\\]|\\.)*)"')
SOURCE = re.compile(r'((?:\[(\w+)\][^=\n]*|\b(\w+)(?:\[[^\]\n]*\])+[^=\n]*)=\s*(?:COMPOUND_STRING|_)\()((?:\s*"(?:[^"\\]|\\.)*")+)(\s*\))')
FILES = {"inc": [*ROOT.glob("data/maps/*/*.inc"), *ROOT.glob("data/scripts/*.inc"), *ROOT.glob("data/text/*.inc"), ROOT / "data/event_scripts.s"],
         "c": [ROOT / f for f in ("src/strings.c", "src/battle_message.c", "src/start_menu.c", "src/party_menu.c", "src/data/party_menu.h",
                                  "src/main_menu.c", "src/option_menu.c", "src/oak_speech.c", "src/battle_controller_oak_old_man.c", "src/saga_compass.c", "src/data/saga/influences.h")]}

# descriptions inside the big tables: file, lines and pixels of their window
BLOCKS = {"src/data/items.h": (3, 108), "src/data/moves_info.h": (2, 154), "src/data/abilities.h": (1, 999)}
BLOCK = re.compile(r"(\n    \[(\w+)\]\s*=\s*\{\n)(.*?)(\n(?:    )?\},)", re.S)
STRINGS = r'(?:\s*BINDING_TURNS|\s*"(?:[^"\\]|\\.)*"|\s*//[^\n]*)*\s*\)'
DESCRIPTION = re.compile(r'(\.description\s*=\s*COMPOUND_STRING\()(?:(?=(' + STRINGS + r'))\2|(?:\s*(?:"(?:[^"\\]|\\.)*"|\)?,?\s*#(?:if|elif|else)[^\n]*))*' + STRINGS + r'(?:,\s*#endif)?|(?:\s*"(?:[^"\\]|\\.)*"|\s*#[^\n]*)*\s*\))')


def widths():
    chars = {}
    for m in re.finditer(r"^'(\\?.)'\s*= ([0-9A-F]{2})\s*(?:@.*)?$", (ROOT / "charmap.txt").read_text(), re.M):
        chars.setdefault(m[1].lstrip("\\") or "\\", int(m[2], 16))
    table = re.search(r"gFontNormalLatinGlyphWidths\[\] = \{(.*?)\};", (ROOT / "src/fonts.c").read_text(), re.S)[1]
    table = [int(w) for w in re.findall(r"\d+", table)]
    return {c: table[n] for c, n in chars.items()}


WIDTH = widths()


def measure(word):
    total = 0
    for part in re.split(r"(\{[^}]*\})", word):
        if part.startswith("{"):
            total += VARS.get(part[1:-1], 60 if part.startswith(("{STR_VAR", "{B_")) else 0)
        else:
            for c in part:
                if c not in WIDTH:
                    sys.exit(f"the game has no letter {c!r} (in {word!r})")
                total += WIDTH[c]
    return total


def words(text):
    return re.findall(r"(?:\{[^}]*\}|\S)+", text)    # {PAUSE 5} is one thing


def still(text, box):
    """Lines of a window that shows everything at once."""
    out = []
    for part in text.split("  "):
        line = ""
        for word in words(part):
            if line and measure(line) + WIDTH[" "] + measure(word) > box:
                out.append(line)
                line = word
            else:
                line = f"{line} {word}" if line else word
        out += [line, ""]
    return [l + "\\n" for l in out[:-2]] + [out[-2] + "$"]


def lay_out(text):
    """List of .string lines, with the control codes of the text box."""
    out = []
    pages = [p.strip() for p in (text + " ").split(" / ")]
    for n, page in enumerate(pages):
        lines, line, size = [], "", 0
        for word in words(page):
            w = measure(word)
            if line and size + WIDTH[" "] + w > BOX:
                lines.append(line)
                line, size = word, w
            else:
                size += w + (WIDTH[" "] if line else 0)
                line = f"{line} {word}" if line else word
        lines.append(line)
        for i, l in enumerate(lines):
            last = i == len(lines) - 1
            out.append(l + (("$" if n == len(pages) - 1 else "\\p") if last else "\\n" if i == 0 else "\\l"))
    return out


SHORT = {"A": "ATK", "D": "DEF", "S": "SCR", "E": "EFF"}
SAME = {}                                    # English text: translation


def expand(text):
    text = re.sub(r"\{([ADSE])\}", lambda m: "{B_" + SHORT[m[1]] + "_NAME_WITH_PREFIX}", text)
    text = re.sub(r"\{([ADSE])a\}", lambda m: "{B_" + SHORT[m[1]] + "_ABILITY}", text)
    for short, long in {"T": "ATK_TEAM1", "t": "ATK_TEAM2", "U": "DEF_TEAM1", "u": "DEF_TEAM2", "V": "EFF_TEAM1", "v": "EFF_TEAM2",
                        "1": "BUFF1", "2": "BUFF2", "3": "BUFF3", "M": "CURRENT_MOVE", "I": "LAST_ITEM"}.items():
        text = text.replace("{" + short + "}", "{B_" + long + "}")
    return text.replace("\\s", " ")


def shorten(text):
    return re.sub(r"\{B_(ATK|DEF|SCR|EFF)_NAME_WITH_PREFIX2?\}", lambda m: "{" + {v: k for k, v in SHORT.items()}[m[1]] + "}", text)


def load():
    table = {}
    for f in sorted(PT.glob("*.txt")):
        for no, line in enumerate(f.read_text().splitlines(), 1):
            if not line.strip() or line.startswith("#"):
                continue
            if line.startswith("= "):
                english, text = line[2:].split(" => ")
                SAME[english.strip()] = (expand(text), "")
                continue
            m = re.match(r"(\w+)(!|\[\d+\]|): ?(.*)", "STRINGID_" + line[1:] if line[0] == "~" else line)
            if not m:
                sys.exit(f"{f.name}:{no}: not 'Label: text'")
            table[m[1]] = (expand(m[3]), m[2])
    return table


def plain(text):
    text = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', text))
    return re.sub(r"\\[nl]", " ", text.replace("\\p", " / ")).rstrip("$")


def codes(text):
    return sorted(re.findall(r"\{(?:STR_VAR_\d|B_\w+|PLAYER|RIVAL)\}", text))


def apply():
    table, used = load(), set()
    for f in FILES["inc"]:
        old = f.read_text()

        def script(m):
            if m[1] not in table and plain(m[2]) not in SAME:
                return m[0]
            used.add(m[1])
            text, raw = table.get(m[1]) or SAME[plain(m[2])]
            if raw.startswith("["):
                lines = still(text, int(raw[1:-1]))
            elif raw:
                lines = [p for p in re.split(r"(?<=\\[npl])", text + "$") if p]
            else:
                lines = lay_out(text)
            return m[0][:m[0].index("\n") + 1] + "".join(f'\t.string "{l}"\n' for l in lines)
        new = SCRIPT.sub(script, old)
        if new != old:
            f.write_text(new)
    for f in FILES["c"]:
        if not f.exists():
            continue
        old = f.read_text()

        def source(m):
            name = m[2] or m[3]
            english = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m[4]))
            if name not in table and english not in SAME:
                return m[0]
            used.add(name)
            text = (table.get(name) or SAME[english])[0]
            return f'{m[1]}"{text}"{m[5]}'
        new = SOURCE.sub(source, old)
        if new != old:
            f.write_text(new)
    for f, (most, box) in BLOCKS.items():
        old = (ROOT / f).read_text()

        def block(m):
            if m[2] not in table:
                return m[0]
            used.add(m[2])
            lines = [l.replace("$", "") for l in still(table[m[2]][0], box)]
            if len(lines) > most:
                print(f"{f}: {m[2]} takes {len(lines)} lines")
            text = "\n".join(f'            "{l}"' for l in lines)
            body, n = DESCRIPTION.subn(lambda d: f"{d[1]}\n{text})" + ("," if d[0].endswith("#endif") else ""), m[3])
            if not n:
                print(f"{f}: {m[2]} has no description")
            return m[1] + body + m[4]
        new = BLOCK.sub(block, old)
        if new != old:
            (ROOT / f).write_text(new)
    count = pairs()
    for name in sorted(set(table) - used):
        print("no such text:", name)
    print(f"{len(used) + count} texts in Portuguese")


ANY = re.compile(r'((?:\b_|COMPOUND_STRING)\()((?:\s*"(?:[^"\\]|\\.)*")+)(\s*\))')


def pairs():
    files, name = {}, None
    for line in (PT / "c.pairs").read_text().splitlines():
        if line.startswith("@ "):
            name = line[2:]
        elif " => " in line:
            english, text = line.split(" => ")
            files.setdefault(name, {})[english] = text
    count = 0
    for name, table in files.items():
        old, used = (ROOT / name).read_text(), set()
        known = {t: t for t in table.values()}

        def put(m):
            english = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m[2]))
            if english not in table:
                used.add(known.get(english))
                return m[0]
            used.add(table[english])
            for c in re.sub(r"\{[^}]*\}|\\.", "", table[english]):
                if c not in WIDTH:
                    sys.exit(f"{name}: the game has no letter {c!r} (in {table[english]!r})")
            return f'{m[1]}"{table[english]}"{m[3]}'
        new = ANY.sub(put, old)
        if new != old:
            (ROOT / name).write_text(new)
        for text in sorted(set(table.values()) - used):
            print(f"{name}: no such text: {text}")
        count += len(table)
    return count + dex()


def dex():
    """Pokédex categories and entries, from dex.pairs, into species_info."""
    kinds, entries = [], []
    into = kinds
    for line in (PT / "dex.pairs").read_text().splitlines():
        if line == "@ entries":
            into = entries
        elif " => " in line:
            into.append(line.split(" => "))
    for _, text in kinds + entries:
        for c in re.sub(r"\\.", "", text):
            if c not in WIDTH:
                sys.exit(f"dex.pairs: the game has no letter {c!r} (in {text!r})")
    kinds, entries, left = dict(kinds), dict(entries), set(dict(entries).values())
    for path in sorted((ROOT / "src/data/pokemon/species_info").glob("*.h")):
        old = path.read_text()

        def put(m):
            english = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m[2]))
            text = entries.get(english, english)
            left.discard(text)
            return m[0] if text == english else f'{m[1]}"{text}"{m[3]}'
        new = ANY.sub(put, old)
        new = re.sub(r'(\.categoryName = _\(")([^"]*)(?="\))',
                     lambda m: m[1] + kinds.get(m[2], m[2]), new)
        if new != old:
            path.write_text(new)
    for text in sorted(left):
        print(f"dex.pairs: no such text: {text}")
    return len(kinds) + len(entries)


def dump(pattern, every=False):
    table, count, size = load(), 0, 0
    done = {t.strip() for t, _ in SAME.values()}
    for kind, rx in (("inc", SCRIPT), ("c", SOURCE)):
        for f in sorted(FILES[kind]):
            if not f.exists() or not re.search(pattern, str(f.relative_to(ROOT))):
                continue
            for m in rx.finditer(f.read_text()):
                name = m[1] if kind == "inc" else m[2] or m[3]
                english = plain(m[2]) if kind == "inc" else "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m[4]))
                if name not in table and english not in SAME and english.strip() not in done:
                    text = shorten( plain(m[2]) if kind == "inc" else "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m[4])))
                    count, size = count + 1, size + len(text)
                    if not every:
                        print(f"{name}: {text}")
    return count, size


if len(sys.argv) > 2 and sys.argv[1] == "dump":
    dump(sys.argv[2])
elif sys.argv[1:] == ["status"]:
    for name, pattern in (("Johto and saga", "Johto|johto|SSMeridian|saga"), ("Kanto", "_Frlg|frlg|oak_speech"), ("everything", ".")):
        n, s = dump(pattern, True)
        print(f"{name}: {n} texts, {s} letters to go")
else:
    apply()
