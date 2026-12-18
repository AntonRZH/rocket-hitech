#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""LOAF BREAKER: a wider endurance scenario than tools/soak.py (which stays as it is: CI's, the same output for a seed).
MINUTES of random play for a SEED, the same for a SEED: every page and its tabs, the knobs (fast spins too), white keys
alone, held and several at once, the black keys held with their knobs, SEL / REC / HOME / LFO held with the knobs and
buttons (their layers, the copies, the drops), SEL / REC locked, the black keys' layouts (ARP › BLACK's K1, its grid on
K3: FLEXOR LAYOUT, CUSTOM), BEGINNER and EXPERT (SYSTEM › SETUP K3), RESET's items (never WIPE MEMORY: K4 from the first
item, or EVERYTHING), SAVE, SEL + SAVE, breaks changed fast, the pattern and BRK SEQ wheels past their patterns (the
chains), chains of 4 / 8 made on SONG › CHAIN, MIDI notes, CCs and a clock in (with and without a Start, at any tempo),
CONTROLLER's CC, the player's breaks over SysEx (frames made by tools/cu_frames.py: --upload FILE, stopped first),
backups restored, reboots and power cuts, the jack, MASTER, USB pulled, random kicks (the host's kset), and stretches of
the CI's own scenarios (tests/scenarios/*.txt, their checks and pictures left out) spliced in from wherever the FM-1 is
(a key or button a stretch leaves down let go at its end). --sysex-fuzz adds random SysEx (the break manager, the
Studio, the kit) with random packed bytes. KICK › MORE › LEVEL (18 Dec 2026) now and then, with random numbers of
its own (the other actions the same lines for a SEED, the time they fill as before; --no-level leaves it out): its page
(the host's kick_part 48, then its measure sliced as on the FM-1 or not, the host's lu_step), TARGET, TRIM, MATCH, MATCH
ALL stopped and what stops it (PLAY, another page, another kick, SAVE) or none, or from any page the Studio's knobs
(ED_KNOB on its part: TARGET, MATCH, TRIM; MATCH ALL there refused). Every few minutes the peak is checked (no sample past full scale); at the end
the headphones in, MASTER up, RESET › EVERYTHING (SEL or REC freed first; a KIL, KILL BREAK or a drum's kill latched,
SPEAKER OFF, the faders down are no failure), then as soak.py: HOME, the levels up, playing, it must sound. The host
prints FAIL for an expectation; a sanitizer build stops at the first error. A host built with -DLB_SOAK_CHECK (app.c)
also checks every stage of the render a block at a time (SOAKCHK: a sample not finite or past 1000) and prints each
stage's largest sample at the end (SOAKSTAT).
    python3 tools/soak_wide.py --minutes 30 --seed 7 [--upload cu0.txt] [--sysex-fuzz] [--no-level] > soak.txt
    app/build/host/loaf-breaker_host soak.txt outdir"""
import argparse
import glob
import os
import random

PAGES = ["FX", "ENV", "LFO", "EDIT", "GLO", "HOME", "ARP", "SEQ"]
KNOBS = ["SELECT", "ALGO", "PRESET", "K1", "K2", "K3", "K4"]
MODS = ["SEL", "REC", "HOME", "LFO", "EDIT", "FX", "ENV", "ARP", "SEQ", "GLO"]
# the CI scenarios' lines kept for the stretches spliced in (their checks, pictures, files and host tricks left out)
KEEP = {"wait", "press", "release", "tap", "key", "tapkey", "strum", "turn", "spin", "master", "midi", "clock", "jack",
        "sysex", "kset", "layout_0953", "layout_0961", "ensure_play", "ensure_stop", "usb", "splash"}
REBOOTS = {"reboot", "power"}
# kset's names (ui/main.c), their ranges as the knobs give them
KSET = [("disto", 0, 100), ("disto2", 0, 100), ("drive", 0, 100), ("sub", 0, 100), ("punch", 0, 100), ("grit", 0, 100),
        ("click", 0, 100), ("subdrv", 0, 100), ("tdrive", 0, 100), ("tmode", 0, 4), ("tamt", 0, 100),
        ("eqlow", -12, 12), ("eqmid", -12, 12), ("eqhigh", -12, 12), ("drop", -50, 50), ("dshape", -50, 50),
        ("hold", -50, 50), ("dtime", 20, 900), ("wv.pos", 0, 80), ("wv.table", 0, 3), ("wv.scan", -70, 70),
        ("wr.type", 0, 8), ("wr.amt", 0, 100), ("wr.tone", 0, 100), ("wr.mix", 0, 100), ("ps.q0", -8, 12),
        ("ps.q1", -8, 12), ("ps.h0", -100, 100), ("ps.h1", -100, 100), ("ps.h2", -100, 100), ("ps.h3", -100, 100),
        ("ps.e0", 0, 2), ("ps.e1", 0, 100), ("ps.e2", 0, 100), ("ps.e3", 0, 2), ("syn.rumble", -50, 50),
        ("syn.rtime", -50, 50), ("syn.asym", -50, 50), ("syn.tune", -50, 50), ("lab.note", 0, 24),
        ("lab.curve", 0, 2), ("lab.end", 0, 89), ("lab.filt", 0, 100), ("lab.ftime", 0, 100), ("t.sub", -50, 50),
        ("t.fizz", -50, 50), ("t.sus", -50, 50), ("t.drive", -50, 50), ("t.screech", 0, 100), ("t.tail", 0, 100),
        ("t2.sub", -50, 50), ("t2.scream", 0, 100), ("t2.push", -50, 50), ("px.low", -18, 18), ("px.mid", -18, 18),
        ("px.high", -18, 18), ("px.lof", -24, 24), ("px.midf", -24, 30), ("px.hif", -18, 18), ("px.q", -8, 12),
        ("px.ql", -8, 12), ("px.qh", -8, 12), ("px.xo", 0, 53), ("px.sg", -50, 50), ("px.sdrv", 0, 100),
        ("px.sdec", 0, 100), ("csub", 0, 100)]
KSW = ["sw.dst", "sw.drv", "sw.xsb", "sw.peq", "sw.hrm", "sw.scr", "sw.sck", "sw.d+", "sw.wrk", "sw.den", "sw.pnc",
       "sw.grt", "sw.clk"]


def pack7(b):
    out = []
    for i in range(0, len(b), 7):
        ch = b[i:i + 7]
        hi = 0
        for j, x in enumerate(ch):
            hi |= (x >> 7) << j
        out.append(hi)
        out += [x & 0x7F for x in ch]
    return out


def frame(cmd, payload):
    return "sysex F0 7D 43 48 " + " ".join("%02X" % x for x in [cmd] + pack7(payload)) + " F7"


def stretches(root, reboot):
    """each CI scenario's lines that are input (KEEP), waits capped: the material spliced in"""
    out = []
    for f in sorted(glob.glob(os.path.join(root, "tests", "scenarios", "*.txt"))):
        if os.path.basename(f) in ("custom.txt",):
            continue
        ls = []
        for line in open(f):
            line = line.split("#", 1)[0].strip()
            if not line:
                continue
            w = line.split()
            if w[0] in KEEP or (reboot and w[0] in REBOOTS):
                if w[0] == "midi" and len(w) > 1 and w[1].startswith("BLE"):
                    continue
                if w[0] == "wait":
                    try:
                        w[1] = str(min(int(w[1]), 3000))
                    except ValueError:
                        continue
                    line = " ".join(w[:2])
                ls.append(line)
        if len(ls) > 4:
            out.append((os.path.basename(f), ls))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--minutes", type=float, default=30.0)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--upload", action="append", default=[], help="tools/cu_frames.py's lines (the player's breaks)")
    ap.add_argument("--sysex-fuzz", action="store_true")
    ap.add_argument("--no-reboot", action="store_true", help="no reboot, power cut nor restore (one long session)")
    ap.add_argument("--no-stop", action="store_true", help="PLAY never stopped (the counters over hours)")
    ap.add_argument("--no-splice", action="store_true", help="no stretches of the CI scenarios")
    ap.add_argument("--check-every", type=float, default=3.0, help="minutes between two peak checks")
    ap.add_argument("--no-level", action="store_true", help="no KICK › MORE › LEVEL (the script as before 18 Dec 2026)")
    ap.add_argument("--root", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
    a = ap.parse_args()
    r = random.Random(a.seed)
    ups = [[l.rstrip("\n") for l in open(f) if l.strip() and not l.startswith("#")] for f in a.upload]
    sts = [] if a.no_splice else stretches(a.root, not a.no_reboot)
    out = [f"# LOAF BREAKER: wide soak, {a.minutes:g} minutes, seed {a.seed} (tools/soak_wide.py)", "wait 4200", "tap PLAY"]
    t, end, next_check = 0, int(a.minutes * 60000), int(a.check_every * 60000)
    held_lock = None

    def turn(k, n, gap=10):
        out.append(f"turn {k} {n} {gap}")
        return abs(n) * gap

    def sgn():
        return r.choice([-1, 1])

    def play_again():                                    # (--no-stop: PLAY put back after anything that stops it)
        if a.no_stop:
            out.append("ensure_play")

    rl = random.Random(f"level {a.seed}")                # (LEVEL's own numbers: the other actions as before for a seed)

    def level():                                         # KICK › MORE › LEVEL (its time not counted: the rest as before)
        y = rl.random()
        if y < 0.3:                                      # from any page, the Studio's knobs on its part (ED_KNOB, 48):
            for _ in range(rl.randint(1, 3)):            # TARGET, MATCH, TRIM (K3 MATCH ALL: refused there)
                k = rl.choice([0, 1, 1, 3])
                d = 1 if k == 1 else rl.choice([-6, -1, -1, 1, 1, 4])
                out.extend([frame(8, [0, 48, k, d & 0xFF]), f"wait {rl.choice([1, 30, 200, 900])}"])
            return
        out.extend([f"lu_step {rl.choice([0, 0, 1, 2, 4, 8])}", "kick_part 48", "wait 100"])
        for _ in range(rl.randint(1, 4)):
            z = rl.random()
            if z < 0.2:                                  # K1 TARGET (fast too)
                out.append(f"turn K1 {rl.choice([-1, 1]) * rl.randint(1, 30)} {rl.choice([1, 10])}")
            elif z < 0.35:                               # K4 TRIM
                out.append(f"turn K4 {rl.choice([-1, 1]) * rl.randint(1, 12)} 10")
            elif z < 0.6:                                # K2 MATCH (playing too: at once, or at the stop parked)
                out.append("turn K2 1 10")
            else:                                        # K3 MATCH ALL, five detents right (stopped: else refused),
                stop = not a.no_stop and rl.random() < 0.8   # then what stops it, or nothing (all 20 kicks)
                if stop:
                    out.append("ensure_stop")
                out.extend(["wait 100", "turn K3 5 10", f"wait {rl.choice([10, 60, 200, 600, 1500, 4000])}"])
                v = rl.random()
                if v < 0.2 and stop:
                    out.append("tap PLAY")               # (PLAY: back on the kick it began on, playing)
                    stop = False
                elif v < 0.4:
                    out.append(f"tap {rl.choice(PAGES)}")   # (another page)
                elif v < 0.55:
                    out.append(f"turn PRESET {rl.choice([-1, 1])} 10")   # (another kick)
                elif v < 0.65:
                    out.append("tap SAVE")
                elif v < 0.75:
                    out.append(f"turn {rl.choice(['SELECT', 'ALGO'])} {rl.choice([-1, 1])} 10")
                if stop and rl.random() < 0.7:           # (playing again, as the soak mostly is)
                    out.extend([f"wait {rl.choice([100, 1500, 4000])}", "tap PLAY"])
            out.append(f"wait {rl.choice([30, 150, 600, 2500])}")

    while t < end:
        if not a.no_level and rl.random() < 0.03:
            level()
        x = r.random()
        if x < 0.12:                                     # a page, or its next part
            out.append(f"tap {r.choice(PAGES)}")
            t += 80
        elif x < 0.28:                                   # a knob, a few detents either way (or fast)
            k = r.choice(KNOBS)
            if r.random() < 0.1:
                out.append(f"spin {k} {sgn() * r.randint(5, 80)}")
                t += 1
            else:
                t += turn(k, sgn() * r.randint(1, 8), r.choice([1, 10, 10, 40]))
        elif x < 0.35:                                   # white keys: a slice, held, several, a strum
            y = r.random()
            if y < 0.5:
                k, h = r.randint(0, 15), r.choice([20, 30, 300, 1200])
                out += [f"key w{k} down", f"wait {h}", f"key w{k} up"]
                t += h
            elif y < 0.8:
                ks = r.sample(range(16), r.randint(2, 4))
                out += [f"key w{k} down" for k in ks]
                h = r.choice([60, 400, 1500])
                out.append(f"wait {h}")
                if r.random() < 0.5:
                    t += turn(f"K{r.randint(1, 4)}", sgn() * r.randint(1, 6))
                out += [f"key w{k} up" for k in ks]
                t += h
            else:
                x0, x1 = r.randint(0, 15), r.randint(0, 15)
                out.append(f"strum {x0} {x1} {r.choice([10, 25, 60])}")
                t += 25 * (abs(x1 - x0) + 1)
        elif x < 0.46:                                   # black keys held (one or two), their knobs
            ks = r.sample(range(11), r.choice([1, 1, 1, 2]))
            h = r.choice([30, 150, 600, 2000])
            out += [f"key b{k} down" for k in ks]
            out.append("wait 60")
            for _ in range(r.randint(0, 3)):
                t += turn(f"K{r.randint(1, 4)}", sgn() * r.randint(1, 6))
            if r.random() < 0.2:
                out.append(f"tap {r.choice(['OCT-', 'OCT+'])}")
            out += [f"wait {h}"] + [f"key b{k} up" for k in ks]
            t += h + 60
        elif x < 0.55:                                   # a modifier held: its knobs, a button, a key
            m = r.choice(MODS)
            out.append(f"press {m}")
            for _ in range(r.randint(1, 3)):
                y = r.random()
                if y < 0.55:
                    t += turn(r.choice(KNOBS), sgn() * r.randint(1, 6))
                elif y < 0.8:
                    b = r.choice(PAGES + ['SAVE', 'REC', 'PLAY', 'OCT-', 'OCT+', 'SEL'])
                    if b == "PLAY" and a.no_stop:
                        b = "SAVE"
                    out.append(f"tap {b}")
                elif y < 0.9:
                    out.append(f"tapkey b{r.randint(0, 10)}")
                else:
                    out.append(f"tapkey w{r.randint(0, 15)}")
                out.append(f"wait {r.choice([20, 80, 300])}")
                t += 150
            out.append(f"release {m}")
        elif x < 0.58:                                   # SEL or REC locked (two clicks), or freed
            b = r.choice(["SEL", "REC"])
            out += [f"tap {b}", "wait 60", f"tap {b}"]
            held_lock = b if held_lock != b else None
            t += 200
        elif x < 0.61:                                   # a drop (SEL + ENV), again in its build sometimes
            out += ["press SEL", "tap ENV", "release SEL"]
            if r.random() < 0.3:
                out += [f"wait {r.choice([500, 2000, 5000])}", "press SEL", "tap ENV", "release SEL"]
                t += 3000
            t += 100
        elif x < 0.64:                                   # breaks changed fast (ALGORITHM on HOME, SEL + ALGORITHM)
            if r.random() < 0.5:
                out.append("tap HOME")
                for _ in range(r.randint(1, 8)):
                    t += turn("ALGO", sgn(), 1)
                    w = r.choice([5, 20, 100, 400, 800])
                    out.append(f"wait {w}")
                    t += w
            else:
                out.append("press SEL")
                for _ in range(r.randint(1, 6)):
                    t += turn("ALGO", sgn(), 1)
                    out.append(f"wait {r.choice([5, 50, 300])}")
                    t += 100
                out.append("release SEL")
        elif x < 0.66:                                   # the wheels past their patterns: C1-C8, B1-B8
            out.append(f"tap {r.choice(['SEQ', 'HOME', 'ENV'])}")
            out.append(f"spin PRESET {sgn() * r.randint(10, 100)}")
            out.append("wait 300")
            if r.random() < 0.5:
                out += ["press REC", f"spin ALGO {sgn() * r.randint(5, 60)}", "release REC"]
            t += 400
        elif x < 0.675:                                  # a chain of 4 or 8 on SONG › CHAIN (or BRK CHAIN), then its C
            out += ["tap HOME", "tap ENV", "wait 100", "turn SELECT -20 1", "wait 50",
                    f"turn SELECT {r.choice([8, 9])} 10", "wait 100"]
            n = r.choice([3, 4, 4, 8, 8, 5])
            for i in range(n):
                out += [f"turn K2 {'-20' if i == 0 else '1'} 10", f"turn K3 {r.randint(1, 30)} 10", "wait 30"]
            out += ["wait 200", "tap SEQ", f"spin PRESET {r.randint(60, 72)}", "wait 300"]
            t += 2500
        elif x < 0.70:                                   # MIDI in: notes, CCs (USB or TRS, any channel)
            p = r.choice(["USB", "TRS"])
            for _ in range(r.randint(1, 6)):
                ch, nn = r.randint(0, 15), r.randint(24, 96)
                y = r.random()
                if y < 0.6:
                    out += [f"midi {p} {0x90 | ch:02X} {nn:02X} {r.randint(1, 127):02X}",
                            f"wait {r.choice([10, 100, 600])}", f"midi {p} {0x80 | ch:02X} {nn:02X} 00"]
                elif y < 0.9:
                    out.append(f"midi {p} {0xB0 | ch:02X} {r.randint(0, 127):02X} {r.randint(0, 127):02X}")
                else:
                    out.append(f"midi {p} {r.choice(['E0', 'C0', 'D0', 'A0'])} {r.randint(0, 127):02X} {r.randint(0, 127):02X}")
                t += 100
        elif x < 0.72:                                   # a MIDI clock: a Start or not, any tempo, a Stop sometimes
            gap = r.choice([21, 18, 25, 14, 30, 10, 42])
            if r.random() < 0.5:
                out.append(f"midi USB {r.choice(['FA', 'FB'])}")
            n = r.randint(24, 400)
            out.append(f"clock {n} {gap}")
            t += n * gap
            if r.random() < 0.3:
                out.append("midi USB FC")
                play_again()
        elif x < 0.725:                                  # CONTROLLER (channel 16's CC 127), its keepalive, then gone
            out += ["midi USB BF 7F 7F", "wait 500", "midi USB BF 7F 7F", f"wait {r.choice([400, 3500])}"]
            t += 4000
        elif x < 0.74:                                   # SYSTEM › SETUP K3: BEGINNER, EXPERT, the TUTORIAL
            out += ["tap HOME", "tap GLO", "wait 100"]
            t += turn("SELECT", sgn() * r.randint(0, 2))
            t += turn("K3", sgn() * r.randint(1, 2))
            out.append("wait 300")
            t += 400
        elif x < 0.75:                                   # RESET: an item (K4 from the first, or EVERYTHING: never WIPE)
            out += ["tap HOME", "tap GLO", "wait 100", "turn SELECT -1 10", "wait 100", "turn K4 -30 1"]
            n = r.randint(0, 19)
            if n == 19:
                out.append("turn K4 30 1")               # (EVERYTHING, after WIPE MEMORY: K4 stops at the end)
            elif n:
                out.append(f"turn K4 {n} 10")
            out += ["wait 100", "turn K2 5 10", "wait 100", "tap GLO", "wait 3500"]
            t += 4500
            play_again()
        elif x < 0.77:                                   # the black keys' layouts: ARP › BLACK (SEL BLK, REC BLK) K1-K4
            out += ["tap HOME", "tap ARP", "wait 100"]
            t += turn("SELECT", r.randint(1, 3))
            for _ in range(r.randint(1, 4)):
                t += turn(r.choice(["K1", "K2", "K3", "K3", "K3", "K4", "ALGO"]), sgn() * r.randint(1, 12), 10)
            out.append("wait 200")
        elif x < 0.78 and not a.no_stop:                 # PLAY: stop or play
            out.append("tap PLAY")
        elif x < 0.80:                                   # SAVE, or SEL + SAVE (undo)
            out.append(r.choice(["tap SAVE", "tap SAVE", "press SEL\ntap SAVE\nrelease SEL"]))
            t += 100
        elif x < 0.805 and ups and not a.no_stop:        # the player's breaks over SysEx (stopped first)
            out += ["ensure_stop", "wait 300"] + r.choice(ups) + ["wait 300", "tap PLAY"]
            t += 4000
        elif x < 0.81 and not a.no_reboot:               # a reboot, a power cut, a restore
            y = r.random()
            if y < 0.4:
                out += ["reboot", "wait 4200", "tap PLAY"]
            elif y < 0.7:
                out += ["power", "wait 4200", "tap PLAY"]
            else:
                out += ["ensure_stop", "wait 200", "backup out:soak_b.bin", "wait 300", "restore out:soak_b.bin",
                        "wait 300", "reboot", "wait 4200", "tap PLAY"]
            t += 4500
        elif x < 0.82:                                   # the jack, MASTER, USB pulled and back
            y = r.random()
            if y < 0.3:
                out.append(f"jack {r.choice(['in', 'out'])}")
            elif y < 0.7:
                out.append(f"master {r.randint(0, 4095)}")
            else:
                out += ["usb unplug", f"wait {r.choice([50, 1000])}", "usb plug"]
            t += 100
        elif x < 0.84 and a.sysex_fuzz:                  # random SysEx: the manager, the Studio, the kit
            z = r.choice([0, 0, 0, 1, 2])
            cmd = r.randint(0, 15)
            if r.random() < 0.6:
                cmd = r.choice([1, 5, 7, 8, 9, 10, 11, 12, 13, 13, 13, 14])
            n = r.choice([0, 1, 2, 4, 6, 10, 20, 60, 200, 500])
            pl = [r.randint(0, 255) for _ in range(n)]
            if cmd == 13 and pl:
                pl[0] = r.randint(0, 13)
            if cmd in (2, 6) and z < 2 and r.random() < 0.8:   # (BEGIN / DELETE: a zone erased: rarely)
                cmd = 1
            out.append(frame(z << 4 | cmd, pl))
            out.append(f"wait {r.choice([1, 20, 200])}")
            t += 100
        elif x < 0.87:                                   # a random kick (the host's kset: the kick playing's settings)
            for _ in range(r.randint(1, 8)):
                if r.random() < 0.25:
                    out.append(f"kset {r.choice(KSW)} {r.randint(0, 1)}")
                else:
                    nm, lo, hi = r.choice(KSET)
                    out.append(f"kset {nm} {r.randint(lo, hi)}")
            out.append("wait 50")
            t += 80
        elif x < 0.95 and sts:                           # a stretch of a CI scenario, from wherever the FM-1 is
            name, ls = r.choice(sts)
            i = r.randrange(len(ls))
            seg = ls[i:i + r.randint(8, 60)]
            if a.no_stop:
                seg = [l for l in seg if l not in ("tap PLAY", "press PLAY", "release PLAY") and l.split()[0] not in
                       ("ensure_stop",)]
            out.append(f"# ({name}, line {i})")
            down = []                                    # (a stretch cut after a key or button went down: let go at
            for l in seg:                                # its end, else it stays held to the end: pub-82's R32 roll
                out.append(l)                            # held, K1-K4 its own, RESET never reached)
                w = l.split()
                if w[0] == "key" and len(w) > 2:
                    if w[2] == "down" and w[1] not in down:
                        down.append(w[1])
                    elif w[2] == "up" and w[1] in down:
                        down.remove(w[1])
                elif w[0] in ("press", "release") and len(w) > 1:
                    if w[0] == "press" and "B:" + w[1] not in down:
                        down.append("B:" + w[1])
                    elif w[0] == "release" and "B:" + w[1] in down:
                        down.remove("B:" + w[1])
                if w[0] == "wait":
                    t += int(w[1])
                elif w[0] in REBOOTS:
                    out += ["wait 4200", "tap PLAY"]
                    t += 4200
                    down = []
                else:
                    t += 15
            for d in reversed(down):
                out.append(f"release {d[2:]}" if d.startswith("B:") else f"key {d} up")
            if a.no_stop:
                play_again()
        else:                                            # LFO + a knob: the levels (soak.py's)
            out += ["press LFO", f"turn K{r.randint(1, 4)} {sgn() * r.randint(1, 4)} 10", "release LFO"]
        w = r.choice([20, 40, 80, 150, 300, 600, 1200])
        out.append(f"wait {w}")
        t += w + 30
        if t >= next_check:                              # no sample past full scale (the limiter, MASTER at most 1)
            out += ["expect peak_db_max 0.1", "peakreset"]
            next_check += int(a.check_every * 60000)
            play_again()
    if held_lock:
        out += [f"tap {held_lock}"]
    out += ["wait 600", "tap SEL", "wait 600"]              # (a lock a CI stretch left: SEL's freed by a press, REC's
                                                            # by SEL's; unlocked, one click is nothing: pub-31's SEL
                                                            # locked made SELECT the tempo, RESET never reached)
    # the end: as soak.py, stopped things undone, HOME, the levels up, playing; it must sound
    # (the speaker may have been turned OFF on MIX › LEVELS K4 and MASTER down: the headphones always play, MASTER up;
    # KIL, KILL BREAK, a drum's kill latched, the faders down: RESET › EVERYTHING, then it must play and sound)
    # (HOME, GLO, HOME, GLO: SYSTEM either way. The TUTORIAL may be running (SETUP K3 left of BEGINNER, a first start
    # after RESET ALL): its GLO quits it and goes nowhere, so a single GLO left HOME's K2 turned, not RESET's)
    # (CONTROLLER on, its CC 127 the last thing before: the presses and the turns went to the VST until 3 s had passed,
    # RESET never reached, seed 6 on 18 Dec 2026: its CC 127 at 0 first, the FM-1's own again)
    out += ["expect peak_db_max 0.1", "midi USB BF 7F 00", "midi USB FC", "wait 300", "jack in", "master 4095",
            "tap HOME", "tap GLO", "wait 100", "tap HOME", "wait 100", "tap GLO", "wait 100", "turn SELECT -1 10", "wait 100", "turn K4 -30 1", "turn K4 30 1",
            "wait 100", "turn K2 5 10", "wait 100", "tap GLO", "wait 200", "expect lobo 1", "wait 3500",
            "tap HOME", "wait 300", "ensure_play"]
    for k in ("K1", "K2", "K3", "K4"):
        out += ["press LFO", f"turn {k} 40 10", "release LFO"]
    out += ["wait 300", "peakreset", "wait 3000", "expect playing 1", "expect peak_db_min -60"]
    print("\n".join(out))


if __name__ == "__main__":
    main()
