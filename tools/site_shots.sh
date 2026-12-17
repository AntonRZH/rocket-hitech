#!/bin/sh
# LOAF BREAKER: the manual's and the site's screenshots, from the host simulator's scenarios (and the update loader's
# preview), copied into app/docs/img under the names the manual uses. Run after ./build.sh --host:
#   sh tools/site_shots.sh
set -e
cd "$(dirname "$0")/.."
H=app/build/host/loaf-breaker_host
OUT=app/build/scenarios
IMG=app/docs/img
[ -x "$H" ] || { echo "site_shots: build the host first (./build.sh --host)"; exit 1; }
mkdir -p "$OUT"
for sc in tests/scenarios/*.txt; do      # (all of them: the pictures come from many; one failing is no matter here)
    "$H" "$sc" "$OUT" >/dev/null 2>&1 || true
done
L=app/build/ldr_shots
mkdir -p "$L"
cc -std=c99 -I tests/loader/src -I tests/loader/boards/fm1 -I app/loader tests/loader/src/preview.c -o "$L/ldr_preview"
(cd "$L" && ./ldr_preview)
python3 - "$OUT" "$IMG" "$L" <<'PY'
import sys
from pathlib import Path
from PIL import Image
out, img, ldr = map(Path, sys.argv[1:4])
MAP = {  # the manual's name: the scenario's shot (7 Dec 2026: the manual remade, its pictures named by section)
    "boot": "u0_splash", "start": "u3_intro_full", "tutorial": "tu_1", "selhelp": "site_selhelp",
    "home-perform": "site_cdj", "home-slices": "home_slices", "home-split": "split_page", "home-chaos": "chaos_page",
    "home-chaosplus": "chaosplus", "home-shred": "brkcore", "brkseq": "poly", "brkseq-fx": "poly_fx",
    "brkseq-beginner": "home_beginner", "key-held": "site_held", "key-fx": "x_key_fx",
    "blackkeys": "a_blackkeys", "pad-roll": "p_roll8", "pad-vinyl": "p_stop", "selblack": "sk_page",
    "recblack": "reclayer_recblk", "arp": "a_thru_split", "assign": "arpassign", "motion": "motion", "mset": "mset",
    "seq-bar": "sv_bar", "seq-lane": "sv_lane_kick", "seq-full": "q_seq", "seq-step": "h_step",
    "seq-stepbrk": "stepbrk", "song-build": "t_build", "song-atdrop": "dropbreak_hdr", "song-drop": "t_drop",
    "song-drops": "t_drops", "song-tracks": "t_tracks", "song-play": "t_play",
    "kick-attack": "km_big", "kick-preset": "km_preset", "kick-tail": "kl_tail", "kick-stack": "kl_stack",
    "kick-harm": "kickpost_harm", "kick-wreck": "wreck", "kick-xsub": "subsplit", "kick-preeq": "kickpost_pre",
    "kick-eq": "kickpost_eq", "kick-knobs": "kn_knobs", "kick-cpu": "kick_cpu", "kick-level": "kick_level_match", "kick-beginner": "nv_kick",
    "drum-snare": "d_big_snare", "drum-preset": "d_big_snare_preset", "drum-make": "snl_make", "drum-hatlab": "hl_metal",
    "mix-levels": "x_levels", "mix-master": "m_maxout", "mix-filters": "filters", "mix-brkmix": "breakmix",
    "mix-cross": "cross", "fx-chain": "n_fx", "fx-mbcomp": "c_multiband",
    "sys-midi": "m_global", "sys-setup": "setup_mode", "sys-screenfx": "fx_page", "sys-reset": "rs_reset",
}
miss = []
for dst, src in MAP.items():
    p = out / (src + ".png")
    if p.exists():
        Image.open(p).convert("RGB").save(img / (dst + ".png"), optimize=True)
    else:
        miss.append(src)
Image.open(ldr / "ldr_50.ppm").convert("RGB").save(img / "screen-updating.png", optimize=True)
print(f"site_shots: {len(MAP) + 1 - len(miss)} pictures in {img}" + (f"; missing: {' '.join(miss)}" if miss else ""))
if miss:
    sys.exit(1)
PY
