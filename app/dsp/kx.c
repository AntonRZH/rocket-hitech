/* SPDX-License-Identifier: MPL-2.0 */
/* LOAF KICKER 2's kick engine (kx.h). Built only with LB_KICKER2: an empty unit elsewhere, so the public firmware and
 * the other editions stay byte for byte as they were */
#define BRK_ENGINE 1                     /* (the maths inlined into the per-sample code, as kick.c's) */
#include "kx.h"
#if LB_KICKER2
#include "brk.h"
#include "brk_math.h"

const uint8_t KX_MAX[KX_NP] = {
    KXA_N - 1u, 100, 100, 100,  72, 100, 100, 36,  100, 100, 100, 100,  100, KXS_N - 1u, 100, KXS_N - 1u,
    100, 36, 100, 100,  100, 100, 100, 100,  100, 100, 100, 1,  100, 24, 24, 100};

/* the built-ins (19 Dec 2026, a first set to start from, FLEXOR to say by ear): ATTACK, PITCH, BODY, DRIVE, TONE, FILTER,
 * SUB, OUT, as kx.h's order */
const char *const KX_PRESET_NAME[KX_PRESETS] = {"909 RAW", "909 DIRT", "EARLY HC", "GABBER", "HARDCORE", "TERROR",
    "SPEEDCORE", "INDUSTRIAL", "DOOM", "FRENCHCORE", "UPTEMPO", "RAW ZAAG", "SUB BRUTE", "CRUSH"};
static const uint8_t KX_PRE[KX_PRESETS][KX_NP] = {
    {KXA_CLICK, 35, 25, 55,  26, 45, 35, 7,   0, 12, 42, 15,  0, KXS_SOFT, 0, KXS_SOFT,   50, 12, 0, 50,
     100, 0, 50, 40,  0, 0, 0, 0,   80, 12, 12, 0},
    {KXA_CLICK, 40, 25, 60,  26, 45, 35, 7,   0, 20, 48, 30,  35, KXS_SOFT, 0, KXS_SOFT,  55, 12, 0, 50,
     85, 10, 50, 40,  0, 0, 0, 0,   80, 14, 12, 20},
    {KXA_CLICK, 40, 30, 60,  30, 50, 40, 9,   0, 25, 52, 40,  60, KXS_SOFT, 55, KXS_HARD, 60, 26, 20, 50,
     80, 20, 55, 50,  0, 0, 0, 0,   75, 14, 12, 30},
    {KXA_CLICK, 30, 20, 50, 32, 55, 40, 8,
     10, 28, 55, 40, 70, KXS_HARD, 50, KXS_SOFT, 58, 28, 15, 55,
     78, 25, 50, 60, 30, 45, 20, 0, 75, 15, 12, 40},
    {KXA_ZAP, 60, 40, 65, 36, 50, 30, 6,
     20, 30, 58, 70, 75, KXS_SOFT, 60, KXS_FOLD, 62, 20, 30, 60,
     82, 30, 60, 55, 60, 55, 30, 0, 78, 14, 13, 50},
    {KXA_SLAP, 70, 30, 70,   48, 40, 25, 11,  30, 12, 40, 80, 85, KXS_HARD, 40, KXS_SOFT, 65, 22, 35, 45,
     90, 15, 55, 30,  40, 60, 30, 0, 80, 12, 14, 60},
    {KXA_NOISE, 60, 15, 80,  40, 30, 20, 12,  30, 5, 30, 90,  90, KXS_HARD, 30, KXS_BITS, 70, 20, 40, 50,
     95, 10, 50, 20,  30, 60, 20, 0, 80, 12, 14, 70},
    {KXA_METAL, 55, 45, 55, 30, 55, 40, 5,
     40, 30, 55, 50, 70, KXS_FOLD, 50, KXS_ASYM, 45, 26, 25, 60,
     60, 70, 70, 60, 55, 55, 30, 0, 78, 13, 10, 40},
    {KXA_THUMP, 50, 50, 30,  24, 65, 45, 3,   10, 60, 70, 40, 50, KXS_SOFT, 30, KXS_SOFT, 40, 18, 0, 60,
     55, 30, 55, 70,  80, 50, 20, 0, 80, 16, 10, 30},
    {KXA_ZAP, 55, 35, 60, 30, 50, 30, 8,
     40, 34, 60, 60, 80, KXS_SINE, 60, KXS_HARD, 60, 24, 30, 60,
     75, 45, 60, 70, 55, 55, 30, 0, 76, 14, 12, 50},
    {KXA_SLAP, 65, 35, 60, 40, 45, 25, 9,
     60, 28, 55, 75, 85, KXS_ASYM, 70, KXS_FOLD, 68, 24, 35, 65,
     80, 55, 65, 50, 60, 60, 40, 0, 76, 13, 13, 60},
    {KXA_CLICK, 50, 20, 70, 30, 45, 30, 7,
     75, 30, 55, 50, 60, KXS_HARD, 50, KXS_SOFT, 55, 20, 30, 55,
     70, 65, 60, 50, 50, 55, 30, 0, 76, 14, 12, 50},
    {KXA_ZAP, 70, 30, 70, 36, 45, 30, 5,
     0, 32, 60, 60, 60, KXS_HARD, 40, KXS_SOFT, 60, 18, 40, 50,
     80, 20, 55, 40, 90, 70, 40, 0, 80, 16, 12, 40},
    {KXA_NOISE, 50, 25, 70,  30, 45, 30, 7,   20, 30, 50, 50, 70, KXS_BITS, 40, KXS_HARD, 60, 18, 20, 55,
     85, 20, 55, 40,  50, 55, 20, 0, 76, 13, 12, 50}};

BRK_COLD void kx_preset(kx_t *k, uint32_t i)
{
    uint32_t j;
    for (j = 0; j < KX_NP; j++)
        k->p[j] = KX_PRE[i % KX_PRESETS][j];
}

#define SR ((float)BRK_SR)
#define CTL 16u                          /* the envelopes' control rate: every 16 samples, ramped between */

BRK_COLD float kx_note_hz(uint32_t v)
{
    return 440.0f * brk_exp2f_c(((float)(KX_NOTE0 + (int32_t)v) - 69.0f) / 12.0f);
}
static float pw(float base, uint32_t v)  /* base ^ (v / 100) */
{
    return brk_exp2f_c(brk_log2f_c(base) * (float)v * 0.01f);
}
BRK_COLD float kx_ms(uint32_t what, uint32_t v)
{
    switch (what) {
    case KX_ALEN: return 0.5f * pw(120.0f, v);
    case KX_PTIME: return 2.0f * pw(300.0f, v);
    case KX_HOLD: return 1500.0f * (float)(v * v) * 1e-4f;
    case KX_REL: return 5.0f * pw(400.0f, v);
    default: return 2.0f * pw(500.0f, v);   /* KX_FTIME */
    }
}
BRK_COLD float kx_hz(uint32_t what, uint32_t v)
{
    switch (what & 0xFFu) {
    case KX_ATONE:
        switch (what >> 8) {
        case KXA_ZAP: return 400.0f * pw(30.0f, v);
        case KXA_NOISE: return 200.0f * pw(60.0f, v);
        case KXA_SLAP: return 200.0f * pw(20.0f, v);
        case KXA_METAL: return 300.0f * pw(20.0f, v);
        case KXA_THUMP: return 60.0f * pw(8.0f, v);
        default: return 800.0f * pw(20.0f, v);   /* CLICK */
        }
    case KX_MIDF: return 150.0f * pw(27.0f, v);
    case KX_LCUT: return v ? 20.0f * pw(20.0f, v) : 0.0f;
    case KX_CUT: return 60.0f * pw(300.0f, v);
    default: return v ? 30.0f * pw(8.333f, v) : 0.0f;   /* KX_SPLIT */
    }
}

/* the settings worked out (a block at most, when they change) */
typedef struct {
    float note, pst, ptn, pk;            /* the NOTE's Hz; START (semitones); 1 / TIME's samples; CURVE's power */
    float wave;
    uint32_t hold;                       /* samples */
    float rel;                           /* RELEASE's factor a sample */
    float pu, pud;                       /* PUNCH's extra gain, its factor a sample */
    uint32_t at;                         /* ATTACK's type */
    float al, ad, af, atr, acl;          /* its level, factor a sample, tone (Hz / SR), the ZAP and SLAP's 1 / samples,
                                          * the CLICK's one-pole */
    uint32_t alen;
    float ag, ak;                        /* the NOISE's band (TPT SVF g, k) */
    float g1, g2;                        /* the drives (0: the stage off) */
    uint32_t t1, t2;
    float mb0, mb1, mb2, ma1, ma2;       /* the MID bell (0 dB: off, mon 0) */
    uint32_t mon;
    float lc;                            /* LOW CUT's one-pole (0 off) */
    float mv, mvn;                       /* MOVE: octaves of drive at the tail's end, 1 / its samples */
    uint32_t fon;                        /* the FILTER at work */
    float fc, fk, fo, fd16;              /* its cutoff (Hz), 1 / Q, the envelope's octaves, its factor a control tick */
    float sl, sg, sgn, so;               /* SUB's level, its drive, 1 / tanh(drive), its pitch factor */
    uint32_t son, spl;                   /* a sub at all; the SPLIT at work */
    float sp_g, sp_d;                    /* SPLIT's high-pass (TPT SVF g, its 1 / (1 + g (g + k)), k sqrt 2) */
    float lo_a, lo_g, hi_a, hi_g;        /* the shelves: one-poles' a, the gain - 1 */
    float cg, cgn;                       /* CLIP's drive and 1 / tanh(drive) (0: off) */
    float vol;
} kc_t;

typedef struct {
    uint32_t t;
    float ph, sph, dph, ddph;            /* the body's phase (turns), the sub's, the step a sample and its ramp */
    float e, pe, ea;                     /* the amplitude, PUNCH's and ATTACK's envelopes */
    float a1, a2, af, afr, last_n;       /* the attack's phases (ZAP, SLAP, METAL), its frequency and sweep, a filter */
    float an1, an2;                      /* the NOISE's band's states */
    uint32_t rnd;
    float pm;                            /* the hit's pitch factor */
    float mvf, dmvf;                     /* MOVE's drive factor, ramped */
    float fg, dfg, fe;                   /* the filter's g, ramped; its envelope */
    float f1, f2;                        /* the filter's states */
    float lcs, m1, m2;                   /* LOW CUT's state, the MID bell's */
    float dcx, dcy;                      /* the DC blocker */
    float s1, s2;                        /* SPLIT's states */
    float los, his;                      /* the shelves' */
    float dk, last;                      /* the declick, the last sample out */
    uint32_t on;
} kv_t;

BRK_INL float tanh_r(float x)            /* tanh by a rational (2 %), flat past 3 */
{
    float x2;
    x = brk_clampf(x, -3.0f, 3.0f);
    x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}
BRK_INL float shape(uint32_t t, float x)
{
    if (t == KXS_SOFT)
        return tanh_r(x);
    if (t == KXS_HARD)
        return brk_clampf(x, -1.0f, 1.0f);
    if (t == KXS_FOLD) {                 /* a triangle fold: 1 at 1, 0 at 2, -1 at 3 .. */
        float u = x * 0.25f + 0.25f;
        u -= (float)(int32_t)u;
        if (u < 0.0f)
            u += 1.0f;
        return 1.0f - 4.0f * brk_fabsf(u - 0.5f);
    }
    if (t == KXS_SINE)
        return brk_sin_turns(x * 0.25f);
    if (t == KXS_RECT)                   /* full wave: the octave up (its offset the DC blocker's) */
        return brk_fabsf(tanh_r(x)) * 1.4f;
    if (t == KXS_ASYM)                   /* a diode's: the even harmonics */
        return x > 0.0f ? tanh_r(x) : tanh_r(x * 0.35f) * 1.6f;
    {                                    /* BITS: eight steps */
        float y = tanh_r(x) * 4.0f;
        int32_t q = (int32_t)(y + (y < 0.0f ? -0.5f : 0.5f));
        return (float)q * 0.25f;
    }
}
BRK_COLD float kx_shape(uint32_t type, float x) { return shape(type % KXS_N, x); }

BRK_INL float pitch_hz(const kc_t *c, float pm, uint32_t t)
{
    float x = (float)t * c->ptn, st = 0.0f;
    if (x < 1.0f && c->pst > 0.0f)
        st = c->pst * brk_exp2f(c->pk * brk_log2f(1.0f - x + 1e-6f));
    return c->note * pm * brk_exp2f(st * (1.0f / 12.0f));
}

/* the voice, n samples into out (added nothing: written) */
BRK_RAM static void kx_run_ram(kv_t *v, const kc_t *c, float *out, uint32_t n)
{
    uint32_t i;
    for (i = 0; i < n; i++) {
        float x, y, a = 0.0f, d;
        if (!v->on) {
            out[i] = v->dk;
            v->dk *= 0.985f;
            v->last = 0.0f;
            continue;
        }
        if (!(v->t & (CTL - 1u))) {      /* the control tick: the next 16 samples' pitch, drive, cutoff, ramped */
            float f = pitch_hz(c, v->pm, v->t + CTL) * (1.0f / SR);
            float mt;
            v->ddph = (f - v->dph) * (1.0f / (float)CTL);
            mt = (float)(v->t + CTL) * c->mvn;
            mt = mt > 1.0f ? 1.0f : mt;
            v->dmvf = (brk_exp2f(c->mv * mt) - v->mvf) * (1.0f / (float)CTL);
            if (c->fon) {
                float fc = c->fc * brk_exp2f(c->fo * v->fe);
                v->fe *= c->fd16;
                v->dfg = (brk_tan_pi(fc * (1.0f / SR)) - v->fg) * (1.0f / (float)CTL);
            }
        }
        v->dph += v->ddph;
        v->mvf += v->dmvf;
        /* the body */
        x = brk_sin_turns(v->ph);
        if (c->wave > 0.0f) {            /* toward a triangle, then a square */
            float p = v->ph - (float)(int32_t)v->ph, tri = p < 0.25f ? 4.0f * p : p < 0.75f ? 2.0f - 4.0f * p
                                                                                         : 4.0f * p - 4.0f;
            if (c->wave <= 1.0f)
                x += (tri - x) * c->wave;
            else
                x = brk_clampf(tri * (1.0f + (c->wave - 1.0f) * 6.0f), -1.0f, 1.0f);
        }
        v->ph += v->dph;
        if (v->ph >= 1.0f)
            v->ph -= 1.0f;
        if (v->t >= c->hold)
            v->e *= c->rel;
        x *= v->e * (1.0f + c->pu * v->pe);
        v->pe *= c->pud;
        /* the attack */
        if (v->ea > 1e-4f) {
            uint32_t at = c->at;
            if (at == KXA_CLICK) {
                float nz = (float)(int32_t)brk_rand(&v->rnd) * 4.656613e-10f;
                if (v->t < 2u)
                    nz += v->t ? -0.6f : 1.0f;
                v->last_n += c->acl * (nz - v->last_n);
                a = v->last_n * 2.0f;
            } else if (at == KXA_ZAP || at == KXA_SLAP) {
                float s = brk_sin_turns(v->a1);
                v->a1 += v->af;
                v->af *= v->afr;
                if (v->af < v->dph)
                    v->afr = 1.0f;
                if (at == KXA_SLAP) {
                    s = s > 0.0f ? 1.0f : -1.0f;
                    v->last_n += 0.6f * (s - v->last_n);
                    s = v->last_n;
                }
                a = s;
            } else if (at == KXA_NOISE) {
                float nz = (float)(int32_t)brk_rand(&v->rnd) * 4.656613e-10f;
                float hp = (nz - (c->ak + c->ag) * v->an1 - v->an2) / (1.0f + c->ag * (c->ag + c->ak));
                float bp = c->ag * hp + v->an1;
                v->an1 = c->ag * hp + bp;
                v->an2 += c->ag * bp + c->ag * bp;
                a = bp * 3.0f;
            } else if (at == KXA_METAL) {
                a = brk_sin_turns(v->a1 + 0.5f * v->ea * brk_sin_turns(v->a2));
                v->a1 += c->af;
                v->a2 += c->af * 1.4142136f;
            } else {                     /* THUMP */
                a = brk_sin_turns(v->a1);
                v->a1 += c->af;
            }
            a *= v->ea * c->al;
            v->ea *= c->ad;
            if (v->t > c->alen * 3u)
                v->ea = 0.0f;
        }
        x += a;
        /* the drive: stage 1, the tone between, stage 2 */
        d = v->mvf;
        y = c->g1 > 0.0f ? shape(c->t1, x * c->g1 * d) : x;
        if (c->lc > 0.0f) {
            v->lcs += c->lc * (y - v->lcs);
            y -= v->lcs;
        }
        if (c->mon) {
            float o = c->mb0 * y + v->m1;
            v->m1 = c->mb1 * y - c->ma1 * o + v->m2;
            v->m2 = c->mb2 * y - c->ma2 * o;
            y = o;
        }
        if (c->g2 > 0.0f)
            y = shape(c->t2, y * c->g2 * d);
        v->dcy = y - v->dcx + 0.9986f * v->dcy;   /* (~10 Hz: RECT's and ASYM's offset) */
        v->dcx = y;
        y = v->dcy;
        /* the filter */
        if (c->fon) {
            float g, hp, bp, lp;
            v->fg += v->dfg;
            g = v->fg;
            hp = (y - (c->fk + g) * v->f1 - v->f2) / (1.0f + g * (g + c->fk));
            bp = g * hp + v->f1;
            lp = g * bp + v->f2;
            v->f1 = g * hp + bp;
            v->f2 = g * bp + lp;
            y = lp;
        }
        /* the tail's fade (the drive holds the level until its last 12 dB) */
        {
            float p = v->e * 4.0f;
            y *= p > 1.0f ? 1.0f : p;
        }
        /* SUB: the lows the clean sine's */
        if (c->son) {
            float s;
            if (c->spl) {
                float g = c->sp_g, hp = (y - (1.4142136f + g) * v->s1 - v->s2) * c->sp_d, bp = g * hp + v->s1;
                v->s1 = g * hp + bp;
                v->s2 += g * bp + g * bp;
                y = hp;
            }
            s = brk_sin_turns(v->sph);
            v->sph += v->dph * c->so;
            if (v->sph >= 1.0f)
                v->sph -= 1.0f;
            if (c->sg > 0.0f)
                s = tanh_r(s * c->sg) * c->sgn;
            y += s * c->sl * v->e;
        }
        /* OUT */
        v->los += c->lo_a * (y - v->los);
        y += c->lo_g * v->los;
        v->his += c->hi_a * (y - v->his);
        y += c->hi_g * (y - v->his);
        if (c->cg > 0.0f)
            y = tanh_r(y * c->cg) * c->cgn;
        y = brk_clampf(y * c->vol, -1.5f, 1.5f);
        v->last = y;
        out[i] = y + v->dk;
        v->dk *= 0.985f;
        v->t++;
        if (v->t > c->hold && v->e < 1e-4f && v->ea <= 1e-4f) {
            v->on = 0u;
            v->dk = y;                   /* (its last sample let down, never cut) */
        }
    }
}
static void (*volatile kx_run_p)(kv_t *, const kc_t *, float *, uint32_t) = kx_run_ram;

static BRK_COLD void kc_make(const kx_t *k, kc_t *c, float vol)
{
    const uint8_t *p = k->p;
    float ms, f, cw, sw, A, al;
    uint32_t i;
    for (i = 0; i < sizeof *c; i++)
        ((uint8_t *)c)[i] = 0u;
    c->note = kx_note_hz(p[KX_NOTE]);
    c->pst = (float)p[KX_PSTART];
    c->ptn = 1.0f / (kx_ms(KX_PTIME, p[KX_PTIME]) * 0.001f * SR);
    c->pk = 8.0f * pw(0.05f, p[KX_PCURVE]);
    c->wave = (float)p[KX_WAVE] * 0.02f;
    c->hold = (uint32_t)(kx_ms(KX_HOLD, p[KX_HOLD]) * 0.001f * SR);
    c->rel = brk_exp2f_c(-9.966f / (kx_ms(KX_REL, p[KX_REL]) * 0.001f * SR));
    c->pu = (float)p[KX_PUNCH] * 0.015f;
    ms = 5.0f + 0.3f * kx_ms(KX_PTIME, p[KX_PTIME]);
    c->pud = brk_exp2f_c(-1.4427f / (ms * 0.001f * SR));
    c->at = p[KX_ATYPE] % KXA_N;
    al = (float)p[KX_ALEV] * 0.01f;
    c->al = al * al * 1.6f;
    if (!c->at)
        c->al = 0.0f;
    ms = kx_ms(KX_ALEN, p[KX_ALEN]);
    c->alen = (uint32_t)(ms * 0.001f * SR) + 1u;
    c->ad = brk_exp2f_c(-9.966f / (float)c->alen);
    f = kx_hz(KX_ATONE | c->at << 8, p[KX_ATONE]);
    c->af = f * (1.0f / SR);
    c->atr = 1.0f / (float)c->alen;
    c->acl = 1.0f - brk_exp2f_c(-9.0647f * brk_clampf(f, 20.0f, 20000.0f) * (1.0f / SR));
    c->ag = brk_tan_pi_c(brk_clampf(f, 20.0f, 18000.0f) * (1.0f / SR));
    c->ak = 0.7f;
    c->g1 = p[KX_D1] ? pw(80.0f, p[KX_D1]) : 0.0f;
    c->g2 = p[KX_D2] ? pw(80.0f, p[KX_D2]) : 0.0f;
    c->t1 = p[KX_T1] % KXS_N;
    c->t2 = p[KX_T2] % KXS_N;
    if (p[KX_MIDG] != 12u) {             /* the MID bell (RBJ's peak, Q 0.9) */
        A = brk_exp2f_c(((float)p[KX_MIDG] - 12.0f) * (1.0f / 40.0f) * 3.3219281f);   /* 10^(dB / 40) */
        f = kx_hz(KX_MIDF, p[KX_MIDF]) * (1.0f / SR);
        sw = brk_tan_pi_c(f);            /* (sin and cos by tan's half angle) */
        cw = (1.0f - sw * sw) / (1.0f + sw * sw);
        sw = 2.0f * sw / (1.0f + sw * sw);
        {
            float al2 = sw / (2.0f * 0.9f), a0 = 1.0f + al2 / A;
            c->mb0 = (1.0f + al2 * A) / a0;
            c->mb1 = (-2.0f * cw) / a0;
            c->mb2 = (1.0f - al2 * A) / a0;
            c->ma1 = c->mb1;
            c->ma2 = (1.0f - al2 / A) / a0;
        }
        c->mon = 1u;
    }
    f = kx_hz(KX_LCUT, p[KX_LCUT]);
    c->lc = f > 0.0f ? 1.0f - brk_exp2f_c(-9.0647f * f * (1.0f / SR)) : 0.0f;   /* (1 - e^(-2 pi f / SR)) */
    c->mv = ((float)p[KX_MOVE] - 50.0f) * 0.04f;   /* (-2 .. 2 octaves of drive) */
    c->mvn = 1.0f / ((kx_ms(KX_PTIME, p[KX_PTIME]) + kx_ms(KX_HOLD, p[KX_HOLD]) * 0.5f +
                      kx_ms(KX_REL, p[KX_REL]) * 0.25f) * 0.001f * SR + 1.0f);
    c->fo = ((float)p[KX_FENV] - 50.0f) * 0.12f;
    c->fon = p[KX_CUT] < 100u || p[KX_FENV] != 50u;
    c->fc = kx_hz(KX_CUT, p[KX_CUT]);
    c->fk = 2.0f - 1.9f * (float)p[KX_RES] * 0.01f;
    c->fd16 = brk_exp2f_c(-9.966f * (float)CTL / (kx_ms(KX_FTIME, p[KX_FTIME]) * 0.001f * SR));
    c->sl = (float)p[KX_SUB] * 0.01f;
    c->spl = p[KX_SPLIT] != 0u;
    c->son = c->sl > 0.0f || c->spl;
    if (p[KX_SDRV]) {
        c->sg = 1.0f + (float)p[KX_SDRV] * 0.07f;
        c->sgn = 1.0f / tanh_r(c->sg);
    }
    c->so = p[KX_SOCT] ? 0.5f : 1.0f;
    c->sp_g = brk_tan_pi_c(kx_hz(KX_SPLIT, p[KX_SPLIT]) * (1.0f / SR));
    c->sp_d = 1.0f / (1.0f + c->sp_g * (c->sp_g + 1.4142136f));
    c->lo_a = 1.0f - brk_exp2f_c(-9.0647f * 90.0f * (1.0f / SR));
    c->lo_g = brk_exp2f_c(((float)p[KX_LOW] - 12.0f) * (1.0f / 20.0f) * 3.3219281f) - 1.0f;
    c->hi_a = 1.0f - brk_exp2f_c(-9.0647f * 4000.0f * (1.0f / SR));
    c->hi_g = brk_exp2f_c(((float)p[KX_HIGH] - 12.0f) * (1.0f / 20.0f) * 3.3219281f) - 1.0f;
    if (p[KX_CLIP]) {
        c->cg = 1.0f + (float)p[KX_CLIP] * 0.05f;
        c->cgn = 1.0f / tanh_r(c->cg);
    }
    c->vol = (float)p[KX_LEVEL] * 0.0125f * vol;
}

static void kv_hit(kv_t *v, const kc_t *c, float pm)
{
    v->dk += v->last;                    /* (the kick before let down over ~1.5 ms) */
    v->t = 0u;
    v->ph = v->sph = 0.0f;
    v->pm = pm > 0.0f ? pm : 1.0f;
    v->dph = pitch_hz(c, v->pm, 0u) * (1.0f / SR);
    v->ddph = 0.0f;
    v->e = v->pe = 1.0f;
    v->ea = c->at ? 1.0f : 0.0f;
    v->a1 = v->a2 = 0.0f;
    v->af = c->at == KXA_ZAP || c->at == KXA_SLAP ? c->af : 0.0f;
    v->afr = 1.0f;
    if (v->af > v->dph)                  /* (the ZAP and SLAP fall to the body's pitch over the attack's LENGTH) */
        v->afr = brk_exp2f_c(brk_log2f_c(v->dph / v->af) * c->atr);
    v->last_n = v->an1 = v->an2 = 0.0f;
    v->mvf = 1.0f;
    v->dmvf = 0.0f;
    v->fe = 1.0f;
    v->fg = brk_tan_pi_c(brk_clampf(c->fc * brk_exp2f_c(c->fo), 10.0f, 20000.0f) * (1.0f / SR));
    v->dfg = 0.0f;
    if (!v->rnd)
        v->rnd = 0x9E3779B9u;
    v->on = 1u;
}

/* main loop -> render */
static kx_t p_buf[2];
static volatile uint32_t p_idx, p_seq, p_hits;
static volatile float p_vol[2];
static uint32_t seq_seen = 0xFFFFFFFFu, hits_seen;
static kc_t kc;
static kv_t kv;

void kx_init(void)
{
    kx_preset(&p_buf[0], 4u);
    p_vol[0] = 0.8f;
    p_idx = 0u;
    p_seq++;
}
void kx_set(const kx_t *k, float vol)
{
    uint32_t i = p_idx, j, same = p_vol[i] == vol;
    for (j = 0; j < KX_NP && same; j++)
        same = p_buf[i].p[j] == k->p[j];
    if (same)
        return;
    i ^= 1u;
    p_buf[i] = *k;
    p_vol[i] = vol;
    p_idx = i;                           /* (the render reads the one not being written: it runs between our lines) */
    p_seq++;
}
void kx_hit(void) { p_hits++; }

void kx_render(float *out, uint32_t n, const uint16_t *at, uint32_t nat, const float *pm)
{
    uint32_t i = 0, j = 0;
    if (p_seq != seq_seen) {
        seq_seen = p_seq;
        kc_make(&p_buf[p_idx], &kc, p_vol[p_idx]);
    }
    if (p_hits != hits_seen) {
        hits_seen = p_hits;
        kv_hit(&kv, &kc, 1.0f);
    }
    if (!nat && !kv.on && brk_fabsf(kv.dk) < 1e-5f) {
        for (i = 0; i < n; i++)
            out[i] = 0.0f;
        kv.dk = kv.last = 0.0f;
        return;
    }
    while (i < n) {
        uint32_t e;
        for (; j < nat && at[j] <= i; j++)
            kv_hit(&kv, &kc, pm ? pm[j] : 1.0f);
        e = j < nat && at[j] < n ? at[j] : n;
        kx_run_p(&kv, &kc, out + i, e - i);
        i = e;
    }
}

/* the picture: a voice of its own, a slice a frame */
static struct {
    kc_t c;
    kv_t v;
    uint32_t len, done, n, col;
    float pk, nl;                        /* the column's peak; columns a sample */
} pic;
BRK_COLD uint32_t kx_auto_ms(const kx_t *k)
{
    float ms = kx_ms(KX_HOLD, k->p[KX_HOLD]) + kx_ms(KX_REL, k->p[KX_REL]) * 0.45f + 20.0f;
    return (uint32_t)brk_clampf(ms, 150.0f, 1600.0f);
}
void kx_pic_start(const kx_t *k, uint32_t ms, uint32_t n)
{
    uint32_t i;
    for (i = 0; i < sizeof pic.v; i++)
        ((uint8_t *)&pic.v)[i] = 0u;
    kc_make(k, &pic.c, 1.0f);
    pic.c.vol = (float)k->p[KX_LEVEL] * 0.0125f;
    kv_hit(&pic.v, &pic.c, 1.0f);
    pic.v.dk = 0.0f;
    pic.len = (uint32_t)((float)ms * 0.001f * SR);
    pic.n = n ? n : 1u;
    pic.nl = (float)pic.n / (float)(pic.len ? pic.len : 1u);
    pic.done = pic.col = 0u;
    pic.pk = 0.0f;
}
int kx_pic_step(uint32_t max, uint8_t *pk, uint16_t *hz)
{
    float buf[64];
    while (max && pic.done < pic.len) {
        uint32_t m = max < 64u ? max : 64u, i;
        if (m > pic.len - pic.done)
            m = pic.len - pic.done;
        kx_run_p(&pic.v, &pic.c, buf, m);
        for (i = 0; i < m; i++) {
            uint32_t c = (uint32_t)((float)(pic.done + i) * pic.nl);
            float a = brk_fabsf(buf[i]);
            if (c != pic.col) {
                if (pic.col < pic.n) {
                    float v = pic.pk * 200.0f;
                    pk[pic.col] = (uint8_t)(v > 255.0f ? 255.0f : v);
                    hz[pic.col] = (uint16_t)brk_clampf(pic.v.dph * SR, 0.0f, 65535.0f);
                }
                pic.col = c;
                pic.pk = 0.0f;
            }
            pic.pk = a > pic.pk ? a : pic.pk;
        }
        pic.done += m;
        max -= m;
    }
    if (pic.done < pic.len)
        return 0;
    if (pic.col < pic.n) {
        float v = pic.pk * 200.0f;
        pk[pic.col] = (uint8_t)(v > 255.0f ? 255.0f : v);
        hz[pic.col] = (uint16_t)brk_clampf(pic.v.dph * SR, 0.0f, 65535.0f);
        pic.col = pic.n;
    }
    return 1;
}
#endif
