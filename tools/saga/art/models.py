import numpy as np
from render3d import *

def tree(p, cx=16., cz=24.):
    """Round leafy tree: clumps around a dome."""
    d = sphere(p, (cx, 17, cz), 10.5)
    for i in range(7):
        a = i*2*np.pi/7+.3; d = np.minimum(d, sphere(p, (cx+8.2*np.cos(a), 12.5, cz+7*np.sin(a)), 6.4))
    for i in range(5):
        a = i*2*np.pi/5+.9; d = np.minimum(d, sphere(p, (cx+5.6*np.cos(a), 21.5, cz+4.6*np.sin(a)), 5.6))
    d = np.minimum(d, sphere(p, (cx-1, 26, cz), 5.8))
    d = d + noise(p, 1.15)*.7
    t = cylinder(p, (cx, cz), 3.2, 0, 10, 2.4)
    return np.minimum(d*.8, t), np.where(d < t, 0, 1)

def bush(p, cx=8., cz=9.):
    d = np.minimum(sphere(p, (cx, 4.5, cz), 5.6), np.minimum(sphere(p, (cx-3, 3.5, cz+1), 4.2), sphere(p, (cx+3.2, 3.5, cz+.8), 4.2)))
    return (d+noise(p, 1.3)*.5)*.85, np.zeros_like(d, int)

def pick(*parts):
    d = parts[0][0]; m = np.full(d.shape, parts[0][1])
    for q, k in parts[1:]:
        m = np.where(q < d, k, m); d = np.minimum(d, q)
    return d, m

# ---- buildings. Materials: 0 roof, 1 wall, 2 glass, 3 wood, 4 trim, 5 accent
def windows(p, spots, z, y0, y1):
    parts = []
    for x, w in spots:
        parts += [(box(p, (x-1, y0-1, z-1), (x+w+1, y1+1, z+1)), 4), (box(p, (x, y0, z-1), (x+w, y1, z+1.4)), 2)]
    return parts

def cottage(p, w=80, door=32, chimney=True):
    z = 72.
    parts = [(box(p, (4, 0, 34), (w-4, 25, z)), 1),
             (gable(p, (0, 0, 27), (w, 0, z+7), 23, 45, 0), 0),
             (box(p, (4, 0, z-1), (w-4, 3, z+.8)), 4),
             (box(p, (door-1, 0, z-1), (door+17, 21, z+1)), 4), (box(p, (door+1, 0, z-1), (door+15, 19, z+1.6)), 3),
             (box(p, (door-3, 21, z-1), (door+19, 23.5, z+6)), 0)]
    parts += windows(p, [(10, 13), (w-24, 13)], z, 8, 17)
    if chimney: parts.append((box(p, (w-22, 30, 40), (w-13, 54, 48)), 1))
    return pick(*parts)

def lab(p):
    w, z = 112, 72.
    parts = [(box(p, (3, 0, 38), (w-3, 27, z), 1), 1), (box(p, (0, 26, 34), (w, 31, z+4), 1), 0),
             (box(p, (3, 0, z-1), (w-3, 4, z+.8)), 4),
             (sphere(p, (26, 31, 54), 15.5), 2), (np.abs(sphere(p, (26, 31, 54), 15.9)) + np.clip(np.abs(p[0]-26)-1, 0, 9), 4),
             (cylinder(p, (26, 54), 17.5, 30, 34), 4),
             (cylinder(p, (90, 54), 1.4, 30, 42), 4), (ellipsoid(p, (90, 42, 55), (9, 7, 3)), 1),
             (box(p, (46, 0, z-1), (66, 22, z+2)), 4), (box(p, (49, 0, z-1), (63, 19, z+2.8)), 3),
             (box(p, (43, 22, z-1), (69, 26, z+8), 1), 0)]
    parts += windows(p, [(10, 12), (27, 12), (74, 12), (91, 12)], z, 9, 19)
    return pick(*parts)

def lighthouse(p):
    c = (24, 80); t = cylinder(p, c, 13, 0, 56, 9.5)
    stripe = np.where((p[1] % 22) < 11, 1, 0)
    d, m = pick((cylinder(p, c, 16, 0, 5), 4), (cylinder(p, c, 13.5, 55, 59), 4), (cylinder(p, c, 7.5, 58, 69), 2),
                (np.minimum(cylinder(p, c, 10.5, 68, 78, .8), sphere(p, (24, 78, 80), 2)), 0),
                (box(p, (19, 0, 88), (29, 17, 95)), 4), (box(p, (21, 0, 88), (27, 15, 95.8)), 3))
    return np.minimum(d, t), np.where(t < d, stripe, m)

def center(p):
    w, z = 80, 72.
    disc = lambda q, a=-1.: np.maximum(np.maximum(length(p[0]-40, p[1]-29)-q, np.abs(p[2]-(z+5))-3), a)
    parts = [(box(p, (3, 0, 34), (w-3, 27, z), 2), 1), (hip(p, (0, 22), (w, z+5), 25, 35, 15), 0),
             (box(p, (3, 0, z-1), (w-3, 4, z+.8)), 4),
             (disc(11), 3), (disc(9.6, 30.2-p[1]) - .5, 5), (disc(9.6, p[1]-27.8) - .5, 1), (sphere(p, (40, 29, z+7), 3.4), 1),
             (box(p, (30, 0, z-1), (50, 18, z+1)), 4), (box(p, (32, 0, z-1), (48, 16, z+1.6)), 2)]
    parts += windows(p, [(9, 14), (w-23, 14)], z, 8, 18)
    return pick(*parts)

def mart(p):
    w, z = 80, 72.
    parts = [(box(p, (3, 0, 36), (w-3, 27, z), 1), 1), (box(p, (0, 25, 32), (w, 33, z+3), 1.5), 0), (box(p, (6, 32, 38), (w-6, 34.4, z-4), 1), 4),
             (box(p, (18, 25, z), (62, 40, z+5), 2), 0), (box(p, (21, 28, z), (59, 37, z+5.8), 1), 1), (box(p, (25, 31, z), (55, 34, z+6.4)), 0),
             (box(p, (3, 0, z-1), (w-3, 4, z+.8)), 4), (box(p, (54, 34, 44), (66, 39, 54), 1), 4),
             (box(p, (30, 0, z-1), (50, 18, z+1)), 4), (box(p, (32, 0, z-1), (48, 16, z+1.6)), 2)]
    parts += windows(p, [(8, 17), (w-25, 17)], z, 8, 18)
    return pick(*parts)

def gym(p):
    w, z = 112, 72.
    parts = [(box(p, (5, 0, 40), (w-5, 32, z-6), 1), 1), (gable(p, (0, 0, 34), (w, 0, z+4), 30, 47, 0), 0), (box(p, (2, 28, 38), (w-2, 32, z+2)), 4),
             (box(p, (0, 0, z-6), (w, 3, z+4)), 4),
             (box(p, (47, 0, z-8), (65, 21, z)), 4), (box(p, (48, 0, z-8), (64, 16, z+1)), 3),
             (np.maximum(length(p[0]-56, p[1]-38)-9, np.abs(p[2]-(z+3))-3), 3), (np.maximum(length(p[0]-56, p[1]-38)-7.5, np.abs(p[2]-(z+4))-3), 1), (np.maximum(np.abs(p[0]-56)+np.abs(p[1]-38)-5, np.abs(p[2]-(z+5))-3), 5)]
    for x in (8, 26, 42, 70, 86, 104): parts.append((cylinder(p, (x, z-1), 3.2, 0, 30), 1))
    return pick(*parts)

def pagoda(p):
    parts = [(box(p, (6, 0, 34), (74, 6, 72), 1), 4), (box(p, (32, 0, 60), (48, 16, 73)), 3)]
    for k in range(4):
        y, r = k*21, 30-k*4; c = 52
        parts += [(box(p, (40-r+6, y, c-r*.6+2), (40+r-6, y+18, c+r*.6-2)), 1), (hip(p, (40-r-3, c-r*.6-4), (40+r+3, c+r*.6+4), y+15, y+26, 13), 0),
                  (box(p, (40-r-3, y+14, c-r*.6-4), (40+r+3, y+16, c+r*.6+4)), 4)]
        if k: parts.append((box(p, (35, y+5, c), (45, y+13, c+r*.6-.6)), 2))
    return pick(*parts, (cylinder(p, (40, 52), 1.6, 84, 104), 4), (sphere(p, (40, 98, 52), 3.4), 5))

def tower(p):
    parts = [(box(p, (6, 0, 34), (74, 24, 72), 1), 1), (box(p, (3, 22, 31), (77, 27, 75), 1), 0),
             (box(p, (18, 20, 40), (62, 86, 66), 1), 1), (box(p, (16, 84, 38), (64, 89, 68), 1), 0),
             (cylinder(p, (40, 53), 2, 88, 108), 4), (ellipsoid(p, (40, 98, 54), (11, 8, 4)), 4),
             (box(p, (30, 0, 71), (50, 18, 73)), 4), (box(p, (32, 0, 71), (48, 16, 73.6)), 2)]
    for y in range(32, 82, 10): parts.append((box(p, (22, y, 65), (58, y+5.5, 66.8)), 2))
    parts += windows(p, [(11, 14), (55, 14)], 72, 7, 17)
    return pick(*parts)

def crag(p, seed=2):
    """A two by two cell rock: planes cut at random, so every face catches the light differently."""
    r = np.random.default_rng(seed); q = (p[0]-16, p[1], p[2]-26); d = -p[1]
    for k in range(11):
        a = k/11*2*np.pi + r.uniform(-.2, .2); t = r.uniform(.35, .8); n = np.array([np.cos(a)*np.cos(t), np.sin(t), np.sin(a)*np.cos(t)])
        d = np.maximum(d, q[0]*n[0]*1.0 + q[1]*n[1] + q[2]*n[2]*1.35 - (13.4*np.cos(t) + r.uniform(1, 6)*np.sin(t)+4*np.sin(t)))
    return d*.8, np.zeros(p[0].shape, int)

def pillar(p): return pick((cylinder(p, (8, 25), 6.5, 0, 3), 4), (cylinder(p, (8, 25), 4.6, 2, 20), 4), (cylinder(p, (8, 25), 6.5, 19, 23), 4))
def orb(p): return pick((box(p, (2, 0, 19), (14, 9, 31), 1), 4), (np.maximum(sphere(p, (8, 14, 25), 5.6), 14-p[1]), 5), (np.maximum(sphere(p, (8, 14, 25), 5.6), p[1]-13.2), 1), (sphere(p, (8, 14, 25), 4.9), 3))
def crystal(p):
    d = 99.
    for x, z, h, r, t in ((8, 25, 20, 4.4, 0), (4, 27, 11, 3, -.3), (12, 27, 13, 3.2, .3)):
        a = p[0]-x-t*p[1]; b = p[2]-z; k = np.maximum(np.maximum(np.abs(a)*.5+np.abs(b)*.86, np.abs(a)*.95), 0)
        d = np.minimum(d, np.maximum(k - r*np.clip((h-p[1])/(h*.4), 0, 1), np.maximum(-p[1], p[1]-h))*.75)
    return d, np.full(p[0].shape, 5)
