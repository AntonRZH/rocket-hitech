#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""ROCKET HITECH's start-up picture (27 Dec 2026): the Ukrainian embroidery of the ROCKET firmwares (an eight-pointed star,
a chain of rhombi, a border of triangles, in cross-stitches of 6 x 6 pixels; the same as ROCKET TIGER's tools/ornament.py)
and no name, in red, yellow, blue and gold. 240 x 228 (the splash's size: rows 6 .. 233 of the 240-pixel embroidery),
16 colours ordered dark to light, black first, as make_rocket_logo_splash.py wrote them.

  tools/make_ornament_splash.py            # -> art/ornament_splash.png (the preview) and app/splash_data.h
"""
import os
import sys
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import make_egg  # noqa: E402

CELL, N, TURN, WHITE, GOLD = 6, 40, 14, 14, 15


def stitch(U, V):
    l1, ch = U + V, max(U, V)
    big = ch <= 7 or l1 <= 10
    inner = ch <= 5 or l1 <= 7
    if big and not inner:
        return WHITE, 1
    if l1 <= 1:
        return GOLD, 1
    if inner:
        if l1 == 3 or (l1 == 5 and U != V):
            return GOLD, 1
        return (2, 1) if (U + V) % 2 == 0 and ch >= 4 else (0, 0)
    if ch >= 18:
        k = (U if V >= 18 else V) % 6
        depth = (V if V >= 18 else U) - 18
        return (11 + (min(U, V) // 6) % 3, 1) if depth <= 2 - abs(k - 3) + 1 and depth >= 0 else (0, 0)
    if ch == 17:
        return (0, 0)
    d = (U + V) % 6, (abs(U - V)) % 6
    if d[0] == 0 or d[1] == 0:
        return (3 + ch // 3) % TURN, 1
    if d[0] == 3 and d[1] == 3:
        return (6 + l1 // 4) % TURN, 1
    return (0, 0)


UA = [(225, 30, 40), (255, 205, 0), (40, 110, 255)]
W, H, TOP = 240, 228, 6
im = Image.new('RGB', (240, 240))
for cy in range(N):
    for cx in range(N):
        U, V = int(abs(cx - 19.5)), int(abs(cy - 19.5))
        band, on = stitch(U, V)
        if not on:
            continue
        c = (255, 255, 255) if band == WHITE else (255, 185, 40) if band == GOLD else UA[band % 3]
        for py in range(CELL):
            for px in range(CELL):
                a, b = abs(px - py), abs(px + py - (CELL - 1))
                lv = 15 if min(a, b) == 0 else 9 if min(a, b) == 1 else 0
                if px in (0, CELL - 1) or py in (0, CELL - 1):
                    lv = min(lv, 6)
                if lv:
                    im.putpixel((cx * CELL + px, cy * CELL + py), tuple(x * lv // 15 for x in c))
im = im.crop((0, TOP, W, TOP + H))
q = im.quantize(colors=16, method=Image.Quantize.FASTOCTREE, kmeans=8, dither=Image.Dither.NONE)
pal = q.getpalette()[:48]
cols = [tuple(pal[i * 3:i * 3 + 3]) for i in range(16)]
order = sorted(range(16), key=lambda i: (0.299 * cols[i][0] + 0.587 * cols[i][1] + 0.114 * cols[i][2], i))
rank = {o: r for r, o in enumerate(order)}
cols = [cols[o] for o in order]
cols[0] = (0, 0, 0) if sum(cols[0]) < 60 else cols[0]
px = q.load()
data = bytearray()
for y in range(H):
    x = 0
    while x < W:
        c, r = rank[px[x, y]], 1
        while x + r < W and rank[px[x + r, y]] == c and r < 16:
            r += 1
        data.append((r - 1) << 4 | c)
        x += r
pal565 = ", ".join(f"0x{((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3):04X}u" for r, g, b in cols)
hdr = make_egg.ac_header('SPLASH', 'the ROCKET embroidery', W, H, 16, pal565, data)[0]
open(os.path.join(ROOT, 'app', 'splash_data.h'), 'w').write(hdr)
prev = Image.new('RGB', (W, H))
prev.putdata([cols[rank[px[x, y]]] for y in range(H) for x in range(W)])
prev.save(os.path.join(ROOT, 'art', 'ornament_splash.png'))
print('app/splash_data.h:', os.path.getsize(os.path.join(ROOT, 'app', 'splash_data.h')), 'B')
