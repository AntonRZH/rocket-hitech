/* SPDX-License-Identifier: MPL-2.0 */
/* CHOPPAH: the GLOBAL page: MIDI clock, Bluetooth MIDI, pitch, snap, RESET ALL. (Part of app.c's unity: included
 * there in order.) */

static void reset_all(void);             /* (below, with the break's change) */
static void bk_release_all(void);        /* (ovl.c: whatever a black key had on lets go) */
/* the GLOBAL page's knobs: clock in, clock out, Bluetooth, where MIDI goes */
static uint8_t *sfx_knob(int i)          /* LOAF BREAKER: GLO EFFECTS' K1-K4: AMOUNT, on a KICK, at the DROP, LENGTH */
{
    return i == 0 ? &set.scrfx : i == 1 ? &set.sfx_kick : i == 2 ? &set.sfx_drop : &set.sfx_len;
}
static void sfx_toggle(uint32_t e, int on)   /* LOAF BREAKER: GLO EFFECTS: effect e (SFX_*) on (1), off (0), or turned
                                          * over (-1) */
{
    uint8_t b = (uint8_t)(1u << (e - 1u));
    set.sfx_on = (uint8_t)(on < 0 ? set.sfx_on ^ b : on ? set.sfx_on | b : set.sfx_on & ~b);
    ui.sfx_cur = (uint8_t)e;
    changed();
    app_say(SFX_NAME[e], set.sfx_on & b ? "ON" : "OFF");
    ui.redraw = RG_ALL;
}
/* LOAF BREAKER (0.201, the pages by domain): two parts of this page's code are shown elsewhere: GP_BREAK, the break's
 * PITCH, GRAIN, SNAP and LEVEL, is SOUNDS' BREAK (SEL + EDIT); GP_FILL, SWING and FILL, is PATTERN's GROOVE (SEQ's
 * ALGORITHM past KEYS, SEL + ARP). SYSTEM (GLO) itself: MIDI, SETUP, EFFECTS, FX SET, RESET */
#define GP_BREAK 1u
#define GP_FILL 6u
#define GP_LIGHTS 7u                     /* (0.9.57, FLEXOR: the LEDs: GLOW and the PULSE) */
#define GLO_HSET 0xF0u                   /* (0.9.56, FLEXOR: HOME's SETTINGS, its page PG_HSET, now SYSTEM's, after SETUP) */
#if LB_CUT_SFX                           /* (CUSTOM: no SCREEN FX: its page ROLL VIEW alone, SCREEN SET gone) */
#define NGLO 6u
static const uint8_t GLO_ORD[NGLO] = {0u, 2u, GLO_HSET, 3u, GP_LIGHTS, 5u};
#else
#define NGLO 7u
static const uint8_t GLO_ORD[NGLO] = {0u, 2u, GLO_HSET, 3u, 4u, GP_LIGHTS, 5u};
#endif
static uint32_t glo_next(int32_t d)      /* SYSTEM's next or previous part (from the break's or GROOVE: MIDI) */
{
    uint32_t i, cur = ui.page == PG_HSET ? GLO_HSET : ui.gpage;
    for (i = 0; i < NGLO; i++)
        if (GLO_ORD[i] == cur && (ui.page == PG_GLOBAL || ui.page == PG_HSET))
            return GLO_ORD[(i + (d > 0 ? 1u : NGLO - 1u)) % NGLO];
    return 0u;
}
static int tut_on(void);                 /* (LOAF BREAKER: the TUTORIAL, tutor.c: further on) */
static void tut_start(void);
static void tut_quit(void);
/* LOAF BREAKER (0.9.57, FLEXOR): SYSTEM › LIGHTS: K1 GLOW (the lights at rest), K2 PULSE (on the tempo while PLAY
 * runs: OFF, each KICK, 1/8, 1/4, 1/2, a BAR), K3 PULSE ON (which lights), K4 STYLE; set.leds, app.c led_cfg */
static const char *const LP_NAME[LP_N] = {"OFF", "KICK", "1/8", "1/4", "1/2", "BAR"};
static const char *const LO_NAME[LO_N] = {"BUTTONS", "WHITE KEYS", "BLACK KEYS", "ALL KEYS", "EVERYTHING"};
static const char *const LS_NAME[LS_N] = {"FLASH", "FADE", "BREATHE", "BLINK", "CHASE"};
static uint32_t lt_lb, lt_lk, lt_mb, lt_mk, lt_db, lt_dk;   /* (the lights as main.c's leds() last set them: lit,
                                          * mid, glowing; buttons B_*, keys; the page's picture) */
static void lights_value(int i, char *t)
{
    uint32_t v = led_cfg((uint32_t)i);
    t[0] = 0;
    if (i == 0) {
        if (v)
            int_text((int32_t)v, t);
        else
            text_cat(t, "OFF");
    } else
        text_cat(t, i == 1 ? LP_NAME[v % LP_N] : i == 2 ? LO_NAME[v % LO_N] : LS_NAME[v % LS_N]);
}
static void lights_turn(int i, int32_t d)
{
    static const char *const LN[4] = {"GLOW", "PULSE", "PULSE ON", "PULSE STYLE"};
    static const uint8_t N[4] = {LED_GLOWS, LP_N, LO_N, LS_N};
    char t[16];
    i &= 3;
    led_put((uint32_t)i, (uint32_t)clamp((int32_t)led_cfg((uint32_t)i) + (d > 0 ? 1 : -1), 0, (int32_t)N[i] - 1));
    set_dirty = 1u;
    lights_value(i, t);
    app_say(LN[i], t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* (30 Nov 2026) SYSTEM › SETUP PRESETS: 2ND CORE, right ON (from the next power-on), left OFF (at once) */
static void cpu2_turn(int32_t d)
{
    set2.cpu1 = d > 0 ? 0u : 1u;
    set_dirty = 1u;
#if CPU2_ON
    if (set2.cpu1 && plat_cpu2_on())
        (void)plat_cpu2_set(0);          /* (off now: the main loop, no job outstanding) */
#endif
    app_say("2ND CORE", set2.cpu1 ? "OFF: ONE CORE" : CPU2_ON && plat_cpu2_on() ? "ON: 2 CORES" : "ON AT THE NEXT POWER-ON");
    ui.redraw |= RG_BLOCKS;
}
static const char *const CLK_IN_NAME[4] = {"OFF", "FOLLOW", "FOLLOW X2", "FOLLOW /2"};   /* (issue #7: app.c clk_mul) */
static void global_value(int i, char *t)
{
    t[0] = 0;
    if (ui.gpage == GP_FILL) {           /* (SEQ's SETTINGS: SWING; 0.9.31, FLEXOR: BREAK ROWS, FOLLOW) */
        if (i == 0) {
            int_text(set.swing, t);
            text_cat(t, "%");
        } else if (i == 1)               /* (3 Dec 2026: K2 FOLLOW, BREAK ROWS gone with FULL's break) */
            text_cat(t, bk_seq() & 1u ? "OFF" : "ON");
        return;
    }
    if (ui.gpage == GP_LIGHTS) {         /* (0.9.57: LIGHTS) */
        lights_value(i, t);
        return;
    }
    if (ui.gpage == 4u) {                /* (FX SET: each 0..100 %) */
        pct_text((float)*sfx_knob(i) * 0.01f, t);
        return;
    }
    if (ui.gpage == 3u) {                /* (EFFECTS: K1 the one pointed at, K2 it on or off) */
        uint32_t e = ui.sfx_cur < SFX_CRT || ui.sfx_cur >= SFX_N ? SFX_CRT : ui.sfx_cur;
        if (LB_CUT_SFX && i < 2)         /* (CUSTOM: no SCREEN FX, ROLL VIEW alone) */
            return;
        if (i == 0)
            text_cat(t, SFX_NAME[e]);
        else if (i == 1)
            text_cat(t, SFX_ON(e) ? "ON" : "OFF");
        else if (i == 2)                 /* (2 Dec 2026, FLEXOR: ROLL VIEW, a roll key held) */
            text_cat(t, RV_NAME[rv_mode()]);
        return;                          /* (K3 DRUM FILTER and K4 KICK SWITCH until 0.9.96: MIX › FILTERS since) */                          /* (K4 EDIT VIEW and PRESETS DRUM VIEW ZOOM until 0.9.28: KICK › KNOBS › TOOLS) */
    }
    if (ui.gpage == 2u) {                /* SETUP (FLEXOR, 0.213: the knobs in the screen's order, top to bottom): K1 SKIN,
                                          * K2 WAVE ZOOM, K3 MODE, K4 AUTO SAVE */
        if (i == 0)                      /* (LOAF BREAKER, 0.237: the names nine letters at most, to fit its column) */
            text_cat(t, SKIN_NAME[skin_idx()]);
        else if (i == 1)                 /* (0.9.57, FLEXOR: KICK EQ, EXPERT's; WAVE ZOOM until 0.9.1) */
            text_cat(t, keq_flat ? "OFF (FLAT)" : "ON");
        else if (i == 2)                 /* (TUTORIAL, left of BEGINNER) */
            text_cat(t, tut_on() ? "TUTORIAL" : NOVICE ? "BEGINNER" : "EXPERT");
        else
            text_cat(t, set.auto_save ? "ON" : "OFF");
        return;
    }
    if (ui.gpage) {                      /* the pitch: speed or keep length, the grains */
        if (i == 0)
            text_cat(t, pitch_keeps() ? "KEEP LEN" : "SPEED");
        else if (i == 1) {
            int_text(set.grain_ms ? set.grain_ms : 30, t);
            text_cat(t, " MS");
        } else if (i == 2)
            text_cat(t, SNAP_SHORT[snap_index()]);
        else {                           /* (LOAF BREAKER: K4 the break's LEVEL, the MIXER's BREAK; RESET ALL: SYSTEM
                                          * RESET, EVERYTHING) */
            int_text(set.brk_level, t);
            text_cat(t, "%");
        }
        return;
    }
    if (i == 3 && LB_CUT_METRO)          /* (the CUSTOM: no BPM FINE TUNE) */
        return;
    if (i == 3) {                        /* (0.9.81, FLEXOR: K4 BPM FINE TUNE, 0.1 BPM a detent) */
        if (ext_active())
            text_cat(t, "EXT CLOCK");
        else
            tenths_text(set.tempo_x10, t);
        return;
    }
    text_cat(t, i == 0 ? CLK_IN_NAME[set.clk_in & 3u] : i == 1 ? (set.clk_out ? "ON" : "OFF")
                : i == 2 && !NOVICE ? (ui.meter_on ? "ON" : "OFF")
                : "");                   /* (LOAF BREAKER: K3 the METER, EXPERT only; K4 BREAK TIME 0.256-0.9.1: HOME's
                                          * SETTINGS now) */
}

/* (0.9.64, FLEXOR: a TR-8S's notes cutting the break) SYSTEM › MIDI's PRESETS: NOTES IN, ALL (the slices 48-63 and
 * the drums 36-46, as before), DRUMS (the drums alone), OFF (no notes: the clock, start, stop alone) */
static void notes_in_turn(int32_t d)
{
    notes_in_put((uint32_t)clamp((int32_t)notes_in() + (d > 0 ? 1 : -1), 0, NI_N - 1));
    set_dirty = 1u;
    app_say("NOTES IN", notes_in() == NI_ALL ? "ALL: SLICES AND DRUMS" : notes_in() == NI_DRUMS
            ? "DRUMS ONLY: 36-46" : "OFF: CLOCK ALONE");
    ui.redraw |= RG_BLOCKS;
}
/* (10 Dec 2026, issue #9) SYSTEM › MIDI's ALGORITHM: the notes' channel, ANY or 1-16 (app.c notes_ch) */
static void notes_ch_turn(int32_t d)
{
    char t[24] = "CHANNEL ";
    uint32_t c = (uint32_t)clamp((int32_t)notes_ch() + (d > 0 ? 1 : -1), 0, 16);
    set2.ptest[7] = c ? (uint8_t)(NCH_TAG | c) : 0u;
    set_dirty = 1u;
    if (c)
        int_text((int32_t)c, t + 8);
    app_say("NOTES IN", c ? t : "ANY CHANNEL");
    ui.redraw |= RG_BLOCKS;
}
/* (0.9.81, FLEXOR, from CHOPPAH's: "tap it in and roll out") SYSTEM › MIDI: any white key a tap. From the second, the
 * tempo the mean of the last four gaps, to 0.1 BPM, 40-300; 2 s without one: a new count. Not while CLOCK IN follows */
static uint32_t tap_t[5], tap_last;
static uint8_t tap_n;
static void tap_tempo(void)
{
    uint32_t now = plat_ms(), i, ms;
    char t[16];
    if (ext_active()) {
        app_say("TAP", "EXT CLOCK");
        return;
    }
    if (tap_n && now - tap_t[tap_n - 1u] > 2000u)
        tap_n = 0u;
    if (tap_n == 5u) {                   /* (the last five taps: four gaps) */
        for (i = 0; i < 4u; i++)
            tap_t[i] = tap_t[i + 1u];
        tap_n = 4u;
    }
    tap_t[tap_n++] = now;
    tap_last = now | 1u;
    if (tap_n < 2u) {
        app_say("TAP", "AGAIN, IN TIME");
        ui.redraw |= RG_BLOCKS;
        return;
    }
    ms = (tap_t[tap_n - 1u] - tap_t[0]) / (tap_n - 1u);
    set.tempo_x10 = (uint16_t)clamp((int32_t)((600000u + ms / 2u) / (ms ? ms : 1u)), 400, 3000);
    changed();
    tenths_text(set.tempo_x10, t);
    text_cat(t, " BPM");
    app_say("TAP", t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* LOAF BREAKER (FLEXOR, 11 Nov 2026): BEGINNER's BREAK its LEVEL alone (K4; the pitch: OCT), GROOVE its SWING alone */
static int glo_knob_ok(int i)
{
    return !NOVICE || ui.page != PG_GLOBAL || (ui.gpage == GP_FILL ? i < 3 : ui.gpage == GP_BREAK ? i == 0 || i == 3 : ui.gpage == 2u ? i != 1 : 1);
}
static void global_turn(int i, int32_t d)
{
    static const char *const NAME[4] = {"CLOCK IN", "CLOCK OUT", "BLUETOOTH", "BREAK TIME"};
    char t[16];
    if (!glo_knob_ok(i)) {
        easy_no(knob_name(i));
        return;
    }
    if (ui.gpage == GP_FILL) {           /* LOAF BREAKER: SEQ's SETTINGS (GROOVE until 0.9.30): K1 SWING; 0.9.31, FLEXOR:
                                          * K2 BREAK ROWS, the FULL view's (right 32), K3 FOLLOW, the grid's bar the one
                                          * playing (right ON) */
        static const char *const SN[2] = {"SWING", "FOLLOW"};   /* (3 Dec 2026: BREAK ROWS gone, FULL without the
                                          * break; FOLLOW on K2) */
        if (i == 0)
            set.swing = (uint8_t)clamp((int32_t)set.swing + d, 50, 75);
        else if (i == 1)
            set.bkeys.bk[BK_SEQ] = (uint8_t)(0xD0u | (d > 0 ? bk_seq() & ~1u : bk_seq() | 1u));
        else
            return;
        set_dirty = 1u;
        global_value(i, t);
        app_say(SN[i], t);
        ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
        return;
    }
    if (ui.gpage == 3u) {                /* LOAF BREAKER: EFFECTS: K1 the effect, K2 it on (right) or off (left) */
        uint32_t e = ui.sfx_cur < SFX_CRT || ui.sfx_cur >= SFX_N ? SFX_CRT : ui.sfx_cur;
        if (LB_CUT_SFX && i < 2)
            return;
        if (i == 0) {
            ui.sfx_cur = (uint8_t)clamp((int32_t)e + (d > 0 ? 1 : -1), SFX_CRT, SFX_N - 1);
            app_say("EFFECT", SFX_NAME[ui.sfx_cur]);
            ui.redraw |= RG_BLOCKS | RG_FOOT;
        } else if (i == 1)
            sfx_toggle(e, d > 0);
        else if (i == 2) {               /* (2 Dec 2026, FLEXOR: ROLL VIEW ROLL, COLOR, WAVE) */
            set2.rollv = (uint8_t)clamp((int32_t)rv_mode() + (d > 0 ? 1 : -1), 0, RV_N - 1);
            set_dirty = 1u;
            app_say("ROLL VIEW", RV_NAME[rv_mode()]);
            ui.redraw |= RG_BLOCKS | RG_FOOT;
        }
                                         /* (K3 DRUM FILTER, K4 KICK SWITCH until 0.9.96: MIX › FILTERS since, FLEXOR) */
                                         /* (K3 WAVE until 0.9.24: HOME's SETTINGS K2 alone; K4 EDIT VIEW until 0.9.28:
                                          * KICK › MORE › TOOLS, FLEXOR; neither named here since 0.9.30) */
        return;
    }
    if (ui.gpage == GP_LIGHTS) {         /* (0.9.57: LIGHTS) */
        lights_turn(i, d);
        return;
    }
    if (ui.gpage == 4u) {                /* LOAF BREAKER: FX SET: K1 AMOUNT, K2 KICK, K3 DROP, K4 LENGTH, 5 % a detent */
        static const char *const SN[4] = {"EFFECT AMOUNT", "ON A KICK", "AT THE DROP", "MOMENTS' LENGTH"};
        uint8_t *p = sfx_knob(i);
        *p = (uint8_t)clamp((int32_t)*p + d * 5, 0, 100);
        changed();
        global_value(i, t);
        app_say(SN[i & 3], t);
        ui.redraw = RG_ALL;
        return;
    }
    if (ui.gpage == 2u) {                /* SETUP: K1 the skin, the whole screen in its colours at once */
        if (i == 0) {
            set.skin = (uint8_t)(SKIN_NEW | (skin_idx() + (d > 0 ? 1u : NSKINS - 1u)) % NSKINS);
            changed();                   /* (settings_apply: skin_apply) */
            app_say("SKIN", SKIN_NAME[skin_idx()]);
            ui.redraw = RG_ALL;
        } else if (i == 1) {             /* (0.9.57, FLEXOR: K2 KICK EQ, every kick's EQ on (right) or left out, flat
                                          * (left); the EQs untouched, nothing saved: ON at every start. K2 WAVE ZOOM
                                          * until 0.9.1: HOME's SETTINGS) */
            keq_flat = d < 0 ? 1u : 0u;
            kick_apply();
            app_say("KICK EQ", keq_flat ? "OFF (FLAT, ALL KICKS)" : "ON");
            ui.redraw |= RG_BLOCKS | RG_FOOT;
            return;
        } else if (i == 2) {             /* K3 MODE: right EXPERT, left BEGINNER (left again, the TUTORIAL; right from
                                          * it, BEGINNER) */
            if (LB_CUSTOM) {             /* (the CUSTOM: EXPERT alone) */
                app_say("MODE", "EXPERT (CUSTOM)");
                return;
            }
            if (d < 0 && NOVICE && !tut_on())
                tut_start();
            else if (d > 0 && tut_on()) {
                tut_quit();
                app_say("MODE", "BEGINNER");
            } else {
                set.novice = d > 0 ? 0u : 1u;
                if (NOVICE) {
                    ui.meter_on = 0u;    /* (the METER: EXPERT's) */
                    ui.fx_page = 0u;     /* (the FX page: MAIN only) */
                    if (ui.fx_focus >= FX_EASY_SLOTS && ui.fx_focus < BRK_FX_SLOTS)
                        ui.fx_focus = 0u;   /* (0.229: the chain's two slots) */
                    if (ui.fx_main >= FX_EASY_SLOTS)
                        ui.fx_main = 0u;
                    novice_lengths();    /* (0.227, FLEXOR: the kick 32 steps, the drums 16; 0.246: all 16) */
                }
                changed();
                app_say("MODE", NOVICE ? "BEGINNER" : "EXPERT");
            }
            ui.redraw |= RG_BLOCKS | RG_FOOT;
        } else {                         /* K4 AUTO SAVE: right on, left off */
            set.auto_save = d > 0 ? 1u : 0u;
            changed();
            app_say("AUTO SAVE", set.auto_save ? "ON" : "OFF");
            ui.redraw |= RG_BLOCKS | RG_FOOT;
        }
        return;
    }
    if (ui.gpage) {
        if (i == 0)
            set.pitch_keep = d > 0 ? 1u : 2u;   /* right KEEP LENGTH, left SPEED */
        else if (i == 1)
            set.grain_ms = (uint8_t)clamp((int32_t)(set.grain_ms ? set.grain_ms : 30u) + d * 5, 10, 80);
        else if (i == 2)
            set.snap = (uint8_t)(clamp((int32_t)snap_index() + (d > 0 ? 1 : -1), 0, SNAPS - 1) + 1);
        else                             /* (LOAF BREAKER: K4 the break's LEVEL) */
            set.brk_level = (uint8_t)clamp((int32_t)set.brk_level + d * 2, 0, 100);
        global_value(i, t);
        app_say(i == 0 ? "PITCH" : i == 1 ? "GRAIN" : i == 2 ? "SNAP" : "BREAK LEVEL", i == 0 && pitch_keeps()
                ? "KEEP LENGTH" : i == 2 ? SNAP_NAME[snap_index()] : t);
        changed();
        return;
    }
    if (i == 0) {
        uint32_t was = set.clk_in & 3u;
        set.clk_in = (uint8_t)clamp((int32_t)was + (d > 0 ? 1 : -1), 0, 3);   /* (OFF, FOLLOW, FOLLOW X2, FOLLOW /2) */
        if (set.clk_in != was && set.clk_in) {   /* (another ratio: its ticks counted afresh, the tempo fitted again) */
            ext.run = 0u;
            ext.bpm = ext.used = 0.0f;
        }
        if (!set.clk_in) {               /* the tempo is the knob's again */
            ext.i = ext.n = 0u;
            ext.run = 0u;
            ext.bpm = ext.used = 0.0f;
        }
    } else if (i == 1)
        set.clk_out = d > 0;
    else if (i == 2 && !NOVICE) {    /* LOAF BREAKER: K3 the METER, EXPERT only (0.213; SETUP's before): right on,
                                          * left off (not saved): CPU, IMG, FR in the header */
        ui.meter_on = d > 0 ? 1u : 0u;
        app_say("METER", ui.meter_on ? "ON: CPU, IMG, FR" : "OFF");
        ui.redraw |= RG_HEAD | RG_FOOT;
        return;
    } else {                             /* (K4 REC KEY 0.9.58-0.9.69: gone, FLEXOR: REC set on ARP › BLACK alone;
                                          * 0.9.81, FLEXOR: K4 BPM FINE TUNE, 0.1 BPM a detent, SELECT's 1 BPM kept) */
        if (LB_CUT_METRO)                /* (the CUSTOM: none) */
            return;
        if (ext_active()) {
            app_say("BPM FINE TUNE", "EXT CLOCK");
            return;
        }
        set.tempo_x10 = (uint16_t)clamp((int32_t)set.tempo_x10 + d, 400, 3000);
        changed();
        tenths_text(set.tempo_x10, t);
        text_cat(t, " BPM");
        app_say("BPM FINE TUNE", t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    global_value(i, t);
    app_say(NAME[i], t);
    changed();
}

/* the GLOBAL page's panel: Bluetooth, the clock coming in, the clock going out, MIDI through each port */
/* LOAF BREAKER (0.9.30, FLEXOR): GLO EFFECTS' cards, two rows of four on rows 46-189, drawn into the strip from screen
 * row top: each effect's card a small picture (a block, a zigzag, a floor) with that effect done to it, its key and
 * name below, lit when on; the eighth what the keys do */
static void sfx_cards(int32_t top)
{
    uint32_t f, cur = ui.sfx_cur < SFX_CRT || ui.sfx_cur >= SFX_N ? SFX_CRT : ui.sfx_cur;
    cv_oy = -top;
    for (f = SFX_CRT; f < SFX_N; f++) {   /* (0.9.87: LOAF RAIN the eighth card, where what the keys do was) */
        int32_t x = 4 + (int32_t)((f - 1u) % 4u) * 59, y = 46 + (int32_t)((f - 1u) / 4u) * 74, i, yy;
        char n[12] = {(char)('0' + f), ' ', 0};
        if (f == cur)
            cv_rect(x - 2, y - 2, 59, 74, C_WHITE);
        cv_rect(x, y, 55, 70, C_BLACK);
        cv_rect(x + 1, y + 1, 53, 50, C_LINE);       /* the picture: a sky, a floor, a block, a zigzag */
        cv_rect(x + 1, y + 38, 53, 13, C_DIM);
        cv_rect(x + 8, y + 12, 14, 14, C_HI);
        for (i = 0; i < 53; i++) {
            yy = (i * 3) % 24;
            cv_rect(x + 1 + i, y + 20 + (yy < 12 ? yy : 24 - yy), 1, 2, C_WHITE);
        }
        for (yy = y + 1; yy < y + 51; yy++) {   /* (the effect, on this strip's rows of it: each effect its own loop,
                                          * the row's pixels in place, right to left where a pixel takes one left of it,
                                          * not yet done; the same pixels as one loop over every effect into a copy, 18
                                          * Dec 2026, the page's first frame 45 % that loop) */
            int32_t r = yy - top;
            uint16_t *p, tmp[53];
            if (r < 0 || r >= (int32_t)cv_h)
                continue;
            p = cv_px + (uint32_t)r * cv_w + (uint32_t)(x + 1);
            if (f == SFX_CRT) {
                if (yy & 1)
                    for (i = 0; i < 53; i++)
                        p[i] = swap16((swap16(p[i]) >> 2) & 0x39E7u);
            } else if (f == SFX_GRAIN) {
                for (i = 0; i < 53; i++) {
                    uint32_t c, h = ((uint32_t)i * 2654435761u) ^ ((uint32_t)yy * 40503u);
                    h ^= h >> 13;
                    if ((h & 6u) == 0u) {
                        c = swap16(p[i]);
                        p[i] = swap16(h & 1u ? (c >> 1) & 0x7BEFu : c | 0x39E7u);
                    }
                }
            } else if (f == SFX_RGB) {
                for (i = 52; i >= 0; i--)
                    p[i] = swap16((swap16(p[i]) & 0x07FFu) | (i >= 3 ? swap16(p[i - 3]) & 0xF800u : 0u));
            } else if (f == SFX_SHAKE) {
                for (i = 52; i >= 5; i--)
                    p[i] = swap16(((swap16(p[i]) >> 1) & 0x7BEFu) + ((swap16(p[i - 5]) >> 1) & 0x7BEFu));
            } else if (f == SFX_STROBE) {
                for (i = 0; i < 53; i++)
                    p[i] = (uint16_t)~p[i];
            } else if (f == SFX_8BIT) {
                if ((yy - y - 1) % 3 && r > 0)
                    for (i = 0; i < 53; i++)
                        p[i] = p[i - (int32_t)cv_w];   /* (3 x 3 blocks, the row above's) */
                else
                    for (i = 52; i >= 0; i--)
                        p[i] = swap16(swap16(p[i - i % 3]) & 0xC618u);
            } else if (f == SFX_VHS && ((yy - y) / 5) % 3 == 1) {   /* (a band in three slipped aside) */
                int32_t d = ((yy - y) / 15) & 1 ? 5 : -5;
                for (i = 0; i < 53; i++)
                    tmp[i] = p[i];
                for (i = 0; i < 53; i++)
                    p[i] = tmp[(i - d + 53) % 53];
            }
        }
        if (f == SFX_RAIN)               /* (a LOAF LORD over the picture) */
            rain_put(x + 11, y + 10, 0, top);
        cv_rect(x, y + 53, 55, 17, SFX_ON(f) ? C_HI : C_BLOCK);
        text_cat(n, SFX_NAME[f]);
        cv_text(x + 3, y + 55, text_w(&FONT_T, n) <= 50 ? &FONT_T : &FONT_XS, n, SFX_ON(f) ? C_BLACK : C_GRAY);
    }
    cv_oy = 0;
}
/* LOAF BREAKER (0.9.83, FLEXOR: "la page MIDI ... pas très jolie, redesigne-la et affiche un petit métronome, mets
 * l'accent sur la fonction tap, fais-en quelque chose de joli et de digeste"): SYSTEM › MIDI. On top the tempo large
 * and a metronome beating it (its pendulum at an end on each beat; playing, on the bar's beats; stopped, at the tempo
 * all the same), the bar's four beats under the tempo; then TAP: any white key, the taps of the count so far (four
 * gaps make the tempo), K4 the 0.1 BPM; then the MIDI: CLOCK IN, CLOCK OUT, NOTES IN, USB and TRS in and out */
static uint32_t mt_t16, mt_last16 = 99u;    /* (when the bar's 16th last moved, which one) */
static void draw_midi(const brk_status_t *st)
{
    static const char *const PORT_NAME[NPORTS] = {"USB", "BT", "TRS"};
    uint32_t now = plat_ms(), i, x10 = ext_active() ? (uint32_t)(ext.bpm * 10.0f + 0.5f) : set.tempo_x10;
    float bpm = (float)(x10 ? x10 : 1200u) * 0.1f, beats;
    int tapping = tap_last && now - tap_last < 2000u, hit = tap_last && now - tap_last < 130u;
    int32_t cx = 196, py = 39, tx, ty, w;
    char t[24], v[16];
    uint16_t acc = ext_active() ? C_AMB : C_HI;
    if (st->playing && st->bar16 >= 0) {    /* (playing: the bar's beats, the 16th's way through by the clock) */
        uint32_t b16 = (uint32_t)st->bar16;
        float ms16 = 15000.0f / bpm, f;
        if (b16 != mt_last16) {
            mt_last16 = b16;
            mt_t16 = now;
        }
        f = (float)(now - mt_t16) / ms16;
        beats = ((float)b16 + (f < 1.0f ? f : 1.0f)) * 0.25f;
    } else {                             /* (stopped: at the tempo all the same) */
        mt_last16 = 99u;
        beats = (float)(now % 600000u) * bpm * (1.0f / 60000.0f);
    }
    /* the tempo, large, and the metronome (y 44 .. 87) */
    tenths_text((int32_t)x10, t);
    w = cv_text2(6, 4, &FONT_B, t, hit ? C_WHITE : acc);
    cv_text(w + 4, 20, &FONT_T, "BPM", C_GRAY);
    if (ext_active())
        cv_text(w + 4, 8, &FONT_XS, "CLOCK IN", C_AMB);
    for (i = 0; i < 4u; i++) {           /* (the bar's four beats, the one now lit, the first whiter) */
        uint32_t on = ((uint32_t)beats & 3u) == i;
        cv_rect(6 + (int32_t)i * 16, 38, 12, 4, on ? (i ? acc : C_WHITE) : C_LINE);
    }
    for (i = 0; i < 30u; i++) {          /* (its body: a pyramid, narrower up) */
        int32_t hw = 7 + (int32_t)i * 13 / 30;
        cv_rect(cx - hw, 12 + (int32_t)i, 2 * hw, 1, i == 29u ? C_GRAY : C_BLOCK);
    }
    cv_rect(cx - 2, 3, 4, 9, C_BLOCK);
    {                                    /* (the pendulum: an end at each beat) */
        float o = brk_sin_turns(beats * 0.5f + 0.25f);
        tx = cx + (int32_t)(o * 22.0f);
        ty = py - 30 + (int32_t)(brk_absf(o) * 6.0f);
        cv_line(cx, py, tx, ty, acc);
        cv_line(cx + 1, py, tx + 1, ty, acc);
        cv_rect(cx + (tx - cx) * 6 / 10 - 3, py + (ty - py) * 6 / 10 - 2, 7, 5, C_WHITE);   /* (its weight) */
        cv_rect(cx - 2, py - 1, 5, 3, C_GRAY);   /* (its pivot) */
    }
    cv_blit(0, 44);
    /* TAP (y 88 .. 139) */
    cv_begin(240, 52, C_BLACK);
    cv_rect(4, 2, 232, 46, hit ? C_BLOCK_HI : C_BLOCK);
    cv_text2(12, 8, &FONT_B, "TAP", hit ? C_WHITE : C_HI);
    for (i = 0; i < 5u; i++) {           /* (this count's taps: four gaps make the tempo) */
        int lit = tapping && i < tap_n;
        cv_rect(84 + (int32_t)i * 15, 10, 11, 11, lit ? (i + 1u == tap_n && hit ? C_WHITE : C_HI) : C_LINE);
    }
    cv_text(162, 9, &FONT_T, tapping ? (tap_n < 2u ? "AGAIN" : "TAPPING") : "", C_WHITE);
    cv_text(84, 25, &FONT_T, ext_active() ? "THE CLOCK IN HAS IT" : "ANY WHITE KEY, IN TIME", ext_active() ? C_GRAY : C_WHITE);
    cv_text(84, 36, &FONT_XS, "K4: 0.1 BPM   PAUSE: RESTART", hit ? C_WHITE : C_GRAY);
    cv_blit(0, 88);
    /* the MIDI (y 140 .. 191) */
    cv_begin(240, 52, C_BLACK);
    {
        static const char *const CN[3] = {"CLOCK IN", "CLOCK OUT", "NOTES IN"};
        for (i = 0; i < 3u; i++) {
            int32_t x = 4 + (int32_t)i * 78;
            uint16_t c = C_WHITE;
            t[0] = 0;
            if (i == 0u) {
                if (!set.clk_in)
                    text_cat(t, "OFF"), c = C_GRAY;
                else if (!ext_active())
                    text_cat(t, "WAITING"), c = C_GRAY;
                else {
                    tenths_text((int32_t)(ext.bpm * 10.0f + 0.5f), v);
                    text_cat(t, v);
                    text_cat(t, ext.run ? " ON" : " STOP");
                    c = C_AMB;
                }
            } else if (i == 1u) {
                if (!set.clk_out)
                    text_cat(t, "OFF"), c = C_GRAY;
                else
                    text_cat(t, st->playing ? "SENDING" : "USB"), c = st->playing ? C_HI : C_WHITE;
            } else {
                text_cat(t, notes_in() == NI_ALL ? "ALL" : notes_in() == NI_DRUMS ? "DRUMS" : "OFF");
                c = notes_in() == NI_ALL && !notes_ch() ? C_WHITE : C_HI;
                if (notes_ch() && notes_in() != NI_OFF) {   /* (issue #9: the channel, ALGORITHM) */
                    text_cat(t, " CH");
                    int_text((int32_t)notes_ch(), v);
                    text_cat(t, v);
                }
            }
            cv_rect(x, 0, 74, 34, C_BLOCK);    /* (15 Dec 2026: three bands, each line on its ink in its own) */
            text_in(x + 2, 1, 70, 11, CN[i], C_GRAY, 0, 1);
            text_in(x + 2, 12, 70, 11, t, c, 0, 1);
            if (i == 0u && ext_active() && ext.run && st->playing) {   /* (3 Dec 2026, issue #6: how far the loop is
                                          * from the clock, in ms, > 0 ahead: a few at most, steady) */
                int32_t ms = (int32_t)(brk_sync_err() * 15000.0f / (ext.bpm > 1.0f ? ext.bpm : 1.0f) +
                                       (brk_sync_err() < 0.0f ? -0.5f : 0.5f));
                t[0] = 0;
                text_cat(t, ms < 0 ? "SYNC -" : "SYNC +");
                int_text(ms < 0 ? -ms : ms, v);
                text_cat(t, v);
                text_cat(t, " MS");
                text_in(x + 2, 23, 70, 10, t, ms > 5 || ms < -5 ? C_HI : C_GRAY, 0, 1);
            }
        }
        cv_text(6, 38, &FONT_XS, "IN / OUT", C_DIM);
        for (i = 0; i < NPORTS; i++) {   /* (USB and TRS: lit in the last 0.3 s; no Bluetooth) */
            int32_t x = 64 + (i == PORT_TRS ? 1 : 0) * 70;
            int in, out;
            if (i != PORT_TRS && i != 0u)
                continue;
            in = plat_midi_ago((int)i, 0) < 300u;
            out = i != PORT_TRS && plat_midi_ago((int)i, 1) < 300u;
            cv_text(x, 37, &FONT_T, PORT_NAME[i], in || out ? C_WHITE : C_GRAY);
            cv_rect(x + 30, 42, 8, 6, in ? C_HI : C_LINE);
            if (i != PORT_TRS)
                cv_rect(x + 42, 42, 8, 6, out ? C_HI : C_LINE);
        }
    }
    cv_blit(0, 140);
}
static void draw_global(const brk_status_t *st)
{
    static const char *const PORT_NAME[NPORTS] = {"USB", "BT", "TRS"};
    char t[32], v[16];
    uint32_t p;
    int bs = plat_ble_state();
    cv_begin(240, 44, C_BLACK);          /* LOAF BREAKER: no waveform on GLOBAL: its place the skins' on MORE, black
                                          * on the others */
    if (ui.gpage == GP_FILL) {           /* LOAF BREAKER: GROOVE: the swing (0.244: FILL gone), and the bar's 16ths
                                          * as it lays them out */
        static const char *const SN[2] = {"SWING", "FOLLOW"};
        uint32_t s;
        char v[12];
        cv_text(6, 1, &FONT_T, "GROOVE", C_GRAY);   /* (0.9.31-0.9.67 SEQ SETTINGS; 0.9.68, FLEXOR: GROOVE, its tab's name) */
        cv_text(6, 16, &FONT_XS, "K1 SWING: THE ODD 16THS LATER", C_DIM);
        cv_text(6, 28, &FONT_XS, "K2 FOLLOW: THE GRID ON THE BAR PLAYING", C_DIM);
        cv_blit(0, 44);
        cv_begin(240, 52, C_BLACK);
        for (s = 0; s < 2u; s++) {       /* (each setting's box, its value large) */
            global_value((int)s, v);
            cv_rect(4 + (int32_t)s * 78, 4, 74, 42, C_BLOCK);
            cv_text(8 + (int32_t)s * 78, 6, &FONT_XS, SN[s], C_GRAY);
            cv_text(8 + (int32_t)s * 78, 24, text_w(&FONT_B, v) <= 66 ? &FONT_B : &FONT_T, v, C_WHITE);
        }
        cv_blit(0, 88);
        cv_begin(240, 52, C_BLACK);
        cv_text(6, 2, &FONT_XS, "THE BAR'S 16THS, SWUNG", C_DIM);
        for (s = 0; s < 16u; s++) {      /* (the odd 16ths pushed later as the swing grows) */
            int32_t x = 6 + (int32_t)s * 14 + ((s & 1u) ? (int32_t)(set.swing - 50u) * 6 / 25 : 0);
            cv_rect(x, 18, 10, 22, (s & 3u) ? C_BLOCK : C_HI);
        }
        cv_blit(0, 140);
        return;
    }
    if (ui.gpage == GP_LIGHTS) {         /* (0.9.57: LIGHTS: what they do, the FM-1's lights as they are now, the four
                                          * settings) */
        static const uint8_t BK_AFTER[11] = {0u, 1u, 2u, 4u, 5u, 7u, 8u, 9u, 11u, 12u, 14u};   /* (F3 up: the black keys
                                          * between the white ones) */
        static const char *const LN[4] = {"GLOW", "PULSE", "ON", "STYLE"};
        uint32_t j;
        char v[16];
        cv_text(6, 1, &FONT_T, "LIGHTS", C_GRAY);
        cv_text(6, 16, &FONT_XS, "K1 GLOW: THE LIGHTS AT REST (LIT: FULL)", C_DIM);
        cv_text(6, 28, &FONT_XS, "K2-K4: THE PULSE, ON THE TEMPO, PLAYING", C_DIM);
        cv_blit(0, 44);
        cv_begin(240, 52, C_BLACK);
        for (j = 0; j < NB; j++) {       /* (the buttons, then the keys: lit, mid, glowing, off) */
            uint32_t m = 1u << j;
            cv_rect(8 + (int32_t)j * 16, 2, 12, 6, lt_lb & m ? C_HI : lt_mb & m ? C_GRAY : lt_db & m ? C_DIM : C_LINE);
        }
        for (j = 0; j < 16u; j++) {
            uint32_t m = 1u << WK[j];
            cv_rect(8 + (int32_t)j * 14, 30, 12, 18, lt_lk & m ? C_HI : lt_mk & m ? C_GRAY : lt_dk & m ? C_DIM : C_LINE);
        }
        for (j = 0; j < 11u; j++) {
            uint32_t m = 1u << BK[j];
            cv_rect(15 + (int32_t)BK_AFTER[j] * 14, 12, 12, 14, lt_lk & m ? C_HI : lt_mk & m ? C_GRAY : lt_dk & m ? C_DIM : C_LINE);
        }
        cv_blit(0, 88);
        cv_begin(240, 52, C_BLACK);
        for (j = 0; j < 4u; j++) {       /* (each setting's box, its value large) */
            lights_value((int)j, v);
            cv_rect(4 + (int32_t)j * 59, 4, 55, 42, C_BLOCK);
            cv_text(8 + (int32_t)j * 59, 6, &FONT_XS, LN[j], C_GRAY);
            cv_text(8 + (int32_t)j * 59, 24, text_w(&FONT_B, v) <= 48 ? &FONT_B : &FONT_T, v,
                    j && !led_cfg(1u) ? C_DIM : C_WHITE);
        }
        cv_blit(0, 140);
        return;
    }
    if (ui.gpage == 3u) {                /* LOAF BREAKER: EFFECTS: the eight, lit when on (keys 1-8), K1's outlined;
                                          * 0.9.30, FLEXOR: bigger, each one's picture with its effect on it */
        static const uint8_t TOP[3] = {44u, 92u, 140u}, HT[3] = {48u, 48u, 52u};
        uint32_t b;
#if LB_CUT_SFX                           /* (CUSTOM: ROLL VIEW alone) */
        (void)TOP; (void)HT; (void)b;
        cv_begin(240, 60, C_BLACK);
        cv_text(6, 4, &FONT_T, "ROLL VIEW (K3)", C_GRAY);
        cv_text(6, 22, &FONT_B, RV_NAME[rv_mode()], C_WHITE);
        cv_text(6, 44, &FONT_XS, "A ROLL KEY HELD: THE PICTURE SHOWN", C_DIM);
        cv_blit(0, 44);
        return;
#endif
        for (b = 0; b < 3u; b++) {
            cv_begin(240, HT[b], C_BLACK);
            sfx_cards(TOP[b]);
            cv_blit(0, TOP[b]);
        }
        return;
    }
    if (ui.gpage == 4u) {                /* LOAF BREAKER: FX SET: the effects' four settings as bars */
        static const char *const L[4] = {"AMOUNT", "ON A KICK", "AT THE DROP", "LENGTH"};
        uint32_t k;
        cv_text(6, 1, &FONT_T, "EFFECTS SET", C_GRAY);
        cv_text(96, 16, &FONT_XS, "FOR ALL THE EFFECTS ON", C_DIM);
        cv_text(96, 28, &FONT_XS, "KICK, DROP: 0 = NONE", C_DIM);
        cv_blit(0, 44);
        for (k = 0; k < 2u; k++) {
            uint32_t j;
            cv_begin(240, 52, C_BLACK);
            for (j = 0; j < 2u; j++) {
                uint32_t n = k * 2u + j, v = *sfx_knob((int)n);
                char a[8];
                int32_t y = (int32_t)j * 26;
                cv_text(6, y + 2, &FONT_T, L[n], C_GRAY);
                pct_text((float)v * 0.01f, a);
                cv_text(196, y + 2, &FONT_T, a, C_WHITE);
                cv_rect(96, y + 7, 94, 5, C_LINE);
                cv_rect(96, y + 7, (int32_t)(v * 94u / 100u), 5, C_HI);
            }
            cv_blit(0, 88u + k * 52u);
        }
        return;
    }
    if (ui.gpage == 2u) {                /* MORE: the skin, and every skin's colours to pick from (K4) */
        uint32_t s;
        cv_text(6, 1, &FONT_T, "K1 SKIN", C_GRAY);
        cv_text(96, 1, &FONT_T, SKIN_NAME[skin_idx()], C_HI);
        for (s = 0; s < NSKINS; s++) {   /* a swatch each: its value colour on its ground, the one on outlined */
            int32_t x = 6 + (int32_t)(s % 12u) * 19, y = 18 + (int32_t)(s / 12u) * 13;   /* (LOAF BREAKER, 0.237:
                                          * two rows of twelve, FLEXOR's) */
            const uint8_t (*c)[3] = SKIN_RGB[s];
            if (s == skin_idx())
                cv_rect(x - 2, y - 2, 21, 15, C_WHITE);
            cv_rect(x, y, 17, 11, skin_rgb(c[5], 100u));
            cv_rect(x + 2, y + 2, 13, 4, skin_rgb(c[4], 100u));
            cv_rect(x + 2, y + 7, 13, 2, skin_rgb(c[3], 100u));
        }
        cv_blit(0, 44);
        cv_begin(240, 52, C_BLACK);
        if (!LB_NOKICK) {                /* (LOAF BREAKER BREAK: no kick) */
            cv_text(6, 2, &FONT_T, "K2 KICK EQ", C_GRAY);   /* (0.9.57, FLEXOR: every kick's EQ, or none) */
            cv_text(96, 2, &FONT_T, keq_flat ? "OFF (FLAT)" : "ON", keq_flat ? C_AMB : C_HI);
            cv_text(96, 14, &FONT_XS, "ALL KICKS, ON AT START", C_DIM);
        }
        cv_rect(0, 33, 240, 19, C_HI);   /* (3 Dec 2026, FLEXOR: "insister visuellement sur l'endroit dans GLO où changer
                                          * de mode de complexité (surligner)": the line lit, its card framed) */
        cv_text(6, 37, &FONT_T, "K3 MODE", C_BLACK);
        cv_text(96, 37, &FONT_T, tut_on() ? "TUTORIAL" : NOVICE ? "BEGINNER" : "EXPERT", C_BLACK);
        cv_text(238 - text_w(&FONT_XS, NOVICE ? "> EXPERT" : "< BEGINNER"), 39, &FONT_XS,
                NOVICE ? "> EXPERT" : "< BEGINNER", C_BLACK);
        cv_blit(0, 88);
        cv_begin(240, 52, C_BLACK);
        cv_text(6, 2, &FONT_T, "K4 AUTO SAVE", C_GRAY);
        cv_text(96, 2, &FONT_T, set.auto_save ? "ON" : "OFF", set.auto_save ? C_HI : C_DIM);
        cv_text(96, 16, &FONT_XS, "A MINUTE AFTER A CHANGE,", C_DIM);
        cv_text(96, 28, &FONT_XS, "ONCE STOPPED 20 S", C_DIM);
        cv_text(6, 40, &FONT_T, "PRESETS 2ND CORE", C_GRAY);   /* (30 Nov 2026: 2ND CORE, and what runs) */
        cv_text(96, 40, &FONT_T, cpu2_state(), set2.cpu1 ? C_DIM : CPU2_ON && plat_cpu2_on() ? C_HI : C_AMB);
        cv_blit(0, 140);
        return;
    }
    if (!ui.gpage && !LB_CUT_METRO) {    /* (0.9.83: SYSTEM › MIDI, the tempo and TAP first; the CUSTOM: the page
                                          * before it, below, FLEXOR, 14 Dec 2026: "le métronome ... le tap bpm etc") */
        draw_midi(st);
        return;
    }
    cv_blit(0, 44);
    if (ui.gpage || !LB_CUT_METRO) {     /* the pitch: what the mode does, the pitch now (!LB_CUT_METRO: the public
                                          * firmware never gets past it, draw_midi drew gpage 0 above; said so, the
                                          * compiler drops the CUSTOM's text MIDI page below from it) */
        cv_begin(240, 52, C_BLACK);
        cv_text(6, 2, &FONT_T, "PITCH", C_GRAY);
        cv_text(96, 2, &FONT_T, pitch_keeps() ? "KEEP LENGTH" : "SPEED", C_HI);
        cv_text(96, 16, &FONT_XS, pitch_keeps() ? "SLICES KEEP LENGTH" : "PITCH CHANGES LENGTH", C_DIM);
        cv_text(6, 30, &FONT_T, "NOW", C_GRAY);
        t[0] = set.pitch > 0 ? '+' : 0;
        t[1] = 0;
        int_text(set.pitch, t + (set.pitch > 0));
        text_cat(t, " ST  (OCT- / OCT+)");
        cv_text(96, 30, &FONT_T, t, C_WHITE);
        cv_blit(0, 88);
        cv_begin(240, 52, C_BLACK);
        cv_text(6, 2, &FONT_T, "GRAIN", C_GRAY);
        int_text(set.grain_ms ? set.grain_ms : 30, t);
        text_cat(t, " MS");
        cv_text(96, 2, &FONT_T, t, pitch_keeps() ? C_WHITE : C_DIM);
        cv_text(96, 14, &FONT_XS, "LOWER: TIGHTER HITS", C_DIM);
        cv_text(6, 30, &FONT_T, "SNAP", C_GRAY);   /* where a key lands, and what that is in this break */
        t[0] = 0;
        text_cat(t, SNAP_NAME[snap_index()]);
        if (snap_index()) {
            const brk_break_t *b = brk_get_break();
            text_cat(t, " = ");
            sixteenths_text(SNAP_SL[snap_index()] * key_sps(b), v);
            text_cat(t, v);
        }
        cv_text(96, 30, &FONT_T, t, C_HI);
        cv_blit(0, 140);
        return;
    }
    cv_begin(240, 52, C_BLACK);          /* where MIDI goes (LOAF BREAKER: no Bluetooth), and the clock in */
    (void)bs;
    cv_text(6, 2, &FONT_T, "MIDI", C_GRAY);
    cv_text(96, 2, &FONT_T, "USB AND THE TRS JACK", C_WHITE);
    cv_text(6, 16, &FONT_T, "NOTES IN", C_GRAY);   /* (0.9.64, FLEXOR: PRESETS, ALL / DRUMS / OFF) */
    cv_text(96, 16, &FONT_T, notes_in() == NI_ALL ? "ALL  (PRESETS)" : notes_in() == NI_DRUMS ? "DRUMS ONLY  (PRESETS)"
            : "OFF  (PRESETS)", notes_in() == NI_ALL ? C_WHITE : C_HI);
                                         /* (BREAK TIME gone, 0.9.25, FLEXOR: HOME's SETTINGS K4 alone) */
    cv_text(6, 30, &FONT_T, "CLOCK IN", C_GRAY);
    t[0] = 0;
    if (!set.clk_in)
        text_cat(t, "OFF");
    else if (!ext_active())
        text_cat(t, "WAITING FOR CLOCK");
    else {
        tenths_text((int32_t)(ext.bpm * 10.0f + 0.5f), v);
        text_cat(t, v);
        text_cat(t, set.clk_in == 2u ? " BPM X2 " : set.clk_in == 3u ? " BPM /2 " : " BPM ");   /* (the FM-1's tempo) */
        text_cat(t, PORT_NAME[ext.port % NPORTS]);
        text_cat(t, ext.run ? "  RUNNING" : "  STOPPED");
    }
    cv_text(96, 30, &FONT_T, t, ext_active() ? C_HI : set.clk_in ? C_WHITE : C_DIM);
    cv_blit(0, 88);
    cv_begin(240, 52, C_BLACK);          /* the clock out, and MIDI through each port (lit: in the last 0.3 s) */
    cv_text(6, 2, &FONT_T, "CLOCK OUT", C_GRAY);
    cv_text(6, 16, &FONT_T, "TEMPO", C_GRAY);   /* (0.9.81: K4 0.1 BPM, the white keys a tap) */
    t[0] = 0;
    if (ext_active())
        text_cat(t, "EXT CLOCK");
    else {
        tenths_text(set.tempo_x10, t);
        if (!LB_CUT_METRO)
            text_cat(t, plat_ms() - tap_last < 2000u && tap_last ? "  TAPPING" : "  K4 FINE, KEYS TAP");
    }
    cv_text(96, 16, &FONT_T, t, ext_active() ? C_DIM : C_WHITE);
    t[0] = 0;
    if (!set.clk_out)
        text_cat(t, "OFF");
    else {
        text_cat(t, "TO USB");           /* (LOAF BREAKER, 0.259: no Bluetooth: USB, whatever MIDI TO says) */
        text_cat(t, st->playing ? "  SENDING" : "  (WHILE PLAYING)");
    }
    cv_text(96, 2, &FONT_T, t, set.clk_out && st->playing ? C_HI : set.clk_out ? C_WHITE : C_DIM);
    cv_text(6, 30, &FONT_T, "MIDI", C_GRAY);
    for (p = 0; p < NPORTS; p++) {       /* (LOAF BREAKER, 0.259: USB and TRS; no Bluetooth, no BT box) */
        int32_t x = 96 + (p == PORT_TRS ? 1 : 0) * 48;
        if (p != PORT_TRS && p != 0u)
            continue;
        int in = plat_midi_ago((int)p, 0) < 300u, out = p != PORT_TRS && plat_midi_ago((int)p, 1) < 300u;
        cv_rect(x, 28, 44, 18, C_BLOCK);
        if (LB_CUT_METRO)                /* (the CUSTOM's page: framed, text_in, its letters 5 px from the box's
                                          * top and bottom; cv_text 4 and 6 before. The public firmware draws
                                          * draw_midi: this branch never runs there, its code as it was) */
            text_in(x + 2, 28, 31, 18, PORT_NAME[p], in || out ? C_WHITE : C_DIM, 0, 1);
        else
            cv_text(x + 4, 30, &FONT_T, PORT_NAME[p], in || out ? C_WHITE : C_DIM);
        cv_rect(x + 34, 31, 4, 4, in ? C_HI : C_LINE);       /* in */
        cv_rect(x + 34, 38, 4, 4, out ? C_HI : C_LINE);      /* out */
    }
    cv_blit(0, 140);
}

static void global_part(uint32_t g)      /* GLO (again: the next part) and ALGORITHM on GLOBAL (LOAF BREAKER: and the
                                          * break's page, GROOVE) */
{
    ui.hdisp = 0u;                       /* (SYSTEM's DISPLAY, not HOME's) */
    if (g == GLO_HSET) {                 /* (0.9.56: SYSTEM's SETTINGS, HOME's before) */
        ui.page = PG_HSET;
        ui.redraw |= RG_FOOT | RG_BLOCKS;
        page_say();
        return;
    }
    ui.gpage = (uint8_t)g;
    ui.page = PG_GLOBAL;
    ui.redraw |= RG_FOOT | RG_BLOCKS;
    page_say();
}

/* LOAF BREAKER (0.9.2, FLEXOR): HOME's SETTINGS, the waveform's settings where it is played: K1 VIEW (the waveform or
 * the slices; HOME held still flips it), K2 WAVE TYPE (REKORDBOX, SERATO; SYSTEM EFFECTS' K3 until 0.9.24), K3 WAVE ZOOM (SYSTEM
 * SETUP's K2 until 0.9.1), K4 BREAK TIME (SYSTEM MIDI's K4 until 0.9.1). VIEW saved in bkeys.bk[BK_VIEW] */
static const char *const HSET_NAME[4] = {"VIEW", "WAVE TYPE", "WAVE ZOOM", "BREAK TIME"};
static const char *const BT_NAME[4] = {"NORMAL", "HALF", "HALF FAST", "DOUBLE"};
static const uint8_t BT_B[4] = {0u, 1u, 3u, 2u};   /* (bk[BK_BHALF] of each: DOUBLE 2, which an older firmware reads
                                          * as NORMAL) */
#define BT_GUARD_MS 400u                 /* (HALF's hold coming down from HALF FAST: hset_turn) */
static uint32_t bt_mode(void)            /* (2 Dec 2026, FLEXOR: "remettre le fonctionnement original avant correction mais
                                          * comme une option") 0 NORMAL, 1 HALF, 2 HALF FAST (bk 3: BRK SEQ in the tempo's
                                          * 16ths, one step in two heard, as before 0.9.110); 3 DOUBLE (bk 2; 13 Dec 2026,
                                          * FLEXOR: "une 4eme option pour le break time : DOUBLE") */
{
    uint8_t b = set.bkeys.bk[BK_BHALF];
    return b & 1u ? (b & 2u ? 2u : 1u) : (b & 3u) == 2u ? 3u : 0u;
}
static uint32_t bt_bpos(uint32_t p)       /* (BRK SEQ in the break's own 16ths: HALF one every two of the tempo's,
                                          * DOUBLE two each, the later of the two) */
{
    uint32_t m = bt_mode();
    return m == 1u ? p >> 1 : m == 3u ? 2u * p + 1u : p;
}
static void hset_value(int i, char *t)
{
    t[0] = 0;
    text_cat(t, i == 0 ? (ui.blocks ? "SLICES" : "WAVEFORM") : i == 1 ? WS_NAME[ws_style()]   /* (0.9.70: 3 BAND, BLUE) */
                : i == 2 ? CDJ_ZNAME[set.wzoom % CDJ_ZN] : BT_NAME[bt_mode()]);
}
static void hset_turn(int i, int32_t d)
{
    char t[16];
    if (i == 0) {
        ui.blocks = d > 0 ? 1u : 0u;     /* (right the slices, left the waveform) */
        set.bkeys.bk[BK_VIEW] = ui.blocks;
    } else if (i == 1)                   /* (0.9.70, FLEXOR: RGB, SERATO, 3 BAND, BLUE) */
        set.wstyle = (uint8_t)clamp((int32_t)ws_style() + (d > 0 ? 1 : d < -1 ? (int32_t)d : -1), 0, WS_N - 1);   /* (the Studio: -3 back to RGB) */
    else if (i == 2)
        set.wzoom = (uint8_t)clamp((int32_t)(set.wzoom % CDJ_ZN) + (d > 0 ? 1 : -1), 0, CDJ_ZN - 1);
    else {
        static uint32_t bt_gt;           /* (5 Dec 2026, FLEXOR: "jongler entre le half et le half fast sans retomber sur
                                          * le normal ... une petite sécurité ... mais il faut que je puisse y retourner
                                          * rapidement quand même"): come down from HALF FAST, HALF holds while the turn
                                          * goes on; a pause of BT_GUARD_MS, then a detent left, NORMAL */
        uint32_t m = bt_mode();
        if (d < 0 && m == 1u && bt_gt && !off_hold && plat_ms() - bt_gt < BT_GUARD_MS) {   /* (off_hold: the VST looking ahead) */
            bt_gt = plat_ms();
            return;
        }
        bt_gt = d < 0 && m == 2u ? plat_ms() : 0u;
        set.bkeys.bk[BK_BHALF] = BT_B[clamp((int32_t)m + (d > 0 ? 1 : -1), 0, 3)];   /* (13 Dec 2026: DOUBLE last) */   /* (right HALF: a 115
                                          * break under a 230 kick at its own speed; then HALF FAST) */
    }
    changed();
    hset_value(i, t);
    app_say(HSET_NAME[i & 3], t);
    ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
}
static void strip_turn(int32_t d)        /* (0.9.70, FLEXOR) SYSTEM › DISPLAY's PRESETS: the strip's style, round */
{
    strip_put((strip_style() + (d > 0 ? 1u : SS_N - 1u)) % SS_N);
    set_dirty = 1u;
    app_say("STRIP", SS_NAME[strip_style()]);
    ui.redraw |= RG_ALL;
}
static void break_ask(uint32_t i);
/* LOAF BREAKER (0.9.71, FLEXOR, from CHOPPAH 1.5, PRD S-030 to S-033): the split, HOME's third part (EXPERT); redone 8
 * Dec 2026 (FLEXOR: "la proposition 1. Avec split et split plus ... demi, quart, 8e, 16e, et ensuite tes
 * dispositions"). The settings by number: 0 ON, 1 BREAK B, 2 BAR OF A, 3 BAR OF B (the SPL key's K1 K2 K4: 1 2 3), 4
 * DISPO (GRID mode: the grid's bar), 5 B PITCH, 6 B LEVEL, 7 CHANGE. SPLIT K1-K4 0 1 4 5, SPLIT+ 2 3 6 7 */
static const char *const SPD_NAME[SPD_N] = {"HALF", "QUARTER", "8TH", "16TH", "B | A", "LAST QTR B", "BAR END B",
                                            "EVERY 2ND", "B SNARES", "A KICKS", "GRID"};
static const char *const SPLIT_NAME[8] = {"SPLIT", "BREAK B", "BAR OF A", "BAR OF B", "DISPO", "B PITCH", "B LEVEL",
                                          "CHANGE"};
static int split_at(int k) { return ui.sppg ? (k < 2 ? 2 + k : 4 + k) : (k < 2 ? k : 2 + k); }
static void split_value(int i, char *t)
{
    uint32_t a = set.brk < WK_NB ? set.brk : 0u;
    t[0] = 0;
    if (i == 0)
        text_cat(t, split_on() ? "ON" : "OFF");
    else if (i == 1)
        text_cat(t, break_name(split_b_of(set.brk)));
    else if (i < 4)
        text_cat(t, split_bars_of(set.brk) >> (i - 2) & 1u ? "BAR 2" : "BAR 1");
    else if (i == 4)
        text_cat(t, ui.spgrid ? (ui.spbar ? "BAR 2" : "BAR 1") : SPD_NAME[spd_of(a)]);
    else if (i == 5)
        text_cat(t, kfxm.spd[a] >> 4 & 1u ? "ITS OWN" : "LOCKED");
    else if (i == 6)
        pct_text((float)(kfxm.spl[a] ? kfxm.spl[a] - 1u : 100u) * 0.01f, t);
    else
        text_cat(t, kfxm.spc ? "BY SPLIT" : "CUT");
}
static void split_turn(int i, int32_t d)
{
    uint32_t a = set.brk, was = sp_get(a), v = was;   /* (0.9.71, FLEXOR: the break playing's own split, kept for it) */
    char t[16];
    if (NOVICE) {
        easy_no("SPLIT");
        return;
    }
    if (i == 7)
        kfxm.spc = d > 0;                /* (CHANGE: every break's) */
    else if (a >= WK_NB) {
        app_say("SPLIT", "NOT ON THIS BREAK");
        return;
    } else if (i == 4 && ui.spgrid)
        ui.spbar = d > 0;
    else if (i == 4)
        kfxm.spd[a] = (uint8_t)((kfxm.spd[a] & 0xF0u) | (spd_of(a) + (d > 0 ? 1u : SPD_N - 1u)) % SPD_N);   /* (round,
                                          * 9 Dec 2026) */
    else if (i == 6)
        kfxm.spl[a] = (uint8_t)(1 + clamp((int32_t)(kfxm.spl[a] ? kfxm.spl[a] - 1u : 100u) + 2 * d, 0, 100));
    else {
        if (!(v & SP_BMASK))             /* (B as shown: the one after A, until one is picked) */
            v |= split_b_of(a) + 1u;
        if (i == 0)
            v = d > 0 ? v | SP_ON : v & ~SP_ON;
        else if (i == 1)
            v = (v & ~SP_BMASK) | (bord_step(split_b_of(a), d) + 1u);
        else if (i == 5)
            kfxm.spd[a] = (uint8_t)(d > 0 ? kfxm.spd[a] | 16u : kfxm.spd[a] & ~16u);
        else if (d > 0)
            v |= 1u << (SP_BARS + (uint32_t)i - 2u);
        else
            v &= ~(1u << (SP_BARS + (uint32_t)i - 2u));
        sp_put(a, v);
        if (((v & SP_ON) && (was != v || i == 5)) || (i == 0 && was != v))   /* the break again, at the next bar
                                          * (break_poll), with the split's own keys or the break's (break_ask's
                                          * wk_follow) */
            break_ask(a);
    }
    split_push();
    set_dirty = 1u;
    split_value(i, t);
    app_say(SPLIT_NAME[i & 7], t);       /* (after break_ask's own) */
    ui.redraw |= RG_BLOCKS | RG_HEAD | RG_FOOT;
}
static void split_mode(void)             /* SPLIT's PRESETS: DISPO's list, or the GRID on the white keys */
{
    uint32_t a = set.brk;
    if (NOVICE || a >= WK_NB)
        return;
    ui.sppg = 0u;
    ui.spgrid ^= 1u;
    if (ui.spgrid && spd_of(a) != SPD_GRID) {   /* (the grid from the DISPO picked: edited from there) */
        kfxm.spg[a] = sp_mask(a);
        kfxm.spd[a] = (uint8_t)((kfxm.spd[a] & 0xF0u) | SPD_GRID);
        split_push();
        set_dirty = 1u;
    }
    app_say("SPLIT", ui.spgrid ? "GRID" : "DISPO");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void split_key(uint32_t i)        /* GRID: a white key, its 16th of the bar shown A or B */
{
    uint32_t a = set.brk;
    if (a >= WK_NB)
        return;
    kfxm.spg[a] ^= 1u << (ui.spbar * 16u + i);
    kfxm.spd[a] = (uint8_t)((kfxm.spd[a] & 0xF0u) | SPD_GRID);
    split_push();
    set_dirty = 1u;
    ui.redraw |= RG_BLOCKS;
}
static uint32_t split_keys_lit(const brk_status_t *st, int8_t *head)
{
    if (st->playing && st->step >= 0 && (uint32_t)st->step / 16u % 2u == ui.spbar)
        *head = (int8_t)(st->step % 16);
    return set.brk < WK_NB ? sp_mask(set.brk) >> (ui.spbar * 16u) & 0xFFFFu : 0u;
}
/* HOME's SPLIT and SPLIT+ (their four knobs the foot's cards): the two breaks, then the loop's 32 16ths, A or B, in
 * two rows of a bar (GRID: the bar shown, its 16 keys, large) */
static void draw_split(void)
{
    uint32_t i, r, a = set.brk < WK_NB ? set.brk : 0u, m = sp_mask(a), on = split_on(), g = ui.spgrid && !ui.sppg;
    const brk_break_t *bk = brk_get_break();
    for (r = 0; r < 2u; r++) {
        cv_begin(240, 52, C_BLACK);
        if (!r) {
            cv_text(4, 1, &FONT_XS, break_name(set.brk), on ? C_GRAY : C_DIM);   /* (A grey, B red: as their frames) */
            cv_text(124, 1, &FONT_XS, break_name(split_b_of(set.brk)), on ? C_AMB : C_DIM);
            cv_text(4, 40, &FONT_XS, g ? "KEYS: A OR B. K3: THE BAR. PRESETS: DISPO" : on ? "PRESETS: THE GRID" :
                    "K1: ON", on ? C_GRAY : C_DIM);
        }
        for (i = 0; i < 16u; i++) {      /* (a row a bar of the loop; GRID: one row, the bar shown) */
            uint32_t s = (g ? ui.spbar : r) * 16u + i, b = m >> s & 1u;
            int32_t x = 4 + (int32_t)i * 14 + (int32_t)(i / 4u) * 2;
            if (g && r)
                break;
            cv_frame(x, 14, 12, 22, !on ? C_LINE : b ? C_AMB : C_GRAY);   /* (8 Dec 2026, FLEXOR: "l'affichage
                                          * avec la waveform créée par la découpe ... un cadre"): the 16th's own wave,
                                          * from its half, framed in B's colour or A's */
            if (on && bk && bk->split && bk->len) {
                uint32_t lo = b ? bk->slice[bk->split] : 0u, hi = b ? bk->len : bk->slice[bk->split], k;
                for (k = 0; k < 10u; k++) {
                    uint32_t c = (lo + (hi - lo) * (s % 16u * 10u + k) / 160u) * 240u / bk->len;
                    c = c < 240u ? c : 239u;
                    wave_col(x + 1 + (int32_t)k, 25, wave_b[c][0] * 9 / 20, wave_b[c][1], wave_b[c][2], wave_b[c][3],
                             255u, SS_WS[strip_style()], 0);
                }
            }
        }
        cv_blit(0, 88 + 52 * (int32_t)r);
    }
}
/* LOAF BREAKER (0.9.75, FLEXOR: "une fonction un peu mathcore lite ... scramble ... pour rajouter du chaos", the
 * break): HOME › CHAOS, after GENERATOR (and SPLIT in EXPERT). K1 CHAOS (each hit for another of its role: a kick for a
 * kick, a snare for a snare; backwards from 50), K2 MATH (OFF, 3, 5, 7, 11, 13: each bar's first N 16ths round against
 * the bar), K3 ROLLS (snares in three, hats in two), K4 SEED (the variation: the same seed, the same chaos every loop).
 * The roles: CHOPPAH's Slice Map, heard (brk.c brk_auto_roles); in at the next step */
static const uint8_t CH_MATH[9] = {0u, 3u, 5u, 7u, 11u, 13u, 3u, 5u, 7u};   /* (0.9.95: then SHIFT 3, 5, 7: set2.ch[4]
                                          * bit 1, the N 16ths round on across the bars) */
#define CH_SHIFT (set2.ch[4] & 2u)
static uint32_t chaos_math_idx(void)
{
    uint32_t i;
    for (i = CH_SHIFT ? 6u : 0u; i < 9u; i++)
        if (kx2.chaos[1] == CH_MATH[i])
            return i;
    return 0u;
}
/* LOAF BREAKER (0.9.95, FLEXOR: "ok pour les presets de chaos mais pas de mention mathcore"; "ok pour la page CHAOS +"):
 * CHAOS+, the page's second part (ui.chpg 1; HOME again after CHAOS): K1 EVOLVE, K2 TARGET, K3 WHERE, K4 COLOR, its
 * PRESETS PRINT (five detents right within 2 s: the chaos this loop written into the pattern's break steps; SEL + SAVE
 * takes it back). CHAOS's PRESETS: styles, every setting of both at once (set2.ch[5] the one picked last) */
static const char *const CH2_NAME[4] = {"EVOLVE", "TARGET", "WHERE", "COLOR"};
static const char *const CH_EVOLVE[5] = {"OFF", "1 LOOP", "2 LOOPS", "4 LOOPS", "8 LOOPS"};
static const char *const CH_TARGET[4] = {"ALL", "NO KICK", "SNARES", "HATS"};
static const char *const CH_WHERE[4] = {"ALL", "BAR END", "BAR 2", "1 LOOP/2"};
static const char *const CH_COLOR[4] = {"OFF", "PITCH", "CUT", "BOTH"};
static const uint8_t CH2_MAX[4] = {4u, 3u, 3u, 3u};
#define CH_STYLES 6u
static const char *const CH_STYLE_NAME[CH_STYLES] = {"LIGHT", "ODD METER", "BREAKCORE", "STUTTER", "GLITCH", "FILLS"};
/* (each: CHAOS, MATH, ROLLS, SEED, EVOLVE, TARGET, WHERE, COLOR, SHIFT) */
static const uint8_t CH_STYLE[CH_STYLES][9] = {
    {24u, 0u, 10u, 7u, 0u, 1u, 0u, 0u, 0u},     /* LIGHT: a few hits swapped, never the kick */
    {20u, 5u, 0u, 11u, 0u, 0u, 0u, 0u, 1u},     /* ODD METER: five against four, sliding across the bars */
    {70u, 0u, 60u, 23u, 2u, 0u, 0u, 1u, 0u},    /* BREAKCORE: hard, backwards, big rolls, pitched, a new seed each 2 loops */
    {30u, 0u, 90u, 5u, 1u, 2u, 0u, 0u, 0u},     /* STUTTER: the snares rolled in 4 and 6 */
    {60u, 7u, 30u, 42u, 0u, 0u, 0u, 3u, 0u},    /* GLITCH: seven against the bar, pitched and cut */
    {80u, 3u, 70u, 9u, 1u, 1u, 2u, 1u, 0u}};    /* FILLS: the loop's second bar only, every loop a new one */
/* LOAF BREAKER (29 Nov 2026, FLEXOR: "des effets ou des schémas de breaks tout droits venus du breakcore"; "envoie un
 * test comme si j'avais dit oui à tout"): BRKCORE (SHRED on the screen), the CHAOS page's third part (ui.chpg 2), from
 * the BREAKCORE LAB's renders (https://claude.ai/artifact/1XEvCUYkWybAtdshzKz4Sv, store bclab/choix): K1 MOVE (one of
 * eight, at a bar's end: brk.h brk_bcore), K2 EVERY (when the move comes by itself; the SHR black key fires it). Its
 * SCHEMES are POLY's presets since 1 Dec 2026 (FLEXOR: "que la fonction schemes soit retirée et adaptée au séquenceur
 * plutôt qu'il y ait deux schemes"; set2.bc[0] kept, unread: a saved one became POLY's, app.c bc_to_poly) */
static const char *const BC_NAME[4] = {"MOVE", "EVERY", "LENGTH", "WHERE"};
/* (5 Dec 2026, FLEXOR: "ok pour lenght et where") K3 LENGTH: the move as it is, or a quarter, half, whole bar (cut to its
 * end, or again ending on its end); K4 WHERE: at the bar's end (as ever), the next bar's start, the next beat.
 * set2.bc[3] bits 2-3, 4-5 (0 as ever: older saves) */
static const char *const BC_LEN_NAME[4] = {"AUTO", "1/4 BAR", "1/2 BAR", "1 BAR"};
static const char *const BC_WH_NAME[3] = {"BAR END", "BAR START", "NEXT BEAT"};
static uint32_t bc_lw(int i) { return i == 2 ? set2.bc[3] >> 2 & 3u : (set2.bc[3] >> 4 & 3u) % 3u; }
static const char *const BC_MOVE_NAME[BRK_BC_MOVES + 1u] = {"OFF", "SNARE RUSH", "DRILL BURST", "REVERSE", "TAPE STOP",
                                                             "SLICE LOOP", "7/8 BAR", "PITCH DIVE", "GATE CHOP"};
static const char *const BC_EVERY_NAME[8] = {"BY KEY", "1 BAR", "2 BARS", "4 BARS", "8 BARS", "16 BARS", "RANDOM",
                                            "OFF"};   /* (5 Dec 2026, FLEXOR: "un paramètre OFF à every qui permette
                                          * d'actionner la touche noire pour avoir accès aux paramètres mais sans
                                          * déclencher le move": 7 OFF, turned first; the engine reads it as BY KEY
                                          * and the SHR key fires nothing, its knobs held as ever; an older firmware
                                          * reads 7 as BY KEY) */
static const uint8_t BC_MAX[3] = {0u, BRK_BC_MOVES, 7u};   /* (set2.bc[1] MOVE, bc[2] EVERY) */
#define BC_EV_OFF 7u
static uint32_t bc_ev_pos(uint32_t v) { return v == BC_EV_OFF ? 0u : v + 1u; }   /* (EVERY in turning order: OFF first) */
/* LOAF BREAKER (30 Nov 2026, FLEXOR: "rajoute le contenu de mathcore ... on appellera ça chaos"; the tab's name his,
 * POLY; 1 Dec 2026: "dans l'onglet poly tu va mettre un séquenceur comme dans SEQ et me laisser placer chaque drum de
 * break sur 16 pas avec le même fonctionnement que poly dans la mesure du possible, juste avec des longueurs réglables
 * de 16, 32 et 64 seulement ... un system de 16 patterns indépendants des patterns de SEQ"; then: "que la fonction
 * schemes soit retirée et adaptée au séquenceur plutôt qu'il y ait deux schemes"): HOME › POLY, a sequencer of the
 * break's own kick, snare and hat slices (dsp brk.c brk_poly, the Slice Map's roles), its LOOP (the break's own slice at
 * that 16th) and an FX row (each step's effect: SHRED's old schemes' rolls, reverse, octaves, cut, REST, STOP). Its
 * rows, as SEQ's lanes: K, then its bars 2-4 while its LENGTH has them, S, H, L, FX, then MIX; ALGORITHM the row, the
 * white keys its 16 steps. A lane's row: K1 LENGTH 16 / 32 / 64, K2 HITS (the lane's steps spread evenly), K3 ROTATE, K4
 * RATE; FX: K1 LENGTH, K2 the effect the keys put, K3 ROTATE; MIX: K1 VARY, K2 GAPS, K3 CLEAR (five detents right), K4
 * COPY (five right: into the next pattern, which plays). PRESETS: BP1-BP16, the presets, SHRED's schemes, round (playing:
 * at the bar's end). set2.pl[16] / plx[16], pl_cur, pl_off (the PLY key) */
static const char *const PL_NAME[3][4] = {{"LENGTH", "HITS", "ROTATE", "RATE"}, {"VARY", "GAPS", "PICK", "CLR / CPY"},
                                          {"LENGTH", "FX", "ROTATE", "LOAD"}};
static const char *const PL_LANE[5] = {"KICK", "SNARE", "HAT", "LOOP", "FX"};
static const char *const PL_PICK_NAME[BRK_PL_PICKS] = {"FIRST", "FOLLOW", "CYCLE", "RANDOM"};   /* (2 Dec 2026: MIX K3) */
static const char *const PL_RATE_NAME[BRK_PL_RATES] = {"1/16", "1/8", "1/4", "1/16 X2", "1/16 X3", "1/16 X4", "1/8 X2",
                                                       "1/8 X3"};
#define PL_FXN 18u                       /* (the FX row's effects: brk.h brk_poly_fx's bytes) */
static const char *const PL_FX_NAME[PL_FXN] = {"REVERSE", "ROLL 1/4", "ROLL 3/16", "ROLL 1/8", "ROLL 3/32", "ROLL 1/8T",
                                               "ROLL 1/16", "ROLL 1/16T", "ROLL 1/32", "ROLL 1/64", "RISE", "RUSH",
                                               "DIVE", "OCT DOWN", "OCT UP", "CUT", "REST", "STOP"};
static const uint8_t PL_FX_V[PL_FXN] = {0x80u, 1u << 3, 2u << 3, 3u << 3, 4u << 3, 5u << 3, 6u << 3, 7u << 3, 8u << 3,
                                        9u << 3, 10u << 3, 11u << 3, 12u << 3, 13u << 3, 14u << 3, 15u << 3, 6u, 7u};
static uint8_t pl_fxsel;                 /* (the effect the FX row's keys put, PL_FX_*) */
#define PL_MIX 20u                       /* (ui.plane: lane * 4 + bar (lanes K S H L FX), or the MIX row) */
#define PL_FXL 4u
static uint8_t pl_dummy;
static uint8_t *pl_lenp(uint32_t l) { return l < 3u ? &poly_now->len[l] : &polyx_now->len[l > 3u]; }
static uint8_t *pl_ratep(uint32_t l) { return l < 3u ? &poly_now->rate[l] : l == 3u ? &polyx_now->rate : &pl_dummy; }
static uint8_t *pl_lb(uint32_t l) { return l < 3u ? poly_now->st[l] : polyx_now->l; }
static uint32_t pl_n(uint32_t l) { return pl_steps(*pl_lenp(l % 5u)); }
static uint32_t pl_bars(uint32_t l) { return pl_n(l) > 16u ? pl_n(l) / 16u : 1u; }   /* (1-16 steps: one bar, drawn whole) */
static uint32_t pl_row(void)             /* the row, made valid (a lane shortened: its first bar) */
{
    uint32_t r = ui.plane;
    if (r >= PL_MIX)
        return PL_MIX;
    return r % 4u < pl_bars(r / 4u) ? r : r & ~3u;
}
static const char *const PE_NAME[4] = {"PRESET", "BRK FLT", "DRUM FLT", "PICK"};   /* (5 Dec 2026: BEGINNER's BRK SEQ) */
static const char *pl_kname(int i)       /* (the row's knobs' names) */
{
    uint32_t r = pl_row();
    if (NOVICE)
        return PE_NAME[i & 3];
    return PL_NAME[r >= PL_MIX ? 1 : r / 4u == PL_FXL ? 2 : 0][i & 3];
}
static int pl_get(uint32_t l, uint32_t s)
{
    if (l == PL_FXL)
        return polyx_now->fx[s & 63u] != 0u;
    return pl_lb(l)[s >> 3 & 7u] >> (s & 7u) & 1;
}
static void pl_put(uint32_t l, uint32_t s, int on)
{
    uint8_t *b = pl_lb(l);
    if (on)
        b[s >> 3 & 7u] |= (uint8_t)(1u << (s & 7u));
    else
        b[s >> 3 & 7u] &= (uint8_t)~(1u << (s & 7u));
}
static uint32_t pl_hits(uint32_t l)      /* (the steps on in what the lane plays) */
{
    uint32_t s, h = 0u, n = pl_n(l);
    for (s = 0; s < n; s++)
        h += (uint32_t)pl_get(l, s);
    return h;
}
static int32_t pl_step_now(const brk_status_t *st, uint32_t l)   /* (the lane's step playing, -1 stopped) */
{
    static const uint8_t DIV[BRK_PL_RATES] = {1u, 2u, 4u, 1u, 1u, 1u, 2u, 2u};
    uint32_t div = DIV[*pl_ratep(l) % BRK_PL_RATES], pos = bt_bpos(st->pat_pos);   /* (BREAK
                                          * TIME HALF: the break's own 16ths, as the engine counts them, 2 Dec 2026) */
    if (!st->playing)
        return -1;
    return (int32_t)(pos / div % pl_n(l));
}
static void pl_changed(void)             /* (an edit: heard at once, POLY on again as a CHAOS knob turns CHAOS on) */
{
    set2.pl_off &= (uint8_t)~1u;
    poly_push();
    set_dirty = 1u;
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* (2 Dec 2026, FLEXOR: "sur le k4 de FX sur le brk seq, rajouter une option k4 pour assigner un preset au pattern sur
 * lequel je me trouve (un scheme déjà existant mais à poser sur p1 jusqu'à p16) et ensuite le modifier"): the FX row's K4
 * LOAD: on BP1-BP16, each detent a built-in preset or scheme written into the pattern (heard at once, to edit after);
 * OWN at the left end puts back the pattern as it was before the first LOAD (kept in RAM while it stays the one picked);
 * its PICK kept. A preset or scheme played itself: nothing (it is one already) */
static uint8_t pl_ld_at = 0xFFu, pl_ld;  /* (the pattern the copy is of; 0 OWN, 1 + the preset loaded) */
static pl_pat_t pl_ld_p;
static plx_t pl_ld_x;
static void pl_load_name(char *t)
{
    t[0] = 0;
    if (pl_is_pre)
        text_cat(t, "-");
    else if (pl_ld_at != set2.pl_cur % PL_WHEEL || !pl_ld)
        text_cat(t, "OWN");
    else
        pl_name(pl_ord(PL_PATS + pl_ld - 1u), t);
}
static void pl_load_turn(int32_t sg)
{
    uint32_t c = set2.pl_cur % PL_WHEEL, pk;
    char t[16];
    if (pl_is_pre) {
        app_say("LOAD", "ON BP1-BP16");
        return;
    }
    if (pl_ld_at != c) {                 /* (the first LOAD on this pattern: it, as it is, kept) */
        pl_ld_p = set2.pl[c];
        pl_ld_x = set2.plx[c];
        pl_ld_at = (uint8_t)c;
        pl_ld = 0u;
    }
    pl_ld = (uint8_t)clamp((int32_t)pl_ld + sg, 0, (int32_t)(PL_NPRE + PL_NSCH + PL_NNEW));
    pk = pl_pick();
    if (pl_ld) {                         /* (in the wheel's order: PRESETS' round past BP16) */
        pl_pre_load(&set2.pl[c], &set2.plx[c], pl_ord(PL_PATS + pl_ld - 1u) - PL_PATS);
        pl_pick_put(pk);
    } else {
        set2.pl[c] = pl_ld_p;
        set2.plx[c] = pl_ld_x;
    }
    pl_load_name(t);
    app_say(pl_ld ? "LOADED" : "BACK TO", t);
    pl_changed();
}
static void pe_value(int i, char *t);
static void pe_turn(int i, int32_t d);
static void poly_value(int i, char *t)
{
    const pl_pat_t *p = poly_now;
    if (NOVICE) {
        pe_value(i, t);
        return;
    }
    uint32_t r = pl_row(), l = r / 4u;
    t[0] = 0;
    if (r < PL_MIX) {
        if (i == 0)
            int_text((int32_t)pl_n(l), t);
        else if (i == 1 && l == PL_FXL)
            text_cat(t, PL_FX_NAME[pl_fxsel % PL_FXN]);
        else if (i == 1)
            int_text((int32_t)pl_hits(l), t);
        else if (i == 2)
            text_cat(t, "< >");
        else if (l == PL_FXL)
            pl_load_name(t);
        else
            text_cat(t, PL_RATE_NAME[*pl_ratep(l) % BRK_PL_RATES]);
        return;
    }
    if (i == 0) {
        int_text((int32_t)(p->vary > 20u ? 20u : p->vary) * 5, t);
        text_cat(t, "%");
    } else if (i == 1)
        text_cat(t, p->gaps & 1u ? "BREAK" : "HOLD");
    else if (i == 2)
        text_cat(t, PL_PICK_NAME[pl_pick()]);
    else
        text_cat(t, "< 5X 5X >");
}
static uint8_t pl_clr_n, pl_cp_n;        /* (MIX's CLEAR and COPY: detents right, within 2 s of each other) */
static uint32_t pl_clr_t;
static void poly_turn(int i, int32_t d)
{
    pl_pat_t *p = poly_now;
    plx_t *x = polyx_now;
    uint32_t r = pl_row(), l = r / 4u, n, s;
    int32_t sg = d > 0 ? 1 : -1;
    char t[16], nm[24];
    if (NOVICE) {
        pe_turn(i, d);
        return;
    }
    if (r < PL_MIX && i == 0) {          /* LENGTH: 16 32 64; longer, the new bars as the first (when empty) */
        uint32_t was = pl_n(l), at = was < 16u ? was - 1u : was == 16u ? 15u : was == 32u ? 16u : 17u, e = 1u;   /* (1-15, then
                                          * 16 32 64, 2 Dec 2026) */
        at = (uint32_t)clamp((int32_t)at + sg, 0, 17);
        *pl_lenp(l) = pl_code(at < 15u ? at + 1u : 16u << (at - 15u));
        for (s = was; s < pl_n(l); s++)
            e &= (uint32_t)!pl_get(l, s);
        if (e && was >= 16u)             /* (a whole bar more: a copy of the bars before; under 16, the steps as they were) */
            for (s = was; s < pl_n(l); s++) {
                if (l == PL_FXL)
                    x->fx[s] = x->fx[s % was];
                else
                    pl_put(l, s, pl_get(l, s % was));
            }
    } else if (r < PL_MIX && i == 1 && l == PL_FXL)   /* FX: the effect the keys put */
        pl_fxsel = (uint8_t)clamp((int32_t)(pl_fxsel % PL_FXN) + sg, 0, PL_FXN - 1);
    else if (r < PL_MIX && i == 1) {     /* HITS: the lane rewritten, h steps spread evenly (the first on step 1) */
        uint32_t h = (uint32_t)clamp((int32_t)pl_hits(l) + sg, 0, (int32_t)pl_n(l));
        n = pl_n(l);
        for (s = 0; s < n; s++)
            pl_put(l, s, h && (s * h) % n < h);
    } else if (r < PL_MIX && i == 2) {   /* ROTATE: the lane a step later (right) or earlier */
        uint8_t b[64];
        n = pl_n(l);
        if (l == PL_FXL)
            memcpy(b, x->fx, 64u);
        else
            memcpy(b, pl_lb(l), 8u);
        for (s = 0; s < n; s++) {
            uint32_t f = (s + (sg > 0 ? n - 1u : 1u)) % n;
            if (l == PL_FXL)
                x->fx[s] = b[f];
            else
                pl_put(l, s, b[f >> 3] >> (f & 7u) & 1u);
        }
    } else if (r < PL_MIX && l == PL_FXL && i == 3) {
        pl_load_turn(sg);                /* (2 Dec 2026: the FX row's K4 LOAD) */
        return;
    } else if (r < PL_MIX && l != PL_FXL)
        *pl_ratep(l) = (uint8_t)clamp((int32_t)(*pl_ratep(l) % BRK_PL_RATES) + sg, 0, BRK_PL_RATES - 1);
    else if (r < PL_MIX)
        return;
    else if (i == 0)
        p->vary = (uint8_t)clamp((int32_t)p->vary + sg, 0, 20);
    else if (i == 1)
        p->gaps = (uint8_t)((p->gaps & ~1u) | (d > 0 ? 1u : 0u));
    else if (i == 2)                     /* (2 Dec 2026, FLEXOR: PICK, which slice of the role: FIRST FOLLOW CYCLE RANDOM) */
        pl_pick_put((uint32_t)clamp((int32_t)pl_pick() + sg, 0, BRK_PL_PICKS - 1));
    else {                               /* (2 Dec 2026: K4, K3 PICK's since) CLEAR five detents left, COPY five right */
        uint32_t now = plat_ms();
        uint8_t *c = d < 0 ? &pl_clr_n : &pl_cp_n;
        if (now - pl_clr_t > 2000u || (d < 0 ? pl_cp_n : pl_clr_n))
            pl_clr_n = pl_cp_n = 0u;
        pl_clr_t = now;
        i = d < 0 ? 2 : 3;               /* (below: 2 CLEAR, 3 COPY, as before) */
        if (++*c >= 5u) {
            pl_clr_n = pl_cp_n = 0u;
            pl_name(set2.pl_cur, t);
            if (i == 2 && pl_is_pre) {   /* (a preset: back as it comes) */
                pl_scr_at = 0xFFu;
                app_say("PRESET BACK", t);
            } else if (i == 2) {
                pl_blank(p, x);          /* (32 steps, as new) */
                app_say("BRK SEQ CLEAR", t);
            } else {                     /* (a preset: into the first empty pattern; one's own: into the next) */
                uint32_t to = (set2.pl_cur + 1u) % PL_PATS;
                if (pl_is_pre) {
                    for (to = 0; to < PL_PATS && !pl_empty(&set2.pl[to], &set2.plx[to]); to++)
                        ;
                    if (to >= PL_PATS) {
                        app_say("NO EMPTY PATTERN", "CLEAR ONE FIRST");
                        ui.redraw |= RG_FOOT;
                        return;
                    }
                }
                set2.pl[to] = *p;
                set2.plx[to] = *x;
                set2.pl_cur = (uint8_t)to;
                pl_assign();
                pl_name(to, t);
                app_say("BRK SEQ COPY TO", t);
            }
            pl_changed();
            return;
        }
        n = 5u - *c;
        nm[0] = 0;
        if (d < 0)
            text_cat(nm, "< ");
        int_text((int32_t)n, nm);
        text_cat(nm, d < 0 ? " MORE" : " MORE >");
        app_say(d < 0 ? "CLEAR" : "COPY", nm);
        ui.redraw |= RG_FOOT;
        return;
    }
    poly_value(i, t);
    nm[0] = 0;
    if (r < PL_MIX) {
        text_cat(nm, PL_LANE[l]);
        text_cat(nm, " ");
    }
    text_cat(nm, pl_kname(i));
    app_say(nm, t);
    if (r < PL_MIX && i == 1 && l == PL_FXL) {   /* (the effect picked: nothing changed yet) */
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    pl_changed();
}
static void pl_row_say(void)
{
    uint32_t r = pl_row();
    char t[12];
    t[0] = 0;
    if (r < PL_MIX) {
        text_cat(t, "BAR ");
        int_text(r % 4u + 1u, t + 4);
    }
    app_say(r < PL_MIX ? PL_LANE[r / 4u] : "MIX", t);
}
static uint8_t pl_dbar;                  /* (the bar shown: the row's; MIX keeps the bar it was reached from) */
static void poly_row_turn(int32_t d)     /* ALGORITHM: the row, bar by bar, MIX after each window's two bars (K S H L FX
                                          * of bar 1, of bar 2, MIX, then bars 3 and 4 ..), round (2 Dec 2026, FLEXOR: MIX on every page, no
                                          * scrolling down to reach it) */
{
    uint8_t o[PL_MIX + 8u], ob[PL_MIX + 8u];
    uint32_t r = pl_row(), n = 0u, b, l, at = 0u, nb = 1u;
    for (l = 0; l < 5u; l++)
        nb = pl_bars(l) > nb ? pl_bars(l) : nb;
    for (b = 0; b < nb; b++) {           /* (5 Dec 2026, FLEXOR: the left bar's rows, then the right bar's, then MIX,
                                          * then the next window's: bars 3-4) */
        for (l = 0; l < 5u; l++)
            if (b < pl_bars(l)) {
                ob[n] = (uint8_t)b;
                o[n++] = (uint8_t)(l * 4u + b);
            }
        if (pl_v16() || b % 2u == 1u || b == nb - 1u) {   /* (the 16 view: MIX after each bar) */
            ob[n] = (uint8_t)(pl_v16() ? b : b & ~1u);
            o[n++] = PL_MIX;
        }
    }
    while (at < n && !(o[at] == r && (r != PL_MIX || ob[at] == pl_dbar % nb)))
        at++;
    at = (at % n + (d > 0 ? 1u : n - 1u)) % n;
    ui.plane = o[at];
    pl_dbar = ob[at];
    pl_row_say();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void poly_bar_turn(int32_t d)     /* (4 Dec 2026, FLEXOR: "si je veux bosser sur les 4 bars ... je suis obligé de
                                          * défiler ... un raccourci"; his pick: SELECT on BRK SEQ the bar, the lane kept,
                                          * round within the lane's bars; MIX: the bar its page shows; the tempo SEL + SELECT) */
{
    uint32_t r = pl_row(), nb = 1u, l;
    for (l = 0; l < 5u; l++)
        nb = pl_bars(l) > nb ? pl_bars(l) : nb;
    if (r >= PL_MIX)
        pl_dbar = (uint8_t)((pl_dbar % nb + (d > 0 ? 1u : nb - 1u)) % nb);
    else {
        uint32_t ln = r / 4u, n = pl_bars(ln), b = (r % 4u + (d > 0 ? 1u : n - 1u)) % n;
        ui.plane = (uint8_t)(ln * 4u + b);
        pl_dbar = (uint8_t)b;
    }
    pl_row_say();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static uint8_t pl_next = 0xFFu;          /* (PRESETS playing: the pattern asked, in at the bar's end) */
static int poly_pick_at_drop(int32_t d);   /* (main.c: a build running, the BRK SEQ pattern picked for the drop) */
/* (8 Dec 2026, FLEXOR: "des chains de break pattern pour chaîner des patterns de break ... B1 jusqu'à B8") chain c of
 * BRK SEQ patterns picked on BRK SEQ's wheel (after its patterns and presets): its first in at the bar's end (stopped,
 * or already playing: at once), each place then played for its own bars (its longest lane), round */
static void bchain_pick(uint32_t c)
{
    int32_t r = chain_after(kfxm.bchn, c, 7u);
    uint32_t code;
    char t[4];
    chain_name(t, 1, c);
    bch_pend = (int8_t)c;
    ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
    if (r < 0) {
        app_say(t, "EMPTY");
        return;
    }
    code = (uint32_t)kfxm.bchn[c][r] - 1u;
    if (playing_now() && code != set2.pl_cur % PL_WHEEL) {
        pl_next = (uint8_t)code;
        app_say("NEXT BRK CHAIN", t);
        return;
    }
    pl_next = 0xFFu;
    set2.pl_cur = (uint8_t)code;
    poly_push();
    bch_run = (int8_t)c;
    bch_pos = (int8_t)r;
    bch_pend = -1;
    bch_bars = 0u;
    app_say("BRK CHAIN", t);
}
static uint32_t bch_len(void)            /* (the BRK SEQ pattern playing's bars: its longest lane, one at least) */
{
    uint32_t l, b = 1u;
    for (l = 0u; l < 5u; l++)
        if (pl_bars(l) > b)
            b = pl_bars(l);
    return b;
}
static void poly_preset_turn(int32_t d)  /* PRESETS: BP1-BP16, then the presets and SHRED's schemes, then the chains
                                          * B1-B8, round (a wheel) */
{
    uint32_t w = PL_WHEEL + 8u, at = bch_pend >= 0 ? PL_WHEEL + (uint32_t)bch_pend : pl_next < PL_WHEEL ? pl_pos(pl_next)
                 : bch_run >= 0 ? PL_WHEEL + (uint32_t)bch_run : pl_pos(set2.pl_cur % PL_WHEEL);
    uint32_t to = (at + (d > 0 ? 1u : w - 1u)) % w, n;
    brk_status_t st;
    char t[12];
    if (poly_pick_at_drop(d))            /* (1 Dec 2026, FLEXOR: as the kick and the break, in a build: at the drop) */
        return;
    if (to >= PL_WHEEL) {
        bchain_pick(to - PL_WHEEL);
        return;
    }
    n = pl_ord(to);
    bch_run = bch_pend = -1;             /* (a pattern by hand: no chain) */
    brk_status(&st);
    pl_name(n, t);
    if (st.playing && n != set2.pl_cur) {
        pl_next = (uint8_t)n;
        app_say(n >= PL_PATS ? "PRESET NEXT" : "BRK SEQ NEXT", t);
    } else {
        pl_next = 0xFFu;
        set2.pl_cur = (uint8_t)n;
        pl_assign();
        poly_push();
        set_dirty = 1u;
        app_say(n >= PL_PATS ? "BRK SEQ PRESET" : pl_empty(poly_now, polyx_now) ? "BRK SEQ EMPTY" : "BRK SEQ", t);
    }
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void poly_frame(const brk_status_t *st)   /* (main.c each frame: the pattern asked in on the bar's last 16th) */
{
    int last = st->playing && st->bar64 >= 0 && (bt_bpos(st->pat_pos) & 15u) == 15u;
    static uint16_t seen = 0xFFFFu;
    if (st->bar64 >= 0) {                /* (16 Dec 2026: a restart playing, HOME + PLAY or a MIDI Start, or PLAY again:
                                          * the count back to 0; the bar's end where it was counted (the first bar's, 15)
                                          * counted again, not taken for the same one: a BRK CHAIN's place, and its drop,
                                          * a bar late. The engine's count of restarts, not the count gone back: the
                                          * outside clock's far-off fix puts it a few 16ths back, a bar's end replayed
                                          * then never counted twice) */
        if (st->resets != seen)
            bch_at = (uint16_t)(st->play_pos - 3u);
        seen = st->resets;
    }
    bch_nrow = bch_run >= 0 ? (int8_t)chain_after(kfxm.bchn, (uint32_t)bch_run, (uint32_t)bch_pos) : (int8_t)-1;
    if (bch_run < 0)
        bch_arm = 0u;
    if (bch_run >= 0 && last && (uint16_t)(st->play_pos - bch_at) > 2u) {   /* (8 Dec 2026: a BRK CHAIN, its place's
                                          * bars counted; once a bar's last 16th, which is two of the tempo's in HALF:
                                          * by play_pos, a pattern's restart never mistaken for it, 15 Dec 2026) */
        bch_at = st->play_pos;
        if (++bch_bars >= bch_len() && pl_next >= PL_WHEEL && bch_nrow >= 0 && bch_nrow != bch_pos) {
            pl_next = (uint8_t)(kfxm.bchn[bch_run][bch_nrow] - 1u);
            bch_arm = 1u;
        }
        if (ch_dm && ch_drow >= 8 && (uint16_t)(ch_dt - st->play_pos) <= 2u && (pl_next >= PL_WHEEL || bch_arm)) {
            bch_nrow = (int8_t)(ch_drow & 7);   /* (15 Dec 2026: BRK CHAIN's drop: its place in on the drop, the
                                          * chain on from there) */
            pl_next = (uint8_t)(kfxm.bchn[bch_run][bch_nrow] - 1u);
            bch_arm = 1u;
        }
    }
    if (pl_next >= PL_WHEEL || (st->playing && !last))
        return;
    if (bch_arm) {                       /* (the chain's own: its place on) */
        bch_pos = bch_nrow;
        bch_bars = 0u;
        bch_arm = 0u;
    } else if (bch_pend >= 0 && chain_after(kfxm.bchn, (uint32_t)bch_pend, 7u) >= 0 &&
               pl_next == kfxm.bchn[bch_pend][chain_after(kfxm.bchn, (uint32_t)bch_pend, 7u)] - 1u) {
        bch_run = bch_pend;              /* (the chain picked: its first in) */
        bch_pos = (int8_t)chain_after(kfxm.bchn, (uint32_t)bch_pend, 7u);
        bch_bars = 0u;
        bch_pend = -1;
    } else
        bch_run = bch_pend = -1;
    set2.pl_cur = pl_next;
    if (bch_run < 0)
        pl_assign();                     /* (a chain's patterns never become a pattern's own) */
    pl_next = 0xFFu;
    poly_push();
    set_dirty = 1u;
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void pl_toggle(uint32_t l, uint32_t s);
static void poly_key(uint32_t i)         /* a white key: the row's step on or off (FX: the effect picked put or taken) */
{
    uint32_t r = pl_row();
    if (r < PL_MIX)
        pl_toggle(r / 4u, (r % 4u) * 16u + (i & 15u));
}
static void pl_toggle(uint32_t l, uint32_t s)   /* (lane l's step s; the Studio's grid too, main.c edx_view) */
{
    if (l >= 5u || s >= pl_n(l))         /* (a lane under 16 steps: its keys 1 .. n) */
        return;
    if (l == PL_FXL) {
        uint8_t *f = &polyx_now->fx[s & 63u], v = PL_FX_V[pl_fxsel % PL_FXN];
        if (v == 0x80u)
            *f ^= 0x80u;
        else if (v < 8u)
            *f = (uint8_t)((*f & 7u) == v ? *f & ~7u : (*f & ~7u) | v);
        else
            *f = (uint8_t)((*f & 0x78u) == v ? *f & ~0x78u : (*f & ~0x78u) | v);
    } else
        pl_put(l, s, !pl_get(l, s));
    pl_changed();
}
static uint32_t poly_keys_lit(const brk_status_t *st, int8_t *head)   /* (seq.c keys_lit: the row's steps, the step playing) */
{
    uint32_t r = pl_row(), l = r / 4u, m = 0u, i;
    int32_t now;
    if (r >= PL_MIX)
        return 0u;
    for (i = 0; i < 16u && (r % 4u) * 16u + i < pl_n(l); i++)
        m |= (uint32_t)pl_get(l, (r % 4u) * 16u + i) << i;
    now = pl_step_now(st, l);
    if (now >= 0 && (uint32_t)now / 16u == r % 4u)
        *head = (int8_t)(now % 16);
    return m;
}
static const char *pl_fx_mark(uint32_t f)   /* (an FX step's letter on the page) */
{
    uint32_t c = f >> 3 & 15u;
    if ((f & 7u) == 6u)
        return "_";
    if ((f & 7u) == 7u)
        return "S";
    if (c >= 1u && c <= 9u)
        return "R";
    if (c >= 10u && c <= 12u)
        return c == 10u ? "^" : c == 11u ? "U" : "V";
    if (c == 13u || c == 14u)
        return c == 13u ? "-" : "+";
    if (c == 15u)
        return "C";
    return f & 0x80u ? "<" : "";
}
/* the page, y 64..205 in three strips (1 Dec 2026, FLEXOR: "le but, c'est de tout voir": the wave 44..63 above it, the
 * cards alone under it, no black keys' row): a line (the pattern, ON / OFF, the next asked, the bar shown), then one bar of every
 * lane (K S H L FX, the bar the row the keys edit is in; a lane shorter: its own bar round, dim), 16 steps across, the
 * beats apart; the steps on in the lane's colour, the step playing white, the row the keys edit outlined; the FX row its
 * effects' letters; then MIX's row, its VARY and GAPS */
static void poly_strip(const brk_status_t *st, int32_t top)
{
    /* (3 Dec 2026, FLEXOR: "pareil pour les couleurs du séquenceur de break": K S H in the drums' colours, as SEQ's
     * BAR; L the break's own loop green, FX violet) */
    const uint16_t LC[5] = {DR_COL[0], DR_COL[1], DR_COL[2], RGB(120, 220, 110), DR_COL[3]};
    static const char *const LT[5] = {"K", "S", "H", "L", "FX"};
    const pl_pat_t *p = poly_now;
    const plx_t *x = polyx_now;
    uint32_t l, s, r = pl_row(), nb = 1u;
    int32_t y0 = 79, h = 19, y;          /* (the lanes 19 rows each, MIX 31 below them: 2 Dec 2026) */
    char t[24];
    for (l = 0; l < 5u; l++)
        nb = pl_bars(l) > nb ? pl_bars(l) : nb;
    if (r < PL_MIX)
        pl_dbar = (uint8_t)(r % 4u);
    pl_dbar = (uint8_t)(pl_dbar % nb);
    cv_oy = -top;
    {                                    /* (the pattern or the preset, ON / OFF, the next asked, the bar: the whole line
                                          * above the rows' outline, never under it; BAR n/N at the right, the words
                                          * before it shortened until they fit: PRESET left out, NEXT as >) */
        char u[8], nm[24], nx[24];
        const char *st_ = poly_off ? "OFF" : pl_empty(p, x) ? "EMPTY" : "ON";
        int32_t xx = 4, bx, need, pre = pl_is_pre, nxw = 0;
        t[0] = 0;
        text_cat(t, "BAR ");
        int_text(pl_dbar + 1u, u);
        text_cat(t, u);
        text_cat(t, "/");
        int_text((int32_t)nb, u);
        text_cat(t, u);
        bx = 237 - text_w(&FONT_XS, t);
        cv_text(bx, 63, &FONT_XS, t, nb > 1u ? C_WHITE : C_DIM);
        pl_name(set2.pl_cur, nm);
        nx[0] = 0;
        if (pl_next < PL_WHEEL)
            pl_name(pl_next, nx);
        need = text_w(&FONT_XS, nm) + 6 + text_w(&FONT_XS, st_) + 6;
        if (nx[0])
            nxw = text_w(&FONT_XS, nx) + text_w(&FONT_XS, "NEXT") + 4;
        if (pre && xx + text_w(&FONT_XS, "PRESET") + 4 + need + nxw > bx - 4)
            pre = 0;
        if (pre)
            xx = cv_text(xx, 63, &FONT_XS, "PRESET", C_AMB) + 4;
        xx = cv_text(xx, 63, &FONT_XS, nm, C_WHITE) + 6;
        xx = cv_text(xx, 63, &FONT_XS, st_, poly_off ? C_DIM : C_HI) + 6;
        if (nx[0]) {
            xx = cv_text(xx, 63, &FONT_XS, xx + nxw > bx - 4 ? ">" : "NEXT", C_DIM) + 4;
            cv_text(xx, 63, &FONT_XS, nx, C_AMB);
        }
    }
    if (pl_v16()) {                      /* (6 Dec 2026, FLEXOR: SYSTEM › DISPLAY's BRK SEQ 16: one bar across the screen,
                                          * as before 5 Dec 2026; the row framed white, its letter filled) */
        for (l = 0; l < 5u; l++) {
            uint32_t b = pl_dbar % pl_bars(l);
            int own = b == pl_dbar, now = pl_step_now(st, l);
            int sel = r == l * 4u + b;
            y = y0 + (int32_t)l * h;
            if (sel) {
                cv_rect(0, y - 1, 240, h + 1, C_WHITE);
                cv_rect(1, y, 238, h - 1, C_LINE);
                cv_rect(1, y, 15, h - 1, LC[l]);
                text_in(1, y, 15, h - 1, LT[l], C_BLACK, 1, 0);
            } else
                text_in(1, y, 15, h - 1, LT[l], own ? LC[l] : C_DIM, 1, 0);
            for (s = 0; s < 16u && s < pl_n(l); s++) {
                uint32_t q = b * 16u + s, n = pl_n(l);
                int32_t xx = 18 + (int32_t)s * 13 + (int32_t)(s / 4u), ww = 12;   /* (16 steps: the beats apart) */
                int on = pl_get(l, q);
                uint16_t c = now == (int32_t)q ? C_WHITE : on ? (own ? LC[l] : C_GRAY) : sel ? RGB(78, 78, 88) : C_BLOCK;
                if (n < 16u) {           /* (fewer: the steps stretched to the screen's width) */
                    xx = 18 + (int32_t)(s * 222u / n);
                    ww = 18 + (int32_t)((s + 1u) * 222u / n) - xx - 1;
                }
                cv_rect(xx, y + 1, ww, h - 2, c);
                if (l == PL_FXL && on)
                    { LC_LOOSE(1); text_in(xx, y + 1, ww, h - 2, pl_fx_mark(x->fx[q]), C_BLACK, 1, 0); LC_LOOSE(0); }
            }
        }
    } else {                             /* (5 Dec 2026, FLEXOR: "la même vision ... 32 pas ... les deux parties de 16 pas
                                          * séparées ... un encadrement ... sur les 16 pas des 4 rangées ... la ligne sur
                                          * laquelle je suis soulignée"): two bars side by side, the window of the bar the
                                          * row is in (bars 1-2, then 3-4), the bar edited framed over every lane, the
                                          * row underlined; a lane shorter than the window: its own bars round, dim */
        static const int32_t HX[2] = {19, 131};   /* (each half: 16 steps of 6, the beats 2 apart: 102 wide) */
        uint32_t w0 = (pl_dbar / 2u) * 2u, ab = pl_dbar % 2u, hb;
        int on_mix = r >= PL_MIX;
        for (l = 0; l < 5u; l++) {
            int now = pl_step_now(st, l), sel = !on_mix && r / 4u == l;
            y = y0 + (int32_t)l * h;
            if (sel) {
                cv_rect(1, y + 1, 15, h - 2, LC[l]);   /* (15 Dec 2026, FLEXOR: the H "collé au bas de la case": on its ink) */
                text_in(1, y + 1, 15, h - 2, LT[l], C_BLACK, 1, 0);
            } else
                text_in(1, y + 1, 15, h - 2, LT[l], LC[l], 1, 0);
            for (hb = 0; hb < 2u; hb++) {
                uint32_t bb = w0 + hb, nbl = pl_bars(l), b = bb % nbl, n = pl_n(l);
                int own = bb < nbl;
                for (s = 0; s < 16u && s < n; s++) {
                    uint32_t q = b * 16u + s;
                    int32_t xx = HX[hb] + (int32_t)s * 6 + (int32_t)(s / 4u) * 2, ww = 5;
                    int on = pl_get(l, q);
                    uint16_t c = now == (int32_t)q && own ? C_WHITE : on ? (own ? LC[l] : C_GRAY)
                                 : sel && hb == ab ? RGB(78, 78, 88) : C_BLOCK;
                    if (n < 16u) {       /* (fewer than 16: the steps stretched over the half) */
                        xx = HX[hb] + (int32_t)(s * 102u / n);
                        ww = HX[hb] + (int32_t)((s + 1u) * 102u / n) - xx - 1;
                    }
                    cv_rect(xx, y + 2, ww, h - 4, c);
                    if (l == PL_FXL && on && ww >= 5)
                        { LC_LOOSE(1); text_in(xx, y + 2, ww, h - 4, pl_fx_mark(x->fx[q]), C_BLACK, 1, 0); LC_LOOSE(0); }
                }
            }
            if (sel) {                   /* (the row edited: underlined under the bar framed) */
                cv_rect(HX[ab] - 1, y + h - 2, 104, 2, C_WHITE);
            }
        }
        cv_rect(126, y0 - 2, 1, 5 * h + 2, C_LINE);   /* (the two halves apart) */
        if (!on_mix) {                   /* (the bar edited framed, its 16 steps over the five rows) */
            int32_t fx = HX[ab] - 3, fy = y0 - 2, fw = 108, fh = 5 * h + 2;
            cv_rect(fx, fy, fw, 1, C_WHITE);
            cv_rect(fx, fy + fh - 1, fw, 1, C_WHITE);
            cv_rect(fx, fy, 1, fh, C_WHITE);
            cv_rect(fx + fw - 1, fy, 1, fh, C_WHITE);
        }
    }
    y = y0 + 5 * h + 1;
    h = 206 - y;                         /* (MIX: to the cards, 31 rows) */
    {                                    /* (2 Dec 2026, FLEXOR: "le bandeau mix ... un autre étage reconnaissable du
                                          * séquenceur", not words noted round it: a band of its own under an amber rule,
                                          * its three settings as framed cells, name and value) */
        static const char *const GN[2] = {"HOLD", "BREAK"};
        const char *cn[4], *cv[4];
        uint16_t cc[4];
        int sel = r == PL_MIX;
        uint32_t i;
        t[0] = 0;
        int_text((int32_t)(p->vary > 20u ? 20u : p->vary) * 5, t);
        text_cat(t, "%");
        cn[0] = "VARY";
        cv[0] = t;
        cc[0] = p->vary ? C_AMB : C_GRAY;
        cn[1] = "GAPS";
        cv[1] = GN[p->gaps & 1u];
        cc[1] = p->gaps & 1u ? C_AMB : C_GRAY;
        if (r / 4u == PL_FXL && r < PL_MIX) {   /* (on the FX row: the effect its keys put) */
            cn[2] = "PUT";
            cv[2] = PL_FX_NAME[pl_fxsel % PL_FXN];
            cc[2] = C_AMB;
        } else {
            cn[2] = "PICK";
            cv[2] = PL_PICK_NAME[pl_pick()];
            cc[2] = pl_pick() ? C_AMB : C_GRAY;
        }
        cn[3] = "CLR / CPY";
        cv[3] = "< 5X >";
        cc[3] = C_GRAY;
        cv_rect(0, y, 240, h, sel ? C_LINE : C_BLOCK);
        cv_rect(0, y - 1, 240, 1, sel ? C_WHITE : C_AMB);
        cv_text(18 - 2 - text_w(&FONT_T, "MIX"), y + 8, &FONT_T, "MIX", sel ? C_WHITE : C_AMB);
        for (i = 0; i < 4u; i++) {       /* (2 Dec 2026, FLEXOR: "rien n'est cadré": a cell a beat, on the steps' own
                                          * columns above, framed alike; its name small on top, its value under it, both
                                          * centred) */
            int32_t cx = 18 + (int32_t)i * 53, cw = 51, vw = text_w(&FONT_XS, cv[i]);
            const felucca_font_t *vf = vw <= cw - 4 ? &FONT_XS : &FONT_T;
            uint16_t fr = sel ? C_WHITE : C_GRAY;
            vw = text_w(vf, cv[i]);
            cv_rect(cx, y + 1, cw, h - 2, fr);
            cv_rect(cx + 1, y + 2, cw - 2, h - 4, C_BLACK);
            cv_text(cx + (cw - text_w(&FONT_T, cn[i])) / 2, y + 3, &FONT_T, cn[i], C_DIM);
            cv_text(cx + (cw - vw) / 2, y + 13, vf, cv[i], sel ? C_WHITE : cc[i]);
        }
    }
    cv_oy = 0;
}
/* (5 Dec 2026, FLEXOR: "rajoute break seq en mode presets") BEGINNER's BRK SEQ: no grid, no editing. K1 (and PRESETS)
 * the built-in presets in the wheel's order, OFF at the left end (the BSQ key's switch); K2 BRK FLT and K3 DRUM FLT as
 * on PERFORM; K4 PICK. The picture: the preset's name large, its K S H L lanes drawn as they play. A preset picked while
 * playing comes in at the bar's end (poly_frame), as PRESETS in EXPERT; from OFF at once */
#define PE_N (PL_WHEEL - PL_PATS)
static uint32_t pe_pos(void)             /* (0 OFF or a BP pattern, 1.. the presets' places) */
{
    uint32_t c = pl_next < PL_WHEEL ? pl_next : set2.pl_cur % PL_WHEEL;
    if ((poly_off && pl_next >= PL_WHEEL) || c < PL_PATS)
        return 0u;
    return pl_pos(c) - PL_PATS + 1u;
}
static void pe_value(int i, char *t)
{
    t[0] = 0;
    if (i == 0) {
        if (!poly_heard())               /* (off, or an empty BP pattern: nothing played) */
            text_cat(t, "OFF");
        else
            pl_name(set2.pl_cur, t);
    } else if (i == 1)
        brk_flt_text(t);
    else if (i == 2)
        kick_flt_text(t);
    else
        text_cat(t, PL_PICK_NAME[pl_pick()]);
}
static void pe_turn(int i, int32_t d)
{
    int32_t sg = d > 0 ? 1 : -1;
    char t[16];
    if (i == 1) {
        brk_flt_turn(d);
        return;
    }
    if (i == 2) {
        kick_flt_turn(d);
        return;
    }
    if (i == 3) {
        pl_pick_put((uint32_t)clamp((int32_t)pl_pick() + sg, 0, BRK_PL_PICKS - 1));
        poly_push();
        set_dirty = 1u;
        app_say("PICK", PL_PICK_NAME[pl_pick()]);
    } else {
        int32_t p = clamp((int32_t)pe_pos() + sg, 0, (int32_t)PE_N);
        brk_status_t st;
        brk_status(&st);
        if (!p) {
            pl_next = 0xFFu;
            set2.pl_off |= 1u;
            poly_push();
            app_say("BRK SEQ", "OFF");
        } else {
            uint32_t n = pl_ord(PL_PATS + (uint32_t)p - 1u);
            pl_name(n, t);
            if (st.playing && !poly_off && n != set2.pl_cur % PL_WHEEL) {
                pl_next = (uint8_t)n;    /* (at the bar's end, poly_frame) */
                app_say("PRESET NEXT", t);
            } else {
                pl_next = 0xFFu;
                set2.pl_off &= (uint8_t)~1u;
                set2.pl_cur = (uint8_t)n;
                pl_assign();
                poly_push();
                app_say("BRK SEQ PRESET", t);
            }
        }
        set_dirty = 1u;
    }
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void draw_pe(void)                /* (y 64..205: the name, its place, the lanes as they play) */
{
    const uint16_t LC[4] = {DR_COL[0], DR_COL[1], DR_COL[2], RGB(120, 220, 110)};
    static const char *const LT[4] = {"K", "S", "H", "L"};
    brk_status_t st;
    char nm[24], u[24];
    int32_t y, top;
    brk_status(&st);
    nm[0] = 0;
    if (!poly_heard())
        text_cat(nm, "OFF");
    else
        pl_name(set2.pl_cur, nm);
    for (top = 64; top < 206; top += 48) {
        uint32_t n = top + 48 > 206 ? (uint32_t)(206 - top) : 48u, l, s;
        cv_begin(240, n, C_BLACK);
        cv_oy = -top;
        cv_text(6, 68, &FONT_XS, "BRK SEQ PRESET", C_AMB);
        u[0] = 0;
        if (pe_pos()) {
            int_text((int32_t)pe_pos(), u);
            text_cat(u, " / ");
            {
                char *e = u;
                while (*e)
                    e++;
                int_text((int32_t)PE_N, e);
            }
        }
        cv_text(234 - text_w(&FONT_XS, u), 68, &FONT_XS, u, C_GRAY);
        if (text2_w(&FONT_B, nm) <= 228)
            cv_text2((240 - text2_w(&FONT_B, nm)) / 2, 82, &FONT_B, nm, !poly_heard() ? C_DIM : C_WHITE);
        else
            cv_text((240 - text_w(&FONT_B, nm)) / 2, 90, &FONT_B, nm, !poly_heard() ? C_DIM : C_WHITE);
        if (pl_next < PL_WHEEL) {
            u[0] = 0;
            text_cat(u, "NEXT ");
            pl_name(pl_next, u + 5);
            cv_text((240 - text_w(&FONT_XS, u)) / 2, 118, &FONT_XS, u, C_AMB);
        }
        for (l = 0; l < 4u; l++) {       /* (the lanes, 32 steps at a time: the window the step playing is in) */
            int32_t now = poly_off ? -1 : pl_step_now(&st, l), w0 = now >= 0 ? now / 32 * 32 : 0;
            uint32_t ln = pl_n(l);
            y = 132 + (int32_t)l * 15;
            cv_text(2, y + 2, &FONT_XS, LT[l], poly_off ? C_DIM : LC[l]);
            for (s = 0; s < 32u; s++) {
                uint32_t k = (uint32_t)w0 + s;
                int32_t x = 12 + (int32_t)s * 7;
                int on = k < ln && pl_get(l, k);
                uint16_t c = k >= ln ? C_BLACK : on ? (poly_off ? C_DIM : LC[l]) : C_BLOCK;
                if ((int32_t)k == now)
                    c = C_WHITE;
                cv_rect(x, y + (s % 4u ? 2 : 0), 6, s % 4u ? 9 : 13, c);
            }
        }
        cv_text(6, 194, &FONT_XS, "K1 / PRESETS: PICK A PRESET", C_GRAY);
        cv_oy = 0;
        cv_blit(0, (uint32_t)top);
    }
}
static void draw_poly(void)
{
    brk_status_t st;
    brk_status(&st);
    int32_t y;
    if (NOVICE) {
        draw_pe();
        return;
    }
    for (y = 64; y < 206; y += 48) {     /* (64..111, 112..159, 160..205: the cards from 206) */
        uint32_t n = y + 48 > 206 ? (uint32_t)(206 - y) : 48u;
        cv_begin(240, n, C_BLACK);
        poly_strip(&st, y);
        cv_blit(0, (uint32_t)y);
    }
}
static void chaos_value(int i, char *t)
{
    if (ui.chpg == 3u) {
        poly_value(i, t);
        return;
    }
    t[0] = 0;
    if (ui.chpg == 2u) {
        uint32_t v = i < 2 && set2.bc[i + 1] <= BC_MAX[i + 1] ? set2.bc[i + 1] : 0u;
        if (i < 2)
            text_cat(t, i == 0 ? BC_MOVE_NAME[v] : BC_EVERY_NAME[v]);
        else
            text_cat(t, i == 2 ? BC_LEN_NAME[bc_lw(2)] : BC_WH_NAME[bc_lw(3)]);
        return;
    }
    if (ui.chpg) {
        uint32_t v = set2.ch[i & 3] > CH2_MAX[i & 3] ? 0u : set2.ch[i & 3];
        text_cat(t, i == 0 ? CH_EVOLVE[v] : i == 1 ? CH_TARGET[v] : i == 2 ? CH_WHERE[v] : CH_COLOR[v]);
        return;
    }
    if (i == 1) {
        if (!kx2.chaos[1])
            text_cat(t, "OFF");
        else {
            char *e = t;
            if (CH_SHIFT)
                text_cat(t, "SHIFT ");
            while (*e)
                e++;
            int_text(kx2.chaos[1], e);
        }
    } else if ((i == 0 || i == 2) && !kx2.chaos[i])
        text_cat(t, "OFF");
    else
        int_text(kx2.chaos[i & 3], t);
}
static void chaos_on(void)               /* (a knob turned here: CHAOS heard again, the CHS key's switch on) */
{
    if (kx2.ch_tag != CH_TAG)
        memset(kx2.chaos, 0, sizeof kx2.chaos);
    kx2.ch_tag = CH_TAG;
    kx2.ch_sw = CH_SW;
}
static void chaos_turn(int i, int32_t d);
static void ch_off_t(uint32_t c, int i, int32_t d) { (void)c; chaos_turn(i, d); }
static void ch_off_v(uint32_t c, int i, char *t) { (void)c; chaos_value(i, t); }
static void chaos_turn(int i, int32_t d)
{
    if (ui.chpg == 3u) {
        poly_turn(i, d);
        return;
    }
    if (ui.chpg == 0u && (i == 0 || i == 2) && off_turn(300u, 0u, i, d, ch_off_t, ch_off_v))
        return;                          /* (4 Dec 2026: CHAOS, ROLLS back from OFF, their value) */
    static const char *const CN[4] = {"CHAOS", "MATH", "ROLLS", "SEED"};
    char t[16];
    if (ui.chpg == 2u) {                 /* (BRKCORE) */
        uint32_t b = (uint32_t)i + 1u;   /* (K1 MOVE, K2 EVERY, K3 LENGTH, K4 WHERE) */
        if (i > 3 || i < 0)
            return;
        if (i >= 2) {
            uint32_t sh = i == 2 ? 2u : 4u;
            int32_t q = clamp((int32_t)bc_lw(i) + (d > 0 ? 1 : -1), 0, i == 2 ? 3 : 2);
            set2.bc[3] = (uint8_t)((set2.bc[3] & ~(3u << sh)) | (uint32_t)q << sh);
        } else if (b == 2u) {                   /* (EVERY: OFF, BY KEY, 1 BAR .. RANDOM) */
            int32_t q = (int32_t)bc_ev_pos(set2.bc[2] <= BC_MAX[2] ? set2.bc[2] : 0u) + (d > 0 ? 1 : -1);
            q = clamp(q, 0, 7);
            set2.bc[2] = (uint8_t)(q ? q - 1 : (int32_t)BC_EV_OFF);
        } else
            set2.bc[b] = (uint8_t)clamp((int32_t)(set2.bc[b] <= BC_MAX[b] ? set2.bc[b] : 0u) + (d > 0 ? 1 : -1), 0, BC_MAX[b]);
        chaos_push();
        set_dirty = 1u;
        chaos_value(i, t);
        app_say(BC_NAME[i], t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    chaos_on();
    if (ui.chpg)
        set2.ch[i & 3] = (uint8_t)clamp((int32_t)(set2.ch[i & 3] > CH2_MAX[i & 3] ? 0u : set2.ch[i & 3]) + (d > 0 ? 1 : -1), 0,
                                        CH2_MAX[i & 3]);
    else if (i == 1) {
        uint32_t m = (uint32_t)clamp((int32_t)chaos_math_idx() + (d > 0 ? 1 : -1), 0, 8);
        kx2.chaos[1] = CH_MATH[m];
        set2.ch[4] = (uint8_t)(m >= 6u ? set2.ch[4] | 2u : set2.ch[4] & ~2u);
    } else if (i == 3)
        kx2.chaos[3] = (uint8_t)clamp((int32_t)kx2.chaos[3] + d, 0, 99);
    else
        kx2.chaos[i] = (uint8_t)clamp((int32_t)kx2.chaos[i] + d * 2, 0, 100);
    chaos_push();
    set_dirty = 1u;
    chaos_value(i, t);
    app_say(ui.chpg ? CH2_NAME[i & 3] : CN[i & 3], t);   /* (chpg 1: CHAOS+; BRKCORE returned above) */
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void chaos_style(uint32_t n)      /* (a style: both parts' settings at once) */
{
    const uint8_t *c = CH_STYLE[n % CH_STYLES];
    chaos_on();
    memcpy(kx2.chaos, c, 4u);
    memcpy(set2.ch, c + 4, 4u);
    set2.ch[4] = (uint8_t)((set2.ch[4] & ~2u) | (c[8] ? 2u : 0u));
    set2.ch[5] = (uint8_t)(n % CH_STYLES + 1u);
    chaos_push();
    set_dirty = 1u;
    app_say("CHAOS STYLE", CH_STYLE_NAME[n % CH_STYLES]);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void undo_mark(uint32_t what);
static uint8_t ch_prn;                   /* (PRINT's five detents: how many so far, and the last one's time) */
static uint32_t ch_prt;
static void chaos_print(void)            /* (CHAOS+'s PRINT: this loop's chaos into the pattern's break steps: each
                                          * step a slice starts on, its slice, reverse, ratchet (4 at most) and pitch; CUT
                                          * isn't kept by the patterns) */
{
    uint32_t k;
    undo_mark(1u);                       /* (UNDO_RANDOM: SEL + SAVE takes it back) */
    for (k = 0; k < PAT_STEPS; k++) {
        brk_step_t s;
        brk_step_get(k, &s);
        brk_chaos_peek(k, &s);
        brk_step_set(k, &s);
    }
    pat_read_back();
    kx2.ch_sw = (uint8_t)(CH_SW | 1u);   /* (CHAOS off: the pattern plays it as written; CHS or a knob: on again) */
    chaos_push();
    set_dirty = 1u;
    app_say("CHAOS", "PRINTED: SEL + SAVE UNDOES");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void chaos_preset_turn(int32_t d) /* PRESETS on the page: CHAOS the styles; CHAOS+ PRINT */
{
    uint32_t now = plat_ms();
    if (ui.chpg == 3u) {
        if (NOVICE)
            pe_turn(0, d);               /* (BEGINNER: the presets alone) */
        else
            poly_preset_turn(d);
        return;
    }
    if (!ui.chpg) {
        uint32_t n = set2.ch[5] && set2.ch[5] <= CH_STYLES ? set2.ch[5] - 1u : (d > 0 ? CH_STYLES - 1u : 0u);
        chaos_style((n + (d > 0 ? 1u : CH_STYLES - 1u)) % CH_STYLES);
        return;
    }
    if (ui.chpg == 2u) {                 /* (SHRED: its schemes are POLY's presets now; 4 Dec 2026, FLEXOR: PRESETS the
                                          * MOVE, as K1) */
        chaos_turn(0, d);
        return;
    }
    ch_prn = (uint8_t)(d < 0 || now - ch_prt >= 2000u ? 0u : ch_prn);
    ch_prt = now;
    if (d > 0 && ++ch_prn >= 5u) {
        ch_prn = 0u;
        chaos_print();
    } else
        app_say("PRINT", d > 0 ? "TURN 5X >" : "");
    ui.redraw |= RG_BLOCKS;
}
/* the four as cards, then the break's slices with what the Slice Map heard in each (K kick, S snare, H hat, P perc) */
static void draw_chaos(void)
{
    const brk_break_t *b = brk_get_break();
    static const char *const N[4] = {"CHAOS", "MATH", "ROLLS", "SEED"};
    uint32_t i, n;
    char t[40];                          /* (3 Dec 2026: 16 overflowed, "PRESETS: BREAKCORE", found by ASan) */
    int on = (kx2.chaos[0] || kx2.chaos[1] || kx2.chaos[2]) && !chaos_off;
    if (ui.chpg == 3u) {
        draw_poly();
        return;
    }
    cv_begin(240, 52, C_BLACK);
    for (i = 0; i < 4u; i++) {
        int32_t x = 2 + (int32_t)i * 60;
        int lit = ui.chpg == 2u ? (i < 2u ? set2.bc[i + 1u] != 0u : bc_lw((int)i) != 0u) : ui.chpg ? set2.ch[i] != 0u : i == 3u ? on : kx2.chaos[i] != 0u;
        cv_rect(x, 0, 56, 50, C_BLOCK);
        cv_text(x + 4, 3, &FONT_XS, ui.chpg == 2u ? BC_NAME[i] : ui.chpg ? CH2_NAME[i] : N[i], C_GRAY);
        chaos_value((int)i, t);
        text_in(x, 24, 56, 26, t, !ui.chpg && i == 3u ? (on ? C_WHITE : C_DIM) : lit ? C_HI : C_DIM, 1, 0);   /* (15 Dec
                                          * 2026: centred in its card, never past it) */
    }
    cv_blit(0, 88);
    cv_begin(240, 52, C_BLACK);
    n = b ? (b->nslices < BRK_MAX_SLICES ? b->nslices : BRK_MAX_SLICES) : 0u;
    for (i = 0; i < n; i++) {
        uint32_t r = b->roles[i];
        int32_t x0 = 2 + (int32_t)(i * 236u / n), x1 = 2 + (int32_t)((i + 1u) * 236u / n) - 2;
        const char *l = r & 1u << BRK_ROLE_KICK ? "K" : r & 1u << BRK_ROLE_SNARE ? "S" : r & 1u << BRK_ROLE_HAT ? "H" :
                        r & 1u << BRK_ROLE_PERC ? "P" : "";
        uint16_t c = r & 1u << BRK_ROLE_KICK ? C_WHITE : r & 1u << BRK_ROLE_SNARE ? C_AMB : r ? C_GRAY : C_BLOCK;
        cv_rect(x0, 1, x1 - x0, 15, r ? C_BLOCK : C_BLACK);
        cv_rect(x0, 14, x1 - x0, 2, c);
        if (l[0] && x1 - x0 >= 6)
            text_in(x0, 1, x1 - x0, 13, l, c, 1, 0);   /* (15 Dec 2026: clear of its bar) */
    }
    if (ui.chpg == 2u) {                 /* (BRKCORE: how the move comes; the schemes POLY's) */
        cv_text(6, 24, &FONT_XS, set2.bc[1] ? (set2.bc[2] == BC_EV_OFF ? "OFF: THE SHR KEY, ITS KNOBS ALONE" :
                set2.bc[2] ? "THE MOVE COMES BY ITSELF" : "THE SHR BLACK KEY FIRES THE MOVE") : "K1: A MOVE, K3 ITS LENGTH, K4 WHERE", set2.bc[1] || brk_bcore_moving() ?
                C_AMB : C_DIM);
        cv_text(6, 36, &FONT_XS, "THE SCHEMES: SEQ > BRK SEQ, PRESETS", C_DIM);
    } else if (ui.chpg) {
        t[0] = 0;
        if (ch_prn) {
            int_text(5 - (int32_t)ch_prn, t);
            text_cat(t, " MORE >: PRINT");
        }
        cv_text(6, 24, &FONT_XS, chaos_off ? "OFF BY THE CHS KEY: A KNOB, ON" : "WHO, WHERE, HOW IT CHANGES",
                chaos_off ? C_DIM : C_AMB);
        cv_text(6, 36, &FONT_XS, ch_prn ? t : "PRESETS 5X >: PRINT INTO THE PATTERN", ch_prn ? C_HI : C_DIM);
    } else {
        t[0] = 0;
        text_cat(t, "PRESETS: ");
        text_cat(t, set2.ch[5] && set2.ch[5] <= CH_STYLES ? CH_STYLE_NAME[set2.ch[5] - 1u] : "A STYLE");
        cv_text(6, 24, &FONT_XS, on ? "SCRAMBLED BY ROLE, SAME EVERY LOOP" : chaos_off ? "OFF BY THE CHS KEY: A KNOB, ON" :
                "K1: EACH HIT SWAPPED FOR ITS ROLE", on ? C_AMB : C_DIM);
        cv_text(6, 36, &FONT_XS, t, C_DIM);
    }
    cv_blit(0, 140);
}
static void draw_hset(void)
{
    uint32_t i;
    char t[48], v[16];
    cv_begin(240, 52, C_BLACK);          /* the four, as cards: the name, the value large (K1-K4 left to right) */
    for (i = 0; i < 4u; i++) {
        int32_t x = 2 + (int32_t)i * 60;
        cv_rect(x, 0, 56, 50, C_BLOCK);
        {                                /* (the name a word a line: the card's width) */
            const char *n = HSET_NAME[i];
            uint32_t j = 0u;
            while (n[j] && n[j] != ' ')
                j++;
            t[0] = 0;
            text_cat(t, n);
            t[j] = 0;
            cv_text(x + 4, 3, &FONT_XS, t, C_GRAY);
            if (n[j])
                cv_text(x + 4, 13, &FONT_XS, n + j + 1, C_GRAY);
        }
        hset_value((int)i, t);
        text_in(x, 24, 56, 26, t, C_HI, 1, 0);   /* (15 Dec 2026: centred in its card) */
    }
    cv_blit(0, 88);
    cv_begin(240, 52, C_BLACK);          /* what they do */
    t[0] = 0;
    text_cat(t, set.bkeys.bk[BK_BHALF] & 1u ? "THE BREAK AT HALF: " : bt_mode() == 3u ? "THE BREAK AT DOUBLE: "
                : "THE BREAK AT THE TEMPO: ");
    tenths_text((int32_t)set.tempo_x10 * (bt_mode() == 3u ? 2 : 1) / ((set.bkeys.bk[BK_BHALF] & 1u) ? 2 : 1), v);
    text_cat(t, v);
    text_cat(t, " BPM");
    {                                    /* (0.9.70, FLEXOR: PRESETS, the strip's style) */
        char sv[32] = "PRESETS: THE STRIP ";
        text_cat(sv, SS_NAME[strip_style()]);
        cv_text(6, 2, &FONT_XS, sv, C_HI);
    }
    {                                    /* (19 Dec 2026, FLEXOR: HOME › KICKS's view, the scrolling wave; BRK SEQ's 16 /
                                          * 32, 6 Dec 2026, its ALGORITHM's before, SEL + ALGORITHM's) */
        char sv[40] = "ALGORITHM: KICKS VIEW ";
        text_cat(sv, KKV_NAME[kkv_view()]);
        cv_text(6, 14, &FONT_XS, sv, C_HI);
        sv[0] = 0;
        text_cat(sv, "SEL + ALGORITHM: BRK SEQ ");
        text_cat(sv, pl_v16() ? "16 STEPS" : "32 STEPS");
        cv_text(6, 26, &FONT_XS, sv, C_HI);
    }
    cv_text(6, 38, &FONT_XS, t, C_DIM);
    cv_blit(0, 140);
}
