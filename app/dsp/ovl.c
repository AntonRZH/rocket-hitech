/* SPDX-License-Identifier: MPL-2.0 */
/* CHOPPAH's overlay effects (ovl.h). */
#include "ovl.h"
#include "brk.h"
#include "brk_math.h"

const char *const OVL_NAME[OVL_N] = {"DIVE", "RISE", "RADIO", "CRUSH", "LO-FI", "DIST", "RING", "CHOP",
                                     "GATE", "DUCK", "PAN", "BOOM", "JET", "KICK X2", "KICK X4", "KICK TRI"};
const char *const OVL_RATE_NAME[4] = {"1/4", "1/8", "1/16", "1/32"};
const char *const OVL_SWEEP_NAME[4] = {"1/4 BAR", "1/2 BAR", "1 BAR", "2 BARS"};

#define SR ((float)BRK_SR)
#define RAMP (1.0f / 220.0f)             /* on / off: 5 ms */

static volatile uint32_t p_on, p_rate, p_sweep, p_ret;
static float rise_tr;                    /* (0.9.95: RISE's place in its sweep, 0..1: RETURN takes it back down) */
static volatile uint8_t p_amt[OVL_N];
static float env[OVL_N];                 /* each one's fade, 0..1 */
static uint32_t held[OVL_N];             /* samples since it came on (the sweeps) */
static int16_t *line, *line_buf;          /* (line: this pass's, the buffer or none; 0.9.50) */
static uint32_t wpos;
typedef struct { float ic1, ic2; } svf_t;   /* a state-variable filter's state (TPT) */
static svf_t sv[3][2];                   /* DIVE, RISE, RADIO; left, right */
static float boom_lp[2], hold_v[2], chop_g = 1.0f, gate_g = 1.0f;
static uint32_t hold_n;
static float ring_ph, jet_ph;
static uint32_t sounding;

typedef struct { float a1, a2, a3, k; } svc_t;
static void svc(svc_t *c, float hz, float q)
{
    float g = brk_tan_pi_c(brk_clampf(hz, 20.0f, 18000.0f) / SR);
    c->k = 1.0f / q;
    c->a1 = 1.0f / (1.0f + g * (g + c->k));
    c->a2 = g * c->a1;
    c->a3 = g * c->a2;
}
static inline void svf(svf_t *s, const svc_t *c, float x, float *lp, float *bp, float *hp)
{
    float v3 = x - s->ic2, v1 = c->a1 * s->ic1 + c->a2 * v3, v2 = s->ic2 + c->a2 * s->ic1 + c->a3 * v3;
    s->ic1 = 2.0f * v1 - s->ic1;
    s->ic2 = 2.0f * v2 - s->ic2;
    *lp = v2;
    *bp = v1;
    *hp = x - c->k * v1 - v2;
}
static inline float soft(float x) { return x / (1.0f + brk_absf(x)); }
static inline float frac(float x) { return x - (float)(int32_t)x; }

BRK_COLD void ovl_init(int16_t *buf)
{
    uint32_t i;
    line = line_buf = buf;
    for (i = 0; line && i < 2u * OVL_LINE; i++)
        line[i] = 0;
    for (i = 0; i < OVL_N; i++) {
        env[i] = 0.0f;
        held[i] = 0u;
        p_amt[i] = 100u;
    }
    p_on = 0u;
}

BRK_COLD void ovl_set(uint32_t on, const uint8_t *amount, uint32_t rate, uint32_t sweep)
{
    uint32_t i;
    for (i = 0; i < OVL_N; i++)
        p_amt[i] = amount[i] > 100u ? 100u : amount[i];
    p_rate = rate & 3u;
    p_sweep = sweep & 3u;
    p_ret = sweep >> 4 & 7u;             /* (0.9.95: RISE's RETURN: 0 CUT, 1..4 1/4 bar .. 2 bars; 1 Dec 2026 5 1/16, 6 1/8) */
    p_on = on;
}

uint32_t ovl_sounding(void) { return sounding; }

static float tap(uint32_t ch, float d)   /* the delay line, d samples back (linear between two) */
{
    uint32_t a = (uint32_t)d, at = (wpos + 2u * OVL_LINE - a) % OVL_LINE;
    float f = d - (float)a;
    float x0 = (float)line[ch * OVL_LINE + at], x1 = (float)line[ch * OVL_LINE + (at + OVL_LINE - 1u) % OVL_LINE];
    return (x0 + (x1 - x0) * f) * (1.0f / 16384.0f);
}

#define OVL_CH 32u                       /* (JET heard: the samples taken at a time, their input kept for its line) */

/* DIVE (k OV_DIVE: the low-pass), RISE (the high-pass) or RADIO (the band, soft-clipped) over samples [i0, i1) of l and
 * r, ev its fade: the filters' states s[2] in locals (its own function: their registers its own); the fade where it
 * ends */
__attribute__((noinline)) static float ov_flt(uint32_t k, svf_t *s, const svc_t *cc, float *l, float *r, uint32_t i0,
                                              uint32_t i1, float ev, float dr, float a)
{
    svf_t s0 = s[0], s1 = s[1];
    svc_t q = *cc;
    uint32_t i;
    for (i = i0; i < i1; i++) {
        float e = ev = brk_clampf(ev + dr, 0.0f, 1.0f), w = e * a, f = k <= OV_RISE ? e : w, lp, bp, hp, y, x;
        /* (f: the sweeps' AMOUNT is how far, RADIO's how much) */
        if (e <= 0.0f)
            continue;
        x = l[i];
        svf(&s0, &q, x, &lp, &bp, &hp);
        y = k == OV_DIVE ? lp : k == OV_RISE ? hp : soft(bp * q.k * 3.0f);
        l[i] = x + (y - x) * f;
        x = r[i];
        svf(&s1, &q, x, &lp, &bp, &hp);
        y = k == OV_DIVE ? lp : k == OV_RISE ? hp : soft(bp * q.k * 3.0f);
        r[i] = x + (y - x) * f;
    }
    s[0] = s0;
    s[1] = s1;
    return ev;
}

void ovl_process(float *l, float *r, uint32_t n, float beat, float spb, uint32_t mask)
{
    uint32_t on = p_on & mask, i, k, act = 0u, rate = p_rate, own, na = 0u, j, jet, i0, i1;
    uint8_t ak[OVL_N];
    float amt[OVL_N], div = (float)(1u << rate), sweep_n = (float)(1u << p_sweep) * spb, inv = spb > 1.0f ? 1.0f / spb : 0.0f;
    svc_t c_dive, c_rise, c_radio;
    float org[2][OVL_CH];                /* (JET heard: the input of the samples taken, for its line) */
    own = (mask >> OV_JET & 1u) != 0u;   /* (the line JET's pass's; 0.9.55: WOBBLE gone, JET its only reader) */
    {                                    /* (0.9.95, FLEXOR: RISE let go sweeps back down over RETURN, then fades) */
        uint32_t ret = p_ret > 6u ? 4u : p_ret;
        if (mask >> OV_RISE & 1u && !(on >> OV_RISE & 1u) && ret && env[OV_RISE] > 0.0f && rise_tr > 0.0f) {
            float rn = (ret > 4u ? (ret == 5u ? 0.25f : 0.5f) : (float)(1u << (ret - 1u))) * spb;   /* (1 Dec 2026,
                                          * FLEXOR: "un cut possible plus bas, style 1/8 ou 1/16") */
            rise_tr -= (float)n / (rn > 1.0f ? rn : 1.0f);
            if (rise_tr > 0.0f) {
                on |= 1u << OV_RISE;     /* (still sounding: its level kept while it comes down) */
                held[OV_RISE] = (uint32_t)(rise_tr * (sweep_n > 1.0f ? sweep_n : 1.0f));
            } else
                rise_tr = 0.0f;
        }
    }
    for (k = 0; k < OVL_N; k++) {
        amt[k] = (float)p_amt[k] * 0.01f;
        if (!(mask >> k & 1u))
            continue;
        if ((on >> k) & 1u || env[k] > 0.0f)
            act |= 1u << k;
        if (!((on >> k) & 1u) && env[k] <= 0.0f)
            held[k] = 0u;
    }
    sounding = (sounding & ~mask) | act;
    line = own ? line_buf : 0;           /* (another pass has it: this one leaves it alone) */
    for (k = 0; k < OVL_N; k++)          /* (16 Dec 2026: the effects on, in their order: the sample's loop over
                                          * these alone, not over the sixteen; the same sums in the same order) */
        if ((act >> k) & 1u) {
            if (k >= OV_KX2) {           /* (KICK X2, X4, TRI: no sound here, their fades alone, as the loop did) */
                for (i = 0; i < n; i++)
                    env[k] = brk_clampf(env[k] + ((on >> k) & 1u ? RAMP : -RAMP), 0.0f, 1.0f);
                held[k] += n;
            } else
                ak[na++] = (uint8_t)k;
        }
    jet = line && (act >> OV_JET & 1u);   /* (JET heard: it reads the line as it is written, sample by sample) */
    if (line && !jet) {                  /* the line: what comes in (JET off: a clean start for it; read by none here) */
        i = n > OVL_LINE ? n - OVL_LINE : 0u;   /* (18 Dec 2026: the block's last OVL_LINE alone: those before would be
                                          * written over within it; the line and wpos end the same) */
        wpos = (wpos + i) % OVL_LINE;
        for (; i < n; i++) {
            line[wpos] = (int16_t)(brk_clampf(l[i], -1.99f, 1.99f) * 16384.0f);
            line[OVL_LINE + wpos] = (int16_t)(brk_clampf(r[i], -1.99f, 1.99f) * 16384.0f);
            if (++wpos >= OVL_LINE)      /* (round the line: a compare, not a division a sample) */
                wpos = 0u;
        }
    }
    if (!na)                             /* nothing heard on */
        return;
    {                                    /* the filters' coefficients, for this block */
        float td = brk_clampf((float)held[OV_DIVE] / (sweep_n > 1.0f ? sweep_n : 1.0f), 0.0f, 1.0f);
        float tr = brk_clampf((float)held[OV_RISE] / (sweep_n > 1.0f ? sweep_n : 1.0f), 0.0f, 1.0f);
        if (on >> OV_RISE & 1u && mask >> OV_RISE & 1u)
            rise_tr = tr;                /* (where RETURN starts from) */
        svc(&c_dive, 18000.0f * brk_exp2f_c(-td * (2.0f + 5.5f * amt[OV_DIVE])), 0.8f + 0.9f * amt[OV_DIVE]);
        svc(&c_rise, 20.0f * brk_exp2f_c(tr * (3.0f + 5.5f * amt[OV_RISE])), 0.8f + 0.9f * amt[OV_RISE]);
        svc(&c_radio, 1300.0f, 1.2f + 3.0f * amt[OV_RADIO]);
    }
    /* (18 Dec 2026) an effect at a time over the block: each sample still goes through the effects in their order and
     * each effect's state moves as it did, the same sums in the same order (bit for bit). The loop over the effects
     * within each sample before had JET's sine and its line's places (two divisions) worked out every sample, JET heard
     * or not (the optimiser took them out of that loop), and no filter's state in registers. JET heard: OVL_CH samples
     * at a time, their input kept for its line (written as JET reads it) */
    for (i0 = 0; i0 < n; i0 = i1) {
        i1 = jet && n - i0 > OVL_CH ? i0 + OVL_CH : n;
        if (jet)
            for (i = i0; i < i1; i++) {
                org[0][i - i0] = l[i];
                org[1][i - i0] = r[i];
            }
        for (j = 0; j < na; j++) {
            float ev, dr, a, e, w;
            k = ak[j];
            ev = env[k];
            dr = (on >> k) & 1u ? RAMP : -RAMP;
            a = amt[k];
            held[k] += i1 - i0;
            if (k <= OV_RADIO)           /* (the filters: their states in locals, a function of their own) */
                ev = ov_flt(k, sv[k], k == OV_DIVE ? &c_dive : k == OV_RISE ? &c_rise : &c_radio, l, r, i0, i1, ev, dr, a);
            else
                for (i = i0; i < i1; i++) {
                    float bp_ = beat + (float)i * inv, ph;
                    uint32_t c;
                    e = ev = brk_clampf(ev + dr, 0.0f, 1.0f);
                    w = e * a;
                    if (k == OV_JET && jet) {   /* (JET heard: the line written as it reads it) */
                        line[wpos] = (int16_t)(brk_clampf(org[0][i - i0], -1.99f, 1.99f) * 16384.0f);
                        line[OVL_LINE + wpos] = (int16_t)(brk_clampf(org[1][i - i0], -1.99f, 1.99f) * 16384.0f);
                    }
                    if (e > 0.0f) {
                        float xs[2];
                        xs[0] = l[i];
                        xs[1] = r[i];
                        switch (k) {
                        case OV_CRUSH: {         /* 16 bits down to 3 */
                            float q = brk_exp2f(-(15.0f - 12.0f * a));
                            for (c = 0; c < 2u; c++) {
                                float y = (float)(int32_t)(xs[c] / q + (xs[c] < 0.0f ? -0.5f : 0.5f)) * q;
                                xs[c] += (y - xs[c]) * e;
                            }
                            break;
                        }
                        case OV_LOFI:            /* each sample held 2 .. 24 times */
                            if (hold_n == 0u) {
                                hold_v[0] = xs[0];
                                hold_v[1] = xs[1];
                            }
                            hold_n = (hold_n + 1u) % (2u + (uint32_t)(22.0f * a));
                            for (c = 0; c < 2u; c++)
                                xs[c] += (hold_v[c] - xs[c]) * e;
                            break;
                        case OV_DIST: {
                            float g = 1.0f + 30.0f * a, mk = 0.9f * (1.0f + g) / g;
                            for (c = 0; c < 2u; c++)
                                xs[c] += (soft(xs[c] * g) * mk * 0.5f - xs[c]) * e;
                            break;
                        }
                        case OV_RING: {          /* 90 .. 1200 Hz */
                            float m = brk_sin_turns(ring_ph);
                            ring_ph = frac(ring_ph + (90.0f * brk_exp2f(3.7f * a)) / SR);
                            for (c = 0; c < 2u; c++)
                                xs[c] += (xs[c] * m - xs[c]) * e;
                            break;
                        }
                        case OV_CHOP: case OV_GATE: {   /* the level cut on the beat's grid: on the first half of each */
                            float d = k == OV_CHOP ? div : div * 2.0f, *g = k == OV_CHOP ? &chop_g : &gate_g;
                            float want = frac(bp_ * d) < 0.5f ? 1.0f : 1.0f - a;
                            *g += (want - *g) * 0.05f;   /* (~0.5 ms: no clicks) */
                            for (c = 0; c < 2u; c++)
                                xs[c] += (xs[c] * *g - xs[c]) * e;
                            break;
                        }
                        case OV_DUCK: {          /* a pump: down on each beat, back up over it */
                            float p = 1.0f - frac(bp_), g = 1.0f - a * p * p * p;
                            for (c = 0; c < 2u; c++)
                                xs[c] += (xs[c] * g - xs[c]) * e;
                            break;
                        }
                        case OV_PAN: {           /* left, right, a cycle every four of the rate */
                            float p = w * brk_sin_turns(bp_ * div * 0.25f);
                            xs[0] *= 1.0f - p;
                            xs[1] *= 1.0f + p;
                            break;
                        }
                        case OV_BOOM:            /* the low end up: + its 110 Hz low-pass, soft-clipped */
                            for (c = 0; c < 2u; c++) {
                                boom_lp[c] += (xs[c] - boom_lp[c]) * 0.0156f;
                                xs[c] += (soft((xs[c] + boom_lp[c] * 3.0f * a) * 1.2f) - xs[c]) * e;
                            }
                            break;
                        default:                 /* JET, a flanger sweeping once a bar (the last: none after it) */
                            ph = 0.5f + 0.5f * brk_sin_turns(bp_ * 0.25f + jet_ph);
                            if (line)
                                for (c = 0; c < 2u; c++)
                                    xs[c] += ((xs[c] + tap(c, 8.0f + 200.0f * ph)) * 0.6f - xs[c]) * w;
                            break;
                        }
                        l[i] = xs[0];
                        r[i] = xs[1];
                    }
                    if (k == OV_JET && jet && ++wpos >= OVL_LINE)
                        wpos = 0u;
                }
            env[k] = ev;
        }
    }
}
