#!/usr/bin/env python3
"""ASCII view of a map: mapinfo.py MapDir. '#' solid, '.' free, o NPC, W warp, T trigger, S sign."""
import json, sys, struct
from pathlib import Path
R = Path(__file__).resolve().parents[2]
m = json.load(open(R/f"data/maps/{sys.argv[1]}/map.json"))
l = next(x for x in json.load(open(R/"data/layouts/layouts.json"))["layouts"] if x and x["id"] == m["layout"])
d = (R/l["blockdata_filepath"]).read_bytes(); w, h = l["width"], l["height"]
g = [["#" if struct.unpack_from("<H", d, 2*(y*w+x))[0] & 0xC00 else "." for x in range(w)] for y in range(h)]
for k, c in (("bg_events", "S"), ("coord_events", "T"), ("warp_events", "W"), ("object_events", "o")):
    for e in m[k] or []:
        if 0 <= e["y"] < h and 0 <= e["x"] < w: g[e["y"]][e["x"]] = c
print("    " + "".join(str(x // 10) for x in range(w)) + "\n    " + "".join(str(x % 10) for x in range(w)))
for y, r in enumerate(g): print(f"{y:3} " + "".join(r))
for i, o in enumerate(m["object_events"]): print(i + 1, o.get("local_id", ""), o["graphics_id"][14:], o["x"], o["y"], o.get("script", ""), o.get("flag", ""))
