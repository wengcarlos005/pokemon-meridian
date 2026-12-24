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
