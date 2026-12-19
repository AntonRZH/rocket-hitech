/* SPDX-License-Identifier: MPL-2.0 */
/* LOAF KICKER 2 (19 Dec 2026, FLEXOR: "le moteur de kick, donc la partie edit, devra elle complètement changer ... on
 * part sur de nouvelles bases"): the KICK menu over dsp/kx.c's engine, in kick.c's places (its functions hand over to
 * these when LB_KICKER2). SELECT and ALGORITHM the nine sections (kick.c's KSECT_NAME: P ATTACK PITCH BODY DRIVE TONE
 * FILTER SUB OUT), K1-K4 a section's four settings, PRESETS the kick memory (KICK 1-20, as ever). Each kick memory's
 * settings kxmem.k[kslot] (app.c: OBJ_DX's tail). The picture: the kick worked out a slice a frame (kx_pic_*), its peaks
 * and the body's pitch over its whole length */
static const uint8_t KXU_P[9][4] = {
    {0xFFu, 0xFFu, 0xFFu, 0xFFu},        /* P: PRESET, MUTATE (kxu_*) */
    {KX_ATYPE, KX_ALEV, KX_ALEN, KX_ATONE},
    {KX_PSTART, KX_PTIME, KX_PCURVE, KX_NOTE},
    {KX_WAVE, KX_HOLD, KX_REL, KX_PUNCH},
    {KX_D1, KX_T1, KX_D2, KX_T2},
    {KX_MIDF, KX_MIDG, KX_LCUT, KX_MOVE},
    {KX_CUT, KX_RES, KX_FENV, KX_FTIME},
    {KX_SUB, KX_SPLIT, KX_SDRV, KX_SOCT},
    {KX_LEVEL, KX_LOW, KX_HIGH, KX_CLIP}};
static const char *const KXU_NAME[KX_NP] = {"TYPE", "LEVEL", "LENGTH", "TONE", "START", "TIME", "CURVE", "NOTE",
    "WAVE", "HOLD", "RELEASE", "PUNCH", "DRIVE 1", "SHAPE 1", "DRIVE 2", "SHAPE 2", "MID FREQ", "MID", "LOW CUT",
    "MOVE", "CUTOFF", "RESO", "ENV", "ENV TIME", "SUB", "SPLIT", "SUB DRIVE", "OCTAVE", "LEVEL", "LOW", "HIGH", "CLIP"};
static const char *const KXU_ATYPE[KXA_N] = {"OFF", "CLICK", "ZAP", "NOISE", "SLAP", "METAL", "THUMP"};
static const char *const KXU_SHAPE[KXS_N] = {"SOFT", "HARD", "FOLD", "SINE", "RECT", "ASYM", "BITS"};
static const char *const KXU_NOTE[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
static uint8_t kxu_pre = 0xFFu;          /* the built-in picked last (P's K1; none yet: 0xFF) */
static kx_t kxu_undo;                    /* MUTATE's: the kick before it */
static uint8_t kxu_mut;                  /* (a MUTATE since the kick was picked: K2 left gives it back) */
static uint32_t kxu_rnd = 0x6B7A3C1Du;

static char *kxu_end(char *t)          /* (its end: the device has no strlen) */
{
    while (*t)
        t++;
    return t;
}
static kx_t *kxu_k(void) { return &kxmem.k[set.kslot % KICK_MEMS]; }
static uint32_t kxu_sect(void) { return ui.ksect % 9u; }
static uint32_t kxu_par(int i) { return KXU_P[kxu_sect()][i & 3]; }

static void kxu_ms_text(float ms, char *t)
{
    t[0] = 0;
    if (ms >= 1000.0f) {
        tenths_text((int32_t)(ms * 0.01f + 0.5f), t);
        text_cat(t, " S");
    } else if (ms < 10.0f) {
        tenths_text((int32_t)(ms * 10.0f + 0.5f), t);
        text_cat(t, " MS");
    } else {
        int_text((int32_t)(ms + 0.5f), t);
        text_cat(t, " MS");
    }
}
static void kxu_hz_text(float hz, char *t)
{
    t[0] = 0;
    if (hz >= 1000.0f) {
        tenths_text((int32_t)(hz * 0.01f + 0.5f), t);
        text_cat(t, "K");
    } else {
        int_text((int32_t)(hz + 0.5f), t);
        text_cat(t, " HZ");
    }
}
static void kxu_db_text(int32_t db, char *t)
{
    t[0] = 0;
    if (db > 0)
        text_cat(t, "+");
    int_text(db, kxu_end(t));
    text_cat(t, " DB");
}
static void kxu_vtext(uint32_t j, uint32_t v, char *t)   /* setting j at v, as its card shows it */
{
    const kx_t *k = kxu_k();
    t[0] = 0;
    switch (j) {
    case KX_ATYPE: text_cat(t, KXU_ATYPE[v % KXA_N]); return;
    case KX_T1: case KX_T2: text_cat(t, KXU_SHAPE[v % KXS_N]); return;
    case KX_ALEN: case KX_PTIME: case KX_HOLD: case KX_REL: case KX_FTIME:
        if (j == KX_HOLD && !v) {
            text_cat(t, "NONE");
            return;
        }
        kxu_ms_text(kx_ms(j, v), t);
        return;
    case KX_ATONE: kxu_hz_text(kx_hz(KX_ATONE | (uint32_t)k->p[KX_ATYPE] << 8, v), t); return;
    case KX_MIDF: case KX_CUT:
        if (j == KX_CUT && v >= 100u) {
            text_cat(t, "OPEN");
            return;
        }
        kxu_hz_text(kx_hz(j, v), t);
        return;
    case KX_LCUT: case KX_SPLIT:
        if (!v) {
            text_cat(t, "OFF");
            return;
        }
        kxu_hz_text(kx_hz(j, v), t);
        return;
    case KX_PSTART:
        text_cat(t, "+");
        int_text((int32_t)v, t + 1);
        text_cat(t, " ST");
        return;
    case KX_NOTE: {
        uint32_t m = KX_NOTE0 + v;
        text_cat(t, KXU_NOTE[m % 12u]);
        int_text((int32_t)(m / 12u) - 1, kxu_end(t));
        text_cat(t, " ");
        int_text((int32_t)(kx_note_hz(v) + 0.5f), kxu_end(t));
        return;
    }
    case KX_MIDG: kxu_db_text((int32_t)v - 12, t); return;
    case KX_LOW: case KX_HIGH: kxu_db_text((int32_t)v - 12, t); return;
    case KX_MOVE: {
        int32_t m = (int32_t)v - 50;
        if (!m) {
            text_cat(t, "NONE");
            return;
        }
        if (m > 0)
            text_cat(t, "+");
        int_text(m, kxu_end(t));
        return;
    }
    case KX_FENV: {
        int32_t m = ((int32_t)v - 50) * 12 / 10;   /* (tenths of an octave: +-6.0) */
        if (!m) {
            text_cat(t, "NONE");
            return;
        }
        text_cat(t, m > 0 ? "+" : "-");
        tenths_text((int32_t)(m < 0 ? -m : m), t + 1);
        text_cat(t, " OCT");
        return;
    }
    case KX_SOCT: text_cat(t, v ? "-12" : "0"); return;
    case KX_D1: case KX_D2: case KX_CLIP: case KX_SDRV: case KX_ALEV: case KX_SUB:
        if (!v) {
            text_cat(t, "OFF");
            return;
        }
        int_text((int32_t)v, t);
        return;
    default:
        int_text((int32_t)v, t);
        return;
    }
}

static void kxu_changed(void)
{
    changed_kick();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void kxu_mutate(int32_t d)        /* P's K2: right a variation of the kick (each setting nudged, the types kept);
                                          * left the kick before the first since it was picked */
{
    kx_t *k = kxu_k();
    uint32_t j;
    if (d < 0) {
        if (kxu_mut) {
            *k = kxu_undo;
            kxu_mut = 0u;
            app_say("MUTATE", "UNDONE");
            kxu_changed();
        }
        return;
    }
    if (!kxu_mut) {
        kxu_undo = *k;
        kxu_mut = 1u;
    }
    for (j = 0; j < KX_NP; j++) {
        uint32_t m = KX_MAX[j];
        int32_t r, v = k->p[j];
        if (j == KX_ATYPE || j == KX_T1 || j == KX_T2 || j == KX_SOCT || j == KX_LEVEL)
            continue;                    /* (the kinds and the level kept) */
        r = (int32_t)(brk_rand(&kxu_rnd) % (m / 8u * 2u + 3u)) - (int32_t)(m / 8u + 1u);
        v = clamp(v + r, 0, (int32_t)m);
        k->p[j] = (uint8_t)v;
    }
    app_say("MUTATE", "LEFT: UNDO");
    kxu_changed();
}
static void kxu_turn(int i, int32_t d)
{
    kx_t *k = kxu_k();
    uint32_t j = kxu_par(i);
    int32_t v;
    char t[16];
    if (j == 0xFFu) {
        if (i == 0) {                    /* PRESET: a built-in onto the kick playing, at once */
            kxu_pre = (uint8_t)(kxu_pre >= KX_PRESETS ? (d > 0 ? 0u : KX_PRESETS - 1u)
                                : (kxu_pre + (d > 0 ? 1u : KX_PRESETS - 1u)) % KX_PRESETS);
            kx_preset(k, kxu_pre);
            kxu_mut = 0u;
            app_say("PRESET", KX_PRESET_NAME[kxu_pre]);
            kxu_changed();
        } else if (i == 1)
            kxu_mutate(d);
        return;
    }
    v = clamp((int32_t)k->p[j] + (d > 0 ? 1 : -1), 0, (int32_t)KX_MAX[j]);
    if (v == (int32_t)k->p[j])
        return;
    k->p[j] = (uint8_t)v;
    kxu_vtext(j, (uint32_t)v, t);
    app_say(KXU_NAME[j], t);
    kxu_changed();
}
static void kxu_value(int i, char *t)
{
    uint32_t j = kxu_par(i);
    t[0] = 0;
    if (j == 0xFFu) {
        if (i == 0)
            text_cat(t, kxu_pre < KX_PRESETS ? KX_PRESET_NAME[kxu_pre] : "-");
        else if (i == 1)
            text_cat(t, kxu_mut ? "UNDO <" : "> NEW");
        return;
    }
    kxu_vtext(j, kxu_k()->p[j], t);
}
static const char *kxu_kname(int i)
{
    uint32_t j = kxu_par(i);
    if (j == 0xFFu)
        return i == 0 ? "PRESET" : i == 1 ? "MUTATE" : "";
    return KXU_NAME[j];
}
static float kxu_knob_f(int i)
{
    uint32_t j = kxu_par(i);
    if (j == 0xFFu)
        return i == 0 && kxu_pre < KX_PRESETS ? (float)kxu_pre / (float)(KX_PRESETS - 1u) : 0.0f;
    return (float)kxu_k()->p[j] / (float)KX_MAX[j];
}

/* the picture */
#define KXU_W 232u
static uint8_t kxu_pk[KXU_W], kxu_pkn[KXU_W];
static uint16_t kxu_hz[KXU_W], kxu_hzn[KXU_W];
static kx_t kxu_sig, kxu_job_sig;
static uint8_t kxu_job, kxu_have;
static uint16_t kxu_ms_now, kxu_job_ms;
static void kxu_poll(void)               /* (each frame: the picture a slice further, KV_BUDGET_MS at most) */
{
    uint32_t t0 = plat_ms();
    const kx_t *k;
    if (ui.page != PG_KICK)
        return;
    k = kxu_k();
    if (!kxu_job && (!kxu_have || memcmp(k, &kxu_sig, sizeof *k))) {
        kxu_job = 1u;
        kxu_job_sig = *k;
        kxu_job_ms = (uint16_t)kx_auto_ms(k);
        kx_pic_start(k, kxu_job_ms, KXU_W);
    }
    if (!kxu_job)
        return;
    while (!kx_pic_step(512u, kxu_pkn, kxu_hzn))
        if (plat_ms() - t0 >= KV_BUDGET_MS)
            return;
    kxu_job = 0u;
    kxu_have = 1u;
    kxu_sig = kxu_job_sig;
    kxu_ms_now = kxu_job_ms;
    memcpy(kxu_pk, kxu_pkn, sizeof kxu_pk);
    memcpy(kxu_hz, kxu_hzn, sizeof kxu_hz);
    ui.redraw |= RG_BLOCKS;
}
static int32_t kxu_hz_y(uint32_t hz, int32_t top, int32_t h)   /* 20 Hz .. 5 kHz, log, bottom to top */
{
    float o = brk_log2f_c((float)(hz < 20u ? 20u : hz) * (1.0f / 20.0f)) * (1.0f / 7.97f);
    return top + h - 1 - (int32_t)(brk_clampf(o, 0.0f, 1.0f) * (float)(h - 1));
}
static void kxu_strip(int32_t top, uint32_t h)   /* rows top .. top + h of the picture (KV_PH rows from y 44) */
{
    const int32_t MID = 85, AMP = 58, X0 = 4;   /* (the wave under the labels: rows 27 .. 143) */
    uint32_t c, s = kxu_sect();
    const kx_t *k = kxu_k();
    char t[24];
    for (c = 0; c < 4u; c++) {           /* (the time's quarters) */
        int32_t x = X0 + (int32_t)(c * KXU_W / 4u);
        cv_rect(x, 0 - top + 24, 1, (int32_t)KV_PH - 30, C_LINE);   /* (clear of the labels on top) */
    }
    cv_rect(X0, MID - top, (int32_t)KXU_W, 1, C_LINE);
    if (kxu_have)
        for (c = 0; c < KXU_W; c++) {
            int32_t a = (int32_t)kxu_pk[c] * AMP / 200;
            a = a > AMP ? AMP : a;
            if (a)
                cv_rect(X0 + (int32_t)c, MID - a - top, 1, 2 * a + 1, s == 2u ? C_AMB : C_HI);
        }
    if (kxu_have)                        /* (the body's pitch, the PITCH page's above all) */
        for (c = 1; c < KXU_W; c++) {
            int32_t y0 = kxu_hz_y(kxu_hz[c - 1u], 8, (int32_t)KV_PH - 16), y1 = kxu_hz_y(kxu_hz[c], 8, (int32_t)KV_PH - 16);
            if (kxu_pk[c] < 2u && kxu_pk[c - 1u] < 2u)
                break;
            cv_line(X0 + (int32_t)c - 1, y0 - top, X0 + (int32_t)c, y1 - top, s == 2u ? C_WHITE : C_GRAY);
        }
    if (s == 4u && top < 60) {           /* DRIVE: the two shapes, at their drives */
        int32_t bx = 176, by = 8 - top, bw = 56, i;
        cv_rect(bx, by, bw, bw, C_BLACK);
        cv_rect(bx, by + bw / 2, bw, 1, C_LINE);
        cv_rect(bx + bw / 2, by, 1, bw, C_LINE);
        for (i = 0; i < 2; i++) {
            uint32_t g = k->p[i ? KX_D2 : KX_D1], ty = k->p[i ? KX_T2 : KX_T1];
            float gain = g ? brk_exp2f_c(brk_log2f_c(80.0f) * (float)g * 0.01f) : 1.0f;
            int32_t x, yp = 0;
            if (!g)
                continue;
            for (x = 0; x < bw; x++) {
                float in = ((float)x / (float)(bw - 1) * 2.0f - 1.0f) * (i ? 1.0f : 0.5f);
                int32_t y = by + bw / 2 - (int32_t)(kx_shape(ty, in * gain) * (float)(bw / 2 - 2));
                if (x)
                    cv_line(bx + x - 1, yp, bx + x, y, i ? C_AMB : C_HI);
                yp = y;
            }
        }
    }
    if (top == 0) {                      /* (the kick's name and length, its note) */
        t[0] = 0;
        text_cat(t, "KICK ");
        int_text((int32_t)set.kslot % (int32_t)KICK_MEMS + 1, kxu_end(t));
        cv_text(X0 + 2, 2, &FONT_XS, t, C_WHITE);
        kxu_ms_text((float)kxu_ms_now, t);
        cv_text(X0 + 2, 12, &FONT_XS, t, C_DIM);
        kxu_vtext(KX_NOTE, k->p[KX_NOTE], t);
        if (s != 4u)
            cv_text(232 - text_w(&FONT_XS, t), 2, &FONT_XS, t, C_GRAY);
    }
}
static void kxu_draw(void)
{
    uint32_t top;
    for (top = 0; top < KV_PH; top += 60u) {
        uint32_t h = KV_PH - top < 60u ? KV_PH - top : 60u;
        cv_begin(240, h, C_BLACK);
        kxu_strip((int32_t)top, h);
        cv_blit(0, 44u + top);
    }
}
static void kxu_cards(void)
{
    uint32_t i;
    char t[16];
    cv_begin(240, KV_CARDS, C_BLACK);
    for (i = 0; i < 4u; i++) {
        int32_t x = 2 + (int32_t)i * 60;
        const char *n = kxu_kname((int)i);
        t[0] = 0;
        if (n[0])
            kxu_value((int)i, t);
        big_card(x, (int32_t)KV_CARDS - 2, n, t, n[0] ? kxu_knob_f((int)i) : 0.0f);
    }
    cv_blit(0, 44u + KV_PH);
}
