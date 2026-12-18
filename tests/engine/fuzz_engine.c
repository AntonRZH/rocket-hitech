/* SPDX-License-Identifier: MPL-2.0 */
/* LOAF BREAKER: the engine with random settings (an endurance check, not CI's): the kick (every layer, SYNTH, LAB, TOK
 * and TAIL GATE, PRE EQ and SUB SPLIT, WRECK, the wavetable, HARMONICS and DRIVE ENV, STACK, the vinyl's speed, the
 * notes' pitches), the drums (every voice, its extras, its lab), the FX chain (four slots of any effect, their extras,
 * MB COMP, the kick's two slots, the DJ filters, the throw, DUB, KILL BREAK's tail and echo), the break (tempo, pitch,
 * HALF / HALF FAST / DOUBLE, swing, gate, snap, vinyl, the pads and the white keys pressed while it plays, the
 * pattern's steps with their rolls, CHAOS and CHAOS+, SHRED, BRK SEQ's lanes and FX row, BREAK MIX, the split's DISPO,
 * a break swapped at the loop), the overlays (ARP's 16 effects) and KICK › MORE › LEVEL's hearing (kick_hear_*: the
 * kick's voice in brk_pic_mem, its RUMBLE's line in pieces; the KICK EQ on a state of its own, the K weighting; with
 * random numbers of its own, the other parts' as before for a seed). Settings in the ranges the FM-1's knobs give,
 * changed while it plays; every block checked: a sample not finite, or past its stage's bound, is a failure (its
 * seed printed: fuzz_engine SEED 1 runs that one alone; the engines' state goes on from seed to seed, as on the FM-1
 * from setting to setting, so a failure may need the seeds before it). The KICK FX's bound is a runaway's (KFX_BOUND,
 * 4096: its EQ and the slots may lift the kick by +60 dB, the chain's limiter after them; 52.9 at most over seeds
 * 1-600, 16 Dec 2026), the others a level's. The environment
 * narrows it: FUZZ_NOX the drums' extras off, FUZZ_NOLAB their labs off, FUZZ_LABRAW the labs' bytes anything (not the
 * pages' ranges), FUZZ_NOV the voices' own settings left, FUZZ_NOKSLOT the kick's slots off, FUZZ_NOKEQ its EQ flat.
 *   cc -std=c99 -O1 -g -fsanitize=address,undefined -Iapp/dsp tests/engine/fuzz_engine.c app/dsp/{brk,brk_fx,brk_synth,
 *      adpcm,kick,perc,ovl,brk_math}.c -lm -o fuzz_engine && ./fuzz_engine [SEED [N]] */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "brk.h"
#include "brk_fx.h"
#include "brk_synth.h"
#include "kick.h"
#include "perc.h"
#include "ovl.h"

#define BLK 256u
#ifndef KFX_BOUND
#define KFX_BOUND 4096.0f
#endif
static uint32_t rs = 1u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static int32_t ri(int32_t lo, int32_t hi) { return lo + (int32_t)(rnd() % (uint32_t)(hi - lo + 1)); }
static float rf(float lo, float hi) { return lo + (hi - lo) * (float)(rnd() & 0xFFFFFFu) / 16777215.0f; }
static int chance(uint32_t pct) { return rnd() % 100u < pct; }

static int fails, cur_seed;
static const char *cur_what;
static float worst[8];
enum { W_KICK, W_PERC, W_FX, W_KFX, W_BRK, W_OVL, W_HEAR, W_HEQ, W_N };
static const char *const WN[W_N] = {"kick", "drums", "fx chain", "kick fx", "break", "overlays", "level",
                                    "level eq"};

static int check(uint32_t w, const float *x, uint32_t n, float lim, uint32_t blk)
{
    uint32_t i;
    for (i = 0; i < n; i++) {
        float a = fabsf(x[i]);
        if (!isfinite(x[i]) || a > lim) {
            if (fails < 40)
                printf("FAIL %s (%s): seed %d block %u sample %u = %g (bound %g)\n", WN[w], cur_what, cur_seed,
                       (unsigned)blk, (unsigned)i, (double)x[i], (double)lim);
            fails++;
            return 1;
        }
        if (a > worst[w])
            worst[w] = a;
    }
    return 0;
}

/* ---------------------------------------------------------------- the kick --- */
static int16_t rumble[4096];
static void rand_kick(kick_t *k)
{
    uint32_t l;
    kick_preset(k, (uint32_t)ri(0, KICK_PRESETS - 1));
    if (chance(70))
        for (l = 0; l < KICK_LAYERS; l++) {
            kick_layer_t *y = &k->l[l];
            if (chance(60)) {
                y->level = chance(15) ? 0.0f : rf(0, 1);
                y->pitch = rf(0, 1);
                y->decay = rf(0, 1);
                y->tone = rf(0, 1);
            }
            if (chance(40)) {
                y->fx = (uint8_t)ri(0, KICK_FX - 1);
                y->fa = rf(0, 1);
                y->fb = rf(0, 1);
                y->wet = rf(0, 1);
            }
        }
    if (chance(60))
        k->intensity = rf(0, 1);
    k->volume = rf(0.3f, 1.0f);
    if (chance(50)) KICK_TERROR(k) = (uint8_t)ri(0, 100);
    if (chance(40)) KICK_TERROR2(k) = (uint8_t)ri(0, 100);
    if (chance(40)) KICK_T_SUB(k) = (uint8_t)(int8_t)ri(-50, 50);
    if (chance(40)) KICK_T_FIZZ(k) = (uint8_t)(int8_t)ri(-50, 50);
    if (chance(40)) KICK_T_SUS(k) = (uint8_t)(int8_t)ri(-50, 50);
    if (chance(40)) KICK_T2_SUB(k) = (uint8_t)(int8_t)ri(-50, 50);
    if (chance(40)) KICK_T2_SCREAM(k) = (uint8_t)(int8_t)ri(-50, 50);
    if (chance(40)) KICK_T2_PUSH(k) = (uint8_t)(int8_t)ri(-50, 50);
    if (chance(40)) KICK_T_DRIVE(k) = (uint8_t)(int8_t)ri(-50, 50);
    if (chance(40)) KICK_T_TYPE(k) = (uint8_t)ri(0, KICK_T_TYPES - 1);
    if (chance(40)) KICK_T_SCREECH(k) = (uint8_t)ri(0, 100);
    if (chance(40)) KICK_T_TAIL(k) = (uint8_t)(int8_t)ri(-50, 50);
}
static void rand_kick_more(void)
{
    int8_t syn[KS_N];
    kick_lab_t lab;
    kick_x2_t x2;
    kick_px_t px;
    kick_wr_t wr;
    kick_wv_t wv;
    kick_ps_t ps;
    uint32_t i;
    for (i = 0; i < KS_N; i++)
        syn[i] = (int8_t)(chance(50) ? ri(-50, 50) : 0);
    kick_set_synth(syn);
    memset(&lab, 0, sizeof lab);
    if (chance(60)) {
        lab.mode = (uint8_t)ri(0, KTM_N - 1);
        lab.note = (uint8_t)(chance(50) ? ri(0, 24) : 0);
        lab.curve = (uint8_t)ri(0, 2);
        lab.end = (uint8_t)(chance(40) ? ri(0, KICK_END_MAX) : 0);
        lab.filt = (uint8_t)(chance(40) ? ri(0, 100) : 0);
        lab.ftime = (uint8_t)ri(0, 100);
        lab.drive = (uint8_t)(chance(40) ? ri(0, 100) : 0);
        lab.cross = (uint8_t)ri(0, 100);
        lab.fade = (uint8_t)ri(0, 100);
        lab.amt = (uint8_t)ri(0, 100);
    }
    if (chance(20)) {                    /* STACK: another kick's attack */
        kick_t a;
        int8_t s2[KS_N];
        kick_lab_t l2;
        rand_kick(&a);
        for (i = 0; i < KS_N; i++)
            s2[i] = (int8_t)ri(-50, 50);
        memset(&l2, 0, sizeof l2);
        l2.mode = (uint8_t)ri(0, KTM_N - 1);
        lab.src = (uint8_t)ri(1, 10);
        kick_set_stack(&a, s2, &l2);
        kick_set_solo((uint32_t)ri(0, 2));
    } else
        kick_set_stack(0, 0, 0);
    kick_set_lab(&lab);
    memset(&x2, 0, sizeof x2);
    if (chance(40)) {
        x2.tok = (uint8_t)ri(0, 100);
        x2.tok_type = (uint8_t)ri(0, KICK_TOK_TYPES - 1);
        x2.tok_pitch = (uint8_t)ri(0, 100);
        x2.tok_len = (uint8_t)ri(0, 100);
    }
    if (chance(30)) {
        x2.gate = (uint8_t)ri(0, KICK_GATES - 1);
        x2.gate_len = (uint8_t)ri(0, 100);
        x2.gate_fade = (uint8_t)ri(0, 100);
    }
    kick_set_x2(&x2);
    memset(&px, 0, sizeof px);
    if (chance(60)) {
        for (i = 0; i < 3; i++)
            px.eq_g[i] = (int8_t)(chance(60) ? ri(-18, 18) : 0);
        px.eq_f[0] = (int8_t)ri(-24, 86);    /* (ui/kick.c KPX_FLO / KPX_FHI: 20 Hz .. 12 kHz) */
        px.eq_f[1] = (int8_t)ri(-59, 51);
        px.eq_f[2] = (int8_t)ri(-87, 24);
        px.eq_q = (int8_t)ri(-8, 12);
        px.eq_qe[0] = (int8_t)ri(-8, 12);
        px.eq_qe[1] = (int8_t)ri(-8, 12);
    }
    if (chance(50)) {
        px.xo = (uint8_t)ri(0, KICK_XO_N);
        px.sg = (int8_t)ri(-50, 50);
        px.sdrv = (uint8_t)ri(0, 100);
        px.sdec = (uint8_t)ri(0, 100);
    }
    kick_set_px(&px);
    memset(&wr, 0, sizeof wr);
    if (chance(40)) {
        wr.type = (uint8_t)ri(0, KICK_WR_TYPES - 1);
        wr.amt = (uint8_t)ri(0, 100);
        wr.tone = (uint8_t)ri(0, 100);
        wr.mix = (uint8_t)ri(0, 100);
    }
    kick_set_wr(&wr);
    memset(&wv, 0, sizeof wv);
    if (chance(60)) {
        wv.pos = (uint8_t)ri(0, KICK_WV_POS);
        wv.tag = (uint8_t)(KICK_WV_TAG | (uint32_t)ri(0, 3));
        wv.scan = (int8_t)ri(-70, 70);
    }
    kick_set_wv(&wv);
    memset(&ps, 0, sizeof ps);
    if (chance(40))
        for (i = 0; i < 4; i++)
            ps.hm[i] = (int8_t)(chance(50) ? ri(-100, 100) : 0);
    if (chance(40)) {
        ps.de[0] = (uint8_t)ri(0, KICK_DE_MODES - 1);
        ps.de[1] = (uint8_t)ri(0, 100);
        ps.de[2] = (uint8_t)ri(0, 100);
        ps.de[3] = (uint8_t)ri(0, 2);
    }
    ps.keq_q[0] = (int8_t)ri(-8, 12);
    ps.keq_q[1] = (int8_t)ri(-8, 12);
    kick_set_ps(&ps);
    kick_set_clean_sub(chance(30) ? rf(0, 1) : 0.0f);
    kick_set_bass(chance(30) ? rf(0, 400) : 0.0f, chance(20) ? rf(0, 1) : 0.0f, rf(0, 1), rf(0, 1));
}
static void fuzz_kick(void)
{
    static float out[BLK], sp[BLK], pm[8];
    kick_t k;
    uint32_t b, nb = (uint32_t)ri(100, 700);
    float bpm = rf(60, 300);
    kick_init();
    kick_rumble_buf(rumble, 4096u);
    rand_kick(&k);
    kick_set(&k);
    rand_kick_more();
    for (b = 0; b < nb; b++) {
        uint16_t at[4];
        uint32_t n = 0, i;
        kick_set_beat((float)BRK_SR * 60.0f / bpm);
        if (chance(3)) {                 /* a knob turned while it plays */
            if (chance(50)) {
                rand_kick(&k);
                kick_set(&k);
            } else
                rand_kick_more();
        }
        if (chance(30)) {
            uint32_t m = (uint32_t)ri(1, 3);
            for (i = 0; i < m; i++)
                at[n++] = (uint16_t)ri(0, BLK - 1);
            for (i = 1; i < n; i++) {    /* rising */
                uint32_t j = i;
                while (j && at[j - 1] > at[j]) {
                    uint16_t t = at[j]; at[j] = at[j - 1]; at[j - 1] = t; j--;
                }
            }
        }
        if (chance(5)) {                 /* VINYL BREAK: the speed falling to a stop */
            float s0 = rf(0, 1), s1 = rf(0, 1);
            for (i = 0; i < BLK; i++)
                sp[i] = s0 + (s1 - s0) * (float)i / (float)BLK;
            kick_speed(sp);
        }
        if (n && chance(20)) {           /* the hits' notes (NTE, BRK SEQ's octaves) */
            for (i = 0; i < n; i++)
                pm[i] = chance(50) ? 0.0f : rf(0.25f, 4.0f);
            kick_pitches(pm);
        }
        kick_render(out, BLK, at, n);
        if (check(W_KICK, out, BLK, 8.0f, b))
            return;
    }
}

/* ------------------------------------------------- KICK › MORE › LEVEL --- */
/* (18 Dec 2026) the kick as LEVEL hears it (ui/kick.c lu_run): a random kick and beat (150 .. 600 ms), heard twice:
 * its RUMBLE's line in one piece, 128 samples a slice, its kick_hc_t made once; then the line in up to KICK_LN_N
 * pieces of any length (none too), anywhere in any order with other samples between them, slices of any length, the
 * kick_hc_t made again at random (a frame's): the same samples bit for bit (kick.h: "the same samples as one line in
 * one piece"), the same hash, nothing written outside the pieces, the engine's own line untouched; finite, the voice
 * within a level's bound, the KICK EQ's within the kick FX's, the K-weighted energy finite. Sometimes the line one
 * sample short: no RUMBLE heard, still all that */
#define HGAP 64u
#define HPOOL (4096u + 2047u + (KICK_LN_N + 1u) * HGAP)
static int16_t hpool[HPOOL];
static uint8_t hin[HPOOL];
static uint32_t hn[4];                   /* kicks heard, with a RUMBLE, its line in 2+ pieces, a sample short */
static float hraw[2][2u * 26460u], heq[BLK];
static int hear_fail(const char *what)
{
    printf("FAIL level: seed %d: %s\n", cur_seed, what);
    fails++;
    return 1;
}
static int hear_run(int r, float spb, uint32_t win, uint32_t *len)
{
    kick_hc_t hc;
    kick_line_t ln;
    uint32_t rl, need, h, beat, i, j;
    float st[10], e = 0.0f;
    h = kick_hear_make(&hc, spb, &rl);
    need = rl & KICK_HEAR_RUM ? rl & ~KICK_HEAR_RUM : 0u;
    ln.np = 0u;
    for (i = 0; i < HPOOL; i++) {
        hpool[i] = 0x5A5A;
        hin[i] = 0u;
    }
    if (need) {                          /* (its line: in one piece; at random in pieces; or one sample short) */
        uint32_t tot = r == 2 ? need - 1u : need + (r ? (uint32_t)ri(0, 2047) : 0u), at = 0u, np, ord[KICK_LN_N];
        np = r == 1 ? (uint32_t)ri(1, KICK_LN_N) : 1u;
        for (j = 0; j < np; j++) {
            ln.n[j] = (uint16_t)(j + 1u == np ? tot - at : (uint32_t)ri(0, (int32_t)(tot - at)));
            at += ln.n[j];
            ord[j] = j;
        }
        for (j = np; r == 1 && j > 1u; j--) {   /* (placed in any order) */
            uint32_t q = (uint32_t)ri(0, (int32_t)j - 1), t = ord[q];
            ord[q] = ord[j - 1u];
            ord[j - 1u] = t;
        }
        at = r == 1 ? (uint32_t)ri(0, HGAP) : 0u;
        for (j = 0; j < np; j++) {
            uint32_t q = ord[j];
            ln.p[q] = hpool + at;
            for (i = 0; i < ln.n[q]; i++) {
                hpool[at + i] = 0;
                hin[at + i] = 1u;
            }
            at += ln.n[q] + (r == 1 ? (uint32_t)ri(1, HGAP) : 0u);
        }
        ln.np = np;
        hn[1] += r == 0;
        hn[2] += np > 1u;
        hn[3] += r == 2;
    }
    hn[0] += r == 0;
    kick_hear_start(rl);
    for (beat = 0; beat < 2u; beat++) {
        uint32_t n = 0u;
        for (j = 0; j < 10u; j++)
            st[j] = 0.0f;
        while (n < win) {
            uint32_t m = r == 1 ? (uint32_t)ri(1, BLK) : 128u;
            float *o = hraw[r == 2 ? 1 : r] + beat * win + n;
            m = m < win - n ? m : win - n;
            if (r == 1 && chance(30)) {  /* (a frame's: made again, the same bytes) */
                uint32_t r2;
                if (kick_hear_make(&hc, spb, &r2) != h || r2 != rl)
                    return hear_fail("kick_hear_make not the same");
            }
            kick_hear(&hc, o, m, &ln);
            if (check(W_HEAR, o, m, 8.0f, beat))
                return 1;
            for (i = 0; i < m; i++)
                heq[i] = o[i];
            brk_fx_kick_eq_on(heq, m, st);
            if (check(W_HEQ, heq, m, KFX_BOUND, beat))
                return 1;
            e += brk_fx_kweight(heq, m, st + 6);
            if (!isfinite(e) || e < 0.0f)
                return hear_fail("energy not finite");
            n += m;
        }
        if (beat || !kick_hear_hit())    /* (lu_run's: a RUMBLE, the second beat, its echoes fed by the first) */
            break;
    }
    for (i = 0; i < HPOOL; i++)
        if (!hin[i] && hpool[i] != 0x5A5A)
            return hear_fail("written outside its line's pieces");
    *len = (beat + 1u) * win;
    return 0;
}
static void fuzz_hear(void)
{
    static int16_t keep_rum[4096];
    uint32_t keep = rs, la, lb, i, w;
    kick_t k;
    float bpm, spb, p[8];
    rs = 0x85EBCA6Bu ^ (uint32_t)cur_seed * 0xC2B2AE35u;   /* (its own: the other parts' numbers as before) */
    if (!rs)
        rs = 1u;
    rand_kick(&k);
    kick_set(&k);
    rand_kick_more();
    for (i = 0; i < 8; i++)
        p[i] = rf(0, 1);
    brk_fx_set_kick_eq(p);
    brk_fx_set_kick_eq_q(ri(-8, 12), ri(-8, 12));
    bpm = rf(40, 300);
    spb = (float)BRK_SR * 60.0f / bpm;
    w = (uint32_t)spb;                   /* (lu_measure's beat: 150 .. 600 ms) */
    w = w < BRK_SR * 15u / 100u ? BRK_SR * 15u / 100u : w > BRK_SR * 6u / 10u ? BRK_SR * 6u / 10u : w;
    memcpy(keep_rum, rumble, sizeof rumble);
    if (!hear_run(0, spb, w, &la) && !hear_run(1, spb, w, &lb)) {
        if (la != lb || memcmp(hraw[0], hraw[1], la * sizeof(float))) {
            char t[96];
            for (i = 0; i < la && i < lb && hraw[0][i] == hraw[1][i]; i++)
                ;
            snprintf(t, sizeof t, "in pieces not the same samples (sample %u of %u / %u)", (unsigned)i,
                     (unsigned)la, (unsigned)lb);
            (void)hear_fail(t);
        } else if (chance(25))
            (void)hear_run(2, spb, w, &lb);
    }
    if (memcmp(keep_rum, rumble, sizeof rumble))
        (void)hear_fail("the engine's own RUMBLE line written");
    rs = keep;
}

/* ----------------------------------------------------------- the drums --- */

/* the LAB pages' ranges (copied from ui/perc.c: the snare's SNL_*, the hat's and the clap's XL_*) */
static const int8_t SNL_LO[PL_N] = {0, 0, 0, 0, 0, -24, -50, -50, -40, 0, 0, -50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static const int8_t SNL_HI[PL_N] = {100, 100, 100, 100, SNW_N - 1, 19, 50, 50, 40, 100, 100, 50,
                                    100, 100, 100, 100, 40, 100, 8, 1, 100, 100, 100, SNC_N - 1};
static const int8_t XL_LO[2][PL_N] = {{0, -50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, -50, -50, -40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
static const int8_t XL_HI[2][PL_N] = {
    {HHW_N - 1, 50, 100, 6, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, SNC_N - 1, 0, 0, 0, 0},
    {8, CPS_N - 1, 50, 50, 40, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, SNC_N - 1, 0, 0, 0, 0}};

static void rand_perc(perc_t *p)
{
    uint32_t v, i;
    perc_defaults(p);
    for (v = 0; v < PERC_VOICES; v++) {
        perc_voice_t *x = &p->v[v];
        if (chance(30))
            perc_preset(x, v, (uint32_t)ri(0, PERC_PRESETS - 1));
        if (!getenv("FUZZ_NOV") && chance(70)) {
            x->level = rf(0, 1); x->tune = rf(0, 1); x->decay = rf(0, 1);
            x->tone = rf(0, 1); x->snap = rf(0, 1); x->drive = rf(0, 1);
        }
    }
    p->volume = rf(0, 1);
    for (v = 0; v < PERC_VOICES; v++) {
        uint8_t x[PX_N], l[PL_N];
        memset(x, 0, sizeof x);
        if (!getenv("FUZZ_NOX") && chance(60)) {
            x[PX_DROP] = (uint8_t)ri(0, 100);
            x[PX_DTIME] = (uint8_t)ri(0, 100);
            x[PX_DIRT] = (uint8_t)ri(0, DIRT_N - 1);
            x[PX_LIFT] = (uint8_t)ri(0, 100);
            x[PX_ROOM] = (uint8_t)ri(0, 100);
        }
        perc_set_x(v, x);
        memset(l, 0, sizeof l);
        if (!getenv("FUZZ_NOLAB") && chance(50))
            for (i = 0; i < PL_N; i++)
                if (chance(40)) {        /* (the ranges the pages give, ui/perc.c SNL_* / XL_*; FUZZ_LABRAW: any byte) */
                    const int8_t *lo = v == PV_SNARE ? SNL_LO : XL_LO[v == PV_CLAP],
                                 *hi = v == PV_SNARE ? SNL_HI : XL_HI[v == PV_CLAP];
                    l[i] = getenv("FUZZ_LABRAW") ? (uint8_t)ri(0, 255) : (uint8_t)(int8_t)ri(lo[i], hi[i]);
                }
        perc_set_lab(v, l);
    }
}
static void fuzz_perc(void)
{
    static float out[BLK];
    perc_t p;
    uint32_t b, nb = (uint32_t)ri(100, 600);
    perc_init();
    rand_perc(&p);
    perc_set(&p);
    for (b = 0; b < nb; b++) {
        uint16_t at[6];
        uint8_t who[6];
        uint32_t n = 0, i;
        if (chance(2)) {
            rand_perc(&p);
            perc_set(&p);
        }
        if (chance(35)) {
            uint32_t m = (uint32_t)ri(1, 4), pos = 0;
            for (i = 0; i < m && pos < BLK; i++) {
                pos += (uint32_t)ri(0, 80);
                if (pos >= BLK)
                    break;
                at[n] = (uint16_t)pos;
                who[n++] = (uint8_t)(ri(0, PERC_VOICES - 1) | (chance(20) ? 8 : 0));   /* (bit 3: the hat open) */
            }
        }
        perc_render(out, BLK, at, who, n);
        if (check(W_PERC, out, BLK, 8.0f, b))
            return;
    }
}

/* ---------------------------------------------------------- the effects --- */
static int16_t dly[32768];
static void rand_slot(brk_fxslot_t *s, int kick)
{
    int t;
    do
        t = ri(0, BRK_NFXT - 1);
    while (kick && (t == FXT_REVERB || t == FXT_DELAY));
    brk_fx_slot_defaults(s, t);
    s->on = (uint8_t)(chance(80) ? 1 : 0);
    if (chance(70)) {
        s->p[0] = rf(0, 1); s->p[1] = rf(0, 1); s->p[2] = rf(0, 1);
        s->mix = rf(0, 1);
    }
}
static void rand_fx(void)
{
    brk_fx_t p;
    uint32_t i;
    brk_fx_defaults(&p);
    for (i = 0; i < BRK_FX_SLOTS; i++)
        if (chance(70))
            rand_slot(&p.slot[i], 0);
    p.wet = rf(0, 1);
    p.dj = chance(50) ? 0.0f : rf(-1, 1);
    p.flt_target = rf(-1, 1); p.flt_res = rf(0, 0.95f); p.flt_speed = rf(0, 1);
    p.dub_div = (uint8_t)ri(0, BRK_DUB_DIVS - 1);
    p.dub_fb = rf(0, 0.95f); p.dub_tone = rf(0, 1); p.dub_mix = rf(0, 1);
    brk_fx_set(&p);
    for (i = 0; i < BRK_FX_SLOTS; i++) {
        if (chance(30)) {
            brk_mbc_t m;
            uint32_t j;
            brk_mbc_defaults(&m);
            for (j = 0; j < MB_BANDS; j++) {
                m.thr[j] = rf(0, 1); m.ratio[j] = rf(0, 1); m.att[j] = rf(0, 1);
                m.rel[j] = rf(0, 1); m.gain[j] = rf(0, 1);
            }
            m.xlo = rf(0, 1); m.xhi = rf(0, 1); m.knee = rf(0, 1); m.out = rf(0, 1);
            m.solo = (uint8_t)ri(0, MB_BANDS);
            brk_fx_set_mbc(i, &m);
        }
        if (chance(30)) {
            brk_fxx_t x;
            uint32_t j;
            memset(&x, 0, sizeof x);
            for (j = 0; j < sizeof x; j++)
                ((uint8_t *)&x)[j] = (uint8_t)ri(0, 100);
            brk_fx_set_fxx(i, &x);
        }
    }
    for (i = 0; i < BRK_KFX_SLOTS; i++) {
        brk_fxslot_t s;
        memset(&s, 0, sizeof s);
        if (chance(60))
            rand_slot(&s, 1);
        if (getenv("FUZZ_NOKSLOT"))
            s.on = 0u;
        brk_fx_set_kick_slot(i, &s);
    }
    {
        float e[8];
        for (i = 0; i < 8; i++)
            e[i] = getenv("FUZZ_NOKEQ") ? 0.5f : rf(0, 1);
        brk_fx_set_kick_eq(e);
        brk_fx_set_kick_eq_q(ri(-8, 12), ri(-8, 12));
    }
    brk_fx_drum_type((uint32_t)ri(0, 3));
    brk_fx_brk_type((uint32_t)ri(0, 3));
    brk_fx_reso((uint32_t)ri(0, 100));
    brk_fx_tempo(rf(60, 300));
    brk_fx_flt_thru((uint32_t)ri(0, 2));
    brk_fx_kill_echo(chance(20) ? (uint32_t)ri(1, BRK_DUB_DIVS) : 0u);
    brk_fx_tail(chance(15) ? 1u : 0u);
}
static void fuzz_fx(void)
{
    static float in[BLK], drums[BLK], echo[BLK], verb[BLK], kick[BLK], l[BLK], r[BLK];
    uint32_t b, nb = (uint32_t)ri(200, 800), i;
    float ph = 0.0f, f = rf(30, 5000), lvl = rf(0, 1.2f);
    brk_fx_init();
    brk_fx_delay_buffer(dly, 32768u);
    rand_fx();
    for (b = 0; b < nb; b++) {
        uint32_t pads = 0;
        int late = chance(50);
        if (chance(2))
            rand_fx();
        if (chance(5)) {
            f = rf(30, 8000);
            lvl = chance(10) ? 0.0f : rf(0, 1.5f);
        }
        for (i = 0; i < BLK; i++) {
            float nz = rf(-1, 1);
            ph += f / (float)BRK_SR;
            if (ph > 1.0f)
                ph -= 1.0f;
            in[i] = lvl * (0.6f * sinf(6.2831853f * ph) + 0.4f * nz);
            drums[i] = lvl * 0.5f * rf(-1, 1);
            kick[i] = lvl * sinf(6.2831853f * ph * 0.25f);
            echo[i] = chance(10) ? in[i] : 0.0f;
            verb[i] = chance(10) ? in[i] : 0.0f;
        }
        if (chance(20))
            pads = 1u << ri(0, BRK_NPADS - 1);
        brk_fx_kick_eq(kick, BLK);       /* (the render's order, app.c: the KICK EQ, the kick's slots, then HOME's
                                          * DRUM FLT on the kick and the drums: brk_fx_kick_dj here too ran dj_k twice a
                                          * block, the EQ's gain fed back through its state, a runaway of the fuzzer's) */
        brk_fx_kick(kick, BLK);
        if (check(W_KFX, kick, BLK, KFX_BOUND, b))   /* (a runaway's bound: the KICK EQ's three bands and LEVEL
                                                      * +12 dB each, the shelves' Q up to 5.7, the slots) */
            return;
        brk_fx_drums_dj(kick, drums, BLK, chance(50) ? 0.0f : rf(-1, 1));
        brk_fx_late_limit((uint32_t)late);
        brk_fx_process(in, chance(50) ? drums : 0, echo, verb, chance(50) ? drums : 0, l, r, BLK, pads);
        if (late)
            brk_fx_add_dry(l, r, kick, kick, BLK);
        if (check(W_FX, l, BLK, 4.0f, b) || check(W_FX, r, BLK, 4.0f, b))
            return;
        if (chance(1))
            brk_fx_overload();
    }
    brk_fx_delay_buffer(0, 0u);
}

/* ----------------------------------------------------------- the break --- */
static int16_t pcm[2][300000];
static brk_break_t bb[2];
static void rand_break_settings(void)
{
    uint32_t i;
    brk_tempo(rf(40, 300));
    brk_pitch(chance(50) ? 0.0f : rf(-24, 24));
    brk_pitch_mode(chance(30), rf(5, 80));
    brk_half_master(chance(50));
    brk_half_time(chance(60) ? 0 : ri(1, 3));
    brk_swing(rf(0.5f, 0.75f));
    brk_gate(chance(60) ? 1.0f : rf(0.05f, 1.0f));
    brk_snap(rf(0.0f, 1.0f));
    brk_chaos(chance(50) ? 0u : (uint32_t)ri(0, 100) | (uint32_t)(chance(50) ? ri(0, 13) : 0) << 8 |
              (uint32_t)ri(0, 100) << 16 | (uint32_t)ri(0, 255) << 24);
    brk_chaos2(chance(50) ? 0u : (uint32_t)ri(0, 1023));
    brk_bcore(chance(60) ? 0u : (uint32_t)ri(0, BRK_BC_SCHEMES) | (uint32_t)ri(0, BRK_BC_MOVES) << 8 |
              (uint32_t)ri(0, 7) << 16 | (uint32_t)ri(0, 3) << 24 | (uint32_t)ri(0, 2) << 26);
    for (i = 0; i < 4; i++) {
        uint32_t st = chance(20) ? (uint32_t)ri(1, 15) : (uint32_t)(chance(50) ? 16 : chance(50) ? 32 : 64);
        brk_poly(i, st | (uint32_t)ri(0, BRK_PL_RATES - 1) << 8);
        brk_poly_steps(i, 0u, rnd());
        brk_poly_steps(i, 1u, rnd());
    }
    brk_poly(4, (uint32_t)(chance(50) ? 16 : 64));
    for (i = 0; i < 16; i++)
        brk_poly_fx(i, chance(40) ? rnd() : 0u);
    brk_poly_mix(chance(50) ? 0u : (1u | (uint32_t)ri(0, 1) << 1 | (uint32_t)ri(0, 3) << 2 | (uint32_t)ri(0, 100) << 8));
    {
        brk_padset_t p;
        brk_padset_defaults(&p);
        if (chance(60)) {
            for (i = 0; i < 3; i++)
                p.roll_div[i] = (uint8_t)ri(0, BRK_ROLL_DIVS - 1);
            p.frz_len = (uint8_t)ri(0, 3);
            p.gate_div = (uint8_t)ri(0, BRK_GATE_DIVS - 1);
            p.roll_level = (uint8_t)ri(5, 100);
            p.rsv[1] = (uint8_t)(BRK_RS_TAG | (uint32_t)ri(0, 63));
            p.roll_decay = rf(-0.9f, 0.9f);
            p.roll_pitch = rf(-12, 12);
            p.rev_speed = rf(0.5f, 2.0f);
            p.frz_pitch = rf(-12, 12);
            p.half_speed = rf(0.25f, 0.75f);
            p.stop_beats = rf(0.25f, 16.0f);
            p.spin_steps = rf(0.25f, 8.0f);
            p.gate_len = rf(0.1f, 0.9f);
            p.rnd_amount = rf(0, 1);
            p.rnd_pitch = rf(0, 12);
        }
        brk_padset(&p);
    }
    for (i = 0; i < BRK_KEYS; i++) {
        brk_keyset_t k;
        brk_keyset_defaults(&k);
        if (chance(40)) {
            k.len = (uint8_t)ri(0, BRK_KEY_LENS - 1);
            k.pitch = (int8_t)ri(-12, 12);
            k.start = (uint8_t)(ri(0, 15) << 4);
            k.mode = (uint8_t)ri(0, BRK_KEY_MODES - 1);
        }
        brk_keyset(i, &k);
    }
    for (i = 0; i < 16; i++) {
        brk_slicefx_t f;
        brk_slicefx_defaults(&f);
        brk_slicefx(i, &f);
    }
    for (i = 0; i < BRK_MAX_STEPS; i++) {
        brk_step_t s;
        brk_step_get(i, &s);
        if (chance(40)) {
            s.slice = (int8_t)ri(-1, 15);
            s.on = (uint8_t)ri(0, 1);
            s.pitch = (int8_t)(chance(70) ? 0 : ri(-24, 24));
            s.flags = (uint8_t)(rnd() & 0x0Fu);
            s.ratchet = (uint8_t)ri(1, 4);
            s.prob = (uint8_t)(chance(70) ? 100 : ri(0, 100));
            s.rsv[0] = (uint8_t)(chance(80) ? 0 : ri(0, 9));
        }
        brk_step_set(i, &s);
    }
    brk_role_gain(chance(50) ? 1.0f : rf(0, 4), chance(50) ? 1.0f : rf(0, 4), chance(50) ? 1.0f : rf(0, 4));
    brk_role_onkick((uint32_t)ri(0, 2), rnd(), rnd());
    brk_split_disp(chance(30), rnd(), rf(0, 2));
    brk_vinyl(chance(5));
}
static void fuzz_brk(void)
{
    static float out[BLK];
    static float e[BLK], v[BLK], dp[BLK];
    uint32_t b, nb = (uint32_t)ri(400, 1500), s0 = (uint32_t)ri(0, (int32_t)brk_synth_count() - 1);
    uint32_t s1 = (uint32_t)ri(0, (int32_t)brk_synth_count() - 1);
    brk_init();
    brk_synth_style(pcm[0], BRK_SR, s0, &bb[0]);
    brk_synth_style(pcm[1], BRK_SR, s1, &bb[1]);
    brk_auto_roles(&bb[0]);
    brk_auto_roles(&bb[1]);
    brk_set_break(&bb[0]);
    brk_seed(rnd());
    rand_break_settings();
    brk_play(1);
    for (b = 0; b < nb; b++) {
        uint32_t x = rnd() % 1000u;
        if (x < 6)
            rand_break_settings();
        else if (x < 40)
            brk_pad(ri(0, BRK_NPADS - 1), ri(0, 1));
        else if (x < 70)
            brk_key(ri(0, 15), ri(0, 1));
        else if (x < 74)
            brk_swap_at_loop(&bb[rnd() & 1u]);
        else if (x < 76)
            brk_swap_break(&bb[rnd() & 1u]);
        else if (x < 80)
            brk_bcore_fire();
        else if (x < 83)
            brk_rewind();
        else if (x < 85)
            brk_play(ri(0, 1));
        else if (x < 87)
            brk_mute(ri(0, 1));
        else if (x < 89)
            brk_sync((uint32_t)ri(0, 4000), rf(-0.01f, 0.05f));
        else if (x < 90)
            brk_reset();
        else if (x < 92) {
            uint32_t lo = (uint32_t)ri(0, (int32_t)bb[0].len), hi = lo + (uint32_t)ri(0, 30000);
            brk_guard((int32_t)lo, (int32_t)hi);
        } else if (x < 93)
            brk_guard(0, 0x7FFFFFFF);
        else if (x < 95)
            brk_tempo(rf(40, 300));
        brk_duck_part(chance(50) ? dp : 0, (uint32_t)ri(0, 4));
        brk_render(out, BLK);
        if (check(W_BRK, out, BLK, 16.0f, b))
            return;
        brk_sends(e, v);
        if (check(W_BRK, e, BLK, 16.0f, b) || check(W_BRK, v, BLK, 16.0f, b) || check(W_BRK, dp, BLK, 16.0f, b))
            return;
        {
            uint16_t off[64];
            uint8_t idx[64];
            brk_status_t st;
            brk_step_events(off, idx, 64u);
            brk_clock_ticks(off, 64u);
            brk_hit_events(off, idx, 64u);
            brk_status(&st);
        }
    }
    brk_play(0);
}

/* -------------------------------------------------------- the overlays --- */
static int16_t oline[2u * OVL_LINE];
static void fuzz_ovl(void)
{
    static float l[BLK], r[BLK];
    uint8_t amt[OVL_N];
    uint32_t b, nb = (uint32_t)ri(200, 600), i, on = 0;
    float beat = 0.0f, spb = rf(5000, 60000);
    ovl_init(oline);
    for (b = 0; b < nb; b++) {
        if (b == 0 || chance(5)) {
            on = chance(10) ? 0u : rnd() & ((1u << OVL_N) - 1u);
            for (i = 0; i < OVL_N; i++)
                amt[i] = (uint8_t)ri(0, 100);
            ovl_set(on, amt, (uint32_t)ri(0, 3), (uint32_t)ri(0, 255));
        }
        for (i = 0; i < BLK; i++)
            l[i] = r[i] = rf(-1, 1) * (chance(1) ? 0.0f : 0.7f);
        ovl_process(l, r, BLK, beat, spb, chance(30) ? rnd() & 0xFFFFu : 0xFFFFu);
        beat += (float)BLK / spb;
        if (beat >= 256.0f)
            beat -= 256.0f;
        if (check(W_OVL, l, BLK, 8.0f, b) || check(W_OVL, r, BLK, 8.0f, b))
            return;
    }
}

int main(int argc, char **argv)
{
    int s0 = argc > 1 ? atoi(argv[1]) : 1, n = argc > 2 ? atoi(argv[2]) : 200, s, w;
    for (s = s0; s < s0 + n; s++) {
        int f0 = fails;
        cur_seed = s;
        rs = 0x9E3779B9u ^ (uint32_t)s * 2654435761u;
        if (!rs)
            rs = 1u;
        cur_what = "kick"; fuzz_kick();
        cur_what = "level"; fuzz_hear();
        cur_what = "drums"; fuzz_perc();
        cur_what = "fx"; fuzz_fx();
        cur_what = "break"; fuzz_brk();
        cur_what = "overlays"; fuzz_ovl();
        if (fails != f0 && argc > 2)
            printf("seed %d: %d failures\n", s, fails - f0);
    }
    for (w = 0; w < W_N; w++)
        printf("%-9s max %.3f\n", WN[w], (double)worst[w]);
    printf("level: %u kicks heard, %u with a RUMBLE (%u in 2+ pieces, %u a sample short)\n", (unsigned)hn[0],
           (unsigned)hn[1], (unsigned)hn[2], (unsigned)hn[3]);
    printf("%d seeds from %d: %d failures\n", n, s0, fails);
    return fails != 0;
}
