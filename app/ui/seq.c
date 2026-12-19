/* SPDX-License-Identifier: MPL-2.0 */
/* CHOPPAH: the pattern sequencer (SEQ), the drum lanes and REC. (Part of app.c's unity: included there in order.) */

/* ---- the pattern sequencer (SEQ) and the drum lanes: the white keys on the SEQ, KICK and SNARE / HAT pages, REC */
enum { SL_BREAK1, SL_BREAK2, SL_KICK, SL_KICK2, SL_KICK3, SL_KICK4, SL_SNARE, SL_SNARE2, SL_SNARE3, SL_SNARE4, SL_HAT,
       SL_HAT2, SL_HAT3, SL_HAT4, SL_CLAP, SL_CLAP2, SL_CLAP3, SL_CLAP4, NSEQL };   /* (0.9.30, FLEXOR: every drum four bars) */   /* (LOAF BREAKER, 0.209: the MELODY's two gone) */                /* GLOUPI BREAKS: the kick's four bars and the snare's two, a lane each;
                                          * LOAF BREAKER: the hat's two, the clap's two */
static const char *const SEQ_LANE_NAME[NSEQL] = {"STEPS 1-16", "STEPS 17-32", "KICK 1-16", "KICK 17-32", "KICK 33-48",
                                                 "KICK 49-64",
#if !LB_CUT_DRUMS                        /* (the CUSTOM: the kick's lanes alone, the drums' names never shown) */
                                                 "SNARE 1-16", "SNARE 17-32", "SNARE 33-48", "SNARE 49-64",
                                                 "HAT 1-16", "HAT 17-32", "HAT 33-48", "HAT 49-64", "CLAP 1-16",
                                                 "CLAP 17-32", "CLAP 33-48", "CLAP 49-64"
#endif
};
#define SQ_BRK_MIN 18                    /* LOAF BREAKER (0.242, FLEXOR): a break row's pitch, the rows' average (the grid's
                                          * height over its rows), between this (its number inside its box) and 24 */
#define SQ_BRK_MAX 24
#define SQ_H 162                         /* the picture's rows (screen 44..205; 0.9.86, FLEXOR: "enlève la ligne des
                                          * touches noires au dessus des carrés de knob pour gagner de la place pour le
                                          * séquenceur": 148 before, 44..191, the black keys' row under it) */
#define SQ_X 30                          /* the steps begin (the names before) */
static uint32_t text_n(const char *t) { uint32_t n = 0u; while (t[n]) n++; return n; }   /* (no libc's strlen on the FM-1) */
#define NDR_UI (LB_CUT_DRUMS ? 1u : NDRUMS)   /* (the drums the pages show: the CUSTOM, the kick alone) */
#define DR_UI0 (LB_NOKICK ? 1u : 0u)     /* (the first: LOAF BREAKER BREAK v2, no kick, the SNARE) */
#define SL_FIRST (LB_NOKICK ? SL_SNARE : SL_KICK)   /* (SEQ's first drum lane) */
static const char *const DRUM_NAME[NDRUMS] = {"KICK", "SNARE", "HAT", "CLAP"};
static const char *const DRUM_TAG[NDRUMS] = {"KICK", "SN", "HH", "CP"};   /* (EDIT's tabs) */
static const uint8_t SL_DR[NSEQL] = {0u, 0u, DR_KICK, DR_KICK, DR_KICK, DR_KICK, DR_SNARE, DR_SNARE, DR_SNARE, DR_SNARE,
                                     DR_HAT, DR_HAT, DR_HAT, DR_HAT, DR_CLAP, DR_CLAP, DR_CLAP, DR_CLAP};   /* a drum
                                          * lane's drum, and its bar */
static const uint8_t SL_BAR[NSEQL] = {0u, 1u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 3u, 0u, 1u, 2u, 3u};
static int sl_notes(uint32_t sl)         /* LOAF BREAKER: a drum lane: its keys act as they come up, a step held its
                                          * own knobs (K1 its note: the kick's, K2 HITS, K3 CHANCE, K4 NUDGE) */
{
    return sl >= SL_KICK && sl < NSEQL;
}
static int sl_tuned(uint32_t sl) { return sl >= SL_KICK && sl <= SL_KICK4; }
static int sl_kick(uint32_t sl) { return sl >= SL_KICK && sl <= SL_KICK4; }
static uint32_t sl_drum(uint32_t sl) { return SL_DR[sl % NSEQL]; }
static uint32_t sl_get(const pat_t *p, uint32_t sl)   /* the 16 steps a drum lane of SEQ (SL_KICK..) edits */
{
    return drum_bar(p, sl_drum(sl), SL_BAR[sl % NSEQL]);
}
static void sl_set(pat_t *p, uint32_t sl, uint32_t m)
{
    drum_bar_set(p, sl_drum(sl), SL_BAR[sl % NSEQL], m & 0xFFFFu);
}
static uint32_t sl_bars(const pat_t *p, uint32_t sl)   /* the bars its drum plays now: the kick 4, 2 or 1, the rest 2 or 1 */
{
    return drum_bars(p, sl_drum(sl));
}
static int sl_active(const pat_t *p, uint32_t sl)   /* a lane of SEQ the pattern has (its drum's length) */
{
    if (LB_CUT_DRUMS && sl >= SL_SNARE)     /* (the CUSTOM: the kick's lanes alone) */
        return 0;
    if (LB_NOKICK && sl_kick(sl))        /* (LOAF BREAKER BREAK v2: no kick lane) */
        return 0;
    return sl < SL_KICK || SL_BAR[sl % NSEQL] < sl_bars(p, sl);
}
static int sl_now(const brk_status_t *st, uint32_t sl)   /* the step playing in that lane's 16, -1 another bar or none */
{
    const pat_t *p = &pats.p[set.pattern % NPAT];
    if (!st->playing || st->bar64 < 0 || (uint32_t)(st->bar64 >> 4) % sl_bars(p, sl) != SL_BAR[sl % NSEQL])
        return -1;
    return st->bar64 & 15;
}
static void seq_lane_fix(void)           /* a lane the pattern hasn't (a length shortened, another pattern): its first */
{
    const pat_t *p = &pats.p[set.pattern % NPAT];
    if (!sl_active(p, ui.seq_lane))
        ui.seq_lane = (uint8_t)(ui.seq_lane - SL_BAR[ui.seq_lane % NSEQL]);
    if (LB_NOKICK && sl_kick(ui.seq_lane))   /* (LOAF BREAKER BREAK v2: no kick lane: the SNARE's) */
        ui.seq_lane = SL_SNARE;
}
static uint32_t seq_last_lane(void)      /* the pattern's last lane (its clap's, or the one before) */
{
    uint32_t sl = NSEQL - 1u;
    while (sl > SL_BREAK1 && !sl_active(&pats.p[set.pattern % NPAT], sl))
        sl--;
    return sl;
}
static int brk_shown(uint32_t sl)         /* (a break row on the grid: SELECT's FULL view, BREAK ROWS 16 or 32; 0.9.31,
                                          * FLEXOR: BEGINNER too) */
{
    (void)sl;                            /* (3 Dec 2026, FLEXOR: "tu supprime full et tu le remplace par drum que tu nommera
                                          * full (il s'appellera full mais sans le break)": the grid never shows the break's
                                          * rows now; its steps are BAR's and STEP's. set.brkv kept for an older firmware) */
    return 0;
}
/* (29 Nov 2026, a TEST, FLEXOR: "Montre moi ... ce que donnerai le séquenceur comme tu l'imagine"): SEQ's views BAR
 * (one bar of every drum, large, the four bars' map over it, the keys' numbers under it) and LANE (one drum's four bars,
 * its steps' HITS, COND, NUDGE and NOTE / OH under them); ui.seqv, 0 the grid as before */
enum { SV_GRID, SV_BAR, SV_LANE };
static int lane_ok(uint32_t sl)          /* (a lane ALGORITHM stops on: the pattern's drums, the break's rows shown) */
{
    if (ui.seqv == SV_BAR && sl < SL_KICK)   /* (BAR: the break's two halves, bars 1 and 2; LOAF KICKER none) */
        return !LB_NOBRK;
    if (ui.seqv == SV_LANE && sl < SL_KICK)   /* (LANE: the drums alone) */
        return 0;
    return sl >= SL_KICK ? sl_active(&pats.p[set.pattern % NPAT], sl) : brk_shown(sl);
}
static uint32_t sv_bar_order(uint8_t *o) /* BAR's ALGORITHM: bar by bar, its break half, KICK, SNARE, HAT, CLAP */
{
    uint32_t b, d, n = 0u;
    for (b = 0; b < 4u; b++) {
        if (b < 2u && !LB_NOBRK)
            o[n++] = (uint8_t)(SL_BREAK1 + b);
        for (d = DR_UI0; d < NDR_UI; d++)
            if (sl_active(&pats.p[set.pattern % NPAT], SL_KICK + d * 4u + b))
                o[n++] = (uint8_t)(SL_KICK + d * 4u + b);
    }
    return n;
}
static void seq_lane_step(int32_t d)     /* ALGORITHM (and SEQ again): the next lane the pattern has, top to bottom, round
                                          * (0.9.31, FLEXOR: the whole sequencer, the break's rows shown and every bar
                                          * of every drum) */
{
    int32_t sl = SEQ_BRK ? (d > 0 ? -1 : (int32_t)NSEQL) : (int32_t)ui.seq_lane, n;
    ui.seq_brk = 0u;
    if (ui.seqv == SV_BAR) {             /* (BAR: bar by bar, each drum in it) */
        uint8_t o[NSEQL];
        uint32_t k, at = 0u, m = sv_bar_order(o);
        for (k = 0; k < m; k++)
            if (o[k] == ui.seq_lane)
                at = k;
        ui.seq_lane = o[(at + (d > 0 ? 1u : m - 1u)) % m];
        return;
    }
    for (n = 0; n < (int32_t)NSEQL; n++) {
        sl = (sl + (d > 0 ? 1 : -1) + (int32_t)NSEQL) % (int32_t)NSEQL;
        if (lane_ok((uint32_t)sl)) {
            ui.seq_lane = (uint8_t)sl;
            return;
        }
    }
}
static void seq_view_set(uint32_t v)     /* SEQ's view (0.9.31, FLEXOR, SELECT): 0 FULL, the break's rows (SETTINGS' BREAK
                                          * ROWS: 16 or 32) and the drums; 1 DRUMS, the drums alone */
{
    ui.seqv = SV_GRID;
    set.brkv = (uint8_t)(BRKV_TAG | (v ? 0u : bk_seq() & 2u ? 1u : 2u));
    set_dirty = 1u;
    ui.seq_brk = 0u;
    if (!lane_ok(ui.seq_lane))
        seq_lane_step(1);
}
static void sv_set(uint32_t v)           /* (BAR or LANE: the lane kept if it has a place there) */
{
    ui.seqv = (uint8_t)v;
    ui.seq_brk = 0u;
    if (!lane_ok(ui.seq_lane))
        ui.seq_lane = SL_FIRST;
}
static uint8_t rec_step;                 /* LOAF BREAKER: REC stopped, step by step (and STEP): the step the next key writes */
static void step_say(const char *what);
/* PATTERN's tabs (3 Dec 2026, FLEXOR: "SEQ + BRK SEQ seulement mais tu supprime full et tu le remplace par drum que tu
 * nommera full ... et tu met groove tout a la fin des onglets"): 0 BAR, 1 LANE, 2 FULL (the drums alone: the grid with
 * the break's rows gone from the tabs), 3 STEP, 4 GROOVE (GP_FILL); SELECT round them from any. (KICK+BRK, the
 * pattern's kick lane over BRK SEQ, a tab in 0.9.117-0.9.118, and BRK SEQ itself, back on HOME's last tab: FLEXOR,
 * 4 Dec 2026) */
#define PAT_TABS 5u
static uint32_t pat_tab_pos(void)
{
    if (ui.page == PG_GLOBAL)
        return 4u;
    if (ui.seqv == SV_KK)
        return 10u;                      /* (18 Dec 2026: page 2, KICK KEYS) */
    return ui.seqv == SV_BAR ? 0u : ui.seqv == SV_LANE ? 1u : ui.seqv == SV_STEP ? 3u : 2u;
}
static void pat_tab_go(uint32_t v)
{
    if (v == 4u) {
        global_part(GP_FILL);
        return;
    }
    ui.page = PG_SEQ;
    if (v >= 10u) {                      /* (18 Dec 2026: KICK KEYS) */
        ui.seqv = SV_KK;
        ui.seq_brk = 0u;
        return;
    }
    if (v == 3u) {                       /* (29 Nov 2026, FLEXOR: STEP) */
        sv_set(SV_STEP);
        step_say("STEP");
    } else if (v < 2u)
        sv_set(v ? SV_LANE : SV_BAR);
    else
        seq_view_set(1u);
}
static void seq_view_turn(int32_t d)     /* SELECT on PATTERN's tabs, round */
{
    pat_tab_go(ui.seqv == SV_KK ? 0u : (pat_tab_pos() + (d > 0 ? 1u : PAT_TABS - 1u)) % PAT_TABS);
}
static void seq_value(int i, char *t);
enum { UNDO_RANDOM = 1, UNDO_CLEAR, UNDO_LANE };   /* (UNDO_LANE + the knob) */
static void undo_mark(uint32_t what);
static uint32_t n_slices(void)
{
    const brk_break_t *b = brk_get_break();
    return b && b->nslices < 16u ? b->nslices : 16u;
}
static pat_t *pat_now(void) { return &pats.p[set.pattern % NPAT]; }

/* undo: a copy of the pattern taken before a change that wipes (SEL + ARP, SEL + REC, the drum lanes' FILL, CLEAR /
 * 4X4, COPY); a burst of the same change within 1.5 s is one. SEL + SAVE swaps it back in, and again swaps it out (redo) */
static pat_t undo_pat;
static uint8_t undo_kn[13];              /* (LOAF BREAKER: its kick notes kept apart, pats.kn; its drums' HITS) */
static uint8_t undo_steps[STEPB_N];
static uint16_t undo_dx[6];              /* (0.9.30: its drums' bars 3 and 4) */
static uint8_t undo_idx = 0xFFu, undo_what;
static uint32_t undo_t;
static void undo_mark(uint32_t what)     /* what: which change (UNDO_*), a burst of the same one is one */
{
    uint32_t now = plat_ms(), k;
    if (undo_idx != set.pattern % NPAT || what != undo_what || now - undo_t > 1500u) {
        undo_what = (uint8_t)what;
        undo_pat = *pat_now();
        undo_idx = (uint8_t)(set.pattern % NPAT);
        for (k = 0; k < 13u; k++)
            undo_kn[k] = pats.kn[undo_idx][k];
        for (k = 0; k < STEPB_N; k++)
            undo_steps[k] = steps.b[undo_idx][k];
        for (k = 0; k < 6u; k++)
            undo_dx[k] = dx.b[set.pgrp % NGRP][undo_idx][k];
    }
    undo_t = now;
}
static void undo_swap(void)
{
    pat_t t;
    char n[6] = "P";
    if (undo_idx >= NPAT) {
        app_say("UNDO", "NOTHING YET");
        return;
    }
    t = pats.p[undo_idx];
    pats.p[undo_idx] = undo_pat;
    undo_pat = t;
    {
        uint32_t k;
        for (k = 0; k < 13u; k++) {
            uint8_t b = pats.kn[undo_idx][k];
            pats.kn[undo_idx][k] = undo_kn[k];
            undo_kn[k] = b;
        }
        for (k = 0; k < STEPB_N; k++) {
            uint8_t b = steps.b[undo_idx][k];
            steps.b[undo_idx][k] = undo_steps[k];
            undo_steps[k] = b;
        }
        for (k = 0; k < 6u; k++) {
            uint16_t b = dx.b[set.pgrp % NGRP][undo_idx][k];
            dx.b[set.pgrp % NGRP][undo_idx][k] = undo_dx[k];
            undo_dx[k] = b;
        }
    }
    undo_t = 0u;                         /* (the next change takes a fresh copy) */
    if (undo_idx == set.pattern % NPAT)
        pat_apply();
    set_dirty = 1u;
    int_text((int32_t)(set.pgrp % NGRP * NPAT + undo_idx) + 1, n + 1);
    app_say("UNDO", n);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* LOAF BREAKER: SEL + SEQ copies the pattern playing; SEL + SEQ on another pattern pastes it there (all of it: the
 * break's steps, every drum and its length), once (SEL + SAVE takes it back) */
static pat_t clip_pat;
static uint8_t clip_kn[13], clip_steps[STEPB_N];
static uint16_t clip_dx[6];
static int8_t clip_from = -1;            /* the pattern copied, -1 none */
static uint8_t clip_pbp;                 /* (the copied pattern's BRK SEQ pattern, set2.pbp) */
static void pat_copy_paste(void)
{
    char t[16] = "P";
    uint32_t cur = set.pattern % NPAT, all = pat_cur(), k;   /* (its slot in the group; its number in all 64) */
    if (clip_from < 0 || (uint32_t)clip_from == all) {
        clip_pat = pats.p[cur];
        for (k = 0; k < 13u; k++)
            clip_kn[k] = pats.kn[cur][k];
        for (k = 0; k < STEPB_N; k++)
            clip_steps[k] = steps.b[cur][k];
        for (k = 0; k < 6u; k++)
            clip_dx[k] = dx.b[set.pgrp % NGRP][cur][k];
        clip_pbp = set2.pbp[all % 64u];  /* (3 Dec 2026: its BRK SEQ pattern too) */
        clip_from = (int8_t)all;
        int_text((int32_t)all + 1, t + 1);
        app_say("COPIED", t);
        return;
    }
    undo_mark(UNDO_CLEAR);
    pats.p[cur] = clip_pat;
    for (k = 0; k < 13u; k++)
        pats.kn[cur][k] = clip_kn[k];
    for (k = 0; k < STEPB_N; k++)
        steps.b[cur][k] = clip_steps[k];
    for (k = 0; k < 6u; k++)
        dx.b[set.pgrp % NGRP][cur][k] = clip_dx[k];
    set2.pbp[all % 64u] = clip_pbp;
    if (clip_pbp && clip_pbp - 1u < PL_WHEEL && clip_pbp - 1u != set2.pl_cur % PL_WHEEL) {
        set2.pl_cur = (uint8_t)(clip_pbp - 1u);
        poly_push();
    }
    pat_apply();
    set_dirty = 1u;
    {
        char u[4];
        int_text(clip_from + 1, t + 1);
        int_text((int32_t)all + 1, u);
        text_cat(t, " > P");
        text_cat(t, u);
    }
    clip_from = -1;
    app_say("PASTED", t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static uint32_t pat_len(void)            /* the steps the engine plays of a pattern: the break's (2 bars: 32) */
{
    const brk_break_t *b = brk_get_break();
    uint32_t n = (b ? b->bars : 2u) * BRK_STEPS_PER_BAR;
    return n < PAT_STEPS ? n : PAT_STEPS;
}
static void lane_toggle(uint32_t sl, uint32_t i)   /* sl: SL_KICK.. */
{
    uint32_t m = sl_get(pat_now(), sl) ^ 1u << i;
    sl_set(pat_now(), sl, m);
    tut_lane++;                          /* (LOAF BREAKER: the TUTORIAL's count) */
    pat_lanes_out();
    say_int(m >> i & 1u ? DRUM_NAME[sl_drum(sl)] : "OFF", (int32_t)i + 1 + 16 * (int32_t)SL_BAR[sl % NSEQL], "");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
    set_dirty = 1u;
}
/* REC: the step a key or a note lands on (the one playing, or the next past its middle) */
static uint32_t rec_at(uint32_t len, int bar)
{
    brk_status_t st;
    int32_t k;
    brk_status(&st);
    k = bar ? st.bar16 : st.step;
    if (k < 0)
        k = 0;
    return ((uint32_t)k + (st.phase > 0.5f ? 1u : 0u)) % len;
}
static int playing_now(void)
{
    brk_status_t st;
    brk_status(&st);
    return st.playing;
}
static void rec_slice(uint32_t s)
{
    int live = playing_now();
    uint32_t n = pat_len(), k = live ? rec_at(n, 0) : rec_step % n;   /* (stopped: the step shown, then the next) */
    pat_now()->st[k][0] = (uint8_t)(s + 2u);
    pat_step_out(k);
    set_dirty = 1u;
    if (!live) {
        char t[12], u[4];
        rec_step = (uint8_t)((k + 1u) % n);
        int_text((int32_t)rec_step + 1, t);
        int_text((int32_t)n, u);
        text_cat(t, " / ");
        text_cat(t, u);
        app_say("REC STEP", t);
        ui.redraw |= RG_BLOCKS;
    }
}
/* LOAF BREAKER: REC stopped, step by step: OCT+ a REST (the step left as it is, on to the next), OCT- a step back */
static void rec_move(int32_t d)
{
    char t[12], u[4];
    uint32_t n = pat_len();
    rec_step = (uint8_t)((rec_step % n + (d > 0 ? 1u : n - 1u)) % n);
    int_text((int32_t)rec_step + 1, t);
    int_text((int32_t)n, u);
    text_cat(t, " / ");
    text_cat(t, u);
    app_say(d > 0 ? "REST" : "BACK", t);
    ui.redraw |= RG_BLOCKS;
}
/* STEP (29 Nov 2026, FLEXOR: "à la fin du séquenceur une fonction pour jouer, quand le break est sur pause, une séquence
 * de break avec les touches blanches en mode step by step avec la dernière touche noire qui devient une fonction REST
 * uniquement dans ce mode"): SEQ's last view, after GROOVE. Stopped, a white key plays its slice and writes it on the
 * step rec_step, then on to the next; the last black key (11) a REST: the step off (no slice starts there), on to the
 * next. ALGORITHM and K1 the step, K2 its slice, K3 its ROLL (29 Nov 2026, FLEXOR: "un roll 3/16 assigné à un step":
 * the slice again every 1/4 .. 1/64, through the RESTs after it, app.c sroll_*, brk.c sr_*), K4 CLEAR (five detents
 * right: every step back to the loop, no roll). A white key still held: K2 and K3 that key's step, the one it wrote.
 * Playing, the keys play as on HOME (REC writes them live, as ever); key 11 its own function */
static const char *const SROLL_NAME[BRK_SROLL_N] = {"OFF", "1/4", "3/16", "1/8", "3/32", "1/8T", "1/16", "1/16T",
                                                     "1/32", "1/64"};
static int8_t step_hk = -1;              /* (the white key that wrote last, while held: its step) */
static uint8_t step_hs;
static int step_entry(void) { return ui.page == PG_SEQ && ui.seqv == SV_STEP && !playing_now(); }
#define UNDO_STEP 12u
static void step_say(const char *what)
{
    char t[40], u[4];
    uint32_t n = pat_len();
    t[0] = 0;
    text_cat(t, "STEP ");
    int_text((int32_t)(rec_step % n) + 1, t + 5);
    text_cat(t, " / ");
    int_text((int32_t)n, u);
    text_cat(t, u);
    if (!playing_now() && sroll_of(set.pattern, rec_step % n)) {   /* (on a step with a ROLL: its rate) */
        text_cat(t, "  ROLL ");
        text_cat(t, SROLL_NAME[sroll_of(set.pattern, rec_step % n)]);
    }
    app_say(what, playing_now() ? "STOP TO WRITE" : t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static uint32_t step_tgt(void)           /* (the step K2 / K3 edit: a held key's, else the outlined one) */
{
    if (step_hk >= 0 && ui.keys >> WK[step_hk] & 1u)
        return step_hs;
    step_hk = -1;
    return rec_step % pat_len();
}
static void step_write(uint32_t v, int key)   /* (v: st[k][0], 0 a REST, 2 + a slice; key the white key, -1 none) */
{
    uint32_t n = pat_len(), k = rec_step % n;
    char t[16];                          /* (3 Dec 2026, FLEXOR: "la touche 10 fait planter la machine dans l'onglet
                                          * STEP": t[8] took "SLICE 9" and its end, "SLICE 10" ran past it on the stack) */
    undo_mark(UNDO_STEP);
    step_hk = (int8_t)key;
    step_hs = (uint8_t)k;
    pat_now()->st[k][0] = (uint8_t)v;
    sroll_set(set.pattern, k, 0u);       /* (a new hit: no roll till K3 gives it one) */
    pat_step_out(k);
    set_dirty = 1u;
    rec_step = (uint8_t)((k + 1u) % n);
    t[0] = 0;
    if (v >= 2u) {
        text_cat(t, "SLICE ");
        int_text((int32_t)v - 1, t + 6);
    }
    step_say(v >= 2u ? t : "REST");
}
static uint8_t step_clr_n;
static uint32_t step_clr_t;
static void step_value(int i, char *t)
{
    uint32_t n = pat_len(), k = i == 1 || i == 2 ? step_tgt() : rec_step % n, v = pat_now()->st[k][0];
    t[0] = 0;
    if (i == 0) {
        char u[4];
        int_text((int32_t)k + 1, t);
        text_cat(t, " / ");
        int_text((int32_t)n, u);
        text_cat(t, u);
    } else if (i == 1) {
        if (v >= 2u)
            int_text((int32_t)v - 1, t);
        else
            text_cat(t, v ? "LOOP" : "REST");
    } else if (i == 2)
        text_cat(t, SROLL_NAME[sroll_of(set.pattern, k)]);
    else if (step_clr_n && plat_ms() - step_clr_t < 2000u) {
        int_text(5 - (int32_t)step_clr_n, t);
        text_cat(t, " MORE >");
    } else
        text_cat(t, "TURN 5X >");
}
static void step_turn(int i, int32_t d)
{
    uint32_t n = pat_len(), k = rec_step % n;
    uint8_t *b = pat_now()->st[k];
    char t[16];
    if (i == 0) {
        rec_step = (uint8_t)((k + (d > 0 ? 1u : n - 1u)) % n);
        step_say("STEP");
        return;
    }
    if (i == 3) {                        /* CLEAR: five detents right within 2 s of each other; left starts again */
        uint32_t now = plat_ms(), s;
        if (d < 0 || now - step_clr_t > 2000u)
            step_clr_n = 0u;
        step_clr_t = now;
        if (d > 0 && ++step_clr_n >= 5u) {
            step_clr_n = 0u;
            undo_mark(UNDO_CLEAR);
            for (s = 0; s < PAT_STEPS; s++) {
                pat_now()->st[s][0] = 1u;
                sroll_set(set.pattern, s, 0u);
                pat_step_out(s);
            }
            rec_step = 0u;
            set_dirty = 1u;
            app_say("STEP", "CLEARED: THE LOOP AGAIN");
        } else {
            step_value(3, t);
            app_say("CLEAR", d > 0 ? t : "TURN 5X RIGHT");
        }
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    k = step_tgt();
    b = pat_now()->st[k];
    undo_mark(UNDO_STEP);
    if (i == 1)                          /* REST, LOOP, slices 1.. */
        b[0] = (uint8_t)clamp((int32_t)b[0] + (d > 0 ? 1 : -1), 0, (int32_t)(n_slices() + 1u));
    else                                 /* ROLL: OFF, 1/4 .. 1/64 */
        sroll_set(set.pattern, k, (uint32_t)clamp((int32_t)sroll_of(set.pattern, k) + (d > 0 ? 1 : -1), 0,
                                                  (int32_t)BRK_SROLL_N - 1));
    pat_step_out(k);
    set_dirty = 1u;
    step_value(i, t);
    app_say(i == 1 ? "SLICE" : "ROLL", t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void midi_slice(int s, int on)    /* a note 48..63: as the white key, recorded with REC */
{
    if (on && ui.rec)
        rec_slice((uint32_t)s);
    brk_key(s, on);
}
static void midi_drum(uint32_t d)        /* a drum note (DR_*): the hit now, and with REC into its lane */
{
    if (d == DR_KICK)
        kick_hit();
    else if (LB_CUT_DRUMS)                  /* (the CUSTOM: no drums) */
        return;
    else
        perc_hit(d - 1u);
    if (ui.rec && playing_now()) {
        brk_status_t st;
        uint32_t k, b;
        brk_status(&st);                 /* (into its bar playing, the nearest of the tempo's 16ths: 16 Dec 2026, the
                                          * break's step's phase put every hit on an even 16th in HALF, and a quarter
                                          * of a 16th early or late in DOUBLE) */
        k = ((uint32_t)(st.bar64 < 0 ? 0 : st.bar64) + (st.phase16 > 0.5f ? 1u : 0u)) % 64u;
        b = (k >> 4) % drum_bars(pat_now(), d);
        drum_bar_set(pat_now(), d, b, drum_bar(pat_now(), d, b) | 1u << (k & 15u));
        pat_lanes_out();
        set_dirty = 1u;
    }
}
static void midi_ohat(void)             /* (0.9.97: MIDI 46, the hat open: the hit now, and with REC into its lane, OH) */
{
    if (LB_CUT_DRUMS)
        return;
    perc_hit(PV_STAB);
    if (ui.rec && playing_now()) {
        brk_status_t st;
        uint32_t k, b;
        brk_status(&st);
        k = ((uint32_t)(st.bar64 < 0 ? 0 : st.bar64) + (st.phase16 > 0.5f ? 1u : 0u)) % 64u;
        b = (k >> 4) % drum_bars(pat_now(), DR_HAT);
        drum_bar_set(pat_now(), DR_HAT, b, drum_bar(pat_now(), DR_HAT, b) | 1u << (k & 15u));
        hat_open_set(set.pattern, b * 16u + (k & 15u), 1);
        pat_lanes_out();
        set_dirty = 1u;
    }
}
/* K1-K4 on a drum lane (SEQ): FILL n hits spread evenly (Euclidean, from the downbeat), KICK FLT (LOAF BREAKER, in
 * place of ROTATE: the kick's DJ filter, HOME's K3's),
 * CLEAR (left) or four on the floor (right), LENGTH (GLOUPI BREAKS, in place of COPY: the kick 16, 32 or 64 steps, the
 * snare 16 or 32) */
static void kick_mem_turn(int32_t d);    /* (kick.c, perc.c: further on) */
static void perc_mem_turn(uint32_t v, int32_t d);
static void lane_sound_turn(int32_t d)   /* LOAF BREAKER: SEQ K2 on a drum lane: what it plays */
{
    uint32_t dr = sl_drum(ui.seq_lane);
    if (dr == DR_KICK)
        kick_mem_turn(d);
    else
        perc_mem_turn(dr - 1u, d);
}
static void lane_sound_text(char *t)
{
    uint32_t dr = sl_drum(ui.seq_lane);
    t[0] = 0;
    text_cat(t, dr == DR_KICK ? "KICK " : DRUM_NAME[dr]);
    if (dr != DR_KICK)
        text_cat(t, " ");
    int_text((int32_t)(dr == DR_KICK ? set.kslot % KICK_MEMS : *perc_slot(dr - 1u)) + 1, t + text_n(t));
}
/* LOAF BREAKER (FLEXOR, 11 Nov 2026): BEGINNER's drum lanes as EXPERT's (0.229: K1 FILL again, the BEAT presets of
 * 0.224-0.228 gone, FLEXOR: "a sequencer without them"), but no step menu (a step held: nothing) and K4 LENGTH the
 * kick's alone (0.227: 16, 32, 64; a drum lane says EXPERT) */
/* (8 Dec 2026, FLEXOR: "quand je change de note sur une step et qu'il n'y a pas de tuile posée dessus ... poser une note,
 * ça compte comme si j'avais posé une step ... sinon on a l'impression qu'on change rien") a held step's setting turned
 * (its NOTE, HH / OH, HITS, COND, NUDGE): an empty step comes on with it, as if its key had put it */
static void held_step_on(void)
{
    uint32_t s = ui.note_key - 1u, m = sl_get(pat_now(), ui.seq_lane);
    if (!ui.note_key || m >> s & 1u)
        return;
    sl_set(pat_now(), ui.seq_lane, m | 1u << s);
    tut_lane++;
    pat_lanes_out();
    ui.redraw |= RG_BLOCKS;
}
static void lane_knob(int i, int32_t d)
{
    static const char *const NAME[4] = {"FILL", "SOUND", "LANE", "LENGTH"};
    uint32_t m = sl_get(pat_now(), ui.seq_lane), n = 0u, k;
    char t[16];
    if (NOVICE && ui.note_key) {
        easy_no("STEP SETTINGS");        /* (BEGINNER: no step menu) */
        return;
    }                                    /* (5 Dec 2026: BEGINNER's drum lanes their LENGTH too, 16 / 32 / 64: 0.227's
                                          * "16 STEPS" was out of date since every drum starts 32) */
    if (ui.note_key && sl_notes(ui.seq_lane) && (i || !sl_tuned(ui.seq_lane))) {   /* LOAF BREAKER: a step held, K2
                                          * its HITS (1..4 in its step), K3 its CHANCE, K4 its NUDGE (later) */
        uint32_t s = ui.note_key - 1u, dr = sl_drum(ui.seq_lane), ks = SL_BAR[ui.seq_lane % NSEQL] * 16u + s;
        uint8_t *b = stepb(set.pattern, dr, ks);
        static const char *const W[4] = {"", "HITS", "COND", "NUDGE"};
        if (!i && dr == DR_HAT) {        /* (0.9.97, FLEXOR: K1 on a hat step, HH (closed) or OH (open): right open) */
            hat_open_set(set.pattern, ks, d > 0);
            held_step_on();
            ui.note_turned = 1u;
            set_dirty = 1u;
            say_int("HAT", (int32_t)ks + 1, "");
            app_say(ui.msg[0], d > 0 ? "OH: OPEN" : "HH: CLOSED");
            ui.redraw |= RG_BLOCKS | RG_FOOT;
            return;
        }
        if (!i)
            return;                      /* (K1: the snare and the clap have no note) */
        if (i == 1)
            *b = (uint8_t)((*b & ~3u) | (uint32_t)clamp((int32_t)(*b & 3u) + (d > 0 ? 1 : -1), 0, 3));
        else if (i == 2)                 /* (LOAF BREAKER TEST: ALWAYS, 75 %, 50 %, 25 %, 1:2, 2:2, FILL, NOT FILL) */
            *b = (uint8_t)((*b & ~0x1Cu) | (uint32_t)clamp((int32_t)(*b >> 2 & 7u) + (d > 0 ? 1 : -1), 0, 5) << 2);   /* (0.244: FILL, NOT
                                          * FILL gone with the FILL) */
        else
            *b = (uint8_t)((*b & 0x1Fu) | (uint32_t)clamp((int32_t)(*b >> 5) + (d > 0 ? 1 : -1), 0, 7) << 5);
        held_step_on();
        ui.note_turned = 1u;
        set_dirty = 1u;
        seq_value(i, t);
        say_int(W[i & 3], (int32_t)ks + 1, "");   /* ("HITS 5": the step) */
        app_say(ui.msg[0], t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (i == 0 && ui.note_key && sl_tuned(ui.seq_lane)) {   /* LOAF BREAKER: a kick step held, K1: its note, -8 .. +7
                                          * semitones (that step of the lane's bar: K1..K4) */
        uint32_t s = ui.note_key - 1u, ks = SL_BAR[ui.seq_lane % NSEQL] * 16u + s;
        int32_t v = kick_note(pat_now(), ks) + (d > 0 ? 1 : -1);
        kick_note_set(pat_now(), ks, v);
        held_step_on();
        ui.note_turned = 1u;
        set_dirty = 1u;
        t[0] = 0;
        v = kick_note(pat_now(), ks);
        if (v > 0)
            text_cat(t, "+");
        int_text(v, t + (v > 0 ? 1 : 0));
        text_cat(t, " ST");
        say_int("KICK NOTE", (int32_t)ks + 1, "");
        app_say(ui.msg[0], t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;   /* (8 Dec 2026, FLEXOR: the foot's NOTE card at each detent, as the header) */
        return;
    }
    if (i == 1) {                        /* LOAF BREAKER: K2 what this lane plays (the drums' filter: HOME's K3 alone):
                                          * the kick's lanes KICK 1-10, the snare's, the hat's, the clap's their
                                          * memories, the MELODY's the pattern's instrument (a step held: its HITS) */
        lane_sound_turn(d);
        ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
        return;
    }
    if (i == 3) {                        /* GLOUPI BREAKS: LENGTH, the kick 16, 32 or 64 steps, the snare 16 or 32 */
        uint8_t *len = &PAT_LEN(pat_now());
        if (sl_kick(ui.seq_lane)) {      /* the kick: 16, 32 or 64 steps, right longer */
            uint32_t at = kick_bars(pat_now()) == 1u ? 0u : kick_bars(pat_now()) == 2u ? 1u : 2u;
            at = (uint32_t)clamp((int32_t)at + (d > 0 ? 1 : -1), 0, 2);
            *len = (uint8_t)((*len & ~(PAT_KICK16 | PAT_KICK32)) | (at == 0u ? PAT_KICK16 : at == 1u ? PAT_KICK32 : 0u));
        } else {                         /* the snare, the hat, the clap: 16, 32 or 64 (0.9.30), right longer */
            uint32_t dr = sl_drum(ui.seq_lane), at = drum_bars(pat_now(), dr) / 2u;   /* (0, 1, 2) */
            at = (uint32_t)clamp((int32_t)at + (d > 0 ? 1 : -1), 0, 2);
            *len = (uint8_t)((*len & ~(LEN_BIT[dr] | LEN64[dr])) | (at == 1u ? LEN_BIT[dr] : at == 2u ? LEN64[dr] : 0u));
        }
        pat_lanes_out();
        seq_lane_fix();
        set_dirty = 1u;
        seq_value(i, t);
        app_say(NAME[i], t);
        ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
        return;
    }
    undo_mark(UNDO_LANE + (uint32_t)i);
    if (i == 0) {
        for (k = m; k; k >>= 1)
            n += k & 1u;
        n = (uint32_t)clamp((int32_t)n + (d > 0 ? 1 : -1), 0, 16);
        for (m = 0u, k = 0u; k < 16u; k++)
            if (k * n % 16u < n)
                m |= 1u << k;
    } else                               /* CLR / 4X4: left the lane's bar cleared, right four on the floor (LOAF
                                          * BREAKER: no more 8X8, 16X16, 2-STEP, HALF-TIME after it) */
        m = d > 0 ? 0x1111u : 0u;
    sl_set(pat_now(), ui.seq_lane, m);
    pat_lanes_out();
    set_dirty = 1u;
    seq_value(i, t);
    app_say(NAME[i], i == 2 ? (m ? "4X4" : "CLEARED") : t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* LOAF BREAKER: SEQ held, the lane shown: + a white key 1..4, its bar copied onto that one (its steps' HITS, COND,
 * NUDGE and notes with it); + K1, the whole lane (every bar of its drum, or the break's 32 steps) a step later or
 * earlier, round; + REC, every drum lane of the pattern cleared, the break kept. SEL + SAVE undoes each */
static uint32_t lane_len(const pat_t *p, uint32_t sl)   /* the lane's steps: the break 32, a drum its bars' */
{
    return sl < SL_KICK ? PAT_STEPS : 16u * sl_bars(p, sl);
}
static void seq_copy_bar(uint32_t to)
{
    pat_t *p = pat_now();
    uint32_t sl = ui.seq_lane % NSEQL, from = SL_BAR[sl], s, d = sl_drum(sl);
    char t[24] = "BAR ", n[4];
    if (to * 16u >= lane_len(p, sl)) {
        app_say("COPY", "THE LANE HAS NO SUCH BAR");
        return;
    }
    if (to == from)
        return;
    undo_mark(UNDO_LANE + 4u);
    for (s = 0; s < 16u; s++) {
        uint32_t a = from * 16u + s, b = to * 16u + s, k;
        if (sl < SL_KICK) {
            for (k = 0; k < 4u; k++)
                p->st[b][k] = p->st[a][k];
            pat_step_out(b);
            continue;
        }
        *stepb(set.pattern, d, b) = *stepb(set.pattern, d, a);
        if (d == DR_KICK)
            kick_note_set(p, b, kick_note(p, a));
    }
    if (sl >= SL_KICK) {
        drum_bar_set(p, d, to, drum_bar(p, d, from));
        pat_lanes_out();
    }
    set_dirty = 1u;
    int_text((int32_t)from + 1, n);
    text_cat(t, n);
    text_cat(t, " > BAR ");
    int_text((int32_t)to + 1, n);
    text_cat(t, n);
    app_say("COPY", t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void seq_rotate(int32_t d)
{
    pat_t *p = pat_now();
    uint32_t sl = ui.seq_lane % NSEQL, n = lane_len(p, sl), dr = sl_drum(sl), s, k;
    uint8_t on[64], sb[64], br[PAT_STEPS][4];
    int8_t nt[64];
    undo_mark(UNDO_LANE + 5u);
    for (s = 0; s < n; s++) {            /* (the lane as it is) */
        if (sl < SL_KICK) {
            for (k = 0; k < 4u; k++)
                br[s][k] = p->st[s][k];
            continue;
        }
        on[s] = (uint8_t)(drum_bar(p, dr, s >> 4) >> (s & 15u) & 1u);
        sb[s] = *stepb(set.pattern, dr, s);
        nt[s] = (int8_t)(dr == DR_KICK ? kick_note(p, s) : dr == DR_HAT ? hat_open(set.pattern, s) : 0);   /* (0.9.97:
                                          * the hat's OPEN marks with their steps) */
    }
    for (s = 0; s < n; s++) {            /* (each step takes the one before it, or after it) */
        uint32_t f = (s + (d > 0 ? n - 1u : 1u)) % n;
        if (sl < SL_KICK) {
            for (k = 0; k < 4u; k++)
                p->st[s][k] = br[f][k];
            pat_step_out(s);
            continue;
        }
        *stepb(set.pattern, dr, s) = sb[f];
        if (dr == DR_KICK)
            kick_note_set(p, s, nt[f]);
        else if (dr == DR_HAT)
            hat_open_set(set.pattern, s, nt[f] != 0);
    }
    if (sl >= SL_KICK) {
        for (k = 0; k < n / 16u; k++) {
            uint32_t m = 0u;
            for (s = 0; s < 16u; s++)
                m |= (uint32_t)on[(k * 16u + s + (d > 0 ? n - 1u : 1u)) % n] << s;
            drum_bar_set(p, dr, k, m);
        }
        pat_lanes_out();
    }
    set_dirty = 1u;
    app_say("SHIFT", d > 0 ? "A STEP LATER" : "A STEP EARLIER");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void seq_clear_drums(void)
{
    pat_t *p = pat_now();
    uint32_t d, b;
    undo_mark(UNDO_LANE + 6u);
    for (d = 0; d < NDRUMS; d++)
        for (b = 0; b < 4u; b++)
            drum_bar_set(p, d, b, 0u);
    pat_lanes_out();
    set_dirty = 1u;
    app_say("DRUMS", "CLEARED (THE BREAK KEPT)");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void seq_key(uint32_t i)          /* a white key on SEQ: the step to edit, or a drum step on and off */
{
    char t[8];
    seq_lane_fix();
    if (ui.seq_lane >= SL_KICK) {
        lane_toggle(ui.seq_lane, i);
        return;
    }
    ui.seq_step = (uint8_t)(ui.seq_lane * 16u + i);
    seq_value(0, t);
    say_int("STEP", (int32_t)ui.seq_step + 1, "");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* 0 the whole pattern (SEQ x2's clear; SEL + REC elsewhere until 0.9.94), 1 SEL + REC on SEQ the lane shown;
 * LOAF BREAKER: 2 REC held on SEQ, the break's steps, both halves (1-16, 17-32), the drums kept */
static void seq_clear(int mode)
{
    pat_t *p = pat_now();
    uint32_t k;
    undo_mark(UNDO_CLEAR);
    if (mode != 1 || ui.seq_lane < SL_KICK)
        for (k = 0; k < PAT_STEPS; k++)
            if (mode != 1 || k / 16u == ui.seq_lane) {
                p->st[k][0] = 1u;
                p->st[k][1] = 0u;
                p->st[k][2] &= 0xF8u;    /* (bits 3-7: the MELODY's, 0.200-0.208) */
            }
    if (!mode) {
        for (k = SL_KICK; k < NSEQL; k++)
            sl_set(p, k, 0u);
        for (k = 0; k < PAT_STEPS; k++)  /* (LOAF BREAKER: the old MELODY's bits too, and the kick's notes) */
            p->st[k][2] &= 0x07u;
        for (k = 0; k < 64u; k++)
            kick_note_set(p, k, 0);
        for (k = 0; k < STEPB_N; k++)    /* (and every drum step's own settings) */
            steps.b[set.pattern % NPAT][k] = 0u;
    }
    else if (mode == 1 && ui.seq_lane >= SL_KICK)
        sl_set(p, ui.seq_lane, 0u);
    pat_apply();
    set_dirty = 1u;
    app_say("CLEARED", mode == 1 ? SEQ_LANE_NAME[ui.seq_lane] : mode ? "BREAK 1-32" : "PATTERN");
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
/* a note's name: "C3", "F#4" (0: C3; kick.c's KICK LAB NOTE) */
static void note_name(int32_t n, char *t)   /* "C3", "F#4" (0: C3) */
{
    static const char *const NN[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    int32_t o = (n + 120) / 12 - 10;
    t[0] = 0;
    text_cat(t, NN[(n + 120) % 12]);
    int_text(3 + o, t + text_n(t));
}
static void kk_value(int i, char *t);
static void kk_turn(int i, int32_t d);
static void seq_value(int i, char *t)    /* the step edited: SLICE, PITCH, HITS, REVERSE */
{
    const uint8_t *b = pat_now()->st[ui.seq_step % PAT_STEPS];
    t[0] = 0;
    if (ui.seqv == SV_STEP) {            /* (STEP: its own) */
        step_value(i, t);
        return;
    }
    if (ui.seqv == SV_KK) {              /* (18 Dec 2026: KICK KEYS, its own) */
        kk_value(i, t);
        return;
    }
    if (SEQ_BRK) {                       /* (LOAF BREAKER, 0.234: BREAK, K4 its rows shown) */
        if (i == 3)
            text_cat(t, brk_view() == 0u ? "HIDDEN" : brk_view() == 1u ? "16 STEPS" : "32 STEPS");
        return;
    }
    if (ui.seq_lane >= SL_KICK && ui.note_key) {   /* LOAF BREAKER: a step held: its NOTE, HITS, CHANCE, NUDGE */
        uint32_t ks = SL_BAR[ui.seq_lane % NSEQL] * 16u + ui.note_key - 1u, dr = sl_drum(ui.seq_lane);
        uint32_t sb = *stepb(set.pattern, dr, ks);
        if (i == 0) {
            if (dr == DR_HAT)            /* (0.9.97: the hat's step closed or open) */
                text_cat(t, hat_open(set.pattern, ks) ? "OH" : "HH");
            else if (!sl_tuned(ui.seq_lane))
                text_cat(t, "-");
            else {
                int32_t v = kick_note(pat_now(), ks);
                if (v > 0)
                    text_cat(t, "+");
                int_text(v, t + (v > 0 ? 1 : 0));
                text_cat(t, " ST");
            }
        } else if (i == 1) {
            int_text((int32_t)(sb & 3u) + 1, t);
            text_cat(t, (sb & 3u) ? " HITS" : " HIT");
        } else if (i == 2) {             /* LOAF BREAKER TEST: CHANCE and the trig conditions */
            static const char *const C[8] = {"ALWAYS", "75%", "50%", "25%", "1:2", "2:2", "FILL", "NOT FILL"};
            text_cat(t, C[(sb >> 2 & 7u) >= 6u ? 0u : sb >> 2 & 7u]);   /* (0.244: FILL's two, ALWAYS now) */
        } else if (!(sb >> 5))
            text_cat(t, "ON TIME");
        else {
            text_cat(t, "+");
            int_text((int32_t)(sb >> 5), t + 1);
            text_cat(t, "/16");
        }
        return;
    }
    if (ui.seq_lane >= SL_KICK) {        /* a drum lane: FILL (its hits), KICK FLT, CLEAR / 4X4, LENGTH */
        uint32_t m = sl_get(pat_now(), ui.seq_lane), n = 0u;
        while (m) {
            n += m & 1u;
            m >>= 1;
        }
        if (i == 0) {
            int_text((int32_t)n, t);
            text_cat(t, " HITS");
        } else if (i == 1)
            lane_sound_text(t);          /* (LOAF BREAKER: what the lane plays) */
        else if (i == 2)
            text_cat(t, "L CLR R 4X4");
        else {
            int_text((int32_t)(16u * sl_bars(pat_now(), ui.seq_lane)), t);
            text_cat(t, " STEPS");
        }
        return;
    }
    if (i == 0) {
        if (b[0] < 2u)
            text_cat(t, b[0] ? "LOOP" : "OFF");
        else
            int_text(b[0] - 1, t);
    } else if (i == 1) {
        int_text((int8_t)b[1], t);
        text_cat(t, " ST");
    } else if (i == 2) {
        text_cat(t, "X");
        int_text(((b[2] >> 1) & 3u) + 1, t + 1);
    } else
        text_cat(t, b[2] & 1u ? "REVERSE" : "FORWARD");
}
static void seq_turn(int i, int32_t d)
{
    uint8_t *b = pat_now()->st[ui.seq_step % PAT_STEPS];
    char t[12];
    if (ui.seqv == SV_STEP) {            /* (STEP: its own) */
        step_turn(i, d);
        return;
    }
    if (ui.seqv == SV_KK) {
        kk_turn(i, d);
        return;
    }
    seq_lane_fix();
    if (SEQ_BRK) {                       /* (LOAF BREAKER, 0.234: BREAK: K4 the break's rows shown, HIDDEN, 16, 32) */
        if (i == 3) {
            set.brkv = (uint8_t)(BRKV_TAG | (uint32_t)clamp((int32_t)brk_view() + (d > 0 ? 1 : -1), 0, 2));
            set_dirty = 1u;
            seq_value(i, t);
            app_say("BREAK STEPS", t);
            ui.redraw |= RG_BLOCKS | RG_FOOT;
        } else
            app_say("BREAK", "K4: ITS STEPS SHOWN");
        return;
    }
    if (ui.seq_lane >= SL_KICK) {
        lane_knob(i, d);
        return;
    }
    if (i == 0)                          /* OFF, LOOP (follow the break), slices 1.. */
        b[0] = (uint8_t)clamp((int32_t)b[0] + d, 0, (int32_t)(n_slices() + 1u));
    else if (i == 1)
        b[1] = (uint8_t)(int8_t)clamp((int8_t)b[1] + d, -12, 12);
    else if (i == 2)
        b[2] = (uint8_t)((b[2] & ~6u) | (uint32_t)clamp((int32_t)((b[2] >> 1) & 3u) + (d > 0 ? 1 : -1), 0, 3) << 1);
    else
        b[2] = (uint8_t)((b[2] & ~1u) | (d > 0 ? 1u : 0u));
    pat_step_out(ui.seq_step % PAT_STEPS);
    set_dirty = 1u;
    seq_value(i, t);
    say_int("STEP", (int32_t)ui.seq_step + 1, "");
    app_say(ui.msg[0], t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;    /* (the knobs' values too: they show the step) */
}
static const char *grp_name(uint32_t g)  /* LOAF BREAKER: a group of 16 as the screen says it */
{
    static const char *const N[NGRP] = {"P1-16", "P17-32", "P33-48", "P49-64"};
    return N[g % NGRP];
}
static int grp_blocked(uint32_t g)       /* LOAF BREAKER: pattern g (0..63) can't come in now: another group, this
                                          * one's changes not saved, playing (said); 0.9.99: only when another changed
                                          * group is parked already (park in app.c) */
{
    uint32_t grp = g / NPAT % NGRP;
    if (grp == set.pgrp || !grp_changed() || !playing_now() || !park.on || park.g == grp)
        return 0;
    app_say("SAVE OR STOP", grp_name(park.g));
    return 1;
}
static int pat_go(uint32_t g)            /* LOAF BREAKER: pattern g (0..63) the one playing (its group in first: this
                                          * one's changes saved before, stopped); 0 refused */
{
    uint32_t grp = g / NPAT % NGRP;
    if (grp != set.pgrp) {
        uint32_t was = set.pgrp % NGRP;
        int chg;
        if (grp_blocked(g))
            return 0;
        chg = grp_changed();
        if (chg && !playing_now() && !grp_save()) {
            app_say("SAVE", "FAILED");
            return 0;
        }
        chg = chg && playing_now();      /* (0.9.99: playing, a changed group is parked, not written) */
        if (chg)
            lu_free_bu();                /* (18 Dec 2026: its place, lb_bu_buf, KICK › MORE › LEVEL's measure's no more) */
        if (park.on && park.g == grp) {  /* (back to the parked group: from RAM, swapped with this one) */
            park_swap();
            set.pgrp = (uint8_t)grp;
            dx_lens();
            grp_sum = grp_hash();
            grp_new = 0u;
            grp_unsaved = 1u;
            park.g = (uint8_t)was;
            park.on = (uint8_t)chg;
        } else {
            if (chg) {
                memcpy(parkd.p, pats.p, sizeof parkd.p);
                memcpy(parkd.kh, pats.kn, KH_SIZE);
                memcpy(parkd.sb, steps.b, sizeof parkd.sb);
                park.g = (uint8_t)was;
                park.on = 1u;
            }
            grp_load(grp);
        }
        undo_idx = 0xFFu;                /* (an undo was the other group's) */
    }
    set.pattern = (uint8_t)(g % NPAT);
    return 1;
}
static uint32_t pat_full16(void)        /* (2 Dec 2026) the pattern playing's whole length in the tempo's 16ths: the
                                          * break's loop (BREAK TIME HALF: twice) or its longest drum lane, 16 .. 64 */
{
    uint32_t l = loop_len16(), d;
    for (d = DR_UI0; d < NDR_UI; d++) {       /* (NDR_UI: the CUSTOM's hidden, silent drum lanes never hold
                                          * the pattern on) */
        uint32_t b = drum_bars(pat_now(), d) * BRK_STEPS_PER_BAR;
        if (b > l)
            l = b;
    }
    return l;
}
/* (8 Dec 2026, FLEXOR: "de 1 jusqu'à 64 ... et après, il y aura les C1, C2 jusqu'à C8. Et après, ça recommencera à 1"):
 * chain c picked on the wheel: its first pattern in at the end of the one playing (stopped: at once), the chain from it;
 * one with nothing in it said EMPTY, kept as the wheel's place */
/* (15 Dec 2026, FLEXOR: "il faut un nombre pair de patterns qui soit 4 ou 8 pour faire une chaîne. Voilà. Nouvelle
 * règle"): a chain of patterns plays with 4 or 8 of its places filled, never another count */
static uint32_t chain_count(uint32_t c)
{
    uint32_t r, n = 0u;
    for (r = 0; r < 8u; r++)
        n += set2.chn[c & 7u][r] != 0u;
    return n;
}
static int chain_ok(uint32_t c) { uint32_t n = chain_count(c); return n == 4u || n == 8u; }
static void chain_pick(uint32_t c)
{
    int32_t r = chain_after(set2.chn, c, 7u), p;
    char t[4];
    chain_name(t, 0, c);
    ch_pend = (int8_t)c;
    ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
    if (r < 0) {
        app_say(t, "EMPTY");
        return;
    }
    if (!chain_ok(c)) {                  /* (kept as the wheel's place, never played: chain_poll asks it again) */
        app_say(t, "4 OR 8 PATTERNS");
        return;
    }
    p = (int32_t)set2.chn[c][r] - 1;
    if (grp_blocked((uint32_t)p))
        return;
    if (playing_now() && p != (int32_t)pat_cur()) {
        pat_next = (int8_t)p;
        pat_next_full = 1u;
        app_say("NEXT CHAIN", t);
        return;
    }
    if (!playing_now()) {
        if (!pat_go((uint32_t)p))
            return;
        pat_apply();
        set_dirty = 1u;
    }
    ch_run = (int8_t)c;                  /* (stopped, or its first already playing: on from it now) */
    ch_pos = (int8_t)r;
    ch_pend = -1;
    ch_seen = p;
    app_say("CHAIN", t);
}
static void pattern_pick(int32_t d)      /* PRESETS: the next or previous pattern (playing: at the end of the one
                                          * playing, its longest lane); past P64 the chains C1-C8, then P1 again */
{
    int32_t w = (int32_t)NPAT_ALL + 8;
    int32_t cur = ch_pend >= 0 ? (int32_t)NPAT_ALL + ch_pend : pat_next >= 0 ? pat_next
                  : ch_run >= 0 ? (int32_t)NPAT_ALL + ch_run : (int32_t)pat_cur();
    int32_t want = (cur + (d > 0 ? 1 : w - 1)) % w;
    if (want >= (int32_t)NPAT_ALL) {
        chain_pick((uint32_t)(want - (int32_t)NPAT_ALL));
        return;
    }
    if (grp_blocked((uint32_t)want))
        return;
    ch_run = ch_pend = -1;               /* (a pattern by hand: no chain) */
    if (playing_now()) {
        pat_next = (int8_t)want;
        pat_next_full = 1u;
    } else {
        if (!pat_go((uint32_t)want))
            return;
        pat_apply();
        set_dirty = 1u;
    }
    say_int(playing_now() ? "NEXT PATTERN" : "PATTERN", want + 1, "");
    ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
}
static int8_t lit_head = -1;             /* (0.9.57: the step playing on a lane's page, 0..15, -1 none: leds() shows it
                                          * at the middle level; it was the step's light turned over) */
static uint32_t keys_lit(const brk_status_t *st)   /* the white keys' lights on a lane's page (ENV: its own) */
{
    lit_head = -1;
    if (ui.page == PG_OVL)               /* (0.9.27, FLEXOR: the OVERLAY page, its effects on lit: held, latched, the
                                          * ARP key's) */
        return ui.opage ? 0u : ovl_held | ovl_latched | ovl_pad_bits();
    if (ui.page == PG_GLOBAL)            /* (LOAF BREAKER: GLO EFFECTS: the effects on) */
        return ui.gpage == 3u ? (LB_CUT_SFX ? 0u : set.sfx_on) : !ui.gpage && !LB_CUT_METRO && ((tap_last && plat_ms() - tap_last < 90u) ||
               (st->playing && st->step >= 0 && !(st->step & 3))) ? 0xFFFFu : 0u;   /* (0.9.81: MIDI, the beat) */
    uint32_t m = 0u, i;
    if (ui.page == PG_SPLIT)             /* (8 Dec 2026: the split's GRID, its B 16ths) */
        return split_keys_lit(st, &lit_head);
    if (ui.page == PG_CHAOS)             /* (1 Dec 2026: HOME › POLY, the row's steps) */
        return poly_keys_lit(st, &lit_head);
    if (ui.page == PG_SEQ && ui.seqv == SV_KK)   /* (18 Dec 2026: KICK KEYS, the key edited's steps) */
        return ui.kk_edit < 15u ? kr_mask(ui.kk_edit) : 0u;
    if (ui.seq_lane >= SL_KICK) {
        int now = sl_now(st, ui.seq_lane);
        m = sl_get(pat_now(), ui.seq_lane);
        if (now >= 0)
            lit_head = (int8_t)now;
        return m;
    }
    for (i = 0; i < 16u; i++)            /* SEQ's break steps: the ones with a slice of their own */
        if (pat_now()->st[ui.seq_lane * 16u + i][0] >= 2u)
            m |= 1u << i;
    if (st->playing && st->step >= 0 && (uint32_t)st->step / 16u == ui.seq_lane)
        lit_head = (int8_t)(st->step % 16);
    return m;
}
/* LOAF BREAKER: the SEQ page, everything at once. Under the tabs (y 44..191, drawn in three bands), a row of 16 steps
 * each: the break's half the keys edit, when they edit it (each step its slice, LOOP a dot, off a dash; the one edited
 * outlined; gone while a drum lane is picked), then every drum
 * over the length it has (the kick's 1, 2 or 4 bars, the snare's, hat's and clap's 1 or 2), named by its letters
 * ("K", "SN"; its other bars "2", "3", "4"). The rows share the height: fewer rows, bigger steps. The step playing
 * white; the lane the keys edit named lit, a line under it */
static uint32_t seq_rows(uint8_t *row)   /* the rows, top to bottom (SL_*); their count */
{
    uint32_t sl, n = 0u;
    for (sl = 0; sl < NSEQL; sl++)       /* (the break's half: only while the keys edit it; LOAF BREAKER, 0.232, FLEXOR:
                                          * BEGINNER, its two halves always on top, the function in sight) */
        if (sl >= SL_KICK ? sl_active(pat_now(), sl) : brk_shown(sl) || (sl == ui.seq_lane && !SEQ_BRK))
            row[n++] = (uint8_t)sl;
    return n;
}
static void seq_picture(const brk_status_t *st, int32_t top)
{
    static const char *const TAG[NDRUMS] = {"K", "SN", "HH", "CP"};
    const pat_t *p = pat_now();
    uint8_t row[NSEQL];
    uint32_t i, r, n = seq_rows(row), nb = 0u;
    int32_t y0, nd, bh;
    char t[8];
    while (nb < n && row[nb] < SL_KICK)  /* (the break's rows on top: one, or BEGINNER's two) */
        nb++;
    bh = SQ_H / (int32_t)(n ? n : 1u);   /* (0.242: the break's rows as tall as the grid's average, its numbers in) */
    bh = bh < SQ_BRK_MIN ? SQ_BRK_MIN : bh > SQ_BRK_MAX ? SQ_BRK_MAX : bh;
    y0 = bh * (int32_t)nb;
    nd = (int32_t)(n - nb ? n - nb : 1u);
    cv_oy = -top;
    for (r = 0; r < n; r++) {
        uint32_t sl = row[r], brk = sl < SL_KICK, m = brk ? 0u : sl_get(p, sl);
        int32_t y = brk ? bh * (int32_t)r : y0 + (int32_t)(r - nb) * (SQ_H - y0) / nd, at = brk ? -1 : sl_now(st, sl);
        /* (27 Nov 2026, FLEXOR: "les 64 steps ne prennent pas toute la place il y a un écart en bas": the height's
         * remainder spread over the rows, a row a pixel taller here and there, down to the grid's last row) */
        int32_t pitch = brk ? bh : y0 + (int32_t)(r - nb + 1u) * (SQ_H - y0) / nd - y;
        int32_t ch = brk ? bh - 2 : pitch > 4 ? pitch - 2 : pitch;   /* (the break's half: tall enough for its
                                          * numbers) */
        int picked = SEQ_BRK ? brk : sl == ui.seq_lane;   /* (on BREAK: the break's rows named lit) */
        t[0] = 0;                        /* the row's name: the drum and its length on its first bar, else the bar */
        if (brk)
            text_cat(t, sl ? "BRK2" : "BRK1");
        else if (SL_BAR[sl]) {
            t[0] = (char)('1' + SL_BAR[sl]);
            t[1] = 0;
        } else
            text_cat(t, TAG[sl_drum(sl)]);   /* (LOAF BREAKER: the letters alone, the length the grid shows) */
        cv_text(SQ_X - 3 - text_w(&FONT_XS, t), y + (ch - 8) / 2, &FONT_XS, t, picked ? C_WHITE : brk ? C_GRAY :
                !SL_BAR[sl] ? DR_COL[sl_drum(sl) % 4u] : (uint16_t)((DR_COL[sl_drum(sl) % 4u] >> 1) & 0x7BEFu));   /* (3 Dec
                                          * 2026, FLEXOR: FULL in the drums' colours, as BAR and LANE) */
        for (i = 0; i < 16u; i++) {
            int32_t x = SQ_X + (int32_t)(i * (240u - SQ_X) / 16u), w = SQ_X + (int32_t)((i + 1u) * (240u - SQ_X) / 16u) - x - 2;
            uint16_t c;
            if (brk) {                   /* a step of the break: its slice */
                uint32_t k = sl * 16u + i, v = p->st[k][0];
                int now = st->playing && st->step == (int32_t)k, sel = ui.seq_lane < SL_KICK && !SEQ_BRK && k == ui.seq_step;
                cv_rect(x, y, w, ch, sel ? C_WHITE : now ? C_BLOCK_HI : (i & 3u) ? C_BLOCK : C_LINE);
                if (sel && ch > 4)
                    cv_rect(x + 1, y + 1, w - 2, ch - 2, now ? C_BLOCK_HI : C_BLOCK);
                t[0] = 0;
                if (v >= 2u)
                    int_text((int32_t)v - 1, t);
                else
                    text_cat(t, v ? "." : "-");
                if (ch >= 9)             /* (0.242: centred, clear of the mark under it) */
                    cv_text(x + (w - text_w(&FONT_XS, t)) / 2, y + (ch - 10) / 2, &FONT_XS, t,
                            now ? C_BLACK : v >= 2u ? C_HI : C_GRAY);
                else if (v >= 2u)        /* (too small for its number: a mark) */
                    cv_rect(x + 1, y + ch / 2, w - 2, 1, now ? C_BLACK : C_HI);
                if (p->st[k][2] & 7u && ch >= 6)   /* reversed or ratcheted: a mark */
                    cv_rect(x + 2, y + ch - 2, w - 4, 1, now ? C_BLACK : C_AMB);
                continue;
            }
            c = at == (int32_t)i ? C_WHITE : m >> i & 1u ? DR_COL[sl_drum(sl) % 4u] : (i & 3u) ? C_BLOCK : C_LINE;
            cv_rect(x, y, w, ch, c);
            if (m >> i & 1u && ch > 4) { /* (LOAF BREAKER: the step's own: its HITS split it, a CHANCE dims its
                                          * lower half, a NUDGE marks how late) */
                uint32_t sb = *stepb(set.pattern, sl_drum(sl), SL_BAR[sl % NSEQL] * 16u + i), hn = (sb & 3u) + 1u, j;
                for (j = 1; j < hn; j++)
                    cv_rect(x + w * (int32_t)j / (int32_t)hn, y + 1, 1, ch - 2, C_BLACK);
                if (sb >> 2 & 7u)
                    cv_rect(x + 1, y + ch / 2, w - 2, ch - ch / 2 - 1, C_BLOCK);
                if (sb >> 5)
                    cv_rect(x + (w - 3) * (int32_t)(sb >> 5) / 8, y + ch - 2, 3, 2, C_WHITE);
            }
            if (at == (int32_t)i && ch > 6)
                cv_rect(x + 2, y + 2, w - 4, ch - 4, m >> i & 1u ? C_BLOCK_HI : C_BLOCK);
            if (m >> i & 1u && ch > 6 && w > 6 && sl_drum(sl) == DR_HAT && at != (int32_t)i &&
                hat_open(set.pattern, SL_BAR[sl % NSEQL] * 16u + i))   /* (0.9.97: an open hat, OH: hollow) */
                cv_rect(x + 2, y + 2, w - 4, ch / 2 - 2, C_BLACK);
            if (ch > 5 && sl_kick(sl) && kick_note(p, SL_BAR[sl] * 16u + i))
                                          /* (a step with a note: a white line on top) */
                cv_rect(x + 1, y, w - 2, 2, C_WHITE);
        }
        if (!brk && r + 1u < n && row[r + 1u] >= SL_KICK && sl_drum(row[r + 1u]) != sl_drum(sl) && pitch - ch >= 2) {
            /* (3 Dec 2026, FLEXOR: "délimiter les drums entre elles (une barre horizontale de deux lignes de pixels, la
             * ligne du haut avec la couleur du drum du haut, et la ligne du bas avec la couleur du drum du bas") */
            cv_rect(SQ_X, y + ch, 240 - SQ_X - 2, 1, DR_COL[sl_drum(sl) % 4u]);   /* (FLEXOR: "être de la taille des 16
                                          * steps du séquenceur suffit") */
            cv_rect(SQ_X, y + ch + 1, 240 - SQ_X - 2, 1, DR_COL[sl_drum(row[r + 1u]) % 4u]);
        } else if (picked && !brk && pitch - ch >= 2)   /* the lane the keys edit: a line under it */
            cv_rect(SQ_X, y + ch, 240 - SQ_X - 2, 1, C_WHITE);
    }
    cv_oy = 0;
}
/* ---- BAR and LANE (29 Nov 2026, a TEST): the drums in their colours (the VST's: the kick red, the snare amber, the hat
 * cyan, the clap violet), a step's own settings drawn in it, the white keys' numbers under the steps */
static uint16_t sv_dim(uint16_t c) { return (uint16_t)((c >> 1) & 0x7BEFu); }   /* (half as bright) */
static uint32_t sv_shown(void)           /* the bar shown: the lane's (the break's halves 1 and 2) */
{
    return ui.seq_lane < SL_KICK ? ui.seq_lane : SL_BAR[ui.seq_lane % NSEQL];
}
static int32_t sv_x(uint32_t i) { return SQ_X + (int32_t)(i * (240u - SQ_X) / 16u); }
static int32_t sv_w(uint32_t i) { return sv_x(i + 1u) - sv_x(i) - 2; }
static void sv_numbers(int32_t y, const brk_status_t *st, int32_t at)   /* the keys' numbers, 1..16 (the beats' white) */
{
    uint32_t i;
    char t[4];
    (void)st;
    for (i = 0; i < 16u; i++) {
        int_text((int32_t)i + 1, t);
        cv_text(sv_x(i) + (sv_w(i) - text_w(&FONT_T, t)) / 2, y, &FONT_T, t,
                at == (int32_t)i ? C_WHITE : (i & 3u) ? C_DIM : C_GRAY);
        if (ui.note_key == i + 1u)       /* (the key held) */
            cv_rect(sv_x(i), y + 11, sv_w(i), 1, C_HI);
    }
}
/* (18 Dec 2026, FLEXOR: "un onglet pour créer les patterns des kick white keys, ça sera la deuxième page d'onglets de
 * SEQ ... modifier les patterns des 15 white keys + le play kick et choisir parmi 4 banques modifiables + celle de
 * base"; the keys' own rhythms EXPERT only): SEQ's page 2, KICK KEYS (ui.seqv SV_KK; SEQ again on SEQ, EXPERT).
 * ALGORITHM or SELECT the key edited (ui.kk_edit, 1-15 and 16 the kick once), the white keys its 16 steps (a bank's;
 * BASE is the built-in one, read only), K1 BANK (the one HOME › KICKS plays: BASE, BANK 1-4; kx2.kkb_sel), keys 1-15:
 * K2 GRID (1/16, or 1/8T: TRI's roll), K3 SHIFT (the steps round), K4 RESET (five detents right within 2 s: as BASE's;
 * five left: none); key 16: K2 TIMING, K3 REPEAT, K4 PITCH (main.c k16_*, BASE's those of HOME › KICKS's key 16 held).
 * SEL + ARP copies the bank shown, on another pastes it (main.c kk_clip). */
static void k16_turn(uint32_t n, int32_t d);
static void k16_value(uint32_t n, char *t);
static void kr_name(uint32_t k, char *t)     /* (key k's rhythm in words: the built-in name, or its steps) */
{
    uint32_t m = kr_mask(k), j, n = 0u;
    t[0] = 0;
    if (kr_tri(k)) {
        text_cat(t, "1/8T");
        return;
    }
    for (j = 0; j < 15u; j++)
        if (KR_MASK[j] && KR_MASK[j] == m) {
            text_cat(t, KR_NAME[j]);
            return;
        }
    if (!m) {
        text_cat(t, "NO KICK");
        return;
    }
    for (j = 0; j < 16u; j++)
        n += m >> j & 1u;
    if (n > 6u) {
        int_text((int32_t)n, t);
        text_cat(t, " KICKS");
        return;
    }
    for (j = 0; j < 16u; j++)
        if (m >> j & 1u) {
            if (t[0])
                text_cat(t, " ");
            int_text((int32_t)j + 1, t + text_n(t));
        }
}
static const char *kr_name_s(uint32_t k) { static char t[24]; kr_name(k, t); return t; }
static const char *const KKB_NAME[KKB_N + 1u] = {"BASE", "BANK 1", "BANK 2", "BANK 3", "BANK 4"};
static int8_t kk_rn;                     /* (K4 RESET's detents: right +, left -) */
static uint32_t kk_rt;
static kk_bank_t *kk_bank(void) { return kkb_sel() ? &kx2.kkb[kkb_sel() - 1u] : 0; }
static void kk_say_key(void)
{
    char t[12] = "KEY ";
    int_text((int32_t)ui.kk_edit + 1, t + 4);
    app_say(t, ui.kk_edit >= 15u ? "THE KICK, ONCE" : kr_name_s(ui.kk_edit));
}
static int kk_base_say(void)             /* (BASE: read only) */
{
    if (kkb_sel())
        return 0;
    app_say("BASE: BUILT IN", "K1: A BANK TO EDIT");
    return 1;
}
static void kk_key_turn(int32_t d)       /* (ALGORITHM, SELECT: the key edited) */
{
    ui.kk_edit = (uint8_t)((ui.kk_edit + (d > 0 ? 1u : 15u)) % 16u);
    kk_rn = 0;
    kk_say_key();
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void kk_step(uint32_t j)          /* (white key j: step j of the key edited) */
{
    kk_bank_t *b = kk_bank();
    uint32_t k = ui.kk_edit;
    if (k >= 15u) {
        app_say("KEY 16", "K2 K3 K4: ITS SETTINGS");
        return;
    }
    if (kk_base_say())
        return;
    if (b->tri >> k & 1u) {
        app_say("1/8T: A ROLL", "K2 1/16 TO WRITE STEPS");
        return;
    }
    b->m[k] = (uint16_t)(b->m[k] ^ 1u << (j & 15u));
    set_dirty = 1u;
    kk_say_key();
    ui.redraw |= RG_BLOCKS;
}
static void kk_value(int i, char *t)
{
    uint32_t k = ui.kk_edit;
    t[0] = 0;
    if (i == 0)
        text_cat(t, KKB_NAME[kkb_sel()]);
    else if (k >= 15u)
        k16_value(i == 1 ? 0u : i == 2 ? 1u : 2u, t);
    else if (i == 1)
        text_cat(t, kr_tri(k) ? "1/8T" : "1/16");
    else if (i == 2)
        text_cat(t, kr_tri(k) ? "-" : "< >");
    else if (kk_rn) {
        int_text(5 - (kk_rn < 0 ? -kk_rn : kk_rn), t);
        text_cat(t, kk_rn > 0 ? " MORE >" : " MORE <");
    } else
        text_cat(t, "TURN 5X");
}
static void kk_turn(int i, int32_t d)
{
    kk_bank_t *b;
    uint32_t k = ui.kk_edit;
    kkb_fix();
    if (i == 0) {                        /* K1 BANK: the one HOME › KICKS plays */
        kx2.kkb_sel = (uint8_t)clamp((int32_t)kkb_sel() + (d > 0 ? 1 : -1), 0, (int32_t)KKB_N);
        kk_rn = 0;
        set_dirty = 1u;
        app_say("KICK KEYS", KKB_NAME[kkb_sel()]);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        return;
    }
    if (k >= 15u) {                      /* key 16: TIMING, REPEAT, PITCH (BASE's too: HOME › KICKS's key 16 held) */
        k16_turn(i == 1 ? 0u : i == 2 ? 1u : 2u, d);
        ui.redraw |= RG_BLOCKS;
        return;
    }
    if (kk_base_say())
        return;
    b = kk_bank();
    if (i == 1) {                        /* K2 GRID */
        if (d > 0)
            b->tri = (uint16_t)(b->tri | 1u << k);
        else
            b->tri = (uint16_t)(b->tri & ~(1u << k));
        app_say("GRID", kr_tri(k) ? "1/8T: TRI'S ROLL" : "1/16: THE STEPS");
    } else if (i == 2) {                 /* K3 SHIFT: the steps round */
        uint32_t m = b->m[k];
        if (kr_tri(k)) {
            app_say("1/8T", "NO STEPS TO SHIFT");
            return;
        }
        m = d > 0 ? (m << 1 | m >> 15) & 0xFFFFu : (m >> 1 | m << 15) & 0xFFFFu;
        b->m[k] = (uint16_t)m;
        kk_say_key();
    } else {                             /* K4 RESET: five detents one way within 2 s */
        uint32_t now = plat_ms();
        if (!kk_rn || (kk_rn > 0) != (d > 0) || now - kk_rt > 2000u)
            kk_rn = 0;
        kk_rn = (int8_t)(kk_rn + (d > 0 ? 1 : -1));
        kk_rt = now;
        if (kk_rn >= 5 || kk_rn <= -5) {
            b->m[k] = kk_rn > 0 ? KR_MASK[k] : 0u;
            b->tri = (uint16_t)(kk_rn > 0 && k == 3u ? b->tri | 1u << k : b->tri & ~(1u << k));
            app_say(kk_rn > 0 ? "AS BASE" : "NO KICK", kr_name_s(k));
            kk_rn = 0;
        } else {
            char t[16];
            kk_value(3, t);
            app_say(d > 0 ? "RESET TO BASE" : "CLEAR THE KEY", t);
            ui.redraw |= RG_FOOT;
            return;
        }
    }
    set_dirty = 1u;
    ui.redraw |= RG_BLOCKS | RG_FOOT;
}
static void kk_tile(int32_t x, int32_t y, uint32_t k, int edit, int now16)   /* (a key's tile, 28 x 44) */
{
    uint32_t j, m = k < 15u ? kr_mask(k) : 0u, tri = k < 15u && kr_tri(k);
    char t[4];
    cv_rect(x, y, 28, 44, edit ? C_WHITE : C_BLOCK);
    if (edit)
        cv_rect(x + 2, y + 2, 24, 40, C_BLOCK_HI);
    if (k == 15u) {                      /* (the kick once: its shape) */
        for (j = 0; j < 20u; j++) {
            int32_t h = (int32_t)(24u - j * 24u / 20u);
            cv_rect(x + 4 + (int32_t)j, y + 15 - h / 2, 1, h, edit ? C_BLACK : C_HI);
        }
    } else
        for (j = 0; j < (tri ? 12u : 16u); j++) {
            uint32_t s16 = tri ? j * 4u / 3u : j, lit = tri || (m >> j & 1u);
            uint16_t c = !lit ? (edit ? C_GRAY : C_LINE) : (int32_t)s16 == now16 ? C_WHITE : edit ? C_BLACK : C_HI;
            if (tri)
                cv_rect(x + 3 + (int32_t)(j % 3u) * 9, y + 4 + (int32_t)(j / 3u) * 6, 4, 4, c);
            else
                cv_rect(x + 3 + (int32_t)(j % 4u) * 6, y + 4 + (int32_t)(j / 4u) * 6, 4, 4, c);
        }
    int_text((int32_t)k + 1, t);
    text_in(x + 2, y + 26, 24, edit ? 16 : 18, t, edit ? C_BLACK : C_AMB, 0, 0);
}
static void sv_kk_picture(const brk_status_t *st, int32_t top)   /* KICK KEYS: the bank, the key's steps large, every key */
{
    uint32_t k = ui.kk_edit % 16u, j, m = k < 15u ? kr_mask(k) : 0u, tri = k < 15u && kr_tri(k);
    int32_t now16 = st->playing && st->bar64 >= 0 ? st->bar64 & 15 : -1, pl = kr_key >= 0 ? kr_key : kr_lat;
    char t[24];
    cv_oy = -top;
    text_in(2, 1, 60, 14, KKB_NAME[kkb_sel()], kkb_sel() ? C_HI : C_GRAY, 0, 1);
    t[0] = 0;
    text_cat(t, "KEY ");
    int_text((int32_t)k + 1, t + 4);
    text_cat(t, "  ");
    if (k >= 15u)
        text_cat(t, "THE KICK, ONCE");
    else
        kr_name(k, t + text_n(t));
    text_in(64, 1, 174, 14, t, C_WHITE, 0, 1);
    cv_text(4, 30, &FONT_T, k >= 15u ? "16" : tri ? "1/8T" : "1/16", C_GRAY);
    if (k >= 15u) {                      /* key 16: its settings as words */
        char v[12];
        static const char *const N[3] = {"TIMING", "REPEAT", "PITCH"};
        for (j = 0; j < 3u; j++) {
            int32_t x = SQ_X + (int32_t)j * 70;
            k16_value(j, v);
            cv_rect(x, 18, 66, 36, C_BLOCK);
            text_in(x, 20, 66, 14, N[j], C_GRAY, 0, 0);
            text_in(x, 36, 66, 16, v, C_HI, 0, 0);
        }
    } else
        for (j = 0; j < (tri ? 12u : 16u); j++) {   /* the steps, large (1/8T: three a beat, the roll) */
            int32_t x = tri ? SQ_X + (int32_t)(j * (240u - SQ_X) / 12u) : sv_x(j),
                    w = tri ? (int32_t)((j + 1u) * (240u - SQ_X) / 12u - j * (240u - SQ_X) / 12u) - 2 : sv_w(j);
            uint32_t s16 = tri ? j * 4u / 3u : j, on = tri || (m >> j & 1u);
            int hd = pl == (int32_t)k && (int32_t)s16 == now16;
            cv_rect(x, 18, w, 34, hd ? C_WHITE : on ? C_HI : (j & 3u) && !tri ? C_LINE : C_BLOCK);
            if (on && !hd)
                cv_rect(x + 2, 20, w - 4, 30, C_BLOCK_HI);
        }
    if (!tri && k < 15u)
        sv_numbers(54, st, -1);
    for (j = 0; j < 16u; j++)            /* every key, 2 rows of 8 */
        kk_tile(1 + (int32_t)(j % 8u) * 30, 68 + (int32_t)(j / 8u) * 47, j, j == k, pl == (int32_t)j ? now16 : -1);
    cv_oy = 0;
}
static void sv_cell(uint32_t d, uint32_t pi, uint32_t ks, int32_t x, int32_t y, int32_t w, int32_t ch, int on, int now,
                    int dim, int held)   /* a drum's step: on in its colour, its HITS, COND, NUDGE, NOTE, OH in it */
{
    uint16_t col = dim ? sv_dim(DR_COL[d % NDRUMS]) : DR_COL[d % NDRUMS];
    cv_rect(x, y, w, ch, on ? col : (ks & 3u) ? C_BLOCK : C_LINE);
    if (on && !dim) {
        uint32_t sb = *stepb(pi, d, ks), hn = (sb & 3u) + 1u, cd = sb >> 2 & 7u, j;
        for (j = 1; j < hn; j++)         /* HITS: the step split */
            cv_rect(x + w * (int32_t)j / (int32_t)hn, y + 2, 1, ch - 4, C_BLACK);
        if (cd && cd < 6u)               /* COND: its lower part dark, as much as it is left out */
            cv_rect(x + 1, y + ch - (ch - 2) * (int32_t)(cd < 4u ? cd : 2u) / 4 - 1, w - 2,
                    (ch - 2) * (int32_t)(cd < 4u ? cd : 2u) / 4, sv_dim(col));
        if (sb >> 5)                     /* NUDGE: a white mark, as late as it is */
            cv_rect(x + (w - 3) * (int32_t)(sb >> 5) / 7, y + ch - 3, 3, 3, C_WHITE);
        if (d == DR_HAT && hat_open(pi, ks))   /* OH: hollow */
            cv_rect(x + 2, y + 2, w - 4, ch / 2 - 2, C_BLACK);
        if (d == DR_KICK && ch >= 14) {  /* a kick's NOTE: its number */
            int32_t v = kick_note(&pats.p[pi % NPAT], ks);
            if (v) {
                char t[4];
                t[0] = v > 0 ? '+' : '-';
                int_text(v > 0 ? v : -v, t + 1);
                cv_text(x + (w - text_w(&FONT_T, t)) / 2, y + (ch - 11) / 2, &FONT_T, t, C_BLACK);
            }
        }
    }
    if (!on && !dim) {                   /* (8 Dec 2026, FLEXOR: a step off shows what it holds, dimmed: its NOTE's
                                          * number, its HITS, COND, NUDGE, OH, where they differ from the start) */
        uint32_t sb = *stepb(pi, d, ks), hn = (sb & 3u) + 1u, cd = sb >> 2 & 7u, j;
        uint16_t dc = sv_dim(col);
        for (j = 1; j < hn; j++)
            cv_rect(x + w * (int32_t)j / (int32_t)hn, y + 2, 1, ch - 4, dc);
        if (cd && cd < 6u)
            cv_rect(x + 1, y + ch - 3, w - 2, 2, dc);
        if (sb >> 5)
            cv_rect(x + (w - 3) * (int32_t)(sb >> 5) / 7, y + ch - 3, 3, 3, C_GRAY);
        if (d == DR_HAT && hat_open(pi, ks)) {
            cv_rect(x + 2, y + 2, w - 4, 1, dc);
            cv_rect(x + 2, y + ch / 2 - 1, w - 4, 1, dc);
        }
        if (d == DR_KICK && ch >= 14) {
            int32_t v = kick_note(&pats.p[pi % NPAT], ks);
            if (v) {
                char t[4];
                t[0] = v > 0 ? '+' : '-';
                int_text(v > 0 ? v : -v, t + 1);
                cv_text(x + (w - text_w(&FONT_T, t)) / 2, y + (ch - 11) / 2, &FONT_T, t, col);
            }
        }
    }
    if (now) {                           /* the step playing: a white frame */
        cv_rect(x - 1, y - 1, w + 2, 1, C_WHITE);
        cv_rect(x - 1, y + ch, w + 2, 1, C_WHITE);
        cv_rect(x - 1, y, 1, ch, C_WHITE);
        cv_rect(x + w, y, 1, ch, C_WHITE);
    }
    if (held) {                          /* the step held (its knobs): a thick frame */
        cv_rect(x, y, w, 2, C_WHITE);
        cv_rect(x, y + ch - 2, w, 2, C_WHITE);
    }
}
static void sv_brk_row(const brk_status_t *st, uint32_t half, int32_t y, int32_t ch, int edit)
{
    const pat_t *p = pat_now();
    uint32_t i;
    char t[4];
    cv_text(SQ_X - 3 - text_w(&FONT_XS, "BRK"), y + (ch - 8) / 2, &FONT_XS, "BRK", edit && ui.seq_lane < SL_KICK ? C_HI : C_GRAY);
    for (i = 0; i < 16u; i++) {
        uint32_t k = half * 16u + i, v = p->st[k][0];
        int now = st->playing && st->step == (int32_t)k, sel = edit && ui.seq_lane < SL_KICK && k == ui.seq_step;
        int32_t x = sv_x(i), w = sv_w(i);
        cv_rect(x, y, w, ch, sel ? C_WHITE : now ? C_BLOCK_HI : (i & 3u) ? C_BLOCK : C_LINE);
        if (sel)
            cv_rect(x + 1, y + 1, w - 2, ch - 2, now ? C_BLOCK_HI : C_BLOCK);
        t[0] = 0;
        if (v >= 2u)
            int_text((int32_t)v - 1, t);
        else
            text_cat(t, v ? "." : "-");
        cv_text(x + (w - text_w(&FONT_XS, t)) / 2, y + (ch - 10) / 2, &FONT_XS, t,
                now ? C_BLACK : !edit ? C_DIM : v >= 2u ? C_HI : C_GRAY);
        if (p->st[k][2] & 7u)
            cv_rect(x + 2, y + ch - 2, w - 4, 1, now ? C_BLACK : C_AMB);
    }
}
static void sv_bar_picture(const brk_status_t *st, int32_t top)   /* BAR: one bar of everything, large */
{
    const pat_t *p = pat_now();
    uint32_t b = sv_shown(), d, i, pb = st->playing && st->bar64 >= 0 ? (uint32_t)(st->bar64 >> 4) & 3u : 9u;
    cv_oy = -top;
    for (i = 0; i < 4u; i++) {           /* the map: the four bars, each drum a line of 16, the one shown framed */
        int32_t bx = 2 + (int32_t)i * 60;
        cv_rect(bx, 0, 56, 18, C_BLOCK);
        if (i == b) {
            cv_rect(bx, 0, 56, 1, C_HI);
            cv_rect(bx, 17, 56, 1, C_HI);
            cv_rect(bx, 0, 1, 18, C_HI);
            cv_rect(bx + 55, 0, 1, 18, C_HI);
        }
        for (d = DR_UI0; d < NDR_UI; d++) {
            uint32_t nb = drum_bars(p, d), m = drum_bar(p, d, i % nb), s;
            for (s = 0; s < 16u; s++)
                if (m >> s & 1u)
                    cv_rect(bx + 3 + (int32_t)(s * 3u + s / 4u), 2 + (int32_t)(d - DR_UI0) * 4, 2, 3,
                            i < nb ? DR_COL[d] : sv_dim(DR_COL[d]));
        }
        if (i == pb)                     /* (the bar playing: a white line under it) */
            cv_rect(bx + 3, 19, 50, 2, C_WHITE);
    }
    if (!LB_NOBRK)                       /* (LOAF KICKER: no break row) */
        sv_brk_row(st, b & 1u, 23, 16, b < 2u);
    for (d = DR_UI0; d < NDR_UI; d++) {       /* the drums: this bar, large */
        int32_t y = 43 + (int32_t)(d - DR_UI0) * 26, ch = 23;
        uint32_t nb = drum_bars(p, d), db = b % nb, sl = SL_KICK + d * 4u + db, m = drum_bar(p, d, db);
        int picked = ui.seq_lane == sl, rep = b >= nb;
        int32_t at = st->playing && st->bar64 >= 0 && (uint32_t)(st->bar64 >> 4) % nb == db ? st->bar64 & 15 : -1;
        cv_rect(0, y, 2, ch, rep ? sv_dim(DR_COL[d]) : DR_COL[d]);
        cv_text(SQ_X - 3 - text_w(&FONT_XS, DRUM_TAG[d]), y + (ch - 8) / 2, &FONT_XS, DRUM_TAG[d],
                picked ? DR_COL[d] : rep ? C_DIM : C_GRAY);
        for (i = 0; i < 16u; i++)
            sv_cell(d, set.pattern, db * 16u + i, sv_x(i), y, sv_w(i), ch, (int)(m >> i & 1u), at == (int32_t)i, rep,
                    picked && ui.note_key == i + 1u);
        if (picked)                      /* the lane the keys edit: a line under it */
            cv_rect(SQ_X, y + ch + 1, 240 - SQ_X - 2, 1, DR_COL[d]);
    }
    sv_numbers(150, st, -1);
    cv_oy = 0;
}
static void sv_lane_picture(const brk_status_t *st, int32_t top)   /* LANE: one drum's four bars, its steps' settings */
{
    static const char *const BN[4] = {"1-16", "17-32", "33-48", "49-64"};
    const pat_t *p = pat_now();
    uint32_t d = sl_drum(ui.seq_lane), nb = drum_bars(p, d), pb = SL_BAR[ui.seq_lane % NSEQL], b, i, r;
    uint32_t mp = drum_bar(p, d, pb);
    cv_oy = -top;
    for (b = 0; b < 4u; b++) {
        int32_t y = (int32_t)b * 22, ch = 19;
        uint32_t db = b % nb, m = drum_bar(p, d, db);
        int picked = b == pb, rep = b >= nb;
        int32_t at = st->playing && st->bar64 >= 0 && (uint32_t)(st->bar64 >> 4) == b ? st->bar64 & 15 : -1;
        cv_rect(0, y, 2, ch, rep ? sv_dim(DR_COL[d]) : DR_COL[d]);
        cv_text(SQ_X - 3 - text_w(&FONT_T, BN[b]), y + (ch - 11) / 2, &FONT_T, BN[b],
                picked ? DR_COL[d] : rep ? C_DIM : C_GRAY);
        for (i = 0; i < 16u; i++)
            sv_cell(d, set.pattern, db * 16u + i, sv_x(i), y, sv_w(i), ch, (int)(m >> i & 1u), at == (int32_t)i, rep,
                    picked && ui.note_key == i + 1u);
        if (picked)
            cv_rect(SQ_X, y + ch + 1, 240 - SQ_X - 2, 1, DR_COL[d]);
    }
    for (r = 0; r < 4u; r++) {           /* the bar picked: its steps' HITS, COND, NUDGE, then the kick's NOTE / the OH */
        static const char *const RN[4] = {"HITS", "COND", "NUDGE", ""};
        const char *nm = r < 3u ? RN[r] : d == DR_KICK ? "NOTE" : d == DR_HAT ? "OH" : "";
        int32_t y = 92 + (int32_t)r * 14, ch = 12;
        if (!nm[0])
            continue;
        cv_text(SQ_X - 3 - text_w(&FONT_T, nm), y, &FONT_T, nm, C_GRAY);
        for (i = 0; i < 16u; i++) {
            uint32_t ks = pb * 16u + i, sb = *stepb(set.pattern, d, ks), on = mp >> i & 1u;
            int32_t x = sv_x(i), w = sv_w(i), h = 0;
            uint16_t dc = on ? DR_COL[d] : sv_dim(DR_COL[d]), wc = on ? C_WHITE : C_GRAY;   /* (8 Dec 2026, FLEXOR:
                                          * "qu'on voit les notes qu'on a posées même s'il n'y a pas de step dessus": a
                                          * step off shows what it holds, dimmed; only what differs from the start) */
            cv_rect(x, y, w, ch, (i & 3u) ? C_BLOCK : C_LINE);
            if (!on && (r == 0u ? !(sb & 3u) : r == 1u ? !(sb >> 2 & 7u) : r == 2u ? !(sb >> 5) :
                        d == DR_KICK ? !kick_note(p, ks) : !hat_open(set.pattern, ks)))
                continue;
            if (r == 0u)
                h = ch * (int32_t)((sb & 3u) + 1u) / 4;
            else if (r == 1u) {
                uint32_t cd = sb >> 2 & 7u;
                if (cd == 0u || cd >= 6u)   /* (ALWAYS: a thin line, only a condition stands out) */
                    cv_rect(x + 1, y + ch - 2, w - 2, 2, sv_dim(dc));
                else if (cd < 4u)        /* (75 %, 50 %, 25 %: as tall as its chance) */
                    h = ch * (4 - (int32_t)cd) / 4;
                else                     /* (1:2, 2:2: a half, the left or the right) */
                    cv_rect(x + (cd == 5u ? w / 2 : 0), y, w / 2, ch, dc);
            } else if (r == 2u) {
                if (sb >> 5)
                    cv_rect(x, y + ch / 2 - 2, w * (int32_t)(sb >> 5) / 7, 4, wc);
                else
                    cv_rect(x + w / 2 - 1, y + ch / 2 - 1, 2, 2, C_DIM);
            } else if (d == DR_KICK) {   /* (the note, up or down from the middle) */
                int32_t v = kick_note(p, ks), hh = (v < 0 ? -v : v) * (ch / 2) / 8;
                cv_rect(x, y + ch / 2, w, 1, C_DIM);
                if (v)
                    cv_rect(x + 1, v > 0 ? y + ch / 2 - hh : y + ch / 2 + 1, w - 2, hh ? hh : 1, dc);
            } else if (hat_open(set.pattern, ks)) {
                cv_rect(x, y, w, ch, dc);
                cv_rect(x + 2, y + 2, w - 4, ch - 4, C_BLACK);
            } else
                cv_rect(x + 2, y + ch - 4, w - 4, 3, dc);
            if (h)
                cv_rect(x, y + ch - h, w, h, dc);
        }
    }
    sv_numbers(150, st, -1);
    cv_oy = 0;
}
static void sv_step_picture(const brk_status_t *st, int32_t top)   /* STEP: the break's steps large, the one written next */
{
    const pat_t *p = pat_now();
    uint32_t n = pat_len(), cur = rec_step % n, h, i;
    int stopped = !st->playing;
    char t[24];
    cv_oy = -top;
    for (h = 0; h < 2u; h++) {           /* its two bars, 16 steps each */
        int32_t y = 4 + (int32_t)h * 50, ch = 40;
        cv_text(SQ_X - 3 - text_w(&FONT_T, h ? "17" : "1"), y + 14, &FONT_T, h ? "17" : "1", C_GRAY);
        for (i = 0; i < 16u; i++) {
            uint32_t k = h * 16u + i, v = p->st[k][0];
            int32_t x = sv_x(i), w = sv_w(i), c;
            int now = st->playing && st->step == (int32_t)k, here = stopped && k == cur, out = k >= n;
            cv_rect(x, y, w, ch, out ? C_BLACK : now ? C_BLOCK_HI : v ? C_BLOCK : (i & 3u) ? C_LINE : C_LINE);
            if (out)
                continue;
            if (v >= 2u && v - 2u < blk_n) {   /* a slice: its shape, its number over it */
                for (c = 0; c < w; c++) {
                    int32_t a = blk_px[v - 2u][(uint32_t)c * BLK_W / (uint32_t)w] * 3 / 4;
                    cv_rect(x + c, y + 26 - a / 2, 1, a + 1, now ? C_BLACK : C_BLOCK_HI);
                }
            } else if (!v && set.gate >= 100u) {   /* a REST: no new hit, the slice before rings on through it (no
                                          * GATE): drawn as its tail, joined to it, so 3/16 reads as one block */
                uint32_t j = k;
                while (j > 0u && !p->st[j - 1u][0])
                    j--;
                if (j > 0u && p->st[j - 1u][0] >= 2u)
                    cv_rect(i ? x - 2 : x, y + 22, i ? w + 2 : w, 9, now ? C_BLACK : C_BLOCK_HI);
            }
            t[0] = 0;
            if (v >= 2u)
                int_text((int32_t)v - 1, t);
            else
                text_cat(t, v ? "." : "-");
            cv_text(x + (w - text_w(&FONT_T, t)) / 2, y + 2, &FONT_T, t,
                    now ? C_BLACK : v >= 2u ? C_WHITE : C_DIM);
            if ((int8_t)p->st[k][1])     /* (a pitch: an amber line) */
                cv_rect(x + 2, y + ch - 3, w - 4, 2, C_AMB);
            if (here) {                  /* the step the next key writes: a thick white frame */
                cv_rect(x - 1, y - 2, w + 2, 2, C_WHITE);
                cv_rect(x - 1, y + ch, w + 2, 2, C_WHITE);
                cv_rect(x - 1, y, 2, ch, C_WHITE);
                cv_rect(x + w - 1, y, 2, ch, C_WHITE);
            }
        }
        for (i = 0; i < 16u; i++) {      /* (a step with a ROLL: a dot at its foot; its rate: the outline on it, K3,
                                          * FLEXOR: "un petit point visible ... pour vérifier, passer dessus") */
            uint32_t k = h * 16u + i;
            int now = st->playing && st->step == (int32_t)k;
            if (k < n && p->st[k][0] >= 2u && sroll_of(set.pattern, k)) {
                int32_t x = sv_x(i) + (sv_w(i) - 6) / 2;
                cv_rect(x - 1, y + ch - 10, 8, 8, now ? C_WHITE : C_BLACK);
                cv_rect(x, y + ch - 9, 6, 6, now ? C_BLACK : C_WHITE);
            }
        }
    }
    t[0] = 0;
    if (stopped) {
        text_cat(t, "STEP ");
        int_text((int32_t)cur + 1, t + 5);
        cv_text(6, 106, &FONT_B, t, C_HI);
        cv_text(6 + text_w(&FONT_B, "STEP 00") + 10, 104, &FONT_XS, "WHITE KEYS: A SLICE, THEN NEXT", C_GRAY);
        cv_text(6 + text_w(&FONT_B, "STEP 00") + 10, 116, &FONT_XS, "BLACK KEY 11: A REST", C_GRAY);
    } else {
        cv_text(6, 106, &FONT_B, "PLAYING", C_AMB);
        cv_text(6 + text_w(&FONT_B, "PLAYING") + 8, 110, &FONT_XS, "STOP TO WRITE STEP BY STEP", C_GRAY);
    }
    sv_numbers(150, st, -1);
    cv_oy = 0;
}
static void draw_seq(const brk_status_t *st)
{
    int32_t top;
    seq_lane_fix();
    for (top = 0; top < SQ_H; top += 60) {   /* (the canvas holds 60 rows) */
        int32_t h = SQ_H - top < 60 ? SQ_H - top : 60;
        cv_begin(240, (uint32_t)h, C_BLACK);
        if (ui.seqv == SV_KK)
            sv_kk_picture(st, top);
        else if (ui.seqv == SV_STEP)
            sv_step_picture(st, top);
        else if (ui.seqv == SV_BAR && !SEQ_BRK)
            sv_bar_picture(st, top);
        else if (ui.seqv == SV_LANE && !SEQ_BRK)
            sv_lane_picture(st, top);
        else
            seq_picture(st, top);
        cv_blit(0, (uint32_t)(44 + top));
    }
}
