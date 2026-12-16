#!/usr/bin/env python3
"""LOAF BREAKER (9 Dec 2026, FLEXOR: "une wavetable de distorsion"; then "dans la Wavetable ... tous les types de disto
qu'il y a déjà dans Disto Plus ... remplacer complètement cet endroit"; "plusieurs [tables] sélectionnables qui soient
pertinentes"): DISTO's shaper, app/dsp/kick_wt.h. Four tables of nine curves each (KICK_WT_TABLES x KICK_WT_CURVES), the
first, CLASSIC, D+'s nine types in their order (a saved D+ TYPE n is CLASSIC's curve n), as 16-bit values of KICK_WT_ONE.

A curve is read one of two ways (KICK_WT_PER, a bit a curve):
- periodic (the folders): over one period of the drive's input h, h = 4q - 1 for q in 0 .. 1 (KICK_WT_N points, the
  last the first again): a fold goes on folding however hard it is driven;
- saturating: over s = h / (1 + |h|) in -1 .. 1 (KICK_WT_N points): fine near 0, the far ends flat.
KICK_WT_DC: the curves whose offset DISTO takes off (one side pushed harder than the other).
KICK_WT_LEG: each curve's nearest D+ TYPE, written for an older firmware (and the VST until it follows).
KICK_WT itself holds FAT, FOLD and DIGITAL only (16 Dec 2026, for room: 2,322 B): CLASSIC is worked out by kick.c's
wt_cls as D+ always did, never read from a table, so curve c (9 and on) is KICK_WT's row c - KICK_WT_CURVES.
python3 tools/make_wavetable.py > app/dsp/kick_wt.h"""
import math

N, ONE = 129, 16000


def soft(x):
    return x / (1.0 + abs(x))


def clip(x):
    return max(-1.0, min(1.0, x))


def frac(x):
    return x - math.floor(x)


def fold(h):
    return 1.0 - 4.0 * abs(frac(h * 0.25 + 0.25) - 0.5)


def trunc(x):
    return float(int(x))


# (name, periodic, dc, legacy D+ TYPE, f(h))
TABLES = [
    ("CLASSIC", [                        # D+'s own nine, as kick.c had them (0.255)
        ("FOLD", 1, 0, 0, fold),
        ("CLIP", 0, 0, 1, clip),
        ("CRUSH", 1, 0, 2, lambda h: trunc(fold(h) * 4.0) * 0.25),
        ("RECT", 0, 1, 3, lambda h: 2.0 * abs(soft(h))),
        ("TUBE", 0, 1, 4, lambda h: soft(h * 1.8) if h > 0 else 0.6 * soft(h * 0.7)),
        ("HALF", 0, 1, 5, lambda h: 2.0 * soft(h * 1.5) if h > 0 else 0.0),
        ("SINE", 1, 0, 6, lambda h: math.sin(2 * math.pi * h * 0.25)),
        ("WRAP", 1, 0, 7, lambda h: 2.0 * frac(h * 0.5 + 0.5) - 1.0),
        ("FUZZ", 0, 0, 8, lambda h: soft(h * 6.0) * 1.15),
    ]),
    ("FAT", [                            # saturations, round to square: thick mids that stay with the sub
        ("SOFT", 0, 0, 1, lambda h: math.tanh(h)),
        ("TAPE", 0, 1, 4, lambda h: math.tanh(h + 0.25 * math.tanh(h) ** 2)),
        ("WARM", 0, 1, 4, lambda h: (math.tanh(h) + 0.55 * math.tanh(h) ** 2) / 1.2),
        ("THICK", 0, 0, 1, lambda h: 1.5 * clip(h) - 0.5 * clip(h) ** 3),
        ("DIODE", 0, 1, 5, lambda h: math.tanh(2.2 * h) if h > 0 else 0.35 * math.tanh(0.8 * h)),
        ("HARD", 0, 0, 1, lambda h: clip(h * 1.5)),
        ("BUZZ", 0, 0, 8, lambda h: math.tanh(h * 4.0)),
        ("GRIND", 0, 1, 8, lambda h: math.tanh(5.0 * h + 1.2 * math.tanh(h) ** 2) * 0.95),
        ("SQUARE", 0, 0, 8, lambda h: math.tanh(h * 14.0) * 0.92),
    ]),
    ("FOLD", [                           # folders, more and more folds a period: the scream climbing
        ("SINE", 1, 0, 6, lambda h: math.sin(2 * math.pi * h * 0.25)),
        ("ROUND", 1, 0, 6, lambda h: math.sin(math.pi / 2 * fold(h))),
        ("FOLD 2", 1, 0, 6, lambda h: math.sin(math.pi * h)),
        ("FOLD 3", 1, 0, 6, lambda h: math.sin(3 * math.pi * h / 2)),
        ("TWIN", 1, 0, 0, lambda h: 0.6 * fold(h) + 0.4 * math.sin(3 * math.pi * h / 2)),
        ("SHARP", 1, 0, 0, lambda h: math.copysign(abs(fold(h)) ** 0.5, fold(h))),
        ("FOLD 5", 1, 0, 6, lambda h: math.sin(5 * math.pi * h / 2)),
        ("RIPPLE", 1, 0, 6, lambda h: 0.7 * fold(h) + 0.3 * math.sin(7 * math.pi * h / 2)),
        ("FOLD 7", 1, 0, 6, lambda h: math.sin(7 * math.pi * h / 2)),
    ]),
    ("DIGITAL", [                        # steps, octaves, gates: hard and broken
        ("STEPS", 0, 0, 2, lambda h: round(math.tanh(h) * 3.0) / 3.0),
        ("BITS", 0, 0, 2, lambda h: round(clip(h) * 2.0) / 2.0),
        ("CRUSH 8", 1, 0, 2, lambda h: trunc(fold(h) * 8.0) * 0.125),
        ("CRUSH 2", 1, 0, 2, lambda h: trunc(fold(h) * 2.0) * 0.5),
        ("OCTAVE", 1, 1, 3, lambda h: 2.0 * abs(math.sin(2 * math.pi * h * 0.25)) - 0.6),
        ("GATE", 0, 0, 1, lambda h: 0.0 if abs(h) < 0.3 else math.copysign(min(1.0, (abs(h) - 0.3) * 2.0), h)),
        ("SPIKE", 0, 0, 8, lambda h: clip(h) ** 3 * 0.4 + math.tanh(h * 3.0) * 0.6),
        ("GLITCH", 1, 0, 2, lambda h: trunc(math.sin(5 * math.pi * h / 2) * 3.0) / 3.0),
        ("PULSE", 1, 0, 8, lambda h: 0.0 if abs(math.sin(3 * math.pi * h / 2)) < 0.2 else
            math.copysign(0.85, math.sin(3 * math.pi * h / 2))),
    ]),
]


def row(per, f):
    v = []
    for j in range(N):
        if per:
            h = 4.0 * j / (N - 1) - 1.0
        else:
            s = 2.0 * j / (N - 1) - 1.0
            h = s / (1.0 - abs(s)) if abs(s) < 1.0 else math.copysign(1e4, s)
        z = f(h)
        v.append(int(round(z * ONE)))
    if per:                              # (the period closes on itself)
        v[N - 1] = v[0]
    assert max(abs(x) for x in v) < 32768
    return v


per = dc = 0
leg, names, rows = [], [], []
k = 0
for tn, curves in TABLES:
    assert len(curves) == 9
    for n, p, d, lg, f in curves:
        per |= p << k
        dc |= d << k
        leg.append(lg)
        names.append(n)
        rows.append((tn, n, row(p, f)))
        k += 1
print("/* SPDX-License-Identifier: MPL-2.0 */")
print("/* LOAF BREAKER: DISTO's shaper, the wavetables, made by tools/make_wavetable.py (never edit it by hand): " +
      ", ".join(t[0] for t in TABLES) + ",")
print(" * nine curves each, KICK_WT_N points, as values of KICK_WT_ONE (the tool says how a curve is read) */")
print("#pragma once")
print("#include <stdint.h>")
print("#define KICK_WT_N %du" % N)
print("#define KICK_WT_ONE %d.0f" % ONE)
print('#include "../lb_custom.h"      /* (LB_CUSTOM: the CUSTOM keeps CLASSIC alone, the first nine curves) */')
print("#if LB_CUSTOM")
print("#define KICK_WT_TABLES 1u")
print("#define KICK_WT_LEGS {%s}" % ", ".join(str(x) for x in leg[:9]))
print('#define KICK_WT_TNAMES {"%s"}' % TABLES[0][0])
print("#define KICK_WT_NAMES {%s}" % ", ".join('"%s"' % n for n in names[:9]))
print("#else")
print("#define KICK_WT_TABLES %du" % len(TABLES))
print("#define KICK_WT_LEGS {%s}" % ", ".join(str(x) for x in leg))
print("#define KICK_WT_TNAMES {%s}" % ", ".join('"%s"' % t[0] for t in TABLES))
print("#define KICK_WT_NAMES {%s}" % ", ".join('"%s"' % n for n in names))
print("#endif")
print("#define KICK_WT_CURVES 9u")
print("#ifndef KICK_WT_NAMES_ONLY      /* (the UI: the names and counts alone, the curves through kick_wt_at) */")
print("static const uint8_t KICK_WT_PERB[%d] = {%s};" % (k, ", ".join(str(per >> i & 1) for i in range(k))))
print("static const uint8_t KICK_WT_DCB[%d] = {%s};" % (k, ", ".join(str(dc >> i & 1) for i in range(k))))
# (16 Dec 2026, for room) CLASSIC's nine are never read from the table (kick.c wt_cls works them out as D+ always did):
# the table holds the others, curve c (9 and on) its row c - KICK_WT_CURVES; the CUSTOM (CLASSIC alone) none
print("#if !LB_CUSTOM      /* (CLASSIC's nine are kick.c's wt_cls: curve c, from 9 on, is row c - KICK_WT_CURVES) */")
print("static const int16_t KICK_WT[(KICK_WT_TABLES - 1u) * KICK_WT_CURVES][KICK_WT_N] = {")
for i, (tn, n, v) in enumerate(rows):
    if i < 9:
        continue
    print("    {  /* %s %s */" % (tn, n))
    for j in range(0, N, 16):
        print("        " + ", ".join(str(x) for x in v[j:j + 16]) + ",")
    print("    },")
print("};")
print("#endif")
print("#endif")
