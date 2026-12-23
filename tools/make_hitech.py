#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""ROCKET HITECH: the built-in loops, synthesised here (no samples: nothing of anyone's records).

Hi-tech psytrance, 180..210 BPM, two bars each: a straight kick on every beat, the rolling FM bass between (K-B-B-B),
hats and a clap, and over it what makes each loop its own (zaps, lasers, staircases, 32nd stutters, a Ukrainian
motif). Cut into 16 slices on an even grid, every key is an eighth of the loop: a fill, a fragment, a kick, a roll.

    python3 tools/make_hitech.py            -> breaks/hitech/*.wav (44.1 kHz, 16 bit, mono)
"""
import math
import wave
from pathlib import Path

import numpy as np

SR = 44100
OUT = Path(__file__).resolve().parent.parent / 'breaks' / 'hitech'
rng = np.random.default_rng(380)


def env_exp(n, ms):
    return np.exp(-np.arange(n) / (SR * ms / 1000.0))


def kick(n, punch=1.0, tune=52.0):
    t = np.arange(n) / SR
    f = tune + (190.0 - tune) * np.exp(-t / 0.012) + 60.0 * np.exp(-t / 0.0025)
    ph = 2 * np.pi * np.cumsum(f) / SR
    body = np.sin(ph) * env_exp(n, 95)
    click = rng.standard_normal(n) * env_exp(n, 1.2) * 0.35 * punch
    k = np.tanh((body + click) * 2.2) * 0.95
    k[-200:] *= np.linspace(1, 0, 200) if n > 200 else 1
    return k


def fm_bass(n, freq, bite=2.4, decay=30.0, ratio=1.0):
    t = np.arange(n) / SR
    idx = bite * np.exp(-t / (decay / 1000.0)) + 0.25
    mod = np.sin(2 * np.pi * freq * ratio * t) * idx
    s = np.sin(2 * np.pi * freq * t + mod)
    e = np.minimum(1.0, t / 0.002) * np.exp(-t / 0.09)
    s = np.tanh(s * e * 1.6)
    if n > 120:
        s[-120:] *= np.linspace(1, 0, 120)
    return s


def hat(n, ms=14.0, bright=0.9):
    w = rng.standard_normal(n)
    w = np.diff(np.concatenate([[0.0, 0.0], w]), 2) * 0.5   # (a high-pass: the second difference)
    if bright < 1.0:
        w = w * bright + np.roll(w, 1) * (1 - bright)
    return w * env_exp(n, ms) * 0.22


def clap(n):
    w = rng.standard_normal(n)
    e = np.zeros(n)
    for d in (0, 0.009, 0.018):                       # three quick hands, then the tail
        i = int(d * SR)
        e[i:] += env_exp(n - i, 6 if d < 0.018 else 70)
    b = np.convolve(w, np.ones(6) / 6, 'same') - np.convolve(w, np.ones(40) / 40, 'same')
    return b * e * 0.4


def zap(n, f0, f1, ms=60.0):
    t = np.arange(n) / SR
    f = f1 + (f0 - f1) * np.exp(-t / (ms / 3000.0))
    ph = 2 * np.pi * np.cumsum(f) / SR
    return np.sin(ph + 1.5 * np.sin(ph * 2.01)) * env_exp(n, ms) * 0.45


def blip(n, freq, ratio=3.01, index=2.0, ms=55.0):
    t = np.arange(n) / SR
    s = np.sin(2 * np.pi * freq * t + index * np.exp(-t / (ms / 1500.0)) * np.sin(2 * np.pi * freq * ratio * t))
    return s * np.minimum(1.0, t / 0.001) * env_exp(n, ms) * 0.4


def place(buf, x, at):
    at = int(at)
    if at >= len(buf):
        return
    m = min(len(x), len(buf) - at)
    buf[at:at + m] += x[:m]


def note_hz(midi):
    return 440.0 * 2 ** ((midi - 69) / 12.0)


def make(name, bpm, root, extra, seed):
    global rng
    rng = np.random.default_rng(seed)
    step = SR * 60.0 / bpm / 4.0                      # a sixteenth, in samples
    n = int(round(step * 32))                         # two bars
    drums, bass, top = np.zeros(n), np.zeros(n), np.zeros(n)
    for s in range(32):
        at = s * step
        if s % 4 == 0:
            place(drums, kick(int(step * 3.2), tune=note_hz(root + 12) * 0.98), at)
        else:                                         # the roll: K-B-B-B, a last note now and then up an octave
            up = 12 if (s % 16 == 15 and extra.get('bass_up')) else 0
            place(bass, fm_bass(int(step * 0.92), note_hz(root + up), bite=extra.get('bite', 2.4),
                                ratio=extra.get('ratio', 1.0)), at)
        if s % 4 == 2:
            place(drums, hat(int(step * 2.5), ms=45, bright=0.8) * 0.9, at)   # the open one on the offbeat
        else:
            place(drums, hat(int(step), ms=9) * (0.55 if s % 2 else 0.8), at)
        if s % 8 == 4:
            place(drums, clap(int(step * 3)), at)
    extra['top'](top, step, root)
    # a little sidechain: the bass and the top duck under each kick
    duck = np.ones(n)
    for b in range(8):
        i = int(b * 4 * step)
        m = min(int(step * 1.2), n - i)
        duck[i:i + m] = 0.35 + 0.65 * np.linspace(0, 1, m) ** 1.5
    mix = drums + bass * 1.0 * duck + top * duck
    mix = np.tanh(mix * 1.1) / np.tanh(1.1)
    mix = mix / np.max(np.abs(mix)) * 0.89
    OUT.mkdir(parents=True, exist_ok=True)
    with wave.open(str(OUT / f'{name}.wav'), 'wb') as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes((mix * 32767).astype('<i2').tobytes())
    return n / SR


# the tops: what each loop carries over the groove
UA_DORIAN = [0, 2, 3, 6, 7, 9, 10]


def top_zaps(buf, step, root):                     # zaps on the offbeats, a long laser at the end of each bar
    for s in range(32):
        if s % 4 == 2 and s % 16 != 14:
            place(buf, zap(int(step * 1.5), 2400, 300, 35), s * step)
    for b in (12, 28):
        place(buf, zap(int(step * 4), 5000, 120, 160) * 0.8, b * step)


def top_stairs(buf, step, root):                   # staircases: FM blips up the Ukrainian Dorian, then down
    for s in range(32):
        k = s % 8
        deg = k if (s // 8) % 2 == 0 else 7 - k
        o, d = divmod(deg, 7)
        place(buf, blip(int(step * 0.9), note_hz(root + 36 + 12 * o + UA_DORIAN[d]), ms=40), s * step)


def top_stutter(buf, step, root):                  # 32nd stutters of a metal hit, gated, the second bar denser
    for s in range(32):
        if (s % 4 == 3) or (s >= 24 and s % 2 == 1):
            for r in range(2):
                place(buf, blip(int(step / 2), note_hz(root + 43), ratio=1.414, index=4.0, ms=18) * 0.8,
                      s * step + r * step / 2)


def top_shchedryk(buf, step, root):                # Shchedryk's four notes (m3 M2 m3 root) on the sixteenths,
    motif = [3, 2, 3, 0]                           # an octave up in the second bar
    for s in range(32):
        if s % 4 != 0:
            place(buf, blip(int(step * 0.85), note_hz(root + 36 + motif[s % 4] + (12 if s >= 16 else 0)),
                            ratio=2.0, index=1.6, ms=70) * 0.9, s * step)
        else:
            place(buf, blip(int(step * 0.85), note_hz(root + 36 + motif[0]), ratio=2.0, index=1.6, ms=70) * 0.6,
                  s * step)


def top_lasers(buf, step, root):                   # rising lasers over each half bar, a falling one to close
    for s in range(0, 32, 8):
        t = np.arange(int(step * 8)) / SR
        f = 300 * (2 ** (t / (t[-1] + 1e-9) * 4))
        ph = 2 * np.pi * np.cumsum(f) / SR
        place(buf, np.sin(ph + np.sin(ph * 0.5) * 2) * (t / t[-1]) ** 2 * 0.28, s * step)
    place(buf, zap(int(step * 6), 6000, 80, 300) * 0.6, 26 * step)


def top_neuro(buf, step, root):                    # a growl answering the bass on the last beat of each bar
    for b in (12, 28):
        for r in range(4):
            place(buf, fm_bass(int(step * 0.95), note_hz(root + 12 + (0, 3, 6, 7)[r]), bite=5.0, ratio=1.5) * 0.5,
                  (b + r) * step)


def top_hyper(buf, step, root):                    # 32nd rolls of hats and a rising snare roll in the second bar
    for s in range(32):
        for r in range(2):
            place(buf, hat(int(step / 2), ms=5) * 0.5, s * step + r * step / 2)
    for i in range(16):
        place(buf, clap(int(step * 0.6)) * (0.2 + 0.05 * i), (16 + i) * step)


def top_kozak(buf, step, root):                    # a harmonic-minor arpeggio (the Cossack songs' leading note)
    hm = [0, 3, 7, 11, 12, 11, 7, 3]
    for s in range(32):
        if s % 2 == 1:
            place(buf, blip(int(step * 1.8), note_hz(root + 36 + hm[(s // 2) % 8]), ratio=4.0, index=1.2, ms=90) * 0.8,
                  s * step)


LOOPS = [  # file, bpm, the bass's note, its top, the name on the screen (up to 11)
    ('hitech_180', 180, 30, dict(top=top_zaps), 'HITECH 180'),
    ('glitch_185', 185, 31, dict(top=top_stutter, bite=3.0), 'GLITCH 185'),
    ('lasers_190', 190, 29, dict(top=top_lasers), 'LASERS 190'),
    ('kozak_190', 190, 30, dict(top=top_kozak, bass_up=True), 'KOZAK 190'),
    ('shchedr_195', 195, 31, dict(top=top_shchedryk), 'SHCHEDR 195'),
    ('stairs_200', 200, 30, dict(top=top_stairs, bite=2.8), 'STAIRS 200'),
    ('neuro_205', 205, 28, dict(top=top_neuro, ratio=1.5, bite=3.4), 'NEURO 205'),
    ('hyper_210', 210, 30, dict(top=top_hyper, bass_up=True), 'HYPER 210'),
]

if __name__ == '__main__':
    for i, (f, bpm, root, extra, name) in enumerate(LOOPS):
        secs = make(f, bpm, root, extra, 380 + i)
        print(f'*=  hitech/{f}.wav'.ljust(48) + f'{bpm:<8}2     2   {name}    ({secs:.2f} s)')
