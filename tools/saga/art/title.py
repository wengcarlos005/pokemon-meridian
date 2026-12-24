#!/usr/bin/env python3
"""Title picture: the lighthouse of Pallet at dawn, the meridian and the name of the game. 240x160, up to 224 colours."""
import os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter
from render3d import render
from models import lighthouse, tree
from build_general import ROOT
S = 4; W, H = 240*S, 160*S
FONT = os.environ.get('SAGA_FONT', '/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf')
def mix(a, b, t): return np.array(a)*(1-t) + np.array(b)*t
def grad(stops, t):
    t = np.asarray(t)[..., None]; out = np.zeros(t.shape[:-1]+(3,))
    for (a, ca), (b, cb) in zip(stops, stops[1:]):
        k = np.clip((t-a)/(b-a), 0, 1); out = np.where(t >= a, mix(ca, cb, k), out)
    return out
y, x = np.mgrid[0:H, 0:W] / S
hor = 112
sky = grad([(0, (24, 28, 84)), (.35, (76, 62, 142)), (.62, (212, 104, 138)), (.85, (252, 172, 112)), (1, (255, 226, 160))], np.clip(y/hor, 0, 1))
sun = np.hypot(x-86, y-hor); sky += np.exp(-(sun/34)**2)[..., None]*np.array([40, 60, 60])
sky = np.where((sun < 17)[..., None], (255, 246, 206), sky)
rng = np.random.default_rng(4)
for _ in range(60):  # stars
    a, b = rng.uniform(0, 240), rng.uniform(0, 50); sky = np.where((np.hypot(x-a, y-b) < rng.uniform(.3, .75))[..., None], (236, 232, 255), sky)
for r, g in ((60, .30), (100, .22), (140, .16)):  # the meridian: arcs over the sea
    e = np.abs(np.hypot((x-86)/1.0, (y-hor))-r); sky = np.where((e < .55)[..., None], sky*(1-g)+np.array([255, 250, 220])*g, sky)
sea = grad([(0, (246, 178, 140)), (.12, (150, 116, 170)), (.5, (52, 88, 156)), (1, (22, 46, 104))], np.clip((y-hor)/(160-hor), 0, 1))
d = np.clip(y-hor, .01, None); wave = np.sin(x*.9/np.sqrt(d+1)*1.6 + np.sin(d*1.3)*3) + np.sin(d*2.2 + x*.04)
sea = np.where((wave > 1.15)[..., None], sea*.72+np.array([255, 214, 190])*.28, sea)
glow = (np.abs(x-86) < 5+d*.28 + 5*np.sin(d*2.6)) & (np.sin(d*2.4) > -.1); sea = np.where(glow[..., None], sea*.4+np.array([255, 230, 176])*.6, sea)
img = np.where((y < hor)[..., None], sky, sea)
# headland
top = 118 - 16*np.clip((x-150)/45, 0, 1)**.6 + 1.2*np.sin(x*.5); land = (y > top) & (x > 166 - (y-top)*.45 + 2*np.sin(y*.8))
g = grad([(0, (128, 176, 104)), (.25, (62, 122, 92)), (.3, (112, 88, 104)), (1, (44, 40, 78))], np.clip((y-top)/46, 0, 1))
img = np.where(land[..., None], g*(1+.08*np.sin(x*1.7+y*.9))[..., None], img)
im = Image.fromarray(np.clip(img, 0, 255).astype('uint8'))
def put(scene, w, h, height, ramps, px, py, scale):
    m, s, c, _ = render(scene, w, h, 0, 0, height); a = np.zeros((h, w, 4), 'uint8')
    for k, (lo, hi) in ramps.items():
        q = m == k; v = mix(np.array(lo)[None], np.array(hi)[None], np.clip((s[q]-.2)/.75, 0, 1)[:, None]); a[q, :3] = v
    a[..., 3] = (m >= 0)*255
    e = Image.fromarray(a).resize((int(w*scale*S), int(h*scale*S)), Image.LANCZOS); im.paste(e, (int(px*S), int(py*S)), e)
warm = {0: ((112, 40, 72), (255, 146, 104)), 1: ((104, 92, 144), (255, 240, 220)), 2: ((90, 130, 190), (255, 250, 190)), 3: ((90, 50, 60), (190, 116, 84)), 4: ((104, 92, 144), (255, 240, 220)), 5: ((112, 40, 72), (255, 146, 104))}
put(lighthouse, 48, 96, 84, warm, 170, 28, 1.3)
def text(s, size, cx, cy, face, edge, depth, spacing=0):
    f = ImageFont.truetype(FONT, int(size*S)); w = sum(f.getlength(c)+spacing*S for c in s)-spacing*S; X = cx*S-w/2; Y = cy*S
    pen = ImageDraw.Draw(im); pos = []
    for c in s: pos.append((c, X)); X += f.getlength(c)+spacing*S
    for k in range(depth*S, -1, -1):
        for c, a in pos: pen.text((a, Y+k), c, font=f, fill=edge, stroke_width=int(1.7*S), stroke_fill=edge, anchor='lm')
    m = Image.new('L', im.size); q = ImageDraw.Draw(m)
    for c, a in pos: q.text((a, Y), c, font=f, fill=255, anchor='lm')
    t = np.clip((y-(cy-size*.36))/(size*.72), 0, 1); im.paste(Image.fromarray(grad(face, t).astype('uint8')), (0, 0), m)
text('POKéMON', 17, 92, 20, [(0, (255, 255, 255)), (1, (190, 214, 255))], (28, 34, 92), 1, 2)
text('MERIDIAN', 34, 100, 44, [(0, (255, 252, 214)), (.48, (255, 212, 92)), (.52, (248, 150, 60)), (1, (255, 206, 120))], (52, 26, 84), 4, .5)
small = im.resize((240, 160), Image.LANCZOS)
p = small.quantize(223, method=Image.MEDIANCUT, dither=Image.Dither.NONE); a = np.array(p)+1
cols = p.getpalette()[:223*3]; assert len(a) == 160
out = Image.fromarray(a.astype('uint8'), 'P'); out.putpalette([0, 0, 0]+cols+[0]*(768-3-len(cols)))
d = os.path.join(ROOT, 'graphics/saga'); os.makedirs(d, exist_ok=True); out.save(d+'/title.png')
# PRESS START, 4bpp, 96x16
t = Image.new('L', (96, 16)); q = ImageDraw.Draw(t); f = ImageFont.truetype(FONT, 11); q.fontmode = '1'
q.text((48, 8), 'PRESS START', font=f, fill=2, stroke_width=1, stroke_fill=2, anchor='mm'); q.text((48, 8), 'PRESS START', font=f, fill=1, anchor='mm')
t2 = Image.fromarray(np.array(t), 'P'); t2.putpalette([0, 0, 0, 255, 255, 255, 40, 30, 84]+[0]*39); t2.save(d+'/press_start.png', bits=4)
if len(sys.argv) > 1: out.convert('RGB').resize((960, 640), 0).save(sys.argv[1])
