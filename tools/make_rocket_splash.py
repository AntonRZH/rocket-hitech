#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""ROCKET HITECH's start-up picture: art/rocket_hitech.png (240 x 228, greys): an eight-pointed star of two squares
over four straight kicks drawn as a scope trace, and ROCKET HITECH under it from row 164 (screen.c's SPLASH_LOGO_ROW).

  tools/make_rocket_splash.py
  tools/make_egg.py art/rocket_hitech.png app/splash_data.h --name SPLASH --fit 240x228 --smooth --ac
"""
import math
import os
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf'
S = 4                                               # drawn four times as large, then taken down
W, H = 240 * S, 228 * S
im = Image.new('L', (W, H), 0)
d = ImageDraw.Draw(im)
cx, cy, R = 120 * S, 80 * S, 70 * S


def star(r, rot):
    pts = []
    for sq in range(2):
        a0 = rot + sq * math.pi / 4
        pts.append([(cx + r * math.cos(a0 + k * math.pi / 2), cy - r * math.sin(a0 + k * math.pi / 2)) for k in range(4)])
    return pts


for r, w, g in ((R, 5 * S, 255), (R * 0.78, 2 * S, 150), (R * 0.56, 2 * S, 90)):
    for sq in star(r, math.pi / 2):
        d.line(sq + [sq[0]], fill=g, width=w, joint='curve')
# four straight kicks as a scope trace across the middle: a thump each, decaying
pts = []
for x in range(0, W):
    u = x / W * 4.0
    t = u - math.floor(u)
    y = math.sin(2 * math.pi * (3 + 9 * math.exp(-t * 6)) * t) * math.exp(-t * 4.5) * 34 * S
    pts.append((x, cy - y))
d.line(pts, fill=230, width=3 * S)
d.ellipse((cx - 9 * S, cy - 9 * S, cx + 9 * S, cy + 9 * S), fill=255)
# the lettering
for text, y0, size in (('ROCKET', 164, 33), ('HITECH', 196, 33)):
    f = ImageFont.truetype(FONT, size * S)
    bb = d.textbbox((0, 0), text, font=f)
    tw, th = bb[2] - bb[0], bb[3] - bb[1]
    x = (W - tw) // 2 - bb[0]
    y = y0 * S - bb[1]
    for dx in range(-3 * S, 3 * S + 1, S):            # a dark outline round it, then the letters
        for dy in range(-3 * S, 3 * S + 1, S):
            d.text((x + dx, y + dy), text, font=f, fill=0)
    d.text((x, y), text, font=f, fill=255 if text == 'ROCKET' else 200)
im = im.resize((240, 228), Image.LANCZOS)
os.makedirs(os.path.join(ROOT, 'art'), exist_ok=True)
im.convert('RGBA').save(os.path.join(ROOT, 'art', 'rocket_hitech.png'))
print('art/rocket_hitech.png')
