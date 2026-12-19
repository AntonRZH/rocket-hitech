#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
# The CUSTOM's one commit on perso/custom (CLAUDE.md, CUSTOM): lb_custom.h's LB_CUSTOM 1 and the switches named (the
# functions FLEXOR put back, e.g. SPLASH SFX), breaks/breaks.txt's * marks to breaks/CUSTOM.txt's list. Never on dev.
#   python3 tools/custom_commit.py SPLASH SFX
# (16 Dec 2026, FLEXOR: two FM-1s, two CUSTOMs, their breaks alone differ): BLACK (the default, breaks/CUSTOM.txt, on
# perso/custom-black) or ORANGE (breaks/CUSTOM_ORANGE.txt, on perso/custom-orange) among the words.
#   python3 tools/custom_commit.py ORANGE SPLASH SFX VINYL
import re, sys
# (18 Dec 2026, FLEXOR: his two live editions, extensions of the CUSTOM) KICKER: LOAF KICKER (LB_KICKER 1, no break
# built in, perso/kicker); BREAK: LOAF BREAKER BREAK (LB_BREAK 1, CUSTOM BLACK's breaks, perso/break).
#   python3 tools/custom_commit.py KICKER SPLASH SFX
#   python3 tools/custom_commit.py BREAK SPLASH SFX VINYL
# (19 Dec 2026) KICKER2: LOAF KICKER 2, LOAF KICKER with a new kick engine (LB_KICKER 1, LB_KICKER2 1, perso/kicker2).
#   python3 tools/custom_commit.py KICKER2 SPLASH SFX
ED = ('BLACK', 'ORANGE', 'KICKER', 'KICKER2', 'BREAK')
keep = [a for a in sys.argv[1:] if a not in ED]   # e.g. SPLASH SFX
LIST = 'breaks/CUSTOM_ORANGE.txt' if 'ORANGE' in sys.argv[1:] else 'breaks/CUSTOM.txt'
KICKER = 'KICKER' in sys.argv[1:] or 'KICKER2' in sys.argv[1:]   # (KICKER2: LOAF KICKER 2, KICKER's and its own switch)
s = open('app/lb_custom.h').read()
s = s.replace('#define LB_CUSTOM 0', '#define LB_CUSTOM 1', 1)
for e in ('KICKER', 'KICKER2', 'BREAK'):
    if e in sys.argv[1:] or (e == 'KICKER' and 'KICKER2' in sys.argv[1:]):
        s, n = re.subn(r'#define LB_%s 0' % e, '#define LB_%s 1' % e, s)
        assert n == 1, e
for k in keep:
    s, n = re.subn(r'#define LB_CUSTOM_%s 0' % k, '#define LB_CUSTOM_%s 1' % k, s)
    assert n == 1, k
open('app/lb_custom.h', 'w').write(s)
want = [] if KICKER else [l.strip() for l in open(LIST) if l.strip() and not l.startswith('#')]
out, seen = [], set()
for l in open('breaks/breaks.txt'):
    m = re.match(r'^([*-])(=?)(\s+)(\S+)', l)
    if m:
        on = m.group(4) in want
        if on: seen.add(m.group(4))
        l = ('*' if on else '-') + l[1:]
    out.append(l)
assert (want or KICKER) and seen == set(want), set(want) - seen
open('breaks/breaks.txt', 'w').write(''.join(out))
