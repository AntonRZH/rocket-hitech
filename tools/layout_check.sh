#!/bin/sh
# The framing check (15 Dec 2026, FLEXOR: "que ce soit quelque chose que tu vérifies systématiquement pour que tout soit
# bien cadré"): every scenario of loaf.yml run with LOAF_LAYOUT (app/ui/common.c lc_check), each text looked at in the
# strip it went out in. Prints what's left once tests/layout_ok.txt's accepted lines are taken out (its lines: KIND
# "TEXT", KIND "TEXT" x,y, or KIND @function: what a drawing function does on purpose, a label over a picture). Exit 1
# if anything's left. ./build.sh --host first.
# Usage: tools/layout_check.sh [OUTDIR]   (OUTDIR: each scenario's own list; default app/build/layout)
set -u
cd "$(dirname "$0")/.."
H=app/build/host/loaf-breaker_host
OUT=${1:-app/build/layout}
rm -rf "$OUT"; mkdir -p "$OUT/shots"
SC=${LC_SC:-$(sed -n 's/.*for sc in \(.*\); do .*/\1/p' .github/workflows/loaf.yml | head -1)}   # (LC_SC: these scenarios
                                         # alone, an edition's: LC_SC=kicker)
SC=$(echo "$SC" | tr " " "\n" | grep -vx "loafrain\|sfxset" | tr "\n" " ")
run() { LOAF_LAYOUT_CROPS="${CROPS:-}" LOAF_LAYOUT="$OUT/$1.txt" "$H" "tests/scenarios/$1.txt" "$OUT/shots" >/dev/null 2>&1; }
for sc in $SC; do run "$sc" & while [ "$(jobs -p | wc -l)" -ge "${JOBS:-8}" ]; do sleep 0.2; done; done
wait
python3 - "$OUT" <<'PY'
import sys, os, re, collections, subprocess
out = sys.argv[1]
H = 'app/build/host/loaf-breaker_host'
ok = []                                  # (kind, text or None, xy or None, function or None)
if os.path.exists('tests/layout_ok.txt'):
    for l in open('tests/layout_ok.txt'):
        l = l.split('#')[0].strip()
        m = re.match(r'(\w+)\s+@(\S+)$', l)
        if m:
            ok.append((m.group(1), None, None, m.group(2)))
            continue
        m = re.match(r'(\w+)\s+"([^"]*)"\s*(\S+)?', l)
        if m: ok.append((m.group(1), m.group(2), m.group(3), None))
recs = []
for f in sorted(os.listdir(out)):
    if not f.endswith('.txt'): continue
    for l in open(os.path.join(out, f)):
        p = l.rstrip('\n').split('\t')
        if len(p) < 5: continue
        recs.append((p[0], p[1], p[2], p[3], p[4].strip('"'), p[5] if len(p) > 5 else '', p[6] if len(p) > 6 else '', f[:-4]))
base = None
for l in subprocess.run(['nm', H], capture_output=True, text=True).stdout.splitlines():
    if l.endswith(' lc_note'): base = int(l.split()[0], 16)
ras = sorted({r[6] for r in recs if r[6]})
fn = {}
if base is not None and ras:
    q = '\n'.join(hex(base + int(r) - 1) for r in ras)
    o = subprocess.run(['addr2line', '-f', '-s', '-e', H], input=q, capture_output=True, text=True).stdout.splitlines()
    for i, r in enumerate(ras):
        fn[r] = o[2*i].split('.')[0] if 2*i < len(o) else '?'
seen = collections.OrderedDict()
for kind, page, box, dd, text, crop, ra, sc in recs:
    xy = box.split(' ')[0]
    f = fn.get(ra, '?')
    if any(k == kind and (t is None or t == text) and (w is None or w == xy) and (g is None or g == f)
           for k, t, w, g in ok): continue
    key = (kind, text, xy)
    if key not in seen: seen[key] = (page, box, dd, sc, crop, f)
for (kind, text, xy), (page, box, dd, sc, crop, f) in seen.items():
    print(f'{kind}\t{page}\t{box}\t{dd}\t"{text}"\t{sc}\t{crop}\t{f}')
print(f'{len(seen)} left', file=sys.stderr)
sys.exit(1 if seen else 0)
PY
