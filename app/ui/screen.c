/* SPDX-License-Identifier: MPL-2.0 */
/* CHOPPAH: the start screen, the header, the break's waveform and the slice blocks. (Part of app.c's unity:
 * included there in order.) */

#define INTRO_STEP 55u                   /* ms between two blocks dropping in */
#define INTRO_HOLD 900u                  /* ms the finished screen stays before the slicer opens */

/* the mark: sixteen bars like a break's hits, two of them chopped out of line */
/* the break in the header: its name, a split's two ("AMEN10 + FOCUZ": the first word of each, 0.9.71) */
static const char *hdr_brk_name(void)
{
    static char t[24];
    const char *n;
    uint32_t k = 0u, j;
#if LB_NOBRK                             /* (LOAF KICKER: the kick playing in the break's place) */
    (void)n;
    (void)j;
    memcpy(t, "KICK ", 5u);
    k = 1u + set.kslot % KICK_MEMS;
    if (k >= 10u) {
        t[5] = (char)('0' + k / 10u);
        t[6] = (char)('0' + k % 10u);
        t[7] = 0;
    } else {
        t[5] = (char)('0' + k);
        t[6] = 0;
    }
    return t;
#endif
    if (!split_on())
        return break_name(set.brk);
    for (n = break_name(set.brk), j = 0; n[j] && n[j] != ' ' && k < 8u; j++)
        t[k++] = n[j];
    t[k++] = '+';
    for (n = break_name(split_b_of(set.brk)), j = 0; n[j] && n[j] != ' ' && k < 19u; j++)
        t[k++] = n[j];
    t[k] = 0;
    return t;
}
#include "pp_wave.h"                     /* (LOAF BREAKER: PRESS PLAY's picture, tools/make_pp_wave.py) */

/* the platform's own screens' faces (APP_SYS_TEXT, device/sys_text.c): the body FONT_XS, a heading FONT_B, the big
 * one FONT_B doubled (the device's: the simulator draws none of them) */
#ifndef PLAT_HOST
static int32_t app_sys_h(int face)
{
    return face == SYS_BIG ? 2 * (int32_t)FONT_B.h : face == SYS_B ? FONT_B.h : FONT_XS.h;
}
static int32_t app_sys_w(int face, const char *s)
{
    return face == SYS_BIG ? text2_w(&FONT_B, s) : text_w(face == SYS_B ? &FONT_B : &FONT_XS, s);
}
static void app_sys_text(int32_t x, int32_t y, int face, const char *s, uint16_t c)
{
    if (face == SYS_BIG)
        cv_text2(x, y, &FONT_B, s, c);
    else
        cv_text(x, y, face == SYS_B ? &FONT_B : &FONT_XS, s, c);
}
#endif

/* the version, as the screens show it: "V0.7" (a release), "DEV" (any other build) */
static void version_text(char *t)
{
    t[0] = 0;                            /* (GLOUPI BREAKS: the number alone, no "V") */
    text_cat(t, CH_VERSION);
}


/* GLOUPI BREAKS: a grey picture (tools/make_egg.py: a byte a run, bits 0-3 the grey, 4-7 the length less one) at
 * x0, y0 on the screen, w x h, in strips of 60 rows, each the screen's width (its sides black) */
static int32_t gl_amt;                   /* LOAF BREAKER TEST: the start-up glitch: how far rows jump (0: none), its seed */
static uint32_t gl_seed;
static int32_t gl_band = -1;             /* (LOAF BREAKER: VHS: the tracking band's top row, -1 none) */
static int32_t gl_shift(int32_t row)     /* a band of rows: shifted, or not (a third of the bands) */
{
    uint32_t h = ((uint32_t)row / 5u + gl_seed) * 2654435761u;
    if (!gl_amt || (h >> 28) % 3u)
        return 0;
    return (int32_t)((h >> 8) % (uint32_t)(2 * gl_amt + 1)) - gl_amt;
}
#if CH_LOGO
#if LB_BREAK
#define SPLASH_LOGO_ROW 162           /* (BREAK's: LOAF BREAKER and BREAK, 66 rows: the start screen's 116..189) */
#else
#define SPLASH_LOGO_ROW 164           /* (the splash's first row of its lettering, LOAF BREAKER, under the face) */
#endif
static void grey_draw(const uint16_t *pal, int32_t w, int32_t h, int32_t x0,
                      int32_t y0, int32_t r0)   /* (rows r0.. at y0: 29 Nov 2026, the start screen's lettering the
                                          * splash's own, its last rows: title_data.h's 6.2 KB gone; 5 Dec 2026 each
                                          * pixel range coded from its neighbours, SPLASH_AC: 5.2 KB, 8.7 KB Huffman
                                          * coded, 12.7 KB as RLE; decoded once a drawing, 2.9 KB of stack) */
{
    uint16_t pr[AC_CTX];
    uint8_t rw[2][SPLASH_W];
    ac_t a;
    int32_t r, sh, y = 0;
    ac_open(&a, pr, SPLASH_AC, sizeof SPLASH_AC);
    for (r = r0; r < h; r += sh) {
        sh = h - r < 60 ? h - r : 60;
        cv_begin(240, (uint32_t)sh, C_BLACK);
        for (; y < r + sh; y++) {
            uint8_t *cur = rw[y & 1], *up = rw[(y & 1) ^ 1];
            int32_t x, x1;
            uint32_t left = 0u;
            for (x = 0; x < w; x++)
                cur[x] = (uint8_t)(left = ac_grey(&a, pr, left, y ? up[x] : 0u));
            if (y < r)
                continue;
            for (x = 0; x < w; x = x1) {     /* (drawn as runs of one grey) */
                uint32_t c = cur[x];
                for (x1 = x + 1; x1 < w && cur[x1] == c; x1++)
                    ;
                if (c) {
                    int32_t g = gl_shift(y);   /* (the glitch: the band shifted, its light greyed) */
                    cv_rect(x0 + x + g, y - r, x1 - x, 1, g ? (g & 1 ? RGB(150, 150, 156) : pal[c]) : pal[c]);
                }
            }
        }
        if (gl_amt) {                    /* (LOAF BREAKER: VHS: the tracking band rolling down, a smear of grey
                                          * noise, the row above it dark; specks here and there) */
            int32_t k;
            for (k = 0; k < sh; k++) {
                int32_t row = r + k, in = row >= gl_band && row < gl_band + 7;
                uint32_t hsh = ((uint32_t)row * 2246822519u) ^ (gl_seed * 3266489917u), m;
                if (row == gl_band - 1)
                    cv_rect(0, k, 240, 1, C_BLACK);
                for (m = 0; m < (in ? 26u : 2u); m++) {
                    uint32_t q = (hsh += 0x9E3779B9u) * 2654435761u, lv = 90u + (q >> 25);
                    cv_rect((int32_t)((q >> 8) % 240u), k, in ? 2 + (int32_t)((q >> 4) & 7u) : 1, 1,
                            RGB(lv, lv, lv + 6u));
                }
            }
        }
        cv_blit(0, (uint32_t)(y0 + r - r0));
    }
}
#endif



#if !CH_LOGO
static void txt_logo(uint32_t y)         /* (the CUSTOM: no picture, its name in words, LOAF BREAKER and CUSTOM) */
{
    cv_begin(240, 44, C_BLACK);         /* (CUSTOM over LOAF, BREAKER under it: 76 rows) */
    cv_text((240 - text_w(&FONT_T, "CUSTOM")) / 2, 0, &FONT_T, "CUSTOM", C_AMB);
    cv_text2((240 - 2 * text_w(&FONT_B, "LOAF")) / 2, 10, &FONT_B, "LOAF", C_HI);
    cv_blit(0, y);
    cv_begin(240, 32, C_BLACK);
    cv_text2((240 - 2 * text_w(&FONT_B, "BREAKER")) / 2, 0, &FONT_B, "BREAKER", C_HI);
    cv_blit(0, y + 44u);
}
#endif

/* fm1-base's first screen at power-on, while the breaks are decoded (APP_SPLASH): the mark and the name (LOAF
 * BREAKER: its picture, nearly the whole screen, the version at the top right; held 1.5 s, app_frame) */
static uint32_t splash_t;                /* when it was drawn (0: gone) */
static void splash_glitch(uint32_t age)  /* LOAF BREAKER TEST: the start-up picture, its rows jumping, settling by 700 ms */
{
#if CH_LOGO
    gl_amt = age < 700u ? (int32_t)((700u - age) * 24u / 700u) + 1 : 0;
    gl_seed = age / 40u;
    sfx_splash_d = 255u;                 /* (ROCKET HITECH: the embroidery's colours clean, its rows still jumping) */
    gl_band = age < 700u ? (int32_t)(age * (uint32_t)SPLASH_H / 560u) - 8 : -1;   /* (rolling down the picture) */
    grey_draw(SPLASH_PAL, SPLASH_W, SPLASH_H, (240 - SPLASH_W) / 2, 240 - SPLASH_H, 0);
    gl_amt = 0;
    gl_band = -1;
    sfx_splash_d = 0u;
#else
    (void)age;
#endif
}
void app_splash(void)
{
    lcd_fill(0, 0, 240, 240, C_BLACK);
#if CH_LOGO
    sfx_splash_d = 255u;                 /* (ROCKET HITECH: the embroidery's colours clean, no red off) */
    grey_draw(SPLASH_PAL, SPLASH_W, SPLASH_H, (240 - SPLASH_W) / 2, 240 - SPLASH_H, 0);
    sfx_splash_d = 0u;
    {
        char t[24];                     /* (a TEST's "0.268 TEST 12" too) */
        version_text(t);
        cv_begin(240, 240 - SPLASH_H, C_BLACK);
        cv_text(234 - text_w(&FONT_T, t), 1, &FONT_T, t, C_GRAY);
        cv_blit(0, 0);
    }
    splash_t = plat_ms() | 1u;
#else
    txt_logo(84);
    {
        char t[24];
        version_text(t);
        cv_begin(240, 20, C_BLACK);
        cv_text((240 - text_w(&FONT_T, t)) / 2, 2, &FONT_T, t, C_GRAY);
        cv_blit(0, 210);
    }
#endif
}

static void intro_draw(uint32_t now)
{
    uint32_t shown = (now - ui.intro_t0) / INTRO_STEP + 1u;
    char t[32];
    if (shown > 16u)
        shown = 16u;
    if (!ui.intro_drawn)                 /* GLOUPI BREAKS: the splash's picture away first (this screen draws in bands) */
        lcd_fill(0, 0, 240, 240, C_BLACK);
    if (shown != ui.intro_drawn) {       /* LOAF BREAKER: a bar of APACHE with the kick on 1 and 9 through SUB DRIVE,
                                          * as the CDJ view draws it (pp_wave.h: the lows red, the mids green, the highs
                                          * blue), across the screen, nearly as tall as it goes, coming in a step at a
                                          * time, clean of the screen effects */
        uint32_t x, band;
        ui.intro_drawn = (uint8_t)shown;
        for (band = 0; band < 2u; band++) {   /* (y 38..110, two bands of 36 about y 74) */
            cv_begin(240, 36, C_BLACK);
            for (x = 0; x < shown * 15u && x < 240u; x++) {
                const uint8_t *v = PP_WAVE[x];
                uint32_t m = v[0] > v[1] ? v[0] : v[1], br = 110u + (uint32_t)v[3] * 145u / 255u;
                int32_t h = (int32_t)((uint32_t)v[3] * 32u / 255u);
                if (v[2] > m)
                    m = v[2];
                if (m && h)
                    cv_rect((int32_t)x, 36 - (int32_t)band * 36 - h, 1, 2 * h + 1,
                            RGB(v[0] * 255u / m * br / 255u, v[1] * 255u / m * br / 255u, v[2] * 255u / m * br / 255u));
            }
            sfx_splash_d = 255u;         /* (no screen effect on it: its colours clean) */
            cv_blit(0, 38u + band * 36u);
            sfx_splash_d = 0u;
        }
    }
    if (ui.redraw & RG_HEAD) {
        const brk_break_t *b = brk_get_break();
        cv_begin(240, 20, C_BLACK);      /* the version, at the top */
        version_text(t);
        cv_text((240 - text_w(&FONT_T, t)) / 2, 2, &FONT_T, t, C_GRAY);
        cv_blit(0, 16);
#if CH_LOGO                              /* LOAF BREAKER: its lettering */
        grey_draw(SPLASH_PAL, SPLASH_W, SPLASH_H, (240 - SPLASH_W) / 2, 116,
                  SPLASH_LOGO_ROW);      /* (the splash's lettering, its last rows) */
#else
        txt_logo(112);
#endif
        cv_begin(240, 50, C_BLACK);
        t[0] = 0;
        text_cat(t, LB_NOBRK ? hdr_brk_name() : b ? b->name : "");   /* (LOAF KICKER: the kick, its break unheard) */
        cv_text((240 - text_w(&FONT_XS, t)) / 2, 2, &FONT_XS, t, C_GRAY);
        cv_text((240 - text_w(&FONT_T, "PRESS PLAY")) / 2, 20, &FONT_T, "PRESS PLAY", C_AMB);
        cv_text((240 - text_w(&FONT_T, "BY FLEXOR - BASED ON CHOPPAH")) / 2, 36, &FONT_T,   /* (0.268, FLEXOR: his
                                          * own firmware now, CHOPPAH credited) */
                "BY FLEXOR - BASED ON CHOPPAH", C_DIM);
        cv_blit(0, 190);
        ui.redraw = 0u;
    }
}

/* RESET ALL's screen: plain words, in four strips of 60 rows (a brain and an ice pick, LOBOTOMIZED, until 4 Dec 2026:
 * FLEXOR, "quelque chose de plus simple, comme du texte") */
static void draw_lobotomy(void)
{
    uint32_t band;
    for (band = 0; band < 4u; band++) {
        int32_t top = (int32_t)band * 60;
        cv_begin(240, 60, C_BLACK);
        cv_oy = -top;
        cv_text2((240 - text2_w(&FONT_B, "RESET ALL")) / 2, 96, &FONT_B, "RESET ALL", C_HI);
        cv_text((240 - text_w(&FONT_XS, "ALL SETTINGS CLEARED")) / 2, 132, &FONT_XS, "ALL SETTINGS CLEARED", C_GRAY);
        cv_oy = 0;
        cv_blit(0, (uint32_t)top);
    }
}

/* the start screen's lights: a comet runs through the buttons as the break drops in (OCT- and OCT+, the top row left
 * to right, the bottom row back), a tail of mid-lit buttons behind it and the ones it passed glowing; then all flash
 * as the mark completes, and PLAY blinks green with PRESS PLAY. Returns 0 once the start screen is over */
/* the buttons' comet's way round: OCT- and OCT+, the top row left to right, the bottom row back (the demo's too) */
static const uint8_t PATH[NB] = {B_OCTDN, B_OCTUP, B_FX, B_SEL, B_ENV, B_LFO, B_EDIT, B_GLO,
                                 B_REC, B_PLAY, B_SEQ, B_ARP, B_SAVE, B_HOME};
static int intro_leds(uint32_t now)
{
    uint32_t t = now - ui.intro_t0, run = 16u * INTRO_STEP, b = 0u, mid = 0u, dim = 0u, i;
    if (!ui.intro)
        return 0;
    if (t < run) {                       /* the comet */
        uint32_t head = t * (NB + 2u) / run;   /* (+2: its tail runs out too) */
        for (i = 0; i < NB; i++)
            if (i == head)
                b |= 1u << PATH[i];
            else if (i + 2u >= head && i < head)
                mid |= 1u << PATH[i];
            else if (i < head)
                dim |= 1u << PATH[i];
    } else if (t < run + 160u)           /* the mark complete: all flash */
        b = ((1u << NB) - 1u) | LED_PLAY_GREEN;
    else {                               /* PRESS PLAY: PLAY blinks green, the rest glow */
        dim = ((1u << NB) - 1u) & ~(1u << B_PLAY);
        if ((t - run - 160u) % 500u < 250u)
            b = LED_PLAY_GREEN;
    }
    plat_lights(b, 0u, dim, 0u, 1);
    plat_lights_mid(mid, 0u);
    return 1;
}

static void intro_end(void)
{
    ui.intro = 0u;
    lcd_fill(0, 0, 240, 240, C_BLACK);
    ui.redraw = RG_ALL;
}

/* the header's level meter: what leaves, left and right, -48..0 dBFS in 18 steps of 2.7 dB; amber from -8 dB, the
 * top white near full scale */
static void draw_meter(void)
{
    float lv[2];
    uint32_t c;
    int32_t h;
    lv[0] = meter_l;
    lv[1] = meter_r;
    cv_begin(8, 20, C_BLACK);
    for (c = 0; c < 2u; c++) {
        for (h = 0; h < 18; h++)         /* the steps it is above: -48 dB + 2.67 dB each (2^(dB / 6.02)) */
            if (lv[c] < brk_exp2f(((float)h * (48.0f / 18.0f) - 48.0f) * (1.0f / 6.0206f)))
                break;
        cv_rect((int32_t)c * 4, 1, 3, 18, C_BLOCK);
        if (h)
            cv_rect((int32_t)c * 4, 19 - h, 3, h, h >= 18 ? C_WHITE : h >= 15 ? C_AMB : C_HI);
    }
    cv_blit(ui.meter_x, 4);
}

/* the header: the break and the tempo, a play / stop mark; or a message for a moment */
/* the battery (CHOPPAH 1.0's, plat_battery): three bars from the foot, red at one or none, a USB host powering the
 * FM-1 shows a bolt instead. 9 wide, rows 4..20 (the header's canvas); -1 (not read yet): nothing */
#define BATT_W 9                         /* the body's width (the nub 3 wide on top of it) */
#define BATT_LOW RGB(255, 104, 72)       /* one bar or none: red */
static void draw_batt(int32_t x, int b)
{
    uint16_t c = b >= 0 && b <= 1 ? BATT_LOW : C_DIM;
    int32_t i;
    if (b < 0)
        return;
    cv_rect(x + 3, 4, 3, 2, c);           /* the nub */
    cv_rect(x, 6, BATT_W, 14, c);         /* the body's frame */
    cv_rect(x + 1, 7, BATT_W - 2, 12, C_BLACK);
    if (b == 4) {                        /* a USB host powers the FM-1: a bolt */
        cv_line(x + 5, 7, x + 2, 12, C_HI);
        cv_line(x + 2, 12, x + 6, 12, C_HI);
        cv_line(x + 6, 12, x + 3, 18, C_HI);
        return;
    }
    for (i = 0; i < b && i < 3; i++)      /* the bars from the foot up */
        cv_rect(x + 2, 15 - i * 4, BATT_W - 4, 3, b <= 1 ? BATT_LOW : C_HI);
}

static void draw_head(const brk_status_t *st, const brk_break_t *b, uint32_t now)
{
    char t[24];
    cv_begin(240, 28, C_BLACK);
    ui.meter_x = 0;
    if (now < ui.msg_until) {            /* (15 Dec 2026, FLEXOR: "bien cadré": never under the battery, x 220: FONT_B,
                                          * else FONT_XS, else on two lines as the TUTORIAL's) */
        if (text_w(&FONT_B, ui.msg[0]) + 8 + text_w(&FONT_B, ui.msg[1]) <= 212) {
            int32_t x = cv_text(8, 6, &FONT_B, ui.msg[0], C_WHITE);
            cv_text(x + 8, 6, &FONT_B, ui.msg[1], C_HI);
        } else if (text_w(&FONT_XS, ui.msg[0]) + 6 + text_w(&FONT_XS, ui.msg[1]) <= 212) {
            int32_t x = cv_text(8, 7, &FONT_XS, ui.msg[0], C_WHITE);
            cv_text(x + 6, 7, &FONT_XS, ui.msg[1], C_HI);
        } else {
            text_in(6, 1, 214, 12, ui.msg[0], C_WHITE, 0, 1);
            text_in(6, 13, 214, 12, ui.msg[1], C_HI, 0, 1);
        }
    } else if (tut_on()) {               /* LOAF BREAKER: the TUTORIAL: its step, what to do */
        char a[40], w[40];
        tut_head(a, w);
        cv_text(8, 2, &FONT_T, a, C_AMB);
        cv_text(8, 14, &FONT_T, w, tut_ok ? C_HI : C_WHITE);   /* (done: "OK!  NEXT IN 4 S") */
    } else {
        if (st->playing) {               /* a play triangle, or a stop square */
            int32_t r;
            for (r = 0; r < 6; r++)
                cv_rect(8 + r, 8 + r, 1, 13 - 2 * r, C_HI);
        } else
            cv_rect(8, 9, 10, 10, C_DIM);
        {                                /* the break, the pattern (> one queued), REC */
            int32_t x = cv_text(24, 6, &FONT_B, LB_NOBRK ? hdr_brk_name() : !b ? "NO BREAK" : brk_pick >= 0 ? break_name((uint32_t)brk_pick) :
                                hdr_brk_name(), brk_pick >= 0 ? C_GRAY : brk_next >= 0 ? C_AMB : C_WHITE);   /* (amber:
                                          * still to come; grey: browsed, 9 Dec 2026) */
            t[0] = 0;
            if (ch_run >= 0 || ch_pend >= 0) {   /* (8 Dec 2026: the chain playing, or picked: "C1 P3", "C2>") */
                chain_name(t, 0, (uint32_t)(ch_pend >= 0 ? ch_pend : ch_run));
                text_cat(t, ch_pend >= 0 ? ">" : " ");
            }
            if (ch_pend < 0) {
                uint32_t n = text_n(t);
                t[n] = 'P';
                int_text((int32_t)pat_cur() + 1, t + n + 1);
                if (pat_next >= 0)
                    text_cat(t, ">");
            }
            x = cv_text(x + 6, 10, &FONT_T, t, pat_next >= 0 || ch_pend >= 0 ? C_AMB : C_GRAY);
            if (!NOVICE && !LB_NOBRK) {           /* (7 Dec 2026, FLEXOR: "à côté de P1 ... BP avec le nom du pattern de break
                                          * ... pas en mode débutant": BRK SEQ's pattern behind it, BPn or the preset's
                                          * name, dim while off or empty, amber with > when one is asked; cut to the
                                          * room left of the tempo) */
                char nm[24], tp[12];
                int32_t room;
                tenths_text(set.tempo_x10, tp);
                room = 218 - text_w(&FONT_B, tp) - text_w(&FONT_T, "BPM") - 12 - 3 - (x + 5);   /* (to the level meter,
                                          * 3 px clear of it) */
                uint32_t n;
                nm[0] = 0;
                if (bch_run >= 0 || bch_pend >= 0) {   /* (8 Dec 2026: the BRK CHAIN: "B1 BP3") */
                    chain_name(nm, 1, (uint32_t)(bch_pend >= 0 ? bch_pend : bch_run));
                    text_cat(nm, " ");
                }
                pl_name(pl_next < PL_WHEEL ? pl_next : set2.pl_cur, nm + text_n(nm));
                if (pl_next < PL_WHEEL)
                    text_cat(nm, ">");
                for (n = 0u; nm[n]; n++)
                    ;
                while (n > 2u && text_w(&FONT_T, nm) > room)
                    nm[--n] = 0;
                if (n && text_w(&FONT_T, nm) <= room)
                    x = cv_text(x + 5, 10, &FONT_T, nm, pl_next < PL_WHEEL ? C_AMB : poly_heard() ? C_GRAY : C_DIM);
            }
            if (!LB_CUSTOM && ui.trk_on) {   /* LOAF BREAKER: a track playing: "T1" */
                t[0] = 'T';
                int_text((int32_t)set.trk + 1, t + 1);
                x = cv_text(x + 5, 10, &FONT_T, t, C_HI);
            }
            if (ui.rec)
                cv_text(x + 5, 10, &FONT_T, "REC", C_AMB);
        }
        tenths_text(set.tempo_x10, t);
        cv_text(222 - text_w(&FONT_B, t), 6, &FONT_B, t,   /* (LOAF BREAKER: 10 left, the battery's room; TEST: white
                                          * on each beat) */
                st->playing && st->bar16 >= 0 && !(st->bar16 & 3) ? C_WHITE : C_HI);
        ui.meter_x = (int16_t)(218 - text_w(&FONT_B, t) - text_w(&FONT_T, "BPM") - 12);   /* left of BPM */
        cv_text(218 - text_w(&FONT_B, t) - text_w(&FONT_T, ext_active() ? "EXT" : "BPM"), 10, &FONT_T,
                ext_active() ? "EXT" : "BPM", ext_active() ? C_AMB : C_GRAY);
    }
    draw_batt(229, plat_battery());      /* LOAF BREAKER: the battery (CHOPPAH 1.0's), always at the right end */
    cv_rect(0, 27, 240, 1, now - ui.kick_t < 90u ? C_HI : C_LINE);   /* (TEST: lit on each kick) */
    if (st->playing && st->bar16 >= 0)   /* (TEST: the bar's beats, four ticks under the header, the one now lit) */
        cv_rect(2 + (st->bar16 >> 2) * 60, 26, 56, 1, C_GRAY);
    cv_blit(0, 0);
}

/* the whole break: its waveform, the slice markers, the slice sounding lit, the playhead (44 rows, under the tab
 * bar) */
static void chain_bands(void);
static void draw_wave(const brk_status_t *st, const brk_break_t *b)
{
    uint32_t i;
    int32_t H = TALL_PAGE ? 20 : 44, M = H / 2;   /* (1 Dec 2026, FLEXOR: "réduire un petit peu la waveform du break en
                                          * haut pour le séquenceur de break": 20 rows there, the grid under it) */
    if (ui.page == PG_HOME && ui.hkick && kkv_view())
        return;                          /* (19 Dec 2026: KICKS's TOP and SCROLL views draw the strip themselves,
                                          * cdj.c draw_kkscroll) */
    cv_begin(240, (uint32_t)H, C_BLACK);
#if LB_NOBRK                             /* (LOAF KICKER: no break: the strip is what leaves the mix, the kicks and drums,
                                          * the last bar scrolling in from the right as HOME's CDJ view, a column a 15th
                                          * of a 16th; the beats ticked, the bar's first lit) */
    (void)b;
    (void)i;
    {
        uint32_t w = scope_w, x;
        int32_t s16 = st->bar16 >= 0 ? st->bar16 : 0, k;
        float spx = 15.0f, ph = st->playing ? st->phase : 0.0f;
        for (x = 0; x < 240u; x++) {
            uint32_t back = 239u - x, m;
            const uint8_t *v;
            int32_t h;
            if (back >= w || back >= SCOPE_N)
                continue;
            v = scope[(w - 1u - back) % SCOPE_N];
            h = (int32_t)((uint32_t)v[3] * (uint32_t)(M - 1) / 255u);
            m = v[0] > v[1] ? v[0] : v[1];
            if (v[2] > m)
                m = v[2];
            if (!m || !h)
                continue;
            if (strip_style() == SS_GREY)
                cv_rect((int32_t)x, M - h, 1, 2 * h + 1, C_GRAY);
            else
                wave_col((int32_t)x, M, h, v[0], v[1], v[2], 110u + (uint32_t)v[3] * 145u / 255u, ws_style(), 0);
        }
        for (k = 0; k < 5; k++) {        /* the beats back from now */
            int32_t at = s16 - s16 % 4 - 4 * k, xb = 239 - (int32_t)((float)(s16 % 4 + 4 * k) * spx + ph * spx);
            if (xb < 0)
                break;
            cv_rect(xb, 0, 1, 4, ((at % 16) + 16) % 16 ? C_GRAY : C_HI);
            cv_rect(xb, H - 4, 1, 4, ((at % 16) + 16) % 16 ? C_GRAY : C_HI);
        }
        cv_rect(238, 0, 2, H, C_WHITE);  /* the playhead, at the edge */
    }
    cv_blit(0, 44);
    return;
#endif
    if (b && b->len) {
        int32_t lit_a = -1, lit_z = -1;
        if (st->slice >= 0) {
            lit_a = (int32_t)(b->slice[st->slice] * 240u / b->len);
            lit_z = (int32_t)(b->slice[st->slice + 1] * 240u / b->len);
            cv_rect(lit_a, 1, lit_z - lit_a, H - 2, C_BLOCK);
            if (set.gate && set.gate < 100u && st->key < 0)   /* gated: only the part that sounds lit */
                lit_z = lit_a + ((lit_z - lit_a) * (int32_t)set.gate + 99) / 100;
        }
        if (strip_style() == SS_GREY)    /* (GREY: as it always was, the peaks) */
            for (i = 0; i < 240u; i++) {
                int32_t h = wave_px[i] * 5 * H / 264;
                cv_rect((int32_t)i, M - h, 1, 2 * h + 1, (int32_t)i >= lit_a && (int32_t)i < lit_z ? C_HI : C_DIM);
            }
        else {                           /* (0.9.70, FLEXOR: in colour, by its level as heard; the beats behind, the
                                          * bar's first brighter; out of the slice sounding a little darker) */
            uint32_t nb = (b->bars ? b->bars : 2u) * 4u, k;
            for (k = 1u; k < nb; k++)
                cv_rect((int32_t)(k * 240u / nb), H / 7, 1, H - H / 7, k % 4u ? C_LINE : C_DIM);
            for (i = 0; i < 240u; i++)
                wave_col((int32_t)i, M, H == 44 ? wave_b[i][0] : wave_b[i][0] * H / 44, wave_b[i][1], wave_b[i][2], wave_b[i][3],
                         (int32_t)i >= lit_a && (int32_t)i < lit_z ? 255u : 185u, SS_WS[strip_style()], 0);
        }
        for (i = 1; i < b->nslices; i++)
            cv_rect((int32_t)(b->slice[i] * 240u / b->len), 0, 1, H / 9, C_GRAY);
        if (st->slice >= 0)
            cv_rect((int32_t)((uint32_t)st->pos * 240u / b->len), 0, 1, H, C_WHITE);
    }
    if (HOME_PG(ui.page))
        chain_bands();
    cv_blit(0, 44);
}
static void chain_bands(void)
{
    {                                    /* (15 Dec 2026, FLEXOR: "juste en dessous des onglets du haut dans le menu Home
                                          * ... des carrés qui soient au nombre de 8 ... qui suivent le nombre de patterns
                                          * sur lesquels je suis", as the bar's beats under the header): the chain playing,
                                          * a band a place over the wave's top, the one playing lit, the places a drop
                                          * lands on (its first and its half) brighter, the one a drop goes to blinking */
        uint8_t rows[8];
        int32_t at;
        uint32_t n = chain_rows(rows, &at), i;
        if (!ui.trk_on)
            for (i = 0; i < n; i++) {
                int32_t x = 2 + (int32_t)(i * 240u / n);
                uint16_t c = ch_drow == (int8_t)(rows[i] + (chain_brk() ? 8u : 0u)) && (int32_t)i != at ? (plat_ms() >> 8 & 1u ? C_WHITE : C_GRAY)
                           : (int32_t)i == at ? C_HI : chain_landing(i, n) ? C_GRAY : C_DIM;
                cv_rect(x, 0, (int32_t)(240u / n) - 4, 2, c);
            }
    }
}

/* (18 Dec 2026, a TEST, issue #10) HOME › KICKS: the sixteen white keys as tiles where the slices are, each its rhythm
 * in sixteen dots (the triplets twelve, three a row), the 16th playing white; the key held (LATCH: latched) framed white; 16 a kick by hand; K2 OFF:
 * dimmed, the keys the slices. hk_tile one tile, 28 x 50 at x of the canvas (19 Dec 2026: SCROLL's key playing too) */
LC_NOINLINE static void hk_tile(uint32_t k, int32_t x, uint32_t keys, int32_t now)   /* (noinline: the checker names it) */
{
    uint32_t j;
    char t[4];
    int32_t held = kk_lat && k < 15u ? (int32_t)k == kr_lat : (int32_t)((keys >> WK[k]) & 1u);   /* (LATCH: the latched) */
    uint32_t co = 0u;                    /* (CHAIN: its place in the chain, 1..4, 0 out of it) */
    int on;
    if (kk_mode == 4u) {                 /* (18 Dec 2026, CHAIN: its keys framed, the one playing lit, blinking) */
        for (j = 0; j < kk_cn; j++)
            if (kk_chn[j] == (int8_t)k)
                co = j + 1u;
        held = co != 0u;
        on = co && kick_rcn && co - 1u == kick_rci % kick_rcn && (plat_ms() / 250u & 1u);
    } else
        on = kk_mode && held;
    uint16_t ground = on ? C_BLOCK_HI : C_BLOCK;
    cv_rect(x, 0, 28, 50, held ? C_WHITE : ground);
    if (held)
        cv_rect(x + 2, 2, 24, 46, ground);
    if (k == 15u) {                      /* (a kick by hand: its shape) */
        for (j = 0; j < 22u; j++) {
            int32_t h = (int32_t)(30u - j * 30u / 24u);
            cv_rect(x + 3 + (int32_t)j, 18 - h / 2, 1, h, !kk_mode ? C_LINE : on ? C_BLACK : C_HI);
        }
    } else {
        uint32_t tri = kr_tri(k), n = tri ? 12u : 16u, m = kr_mask(k);   /* (18 Dec 2026: the bank played, SEQ › KICK
                                          * KEYS) */
        for (j = 0; j < n; j++) {
            uint32_t s16 = tri ? j * 4u / 3u : j, lit = tri || (m >> j & 1u);
            uint16_t c = !kk_mode ? (lit ? C_GRAY : C_LINE) : !lit ? C_LINE :
                         on && (int32_t)s16 == now ? C_WHITE : on ? C_BLACK : C_HI;
            if (tri)                     /* (18 Dec 2026, FLEXOR: the triplets seen as such: three a beat, a row a beat,
                                          * spread over the row's width) */
                cv_rect(x + 3 + (int32_t)(j % 3u) * 9, 4 + (int32_t)(j / 3u) * 7, 4, 4, c);
            else
                cv_rect(x + 3 + (int32_t)(j % 4u) * 6, 4 + (int32_t)(j / 4u) * 7, 4, 4, c);
        }
    }
    int_text((int32_t)k + 1, t);
    text_in(x + 2, 31, co ? 13 : 24, 16, t, on ? C_BLACK : kk_mode ? C_AMB : C_LINE, 0, 1);
    if (co) {                            /* (its place in the chain, boxed at the right) */
        char c2[2] = {(char)('0' + co), 0};
        cv_rect(x + 14, 33, 10, 13, on ? C_BLACK : C_WHITE);
        text_in(x + 14, 33, 10, 13, c2, on ? C_WHITE : C_BLACK, 0, 0);
    }
}
static int32_t kk_now(const brk_status_t *st) { return st->playing && st->bar64 >= 0 ? st->bar64 & 15 : -1; }
LC_NOINLINE static void draw_kkeys(const brk_status_t *st, uint32_t keys)   /* (noinline: the checker names it) */
{
    uint32_t row, k;
    for (row = 0; row < 2u; row++) {
        cv_begin(240, 52, C_BLACK);
        for (k = row * 8u; k < row * 8u + 8u; k++)
            hk_tile(k, 1 + (int32_t)(k % 8u) * 30, keys, kk_now(st));
        cv_blit(0, 88u + row * 52u);
    }
}
static void draw_blocks(const brk_status_t *st, uint32_t keys)
{
    uint32_t row, k, c;
    char t[4];
    for (row = 0; row < 2u; row++) {
        cv_begin(240, 52, C_BLACK);
        for (k = row * 8u; k < row * 8u + 8u; k++) {
            int32_t x = 1 + (int32_t)(k % 8u) * 30, held = (keys >> WK[k]) & 1u;
            int on = ui.rec && !st->playing ? k == rec_step % 16u   /* LOAF BREAKER: REC stopped, the step the
                                          * next key writes (its half: REC STEP's popup) */
                                            : st->slice == (int32_t)k, have = k < blk_n;
            uint16_t ground = on ? C_BLOCK_HI : C_BLOCK, ink = on ? C_BLACK : have ? C_GRAY : C_LINE;
            cv_rect(x, 0, 28, 50, held ? C_WHITE : ground);
            if (held)
                cv_rect(x + 2, 2, 24, 46, ground);
            if (have) {
                /* (15 Dec 2026, FLEXOR: "les cases du break soient aussi avec la waveform couleur comme la petite waveform
                 * du haut"): each column in the strip's colours (SYSTEM › DISPLAY's PRESETS; GREY as before), from
                 * wave_b's columns of the slice's span, as ROLL VIEW's COLOR */
                const brk_break_t *bw = brk_get_break();
                uint32_t ss = strip_style(), wa = 0u, wz = 1u;
                int col = ss != SS_GREY && bw && bw->len && k < BRK_MAX_SLICES;
                if (col) {
                    wa = bw->slice[k] * 240u / bw->len;
                    wz = bw->slice[k + 1u] * 240u / bw->len;
                    if (wz <= wa)
                        wz = wa + 1u;
                }
                for (c = 0; c < BLK_W - 4u; c++) {   /* the slice's shape, 22 columns of its 26, lower: the role's letter above */
                    int32_t h = blk_px[k][c * BLK_W / (BLK_W - 4u)] * 9 / 10;
                    uint32_t w = wa + (wz - wa) * c / (BLK_W - 4u);
                    if (w > 239u)
                        w = 239u;
                    if (col && h > 0 && (wave_b[w][1] | wave_b[w][2] | wave_b[w][3]))
                        wave_col(x + 3 + (int32_t)c, 24, h / 2, wave_b[w][1], wave_b[w][2], wave_b[w][3], on ? 255u : 215u,
                                 SS_WS[ss], 0);
                    else
                        cv_rect(x + 3 + (int32_t)c, 24 - h / 2, 1, h + 1, ink);
                }
            }
            if (have) {                  /* (29 Nov 2026, FLEXOR, as CHOPPAH's: the slice's role heard, K S H P, top
                                          * left: brk_auto_roles, the Slice Map CHAOS uses) */
                const brk_break_t *bb = brk_get_break();
                uint32_t r = bb && k < BRK_MAX_SLICES ? bb->roles[k] : 0u;
                const char *rl = r & 1u << BRK_ROLE_KICK ? "K" : r & 1u << BRK_ROLE_SNARE ? "S" :
                                 r & 1u << BRK_ROLE_HAT ? "H" : r & 1u << BRK_ROLE_PERC ? "P" : "";
                if (rl[0])               /* (white, as at first, the shape lower so they never meet: FLEXOR "pas fan
                                          * des couleurs") */
                    cv_text(x + 3, 0, &FONT_XS, rl, on ? C_BLACK : C_WHITE);   /* (15 Dec 2026: a pixel up, clear of
                                          * the shape) */
            }
            int_text((int32_t)k + 1, t);
            cv_text(x + 3, 35, &FONT_T, t, on ? C_BLACK : have ? C_AMB : C_LINE);
            if (have && key_custom((int)k))  /* a loop of its own: a dot */
                cv_rect(x + 21, 39, 4, 4, on ? C_BLACK : C_HI);
            if (have && (set.slx[k].type || set.slx[k].level < 100u))   /* an effect of its own: its tag (15 Dec
                                          * 2026: a saved type past BRK_SLX none, as the engine and keys.c read it) */
                cv_text(x + 13, 35, &FONT_XS, set.slx[k].type ? SLX_TAG[set.slx[k].type < BRK_SLX ? set.slx[k].type : 0u] : "LV",
                        on ? C_BLACK : C_HI);
        }
        cv_blit(0, 88u + row * 52u);
    }
}
