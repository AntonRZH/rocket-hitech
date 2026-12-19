/* SPDX-License-Identifier: MPL-2.0 */
/* LOAF BREAKER: ENV, where TAP TEMPO was: TRACKS (the patterns in an order, their loops, DROPs between them), PLAY
 * (a track from its start, or from an item: back to HOME as it starts) and DROP (the build's bars, the pattern after
 * the drop, the drop's break and crash). ENV again: the next part. The track plays from the main loop: as a pattern
 * comes into the last bar of its last loop, the next item is asked for (a pattern: in at the loop's end, pat_next; a
 * DROP: the build from the next bar, then the drop into the pattern after it). (Part of app.c's unity: included
 * there in order.) */

static void page_say(void);
static void break_ask(uint32_t i);      /* (main.c) */
#define NTPART 10u
static const char *const TPART[NTPART] = {"TRACKS", "PLAY", "DROP", "KNOB", "BUILD", "RESET", "BUILD BRK", "DROP BANK",
                                          "CHAIN", "BRK CHAIN"};
#if LB_CUSTOM                            /* (14 Dec 2026, FLEXOR's CUSTOM: TRACKS and PLAY out, the chains kept) */
#define NTORD 6u
static const uint8_t TORDER[NTORD] = {2u, 4u, 6u, 7u, 8u, 9u};
#else
#define NTORD 8u
static const uint8_t TORDER[NTORD] = {0u, 1u, 2u, 4u, 6u, 7u, 8u, 9u};   /* (8 Dec 2026, FLEXOR: CHAIN, BRK CHAIN last) */   /* (0.9.58, FLEXOR: DROPS, DROP 1-8, last) */   /* (0.9.50, FLEXOR: BREAK after BUILD, the break in the build) */
#endif
static const char *const BROLL_NAME[2] = {"STILL", "ROLL"};
static const char *const BFROM_NAME[3] = {"BUILD START", "HALF WAY", "LAST QUARTER"};   /* (ENV's parts in order: BUILD after DROP; LOAF BREAKER TEST:
                                          * KNOB out (EDIT KICK's KNOBS has it all), RESET on GLO, its sixth part) */
#define NGPART 8u                        /* (GLO's parts' code: MIDI, PITCH (SOUNDS' BREAK), SETUP, EFFECTS, FX SET,
                                          * RESET; SYSTEM shows GLO_ORD's) */
#define RST_ON (ui.page == PG_GLOBAL && ui.gpage == 5u)   /* (GLO RESET: drawn and turned by ENV's code here) */
/* RESET (ENV's last part): K1 what (a list: more to come), K4 turned right twice within 3 s: back to the start */
enum { RST_DROP, RST_BUILD, RST_KNOB, RST_KICK, RST_KTONE, RST_KICKS, RST_DRUMS, RST_MIX, RST_FX, RST_STEPS, RST_PADS,
       RST_ARP, RST_KEYS, RST_WLEN, RST_SPLITS, RST_BPAT, RST_SELK, RST_TRACK, RST_SCREEN, RST_WIPE, RST_ALL, NRST };   /* (0.9.52, FLEXOR: PADS BLACK
                                          * KEYS, KEYS WHITE KEYS; ARP and SEL KEYS their own) */   /* (RST_WIPE: 0.263, FLEXOR; EVERYTHING last) */   /* (LOAF BREAKER: ALL, RESET ALL, was the PITCH part's K4) */
static const char *const RST_NAME[NRST] = {"DROP", "BUILD", "KNOB", "KICK", "KICK TONE", "ALL KICKS", "DRUMS", "MIX",
                                           "FX CHAIN", "STEPS", "BLACK KEYS", "ARP", "WHITE KEYS", "WHITE LENGTH",
                                           "SPLITS", "BREAK PATTERNS", "SEL KEYS", "TRACK", "SCREEN", "WIPE MEMORY", "EVERYTHING"};
static const char *const RST_WHAT[NRST] = {"BUILD 4 BARS, NEXT PATTERN, SAME BREAK, CRASH 100%",
                                          "SNARE ROLL, HIGH-PASS, RISER 100%, NO GAP, THE BREAK STILL, THE GAP KEEPS NOTHING",
                                          "THIS KICK'S: K1 DRIVE, K2 SCREAM, K3 D+ SCREECH, K4 DISTO",
                                          "THE KICK SELECTED (ITS MEMORY): ROTTERDAM, SYNTH, BASS, C SUB, MORPH AT 0, VOLUME KEPT",
                                          "THE KICK'S EQ FLAT, ITS TWO FX SLOTS EMPTY",
                                          "KICK 1-20 AS THEY CAME (909 .. SPINE), SYNTH AT 0, THEIR KNOBS AS THEY START",
#if LB_CUT_DRUMS                         /* (the CUSTOM: not in its list, reset_pick) */
                                          "",
#else
                                          "SNARE, HAT, CLAP: THE MEMORY PLAYING AS IT CAME",
#endif
                                          "THE MIXER: LEVELS, FX FADER, SWING, COMP AND DUCK OFF, MAX OUT -3 DB",
                                          "THE FOUR SLOTS AS THEY CAME, EACH EFFECT'S MEMORY FORGOTTEN",
                                          "THIS PATTERN'S DRUM STEPS: 1 HIT, ALWAYS, ON TIME",
                                          "ROLLS, THRU, FILTER, GATE, VINYL, THEIR LATCHES (KIL AND X2 TOO); THE LAYOUT KEPT",
                                          "THE 16 EFFECTS: AMOUNT, THRU, RATE, SWEEP, LATCH OFF; EACH ARP KEY ONE EFFECT",
                                          "EACH: ONE SLICE, PITCH 0, LOOP, NO DECAY, ITS SLICE EFFECT OFF",
                                          "THIS BREAK'S 16 WHITE KEYS: ONE SLICE EACH (PITCH, MODE, DECAY KEPT)",
                                          "EVERY BREAK'S SPLIT OFF (ITS BREAK B AND BARS KEPT)",
                                          "BRK SEQ: BP1-BP16 EMPTY, 32 STEPS (ITS PRESETS AND SCHEMES KEPT)",
                                          "SEL + A BLACK KEY OR REC: ITS OWN",
#if LB_CUSTOM
                                          "",
#else
                                          "THIS TRACK: FROM ITEM 1, EVERY ITEM'S BREAK SAME",
#endif
                                          "SKIN RED, SCREEN FX OFF AND 50%, WAVE ZOOM 1 BAR, DRUM ZOOM AUTO, LIGHTS",
                                          "ALL LOAF BREAKER SAVES ERASED, FOR ANOTHER FIRMWARE: INSTALL IT NEXT",
                                          "EVERYTHING AS IT CAME, ALL 64 PATTERNS, SAVED AT ONCE: 15 TURNS"};
/* LOAF BREAKER (0.263, FLEXOR): WIPE MEMORY, before installing another firmware: every sector LOAF BREAKER saves in
 * (its objects: 0xB6000..0xDBFFF, 0xDE000..0xDFFFF; the panel's calibration, 0xDC000, every fm1-base firmware's, kept)
 * erased, one a frame (wipe_step, main.c), the settings left unreadable (a first start's, if it comes back); then no
 * more saving until the FM-1 restarts. The next firmware finds that memory blank */
#define WIPE_LO 0xB6000u
#define WIPE_HI 0xE0000u
static uint32_t wipe_at;                 /* (the next sector; 0 idle) */
static void wipe_start(void)
{
    if (playing_now())
        transport(0, 0);                 /* (stopped first: an erase stops the sound) */
    wipe_at = WIPE_LO;
    set_dirty = 0u;
}
static void wipe_step(void)              /* (main.c, each frame: a sector) */
{
    if (!wipe_at)
        return;
    if (wipe_at == 0xDC000u)
        wipe_at = 0xDE000u;              /* (the panel's pair kept) */
    if (wipe_at < WIPE_HI) {
        char t[20] = "", n[8];
        plat_data_erase(wipe_at);
        int_text((int32_t)((wipe_at - WIPE_LO) / 0x1000u + 1u), n);
        text_cat(t, n);
        text_cat(t, " / 40");
        app_say("WIPING", t);
        wipe_at += 0x1000u;
        return;
    }
    {
        uint32_t z = 0u;                 /* (the settings: too short to read, a first start's next time) */
        plat_store_save(OBJ_SETTINGS, &z, sizeof z);
    }
    wipe_at = 0u;
    wiped = 1u;
    app_say("MEMORY WIPED", "INSTALL THE OTHER FIRMWARE");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
#define RST_TURNS 5u                     /* LOAF BREAKER: the clicks that reset (K2, K3 or K4), each within 2 s of the last */
#define RST_COOL 3000u                   /* LOAF BREAKER: after a reset, the RESET page's knobs at rest this long */
static int rst_cool(void) { return ui.rst_done && plat_ms() - ui.rst_done < RST_COOL; }
static int rst_live(void)
{
    return ui.rst_n && ui.rst_arm && plat_ms() - ui.rst_arm < 2000u;
}
#define RST_ASK_MS 5000u                 /* (LOAF BREAKER, 0.239: the clicks done, GLO pressed within this: the reset) */
static int rst_asking(void) { return ui.rst_ask && plat_ms() - ui.rst_ask < RST_ASK_MS; }
static void reset_pick(int32_t d)        /* RESET: the part (K4, 0.239; K1 or ALGORITHM before); the clicks start again */
{
    if (rst_cool())                      /* (LOAF BREAKER: just reset: nothing for 3 s) */
        return;
    ui.rst_sel = (uint8_t)clamp((int32_t)ui.rst_sel + (d > 0 ? 1 : -1), 0, NRST - 1);
    if (LB_CUSTOM && (ui.rst_sel == RST_TRACK || (LB_CUT_DRUMS && ui.rst_sel == RST_DRUMS)))
        ui.rst_sel = (uint8_t)(ui.rst_sel + (d > 0 ? 1 : -1));   /* (19 Dec 2026: the CUSTOM, no TRACKS, no drums: their
                                          * parts passed over) */
    ui.rst_arm = 0u;
    ui.rst_n = 0u;
    ui.rst_ask = 0u;
    app_say("RESET", RST_NAME[ui.rst_sel % NRST]);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void reset_do(uint32_t w);
static int rst_confirm(void)             /* (LOAF BREAKER, 0.239: GLO on RESET after the five clicks: the reset; 1 done) */
{
    if (!RST_ON || !rst_asking())
        return 0;
    ui.rst_ask = 0u;
    ui.rst_done = plat_ms() | 1u;
    if (ui.rst_sel % NRST == RST_ALL) {  /* (RESET ALL: its own screen says so) */
        reset_all();
        return 1;
    }
    if (ui.rst_sel % NRST == RST_WIPE) { /* (0.263: WIPE MEMORY, a sector a frame) */
        wipe_start();
        ui.redraw |= RG_BLOCKS;          /* (DONE: main.c no longer redraws RESET every frame; its foot as before, at the
                                          * wipe's end) */
        return 1;
    }
    reset_do(ui.rst_sel % NRST);
    app_say(RST_NAME[ui.rst_sel % NRST], "RESET: DONE");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
    return 1;
}
static void reset_do(uint32_t w)
{
    if (w == RST_DROP) {
        set.drop_bars = 3u;
        set.drop_after = 0u;
        set.drop_brk = 0u;
        set.drop_crash = 100u;
        set.drop_kick = 0u;
        set.drop_accel = 0u;             /* (AFTER DROP KICK SAME; TEMPO RISE's byte) */
    } else if (w == RST_BUILD) {
        set.drop_style = DS_SNARE;
        set.drop_sweep = 0u;
        set.drop_riser = 50u;
        set.drop_gap = 0u;
        set.bkeys.bk[BK_BROLL] = 0xE0u;  /* (0.9.50: the break STILL) */
        steps.dm[drop_sel()][11] = 0u;   /* (0.9.58: its GAP keeping nothing) */
    } else if (w == RST_KNOB) {          /* KNOB: the knobs' functions */
        set.selk_asg = set.selk_asg2 = 0u;
        memset(set2.skx, 0, 4u);
        set.selk_hi &= 112u;             /* (the knobs alone: TER's, DRV's and SUB's state kept) */
    } else if (w == RST_KTONE) {           /* KICK TONE: its EQ flat, its FX slots empty, their memory forgotten */
        uint32_t k;
        for (k = 0; k < 8u; k++)
            set.keq[k] = 0.5f;
        for (k = 0; k < BRK_KFX_SLOTS; k++) {
            brk_fx_slot_defaults(&set.kfx[k], FXT_EMPTY);
            set.kfx[k].on = 0u;
            brk_fxx_defaults(&set.kfxx[k], FXT_EMPTY);
            brk_mbc_defaults(&set.kmbc[k]);
        }
        pats.kfm_ok = 0u;
    } else if (w == RST_KICKS) {         /* ALL KICKS: KICK 1-10 as they came, the one selected with them */
        float vol = set.kick.volume;
        uint32_t k, j;
        for (k = 0; k < KICK_MEMS; k++) {
            kick_preset(kmem_at(k), kmem_pre(k));
            (*kmem_at(k)).volume = vol;
            for (j = 0; j < KS_N; j++)
                ksmem_at(k)[j] = 0;
        }
        set.kick = (*kmem_at(set.kslot % KICK_MEMS));
        for (j = 0; j < KS_N; j++)
            set.ksyn[j] = 0;
        set.selk_asg = set.selk_asg2 = set.selk_hi = set.csub = set.kmorph = set.kmorph_to = 0u;   /* (their knobs as they start) */
        memset(set2.skx, 0, 4u);
        set.kbass[0] = set.kbass[1] = 0u;
        set.kbass[2] = set.kbass[3] = 50u;
        kx_all();
        klab_defaults();                 /* (LOAF BREAKER: their KICK LAB off) */
        kx2_defaults();                  /* (0.9.45: their TOK and TAIL GATE off) */
        kmem_extras();                   /* (0.9.33: KICK 7 TERROR, KICK 8 SPINE, whole; the one selected's EQ too) */
        kfx_get(set.kslot);
        changed_fx();
    } else if (w == RST_DRUMS) {         /* DRUMS: each drum's memory playing as it came (its preset) */
        uint32_t v;
        for (v = 0; v < PV_STAB; v++) {  /* (0.9.57: not the STAB's empty place, whose memory is the drums' extras) */
            uint32_t m = *perc_slot(v) % PERC_MEMS;
            perc_preset(perc_mem(v, m), v, (m + PERC_DEF[v]) % PERC_PRESETS);   /* (0.9.97: memory 1 the 909) */
            *perc_voice(v) = *perc_mem(v, m);
            memset(perc_xm(v, m), 0, PX_N);   /* (0.9.97: its extras off too, its PRESET named: as it came) */
            perc_xm(v, m)[PX_PRE] = (uint8_t)((m + PERC_DEF[v]) % PERC_PRESETS);
            memset(lab_of(v, m), 0, PL_N);   /* (its LAB off: the SNARE's, the HAT's, the CLAP's) */
        }
    } else if (w == RST_MIX) {           /* MIX: the MIXER's four parts as they start */
        brk_fx_t f;
        perc_t d;
        brk_fx_defaults(&f);
        perc_defaults(&d);
        set.brk_level = 100u;
        set.kick.volume = 0.8f;
        set.perc.volume = d.volume;
        set.fx.wet = f.wet;
        set.swing = 50u;
        set.drums_chain = 0u;            /* (0.9.2: AROUND, FLEXOR) */
        set.comp = set.duck = set.duck_what = set.max_out = 0u;
        set2.ptest[5] = 0u;              /* (D SPARE OFF) */
        set.comp_ratio = 3u;
        set.comp_att = 59u;
        set.comp_rel = 55u;
        set.duck_att = 19u;
        set.duck_rel = 36u;
    } else if (w == RST_FX) {            /* FX CHAIN: its slots as they came (the MIXER's FX level kept) */
        float wet = set.fx.wet;
        uint32_t k;
        brk_fx_defaults(&set.fx);
        set.fx.wet = wet;
        for (k = 0; k < BRK_FX_SLOTS; k++) {
            brk_mbc_defaults(&set.mbc[k]);
            brk_fxx_defaults(&set.fxx[k], set.fx.slot[k].type);
        }
        pats.mem.fx_ok = 0u;
    } else if (w == RST_STEPS) {         /* STEPS: this pattern's drum steps plain (the steps themselves kept) */
        uint32_t k;
        for (k = 0; k < STEPB_N; k++)
            steps.b[set.pattern % NPAT][k] = 0u;
        for (k = 0; k < NDRUMS; k++)
            pats.hits[set.pattern % NPAT][k] = 0u;
    } else if (w == RST_PADS) {          /* BLACK KEYS: their settings as they came (their layout kept; 0.9.52: the ARP
                                          * and the SEL layer their own) */
        brk_padset_defaults(&set.pads);
        set.half_mt_off = 0u;
        set.vinyl = 0u;                  /* (VINYL BREAK's THRU BOTH) */
        bk_lat_put(0u);                  /* (REVERSE, FREEZE, GATE, RANDOM, VINYL BREAK: held, no LATCH) */
        set.bkeys.bk[BK_FTHRU] = 0xC0u;  /* (FILTER: THRU BREAK) */
        kx2.rsv[KB_RSV] = kx2.rsv[KB_RSV + 1u] = 0u;   /* (0.9.58: KILL BREAK: FADE 1/4, no LATCH, REVERB 60 %) */
        set.rsv6[0] = 0u;                /* (0.9.60: its ECHO 3/16) */
        kbrk_hold = 0u;
    } else if (w == RST_ARP) {           /* (0.9.52, FLEXOR) ARP: the 16 effects' amounts, each one's THRU, RATE, SWEEP,
                                          * LATCH off, every ARP key one effect again */
        uint32_t k;
        set.ovl_pad = 0u;
        set.rsv2[0] = 0u;                /* (0.9.45: every ARP key back to one effect, ovl_pad's) */
        for (k = 19u; k < 23u; k++)
            set.bkeys.bk[k] = 0u;        /* (0.9.51: every effect THRU) */
        set.bkeys.bk[BK_ARPR_TAG] = ARPR_TAG;
        arp_held = arp_lat = 0u;
        ovl_latched = 0u;
        for (k = 0; k < 16u; k++)
            set.ovl_amt[k] = k == OV_DIVE || k == OV_RISE || k == OV_CRUSH || k == OV_DIST || k == OV_BOOM ? 70u : 100u;
        set.ovl_rate = 2u;
        set.ovl_sweep = 2u | 1u << 4;
        set.ovl_latch = 0u;
        ovl_push();
    } else if (w == RST_SELK) {          /* (0.9.52, FLEXOR) SEL KEYS: SEL BLACK's, none (SEL WHITE's until 0.9.70) */
        selk_clear();
        set_dirty = 1u;
    } else if (w == RST_KEYS) {          /* WHITE KEYS: each one's loop (LENGTH, PITCH, MODE, DECAY) and slice effect as
                                          * they came */
        uint32_t k;
        for (k = 0; k < BRK_KEYS; k++) {
            brk_keyset_defaults(&set.keys[k]);
            brk_slicefx_defaults(&set.slx[k]);
        }
        wk_fill();                       /* (0.9.71: every break's, not only this one's) */
    } else if (w == RST_BPAT) {          /* (2 Dec 2026, FLEXOR: "rajoute une option reset break patterns dans le menu
                                          * reset") BREAK PATTERNS: BRK SEQ's BP1-BP16 blank (32 steps, as new; their
                                          * PICK FIRST); the presets and schemes are the firmware's, nothing to reset */
        uint32_t a;
        for (a = 0; a < PL_PATS; a++)
            pl_blank(&set2.pl[a], &set2.plx[a]);
        pl_ld_at = 0xFFu;                /* (LOAD's copy of the pattern as it was: gone) */
        poly_push();
        set_dirty = 1u;
    } else if (w == RST_SPLITS) {        /* (0.9.73, FLEXOR: "un reset split pour mettre off sur tous les splits") SPLITS:
                                          * every break's split off, its B and bars kept for K1 ON; the break playing
                                          * one break again at the next bar */
        uint32_t a, was = split_on();
        for (a = 0; a < WK_NB; a++)
            if (sp_get(a) & SP_ON)
                sp_put(a, sp_get(a) & ~SP_ON);
        if (was)
            break_ask(set.brk);
        set_dirty = 1u;
    } else if (w == RST_WLEN) {          /* (0.9.71, FLEXOR: "un RESET WHITE LENGTH") WHITE LENGTH: the break playing's
                                          * white keys one slice each again; their PITCH, MODE, DECAY and the other
                                          * breaks' keys kept */
        brk_keyset_t d;
        uint32_t k;
        brk_keyset_defaults(&d);
        for (k = 0; k < BRK_KEYS; k++) {
            set.keys[k].len = d.len;
            brk_keyset(k, &set.keys[k]);
        }
        wk_store();
    } else if (w == RST_TRACK) {         /* TRACK: this track from its first item, each item's break SAME (its items
                                          * kept) */
        uint32_t k;
        pats.trk[set.trk % NTRACKS].rsv[0] = 0u;   /* (TRK_FROM, below) */
        for (k = 0; k < TRK_ITEMS; k++)
            steps.tb[set.trk % NTRACKS][k] = steps.tk[set.trk % NTRACKS][k] = 0u;
    } else if (w == RST_SCREEN) {        /* SCREEN: the skin, the screen effects and their settings, WAVE ZOOM as they
                                          * start (GLO MORE, EFFECTS, FX SET) */
        set.skin = SKIN_NEW | SKIN_DEFAULT;   /* (LOAF BREAKER, 0.240: RED) */
        set.sfx_on = 0u;
        set2.ptest[6] = 0u;              /* (6 Dec 2026: BRK SEQ's view 32; 19 Dec 2026: KICKS's TILES) */
        set.scrfx = set.sfx_kick = set.sfx_drop = set.sfx_len = 50u;
        set.wzoom = 3u;
        set.ezoom = 0u;                  /* (LOAF BREAKER: EDIT ZOOM AUTO) */
        set.bta_codec = 0u;              /* (0.9.70: the strip RGB) */
        led_defaults();                  /* (0.9.57: SYSTEM › LIGHTS) */
        ui.redraw = RG_ALL;
    } else {                               /* LOAF BREAKER: KICK: the kick selected (KICK 1-10) as it starts: ROTTERDAM,
                                          * its TERRORs and effects with it, its SYNTH at 0, its BASS, CLEAN SUB
                                          * and MORPH off; its volume
                                          * kept; its memory with it */
        float vol = set.kick.volume;
        uint32_t j;
        kick_defaults(&set.kick);
        set.kick.volume = vol;
        for (j = 0; j < KS_N; j++)
            set.ksyn[j] = 0;
        set.kbass[0] = set.kbass[1] = 0u;
        set.kbass[2] = set.kbass[3] = 50u;
        set.csub = set.kmorph = set.kmorph_to = 0u;   /* (CLEAN SUB and MORPH off; ENV KNOB's choices: RESET KNOB) */
        set.selk_hi &= (uint8_t)~112u;   /* (its TERROR, its DRIVE and its SUB FX on again, TER, DRV, SUB) */
        (*kmem_at(set.kslot % KICK_MEMS)) = set.kick;
        for (j = 0; j < KS_N; j++)
            ksmem_at(set.kslot % KICK_MEMS)[j] = 0;
        memset(&klab.cur, 0, sizeof klab.cur);   /* (LOAF BREAKER: its KICK LAB off) */
        memset(kx2_at(set.kslot), 0, sizeof(kick_x2_t));   /* (0.9.45: its TOK and TAIL GATE off) */
        memset(kpx_at(set.kslot), 0, sizeof(kick_px_t));   /* (0.9.82: its PRE EQ and SUB SPLIT off) */
        memset(&set2.kwr[set.kslot % KICK_MEMS], 0, sizeof(kick_wr_t));   /* (2 Dec 2026: its WRECK off) */
        memset(kwv_at(set.kslot), 0, sizeof(kick_wv_t));   /* (9 Dec 2026: its WAVE off) */
        memset(&set2.kps[set.kslot % KICK_MEMS], 0, sizeof(kick_ps_t));   /* (its POST stages too) */
        (*klmem_at(set.kslot % KICK_MEMS)) = klab.cur;
    }
    changed();
}
static const char *const DS_NAME[DS_N] = {"SNARE ROLL", "KICK ROLL", "KICK+SNARE", "STUTTER", "SWEEP ONLY", "RANDOM"};
static const char *const SWEEP_NAME[4] = {"HIGH-PASS", "LOW-PASS", "NONE", "RANDOM"};
static uint32_t drop_rng = 0x2545F491u;
static uint32_t drop_rand(uint32_t n)    /* 0..n-1, by chance (the drops unlike each other) */
{
    drop_rng = drop_rng * 1664525u + 1013904223u + plat_ms();
    return (drop_rng >> 16) % n;
}
static const char *const TRK_END_NAME[3] = {"LOOP", "STOP", "HOLD"};

static track_t *trk_now(void) { return &pats.trk[set.trk % NTRACKS]; }
/* (0.9.58, FLEXOR) a track's DROP item: its drop, bits 3-6 of its byte (bits 0-2 its STUTTER, its GAP KEEPS): 0 the
 * drop selected, 1..8 DROP n; and its build's length in bars */
static uint32_t trk_dropn_of(uint32_t tr, uint32_t i) { return steps.tb[tr % NTRACKS][i % TRK_ITEMS] >> 3 & 15u; }
static uint32_t drop_bars_of(uint32_t n)   /* (n: 0 the drop selected, 1..8 DROP n) */
{
    return DROP_BARS[(n && n - 1u != drop_sel() ? steps.dm[(n - 1u) % NDROPS][0] : set.drop_bars) % 5u];
}
static uint32_t trk_dbars(const track_t *t, uint32_t i) { return drop_bars_of(trk_dropn_of((uint32_t)(t - pats.trk), i)); }
static void drop_go(uint32_t n)          /* DROP n+1 selected: the one set into its memory, the new one out of its own */
{
    n %= NDROPS;
    if (n == drop_sel())
        return;
    dm_put(steps.dm[drop_sel()]);
    steps.dsel = (uint8_t)n;
    dm_get(steps.dm[n]);
    changed();
    ui.redraw |= RG_BLOCKS | RG_FOOT | RG_HEAD;
}
#define TRK_FROM (trk_now()->rsv[0])     /* LOAF BREAKER: the track's first item (TRACKS: SEL + PLAY; PLAY's FROM), saved
                                          * with it */
static uint8_t *trk_brk(uint32_t i) { return &steps.tb[set.trk % NTRACKS][i % TRK_ITEMS]; }   /* (the item's break) */
static uint8_t *trk_kick(uint32_t i) { return &steps.tk[set.trk % NTRACKS][i % TRK_ITEMS]; }   /* (LOAF BREAKER: its
                                          * kick: 0 the one playing, n KICK n) */
static uint8_t trk_kick_due;             /* (a track's next item's kick, + 1: taken as its pattern comes in) */
static void kick_mem_go(uint32_t n);
static void trk_kick_go(uint32_t i, int now)   /* a pattern item coming: its own kick, now or as it comes in */
{
    uint32_t k = *trk_kick(i);
    trk_kick_due = 0u;
    if (!k || k > KICK_MEMS || k - 1u == set.kslot % KICK_MEMS)
        return;
    if (now)
        kick_mem_go(k - 1u);
    else
        trk_kick_due = (uint8_t)k;
}
static int trk_is_pat(const track_t *t, uint32_t i)
{
    uint32_t v = t->it[i % TRK_ITEMS];
    return v != TI_END && v != TI_DROP && v != TI_GAP;
}
static void trk_brk_go(uint32_t i)       /* a pattern item coming: its own break, if it has one (at the bar's end) */
{
    uint32_t b = *trk_brk(i);
    if (b && b <= n_breaks && b - 1u != set.brk)
        break_ask(b - 1u);
}
static uint32_t trk_len(const track_t *t)   /* its items before the END */
{
    uint32_t n = 0u;
    while (n < TRK_ITEMS && t->it[n] != TI_END)
        n++;
    return n;
}
static uint32_t trk_bars(const track_t *t)   /* how long it plays, in bars (the drops' builds counted) */
{
    uint32_t i, b = 0u, n = trk_len(t), lb = pat_len() / 16u;
    for (i = 0; i < n; i++)
        b += t->it[i] == TI_DROP ? trk_dbars(t, i) : t->it[i] == TI_GAP ? 0u : (uint32_t)t->rep[i] * lb;
    return b;
}
/* LOAF BREAKER TEST: a track playing, where it is in bars (done of total), and the bars left before its next DROP
 * (-1: none next); 0 when no track plays */
static int trk_where(const brk_status_t *st, uint32_t *done, uint32_t *total, int32_t *drop_in)
{
    const track_t *t = trk_now();
    uint32_t i, b = 0u, lb = pat_len() / 16u, pos = ui.trk_pos % TRK_ITEMS, n = trk_len(t), in, item;
    if (!ui.trk_on || !n)
        return 0;
    if (!lb)
        lb = 1u;
    for (i = 0; i < pos && i < n; i++)
        b += t->it[i] == TI_DROP ? trk_dbars(t, i) : t->it[i] == TI_GAP ? 0u : (uint32_t)t->rep[i] * lb;
    item = t->it[pos] == TI_DROP ? trk_dbars(t, pos) : (uint32_t)t->rep[pos] * lb;
    in = t->it[pos] == TI_DROP ? 0u : (uint32_t)ui.trk_loops * lb + (st->step >= 0 ? (uint32_t)st->step / 16u : 0u);
    if (in > item)
        in = item;
    *done = b + in;
    *total = trk_bars(t);
    *drop_in = -1;
    for (i = pos + 1u; i < n && t->it[i] == TI_GAP; i++)
        ;
    if (i < n && t->it[i] == TI_DROP && t->it[pos] != TI_DROP)
        *drop_in = (int32_t)(item - in);
    return 1;
}
static int trk_pat_from(const track_t *t, uint32_t i, int wrap)   /* the first pattern item at i or after (wrap: from
                                          * the start again past the END), -1 none */
{
    uint32_t n = trk_len(t), k;
    for (k = 0; k < (wrap ? 2u * TRK_ITEMS : TRK_ITEMS); k++, i++) {
        if (i >= n) {
            if (!wrap || !n)
                return -1;
            i = 0u;
        }
        if (t->it[i] != TI_DROP && t->it[i] != TI_GAP)
            return (int)i;
    }
    return -1;
}

/* the drop asked for: a build into pattern to (its drums ready for the render), or (building) the drop at the
 * next bar */
static uint8_t drop_kick_want, drop_kick_back;   /* LOAF BREAKER: the build's kick (+ 1, 0: the one playing), and the
                                          * one to come back at the drop (+ 1) */
static void drop_start_k(uint32_t to, int item);
static uint8_t b_stut;                   /* (0.9.26, FLEXOR: this build's STUTTER, a track's DROP item's K3: the break
                                          * rolled over the BUILD's style; kept in the item's break byte, a DROP's unused:
                                          * bit 0; bits 1-2 its K4, what the GAP keeps, b_gapm) */
static const char *const GAPM_NAME[4] = {"NOTHING", "BREAK", "DRUMS", "ECHOES"};
#define AKICK_TAG 0xA0u                  /* (DROP's K3 AFTER DROP KICK in set.drop_accel, TEMPO RISE's byte: the tag | 0..20) */
static uint32_t drop_akick(void)         /* (29 Nov 2026, FLEXOR: "met after drop kick sur k3 dans drop": the kick the drop
                                          * brings in, 0 SAME, n KICK n) */
{
    uint32_t v = set.drop_accel;
    return (v & 0xE0u) == AKICK_TAG && (v & 0x1Fu) <= KICK_MEMS ? v & 0x1Fu : 0u;
}
static void drop_kick_text(char *t)      /* (DROP's PRESETS: SAME, KICK n) */
{
    if (!set.drop_kick || set.drop_kick > KICK_MEMS)
        text_cat(t, "SAME");
    else {
        text_cat(t, "KICK ");
        int_text((int32_t)set.drop_kick, t + 5);
    }
}
static void drop_start(uint32_t to) { drop_start_k(to, -1); }
/* (15 Dec 2026, FLEXOR: "si je fais une chaîne de 8 patterns ... quand je lance un drop ... ça arrive forcément donc sur
 * le premier pattern ou sur le 5e pattern ... à la moitié et dans les temps"): a drop by hand while a chain plays lands
 * on one of its places every four (chain_landing: 1 and 5 of eight, 1 of four), the first such boundary its build has
 * the room for; the chain plays on from there (DROP's AFTER no matter then). BRK CHAIN's too, with 4 or 8 places */
static uint32_t chain_len16(uint32_t pi) /* (a chain place's pattern: its length in 16ths, as pat_full16; another group's:
                                          * the loop's) */
{
    uint32_t l = loop_len16(), d;
    if (pi == pat_cur())
        return pat_full16();
    if (pi / NPAT % NGRP == set.pgrp)
        for (d = DR_UI0; d < NDR_UI; d++) {   /* (as pat_full16: the CUSTOM, the kick's lane alone) */
            uint32_t b = drum_bars(&pats.p[pi % NPAT], d) * BRK_STEPS_PER_BAR;
            if (b > l)
                l = b;
        }
    return l;
}
static uint32_t chain_rows(uint8_t *rows, int32_t *at)   /* the chain playing's places with something, in order (the
                                          * patterns' chain, else BRK CHAIN's: chain_brk); at: the one playing's (-1: none) */
{
    uint32_t r, n = 0u;
    int brk = ch_run < 0;
    int32_t run = brk ? bch_run : ch_run, pos = brk ? bch_pos : ch_pos;
    *at = -1;
    if (run < 0)
        return 0u;
    for (r = 0; r < 8u; r++)
        if ((brk ? kfxm.bchn : set2.chn)[run][r]) {
            if ((int32_t)r == pos)
                *at = (int32_t)n;
            rows[n++] = (uint8_t)r;
        }
    return n;
}
#define chain_brk() (ch_run < 0 && bch_run >= 0)
/* (15 Dec 2026, FLEXOR: "quand une chaîne est sur 4 ou sur 8, un drop arrive forcément au bon moment, donc à la fin de la
 * chaîne ou tous les 4 patterns"): a drop lands every four places, 1 and 5 of eight, 1 of four */
static int chain_landing(uint32_t o, uint32_t n) { (void)n; return !(o & 3u); }
static uint32_t bch_bars_of(uint32_t c)  /* (a BRK SEQ pattern's bars, as bch_len: its longest lane) */
{
    pl_pat_t p;
    plx_t x;
    uint32_t l, b = 1u, n;
    if (c < PL_PATS) {
        p = set2.pl[c];
        x = set2.plx[c];
    } else
        pl_pre_load(&p, &x, c - PL_PATS);
    for (l = 0u; l < 5u; l++)
        if ((n = pl_steps(l < 3u ? p.len[l] : x.len[l > 3u])) > 16u && n / 16u > b)
            b = n / 16u;
    return b;
}
static int chain_land(uint32_t need, uint16_t *at)   /* need: the build's 16ths (1: none); the place it lands on (BRK
                                          * CHAIN's: 8 + it) and its first step (as play_pos), -1 no chain */
{
    brk_status_t bs;
    uint8_t rows[8];
    int32_t o;
    uint32_t n, k, b, full;
    int brk = chain_brk();
    brk_status(&bs);
    if (ui.trk_on || ch_pend >= 0 || bch_pend >= 0 || bs.bar64 < 0 || (n = chain_rows(rows, &o)) == 0u ||
        o < 0 || (brk && n != 4u && n != 8u))   /* (BRK CHAIN any length: a drop on its places with 4 or 8 only) */
        return -1;
    if (brk) {                           /* (its place's bars, in the tempo's 16ths: BREAK TIME's bar) */
        uint32_t m = bt_mode(), bar = m == 1u ? 32u : m == 3u ? 8u : 16u, len = bch_len();
        uint32_t kd = bch_bars + ((bt_bpos(bs.pat_pos) & 15u) == 15u && (uint16_t)(bs.play_pos - bch_at) <= 2u ? 0u : 1u);
        full = bar;
        b = ((uint32_t)bs.pat_pos / bar + 1u) * bar + (len > kd ? (len - kd) * bar : 0u);
    } else {
        full = pat_full16();
        b = ((uint32_t)bs.pat_pos / full + 1u) * full;   /* (the end of the one playing: its first step's distance) */
    }
    for (k = 0; k < 4u * n + 4u; k++) {
        o = (int32_t)(((uint32_t)o + 1u) % n);
        if (chain_landing((uint32_t)o, n) && b > (uint32_t)bs.pat_pos + need && !(b & 15u)) {
            *at = (uint16_t)(bs.play_pos - bs.pat_pos + b);
            return brk ? 8 + rows[o] : rows[o];
        }
        b += brk ? bch_bars_of((uint32_t)kfxm.bchn[bch_run][rows[o]] - 1u) * full
                 : chain_len16((uint32_t)set2.chn[ch_run][rows[o]] - 1u);
    }
    return -1;
}
static void drop_start_k(uint32_t to, int item)   /* item: a track's DROP item (its kick), -1 none (DROP's PRESETS) */
{
    if (!playing_now()) {
        app_say("DROP", "PLAY FIRST");
        return;
    }
    if (build_p < 0.0f && !build_wait) {
        const pat_t *p;
        uint32_t d, b;
        char t[16] = "> P";
        uint16_t cat = 0u;
        int cr = -1;
        ch_drow = -1;
        if (item < 0) {                  /* (15 Dec 2026: a chain playing: on its place 1 or its half) */
            uint32_t bb = DROP_BARS[set.drop_bars % 5u];
            if ((cr = chain_land(bb ? 16u * bb : 1u, &cat)) >= 0 && cr < 8)
                to = (uint32_t)set2.chn[ch_run][cr] - 1u;   /* (BRK CHAIN's: DROP's AFTER as ever, the place its own) */
        }
        if (item >= 0 && trk_dropn_of(set.trk, (uint32_t)item))   /* (0.9.58: a DROP item's own drop, selected as it
                                          * builds, as an item's kick) */
            drop_go(trk_dropn_of(set.trk, (uint32_t)item) - 1u);
        ui.drop_pat = (uint8_t)(to % NPAT_ALL);   /* (LOAF BREAKER: 0..63; another group's: in at the drop) */
        drop_to = to / NPAT % NGRP == set.pgrp ? (uint8_t)(to % NPAT) : 0xFFu;
        if (drop_to == 0xFFu && grp_blocked(ui.drop_pat))
            ui.drop_pat = 0xFFu;
        drop_kick_want = item >= 0 ? *trk_kick((uint32_t)item) : set.drop_kick;   /* (the build's kick) */
        b_stut = (uint8_t)(item >= 0 && *trk_brk((uint32_t)item) & 1u);
        b_gapm = (uint8_t)(item >= 0 ? *trk_brk((uint32_t)item) >> 1 & 3u : 0u);
        if (!b_gapm)                     /* (0.9.58: the item's GAP KEEPS NOTHING, or a drop by hand: the drop's own) */
            b_gapm = (uint8_t)(steps.dm[drop_sel()][11] & 3u);
        p = &pats.p[set.pattern % NPAT];
        if (drop_to < NPAT)
            p = &pats.p[drop_to];
        else if (ui.drop_pat < NPAT_ALL) {   /* (LOAF BREAKER: another group's: its drums read from its objects, the
                                          * canvas for room: it is drawn again before it is shown) */
            uint32_t sl = ui.drop_pat % NPAT, n = (sl + 1u) * (uint32_t)sizeof(pat_t);
            pat_t *tp = (pat_t *)(void *)cv_px;
            if (grp_parked(ui.drop_pat / NPAT))   /* (0.9.99: a parked group: from RAM) */
                p = (pat_t *)(void *)&grp_parked(ui.drop_pat / NPAT)[sl];
            else if (plat_store_head(OBJ_PG0 + ui.drop_pat / NPAT % NGRP, tp, n) == (int)n)
                p = &tp[sl];
            else {
                memset(&tp[0], 0, sizeof(pat_t));   /* (none saved: an empty pattern) */
                p = &tp[0];
            }
            dx_tp = p;                   /* (0.9.30: its drums' bars 3 and 4, OBJ_DX's) */
            dx_tg = (uint8_t)(ui.drop_pat / NPAT);
            dx_ts = (uint8_t)sl;
        }
        for (d = 0; d < NDRUMS; d++)
            for (b = 0; b < 4u; b++)
                drum_next[d][b] = (uint16_t)drum_bar(p, d, b % drum_bars(p, d));
        dx_tp = 0;
        drum_next_ok = 1u;
        build_bars = DROP_BARS[set.drop_bars % 5u];
        drop_gain = (float)set.drop_crash * 0.01f;
        b_style = (uint8_t)(set.drop_style < DS_RANDOM ? set.drop_style : drop_rand(DS_RANDOM));   /* (BUILD) */
        b_sweep = (uint8_t)(set.drop_sweep < 3u ? set.drop_sweep : drop_rand(3u));
        b_riser = (float)(set.drop_riser > 100u ? 100u : set.drop_riser) * 0.02f;
        b_gap = DROP_GAP[set.drop_gap % 6u];
        ui.build_said = plat_ms();
        ui.drop_early = ui.drop_asked = 0u;
        int_text((int32_t)ui.drop_pat + 1, t + 3);
        if (cr >= 0) {                   /* (the chain's: its place, "PLACE 5 > P12") */
            char c[24] = "PLACE ";
            int_text((cr & 7) + 1, c + 6);
            if (cr >= 8)                 /* (BRK CHAIN's place: its BRK SEQ pattern) */
                pl_name((uint32_t)kfxm.bchn[bch_run][cr & 7] - 1u, t);
            text_cat(c, " ");
            text_cat(c, t);
            ch_drow = (int8_t)cr;
            ch_dt = cat;
            ch_dm = 1u;
            app_say(build_bars ? "BUILD, CHAIN DROP" : "CHAIN DROP", c);
        } else
            app_say(build_bars ? "BUILD, DROP AT LOOP END" : "DROP AT LOOP END", t);
    } else if (ch_dm && ch_drow >= 0) {  /* (a chain's drop: always on its place, never sooner) */
        char c[16] = "ON PLACE ";
        int_text((ch_drow & 7) + 1, c + 9);
        app_say("DROP", c);
        return;
    } else if (build_p >= 0.0f) {
        app_say("DROP", "AT LOOP END");
        ui.drop_early = 1u;
    } else
        return;                          /* (asked already: it comes) */
    build_n++;
}
/* SEL clicked three times: the drop, into DROP's AFTER (a track playing: its next pattern, the track on from it) */
static void build_click(void)
{
    if (ui.trk_on && build_p < 0.0f && !build_wait) {
        const track_t *t = trk_now();
        int i = trk_pat_from(t, ui.trk_pos + 1u, t->end == 0u);
        if (i >= 0) {
            ui.trk_drop = (uint8_t)i;
            drop_start((uint32_t)t->it[i] - 1u);
            return;
        }
    }
    drop_start(set.drop_after == DROP_SAME ? pat_cur() : set.drop_after ? (set.drop_after - 1u) % NPAT_ALL
               : (pat_cur() + 1u) % NPAT_ALL);   /* (0.9.55, FLEXOR: SAME, the pattern playing again) */
}

/* PLAY: the track from its first item (TRK_FROM; a DROP there: the pattern after it), from bar 1; HOME (home: 0, from
 * TRACKS: it stays). ext: a MIDI Start (track_ext_start), the transport started here without a Start sent back */
static int track_play_ex(int home, int ext)
{
    const track_t *t = trk_now();
    int i = trk_pat_from(t, TRK_FROM < trk_len(t) ? TRK_FROM : 0u, 0);
    char n[8] = "TRACK ";
    if (i < 0) {
        app_say("TRACK", "EMPTY");
        return 0;
    }
    if (!pat_go(t->it[i] - 1u))          /* (LOAF BREAKER: another group's; refused: SAVE OR STOP) */
        return 0;
    pat_next = -1;
    pat_apply();
    trk_brk_go((uint32_t)i);             /* (its break) */
    trk_kick_go((uint32_t)i, 1);         /* (LOAF BREAKER: its kick) */
    if (ext) {                           /* (the clock's Start: bar 1 on its first tick, as any Start) */
        brk_play(0);
        brk_reset();
        brk_play(1);
    } else if (playing_now())
        transport(1, 1);                 /* (from bar 1) */
    else {
        brk_reset();
        transport(1, 0);
    }
    ui.trk_on = 2u;
    ui.trk_pos = (uint8_t)i;
    ui.trk_loops = ui.trk_cnt = ui.trk_stop = 0u;
    ui.trk_drop = 0xFFu;
    ui.trk_prev = -1;
    if (home)
        ui.page = PG_HOME;
    ui.redraw = RG_ALL;
    int_text((int32_t)set.trk + 1, n + 6);
    app_say(n, ext ? "MIDI START" : "PLAYING");
    return 1;
}
static void track_play(int home) { (void)track_play_ex(home, 0); }
/* (10 Dec 2026, issue #9, a player slaving the FM-1 dawless: "Tracks do not auto start when slaved"; FLEXOR: "si je
 * lance un play en MIDI alors que je suis sur le menu Home, ça ne déclenche pas la track. Mais si je suis sur le menu
 * track et sur le menu play, oui"): a MIDI Start (or Continue) on SONG › TRACKS or PLAY plays the track picked there
 * from its first item, as PLAY pressed there; anywhere else, or an empty track, the pattern as ever (app.c's 0xFA) */
static int track_ext_start(void)
{
    if (LB_CUSTOM || ui.page != PG_TRACK || ui.tpage > 1u)
        return 0;
    return track_play_ex(ui.tpage == 1u, 1);
}
static void track_stop(const char *why)
{
    ui.trk_on = 0u;
    ui.trk_drop = 0xFFu;
    trk_kick_due = 0u;
    app_say("TRACK", why);
    ui.redraw |= RG_HEAD | RG_BLOCKS;
}
/* the track's next item, as the last bar of the one playing begins (its last loop) */
static void track_next(void)
{
    const track_t *t = trk_now();
    uint32_t n = trk_len(t), i = ui.trk_pos + 1u;
    while (i < n && t->it[i] == TI_GAP)  /* (a gap left: played past) */
        i++;
    if (i >= n) {                        /* its end */
        if (t->end == 1u) {
            ui.trk_stop = 1u;            /* (at the loop's end) */
            return;
        }
        if (t->end == 2u) {
            track_stop("END  HELD");
            return;
        }
        i = 0u;
        while (i < n && t->it[i] == TI_GAP)
            i++;
        if (i >= n) {
            track_stop("EMPTY");
            return;
        }
    }
    if (t->it[i] == TI_DROP) {           /* a drop: the build, into the pattern after it */
        int j = trk_pat_from(t, i + 1u, t->end == 0u);
        if (j < 0) {
            ui.trk_pos = (uint8_t)i;
            return;
        }
        ui.trk_drop = (uint8_t)j;
        ui.trk_pos = (uint8_t)i;
        drop_start_k((uint32_t)t->it[j] - 1u, (int)i);
        return;
    }
    ui.trk_pos = (uint8_t)i;
    ui.trk_loops = 0u;
    if (t->it[i] - 1u != pat_cur() && !grp_blocked(t->it[i] - 1u))
        pat_next = (int8_t)(t->it[i] - 1u), pat_next_full = 0u;   /* (a track: at the loop's end, its loops
                                          * counted so) */
    trk_brk_go(i);                       /* (its break, from the same bar: break_poll swaps at its last 16th) */
    trk_kick_go(i, 0);                   /* (LOAF BREAKER: its kick, as its pattern comes in) */
    ui.redraw |= RG_HEAD | RG_BLOCKS;
}
/* the main loop, each frame: the loops counted (one as its last bar begins), the next item asked for */
static void track_poll(const brk_status_t *st)
{
    if (!ui.trk_on)
        return;
    if (!st->playing) {
        if (ui.trk_on == 1u)
            track_stop("STOPPED");
        return;
    }
    ui.trk_on = 1u;
    if (st->step < 0)
        return;
    if (st->step < ui.trk_prev) {        /* a new loop */
        ui.trk_cnt = 0u;
        if (trk_kick_due) {              /* (LOAF BREAKER: the item come in: its kick) */
            kick_mem_go(trk_kick_due - 1u);
            trk_kick_due = 0u;
        }
        if (ui.trk_stop) {
            transport(0, 0);
            track_stop("END");
            return;
        }
    }
    ui.trk_prev = (int16_t)st->step;
    if (build_p >= 0.0f || build_wait || ui.trk_drop != 0xFFu)
        return;                          /* (a drop on its way: the track waits for it) */
    {
        uint32_t len = pat_len(), last = len > 16u ? len - 16u : 0u;
        const track_t *t = trk_now();
        if ((uint32_t)st->step >= last && !ui.trk_cnt) {
            ui.trk_cnt = 1u;
            if (t->it[ui.trk_pos % TRK_ITEMS] == TI_DROP || ++ui.trk_loops >= t->rep[ui.trk_pos % TRK_ITEMS])
                track_next();
            ui.redraw |= RG_HEAD | (ui.page == PG_TRACK ? RG_BLOCKS : 0);
        }
    }
}
/* the break a drop brings in, + 1 (0: none): a track's, the pattern dropped into's own; else DROP's DROP BREAK */
static uint32_t trk_drop_brk(void)
{
    uint32_t b = ui.trk_on && ui.trk_drop != 0xFFu ? *trk_brk(ui.trk_drop) : 0u;
    if (!b || b > n_breaks)
        b = set.drop_brk == DBRK_NEXT && n_breaks ? bord_step(set.brk, 1) + 1u   /* (0.9.71, FLEXOR: NEXT, the break
                                          * after the one playing, round) */
            : set.drop_brk <= n_breaks ? set.drop_brk : 0u;
    return b;
}
/* the drop came (the main loop, drop_n): a track's on from the pattern it went to */
static void track_dropped(void)
{
    if (ui.trk_drop == 0xFFu)
        return;
    ui.trk_pos = ui.trk_drop;
    ui.trk_drop = 0xFFu;
    trk_kick_go(ui.trk_pos, 1);          /* (LOAF BREAKER: the pattern dropped into: its kick, with the drop) */
    ui.trk_loops = 0u;
    ui.trk_cnt = 0u;
    ui.trk_prev = -1;
}

/* ---- KNOB: the SEL + knob functions, each its settings (K1 its amount, as SEL + its knob). Functions: 0 DUCK, 1 TERROR
 * 2, 2 COMP, 3 TERROR, 4 TERROR + (TERROR's more: no amount of its own), 5 DRIVE (the kick's INTENSITY). SEL + K1 is
 * DUCK, SEL + K3 COMP; SEL + K2 and SEL + K4 each the function KNOB gives them (LOAF BREAKER TEST: set.selk_asg) ---- */
/* LOAF BREAKER (9 Nov 2026): 9 TUNE (the kick's, SYNTH's), 10 DECAY (the SUB's), 11 REV BASS (its amount, start,
 * curve), 12 GLIDE, 13 CLEAN SUB (the round sine under the distortion), 14 MORPH (towards another kick memory) */
/* LOAF BREAKER (10 Nov 2026, early next gen): 15 PITCH DROP (SYNTH's DROP, its TIME), 16 RUMBLE (its amount, its
 * time), 17 PUNCH (MACRO's), 18 DRUM FLT (the drums' filter, HOME's K3), 19 HOLD (SYNTH's), 20 KICK FX (the
 * kick's two FX slots' mix) */
#define SK_N 34u                         /* (0.9.62, FLEXOR: 21 SUB DRV, the SUB layer's DRIVE gain; 0.9.85, FLEXOR: "les db+
                                          * et db- des trois fréquences du pre-eq ainsi que les low freq, med freq, high
                                          * freq ... sculpter les kicks en direct ou grâce à une motion": 22-24 PRE LOW, MID,
                                          * HIGH (their gains), 25-27 their frequencies, 28 BRK FLT (the break's DJ filter)) */
#define SK_PRE 22u                       /* (the first PRE EQ function: 22 + b a gain, 25 + b a frequency) */
#define SK_BFLT 28u
#define SK_PREQ 31u                      /* (0.9.94, FLEXOR: "mid q low q et high q sur les knobs aussi": 31 + b the PRE
                                          * EQ band's Q; SEL + K reaches them by the codes of DUCK, COMP and TUNE, which no
                                          * knob could be given any more (SK_CODE)) */
#define SK_GATE 30u                      /* (0.9.86, FLEXOR: "les options gate, Break Filter, et drum filter doivent être des knob assignables aussi": HOME's K1 GATE) */
#define SK_XO 29u                        /* (0.9.86, FLEXOR: "un knob assign pour l'XFREQ de l'onglet xsub": SUB SPLIT's X FREQ) */
static uint8_t xo_key;                  /* (9 Dec 2026: SK_XO turned by the XSB key held: OFF reachable) */
/* (LOAF BREAKER, 10 Nov 2026: on the screen TERROR is DISTO, TERROR 2 SCREAM, TERROR + DISTO +, its settings D+ ..: names
 * a newcomer reads; the code keeps TERROR's) */
static const char *const SK_NAME[SK_N] = {"DUCK", "SCREAM", "COMP", "DISTO", "DISTO +", "DRIVE", "D+ TYPE",
                                          "D+ SCREECH", "D+ TAIL", "TUNE", "DECAY", "REV BASS", "GLIDE", "CLEAN SUB",
                                          "MORPH", "PITCH DROP", "RUMBLE", "PUNCH", "DRUM FLT", "HOLD", "KICK FX", "SUB DRIVE",
                                          "PRE LOW", "PRE MID", "PRE HIGH", "PRE LO FREQ", "PRE MID FREQ", "PRE HI FREQ",
                                          "BRK FLT", "XSUB FREQ", "GATE", "PRE LOW Q", "PRE MID Q", "PRE HIGH Q"};
static const char *const SK_SHORT[SK_N] = {"DUCK", "SCREAM", "COMP", "DISTO", "D+ DRIVE", "DRIVE", "D+ TYPE", "SCRCH",
                                           "D+ TAIL", "TUNE", "DECAY", "REV B", "GLIDE", "C SUB", "MORPH", "P DROP",
                                           "RUMBLE", "PUNCH", "D FLT", "HOLD", "K FX", "SUB DRV", "P LOW",
                                           "P MID", "P HIGH", "P LO F", "P MID F", "P HI F", "B FLT", "X FREQ", "GATE",
                                           "P LO Q", "P MID Q", "P HI Q"};
/* (18 Dec 2026, for room: each name once in SKN_NAME, SK_KNOB's cells a byte each, SKN_*) */
enum { SKN_AMOUNT, SKN_ATTACK, SKN_RELEASE, SKN_DUCKS, SKN_SUB, SKN_SCREAM, SKN_PUSH, SKN_RATIO, SKN_FIZZ,
       SKN_SUSTAIN, SKN_DRIVE, SKN_TYPE, SKN_SCREECH, SKN_TAIL, SKN_EMPTY, SKN_SEMITONES, SKN_SUB_DECAY, SKN_START,
       SKN_CURVE, SKN_TIME, SKN_TO_KICK, SKN_FILTER, SKN_HOLD, SKN_FX_1_MIX, SKN_FX_2_MIX, SKN_GAIN, SKN_FREQ,
       SKN_GATE, SKN_Q, SKN_N };
static const char *const SKN_NAME[SKN_N] = {"AMOUNT", "ATTACK", "RELEASE", "DUCKS", "SUB", "SCREAM", "PUSH", "RATIO",
                                            "FIZZ", "SUSTAIN", "DRIVE", "TYPE", "SCREECH", "TAIL", "", "SEMITONES",
                                            "SUB DECAY", "START", "CURVE", "TIME", "TO KICK", "FILTER", "HOLD",
                                            "FX 1 MIX", "FX 2 MIX", "GAIN", "FREQ", "GATE", "Q"};
static const uint8_t SK_KNOB[SK_N][4] = {{SKN_AMOUNT, SKN_ATTACK, SKN_RELEASE, SKN_DUCKS},
                                         {SKN_AMOUNT, SKN_SUB, SKN_SCREAM, SKN_PUSH},
                                         {SKN_AMOUNT, SKN_RATIO, SKN_ATTACK, SKN_RELEASE},
                                         {SKN_AMOUNT, SKN_SUB, SKN_FIZZ, SKN_SUSTAIN},
                                         {SKN_DRIVE, SKN_TYPE, SKN_SCREECH, SKN_TAIL},
                                         {SKN_AMOUNT, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_TYPE, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_SCREECH, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_TAIL, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_SEMITONES, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_SUB_DECAY, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_AMOUNT, SKN_START, SKN_CURVE, SKN_EMPTY},
                                         {SKN_TIME, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_AMOUNT, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_AMOUNT, SKN_TO_KICK, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_AMOUNT, SKN_TIME, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_AMOUNT, SKN_TIME, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_AMOUNT, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_FILTER, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_HOLD, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_FX_1_MIX, SKN_FX_2_MIX, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_GAIN, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_GAIN, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_GAIN, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_GAIN, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_FREQ, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_FREQ, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_FREQ, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_FILTER, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_FREQ, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_GATE, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_Q, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_Q, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY},
                                         {SKN_Q, SKN_EMPTY, SKN_EMPTY, SKN_EMPTY}};
/* what a SEL + knob can be given (KNOB, PRESETS), in that order: its code 1..15 is its place + 1 (0: the knob's own) */
#define SK_CODES 31u                     /* (codes past 15: selk_hi's fifth bit; 0.9.62 SUB DRIVE, 22; 0.9.85 the PRE EQ's
                                          * six and BRK FLT, 23-29: the fifth bit holds them, 31 at most) */
static const uint8_t SK_CODE[SK_CODES] = {31u, 1u, 32u, 3u, 4u, 6u, 7u, 8u, 5u, 33u, 10u, 11u, 12u, 13u, 14u, 15u, 16u,
                                          17u, 18u, 19u, 20u, 21u, 22u, 23u, 24u, 25u, 26u, 27u, 28u, 29u, 30u};   /* (code 31, the last a knob's five bits hold) */
static const uint8_t SK_OWN[4] = {5u, 1u, 7u, 3u};   /* K1 DRIVE, K2 TERROR 2, K3 T+ SCREECH, K4 TERROR (LOAF BREAKER:
                                          * DUCK and COMP no more: the MIXER's MASTER has them) */
static const char *sk_short(uint32_t f) { return SK_SHORT[f % SK_N]; }
/* (0.9.86, FLEXOR: "un onglet K4 dans arp pour assigner au K4 sur la page HOME un Knob assign en particulier"): HOME's
 * K4 turns a knob function, ARP › HOME K4 picks it; kx2.rsv[HK4_RSV]: HK4_TAG | 1 + SK_* (untagged, an older save: DECAY,
 * the SUB's, as HOME's K4 always was) */
static int sk_live(uint32_t f);
static int sk_brk(uint32_t f)            /* (a knob function the edition has: LOAF BREAKER BREAK v2, 19 Dec 2026, FLEXOR:
                                          * "enlève tout ce qui sert au kick": HOME's alone, GATE, BRK FLT, DRUM FLT) */
{
    return !LB_NOKICK || f == SK_GATE || f == SK_BFLT || f == 18u;
}
#define HK4_RSV 0u
#define HK4_TAG 0xA0u
static uint32_t home_k4(void)
{
    uint32_t v = kx2.rsv[HK4_RSV];
    if (set2.hk4 && set2.hk4 <= SK_N && sk_live(set2.hk4 - 1u))   /* (0.9.95: set2's whole byte, any function) */
        return set2.hk4 - 1u;
    if ((v & 0xE0u) == 0xC0u && (v & 0x1Fu) < 3u)   /* (0.9.94: the PRE Qs, past the five bits: 0xC0 | Q's band) */
        return SK_PREQ + (v & 0x1Fu);
    return (v & 0xE0u) == HK4_TAG && (v & 0x1Fu) && (v & 0x1Fu) <= 31u && sk_live((v & 0x1Fu) - 1u) ? (v & 0x1Fu) - 1u : 10u;
}
static void home_k4_set(uint32_t f)
{
    kx2.rsv[HK4_RSV] = (uint8_t)(f >= SK_PREQ ? 0xC0u | (f - SK_PREQ) : HK4_TAG | ((f + 1u) & 0x1Fu));   /* (an older
                                          * firmware's) */
    set2.hk4 = (uint8_t)(f + 1u);
    set_dirty = 1u;
}   /* (EDIT KICK's KNOBS) */
static const char *sk_kname(uint32_t f, int i) { return SKN_NAME[SK_KNOB[f % SK_N][i & 3]]; }
/* LOAF BREAKER: KNOBS' STYLE: the four functions a style gives SEL + K1..K4 (SK_* indexes) */
#define KSTYLES 9u
static const char *const KSTYLE_NAME[KSTYLES] = {"TERROR", "EARLY NEXT GEN", "HARDCORE", "NEW SCHOOL", "RAWSTYLE",
                                                 "INDUSTRIAL", "FRENCHCORE", "LIVE BUILD", "FLEXOR"};   /* (0.9.62:
                                          * FLEXOR's, last before PRESET 1-4: DRIVE, D+ TYPE, SUB DRIVE, DISTO) */
/* (FLEXOR's rule: a style with DRIVE has it on K1, one with TERROR has it on K4) */
static const uint8_t KSTYLE[KSTYLES][4] = {{5u, 1u, 7u, 3u}, {15u, 16u, 17u, 18u}, {5u, 17u, 10u, 3u}, {5u, 13u, 6u, 3u},
                                           {11u, 12u, 15u, 8u}, {7u, 6u, 10u, 20u}, {5u, 10u, 1u, 15u},
                                           {18u, 14u, 16u, 19u}, {5u, 6u, 21u, 3u}};   /* (no TUNE: not a knob's; FLEXOR
                                          * last) */
static uint8_t kstyle_at;                /* (the style picked last: where turning goes on from) */
static int sk_live(uint32_t f) { return f != 0u && f != 2u && f != 9u; }   /* (a function a SEL + knob may have;
                                          * LOAF BREAKER: TUNE no more, SYNTH +'s K4 has it; a knob given it before: its
                                          * own again) */
static uint32_t sk_code(uint32_t knob)   /* the knob's code, 0 its own */
{
    uint8_t b = knob == 1u || knob == 3u ? set.selk_asg : set.selk_asg2;
    return (knob >= 2u ? b >> 4 : b & 15u) | (uint32_t)(set.selk_hi >> (knob & 3u) & 1u) << 4 |
           (uint32_t)(set2.skx[knob & 3u] & 7u) << 5;   /* (0.9.95: set2's three bits more, codes to 255) */
}
static void sk_code_set(uint32_t kn, uint32_t code)   /* (LOAF BREAKER: its code, the fifth bit in selk_hi) */
{
    uint8_t *b = kn == 1u || kn == 3u ? &set.selk_asg : &set.selk_asg2;
    uint32_t sh = kn >= 2u ? 4u : 0u;
    *b = (uint8_t)((*b & ~(15u << sh)) | (code & 15u) << sh);
    set.selk_hi = (uint8_t)((set.selk_hi & ~(1u << (kn & 3u))) | (code >> 4 & 1u) << (kn & 3u));
    set2.skx[kn & 3u] = (uint8_t)(code >> 5 & 7u);
}
static uint32_t selk_fn(uint32_t knob)   /* the function SEL + K1..K4 turns */
{
    uint32_t c = sk_code(knob & 3u);
#if LB_NOKICK                             /* (LOAF BREAKER BREAK: a kick's function never: HOME's three) */
    static const uint8_t HF[4] = {SK_GATE, SK_BFLT, 18u, SK_BFLT};
    uint32_t f = c && c <= SK_CODES && sk_live(SK_CODE[c - 1u]) ? SK_CODE[c - 1u] : SK_OWN[knob & 3u];
    return sk_brk(f) ? f : HF[knob & 3u];
#endif
    return c && c <= SK_CODES && sk_live(SK_CODE[c - 1u]) ? SK_CODE[c - 1u] : SK_OWN[knob & 3u];
}
static uint8_t *sk_byte(uint32_t f, int i)   /* a setting's byte (the TERRORs': the kick's, int8 -50..50) */
{
    kick_t *k = &set.kick;
    static uint8_t *const DUCKB[3] = {&set.duck, &set.duck_att, &set.duck_rel};
    static uint8_t *const COMPB[4] = {&set.comp, &set.comp_ratio, &set.comp_att, &set.comp_rel};
    if (f == 0u)
        return i < 3 ? DUCKB[i] : &set.duck_what;
    if (f == 2u)
        return COMPB[i & 3];
    if (f == 4u)
        return i == 0 ? &KICK_T_DRIVE(k) : i == 1 ? &KICK_T_TYPE(k) : i == 2 ? &KICK_T_SCREECH(k) : &KICK_T_TAIL(k);
    if (i == 0)
        return kick_hc(k, f == 1u ? 2 : 1);
    if (f == 1u)
        return i == 1 ? &KICK_T2_SUB(k) : i == 2 ? &KICK_T2_SCREAM(k) : &KICK_T2_PUSH(k);
    return i == 1 ? &KICK_T_SUB(k) : i == 2 ? &KICK_T_FIZZ(k) : &KICK_T_SUS(k);
}
static int sk_signed(uint32_t f, int i)  /* a setting -50 .. +50 (int8) */
{
    return (f == 1u || f == 3u) ? i > 0 : f == 4u && (i == 0 || i == 3);
}
static void selk_value(uint32_t f, int i, char *t)
{
    uint8_t v;
    int32_t sv;
    t[0] = 0;
    if (f >= SK_PRE) {                   /* (0.9.85: the PRE EQ's gains and frequencies, BRK FLT; 0.9.86 X FREQ) */
        const kick_px_t *x = kpx_at(set.kslot);
        uint32_t b = (f - SK_PRE) % 3u;
        if (i)
            return;
        if (f >= SK_PREQ)                /* (0.9.94: a band's Q) */
            hundredths_text(kpx_qv(x, f - SK_PREQ), t);
        else if (f == SK_GATE) {
            if (!set.gate || set.gate >= 100u)
                text_cat(t, "OFF");
            else {
                int_text(set.gate, t);
                text_cat(t, "%");
            }
        } else if (f == SK_XO) {
            if (!x->xo)
                text_cat(t, "OFF");
            else {
                if (x->xoff & 1u)        /* (muted by the XSB key: its frequency still shown, M before it) */
                    text_cat(t, "M ");
                hz_text(40.0f + 5.0f * (float)(x->xo - 1u), t + text_n(t));
            }
        } else if (f == SK_BFLT)
            brk_flt_text(t);
        else if (f >= SK_PRE + 3u)
            hz_text(kpx_hz(x, b), t);
        else {
            if (x->eq_g[b] > 0)
                text_cat(t, "+");
            int_text(x->eq_g[b], t + (x->eq_g[b] > 0 ? 1 : 0));
            text_cat(t, " DB");
        }
        return;
    }
    if (f >= 15u) {                      /* LOAF BREAKER: PITCH DROP, RUMBLE, PUNCH, DRUM FLT, HOLD, KICK FX */
        if (f == 15u && i < 2)
            ks_text(i ? KS_TIME : KS_DROP, t);
        else if (f == 16u && i < 2)
            ks_text(i ? KS_RTIME : KS_RUMBLE, t);
        else if (f == 17u && i == 0)
            pct_text(kick_macro_value(1), t);
        else if (f == 18u && i == 0)
            kick_flt_text(t);
        else if (f == 19u && i == 0)
            ks_text(KS_HOLD, t);
        else if (f == 20u && i < 2)
            pct_text(set.kfx[i].mix, t);
        else if (f == 21u && i == 0) {   /* (0.9.62: SUB DRIVE's gain; 0.9.66: shown whether SDR has it on or not, OFF
                                          * after it while the SUB's effect isn't DRIVE) */
            pct_text(set.kick.l[KL_SUB].fa, t);
            if (set.kick.l[KL_SUB].fx != KFX_DRIVE || subfx_off)
                text_cat(t, " OFF");
        }
        return;
    }
    if (f >= 9u) {                       /* LOAF BREAKER: TUNE, DECAY, REV BASS, GLIDE, CLEAN SUB, MORPH */
        int32_t x = f == 9u ? set.ksyn[KS_TUNE] : 0;
        if (f == 9u && i == 0) {
            if (x > 0)
                text_cat(t, "+");
            int_text(x, t + (x > 0 ? 1 : 0));
            text_cat(t, " ST");
        } else if (f == 10u && i == 0) {
            int_text((int32_t)(kick_decay_ms(KL_SUB, set.kick.l[KL_SUB].decay) + 0.5f), t);
            text_cat(t, " MS");
        } else if (f == 11u && i < 3) {
            int_text(set.kbass[1 + i], t);
            text_cat(t, "%");
        } else if (f == 12u && i == 0) {
            int_text((int32_t)((float)set.kbass[0] * (float)set.kbass[0] * 0.04f + 0.5f), t);
            text_cat(t, " MS");
        } else if (f == 13u && i == 0) {
            int_text(set.csub, t);
            text_cat(t, "%");
        } else if (f == 14u && i == 0) {
            int_text(set.kmorph, t);
            text_cat(t, "%");
        } else if (f == 14u && i == 1) {
            text_cat(t, "KICK ");
            int_text((int32_t)(set.kmorph_to % KICK_MEMS) + 1, t + 5);
        }
        return;
    }
    if (f >= 6u) {                       /* (T+ TYPE, SCREECH, TAIL alone: TERROR +'s) */
        if (i == 0)
            selk_value(4u, (int)(f - 5u), t);
        return;
    }
    if (f == 5u) {                       /* DRIVE: the kick's INTENSITY */
        if (i == 0)
            pct_text(set.kick.intensity, t);
        return;
    }
    v = *sk_byte(f, i);
    sv = (int8_t)v;
    if (f == 4u && i == 1)               /* (9 Dec 2026: the place in DISTO's wavetable, kick.c dt_pos) */
        wv_pos_text(dt_table(), (int32_t)dt_pos(), t);
    else if (f == 4u && i == 2) {        /* SCREECH: its band */
        if (!v)
            text_cat(t, "OFF");
        else {
            int_text((int32_t)(500.0f * brk_exp2f_c((float)v * 0.0332f) + 0.5f), t);
            text_cat(t, " HZ");
        }
    } else if (sk_signed(f, i) && !(i == 1 || (f == 1u && i == 2))) {
        if (sv > 0)
            text_cat(t, "+");
        int_text(sv, t + (sv > 0 ? 1 : 0));
    } else if (i == 0) {                 /* the amount */
        if (!v)
            text_cat(t, "OFF");
        else if (f == 2u) {              /* COMP: its threshold */
            tenths_text(-(int32_t)v * 36 / 10, t);
            text_cat(t, " DB");
        } else {
            int_text(v, t);
            text_cat(t, "%");
        }
    } else if (f == 0u)
        if (i == 3)
            text_cat(t, v == 1u ? "BOTH" : v == 2u ? "PERC" : "BREAK");   /* (0.9.64: PERC; "+ DRUMS" for BOTH
                                          * before) */
        else
            ms_text(i == 1 ? att_ms(v) : rel_ms(v), t);
    else if (f == 2u) {
        if (i == 1) {
            float r = COMP_RATIO[v & 7u];
            if (r < 2.0f)
                text_cat(t, "1.5");
            else
                int_text((int32_t)r, t);
            text_cat(t, ":1");
        } else
            ms_text(i == 2 ? att_ms(v) : rel_ms(v), t);
    } else {                             /* SUB, SCREAM: about their frequency */
        int_text((int32_t)((i == 1 ? 110.0f * brk_exp2f_c((float)sv * 0.024f) : 620.0f * brk_exp2f_c((float)sv * 0.04f)) + 0.5f), t);
        text_cat(t, " HZ");
    }
}
static float sk_norm(uint32_t f, int i)  /* a setting 0..1, as its bar */
{
    uint8_t v;
    if (f >= SK_PRE) {                   /* (0.9.85: the PRE EQ's, BRK FLT) */
        const kick_px_t *x = kpx_at(set.kslot);
        uint32_t b = (f - SK_PRE) % 3u;
        return i ? 0.0f : f >= SK_PREQ ? (float)(*kpx_q((kick_px_t *)x, f - SK_PREQ) + 8) * 0.05f : f == SK_GATE ? (set.gate && set.gate < 100u ? (float)set.gate * 0.01f : 1.0f) : f == SK_XO ? (float)x->xo / (float)KICK_XO_N : f == SK_BFLT ? (set.fx.dj + 1.0f) * 0.5f :
               f >= SK_PRE + 3u ? (float)(x->eq_f[b] - KPX_FLO[b]) / (float)(KPX_FHI[b] - KPX_FLO[b]) :
               (float)(x->eq_g[b] + KICK_PX_DB) * (1.0f / (2.0f * KICK_PX_DB));
    }
    if (f >= 15u)                        /* (LOAF BREAKER: PITCH DROP .. KICK FX) */
        return f == 15u ? (i < 2 ? ks_normj(i ? KS_TIME : KS_DROP) : 0.0f) :
               f == 16u ? (i < 2 ? ks_normj(i ? KS_RTIME : KS_RUMBLE) : 0.0f) :
               f == 17u ? (i ? 0.0f : kick_macro_value(1)) :
               f == 18u ? (i ? 0.0f : ((float)set.kick_dj + 100.0f) * 0.005f) :
               f == 19u ? (i ? 0.0f : ks_normj(KS_HOLD)) :
               f == 21u ? (i || set.kick.l[KL_SUB].fx != KFX_DRIVE ? 0.0f : set.kick.l[KL_SUB].fa) :
               (i < 2 ? set.kfx[i].mix : 0.0f);
    if (f >= 9u)                         /* (LOAF BREAKER: TUNE .. MORPH) */
        return f == 9u ? (i ? 0.0f : ((float)set.ksyn[KS_TUNE] + 12.0f) * (1.0f / 24.0f)) :
               f == 10u ? (i ? 0.0f : set.kick.l[KL_SUB].decay) :
               f == 11u ? (i < 3 ? (float)set.kbass[1 + i] * 0.01f : 0.0f) :
               f == 12u ? (i ? 0.0f : (float)set.kbass[0] * 0.01f) :
               f == 13u ? (i ? 0.0f : (float)set.csub * 0.01f) :
               i == 0 ? (float)set.kmorph * 0.01f : i == 1 ? (float)(set.kmorph_to % KICK_MEMS) * (1.0f / (float)(KICK_MEMS - 1u)) : 0.0f;
    if (f >= 6u)
        return i == 0 ? sk_norm(4u, (int)(f - 5u)) : 0.0f;
    if (f == 5u)
        return i == 0 ? set.kick.intensity : 0.0f;
    v = *sk_byte(f, i);
    if (sk_signed(f, i))
        return ((float)(int8_t)v + 50.0f) * 0.01f;
    if (f == 4u && i == 1)
        return (float)dt_pos() / (float)KICK_WV_POS;
    if ((f == 0u && i == 3))             /* (BREAK, PERC, BOTH: left to right) */
        return v == 1u ? 1.0f : v == 2u ? 0.5f : 0.0f;
    if (f == 2u && i == 1)
        return (float)(v & 7u) * (1.0f / 7.0f);
    return (float)v * 0.01f;
}
/* turned: SEL + its knob (i 0), on KNOB, or on EDIT KICK's TERROR parts */
static uint8_t sk_quiet;                 /* (LOAF BREAKER: a preset putting values back: nothing said) */
static void sk_off_t(uint32_t f, int i, int32_t d) { selk_turn(f, i, d); }
static void sk_off_v(uint32_t f, int i, char *t) { selk_value(f, i, t); }
static uint8_t sk_home;                 /* (17 Dec 2026, FLEXOR: SUB DECAY on HOME K4 twice as fast (2.5 until 18 Dec), both ways:
                                         * set by main.c knob_turn round its call) */

static void selk_turn(uint32_t f, int i, int32_t d)
{
    char t[16], n[20];
    if (f != 18u && f != SK_BFLT && !sk_quiet && off_turn(f, f, i, d, sk_off_t, sk_off_v))
        return;                          /* (4 Dec 2026: back from OFF, its value; the filters' OFF is their middle) */
    if (f == 18u) {                      /* LOAF BREAKER: DRUM FLT: HOME K3's own (its say, its change) */
        if (i == 0)
            kick_flt_turn(d);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (f == SK_GATE) {                  /* (0.9.86: GATE, HOME's K1: 5 % a detent, OFF at the top) */
        if (i == 0) {
            set.gate = (uint8_t)clamp((int32_t)(set.gate ? set.gate : 100u) + d * 5, 5, 100);
            if (!sk_quiet) {
                if (set.gate >= 100u)
                    app_say("GATE", "OFF");
                else
                    say_int("GATE", set.gate, "%");
            }
            changed();
        }
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (f == SK_BFLT) {                  /* (0.9.85: BRK FLT, HOME's break filter: its say, its change) */
        if (i == 0)
            brk_flt_turn(d);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (f >= SK_PRE) {                   /* (0.9.85: the PRE EQ's gains, 1 dB a detent, and frequencies, a semitone) */
        kick_px_t *x = kpx_at(set.kslot);
        uint32_t b = (f - SK_PRE) % 3u;
        if (i)
            return;
        if (f >= SK_PREQ) {              /* (0.9.94: a band's Q, a step a detent, -8 .. 12 as its page) */
            int8_t *q = kpx_q(x, f - SK_PREQ);
            *q = (int8_t)clamp((int32_t)*q + d, -8, 12);
        } else if (f == SK_XO)           /* (29 Nov 2026, FLEXOR: "si le paramètre xfreq est assigné à un knob, il
                                          * fonctionne dépendamment du mute ou du unmute": the knob the frequency
                                          * alone, 40 .. 300 Hz, never OFF, never the XSB key's mute; the KICK menu's X
                                          * FREQ still both) */
        {
            x->xo = xo_key ? xo_turn(x->xo, d)   /* (9 Dec 2026, FLEXOR: "mettre à 0 (off) le xsub sur la touche
                                          * noire": the XSB key held, its K1 down to OFF too, after X FREQ's pause at
                                          * 40 Hz; up from OFF 40 Hz) */
                           : (uint8_t)clamp((int32_t)x->xo + d, 1, (int32_t)KICK_XO_N);
            if (!x->xo)                  /* (OFF: muted too; K1 back to 40 Hz, the key brings it back) */
                x->xoff |= 1u;
        } else if (f >= SK_PRE + 3u)
            x->eq_f[b] = (int8_t)clamp((int32_t)x->eq_f[b] + d, KPX_FLO[b], KPX_FHI[b]);
        else
            x->eq_g[b] = (int8_t)clamp((int32_t)x->eq_g[b] + d, -KICK_PX_DB, KICK_PX_DB);
    } else if (f >= 15u) {               /* LOAF BREAKER: PITCH DROP, RUMBLE, PUNCH, HOLD, KICK FX */
        if ((f == 15u || f == 16u) && i < 2)
            ks_add(f == 15u ? (i ? KS_TIME : KS_DROP) : (i ? KS_RTIME : KS_RUMBLE), d);
        else if (f == 17u && i == 0) {
            uint32_t j;
            for (j = 0; j < KM_N; j++)
                *kick_macro(1, j) = knob_f(*kick_macro(1, j), d, 0.02f, 0.0f, 1.0f);
        } else if (f == 19u && i == 0)
            ks_add(KS_HOLD, d);
        else if (f == 20u && i < 2)
            set.kfx[i].mix = knob_f(set.kfx[i].mix, d, 0.02f, 0.0f, 1.0f);
        else if (f == 21u && i == 0) {   /* (0.9.62, FLEXOR: SUB DRIVE's gain; 0.9.66, FLEXOR: "indépendant du switch
                                          * on-off": the gain alone, SDR switches it on and off) */
            kick_layer_t *l = &set.kick.l[KL_SUB];
            l->fa = knob_f(l->fa, d, 0.02f, 0.0f, 1.0f);
        } else
            return;
    } else if (f >= 9u) {                /* LOAF BREAKER: TUNE, DECAY, REV BASS, GLIDE, CLEAN SUB, MORPH */
        if (f == 9u && i == 0)
            set.ksyn[KS_TUNE] = (int8_t)clamp((int32_t)set.ksyn[KS_TUNE] + (d > 0 ? 1 : -1), -12, 12);
        else if (f == 10u && i == 0)
            set.kick.l[KL_SUB].decay = knob_f(set.kick.l[KL_SUB].decay, d, sk_home ? 0.04f : 0.02f, 0.0f, 1.0f);
        else if (f == 11u && i < 3)
            set.kbass[1 + i] = (uint8_t)clamp((int32_t)set.kbass[1 + i] + d * 2, 0, 100);
        else if (f == 12u && i == 0)
            set.kbass[0] = (uint8_t)clamp((int32_t)set.kbass[0] + d * 2, 0, 100);
        else if (f == 13u && i == 0)
            set.csub = (uint8_t)clamp((int32_t)set.csub + d * 2, 0, 100);
        else if (f == 14u && i == 0)
            set.kmorph = (uint8_t)clamp((int32_t)set.kmorph + d * 2, 0, 100);
        else if (f == 14u && i == 1)
            set.kmorph_to = (uint8_t)clamp((int32_t)(set.kmorph_to % KICK_MEMS) + (d > 0 ? 1 : -1), 0, KICK_MEMS - 1);
        else
            return;
    } else if (f >= 6u) {                /* (T+ TYPE, SCREECH, TAIL alone) */
        if (i == 0)
            selk_turn(4u, (int)(f - 5u), d);
        return;
    } else if (f == 5u) {                /* DRIVE */
        if (i)
            return;
        set.kick.intensity = knob_f(set.kick.intensity, d, 0.02f, 0.0f, 1.0f);
    } else {
        uint8_t *b = sk_byte(f, i);
        if (sk_signed(f, i))
            *b = (uint8_t)(int8_t)clamp((int32_t)(int8_t)*b + d * 2, -50, 50);
        else if (f == 4u && i == 1) {    /* (9 Dec 2026: a curve of DISTO's wavetable a detent, its table kept; WT's
                                          * POSITION goes between them) */
            int32_t p = (int32_t)dt_pos();
            p = d > 0 ? (p / 10 + 1) * 10 : (p + 9) / 10 * 10 - 10;
            dt_set(dt_table(), (uint32_t)clamp(p, 0, (int32_t)KICK_WV_POS));
        }
        else if (f == 0u && i == 3) {    /* (0.9.64, FLEXOR: BREAK, PERC, BOTH; stored 0, 2, 1: an older save's 1
                                          * stays BOTH) */
            static const uint8_t POS[3] = {0u, 2u, 1u};   /* (its place from its code, and back: the same) */
            *b = POS[clamp((int32_t)POS[*b % 3u] + (d > 0 ? 1 : -1), 0, 2)];
        }
        else if (f == 2u && i == 1)
            *b = (uint8_t)clamp((int32_t)*b + (d > 0 ? 1 : -1), 0, 7);
        else
            *b = (uint8_t)clamp((int32_t)*b + d * 2, 0, 100);
    }
    if (!sk_quiet) {
        selk_value(f, i, t);
        n[0] = 0;
        text_cat(n, SK_NAME[f % SK_N]);
        if (i || f == 4u) {
            text_cat(n, " ");
            text_cat(n, SKN_NAME[SK_KNOB[f % SK_N][i & 3]]);
        }
        app_say(n, t);
    }
    if (f == 0u || f == 2u)              /* (DUCK, COMP: the mix's; KICK FX the chain's; the rest the kick's alone) */
        changed();
    else if (f == 20u)
        changed_fx();
    else
        changed_kick();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* PRESETS on KNOB: what SEL + the knob picked does (DUCK, TERROR 2, COMP, TERROR, T+ DRIVE, T+ TYPE, T+ SCREECH,
 * T+ TAIL, DRIVE), any of the four */
static void selk_assign_k(uint32_t kn, int32_t d)   /* (ENV KNOB's knob, or EDIT KICK's K SET's) */
{
    static const uint8_t QAT[3] = {0u, 2u, 9u};   /* (0.9.94: the PRE Qs' places in SK_CODE, DUCK's, COMP's and TUNE's
                                          * old: this list walks them last, the others' order as before) */
    uint32_t f, c, p = 0u, k, j, n_ = SK_CODES - 3u;
    char n[12] = "SEL + K";
    kn &= 3u;
    f = selk_fn(kn);
    for (k = 0; k < SK_CODES; k++)       /* (where it is in the list now: p, 0 .. SK_CODES - 4) */
        if (SK_CODE[k] == f)
            for (j = 0, p = 0; j < SK_CODES; j++)
                if (j == k)
                    break;
                else if (j != 0u && j != 2u && j != 9u)
                    p++;
    if (f >= SK_PREQ)
        p = n_ + (f - SK_PREQ);
    p = (uint32_t)clamp((int32_t)p + (d > 0 ? 1 : -1), 0, (int32_t)SK_CODES - 1);
    if (p >= n_)
        c = QAT[p - n_];
    else
        for (c = 1u, j = 0; c < SK_CODES; c++)
            if (c != 2u && c != 9u && j++ == p)
                break;
    sk_code_set(kn, c + 1u);
    n[7] = (char)('1' + kn);
    n[8] = 0;
    app_say(n, SK_NAME[selk_fn(kn)]);
    changed();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}

/* LOAF BREAKER: after the eight styles, PRESET 1-4: FLEXOR's own, the four knobs' functions and their values, the same
 * for every kick (steps.kpre); PRESETS onto one: the kick playing takes it; SAVE there: the kick's four knobs into it */
#define KPRESETS 4u
static const char *const KPRE_NAME[KPRESETS] = {"PRESET 1", "PRESET 2", "PRESET 3", "PRESET 4"};
static void sk_set_norm(uint32_t f, float want)   /* a knob's function to a value (0..1), turned there quietly */
{
    uint32_t n;
    float was = sk_norm(f, 0), now;
    sk_quiet = 1u;
    for (n = 0; n < 600u && (was < want - 0.004f || was > want + 0.004f); n++) {
        int32_t d = was < want ? 1 : -1;
        selk_turn(f, 0, d);
        now = sk_norm(f, 0);
        if (now == was || (d > 0 ? now > want : now < want)) {   /* (stuck, or past it: the nearer of the two) */
            if (now != was && (d > 0 ? now - want > want - was : want - now > was - want))
                selk_turn(f, 0, -d);
            break;
        }
        was = now;
    }
    sk_quiet = 0u;
}
static const char *kstyle_name(void)    /* the style the four knobs have now, or CUSTOM */
{
    static const char *const EMPTY[KPRESETS] = {"PRESET 1 (EMPTY)", "PRESET 2 (EMPTY)", "PRESET 3 (EMPTY)",
                                                "PRESET 4 (EMPTY)"};
    uint32_t s, k;
    if (kstyle_at >= KSTYLES) {          /* (LOAF BREAKER: the PRESET n picked first, its knobs still as it gave them) */
        const uint8_t *p = steps.kpre[kstyle_at - KSTYLES];
        for (k = 0; k < 4u && sk_code(k) == p[k]; k++)
            ;
        if (!p[8])
            return EMPTY[kstyle_at - KSTYLES];
        if (k == 4u)
            return KPRE_NAME[kstyle_at - KSTYLES];
    }
    for (s = 0; s < KSTYLES; s++) {
        for (k = 0; k < 4u && selk_fn(k) == KSTYLE[s][k]; k++)
            ;
        if (k == 4u)
            return KSTYLE_NAME[s];
    }
    for (s = 0; s < KPRESETS; s++) {     /* (LOAF BREAKER: a preset's four functions) */
        for (k = 0; k < 4u && steps.kpre[s][8] && sk_code(k) == steps.kpre[s][k]; k++)
            ;
        if (k == 4u)
            return KPRE_NAME[s];
    }
    return "CUSTOM";
}
static uint8_t kcust[9], kleft[9];      /* the knobs as FLEXOR had them before PRESETS turned; as PRESETS left them */
static void kpre_take(uint8_t *p)        /* the four knobs now: codes, values (0..200), 1 */
{
    uint32_t k;
    for (k = 0; k < 4u; k++) {
        float v = sk_norm(selk_fn(k), 0);
        p[k] = (uint8_t)sk_code(k);
        p[4 + k] = (uint8_t)(v < 0.0f ? 0.0f : v > 1.0f ? 200.0f : v * 200.0f + 0.5f);
    }
    p[8] = 1u;
}
static void kpre_put(const uint8_t *p)   /* the kick playing takes them */
{
    uint32_t k;
    for (k = 0; k < 4u; k++)
        sk_code_set(k, p[k]);
    for (k = 0; k < 4u; k++)
        sk_set_norm(selk_fn(k), (float)p[4 + k] * 0.005f);
    changed();
}
static void kstyle_turn(int32_t d)
{
    uint32_t k, c;
    uint8_t now[9];
    kpre_take(now);                      /* (changed since PRESETS last turned: those are FLEXOR's knobs, kept for an
                                          * empty PRESET n, so that SAVE there stores them) */
    for (k = 0; k < 8u && now[k] == kleft[k]; k++)
        ;
    if (k < 8u)
        for (k = 0; k < 9u; k++)
            kcust[k] = now[k];
    kstyle_at = (uint8_t)((kstyle_at + (d > 0 ? 1u : KSTYLES + KPRESETS - 1u)) % (KSTYLES + KPRESETS));
    if (kstyle_at >= KSTYLES) {          /* (LOAF BREAKER: PRESET 1-4: stored, its knobs; empty, FLEXOR's own back) */
        const uint8_t *p = steps.kpre[kstyle_at - KSTYLES];
        kpre_put(p[8] ? p : kcust);
        app_say(p[8] ? "STYLE" : KPRE_NAME[kstyle_at - KSTYLES], p[8] ? KPRE_NAME[kstyle_at - KSTYLES] : "EMPTY: SAVE STORES");
    } else {
        for (k = 0; k < 4u; k++) {       /* (each knob: the function's code, its place in SK_CODE + 1) */
            for (c = 0; c < SK_CODES && SK_CODE[c] != KSTYLE[kstyle_at][k]; c++)
                ;
            sk_code_set(k, c + 1u);
        }
        app_say("STYLE", KSTYLE_NAME[kstyle_at]);
    }
    kpre_take(kleft);
    set_dirty = 1u;
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static int kpre_store(void)              /* LOAF BREAKER: SAVE on STYLE, PRESET n picked: the four knobs into it; 0 not */
{
    if (ui.page != PG_KICK || ui.kpage != KP_STYLE || kstyle_at < KSTYLES)
        return 0;
    kpre_take(steps.kpre[kstyle_at - KSTYLES]);
    return 1;
}

/* ---- the page ---- */
static void trk_item_text(const track_t *t, uint32_t i, char *s, char *r)   /* "P3" "X4", "DROP" "", "END" "" */
{
    uint32_t v = t->it[i];
    s[0] = r[0] = 0;
    if (v == TI_END)
        text_cat(s, "END");
    else if (v == TI_DROP && trk_dropn_of((uint32_t)(t - pats.trk), i)) {   /* (0.9.58: DROP 1-8) */
        text_cat(s, "DROP ");
        int_text((int32_t)trk_dropn_of((uint32_t)(t - pats.trk), i), s + 5);
    } else if (v == TI_DROP)
        text_cat(s, "DROP");
    else if (v == TI_GAP)
        text_cat(s, "EMPTY");
    else {
        s[0] = 'P';
        int_text((int32_t)v, s + 1);
        r[0] = 'X';
        int_text((int32_t)t->rep[i], r + 1);
    }
}
/* ---- SONG › CHAIN and BRK CHAIN (8 Dec 2026, FLEXOR: "un système pour chaîner des patterns ... jusqu'à 256 steps",
 * "8 colonnes de 8 comme dans track", then "dans les patterns sélectionnables ... de 1 jusqu'à 64 ... et après ... C1
 * jusqu'à C8 ... une grande roue ... un deuxième menu avec exactement la même tronche ... B1 jusqu'à B8"): eight chains
 * (the columns) of eight places (the rows), each a pattern (CHAIN, set2.chn) or a BRK SEQ pattern (BRK CHAIN,
 * kfxm.bchn), or none. A chain plays when picked on its wheel (PRESETS: P1-P64 then C1-C8; BRK SEQ's PRESETS: its
 * patterns and presets then B1-B8): each place to its own end, then the next, round; a pattern picked by hand ends it.
 * K1 the chain, K2 the place, K3 what is there; ALGORITHM the places in turn (app.c ch_* / bch_*) ---- */
static uint8_t chn_c, chn_r;             /* the place edited (both tabs) */
#define CHN_BRK (ui.tpage == 9u)
static void chain_poll(void)             /* each frame: the patterns' chain playing, what it brings next */
{
    int32_t p = (int32_t)pat_cur(), r;
    if (ui.trk_on) {
        ch_run = ch_pend = -1;
        ch_next = -1;
        ch_seen = p;
        return;
    }
    if (p != ch_seen) {
        ch_seen = p;
        if (ch_pend >= 0 && chain_ok((uint32_t)ch_pend) && (r = chain_after(set2.chn, (uint32_t)ch_pend, 7u)) >= 0 &&
            p == (int32_t)set2.chn[ch_pend][r] - 1) {
            char t[4];
            ch_run = ch_pend;            /* (the chain picked: its first in) */
            ch_pos = (int8_t)r;
            chain_name(t, 0, (uint32_t)ch_run);
            app_say("CHAIN", t);
        } else if (!ch_adv)
            ch_run = -1;                 /* (a pattern from elsewhere: the chain ends) */
        ch_adv = 0u;
        ch_pend = -1;
    }
    if (ch_dm && build_wait) {           /* (15 Dec 2026: the chain's drop: its build's first step gone by unseen (a
                                          * late frame), or the chain left: the loop's end as ever) */
        brk_status_t bs;
        uint32_t need = build_bars ? 16u * build_bars : 1u;
        brk_status(&bs);
        if ((ch_drow < 8 ? ch_run : bch_run) < 0 || (int16_t)(uint16_t)(ch_dt - need - bs.play_pos) <= 0) {
            ch_dm = 0u;
            ch_drow = -1;
        }
    }
    ch_nrow = ch_run >= 0 ? (int8_t)chain_after(set2.chn, (uint32_t)ch_run, (uint32_t)ch_pos) : (int8_t)-1;
    ch_next = ch_nrow >= 0 && ch_nrow != ch_pos ? (int32_t)set2.chn[ch_run][ch_nrow] - 1 : -1;
}
/* (8 Dec 2026, FLEXOR: "quand je mets sur pause, si je suis en train d'utiliser une chaîne ... il faudra revenir sur le
 * premier pattern. Comme ça, quand je relance, ça relance la chaîne"): stopped while a chain still plays (the one picked,
 * not left since), back to its first place: the patterns' and BRK SEQ's alike */
static void chain_stop_poll(int playing)
{
    static int was;
    int32_t r;
    if (was && !playing) {
        ch_drow = -1;
        if (ch_run >= 0 && (r = chain_after(set2.chn, (uint32_t)ch_run, 7u)) >= 0 && r != ch_pos &&
            pat_go((uint32_t)set2.chn[ch_run][r] - 1u)) {
            pat_apply();
            ch_pos = (int8_t)r;
            ch_seen = (int32_t)pat_cur();
            pat_next = -1;
        }
        if (bch_run >= 0 && (r = chain_after(kfxm.bchn, (uint32_t)bch_run, 7u)) >= 0) {
            pl_next = 0xFFu;
            bch_arm = 0u;
            bch_bars = 0u;
            if (r != bch_pos) {
                set2.pl_cur = (uint8_t)(kfxm.bchn[bch_run][r] - 1u);
                poly_push();
            }
            bch_pos = (int8_t)r;
        }
        bch_at = 0xFFF0u;                /* (its bars counted afresh from PLAY) */
        ui.redraw |= RG_HEAD | RG_BLOCKS;
    }
    was = playing;
}
static void chain_value(int i, char *t)
{
    uint32_t v = (CHN_BRK ? kfxm.bchn : set2.chn)[chn_c & 7u][chn_r & 7u];
    t[0] = 0;
    if (i == 0)
        chain_name(t, CHN_BRK, chn_c);
    else if (i == 1)
        int_text((int32_t)chn_r + 1, t);
    else if (i == 2) {
        if (!v)
            text_cat(t, "-");
        else if (CHN_BRK)
            pl_name(v - 1u, t);
        else {
            t[0] = 'P';
            int_text((int32_t)v, t + 1);
        }
    }
}
static void chain_turn(int i, int32_t d)
{
    int dir = d > 0 ? 1 : -1;
    if (i == 0)
        chn_c = (uint8_t)((chn_c + 8 + dir) & 7);
    else if (i == 1)
        chn_r = (uint8_t)((chn_r + 8 + dir) & 7);
    else if (i == 2 && CHN_BRK) {        /* (in BRK SEQ's wheel order, - first) */
        uint8_t *c = &kfxm.bchn[chn_c & 7u][chn_r & 7u];
        int32_t w = *c ? (int32_t)pl_pos(*c - 1u) + 1 : 0;
        w += dir;
        w = w < 0 ? 0 : w > (int32_t)PL_WHEEL ? (int32_t)PL_WHEEL : w;
        *c = (uint8_t)(w ? pl_ord((uint32_t)w - 1u) + 1u : 0u);
        set_dirty = 1u;
    } else if (i == 2) {
        int32_t v = (int32_t)set2.chn[chn_c & 7u][chn_r & 7u] + d;
        uint32_t was = chain_count(chn_c);
        char t[24], n[8];
        set2.chn[chn_c & 7u][chn_r & 7u] = (uint8_t)(v < 0 ? 0 : v > (int32_t)NPAT_ALL ? (int32_t)NPAT_ALL : v);
        set_dirty = 1u;
        if (chain_count(chn_c) != was) { /* (15 Dec 2026: 4 or 8 patterns to play) */
            chain_name(t, 0, chn_c);
            text_cat(t, " ");
            int_text((int32_t)chain_count(chn_c), n);
            text_cat(t, n);
            text_cat(t, " PATTERNS");
            app_say(t, chain_ok(chn_c) ? "READY TO PLAY" : "PLAYS WITH 4 OR 8");
        }
    }
}
static void chain_algo(int32_t d)        /* (ALGORITHM: the places in turn, a chain after the other) */
{
    uint32_t k = (uint32_t)(chn_c * 8u + chn_r) + (d > 0 ? 1u : 63u);
    chn_c = (uint8_t)((k >> 3) & 7u);
    chn_r = (uint8_t)(k & 7u);
    app_say(CHN_BRK ? "BRK CHAIN" : "CHAIN", "");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void chain_picture(void)          /* the 8 x 8 grid: the place edited framed, the chain playing lit, its place
                                          * playing in the highlight, the next amber */
{
    uint32_t c, r;
    int brk = CHN_BRK;
    int32_t run = brk ? bch_run : ch_run, pos = brk ? bch_pos : ch_pos, nx = brk ? bch_nrow : ch_nrow;
    char t[12];
    for (c = 0u; c < 8u; c++) {
        int32_t x = 1 + (int32_t)c * 30;
        chain_name(t, brk, c);
        cv_text(x + (28 - text_w(&FONT_XS, t)) / 2, 2, &FONT_XS, t, (int32_t)c == run ? C_HI
                : brk || chain_ok(c) || !chain_count(c) ? C_GRAY : C_LINE);   /* (15 Dec 2026: a pattern chain
                                          * that can't play, not 4 or 8, dim) */
        for (r = 0u; r < 8u; r++) {
            int32_t y = 16 + (int32_t)r * 16;
            uint32_t v = (brk ? kfxm.bchn : set2.chn)[c][r];
            int now = (int32_t)c == run && (int32_t)r == pos, nxt = (int32_t)c == run && (int32_t)r == nx && nx != pos;
            uint16_t bg = now ? C_HI : nxt ? C_AMB : v ? C_BLOCK : C_BLACK;
            if (v || now)
                cv_rect(x, y, 28, 14, bg);
            else
                cv_rect(x + 10, y + 7, 8, 1, C_LINE);
            if (c == chn_c && r == chn_r) {
                cv_frame(x - 1, y - 1, 30, 16, C_WHITE);
            }
            if (v) {
                uint32_t n;
                if (brk)
                    pl_name(v - 1u, t);
                else {
                    t[0] = 'P';
                    int_text((int32_t)v, t + 1);
                }
                for (n = 0u; t[n]; n++)
                    ;
                while (n > 1u && text_w(&FONT_T, t) > 27)   /* (a preset's long name cut to the cell) */
                    t[--n] = 0;
                cv_text(x + (28 - text_w(&FONT_T, t)) / 2, y + 1, &FONT_T, t, now || nxt ? C_BLACK : C_WHITE);
            }
        }
    }
}
static void track_value(int i, char *t)
{
    const track_t *tr = trk_now();
    char r[6];
    t[0] = 0;
    if (ui.tpage >= 8u && !RST_ON) {     /* (8 Dec 2026: CHAIN, BRK CHAIN) */
        chain_value(i, t);
        return;
    }
    if (RST_ON) {                        /* RESET (GLO): what, and K2-K4: the clicks */
        if (i == 3)                      /* (LOAF BREAKER, 0.239, FLEXOR: K4 what, K2 the clicks, then GLO) */
            text_cat(t, RST_NAME[ui.rst_sel % NRST]);
        else if (i == 1)
            text_cat(t, rst_cool() ? "DONE" : rst_asking() ? "PRESS GLO" : rst_live() ? "MORE!" : "TURN x5");
        return;
    }
    if (ui.tpage == 7u) {                /* (0.9.58, FLEXOR: DROPS: K1 the drop selected, K2-K4 its BUILD, STYLE and
                                          * AFTER DROP, as DROP's and BUILD's knobs) */
        static const uint8_t PG[4] = {7u, 2u, 4u, 2u}, KN[4] = {0u, 0u, 0u, 1u};
        if (i == 0) {
            text_cat(t, "DROP ");
            int_text((int32_t)drop_sel() + 1, t + 5);
            return;
        }
        ui.tpage = PG[i & 3];
        track_value((int)KN[i & 3], t);
        ui.tpage = 7u;
        return;
    }
    if (ui.tpage == 6u) {                /* (0.9.50, FLEXOR: BREAK, the break in the build: STILL or ROLL, and from when) */
        if (i == 0)
            text_cat(t, BROLL_NAME[bk_broll() & 1u]);
        else if (i == 1)
            text_cat(t, bk_broll() & 1u ? BFROM_NAME[(bk_broll() >> 2) % 3u] : "-");
        else if (i == 2)                 /* (0.9.58: what the GAP keeps, this drop's) */
            text_cat(t, GAPM_NAME[steps.dm[drop_sel()][11] & 3u]);
        return;
    }
    if (ui.tpage == 4u) {                /* BUILD: its style, its filter, its noise, the gap before the drop */
        if (i == 0)
            text_cat(t, DS_NAME[set.drop_style % DS_N]);
        else if (i == 1)
            text_cat(t, SWEEP_NAME[set.drop_sweep & 3u]);
        else if (i == 2) {
            if (!set.drop_riser)
                text_cat(t, "OFF");
            else {
                int_text(set.drop_riser * 2u, t);
                text_cat(t, "%");
            }
        } else {
            static const char *const G[6] = {"NONE", "1/16", "1/8", "1 BEAT", "1/2 BAR", "1 BAR"};
            text_cat(t, G[set.drop_gap % 6u]);
        }
        return;
    }
    if (ui.tpage == 2u) {                /* DROP */
        if (i == 0) {
            uint32_t b = DROP_BARS[set.drop_bars % 5u];
            if (!b)
                text_cat(t, "NONE");
            else {
                int_text((int32_t)b, t);
                text_cat(t, b > 1u ? " BARS" : " BAR");
            }
        } else if (i == 1) {
            if (set.drop_after == DROP_SAME)
                text_cat(t, "SAME");
            else if (!set.drop_after)
                text_cat(t, "NEXT");
            else {
                t[0] = 'P';
                int_text(set.drop_after, t + 1);
            }
        } else if (i == 2) {             /* (29 Nov 2026, FLEXOR: K3 AFTER DROP KICK) */
            if (!drop_akick())
                text_cat(t, "SAME");
            else {
                text_cat(t, "KICK ");
                int_text((int32_t)drop_akick(), t + 5);
            }
        } else if (i == 3) {             /* (29 Nov 2026, FLEXOR: AFTER DROP BREAK on K4; K3's CRASH on PRESETS) */
            if (set.drop_brk == DBRK_NEXT)
                text_cat(t, "NEXT");
            else if (!set.drop_brk || set.drop_brk > n_breaks)
                text_cat(t, "SAME");
            else
                text_cat(t, break_name(set.drop_brk - 1u));
        }
        return;
    }
    if (LB_CUSTOM)                       /* (the CUSTOM: no TRACKS, no PLAY) */
        return;
    if (ui.tpage == 1u) {                /* PLAY */
        if (i == 0) {
            text_cat(t, "TRACK ");
            int_text((int32_t)set.trk + 1, t + 6);
        } else if (i == 1)
            int_text((int32_t)TRK_FROM + 1, t);
        else if (i == 2)
            text_cat(t, TRK_END_NAME[tr->end % 3u]);
        return;
    }
    if (i == 0) {                        /* TRACKS: the item's kick (LOAF BREAKER; the item: ALGORITHM) */
        if (!trk_is_pat(tr, ui.trk_cur) && tr->it[ui.trk_cur % TRK_ITEMS] != TI_DROP)
            text_cat(t, "-");
        else if (!*trk_kick(ui.trk_cur))
            text_cat(t, "SAME");
        else {
            text_cat(t, "KICK ");
            int_text((int32_t)*trk_kick(ui.trk_cur), t + 5);
        }
    }
    else if (i == 1)
        trk_item_text(tr, ui.trk_cur % TRK_ITEMS, t, r);
    else if (i == 2) {
        if (tr->it[ui.trk_cur % TRK_ITEMS] != TI_END && tr->it[ui.trk_cur % TRK_ITEMS] != TI_DROP &&
            tr->it[ui.trk_cur % TRK_ITEMS] != TI_GAP) {
            text_cat(t, "X");
            int_text(tr->rep[ui.trk_cur % TRK_ITEMS], t + 1);
        } else if (tr->it[ui.trk_cur % TRK_ITEMS] == TI_DROP)
            text_cat(t, *trk_brk(ui.trk_cur) & 1u ? "ON" : "OFF");
        else
            text_cat(t, "-");
    } else if (tr->it[ui.trk_cur % TRK_ITEMS] == TI_DROP)
        text_cat(t, GAPM_NAME[*trk_brk(ui.trk_cur) >> 1 & 3u]);
    else if (!trk_is_pat(tr, ui.trk_cur))
        text_cat(t, "-");
    else if (!*trk_brk(ui.trk_cur) || *trk_brk(ui.trk_cur) > n_breaks)
        text_cat(t, "SAME");
    else
        text_cat(t, break_name(*trk_brk(ui.trk_cur) - 1u));
}
static void track_say(int i)             /* the knob turned, on the strip */
{
    static const char *const N[NTPART][4] = {{"KICK", "PUT", "LOOPS", "BREAK"}, {"PLAY", "FROM ITEM", "AT THE END", ""},
                                        {"BUILD", "AFTER DROP PATTERN", "AFTER DROP KICK", "AFTER DROP BREAK"}, {"", "", "", ""},
                                        {"BUILD STYLE", "SWEEP", "RISER", "GAP"}, {"RESET", "RESET", "RESET", "RESET"},
                                        {"BREAK", "ROLL FROM", "GAP KEEPS", ""}, {"DROP", "BUILD", "BUILD STYLE", "AFTER DROP PATTERN"},
                                        {"CHAIN", "STEP", "PATTERN", ""}, {"BRK CHAIN", "STEP", "BRK PATTERN", ""}};
    char t[20];
    track_value(i, t);
    int drp = !ui.tpage && trk_now()->it[ui.trk_cur % TRK_ITEMS] == TI_DROP;
    app_say(drp && i == 2 ? "STUTTER" : drp && i == 3 ? "GAP KEEPS" : N[ui.tpage % NTPART][i & 3], t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* LOAF BREAKER (FLEXOR, 11 Nov 2026): BEGINNER's SONG keeps each part's essentials: TRACKS the item's pattern (K2)
 * and its loops (K3); PLAY the track (K1); DROP the build's length (K1); BUILD its style (K1). The rest as it was set */
static int trk_knob_ok(int i)            /* (0.9.22, FLEXOR: BEGINNER's SONG whole, as EXPERT's: every knob, ALGORITHM
                                          * the items, PRESETS' BUILD KICK and TEMPO RISE) */
{
    (void)i;
    return 1;
}
static void track_turn(int i, int32_t d)
{
    track_t *t = trk_now();
    uint32_t c = ui.trk_cur % TRK_ITEMS;
    int dir = d > 0 ? 1 : -1;
    if (ui.tpage >= 8u && !RST_ON) {     /* (8 Dec 2026: CHAIN, BRK CHAIN) */
        chain_turn(i, d);
        track_say(i);
        return;
    }
    if (RST_ON) {                        /* RESET (GLO): K1 (or ALGORITHM) what; K2, K3 or K4 turned RST_TURNS clicks:
                                          * done (then 3 s of nothing: the clicks past the last don't count) */
        if (rst_cool())
            return;
        if (i == 3)                      /* (LOAF BREAKER, 0.239, FLEXOR: K4 what; K2 alone the clicks, then GLO asked) */
            reset_pick(d);
        else if (i == 1) {
            uint32_t n = (uint32_t)(d < 0 ? -d : d);
            if (rst_asking())            /* (asked already: another turn, no harm) */
                return;
            if (!rst_live())
                ui.rst_n = 0u;
            ui.rst_n = (uint8_t)(ui.rst_n + n < RST_TURNS ? ui.rst_n + n : RST_TURNS);
            ui.rst_arm = plat_ms() | 1u;
            if (ui.rst_n >= RST_TURNS) {
                ui.rst_n = 0u;
                ui.rst_arm = 0u;
                ui.rst_ask = plat_ms() | 1u;
                app_say(RST_NAME[ui.rst_sel % NRST], "PRESS GLO TO RESET");
            } else {
                char t[16] = "TURN: ";
                int_text((int32_t)ui.rst_n, t + 6);
                text_cat(t, " / 5");
                app_say(RST_NAME[ui.rst_sel % NRST], t);
            }
        }
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (!trk_knob_ok(i)) {
        easy_no(knob_name(i));           /* (BEGINNER: not this one) */
        return;
    }
    if (ui.tpage == 7u) {                /* (0.9.58: DROPS: K1 the drop; K2-K4 its BUILD, STYLE, AFTER DROP) */
        static const uint8_t PG[4] = {7u, 2u, 4u, 2u}, KN[4] = {0u, 0u, 0u, 1u};
        if (i == 0) {
            drop_go((uint32_t)clamp((int32_t)drop_sel() + dir, 0, (int32_t)NDROPS - 1));
            set_dirty = 1u;
            track_say(0);
            return;
        }
        ui.tpage = PG[i & 3];
        track_turn((int)KN[i & 3], d);
        ui.tpage = 7u;
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (ui.tpage == 6u && i == 2) {      /* (0.9.58: BREAK K3, what this drop's GAP keeps: NOTHING, BREAK, DRUMS, ECHOES;
                                          * a track's DROP item's own K4 first) */
        uint8_t *g = &steps.dm[drop_sel()][11];
        *g = (uint8_t)clamp((int32_t)(*g & 3u) + dir, 0, 3);
        set_dirty = 1u;
        track_say(2);
        return;
    }
    if (ui.tpage == 6u) {                /* BREAK */
        uint32_t v = bk_broll();
        if (i == 0)
            v = (v & ~1u) | (dir > 0 ? 1u : 0u);
        else if (i == 1 && v & 1u)
            v = (v & ~12u) | (uint32_t)clamp((int32_t)(v >> 2 & 3u) + dir, 0, 2) << 2;
        else
            return;
        set.bkeys.bk[BK_BROLL] = (uint8_t)(0xE0u | v);
        set_dirty = 1u;
        track_say(i);
        return;
    }
    if (ui.tpage == 4u) {                /* BUILD */
        if (i == 0)
            set.drop_style = (uint8_t)clamp((int32_t)set.drop_style + dir, 0, DS_N - 1);
        else if (i == 1)
            set.drop_sweep = (uint8_t)clamp((int32_t)set.drop_sweep + dir, 0, 3);
        else if (i == 2)
            set.drop_riser = (uint8_t)clamp((int32_t)set.drop_riser + d * 5, 0, 100);
        else
            set.drop_gap = (uint8_t)clamp((int32_t)set.drop_gap + dir, 0, 5);
        changed();
        track_say(i);
        return;
    }
    if (ui.tpage == 2u) {
        if (i == 0)
            set.drop_bars = (uint8_t)clamp((int32_t)set.drop_bars + dir, 0, 4);
        else if (i == 1)
        {                                /* (0.9.55, FLEXOR: SAME left of NEXT, then P1..P64) */
            int32_t p = set.drop_after == DROP_SAME ? -1 : (int32_t)set.drop_after;
            p = clamp(p + dir, -1, (int32_t)NPAT_ALL);
            set.drop_after = (uint8_t)(p < 0 ? (int32_t)DROP_SAME : p);
        }
        else if (i == 3) {               /* (0.9.71, FLEXOR: SAME, NEXT, then each break, as AFTER DROP; K4 since 29 Nov
                                          * 2026, the CRASH on PRESETS) */
            int32_t p = set.drop_brk == DBRK_NEXT ? 1 : set.drop_brk && set.drop_brk <= n_breaks ? set.drop_brk + 1 : 0;
            p = clamp(p + dir, 0, (int32_t)n_breaks + 1);
            set.drop_brk = (uint8_t)(p == 1 ? (int32_t)DBRK_NEXT : p > 1 ? p - 1 : 0);
        } else                           /* (K3 AFTER DROP KICK: SAME, KICK 1-20) */
            set.drop_accel = (uint8_t)(AKICK_TAG | (uint32_t)clamp((int32_t)drop_akick() + dir, 0, (int32_t)KICK_MEMS));
        changed();
    } else if (LB_CUSTOM) {
        return;
    } else if (ui.tpage == 1u) {
        if (i == 0) {
            set.trk = (uint8_t)clamp((int32_t)set.trk + dir, 0, (int32_t)NTRACKS - 1);
            changed();
        } else if (i == 1) {
            uint32_t n = trk_len(t);
            TRK_FROM = (uint8_t)clamp((int32_t)TRK_FROM + dir, 0, n ? (int32_t)n - 1 : 0);
            set_dirty = 1u;
        } else if (i == 2) {
            t->end = (uint8_t)clamp((int32_t)t->end + dir, 0, 2);
            set_dirty = 1u;
        } else
            return;
    } else {
        if (i < 0) {                     /* (ALGORITHM) the item: up to the one after the last */
            uint32_t n = trk_len(t);
            char s[8];
            ui.trk_cur = (uint8_t)clamp((int32_t)c + dir, 0, (int32_t)(n < TRK_ITEMS ? n : TRK_ITEMS - 1u));
            int_text((int32_t)ui.trk_cur + 1, s);
            app_say("ITEM", s);
            ui.redraw |= RG_BLOCKS | RG_FOOT;
            return;
        } else if (i == 0) {             /* LOAF BREAKER: K1 the item's kick: SAME (the one playing), KICK 1..10; a
                                          * DROP's: its build's (back at the drop) */
            if (!trk_is_pat(t, c) && t->it[c] != TI_DROP)
                return;
            *trk_kick(c) = (uint8_t)clamp((int32_t)*trk_kick(c) + dir, 0, (int32_t)KICK_MEMS);
        } else if (i == 1) {             /* END, EMPTY, DROP, P1..P64 (LOAF BREAKER: DROP just left of P1, the 64
                                          * past; EMPTY left of it, a case emptied: gone with one more turn left, or
                                          * ENV held) */
            static uint32_t del_t;       /* (0.9.26, FLEXOR: an item deleted, K2 left does nothing until the knob has
                                          * rested 0.7 s, each turn meanwhile counted again: the next item,
                                          * moved into its place, not deleted too by a hard turn) */
            if (dir < 0 && del_t && plat_ms() - del_t < 700u) {
                del_t = plat_ms() | 1u;
                return;
            }
            uint32_t dn = *trk_brk(c) >> 3 & 15u;
            int32_t v = t->it[c] == TI_DROP ? (dn ? 1 + (int32_t)dn : 2 + (int32_t)NDROPS) : t->it[c] == TI_GAP ? 1 :
                        t->it[c] == TI_END ? 0 : (int32_t)t->it[c] + 2 + (int32_t)NDROPS;   /* (0.9.58: END, EMPTY, DROP
                                          * 1-8, DROP (the one selected: just left of P1, as ever), the patterns) */
            v = clamp(v + (t->it[c] == TI_END && dir > 0 ? 3 + (int32_t)NDROPS : dir), 0, (int32_t)NPAT_ALL + 2 + (int32_t)NDROPS);   /* (the END: P1 at once) */
            if (v == 0 && trk_len(t) > c + 1u) {   /* (an END inside: the items after it moved up, the item gone) */
                uint32_t k;
                for (k = c; k + 1u < TRK_ITEMS; k++) {
                    t->it[k] = t->it[k + 1u];
                    t->rep[k] = t->rep[k + 1u];
                    *trk_brk(k) = *trk_brk(k + 1u);
                    *trk_kick(k) = *trk_kick(k + 1u);
                }
                t->it[TRK_ITEMS - 1u] = TI_END;
                *trk_brk(TRK_ITEMS - 1u) = *trk_kick(TRK_ITEMS - 1u) = 0u;
                if (TRK_FROM > c)        /* (the first item: where it was) */
                    TRK_FROM--;
                app_say("ITEM", "DELETED");
                del_t = plat_ms() | 1u;
                set_dirty = 1u;
                ui.redraw |= RG_BLOCKS | RG_FOOT;
                return;
            }
            if (t->it[c] == TI_END && v && c > trk_len(t))
                return;
            if ((v >= 2 && v <= 2 + (int32_t)NDROPS) != (t->it[c] == TI_DROP))
                *trk_brk(c) = 0u;        /* (a DROP's byte its STUTTER, a pattern's its break: neither carried over) */
            if (v >= 2 && v <= 2 + (int32_t)NDROPS)   /* (0.9.58: its drop, bits 3-6: 1..8, 0 the one selected) */
                *trk_brk(c) = (uint8_t)((*trk_brk(c) & 7u) | (uint32_t)(v < 2 + (int32_t)NDROPS ? v - 1 : 0) << 3);
            t->it[c] = v >= 2 && v <= 2 + (int32_t)NDROPS ? TI_DROP : v == 1 ? TI_GAP : v == 0 ? TI_END
                       : (uint8_t)(v - 2 - (int32_t)NDROPS);
            if (!t->rep[c])
                t->rep[c] = 1u;
        } else if (i == 2) {
            if (t->it[c] == TI_DROP) {   /* (0.9.26, FLEXOR: a DROP's K3 its STUTTER, right ON, left OFF) */
                *trk_brk(c) = (uint8_t)((*trk_brk(c) & ~1u) | (dir > 0 ? 1u : 0u));
                set_dirty = 1u;
                track_say(2);
                return;
            }
            if (t->it[c] == TI_END || t->it[c] == TI_GAP)
                return;
            t->rep[c] = (uint8_t)clamp((int32_t)t->rep[c] + dir, 1, 16);
        } else if (t->it[c] == TI_DROP) {   /* (0.9.26, FLEXOR: a DROP's K4, what its GAP keeps: NOTHING, BREAK,
                                          * DRUMS, ECHOES; the GAP's length BUILD's K4) */
            *trk_brk(c) = (uint8_t)((*trk_brk(c) & ~6u) |
                                    (uint32_t)clamp((int32_t)(*trk_brk(c) >> 1 & 3u) + dir, 0, 3) << 1);   /* (its drop kept) */
            set_dirty = 1u;
            if (!set.drop_gap) {
                app_say("NO GAP YET", "SONG > BUILD: K4 GAP");
                ui.redraw |= RG_BLOCKS | RG_FOOT;
                return;
            }
        } else {                         /* (LOAF BREAKER: K4 the item's break; the END on PLAY's K3) */
            if (!trk_is_pat(t, c))
                return;
            *trk_brk(c) = (uint8_t)clamp((int32_t)*trk_brk(c) + dir, 0, (int32_t)n_breaks);
        }
        set_dirty = 1u;
    }
    track_say(i);
}
/* PRESETS on ENV: the track (TRACKS and PLAY the same) */
static void track_pick(int32_t d)
{
    set.trk = (uint8_t)clamp((int32_t)set.trk + (d > 0 ? 1 : -1), 0, (int32_t)NTRACKS - 1);
    ui.trk_cur = 0u;
    changed();
    say_int("TRACK", (int32_t)set.trk + 1, "");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* LOAF BREAKER: TRACKS, SEL + PLAY: the item edited is where PLAY starts the track (again on it: from the first) */
static void track_from_here(void)
{
    const track_t *t = trk_now();
    uint32_t c = ui.trk_cur % TRK_ITEMS;
    if (c >= trk_len(t)) {
        app_say("START", "PAST THE END");
        return;
    }
    TRK_FROM = (uint8_t)(TRK_FROM == c ? 0u : c);
    set_dirty = 1u;
    say_int("START AT ITEM", (int32_t)TRK_FROM + 1, "");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* (0.9.80, FLEXOR: the white keys no longer pick on SONG (TRACKS' pattern, PLAY's track, DROP BANK's drop): unnumbered,
 * a wrong one is too easy; the knobs do it, the keys play the slices) */
/* ENV held on TRACKS: the items after the one edited one place right, a gap after it (the one edited stays where it
 * is); the gap edited with K2 (a pattern or a DROP; K2 left: the gap gone again). Played past if left.
 * ENV held on a gap: it goes, the items on its sides closed up */
static void track_gap(void)
{
    track_t *t = trk_now();
    uint32_t n = trk_len(t), c = ui.trk_cur % TRK_ITEMS, k;
    if (c < n && t->it[c] == TI_GAP) {   /* (on a space: it goes, the items on each side close up, the cursor on the
                                          * one before) */
        for (k = c; k + 1u < TRK_ITEMS; k++) {
            t->it[k] = t->it[k + 1u];
            t->rep[k] = t->rep[k + 1u];
            *trk_brk(k) = *trk_brk(k + 1u);
            *trk_kick(k) = *trk_kick(k + 1u);
        }
        t->it[TRK_ITEMS - 1u] = TI_END;
        *trk_brk(TRK_ITEMS - 1u) = *trk_kick(TRK_ITEMS - 1u) = 0u;
        if (ui.trk_on && ui.trk_pos > c)
            ui.trk_pos--;
        if (ui.trk_drop != 0xFFu && ui.trk_drop > c)
            ui.trk_drop--;
        if (TRK_FROM > c)
            TRK_FROM--;
        ui.trk_cur = (uint8_t)(c ? c - 1u : 0u);
        set_dirty = 1u;
        app_say("SPACE", "REMOVED");
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (c >= n) {
        app_say("SPACE", "NOTHING AFTER");
        return;
    }
    if (n >= TRK_ITEMS) {
        app_say("SPACE", "TRACK FULL");
        return;
    }
    for (k = n; k > c + 1u; k--) {       /* (the END too, once there is room for it) */
        t->it[k] = t->it[k - 1u];
        t->rep[k] = t->rep[k - 1u];
        *trk_brk(k) = *trk_brk(k - 1u);
        *trk_kick(k) = *trk_kick(k - 1u);
    }
    t->it[c + 1u] = TI_GAP;
    t->rep[c + 1u] = 0u;
    *trk_brk(c + 1u) = *trk_kick(c + 1u) = 0u;
    ui.trk_cur = (uint8_t)(c + 1u);
    if (ui.trk_on && ui.trk_pos > c && ui.trk_pos + 1u < TRK_ITEMS)
        ui.trk_pos++;                    /* (a track playing: on where it was) */
    if (ui.trk_drop != 0xFFu && ui.trk_drop > c && ui.trk_drop + 1u < TRK_ITEMS)
        ui.trk_drop++;
    if (TRK_FROM > c && TRK_FROM + 1u < TRK_ITEMS)
        TRK_FROM++;
    set_dirty = 1u;
    say_int("SPACE AT", (int32_t)c + 2, "");
    app_say(ui.msg[0], "K2: A PATTERN");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}

/* the picture, y 44..191 (148 rows, drawn in strips): TRACKS and PLAY the track's items in four rows of eight (a
 * pattern "P3" and its loops "X4", a DROP lit amber, the END), the item edited (TRACKS) or played from (PLAY)
 * outlined, the one playing lit; above them the track, its length and what it does at its end. DROP: its four
 * settings, large */
#define TK_GY 22                         /* the items' grid begins */
#define TK_CH 31                         /* a row of items */
/* LOAF BREAKER: ENV's PLAY, a radio: the stations (the tracks 1-8) on a lit dial, the needle gliding to the one K1
 * tunes, a big knob turned to it, the station's name and what it plays, PRESS PLAY blinking (ON AIR while it plays) and
 * the speaker's grille */
static void radio_disc(int32_t cx, int32_t cy, int32_t r, uint16_t c)   /* a filled circle */
{                                        /* (18 Dec 2026: its rows in this strip alone, each half-width w from the row
                                          * before's, the largest with w * w + y * y <= r * r as ever, not counted from 0) */
    int32_t y = -r, y1 = r, w = 0;
    if (y < cv_y0 - cv_oy - cy)
        y = cv_y0 - cv_oy - cy;
    if (y1 > cv_y1 - 1 - cv_oy - cy)
        y1 = cv_y1 - 1 - cv_oy - cy;
    for (; y <= y1; y++) {
        while ((w + 1) * (w + 1) + y * y <= r * r)
            w++;
        while (w > 0 && w * w + y * y > r * r)
            w--;
        cv_rect(cx - w, cy + y, 2 * w + 1, 1, c);
    }
}
static void radio_picture(void)
{
    const track_t *t = trk_now();
    uint32_t i, n = trk_len(t), now = plat_ms();
    int32_t x, k;
    float a;
    char s[24], u[8];
    int on_air = ui.trk_on && 1;
    /* the dial: a lit window, a scale, the stations */
    cv_rect(6, 2, 228, 44, C_BLOCK);
    cv_rect(10, 6, 220, 36, RGB(40, 26, 12));
    for (x = 0; x <= 56; x++) {          /* (the scale's ticks, the long ones the stations) */
        int32_t px = 20 + x * 200 / 56, lng = !(x % 8);
        cv_rect(px, lng ? 22 : 26, 1, lng ? 12 : 5, lng ? C_AMB : RGB(120, 80, 40));
    }
    for (i = 0; i < NTRACKS; i++) {
        int32_t px = 20 + (int32_t)i * 200 / 7;
        s[0] = (char)('1' + i);
        s[1] = 0;
        cv_text(px - 2, 8, &FONT_XS, s, i == set.trk % NTRACKS ? C_WHITE : trk_len(&pats.trk[i]) ? C_AMB
                : RGB(110, 70, 35));
    }
    x = 20 + (int32_t)(ui.radio * 200.0f / 7.0f + 0.5f);
    cv_rect(x - 1, 7, 3, 34, C_HI);      /* the needle */
    cv_rect(x, 7, 1, 34, C_WHITE);
    /* the knob: a dark ring, its face, a line to where it points (-135..+135 degrees over the eight) */
    radio_disc(42, 100, 30, C_BLOCK);
    radio_disc(42, 100, 25, RGB(70, 70, 78));
    radio_disc(42, 100, 21, RGB(110, 110, 120));
    a = (-0.375f + 0.75f * ui.radio / 7.0f);   /* (turns from straight up) */
    for (k = 6; k <= 20; k++)
        cv_rect(42 + (int32_t)((float)k * brk_sin_turns(a)), 100 - (int32_t)((float)k * brk_sin_turns(a + 0.25f)), 3,
                3, C_HI);
    for (k = 0; k < 9; k++) {            /* (its marks around) */
        float b = -0.375f + 0.75f * (float)k / 8.0f;
        cv_rect(42 + (int32_t)(34.0f * brk_sin_turns(b)), 100 - (int32_t)(34.0f * brk_sin_turns(b + 0.25f)), 2, 2,
                C_GRAY);
    }
    cv_text(26, 136, &FONT_XS, "TUNING", C_GRAY);
    /* the station */
    s[0] = 0;
    text_cat(s, "TRACK ");
    int_text((int32_t)set.trk + 1, s + 6);
    cv_text(86, 56, &FONT_B, s, C_WHITE);
    s[0] = 0;
    int_text((int32_t)trk_bars(t), s);
    text_cat(s, " BARS  ");
    int_text((int32_t)n, u);
    text_cat(s, u);
    text_cat(s, n == 1u ? " ITEM" : " ITEMS");
    cv_text(86, 78, &FONT_XS, n ? s : "EMPTY: MAKE IT ON TRACKS", C_GRAY);
    s[0] = 0;
    text_cat(s, "FROM ");
    int_text((int32_t)TRK_FROM + 1, u);
    text_cat(s, u);
    text_cat(s, "  ");
    text_cat(s, TRK_END_NAME[t->end % 3u]);
    cv_text(86, 90, &FONT_XS, s, C_GRAY);
    if (on_air)                          /* ON AIR, or PRESS PLAY blinking */
        cv_text(86, 106, &FONT_T, (now / 400u) & 1u ? "ON AIR" : "", C_HI);
    else if (n)
        cv_text(86, 106, &FONT_T, (now / 500u) & 1u ? "PRESS PLAY" : "", C_HI);
    for (k = 0; k < 4; k++)              /* the speaker's grille */
        for (x = 0; x < 24; x++)
            cv_rect(88 + x * 6, 124 + k * 6, 2, 2, RGB(60, 60, 66));
}
static void track_picture(int32_t top)
{
    const track_t *t = trk_now();
    uint32_t i, n = trk_len(t);
    char s[20], r[8];
    cv_oy = -top;
    if (ui.tpage >= 8u && !RST_ON) {     /* (8 Dec 2026: CHAIN, BRK CHAIN) */
        chain_picture();
        cv_oy = 0;
        return;
    }
    if (RST_ON) {                        /* RESET (GLO): the list (K4), what it puts back, the clicks */
        uint32_t w = ui.rst_sel % NRST;
        uint32_t on = rst_live() ? ui.rst_n : 0u;
        {                                /* (five at a time, the one picked kept in view) */
            uint32_t first = w < 2u ? 0u : w + 3u > NRST ? NRST - 5u : w - 2u;
            for (i = first; i < first + 5u && i < NRST; i++) {
                int32_t y = 6 + (int32_t)(i - first) * 20;
                cv_rect(6, y, 108, 17, i == w ? C_HI : C_BLOCK);
                cv_text(12, y + 2, &FONT_T, RST_NAME[i], i == w ? C_BLACK : C_GRAY);
            }
            if (first)                   /* (more above, more below) */
                cv_rect(116, 6, 2, 6, C_DIM);
            if (first + 5u < NRST)
                cv_rect(116, 92, 2, 6, C_DIM);
        }
        cv_text(124, 8, &FONT_XS, w == RST_WIPE ? (wiped ? "DONE: NOW INSTALL" : "ERASED FOR GOOD:")
                                                : "BACK TO THE START:", wiped && w == RST_WIPE ? C_HI : C_GRAY);
        {                                /* (what it puts back, in lines of ~18) */
            const char *p = RST_WHAT[w];
            int32_t y = 22;
            while (*p && y <= 82) {   /* (15 Dec 2026: the last line clear of the box under it) */
                char line[20];
                uint32_t n = 0u, cut = 0u;
                while (p[n] && n < 18u) {
                    if (p[n] == ' ')
                        cut = n;
                    n++;
                }
                if (p[n] && cut)
                    n = cut;
                memcpy(line, p, n);
                line[n] = 0;
                cv_text(124, y, &FONT_XS, line, C_WHITE);
                p += n;
                while (*p == ' ' || *p == ',')
                    p++;
                y += 12;
            }
        }
        {                                /* (LOAF BREAKER, 0.239: K2 five clicks, then GLO; just reset: DONE, the five
                                          * lit, the knobs at rest 3 s) */
            uint32_t done = rst_cool(), ask = rst_asking();
            cv_rect(6, 104, 148, 24, on || done || ask ? C_HI : C_BLOCK);
            cv_text(12, 110, &FONT_T, done ? "DONE  (WAIT 3 S)" : ask ? "PRESS GLO TO RESET" : on ? "KEEP TURNING K2"
                    : "TURN K2 x5, THEN GLO", on || done || ask ? C_BLACK : C_GRAY);
            for (i = 0; i < RST_TURNS; i++)  /* (the clicks so far: five boxes) */
                cv_rect(160 + (int32_t)i * 15, 106, 12, 20, done || ask || i < on ? C_HI : C_BLOCK);
        }
        cv_oy = 0;
        return;
    }
    if (ui.tpage == 7u) {                /* (0.9.58, FLEXOR: DROPS: the eight as cards, the one selected lit: its build,
                                          * its style, what comes after) */
        for (i = 0; i < NDROPS; i++) {
            uint8_t m[DM_N];
            static const char *const DS_SHORT[DS_N] = {"SNARE", "KICK", "KICK+SN", "STUTTER", "SWEEP", "RANDOM"};
            int32_t x = 4 + (int32_t)(i % 4u) * 58, y = 2 + (int32_t)(i / 4u) * 56;
            int on = i == drop_sel();
            uint32_t bars;
            memcpy(m, steps.dm[i], DM_N);
            if (on)
                dm_put(m);
            bars = DROP_BARS[m[0] % 5u];
            cv_rect(x, y, 55, 53, on ? C_HI : C_BLOCK);
            s[0] = 0;
            text_cat(s, "DROP ");
            int_text((int32_t)i + 1, s + 5);
            cv_text(x + 3, y + 2, &FONT_T, s, on ? C_BLACK : C_WHITE);
            s[0] = 0;
            if (bars) {
                int_text((int32_t)bars, s);
                text_cat(s, bars > 1u ? " BARS" : " BAR");
            } else
                text_cat(s, "NO BUILD");
            cv_text(x + 3, y + 15, &FONT_XS, s, on ? C_BLACK : C_GRAY);
            cv_text(x + 3, y + 26, &FONT_XS, DS_SHORT[m[5] % DS_N], on ? C_BLACK : C_GRAY);
            s[0] = 0;
            text_cat(s, "> ");
            if (m[1] == DROP_SAME)
                text_cat(s, "SAME");
            else if (!m[1])
                text_cat(s, "NEXT");
            else {
                text_cat(s, "P");
                int_text((int32_t)m[1], s + 3);
            }
            cv_text(x + 3, y + 37, &FONT_XS, s, on ? C_BLACK : C_GRAY);
        }
        cv_text(6, 116, &FONT_XS, "K1: PICK. SEL + ARP: COPY, PASTE", C_DIM);
        if (!LB_CUSTOM)                  /* (the CUSTOM has no TRACKS) */
            cv_text(6, 128, &FONT_XS, "TRACKS K2: A DROP ITEM'S DROP 1-8", C_DIM);
        cv_oy = 0;
        return;
    }
    if (ui.tpage == 2u || ui.tpage == 4u || ui.tpage == 6u) {   /* (0.9.58: whose these are: the drop selected) */
        s[0] = 0;
        text_cat(s, "DROP ");
        int_text((int32_t)drop_sel() + 1, s + 5);
        cv_text(236 - text_w(&FONT_T, s), 137, &FONT_T, s, C_AMB);
    }
    if (ui.tpage == 6u) {                /* BREAK: the break in the build, large */
        cv_text(10, 6, &FONT_XS, "THE BREAK IN THE BUILD", C_GRAY);
        track_value(0, s);
        cv_text(10, 17, &FONT_B, s, bk_broll() & 1u ? C_HI : C_WHITE);
        cv_text(10, 40, &FONT_XS, "ROLL FROM", C_GRAY);
        track_value(1, s);
        cv_text(10, 51, &FONT_B, s, C_WHITE);
        cv_text(134, 12, &FONT_XS, "STILL: IT PLAYS ON", C_GRAY);
        cv_text(134, 36, &FONT_XS, "ROLL: IT ROLLS ON", C_HI);
        cv_text(134, 48, &FONT_XS, "SHORTER AND", C_HI);
        cv_text(134, 60, &FONT_XS, "SHORTER, TO", C_HI);
        cv_text(134, 72, &FONT_XS, "THE DROP", C_HI);
        cv_text(134, 84, &FONT_XS, "(R8 R16 R32)", C_GRAY);
        cv_text(10, 104, &FONT_XS, "OVER ANY BUILD STYLE: THE DRUMS' ROLL", C_DIM);
        cv_text(10, 116, &FONT_XS, "GOES ON UNDER IT", C_DIM);
        cv_text(10, 130, &FONT_XS, "K3 GAP KEEPS", C_GRAY);   /* (0.9.58) */
        track_value(2, s);
        cv_text(82, 130, &FONT_XS, s, steps.dm[drop_sel()][11] & 3u ? C_HI : C_WHITE);
        cv_oy = 0;
        return;
    }
    if (ui.tpage == 4u) {                /* BUILD: its four settings, large */
        static const char *const N[4] = {"BUILD STYLE", "SWEEP", "RISER", "GAP BEFORE THE DROP"};
        for (i = 0; i < 4u; i++) {
            int32_t y = 6 + (int32_t)i * 34;
            cv_text(10, y, &FONT_XS, N[i], C_GRAY);
            track_value((int)i, s);
            cv_text(10, y + 11, &FONT_B, s, C_WHITE);
        }
        cv_text(134, 12, &FONT_XS, "RANDOM: EACH", C_HI);
        cv_text(134, 24, &FONT_XS, "BUILD PICKS ITS", C_HI);
        cv_text(134, 36, &FONT_XS, "OWN STYLE, SWEEP", C_HI);
        cv_text(134, 60, &FONT_XS, "STUTTER: THE", C_GRAY);
        cv_text(134, 72, &FONT_XS, "BREAK ROLLS INTO", C_GRAY);
        cv_text(134, 84, &FONT_XS, "THE DROP", C_GRAY);
        if (!LB_NOKICK) {                /* (LOAF BREAKER BREAK: no kick) */
            cv_text(134, 104, &FONT_XS, "PRESETS: BUILD KICK", C_GRAY);   /* (29 Nov 2026, FLEXOR: TEMPO RISE gone) */
            s[0] = 0;
            drop_kick_text(s);
            cv_text(134, 116, &FONT_XS, s, set.drop_kick ? C_HI : C_DIM);
        }
        cv_oy = 0;
        return;
    }
    if (ui.tpage == 2u) {
        static const char *const N[4] = {"BUILD", "AFTER DROP PATTERN", "AFTER DROP KICK", "AFTER DROP BREAK"};
        for (i = 0; i < 4u; i++) {
            int32_t y = 6 + (int32_t)i * 34;
            if (LB_NOKICK && i == 2u)    /* (LOAF BREAKER BREAK: no AFTER DROP KICK) */
                continue;
            cv_text(10, y, &FONT_XS, N[i], C_GRAY);
            track_value((int)i, s);
            cv_text(10, y + 11, &FONT_B, s, C_WHITE);
            cv_rect(120, y + 6, 1, 20, C_LINE);
        }
        cv_text(132, 12, &FONT_XS, "SEL + ENV: THE DROP", C_HI);
        cv_text(132, 26, &FONT_XS, "AT THE LOOP'S END", C_GRAY);
        cv_text(132, 46, &FONT_XS, "NONE: THE LOOP", C_GRAY);
        cv_text(132, 58, &FONT_XS, "PLAYING ENDS IN IT", C_GRAY);
        cv_text(132, 78, &FONT_XS, "SEL + ENV BUILDING:", C_GRAY);
        cv_text(132, 90, &FONT_XS, "DROP AT LOOP END", C_GRAY);
        cv_text(132, 110, &FONT_XS, "PRESETS: CRASH", C_GRAY);   /* (29 Nov 2026; BUILD KICK before) */
        s[0] = 0;
        if (set.drop_crash) {
            int_text(set.drop_crash, s);
            text_cat(s, "%");
        } else
            text_cat(s, "OFF");
        cv_text(132, 122, &FONT_XS, s, set.drop_crash ? C_HI : C_DIM);
        cv_oy = 0;
        return;
    }
    if (LB_CUSTOM || ui.tpage == 1u) {   /* PLAY: the radio (the CUSTOM: nothing else) */
        if (!LB_CUSTOM)
            radio_picture();
        cv_oy = 0;
        return;
    }
    s[0] = 0;
    text_cat(s, "TRACK ");
    int_text((int32_t)set.trk + 1, s + 6);
    cv_text(6, 2, &FONT_B, s, C_WHITE);
    s[0] = 0;
    int_text((int32_t)trk_bars(t), s);
    text_cat(s, " BARS  ");
    text_cat(s, TRK_END_NAME[t->end % 3u]);
    cv_text(234 - text_w(&FONT_XS, s), 6, &FONT_XS, s, C_GRAY);
    if (ui.trk_on && ui.tpage == 1u)
        cv_text(100, 6, &FONT_XS, "PLAYING", C_HI);
    if (!ui.tpage && TRK_FROM && TRK_FROM < n) {   /* (LOAF BREAKER: where PLAY starts it) */
        char f[12] = "FROM ";
        int_text((int32_t)TRK_FROM + 1, f + 5);
        cv_text(100, 6, &FONT_XS, f, C_WHITE);
    }
    for (i = 0; i < TRK_ITEMS; i++) {
        int32_t x = 1 + (int32_t)(i % 8u) * 30, y = TK_GY + (int32_t)(i / 8u) * TK_CH;
        int mark = ui.tpage ? i == TRK_FROM : i == ui.trk_cur;
        int now = ui.trk_on && i == ui.trk_pos;
        uint16_t bg = now ? C_HI : i < n ? (t->it[i] == TI_DROP ? C_AMB : C_BLOCK) : C_BLACK;
        if (i > n)
            cv_rect(x + 10, y + 13, 8, 1, C_LINE);   /* (past the END: nothing) */
        else if (i < n && t->it[i] == TI_GAP) {   /* (a gap: its outline, a +) */
            cv_frame(x, y, 28, TK_CH - 3, C_LINE);
            cv_rect(x + 10, y + 12, 9, 1, C_GRAY);
            cv_rect(x + 14, y + 8, 1, 9, C_GRAY);
        } else
            cv_rect(x, y, 28, TK_CH - 3, bg);
        if (mark) {                      /* (the item edited: a white frame) */
            cv_frame(x - 1, y - 1, 30, TK_CH - 1, C_WHITE);
        }
        if (i == TRK_FROM && i < n && !ui.tpage) {   /* (LOAF BREAKER: the first item PLAY plays: a flag at its corner) */
            uint16_t fc = now ? C_BLACK : C_WHITE;
            cv_rect(x + 1, y + 1, 1, 7, fc);
            cv_rect(x + 2, y + 2, 1, 5, fc);
            cv_rect(x + 3, y + 3, 1, 3, fc);
            cv_rect(x + 4, y + 4, 1, 1, fc);
        }
        if (i > n || (i < n && t->it[i] == TI_GAP))
            continue;
        trk_item_text(t, i, s, r);
        {
            uint16_t c = now || t->it[i] == TI_DROP ? C_BLACK : i == n ? C_DIM : C_WHITE;
            char kk[6] = "";
            if (t->it[i] == TI_DROP && *trk_kick(i) && *trk_kick(i) <= KICK_MEMS) {
                kk[0] = 'K';
                int_text((int32_t)*trk_kick(i), kk + 1);
            }
            if (t->it[i] == TI_DROP && *trk_brk(i) & 1u)
                text_cat(kk, "S");       /* (0.9.26: its STUTTER; what its GAP keeps: B, D, E) */
            if (t->it[i] == TI_DROP && *trk_brk(i) >> 1 & 3u) {
                uint32_t kn = text_n(kk);
                kk[kn] = "BDE"[(*trk_brk(i) >> 1 & 3u) - 1u];
                kk[kn + 1u] = 0;
            }
            char dn[4] = "DRP";          /* (0.9.58: DROP n, "D2") */
            if (t->it[i] == TI_DROP && *trk_brk(i) >> 3 & 15u) {
                dn[0] = 'D';
                int_text((int32_t)(*trk_brk(i) >> 3 & 15u), dn + 1);
            }
            if (t->it[i] == TI_DROP && kk[0]) {   /* (LOAF BREAKER: its build's kick under it, S its STUTTER) */
                text_in(x, y, 28, 14, dn, c, 1, 0);   /* (15 Dec 2026: two lines, each in its half of the 28) */
                text_in(x, y + 14, 28, 14, kk, c, 1, 0);
            } else if (t->it[i] == TI_DROP)
                text_in(x, y, 28, 28, dn, c, 1, 0);
            else {
                text_in(x, y, 28, r[0] ? 14 : 28, s, c, 0, 0);
                if (r[0]) {                  /* (its loops, its own break, its own kick: "X4 B3 K7", the first ones
                                          * left out where they don't fit) */
                    char b[4] = "B", kk[4] = "K";
                    const char *part[3];
                    uint16_t col[3];
                    uint32_t np = 0u, q, a = 0u;
                    int32_t w = 0, x0;
                    part[np] = r;
                    col[np++] = now ? C_BLACK : C_GRAY;
                    if (*trk_brk(i) && *trk_brk(i) <= n_breaks) {
                        int_text((int32_t)*trk_brk(i), b + 1);
                        part[np] = b;
                        col[np++] = now ? C_BLACK : C_AMB;
                    }
                    if (*trk_kick(i) && *trk_kick(i) <= KICK_MEMS) {
                        int_text((int32_t)*trk_kick(i), kk + 1);
                        part[np] = kk;
                        col[np++] = now ? C_BLACK : C_HI;
                    }
                    for (;;) {                   /* (from the first that fits on) */
                        w = 0;
                        for (q = a; q < np; q++)
                            w += text_w(&FONT_XS, part[q]) + (q > a ? 3 : 0);
                        if (w <= 27 || a + 1u >= np)
                            break;
                        a++;
                    }
                    x0 = x + (28 - w) / 2;
                    for (q = a; q < np; q++) {
                        cv_text(x0, y + 13, &FONT_XS, part[q], col[q]);   /* (its ink 16..24: centred in the lower half) */
                        x0 += text_w(&FONT_XS, part[q]) + 3;
                    }
                }
            }
        }
    }
    cv_oy = 0;
}
static void draw_track(void)
{
    int32_t top;
    for (top = 0; top < 148; top += 60) {   /* (the canvas holds 60 rows) */
        int32_t h = 148 - top < 60 ? 148 - top : 60;
        cv_begin(240, (uint32_t)h, C_BLACK);
        track_picture(top);
        cv_blit(0, (uint32_t)(44 + top));
    }
}
/* ENV: TRACKS; again, PLAY, DROP, BUILD, and back */
static void track_tab_turn(int32_t d)    /* (LOAF BREAKER, 0.9.2, FLEXOR: SELECT, ENV's tabs, both ways) */
{
    uint32_t k;
    for (k = 0; k < NTORD && TORDER[k] != ui.tpage; k++)
        ;
    ui.tpage = TORDER[(k + (d > 0 ? 1u : NTORD - 1u)) % NTORD];
    ui.redraw |= RG_FOOT | RG_BLOCKS;
    page_say();
}
static void track_open(void)
{
    if (ui.page == PG_TRACK) {
        uint32_t k;
        for (k = 0; k < NTORD && TORDER[k] != ui.tpage; k++)
            ;
        ui.tpage = TORDER[(k + 1u) % NTORD];
    }
    else {
        ui.page = PG_TRACK;
        ui.tpage = TORDER[0];
    }
    ui.redraw |= RG_FOOT | RG_BLOCKS;
    page_say();
}

/* ---- MOTION (0.9.85, a TEST, FLEXOR, from issue #5; app.c motion_t): ARP's MOTION tab. REC on and the FM-1 playing,
 * SEL + K1..K4 turned write their function's place into the pattern's motion at the step playing (its lane takes the
 * function: another one there, the lane cleared first); playing, each step that holds one puts the function there
 * (the steps between hold it). Each pattern its motion (K1, M SET's K1 LENGTH the same): OFF, M1-M4 (64 steps), M1+M2,
 * M3+M4 (128), M1>M4 (256: 0.9.86, FLEXOR: "un rec qui rec de M1 à M4 pour que tous les M s'enchaînent ... 256 steps
 * propre et on time"): the place the engine's own count (st.pat_pos, or play_pos: M SET's RESTART), never a count of
 * the frames'. REC (K2) never saved; K3 the lane, ALL; K4 five detents right CLEAR it (the whole chain's). A pattern
 * without one gets the first free motion as REC writes. M SET (0.9.86): K1 LENGTH, K2 RESTART (PATTERN: at PLAY and at
 * each pattern; PLAY: at PLAY alone, on across patterns), K3 REC MODE (TOUCH: the steps turned; LATCH: a lane touched
 * written each step until REC goes off or PLAY stops), K4 COPY (left the pair, five right copy); motion_t rsv[0]:
 * MO_SET_TAG | bit 0 RESTART PLAY, bit 1 LATCH, bit 2 the MOT key's off. ---- */
#define MO_KINDS 15u                     /* (codes, as saved: 0 OFF, 1..4 M1..M4, 5 M1+M2, 6 M3+M4, 7 M1>M4; 0.9.99: 8..11
                                          * M5..M8, 12 M5+M6, 13 M7+M8, 14 M5>M8; turned in MO_ORD's order) */
static const uint8_t MO_ORD[MO_KINDS] = {0u, 1u, 2u, 3u, 4u, 8u, 9u, 10u, 11u, 5u, 6u, 12u, 13u, 7u, 14u};
static uint32_t mo_code(uint32_t m) { return m <= 4u ? m : m + 3u; }   /* (motion m, 1..8: its code alone) */
static int mo_chain(uint32_t k) { return (k >= 5u && k <= 7u) || k >= 12u; }
#define MO_SET_TAG 0x50u
static uint8_t mo_arm, mo_lane;          /* (REC; the lane K3 shows, MO_LANES: ALL) */
static int32_t mo_last = -1;             /* (the place put last) */
static uint32_t mo_hand[MO_LANES];       /* (when the hand last turned each lane: its playing waits 400 ms) */
static uint8_t mo_latched;               /* (LATCH: the lanes touched since REC went on) */
#define MO_CLR_N 5u                      /* (FLEXOR: "un clear avec 5x turn": K4 five detents right, within 2 s of each
                                          * other, clears; left, or a pause, starts the count again) */
static uint8_t mo_clr_n, mo_cp;          /* (and COPY's: its count, the pair, 0..55) */
static uint32_t mo_clr_t;
static uint32_t mo_set(void) { return (mo.rsv[0] & 0xF8u) == MO_SET_TAG ? mo.rsv[0] & 7u : 0u; }
static void mo_set_put(uint32_t v) { mo.rsv[0] = (uint8_t)(MO_SET_TAG | (v & 7u)); set_dirty = 1u; }
static int mo_off(void) { return (mo_set() & 4u) != 0u; }   /* (the MOT key: the motions not played) */
static uint32_t mo_of(void)              /* the pattern's kind: 0 OFF, 1..7 */
{
    uint32_t k = mo.pat[pat_cur() % NPAT_ALL];
    return k < MO_KINDS ? k : 0u;
}
static uint32_t mo_base(uint32_t k)
{
    static const uint8_t B[MO_KINDS] = {0u, 0u, 1u, 2u, 3u, 0u, 2u, 0u, 4u, 5u, 6u, 7u, 4u, 6u, 4u};
    return B[k % MO_KINDS];
}
static uint32_t mo_len(uint32_t k) { return k == 5u || k == 6u || k == 12u || k == 13u ? 128u : k == 7u || k == 14u ? 256u : 64u; }
static int32_t mo_pos(const brk_status_t *st)   /* the place in the pattern's motion, -1 none */
{
    uint32_t p = mo_set() & 1u ? st->play_pos : st->pat_pos;
    if (!st->playing || p == 0xFFFFu || !mo_of())
        return -1;
    return (int32_t)(p % mo_len(mo_of()));
}
static uint32_t mo_cur(void)             /* the motion (1..8) the page shows and REC writes: the one playing, 0 none */
{
    brk_status_t st;
    int32_t p;
    if (!mo_of())
        return 0u;
    brk_status(&st);
    p = mo_pos(&st);
    return mo_base(mo_of()) + (p < 0 ? 0u : (uint32_t)p / MO_STEPS) + 1u;
}
static int mo_used(uint32_t m)
{
    uint32_t k;
    for (k = 0; k < MO_LANES; k++)
        if (mo.fn[m][k])
            return 1;
    return 0;
}
static void mo_clear(uint32_t m, uint32_t k)   /* (a lane, or MO_LANES: all four) */
{
    uint32_t j;
    for (j = 0; j < MO_LANES; j++)
        if (k >= MO_LANES || j == k) {
            mo.fn[m][j] = 0u;
            memset(mo.v[m][j], MO_NONE, MO_STEPS);
        }
}
static void mo_put(uint32_t f, float want)   /* a function to a place (0..1), quietly */
{
    if (f == 18u) {                      /* (DRUM FLT and BRK FLT: straight there, nothing said) */
        set.kick_dj = (int8_t)clamp((int32_t)(want * 200.0f + 0.5f) - 100, -100, 100);
        changed();
    } else if (f == SK_BFLT) {
        set.fx.dj = want * 2.0f - 1.0f;
        changed();
    } else
        sk_set_norm(f, want);
}
static void mo_write(uint32_t m, uint32_t kn, uint32_t step)   /* lane kn of motion m (0..3) at a step: SEL + K's now */
{
    uint32_t f = selk_fn(kn & 3u);
    if (mo.fn[m][kn] != f + 1u) {        /* (another function there: the lane cleared, this one's) */
        mo_clear(m, kn);
        mo.fn[m][kn] = (uint8_t)(f + 1u);
    }
    mo.v[m][kn][step % MO_STEPS] = (uint8_t)(sk_norm(f, 0) * 254.0f + 0.5f);
    set_dirty = 1u;
}
static void mo_rec(uint32_t kn)          /* SEL + K(kn + 1) turned: written, REC on and playing */
{
    brk_status_t st;
    uint32_t m, j;
    int32_t p;
    brk_status(&st);
    if (!mo_arm || !st.playing || st.bar64 < 0)
        return;
    if (!mo_of()) {                      /* (none yet: the first motion no pattern uses and empty, or M1) */
        for (m = 1u; m <= MO_N; m++) {
            for (j = 0; j < NPAT_ALL && mo.pat[j] != mo_code(m); j++)
                ;
            if (j == NPAT_ALL && !mo_used(m - 1u))
                break;
        }
        mo.pat[pat_cur() % NPAT_ALL] = (uint8_t)mo_code(m > MO_N ? 1u : m);
    }
    p = mo_pos(&st);
    if (p < 0)
        return;
    kn &= 3u;
    m = mo_base(mo_of()) + (uint32_t)p / MO_STEPS;
    mo_write(m, kn, (uint32_t)p);
    mo_hand[kn] = plat_ms() | 1u;
    mo_latched |= (uint8_t)(1u << kn);
    if (ui.page == PG_OVL && ui.opage >= 5u)
        ui.redraw |= RG_BLOCKS;
}
static void mo_frame(const brk_status_t *st)   /* each frame: a new step, the pattern's motion played there */
{
    uint32_t k, now = plat_ms(), m, s;
    int32_t p = mo_pos(st);
    if (!mo_arm || !st->playing)
        mo_latched = 0u;                 /* (LATCH: until REC goes off or PLAY stops) */
    if (p == mo_last)
        return;
    mo_last = p;
    if (ui.page == PG_OVL && ui.opage >= 5u)
        ui.redraw |= RG_BLOCKS;          /* (its playhead) */
    if (p < 0)
        return;
    m = mo_base(mo_of()) + (uint32_t)p / MO_STEPS;
    s = (uint32_t)p % MO_STEPS;
    for (k = 0; k < MO_LANES; k++) {
        uint32_t f = mo.fn[m][k], v = mo.v[m][k][s];
        if (mo_arm && mo_set() & 2u && mo_latched >> k & 1u) {   /* (LATCH: written each step, not played) */
            mo_write(m, k, s);
            continue;
        }
        if (mo_off() || !f || v == MO_NONE || (mo_hand[k] && now - mo_hand[k] < 400u))
            continue;
        mo_put(f - 1u, (float)v * (1.0f / 254.0f));
    }
}
static const char *const MO_KIND_NAME[MO_KINDS] = {"OFF", "M1", "M2", "M3", "M4", "M1+M2", "M3+M4", "M1>M4",
                                                   "M5", "M6", "M7", "M8", "M5+M6", "M7+M8", "M5>M8"};
static const char *const MO_KNOB[4] = {"MOTION", "REC", "LANE", "CLEAR"};
static void mo_value(int i, char *t)
{
    t[0] = 0;
    if (i == 0)
        text_cat(t, MO_KIND_NAME[mo_of()]);
    else if (i == 1)
        text_cat(t, mo_arm ? "ON" : "OFF");
    else if (i == 2) {
        if (mo_lane >= MO_LANES)
            text_cat(t, "ALL");
        else {
            text_cat(t, "K");
            int_text((int32_t)mo_lane + 1, t + 1);
        }
    } else {
        if (mo_clr_n && plat_ms() - mo_clr_t < 2000u) {
            int_text((int32_t)(MO_CLR_N - mo_clr_n), t);
            text_cat(t, " MORE >");
        } else
            text_cat(t, "TURN 5X >");
    }
}
static void mo_turn(int i, int32_t d)
{
    char t[16];
    if (i == 0) {
        uint32_t o;
        for (o = 0; o < MO_KINDS && MO_ORD[o] != mo_of(); o++)
            ;
        o = (uint32_t)clamp((int32_t)(o % MO_KINDS) + (d > 0 ? 1 : -1), 0, (int32_t)MO_KINDS - 1);
        mo.pat[pat_cur() % NPAT_ALL] = MO_ORD[o];
        set_dirty = 1u;
    } else if (i == 1)
        mo_arm = d > 0;
    else if (i == 2)
        mo_lane = (uint8_t)clamp((int32_t)mo_lane + (d > 0 ? 1 : -1), 0, (int32_t)MO_LANES);
    else {
        uint32_t now = plat_ms();
        if (d < 0 || !mo_of() || now - mo_clr_t >= 2000u)
            mo_clr_n = 0u;
        mo_clr_t = now;
        if (d < 0 || !mo_of()) {
            ui.redraw |= RG_FOOT;
            return;
        }
        if (++mo_clr_n < MO_CLR_N) {     /* (not yet: how many more) */
            mo_value(3, t);
            app_say(mo_lane >= MO_LANES ? "CLEAR MOTION" : "CLEAR LANE", t);
            ui.redraw |= RG_FOOT;
            return;
        }
        mo_clr_n = 0u;
        {                                /* (the lane, or all, through the whole chain) */
            uint32_t m;
            for (m = 0; m < mo_len(mo_of()) / MO_STEPS; m++)
                mo_clear(mo_base(mo_of()) + m, mo_lane);
        }
        set_dirty = 1u;
        app_say(mo_lane >= MO_LANES ? "MOTION" : "LANE", "CLEARED");
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    mo_value(i, t);
    app_say(i == 0 ? "PATTERN'S MOTION" : i == 1 ? "MOTION REC" : "LANE", t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* the page: its four lanes, 26 rows each (the foot says the motion and REC): each lane's knob and function on the
 * left (the lane K3 picks lit), its 64 steps (a bar where one is written, the value held faint after it), the step
 * playing */
static void draw_motion(void)
{
    brk_status_t st;
    uint32_t band, k, s, m = mo_cur();
    int32_t p;
    char t[8];
    brk_status(&st);
    p = mo_pos(&st);
    for (band = 0; band < 2u; band++) {
        cv_begin(240, 52, C_BLACK);
        for (k = band * 2u; k < band * 2u + 2u; k++) {
            int32_t y = (int32_t)(k % 2u) * 26, h = 25;
            uint32_t f = m ? mo.fn[m - 1u][k] : 0u, held = MO_NONE;
            int on = mo_lane >= MO_LANES || mo_lane == k;
            cv_rect(0, y, 240, h, C_BLOCK);
            cv_rect(0, y, 43, h, on ? C_BLOCK_HI : C_BLOCK);
            t[0] = 0;
            text_cat(t, "K");
            int_text((int32_t)k + 1, t + 1);
            cv_text(3, y + 2, &FONT_T, t, on ? C_BLACK : C_DIM);
            if (k == 0u && m && mo_chain(mo_of())) {   /* (a chain: which of it) */
                t[0] = 'M';
                t[1] = (char)('0' + m);
                t[2] = 0;
                cv_text(24, y + 2, &FONT_T, t, on ? C_BLACK : C_HI);
            }
            cv_text(3, y + 13, &FONT_T, sk_short(f ? f - 1u : selk_fn(k)), on ? C_BLACK : f ? C_HI : C_DIM);
            for (s = 0; s < MO_STEPS; s++) {
                uint32_t v = f ? mo.v[m - 1u][k][s] : MO_NONE;
                int32_t x = 46 + (int32_t)s * 3, bh;
                if (v != MO_NONE)
                    held = v;
                if (held == MO_NONE) {
                    cv_rect(x, y + h - 2, 2, 1, C_LINE);
                    continue;
                }
                bh = 1 + (int32_t)held * (h - 3) / 254;
                cv_rect(x, y + h - 1 - bh, 2, bh, v != MO_NONE ? (on ? (mo_off() ? C_GRAY : C_HI) : C_GRAY) : C_LINE);
            }
            if (p >= 0)
                cv_rect(46 + p % (int32_t)MO_STEPS * 3, y, 1, h, C_WHITE);
        }
        cv_blit(0, 88u + band * 52u);
    }
}
/* ---- ARP › M SET, MOTION SETTINGS (0.9.86, FLEXOR, on the mock-up shown: "implémente"): above, the length and the
 * chain, M1-M4 blocks (the pattern's lit, the one playing white) and the place over the whole; below RESTART, REC MODE
 * and COPY ---- */
static const char *const MS_KNOB[4] = {"LENGTH", "RESTART", "REC MODE", "COPY"};
static void ms_cp_text(char *t)          /* COPY's pair: from, to */
{
    uint32_t a = mo_cp / (MO_N - 1u), b = mo_cp % (MO_N - 1u);
    b += b >= a;
    t[0] = 'M';
    t[1] = (char)('1' + a);
    t[2] = 0;
    text_cat(t, " > M");
    int_text((int32_t)b + 1, t + 6);
}
static void ms_value(int i, char *t)
{
    t[0] = 0;
    if (i == 0)
        text_cat(t, MO_KIND_NAME[mo_of()]);
    else if (i == 1)
        text_cat(t, mo_set() & 1u ? "PLAY" : "PATTERN");
    else if (i == 2)
        text_cat(t, mo_set() & 2u ? "LATCH" : "TOUCH");
    else
        ms_cp_text(t);
}
static void ms_turn(int i, int32_t d)
{
    char t[20];
    if (i == 0) {
        mo_turn(0, d);
        return;
    }
    if (i == 1 || i == 2) {
        uint32_t b = i == 1 ? 1u : 2u;
        mo_set_put(d > 0 ? mo_set() | b : mo_set() & ~b);
        ms_value(i, t);
        app_say(MS_KNOB[i], t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    {                                    /* COPY: left the pair (round), five right within 2 s of each other copy */
        uint32_t now = plat_ms();
        if (d < 0) {
            mo_cp = (uint8_t)((mo_cp + 1u) % (MO_N * (MO_N - 1u)));
            mo_clr_n = 0u;
            ms_cp_text(t);
            app_say("COPY", t);
            ui.redraw |= RG_BLOCKS | RG_FOOT;
            return;
        }
        if (now - mo_clr_t >= 2000u)
            mo_clr_n = 0u;
        mo_clr_t = now;
        if (++mo_clr_n < MO_CLR_N) {
            ms_cp_text(t);
            {
                char n[4];
                int_text((int32_t)(MO_CLR_N - mo_clr_n), n);
                text_cat(t, ": ");
                text_cat(t, n);
                text_cat(t, " MORE");
            }
            app_say("COPY", t);
            return;
        }
        mo_clr_n = 0u;
        {
            uint32_t a = mo_cp / (MO_N - 1u), b = mo_cp % (MO_N - 1u);
            b += b >= a;
            memcpy(mo.fn[b], mo.fn[a], sizeof mo.fn[a]);
            memcpy(mo.v[b], mo.v[a], sizeof mo.v[a]);
        }
        set_dirty = 1u;
        ms_cp_text(t);
        app_say("COPIED", t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
    }
}
static void draw_mset(void)
{
    brk_status_t st;
    uint32_t band, m, k = mo_of(), lo = mo_base(k), n = k ? mo_len(k) / MO_STEPS : 0u;
    int32_t p;
    char t[40];                          /* (3 Dec 2026: 24 overflowed, "NO MOTION ON THIS PATTERN", found by ASan) */
    brk_status(&st);
    p = mo_pos(&st);
    for (band = 0; band < 2u; band++) {
        cv_begin(240, 52, C_BLACK);
        if (band == 0u) {
            t[0] = 0;
            if (!k)
                text_cat(t, "NO MOTION ON THIS PATTERN");
            else {
                text_cat(t, "LENGTH ");
                int_text((int32_t)mo_len(k), t + 7);
                text_cat(t, " STEPS");
            }
            cv_text(2, 1, &FONT_T, t, C_WHITE);
            if (k) {
                t[0] = 0;
                int_text((int32_t)(mo_len(k) / 16u), t);
                text_cat(t, " BARS");
                cv_text(238 - text_w(&FONT_T, t), 1, &FONT_T, t, C_DIM);
            }
            if (mo_off())
                cv_text(110, 1, &FONT_T, "MOT OFF", C_AMB);
            for (m = 0; m < MO_N; m++) {     /* (0.9.99: eight, 29 px each; a recorded one its bar under the name) */
                int32_t x = 2 + (int32_t)m * 29;
                int in = k && m >= lo && m < lo + n, now = in && p >= 0 && m == lo + (uint32_t)p / MO_STEPS;
                cv_rect(x, 13, 27, 25, now ? C_WHITE : in ? C_BLOCK_HI : C_BLOCK);
                t[0] = 'M';
                t[1] = (char)('1' + m);
                t[2] = 0;
                cv_text(x + 4, 15, &FONT_XS, t, in ? C_BLACK : C_DIM);
                if (mo_used(m))
                    cv_rect(x + 4, 32, 19, 3, in ? C_BLACK : C_HI);
                else
                    cv_rect(x + 4, 33, 19, 1, in ? C_BLACK : C_LINE);
            }
            cv_rect(2, 42, 236, 4, C_BLOCK);
            if (p >= 0)
                cv_rect(2, 42, (int32_t)((uint32_t)(p + 1) * 236u / mo_len(k)), 4, C_WHITE);
        } else {
            static const char *const N[3] = {"RESTART", "REC MODE", "COPY"};
            for (m = 0; m < 3u; m++) {
                int32_t x = 1 + (int32_t)m * 80;
                cv_rect(x, 3, 78, 47, C_BLOCK);
                cv_text(x + 4, 5, &FONT_T, N[m], C_GRAY);
                ms_value((int)m + 1, t);
                cv_text(x + 4, 16, &FONT_XS, t, C_HI);
                cv_text(x + 4, 37, &FONT_T, m == 0u ? (mo_set() & 1u ? "AT PLAY ONLY" : "PLAY + PATTERN") :
                                            m == 1u ? (mo_set() & 2u ? "EVERY STEP" : "STEPS TURNED") : "< PICK  5X >", C_DIM);
            }
        }
        cv_blit(0, 88u + band * 52u);
    }
}

/* ---- ARP › ASSIGN (0.9.85, FLEXOR: "dans ARP un nouvel onglet Knob assign ... avant motion"; KICK › MORE's kept as
 * it is; 0.9.86, FLEXOR: "une liste déroulante ... voir beaucoup plus facilement les options ... pas de menu diving"):
 * the four knobs on the left, the one touched last lit; on the right every function in a list by family, the knob's
 * own lit, the ones the other knobs have tagged with their number. K1-K4 move that knob a function on through the list
 * (this page's order, by family: KICK › MORE keeps SK_CODE's, the saved codes untouched), ALGORITHM the focused knob a
 * family on, PRESETS the styles and PRESET 1-4 ---- */
#if LB_NOKICK                             /* (LOAF BREAKER BREAK v2: HOME's three alone) */
#define AS_FAM 1u
static const char *const AS_FAM_NAME[AS_FAM] = {"HOME"};
static const uint8_t AS_ORD[] = {30u, 28u, 18u};
static const uint8_t AS_FAM_AT[AS_FAM] = {0u};
#define AS_N (sizeof AS_ORD / sizeof AS_ORD[0])
#else
#define AS_FAM 5u
static const char *const AS_FAM_NAME[AS_FAM] = {"DIST", "SHAPE", "PRE EQ", "XSUB", "HOME"};
static const uint8_t AS_ORD[] = {3u, 1u, 5u, 21u, 4u, 6u, 7u, 8u,            /* (DIST: DISTO, SCREAM, DRIVE, SUB DRIVE, D+ ..) */
                                 17u, 10u, 15u, 16u, 19u, 13u, 11u, 12u, 14u, 20u,   /* (SHAPE) */
                                 22u, 25u, 31u, 23u, 26u, 32u, 24u, 27u, 33u,   /* (PRE EQ: each band's gain, frequency, Q) */
                                 29u,                                        /* (XSUB) */
                                 30u, 28u, 18u};                             /* (HOME, its K1-K3: GATE, BRK FLT, DRUM FLT) */
#define AS_N (sizeof AS_ORD / sizeof AS_ORD[0])
static const uint8_t AS_FAM_AT[AS_FAM] = {0u, 8u, 18u, 27u, 28u};   /* (each family's first place in AS_ORD) */
#endif
static uint8_t as_foc;                   /* (the knob touched last) */
static uint8_t as_rec;                   /* (0.9.93: ARP › REC ASN, the same page for REC + K1-K4: ovl.c sets it) */
#define AS_NONE 0xFFu                    /* (REC + K with no function: the knob as without REC) */
static uint32_t as_kf(uint32_t k)        /* (the knob's function on this page; REC's none: AS_NONE) */
{
    return as_rec ? (reck_fn(k) ? reck_fn(k) - 1u : AS_NONE) : selk_fn(k & 3u);
}
static const char *as_kname(uint32_t k) { return as_rec ? "REC + K" : "SEL + K"; }
static uint32_t as_at(uint32_t f)        /* a function's place in the list (one not there: 0) */
{
    uint32_t i;
    for (i = 0; i < AS_N; i++)
        if (AS_ORD[i] == f)
            return i;
    return 0u;
}
static uint32_t as_fam(uint32_t at)
{
    uint32_t g = AS_FAM - 1u;
    while (g && at < AS_FAM_AT[g])
        g--;
    return g;
}
static int32_t as_cur(uint32_t k)        /* (its place in the list; REC's none: -1) */
{
    uint32_t f = as_kf(k);
    return f == AS_NONE ? -1 : (int32_t)as_at(f);
}
static void as_set(uint32_t kn, int32_t at)   /* knob kn to the list's place at (REC's: -1 none) */
{
    uint32_t c, f = AS_ORD[(uint32_t)(at < 0 ? 0 : at) % AS_N];
    char n[12];
    n[0] = 0;
    text_cat(n, as_kname(kn));
    if (as_rec)                          /* (0.9.93: REC + K's own bytes, app.c rl_at) */
        *rl_at(11u + (kn & 3u)) = (uint8_t)(at < 0 ? 0u : 1u + f);
    else {
        for (c = 0; c < SK_CODES && SK_CODE[c] != f; c++)
            ;
        sk_code_set(kn & 3u, c + 1u);
    }
    n[7] = (char)('1' + (kn & 3u));
    n[8] = 0;
    app_say(n, at < 0 ? "NONE" : SK_NAME[f % SK_N]);
    changed();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void as_value(int i, char *t)
{
    uint32_t f = as_kf((uint32_t)i & 3u);
    t[0] = 0;
    text_cat(t, f == AS_NONE ? "-" : sk_short(f));
}
/* (0.9.86, FLEXOR: "bouger un cran de knob pour faire bouger le knob surligné sur un autre ne fait pas bouger
 * l'assignation ... et se débloque au bout d'un temps pertinent"): a detent of a knob not lit only lights it; its
 * detents change its function AS_LOCK_MS after that, the rest of the same turn lost */
#define AS_LOCK_MS 400u
static uint32_t as_lock_t;
static void as_turn(int i, int32_t d)    /* K1-K4: that knob a function on (or back) through the list, stopping at its ends */
{
    uint32_t now = plat_ms();
    if ((uint32_t)(i & 3) != as_foc) {   /* (another knob: lit, nothing changed) */
        char n[12];
        n[0] = 0;
        text_cat(n, as_kname(0u));
        as_foc = (uint8_t)(i & 3);
        as_lock_t = now | 1u;
        n[7] = (char)('1' + as_foc);
        n[8] = 0;
        app_say(n, as_kf(as_foc) == AS_NONE ? "NONE" : SK_NAME[as_kf(as_foc) % SK_N]);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (as_lock_t && now - as_lock_t < AS_LOCK_MS)
        return;                          /* (just lit: the turn that lit it changes nothing) */
    as_lock_t = 0u;
    as_set(as_foc, clamp(as_cur(as_foc) + (d > 0 ? 1 : -1), as_rec ? -1 : 0, (int32_t)AS_N - 1));
}
static void as_fam_turn(int32_t d)       /* ALGORITHM: the focused knob to the next family's first (or the one before) */
{
    int32_t c = as_cur(as_foc), g = (c < 0 ? -1 : (int32_t)as_fam((uint32_t)c)) + (d > 0 ? 1 : -1);
    as_set(as_foc, g < 0 && as_rec ? -1 : (int32_t)AS_FAM_AT[clamp(g, 0, (int32_t)AS_FAM - 1)]);
}
static void draw_list(int hk);
static void draw_assign(void) { draw_list(0); }
/* ---- ARP › HOME K4 (0.9.86, FLEXOR: "un onglet K4 dans arp pour assigner au K4 sur la page HOME un Knob assign en
 * particulier"): the same list, HOME's K4 its function (home_k4); K1-K4 a place on, ALGORITHM a family on ---- */
static void hk_value(int i, char *t)
{
    t[0] = 0;
    if (i == 0)
        text_cat(t, LB_NOKICK && !sk_brk(home_k4()) ? "-" : home_k4() == 10u ? "SUB DECAY" : sk_short(home_k4()));
}
static void hk_turn(int i, int32_t d)
{
    (void)i;
    home_k4_set(AS_ORD[clamp((int32_t)as_at(home_k4()) + (d > 0 ? 1 : -1), 0, (int32_t)AS_N - 1)]);
    app_say("HOME K4", home_k4() == 10u ? "SUB DECAY" : SK_NAME[home_k4() % SK_N]);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void hk_fam_turn(int32_t d)
{
    int32_t g = (int32_t)as_fam(as_at(home_k4())) + (d > 0 ? 1 : -1);
    home_k4_set(AS_ORD[AS_FAM_AT[clamp(g, 0, (int32_t)AS_FAM - 1)]]);
    app_say("HOME K4", SK_NAME[home_k4() % SK_N]);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void draw_hk4(void) { draw_list(1); }
static void draw_list(int hk)
{
    int32_t cur = hk ? (int32_t)as_at(home_k4()) : as_cur(as_foc);
    uint32_t band, k, r, top;
    char t[16];
    top = cur < 3 ? 0u : (uint32_t)cur - 3u;   /* (the list's eight rows, the knob's own the fourth when it can) */
    if (top > AS_N - 8u)
        top = AS_N - 8u;
    for (band = 0; band < 2u; band++) {
        cv_begin(240, 52, C_BLACK);
        if (hk) {                        /* (left: HOME's K4, one card the height of the list) */
            uint32_t f = home_k4();
            int32_t y = -(int32_t)band * 52;
            cv_rect(0, y, 92, 103, C_BLOCK_HI);
            cv_text(3, y + 3, &FONT_T, "HOME", C_BLACK);
            cv_text(3, y + 14, &FONT_XS, "K4", C_BLACK);
            cv_text(3, y + 40, &FONT_XS, f == 10u ? "SUB DECAY" : sk_short(f), C_BLACK);
            selk_value(f, 0, t);
            cv_text(3, y + 58, &FONT_XS, t, C_WHITE);
            cv_rect(3, y + 92, 86, 4, C_BLACK);
            cv_rect(3, y + 92, (int32_t)(sk_norm(f, 0) * 86.0f + 0.5f), 4, C_WHITE);
        }
        for (k = band * 2u; !hk && k < band * 2u + 2u; k++) {   /* (left: the four knobs) */
            int32_t y = (int32_t)(k % 2u) * 26;
            int on = k == as_foc;
            uint32_t f = as_kf(k);
            cv_rect(0, y, 92, 25, on ? C_BLOCK_HI : C_BLOCK);
            t[0] = 0;
            text_cat(t, as_kname(k));
            int_text((int32_t)k + 1, t + 7);
            text_in(1, y, 88, 10, t, on ? C_BLACK : C_DIM, 0, 1);   /* (15 Dec 2026: each line in its band, on its ink) */
            text_in(1, y + 10, 88, 11, f == AS_NONE ? "-" : sk_short(f), on ? C_BLACK : C_WHITE, 1, 1);
            cv_rect(60, y + 21, 29, 2, on ? C_BLACK : C_LINE);   /* (its value's bar) */
            if (f != AS_NONE)
                cv_rect(60, y + 21, (int32_t)(sk_norm(f, 0) * 29.0f + 0.5f), 2, on ? C_WHITE : C_HI);
        }
        for (r = band * 4u; r < band * 4u + 4u; r++) {   /* (right: the list, 13 rows each) */
            uint32_t at = top + r, f = AS_ORD[at], g = as_fam(at), j;
            int32_t y = (int32_t)(r % 4u) * 13;
            int on = (int32_t)at == cur;
            uint16_t fc = (g & 1u) ? C_WHITE : C_AMB;   /* (0.9.86, FLEXOR: "des délimitations pleines pour toutes les
                                          * tuiles", the families' names alternating in colour: every row a full tile,
                                          * a stripe of its family's colour on its left) */
            cv_rect(95, y, 145, 12, on ? C_HI : C_BLOCK);
            cv_rect(95, y, 2, 12, on ? C_BLACK : fc);
            if (at == AS_FAM_AT[g] || r == 0u)   /* (a family's first, and the list's top row: its name) */
                text_in(97, y, 36, 12, AS_FAM_NAME[g], on ? C_BLACK : fc, 0, 1);
            text_in(132, y, 88, 12, SK_NAME[f % SK_N], on ? C_BLACK : C_WHITE, 1, 1);
            for (j = 0; j < 4u; j++)     /* (the other knobs that have it) */
                if ((hk || j != as_foc) && as_kf(j) == f) {
                    t[0] = 'K';
                    t[1] = (char)('1' + j);
                    t[2] = 0;
                    text_in(222, y, 16, 12, t, on ? C_BLACK : C_HI, 0, 0);
                }
        }
        cv_blit(0, 88u + band * 52u);
    }
}
