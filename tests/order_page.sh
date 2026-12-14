#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# The BREAKS page's order on ALGORITHM (1 Dec 2026) in Chromium against an FM-1 stand-in (tests/order_page.mjs): drag
# and drop, save, by tempo, as built. The site's pages built first (tools/site_style.py on a bare site). Needs
# Playwright with its Chromium; without it says so and passes. The firmware's side: tests/break_order.sh.
#   tests/order_page.sh
set -e
cd "$(dirname "$0")/.."
if ! node -e "require('playwright')" 2>/dev/null; then
    echo "order_page: no Playwright here, skipped"
    exit 0
fi
O=app/build/order
S="$O/site"
rm -rf "$S"
mkdir -p "$S"
cp -r app/site/img "$S/img"
python3 tools/site_style.py "$S" > /dev/null
# (14 Dec 2026: the breaks built in read from the FM-1, a CUSTOM's: a small library whose "built" marks are the site's,
# AMEN05 built in, DETEST not; the stand-in's FM-1 holds DETEST and not AMEN05)
mkdir -p "$S/breaks/lib"
python3 - "$S/breaks/lib/index.json" <<'P'
import json, sys
e = lambda i, n, b, bpm: {"id": i, "name": n, "title": "", "folder": "AMEN", "file": i + ".wav", "bpm": bpm, "bars": 2, "size": 30000, "built": b}
json.dump([e("a10", "AMEN10 135", True, 135.0), e("a05", "AMEN05 158", True, 158.0), e("det", "DETEST 175", False, 175.0),
           e("foc", "FOCUZ 175", True, 175.0), e("oth", "OTHER 160", False, 160.0)], open(sys.argv[1], "w"))
P
timeout -k 5 120 node tests/order_page.mjs "$S" "$O"
