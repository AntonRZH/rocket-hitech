/* SPDX-License-Identifier: MPL-2.0 */
/* LOAF BREAKER CUSTOM (14 Dec 2026, FLEXOR: "la version CUSTOM qui sera ma version personnelle ... enlever des parties
 * du firmware pour gagner en place pour les breaks"): 1 only on the branch perso/custom (its one commit sets it, with
 * breaks.txt's marks), never on dev or loaf. Every part it takes out is under #if !LB_CUSTOM (app.h, the UI, and the
 * engine where it must: dsp/kick_wt.h, dsp/kick.c); the saves stay the same (no field moved), so the public firmware
 * and the CUSTOM read each other's. A plain header: the engine (dsp/) includes it too */
#pragma once
#ifndef LB_CUSTOM
#define LB_CUSTOM 0
#endif
#ifndef LB_CUSTOM_SPLASH                 /* (the CUSTOM with the start picture kept: FLEXOR, 14 Dec 2026, on his choosing page) */
#define LB_CUSTOM_SPLASH 0
#endif
