#!/usr/bin/env python3
"""Joins screenshots (.ppm) into one PNG contact sheet: sheet.py OUT.png A.ppm B.ppm ..."""
import sys
from PIL import Image
f = [Image.open(x) for x in sys.argv[2:]]; c = min(4, len(f)); r = -(-len(f)//c)
s = Image.new("RGB", (c*244, r*164), "white")
for i, im in enumerate(f): s.paste(im, (i % c*244, i//c*164))
s.save(sys.argv[1])
