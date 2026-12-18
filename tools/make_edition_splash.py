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
from PIL import Image, ImageDraw
import numpy as np
from scipy import ndimage
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SRC = Image.open(os.path.join(ROOT, 'art', 'loaf_breaker.webp')).convert('RGBA')
W, H = SRC.size
LT = 893           # the lettering's first row (the face ends at 886)

def piece(poly, erase=(), outline=()):
    """the source inside poly (x,y list), cropped to its box; erase: polygons made transparent"""
    m = Image.new('L', SRC.size, 0)
    d = ImageDraw.Draw(m)
    d.polygon(poly, fill=255)
    for e in erase:
        d.polygon(e, fill=0)
    a = np.array(SRC)
    mm = np.array(m) > 0
    om = Image.new('L', SRC.size, 0)
    od = ImageDraw.Draw(om)
    for e in list(erase) + list(outline):
        od.polygon(e, fill=255)
    cut = (a[..., 3] > 40) & ~mm & (np.array(om) > 0)   # what the mask took off the letters
    near = np.zeros_like(cut)
    for dy in range(-4, 5):                  # (the letters' pixels within 4 px of a cut: a new outline)
        for dx in range(-4, 5):
            if dx * dx + dy * dy <= 16:
                near |= np.roll(np.roll(cut, dy, 0), dx, 1)
    edge = near & mm & (a[..., 3] > 40)
    a[edge, 0:3] = (a[edge, 0:3] * 0.12).astype(np.uint8)
    a[..., 3] = (a[..., 3].astype(int) * mm).astype(np.uint8)
    lab, n = ndimage.label(a[..., 3] > 8)     # (the letters' own bodies: slivers of the neighbours cut off at the edges out)
    if n > 1:
        sz = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
        keep = np.zeros(n + 1, bool)
        keep[1:] = sz >= sz.max() * 0.08
        a[~keep[lab], 3] = 0
    im = Image.fromarray(a)
    bb = im.getbbox()
    return im.crop((bb[0], LT, bb[2], 1195)), bb[0]

def box(x0, x1, y0=LT, y1=1195):
    return [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]

LOAF, _ = piece(box(160, 508))
BREAKER, _ = piece(box(508, 1110))
# K: from its stem's left outline to before E's stem
KP = [(845, LT), (918, LT), (918, 1195), (845, 1195)]
K, _ = piece(KP)
KER, _ = piece([(845, LT), (1110, LT), (1110, 1195), (845, 1195)])
BREAK, _ = piece([(508, LT), (918, LT), (918, 1195), (508, 1195)])
# I: K's stem alone (its arms and leg cut away right of the stem)
I, _ = piece([(845, LT), (896, LT), (896, 962), (887, 975), (887, 1140), (900, 1195), (845, 1195)],
             outline=[[(887, 960), (918, 960), (918, 1195), (887, 1195)]])
# C: E without its middle arm
C, _ = piece([(918, LT), (996, LT), (996, 990), (1004, 1000), (1004, 1195), (918, 1195)], erase=[[(955, 1015), (962, 1009), (1004, 1009), (1004, 1046), (972, 1046), (958, 1055), (955, 1047)]])

def line(parts, gaps):
    w = sum(p.width for p in parts) + sum(gaps)
    im = Image.new('RGBA', (w, parts[0].height), (0, 0, 0, 0))
    x = 0
    for i, p in enumerate(parts):
        im.alpha_composite(p, (x, 0))
        x += p.width + (gaps[i] if i < len(gaps) else 0)
    return im

def full(lines, gaps, out):
    face = SRC.crop((0, 0, W, 887))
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

full([line([LOAF, K, I, C, KER], [34, 3, 6, -4])], [6], os.path.join(ROOT, 'art', 'loaf_kicker.webp'))
LB = piece(box(160, 1110))[0]
full([scaled(LB, 0.70), scaled(BREAK, 0.56)], [4, -6], os.path.join(ROOT, 'art', 'loaf_breaker_break.webp'))
