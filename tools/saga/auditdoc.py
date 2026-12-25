#!/usr/bin/env python3
"""Prints the map list of docs/saga/AUDITORIA.md: every map of the saga, by region."""
import re
from walkaudit import Walk, HERE
W = Walk(HERE); R = {}
for n in W.P.maps:
    r = n.split('_')[0]
    if r in ('Johto', 'Orange', 'Sinnoh', 'Unova', 'Kalos', 'Alola', 'Galar', 'Paldea', 'Hisui', 'SSMeridian'): R.setdefault(r, []).append((n, W.place(n).d['map_type'] in ('MAP_TYPE_INDOOR', 'MAP_TYPE_UNDERGROUND')))
for r, l in R.items():
    out = [n.split('_', 1)[1] for n, i in l if not i]; ins = [n.split('_', 1)[1] for n, i in l if i]
    print(f'\n**{r}** ({len(out)} externos, {len(ins)} internos)  \nExternos: {", ".join(out)}  \nInternos: {", ".join(ins)}')
