"""Small 3D renderer for the overworld art: models are distance fields, the camera is the oblique one the maps use
(a point at x, height y, depth z lands on column x, row z - y), and the result is reduced to palette ramps."""
import numpy as np

SS = 4  # samples per pixel, each way
LIGHT = np.array([-.55, 1.0, .62]); LIGHT /= np.linalg.norm(LIGHT)


def length(*a): return np.sqrt(sum(x * x for x in a))
def sphere(p, c, r): return length(p[0]-c[0], p[1]-c[1], p[2]-c[2]) - r


def ellipsoid(p, c, r):
    q = [(p[i]-c[i]) / r[i] for i in range(3)]
    k = length(*q)
    return (k - 1) * min(r)


def box(p, lo, hi, r=0.):
    q = [np.abs(p[i] - (lo[i]+hi[i])/2) - (hi[i]-lo[i])/2 + r for i in range(3)]
    return length(*[np.maximum(v, 0) for v in q]) + np.minimum(np.maximum(np.maximum(q[0], q[1]), q[2]), 0) - r


def cylinder(p, c, r, y0, y1, r1=None):
    r1 = r if r1 is None else r1
    t = np.clip((p[1]-y0) / (y1-y0), 0, 1)
    d = length(p[0]-c[0], p[2]-c[1]) - (r + (r1-r)*t)
    return np.maximum(d * .95, np.maximum(y0-p[1], p[1]-y1))


def gable(p, lo, hi, base, top, axis=0):
    """Roof whose ridge runs along x (axis 0) or z (axis 2)."""
    o = 2 if axis == 0 else 0
    mid = (lo[o]+hi[o]) / 2; half = (hi[o]-lo[o]) / 2; h = top - base
    n = np.hypot(h, half)
    slope = (np.abs(p[o]-mid) * h + (p[1]-top) * half) / n
    return np.maximum(np.maximum(slope, base - p[1]), np.maximum(lo[axis]-p[axis], p[axis]-hi[axis]))


def hip(p, lo, hi, base, top, inset):
    """Roof sloping on all four sides up to a flat ridge, as (x, z) boxes."""
    t = (p[1]-base) / (top-base) * inset
    k = (top-base) / np.hypot(top-base, inset)
    return np.maximum(np.maximum(np.maximum(lo[0]+t-p[0], p[0]-hi[0]+t), np.maximum(lo[1]+t-p[2], p[2]-hi[1]+t)) * k,
                      np.maximum(base-p[1], p[1]-top))


def render(scene, w, h, ox=0, oy=0, height=80, ground=True, light=LIGHT):
    """scene(p) -> (distance, material). Returns per pixel: material (-1 ground), shade 0..1, coverage, ground shadow."""
    W, H = w*SS, h*SS
    sx = (np.arange(W)+.5)/SS + ox; sy = (np.arange(H)+.5)/SS + oy
    X, S = np.meshgrid(sx, sy)
    y = np.full(X.shape, float(height)); alive = np.ones(X.shape, bool); hit = np.zeros(X.shape, bool)
    for _ in range(150):
        d, _m = scene((X, y, S+y))
        now = alive & (d < .06); hit |= now; alive &= ~now
        y = np.where(alive, y - np.maximum(d, .04)/1.42, y)
        alive &= y > 0
        if not alive.any(): break
    y = np.maximum(y, 0); P = (X, y, S+y)
    e = .12
    n = [scene(tuple(P[j] + (e if i == j else 0) for j in range(3)))[0] - scene(tuple(P[j] - (e if i == j else 0) for j in range(3)))[0] for i in range(3)]
    L = length(*n) + 1e-9; n = [v/L for v in n]
    n = [np.where(hit, v, g) for v, g in zip(n, (0, 1, 0))]
    mat = np.where(hit, scene(P)[1], -1)
    t = np.full(X.shape, .8); sh = np.ones(X.shape)
    for _ in range(40):
        d, _m = scene(tuple(P[i] + n[i]*.25 + light[i]*t for i in range(3)))
        sh = np.minimum(sh, np.clip(7*d/t, 0, 1)); t += np.clip(d, .4, 4)
    ao = np.zeros(X.shape)
    for k in (1.5, 3.5, 6):
        ao += (k - np.clip(scene(tuple(P[i] + n[i]*k for i in range(3)))[0], 0, k)) / k / 3
    dif = np.clip(sum(n[i]*light[i] for i in range(3)), 0, 1)
    shade = (.30 + .20*np.clip(n[1], 0, 1) + .12*np.clip(n[2], 0, 1) + .52*dif*(.25+.75*sh)) * (1-.55*ao)
    # reduce to pixels: material by vote, shade averaged over the samples of that material
    def blocks(a): return a.reshape(h, SS, w, SS).transpose(0, 2, 1, 3).reshape(h, w, SS*SS)
    M, C, G = blocks(mat), blocks(shade), blocks(np.where(hit, 1., sh))
    cov = (M >= 0).mean(2); out = np.full((h, w), -1); val = np.zeros((h, w))
    best = np.zeros((h, w))
    for m in np.unique(M[M >= 0]):
        c = (M == m).sum(2); b = c > best
        out[b] = m; val[b] = ((C*(M == m)).sum(2)/np.maximum(c, 1))[b]; best = np.maximum(best, c)
    out[cov < .5] = -1
    return out, val, cov, 1-G.mean(2)


def ramp(mat, shade, ramps, lo=.18, hi=.98):
    """ramps[m] = palette indices, dark to light. Returns an index image, 0 where there is nothing."""
    out = np.zeros(mat.shape, int)
    for m, r in ramps.items():
        k = np.clip(((shade-lo)/(hi-lo)*len(r)).astype(int), 0, len(r)-1)
        out = np.where(mat == m, np.array(r)[k], out)
    return out


def outline(img, idx):
    """Darkens the pixels of the shape that touch the outside, on the lower and side edges."""
    a = np.pad(img > 0, 1); o = img.copy()
    edge = (img > 0) & (~a[1:-1, :-2] | ~a[1:-1, 2:] | ~a[2:, 1:-1])
    o[edge] = idx
    return o


def noise(p, f, seed=0):
    return (np.sin(p[0]*f+seed)*np.sin(p[1]*f*1.1+seed*2.1)*np.sin(p[2]*f*.93+seed*.7))
