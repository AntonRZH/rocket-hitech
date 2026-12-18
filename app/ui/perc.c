/* SPDX-License-Identifier: MPL-2.0 */
/* CHOPPAH: the SNARE / HAT page (ENV). (Part of app.c's unity: included there in order.) */

/* ---- the SNARE / HAT page (ENV): ALGORITHM the voice, ENV again SOUND or SHAPE, PRESETS its presets */
/* (18 Dec 2026, for room: each name once in PKC_NAME, PERC_KNOB's cells a byte each, PKC_*) */
enum { PKC_LEVEL, PKC_TUNE, PKC_DECAY, PKC_TONE, PKC_SNAP, PKC_DRIVE, PKC_PRESET, PKC_DIRT, PKC_DROP, PKC_TIME,
       PKC_LIFT, PKC_ROOM, PKC_FX, PKC_METAL_NZ, PKC_CUT, PKC_OH_DECAY, PKC_OH_LEVEL, PKC_SPREAD, PKC_EMPTY, PKC_N };
static const char *const PKC_NAME[PKC_N] = {"LEVEL", "TUNE", "DECAY", "TONE", "SNAP", "DRIVE", "PRESET", "DIRT",
                                            "DROP", "TIME", "LIFT", "ROOM", "FX", "METAL/NZ", "CUT", "OH DECAY",
                                            "OH LEVEL", "SPREAD", ""};
/* (LOAF BREAKER: the clap's; SHAPE's K3 PRESET, the memory back to a built-in sound; the fourth, the MELODY's, gone in
 * 0.209; 0.225: SHAPE's K4 DIRT, MORE (DROP, TIME, LIFT, ROOM), and BEGINNER's one page: PRESET, FX, LEVEL, TUNE; 0.229
 * DECAY for TUNE) */
static const uint8_t PERC_KNOB[PERC_VOICES][4][4] = {
    {{PKC_LEVEL, PKC_TUNE, PKC_DECAY, PKC_TONE}, {PKC_SNAP, PKC_DRIVE, PKC_PRESET, PKC_DIRT},
     {PKC_DROP, PKC_TIME, PKC_LIFT, PKC_ROOM}, {PKC_PRESET, PKC_FX, PKC_LEVEL, PKC_DECAY}},
    {{PKC_LEVEL, PKC_TUNE, PKC_DECAY, PKC_METAL_NZ}, {PKC_CUT, PKC_DRIVE, PKC_PRESET, PKC_DIRT},
     {PKC_OH_DECAY, PKC_OH_LEVEL, PKC_LIFT, PKC_ROOM}, {PKC_PRESET, PKC_FX, PKC_LEVEL, PKC_DECAY}},
    {{PKC_LEVEL, PKC_TUNE, PKC_DECAY, PKC_TONE}, {PKC_SPREAD, PKC_DRIVE, PKC_PRESET, PKC_DIRT},
     {PKC_EMPTY, PKC_EMPTY, PKC_LIFT, PKC_ROOM}, {PKC_PRESET, PKC_FX, PKC_LEVEL, PKC_DECAY}},
    {{PKC_EMPTY, PKC_EMPTY, PKC_EMPTY, PKC_EMPTY}, {PKC_EMPTY, PKC_EMPTY, PKC_EMPTY, PKC_EMPTY},
     {PKC_EMPTY, PKC_EMPTY, PKC_EMPTY, PKC_EMPTY}, {PKC_EMPTY, PKC_EMPTY, PKC_EMPTY, PKC_EMPTY}}};
/* the SNARE LAB (28 Nov 2026, FLEXOR: "crée un SNARE LAB avec la possibilité de layer le snare avec un clap ... le but
 * va être d'essayer de créer un système de fabrication de snares"): the snare's parts after SPACE, EXPERT's (ui.ppage
 * 3.. : perc_pg 4 + n): CRACK, BODY, NOISE, CLAP, CLAP +, GATE, each a few of the engine's blocks (dsp/perc.h SNL_*,
 * the memory playing's, set2.slab), and MAKE: a STYLE's snare made, mutated, the clap brought in */
#define SNL_PAGES 7u
#define SNL_MAKE 6u                      /* (MAKE: its tools, no bytes of its own) */
static const char *const PPAGE_NAME[4 + SNL_PAGES] = {"SOUND", "SHAPE", "SPACE", "PRESET", "CRACK", "BODY", "NOISE",
                                                      "CLAP", "CLAP +", "GATE", "MAKE"};
static const char *const SNL_KNOB[SNL_PAGES][4] = {
    {"CRACK", "CR TONE", "CR TIME", "RIM"}, {"WAVE", "PITCH 2", "B DECAY", "MIX 2"},
    {"WIDTH", "RING", "RING HZ", "N DECAY"}, {"CLAP", "CL TUNE", "SPREAD", "CL DECAY"},
    {"DELAY", "CL TONE", "BURSTS", "GLUE"}, {"GATE", "FADE", "HOLD", "CURVE"}, {"STYLE", "MAKE", "MUTATE", "CLAP IN"}};
static const uint8_t SNL_AT[SNL_PAGES - 1u][4] = {
    {SNL_CRACK, SNL_CTONE, SNL_CTIME, SNL_RIM}, {SNL_WAVE, SNL_RATIO, SNL_BDEC, SNL_BMIX},
    {SNL_WIDTH, SNL_RING, SNL_RHZ, SNL_NDEC}, {SNL_CLAP, SNL_CTUNE, SNL_CSPRD, SNL_CDEC},
    {SNL_CDEL, SNL_CTONE2, SNL_CBURST, SNL_GLUE}, {SNL_GATE, SNL_GFADE, SNL_HOLD, SNL_CURVE}};
static const int8_t SNL_LO[SNL_N] = {0, 0, 0, 0, 0, -24, -50, -50, -40, 0, 0, -50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static const int8_t SNL_HI[SNL_N] = {100, 100, 100, 100, SNW_N - 1, 19, 50, 50, 40, 100, 100, 50,
                                     100, 100, 100, 100, 40, 100, 8, 1, 100, 100, 100, SNC_N - 1};
static int snl_signed(uint32_t j) { return SNL_LO[j % SNL_N] < 0; }
static int32_t snl_get(const uint8_t *l, uint32_t j) { return snl_signed(j) ? (int32_t)(int8_t)l[j] : (int32_t)l[j]; }
static void snl_put(uint8_t *l, uint32_t j, int32_t n) { l[j] = (uint8_t)(int8_t)clamp(n, SNL_LO[j], SNL_HI[j]); }
/* the HAT LAB and the CLAP LAB (29 Nov 2026, FLEXOR: "on va faire un hi-hat et un clap lab ... de la même façon que le
 * snare ... avec plein de façons de les modifier, de les transformer"): their parts after SPACE, EXPERT's, each four of
 * the engine's bytes in order (dsp/perc.h HHL_* / CPL_*: page n's K1-K4 the bytes 4n .. 4n + 3), the memory playing's
 * (set2.hlab / clab), all 0 the drum as it always sounded; MAKE a STYLE's drum made, mutated, the lab reset */
#define XL_PAGES 6u
#define XL_MAKE 5u
static const char *const XL_PAGE[2][XL_PAGES] = {{"METAL", "FILTER", "CRACK", "MOVE", "GATE", "MAKE"},
                                                 {"BURSTS", "BAND", "CRACK", "BODY", "GATE", "MAKE"}};
static const char *const XL_KNOB[2][XL_PAGES][4] = {
    {{"WAVE", "SPREAD", "DETUNE", "VOICES"}, {"BAND", "RESO", "LOW PASS", "GRIT"}, {"CRACK", "CR TONE", "CR TIME", "PING"},
     {"SHIMMER", "RATE", "SWEEP", "SW TIME"}, {"GATE", "FADE", "HOLD", "CURVE"}, {"STYLE", "MAKE", "MUTATE", "RESET"}},
    {{"BURSTS", "SHAPE", "B DECAY", "FIRST"}, {"WIDTH", "RESO", "BAND 2", "B2 MIX"}, {"CRACK", "CR TONE", "CR TIME", "SLAP"},
     {"THUMP", "TH TUNE", "TH DECAY", "TAIL"}, {"GATE", "FADE", "HOLD", "CURVE"}, {"STYLE", "MAKE", "MUTATE", "RESET"}}};
static const int8_t XL_LO[2][PL_N] = {{0, -50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, -50, -50, -40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
static const int8_t XL_HI[2][PL_N] = {
    {HHW_N - 1, 50, 100, 6, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, SNC_N - 1, 0, 0, 0, 0},
    {8, CPS_N - 1, 50, 50, 40, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, SNC_N - 1, 0, 0, 0, 0}};
static uint32_t xl_of(uint32_t v) { return v % PERC_VOICES == PV_CLAP ? 1u : 0u; }   /* (the hat 0, the clap 1) */
static int32_t xl_get(uint32_t v, const uint8_t *l, uint32_t j)
{
    return XL_LO[xl_of(v)][j % PL_N] < 0 ? (int32_t)(int8_t)l[j % PL_N] : (int32_t)l[j % PL_N];
}
static void xl_put(uint32_t v, uint8_t *l, uint32_t j, int32_t n)
{
    j %= PL_N;
    l[j] = (uint8_t)(int8_t)clamp(n, XL_LO[xl_of(v)][j], XL_HI[xl_of(v)][j]);
}
static uint32_t lab_np(uint32_t v)       /* (a drum's LAB pages, MAKE's with them) */
{
    return v % PERC_VOICES == PV_SNARE ? SNL_PAGES : XL_PAGES;
}
#define PP_PRESET_PAGE 10u               /* (ui.ppage of EXPERT's PRESET tab, 29 Nov 2026: pg 3, BEGINNER's page) */
static uint32_t perc_pg(void)
{
    if (NOVICE || ui.ppage == PP_PRESET_PAGE)
        return 3u;
    if (ui.ppage < 3u)
        return ui.ppage;
    return ui.ppage < 3u + lab_np(ui.pvoice) ? 4u + (ui.ppage - 3u) : 0u;
}
static const char *ppage_name(uint32_t v, uint32_t pg)   /* (a page's name: the base four, then the drum's LAB's) */
{
    if (pg < 4u)
        return PPAGE_NAME[pg];
    return v % PERC_VOICES == PV_SNARE ? PPAGE_NAME[4u + (pg - 4u) % SNL_PAGES] : XL_PAGE[xl_of(v)][(pg - 4u) % XL_PAGES];
}
/* EXPERT's drum page as the KICK menu (29 Nov 2026, FLEXOR: "quand je clique sur Edit, ça m'envoie sur une page avec
 * seulement les snares ... avec en haut des onglets et en bas des sous-onglets ... à chaque fois que j'appuie sur Edit,
 * je passe d'un drum à l'autre ... j'ai plus besoin d'avoir un menu où en haut il y a marqué Snare, hi-hat et clap"):
 * the drum's sections the tabs at the top (SELECT), the section's parts the tabs at the picture's foot (ALGORITHM, every
 * part in turn), EDIT the next drum; the SN HH CP tabs and the four drums' row gone (BEGINNER's kept) */
#define PSECTS 8u                        /* (29 Nov 2026, FLEXOR: "le même principe du préset qui prend le premier carré du
                                          * premier onglet ... un onglet uniquement préset": PRESET first, BEGINNER's
                                          * page: K1 PRESET, K2 FX, K3 LEVEL, K4 DECAY) */
static const char *const PSECT_NAMES[3][PSECTS] = {
    {"P", "SOUND", "SHAPE", "SPACE", "TONE", "CLAP", "GATE", "MAKE"},
    {"P", "SOUND", "SHAPE", "SPACE", "TONE", "MOVE", "GATE", "MAKE"},   /* (TONE: METAL, FILTER, CRACK) */
    {"P", "SOUND", "SHAPE", "SPACE", "BURST", "TONE", "GATE", "MAKE"}};  /* (BURST: BURSTS, BAND; TONE: CRACK, BODY) */
static const uint8_t PSECT_PG0S[3][PSECTS] = {{3, 0, 1, 2, 4, 7, 9, 10}, {3, 0, 1, 2, 4, 7, 8, 9}, {3, 0, 1, 2, 4, 6, 8, 9}};
static const uint8_t PSECT_NPS[3][PSECTS] = {{1, 1, 1, 1, 3, 2, 1, 1}, {1, 1, 1, 1, 3, 1, 1, 1}, {1, 1, 1, 1, 2, 2, 1, 1}};
#define PSECT_NAME PSECT_NAMES[ui.pvoice % 3u]
#define PSECT_PG0 PSECT_PG0S[ui.pvoice % 3u]
#define PSECT_NP PSECT_NPS[ui.pvoice % 3u]
static uint32_t psects(void) { return PSECTS; }
static uint32_t psect_cur(void)
{
    uint32_t pg = perc_pg(), s;
    for (s = 0; s < psects(); s++)
        if (pg >= PSECT_PG0[s] && pg < PSECT_PG0[s] + PSECT_NP[s])
            return s;
    return 0u;
}
static void perc_pg_set(uint32_t pg) { ui.ppage = (uint8_t)(pg == 3u ? PP_PRESET_PAGE : pg < 3u ? pg : pg - 1u); }
static void perc_algo(int32_t d)         /* ALGORITHM: every part in turn, the sections' order (BEGINNER: its one page) */
{
    uint32_t pg = perc_pg(), s, j, n = 0u, at = 0u;
    uint8_t ord[12];
    if (NOVICE)
        return;
    for (s = 0; s < psects(); s++)
        for (j = 0; j < PSECT_NP[s]; j++) {
            if (PSECT_PG0[s] + j == pg)
                at = n;
            ord[n++] = (uint8_t)(PSECT_PG0[s] + j);
        }
    perc_pg_set(ord[(at + (d > 0 ? 1u : n - 1u)) % n]);
}
static const char *perc_kname(uint32_t v, uint32_t pg, int i)
{
    if (pg >= 4u)
        return v % PERC_VOICES == PV_SNARE ? SNL_KNOB[(pg - 4u) % SNL_PAGES][i & 3]
                                           : XL_KNOB[xl_of(v)][(pg - 4u) % XL_PAGES][i & 3];
    return PKC_NAME[PERC_KNOB[v % PERC_VOICES][pg & 3u][i & 3]];
}

/* LOAF BREAKER (11 Nov 2026): the drums' presets: the four built-in sounds of each, then FLEXOR's picks (the industrial
 * snares, chosen by ear on the listening pages, docs/sounds/PERC_PRESETS.md), each with the FX it was chosen with.
 * BEGINNER's FX (PX_FX) on top of the preset: DRY (no room), ROOM, CRUSH (5 bits), SMASH (twice the drive, the tail
 * lifted, a longer room), SMASH+BITS */
#define PFX_N 5u
enum { PFX_DRY, PFX_ROOM, PFX_CRUSH, PFX_SMASH, PFX_SMASHB };
static const char *const PFX_NAME[PFX_N] = {"DRY", "ROOM", "CRUSH", "SMASH", "SMASH+BITS"};
typedef struct {
    const char *name;
    uint8_t p[6];                        /* level, tune, decay, tone, snap, drive (0..100) */
    uint8_t x[5];                        /* PX_DROP .. PX_ROOM */
    uint8_t fx;                          /* the FX it was chosen with */
} ppre_t;
static const ppre_t PP_SN[] = {
    {"SHRAPNEL", {85, 64, 31, 80, 45, 86}, {74, 18, DIRT_FOLD, 35, 0}, PFX_ROOM},
    {"GRINDER", {85, 38, 50, 45, 50, 86}, {44, 55, DIRT_HARD, 55, 0}, PFX_ROOM},
    {"PISTON", {85, 34, 40, 35, 35, 68}, {77, 49, DIRT_HARD, 20, 0}, PFX_SMASHB},
    {"CONCRETE", {85, 19, 56, 10, 30, 45}, {30, 60, DIRT_SOFT, 60, 0}, PFX_SMASHB},
    {"BUNKER", {85, 29, 73, 10, 45, 45}, {30, 64, DIRT_HARD, 70, 0}, PFX_SMASHB},
    {"SHRAP CRUSH", {85, 64, 31, 80, 75, 58}, {53, 18, DIRT_FOLD, 20, 0}, PFX_SMASHB},
    {"GRIND CRUSH", {85, 38, 50, 45, 65, 58}, {30, 55, DIRT_HARD, 40, 0}, PFX_SMASHB},
    {"CONCR SMASH", {85, 19, 56, 10, 30, 45}, {30, 60, DIRT_SOFT, 60, 0}, PFX_SMASH},
    {"GABBER BITS", {85, 55, 45, 60, 75, 85}, {0, 0, DIRT_BITS, 0, 0}, PFX_DRY},
    /* (0.9.99, FLEXOR: "rajoute tous les presets" of his Drums Lab DnB & crossbreed,
     * https://claude.ai/artifact/39HJdwyqZhs5C739TwZNz3, store labdnb/choix; each LEVEL set to the 909's loudness) */
    {"DNB TIGHT", {100, 46, 30, 75, 80, 30}, {40, 15, DIRT_SOFT, 30, 0}, PFX_DRY},
    {"ROLLER", {82, 50, 34, 85, 90, 45}, {55, 10, DIRT_HARD, 45, 20}, PFX_DRY},
    {"DNB FAT", {82, 38, 50, 62, 68, 25}, {30, 25, DIRT_SOFT, 40, 35}, PFX_DRY},
    {"AMEN SNAP", {100, 62, 26, 90, 85, 20}, {20, 8, DIRT_SOFT, 20, 15}, PFX_DRY},
    {"CROSS", {58, 40, 45, 70, 75, 75}, {60, 20, DIRT_HARD, 55, 30}, PFX_DRY},
    {"CROSS FOLD", {64, 42, 40, 80, 72, 65}, {50, 18, DIRT_FOLD, 50, 25}, PFX_DRY},
    {"CROSS SMASH", {68, 44, 38, 78, 80, 40}, {50, 14, DIRT_HARD, 30, 0}, PFX_SMASH}};
static const ppre_t PP_CP[] = {
    {"BUNKER CLAP", {80, 20, 70, 30, 50, 60}, {0, 0, DIRT_HARD, 70, 0}, PFX_SMASH},
    {"FURNACE CLAP", {80, 30, 60, 35, 60, 45}, {0, 0, DIRT_FOLD, 50, 0}, PFX_SMASH},
    {"DNB CLAP", {73, 52, 30, 70, 30, 30}, {0, 0, DIRT_SOFT, 30, 20}, PFX_DRY},   /* (0.9.99: the Drums Lab) */
    {"CROSS CLAP", {47, 45, 40, 65, 40, 60}, {0, 0, DIRT_HARD, 50, 30}, PFX_DRY}};
static const ppre_t PP_HH[] = {          /* (0.9.99: the Drums Lab's hats, the hat's first presets past the four) */
    {"DNB HAT", {83, 80, 12, 85, 82, 10}, {0, 0, DIRT_SOFT, 0, 0}, PFX_DRY},
    {"DNB METAL", {100, 75, 15, 40, 75, 5}, {0, 0, DIRT_SOFT, 0, 0}, PFX_DRY},
    {"CROSS HAT", {30, 78, 14, 80, 80, 50}, {0, 0, DIRT_HARD, 20, 0}, PFX_DRY}};
#define N_SN (sizeof PP_SN / sizeof PP_SN[0])
#define N_CP (sizeof PP_CP / sizeof PP_CP[0])
#define N_HH (sizeof PP_HH / sizeof PP_HH[0])
static uint32_t pp_nb(uint32_t v) { return PERC_PRESETS + (v == PV_SNARE ? N_SN : v == PV_CLAP ? N_CP : N_HH); }
/* LOAF BREAKER (0.9.45, FLEXOR: the site's IMPORT page): a drum with its own sample has one PRESET more, the last, its
 * name: the sample (PX_RSV PX_SAMPLE) in place of the synthesis */
static uint32_t pp_n(uint32_t v) { return pp_nb(v) + (kit_has >> (v % 3u) & 1u); }
static int perc_smp(uint32_t v) { return perc_x(v)[PX_RSV] == PX_SAMPLE && kit_has >> (v % 3u) & 1u; }
static float perc_dms(uint32_t v, const perc_voice_t *pv)   /* (its decay, ms: the sample's fade, or its length) */
{
    const kit_ent_t *e = kit_ent(v);
    float f;
    if (!perc_smp(v) || !e)
        return v % PERC_VOICES < PV_STAB && pv == perc_voice(v) ? perc_lab_ms(v % PERC_VOICES, lab_cur(v), perc_decay_ms(v, pv->decay))
                                                                : perc_decay_ms(v, pv->decay);
    f = perc_sample_ms(pv->decay);
    return f > 0.0f ? f : (float)e->len * 1000.0f / (float)e->rate / brk_exp2f_c((pv->tune - 0.5f) * 2.0f);
}
static const ppre_t *pp_ext(uint32_t v, uint32_t i)   /* (i past the built-in four) */
{
    i -= PERC_PRESETS;
    return v == PV_SNARE ? &PP_SN[i % N_SN] : v == PV_CLAP ? &PP_CP[i % N_CP] : &PP_HH[i % N_HH];
}
#define PP_MADE 0xFEu                    /* (PX_PRE: a snare the SNARE LAB's MAKE made) */
static const char *pp_name(uint32_t v, uint32_t i)
{
    static char t[13];
    if (i == PP_MADE && perc_x(v)[PX_RSV] != PX_SAMPLE)
        return "MADE";
    if (i >= pp_nb(v) || perc_x(v)[PX_RSV] == PX_SAMPLE) {   /* (its sample: its name) */
        kit_name(v, t);
        return t[0] ? t : "NO SAMPLE";
    }
    i %= pp_n(v);
    return i < PERC_PRESETS ? PERC_PRESET_NAME[v % PERC_VOICES][i] : pp_ext(v, i)->name;
}
static void pp_apply(uint32_t v, uint32_t i, int fx)   /* the drum's memory playing: preset i, with fx (-1: its own) */
{
    perc_voice_t *pv = perc_voice(v);
    uint8_t *x = perc_x(v);
    uint32_t j, own = PFX_DRY;
    i %= pp_n(v);
    x[PX_RSV] = 0u;
    if (i >= pp_nb(v)) {                 /* (0.9.45: its sample, as recorded: level, no fade, the tone open, dry) */
        static const float SP[6] = {0.85f, 0.5f, 1.0f, 0.5f, 0.5f, 0.0f};
        float *P[6] = {&pv->level, &pv->tune, &pv->decay, &pv->tone, &pv->snap, &pv->drive};
        for (j = 0; j < 6u; j++)
            *P[j] = SP[j];
        for (j = 0; j <= PX_ROOM; j++)
            x[j] = 0u;
        x[PX_RSV] = PX_SAMPLE;
    } else if (i < PERC_PRESETS) {
        perc_preset(pv, v, i);
        for (j = 0; j <= PX_ROOM; j++)
            x[j] = 0u;
    } else {
        const ppre_t *e = pp_ext(v, i);
        float *P[6] = {&pv->level, &pv->tune, &pv->decay, &pv->tone, &pv->snap, &pv->drive};
        for (j = 0; j < 6u; j++)
            *P[j] = (float)e->p[j] * 0.01f;
        for (j = 0; j <= PX_ROOM; j++)
            x[j] = e->x[j];
        own = e->fx;
    }
    x[PX_PRE] = (uint8_t)i;
    if (v < PV_STAB)
        memset(lab_cur(v), 0, PL_N);     /* (its LAB off: the preset as it came) */
    x[PX_FX] = (uint8_t)(fx < 0 ? own : (uint32_t)fx % PFX_N);
    switch (x[PX_FX]) {
    case PFX_ROOM:
        x[PX_ROOM] = 30u;
        break;
    case PFX_CRUSH:
        x[PX_DIRT] = DIRT_BITS;
        x[PX_ROOM] = 30u;
        break;
    case PFX_SMASH:
    case PFX_SMASHB:                     /* (twice the drive's gain: 1 + 15 d^2 doubled) */
        pv->drive = brk_clampf(brk_exp2f_c(0.5f * brk_log2f_c((1.0f + 30.0f * pv->drive * pv->drive) * (1.0f / 15.0f))), 0.0f, 1.0f);
        x[PX_LIFT] = (uint8_t)(x[PX_LIFT] + 35u > 100u ? 100u : x[PX_LIFT] + 35u);
        x[PX_ROOM] = 45u;
        if (x[PX_FX] == PFX_SMASHB)
            x[PX_DIRT] = DIRT_BITS;
        break;
    default:
        break;
    }
}

/* ---- the SNARE LAB's knobs: each block's value, its turn, its bar; MAKE's tools */
#define SNL_STYLE_N 8u
static const char *const SNL_STYLE_NAME[SNL_STYLE_N] = {"909", "DNB", "JUNGLE", "CROSS", "GABBER", "INDUSTRIAL",
                                                        "LO-FI", "BIG CLAP"};
/* each STYLE's ranges, lo and hi: TUNE DECAY TONE SNAP DRIVE, DROP TIME DIRT LIFT ROOM, then the lab's SNL_* in order;
 * a range starting below the setting's least makes it off (or its least) that often */
#define SNL_RN (10u + SNL_N)
static const int8_t SNL_RANGE[SNL_STYLE_N][SNL_RN][2] = {
    {{30, 45}, {40, 60}, {50, 70}, {50, 70}, {5, 20}, {-30, 30}, {0, 30}, {0, 0}, {0, 20}, {-50, 30},
     {-60, 40}, {40, 70}, {20, 50}, {-80, 30}, {0, 0}, {-3, 3}, {-10, 10}, {-10, 10}, {-10, 10}, {-80, 20}, {30, 60},
     {-10, 10}, {-50, 50}, {30, 45}, {35, 50}, {30, 55}, {0, 6}, {40, 60}, {0, 0}, {0, 1}, {-100, 0}, {0, 0},
     {-40, 20}, {0, 0}},                 /* 909 */
    {{38, 60}, {22, 38}, {65, 90}, {70, 95}, {15, 50}, {20, 60}, {5, 25}, {0, 1}, {20, 50}, {-20, 35},
     {20, 80}, {50, 90}, {20, 45}, {-60, 50}, {0, 1}, {-2, 5}, {-20, 10}, {-20, 15}, {-10, 25}, {-50, 40}, {40, 80},
     {-25, 5}, {-20, 60}, {40, 60}, {20, 40}, {20, 40}, {0, 4}, {55, 80}, {0, 0}, {0, 1}, {-60, 40}, {3, 15},
     {-30, 30}, {0, 1}},                 /* DNB */
    {{45, 75}, {25, 45}, {55, 85}, {55, 80}, {5, 30}, {10, 40}, {5, 20}, {0, 0}, {10, 40}, {0, 40},
     {0, 50}, {60, 90}, {15, 35}, {20, 80}, {0, 0}, {0, 7}, {0, 30}, {0, 30}, {-20, 10}, {20, 80}, {50, 85},
     {-30, 0}, {-60, 20}, {40, 60}, {25, 45}, {20, 40}, {0, 3}, {50, 75}, {0, 0}, {0, 1}, {-80, 20}, {3, 10},
     {-40, 10}, {0, 0}},                 /* JUNGLE */
    {{30, 50}, {35, 55}, {65, 90}, {70, 90}, {50, 90}, {40, 80}, {10, 30}, {1, 2}, {30, 70}, {-10, 40},
     {30, 90}, {40, 80}, {25, 55}, {-40, 40}, {0, 2}, {-5, 5}, {-20, 20}, {-20, 20}, {0, 30}, {-40, 60}, {30, 70},
     {-10, 20}, {0, 70}, {35, 60}, {25, 50}, {25, 50}, {0, 8}, {50, 80}, {0, 0}, {0, 0}, {20, 70}, {3, 20},
     {10, 60}, {0, 1}},                  /* CROSS */
    {{45, 70}, {35, 55}, {50, 75}, {65, 90}, {75, 100}, {0, 50}, {0, 30}, {0, 3}, {0, 40}, {-50, 20},
     {0, 70}, {30, 70}, {20, 50}, {-50, 30}, {0, 2}, {-7, 7}, {-10, 20}, {-20, 20}, {-20, 20}, {-60, 30}, {30, 70},
     {-20, 10}, {-30, 60}, {30, 55}, {30, 55}, {30, 55}, {0, 5}, {40, 70}, {0, 0}, {0, 0}, {-70, 30}, {3, 15},
     {-50, 30}, {0, 0}},                 /* GABBER */
    {{15, 40}, {45, 75}, {10, 50}, {30, 60}, {45, 90}, {30, 80}, {40, 70}, {1, 3}, {40, 75}, {20, 60},
     {20, 80}, {10, 50}, {40, 80}, {-30, 50}, {2, 3}, {-12, 12}, {0, 40}, {-10, 30}, {-30, 10}, {20, 90}, {0, 50},
     {0, 40}, {-30, 50}, {20, 45}, {40, 70}, {40, 70}, {0, 10}, {20, 50}, {0, 6}, {0, 1}, {-50, 40}, {5, 30},
     {0, 80}, {0, 2}},                   /* INDUSTRIAL */
    {{25, 50}, {30, 55}, {20, 50}, {40, 70}, {20, 50}, {0, 30}, {0, 30}, {3, 3}, {20, 50}, {-30, 30},
     {-50, 30}, {10, 40}, {20, 50}, {-50, 30}, {0, 1}, {-3, 3}, {-10, 10}, {-10, 10}, {-40, -10}, {-60, 30}, {20, 50},
     {-20, 10}, {-40, 40}, {30, 50}, {30, 50}, {30, 50}, {0, 6}, {20, 45}, {0, 0}, {0, 1}, {-60, 30}, {3, 15},
     {-30, 30}, {0, 1}},                 /* LO-FI */
    {{30, 50}, {40, 65}, {50, 75}, {50, 80}, {15, 50}, {0, 40}, {0, 30}, {0, 1}, {20, 50}, {10, 45},
     {0, 50}, {40, 70}, {20, 40}, {-60, 20}, {0, 0}, {-3, 3}, {-20, 10}, {-10, 10}, {-10, 20}, {-60, 20}, {30, 60},
     {-10, 15}, {60, 100}, {25, 55}, {30, 70}, {40, 75}, {0, 15}, {35, 70}, {0, 6}, {0, 1}, {-60, 20}, {3, 15},
     {-20, 40}, {0, 0}}};                /* BIG CLAP */
static uint32_t snl_rng = 0x9E3779B9u;
static uint8_t snl_n;                    /* (snares made since the start: MAKE's #) */
static struct {                          /* (the snare before the last MAKE, MUTATE or CLAP IN: turned left, back) */
    uint8_t ok;
    perc_voice_t v;
    uint8_t x[PX_N], l[PL_N];
    uint8_t voice;                       /* (the drum it was: the SNARE, the HAT, the CLAP) */
} snl_undo;
static int32_t snl_draw(int32_t lo, int32_t hi)
{
    if (hi <= lo)
        return lo;
    return lo + (int32_t)(brk_rand(&snl_rng) % (uint32_t)(hi - lo + 1));
}
static void snl_keep(uint32_t v)         /* (the drum as it is, for a turn left) */
{
    snl_undo.ok = 1u;
    snl_undo.voice = (uint8_t)v;
    snl_undo.v = *perc_voice(v);
    memcpy(snl_undo.x, perc_x(v), PX_N);
    memcpy(snl_undo.l, lab_cur(v), PL_N);
}
static int snl_back(uint32_t v)          /* (back to it; the one left kept in its place: again, forth) */
{
    perc_voice_t pv;
    uint8_t x[PX_N], l[PL_N];
    if (!snl_undo.ok || snl_undo.voice != v)
        return 0;
    pv = *perc_voice(v);
    memcpy(x, perc_x(v), PX_N);
    memcpy(l, lab_cur(v), PL_N);
    *perc_voice(v) = snl_undo.v;
    memcpy(perc_x(v), snl_undo.x, PX_N);
    memcpy(lab_cur(v), snl_undo.l, PL_N);
    snl_undo.v = pv;
    memcpy(snl_undo.x, x, PX_N);
    memcpy(snl_undo.l, l, PL_N);
    return 1;
}
static void snl_make(void)               /* MAKE: a new snare of the STYLE (its LEVEL kept, dry) */
{
    const int8_t (*r)[2] = SNL_RANGE[set2.sl_style % SNL_STYLE_N];
    perc_voice_t *pv = perc_voice(PV_SNARE);
    float *P[5] = {&pv->tune, &pv->decay, &pv->tone, &pv->snap, &pv->drive};
    uint8_t *x = perc_x(PV_SNARE), *l = snl_cur();
    uint32_t j;
    snl_rng ^= plat_ms() * 2654435761u;
    for (j = 0; j < 5u; j++)
        *P[j] = (float)clamp(snl_draw(r[j][0], r[j][1]), 0, 100) * 0.01f;
    x[PX_DROP] = (uint8_t)clamp(snl_draw(r[5][0], r[5][1]), 0, 100);
    x[PX_DTIME] = (uint8_t)clamp(snl_draw(r[6][0], r[6][1]), 0, 100);
    x[PX_DIRT] = (uint8_t)clamp(snl_draw(r[7][0], r[7][1]), 0, DIRT_N - 1);
    x[PX_LIFT] = (uint8_t)clamp(snl_draw(r[8][0], r[8][1]), 0, 100);
    x[PX_ROOM] = (uint8_t)clamp(snl_draw(r[9][0], r[9][1]), 0, 100);
    x[PX_RSV] = 0u;
    x[PX_FX] = PFX_DRY;
    x[PX_PRE] = PP_MADE;
    for (j = 0; j < SNL_N; j++)
        snl_put(l, j, snl_draw(r[10u + j][0], r[10u + j][1]));
    if (!l[SNL_CRACK])                   /* (a part off: its settings 0, as they are found off) */
        l[SNL_CTONE] = l[SNL_CTIME] = 0u;
    if (!l[SNL_RING])
        l[SNL_RHZ] = 0u;
    if (!l[SNL_CLAP])
        l[SNL_CTUNE] = l[SNL_CSPRD] = l[SNL_CDEC] = l[SNL_CDEL] = l[SNL_CTONE2] = l[SNL_CBURST] = l[SNL_GLUE] = 0u;
    if (!l[SNL_GATE])
        l[SNL_GFADE] = 0u;
    if (l[SNL_CBURST] == 4u)
        l[SNL_CBURST] = 0u;
}
static void snl_mutate(void)             /* MUTATE: the snare a little elsewhere (what is off stays off) */
{
    static const uint8_t MV[] = {SNL_CRACK, SNL_CTONE, SNL_CTIME, SNL_RIM, SNL_RATIO, SNL_BDEC, SNL_BMIX, SNL_WIDTH,
                                 SNL_RING, SNL_RHZ, SNL_NDEC, SNL_CLAP, SNL_CTUNE, SNL_CSPRD, SNL_CDEC, SNL_CDEL,
                                 SNL_CTONE2, SNL_GATE, SNL_GFADE, SNL_HOLD};
    perc_voice_t *pv = perc_voice(PV_SNARE);
    float *P[5] = {&pv->tune, &pv->decay, &pv->tone, &pv->snap, &pv->drive};
    uint8_t *x = perc_x(PV_SNARE), *l = snl_cur();
    static const uint8_t XV[4] = {PX_DROP, PX_DTIME, PX_LIFT, PX_ROOM};
    uint32_t j;
    snl_rng ^= plat_ms() * 2654435761u;
    for (j = 0; j < 5u; j++)
        *P[j] = brk_clampf(*P[j] + (float)snl_draw(-6, 6) * 0.01f, 0.0f, 1.0f);
    for (j = 0; j < 4u; j++)
        if (x[XV[j]])
            x[XV[j]] = (uint8_t)clamp((int32_t)x[XV[j]] + snl_draw(-8, 8), 1, 100);
    for (j = 0; j < sizeof MV; j++) {
        int32_t n = snl_get(l, MV[j]);
        if (n)                           /* (off stays off; a signed one at 0 stays as it always was) */
            snl_put(l, MV[j], n + snl_draw(-6, 6));
    }
}
static void snl_clap_in(uint8_t *l)      /* the clap playing (its TUNE, SNAP, DECAY, TONE) into the snare's */
{
    const perc_voice_t *c = perc_voice(PV_CLAP);
    l[SNL_CTUNE] = (uint8_t)(c->tune * 100.0f + 0.5f);
    l[SNL_CSPRD] = (uint8_t)(c->snap * 100.0f + 0.5f);
    l[SNL_CDEC] = (uint8_t)(c->decay * 100.0f + 0.5f);
    l[SNL_CTONE2] = (uint8_t)(c->tone * 100.0f + 0.5f);
    if (!l[SNL_CLAP])
        l[SNL_CLAP] = (uint8_t)clamp((int32_t)(c->level * 100.0f + 0.5f), 1, 100);
}
static void snl_ms_text(float ms, char *t)   /* (4.5 MS, 12 MS) */
{
    if (ms < 9.95f)
        tenths_text((int32_t)(ms * 10.0f + 0.5f), t);
    else
        int_text((int32_t)(ms + 0.5f), t);
    text_cat(t, " MS");
}
static void x_text(float f, char *t)     /* (x1.62) */
{
    int32_t h = (int32_t)(f * 100.0f + 0.5f);
    uint32_t n;
    t[0] = 'X';
    int_text(h / 100, t + 1);
    n = text_n(t);
    t[n] = '.';
    t[n + 1] = (char)('0' + h / 10 % 10);
    t[n + 2] = (char)('0' + h % 10);
    t[n + 3] = 0;
}
static void snl_value(uint32_t pg, int i, char *t)
{
    const uint8_t *l = snl_cur();
    uint32_t j;
    int32_t n;
    static const char *const WN[SNW_N] = {"SINE", "TRI", "SQUARE", "FM"}, *const CN[SNC_N] = {"EXP", "LINEAR", "SWELL"};
    t[0] = 0;
    if (perc_smp(PV_SNARE)) {            /* (a sample: the synthesis's, nothing) */
        text_cat(t, "-");
        return;
    }
    if (pg == SNL_MAKE) {
        if (i == 0)
            text_cat(t, SNL_STYLE_NAME[set2.sl_style % SNL_STYLE_N]);
        else
            text_cat(t, i == 1 && snl_n ? "AGAIN >" : "TURN >");
        return;
    }
    j = SNL_AT[pg % (SNL_PAGES - 1u)][i & 3];
    n = snl_get(l, j);
    switch (j) {
    case SNL_CRACK: case SNL_RIM: case SNL_RING: case SNL_CLAP:
        if (!n)
            text_cat(t, "OFF");
        else {
            int_text(n, t);
            text_cat(t, "%");
        }
        break;
    case SNL_CTONE:
        hz_text(1000.0f * brk_exp2f_c((float)n * 0.03585f), t);
        break;
    case SNL_CTIME:
        snl_ms_text(brk_exp2f_c((float)n * 0.049f), t);
        break;
    case SNL_WAVE:
        text_cat(t, WN[n % SNW_N]);
        break;
    case SNL_RATIO:
        x_text(1.62f * brk_exp2f_c((float)n * (1.0f / 12.0f)), t);
        break;
    case SNL_BDEC: case SNL_NDEC:
        int_text((int32_t)(100.0f * brk_exp2f_c((float)n * 0.04f) + 0.5f), t);
        text_cat(t, "%");
        break;
    case SNL_BMIX:
        int_text((int32_t)(100.0f * brk_clampf(0.4f + (float)n * 0.008f, 0.0f, 0.8f) + 0.5f), t);
        text_cat(t, "%");
        break;
    case SNL_WIDTH:
        if (n > 0)
            text_cat(t, "+");
        int_text(n, t + text_n(t));
        break;
    case SNL_RHZ:
        hz_text(150.0f * brk_exp2f_c((float)n * 0.0332f), t);
        break;
    case SNL_CTUNE:
        hz_text(perc_tune_hz(PV_CLAP, (float)n * 0.01f), t);
        break;
    case SNL_CSPRD:
        snl_ms_text(4.0f + 14.0f * (float)n * 0.01f, t);
        break;
    case SNL_CDEC:
        snl_ms_text(perc_decay_ms(PV_CLAP, (float)n * 0.01f), t);
        break;
    case SNL_CDEL:
        snl_ms_text((float)n, t);
        break;
    case SNL_CBURST:
        int_text(n ? n : 4, t);
        break;
    case SNL_GLUE:
        text_cat(t, n ? "CLEAN" : "IN DRIVE");
        break;
    case SNL_GATE:
        if (!n)
            text_cat(t, "OFF");
        else
            snl_ms_text(15.0f * brk_exp2f_c((float)n * 0.05f), t);
        break;
    case SNL_GFADE:
        snl_ms_text(1.0f + (float)n * 0.8f, t);
        break;
    case SNL_HOLD:
        if (!n)
            text_cat(t, "OFF");
        else
            snl_ms_text((float)n * 1.2f, t);
        break;
    case SNL_CURVE:
        text_cat(t, CN[n % SNC_N]);
        break;
    default:
        pct_text((float)n * 0.01f, t);
        break;
    }
}
static float snl_norm(uint32_t pg, int i)   /* (its card's bar, 0..1) */
{
    uint32_t j;
    if (pg == SNL_MAKE)
        return i == 0 ? (float)(set2.sl_style % SNL_STYLE_N) / (float)(SNL_STYLE_N - 1u) : 0.0f;
    j = SNL_AT[pg % (SNL_PAGES - 1u)][i & 3];
    return (float)(snl_get(snl_cur(), j) - SNL_LO[j]) / (float)(SNL_HI[j] - SNL_LO[j]);
}
static void snl_turn(uint32_t pg, int i, int32_t d)
{
    uint8_t *l = snl_cur();
    uint32_t j;
    int32_t n, step;
    char t[16];
    if (perc_smp(PV_SNARE)) {
        app_say("SNARE LAB", "NOT ON A SAMPLE");
        return;
    }
    if (pg == SNL_MAKE) {
        if (i == 0) {
            set2.sl_style = (uint8_t)clamp((int32_t)(set2.sl_style % SNL_STYLE_N) + (d > 0 ? 1 : -1), 0, SNL_STYLE_N - 1);
            app_say("STYLE", SNL_STYLE_NAME[set2.sl_style]);
            set_dirty = 1u;
            ui.redraw |= RG_FOOT;
            return;
        }
        if (d < 0) {                     /* (left: the snare before, again; left again: forth) */
            if (!snl_back(PV_SNARE)) {
                app_say(SNL_KNOB[SNL_MAKE][i & 3], "NOTHING BEFORE");
                return;
            }
            app_say(SNL_KNOB[SNL_MAKE][i & 3], "BACK");
        } else {
            snl_keep(PV_SNARE);
            if (i == 1) {
                snl_make();
                snl_n++;
                t[0] = 0;
                text_cat(t, SNL_STYLE_NAME[set2.sl_style % SNL_STYLE_N]);
                text_cat(t, " #");
                int_text(snl_n, t + text_n(t));
                app_say("MADE", t);
            } else if (i == 2) {
                snl_mutate();
                app_say("MUTATE", "A LITTLE ELSEWHERE");
            } else {
                snl_clap_in(l);
                app_say("CLAP IN", "THE CLAP LAYERED");
            }
        }
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        changed();
        return;
    }
    j = SNL_AT[pg % (SNL_PAGES - 1u)][i & 3];
    n = snl_get(l, j);
    step = SNL_HI[j] - SNL_LO[j] >= 60 ? 2 : 1;
    if (j == SNL_CBURST) {               /* (0: the clap's own 4) */
        n = clamp((n ? n : 4) + (d > 0 ? 1 : -1), 1, 8);
        snl_put(l, j, n == 4 ? 0 : n);
    } else
        snl_put(l, j, n + d * step);
    if (!n && snl_get(l, j)) {           /* (a part turned on: its settings where they sound, if none yet) */
        if (j == SNL_CRACK && !l[SNL_CTONE] && !l[SNL_CTIME]) {
            l[SNL_CTONE] = 50u;
            l[SNL_CTIME] = 40u;
        } else if (j == SNL_RING && !l[SNL_RHZ])
            l[SNL_RHZ] = 50u;
        else if (j == SNL_CLAP && !l[SNL_CTUNE] && !l[SNL_CSPRD] && !l[SNL_CDEC] && !l[SNL_CTONE2]) {
            uint8_t lv = l[SNL_CLAP];
            snl_clap_in(l);              /* (the clap playing, layered) */
            l[SNL_CLAP] = lv;
        } else if (j == SNL_GATE && !l[SNL_GFADE])
            l[SNL_GFADE] = 6u;
    }
    snl_value(pg, i, t);
    app_say(SNL_KNOB[pg % SNL_PAGES][i & 3], t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
    changed();
}

/* ---- the HAT LAB's and the CLAP LAB's knobs (29 Nov 2026): each byte's value, its turn, its bar; MAKE's tools */
#define XL_STYLE_N 8u
static const char *const XL_STYLE_NAME[2][XL_STYLE_N] = {
    {"909", "808", "DNB", "CROSS", "GABBER", "INDUSTRIAL", "LO-FI", "SHAKER"},
    {"909", "808", "DNB", "CROSS", "GABBER", "INDUSTRIAL", "LO-FI", "BIG ROOM"}};
/* each STYLE's ranges, as the snare's: TUNE DECAY TONE SNAP DRIVE, DROP TIME DIRT LIFT ROOM (the snare alone drops: 0),
 * then the lab's 20 bytes in order; a range starting below the setting's least makes it off (or its least) that often */
#define XL_RN 30u
static const int8_t XL_RANGE[2][XL_STYLE_N][XL_RN][2] = {
    {   /* the HAT: WAVE SPREAD DETUNE VOICES, BAND RESO LPF GRIT, CRACK CTONE CTIME PING, SHIM RATE SWEEP SWTIME, GATE GFADE
         * HOLD CURVE */
     {{55, 75}, {15, 35}, {50, 70}, {60, 80}, {0, 10}, {0, 0}, {0, 0}, {0, 0}, {0, 20}, {-50, 20},
      {0, 0}, {-10, 10}, {-50, 20}, {0, 0}, {-60, 40}, {0, 40}, {-80, 20}, {-90, 20}, {-70, 30}, {50, 80}, {20, 45},
      {-80, 20}, {-90, 20}, {20, 60}, {-80, 20}, {10, 40}, {-80, 30}, {3, 15}, {-80, 10}, {0, 0}},   /* 909 */
     {{25, 45}, {12, 30}, {15, 35}, {35, 55}, {0, 15}, {0, 0}, {0, 0}, {0, 0}, {0, 20}, {-50, 20},
      {0, 0}, {-30, -10}, {0, 40}, {0, 0}, {-30, 30}, {0, 30}, {10, 50}, {-90, 10}, {-80, 20}, {30, 60}, {20, 40},
      {-80, 10}, {-90, 10}, {20, 50}, {-90, 10}, {10, 30}, {-80, 20}, {3, 12}, {-90, 10}, {0, 0}},  /* 808 */
     {{60, 85}, {8, 22}, {70, 95}, {75, 95}, {5, 30}, {0, 0}, {0, 0}, {0, 1}, {10, 40}, {-40, 30},
      {0, 1}, {-10, 25}, {0, 50}, {0, 0}, {30, 80}, {20, 60}, {-80, 10}, {-80, 30}, {0, 60}, {60, 95}, {10, 35},
      {-60, 40}, {-90, 20}, {30, 70}, {-70, 40}, {5, 25}, {-40, 50}, {3, 10}, {-80, 10}, {0, 1}},   /* DNB */
     {{55, 80}, {10, 28}, {60, 90}, {70, 90}, {40, 80}, {0, 0}, {0, 0}, {1, 2}, {20, 60}, {-20, 40},
      {0, 3}, {-20, 30}, {10, 60}, {3, 6}, {20, 80}, {20, 70}, {-70, 20}, {-40, 50}, {10, 70}, {50, 90}, {15, 45},
      {-50, 50}, {-80, 30}, {30, 80}, {-60, 50}, {5, 30}, {-30, 50}, {3, 12}, {-70, 20}, {0, 1}},   /* CROSS */
     {{50, 80}, {15, 35}, {60, 90}, {60, 85}, {70, 100}, {0, 0}, {0, 0}, {0, 3}, {10, 50}, {-50, 20},
      {0, 3}, {-30, 30}, {0, 60}, {0, 0}, {-40, 60}, {0, 60}, {-70, 20}, {-50, 60}, {0, 70}, {40, 80}, {20, 50},
      {-60, 40}, {-80, 30}, {20, 70}, {-70, 30}, {10, 40}, {-50, 40}, {3, 12}, {-70, 20}, {0, 1}},  /* GABBER */
     {{20, 60}, {20, 50}, {30, 80}, {40, 80}, {50, 90}, {0, 0}, {0, 0}, {1, 3}, {30, 70}, {0, 60},
      {1, 3}, {-50, 50}, {30, 100}, {2, 6}, {0, 70}, {30, 90}, {-30, 50}, {0, 80}, {0, 80}, {20, 70}, {30, 70},
      {0, 70}, {-40, 60}, {10, 80}, {-40, 60}, {20, 80}, {-40, 40}, {5, 30}, {-50, 30}, {0, 2}},    /* INDUSTRIAL */
     {{30, 60}, {15, 35}, {20, 50}, {40, 70}, {10, 40}, {0, 0}, {0, 0}, {3, 3}, {10, 40}, {-30, 30},
      {0, 2}, {-20, 10}, {0, 30}, {0, 0}, {-50, 30}, {0, 30}, {30, 70}, {20, 70}, {-70, 20}, {20, 50}, {20, 40},
      {-80, 10}, {-80, 20}, {10, 40}, {-80, 10}, {10, 30}, {-60, 20}, {3, 15}, {-80, 10}, {0, 1}},  /* LO-FI */
     {{50, 80}, {20, 45}, {80, 100}, {60, 90}, {0, 15}, {0, 0}, {0, 0}, {0, 0}, {0, 20}, {-40, 30},
      {0, 0}, {-10, 10}, {0, 20}, {2, 3}, {40, 80}, {0, 30}, {-60, 20}, {-40, 30}, {-90, 10}, {50, 80}, {20, 40},
      {-90, 0}, {30, 80}, {40, 80}, {-20, 60}, {20, 60}, {-80, 10}, {3, 10}, {0, 30}, {0, 2}}},     /* SHAKER */
    {   /* the CLAP: BURST SHAPE BDEC FIRST, WIDTH RESO BAND2 B2MIX, CRACK CTONE CTIME SLAP, THUMP THTUNE THDEC TTONE, GATE
         * GFADE HOLD CURVE */
     {{30, 42}, {40, 55}, {45, 60}, {35, 50}, {5, 15}, {0, 0}, {0, 0}, {0, 0}, {0, 20}, {-40, 30},
      {0, 0}, {0, 0}, {-10, 10}, {-10, 10}, {-10, 10}, {-60, 30}, {-80, 30}, {20, 50}, {-70, 20}, {40, 70}, {20, 40},
      {-70, 20}, {-80, 20}, {30, 60}, {20, 50}, {-60, 30}, {-80, 20}, {3, 15}, {-80, 10}, {0, 0}},  /* 909 */
     {{30, 40}, {40, 55}, {35, 50}, {40, 55}, {5, 15}, {0, 0}, {0, 0}, {0, 0}, {0, 20}, {-40, 30},
      {3, 4}, {0, 0}, {-5, 15}, {-10, 10}, {-20, 0}, {0, 40}, {-80, 20}, {20, 40}, {-80, 10}, {30, 60}, {20, 40},
      {-80, 10}, {-70, 20}, {20, 50}, {20, 50}, {-30, 40}, {-80, 10}, {3, 12}, {-80, 10}, {0, 0}},  /* 808 */
     {{45, 65}, {20, 40}, {60, 80}, {20, 40}, {15, 40}, {0, 0}, {0, 0}, {0, 1}, {10, 40}, {-30, 30},
      {3, 5}, {0, 1}, {-30, 0}, {0, 30}, {-10, 20}, {0, 50}, {20, 80}, {20, 60}, {10, 70}, {60, 90}, {10, 30},
      {-40, 50}, {-40, 40}, {40, 70}, {10, 40}, {-60, 20}, {-40, 40}, {3, 10}, {-80, 10}, {0, 1}},  /* DNB */
     {{40, 55}, {30, 50}, {55, 80}, {30, 50}, {50, 85}, {0, 0}, {0, 0}, {1, 2}, {30, 60}, {-10, 40},
      {3, 6}, {0, 2}, {-20, 20}, {0, 30}, {0, 30}, {20, 70}, {10, 70}, {30, 70}, {20, 80}, {50, 85}, {15, 40},
      {0, 60}, {0, 50}, {30, 60}, {20, 50}, {-50, 30}, {-30, 50}, {3, 12}, {-70, 20}, {0, 1}},      /* CROSS */
     {{35, 60}, {35, 55}, {50, 75}, {40, 65}, {75, 100}, {0, 0}, {0, 0}, {0, 3}, {20, 50}, {-50, 20},
      {4, 6}, {0, 1}, {-20, 10}, {0, 40}, {-10, 20}, {10, 60}, {-50, 60}, {20, 60}, {0, 70}, {40, 80}, {20, 45},
      {-50, 40}, {-50, 50}, {20, 50}, {20, 50}, {-60, 20}, {-50, 40}, {3, 12}, {-70, 20}, {0, 1}},  /* GABBER */
     {{15, 45}, {45, 75}, {20, 60}, {50, 80}, {50, 90}, {0, 0}, {0, 0}, {1, 3}, {40, 75}, {20, 70},
      {4, 8}, {2, 3}, {0, 40}, {-20, 30}, {-30, 30}, {30, 90}, {0, 60}, {30, 80}, {0, 70}, {20, 60}, {30, 70},
      {0, 70}, {0, 70}, {0, 40}, {30, 80}, {0, 60}, {-40, 40}, {5, 30}, {-50, 30}, {0, 2}},         /* INDUSTRIAL */
     {{25, 45}, {35, 55}, {20, 45}, {35, 55}, {15, 40}, {0, 0}, {0, 0}, {3, 3}, {10, 40}, {-30, 30},
      {2, 4}, {3, 3}, {-10, 20}, {-10, 10}, {-40, -10}, {0, 30}, {-80, 10}, {20, 40}, {-80, 10}, {20, 50}, {20, 40},
      {-70, 20}, {-60, 30}, {20, 50}, {20, 50}, {20, 70}, {-60, 20}, {3, 15}, {-80, 10}, {0, 1}},   /* LO-FI */
     {{25, 45}, {60, 85}, {40, 65}, {55, 80}, {10, 40}, {0, 0}, {0, 0}, {0, 1}, {20, 50}, {40, 80},
      {5, 8}, {2, 3}, {10, 40}, {-10, 20}, {10, 40}, {0, 40}, {-30, 50}, {30, 70}, {-60, 30}, {40, 70}, {20, 50},
      {-60, 30}, {-30, 50}, {20, 50}, {30, 70}, {-40, 30}, {-80, 10}, {3, 15}, {0, 40}, {0, 2}}}};   /* BIG ROOM */
static uint8_t *xl_style(uint32_t v) { return xl_of(v) ? &set2.cl_style : &set2.hl_style; }
static void xl_make(uint32_t v)          /* MAKE: a new hat or clap of the STYLE (its LEVEL kept, dry) */
{
    const int8_t (*r)[2] = XL_RANGE[xl_of(v)][*xl_style(v) % XL_STYLE_N];
    perc_voice_t *pv = perc_voice(v);
    float *P[5] = {&pv->tune, &pv->decay, &pv->tone, &pv->snap, &pv->drive};
    uint8_t *x = perc_x(v), *l = lab_cur(v);
    uint32_t j;
    snl_rng ^= plat_ms() * 2654435761u;
    for (j = 0; j < 5u; j++)
        *P[j] = (float)clamp(snl_draw(r[j][0], r[j][1]), 0, 100) * 0.01f;
    x[PX_DROP] = x[PX_DTIME] = 0u;
    x[PX_DIRT] = (uint8_t)clamp(snl_draw(r[7][0], r[7][1]), 0, DIRT_N - 1);
    x[PX_LIFT] = (uint8_t)clamp(snl_draw(r[8][0], r[8][1]), 0, 100);
    x[PX_ROOM] = (uint8_t)clamp(snl_draw(r[9][0], r[9][1]), 0, 100);
    x[PX_RSV] = 0u;
    x[PX_FX] = PFX_DRY;
    x[PX_PRE] = PP_MADE;
    memset(l, 0, PL_N);
    for (j = 0; j < 20u; j++)
        xl_put(v, l, j, snl_draw(r[10u + j][0], r[10u + j][1]));
    if (!l[8])                           /* (CRACK off: its tone and time 0, as they are found off) */
        l[9] = l[10] = 0u;
    if (!l[16])                          /* (GATE off: its FADE) */
        l[17] = 0u;
    if (xl_of(v)) {
        if (!l[CPL_BAND2])
            l[CPL_B2MIX] = 0u;
        if (!l[CPL_THUMP])
            l[CPL_THTUNE] = l[CPL_THDEC] = 0u;
        if (l[CPL_BURST] == 4u)
            l[CPL_BURST] = 0u;
    } else {
        if (!l[HHL_BAND])
            l[HHL_RESO] = 0u;
        if (!l[HHL_SHIM])
            l[HHL_RATE] = 0u;
        if (!l[HHL_SWEEP])
            l[HHL_SWTIME] = 0u;
        if (l[HHL_VOICES] == 6u)
            l[HHL_VOICES] = 0u;
    }
}
static int xl_list(uint32_t v, uint32_t j)   /* (a byte that is a choice, not an amount: MUTATE leaves it) */
{
    return xl_of(v) ? j == CPL_BURST || j == CPL_SHAPE || j == CPL_CURVE : j == HHL_WAVE || j == HHL_VOICES || j == HHL_CURVE;
}
static void xl_mutate(uint32_t v)        /* MUTATE: the drum a little elsewhere (what is off stays off) */
{
    perc_voice_t *pv = perc_voice(v);
    float *P[5] = {&pv->tune, &pv->decay, &pv->tone, &pv->snap, &pv->drive};
    uint8_t *x = perc_x(v), *l = lab_cur(v);
    uint32_t j;
    snl_rng ^= plat_ms() * 2654435761u;
    for (j = 0; j < 5u; j++)
        *P[j] = brk_clampf(*P[j] + (float)snl_draw(-6, 6) * 0.01f, 0.0f, 1.0f);
    if (x[PX_LIFT])
        x[PX_LIFT] = (uint8_t)clamp((int32_t)x[PX_LIFT] + snl_draw(-8, 8), 1, 100);
    if (x[PX_ROOM])
        x[PX_ROOM] = (uint8_t)clamp((int32_t)x[PX_ROOM] + snl_draw(-8, 8), 1, 100);
    for (j = 0; j < 20u; j++) {
        int32_t n = xl_get(v, l, j);
        if (n && !xl_list(v, j))
            xl_put(v, l, j, n + snl_draw(-6, 6));
    }
}
static void xl_value(uint32_t v, uint32_t pg, int i, char *t)
{
    const uint8_t *l = lab_cur(v);
    uint32_t j, c = xl_of(v);
    int32_t n;
    static const char *const HW[HHW_N] = {"SQUARE", "PULSE", "TRI", "RING"}, *const CS[CPS_N] = {"EVEN", "TIGHT", "LOOSE",
                                                                                                 "HUMAN"},
                             *const CN[SNC_N] = {"EXP", "LINEAR", "SWELL"};
    t[0] = 0;
    if (perc_smp(v)) {                   /* (a sample: the synthesis's, nothing) */
        text_cat(t, "-");
        return;
    }
    if (pg == XL_MAKE) {
        if (i == 0)
            text_cat(t, XL_STYLE_NAME[c][*xl_style(v) % XL_STYLE_N]);
        else
            text_cat(t, i == 1 && snl_n ? "AGAIN >" : "TURN >");
        return;
    }
    j = (pg % XL_MAKE) * 4u + ((uint32_t)i & 3u);
    n = xl_get(v, l, j);
    if (j >= 8u) {                       /* (CRACK, GATE: as the snare's; then the drum's own) */
        switch (j) {
        case 9:
            hz_text(1000.0f * brk_exp2f_c((float)n * 0.03585f), t);
            return;
        case 10:
            snl_ms_text(brk_exp2f_c((float)n * 0.049f), t);
            return;
        case 16:
            if (n)
                snl_ms_text(15.0f * brk_exp2f_c((float)n * 0.05f), t);
            else
                text_cat(t, "OFF");
            return;
        case 17:
            snl_ms_text(1.0f + (float)n * 0.8f, t);
            return;
        case 18:
            if (n)
                snl_ms_text((float)n * 1.2f, t);
            else
                text_cat(t, "OFF");
            return;
        case 19:
            text_cat(t, CN[n % SNC_N]);
            return;
        default:
            break;
        }
    }
    if (!c)
        switch (j) {
        case HHL_WAVE:
            text_cat(t, HW[n % HHW_N]);
            return;
        case HHL_SPREAD:
            if (n > 0)
                text_cat(t, "+");
            int_text(n, t + text_n(t));
            return;
        case HHL_VOICES:
            int_text(n < 2 ? 6 : n, t);
            return;
        case HHL_BAND:
            if (n)
                hz_text(1500.0f * brk_exp2f_c((float)n * 0.022f), t);
            else
                text_cat(t, "OFF");
            return;
        case HHL_LPF:
            if (n)
                hz_text(18000.0f * brk_exp2f_c(-(float)n * 0.0275f), t);
            else
                text_cat(t, "OFF");
            return;
        case HHL_RATE:
            hz_text(4.0f * brk_exp2f_c((float)n * 0.04f), t);
            return;
        case HHL_SWTIME:
            snl_ms_text(5.0f + 1.95f * (float)n, t);
            return;
        default:
            break;
        }
    else
        switch (j) {
        case CPL_BURST:
            int_text(n ? n : 4, t);
            return;
        case CPL_SHAPE:
            text_cat(t, CS[n % CPS_N]);
            return;
        case CPL_BDEC:
            int_text((int32_t)(100.0f * brk_exp2f_c((float)n * 0.04f) + 0.5f), t);
            text_cat(t, "%");
            return;
        case CPL_FIRST: {                /* (dB: 2^(n / 50)) */
            int32_t db = (int32_t)((float)n * 1.204f + (n < 0 ? -0.5f : 0.5f));
            if (db > 0)
                text_cat(t, "+");
            else if (db < 0)
                text_cat(t, "-");
            tenths_text(db < 0 ? -db : db, t + text_n(t));
            text_cat(t, " DB");
            return;
        }
        case CPL_WIDTH:
            if (n > 0)
                text_cat(t, "+");
            int_text(n, t + text_n(t));
            return;
        case CPL_BAND2:
            if (n)
                hz_text(500.0f * brk_exp2f_c((float)n * 0.038f), t);
            else
                text_cat(t, "OFF");
            return;
        case CPL_THTUNE:
            hz_text(60.0f * brk_exp2f_c((float)n * 0.0232f), t);
            return;
        case CPL_THDEC:
            snl_ms_text(10.0f * brk_exp2f_c((float)n * 0.049f), t);
            return;
        case CPL_TTONE:
            if (n)
                hz_text(12000.0f * brk_exp2f_c(-(float)n * 0.05f), t);
            else
                text_cat(t, "OPEN");
            return;
        default:
            break;
        }
    if (!n)                              /* (the amounts: OFF, or n %) */
        text_cat(t, "OFF");
    else {
        int_text(n, t);
        text_cat(t, "%");
    }
}
static float xl_norm(uint32_t v, uint32_t pg, int i)   /* (its card's bar, 0..1) */
{
    uint32_t j, c = xl_of(v);
    if (pg == XL_MAKE)
        return i == 0 ? (float)(*xl_style(v) % XL_STYLE_N) / (float)(XL_STYLE_N - 1u) : 0.0f;
    j = (pg % XL_MAKE) * 4u + ((uint32_t)i & 3u);
    return (float)(xl_get(v, lab_cur(v), j) - XL_LO[c][j]) / (float)(XL_HI[c][j] - XL_LO[c][j]);
}
static void xl_turn(uint32_t v, uint32_t pg, int i, int32_t d)
{
    uint8_t *l = lab_cur(v);
    uint32_t j, c = xl_of(v);
    int32_t n, step;
    char t[16];
    if (perc_smp(v)) {
        app_say(c ? "CLAP LAB" : "HAT LAB", "NOT ON A SAMPLE");
        return;
    }
    if (pg == XL_MAKE) {
        if (i == 0) {
            uint8_t *s = xl_style(v);
            *s = (uint8_t)clamp((int32_t)(*s % XL_STYLE_N) + (d > 0 ? 1 : -1), 0, XL_STYLE_N - 1);
            app_say("STYLE", XL_STYLE_NAME[c][*s]);
            set_dirty = 1u;
            ui.redraw |= RG_FOOT;
            return;
        }
        if (d < 0) {                     /* (left: the drum before, again; left again: forth) */
            if (!snl_back(v)) {
                app_say(XL_KNOB[c][XL_MAKE][i & 3], "NOTHING BEFORE");
                return;
            }
            app_say(XL_KNOB[c][XL_MAKE][i & 3], "BACK");
        } else {
            snl_keep(v);
            if (i == 1) {
                xl_make(v);
                snl_n++;
                t[0] = 0;
                text_cat(t, XL_STYLE_NAME[c][*xl_style(v) % XL_STYLE_N]);
                text_cat(t, " #");
                int_text(snl_n, t + text_n(t));
                app_say("MADE", t);
            } else if (i == 2) {
                xl_mutate(v);
                app_say("MUTATE", "A LITTLE ELSEWHERE");
            } else {
                memset(l, 0, PL_N);      /* (RESET: the lab off, the drum's own sound; a turn left gives it back) */
                app_say("RESET", c ? "THE CLAP AS IT IS" : "THE HAT AS IT IS");
            }
        }
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        changed();
        return;
    }
    j = (pg % XL_MAKE) * 4u + ((uint32_t)i & 3u);
    n = xl_get(v, l, j);
    step = XL_HI[c][j] - XL_LO[c][j] >= 60 ? 2 : 1;
    if (c && j == CPL_BURST) {           /* (0: the clap's own 4) */
        n = clamp((n ? n : 4) + (d > 0 ? 1 : -1), 1, 8);
        xl_put(v, l, j, n == 4 ? 0 : n);
    } else if (!c && j == HHL_VOICES) {  /* (0: all six) */
        n = clamp((n < 2 ? 6 : n) + (d > 0 ? 1 : -1), 2, 6);
        xl_put(v, l, j, n == 6 ? 0 : n);
    } else
        xl_put(v, l, j, n + d * step);
    if (!n && xl_get(v, l, j)) {         /* (a part turned on: its settings where they sound, if none yet) */
        if (j == 8u && !l[9] && !l[10]) {
            l[9] = 50u;
            l[10] = 40u;
        } else if (j == 16u && !l[17])
            l[17] = 6u;
        else if (!c && j == HHL_SHIM && !l[HHL_RATE])
            l[HHL_RATE] = 40u;
        else if (!c && j == HHL_SWEEP && !l[HHL_SWTIME])
            l[HHL_SWTIME] = 20u;
        else if (c && j == CPL_BAND2 && !l[CPL_B2MIX])
            l[CPL_B2MIX] = 50u;
        else if (c && j == CPL_THUMP && !l[CPL_THTUNE] && !l[CPL_THDEC]) {
            l[CPL_THTUNE] = 40u;
            l[CPL_THDEC] = 40u;
        }
    }
    xl_value(v, pg, i, t);
    app_say(XL_KNOB[c][pg % XL_PAGES][i & 3], t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
    changed();
}

/* LOAF BREAKER: the snare's, the hat's and the clap's memories, as the kick's (kick_mem_turn): SNARE 1..10, the one
 * playing kept as it is, the next as it was left (PRESETS on EDIT, SELECT on the drum's SEQ lane) */
static void page_say(void);
static void perc_sect_turn(int32_t d)    /* SELECT on EXPERT's drum page: the next section, at its first part */
{
    uint32_t n = psects();
    perc_pg_set(PSECT_PG0[(psect_cur() + (d > 0 ? 1u : n - 1u)) % n]);
    page_say();
    ui.redraw |= RG_HEAD | RG_BLOCKS | RG_FOOT;
}
static void perc_mem_turn(uint32_t v, int32_t d)
{
    uint8_t *s = perc_slot(v);
    char t[4];
    v %= PERC_VOICES;
    *perc_mem(v, *s) = *perc_voice(v);
    *s = (uint8_t)((*s % PERC_MEMS + (d > 0 ? 1u : PERC_MEMS - 1u)) % PERC_MEMS);
    *perc_voice(v) = *perc_mem(v, *s);
    int_text((int32_t)*s + 1, t);
    app_say(PERC_VOICE_NAME[v], t);
    ui.redraw |= RG_BLOCKS | RG_FOOT;
    changed();
}
static float *perc_param(int i)
{
    perc_voice_t *v = perc_voice(ui.pvoice);
    float *P[6] = {&v->level, &v->tune, &v->decay, &v->tone, &v->snap, &v->drive};
    uint32_t pg = perc_pg();
    if (pg == 3u)                        /* (BEGINNER: K3 LEVEL, K4 DECAY; 0.229, FLEXOR: TUNE out) */
        return i == 2 ? P[0] : i == 3 ? P[2] : 0;
    return pg == 0u ? P[i & 3] : pg == 1u && i < 2 ? P[4 + i] : 0;
}
static uint8_t *perc_xknob(int i)        /* (LOAF BREAKER: MORE's K1-K4: the drum's extras; the snare alone drops) */
{
    if (perc_pg() != 2u || (i < 2 && ui.pvoice != PV_SNARE))
        return 0;
    return &perc_x(ui.pvoice)[i == 0 ? PX_DROP : i == 1 ? PX_DTIME : i == 2 ? PX_LIFT : PX_ROOM];
}
static void perc_value(int i, char *t)
{
    float *p = perc_param(i);
    uint8_t *x = perc_x(ui.pvoice), *xk = perc_xknob(i);
    uint32_t pg = perc_pg(), v = ui.pvoice % PERC_VOICES;
    t[0] = 0;
    if (pg >= 4u) {                      /* (the SNARE LAB; the HAT's, the CLAP's) */
        if (v == PV_SNARE)
            snl_value(pg - 4u, i, t);
        else
            xl_value(v, pg - 4u, i, t);
        return;
    }
    if (pg == 2u && i < 2 && v == PV_HAT) {   /* (0.9.97: the hat open, OH: its DECAY, its LEVEL against the hat's) */
        if (i == 0) {
            int_text((int32_t)(perc_decay_ms(PV_HAT, (float)oh_dec() * 0.01f) + 0.5f), t);
            text_cat(t, " MS");
        } else {
            int_text((int32_t)oh_lvl(), t);
            text_cat(t, "%");
        }
        return;
    }
    if ((pg == 1u && i == 2) || (pg == 3u && i == 0)) {   /* PRESET: the built-in sound it last put back */
        text_cat(t, pp_name(v, x[PX_PRE]));
        return;
    }
    if (pg == 3u && i == 1) {
        text_cat(t, PFX_NAME[x[PX_FX] % PFX_N]);
        return;
    }
    if (pg == 1u && i == 3) {
        text_cat(t, DIRT_NAME[x[PX_DIRT] % DIRT_N]);
        return;
    }
    if (xk && perc_smp(v) && i < 2) {    /* (0.9.45: DROP, TIME: the snare's synthesis, nothing on a sample) */
        text_cat(t, "-");
        return;
    }
    if (xk) {                            /* (MORE: OFF, or its value) */
        if (!*xk)
            text_cat(t, "OFF");
        else if (i == 0) {               /* (the drop: x1.7 .. x6, the body's start over its note) */
            text_cat(t, "X");
            tenths_text((int32_t)(17.0f + 0.43f * (float)*xk + 0.5f), t + 1);
        } else if (i == 1) {
            int_text((int32_t)(3.0f * brk_exp2f_c((float)*xk * (1.0f / 18.0f)) + 0.5f), t);
            text_cat(t, " MS");
        } else {
            int_text(*xk, t);
            text_cat(t, "%");
        }
        return;
    }
    if (perc_smp(v) && (pg == 0u || pg == 3u) && p) {   /* (0.9.45: the sample's TUNE, DECAY, TONE) */
        if (pg == 0u && i == 1) {        /* (semitones, +-12) */
            int32_t st = (int32_t)((*p - 0.5f) * 24.0f + (*p < 0.5f ? -0.5f : 0.5f));
            if (st > 0)
                text_cat(t, "+");
            int_text(st, t + (st > 0));
            text_cat(t, " ST");
            return;
        }
        if ((pg == 0u && i == 2) || (pg == 3u && i == 3)) {
            float ms = perc_sample_ms(*p);
            if (ms <= 0.0f)
                text_cat(t, "FULL");
            else {
                int_text((int32_t)(ms + 0.5f), t);
                text_cat(t, " MS");
            }
            return;
        }
        if (pg == 0u && i == 3) {        /* (left a low-pass, right a high-pass) */
            if (*p < 0.48f) {
                text_cat(t, "LP ");
                hz_text(400.0f * brk_exp2f_c(*p * 11.4f), t + 3);
            } else if (*p > 0.52f) {
                text_cat(t, "HP ");
                hz_text(20.0f * brk_exp2f_c((*p - 0.52f) * 15.0f), t + 3);
            } else
                text_cat(t, "OPEN");
            return;
        }
    }
    if (perc_smp(v) && ((pg == 1u && i == 0) || (pg == 2u && i < 2))) {   /* (SNAP, CUT, SPREAD, DROP, TIME: the
                                          * synthesis's, nothing on a sample) */
        text_cat(t, "-");
        return;
    }
    if (!p)
        return;
    if (pg == 0u && i == 1)
        hz_text(perc_tune_hz(v, *p), t);
    else if ((pg == 0u && i == 2) || (pg == 3u && i == 3)) {
        int_text((int32_t)(perc_decay_ms(v, *p) + 0.5f), t);
        text_cat(t, " MS");
    } else
        pct_text(*p, t);
}
static void perc_turn(int i, int32_t d)
{
    float *p = perc_param(i);
    uint8_t *x = perc_x(ui.pvoice), *xk = perc_xknob(i);
    uint32_t pg = perc_pg(), v = ui.pvoice % PERC_VOICES;
    char t[16];
    if (pg >= 4u) {                      /* (the SNARE LAB; the HAT's, the CLAP's) */
        if (v == PV_SNARE)
            snl_turn(pg - 4u, i, d);
        else
            xl_turn(v, pg - 4u, i, d);
        return;
    }
    if ((pg == 1u && i == 2) || (pg == 3u && i < 2)) {   /* PRESET (no undo); BEGINNER's FX on it */
        perc_voice_t *pv = perc_voice(v);
        float lvl = pv->level, dec = pv->decay;
        uint32_t n = pp_n(v);
        if (i == 0 || pg == 1u)
            pp_apply(v, (x[PX_PRE] % n + (d > 0 ? 1u : n - 1u)) % n, -1);
        else {                           /* (FX: the preset again, with the next; its LEVEL and DECAY kept) */
            pp_apply(v, x[PX_PRE], (int)clamp((int32_t)x[PX_FX] + (d > 0 ? 1 : -1), 0, PFX_N - 1));
            pv->level = lvl;
            pv->decay = dec;
        }
        ui.ppreset[v] = x[PX_PRE];
        perc_value(i, t);
        app_say(i == 1 && pg == 3u ? "FX" : "PRESET", t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        changed();
        return;
    }
    if (pg == 2u && i < 2 && v == PV_HAT) {   /* (0.9.97: OH DECAY, OH LEVEL, 2 % a detent) */
        uint8_t *o = i ? &set2.ohl : &set2.ohd;
        *o = (uint8_t)(1 + clamp((int32_t)(i ? oh_lvl() : oh_dec()) + d * 2, 0, 100));
        perc_value(i, t);
        app_say(i ? "OH LEVEL" : "OH DECAY", t);
        set_dirty = 1u;
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        changed();
        return;
    }
    if (pg == 1u && i == 3) {            /* DIRT: SOFT, HARD, FOLD, BITS */
        x[PX_DIRT] = (uint8_t)clamp((int32_t)x[PX_DIRT] + (d > 0 ? 1 : -1), 0, DIRT_N - 1);
        perc_value(i, t);
        app_say("DIRT", t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        changed();
        return;
    }
    if (xk) {
        *xk = (uint8_t)clamp((int32_t)*xk + d * 2, 0, 100);
        perc_value(i, t);
        app_say(perc_kname(v, pg, i), t);
        ui.redraw |= RG_BLOCKS | RG_FOOT;
        changed();
        return;
    }
    if (!p)
        return;
    *p = knob_f(*p, d, 0.02f, 0.0f, 1.0f);
    perc_value(i, t);
    app_say(perc_kname(v, pg, i), t);
    ui.redraw |= RG_BLOCKS;
    changed();
}

/* LOAF BREAKER: the drums' big view (SELECT turned on the KICK menu's big view: the kick, then the snare, the hat, the
 * clap, the hoover, each in it; SEL + EDIT: the classic view, as ever): as the
 * KICK menu, the drum's hit drawn large over its level (its window ~1.4 times its decay, the decay marked in amber), its
 * name, memory and tune; the five drums along the bottom, the one edited lit (stopped: their keys 1-5 play them); under
 * it the part's knobs as cards */
#define PW_W 232u
#define PW_MID 66                        /* (0.9.82, FLEXOR: the picture larger, as the kick's: KV_PH rows, its middle, */
#define PW_AMP 48                        /* the wave's height each way; 50 and 34 before) */
static uint8_t pw_px[PW_W];
static int8_t pw_wave[PW_W];
static uint32_t pw_sig = 1u, pw_ms = 300u;
static float perc_knob_f(int i)          /* the part's knob i, 0..1 (its card's bar) */
{
    float *p = perc_param(i);
    uint8_t *x = perc_x(ui.pvoice), *xk = perc_xknob(i);
    uint32_t pg = perc_pg(), n = pp_n(ui.pvoice % PERC_VOICES);
    if (pg >= 4u)
        return ui.pvoice % PERC_VOICES == PV_SNARE ? snl_norm(pg - 4u, i) : xl_norm(ui.pvoice % PERC_VOICES, pg - 4u, i);
    if ((pg == 1u && i == 2) || (pg == 3u && i == 0))
        return (float)(x[PX_PRE] % n) / (float)(n - 1u);
    if (pg == 3u && i == 1)
        return (float)(x[PX_FX] % PFX_N) / (float)(PFX_N - 1u);
    if (pg == 1u && i == 3)
        return (float)(x[PX_DIRT] % DIRT_N) / (float)(DIRT_N - 1u);
    if (xk)
        return (float)*xk * 0.01f;
    return p ? *p : 0.0f;
}
static void perc_picture(const brk_status_t *st, int32_t top)
{
    const perc_voice_t *v = perc_voice(ui.pvoice);
    uint32_t i;
    float dms = perc_dms(ui.pvoice, v);
    int32_t dx = 4 + (int32_t)(dms / (float)pw_ms * (float)PW_W);
    char t[24], u[8];
    cv_oy = -top;
    cv_rect(4, PW_MID, PW_W, 1, C_LINE);   /* (the middle) */
    if (ui.kview == 0u) {                /* LOAF BREAKER (0.231): the RGB view, as the KICK menu's (kv_rgb, the kick's
                                          * buffer: the two never on the screen together) */
        uint32_t pk = 1u;
        for (i = 0; i < PW_W; i++)
            pk = kv_rgb[i][3] > pk ? kv_rgb[i][3] : pk;
        for (i = 0; i < PW_W; i++) {
            const uint8_t *c = kv_rgb[i];
            uint32_t m = c[0] > c[1] ? c[0] : c[1], h = (uint32_t)c[3] * (uint32_t)PW_AMP / pk, br;
            m = c[2] > m ? c[2] : m;
            if (!m || !h)
                continue;
            br = 120u + (uint32_t)c[3] * 135u / pk;
            wave_col(4 + (int32_t)i, PW_MID, (int32_t)h, c[0], c[1], c[2], br, ws_style(), 1);   /* (WAVE TYPE, 0.9.70) */
        }
    } else
    for (i = 0; i < PW_W; i++) {         /* the hit: its level (dim, mirrored), its wave over it */
        int32_t h = pw_px[i], w = pw_wave[i];
        if (h)
            cv_rect(4 + (int32_t)i, PW_MID - h, 1, 2 * h + 1, C_BLOCK);
        if (w > 0)
            cv_rect(4 + (int32_t)i, PW_MID - w, 1, w, C_HI);
        else if (w < 0)
            cv_rect(4 + (int32_t)i, PW_MID + 1, 1, -w, C_HI);
    }
    if (dx < 4 + (int32_t)PW_W) {        /* its DECAY, where it has gone (-40 dB) */
        int32_t y;
        for (y = 18; y < PW_MID + PW_AMP; y += 4)
            cv_rect(dx, y, 1, 2, C_AMB);
        int_text((int32_t)(dms + 0.5f), t);
        text_cat(t, " MS");
        cv_text(dx + 3 < 200 ? dx + 3 : dx - 3 - text_w(&FONT_XS, t), PW_MID + 24, &FONT_XS, t, C_AMB);
    }
    t[0] = 0;                            /* SNARE 3, its tune */
    text_cat(t, PERC_VOICE_NAME[ui.pvoice % PERC_VOICES]);
    int_text((int32_t)*perc_slot(ui.pvoice) + 1, u);
    text_cat(t, " ");
    text_cat(t, u);
    cv_text(6, 2, &FONT_B, t, C_WHITE);
    if (perc_pg() >= 4u)                 /* (the LAB's parts) */
        cv_text(10 + text_w(&FONT_B, t), 4, &FONT_XS, "LAB", C_HI);
    t[0] = 0;
    if (perc_smp(ui.pvoice))             /* (0.9.45: a sample: its name) */
        text_cat(t, pp_name(ui.pvoice, 99u));
    else
        hz_text(perc_tune_hz(ui.pvoice, v->tune), t);
    cv_text(234 - text_w(&FONT_XS, t), 4, &FONT_XS, t, C_AMB);
    if (NOVICE)                      /* (BEGINNER: the four drums, the one edited lit; stopped: key i + 1 plays it) */
    for (i = 0; i < NDRUMS; i++) {
        int32_t x = 4 + (int32_t)i * 59;
        int sel = i == ui.einst, hit = ui.aud_d == i && plat_ms() - ui.aud_t < 150u;
        cv_rect(x, PW_MID + PW_AMP + 7, 55, 12, hit ? C_HI : sel ? C_BLOCK_HI : C_BLOCK);
        cv_text(x + 3, PW_MID + PW_AMP + 7, &FONT_T, DRUM_NAME[i], hit ? C_BLACK : sel ? C_WHITE : C_GRAY);
        if (!st->playing) {
            char kn[2] = {(char)('1' + i), 0};
            cv_text(x + 52 - text_w(&FONT_T, kn), PW_MID + PW_AMP + 7, &FONT_T, kn, hit ? C_BLACK : C_DIM);
        }
    }
    else {                               /* (EXPERT, 29 Nov 2026: the section's parts, the tabs at the bottom, as the
                                          * KICK menu's; a section of one part, none) */
        uint32_t sc = psect_cur(), n = PSECT_NP[sc], j, pg = perc_pg();
        int32_t cx = 4, w = n > 1u ? ((int32_t)PW_W - 2 * ((int32_t)n - 1)) / (int32_t)n : 0;
        for (j = 0; j < n && n > 1u; j++) {
            uint32_t q = PSECT_PG0[sc] + j;
            const char *nm = ppage_name(ui.pvoice, q);
            cv_rect(cx, PW_MID + PW_AMP + 5, w, 15, q == pg ? C_HI : C_BLOCK);
            cv_text(cx + (w - text_w(&FONT_T, nm) + 1) / 2, PW_MID + PW_AMP + 7, &FONT_T, nm, q == pg ? C_BLACK : C_GRAY);
            cx += w + 2;
        }
    }
    cv_oy = 0;
}
static void perc_cards(void)             /* the part's knobs: its name, its value large, its bar (0.9.82: the foot) */
{
    uint32_t i;
    char t[16];
    cv_begin(240, KV_CARDS, C_BLACK);
    for (i = 0; i < 4u; i++) {
        int32_t x = 2 + (int32_t)i * 60;
        const char *n = perc_kname(ui.pvoice, perc_pg(), i);
        t[0] = 0;
        if (n[0])
            perc_value((int)i, t);
        big_card(x, (int32_t)KV_CARDS - 2, n, t, n[0] ? perc_knob_f((int)i) : 0.0f);
    }
    cv_blit(0, 44u + KV_PH);
}
/* (0.9.83, FLEXOR: "optimiser tout ça à tout prix": the drums' picture a slice at a time, dsp/perc.c perc_pic_*, into
 * the kick's spare buffers (one of the two pages at a time), then over the one shown; one pass, the view's own: the
 * RGB view no longer worked out the wave too) */
static uint32_t pw_job_sig, pw_job_ms;
static uint8_t pw_job, pw_job_view;
static void pw_poll(void)
{
    uint32_t t0 = plat_ms(), i, pk = 0u;
    if (!pw_job)
        return;
    if (ui.page != PG_PERC || !ui.pbig) {   /* (not shown now: worked out again when it is) */
        pw_job = 0u;
        return;
    }
#ifdef PLAT_HOST
    lu_clash += (lu_on & LU_ON) != 0u;   /* (kick.c: LEVEL's measure in brk_pic_mem meanwhile: never) */
#endif
    while (!perc_pic_step(256u))
        if (plat_ms() - t0 >= KV_BUDGET_MS)
            return;
    pw_job = 0u;
    pw_sig = pw_job_sig;
    pw_ms = pw_job_ms;
    if (pw_job_view == 0u) {
        memcpy(kv_rgb, kv_rgb_n, sizeof kv_rgb);
        kv_sig = 0u;                     /* (the kick's picture worked out again when it is back) */
    } else {
        for (i = 0; i < PW_W; i++)
            pk = kv_px_n[i] > pk ? kv_px_n[i] : pk;
        for (i = 0; i < PW_W; i++) {     /* (as tall as it goes) */
            pw_px[i] = (uint8_t)(pk ? (uint32_t)kv_px_n[i] * (uint32_t)PW_AMP / pk : 0u);
            pw_wave[i] = (int8_t)(pk ? (int32_t)kv_wave_n[i] * PW_AMP / (int32_t)pk : 0);
        }
    }
    ui.redraw |= RG_BLOCKS;
}
static void draw_perc_big(const brk_status_t *st)
{
    const perc_voice_t *v = perc_voice(ui.pvoice);
    uint32_t sig = sig_of(v, sizeof *v) ^ (ui.pvoice * 2654435761u) ^ ez_idx() * 40503u ^ (ui.kview + 1u) * 97u ^
                   (uint32_t)perc_smp(ui.pvoice) * 7919u ^ kit_has * 131u ^ sig_of(perc_x(ui.pvoice), PX_N) * 31u ^
                   (ui.pvoice % PERC_VOICES < PV_STAB ? sig_of(lab_cur(ui.pvoice), PL_N) * 17u : 0u), top;
    if (ui.kview == 0u && kv_sig)        /* (the kick's picture in kv_rgb since: this one again) */
        pw_sig = sig + 1u;
    if (sig != pw_sig && !pw_job) {      /* (its hit again, only when it changed; one at a time) */
        float d = perc_dms(ui.pvoice, v) * 1.4f;
        pw_job = 1u;
        pw_job_sig = sig;
        pw_job_view = ui.kview == 0u ? 0u : 1u;
        pw_job_ms = ez_idx() ? EZ_MS[ez_idx()] : (uint32_t)brk_clampf(d, 60.0f, 900.0f);   /* (EDIT ZOOM) */
        lu_cancel();                     /* (18 Dec 2026: KICK › MORE › LEVEL's measure out of the pictures' words) */
        perc_pic_start(ui.pvoice, v, pw_job_view == 0u, kv_rgb_n, kv_px_n, kv_wave_n, PW_W, pw_job_ms, (uint32_t)PW_AMP);
        pw_poll();                       /* (its first slice now: a quick one shown at once) */
    }
    for (top = 0; top < KV_PH; top += 60u) {   /* (y 44..179, strips of 60 rows) */
        uint32_t h = KV_PH - top < 60u ? KV_PH - top : 60u;
        cv_begin(240, h, C_BLACK);
        perc_picture(st, (int32_t)top);
        cv_blit(0, 44u + top);
    }
}

/* the SNARE / HAT page (EDIT): the voice's six settings as bars (the part's lit); then the three drums (LOAF BREAKER:
 * the classic view; the big one: draw_perc_big) */
static void draw_perc(const brk_status_t *st)
{
    if (ui.pbig) {
        draw_perc_big(st);
        return;
    }
    const perc_voice_t *v = perc_voice(ui.pvoice);
    const float P[6] = {v->level, v->tune, v->decay, v->tone, v->snap, v->drive};
    uint32_t i;
    char t[24];
    cv_begin(240, 52, C_BLACK);
    t[0] = 0;
    text_cat(t, PERC_VOICE_NAME[ui.pvoice % PERC_VOICES]);
    {                                    /* (LOAF BREAKER: its memory, "CLAP 3") */
        char u[4];
        int_text((int32_t)*perc_slot(ui.pvoice) + 1, u);
        text_cat(t, " ");
        text_cat(t, u);
    }
    text_cat(t, "  ");
    text_cat(t, ppage_name(ui.pvoice, perc_pg()));
    cv_text(6, 0, &FONT_XS, t, C_GRAY);
    for (i = 0; i < 6u; i++) {
        int32_t x = 6 + (int32_t)(i % 4u) * 58, y = 16 + (int32_t)(i / 4u) * 18;
        int lit = (i >= 4u) == (perc_pg() == 1u);
        cv_text(x, i >= 4u ? y - 2 : y, &FONT_XS, perc_kname(ui.pvoice, i / 4u, (int)(i % 4u)), lit ? C_GRAY : C_DIM);   /* (15 Dec
                                          * 2026: the second row between the two bars, centred) */
        cv_rect(x, y + 13, 52, 3, C_BLOCK);
        cv_rect(x, y + 13, (int32_t)(52.0f * P[i] + 0.5f), 3, lit ? C_HI : C_DIM);
    }
    cv_blit(0, 88);
    draw_drums(st);
}
