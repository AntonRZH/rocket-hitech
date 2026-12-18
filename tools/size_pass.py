#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""LOAF BREAKER's pass over the unity unit's LLVM IR (fm1.toml ir_pass; base/tools/build.py runs it before the code is
made from the IR), 5 Dec 2026 (FLEXOR: "grapiller un peu de mémoire partout ... sans enlever les fonctionnalités"):
a UI function with big local arrays is kept out of its callers (noinline). Inlined into app_frame (48 KB, nearly the
whole UI), its arrays made app_frame's stack frame larger, and every access to app_frame's other locals a longer
instruction: out of it, the same code is smaller.

Left as they are (inlined as the optimiser likes, as fast as before): whatever the audio interrupt may run (what
app_render, the interrupt and fault handlers, the second core's job, the RAM code and any function whose address is
taken reach), the always_inline ones and the o2 units (app/dsp). SIZE_PASS_MIN (bytes, default 16: measured best, 569,624 B against 571,912 without the pass; 8: 569,944, 64:
570,596, 256: 571,600): the least of local
arrays a function needs to be kept out.

OUT_TOO (16 Dec 2026, for room): UI functions kept out of their callers as well, whatever their arrays: each one found
by building the image with it out, one at a time over every UI function the optimiser had inlined (the 261 of app/
with a body, the largest first), kept when the image got smaller with the ones before it: -1,408 B, the same code
otherwise (main loop only: never one the audio path, the second core or the RAM code reaches; never a per-pixel or
per-bit helper: ac_bit, -32 B, left inlined in the splash's decoder). A name no longer in the code does nothing; with
the code changed a lot, measure again (the image with and without each). 18 Dec 2026 (room2): the 487 the optimiser
inlined, each out alone, then the nine that shrank the image added one at a time: brk_mb_db24 .. draw_vinyl, -256 B
(brk_mb_knee_db and draw_fx left: with the others they gained nothing).

LEFT_IN (18 Dec 2026, room2): the other way round, functions with 16 B or more of local arrays left to the optimiser
(16-56 B each: their callers' frames that much bigger): each of the 158 the pass kept out let in alone, then the 29 of
app/ that shrank the image let in one at a time, kept while it shrank: -976 B (fm1-base's own, bu_step fm1_main
safe_main ota_stage_head restore_rx, never tried together; snl_turn, edx_view, co_picture, ovl_order_fix,
pad_knob_turn, poly_row_turn and wipe_step gained nothing with the others). Main loop only, as OUT_TOO.

  size_pass.py IN.ll OUT.ll [UNIT]
"""
import os
import re
import sys

ROOTS = re.compile(r"^(app_render|perc_job|cpu2_\w+|\w*_irq\w*|\w*isr\w*|\w*fault\w*)$")
DEF = re.compile(r"^define [^@]*@([\w.$]+)\(.*?(#\d+)[^{]*\{\s*$")
REF = re.compile(r"@([\w.$]+)")
CALL = re.compile(r"\bcall [^@]*?@([\w.$]+)\(")
ALLOCA = re.compile(r"= alloca \[(\d+) x (i8|i16|i32|i64|float|%[\w.]+)\]")
WIDTH = {"i8": 1, "i16": 2, "i32": 4, "i64": 8, "float": 4}
OUT_TOO = {"edx_sysex", "draw_wave", "edx_vedit", "chain_picture", "draw_help", "chain_land", "ctl_input", "edx_bank",
           "chain_poll", "fx_slice_col", "bk_more_turn", "fx_reset", "bk_more_value", "bmx_from_fx", "bch_bars_of",
           "kfx_mem_put", "seq_rows", "rst_confirm", "chaos_print", "clk_mul", "sl_kick", "kx2_at", "fxm_f",
           "brk_mb_db24", "chain_name", "apply_flush", "sv_dim", "draw_perc_big", "draw_split", "draw_vinyl"}
LEFT_IN = {"xl_turn", "klab_turn", "co_turn", "edx_rgb", "kx2_turn", "lu_turn", "ms_turn", "mutate", "wv_turn",
           "x_knob_turn", "draw_pe", "mb_knob_turn", "notes_ch_turn", "ovl_step", "slx_knob_turn", "chain_turn",
           "keq_turn", "kick_cards", "perc_cards", "co_poll", "lu_picture", "xb_turn"}


def main():
    src, dst = sys.argv[1], sys.argv[2]
    unit = sys.argv[3] if len(sys.argv) > 3 else None
    lines = open(src).read().split("\n")
    if unit is not None:                         # an o2 unit (the engine): as it is
        open(dst, "w").write("\n".join(lines))
        return
    least = int(os.environ.get("SIZE_PASS_MIN", "16"))
    groups = {}
    for ln in lines:
        m = re.match(r"^attributes (#\d+) = \{(.*)\}", ln)
        if m:
            groups[m.group(1)] = m.group(2)
    funcs, body, cur, defline = {}, {}, None, {}
    for i, ln in enumerate(lines):
        m = DEF.match(ln)
        if m:
            cur = m.group(1)
            funcs[cur] = (i, m.group(2))
            body[cur] = []
            defline[cur] = ln
            continue
        if cur is not None:
            if ln == "}":
                cur = None
            else:
                body[cur].append(ln)
    names = set(funcs)
    taken = set()                                # a function named anywhere but as a direct call's callee
    for ln in lines:
        if ln.startswith(("define ", "declare ")):
            continue
        called = set(CALL.findall(ln))
        for r in REF.findall(ln):
            if r in names and r not in called:
                taken.add(r)
    hot = {f for f in names if ROOTS.match(f) or f in taken or
           re.search(r'section "\.(ram_text|app_ram)', defline[f])}
    todo = list(hot)
    while todo:                                  # everything the audio path reaches, by any reference
        f = todo.pop()
        for ln in body.get(f, ()):
            for r in REF.findall(ln):
                if r in names and r not in hot:
                    hot.add(r)
                    todo.append(r)
    n = 0
    for f, (i, g) in funcs.items():
        attrs = groups.get(g, "")
        if f in hot or "alwaysinline" in attrs or "noinline" in attrs:
            continue
        arr = sum(int(k) * WIDTH.get(t, 4) for ln in body[f] for k, t in ALLOCA.findall(ln))
        if (arr < least or f in LEFT_IN) and f not in OUT_TOO:
            continue
        lines[i] = re.sub(r" (#\d+)([^{]*\{\s*)$", r" noinline \1\2", lines[i])
        n += 1
    open(dst, "w").write("\n".join(lines))
    print(f"  ok    size_pass: {n} UI functions with {least} B or more of local arrays, or in OUT_TOO, kept out of their "
          "callers")


if __name__ == "__main__":
    main()
