#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""ROCKET HITECH's start-up picture in colour (24 Dec 2026): the FM1 Rocket logo (art/rocket_logo.png, the site's) over
ROCKET HITECH from row 164 (screen.c's SPLASH_LOGO_ROW, the start screen draws those rows again). 16 colours, ordered
dark to light (the splash's range coder predicts a pixel from its neighbours), black first; grey_draw takes any
SPLASH_PAL, so the greys become colours.

  tools/make_rocket_logo_splash.py            # -> art/rocket_splash.png (the preview) and app/splash_data.h
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import make_egg  # noqa: E402

FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf'
W, H, S = 240, 228, 4
im = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 255))
logo = Image.open(os.path.join(ROOT, 'art', 'rocket_logo.png')).convert('RGBA')
box = logo.split()[3].point(lambda v: 255 if v > 40 else 0).getbbox()
logo = logo.crop(box)
k = min(200 * S / logo.width, 150 * S / logo.height)
logo = logo.resize((round(logo.width * k), round(logo.height * k)), Image.LANCZOS)
im.alpha_composite(logo, ((W * S - logo.width) // 2, 6 * S + (150 * S - logo.height) // 2))
d = ImageDraw.Draw(im)
for text, y0, fill in (('ROCKET', 164, (255, 255, 255, 255)), ('HITECH', 196, (200, 200, 200, 255))):
    f = ImageFont.truetype(FONT, 33 * S)
    bb = d.textbbox((0, 0), text, font=f)
    d.text(((W * S - (bb[2] - bb[0])) // 2 - bb[0], y0 * S - bb[1]), text, font=f, fill=fill)
im = im.resize((W, H), Image.LANCZOS).convert('RGB')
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
hdr = make_egg.ac_header('SPLASH', 'rocket_logo.png', W, H, 16, pal565, data)[0]
open(os.path.join(ROOT, 'app', 'splash_data.h'), 'w').write(hdr)
prev = Image.new('RGB', (W, H))
prev.putdata([cols[rank[px[x, y]]] for y in range(H) for x in range(W)])
prev.save(os.path.join(ROOT, 'art', 'rocket_splash.png'))
print('app/splash_data.h:', os.path.getsize(os.path.join(ROOT, 'app', 'splash_data.h')), 'B of header;',
      'colours', cols)
