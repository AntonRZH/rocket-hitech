#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
# The CUSTOM's one commit on perso/custom (CLAUDE.md, CUSTOM): lb_custom.h's LB_CUSTOM 1 and the switches named (the
# functions FLEXOR put back, e.g. SPLASH SFX), breaks/breaks.txt's * marks to breaks/CUSTOM.txt's list. Never on dev.
#   python3 tools/custom_commit.py SPLASH SFX
# (16 Dec 2026, FLEXOR: two FM-1s, two CUSTOMs, their breaks alone differ): BLACK (the default, breaks/CUSTOM.txt, on
# perso/custom-black) or ORANGE (breaks/CUSTOM_ORANGE.txt, on perso/custom-orange) among the words.
#   python3 tools/custom_commit.py ORANGE SPLASH SFX VINYL
import re, sys
keep = [a for a in sys.argv[1:] if a not in ('BLACK', 'ORANGE')]   # e.g. SPLASH SFX
LIST = 'breaks/CUSTOM_ORANGE.txt' if 'ORANGE' in sys.argv[1:] else 'breaks/CUSTOM.txt'
s = open('app/lb_custom.h').read()
s = s.replace('#define LB_CUSTOM 0', '#define LB_CUSTOM 1', 1)
for k in keep:
    s, n = re.subn(r'#define LB_CUSTOM_%s 0' % k, '#define LB_CUSTOM_%s 1' % k, s)
    assert n == 1, k
open('app/lb_custom.h', 'w').write(s)
want = [l.strip() for l in open(LIST) if l.strip() and not l.startswith('#')]
out, seen = [], set()
for l in open('breaks/breaks.txt'):
    m = re.match(r'^([*-])(=?)(\s+)(\S+)', l)
    if m:
        on = m.group(4) in want
        if on: seen.add(m.group(4))
        l = ('*' if on else '-') + l[1:]
    out.append(l)
assert want and seen == set(want), set(want) - seen
open('breaks/breaks.txt', 'w').write(''.join(out))
