/* SPDX-License-Identifier: MPL-2.0 */
/* CHOPPAH: the OVERLAY page (ARP, PRD B-52; LOAF BREAKER: gone 0.1xx-0.243 for FILL, back in 0.244, FLEXOR: "the screen
 * from before with all the FX"). Each white key an effect over everything that plays (dsp/ovl.c), on while held, any
 * together; with LATCH a press switches its effect on and off (and latched ones stay on on the other pages). K1 the
 * amount of the effect touched last, K2 the rate of the ones on the beat, K3 the sweeps' length, K4 LATCH. The ARP
 * black key shares the effect touched last (0.9.27, ovl_last), and the white keys of the effects on are lit (seq.c
 * keys_lit). (Part of app.c's unity: included there in order.) */

static uint32_t ovl_held, ovl_latched;   /* bit OV_*: held down on this page; switched on (LATCH) */
#define ovl_last (set.ovl_pad & 15u)     /* the effect touched last: K1 its amount (0.9.27, FLEXOR: the ARP key's own, one
                                          * effect for both: touched on the page, the key plays it; turned on the key's K1,
                                          * the page tunes it) */

static uint32_t ovl_pad_bits(void)       /* the ARP keys' effects on (0.9.45: each key its own) */
{
    uint32_t j, m = 0u;
    for (j = 0; j < 11u; j++)
        if (arpk_on(j))
            m |= 1u << arpk_fx(j);
    return m;
}
static void ovl_push(void)
{
    uint32_t on = ovl_held | ovl_latched | ovl_pad_bits();
    ovl_set(on, set.ovl_amt, set.ovl_rate, set.ovl_sweep);
    kick_ovl = (uint8_t)(LB_NOKICK ? 0u : on >> OV_KX2 & 7u);   /* (0.9.55, FLEXOR: KICK X2, X4, TRI: the render's, as
                                          * the black keys; LOAF BREAKER BREAK none) */
}
static int ovl_ok(uint32_t e)            /* (an ARP effect the edition has: LOAF BREAKER BREAK v2, 19 Dec 2026, FLEXOR: "enlève
                                          * ... les fonctions ARP qui servent pour les kicks x2, x4, triplets": none of the
                                          * KICK ones) */
{
    return !LB_NOKICK || (e & 15u) < OV_KX2;
}
#if LB_NOKICK
static uint32_t ovl_next(uint32_t e, int32_t d)   /* (the next effect it has, round) */
{
    uint32_t k;
    for (k = 0; k < 16u; k++) {
        e = (e + (d > 0 ? 1u : 15u)) & 15u;
        if (ovl_ok(e))
            break;
    }
    return e;
}
#else
#define ovl_next(e, d) (((e) + ((d) > 0 ? 1u : 15u)) & 15u)   /* (every edition but BREAK: as it always was) */
#endif
static void ovl_pad_key(uint32_t j, int down)   /* GLOUPI BREAKS: the ARP black key j (0..10) down or up */
{
    uint16_t b = (uint16_t)(1u << (j % 11u));
    if (down) {                          /* (0.9.45: the key touched last: its knobs; the OVERLAY page's K1 its effect) */
        arp_foc = (uint8_t)(j % 11u);
        set.ovl_pad = (uint8_t)((set.ovl_pad & ~15u) | arpk_fx(j));
    }
    if (arpk_latch(j)) {                 /* LOAF BREAKER: K4 LATCH on: each press turns it on, or off */
        if (down)
            arp_lat ^= b;
        arp_held &= (uint16_t)~b;
    } else {                             /* (off: on while held) */
        arp_held = (uint16_t)(down ? arp_held | b : arp_held & ~b);
        arp_lat &= (uint16_t)~b;         /* (0.9.95: a key turned to RISE, latched before: let go) */
        arp_lat &= (uint16_t)~b;
    }
    ovl_push();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}

static void ovl_keys(uint32_t keys, uint32_t kdn)   /* every input: the white keys on the page, then the engine */
{
    uint32_t i, held = 0u;
    if (ui.page == PG_OVL && ui.opage == 0u)   /* (ARP EFFECTS: the keys; BLACK KEYS, MORE: none) */
        for (i = 0; i < 16u; i++) {
            if (kdn >> WK[i] & 1u && ovl_ok(i)) {
                arpk_set_fx(arpk_focus(), i);   /* (0.9.45: the ARP key touched last plays it) */
                set.ovl_pad = (uint8_t)((set.ovl_pad & ~15u) | i);
                set_dirty = 1u;
                tut_ovl++;               /* (LOAF BREAKER: the TUTORIAL's count) */
                if (set.ovl_latch && i != OV_RISE)   /* (0.9.95: RISE never latches) */
                    ovl_latched ^= 1u << i;
                app_say(OVL_NAME[i], set.ovl_latch && i != OV_RISE ? (ovl_latched >> i & 1u ? "ON" : "OFF") : "");
                ui.redraw |= RG_BLOCKS | RG_FOOT;   /* (K1: its amount) */
            }
            if ((!set.ovl_latch || i == OV_RISE) && keys >> WK[i] & 1u)
                held |= 1u << i;
        }
    if (held != ovl_held)
        ui.redraw |= RG_BLOCKS;
    ovl_held = held;
    ovl_push();
}
/* ------------------------------------------------ BLACK KEYS (LOAF BREAKER) --- */
/* LOAF BREAKER (11 Nov 2026, FLEXOR): ARP's second tab, EXPERT's: the black keys' layout. K1 the PRESET (CHOPPAH,
 * FLEXOR LAYOUT, CUSTOM), K2 the KEY (or a black key pressed: it picks itself, nothing played), K3 its EFFECT (any of
 * CHOPPAH's and FLEXOR LAYOUT's, BKF_*; on a preset, K3 makes a CUSTOM of it first). (MORE, a third: gone for
 * now, 0.259, FLEXOR) */
static void bk_release_all(void)         /* (the layout changes: whatever a key had on lets go) */
{
    uint32_t i;
    for (i = 0; i < BRK_NPADS; i++)
        brk_pad((int)i, 0);
    roll_held = 0xFFu;
    roll_sel = 0u;
    kroll = 0u;
    half_lat = 0u;
    pad_latched = 0u;
    arp_held = arp_lat = 0u;
    ovl_push();
    kick_hold = 0u;
    ui.pad_focus = -1;
    ui.kil_focus = 0u;
    ui.x2_focus = 0u;
    kick_x2 = 0u;
}
static const char *bk_long(uint32_t j) { return BKF_LONG[bk_fn(j)]; }
static const char *bk_short(uint32_t j) { return BKF_NAME[bk_fn(j)]; }
static void bk_key_name(uint32_t j, char *t)   /* ("KEY 3"; 2 Dec 2026: 11 OCT-, 12 OCT+) */
{
    t[0] = 0;
    if (j == 11u || j == 12u) {
        text_cat(t, j == 11u ? "OCT-" : "OCT+");
        return;
    }
    text_cat(t, "KEY ");
    int_text((int32_t)j % 11 + 1, t + 4);
}
/* (2 Dec 2026, FLEXOR) SEL BLK and REC BLK: OCT- and OCT+ left of key 1, K2's order OCT- OCT+ 1 .. 11 (ui.bk_sel 11, 12,
 * then 0 .. 10); BLACK KEYS: the eleven */
#define BK_SL_PAGE (ui.opage == 2u || ui.opage == 7u)
static uint32_t bk_slpos(uint32_t s) { return s >= 11u ? s - 11u : s + 2u; }
static uint32_t bk_slsel(uint32_t p) { return p < 2u ? 11u + p : p - 2u; }
static void bk_sel_fix(void)             /* (a key 11 / 12 picked on SEL BLK, then BLACK KEYS: key 1) */
{
    if (ui.bk_sel >= (BK_SL_PAGE ? 13u : nbk()))
        ui.bk_sel = 0u;
}
#define FLAY_TAG 0x5Cu                    /* (kx2.rsv[52]: FLEXOR LAYOUT's own set, 0.9.78; 0x5B: 0.9.58's, key 5 RISE) */
static void flexor_lay_fix(int force)    /* (0.9.58, FLEXOR; 0.9.78, FLEXOR's new FLEXOR LAYOUT: its ARP keys' effects, its
                                          * SEL layer and its REC key, set once on an FM-1 on it and each time the preset
                                          * is picked; changed after, they stay as changed) */
{
    if (bk_preset() != BKP_FLEXOR)
        return;
    if (force || !rl_ok()) {             /* (0.9.93, FLEXOR: the preset picked, REC MODE BLACK KEYS: its REC layer at once;
                                          * an FM-1 on it whose REC MODE was never set, once) */
        (void)rl_at(0u);
        kx2.rsv[RL_RSV] |= 1u;
        set_dirty = 1u;
    }
    if (!force && kx2.rsv[52] == FLAY_TAG)
        return;
#if LB_NOBRK                             /* (LOAF KICKER: key 11's ARP the BOOM) */
    arpk_set_fx(10u, OV_BOOM);
#else
    arpk_set_fx(4u, OV_RISE);            /* (key 5 RISE, key 9 CHOP; its SEL layer and REC: app.c FLX_SEL, read as is) */
    arpk_set_fx(8u, OV_CHOP);
#endif
    kx2.rsv[52] = FLAY_TAG;
    set_dirty = 1u;
}
static void bk_custom_of(void)           /* a preset edited: CUSTOM, its copy (0.9.78: FLEXOR LAYOUT's SEL layer and REC
                                          * key too) */
{
    uint32_t j, p = bk_preset();
    if (p == BKP_CUSTOM)
        return;
    for (j = 0; j < 11u; j++)
        set.bkeys.bk[2u + j] = BK_LAY[p][j];
    if (p == BKP_FLEXOR) {
        memcpy(kx2.selk, FLX_SEL, sizeof kx2.selk);
        for (j = 0; j < 11u; j++)        /* (0.9.93: its REC layer too) */
            *rl_at(j) = FLX_RL[j];
    }
    set.bkeys.bk[1] = BKP_CUSTOM;
}
/* (4 Dec 2026, FLEXOR: "refaire les pages de sélection pour les touches noires ... une vue globale ... un petit peu
 * comme une liste déroulante, mais ... garder les touches noires en visuel"): every function at once, by family, five
 * rows of ten: BREAK (the slices' effects), LIVE (the pages switched), KICK, SCULPT (the kick's distortions and layers),
 * DRUMS; K3 walks them in this order (SCH passed over: BSQ is it), SEL BLK and REC BLK's ITS OWN after LIVE */
#define BKG_OWN 0xFEu
#define BKG_NONE 0xFFu
static const uint8_t BK_GRID[5][10] = {
#if LB_NOBRK                             /* (LOAF KICKER: no slice to throw) */
    {BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE},
#else
    {0u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 9u},
#endif
#if LB_NOBRK                             /* (LOAF KICKER: the break's functions out, ARP and MOTION kept) */
    {BKG_NONE, BKG_NONE, BKG_NONE, BKF_ARP, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKF_MOT, BKG_OWN},
#else
    {10u, BKF_KBR, BKF_BTM, BKF_ARP, BKF_CHS, BKF_SPL, BKF_BRC, BKF_PLY, LB_CUT_MOTION ? BKG_NONE : BKF_MOT, BKG_OWN},   /* (CUSTOM: no MOTION) */
#endif
#if LB_NOKICK                            /* (LOAF BREAKER BREAK v2, 19 Dec 2026, FLEXOR: "enlève tout ce qui sert au kick":
                                          * no KICK row, no SCULPT) */
    {BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE},
    {BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE},
#else
    {BKF_KIL, BKF_X2, BKF_X4, BKF_TRI, BKF_DST, BKF_DRV, BKF_SUB, BKF_SDR, BKF_XSB, BKF_PEQ},
    {BKF_HRM, BKF_SCR, BKF_SCK, BKF_DPL, BKF_WRK, BKG_NONE, BKF_DEN, BKF_PNC, BKF_GRT, BKF_CLK},   /* (MBD's place empty:
                                          * MB DRIVE out on 9 Dec 2026, FLEXOR: "enlève le mb drive") */
#endif
#if LB_NOKICK                             /* (LOAF BREAKER BREAK v2: the drums back, no KCK) */
    {BKG_NONE, BKF_SNR, BKF_HAT, BKF_CLP, BKF_KDR, BKF_KSN, BKF_KHH, BKF_KCP, BKF_BMX, BKF_NTE}};
#elif LB_CUT_DRUMS                          /* (CUSTOM: no snare, hat or clap: their keys out) */
    {BKF_KCK, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKG_NONE, BKF_BMX, BKF_NTE}};
#else
    {BKF_KCK, BKF_SNR, BKF_HAT, BKF_CLP, BKF_KDR, BKF_KSN, BKF_KHH, BKF_KCP, LB_NOBRK ? BKG_NONE : BKF_BMX, BKF_NTE}};
#endif
static const char *const BKG_FAM[5] = {"BREAK", "LIVE", "KICK", "SCULPT", "DRUMS"};
static const uint16_t BKG_COL[5] = {RGB(255, 180, 56), RGB(184, 124, 255), RGB(255, 88, 72), RGB(255, 110, 170),
                                    RGB(80, 204, 236)};
static uint32_t bkg_fam(uint32_t c)      /* (a cell's family: its row, but LIVE from the second row's fourth) */
{
    return c / 10u == 1u ? (c % 10u < 3u ? 0u : 1u) : c / 10u;
}
static int32_t bkg_cell(uint32_t v, int sl)   /* (the cell holding function v: on SEL BLK / REC BLK v is 1 + f, 0 ITS OWN) */
{
    uint32_t c;
    for (c = 0; c < 50u; c++) {
        uint8_t g = BK_GRID[c / 10u][c % 10u];
        if (sl ? (g == BKG_OWN ? v == 0u : g < BKF_N && v == g + 1u) : g < BKF_N && v == g)
            return (int32_t)c;
    }
    return -1;
}
static uint32_t bkg_step(uint32_t v, int dir, int sl)   /* (K3: the next function in the grid's order, round) */
{
    int32_t c = bkg_cell(v, sl), n;
    if (c < 0)
        c = 0;
    for (n = 0; n < 50; n++) {
        uint8_t g;
        c = (c + (dir > 0 ? 1 : 49)) % 50;
        g = BK_GRID[c / 10][c % 10];
        if (g == BKG_NONE || (g == BKG_OWN && !sl))
            continue;
        return sl ? (g == BKG_OWN ? 0u : g + 1u) : g;
    }
    return v;
}
static void bk_say(void)
{
    char t[24];
    bk_sel_fix();
    bk_key_name(ui.bk_sel, t);
    if (ui.opage == 2u || ui.opage == 7u) {   /* (0.9.49: SEL KEYS, SEL + the key; 0.9.93 REC BLK, REC + it) */
        uint32_t f = ui.opage == 7u ? recb_fn(ui.bk_sel) : selb_fn(ui.bk_sel);
        text_cat(t, ui.opage == 7u ? " + REC" : " + SEL");
        app_say(t, f ? BKF_LONG[f - 1u] : "ITS OWN");
        return;
    }
    app_say(t, bk_long(ui.bk_sel));
}
static void bk_pick(uint32_t j)          /* a black key pressed on BLACK KEYS */
{
    if (ui.opage == 7u && j >= 11u)      /* (0.9.93: REC BLK, REC is the layer's own key) */
        return;
    ui.bk_sel = (uint8_t)(j % nbk());
    bk_say();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void bk_value(int i, char *t)
{
    t[0] = 0;
    bk_sel_fix();
    if (ui.opage == 2u || ui.opage == 7u) {   /* (0.9.49: SEL KEYS: K2 the key, K3 its SEL function; 0.9.93 REC BLK
                                          * alike, SEL BLK's K4 REC MODE) */
        uint32_t f = ui.opage == 7u ? recb_fn(ui.bk_sel) : selb_fn(ui.bk_sel);
        if (i == 1 && ui.bk_sel >= 11u)
            bk_key_name(ui.bk_sel, t);
        else if (i == 1)
            int_text((int32_t)ui.bk_sel % 11 + 1, t);
        else if (i == 2)
            text_cat(t, f ? BKF_LONG[f - 1u] : "ITS OWN");
        else if (i == 3 && ui.opage == 2u)
            text_cat(t, rec_bk() ? "BLACK KEYS" : "CLASSIC");
        return;
    }
    if (i == 0)
        text_cat(t, bk_preset() == BKP_FLEXOR ? "FLEXOR" : BKP_NAME[bk_preset()]);   /* (the foot's room) */
    else if (i == 1)
        int_text((int32_t)ui.bk_sel % 11 + 1, t);
    else if (i == 2)
        text_cat(t, BKF_LONG[bk_fn(ui.bk_sel)]);
    else if (ui.bk_sel < 11u && bk_fn(ui.bk_sel) == BKF_ARP)  /* (0.9.45: K4, an ARP key's own effect) */
        text_cat(t, OVL_NAME[arpk_fx(ui.bk_sel)]);
}
static void bk_turn(int i, int32_t d)
{
    int dir = d > 0 ? 1 : -1;
    if (NOVICE)
        return;
    if (ui.opage == 2u && i == 3) {      /* (0.9.93, FLEXOR: SEL BLK's K4 REC MODE: CLASSIC, REC as ever; BLACK KEYS, REC
                                          * as SEL, its tabs REC BLK and REC ASN in ARP) */
        (void)rl_at(0u);
        kx2.rsv[RL_RSV] = (uint8_t)(RL_TAG | (d > 0 ? 1u : 0u));
        bk_release_all();
        app_say("REC MODE", rec_bk() ? "BLACK KEYS" : "CLASSIC");
        set_dirty = 1u;
        ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
        return;
    }
    bk_sel_fix();
    if (ui.opage == 7u && i != 1) {      /* (0.9.93: REC BLK: K3 the key's function with REC, ITS OWN then every
                                          * function, round) */
        uint8_t *v;
        if (i != 2)
            return;
        bk_release_all();
        if (ui.bk_sel >= 11u)            /* (2 Dec 2026: REC + OCT- / OCT+, the player's own on every layout) */
            v = &set2.oct[2u + ui.bk_sel - 11u];
        else {
            if (bk_preset() == BKP_FLEXOR)   /* (FLEXOR LAYOUT's REC layer the preset's: edited, a CUSTOM of it
                                          * first) */
                bk_custom_of();
            v = rl_at(ui.bk_sel % 11u);
        }
        *v = (uint8_t)bkg_step(recb_fn(ui.bk_sel), dir, 1);   /* (4 Dec 2026: the grid's order; SCH, as PLY, not in
                                          * it: a key set to it still works) */
        bk_say();
        set_dirty = 1u;
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (ui.opage == 2u && i != 1) {      /* (0.9.49, FLEXOR: SEL KEYS: K3 the key's function with SEL, ITS OWN (none)
                                          * then every function, round) */
        uint8_t *v = ui.bk_sel >= 11u ? &set2.oct[ui.bk_sel - 11u] : &kx2.selk[ui.bk_sel % 11u];   /* (2 Dec 2026:
                                          * SEL + OCT- / OCT+) */
        if (i != 2)
            return;
        bk_release_all();
        if (bk_preset() == BKP_FLEXOR && ui.bk_sel < 11u)   /* (0.9.78: its SEL layer the preset's: edited, a CUSTOM of
                                          * it first) */
            bk_custom_of();
        *v = (uint8_t)bkg_step(selb_fn(ui.bk_sel), dir, 1);   /* (the grid's order, SCH not in it) */
        bk_say();
        set_dirty = 1u;
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (i == 0) {
        uint32_t p = (uint32_t)clamp((int32_t)bk_preset() + dir, 0, BKP_N - 1);
        if (p == bk_preset())
            return;
        bk_release_all();
        set.bkeys.bk[1] = (uint8_t)p;
        flexor_lay_fix(1);               /* (0.9.58: its key 5 RISE) */
        app_say("BLACK KEYS", BKP_NAME[p]);
    } else if (i == 1) {
        if (BK_SL_PAGE)                  /* (2 Dec 2026: OCT- OCT+ then the keys) */
            ui.bk_sel = (uint8_t)bk_slsel((uint32_t)clamp((int32_t)bk_slpos(ui.bk_sel) + dir, 0, 12));
        else
            ui.bk_sel = (uint8_t)clamp((int32_t)ui.bk_sel + dir, 0, (int32_t)nbk() - 1);   /* (0.9.58: the
                                          * REC key last; 0.9.93 not on REC BLK: REC is held there) */
        bk_say();
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    } else if (i == 2) {
        uint32_t f = bkg_step(bk_fn(ui.bk_sel), dir, 0);   /* (4 Dec 2026: the grid's order, SCH not in it) */
        bk_custom_of();                  /* (a preset: its copy, CUSTOM, then the key) */
        bk_release_all();
        set.bkeys.bk[2u + ui.bk_sel % 11u] = (uint8_t)f;
        bk_say();
    } else if (ui.bk_sel < 11u && bk_fn(ui.bk_sel) == BKF_ARP) {   /* K4 (0.9.45, FLEXOR): an ARP key's own effect, several ARP keys at
                                          * once each with its own */
        uint32_t e = ovl_next(arpk_fx(ui.bk_sel), dir);
        arpk_set_fx(ui.bk_sel, e);
        if (arpk_focus() == ui.bk_sel % 11u)
            set.ovl_pad = (uint8_t)((set.ovl_pad & ~15u) | e);
        ovl_push();
        app_say("ARP FX", OVL_NAME[e]);
    } else
        return;
    set_dirty = 1u;
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* the BLACK KEYS tab: the eleven keys as the FM-1 has them (3, 2, 3, 2, 1), each with its function, the one edited
 * lit; under them that key and its effect, then (4 Dec 2026) every function by family, the key's lit, those on another
 * key of the layer white, the others grey: 64..205 (the wave 20 rows above, the cards alone below, as BRK SEQ's) */
static void bk_draw_at(int32_t y0)       /* (drawn in page coordinates, 0 = screen row 64; the band set by cv_oy) */
{
    static const uint8_t GRP[11] = {0, 0, 0, 1, 1, 2, 2, 2, 3, 3, 4};
    uint32_t j, c, p = bk_preset(), used[2] = {0u, 0u};
    int sl = ui.opage == 2u || ui.opage == 7u, rl = ui.opage == 7u;   /* (0.9.49: SEL KEYS; 0.9.93 REC BLK) */
    uint32_t cur = sl ? (rl ? recb_fn(ui.bk_sel) : selb_fn(ui.bk_sel)) : bk_fn(ui.bk_sel);
    int32_t cc = bkg_cell(cur, sl);
    char t[40];
    (void)y0;
    for (j = 0; j < nbk() + (sl ? 2u : 0u); j++) {   /* (2 Dec 2026: SEL BLK / REC BLK, OCT- and OCT+ at the left) */
        uint32_t f = j < 11u ? bk_fn(j) : BKF_N, sf = rl ? recb_fn(j) : selb_fn(j);
        int32_t kw = sl ? 16 : 18, x = sl ? (j >= 11u ? 2 + (int32_t)(j - 11u) * 17
                                            : 40 + (int32_t)j * 17 + (int32_t)GRP[j] * 3)
                                     : 4 + (int32_t)j * 19 + (int32_t)GRP[j] * 6;
        int sel = j == ui.bk_sel, chop = sl ? !sf : f == BK_LAY[0][j];
        const char *n = sl ? (sf ? BKF_NAME[sf - 1u] : "-") : bk_short(j);
        uint32_t u = sl ? (sf ? sf - 1u : BKF_N) : f;
        if (u < BKF_N && !sel)
            used[u >> 5] |= 1u << (u & 31u);
        cv_rect(x, 1, kw, 28, sel ? C_WHITE : chop ? C_LINE : C_AMB);
        cv_rect(x + 1, 2, kw - 2, 26, sel ? C_HI : C_BLOCK);
        t[0] = 0;
        if (j >= 11u)
            text_cat(t, j == 11u ? "O-" : "O+");
        else
            int_text((int32_t)j + 1, t);
        text_in(x + 1, 2, kw - 2, 13, t, sel ? C_BLACK : C_DIM, 0, 0);   /* (15 Dec 2026: on their ink, the keys a pixel wider) */
        text_in(x + 1, 15, kw - 2, 13, n, sel ? C_BLACK : sl && !sf ? C_DIM : C_WHITE, 0, 0);
    }
    bk_key_name(ui.bk_sel, t);           /* (the key, its family, its function in full) */
    if (sl)
        text_cat(t, rl ? " + REC" : " + SEL");
    cv_text(6, 32, &FONT_XS, t, C_GRAY);
    if (cc >= 0) {
        uint32_t fm = bkg_fam((uint32_t)cc);
        cv_text(6 + text_w(&FONT_XS, t) + 6, 32, &FONT_XS, BKG_FAM[fm], BKG_COL[fm]);
    }
    if (sl) {
        t[0] = 0;
        text_cat(t, "WITHOUT: ");
        text_cat(t, ui.bk_sel >= 11u ? (ui.bk_sel == 11u ? "PITCH DOWN" : "PITCH UP") : bk_short(ui.bk_sel));
    } else {
        t[0] = 0;
        text_cat(t, BKP_NAME[p]);
    }
    cv_text(234 - text_w(&FONT_XS, t), 32, &FONT_XS, t, !sl && p == BKP_CUSTOM ? C_AMB : C_DIM);
    if (!sl && ui.bk_sel < 11u && bk_fn(ui.bk_sel) == BKF_ARP) {   /* (0.9.45: an ARP key with its own effect, K4) */
        cv_text(6, 42, &FONT_B, "ARP", C_HI);
        cv_text(6 + text_w(&FONT_B, "ARP "), 42, &FONT_B, OVL_NAME[arpk_fx(ui.bk_sel)], C_WHITE);
    } else
        cv_text(6, 42, &FONT_B, sl ? (cur ? BKF_LONG[cur - 1u] : "ITS OWN") : BKF_LONG[cur], C_HI);
    for (c = 0; c < 50u; c++) {          /* (the grid: 5 rows of 10, 23 x 15 a cell, from row 62) */
        uint8_t g = BK_GRID[c / 10u][c % 10u];
        uint32_t fm = bkg_fam(c);
        int32_t x = 2 + (int32_t)(c % 10u) * 23 + (c / 10u == 1u && c % 10u >= 3u ? 1 : 0), y = 62 + (int32_t)(c / 10u) * 16;
        int on = (int32_t)c == cc, use;
        const char *n;
        if (g == BKG_NONE || (g == BKG_OWN && !sl))
            continue;
        n = g == BKG_OWN ? "OWN" : BKF_NAME[g];
        use = g < BKF_N && (used[g >> 5] >> (g & 31u) & 1u);
        cv_rect(x, y, 22, 15, on ? C_HI : C_BLOCK);
        cv_rect(x, y + 13, 22, 2, on ? C_HI : BKG_COL[fm]);
        text_in(x, y, 22, 13, n, on ? C_BLACK : use ? C_WHITE : C_GRAY, 0, 0);
    }
}
static void draw_bk(void)
{
    uint32_t band;
    bk_sel_fix();
    for (band = 0; band < 3u; band++) {  /* (64..123, 124..183, 184..205) */
        uint32_t h = band < 2u ? 60u : 22u;
        cv_begin(240, h, C_BLACK);
        cv_oy = -(int32_t)band * 60;
        bk_draw_at(0);
        cv_oy = 0;
        cv_blit(0, 64u + band * 60u);
    }
}

static void ovl_value(int i, char *t);
static void ovl_step(int32_t d)          /* (0.9.52, FLEXOR: ALGORITHM, the effect K1-K3 tune: the next or the one before,
                                          * round, nothing played; the ARP key's too, as a key touched here) */
{
    uint32_t e = ovl_next(ovl_last, d);
    char t[16];
    arpk_set_fx(arpk_focus(), e);
    set.ovl_pad = (uint8_t)((set.ovl_pad & ~15u) | e);
    set_dirty = 1u;
    ovl_push();
    ovl_value(0, t);
    app_say(OVL_NAME[e], t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void mo_value(int i, char *t);   /* (0.9.85: ARP › MOTION, track.c) */
static void mo_turn(int i, int32_t d);
static void draw_motion(void);
static void as_value(int i, char *t);   /* (0.9.85: ARP › ASSIGN, track.c) */
static uint8_t as_rec;                   /* (0.9.93: REC ASN: track.c's ASSIGN page for REC + K1-K4) */
static void as_turn(int i, int32_t d);
static void draw_assign(void);
static void hk_value(int i, char *t);   /* (0.9.86: ARP › HOME K4, track.c) */
static void hk_turn(int i, int32_t d);
static void draw_hk4(void);
static void ms_value(int i, char *t);   /* (0.9.86: ARP › M SET, track.c) */
static void ms_turn(int i, int32_t d);
static void draw_mset(void);
static void ovl_value(int i, char *t)
{
    t[0] = 0;
    if (!LB_CUT_MOTION && ui.opage == 6u) {
        ms_value(i, t);
        return;
    }
    if (!LB_CUT_MOTION && ui.opage == 5u) {
        mo_value(i, t);
        return;
    }
    if (ui.opage == 4u) {
        hk_value(i, t);
        return;
    }
    if (ui.opage == 3u || ui.opage == 8u) {   /* (0.9.93: REC ASN, the same page for REC + K1-K4) */
        as_rec = ui.opage == 8u;
        as_value(i, t);
        return;
    }
    if (ui.opage >= 1u) {                /* (BLACK KEYS; 0.9.49 SEL KEYS) */
        bk_value(i, t);
        return;
    }
    if (ui.opage) {
        t[0] = 0;
        return;
    }
    if (i == 0) {
        int_text(set.ovl_amt[ovl_last & 15u], t);
        text_cat(t, " %");
    } else if (i == 1)                   /* (0.9.50, FLEXOR: K2 this effect's THRU: BREAK, KICK, THRU; K3 its RATE or
                                          * SWEEP, the one it has) */
        text_cat(t, ARP_THRU[arp_route(ovl_last)]);
    else if (i == 2) {
        int tk = ovl_time_kind(ovl_last);
        text_cat(t, tk == 1 ? OVL_RATE_NAME[set.ovl_rate & 3u] : tk == 2 ? OVL_SWEEP_NAME[set.ovl_sweep & 3u] : "-");
    } else if (ovl_last == OV_RISE)
        text_cat(t, rise_ret_name());    /* (0.9.95: RISE's K4 RETURN) */
    else
        text_cat(t, set.ovl_latch ? "ON" : "OFF");
}
static void ovl_turn(int i, int32_t d)
{
    char t[16];
    if (!LB_CUT_MOTION && ui.opage == 6u) {
        ms_turn(i, d);
        return;
    }
    if (!LB_CUT_MOTION && ui.opage == 5u) {
        mo_turn(i, d);
        return;
    }
    if (ui.opage == 4u) {
        hk_turn(i, d);
        return;
    }
    if (ui.opage == 3u || ui.opage == 8u) {
        as_rec = ui.opage == 8u;
        as_turn(i, d);
        return;
    }
    if (ui.opage >= 1u) {
        bk_turn(i, d);
        return;
    }
    if (ui.opage)
        return;
    if (i == 0) {
        uint8_t *a = &set.ovl_amt[ovl_last & 15u];
        *a = (uint8_t)clamp((int32_t)*a + d * 2, 0, 100);
    } else if (i == 1) {
        arp_thru_turn(ovl_last, d);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    } else if (i == 2 && ovl_time_kind(ovl_last) == 1)
        set.ovl_rate = (uint8_t)clamp((int32_t)set.ovl_rate + (d > 0 ? 1 : -1), 0, 3);
    else if (i == 2 && ovl_time_kind(ovl_last) == 2)
        sweep_turn(d);
    else if (i == 2)
        return;
    else if (ovl_last == OV_RISE)
        rise_ret_turn(d);
    else {
        set.ovl_latch = d > 0 ? 1u : 0u;
        if (!set.ovl_latch)
            ovl_latched = 0u;            /* (back to held: what was latched lets go) */
    }
    changed();
    ovl_push();
    ovl_value(i, t);
    app_say(i == 0 ? OVL_NAME[ovl_last & 15u] : i == 2 ? (ovl_time_kind(ovl_last) == 1 ? "RATE" : "SWEEP") : ovl_last == OV_RISE ? "RETURN" : "LATCH", t);
    ui.redraw |= RG_BLOCKS;
}

/* the OVERLAY page's strip: sixteen cards in key order, four by four; one sounding lit, one latched outlined amber,
 * the one K1 tunes outlined white; each with a bar of its amount and its key */
static void draw_ovl(void)
{
    uint32_t band, i, on = ovl_sounding() | ovl_held | ovl_latched | ovl_pad_bits();
    char t[4];
    if (!LB_CUT_MOTION && ui.opage == 6u) {   /* (0.9.86: M SET) */
        draw_mset();
        return;
    }
    if (!LB_CUT_MOTION && ui.opage == 5u) {   /* (0.9.85: MOTION) */
        draw_motion();
        return;
    }
    if (ui.opage == 4u) {                /* (0.9.86: HOME K4) */
        as_rec = 0u;
        draw_hk4();
        return;
    }
    if (ui.opage == 3u || ui.opage == 8u) {   /* (0.9.85: ASSIGN; 0.9.93 REC ASN) */
        as_rec = ui.opage == 8u;
        draw_assign();
        return;
    }
    if (ui.opage >= 1u) {                /* (BLACK KEYS; 0.9.49 SEL KEYS) */
        draw_bk();
        return;
    }
    for (band = 0; band < 2u; band++) {
        cv_begin(240, 52, C_BLACK);
        for (i = band * 8u; i < band * 8u + 8u; i++) {
            int32_t x = 1 + (int32_t)(i % 4u) * 60, y = (int32_t)((i / 4u) & 1u) * 26;
            int lit = on >> i & 1u, lat = ovl_latched >> i & 1u, sel = i == ovl_last;
            if (!ovl_ok(i)) {            /* (LOAF BREAKER BREAK: the KICK ones' places empty) */
                cv_rect(x, y, 57, 24, C_LINE);
                cv_rect(x + 1, y + 1, 55, 22, C_BLACK);
                continue;
            }
            cv_rect(x, y, 57, 24, lit ? C_HI : lat ? C_AMB : sel ? C_WHITE : C_LINE);
            cv_rect(x + 1, y + 1, 55, 22, lit ? C_HI : C_BLOCK);
            t[0] = 0;
            int_text((int32_t)i + 1, t);
            cv_text(x + 4, y + 1, &FONT_XS, OVL_NAME[i], lit ? C_BLACK : sel ? C_HI : C_GRAY);
            cv_text(x + 54 - text_w(&FONT_T, t), y + 12, &FONT_T, t, lit ? C_BLACK : C_DIM);   /* its key */
            if (arp_route(i))            /* (0.9.50: its THRU, BREAK or KICK alone) */
                cv_text(x + 4, y + 12, &FONT_T, arp_route(i) == 1u ? "BREAK" : "KICK", lit ? C_BLACK : C_AMB);
            cv_rect(x + 4, y + 18, 34, 2, lit ? C_BLOCK_HI : C_LINE);                         /* its amount */
            cv_rect(x + 4, y + 18, (int32_t)set.ovl_amt[i] * 34 / 100, 2, lit ? C_BLACK : lat ? C_AMB : C_GRAY);
        }
        cv_blit(0, 88u + band * 52u);
    }
}
