#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""The editions' start-up pictures (18 Dec 2026, FLEXOR: "refais l'image ... fais un LOAF KICKER pour l'image d'accueil,
le press play"): art/loaf_breaker.webp's face and lettering, its letters cut and put together again.

  tools/make_edition_splash.py        # -> art/loaf_kicker.webp, art/loaf_breaker_break.webp
  tools/make_egg.py art/loaf_kicker.webp app/splash_kicker.h --name SPLASH --trim --fit 240x228 --smooth --ac
  tools/make_egg.py art/loaf_breaker_break.webp app/splash_break.h --name SPLASH --trim --fit 240x228 --smooth --ac

LOAF KICKER: LOAF, then K I C K E R from BREAKER's K E R (the I K's stem, its arms cut; the C E without its middle
arm; each cut given back a dark outline). LOAF BREAKER BREAK: LOAF BREAKER, BREAK under it (BREAKER's first five).
The script prints where the lettering begins in the 240 x 228 picture: screen.c's SPLASH_LOGO_ROW (the start screen
draws those rows at y 116, 74 at most). Needs Pillow and numpy.
"""
import os
from PIL import Image, ImageDraw, ImageFilter
import numpy as np
from scipy import ndimage
from scipy.spatial import cKDTree
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SRC = Image.open(os.path.join(ROOT, 'art', 'loaf_breaker.webp')).convert('RGBA')
W, H = SRC.size
LT = 893           # the lettering's first row (the face ends at 886)

# each letter's own pixels: its light fill (separate from the others' inside their black outlines) seeds it, and every
# pixel of the lettering (outlines, spikes, halftone) goes to the nearest seed: no straight cut through a spike
_a = np.array(SRC)
_L = _a[..., 0] * .3 + _a[..., 1] * .59 + _a[..., 2] * .11
_band = np.zeros(_a.shape[:2], bool)
_band[LT:1196] = True
_lab, _n = ndimage.label((_L > 55) & (_a[..., 3] > 200) & _band)
_NAMES = ['LOAF', 'B', 'R1', 'E1', 'A', 'K', 'E2', 'R2']
_EDGE = [505, 608, 690, 773, 848, 918, 1005, 1e9]      # (a fill's centre x: the letter it is)
_seed = np.zeros(_a.shape[:2], np.int8)
for i, sl in enumerate(ndimage.find_objects(_lab)):
    m = _lab[sl] == i + 1
    if m.sum() < 300:
        continue
    cx = sl[1].start + np.nonzero(m)[1].mean()
    _seed[sl][m] = 1 + next(j for j, e in enumerate(_EDGE) if cx < e)
# the darker fill at the letters' feet (under 55) joins its letter's seed when it touches only that letter's
_lab2, _ = ndimage.label((_L > 32) & (_a[..., 3] > 200) & _band)
for sl, k in zip(ndimage.find_objects(_lab2), range(1, _lab2.max() + 1)):
    m = _lab2[sl] == k
    ls = np.unique(_seed[sl][m])
    ls = ls[ls > 0]
    if len(ls) == 1:
        _seed[sl][m] = ls[0]
_ix = ndimage.distance_transform_edt(_seed == 0, return_distances=False, return_indices=True)
SEG = _seed[_ix[0], _ix[1]] * ((_a[..., 3] > 0) & _band)
# K's leg runs into E's foot (one fill, no outline between them): split along the leg's slope, K left of it
SPLIT_KE = [(895, 1126), (927, 1126), (946, 1196), (895, 1196)]
ZONE_KE = [(895, 1126), (960, 1126), (960, 1196), (895, 1196)]   # (where both get their outline back)
_m = Image.new('L', SRC.size, 0)
ImageDraw.Draw(_m).polygon(SPLIT_KE, fill=255)
_z = Image.new('L', SRC.size, 0)
ImageDraw.Draw(_z).polygon(ZONE_KE, fill=255)
_ke = np.isin(SEG, [1 + _NAMES.index('K'), 1 + _NAMES.index('E2')]) & (np.array(_z) > 0)
SEG[_ke & (np.array(_m) > 0)] = 1 + _NAMES.index('K')
SEG[_ke & (np.array(_m) == 0)] = 1 + _NAMES.index('E2')

def piece(letters, poly=None, erase=(), outline=()):
    """the letters named (their own pixels), within poly if given, cropped to their box; erase: polygons made
    transparent; erase and outline: where a cut gets a dark outline again"""
    mm = np.isin(SEG, [1 + _NAMES.index(n) for n in letters])
    m = Image.new('L', SRC.size, 255 if poly is None else 0)
    d = ImageDraw.Draw(m)
    if poly is not None:
        d.polygon(poly, fill=255)
    for e in erase:
        d.polygon(e, fill=0)
    a = _a.copy()
    whole = mm.copy()
    mm &= np.array(m) > 0
    om = Image.new('L', SRC.size, 0)
    od = ImageDraw.Draw(om)
    for e in list(erase) + list(outline):
        od.polygon(e, fill=255)
    cut = whole & ~mm & (a[..., 3] > 40) & (np.array(om) > 0)   # what the cut took off the letter
    near = ndimage.binary_dilation(cut, iterations=3)
    edge = near & mm & (a[..., 3] > 40)       # (the letter's pixels within 3 px of a cut: a new outline)
    a[edge, 0:3] = (a[edge, 0:3] * 0.12).astype(np.uint8)
    a[..., 3] = (a[..., 3].astype(int) * mm).astype(np.uint8)
    lab, n = ndimage.label(a[..., 3] > 120)   # (bits left alone by a cut, a neighbour's crumbs: out)
    if n > 1:
        sz = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
        keep = np.zeros(n + 1, bool)
        keep[1:] = sz >= sz.max() * 0.08
        a[~ndimage.binary_dilation(keep[lab], iterations=2), 3] = 0
    im = Image.fromarray(a)
    bb = im.getbbox()
    return im.crop((bb[0], LT, bb[2], 1195)), bb[0]

LOAF, _ = piece(['LOAF'])
K, _ = piece(['K'], outline=[ZONE_KE])
KER, _ = piece(['K', 'E2', 'R2'])
BREAK, _ = piece(['B', 'R1', 'E1', 'A', 'K'], outline=[ZONE_KE])
# I: K's stem alone (its arms and leg cut away right of the stem)
I, _ = piece(['K'], [(800, LT), (896, LT), (896, 962), (887, 975), (887, 1140), (889, 1195), (800, 1195)],
             outline=[[(887, 960), (960, 960), (960, 1195), (887, 1195)], ZONE_KE])
# C: E without its middle arm
C, _ = piece(['E2'], outline=[ZONE_KE], erase=[[(962, 1012), (1010, 1012), (1010, 1046), (976, 1046), (964, 1057),
                            (962, 1057)]])

EYES = [(473, 377), (727, 390)]

def grit(face, seed=7, cracks=True):
    """the editions' LOAF LORD (18 Dec 2026, FLEXOR: "un air un peu agressif, sombre, gritty"): face RGBA (W x 887),
    darker and harder, frowning (a shadow slanting down to the nose over each eye), its stare harder, two cracks in
    the crust, grain and specks, a vignette"""
    rnd = np.random.default_rng(seed)
    a = np.array(face).astype(np.float32)
    al = a[..., 3] / 255.0
    L = a[..., 0] * .3 + a[..., 1] * .59 + a[..., 2] * .11
    h, w = L.shape
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    # light from below: the forehead into the dark, the cheeks and the grin lit
    lift = np.clip((yy - 110) / 300, 0, 1)
    L = L * (0.55 + 0.45 * lift)
    # angry brows: a shadow slanting down to the nose over each eye
    br = Image.new('L', (w, h), 0)
    d = ImageDraw.Draw(br)
    for (ex, ey), s in zip(EYES, (1, -1)):
        d.polygon([(ex - s * 95, ey - 95), (ex + s * 80, ey - 30), (ex + s * 85, ey - 5),
                   (ex - s * 10, ey - 38), (ex - s * 100, ey - 55)], fill=255)
    br = np.array(br.filter(ImageFilter.GaussianBlur(10))) / 255.0
    L = L * (1 - 0.85 * br)
    # the eyes: whites harder, pupils black, a pinpoint glint
    for ex, ey in EYES:
        r = np.hypot(xx - ex, (yy - ey) * 1.25)
        m = np.clip(1 - r / 70, 0, 1)
        L = L + m * np.clip(L - 110, 0, 255) * 0.9
    # hard contrast
    L = np.clip((L - 6) * 1.35, 0, 255)
    L = 255 * (L / 255) ** 0.85
    # cracks in the crust: jagged dark lines with a lit lip
    cr = Image.new('L', (w, h), 0)
    cl = Image.new('L', (w, h), 0)
    dc, dl = ImageDraw.Draw(cr), ImageDraw.Draw(cl)
    starts = [(372, 210, 0.9), (880, 230, 2.3)]
    for sx, sy, ang in (starts if cracks else []):
        x, y, A = sx, sy, ang
        n = int(rnd.integers(14, 24))
        for i in range(n):
            A += rnd.normal(0, 0.45)
            ln = rnd.uniform(6, 16)
            nx, ny = x + np.cos(A) * ln, y + np.sin(A) * ln
            wd = max(1, int(6 * (1 - i / n)) + 1)
            dc.line([(x, y), (nx, ny)], fill=255, width=wd)
            dl.line([(x + 2, y + 2), (nx + 2, ny + 2)], fill=255, width=1)
            if rnd.random() < 0.18:
                bx, by, B = x, y, A + rnd.choice([-1, 1]) * rnd.uniform(0.6, 1.1)
                for j in range(int(rnd.integers(3, 7))):
                    B += rnd.normal(0, 0.4)
                    q = (bx + np.cos(B) * 9, by + np.sin(B) * 9)
                    dc.line([(bx, by), q], fill=255, width=1)
                    bx, by = q
            x, y = nx, ny
    crk = np.array(cr.filter(ImageFilter.GaussianBlur(0.6))) / 255.0
    lip = np.array(cl.filter(ImageFilter.GaussianBlur(0.8))) / 255.0
    inside = (al > 0.9)
    L = np.where(inside, L * (1 - 0.95 * crk) + 60 * lip * (1 - crk), L)
    # grit: grain, speckle, scratches
    L = L + rnd.normal(0, 14, L.shape) * inside
    sp = rnd.random(L.shape) < 0.004
    L = np.where(sp & inside, L * 0.2, L)
    L = np.clip(L, 0, 255)
    # a vignette
    vg = np.clip(1.35 - np.hypot((xx - 615) / 430, (yy - 420) / 520), 0, 1)
    L = L * (0.6 + 0.4 * vg)
    out = np.dstack([L, L, L, a[..., 3]]).astype(np.uint8)
    return Image.fromarray(out, 'RGBA')

def shatter(face, cx=612, cy=455, seed=5):
    """LOAF BREAKER BREAK's LOAF LORD shattered (18 Dec 2026, FLEXOR: "un shattered loaf lord"): broken from a blow in
    the middle of the face into shards (Voronoi cells round it, their borders a little jagged), each flung out from it and
    turned a little, a gap between them, a lit edge and a dark one"""
    rnd = np.random.default_rng(seed)
    a = np.array(face)
    h, w = a.shape[:2]
    pts = [(cx, cy)]
    for ring, (r, n) in enumerate([(45, 4), (110, 6), (210, 8), (340, 10), (500, 12)]):
        off = rnd.uniform(0, 2 * np.pi)
        for k in range(n):
            t = off + 2 * np.pi * k / n + rnd.normal(0, 0.12)
            rr = r * rnd.uniform(0.8, 1.15)
            pts.append((cx + np.cos(t) * rr, cy + np.sin(t) * rr * 1.05))
    pts = np.array(pts)
    yy, xx = np.mgrid[0:h, 0:w]
    # jagged borders: the lookup point wobbles
    jx = ndimage.gaussian_filter(rnd.normal(0, 1, (h, w)), 3) * 12
    jy = ndimage.gaussian_filter(rnd.normal(0, 1, (h, w)), 3) * 12
    _, lab = cKDTree(pts).query(np.dstack([xx + jx, yy + jy]).reshape(-1, 2))
    lab = lab.reshape(h, w)
    out = np.zeros_like(a)
    alpha = a[..., 3] > 30
    for i, (px, py) in enumerate(pts):
        m = (lab == i) & alpha
        if m.sum() < 50:
            continue
        m = ndimage.binary_erosion(m, iterations=2)           # (the gaps between the shards)
        if not m.any():
            continue
        dx, dy = px - cx, py - cy
        d = np.hypot(dx, dy) + 1e-6
        push = 3 + 0.05 * d                                    # (flung out from the blow, the outer ones further)
        tx, ty = dx / d * push, dy / d * push
        ang = rnd.normal(0, 1.6) * min(1, d / 250)
        sh = a.copy()
        sh[~m] = 0
        # a lit edge on the side facing the light (top left), dark on the other
        edge = m & ~ndimage.binary_erosion(m, iterations=3)
        ex = ndimage.sobel(m.astype(float), 1); ey = ndimage.sobel(m.astype(float), 0)
        lit = edge & ((ex + ey) > 0)
        dark = edge & ~lit
        rgb = sh[..., :3].astype(float)
        rgb[lit] = np.minimum(255, rgb[lit] * 0.6 + 110)
        rgb[dark] *= 0.25
        sh[..., :3] = rgb.astype(np.uint8)
        im = Image.fromarray(sh)
        ys, xs = np.nonzero(m)
        ccx, ccy = xs.mean(), ys.mean()
        im = im.rotate(ang, resample=Image.BICUBIC, center=(ccx, ccy), translate=(tx, ty))
        out_im = Image.fromarray(out)
        out_im.alpha_composite(im)
        out = np.array(out_im)
    return Image.fromarray(out)


def line(parts, gaps):
    w = sum(p.width for p in parts) + sum(gaps)
    im = Image.new('RGBA', (w, parts[0].height), (0, 0, 0, 0))
    x = 0
    for i, p in enumerate(parts):
        im.alpha_composite(p, (x, 0))
        x += p.width + (gaps[i] if i < len(gaps) else 0)
    return im

def full(lines, gaps, out, broken=False):
    face = grit(SRC.crop((0, 0, W, 887)), cracks=not broken)
    if broken:
        face = shatter(face)
    h = 887 + sum(gaps) + sum(l.height for l in lines)
    im = Image.new('RGBA', (W, h), (0, 0, 0, 0))
    im.alpha_composite(face, (0, 0))
    y = 887 + gaps[0]
    tops = []
    for i, l in enumerate(lines):
        tops.append(y)
        im.alpha_composite(l, (634 - l.width // 2, y))
        y += l.height + (gaps[i + 1] if i + 1 < len(gaps) else 0)
    im.save(out, quality=92, method=6)
    a = np.array(im)[..., 3]
    ys = np.nonzero(a.max(1) > 40)[0]; xs = np.nonzero(a.max(0) > 40)[0]
    bw, bh = xs[-1] - xs[0] + 1, ys[-1] - ys[0] + 1
    k = min(240 / bw, 228 / bh)
    print(out, 'out', round(bw * k), round(bh * k), 'letters from row', [int((t - ys[0]) * k) for t in tops])

def scaled(im, f):
    return im.resize((round(im.width * f), round(im.height * f)), Image.LANCZOS)

full([line([LOAF, K, I, C, KER], [34, -2, 0, -16])], [6], os.path.join(ROOT, 'art', 'loaf_kicker.webp'))
LB = piece(_NAMES)[0]
full([scaled(LB, 0.70), scaled(BREAK, 0.56)], [4, -6], os.path.join(ROOT, 'art', 'loaf_breaker_break.webp'),
     broken=True)
