/* SPDX-License-Identifier: MPL-2.0 */
/* LOAF KICKER 2's kick engine (19 Dec 2026, FLEXOR: "on part sur de nouvelles bases ... des kicks aussi bien hardcore
 * que terror, que industrial hardcore, early hardcore ... des attaques brutes avec des tails bien sub, bien basses,
 * bien distordues"): built only with LB_KICKER2 (the public firmware and the other editions keep kick.c alone).
 *
 * One voice a kick, a new hit taking it over (its last sample faded out in ~1.5 ms):
 *   ATTACK   a transient of its own (CLICK ZAP NOISE SLAP METAL THUMP), mixed in BEFORE the drive: it is distorted
 *            with the body, the "brute" attack
 *   PITCH    the body's sweep: START semitones above the NOTE, falling over TIME along CURVE to the NOTE (the tail's
 *            pitch, a note: tune it to the track)
 *   BODY     the oscillator's WAVE (sine to triangle to square), HOLD then RELEASE, PUNCH (the first ms louder into
 *            the drive)
 *   DRIVE    two shapers in series (SOFT HARD FOLD SINE RECT ASYM BITS), gabber's way: distorted, EQ'd, distorted
 *   TONE     between the two: a MID bell (the honk), a LOW CUT before the second, MOVE (the drive rising or falling
 *            through the tail)
 *   FILTER   a resonant low-pass after them, its cutoff swept by an envelope of its own
 *   SUB      the distorted lows cut at SPLIT, a clean sine on the body's own phase in their place (the tail's weight
 *            whatever the distortion), its own drive, an octave down if asked
 *   OUT      LEVEL, LOW and HIGH shelves, CLIP
 * Every setting a byte (kx_t.p), 0 .. KX_MAX[i]; the engine maps them (kx.c kx_make). The voice's per-sample loop runs
 * from RAM on the FM-1 (BRK_RAM), its maths inlined. Platform-free (dsp/'s rules). */
#pragma once
#include <stdint.h>
#include "../lb_custom.h"

enum {
    KX_ATYPE, KX_ALEV, KX_ALEN, KX_ATONE,      /* ATTACK */
    KX_PSTART, KX_PTIME, KX_PCURVE, KX_NOTE,   /* PITCH */
    KX_WAVE, KX_HOLD, KX_REL, KX_PUNCH,        /* BODY */
    KX_D1, KX_T1, KX_D2, KX_T2,                /* DRIVE */
    KX_MIDF, KX_MIDG, KX_LCUT, KX_MOVE,        /* TONE */
    KX_CUT, KX_RES, KX_FENV, KX_FTIME,         /* FILTER */
    KX_SUB, KX_SPLIT, KX_SDRV, KX_SOCT,        /* SUB */
    KX_LEVEL, KX_LOW, KX_HIGH, KX_CLIP,        /* OUT */
    KX_NP
};
enum { KXA_OFF, KXA_CLICK, KXA_ZAP, KXA_NOISE, KXA_SLAP, KXA_METAL, KXA_THUMP, KXA_N };
enum { KXS_SOFT, KXS_HARD, KXS_FOLD, KXS_SINE, KXS_RECT, KXS_ASYM, KXS_BITS, KXS_N };
#define KX_NOTE0 24                      /* KX_NOTE 0: MIDI 24, C1 (32.7 Hz) */

typedef struct {
    uint8_t p[KX_NP];
} kx_t;                                  /* 32 bytes */

extern const uint8_t KX_MAX[KX_NP];      /* each setting's top */
#define KX_PRESETS 14u
extern const char *const KX_PRESET_NAME[KX_PRESETS];
void kx_preset(kx_t *k, uint32_t i);     /* a built-in kick */
float kx_note_hz(uint32_t v);            /* KX_NOTE's Hz */
float kx_ms(uint32_t what, uint32_t v);  /* KX_ALEN, KX_PTIME, KX_HOLD, KX_REL, KX_FTIME as ms */
float kx_hz(uint32_t what, uint32_t v);  /* KX_ATONE (by the attack's type), KX_MIDF, KX_LCUT, KX_CUT, KX_SPLIT as Hz
                                          * (0: off) */

void kx_init(void);
void kx_set(const kx_t *k, float vol);   /* main loop: the kick playing's, read at the next render */
void kx_hit(void);                       /* main loop (a MIDI note): a kick at the next render */
/* render (the audio interrupt): n samples of kick into out, its hits at[0..nat) on their samples, each its pitch
 * factor pm[j] (0: 1) */
void kx_render(float *out, uint32_t n, const uint16_t *at, uint32_t nat, const float *pm);

/* the picture, a slice at a time from the main loop: kx_pic_start the kick as it is over ms into n columns; kx_pic_step
 * up to max samples more, 1 once whole: then pk[c] each column's peak (0..255) and hz[c] the body's pitch there */
void kx_pic_start(const kx_t *k, uint32_t ms, uint32_t n);
int kx_pic_step(uint32_t max, uint8_t *pk, uint16_t *hz);
uint32_t kx_auto_ms(const kx_t *k);      /* the picture's span: the kick's whole length, 150 .. 1600 ms */
float kx_shape(uint32_t type, float x);  /* a shaper's curve (the DRIVE page's picture) */
