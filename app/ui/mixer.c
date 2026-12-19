/* SPDX-License-Identifier: MPL-2.0 */
/* CHOPPAH: the MIXER (LFO): the break, the kick, the snare and hat, FX; swing and the drums' route. (Part of
 * app.c's unity: included there in order.) */

/* the MIXER's knob i on half h, as the foot and the strip show it */
static void selk_value(uint32_t f, int i, char *t);
static void mix_value(uint32_t h, int i, char *t)
{
    t[0] = 0;
    if (h == 6u) {                       /* (5 Dec 2026, FLEXOR: crossbreed) CROSS: AMOUNT, LENGTH, RETURN, ON */
        xb_value(0u, i, t);
        return;
    }
    if (h == 5u) {                       /* (5 Dec 2026, FLEXOR) BRK MIX: KICK, SNARE, HAT, ACTIVE */
        bmx_value(i, t);
        return;
    }
    if (h == 4u) {                       /* LOAF BREAKER (0.9.97, FLEXOR): FILTERS: BREAK FLT, DRUM FLT, RESO, KICK SWITCH */
        if (i == 0 || i == 1)
            text_cat(t, DFT_NAME[i ? dft_kind() : set2.bft % BRK_DFTS]);
        else if (i == 2) {
            int_text(set2.freso, t);
            text_cat(t, "%");
        } else
            text_cat(t, KSW_NAME[ksw_mode()]);
        return;
    }
    if (h == 3u) {                       /* LOAF BREAKER: DYNAMICS: COMP's attack, release; DUCK's release, D SPARE */
        if (i == 3) {
            text_cat(t, DSP_NAME[dspare()]);
            return;
        }
        selk_value(i < 2 ? 2u : 0u, i == 0 ? 2 : i == 1 ? 3 : 2, t);
        return;
    }
    if (h == 2u) {                       /* LOAF BREAKER: MASTER: COMP, its RATIO, DUCK, MAX OUT */
        if (i < 3)
            selk_value(i == 2 ? 0u : 2u, i == 2 ? 0 : i, t);
        else {
            uint32_t db = max_out_db();
            if (db)
                text_cat(t, "-");
            int_text((int32_t)db, t + (db ? 1 : 0));
            text_cat(t, " DB");
        }
        return;
    }
    if (h) {                             /* LOAF BREAKER: SENDS: FX, the drums' route (SWING: PATTERN's GROOVE) */
        if (i == 0)
            pct_text(set.fx.wet, t);
        else if (i == 1)
            text_cat(t, set.drums_chain ? "THRU FX" : "AROUND FX");
        else if (i == 2)
            selk_value(0u, 3, t);        /* (0.9.64, FLEXOR: DUCKS, BREAK / PERC / BOTH; nothing in 0.9.51-0.9.63) */
        else
            text_cat(t, ROLL_THRU_NAME[set.pads.rsv[0] % 3u]);   /* (0.9.40: the rolls' THRU) */
        return;
    }
    if (i == 0) {
        int_text(set.brk_level, t);
        text_cat(t, "%");
    } else if (i < 3)                    /* (K4: the MELODY's, 0.200-0.208; the ARP's route in 0.9.29-0.9.30, SENDS'
                                          * alone since, FLEXOR) */
        pct_text(i == 1 ? set.kick.volume : set.perc.volume, t);
#if !LB_BIG
    else
        text_cat(t, SPK_NAME[set2.spk % SPK_MODES]);   /* (0.9.98: SPEAKER) */
#endif
}

/* the MIXER's strip: four channels side by side (a fader, its value; BREAK and KICK with their level meters, FX with
 * the chain's slots; their values are in the foot), drawn as one 240 x 104 picture in two 52-row strips. GROOVE:
 * swing, the drums' route */
#define MX_Y 18                          /* the faders and meters: from row 18, 80 rows (the values are in the foot) */
#define MX_H 80
static int32_t meter_px(float lv, int32_t h)   /* a level's height on an h-pixel meter: -48..0 dBFS */
{
    float db = lv > 0.0039f ? 6.0206f * brk_log2f(lv) : -48.0f;
    return (int32_t)(brk_clampf((db + 48.0f) * (1.0f / 48.0f), 0.0f, 1.0f) * (float)h + 0.5f);
}
static void mix_meter(int32_t x, float lv)
{
    int32_t h = meter_px(lv, MX_H);
    cv_rect(x, MX_Y, 5, MX_H, C_BLOCK);
    if (h)
        cv_rect(x, MX_Y + MX_H - h, 5, h, h >= MX_H - 2 ? C_WHITE : h >= MX_H * 5 / 6 ? C_AMB : C_HI);
}
static void mix_fader(int32_t x, float v, int on)   /* 0..1 from the bottom */
{
    int32_t h = (int32_t)(brk_clampf(v, 0.0f, 1.0f) * (float)MX_H + 0.5f);
    cv_rect(x, MX_Y, 14, MX_H, C_BLOCK);
    if (h)
        cv_rect(x + 2, MX_Y + MX_H - h, 10, h, on ? C_HI : C_DIM);
    cv_rect(x - 1, MX_Y + MX_H - h - 1, 16, 2, C_WHITE);   /* the cap */
}
static void mix_picture(int32_t top)
{
#if LB_BIG
#define MX_K4 ""
#else
#define MX_K4 "SPEAKER"                  /* (0.9.98) */
#endif
#if LB_NOKICK                             /* (LOAF BREAKER BREAK v2: no kick, nothing to duck with: main.c nk_cut's) */
    static const char *const NAME[7][4] = {{"BREAK", "", "PERC", MX_K4}, {"FX", "DRUMS", "", ""},
                                           {"COMP", "RATIO", "", "MAX OUT"},
                                           {"C ATTACK", "C RELEASE", "", ""},
                                           {"BREAK FLT", "DRUM FLT", "RESO", ""},
#else
    static const char *const NAME[7][4] = {{"BREAK", "KICK", "PERC", MX_K4}, {"FX", "DRUMS", "DUCKS", "ROLL"},
                                           {"COMP", "RATIO", "DUCK", "MAX OUT"},
                                           {"C ATTACK", "C RELEASE", "D RELEASE", "D SPARE"},
                                           {"BREAK FLT", "DRUM FLT", "RESO", "KICK SW"},
#endif
                                           {"KICK", "SNARE", "HAT", "ACTIVE"},
                                           {"AMOUNT", "LENGTH", "RETURN", "ON"}};
    uint32_t c;
    cv_oy = -top;                        /* (this strip's rows of the picture) */
    for (c = 0; c < 4u; c++) {
        int32_t x = (int32_t)c * 60;
        if (c)
            cv_rect(x, 4, 1, ui.mpage == 5u ? 114 : 96, C_LINE);
        if (NAME[ui.mpage % 7u][c][0])
            cv_text(x + 6, 1, &FONT_XS, NAME[ui.mpage % 7u][c], C_GRAY);
    }
    if (ui.mpage == 6u) {                /* CROSS (5 Dec 2026): a kick over 300 ms, what is kept in the kick's colour,
                                          * what the snare takes in the snare's; the kick's gain a white line */
        int32_t x, L = XB_MS[xb_len()], R = XB_MS[xb_ret()], amt = (int32_t)xb_amt(), y0 = MX_Y + MX_H;
        cv_rect(0, MX_Y, 240, MX_H, C_BLOCK);
        for (x = 0; x < 232; x++) {
            float t = (float)x * (300.0f / 232.0f), e = brk_exp2f_c(-t * (1.0f / 90.0f)), g = 1.0f, a = (float)amt * 0.05f;
            int32_t he, hk;
            if (t < 1.0f)
                g = 1.0f - a * t;
            else if (t < (float)L)
                g = 1.0f - a;
            else if (t < (float)(L + R)) {
                float q = (t - (float)L) / (float)R;
                g = 1.0f - a * (1.0f - q * q * (3.0f - 2.0f * q));
            }
            he = (int32_t)(e * (float)(MX_H - 6));
            hk = (int32_t)(e * g * (float)(MX_H - 6));
            if (he > hk)
                cv_rect(4 + x, y0 - he, 1, he - hk, DR_COL[1]);   /* (the attack the snare takes) */
            if (hk)
                cv_rect(4 + x, y0 - hk, 1, hk, DR_COL[0]);
            cv_rect(4 + x, y0 - 1 - (int32_t)(g * (float)(MX_H - 6)), 1, 1, C_WHITE);
        }
        return;
    }
    if (ui.mpage == 5u) {                /* BRK MIX (5 Dec 2026): each role's level from 0 dB (the middle), in its drum's
                                          * colour while heard; ACTIVE's four, the one taken lit */
        uint32_t j, on = (uint32_t)bmx_heard();
        const int32_t FY = 15, FH = 100; /* (6 Dec 2026: the picture 118 rows, no black keys' row: BMX_PAGE) */
        for (c = 0; c < 3u; c++) {
            int32_t x = (int32_t)c * 60 + 20, m = FY + FH / 2, v = (int32_t)bmx_lv(c);
            int32_t y = FY + FH - v * FH / 100;
            cv_rect(x, FY, 20, FH, C_BLOCK);
            cv_rect(x + 2, y < m ? y : m, 16, y < m ? m - y : y - m ? y - m : 1, on ? DR_COL[c] : C_DIM);
            cv_rect(x - 2, m, 24, 1, C_WHITE);
            if (!v)
                cv_text(x + (20 - text_w(&FONT_XS, "OFF")) / 2, FY + FH - 11, &FONT_XS, "OFF", C_GRAY);
        }
        for (j = 0; j < 6u; j++) {       /* (ON KICK the fifth, 5 Dec 2026; ON 5+13 the sixth, 6 Dec 2026; each its box,
                                          * 6 Dec 2026, FLEXOR: "que tout soit parfaitement cadré": 52 x 16, the name
                                          * centred in it, the six down to the cards) */
            int sel = bmx_act() == j;
            int32_t by = 15 + (int32_t)j * 17;
            cv_rect(183, by, 55, 16, sel ? C_BLOCK_HI : C_BLOCK);
            text_in(183, by, 55, 16, BMX_ACT_NAME[j], sel ? C_BLACK : C_GRAY, 1, 0);   /* (15 Dec 2026: on its ink) */
        }
        return;
    }
    if (ui.mpage == 4u) {                /* FILTERS (0.9.97): each kind a box, the one taken lit; RESO a fader */
        uint32_t j;
        for (c = 0; c < 2u; c++)
            for (j = 0; j < BRK_DFTS; j++) {
                int on = (c ? dft_kind() : set2.bft % BRK_DFTS) == j;
                cv_rect((int32_t)c * 60 + 6, 16 + (int32_t)j * 21, 48, 18, on ? C_BLOCK_HI : C_BLOCK);
                text_in((int32_t)c * 60 + 6, 16 + (int32_t)j * 21, 48, 18, DFT_NAME[j], on ? C_BLACK : C_GRAY, 1, 0);
            }
        mix_fader(150, (float)set2.freso * 0.01f, set2.freso > 0u);
        for (j = 0; j < KSW_N && !LB_NOKICK; j++) {
            int on = ksw_mode() == j;
            cv_rect(186, 22 + (int32_t)j * 26, 48, 22, on ? C_BLOCK_HI : C_BLOCK);
            text_in(186, 22 + (int32_t)j * 26, 48, 22, KSW_NAME[j], on ? C_BLACK : C_GRAY, 1, 0);
        }
        return;
    }
    if (ui.mpage == 3u) {                /* DYNAMICS: the four values, large */
        char t[12];
        for (c = 0; c < (LB_NOKICK ? 2u : 4u); c++) {
            mix_value(3u, (int)c, t);
            cv_text((int32_t)c * 60 + 6, 40, text_w(&FONT_B, t) <= 52 ? &FONT_B : &FONT_XS, t, C_WHITE);
        }
        return;
    }
    if (ui.mpage == 2u) {                /* MASTER: COMP and its reduction, its ratio, DUCK, MAX OUT */
        char t[8];
        mix_fader(10, (float)set.comp * 0.01f, set.comp > 0u);
        mix_meter(30, set.comp ? brk_exp2f(-comp_gr * 0.16610f) : 0.0f);   /* (the gain it leaves: 0 dB full) */
        mix_value(2u, 1, t);
        cv_text(72, 50, &FONT_B, t, set.comp ? C_WHITE : C_DIM);
        if (!LB_NOKICK)
            mix_fader(130, (float)set.duck * 0.01f, set.duck > 0u);
        mix_fader(190, (float)(12u - max_out_db()) * (1.0f / 12.0f), 1);
        return;
    }
    if (ui.mpage) {                      /* LOAF BREAKER: SENDS: FX, the chain's slots beside it; the drums' route */
        mix_fader(10, set.fx.wet, set.fx.wet > 0.005f);
        for (c = 0; c < fx_nslots(); c++) {   /* (LOAF BREAKER: BEGINNER's two) */
            const brk_fxslot_t *sl = &set.fx.slot[c];
            int on = sl->on && sl->type != FXT_EMPTY;
            cv_rect(30, MX_Y + (int32_t)c * 21, 6, 17, on ? C_BLOCK_HI : sl->type == FXT_EMPTY ? C_BLACK : C_BLOCK);
            if (sl->type == FXT_EMPTY)
                cv_rect(30, MX_Y + (int32_t)c * 21 + 8, 6, 1, C_LINE);
        }
        {                                /* the drums' route: two boxes, the one taken lit */
            int thru = set.drums_chain;
            cv_rect(66, 26, 48, 26, thru ? C_BLOCK_HI : C_BLOCK);
            text_in(66, 26, 48, 26, "THRU FX", thru ? C_BLACK : C_GRAY, 1, 0);
            cv_rect(66, 62, 48, 26, thru ? C_BLOCK : C_BLOCK_HI);
            text_in(66, 62, 48, 26, "AROUND", thru ? C_GRAY : C_BLACK, 1, 0);
        }
        {                                /* (0.9.64, FLEXOR: what DUCK ducks, the one taken lit; DUCK itself off: dim) */
            static const char *const DN[3] = {"BREAK", "PERC", "BOTH"};
            static const uint8_t DC[3] = {0u, 2u, 1u};
            uint32_t j;
            for (j = 0; j < (LB_NOKICK ? 0u : 3u); j++) {
                int on = set.duck_what % 3u == DC[j];
                cv_rect(126, 22 + (int32_t)j * 26, 48, 22, on ? (set.duck ? C_BLOCK_HI : C_LINE) : C_BLOCK);
                text_in(126, 22 + (int32_t)j * 26, 48, 22, DN[j], on ? C_BLACK : C_GRAY, 1, 0);
            }
        }
        {                                /* (0.9.40, FLEXOR: the three rolls' THRU, the one taken lit) */
            uint32_t j;
            for (j = 0; j < (LB_NOKICK ? 0u : 3u); j++) {
                int on = set.pads.rsv[0] % 3u == j;
                cv_rect(186, 22 + (int32_t)j * 26, 48, 22, on ? C_BLOCK_HI : C_BLOCK);
                text_in(186, 22 + (int32_t)j * 26, 48, 22, ROLL_THRU_NAME[j], on ? C_BLACK : C_GRAY, 1, 0);
            }
        }
        return;
    }
    mix_fader(10, (float)set.brk_level * 0.01f, set.brk_level > 0u);
    mix_meter(30, meter_brk);
    if (!LB_NOKICK) {
        mix_fader(70, set.kick.volume, set.kick.volume > 0.0f);
        mix_meter(90, meter_kick);
    }
    mix_fader(130, set.perc.volume, set.perc.volume > 0.0f);
    mix_meter(150, meter_perc);
#if !LB_BIG
    {                                    /* (0.9.98: SPEAKER, the one taken lit; the speaker cut now: its box white) */
        uint32_t j;
        for (j = 0; j < SPK_MODES; j++) {
            int on = set2.spk % SPK_MODES == j;
            cv_rect(186, 22 + (int32_t)j * 26, 48, 22, on ? (j && app_spk_cut ? C_WHITE : C_BLOCK_HI) : C_BLOCK);
            text_in(186, 22 + (int32_t)j * 26, 48, 22, SPK_NAME[j], on ? C_BLACK : C_GRAY, 1, 0);
        }
    }
#endif
}
static void draw_mixer(void)
{
    int32_t top, h = BMX_PAGE ? 118 : 104;   /* (BRK MIX: down to 205, its cards from 206) */
    for (top = 0; top < h; top += 52) {
        uint32_t n = top + 52 > h ? (uint32_t)(h - top) : 52u;
        cv_begin(240, n, C_BLACK);
        mix_picture(top);
        cv_oy = 0;
        cv_blit(0, 88u + (uint32_t)top);
    }
}
