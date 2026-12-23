# ROCKET HITECH

Хайтек-псай для M-VAVE FM-1 на основі [LOAF BREAKER](https://github.com/FLEXOR-R/loaf-breaker) (FLEXOR, MPL-2.0), що виріс із [CHOPPAH](https://github.com/profikid/fm1-break-choppah) Лоренса Профітліха.
Hi-tech psytrance for the M-VAVE FM-1, built on FLEXOR's LOAF BREAKER.

![ROCKET HITECH](art/rocket_hitech.png)

Та сама ідея, що в брейкера (луп порізаний на 16 шматків, білі клавіші — збивки й фрагменти, чорні — ефекти), але замість ламаних брейків — **прямий хайтек-бит 180–210 BPM**:

- **Шість вбудованих лупів** (ще два в бібліотеці), синтезованих для прошивки (`tools/make_hitech.py`, нічого не семпловано): HITECH 180, LASERS 190, KOZAK 190 (гармонічний мінор), SHCHEDR 195 (мотив «Щедрика» шістнадцятими), STAIRS 200 (сходинки українським дорійським), HYPER 210; у бібліотеці GLITCH 185 і NEURO 205. Пряма бочка на кожну долю, рокочучий FM-бас K-B-B-B, хети, клеп, зепи, лазери, 32-гі.
- **16 слайсів на рівній сітці**: кожна клавіша — восьма лупа (бочка, рол, лазер, кінець такту), тож гра на клавішах дає збивки.
- **Темп за замовчуванням 190**, щільна бочка TECHNO під бочкою лупа; усе з LOAF BREAKER лишилося: меню бочки, дисторшн, EQ, BRK SEQ, CHAOS, секвенсор на 64 кроки, патерни, треки й дропи.
- Заставка ROCKET HITECH (`tools/make_rocket_splash.py`), власна ідентичність `FM-1_3803…`, файли `rocket-hitech-1.N.fwsc`; збірка `.github/workflows/rocket.yml` → реліз `build-N`. Брейки LOAF BREAKER лишаються в бібліотеці (`breaks/`), поза прошивкою.

Сайт проєкту: https://fm1.efc.com.ua/

---

<p align="center">
<picture>
<source media="(prefers-color-scheme: light)" srcset="docs/img/banner-light.png">
<img src="docs/img/banner.png" alt="LOAF BREAKER" width="340">
</picture>
</p>

<h1 align="center">LOAF BREAKER</h1>
<p align="center"><b>A hardcore kick synthesizer powerhouse and a breakbeat and loop chopper for the M-VAVE FM-1.</b><br>HARDCORE - GABBER - BREAKCORE - TERROR - SPEEDCORE</p>

<p align="center">
<a href="https://flexor-r.github.io/loaf-breaker/"><b>Site</b></a> ·
<a href="https://flexor-r.github.io/loaf-breaker/vst/"><b>VST</b></a> ·
<a href="https://flexor-r.github.io/loaf-breaker/emu/">Emulator</a> ·
<a href="https://flexor-r.github.io/loaf-breaker/install/">Install</a> ·
<a href="https://flexor-r.github.io/loaf-breaker/app/">App (Android)</a> ·
<a href="https://flexor-r.github.io/loaf-breaker/manual/">Manual</a> ·
<a href="https://flexor-r.github.io/loaf-breaker/manual/#controls">Controls</a> ·
<a href="https://flexor-r.github.io/loaf-breaker/breaks/">Breaks</a> ·
<a href="https://flexor-r.github.io/loaf-breaker/import/">Import</a> ·
<a href="https://flexor-r.github.io/loaf-breaker/editor/">Studio</a> ·
<a href="https://flexor-r.github.io/loaf-breaker/backup/">Backup</a> ·
<a href="../../releases">Releases</a><br>
<a href="https://flexor-r.github.io/loaf-breaker/manual/#start-in-five-minutes"><b>Start in five minutes</b></a>
</p>

> **A work in progress, on purpose.** LOAF BREAKER changes all the time: new versions come out often, and each can
> move things. The built-in breaks are not final: they will be swapped for better ones as they are sampled (the breaks
> you send from the site's Breaks page stay yours). Pages of the firmware and of the site may still change their layout
> or their look, and some sections will be redesigned. The aim is a machine that is quick to play live, easy to find
> your way in, and yours to shape: if you are here, you are early, and the best is still to come.

LOAF BREAKER is FLEXOR's firmware for the [M-VAVE FM-1](https://www.m-vave.com/), built on
**[CHOPPAH](https://github.com/profikid/fm1-break-choppah)**, Laurens Profittlich's Amen chopper. It keeps CHOPPAH's
heart (a break cut into sixteen slices on the white keys, effect pads on the black keys, a generator, a master effects
chain, patterns: 64 of them here) and drives it into hardcore and breakcore:

- **The kick first.** A whole menu by its anatomy (ATTACK, BODY, TAIL, DIST, EQ, FX1, FX2), eleven built-in kicks
  (909 to TERROR, SPINE and DOOMCORE), twenty memories of your own. Four layers (SUB, PUNCH, GRIT, CLICK) and a TOK
  attack, a synth (pitch drop, hold, rumble, tune), a CLEAN tail with its NOTE, CURVE, END and tail modes, STACK
  (another kick's attack on this one's tail).
- **Distortion you shape.** DISTO, SCREAM and DISTO +, then **WRECK** (DECIMATE, BITS, SUB OCT, RING, STAGES, BIAS,
  TAPE, DIODE), **HARMONICS** into the drive, a **DRIVE ENV** (a dirty attack and a clean tail, or the other way),
  **MB DRIVE** (low, mid and high driven each on its own) and the **SUB SPLIT** (the lows kept clean under the dirt).
- **Two EQs.** The **PRE EQ** before the distortion (three bands anywhere from 20 Hz to 12 kHz) and the **KICK EQ**
  after it, a tab a band, each drawn in frequency.
- **The break, alive.** **BRK SEQ**, a sequencer of the break's own kicks, snares and hats with 16 patterns and
  built-in ones (AMEN, JUNGLE, GABBER, AMEN CUT, SNARE SPRAY ...); **CHAOS** and **CHAOS+** (the break scrambled by role,
  the same every loop), **SHRED** (breakcore moves), **SPLIT** (two breaks in one loop), a step-by-step break on SEQ.
- **Drums that hit.** Snare, hat and clap from a 909 kit, DnB and crossbreed presets, the hat closed or open on each
  step; a **SNARE LAB**, **HAT LAB** and **CLAP LAB** to make your own; your own samples from the site.
- **A sequencer for live.** Every drum over 16, 32 or 64 steps, per step NOTE, HITS, COND and NUDGE; the BAR and LANE
  views; patterns that change at the end of the one playing; **MOTION** (eight knob recordings over the pattern).
- **Tracks and drops.** Patterns in order, a radio-style PLAY, builds that don't sound alike, eight DROP memories, the
  kick, break and BRK SEQ pattern of the drop picked during the build.
- **Black keys your way.** Rolls, gate, freeze, filter throws, vinyl break, ARP's sixteen effects, kills and switches
  (KIL, KDR, PEQ, XSB, CHS ...), on three layers (alone, SEL +, REC +), all assignable.
- **A screen that moves.** The mix scrolling as a CDJ in rekordbox colours, the slices' roles, screen effects (CRT,
  VHS, GRAIN, STROBE, a rain of LOAF LORDs), 24 skins, lights pulsing on the tempo.
- **And around it.** MIDI clock in and out over USB and TRS (it keeps to the beat even without a Start), a tap tempo,
  the **[LOAF BREAKER VST](https://flexor-r.github.io/loaf-breaker/vst/)** (the same firmware on your computer, the
  FM-1 as its controller, a backup between them), the site's Studio, Live remote, Breaks and Import pages.

Built on [fm1-base](https://github.com/charlesvestal/fm1-base) (MPL-2.0). No Bluetooth: MIDI over USB and the TRS jack.

![LOAF BREAKER's screens: the splash, the start screen, playing (the CDJ view), the slices with their roles, the KICK menu's RGB view, SYSTEM › MIDI's tap tempo](docs/img/screens.png)

**The kick**: the built-in kicks, HARMONICS, WRECK, MB DRIVE, the SUB SPLIT, the PRE EQ, the KICK EQ, DRIVE ENV.

![The kick: PRESET, HARMONICS, WRECK, MB DRIVE, SUB SPLIT, the PRE EQ, the KICK EQ, DRIVE ENV](docs/img/kick.png)

**The break**: BRK SEQ, CHAOS, CHAOS+, SHRED, SPLIT, the step-by-step break.

![The break: BRK SEQ playing, CHAOS, CHAOS+, SHRED, SPLIT, SEQ › STEP](docs/img/break.png)

**Drums and the sequencer**: the BAR and LANE views, every drum over 64 steps, the hat open, the SNARE LAB, a drum
large, a step's settings.

![Drums and the sequencer: SEQ's BAR and LANE views, 64 steps, an open hat, the SNARE LAB's MAKE and CLAP, the clap large, a step's HITS](docs/img/drums.png)

**Pads**: a roll, the gate, freeze, a filter throw, the ARP key, kick triplets, a roll with its slice in colour.

![Holding a pad shows its effect and puts its settings on K1-K4: roll, gate, freeze, filter throw, the ARP key's overlay, kick triplets, ROLL VIEW COLOR](docs/img/pads.png)

**Live**: TRACKS, PLAY, a build, a break picked for the drop, the MASTER, the filters.

![Live: TRACKS, PLAY (the radio), a build before the drop, AT THE DROP, the MASTER (COMP, DUCK, MAX OUT), MIX › FILTERS](docs/img/live.png)

**Menus**: the black keys' layout, SEL BLACK, ARP › ASSIGN, MOTION, M SET, DISPLAY, LIGHTS, LOAF LORD's rain.

![Menus: ARP › BLACK, SEL BLACK, ASSIGN, MOTION, M SET, SYSTEM › DISPLAY, SYSTEM › LIGHTS, the LOAF LORD rain](docs/img/menus.png)

**The VST**: the same firmware on your computer, a real sequencer and every menu as cards ([more](https://flexor-r.github.io/loaf-breaker/vst/)).

![The LOAF BREAKER VST: the sequencer, four bars of every drum over the break](docs/img/vst_sequencer.jpg)

![The LOAF BREAKER VST: the kick's EQ tab, the PRE EQ and the KICK EQ drawn in frequency](docs/img/vst_kick_eq.jpg)

- **The manual**: [online](https://flexor-r.github.io/loaf-breaker/manual/), or [app/docs/MANUAL.md](app/docs/MANUAL.md)
- **Download the firmware**: [releases](../../releases) (`loaf-breaker-A.B.C.fwsc`, e.g. `loaf-breaker-0.9.112.fwsc`), each release also carries
  the site (emulator, installer, manual) as `loaf-breaker-site-A.B.C.zip`.
- **Install**: fm1-base's web installer (Chrome or Edge, the FM-1 plugged in), or
  `python3 base/tools/fm1_install.py loaf-breaker-A.B.C.fwsc`

Installing is at your own risk; the installer can put M-VAVE's own firmware back, and an FM-1 that fails to start
twice comes up in a safe mode the installer can still reach. If your FM-1 runs M-VAVE's FM1 Open firmware, restore
M-VAVE's original firmware first ([docs/FLASHING.md](docs/FLASHING.md)).

**Status: 0.9.x beta, on its way to 1.0.** Every push to the `loaf` branch is a release (`loaf-vA.B.C`). LOAF BREAKER has no Bluetooth.

## Panel

Each button is a domain, named on the screen: LIVE (HOME), SOUNDS (EDIT), PATTERN (SEQ), SONG (ENV), MIX (LFO), EFFECTS (FX),
SYSTEM (GLO). The button again: the next part; SEL + a button: that domain's second function (tap SEL to see them all).

| Control | Does |
| --- | --- |
| White keys 1–16 | Slices: at the next snap point while playing, at once while stopped. **Hold to loop**: K1–K4 set that key's loop (LENGTH, PITCH, MODE, DECAY; each break its own). **Key held + FX**: that slice's own effect |
| Black keys | Pads, while held, on a layout (EXPERT: ARP › BLACK). CHOPPAH's, a new FM-1's (BEGINNER keeps the layout EXPERT left): **R8 · R16 · R32** rolls (K2 THRU: the break, the kick or both; SEL + a roll pad: a kick roll for that press) · **REV** reverse · **FRZ** freeze · **HLF** half speed · **VNL** vinyl break · **GAT** gate · **RND** random (REV, FRZ, HLF, GAT, RND each with a LATCH: a press on, the next off) · **FLT** filter throw (K4 THRU: the break, the drums or both) · **DUB** dub echo throw. FLEXOR LAYOUT, three layers: alone R8 R16 R32 DUB ARP TRI X4 X2 ARP CHS KIL (**DUB** the dub delay, two **ARP** keys, key 5 on RISE, key 9 on CHOP; **TRI** · **X4** · **X2** the kicks in triplets, on every step, doubled; **CHS** CHAOS off / on; **KIL** the kicks, the drums or both quiet while held or latched); **SEL +** key 4 ARP, 5 REV, 6 FLT, 7 FLT, 8 RND, 9 GAT, 10 VNL; **REC +** (REC MODE BLACK KEYS: REC held or locked is a second SEL) key 4 **SPL** split on / off, 5 CHS, 6 **PEQ** the kick's PRE EQ on / off, 7 **XSB** its SUB SPLIT on / off, 8 **DRV**, 9 **DST**, 10 **KBR** kill break. CUSTOM: any function on any key, also **KCK SNR HAT CLP** (play a drum), **KDR KSN KHH KCP** (all the drums, the snare, the hat, the clap off / on), **MOT** the motions on / off, **SUB**, **SDR**. K1–K4 tune the pad held |
| PLAY | Play / stop · HOME + PLAY: back to bar 1 |
| SELECT | Tempo · on the pages with tabs, the tabs at the top (the KICK menu's sections, EFFECTS' slots, SONG's tabs) and ALGORITHM those below · **SEL + SELECT**: the tempo on any page · **HOME held + SELECT**: HOME's tabs |
| SEL | **Live: SEL + K1–K4 change the kick while it plays, on any page; SEL twice locks SEL down (lit), both hands free; once more frees it.** **Tapped alone**: the shortcuts card, those that work everywhere and this page's own · **SEL ×2**: locked down, lit, for the combinations one-handed (press again: free); held or locked, the foot shows SEL + K1–K4's functions and values · **SEL + K1–K4**: four live functions you assign on EDIT › KNOBS (or all four at once on ASSIGN with a style: TERROR, EARLY NEXT GEN, HARDCORE …, or one of your own PRESET 1–4, their values too: SAVE on it stores them), each kick its own (PITCH DROP, RUMBLE, PUNCH, DRIVE, DISTO, SCREAM, DISTO +, its TYPE, SCREECH, TAIL…) · **SEL + REC** (on FX): the effect under your hands back to its start (again within 4 s: undo) · **SEL + ENV**: the drop · **SEL + ALGORITHM** the break (where ALGORITHM is already the break, HOME, BREAK, SONG, MIX, ARP: BREAK TIME NORMAL / HALF), **SEL + PRESETS** the pattern (on HOME, PATTERN, MIX, ARP, SYSTEM's MIDI / SCREEN SET / RESET: the kick, KICK 1–20) · **SEL + SEQ** copy, then paste the pattern · **SEL + ARP** in the KICK menu: copy the kick, then paste it on another (a drum's page: the drum) · **SEL + SAVE** undo · SEL alone: every combination on the strip |
| HOME | The main page: PERFORM, GENERATOR, SPLIT (EXPERT: two breaks in one loop), CHAOS and CHAOS+ (the break scrambled by role; PRESETS its styles; EVOLVE, TARGET, WHERE, COLOR, PRINT), SHRED (breakcore moves) and, last, BRK SEQ (EXPERT: the break's kicks, snares and hats on their own sequencer, 16 patterns and built-in ones), with the **CDJ view** (the mix scrolling in, in WAVE TYPE's colours: RGB, SERATO, 3 BAND, BLUE; the playhead at the right edge); HOME held: the slices; the waveform's settings are SYSTEM's (GLO › DISPLAY: VIEW (waveform or slices), WAVE TYPE (RGB, SERATO, 3 BAND, BLUE), WAVE ZOOM, BREAK TIME (the break at half the tempo)) |
| EDIT | **SOUNDS**. The **KICK menu**, by the kick's anatomy: ATTACK (PRESET: the built-in kicks, where it opens; CLICK, PUNCH, STACK: another kick's attack), BODY (MIX, SUB, GRIT, SYNTH: DROP, HOLD, RUMBLE, ASYM, TUNE…, MACRO, OUT), TAIL (a CLEAN tail, its NOTE, CURVE, END, FILTER; BASS: GLIDE, the rawstyle REVERSE BASS; MORPH), DIST (DISTO, SCREAM, DISTO +, HARMONICS, SUB SPLIT, DRIVE ENV, WRECK, MB DRIVE), EQ (the PRE EQ before the distortion, then the kick's EQ after it, a part a band), FX1 and FX2 (its two FX slots, each kick its own), MORE (KNOBS: what SEL + K1–K4 turn, ASSIGN, TOOLS: MUTATE, A/B, EDIT VIEW, DRUM VIEW ZOOM); twenty kicks, KICK 1–20 (PRESETS, on the KICK menu's pages; in its FX section PRESETS the effect, SEL + PRESETS the kick; SEL + PRESETS elsewhere a knob's function, a style), each naming the built-in it came from; the kick drawn in RGB as rekordbox or Serato do (SYSTEM › DISPLAY K2), whole or only the part edited (EDIT VIEW: KICK › MORE › TOOLS K3) (EDIT held: WAVE, CLASSIC); SELECT: the next section, ALGORITHM: the next part; EDIT again: the next sound (KICK, SNARE, HAT, CLAP); EDIT held: the classic view. **SEL + EDIT**: the next source, DRUMS (snare, hat, clap: EDIT again the next), BREAK (pitch, grain, snap, level; ALGORITHM the break) |
| SEQ | **PATTERN** (ALGORITHM every lane, top to bottom; SELECT the views FULL, DRUMS, GROOVE (SWING, BREAK ROWS, FOLLOW); SEQ again: HOME): the sequencer: the break's steps and the drum lanes, each drum over 16, 32 or 64 steps. **A step held**: K1 NOTE (on the HAT: HH closed / OH open), K2 HITS (1–4 taps in the step), K3 COND (chance, 1:2, 2:2), K4 NUDGE. Playing, the keys follow the bar playing. **SEQ held** + key 1–4: copy the bar there; + K1: shift the lane a step; + REC: clear the drums; then SEQ again: clear the pattern. **REC** on a drum lane: tap it in |
| ENV | **SONG** (SELECT its tabs; ENV again: HOME): TRACKS (patterns, loops, drops and each item's own break and kick; a DROP its build's kick (K1), STUTTER (K3) and what its GAP keeps (K4: the break, the drums, the echoes); ENV held: a space after the item, or the space taken out), PLAY (a radio: tune a track, press PLAY), DROP (AFTER DROP PATTERN, KICK and BREAK; PRESETS: the crash), BUILD (the build before a drop: style, sweep, riser, a gap; PRESETS: its kick), BUILD BRK (the break in the build: still or rolled), DROP BANK (DROP 1–8, each a whole drop) |
| LFO | **MIX** (SELECT its tabs; LFO again: HOME): LEVELS (break, kick, drums; K4 **SPEAKER**: ON, USB OFF (silent while a computer is connected over USB, to record on it), OFF; the headphones always play), ROUTING (FX: the FX fader; DRUMS: around the FX (the default) or through it; DUCKS: what DUCK pushes down, BREAK, PERC or BOTH; ROLL: what the rolls take; each ARP effect's THRU is on the ARP page), MASTER (COMP, RATIO, DUCK, MAX OUT), DYNAMICS (the compressor's and the ducker's timing; D SPARE: the break's snare, hat or both left out of the DUCK, or what BRK MIX raises), FILTERS (the kind of HOME's break filter and of the drum filter: CLASSIC, SMOOTH, SOFT, RESO; RESO on both; KICK SWITCH) · **LFO held + K1–K4**: the four levels on any page |
| FX | **EFFECTS** (SELECT the slot, ALGORITHM its part MAIN / MORE / MOD; FX again: HOME): the master FX chain: four slots (FILTER, CRUNCH, DRIVE, PUNCH, FLANGER, RING MOD, TREMOLO, REVERB, DELAY, EQ, TAPE, MB COMP, CLIP); each effect remembers its settings when you change it and back; FLEXOR's presets MAGIC EQ and MAGIC MBC after CLIP (BEGINNER: two slots, a short list) |
| ARP | **ARP** (EXPERT: SELECT its tabs, ARP, BLACK, SEL BLACK (K4 REC MODE), REC and REC K (with REC MODE BLACK KEYS), ASSIGN (SEL + K1–K4's functions, a list by family), K4 (HOME's K4), MOTION (SEL + K1–K4 recorded into the pattern, M1–M8 and their chains), M SET; ARP again: HOME): sixteen effects over everything, one a white key (held, or LATCH: on and off); K1 the amount, K2 THRU (BREAK, KICK or THRU), K3 RATE or SWEEP, K4 LATCH · SEL + ARP: PATTERN › GROOVE (SWING) |
| GLO | **SYSTEM** (SELECT its parts; GLO again: HOME): MIDI clock in and out (USB, TRS; in, the loop keeps to the clock's beats, started from the DAW or from PLAY), a tap tempo on the white keys, BPM FINE TUNE, and in EXPERT the METER; SETUP: 24 skins, KICK EQ (EXPERT), MODE (TUTORIAL: 30 guided steps, the buttons to press blinking; BEGINNER: the essentials (the KICK three pages, KICK, SHAPE and MIX; two FX slots and a short list; a new FM-1 asks for its mode first); EXPERT: all of it), AUTO SAVE; DISPLAY: the waves' colours, WAVE ZOOM, BREAK TIME; SCREEN FX: the screen effects, several at once (CRT, VHS, GRAIN, RGB, SHAKE, STROBE, 8-BIT, LOAF LORD's rain) (the drum filter's kind and KICK SWITCH: MIX › FILTERS; EDIT VIEW and DRUM VIEW ZOOM: KICK › MORE › TOOLS); SCREEN SET: their settings; LIGHTS: the glow and the pulse on the tempo (GLOW, PULSE, PULSE ON, STYLE); RESET: one part at a time, or, its last item, EVERYTHING (RESET ALL): K4 picks, K2 five clicks, then GLO within 5 s |
| SAVE | Keep the settings, the patterns, the tracks and the steps |

## Breaks

LOAF BREAKER has 5 breaks on ALGORITHM, 2 bars each, slowest first: AMEN10 135, UPDOWN 165, AMEN19 172,
FOCUZ 175 and AMEN14 175 (FLEXOR's choice; FOCUZ from `breaks/flexor/`; DETEST 175 in the site's library since 8 Dec
2026), every break
on an even grid and at the same level (-12 LUFS). [`breaks/breaks.txt`](breaks/breaks.txt) marks with `*` the ones
built in (the bank has 400 KB); `./build.sh` builds them into `app/bank_data.h` (generated, git-ignored). The breaks
are built in, and your own go after them, five to seven in 232 KB (0.9.32, from CHOPPAH 1.4's break manager): the site's
[Breaks](https://flexor-r.github.io/loaf-breaker/breaks/) page (`app/site/breaks.html`) plays the breaks of
`breaks/` (made by `tools/break_lib.py`) or a sample of yours as the FM-1 will, and writes your list over USB into two
places of the flash (140 KB and 92 KB, outside the saves), after the five built in. The library holds 134 breaks:
64 of FLEXOR's own (`breaks/flexor/`, sampled from hardcore, terror and speedcore records), 60 of Cyberworm's Amens and
10 classics; the VST plays all of them.
Your own snare, hat and clap too (0.9.45): the site's [Import](https://flexor-r.github.io/loaf-breaker/import/) page
(`app/site/import.html`) trims them, fits the three in the FM-1's 8 KB for them (22.05, 16 or 11.025 kHz, IMA ADPCM)
and writes them over USB; each drum's PRESET then has one more, the last: your sample.

## Building

```
scripts/bootstrap.sh    # once: fm1-base (submodule), JieLi toolchain, AC79 SDK files, Python packages
./build.sh test         # the engine's tests, plain cc, no toolchain needed
./build.sh              # app/build/loaf-breaker.fwsc (macOS: the toolchain runs in Docker / OrbStack)
./build.sh --host       # the host simulator: app/build/host/loaf-breaker_host tests/scenarios/ui.txt OUTDIR
./build.sh --web        # the browser emulator (Emscripten)
./build.sh flash        # install over USB-MIDI (docs/FLASHING.md)
```

Clone with `--recursive` (fm1-base is a submodule in `base/`).

| Path | What |
| --- | --- |
| `app/` | The firmware: `app.c` (screens, controls, glue), `app.h`, `fm1.toml` (build and site settings) |
| `app/dsp/` | The engine, platform-free: `brk` (sequencer, generator, pads, voices), `brk_fx`, `adpcm`, `brk_synth`, `brk_bank.h` |
| `app/docs/`, `app/site/` | The manual and the site's front page |
| `tests/engine/` | Engine tests (plain cc), with WAV renders |
| `tests/scenarios/` | Host-simulator scripts: keys in, audio and screenshots out |
| `breaks/` | The recorded breaks (WAV) and `breaks.txt`, which of them go into the firmware |
| `tools/prep_breaks.py` | WAV → slices → IMA ADPCM bank (`--list breaks/breaks.txt`, as `./build.sh` runs it) |
| `docs/` | [PRD](docs/PRD.md), [flashing and recovery](docs/FLASHING.md), [the FM-1 Firmware Hub's submission](docs/hub/SUBMIT.md), [porting to other hardware](docs/PORTING.md) |

## Publishing

Every push to the `loaf` branch is a release (`.github/workflows/loaf.yml`): the engine tests, the firmware and
its size report, the host scenarios, then a GitHub release `loaf-vA.B.C` (the last tag's patch + 1) with `loaf-breaker-A.B.C.fwsc` and the site
built from the same commit (front page, installer, emulator, manual with its screenshots: `loaf-breaker-site-A.B.C.zip`).
The package number fm1-base sees is A+2.B.C (0.9.76 is 2.9.76; from 0.9.100 the hundreds go to the middle: 0.9.112 is 2.10.12).

The manual's and the site's screenshots come from the host simulator: `./build.sh --host`, then
`sh tools/site_shots.sh` (into `app/docs/img`).

## Licence and credits

MPL-2.0 ([LICENSE](LICENSE)). LOAF BREAKER is built on [CHOPPAH](https://github.com/profikid/fm1-break-choppah) by
Laurens Profittlich, itself on [fm1-base](https://github.com/charlesvestal/fm1-base) and
[felucca-bsp](https://github.com/hugelton/felucca-bsp), from [Felucca](https://github.com/hugelton/Felucca) by Leo
Kuroshita (Hügelton Instruments).

M-VAVE and FM-1 are trademarks of their owners. LOAF BREAKER is not affiliated with M-VAVE, nor with CHOPPAH's author.
