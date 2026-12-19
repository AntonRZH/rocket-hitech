# CHOPPAH: notes for Claude sessions

Firmware for the M-VAVE FM-1 (JieLi AC791N): an Amen break chopper. Spec: `docs/PRD.md` (feature IDs A-*, B-*,
E-*, N-*; milestones M0–M8). Keep the PRD in step when scope changes.

## LOAF BREAKER (FLEXOR's fork)

- The repository is FLEXOR-R/loaf-breaker (public from 11 Nov 2026, FLEXOR). **Work goes to `dev`** (12 Nov 2026, FLEXOR:
  not twenty public versions a day): each push there replaces the one **draft** release "LOAF BREAKER TEST" (loaf-breaker-A.B.C-testN.fwsc; a draft,
  seen by FLEXOR only: the hub looks at the newest release, pre-releases too, and a TEST pre-release made its check fail;
  the splash "A.B.C TEST N"; no site, no soak, no tag). **A release only when FLEXOR asks** ("release", "publie"): dev
  pushed to `loaf` (`git push origin dev:loaf`, a fast-forward), whose every push is a release `loaf-vA.B.C` (0.9.1 on; 0.02-0.267 were X.YY)
  (`.github/workflows/loaf.yml`; CLAUDE.md alone releases nothing) and updates the site, https://flexor-r.github.io/loaf-breaker/ (0.261: the firmware on it
  open, no install code; tools/site_lock.py and the secret LOAF_INSTALL_CODE no longer used). Never write that old code anywhere.
- **Publish only what changed** (27 Nov 2026, FLEXOR: "pousser juste le site internet, juste le firmware ou juste le VST
  quand ça a du sens. Il faut pas publier pour rien ... garder cette logique à partir de maintenant"): the site, the
  firmware and the VST each go out on their own, and only when they changed. A push to `loaf` whose changes since the
  last `loaf-v` tag are all outside the firmware (loaf.yml `SITE_ONLY`: app/site, app/docs, docs, art, the site's tools
  and page tests, fmhub.json, README, CLAUDE.md, loaf.yml, breaks' READMEs; and, loaf.yml `lib_only`, 17 Dec 2026, breaks.txt and the breaks' WAVs while its `*` lines are the
  same, breaks/CUSTOM*.txt always: the library alone is no firmware) puts the site up (and the hub's card, read on
  `loaf`) under the last release's number: no release, no tag, no new number, no changelog row (`SITE=1`); a dev push of
  such files alone keeps the TEST draft. So site and hub changes go to `loaf` when they're ready (FLEXOR's go-ahead
  given once for this, 27 Nov 2026), firmware changes still wait for his "publie". docs/NEXT.md holds the firmware's
  news only (the players' release notes). The VST is published only when the firmware change reaches it (the sound, the
  menus, the shared code) or the VST itself changed; its number then jumps to the firmware's of the time.
- **VST-X** (7 Dec 2026, FLEXOR: "dès que je rajoute une fonction pertinente au firmware de la FM1, il soit reporté donc
  sur la VST comme c'est déjà le cas, et sur la VST-X ... une fonction ... qui rajoute de l'audio, qui rajoute un effet
  sur le kick, etc."): VST-X is FLEXOR's independent plugin (LOAF BREAKER X, the repository FLEXOR-R/LOAF-BREAKER-X, public, LOAF-LORD-S-DEN until 7 Dec 2026, its
  own engine: nothing of this code, its notes in its CLAUDE.md). Every firmware function that makes or changes sound (a
  kick effect, a break move, a drum, an FX, a live key) goes to the FM-1 first, then the VST as below, then VST-X:
  rethought for it (anti-aliased, its own windows with a picture of what it does), its tests, its TEST. Menus, the
  FM-1's screen, its storage and its hardware stay the firmware's. A change to CONTROLLER's protocol (app.c `ctl_on`)
  goes to VST-X's controller too (its Processor::fm1*). Not on the site (8 Dec 2026, FLEXOR: "reviens à ce qu'était la
  VST juste avant, sans dire qu'il y a 2 VST à choisir ... la VSTX ne sera plus sur le site, mais le dépôt sera toujours
  public"): vst/ the one VST as before 7 Dec 2026 (vstx.html, vstx_img/ and the VST entry's tabs gone). The VST gets a
  second mode, X, VST-X's window over the firmware's core (the VST's CLAUDE.md), "pour pouvoir éditer mes kicks comme sur
  la VSTX, mais sans avoir les menus de la FM1".
- **CUSTOM** (14 Dec 2026, FLEXOR: "si je te dis publie tout et fais-moi une custom ... tu me sors un fichier que
  j'installerai sur ma machine avec des breaks personnalisés ... si je te redis custom et que je te dis pas que j'ai
  envie de changer les breaks, eh ben tu remets les mêmes breaks que sur le custom d'avant"): on "custom", after the
  release (or alone), a PERSO build of the released commit with FLEXOR's own built-in breaks instead of the site's:
  the branch `perso/custom` = the release's commit + one commit changing breaks/breaks.txt's `*` marks to his list (the
  same order, BPM sorted as ever; within the 400 KB bank and the flash: check ./build.sh's image line), pushed (force:
  the branch is rebuilt each time) -> the draft "LOAF BREAKER PERSO CUSTOM", its .fwsc's link given (the site's atelier/
  installs it). His list lives in breaks/CUSTOM.txt on dev (one breaks.txt path a line, as breaks.txt names them):
  not chosen yet (14 Dec 2026, "les breaks sont à déterminer"): ask him for them the first time; then the same list
  every time until he says to change it. Never on loaf, the site or the VST.
  His breaks alone (15 Dec 2026, FLEXOR: "un artefact pour changer juste les breaks du firmware custom"):
  https://claude.ai/artifact/WPKGthZ9Kxb3MYwaNqCvc4 (store `custom/breaks`: files (breaks.txt paths), names, bytes;
  read it at every "custom": a newer save there replaces CUSTOM.txt's list, committed to dev), the library heard, a
  flash gauge from the CUSTOM's core measured that day (331,567 B + 180 B a break; rebuild its lib.json when the
  library changes, re-measure the core when the room gets tight). Sorted by the library's order, newest, oldest or tempo
  (15 Dec 2026, FLEXOR: "une option de tri au plus ancien et au plus récent"): lib.json's `ad` each break's first
  commit (git log --follow --diff-filter=A), `o` its breaks.txt line.
  What it leaves out (14 Dec 2026, FLEXOR: "le but va être d'enlever des parties du firmware pour gagner en place pour
  les breaks"; "enlève le mode débutant et le tutoriel, l'image de démarrage ... le snare, le hat et le clap ... leur
  lab, leur emplacement dans le séquenceur ... tracks et play mais garde ... les chains ... les autres tables de disto
  que la classique ... le motion ... les screen FX ... le lien avec le studio"; "probablement important de le garder
  pour la version pour le public"): one switch, app/lb_custom.h `LB_CUSTOM` (0 on dev and loaf: never change it there;
  perso/custom's commit sets it 1, with the breaks' marks), the code out behind `#if !LB_CUSTOM` / `!LB_CUSTOM &&`
  (unreferenced functions then dropped; dsp/ reads it through "../lb_custom.h": kick_wt.h, perc.c `PERC_RAM`, as
  .ram_text is KEEP), no saved field moved (the public firmware and the CUSTOM read each other's saves). Measured on the
  image (568,380 B public): the drums 32.4 KB (IS_PERC / NOT_PERC 0 / 1, NDR_UI 1, SEQ's lanes the kick's, EDIT the
  kick, SEL + EDIT the break, CPU2_ON 0, kit_sysex none, BK_GRID's drum keys empty), the Studio 13.0 KB, BEGINNER and
  the TUTORIAL 11.2 KB (NOVICE 0), the WT's FAT FOLD DIGITAL 7.7 KB, the splash 5.9 KB (CH_LOGO 0, screen.c `txt_logo`:
  CUSTOM over LOAF BREAKER), TRACKS and PLAY 5.6 KB (TORDER from DROP), SCREEN FX 4.6 KB (SCREEN SET gone, ROLL VIEW
  kept), MOTION 3.9 KB: 484,100 B with the five public breaks. The public build must stay byte for byte the same (its
  .text / .ram_text / .data against the last one, the build id apart): a macro's form can change the code (`!IS_PERC ?`
  did: hence NOT_PERC). Kept for the tools: the installer and OTA, the BREAKS page's SysEx and order, backup, the mirror
  and LIVE, CONTROLLER, MIDI (tests custom_break break_order page_parity lib_same live_page order_page pass on it). Its CI
  (loaf.yml, lb_custom.h at 1): tests/scenarios/custom.txt alone, no Studio / kit / IMPORT tests. FLEXOR's choosing
  page: https://claude.ai/artifact/8GoxJ1sTWrnLWschKcswGR (store `custom/choix`: names, breaks (breaks.txt paths), back,
  cut (functions to put back / take out), free), the slot gauge, every function's room (measured or estimated), every
  break heard; rebuild its data (scratchpad gen_breaks.py, data.json) when the library or the sizes change. His first choice (14 Dec 2026): breaks/CUSTOM.txt's nine, the
  splash put back (lb_custom.h `LB_CUSTOM_SPLASH` 1 on perso/custom: a function put back is such a switch, 0 on dev):
  572,840 B, ~8.7 KB left. The atelier/ installs it (its family FM-1_2623, checked), its draft "LOAF BREAKER PERSO custom".
  Then (14 Dec 2026, FLEXOR: "remet les screen fx et enlève l'image du vinyl break ... enlève aussi le métronome"):
  `LB_CUSTOM_SFX` 1 on perso/custom (SCREEN FX back: the guards read `LB_CUT_SFX`), and two more out, each its own
  keep-switch (`LB_CUT_x` = LB_CUSTOM && !LB_CUSTOM_x): `LB_CUSTOM_VINYL` (VINYL BREAK's platter and face, pads.c
  draw_fx: the plain band instead, 2,316 B) and `LB_CUSTOM_METRO` (FLEXOR: "tout ce qui a été ajouté avec ... le tap bpm":
  SYSTEM › MIDI's page of 0.9.83, draw_midi, the metronome and its cards, the white keys' TAP and their beat, K4 BPM
  FINE TUNE: draw_global's text page of before then, K4 empty; common.c `MIDI_TAP`, its own macro as IS_PERC, the
  public expression as it was, 2,504 B): 572,408 B, ~9.2 KB left. The commit for
  perso/custom: tools/custom_commit.py SPLASH SFX VINYL (lb_custom.h's switches, breaks.txt's marks from CUSTOM.txt;
  VINYL put back the same day, FLEXOR: "remet le disque de vinyl break": 574,724 B, ~6.8 KB left).
  tests/custom_break.sh and break_order.sh count the built-in breaks from breaks.txt (they assumed five).
  The atelier serves the latest (14 Dec 2026, FLEXOR: "pouvoir télécharger le dernier build custom depuis la page
  atelier"): loaf.yml, PERSO custom, force-pushes the branch `custom-build` (one commit: loaf-breaker-custom.fwsc and
  custom.json, version / file / commit / date; no release, so the hub never sees it); atelier.js `atCustomInfo` reads it
  at the branch's commit (api.github.com, else by name) from raw.githubusercontent.com: CHARGER POUR INSTALLER (into
  atTake) and TÉLÉCHARGER LE .FWSC. The file is public by its URL (the repository is), linked from the atelier alone.
  His breaks in memory too (15 Dec 2026, FLEXOR: "les breaks que je veux déjà inclus dans la mémoire"): up to eight
  more, in the player's breaks (the BREAKS page's two flash places; never in the .fwsc, which writes the app alone),
  chosen on the CUSTOM breaks page (its `mem`, the same store doc), listed in breaks/CUSTOM_MEM.txt on dev; the site's
  breaks/#custom (linked from the atelier's CUSTOM card) reads that file from dev and, once the FM-1 is read, makes them
  the list (those already there kept in place): Send writes them. At every "custom": CUSTOM_MEM.txt from `mem` too.
  The BREAKS page's library chips (15 Dec 2026, FLEXOR): FLEXOR (shown first), BUILT IN, CLASSICS, CYBERWORM AMENS,
  HUGE AMEN PACK, ALL.
  A CUSTOM on dev instead of the release (15 Dec 2026, FLEXOR: "pousse tout sur la custom", for HOME's coloured slice
  boxes): perso/custom = dev's commit + the one commit, when he asks for what dev has; otherwise the release's.
  Two CUSTOMs, BLACK and ORANGE (16 Dec 2026, FLEXOR: "j'ai 2 machines, donc il me faudra 2 customs ... custom 1 c'est
  custom black et custom 2 c'est custom orange ... avoir toujours un setup avec deux FM1"; his Teenage Engineering
  mixer, two FM-1s; the CUSTOMs updated often): the same functions out and in (SPLASH SFX VINYL STUDIO kept), only the breaks
  differ. BLACK: breaks/CUSTOM.txt and CUSTOM_MEM.txt (store custom/breaks), perso/custom-black, tools/custom_commit.py
  BLACK SPLASH SFX VINYL STUDIO, its splash "A.B.C BLACK"; ORANGE: breaks/CUSTOM_ORANGE.txt and CUSTOM_ORANGE_MEM.txt (store
  custom/orange: the breaks page's ORANGE button), perso/custom-orange, custom_commit.py ORANGE SPLASH SFX VINYL STUDIO, its
  splash "A.B.C ORANGE" (loaf.yml's SHOW). Installed in one go (16 Dec 2026, FLEXOR: "que ça me mette tous les breaks que j'ai
  choisis en firmware et en mémoire ... fluide"): a CUSTOM card's file installed, atelier.js's after hook (chained after
  install_app's LOAF LORD confetti on the installer's APP) opens ../breaks/#custom-black-auto / -orange-auto, which finds the
  restarting FM-1 (every 3 s, a minute), fills the list and asks (Oui, envoyer / Pas maintenant, 18 Dec 2026, FLEXOR:
  "une invite de confirmation"); none chosen, nothing asked. Only with the card's
  box ticked (18 Dec 2026, FLEXOR: "si j'ai pas coché ce truc ... ça ne me redirige pas"): atelier.js `atcauto-K`, off
  to start, kept in that browser (localStorage lb.at.auto.black / .orange). Each its draft (LOAF BREAKER PERSO custom-black / custom-orange) and its
  atelier branch (custom-build-black / custom-build-orange, loaf.yml `CB`; the atelier's two cards, atelier.js AT_CU:
  BLACK falls back on custom-build, perso/custom's), its memory breaks on breaks/#custom-black / #custom-orange
  (#custom the BLACK's). There (17 Dec 2026, FLEXOR: "si je suis sur le lien custom auto black ... que ça me note les breaks qui
  sont installés sur la custom orange aussi"), the other machine's lists (its CUSTOM*.txt and *_MEM.txt on dev) are
  boxed under Send ("Déjà sur la CUSTOM ORANGE / BLACK") and tagged in the library and the list (SUR ORANGE · FIRMWARE
  / MÉMOIRE, orange; BLACK's in black), breaks.html `customOther` / `othOf` / `renderOther`. What each FM-1 really holds (17 Dec 2026, FLEXOR: "si j'installe
  la custom black ... que ça enregistre les breaks en mémoire ... et que ça les mette à jour pour la contrepartie orange
  ... et inversement"): on a CUSTOM link, once the FM-1 is read (a Send reads it again) its firmware breaks (ORDER's
  names) and memory breaks are kept in that browser, localStorage lb.cu.black / lb.cu.orange (`cuSave`); the other
  link shows them before dev's lists, dated ("Lu sur la FM-1 ... (ce navigateur)"), live across tabs (storage event).
  An FM-1 whose firmware breaks are the other CUSTOM's: nothing kept or sent (the wrong link), said on the page. The breaks page tags a break "déjà sur BLACK / ORANGE" (the other machine's choice, unsaved
  too). On "custom" (or "custom black" / "custom orange"): read both docs, rebuild the one(s) asked, or both when he
  says custom alone and both lists changed; ask which when unclear. perso/custom no longer built.
  Every TEST goes out on both CUSTOMs too (18 Dec 2026, FLEXOR: "quand tu fais une modification en test ... tu la
  poussais en même temps ... le test, tu le sors en même temps que les customs qui serviront en fait de test pour moi"):
  each firmware change pushed to dev, perso/custom-black and perso/custom-orange rebuilt on dev's commit at once
  (both store docs read, custom_commit.py BLACK / ORANGE SPLASH SFX VINYL STUDIO, force-pushed), without waiting to be asked;
  the reply gives the two CUSTOM links (he tests on them) and the TEST's. A dev push of notes or site files alone: no
  CUSTOM rebuild.
  The Studio back in the CUSTOMs (19 Dec 2026, FLEXOR: "remets dans les customs le lien avec le studio et enlève dans le
  studio quand il repère qu'il est connecté à une custom tout ce qui est déjà enlevé dans la custom"): app/lb_custom.h
  `LB_CUSTOM_STUDIO` (1 on perso/custom-*, `LB_CUT_STUDIO` its cut), main.c's SysEx 7-13 back; what the CUSTOM leaves
  out stays out of it (ed_enter refuses a drum, ED_ACT plays the kick alone, ED_KNOB / ED_SEQ / ED_STEP / ED_X 7 no
  drum, ED_X 3/4/5 tracks and ED_X 10 kind 3 MOTION refused, code 2: the drum engine, MOTION and TRACKS not pulled
  back in). ED_INFO ends {0xC5, a bit each: 1 drums, 2 FAT FOLD DIGITAL, 4 MOTION, 8 TRACKS and PLAY, 16 SCREEN FX, 32
  metronome and TAP, 64 BEGINNER and the TUTORIAL} on a CUSTOM; editor.js `readInfo` .cu, `CU`, `cuSet` (body.cu-drums,
  cu-trk, cu-motion; the CUSTOM tag by Connect), `cuOff` (the views drums, trk, motion), `DRN()` (the sequencer's and
  Studio X's lanes: the kick's alone), SOUNDS' sources without DRUMS, the pads and keys 1-3 without the drums, the
  live view and the header without the track. Its cost: ~11.3 KB of flash (BLACK 581,324 B with it, 240 B under the
  slot; ORANGE 577,768 B). The public build byte for byte the same. CI: the CUSTOM's run still skips the public Studio
  tests (they expect the drums, MOTION, TRACKS).
  One page for both (17 Dec 2026, FLEXOR: "tout sélectionner sur une seule page ... cliquer sur orange ou black. On va
  d'abord faire les breaks du firmware ... la mémoire, je la gérerai sur la page break"): the artifact
  WPKGthZ9Kxb3MYwaNqCvc4 is the firmware's breaks alone, BLACK and ORANGE side by side (each its strip and gauge, core
  329,060 B + 180 B a break; since the bank is Huffman-coded, 17 Dec 2026, a break takes ~0.92 of its plain bytes and
  the core is about 332,400 B: the CUSTOM BLACK's eight 555,832 B, the gauge on plain bytes showing ~17 KB less room
  than there is, to set again on the page), each library break a BLACK and an ORANGE button (both allowed, tagged), one save writing
  each changed doc by `update` (files, names, bytes, machine, at): its `mem` / `memNames` left as they were. The memory
  breaks are FLEXOR's, step by step on the BREAKS page (BLACK first, then he gives the data, then ORANGE): at a
  "custom", CUSTOM*_MEM.txt from what he gives, not from the store's `mem`.
- **LOAF KICKER and LOAF BREAKER BREAK** (18 Dec 2026, FLEXOR: "le but va être de me créer un workflow de live ... de
  pouvoir d'un côté profiter de toutes les touches noires et blanches et pareil de l'autre côté ... ce qui sert uniquement
  au break devra être enlevé dans la partie kick"; "LOAF BREAKER sera l'expérience complète ... la seule ... disponible
  publiquement"; "pousser le moteur de kick ... le transformer ... LOAF KICKER servira à ça"): FLEXOR's two personal
  editions, one FM-1 a mixer channel, both extensions of the CUSTOM (LB_CUSTOM 1 too: what it leaves out stays out),
  never on loaf, the site or the VST. app/lb_custom.h `LB_KICKER` / `LB_BREAK` (0 on dev), `LB_NOBRK` / `LB_NOKICK`;
  the CUSTOM's cuts by kind `LB_CUT_DRUMS` / `LB_CUT_WT` / `LB_CUT_MOTION` (CUSTOM && !KICKER: KICKER keeps the
  drums, the WT tables and MOTION). tools/custom_commit.py KICKER SPLASH SFX (no break built in: build.sh then makes no
  bank_data.h, the synthesised break the clock, never heard) and BREAK SPLASH SFX VINYL (CUSTOM.txt's breaks, the
  BLACK's); branches perso/kicker, perso/break (force-pushed, the draft "LOAF BREAKER PERSO kicker / break", the splash
  "A.B.C KICKER / BREAK", the atelier's cards from custom-build-kicker / -break; loaf.yml SHOW, CB), their CI
  tests/scenarios/kicker.txt / break.txt and LC_SC=kicker / break tools/layout_check.sh. Their own start-up pictures (18 Dec 2026,
  FLEXOR: "refais l'image ... un LOAF KICKER pour l'image d'accueil, le press play"): art/loaf_kicker.webp (LOAF KICKER:
  the I K's stem, the C E without its arm) and art/loaf_breaker_break.webp (LOAF BREAKER, BREAK under it), their LOAF LORD darker, frowning, cracked and grainy (FLEXOR: "agressif, sombre, gritty"; `grit`), BREAK's shattered into shards from a blow in the middle of the face, each moved out and turned a little, every pixel kept (FLEXOR: "un shattered loaf lord", "si je reconstituais les morceaux je reconstitue l'image"; `shatter`), made by
  tools/make_edition_splash.py from art/loaf_breaker.webp's letters, app/splash_kicker.h / splash_break.h by make_egg.py
  as the splash (app.c picks by LB_KICKER / LB_BREAK; screen.c SPLASH_LOGO_ROW 162 on BREAK, its 66 rows: the script prints it); the start
  screen names KICKER's kick, not its unheard break. The public splash_data.h untouched. KICKER's CI skips custom_break, break_order, lib_same, live_page (no bank: the
  synthesised clock is break 1, their counts don't hold); page_parity runs. Rebuilt with each TEST when
  it adds something to them (FLEXOR). LOAF KICKER v1: the break muted after brk_render (app_render), HOME is KICKS
  (and DISPLAY; pb_note forces ui.hkick), opens there, its white keys the kicks wherever they'd be the slices
  (main.c kick_keys_page; the KICK menu and drums stopped hear the drums first), KICK KEYS never OFF, ALGORITHM the
  kick memory (break_turn), the header the kick (hdr_brk_name), the strip the mix's scope as HOME's CDJ view
  (screen.c draw_wave, scope_on always), a new pattern four to the floor (pat_defaults), no STEP, BUILD BRK, BRK CHAIN,
  BRK MIX, CROSS, SEQ's break row, BP in the header; the black keys (app.c BK_LAY / FLX_SEL / FLX_RL under LB_NOBRK)
  KIL X2 X4 TRI DRV DST SDR XSB PEQ NTE ARP (BOOM), SEL HRM SCR SCK D+ WRK DEN PNC GRT CLK SUB MOT, REC KCK SNR HAT CLP
  KDR KSN KHH KCP; BK_GRID without the break's row. Image 390,000 B (~190 KB for the kick to grow). LOAF BREAKER BREAK
  v1: kick_render skipped (its lane, ka, still what DUCK, BREAK MIX's ON KICK / ON 5+13 / KICK PLAYS follow: a silent
  "ghost" kick), EDIT the break's page, no KICKS, KICK KEYS, CROSS (main.c ed_out filters pb_list, pb_tabs,
  home_next; pb_has: a page left empty, no 1/2 mark, no flip); black keys R8 R16 R32 DUB ARP REV FRZ HLF ARP CHS KBR,
  SEL GAT FLT RND VNL SPL SHR BSQ BTM BMX, REC KCK KIL X2 X4 TRI (the ghost lane); BK_GRID without SCULPT and the kick's
  sound switches. Image 568,088 B. No WHAT'S NEW in either (news_up). Next (FLEXOR): the ghost kick's options, the
  kick engine pushed further in KICKER, the two talking over USB (his report).
  LOAF BREAKER BREAK v2 (19 Dec 2026, FLEXOR: "enlève ... les fonctions ARP qui servent pour les kicks x2, x4,
  triplets ... tout ce qui sert au kick ... remettre les drums. Donc, snare, hi-hat, clap. Et donc, dans Edit, le moteur
  qui va avec"): the ghost kick gone too (app.c app_render `nk = 0`: no kick hit, so DUCK, CROSS, ON KICK follow none);
  the drums back (lb_custom.h LB_CUT_DRUMS CUSTOM && !KICKER && !BREAK: engine, labs, pages, SEQ lanes, keys); EDIT the
  drums, SNARE HAT CLAP round, SEL + EDIT the BREAK (kick.c kick_open opens the SNARE under LB_NOKICK; the KICK menu's
  functions return at once, so the linker drops them; dsp kick.c kv_run_ram out of .ram_text); SEQ without the kick's
  lanes (seq.c sl_active, DR_UI0 the first drum shown, SL_FIRST the first lane); ARP without KICK X2 X4 TRI (ovl.c
  ovl_ok / ovl_next; an effect's THRU BREAK / THRU); BK_GRID no KICK row, the DRUMS row without KCK; REC FLEXOR
  LAYOUT's SNR HAT CLP KDR KSN KHH KCP (FLX_RL); the knob functions HOME's three alone (track.c sk_brk: SEL + K's
  others read GATE BRK FLT DRUM FLT BRK FLT, REC + K's none, ARP › ASSIGN / HOME K4 the HOME family, HOME K4 blank
  unless given one of them); main.c nk_cut blanks MIX LEVELS' KICK, ROUTING's DUCKS and ROLL, MASTER's DUCK, DYNAMICS'
  D RELEASE and D SPARE, FILTERS' KICK SW, SETUP's KICK EQ, DROP's AFTER DROP KICK (mixer.c, global.c, track.c the
  pictures alike); BUILD's PRESETS (BUILD KICK) and SEL + PRESETS (the kick memory) nothing; the Studio's kick wave
  flat. Every such change under LB_NOKICK in a form that folds away elsewhere (`#if` where a call would stay, ovl_next a
  macro there): the public build byte for byte the same (.text but the build id, .ram_text, .data). Image 566,992 B
  (~14.6 KB left). tests/scenarios/break.txt (khits 0, EDIT round, SEL + EDIT, SEQ, ARP).
- **On hold: the editions** (19 Dec 2026, FLEXOR: "pour l'instant, on va se focus sur [LOAF BREAKER] et les customs ...
  plus simple d'être sur une seule machine et d'arriver à faire les deux choses ... une machine qui sort le break et le
  kick, ça permet aussi de les faire se chevaucher ... si je dois mixer correctement, ça rajoute une étape"): LOAF KICKER
  and LOAF BREAKER BREAK are kept as they are (code, switches, CI, branches, atelier cards) but no longer rebuilt with
  the TESTs and not worked on; the two-FM-1 ideas (a break machine and a kick machine, USB between them) wait too. Work
  goes to LOAF BREAKER (dev, its TEST) and the CUSTOMs BLACK and ORANGE (each a whole LOAF BREAKER, kick and break on one
  FM-1). Something else only once he says these are mastered.
- LOAF KICKER 2 (19 Dec 2026, a TEST: LOAF KICKER with a new kick engine, dsp/kx.c, its own KICK menu, perso/kicker2
  and a fifth atelier card) taken out whole the same day (FLEXOR: "on est complètement à côté de la plaque. C'est pas du
  tout ce que je recherche ... tu peux tout supprimer"): its code, switch, CI, atelier card, branches and draft gone;
  its commit 1a45871 in the history. Don't bring it back unless he asks.
- KICK KEYS **CHAIN** (18 Dec 2026, FLEXOR: "une fonction qui permette ... de chain les patterns ... si j'appuie sur
  1, 3, 5, 7 ... ces patterns à la suite ... que 4 en même temps"): HOME › KICKS K2's fifth (KK_ORD OFF REPLACE ADD
  KEYS ONLY CHAIN; kx2.kkb_rsv[0] bit 2, tag mask 0xF8: an older firmware reads REPLACE), public and editions: keys
  1-15 pressed join app.c `kk_chn` (KK_CN 4, RAM; again: out), playing a bar each in turn from the first's next 16th,
  round, replacing the pattern's kicks on every page: the render's `kick_rch` / `kick_rcn` / `kick_rcg` (restart) /
  `kick_rci` (the one playing), each step's rhythm from it (its 1/8T through kick_rtri from the main loop); draw_kkeys
  frames the chain's tiles with their place 1-4, the one playing lit blinking, its key blinking. Probe kkchain (keys x
  10 + the one playing); scenario kickkeys (kickkeys_chain.png).
- HOME › KICKS's scrolling waveform (19 Dec 2026, a TEST, FLEXOR: "sur l'onglet Kicks, je puisse avoir la waveform
  défilante ... un mode où ... en haut, la waveform statique devient la waveform défilante. Et ... un mode où j'ai juste
  la waveform défilante"; "le petit carré avec la séquence"): SYSTEM › DISPLAY's ALGORITHM KICKS VIEW TILES / TOP /
  SCROLL (app.c `kkv_view` / `kkv_put`, `KKV_NAME`: set2.ptest[6] bits 1-2 beside BRK SEQ's 16 in bit 0, PLV_TAG;
  untagged TILES; pl_v16 reads bit 0 alone; RESET SCREEN TILES), BRK SEQ's 16 / 32 moved to DISPLAY's SEL + ALGORITHM
  (main.c, before SEL + ALGORITHM's break). TOP: the scrolling wave (cdj.c `cdj_picture(st, w, top, ht)`, ht the
  picture's rows: 104 HOME's CDJ view as ever) in the strip's 44 rows, the tiles as ever; SCROLL: the wave 44..191 in
  three strips, the key playing (held, latched, the chain's) its tile (screen.c `hk_tile`, draw_kkeys' tile) at the
  bottom left and its rhythm's name (kr_name_s) boxed beside it. cdj.c `draw_kkscroll` (main.c's RG_BLOCKS on KICKS when
  kkv_view(); ui.cdj on then: redrawn every 33 ms), draw_wave returns at once there; the chain's bands screen.c
  `chain_bands` (both). Probe kkview; scenario kickscroll (kickscroll_top / _scroll / _tri / _tiles / _disp.png); plview
  turns SEL + ALGORITHM. Image 573,196 B (+612). The CUSTOM BLACK needed room (581,324 -> 581,500 B with it, 64 B under
  the slot; ORANGE 577,948 B): in the CUSTOM only, texts it can't show taken out (seq.c SEQ_LANE_NAME's drum lanes,
  NULL: main.c's page name reads "" then; DROP BANK's TRACKS line; draw_help's TRACKS column; RST_WHAT of DRUMS and
  TRACK) and RESET's DRUMS and TRACK parts passed over (track.c reset_pick). The public build's those unchanged.
- **Download links** (26 Nov 2026, FLEXOR: "j'apprécie quand tu me mets un lien de téléchargement directement ici pour
  les tests du firmware ou VST"): every reply that brings a TEST (or a release) gives its direct download link (the
  draft's asset: `gh api repos/FLEXOR-R/loaf-breaker/releases?per_page=1`, the VST's `vst-test` likewise) once its
  run has finished.
- **Ultracode runs restart on their own** (17 Dec 2026, FLEXOR: "Oui relance auto", after a run had waited a whole
  night for him behind the 5-hour usage limit): while a long Workflow run is in flight, the hourly scheduled task
  "Filet ultracode (relance auto)" (create_trigger into this session, cron hourly) reads `workflows/filet.json` in the
  session's folder (/root/.claude/projects/...: each run's id, script, args file, `open` / `done`): a run still going
  (no `workflows/<run>.json` yet) is left alone; one that ended with its result never handled (the limit or an error
  cut it, or the turn that would have read it) is resumed, Workflow({scriptPath, resumeFromRunId, args}) (its finished
  agents from the cache), or its result handled; none open, the task deletes itself. So: put a long run's context in
  its script rather than in args (else save its args as JSON beside the script); add each long run to filet.json as
  it starts (and create the task if there is none), mark it `done` once its result is handled; push verified work to
  dev as it lands (a container recycled while waiting loses what isn't pushed).
- **The VST** (24 Nov 2026, FLEXOR: "synchroniser la VST et loaf breaker pour la fm1 ... toujours d'abord s'occuper de la
  fm1, me demander si il faut publier, et ensuite faire les modifs et possiblement la publication de la vst"): this
  firmware also runs as FLEXOR's plugin, in his private repository FLEXOR-R/loaf-breaker-vst (this repository as its
  `firmware` submodule, run through fm1-base's host core, host/rfm1.c with PLAT_RFM1). The order, every time: the
  FM-1 first (dev, its TEST), then ask FLEXOR whether to publish; then the VST (its submodule moved to the firmware's
  commit, the VST's changes, its TEST), published only if he wants (its version is the firmware's). Keep the host
  build (`./build.sh --host`) working: the VST is built from it. LB_BIG (the VST only): SELECT never the tempo (HOME's tabs there,
  nothing elsewhere; the VST's header and lb_tempo have it, FLEXOR: "certaines commandes ... montent le BPM").
- The changelog, in French, is FLEXOR's Claude Doc (project 6f32699a-06f8-4eaa-a41a-6f03a8b20dc9, node 1fc2737b-3a82):
  after each release (not a TEST) add a row (everything since the last one) (version, date, what changed) above the top one and put the version in the intro's
  "LOAF BREAKER 0.9.x". Keep its first part current whenever it is relevant: the summary paragraph, "Les grandes
  étapes", and "Les modifs importantes" (where things are, what was removed or replaced, shortcuts, "À savoir").
- Identity (9 Nov 2026): its own, `FM-1_2623` (fm1.toml `id_prefix`; CHOPPAH's is FM-1_86), files `loaf-breaker*`
  (`name`: loaf-breaker.fwsc, app/build/host/loaf-breaker_host), `fmhub.json` LOAF BREAKER's (author FLEXOR). CHOPPAH
  stays credited (README, site credits, the card's text, fm1.toml). The hub checklist: docs/hub/SUBMIT.md.
- Menus (9 Nov 2026, 0.177): ENV is the song (TRACKS, PLAY, DROP, BUILD); RESET is GLO's sixth part (`RST_ON`, ENV's
  reset code in track.c); the knobs' functions are EDIT KICK › KNOBS only. SYSTEM › SETUP K3 MODE (`set.novice`): BEGINNER keeps
  the essentials, as FLEXOR chose them on a checklist (0.229; https://claude.ai/artifact/75VV4U2fH5iouT8789feZN, its
  store `choix/beginner`): the KICK three pages on OUT's part (`kick_easy`, `KEASY[]`, `keasy_pg`: KICK, SHAPE, MIX; the foot's tabs, the
  header's KICK SN HH CP with SELECT round them, 0.230), the
  drums PRESET / FX / LEVEL / DECAY, SEQ as EXPERT's but the break's two halves always on top (0.233), no step menu, no GROOVE in its lanes' round (0.231) and K4 LENGTH the kick's alone (16/32/64, a drum
  lane 16; BEGINNER turned on sets every drum 32 (0.9.32, FLEXOR; the kicks 16 in 0.246-0.9.31), `novice_lengths`; a new pattern's every drum 32 too, whatever the mode, `PAT_ALL32`), the FX chain two slots (`fx_nslots`, the others
  muted in `fx_apply`) and a short list (`FX_EASY`) then MAGIC EQ, MAGIC MBC; SONG whole since 0.9.22 (FLEXOR; `trk_knob_ok` always 1), `glo_knob_ok`, the
  held white keys (no knobs), the black keys' knobs as EXPERT's (0.232); blank knobs say EXPERT MODE (`easy_no`; the DST and SUB keys' restriction gone in 0.244); `KP_ADV` no
  longer reached. Gone in 0.229: the FX scenes, SEQ's BEAT presets, MB KICK and MB OTT. A new FM-1 asks its mode
  (tutor.c `TUT_ASK`, set.tut 0xFD; the simulator with LOAF_ASK=1), and so does RESET ALL, as a first start (0.236:
  after its screen, `ui` cleared and `app_ui_init`: the start screen, then the question). The host simulator starts EXPERT (scenarios, the
  manual's screens), the FM-1 and the web emulator BEGINNER. The manual opens with "Start in five minutes" (the hub card's `cheat` link).
- Screen and knobs (0.178): the screen's rows are remembered as hashes (`rows_send` in common.c): a full-width strip
  sends only its changed rows. Anything drawing on the screen other than through `cv_blit` must forget its rows
  (`rows_forget`; `lcd_fill` is wrapped). `changed()` applies once a pass (`apply_flush`); a kick-only or FX-only change
  uses `changed_kick()` / `changed_fx()`. Every encoder detent is its own step (0.9.83, FLEXOR: "tous les inputs des potards ne
  sont pas pris"): input()'s loop calls main.c `enc_one(k, ±1)` once a detent (the FM-1's counts are raw, no speed in
  them), so a handler using the turn's sign alone (the tabs, parts, lists) loses none that came in while a page drew;
  write new handlers for d = ±1 or linear in d. Scenario encfast. The KICK menu's and the drums' pictures (0.9.83, FLEXOR: "optimiser tout ça à
  tout prix"; callgrind: kick_rgb was 79 % of the KICK page's frames, ~17 M instructions a change) are worked out a
  slice at a time: dsp kick_pic_start / kick_pic_step, perc_pic_*, ui kv_poll / pw_poll each frame (KV_BUDGET_MS 3),
  into kv_rgb_n / kv_px_n / kv_wave_n (pool), copied over the picture shown when whole; one at a time, the next begun
  when the kick changed meanwhile; none while not shown (PRE EQ, SUB SPLIT: in frequency). On the host plat_ms stands
  still in a frame: a picture is whole in one, as before. Never put a whole render back in a frame. SYSTEM › MIDI K3 METER (EXPERT only, 0.213) shows CPU / IMG / FR on the device. CI's 30-minute
  random soak (`tools/soak.py`, seed = run number) at every release is off since 16 Nov 2026 (FLEXOR: "pas besoin des soak test, juste publie"; loaf.yml `if: false`).
- **Framing, every time** (15 Dec 2026, FLEXOR: "que tout soit bien cadré ... une erreur qui ne se reproduise pas ...
  que tu vérifies systématiquement ... ça fait partie de l'esthétique du firmware"): a text in a box is drawn with
  common.c `text_in(x, y, w, h, s, colour, big, left)` (the font by tier: big 2 FONT_B, then XS, then T, up to 2 px
  tighter a letter; centred on its own letters, `text_ink`, or 2 px in with left) or `text_fit(font, ...)` (the font
  given), never cv_text at a guessed offset. tools/layout_check.sh (CI, after the scenarios; ./build.sh --host first):
  the host's checker (common.c lc_*, LOAF_LAYOUT=file, LOAF_LAYOUT_CROPS=dir for crops) looks at every text of every
  scenario in the strip it goes out in: TOUCH (a side at 0 px from an edge), VCENTER (2 px or more off), HCENTER (3 px
  or more, not for text_in's left), CLIP; tests/layout_ok.txt the cases on purpose (labels over pictures: KIND
  @function, KIND "TEXT"), LC_LOOSE round a mark in a cell too small to frame (BRK SEQ's FX letters). Run it after any
  change to a page; fix what it prints, never add a box's text to layout_ok.txt. Shots for FLEXOR: look at them too.
- Names (10 Nov 2026, 0.191): what the code calls TERROR, TERROR 2, TERROR + the screen and the docs call DISTO,
  SCREAM, DISTO + (D+ TYPE: FOLD CLIP CRUSH RECT TUBE, 0.255 HALF SINE WRAP FUZZ, `KICK_T_TYPES`; FILTER MORPH PUNCH FEEDBACK GRIT SLEW STARVE were in 0.9.108 only, 2 Dec 2026, FLEXOR: "toujours aucune différence": at DISTO 16 % and D+ DRIVE -50 every type sounds alike, a new one must change the kick at the levels he plays (his kick 12) to be worth it; a kick saved on one reads as FOLD; D+ SCREECH ..); the black key DST. Keep newcomers' names on the screen; TERROR stays the
  genre (README's tagline: HARDCORE - GABBER - BREAKCORE - TERROR - SPEEDCORE, FLEXOR 11 Nov 2026) and a STYLE.
- Breaks (10 Nov 2026, 0.193; 0.9.43, FLEXOR: the bank always sorted by BPM, slowest first, by prep_breaks.py whatever breaks.txt's order, the same BPM in its order: a new FM-1 starts on the slowest; a saved one on the break it was left on, scenario brkorder): FLEXOR chose the bank on a listening page of all 70 breaks as the FM-1 holds them
  (https://claude.ai/artifact/MCakoDjuGTXjMLFiobM1k3; the choice in its store, `tri/choix`): 9 breaks, NUSKOOL first (FLEXOR's order; LO-FI out in 0.200 for room; AMEN15 174 out in 0.9.30, FLEXOR, for the drums' 64 steps: 8 breaks, 298 KB). 0.9.34 (14 Nov 2026, FLEXOR's Break Lab https://claude.ai/artifact/RqYzxYRDr9nMWw98PXnesW, store `lab/choix`: names, order, the ones out): AMEN20 164, AMEN19 172, UPDOWN 165, DETEST 175, LOUDER 175, SATAN 200, PANTHER 170, SHUFFLE 190 (0.9.38; OBEDIENC165 in 0.9.37, now the library's, `-=`), FOCUZ 175 and TIMES 175 (0.9.43, FLEXOR's Break Lab 2 https://claude.ai/artifact/PgZpqM7PwiTPx4qCi6AsPD, store `lab2/choix`: the library's 98 as the FM-1 holds them, the flash left worked out live; AKIRA 190 out in 0.9.40, THINK 114 out in 0.9.43, both the library's: ten; 0.9.50, FLEXOR: DETEST 175 out, TIMES 175 out for Dolphin's BANGPHS 155, the slowest so a new FM-1's first: nine, 548-552 KB image; 0.9.67, FLEXOR: SHUFFLE 190 out (the library's) for DJ Hidden's NIGHT 175: 272.6 KB, image 567,356 B), his seven of `breaks/flexor/` on an even grid (`*=`) louder than the others: every break of `breaks/flexor/` at -12 LUFS (0.9.42, FLEXOR "tout mieux égaliser": the level as heard, BS.1770 K-weighted and gated, prep_breaks.py `loudness_db` and the page's `loudnessDb` alike; -12 dBFS RMS before, up to 5 dB apart heard; prep_breaks.py `FOLDER_LOUD`, FLEXOR: his DJ library, mastered alike; a line's `@X` overrides; `@0` in 0.9.35, their files' level, too loud; tests/lib_same.sh holds the site's library to the firmware's); THEWORM, NUSKOOL, JUNGLE, APACHE out; 282.3 KB. `breaks/flexor/` (14 Nov 2026): FLEXOR's own breaks, sampled from artists' records (not royalty free), sliced on an even grid (breaks.txt `*=` / `-=`, FLEXOR: EVEN GRID); his first three were in a TEST, then taken out for him to make them again; his choosing page https://claude.ai/artifact/JqvNy6DuTPBk6WBZVDZHww (store `choix/breaks`; he wants more options on it). The bank is not final (FLEXOR, 14 Nov 2026): PANTHER, AKIRA and others will go as he samples more; the aim is the best set later (keep the out ones in the library, `-=`). Every break added to `breaks/flexor/` (in the firmware or the library): a row in breaks/flexor/README.md's table (`Artist, "Track" (kind)`: the site library's full name, 0.9.40, FLEXOR; break_lib.py `titles`, index.json `title`; the FM-1 keeps the short name), its artist named in `fmhub.json`'s `sounds` line too, at most 300 characters (FLEXOR, 14 Nov 2026; docs/hub/SUBMIT.md).
- KICK KEYS, HOME › KICKS (18 Dec 2026, a TEST, issue #10, a player (slcr303): "make the kick page like the home page
  but ... the kicks play when a key is held down"; FLEXOR: "avec K2 ... quand on est sur Kick dans Home, activer ou non
  la fonction pour remplacer le séquenceur"; first on the KICK menu (test34), then here): HOME's ninth and last tab
  KICKS (main.c HOME_N 9, home_pos 8 = PG_HOME with `ui.hkick`; BEGINNER too since 18 Dec 2026 (FLEXOR: "accessible et assez facile": HOME PERFORM GENERATOR BRK SEQ KICKS, main.c home_next, HB[4]; scenario beginnertour bt_kicks.png); HOME + SELECT one left from PERFORM; EXPERT on the FM-1 page 1 PERFORM KICKS SPLIT GEN BRK SEQ),
  screen.c `draw_kkeys` (the slices' tiles, each key's rhythm in dots, a row a beat: four 16ths, key 4's triplets three, layout_ok as draw_blocks). K2 KICK KEYS (app.c
  `kk_mode`: OFF the keys the slices, REPLACE, KEYS ONLY, ADD; saved since 18 Dec 2026 (FLEXOR: "par défaut kick keys
  soit sur replace, ou sur le paramètre sauvegardé"): kx2.kkb_rsv[0] KKM_TAG 0xC0 | it, untagged REPLACE, `kk_mode_of`,
  probe kkmode, scenario kickbank; turned in `KK_ORD`'s order OFF REPLACE ADD
  KEYS ONLY, FLEXOR); K1 K3 K4 HOME's.
  Key 16 (18 Dec 2026, FLEXOR: "la touche 16 ... toujours une touche pour jouer le kick ... pas une séquence ... quand
  je reste appuyé dessus ... un menu contextuel ... le fameux on grid"): never a rhythm; through the render (app.c
  `k16_n`, the presses; `k16_seen`, FREE or stopped first in the block, else on the step its TIMING's grid gives, a kick
  there already that one), held (main.c `k16_down`) K1 TIMING FREE 1/16 1/8 BEAT (`k16_q`), K2 REPEAT OFF 1/4 1/8 1/16
  (`k16_rep`, held and playing, added after its first), K4 PITCH -12..12 (`k16_pf`), K3 the page's; main.c `k16_cfg` /
  `k16_pitch` / `k16_turn` / `k16_value` / `k16_push`; saved in kx2.rsv[29..31] (`K16_RSV`, K16_TAG 0xB6, [30] TIMING |
  REPEAT << 2, [31] PITCH + 12; SEL WHITE's old bytes: selk_clear clears rsv[0..28] now). REC playing: midi_drum as
  ever. Probes k16 k16dn; scenario kickkeys (kickkeys_k16.png). Playing, keys 1-15 held: the
  kicks in a rhythm (app.c `KR_MASK` / `KR_NAME`: 1 4/4, 2 1/8, 3 1/16, 4 1/8T, 5 HALF, 6 1 7, 7 1 7 11, 8 1 3 7 11,
  9 1 7 11 15, 10 1 11, 11 1 4 7 10 13, 12 1 4 7 9 12 15, 13 OFFBEAT, 14 1 2 5 9 13, 15 4/4 + FILL), from the next 16th,
  the last pressed; key 16 kick_hit at once (stopped, every key). The render: `kick_rhy` a bit a 16th, `kick_rtri`
  TRI's roll, `kick_rmode` (0 replace, 1 the pattern's kicks out (KEYS ONLY, on the tab), 2 added); X2 / X4 not on a
  rhythm, a KICK ROLL wins. KIL quiets the pattern's kicks, never the keys' (18 Dec 2026, FLEXOR: "même si le kick est
  tué ... cette page bypass ce truc-là"): the render's `kkm` a bit a kick of ka[] the keys put (a rhythm, ADD's and the
  pattern's kick on the key's step, key 16 and its REPEAT), kept by KIL's filter; KICK KEYS' 1/8T (kick_rtri) too. main.c `kr_key`, `kick_keys_poll`. Scenario kickkeys (hometabs, chaos
  recounted). K1 LATCH (18 Dec 2026, FLEXOR: "une fonction pour latcher sur les touches blanches"; GATE stays PERFORM's):
  app.c `kk_lat` (RAM only) OFF / ON, `kr_lat` the latched key: a press latches it (main.c's key loop), the same key
  again unlatches, held keys play nothing more; the rhythm on every page (kick_keys_poll: kick_rmode while kr_lat);
  STOP, K2 OFF, LATCH OFF end it; draw_kkeys frames the latched tile. Scenario kickkeys (kickkeys_latch.png).
  The white keys' LEDs (18 Dec 2026, FLEXOR: "en replace ... la première est allumée, la deuxième est éteinte ... pour
  avoir un repère ... sur le keys only ... la touche latchée qui reste allumée"): main.c leds() on kick_keys_page():
  REPLACE keys 1 3 .. 15 lit (`kk_ref`) and 2 4 .. 16 off, no glow (`kk_off`; FLEXOR, the same day: "moins allumer
  ... plus allumer les autres ... un effet 1-2, 1-2"), the key playing (kr_key, else kr_lat) blinking there (125 ms),
  lit in KEYS ONLY and ADD (`kk_act`); probes kkref kkact kkoff.
  HOME's two pages by HOME twice: a TEST of 18 Dec 2026, replaced the same day by the page buttons' pages (below).
  The CUSTOMs (19 Dec 2026, FLEXOR: "pour changer le BPM, ce soit SEL + Select ... la molette select ... dans Home ...
  naviguer dans les différents onglets ... aller dans Perform et dans Kicks à droite et à gauche"; "mets Replace et R
  KILL ... R kill sera affecté par le kill ... à part sur le play qui est sur la 16e touche blanche"): LB_CUSTOM only
  (every edition), SELECT on every HOME tab HOME's tabs as HOME held + SELECT (main.c, before LFO + K; BRK SEQ's bar
  then by ALGORITHM), the tempo SEL + SELECT; K2's R KILL after REPLACE (app.c `kk_rkil`, `KK_ORD6`, code 5: kk_mode
  and the public firmware read it as REPLACE), kick_rmode 3: the held or latched key's rhythm as REPLACE's but no kkm
  bit, so KIL quiets it (its 1/8T too), and it plays as KIL is let go; key 16 and its REPEAT through KIL as ever.
  Scenario custom.txt (custom_rkill.png). The public build byte for byte the same.
  Keys 1-15's own sequences, if built (18 Dec 2026, FLEXOR: "les séquences interchangeables des 15 white keys plus de
  la white key qui sert au play, ça on le mettra dans le mode expert"): EXPERT only; KICKS itself BEGINNER too.
  Image 561,404 B (+2,164 B). FLEXOR's mock-up page: https://claude.ai/artifact/8btW4XXJXNLGerpYw2eQAK
  (store `choix/kickkeys`: where, look, source, rec, knobs, rhythms, note; not chosen yet). FLEXOR to say: keep, the
  look, the rhythms, saved or not, the VST.
- **SEQ › KICK KEYS**, SEQ's page 2 (18 Dec 2026, a TEST, FLEXOR: "un onglet pour créer les patterns des kick white
  keys, ça sera la deuxième page d'onglets de SEQ ... les patterns des 15 white keys + le play kick et choisir parmis 4
  banques modifiables + celle de base"; EXPERT only, SEQ again in BEGINNER HOME): common.c `SV_KK` 4 (ui.seqv; seq.c
  pat_tab_pos 10, pb_list(PB_SEQ) 0..4 / 10, pb_last {0, 10}), `ui.kk_edit` the key 0..15. app.c `kk_bank_t` {m[15] a bit
  a 16th, tri a bit a key (1/8T, TRI's roll), k16[2] key 16's [30] / [31] bytes}, appended to kx2_t: kkb_tag (KKB_TAG
  0xA5), kkb_sel (0 BASE, 1..4 BANK n: the one HOME › KICKS plays and the one edited), kkb[4]; `kkb_fix` (untagged: the
  four made from BASE, sel BASE), `kkb_base`, `kkb_sel`, `kr_tri` / `kr_mask` (every reader of a key's rhythm: the
  render's kick_rhy / kick_rtri from kick_keys_poll, draw_kkeys, the names `kr_name`); key 16's TIMING / REPEAT / PITCH
  the bank's k16 (main.c k16_cfg / k16_pitch / k16_turn; BASE kx2.rsv[K16_RSV..] as before). seq.c `kk_*`: ALGORITHM and
  SELECT the key (`kk_key_turn`, main.c's SELECT on SV_KK before the paged branch), the white keys its steps
  (`kk_step`), K1 BANK, K2 GRID, K3 SHIFT (round), K4 RESET (five detents within 2 s: right as BASE, left none;
  `kk_rn` / `kk_rt`), key 16 K2-K4 its three; BASE read only (BASE: BUILT IN / K1: A BANK TO EDIT); `sv_kk_picture`
  (the key's steps large, kk_tile's sixteen keys). SEL + ARP main.c `kk_clip` (`clip_kkb`: copy, paste on another bank;
  BASE pastes kkb_base). WHAT'S NEW NEWS_V 3 (its SEQ row). Probes kksel kkedit kkm kktri; scenario kickbank (SAVE,
  reboot), homepages. Image 571,768 B, SRAM free 4,108 B.
- **The page buttons' two pages** (18 Dec 2026, FLEXOR: "quand je reclique dessus, ça va pas m'envoyer sur Home, ça va
  m'envoyer sur le deuxième onglet ... la deuxième page du séquenceur, ce sera la page avec split plus, chaos ... pour
  les gens qui utilisaient déjà le firmware avant, comment faire pour qu'ils comprennent"; "Construis les pages"):
  EXPERT, SEQ / ENV / LFO / GLO / ARP pressed again on their domain open its other page, on the tab it was left on
  (main.c `pb_*`: PB_HOME .. PB_ARP, `pb_dom`, `pb_tab` (SEQ's codes: pat_tab_pos 0..4, 10 + home_pos), `pb_side`,
  `pb_list`, `pb_go`, `pb_note` each frame into `pb_last`, `pb_flip`, `pb_open` from another domain, page 1); SELECT the
  page's own tabs (`pb_turn`); tabs drawn by page (`pb_tabs`, `tabs_r` 222) with `pb_mark` 1/2 or 2/2 at the right.
  The mark a white box, black letters, PB_MX 216 to the right (FLEXOR, the same day: "on ne voit pas bien le 1/2 ou 2/2"). HOME (the same day, FLEXOR: "dans home en mode expert, laisser le split, Gen et le BRK SEQ après perform et Kick, et
  ensuite avec un double clic avoir derrière Split+, Chaos+, et SHRED"; GEN .. BRK SEQ were SEQ's page 2 in test88
  only): PERFORM KICKS SPLIT GEN BRK SEQ DISPLAY / SPL+ CHAOS CHS+ SHRED (PB_HOME, pb_list's HO[] codes 0 8 2 1 7 9 / 3 4
  5 6, `home_pg` the second page), HOME alone or HOME held + SELECT the page's next tab (pb_turn), HOME held `HM_HOLD_MS`
  400 the other page (the same day, FLEXOR: "double-cliquer et aller sur la page d'après sans faire exprès, ça se fait
  très facilement ... rester appuyé sur Home pour aller sur la deuxième page"; a double click in test88 only; main.c's
  CDJ block, cdj_skip: not after HOME + SELECT / PLAY; from another page PERFORM, held on page 2; the view HOME held
  flipped is DISPLAY's K1 there, BEGINNER and the host's home_flat as before), DISPLAY code 9: PG_HSET with `ui.hdisp`
  (home_go; global_part clears it; `home_here`; the LIVE domain, the HOME light, SELECT the tempo, GLO SYSTEM's MIDI),
  SELECT the tempo, BRK SEQ's the bar; the LIVE domain, the HOME light. SEQ P1+BP1 BAR LANE FULL STEP
  GROOVE / KICK KEYS (below); ENV DROP BUILD BUILD BRK DROP BANK / TRACKS PLAY
  CHAIN BRK CHAIN (opens on page 1; CUSTOM's page 2 CHAIN BRK CHAIN); LFO 0-3 / 4-6; GLO MIDI SETUP LIGHTS RESET /
  DISPLAY SCREEN FX SCREEN SET (GLO still confirms RESET); ARP 0 1 2 7 8 / 3 4 5 6 (CUSTOM: ASSIGN HOME K4). FX again
  HOME, EDIT as before. `pb_split` (not BEGINNER, the TUTORIAL, the VST) draws by page; `pb_paged` (and not the host's
  `home_flat`) changes the buttons and SELECT: the scenarios keep the one round, `home_pages 1` the FM-1's way. WHAT'S
  NEW (main.c `news_up` / `news_draw` / `news_done`): once in EXPERT after the update, set2.news (appended, NEWS_V 2 since HOME's two pages; a
  first start's mode question sets it, tutor.c ask_pick), any press lets it go (written at once stopped: klab_save).
  Probes pbs (domain x 10 + page), news; scenario homepages. The manual's §3 "What moved". The Studio follows the FM-1
  by its page buttons and SELECT: a tab on the other page may not be reached from it yet (to check). Image 566,712 B.
- BUCK 120 (17 Dec 2026, FLEXOR: "les kicks de la track Pass The Buck de The Outside Agency sont bien à 240, mais les
  rythmes ... plutôt du 120 BPM ... qu'il garde son identité"): the library's flexor/the_outside_agency_pass_the_buck.wav,
  BUCK 240 until then (2 bars at 240), is BUCK 120, the same file as one bar at 120 (breaks.txt `120 1 1`): played
  at its own tempo under BREAK TIME HALF at 230-240. Its id and file unchanged; a player's FM-1 sent it before keeps
  the old name until it is sent again.
- CHOPPAH's breaks followed (24 Nov 2026, FLEXOR: "les breaks mis à jour par profikid dans CHOPPAH doivent être à jour
  sur LOAF BREAKER"; "tous les breaks ... ON GRID et pas ON HIT"): CHOPPAH 1.5.3's AMEN (bars 3+4 of the record, cut at
  the drummer's own tempo, 144.72 BPM: prep_breaks.py `pick_bars` / `downbeat`, BARS "3+4" in breaks.txt; break_lib.py
  reads it) in the library as AMEN 145, on an even grid (CHOPPAH's are on the hits: `played_slices` not taken); THINK
  114 at 22 kHz again (16 kHz: never). Every line of breaks.txt `*=` / `-=`: the firmware's, the site's library and the
  VST's bank all on the grid.
- Bank and strip (20 Nov 2026, 0.9.70, FLEXOR's Break Lab 3, https://claude.ai/artifact/XTFcM7rNcos7EK8c2hDHQw, store `lab3/choix`; supersedes the bank above): 8 breaks, by BPM: AMEN10 135 (a new FM-1's first), AMEN05 158, AMEN20 164, UPDOWN 165, AMEN06 169, AMEN19 172, AMEN13 173, FOCUZ 175 (LOUDER, SATAN, PANTHER, BANGPHS, NIGHT to the library; 0.9.93, FLEXOR: AMEN06 169 to the library too, for the REC layer's room; then his Break Lab 4, https://claude.ai/artifact/4Bd5DR4RP3YbkUxENmBpCg, store `lab4/choix`: AMEN10 135, AMEN20 164, UPDOWN 165, AMEN19 172, FOCUZ 175, DETEST 175, AMEN14 175, SATAN 200, AMEN05 and AMEN13 to the library, image 573,380 B, ~8 KB left; 0.9.95, FLEXOR: "enlève le break satan 200 pour gagner de la place": SATAN 200 to the library, seven, bank 220.9 KB; 30 Nov 2026, FLEXOR, for POLY: AMEN20 164 to the library, six; 8 Dec 2026, FLEXOR: "enlève detest", DETEST 175 to the library for room, five: AMEN10 135, UPDOWN 165, AMEN19 172, FOCUZ 175, AMEN14 175, bank 159.7 KB, image 551,116 B, ~30 KB left); every break of breaks.txt on an even grid (`*=` / `-=`, FLEXOR: "absolument tous") and at -12 LUFS (prep_breaks.py / break_lib.py default, -16 before; the BREAKS page's level and EVEN GRID defaults too); never 16 kHz (FLEXOR: "terriblement naze"). Image 550,628 B. The strip over the master's wave (screen.c draw_wave): SYSTEM › DISPLAY's PRESETS, RGB (the start), 3 BAND, BLUE, SERATO, GREY (as before), common.c `strip_style` in set.bta_codec (0xC0 | it, untagged RGB; RESET SCREEN), coloured from app.c `wave_b` (pool: each column's level as heard^0.8 and its three bands, wave_build) over the beats' grid; WAVE TYPE (set.wstyle) RGB, SERATO, 3 BAND, BLUE (`WS_*`, common.c `wave_col`: the CDJ view, the kick's and the drums' pictures, the strip; the Studio's editor.js `colOf` / drawRGB alike). Scenario strip.
- The breaks' order (1 Dec 2026, FLEXOR: "un système d'ordre afin de pouvoir les mettre et les ranger comme on le
  souhaite ... glisser, déposer ... afin de mieux régler l'enchaînement des breaks souhaités dans le live"): set2.bord_tag
  (BORD_TAG 0xB0) / bord_n / bord[24][12] the names in the player's order (names: a break sent again keeps its place);
  app.c `bord_list` (the names first, the first break of each name not yet placed; the rest in the FM-1's own order),
  `bord_step` (ALGORITHM's break_turn, DROP's DBRK_NEXT, SPLIT's B and split_b_of's default); none set or more than
  BORD_N 24 breaks (the VST's bank): the FM-1's own order. SysEx (zone 0) 0E ORDER read {1, n, set.brk, custom, the order,
  the names}, 0F ORDER written {n, the numbers} (n 0: as built; stopped only; klab_save at once): 7-13 are the Studio's.
  The site's BREAKS page: card 1's "The order on ALGORITHM", tiles dragged with pointer events (flip: the others slide
  aside), ‹ › for the keyboard, SAVE THE ORDER / BY TEMPO / AS BUILT. A real drag and drop since 2 Dec 2026 (FLEXOR: "vraiment avoir un
  effet drag & drop"): the tile taken follows the pointer (position fixed, the window's pointer events), a dashed place
  shows where it lands, the nearest tile's middle decides, the page scrolls at its edges; the tiles follow the list at
  once (`syncOrder` from renderMine, FLEXOR: "sans que j'ai à refresh"): a break added shows dashed, NOT SENT YET, and
  lands where it was dragged at the send (`keepOrder`, by name), one taken off the list struck through until then. Tests break_order.sh (firmware), order_page.sh
  (the page, an FM-1 stand-in in Chromium). RESET ALL clears it. The breaks built in as the FM-1 holds them (14 Dec 2026,
  FLEXOR, a CUSTOM on it: "les breaks ne correspondent pas"): once read, breaks.html `fwBuilt` takes ORDER's names before
  the player's as the built-in ones (the library's IN THE FIRMWARE marks, its "+ Add", "Built in", NB), not index.json's
  `built`; `builtWhere` says so when they differ from the site's. order_page.sh checks it (a small library of its own).
- Patterns (10 Nov 2026, 0.197): 64, four groups of 16 (`NGRP`, `NPAT_ALL`); the group in RAM is pats.p/kn/hits and
  steps.b (`set.pgrp`; `set.pattern` its slot; `pat_cur()` 0..63; `pat_go()` brings one in). Each group has its own
  objects (OBJ_PG0/KG0/SG0 + g; NG0's first is KICK 11-20 since 0.9.2, the others unused); SAVE (`store_all`) writes 11 (with OBJ_KLAB, OBJ_KMEM2, OBJ_KFXM, OBJ_DX, OBJ_KX2 since 0.9.45). Every drum 16, 32 or 64 steps (0.9.30, FLEXOR): the snare's, hat's, clap's bars 3-4 of all four groups in `dx` (OBJ_DX = OBJ_NG0 + 2, read through `dx_of`; `dx_tp` for a drop's pattern from another group), 64 = PAT_LEN bits 5-7 (`LEN64`), SEQ lanes S3 S4 H3 H4 C3 C4; their steps 33-64 share 1-32's stepb. Leaving a group with unsaved changes while playing is
  refused ("SAVE OR STOP", FLEXOR's choice: never a cut in the sound). Track items, `drop_after`, `ui.drop_pat` and
  `pat_next` are 0..63 (or 1..64); `drop_to` stays a slot (0xFF: another group's, read in at the drop).
- MELODY and KEYS (0.198-0.208) removed in 0.209 (FLEXOR: "kicks and drums only"): perc.c's PV_STAB is an empty place
  (perc_t's layout in the saves), DR_STAB gone (NDRUMS 4; `NDRUMS_SAVED` 5 for pats.hits), OBJ_NG0 + g no longer
  saved or read (SAVE wrote 7 objects; 8 since 0.9.2, OBJ_NG0 holding KICK 11-20), settings' pstab/smem/sslot/mel_vol/mel_ver unused, st[k][2] bits 3-7 unused.
  Don't bring a melody back without FLEXOR asking.
- Domains (10 Nov 2026, 0.201; 0.200 is the layout before, FLEXOR may want it back): the header and the tabs name the
  domain (`DOM[]`, `dom_name()` in main.c): LIVE, SOUNDS, PATTERN, SONG, MIX, EFFECTS, SYSTEM. SOUNDS' sources: KICK,
  DRUMS (einst 1-3), BREAK (PG_GLOBAL `GP_BREAK`, GLO's old PITCH code, K4 LEVEL); SEL + EDIT the
  next; EDIT again: the KICK's sections only (0.227, FLEXOR: the 0.226 round to the drums taken back), a drum's the next drum. PATTERN's GROOVE is PG_GLOBAL `GP_FILL` (SWING alone since 0.244: FILL gone), reached from SEQ's ALGORITHM and SEL + ARP;
  ARP itself is the OVERLAY page again (0.244, FLEXOR: ovl.c, PG_OVL; its 16 effects since 0.9.55, FLEXOR: DIVE RISE RADIO CRUSH LO-FI DIST RING CHOP GATE DUCK PAN BOOM JET, then KICK X2 X4 TRI (OV_KX2..: the render's `kick_ovl`, as the black keys; no sound in dsp/ovl.c), WAH WOBBLE REESE gone; an older save remapped by app.c `ovl_order_fix` (bk[23] ARPR_TAG 0x7D, 0x7C the order before); 0.9.27: its effect touched last is the ARP key's, `ovl_last` = set.ovl_pad & 15, and its keys of the effects on lit);
  LEDs light EDIT / SEQ for those two. EXPERT's SEQ (0.234): BREAK above the first lane (`ui.seq_brk`, `SEQ_BRK`), K4
  the break's rows shown (`brk_view()`, settings' `brkv`: the old mel_ver byte, tagged 0xB0, since settings_t is at
  3840 bytes: no field can be appended any more without a new magic or freeing one; `rsv2`'s 8 bytes hold the ARP keys since 0.9.45). SYSTEM's parts `GLO_ORD` (MIDI, SETUP, SETTINGS, EFFECTS, FX SET, LIGHTS, RESET; their tabs narrower, `tab_glo`, so the seven fit); RESET ALL is
  RESET's last item, EVERYTHING. RESET (0.239, FLEXOR): K4 picks, K2 five clicks, then GLO within 5 s (`ui.rst_ask`,
  `rst_confirm`); ALGORITHM (and SELECT, 0.9.2) there goes to SYSTEM's parts. MIX's second part is SENDS (FX, DRUMS, K3 DUCKS since 0.9.64 (FLEXOR: BREAK / PERC / BOTH, `set.duck_what` 0 / 2 / 1, DYNAMICS' K4 and the knob function DUCK's K4 the same; PERC the drums alone, the break untouched); nothing in 0.9.51-0.9.63 (VINYL BREAK's THRU there in a 0.9.54 TEST: FLEXOR took it back; VINYL's THRU stays its K1 held) (0.9.29-0.9.50 the ARP's THRU for all; now each ARP effect its own, the OVERLAY page's K2: app.c `arp_route` / `arp_route_set`, bk[19..22] two bits an effect, bk[23] ARPR_TAG, untagged the old ovl_pad bits 6-7 for all; the render's `ovl_process(..., mask)` three passes: the break's, the kick's, the whole mix's),  K4 ROLL, the three rolls' THRU BREAK KICK BOTH, `roll_thru_turn`, set.pads.rsv[0], 0.9.40, FLEXOR: the rolls' K2 is HOME's break filter, to roll and filter at once; LEVELS' K4 too until 0.9.30. Its BREAK / KICK route the kick around the chain: the limiter then after it joins, `brk_fx_late_limit` + `brk_fx_add_dry`, 0.9.31, FLEXOR: it sounded fatter, unlimited).
- Tab names (18 Nov 2026, 0.9.68, FLEXOR, on https://claude.ai/artifact/PDp6N5gHaMuANxmqZaihad, store `choix/menus`; "on touche pas au menu des kicks": the KICK menu's names stay): what these notes (and the code) call OVERLAY, SEQ's SETTINGS, SONG's BREAK and DROPS, MIX's SENDS and DYN, SYSTEM's SETTINGS (GLO_HSET), EFFECTS and FX SET, a drum's MORE, the screen and the docs call ARP, GROOVE, BUILD BRK, DROP BANK, ROUTING, DYNAMICS, DISPLAY, SCREEN FX, SCREEN SET, SPACE (main.c DOM, GPART, tab_glo (pad 1 now, the seven fit), draw_tabs (SONG's tabs pad 3 gap 2 since 0.9.69, DROP BANK in full), page_say (ARP's first tab: EFFECTS in the header, 0.9.69); track.c TPART; perc.c PPAGE_NAME). FLEXOR wants other pages' tabs reorganized later; the FILTERS page (MIX: break and drum filter kinds, resonance, KICK SWITCH) stored on that page, not confirmed yet.
- Knob presets (10 Nov 2026, 0.203): STYLE's PRESETS goes on past the eight styles to PRESET 1-4 (track.c, `KPRESETS`):
  `steps.kpre[4][9]` (appended to steps_t: four codes, four values 0..200, stored), the same for every kick; an empty
  one gives back `kcust` (the knobs before PRESETS turned); SAVE on STYLE with one picked stores them (`kpre_store`).
- Knob style FLEXOR (16 Nov 2026, 0.9.62, FLEXOR): ASSIGN's ninth, last before PRESET 1-4 (track.c KSTYLE, KSTYLES 9): DRIVE, D+ TYPE, SUB DRIVE, DISTO; SUB DRIVE a knob function of its own (SK 21, code 22: the SUB layer's DRIVE gain `fa`; 0.9.66, FLEXOR: the gain alone, never the switch: SDR turns it on and off). On KNOBS and ASSIGN PRESETS the knobs' presets (styles, PRESET 1-4), on K1-K4 SET the knob's function, SEL + PRESETS the kick there (0.9.66, FLEXOR).
- KICK LAB (10 Nov 2026, 0.204): the KICK menu's sixth section LAB (TAIL, TAIL +, STACK, TOOLS; kick.c klab_*),
  `kick_lab_t` (kick.h) per kick in its own object `klab` (OBJ_KLAB 0xB6000: cur + mem[10], swapped with the kick in
  kick_mem_go, copied with COPY K n, off with a built-in PRESET / RESET); engine `kick_set_lab`, `kick_set_stack`
  (a second kick voice, kv2, until STACK's hand-over), `kick_set_solo`. All 0 renders bit for bit as 0.203: keep it so.
  The tabs drop the "KICK" label on the KICK menu (six sections).
- END (19 Nov 2026, 0.9.70, FLEXOR: "1000 ms ne suffit pas"): KICK › TAIL K4, kick_lab_t.end 1..49 40 .. 1000 ms by 20 (as saved before), 50..KICK_END_MAX (89) on to 3 s by 50 (kick.c kick_lab_ms KLM_END); scenario kickend.
- The app (21 Nov 2026, 0.9.71, FLEXOR: "une application pour Android"; his choices: the site installable (a PWA, not a native app), all of it, Live first): app/site/app.html (site app/, the start page; its Update tile the installer, install/, 0.9.74, FLEXOR: "pas possible de mettre a jour le firmware"), app/site/live.html (site live/: fm1-base's mirror decoder copied, its remote cmd 0x54 for every button, key, knob, MASTER; DROP = SEL + ENV; nothing in the firmware: mirror = true already), app/site/manifest.webmanifest and sw.js (the site's root; network first; never firmware/ or breaks/lib/), img/app-192.png, app-512.png (tools/make_site_logo.py); tools/site_style.py `page_of`, `pwa` (every page: the manifest, theme-color, the worker) and the nav's Live, App. Over USB only (Chrome Android's Web MIDI), never Bluetooth. Test tests/live_page.sh (tests/live_page.mjs: Chromium at a phone's size against `loaf-breaker_host --serve`; skipped without Playwright).
- The site's VST page (24 Nov 2026, FLEXOR: "faire un onglet VST sur le site, et mettre en avant le côté VST"):
  app/site/vst.html at vst/ (site_style.py page_of, its pictures app/site/vst_img/ copied there), first in the nav
  (`header`, `restyle`), and the front page's first link. Its Download points at the VST's releases (FLEXOR-R/loaf-
  breaker-vst). Its pictures in the VST's base colours, skin LOAF LORD (26 Nov 2026, FLEXOR), the sequencer its
  link preview (vst.html's og:image / twitter:image). Public docs checked against these notes the same day (README, landing, MANUAL, QUICKSTART, controlmap,
  breaks/ READMEs, SUBMIT, fmhub.json): keep them in step when a control moves.
- The split (21 Nov 2026, 0.9.71, FLEXOR, from CHOPPAH 1.5 / 1.5.1, with profikid's go-ahead (taken out a few hours, the branch `split`, until he agreed); his choices: HOME's third tab, EXPERT only, the white keys the split's own): PG_SPLIT (common.c, after PG_HSET; `HOME_PG`), global.c `split_value` / `split_turn` / `draw_split`, main.c `split_key` (a white key latched its half: brk_half) and `break_turn` (ALGORITHM: B with bar 2 latched) until 0.9.73 (FLEXOR: "je reste bloqué sur un seul loop", "aucun verrouillage": both gone, the loop always A + B, ALGORITHM A's break, B K2's; brk.c's half kept, never set); brk.c CHOPPAH's two key lanes (`kl[]`, `lv`, `lane_for`, `fold`, `half_on`; LOAF's DECAY and BREAK TIME's `bsl` kept), brk_break_t.split; app.c `split_on`, `split_b_of`, `bar_decode` (gone 17 Dec 2026: split_head / split_tail since the gapless split), `split_slices`, `split_load` (A's bar, B's repitched, both in pcm_a), each break A its own split since 0.9.72 (FLEXOR: "chaque break a un split indépendant en mémoire", OFF by hand only): `kx2.sp[24]` (SP_TAG2 0x5C, in the KITS' old bytes; bit 7 on, bits 0-4 B + 1, bits 5-6 the bars; `sp_get` / `sp_put` / `split_on_of` / `split_bars_of`; 0.9.71's one split, SP_TAG 0x5B and split / split_b / split_bars, read once into the break it was saved on) and its own keys `kx2.wks[24][16]` (appended; `wk_row`, rows 25..48; wk's row 24 unused since); a break change clears the latched half (break_ask); screen.c `hdr_brk_name` "A+B"; probes split split_at half half_ask layer split_b; engine test test_split; scenario split. RAM 97,900 of 98,304 after it; then (0.9.71, FLEXOR: "comment libérer de la ram", his choice) the dub line 0.55 s (CH_DUB_LEN 24256: 3/8 down to 123 BPM, 0.70 s before), the drums' room (perc.c rm_c / rm_a, brk_math.h `BRK_POOL`) and the kicks' FX sections (`kfxm`) in the pool: RAM 88,012 of 98,304, pool 336,724 of 344,064.
- CHAOS (24 Nov 2026, 0.9.75, FLEXOR: "un mathcore lite ... pour rajouter du chaos", the break, not the drums): HOME's last tab (PG_CHAOS, after SPLIT; BEGINNER too; HOME passes over it while the TUTORIAL runs: `tut_on`), global.c `chaos_value` / `chaos_turn` / `draw_chaos`; brk.c `brk_auto_roles` (CHOPPAH's MATHCORE Slice Map, `mc_auto_roles`, MPL: credited) into brk_break_t.roles at every break_load (the split's too), `brk_chaos` (packed: amount, MATH N, rolls, seed) applied in on_step after the generator: `ch_swap` (another slice of the same role), reverse from 50, ratchet ×3 snares / ×2 hats, MATH's q (each bar's first N 16ths), seeded by the loop step (`ch_hash`: the same chaos every loop); kx2.ch_tag / chaos[4] (CH_TAG 0xC4, in rsv4), `chaos_push`; RESET ALL off. Probes chaos cmath crolls cseed rkick rsnare rhat; test_chaos; scenario chaos. Image 555,440 B, RAM 90,172.
- CHS (24 Nov 2026, 0.9.76, FLEXOR: "une nouvelle assignation de touche noire avec un on / off pour le chaos"): `BKF_CHS`, last in BKF_* (a press: HOME › CHAOS off, its settings kept, then on; on with nothing set, CHAOS 40; lit while CHAOS is heard), CUSTOM / SEL BLACK / REC only; kx2.ch_sw (CH_SW 0xE0 | 1 off, rsv4's first byte; anything else on), app.c `chaos_off` in chaos_push; a CHAOS knob turned turns it on; RESET ALL on. Probe chsw; scenario chskey (and the scenarios turning K3 left of R8 one more). Image 555,856 B.
- SPL (25 Nov 2026, 0.9.78, FLEXOR: "rajoute une touche noire split on / off"): `BKF_SPL`, last in BKF_* (after CHS): a press, the break playing's split (HOME › SPLIT K1, kx2.sp SP_ON) on or off, its B and bars kept (no B yet: the next break, as SPLIT shows it), the break again at the next bar (break_ask); lit while on (`split_on`); a break past WK_NB: NOT ON THIS BREAK. CUSTOM / SEL BLACK / REC; scenario splkey (and the scenarios turning K3 left of R8, or REC's list, one more). FLEXOR LAYOUT remade (0.9.78, FLEXOR, on https://claude.ai/artifact/DVMkj5gTUY7xE9uHSZwkiV, store `layout/flexor`: keys[12], sel[12], arp[12], note): R8 R16 R32 DUB ARP(RISE) TRI X4 X2 ARP(CHOP) CHS KIL, REC VNL; its own SEL layer, key 4 ARP, 5 GAT, 6 FLT, 7 RND, 8 FRZ, 9 SUB, 10 DST, REC KBR: app.c `FLX_SEL` / `FLX_REC`, read by selb_fn / rec_fn / rec_key_on while FLEXOR LAYOUT is in use (nothing of the player's overwritten: his SEL BLACK and REC stay for the other layouts; K1 passing over FLEXOR LAYOUT changes nothing); edited there (SEL BLACK, the REC key, K3), ovl.c `bk_custom_of` makes a CUSTOM of all of it first; flexor_lay_fix sets keys 5 and 9's ARP effects once (FLAY_TAG 0x5C) and when picked. Scenarios on the 0.9.61-0.9.77 layout start with the host's `layout_0961`; flexlay checks the new one. On FLEXOR LAYOUT REC plays VINYL BREAK: it no longer records (his choice).
- CONTROLLER (25 Nov 2026, 0.9.79, FLEXOR: "contrôler les touches du clavier et les knobs du VST avec la machine ...
  les touches actionnées visibles sur le daw et sur la machine (rétroéclairage) ... toutes les optimisations
  possibles"): the FM-1 as the VST's hands, channel 16 both ways in short messages (app.c's comment at `ctl_on` the
  protocol: CC 127 on / keepalive / off, LED notes in, key / button notes, encoder CCs, MASTER CC 25 + 24 out);
  main.c `ctl_*` (ctl_input before input()'s work, ctl_leds in leds() and as each LED note comes in (0.9.80, FLEXOR:
  "la latence très minimale"), ctl_draw once, app_frame does nothing else),
  app.c: app_loop hands all MIDI to `ctl_midi` while on, app_render silent. RAM only, never saved; 3 s without the VST
  (`CTL_KEEP`): off. In the VST (LB_BIG), SELECT turned on the FM-1 itself is the tempo as on the FM-1 (FLEXOR:
  "SELECT change le tempo en mode contrôleur"; main.c `lb_hw_sel`, set by lbcore's lb_turn_hw; the VST's own tabs still
  never the tempo); and its white keys the slices on SEQ too, as on HOME (FLEXOR: "ne pas commander les pas du
  séquenceur de la VST en mode controleur avec les 16 white keys": common.c `lb_ctl_slices` / LB_SEQ_KEYS, set by lbcore's
  lb_ctl_keys while the FM-1 plays the VST). PRD A-76; probes ctl ctln ctllast ctllitk ctlmidk ctlmaster; scenario ctl. Image 561,688 B, RAM
  94,764.
- BACKUP (24 Nov 2026, FLEXOR: "de quoi envoyer ce que j'ai fait sur le VST sur la machine ... un système de traduction
  et de synchronisation"): fm1-base's backup and restore over USB, fm1.toml `backup = true` (device/backup.c; the site's
  backup/ page, tools/fm1_backup.py; the VST sends and fetches through it). app.h APP_BACKUP_OBJS (every saved object
  but OBJ_PANEL and OBJ_BLE: settings, patterns, steps, the four groups, NG0..NG0+3, KLAB), magic "LBRK" version 1,
  APP_BACKUP_BUF `lb_bu_buf` (3840 B of RAM: the pool has no room), app.c `app_backup_*` (playing: refused, STOP FIRST;
  flush: store_all; hold: `bu_held` stops store_all; restored: plat_restart, APP_RESTART). Not the player's breaks nor
  the drum samples (their own pages). Image 559,572 B, RAM 94,716. Scenario backup.
- ATELIER (24 Nov 2026, 0.9.75, FLEXOR: "un onglet secret sur le site pour ... installer les firmware de test ou les firmwares perso du git"): the site's atelier/ (in no menu, noindex; the app page shows its tile after five taps on its title, kept in localStorage `loaf-atelier`): tools/site_style.py `atelier` copies the restyled install/ and puts app/site/atelier.js in its module: a .fwsc or a zip holding one (an Actions artifact) dropped or chosen, LOAF BREAKER's identity only (meta.product), then fm1-base's own install. PERSO builds: loaf.yml on any branch but loaf / dev (pushed as `perso/NAME`, or Run workflow on it; before, a hand run on another branch made a loaf-v release): a draft "LOAF BREAKER PERSO NAME" (tag loaf-perso-NAME), its splash "A.B.C PERSO". Test tests/atelier_page.sh.
- SONG's white keys (25 Nov 2026, 0.9.80, FLEXOR: "comme les touches blanches ne sont pas numérotées c'est difficile de savoir quelle est la bonne ... plus simple avec les différents knobs"; exceptions like ARP EFFECTS kept): TRACKS' pattern, PLAY's track, DROP BANK's drop by key gone (track.c track_key / track_keys_lit), the keys play the slices on every SONG tab (slices_page); K2 PUT, K1 / PRESETS, K1 instead. The same rule for new pages: pick with knobs, not unnumbered keys.
- FINE TEMPO and TAP (26 Nov 2026, 0.9.81, FLEXOR, from issue #3 (a player: CHOPPAH's 0.1 BPM and tap tempo); his choices: SYSTEM › MIDI, the white keys there, no TAP black key): SYSTEM › MIDI K4 BPM FINE TUNE 0.1 BPM a detent (FLEXOR's name; BPM FINE on the foot, too narrow; global.c global_turn / global_value gpage 0, main.c KN); every white key on that page a tap (global.c `tap_tempo`, `tap_t` / `tap_n` / `tap_last`: the mean of the last four gaps, 2 s a new count, 40-300; main.c's white keys loop, common.c slices_page false there, seq.c keys_lit the beat); EXT CLOCK while ext_active(). Nothing saved but set.tempo_x10 as ever. Scenario taptempo (its waits allow the simulator's ~4 ms for two key lines). Image 562,764 B, RAM 94,780. The page
  redrawn (0.9.83, FLEXOR: "pas très jolie ... un petit métronome, l'accent sur la fonction tap ... joli et digeste"):
  global.c `draw_midi`, the tempo in FONT_B doubled with a metronome (its pendulum at an end each beat: playing the
  bar's 16ths, `mt_t16`, stopped the tempo by plat_ms), the bar's beats, the TAP card (tap_n's taps, flashing 130 ms),
  CLOCK IN / CLOCK OUT / NOTES IN cards, USB / TRS in and out; redrawn 20 times a second (main.c, as LIGHTS).
- KCK SNR HAT CLP (26 Nov 2026, 0.9.81, FLEXOR, from issue #4: "map them to the Kick, Snare, Hi-Hat, and Clap ... to finger-drum and live-record"; his choice: four assignable black-key functions, "il pourra le configurer lui-même"): `BKF_KCK`..`BKF_CLP`, last in BKF_* (after SPL; KCK + d = DR_*); main.c a press each `midi_drum(d)` (REC playing: written into the lane), bkf_lit while held; CUSTOM / SEL BLACK / REC; in no preset layout. Scenario drumkeys; the scenarios turning K3 left of R8 (or REC's list) four more.
- KIL MUTES (26 Nov 2026, 0.9.85, FLEXOR, from issue #5 (a player: a toggle kill, "mute the entire drum section"; the
  toggle was there already, KIL's K1 LATCH and KBR's K4): KIL's K2 MUTES KICKS (as before) / DRUMS (snare, hat, clap) /
  ALL, `kil_what()` (set.half_mt_off bits 6-7, 3 read as KICKS), `KIL_NAME`; the render's `kil_k` / `kil_d` (np = 0: every
  drum hit, the black keys' KCK..CLP too while it holds); pads.c `kil_what_turn`; main.c kil_focus K2 and its foot card.
  Probes phits (the drums' hits since the last look, `perc_hit_n`) kilwhat; scenario kilmutes. K3 LINK TO (3 Dec 2026,
  FLEXOR: "quand je coupe le kick ... ça coupe l'égaliseur qui était sur le break ... avoir des basses sur les breaks"):
  OFF / FX1-FX4, set2.kil_link (appended after lgrp), pads.c `kil_link_turn` (PAD_KNOB, pad_knob_value / turn, main.c's
  kil_focus K4 and its card; K3 until the same day, then FLEXOR: "garder le filtre dj de k3 sur les touches noires le plus
  souvent possible en utilisant k4 à la place": HLF's LATCH, KIL's LINK TO, SPL's BAR OF B, PEQ's PRE HIGH on K4, K3
  the page's, HOME's DRUM FLT; a new key's settings leave K3 free when they can); app.c fx_apply bypasses that slot of the chain (a copy of set.fx, `kil_linked`) while
  kick_hold, main.c `kil_link_poll` each frame applies the chain again when it changes (no set_dirty: a bypass, not a
  setting). Probes killink kilfx; scenario kilmutes (kil_link.png). K3 LINK FX (5 Dec 2026, FLEXOR: "sur K3 ... link effect ...
  éteindre, allumer"; K3 no longer HOME's DRUM FLT while KIL is held: its LATCH on, KIL let go, HOME's K3 turns it):
  OFF as before (the linked slot bypassed while the kicks are out), ON the slot on while they are out and bypassed while
  they play; set2.kil_link bit 7 (app.c `KIL_LON`, `kil_link_n`, `kil_link_now`: kil_linked 1 + slot, | 0x10 forced on;
  an older firmware reads it as OFF); pads.c `kil_lfx_turn`. Scenarios kilmutes (kil_linkfx.png), kill (LATCH).
  Bluetooth (the same issue):
  still FLEXOR's no, but he gave the player his blessing to add it in his own fork or custom build (26 Nov 2026).
- The PRE EQ and BRK FLT as knob functions (26 Nov 2026, 0.9.85, FLEXOR: "les db+ et db- des trois fréquences du pre-eq
  ainsi que les low freq, med freq, high freq ... sculpter les kicks en direct ou grâce à une motion"): track.c SK 22-24
  PRE LOW / MID / HIGH (kx2.px eq_g, 1 dB a detent), 25-27 their frequencies (eq_f, a semitone; KPX_FLO..FHI), 28 BRK FLT
  (set.fx.dj, brk_flt_turn: its own say); SK_N / SK_CODES 29 (codes to 29: selk_hi's fifth bit holds up to 31; two more
  at most), `SK_PRE`, `SK_BFLT`. Scenario skpre.
- ARP › ASSIGN (26 Nov 2026, 0.9.85, FLEXOR: "dans ARP un nouvel onglet Knob assign ... avant motion ... ne modifie
  pas l'autre"): ui.opage 3 (OPAGE_NAME "ASSIGN", the header KNOB ASSIGN), track.c `as_value` / `as_turn` (selk_assign_k)
  / `draw_assign`; PRESETS kstyle_turn; ALGORITHM nothing; KICK › MORE's KNOBS, ASSIGN, K1-K4 SET untouched. MOTION is
  opage 4 since. Scenario arpassign. 0.9.86 (FLEXOR: "une liste déroulante ... pas de menu diving"): the four knobs left
  (`as_foc` the one touched last), every function right by family (`AS_ORD`, `AS_FAM_AT`, `AS_FAM_NAME`: DIST SHAPE PRE
  EQ XSUB FILTER; this page's own order, SK_CODE's untouched so the saved codes keep), the others' tagged K1-K4; K1-K4
  every row a full tile with a stripe of its family's colour, the families alternating amber and white (FLEXOR:
  "des délimitations pleines pour toutes les tuiles"); `as_turn` a place on (a knob not lit: lit only, its detents ignored AS_LOCK_MS 400 after, FLEXOR: "se débloque au bout
  d'un temps pertinent"), ALGORITHM `as_fam_turn` a family on. SK 29 XSUB FREQ (`SK_XO`, kx2.px xo, OFF / 40-300 Hz),
  SK_N / SK_CODES 30: code 31, one function more at most.
- MOTION chains, M SET, MOT (26 Nov 2026, 0.9.86, FLEXOR: "un rec qui rec de M1 à M4 pour que tous les M s'enchaînent ...
  256 steps propre et on time"; "un onglet motion setting ... raccourcir le nom de certains trucs dans arp"; "une touche
  noire motion on off"): mo.pat 0..7 (`MO_KINDS`: OFF, M1-M4, 5 M1+M2, 6 M3+M4, 7 M1>M4; `mo_base` / `mo_len`), the place
  `mo_pos` from the engine's own count (dsp brk_status_t `pat_pos` / `play_pos`, appended: steps since the pattern began /
  since PLAY; never a count of the frames'), `mo_cur` the motion playing in its chain (the page, REC); `mo_write`; LATCH
  (`mo_latched`, written each step until REC off or stop). ARP's tabs ARP BLK SEL BLK ASSIGN K4 MOTION M SET (ui.opage 6,
  the header says BLACK, SEL BLACK, KNOB ASSIGN, HOME K4, MOTION SETTINGS in full); track.c `ms_*`, `draw_mset`: K1
  LENGTH, K2 RESTART (PATTERN / PLAY), K3 REC MODE (TOUCH / LATCH), K4 COPY (left the pair `mo_cp`, five right);
  motion_t rsv[0] MO_SET_TAG 0x50 | bit 0 PLAY, bit 1 LATCH, bit 2 MOT off. `BKF_MOT` last in BKF_* (after XSB): the
  motions played or not, lit while on. Probes mocur mused moset (mofn0, mon0 the motion playing); scenario mset; the K3
  left-of-R8 scenarios one more again.
- ARP › HOME K4 (26 Nov 2026, 0.9.86, FLEXOR: "un onglet K4 dans arp pour assigner au K4 sur la page HOME un Knob
  assign en particulier (les options gate, Break Filter, et drum filter doivent être des knob assignables aussi)"):
  ui.opage 4 (OPAGE_NAME "HOME K4"; MOTION 5 since), track.c `home_k4` / `home_k4_set` (kx2.rsv[HK4_RSV 0]: HK4_TAG 0xA0 |
  1 + SK_*; untagged: 10, DECAY, the SUB's, as HOME's K4 was), `hk_value` / `hk_turn` / `hk_fam_turn`, `draw_list(1)`
  (draw_assign's list, HOME's K4 on the left); main.c HOME K4: selk_turn / selk_value / sk_norm of home_k4(), its name
  SK_NAME (SUB DECAY kept for 10); RESET ALL clears it. SK 30 GATE (`SK_GATE`, set.gate, 5 % a detent, OFF at the top):
  SK_N / SK_CODES 31, code 31: the knobs' five bits are full, a new function needs more bits. SUB DECAY there (17 Dec 2026, FLEXOR: "2,5 fois plus
  vite dans un sens comme de l'autre"; 18 Dec 2026: "2 fois plus rapide") 4 % a detent (track.c `sk_home`, set by main.c knob_turn round HOME K4's
  selk_turn), 2 % everywhere else; probe subdk, scenario subdkhome. ASSIGN's family FILTER is
  HOME (GATE, BRK FLT, DRUM FLT). Probes hgate homek4; scenario homek4.
- XSB (26 Nov 2026, 0.9.86, FLEXOR: "une touche noire assignable pour le ON/OFF xsub freq afin de jouer en live"):
  `BKF_XSB`, last in BKF_* (after CLP): a press, the kick's SUB SPLIT muted or back (kick_px_t `xoff` toggled, its old
  rsv[0]; app.c klab_send hands kick_set_px xo 0 then; FLEXOR: "comme un mute", X FREQ never touched); lit while heard; X FREQ turned on its page (kpx_turn) clears xoff; the knob
  function SK_XO (29 Nov 2026, FLEXOR: "il fonctionne dépendamment du mute ou du unmute") the frequency alone, 1..KICK_XO_N
  (40-300 Hz, never OFF), xoff untouched, its value "M " before the Hz while muted; the XSB key held, its K1 (9 Dec
  2026, FLEXOR: "mettre à 0 (off) le xsub sur la touche noire") goes on to OFF after X FREQ's 300 ms pause at 40 Hz
  (track.c `xo_key`, set by main.c bk_more_turn: xo_turn), OFF mutes it too (xoff bit 0), and while X FREQ is OFF a
  press switches nothing (X FREQ OFF: K1 UP); K1 up from OFF 40 Hz, still muted, the next press brings it back; each kick's (kx2.px), COPY copies it, a built-in PRESET clears it. CUSTOM / SEL BLACK / REC; probe
  xoff; scenario xsbkey; the scenarios turning K3 left of R8 one more (recsel kickx2 kickx4 kiltri killbreak reckey chskey
  splkey drumkeys).
- CHAOS+ (27 Nov 2026, 0.9.95, FLEXOR: "ok pour les presets de chaos mais pas de mention mathcore en gardant l'idée";
  "ok pour la page CHAOS +"; "ok pour le comportement de la touche noire quand elle est maintenue"): HOME › CHAOS's
  second part (`ui.chpg` 1, not a page of its own: HOME on CHAOS goes to CHAOS+, then PERFORM; the tabs narrower in
  EXPERT, pad 2 gap 2, so the five fit), global.c `CH2_NAME`, `CH_EVOLVE` .. `CH_COLOR`, `chaos_turn` both parts,
  `chaos_style` / `CH_STYLE` (PRESETS on CHAOS: LIGHT, ODD METER, BREAKCORE, STUTTER, GLITCH, FILLS; no "mathcore" on
  the screen, FLEXOR), `chaos_preset_turn` (CHAOS+'s PRESETS: PRINT, five detents right within 2 s, `chaos_print`:
  brk_chaos_peek over every step, pat_read_back, undo_mark(UNDO_RANDOM), CHAOS off; CUT isn't kept: st[k][2]'s bits
  3-7 may hold 0.200-0.208's melody). Stored in set2.ch: [0] EVOLVE 0-4, [1] TARGET, [2] WHERE, [3] COLOR, [4] bit 0
  CHS LATCH OFF, bit 1 MATH SHIFT, [5] the style picked last (1 + n). dsp brk.c `brk_chaos2` (packed, brk.h),
  `ch_where`, `ch_mathq`, `ch_apply` (on_step's and `brk_chaos_peek`'s), the big rolls' `rat_dp`, CUT the slice's
  gate a quarter. The CHS key: K1 LATCH, K2 SEED (pads.c), `ui.pad_focus` while held (its knobs win over SEL / REC +
  K, as every held key's with knobs). Probes chpg chev chtg chwh chco chfl chsty pslices; scenario chaosplus; engine
  test (TARGET NO KICK, WHERE BAR 2, EVOLVE). Image 551,412 B.
- set2, the settings past settings_t (27 Nov 2026, 0.9.95, FLEXOR: "tu peux faire le nouvel objet de réglages"): app.c
  `set2_t set2` (S2_MAGIC "LBS2"), saved after the KICK LAB in OBJ_KLAB (`klab_save`, through lb_bu_buf; read back the
  same way: an older firmware reads klab alone, the store cuts the rest; OBJ_KLAB is in the backup and the VST copies
  objects whole). It grows at its end, every field 0 by default (`set2_defaults`, RESET ALL). Holds: `skx[4]` the SEL +
  K1-K4 function codes' bits 5-7 (track.c sk_code / sk_code_set: codes up to 255 now; SK_CODES may grow past 31),
  `skxm[20][4]` each kick's (kx_put / kx_get), `hk4` HOME K4 as 1 + SK_* (home_k4 reads it first; kx2.rsv's still
  written for an older firmware), `ch[8]` CHAOS+. A new setting: append a field before `rsv` and shrink `rsv`. The
  VST's kick blobs (.lbkick) carry skx (its fm1sync sy_kick_t). Scenario homek4 (SAVE,
  reboot). A new save format (1 Dec 2026, FLEXOR: "on ne fait rien pour l'instant", the pros and cons weighed): none; klab + set2 is
  3,008 of 3,840 B (832 left); when it nears full, a keyed object for the new settings only, nothing converted.
- RISE's RETURN (27 Nov 2026, 0.9.95, FLEXOR: "un fondu paramétrable sur le retour, enlève le latch de rise et
  remplace le par un sweep dans l'autre sens"): set.ovl_sweep bits 4-6 (0 CUT: older saves; 1..4 1/4 BAR .. 2 BARS; 5 1/16, 6 1/8 since 1 Dec 2026, FLEXOR: "un cut possible plus
  bas, style 1/8 ou 1/16", turned in pads.c RET_ORD's order CUT 1/16 1/8 1/4 BAR ..;
  defaults 1/4 BAR), pads.c `rise_ret` / `rise_ret_turn` / `sweep_turn` (SWEEP's writes keep those bits); RISE never
  latches (`arpk_latch` 0, the ARP page's keys held); K4 RETURN on the ARP page and an ARP key on RISE; dsp/ovl.c
  `p_ret`, `rise_tr`: let go, RISE stays on while rise_tr comes down to 0 over RETURN, then its 5 ms fade. Probe rret,
  scenario risereturn, engine test.
- X FREQ's floor (27 Nov 2026, 0.9.95, FLEXOR: "descendre sur 40hz rapidement sans couper"): ui/kick.c `xo_turn`
  (the page's X FREQ and SK_XO alike): down, it stops at 40 Hz; OFF only a detent XO_GUARD_MS 300 after the one
  before. Scenarios prexsub, xsbkey.
- PEQ (27 Nov 2026, 0.9.93, FLEXOR: "un setting touche noire on / off pour la totalité des eq pré disto (qui ne modifie
  rien a l'allumage comme le setting touche noir xsub)"): `BKF_PEQ`, last in BKF_* (after MOT): a press, the kick's PRE
  EQ (PRE L / M / H) flat or back, `xoff` bit 1 (XSB's bit 0; X FREQ turned clears bit 0 alone), klab_send hands
  kick_set_px eq_g 0 then, the bands' DB / FREQ / Q never touched; lit while heard (a band's DB set, bit 1 clear); a band
  edited on its page (kpx_turn) clears bit 1, the knob functions (SK_PRE.., motions) don't. Probe peqoff; scenario
  peqkey; the scenarios turning K3 left of R8 one more (and mset's R8 to MOT, -2).
- HH / OH (28 Nov 2026, 0.9.97, FLEXOR: "pouvoir choisir entre OH et HH, remplace donc les mentions high hat dans le
  firmware par hat"): each hat step closed or open, app.c `hat_open` / `hat_open_set` (a bit a step 1-32, 33-64 share
  them as stepb; steps.b[pi][HO_AT 160..163], 164-165 'O' 'H' the tag: the MELODY's old stepb bytes, an older save's
  leftovers read as closed; with the groups, undo, copy, clear, RESET STEPS, the rotation); the render's hat hit
  carries bit PV_STAB (1u << 3) when open; perc.c pc_make(PV_HAT, &s.v[PV_STAB]) its settings (perc_t's fourth voice,
  the MELODY's place: app.c perc_apply puts the hat there with OH DECAY and OH LEVEL), pv_t `op` the hat voice open or
  closed (one voice: each hit chokes the last), perc_hit(PV_STAB) the hat open (MIDI 46, seq.c `midi_ohat`, REC writes
  it open); KHH's filter drops the bit with the hat. set2.ohd / ohl (1 + 0..100, 0 the starting 68 / 92 %: `oh_dec`,
  `oh_lvl`), the hat's SPACE K1 OH DECAY, K2 OH LEVEL (perc.c). SEQ: a hat step held, K1 HH / OH (main.c's knob name),
  an open step's upper half hollow. Screens: HI-HAT now HAT (BKF_LONG, PAD_TITLE, KHH's say, the Studio). Probes hopen
  ohd ohl; scenario hatopen; engine test.
- 909 drums (28 Nov 2026, 0.9.97, FLEXOR: "les drums une base de 909"; "ok go kit A" on his 909 Lab,
  https://claude.ai/artifact/QKvcX2fZQJvTg8SfTah86C, store `lab909/choix`, rendered by tests' own perc.c, no host): perc.c
  PRESET's snare 909 (0.80 0.36 0.50 0.60 0.60 0.10), the hat's 909 CH and 909 OH (CLOSED and OPEN before, their places
  0 and 2 kept), the clap's 909 (its place 1); `PERC_DEF` {0, 0, 1}: perc_defaults and the memories (app.c defaults,
  track.c RESET DRUMS: memory m the preset (m + PERC_DEF) % 4, its PX_PRE named so, RESET DRUMS its extras off too). A
  saved drum never changes. Probe ppre; scenario drum909.
- MIX › FILTERS (28 Nov 2026, 0.9.97, FLEXOR: "go pour la page filter dans LFO", the page stored on the menus page,
  `choix/menus` filters): MIX's fifth tab (ui.mpage 4, EXPERT; the tabs tab_pad 2/2 so five fit): K1 BREAK FLT, HOME's
  break filter's kind (set2.bft, BRK_DFT_*: CLASSIC as it always was, SMOOTH a Butterworth with a mixer's taper, SOFT one
  pole (fx_samples' dj_b1..dj_d1, q.soft / q.g1), RESO a peak; brk_fx.c `brk_fx_brk_type`, `brk_fx_brk_hz` (pads.c
  dj_text's Hz too); the FILTER pad's throw stays CLASSIC with its own RESO), K2 DRUM FLT (dft_kind, SCREEN FX's K3
  until 0.9.96), K3 RESO (set2.freso 0..100, 2 % a detent, `brk_fx_reso`: `res_of` adds it to both filters' 12 dB
  kinds, 0 bit for bit as before, 100 k 0.2), K4 KICK SWITCH (SCREEN FX's K4 until 0.9.96); SCREEN FX's K3 and K4
  empty. Probes bft freso; scenario filters (drumflt, kill moved there); engine test (each kind at the cutoff).
- Drums Lab DnB & crossbreed (28 Nov 2026, 0.9.99, FLEXOR: "des drums qui claquent comme dans la drum & bass ou le
  crossbreed"; on https://claude.ai/artifact/39HJdwyqZhs5C739TwZNz3, store `labdnb/choix`, his note "rajoute tous les
  presets"): ui/perc.c PP_SN's DNB TIGHT ROLLER DNB FAT AMEN SNAP CROSS CROSS FOLD CROSS SMASH after GABBER BITS, PP_CP's
  DNB CLAP CROSS CLAP, PP_HH (the hat's first presets past its four: DNB HAT DNB METAL CROSS HAT; pp_nb / pp_ext); the
  engine as it is, rendered by tests' own perc.c (no host), each LEVEL brought to the 909's loudness (the page heard them
  level). A saved drum never changes; a sample's PRESET name follows PX_RSV, not the index. Scenario drumlab.
- SNARE LAB (28 Nov 2026, FLEXOR: "crée un SNARE LAB avec la possibilité de layer le snare avec un clap dans un onglet
  du snare lab ou c'est pertinent, le but va être d'essayer de créer un système de fabrication de snares"): the snare
  page's parts after SPACE, EXPERT (ui.ppage 3..9, perc_pg 4..10, `perc_npg` ALGORITHM's round; the hat and clap keep
  three): CRACK, BODY, NOISE, CLAP, CLAP +, GATE, MAKE (ui/perc.c `SNL_*`, `snl_value` / `snl_turn` / `snl_norm`; the
  picture's title LAB). dsp/perc.h SNL_* (24 bytes, the int8 ones signed around as it was), perc_set_lab,
  `perc_lab_ms`; perc.c `snare_lab_tick` (taken only when a byte is set: all 0 snare_tick, bit for bit), `lay_tick` (the
  clap layer, clap_tick's, its own state in pv_t, LW_NEW its delay; GLUE CLEAN through `lx`, added after voice_out),
  RING a Chamberlin SVF (RING_G), the GATE `sgate` / `gg`. Each snare memory's in set2.slab[10] (`snl_of`, `snl_cur`),
  set2.sl_style MAKE's STYLE; a PRESET (pp_apply), RESET DRUMS, RESET ALL clear it; SEL + ARP copies it (`clip_snl`).
  MAKE: `SNL_RANGE` each style's ranges (a range below the least: off that often), PX_PRE `PP_MADE` 0xFE named MADE,
  `snl_undo` (a turn left swaps back); MUTATE keeps what is off; CLAP IN the CLAP voice's TUNE SNAP DECAY TONE (CLAP
  turned on from nothing does it too). Probes ppg snl0 snlclap snlgate snlstyle snlany; scenario snarelab; engine test
  test_snare_lab. Image 562,976 B, RAM 94,792. Next (FLEXOR to say): the ranges by ear.
- HAT LAB and CLAP LAB (29 Nov 2026, FLEXOR: "on va faire un hi-hat et un clap lab ... de la même façon que le snare ...
  avec plein de façons de les modifier, de les transformer"): their parts after SPACE, EXPERT, six each (ui.ppage
  3..8, perc_pg 4..9; `lab_np`): the hat METAL FILTER CRACK MOVE GATE MAKE, the clap BURSTS BAND CRACK BODY GATE MAKE
  (ui/perc.c `XL_*`, `xl_value` / `xl_turn` / `xl_norm`, `ppage_name`; page n's K1-K4 the bytes 4n .. 4n + 3).
  dsp/perc.h PL_N 24, HHL_* / CPL_* (20 bytes each, GATE FADE HOLD CURVE the snare's), perc_set_lab(voice, l),
  perc_lab_ms(voice, l, ms); perc.c `hat_lab_make` / `hat_lab_tick`, `clap_lab_make` / `clap_lab_tick`, `lab_common`
  (CRACK, the GATE), taken only when a byte is set (`lab_any`: all 0 the old code, bit for bit). Each memory's in
  set2.hlab[10] / clab[10] (app.c `lab_of`, `lab_cur`), set2.hl_style / cl_style; MAKE's K4 RESET (the lab off, left
  back), `XL_RANGE` each style's ranges; `snl_undo` holds its voice. PRESET, RESET DRUMS, RESET ALL clear it, SEL + ARP
  copies it. SELECT past a sound's last tab (main.c's EN_SELECT on PG_KICK and PG_PERC): the next sound's first, KICK
  SNARE HAT CLAP round, before the first the one before's last (kick scenarios that wrapped SELECT recounted). Probes
  hlany clany hlwave hlsweep clburst clthump hlstyle clstyle esound; scenario hatlab; engine test test_hat_clap_lab.
  Image 573,848 B (~7.7 KB left), RAM 95,416.
  The tabs' arrow (29 Nov 2026, FLEXOR: "des petits > après le dernier onglet pour inciter a passer sur la fenêtre
  d'après"): main.c `tab_next` after the KICK's sections (pad 3 gap 2 now) and the drums' (pad 2 gap 2), lit on the last
  tab, and `tab_prev` before them (FLEXOR: "des flèches des deux côtés"), lit on the first; the drums' PRESET tab named P, as the kick's, for the room.
- SEQ's BAR and LANE views (29 Nov 2026, a TEST, FLEXOR: "Montre moi avec des captures d'écran ce que donnerai le
  séquenceur comme tu l'imagine, tu peux faire une version de Test"): seq.c `SV_GRID` / `SV_BAR` / `SV_LANE` (ui.seqv,
  RAM; app_ui_init opens BAR on the FM-1, the web emulator and the VST, the grid on the host simulator: its scenarios),
  SELECT BAR, LANE, FULL, DRUMS, GROOVE (`seq_view_turn`, `sv_set`; GROOVE on round to BAR); BAR `sv_bar_picture` (the
  map of four bars, the break's half (`sv_brk_row`, editable on bars 1-2), the four drums large in `DR_COL` (the VST's
  layer colours), `sv_cell` each step's HITS / COND / NUDGE / NOTE / OH, the keys' numbers `sv_numbers`), its ALGORITHM
  bar by bar (`sv_bar_order`), FOLLOW the same; LANE `sv_lane_picture` (one drum's four bars, the picked bar's steps'
  settings as rows; ALGORITHM drum by drum, no break). Scenarios domains, brkview, seqfollow recounted for SELECT's five;
  scenario seqview. Image 578,208 B (~3.3 KB left). FLEXOR to say: keep, change, the step cursor and p-locks next.
- The drums' pages as the KICK menu (29 Nov 2026, FLEXOR: "quand je clique sur Edit, ça m'envoie sur une page avec
  seulement les snares ... en haut des onglets et en bas des sous-onglets ... j'ai plus besoin d'avoir un menu où en
  haut il y a marqué Snare, hi-hat et clap"): EXPERT only (BEGINNER keeps KICK SN HH CP, SELECT round them): EDIT the
  next drum as before (KICK SN HH CP round), SELECT the drum's sections (ui/perc.c `PSECT_NAME` / `PSECT_PG0` /
  `PSECT_NP`, `psects`, `psect_cur`, `perc_sect_turn`, `perc_pg_set`: the snare SOUND SHAPE SPACE TONE (CRACK BODY
  NOISE) CLAP (CLAP CLAP +) GATE MAKE, the hat and clap theirs: HAT LAB below), main.c draw_tabs those tabs (no DRUMS
  label), perc_picture the section's parts at the foot where the four drums' row was (keys 1-4 stopped still play
  them); ALGORITHM every part in turn as before (lb_scan unchanged). The VST's drum card picks SN HH CP by EDIT
  presses (its pickDrum). Scenarios drumbig, domains.
- A break during a build (29 Nov 2026, FLEXOR: "quand je change de break pendant un drop, le break se mette, mais une
  fois que le drop est parti ... profiter du moment où il y a un silence avant le drop"): main.c break_ask, a player's
  break while `build_on()` (build_p or build_wait) and playing: "AT THE DROP", ui.drop_asked set (the drop's DROP BRK,
  asked through `brk_by_drop`, no longer overrides it); `break_poll` waits for app.c `gap_live` (the render's GAP
  sounding with the break quiet: b_gapm not BREAK; swapped at once) or `build_last_bar` (then the bar's last 16th: on
  the drop). The header (main.c's build say, every 250 ms) says AT THE DROP and brk_next's name while one is waiting,
  not BUILD n% (29 Nov 2026, FLEXOR: "priorité à ça sur le bandeau du haut"). Scenario dropbreak (dropbreak_hdr.png).
- A kick for the drop (29 Nov 2026, FLEXOR: "la même chose avec le kick ... pendant le drop ... de manière prioritaire,
  pour choisir un kick pour un drop ... ça annule l'assignation ... la dernière chose ... changée en dernier qui
  s'affichera en haut"): ui/kick.c kick_mem_turn asks main.c `kick_pick_at_drop` first: while build_on() and playing,
  the turn moves `drop_kpick` (+ 1; from it, else from drop_kick_back, else the kick playing) and says AT THE DROP KICK n
  (`drop_kpick_say`); the build's header every 250 ms names the last turned of the break and the kick (`drop_last`: 1
  break_ask held, 2 the kick); at the drop (drop_n) after the BUILD KICK's return and track_dropped: kick_mem_go(it);
  stopped before: at once; it starts from, and wins over, DROP's K3 AFTER DROP KICK. The drop's kick in ahead (FLEXOR: "le premier kick du
  drop, ce sera quand même le kick du build ... gagner un peu d'avance"): main.c `drop_kick_target` (the pick, AFTER DROP
  KICK, or the one from before) put in at `gap_live` or the build's last beat (build_last_bar, main.c `loop_last_beat`: the last
  four 16ths since 2 Dec 2026, FLEXOR: "priorité au kick du drop pas le kick du build up"; the last 16th alone, 88 ms at 170,
  could be missed by a slow frame on the FM-1, the drop's first hit then the build's kick), `drop_kearly`;
  the drop then changes nothing more but a track item's kick and a later pick. Probes dkpick dkat (the kick as the drop
  came); scenario dropkpick. The BRK SEQ pattern alike (1 Dec 2026, FLEXOR: "le même comportement que le choix d'un kick ou d'un break
  quand j'envoie un drop ... en priorité"): global.c poly_preset_turn asks main.c `poly_pick_at_drop` first (`drop_ppick`,
  pattern + 1; drop_last 3; `drop_ppick_say`), in by `drop_ppick_in` in the GAP or the build's last 16th (else at the
  drop; stopped at once); the header the last turned of the three. Probe dppick; scenario dropppat.
- Break changes without the 16th's silence (29 Nov 2026, FLEXOR: "quand je change de break y'a toujours une micro
  coupure ... que le break change a la fin de la mesure qui joue"): main.c break_poll: the next break (a bank break in
  ADPCM, no split: app.c `break_bg_ok`) decoded into pcm_a during the bar's last 16th round the samples the old one still
  reads there (`break_bg_start` / `break_bg_step` 24,576 a frame / `break_bg_end`: [lo, hi) from st.pos and the speed,
  x2 + 0.1 s + 1024, its ADPCM state kept at lo and decoded last), dsp brk.c `brk_guard(lo, hi)` (pcm_at: silence outside
  them, a key pressed meanwhile reads nothing new); muted only `brk_fr_ms` + 18 ms + what is left to decode before the
  bar; else (a split, the VST's 16-bit bank, a key / pad / roll / layer at that 16th, BREAK TIME HALF) the old way but
  muted as late as the measured decode (`brk_ld_ms`) and two frames allow; the roles and the strip's wave after the swap
  (`brk_post_later`, break_post). Engine test test_guard. Host: the silence 76 ms -> 42 ms (its frames are 20 ms apart).
  Image 579,740 B (~1.8 KB left).
- Break changes at the loop's end, gapless (8 Dec 2026, FLEXOR: "que le break soit effectif à la fin du break en
  cours ... que tous les changements de break soient très fluides ... qu'il n'y ait pas cette micro-coupure"; it replaced
  the 29 Nov write-around above, break_bg_* gone): every bank / player's break centred in pcm_a (app.c `pcm_mid`, its
  second bar from pcm_a's middle; break_hdr, break_load; split_load still at pcm_a's start); playing, main.c break_poll
  waits for the loop's second bar and its last steps (time for one frame's decode), then app.c `glide_begin` writes the
  next break's first bar before the middle (nothing reads there but the old first bar's slices a sequence calls: they
  hear the new break a step early) and hands it to dsp brk.c `brk_swap_at_loop`: the render takes it on the loop's first
  step (`swap_keep`: v[] rebased to the same samples, none killed, no mute; lv[] stopped); `glide_poll` then writes its
  second bar over the old one (brk_guard on it meanwhile), `break_after` its roles and strip; `glide_cancel` if the loop
  came round first (in at the next step). `glide_ok`: a slot, no split, two bars, after a centred break; else the old
  way, muted just before the loop's end. Engine test test_swap_loop; scenario brkglide (its wav: 35 ms of silence
  before, none now). Next (FLEXOR, same day): split further (A B A B by quarters), a progressive change; SONG's last two
  tabs (break changes, CHAIN: patterns chained, 8 x 8 as TRACKS, up to 256 steps).
- SPLIT and SPLIT+ (8 Dec 2026, a TEST, FLEXOR, the Split Lab https://claude.ai/artifact/AsrkLhyKh3spvFyvdFRFby
  proposal 1: "avec split et split plus ... demi, quart, 8e, 16e, et ensuite tes dispositions ... preset, change
  complètement de mode de split ... la grille AB"): HOME's tabs PERFORM GEN SPLIT SPL+ CHAOS CHS+ SHRED BRK SEQ (main.c
  HOME_N 8, home_pos 3 = PG_SPLIT with ui.sppg 1; the scenarios' HOME counts past SPLIT one more). global.c: settings by
  number 0 ON, 1 BREAK B, 2 BAR OF A, 3 BAR OF B (the SPL key's), 4 DISPO, 5 B PITCH, 6 B LEVEL, 7 CHANGE; `split_at`
  the knob's (SPLIT 0 1 4 5, SPLIT+ 2 3 6 7), `SPD_NAME`, `split_mode` (PRESETS: ui.spgrid, the GRID from the DISPO
  picked), `split_key` (a white key its 16th of the bar ui.spbar), `split_keys_lit`, draw_split (the loop's 32 16ths,
  each box the wave that plays there from wave_b, framed C_GRAY A / C_AMB B, FLEXOR: "la waveform créée par la découpe
  ... un cadre"; the breaks' names in those colours; the GRID one bar). app.c: kfxm.spg[WK_NB] (GRID, a bit a 16th, 1 B), spd (bits 0-3 SPD_*, bit 4 B ITS
  OWN), spl (1 + %, 0 100), spc (CHANGE, every break's); KFXM_SPL, an older kfxm none; `SPD_MASK`, `spd_of`, `sp_mask`,
  `split_push` (dsp brk.c `brk_split_disp(on, mask, level)`: `sp_map` after the step's slice, the slice of the other
  half at the same place; HALF none, bit for bit; B's level in role_gains on slices >= split); split_load B ITS OWN its
  bar as decoded, m = its length. CHANGE BY SPLIT: break_ask sets `spv_a` (1 + the old, a bank break, playing, nothing
  pending), break_load then split_load(old, new) (DEMI, no level), break_poll keeps brk_next for the loop after
  (`spv_hold` until its second bar), `spv_on` meanwhile. Gapless since 9 Dec 2026 (FLEXOR: "plus fluide ... des knobs
  ne s'enregistrent pas ... des problèmes avec certains rolls"): a split centred too (app.c `SP_MID`, A's bar ending at
  pcm_a's middle, B's from it), `split_head` (A, the descriptor; `spx`) / `split_tail` (B) / split_load both; glide_ok
  takes splits and CHANGE BY SPLIT's loop (the old one's second half at SP_MID), glide_begin split_head, glide_poll
  split_tail; dsp brk.c swap_keep turns the DISPO off (`p_spon`) until the app pushes it once B is written; roll_catch's
  slice through sp_map; DISPO round both ways. Probes spd sppg spgrid spmask spl
  spc spv brklen spown; scenario splitdispo (split recounted); engine test test_split_disp. brk_half (one half alone,
  never set since 0.9.73) removed. Room: draw_keq and the PG_KEQ input paths LB_BIG only (common.c `KEQ_PG`: the
  FM-1 never shows PG_KEQ, the Studio passes through it headless). Image 581,516 B: 48 B left; then DETEST 175 out of
  the bank (FLEXOR): 551,116 B, ~30 KB left.
- The break change spread over frames (9 Dec 2026, FLEXOR: "quand le break change et que je lance un kick ça loupe
  l'input"; callgrind: bk_fn 32 % of the host's run, ~13,000 calls a frame from input()'s PAD_BIT, and the swap's frame
  doing the second bar, the roles, wave_build (~5.6 M instructions) and a whole redraw): common.c bkf_mask keeps each key's
  function (`bkm_f`) while the frame (`bkm_seq`, bumped by input() and each enc_one detent), bk_sel_dn and bk_rec_dn
  stay; app.c wave_build a stepper (`wv`, `wave_later`, `wave_step` a column a call), glide's first bar (stage 3,
  `glide_bar1`, the split's `split_head_step`) and second (`gl.w`, `split_tail_step`) GL_CHUNK 12,288 samples a frame,
  the reads guarded up to what is written; main.c `post_poll` (break_after: the roles the frame after, then the
  pictures 3 ms a frame), break_poll's lead from `glide_need` (the first bar's samples, a split's bars before it too),
  too late for that: `glide_now` (at once, as before). Scenario spglide-like checks: no gap; dropnext.
- The split's decode halved (10 Dec 2026, FLEXOR: "le split ... va vers le FX bypass, overload ... alléger ça sans
  impacter la qualité"; "juste calculé différemment, oui"): IMA ADPCM reads forwards only, so a split's bar 2 (A's or
  B's) was reached by decoding bar 1 and throwing it away. tools/prep_breaks.py writes into bank_data.h CH_BANK_MID
  (each ADPCM slot's data_off, its second bar's first sample bar_from(s, 1), the decoder's pred | index << 16, and
  since 17 Dec 2026 the bit it begins at from data_off: four columns; flash, no RAM: a RAM cache cost 288 B, over the
  3,072 B spare), app.c `rd_set` (`aq_get` until 17 Dec 2026) reads it in split_head, split_tail_begin and glide_need
  (the lead then a bar shorter); the player's breaks (flash zones) the old way. The
  strip's wave (wave_step) one pass fewer: the peaks in the bands' first pass. Bit for bit: every scenario's shots and
  wavs identical to before (a split on bar 2 across break changes too). Not done: smaller GL_CHUNK writes (begun
  earlier, the old first bar's slices called late would hear the new break sooner).
- The bank Huffman-coded (17 Dec 2026, room for functions, nothing heard or seen changed: the long-term goal below):
  the bank built into the image (bank_data.h CH_BANK, `--header`) keeps each slot's IMA ADPCM nibbles in one canonical
  Huffman code made from the whole bank's own nibble counts (tools/prep_breaks.py `huf_bank`: codes of 3 to 6 bits,
  ~3.66 bits a sample for 4; a break -7.7 to -10.2 % in the banks built: the public five -8.3 to -9.4, CUSTOM BLACK's
  eight -7.7 to -8.9, ORANGE's -7.9 to -10.2, a library break made a sixth -5.2 to -10.2; a slot that wouldn't gain
  stays plain), its bits from each byte's lowest, a byte more after the last code (the reader looks one ahead:
  data_len the coded bytes and that one);
  a coded slot's rsv has BANK_HUF (brk_bank.h, bit 1; bit 0 PCM16); the decoder's table CH_BANK_HUF (64 B of flash,
  CH_BANK_HUF_W 6 = adpcm.h ADPCM_HUF_W, asserted in app.c: the next 6 bits, the first lowest -> nibble | its
  length << 4); CH_BANK_MID's fourth column the bit bar 2 begins at. Every read of a slot is a reader, dsp adpcm.c
  `adpcm_read(st, &p, huf, dst, n)` (dst 0: decoded and let go; st.rsv ADPCM_HUF | the bit in the byte): app.c
  `rd_set` puts one on a slot's start or its bar 2 (CH_BANK_MID), `bank_huf` says coded (CH_BANK's slots only: the
  player's zones, the VST's bank (lb_bank_ptr, PCM16), the drum kit, -o's bank.bin and the site's library stay plain,
  build_bank's), bank_check's least data_len for a coded one len / 8 + 1; IMAGE_CAPACITY counts the coded bank.
  bar_decode out (dead since the gapless split; the compiler had dropped it already: 0 B). The same int16 samples bit
  for bit: every slot of the public and the CUSTOM BLACK banks, whole and in random chunks, from the start and from
  bar 2 (17.8 M samples, a harness against the plain bank); the engine test (adpcm_read against adpcm_decode, plain
  and coded, from the middle too); every CI scenario's shots, wavs and logs; glide_holes; the CUSTOM's scenario and 48
  of its glide changes; the VST core's coretest. On the FM-1 a sample costs fewer instructions than before (pi32v2's
  loops: coded 37 and 4 a byte taken in, 38.8 on the bank; plain 34; adpcm_decode 41), so GL_CHUNK (12,288 a frame)
  and glide_need's lead stay; on the host a glide frame 786k -> 685k instructions, break_load 12.8 M -> 13.1 M (its
  decode +7 %: the main loop's; the VST reads its own PCM16 bank). Image 569,784 -> 556,344 B (CH_BANK 163,376 ->
  149,493 B): ~25.2 KB left; CUSTOM BLACK 575,932 -> 555,832 B (~25.7 KB left); SRAM free (3,284 B; the CUSTOM 21,424)
  and RAM code (35,968 B; 27,952) as before. A sixth break (18 Dec 2026, every library line built into the device
  image beside the five, one at a time): two bars at 205-220 BPM leave 1.3-3.2 KB, at 195-200 0.2-0.9 KB (under the
  1 KB to spare), at 190 and slower none fits (175: 2.5-3.4 KB over); the one-bar DISTORT 173, ONBREAK 172, LO-FI 165
  and BUCK 120 (the slowest: a new FM-1 would start on it) leave 5-11 KB; NEWDAY 95's line is refused as it stands (2
  bars are 111,634 samples, over CH_PCM_MAX; at the library's 21,035 Hz, 23.9 KB over). The image is the bank's growth
  + 16 B a CH_BANK_MID row + -14 .. +12 B (the alignment after CH_BANK, the LZMA-packed RAM code): build to know.
  With the LEVEL fix (18 Dec 2026, +2,896 B: image 559,240 B, ~22.3 KB left): two bars at 220 BPM leave 60-332 B
  (under the 1 KB to spare), at 205-215 they are 0.4-1.6 KB over, 195-200 2.0-2.7 KB, 190 3.1-3.3 KB, 175 4.9-6.3 KB;
  the one-bar ONBREAK 172, DISTORT 173 and LO-FI 165 leave 7.5-8.2 KB, BUCK 120 2.1 KB.
- A slice of the new break's second bar during the glide (16 Dec 2026: 28-57 ms of silence ~16 ms into the new loop in
  ~1-3 % of the gapless changes, no key pressed: FILL, CHAOS, SHRED, BRK SEQ's PICK, SEQ's break lane, a key or a roll
  called a slice of bar 2 on the loop's first steps while glide_poll still wrote it, brk_guard silent there; it can't be
  written sooner: the old break's bar 2 plays there until the swap, no room for both): brk_break_t `wr` (its padding:
  the samples written in units of 32, `BRK_WR_SH`, so the VST's breaks of up to 2^21 samples fit its 16 bits; 0 whole;
  app.c `glide_hand` / `glide_wr` set it as the break is handed over, glide_poll moves it on after brk_guard, 0 once
  whole), dsp brk.c `rdy_twin` (voice_start_in, key_begin's window too): a start whose samples aren't written yet plays
  its twin a bar earlier (the same 16th of bar 1), on time; written, the slice asked; a slice across the bars' seam
  (slices on the hits) as asked; the generator's repeats (`last_slice`) go on from the slice asked, not its twin.
  `pcm_twin` (pcm_at): a read past brk_guard (a voice running on into bar 2, a reversed one wrapping round the break's
  end, a key's or FREEZE's loop) reads the same place a bar earlier, never silence. swap_keep: a voice running on round
  the loop whose place falls past the new break's ends (come round ahead of the grid, a longer old bar 2) goes on as far
  into the new loop as it was into the old (it was cut: a click, or silence while HALF holds the sequencer); every
  carried voice's lo / hi within the new break, KEEP LENGTH's grains (`g_pos`) moved with it, a slice index past the new
  break's last (more slices before) the new one's at its place (FREEZE on it made a loop 2^32 samples long). `carry_twin`
  at the swap's step when nothing began a slice (a REST, BRK SEQ's hold, a key or FREEZE looping, a roll caught, HALF
  held): the voice carried over, either way round, where a dry run on the new break would be (its twin while unwritten;
  in bar 1's last slice it loops bar 1, never into bar 2's unwritten start). glide_cancel's break (in at the next step)
  leaves the old bar 2 alone until the swap. Engine test
  tests/engine/test_glide.c; host check tests/glide_holes.sh (CI: 360 changes between the firmware's breaks without
  holes of their own, FILL, CHAOS, BRK SEQ PICK RANDOM; dev 6 holes, none now). Flash +1,252 B (572,812 B). Not yet in
  VST-X's own engine. Left as it was (dev too): HALF held, FREEZE pressed and let go, the voice stops at its slice's end
  until HALF is let go; a break whose file begins with digital silence plays it at each loop's start (2-3 ms at 230
  HALF).
- Breaks browsed while playing (9 Dec 2026, FLEXOR: "scroller sur les noms des breaks sans que ça refresh au bout d'un
  cran ... attendre un peu après une sélection"): main.c break_turn playing sets app.c `brk_pick` (NEXT BREAK?, the header's
  name grey: screen.c), break_poll asks it once ALGORITHM rests BRK_PICK_MS 700 (or stopped); stopped, at once. Probe
  bpick; scenario brkpick (tutorial dropbreak dropkpick dropppat brkglide splitdispo wait for it).
- SONG › CHAIN and BRK CHAIN (8 Dec 2026, FLEXOR: "un système pour chaîner des patterns ... jusqu'à 256 steps"; "8
  colonnes de 8, comme dans track"; then "de 1 jusqu'à 64 ... et après, il y aura les C1, C2 jusqu'à C8. Et après, ça
  recommencera à 1 ... une grande roue ... des chains de break pattern ... B1 jusqu'à B8"; "quand je mets sur pause ...
  revenir sur le premier pattern"; he doesn't play TRACKS himself, a rework later for other players): SONG's last two
  tabs (track.c TPART / TORDER 8 and 9, NTPART 10; main.c KN_TRK[6], [7]), 8 x 8 grids: set2.chn (1 + a pattern) and
  kfxm.bchn (1 + a BRK SEQ code; appended to kfxm_t: set2's object was full, 3,799 of 3,840 B with chn; KFXM_OLD, the
  load takes the shorter object, no chain), set2.chn_off unread (the first TEST's K4). app.c ch_* / bch_* the state,
  `chain_after`, `chain_name`. The wheels: seq.c pattern_pick P1-P64 then C1-C8 (`chain_pick`), global.c
  poly_preset_turn BRK SEQ's then B1-B8 (`bchain_pick`); a pattern picked on a wheel ends its chain. track.c
  `chain_poll` (the pick's first in: the chain on; a pattern from elsewhere: off), main.c's pattern switch asks the
  next place at the pattern's own end (ch_adv 2: the chain's own, its place moves on, the same pattern twice too);
  global.c poly_frame counts BRK SEQ's bars (`bch_len`, the longest lane), called while a chain runs (main.c); pbp_poll
  leaves a running BRK CHAIN alone and poly_frame never assigns a chain's patterns to the pattern (pl_assign);
  `chain_stop_poll`: stopped mid-chain, back to its first place. K1 CHAIN, K2 STEP, K3 PATTERN / BRK PAT; ALGORITHM
  `chain_algo`; `chain_picture`; the header C1 P3 / C2> and B1 BP3 (screen.c). RESET ALL clears both. Probes chrun chpos
  bchrun bchpos plcur; scenario chain (track, dropkick, droppat recounted for the tabs).
- **Long-term goal: room** (9 Dec 2026, FLEXOR: "le but, à inscrire sur les buts à long terme, c'est d'optimiser sans
  avoir peur de revenir sur des trucs, afin d'essayer d'espacer et de pouvoir rajouter des fonctions, et aussi
  probablement de rajouter au moins un break pour revenir jusqu'à 6"): keep looking for flash to free, simplifications
  and roll-backs included (proposed to him first, what each frees), so new functions fit; and get back to six built-in
  breaks (five since DETEST went), maybe faster ones (FLEXOR to pick, from 9 Dec 2026; 17 Dec 2026, the bank
  Huffman-coded: ~25.2 KB left, a sixth break of 205-220 BPM fits with more than 1 KB to spare, 195-200 with less,
  one of 175 needs 2.5-3.4 KB more; 18 Dec 2026, the LEVEL fix (+2.9 KB): ~22.3 KB left (~19.6 KB with KICK KEYS' TEST), the one-bar ones with 1 KB
  to spare, the 220s with 60-332 B, the 175s 4.9-6.3 KB over; his choosing page, 18 Dec 2026:
  https://claude.ai/artifact/RxwMjUNN5LpJy95Ji7ERc6,
  store `choix/sixieme`: pick, name, keep, keepNames, room, at; its data.json from the measured choice.json, `room`
  to set again when the room changes; nothing added before he picks). Not to propose
  again (FLEXOR, 9 Dec 2026: "non pour tes pistes"): the Studio's SysEx, the splash, FONT_B, MOTION.
- Room, FLEXOR's standing go (9 Dec 2026: "ok pour que tu me demande pour des trucs similaires, pourquoi pas retourner
  en arrière sur certaines choses si ça nous fait gagner de la place"): when room runs short, propose (and ask before
  doing) simpler views, features rolled back or taken out, with what each frees. Done: DETEST 175 out of the bank
  (551,116 B); the MB COMP's page simpler (fx.c draw_mbcomp: the bands as blocks at their splits dipping by their
  reduction, each band's level / reduction bars and ratio, threshold, gain; the spectrum's response curve, mb_resp_db,
  and each band's in / out curve gone): 550,028 B, ~31.5 KB left; the fonts packed (A2): 548,832 B. Candidates he turned down: the Studio's SysEx, the
  splash, FONT_B, MOTION.
- Room for the chains (8 Dec 2026: the image 582,304 B, 740 over the slot): dsp brk.c `on_step_in` (a step's work,
  once a 16th in the audio interrupt) and `swap_keep` BRK_COLD (built for size: -1,456 B), track.c's frames through
  fx.c `cv_frame`: image 580,560 B (~1 KB left). The local device build works here (scripts/bootstrap.sh, then
  ./build.sh: its image line; llvm-nm --size-sort -S app/build/loaf-breaker.elf for the largest functions).
- The slices' roles on HOME (29 Nov 2026, FLEXOR, from CHOPPAH's PERFORM in a player's video): screen.c draw_blocks
  writes each slice's role from brk_get_break()->roles (brk_auto_roles, CHAOS's Slice Map) top left, K S H P (in that
  order when several), black in a band of seq.c's DR_COL (FLEXOR: "les lettres sont un peu par dessus le gris"), the
  shape 9/10 high, centred lower (y 24). Scenario hset's home_slices.png.
  In colour (15 Dec 2026, FLEXOR: "les cases du break soient aussi avec la waveform couleur comme la petite waveform du
  haut"): each column wave_col'd from wave_b's columns of the slice's span in the strip's style (strip_style, SS_WS;
  GREY the plain shape), as ROLL VIEW's COLOR.
- Room (29 Nov 2026, FLEXOR: "comment gagner de la place"): the start screen's lettering is the splash's own last rows
  (screen.c grey_draw's r0, SPLASH_LOGO_ROW 164): app/title_data.h (6.2 KB) gone. Image 574,292 B (~7.2 KB left).
  The splash range coded (5 Dec 2026, FLEXOR: "on optimise le firmware en terme de place", "grapiller un peu de mémoire
  partout ... sans enlever les fonctionnalités"): each pixel's grey (4 bits, MSB first, a 16-node tree) by LZMA's binary
  range coder, 12-bit probabilities adapting by 1/16, in 80 contexts: the grey on the left x 5 + the step to the grey
  above clamped to -2..+2 (0 outside the picture). app/splash_data.h SPLASH_AC (5,223 B; Huffman runs 8,717, RLE
  12,695), screen.c `ac_bit` / grey_draw: decoded once a drawing (the strips go on from the same decoder), its
  probabilities and two rows on the stack (2.9 KB; the main stack is 24 KB), the same pixels (ui.txt's shots
  identical). tools/make_egg.py `--ac` (`--huff` kept), `--from-header RLE.h OUT --ac` re-codes an RLE header (the
  RLE one is in git before 5 Dec 2026). Image 577,396 -> 573,928 B (581,112 before both).
  The same day, the rest without taking anything out: VINYL BREAK's face range coded too (app/face_data.h FACE_AC,
  783 B; 2,048 before; tools/make_face.py, `--from-header`), common.c `ac_open` / `ac_grey` / `ac_bit` shared with the
  splash, pads.c `face_decode` into vn_band's own 2 KB (both noinline: inlined into app_frame, their arrays made all of
  app_frame's code longer, +1.3 KB); the engine's event-rate functions BRK_COLD (brk.c bc_at bc_role brk_sync ch_apply
  key_begin key_press pl_tok trigger voice_start_in, brk_fx.c rv_clear, kick.c kv_hit: a step's or a hit's work in the
  audio interrupt, never per sample: -1 KB); fm1.toml `ir_pass = "../tools/size_pass.py"`: the UI's functions with 16 B
  or more of local arrays noinline (114; never on the audio path: what app_render, the interrupts, the second core's
  job, the RAM code and any function whose address is taken reach), app_frame's frame smaller: -2.3 KB. Image 569,624 B
  (~11.9 KB left), SRAM free 3,076 B; the stacks (stack_check, with the pass: main 8,236 of 24,320 B, interrupt 3,468
  of 7,936; its recursion check fails on off_turn / selk_turn, as before, so it stays off). Tried and left: font_pack
  without a cache (-1.3 KB, text 3x the work), every UI function noinline (+284 B), the name tables as fixed-width
  arrays (~1 KB at best).
  The RAM the same day (FLEXOR: "go pour ta recommandation", point 2): SRAM free 3,076 -> 6,908 B, nothing taken out.
  The KICK LAB and set2 one struct in RAM (app.c `kls`, `#define klab kls.k`, `#define set2 kls.s`, asserted
  contiguous) and km2 and the motions one in the pool (`kmo`, `km2` / `mo` the same way; pads.c's local `mo` renamed):
  klab_save / km2_save write them as they are, no copy. `lb_bu_buf` (APP_BACKUP_BUF) is the parked group's place now:
  `park_d_t` (its patterns, notes, step bytes) in lb_bu_buf, `parkd` reads it, `park` keeps only on / g; the power-on
  reads go through it (no group parked then) and a USB restore (backup.c's bu_buf): app_backup_playing writes a parked
  group first (park_save). Never use lb_bu_buf while park.on. The VST's core builds and passes as before.
- COPY K n (29 Nov 2026, FLEXOR: "si je copie le kick 12 et que j'ai des paramètres de subsplit et de pré-EQ ... ils ne
  reviennent pas"): OUT K4's COPY K n is ui/kick.c `kick_copy_from` now, as SEL + ARP's paste (kpx PRE EQ / SUB SPLIT and
  kx2 TOK / TAIL GATE with the rest; before, COPY K n left those two). Scenario kickcopy (pxlow, xo).
- Copies with SEL held only (29 Nov 2026, FLEXOR: "il faut que SEL soit appuyé et non pas latché (double cliqué) ça
  évitera les fausses copies"): main.c's SEL + ARP (kick_clip, drop_clip, perc_clip) and SEL + SEQ (pat_copy_paste) on
  `sel_now` (the physical SEL; btn carries B_SEL while locked); locked, they say COPY HOLD SEL and do nothing. Probe
  clipk; scenario copyhold. The same day (FLEXOR: "ok pour sel save, et les raccourcis sel + rec dans seq et
  effects"): SEL + SAVE (undo; locked: SAVE HOLD SEL, no save either) and SEL + REC on SEQ, EFFECTS, a kick's FX (REC
  HOLD SEL). The others (SEL + ENV, PRESETS, FX, SELECT) left as they are: PRD §12, "to settle one day".
- A PRESET tab first (29 Nov 2026, FLEXOR: "le même principe du préset qui prend le premier carré du premier onglet ...
  un onglet uniquement préset ... si pas de place dans les onglets de kick, mettre juste un p"): ui/kick.c KSECTS 8, the
  first section "P" {KP_PRESET} (ATTACK from CLICK: 7 8 3 4 30 33; ui.kpos[8]); EXPERT's drums the first section
  "PRESET" (ui/perc.c PSECT_*, pg 3 = BEGINNER's page PRESET FX LEVEL DECAY, ui.ppage `PP_PRESET_PAGE` 10, `perc_algo`
  every part in the sections' order), app_ui_init opens the drums on it; the snare's eight tabs pad 1 gap 1. The kick
  scenarios' SELECT counts from the opening one more (P), the drums' ALGORITHM counts one more (PRESET).
- SONG › DROP and BUILD (29 Nov 2026, FLEXOR: "supprime le tempo rise dans ENV > Build, remplace le par Build kick et a
  la place du build kick tu met le crash, et a la place du crash tu mets drop break ... after drop patern ... after drop
  break"): DROP (tpage 2) K1 BUILD, K2 AFTER DROP PATTERN (set.drop_after), K3 AFTER DROP KICK (FLEXOR: "met after drop kick
  sur k3 dans drop"; track.c `drop_akick`, set.drop_accel's byte AKICK_TAG 0xA0 | 0 SAME .. 20, untagged SAME; at the
  drop in place of the BUILD KICK's return, before track_dropped; RESET DROP SAME), K4 AFTER DROP BREAK
  (set.drop_brk), PRESETS CRASH (set.drop_crash, main.c's EN_PRESET); BUILD (tpage 4) PRESETS BUILD KICK
  (set.drop_kick); TEMPO RISE gone (main.c's ramp block removed; its byte AFTER DROP KICK's, in dm_put's m[9]). The foot AFTER PAT / AFTER BRK (KN_TRK), DROP BANK's K4 AFTER PAT. Probe dkick; scenarios dropkick, dropnext,
  loaftest.
- SEQ › STEP (29 Nov 2026, FLEXOR: "à la fin du séquenceur une fonction pour jouer, quand le break est sur pause, une
  séquence de break avec les touches blanches en mode step by step avec la dernière touche noire qui devient une
  fonction REST uniquement dans ce mode"): SELECT's last view, after GROOVE (GROOVE's SELECT right goes there, its
  right round to BAR): common.c `SV_STEP` 3 (ui.seqv; slices_page true there), seq.c `step_entry` (STEP and stopped),
  `step_write` (st[k][0] at `rec_step`, REC's stopped step entry's cursor, then the next; undo UNDO_STEP), `step_value` /
  `step_turn` (K1 STEP, K2 SLICE REST / LOOP / 1-16, K3 ROLL, K4 CLEAR five detents right: every step 1, the loop, no
  roll; a white key still held: K2 / K3 its step, `step_tgt`; keys.c key_tuned leaves the key's own knobs there),
  `sv_step_picture`; main.c: the white keys write while step_entry(), BK[10] a REST (stripped from kdn, lit; a REST is no new hit: the
  slice before rings on, so slice + REST + REST is a 3/16, drawn joined to it while GATE is off), ALGORITHM
  the step. Probes seqv (the old reckey's place) recstep (recfn's) bs4 sroll0; scenario stepbrk. A step's ROLL (FLEXOR:
  "un roll 3/16 assigné à un step"): brk_step_t.rsv[0] BRK_SROLL_* (OFF 1/4 3/16 1/8 3/32 1/8T 1/16 1/16T 1/32 1/64),
  brk.c `sr_slice` / `sr_len` / `sr_left` (step_len() x the rate's 16ths; on through a REST: on_step's `sr_keep`; any
  other step, a key, a stop, VINYL end it), app.c `sroll_of` / `sroll_set` (steps.b[pi][168..183] a nibble a step, 166-167
  'R' 'L'), seq.c SROLL_NAME, a white dot on a step with one (FLEXOR: "un petit point visible ... pour vérifier, passer
  dessus": the outline on it, step_say names its rate; K3 too); engine test test_step_roll. Image 576,868 B (~4.7 KB left).
- The drop at the loop's end (29 Nov 2026, FLEXOR: "le moment où il s'active c'est toujours à la fin d'un break, jamais
  au milieu, donc après le 16ème pas"): app.c `loop_len16` (32 16ths, BREAK TIME HALF 64); the render's `lpos` / `lend`
  (the drums' idx, from the pattern's start, as the break's step): build_wait starts a build only on the bar where
  (lpos + 16 x bars) % loop is 0 (a 1-bar build on the loop's second bar), b_rew on `lend` (the build's end, b_drop: SEL
  + ENV again in a build, or no build); main.c `build_last_bar` (pat_pos) and `loop_last16` (the drop's kick in ahead).
  The says: BUILD, DROP AT LOOP END / DROP AT LOOP END. Scenarios dropkick buildroll dropbreak dropkpick tutorial
  re-timed.
- The tabs the screen's width (29 Nov 2026, FLEXOR: "ajuster les onglets en haut pour qu'ils prennent toute la place de
  gauche a droite de l'écran (hors edit) et peut-être optimiser certains noms d'onglets"): main.c `tabs_row` (the row
  from x to TABS_R 238, the room shared out as the tabs' padding, gap 2 or 1; the longer names when they fit with 2 px a
  side) on LIVE, SYSTEM (`glo_tabs`), ARP (`OPAGE_LONG`: BLACK, SEL BLACK, HOME K4 in full without the REC tabs), SONG,
  MIX and PATTERN; the KICK and drums' tabs (EDIT) and the FX page's slots as before.
- BRKCORE, named SHRED on the screen and in the docs (29 Nov 2026, FLEXOR: "trouver un autre nom"; the black keys SHR, the
  move, and SCH, the scheme on / off, POLY's switch since 1 Dec 2026) (29 Nov 2026, a TEST, FLEXOR: "des effets ou des schémas de breaks tout droits venus du breakcore"; after his
  BREAKCORE LAB https://claude.ai/artifact/1XEvCUYkWybAtdshzKz4Sv, store `bclab/choix`, "sans énormément de
  convictions": DRILL BURST and REVERSE kept, SNARE RUSH no; then "envoie un test comme si j'avais dit oui à tout"):
  HOME's tab after CHAOS+, the CHAOS page's third part (ui.chpg 2; HOME: CHAOS, CHAOS+, BRKCORE, PERFORM; the tabs
  PERFORM GEN SPLIT CHAOS CHAOS+ BRKCORE, GENERATOR in full where it fits), global.c `BC_*`, chaos_value / chaos_turn /
  draw_chaos / `bc_print` for chpg 2. dsp brk.c `brk_bcore` (scheme | move << 8 | every << 16, app.c chaos_push from
  set2.bc[4]), `BC_SEG` / `BC_SCH` / `BC_MOVE` (a byte a 16th: kind bits 0-2 hold K S H G L silence stop, code 3-6 a
  BRK_SROLL_* roll or 10 rise, 11 rush, 12 dive, 13 / 14 octave, 15 cut, bit 7 reversed; made by the session's gen.py
  from the lab's patterns; every scheme a whole number of bars: VENETIAN 7 two 7/4 phrases and an 8-step fill, ODD 5/8
  three bars and a 5/8 bar with its fill, 64 steps each, FLEXOR: "les schemes font se décaler le break par rapport au
  kick"), `bc_at` (a move over the bar's last 16ths when fired by `brk_bcore_fire` or EVERY; the
  scheme otherwise, from the pattern's start), `bc_step` (the roles by the Slice Map, `bc_role`), the rolls' `sr_dp` /
  `sr_acc`, the tape stop's `bc_tape` / `bc_tdec` (back to 1 at the pattern's own 16th: a TAPE STOP move
  with the scheme off left the break stopped until the TEST after 0.9.103-test21, FLEXOR: "le son ne suit pas"); `brk_bcore_peek` for PRINT. `BKF_BRC` (SHR) then `BKF_SCH` last in BKF_* (the K3
  left-of-R8 scenarios one more each, and chaos's HOME count). Six schemes (FLEXOR: DRILL, VENETIAN 7, TAPE STOP, EVENT
  128 out): AMEN CUT RUSH ODD 5/8 REVERSE HALF DOUBLE STUTTER, BC_SCH four bars each, every bar 16 16ths (gen.py asserts it: AMEN CUT's last bar was 17 until
  the TEST after 0.9.103-test20, FLEXOR: "le amen cut décalait"); set2.bc[3] `BC_TAG` 0x80 | bit 0
  `bc_off` (SCH: the scheme off, kept; K1 turned or PRINT on again); untagged (a TEST's ten) remapped by app.c `bc_fix`
  at load. Probe bcoff. Image 580,216 B (~1.3 KB left). Probes bcsch bcmove bcmv; engine test test_bcore;
  scenario brkcore. Image 579,936 B (~1.6 KB left). FLEXOR to say what stays.
  Eight more schemes (30 Nov 2026, FLEXOR: "des presets un peu comme amen cut ... un style de break un peu agressif
  qui fait vraiment varier le break de base"), on the loop's own slices (gen.py's L): HARD CUT SKIPPY FLIP STABS DOUBLE
  PITCH JUMP KICK PUSH SNARE SPRAY (BRK_BC_SCHEMES 14; BC_SCH uint16_t, BC_SEG past 255).
  The schemes POLY's presets (1 Dec 2026, FLEXOR: "que la fonction schemes soit retirée et adaptée au séquenceur plutôt
  qu'il y ait deux schemes ... dans l'onglet shred, il n'y ait pas de double"): SHRED K1 MOVE (set2.bc[1]), K2 EVERY
  (bc[2]), PRESETS nothing (PRINT, bc_print, gone); app.c chaos_push sends no scheme (set2.bc[0] kept, unread; a saved
  scheme on became its POLY preset once: `bc_to_poly`, bc[3] bit 1); the engine's scheme code and tables stay (POLY's
  presets read them, `brk_bcore_scheme`). The SCH key POLY off / on as PLY (main.c, pads.c bkf_lit), passed over in
  ovl.c's three pickers (a key set to it keeps working); the K3 left-of-R8 scenarios one fewer.
- POLY (30 Nov 2026, a TEST, FLEXOR: "rajoute le contenu de mathcore ... on appellera ça chaos ... enleve le "live"
  ... dans HOME"; POLY his pick; AMEN20 164 out for the room, his pick: six breaks; the euclidean lanes of that day
  replaced 1 Dec 2026, FLEXOR: "on va aller dans une direction différente de mathcore, dans l'onglet poly tu va mettre
  un séquenceur comme dans SEQ et me laisser placer chaque drum de break sur 16 pas ... longueurs réglables de 16, 32
  et 64 seulement ... une touche noire pour désactiver POLY comme le chaos ... un system de 16 patterns indépendants des
  patterns de SEQ"): the CHAOS page's fourth part (ui.chpg 3, after SHRED; HOME's tabs PERFORM GEN SPLIT CHAOS CHAOS+
  SHRED POLY, no LIVE label: main.c's tab row from x 2 on HOME_PG). Three lanes of steps of the Slice Map's roles, K S
  H (dsp brk.c `brk_poly` length code 0..2 | RATE << 2, `brk_poly_steps` a lane's 64 bits in two words, `brk_poly_mix`
  ON | GAPS << 1 | VARY << 8, `pl_step` in on_step after SHRED's scheme, a SHRED move winning; the snare first, then
  the kick, then the hat; GAPS HOLD a step with on 0, BREAK the pattern's). app.c `pl_pat_t` (32 B: st[3][8], len, rate,
  vary, gaps), set2.pl[PL_PATS 16] / pl_cur / pl_off (bit 0, the PLY key), `poly_now`, `poly_heard`, `pl_empty`,
  `poly_push` (chaos_push calls it); set2's ptest[17] the 30 Nov TEST's bytes, unread. global.c `poly_*`: rows as SEQ's
  lanes (ui.plane lane * 4 + bar, PL_MIX 12; `pl_row`, ALGORITHM `poly_row_turn`), white keys `poly_key` (common.c
  slices_page false there, seq.c keys_lit `poly_keys_lit`), K1 LENGTH (longer: new bars a copy when empty), K2 HITS (the
  lane rewritten evenly), K3 ROTATE, K4 RATE; MIX K1 VARY, K2 GAPS, K3 CLEAR (K4 left since 2 Dec 2026, K3 PICK), K4 COPY (five detents right, to the next
  pattern); PRESETS P1-P16 (`pl_next`, in at the bar's last 16th: `poly_frame`); an edit turns POLY on again.
  CHAOS and CHAOS+ on POLY's hits (1 Dec 2026, FLEXOR: "rendre les paramètres de chaos + effectifs sur le poly ... des
  variations équilibrées pour faire varier le live"): on_step's ch_apply runs on them as on the pattern's (it did from
  the start: CHAOS+ alone does nothing, CHAOS's AMOUNT or ROLLS must be up); MATH (and SHIFT, WHERE) on the lanes'
  position `pp` before pl_step. Engine test test_poly (ROLLS, MATH).
  Built-in presets (1 Dec 2026, FLEXOR: "garder une forme de presets dans le poly, c'est vachement important d'avoir des
  presets fournis ... comme une roue, ça revient à son point de départ"): app.c `PL_PRE[PL_NPRE 12]` (AMEN TWO STEP
  JUNGLE BREAKBEAT HALFTIME GABBER 3:3:2 STUTTER TRIPLETS BROKEN DRILL ROLLER; append, never reorder: pl_cur 16 + n is
  saved), PRESETS' wheel `PL_WHEEL` (P1-P16 then the presets, round both ways), `pl_now` (a preset played from RAM
  `pl_scr`, loaded when picked: edits heard, not saved), `pl_name`; MIX's CLEAR on a preset puts it back, COPY puts it
  in the first empty pattern (none: NO EMPTY PATTERN). Scenario poly (ppat 16 AMEN, 27 ROLLER).
  Every lane 32 steps to start (1 Dec 2026, FLEXOR: "la taille par défaut de tous les patterns et presets de poly sera
  32 steps pour faire l'équivalent d'un break entier"): app.c `pl_norm` (set2_defaults and after the load: a pattern
  with no step and every lane 16, a TEST's zeros or new, 32), `pl_blank` (CLEAR), the presets 32 (PL_PRE's bar 2 0:
  bar 1 again).
  `BKF_PLY` last in BKF_* (after SCH; the K3 left-of-R8 scenarios one more each). Probes plrow ppat plk pls plh (LENGTH *
  1000 + steps on) ploff; scenario poly (chaos's HOME count one more); engine test test_poly. Image 552,864 B. FLEXOR to
  say what next (per-step settings, which slice of a role).
  The LOOP lane and the FX row (1 Dec 2026, with the schemes): dsp brk.c lane 3 LOOP (kind 5, the loop's own slice),
  `brk_poly(4, len)` the FX row's length, `brk_poly_fx(w, 4 bytes)` its 64 bytes (BRKCORE tokens' code bits 3-6 and
  reverse bit 7; bits 0-2 6 REST, 7 STOP); `pl_tok` makes each 16th a token (snare, kick, hat, loop; an effect on an
  empty step on the loop's own; VARY's ghost kind 4, not cut since 5 Dec 2026: FLEXOR heard "des micro-coupures", the cut left the
  rest of the 16th silent; engine test pl_holes); a reversed voice playing runs on backwards too (6 Dec 2026, FLEXOR: "des micro coupures ... chaos, break seq, vary": voice_start_in's wrap on both ways, the end's backwards branch round the break; it stopped at its slice's start, a hole while BRK SEQ held the step or pitched up; engine test pl_rev_holes; CHAOS+ COLOR CUT's quarter is the cut it means) played through `bc_step` with the scheme's REST / STOP handling
  (the BRKCORE block leaves the tape alone while POLY is on). app.c `plx_t` (l[8], fx[64], len[2], rate, tag PLX_TAG)
  in set2.plx[16] after pl_off (an older save's: pl_norm makes them as long as the pattern), `plx_scr`, `plx_now`;
  `PL_NSCH` 14 schemes after PL_PRE (PL_WHEEL 42: ppat 28 AMEN CUT .. 41 SNARE SPRAY; `PL_SCH_NAME`, STUTTER 2), loaded
  64 steps from brk_bcore_scheme (G a SNARE step cut). global.c: lanes 0-4 (K S H L FX), ui.plane lane * 4 + bar,
  PL_MIX 20, ALGORITHM bar by bar (`poly_row_turn`'s order; each bar's MIX after its lanes since 2 Dec 2026, FLEXOR: no scrolling down to reach it, `pl_dbar` the bar it came from; MIX drawn as a stage of its own, FLEXOR: "un autre étage reconnaissable": an amber rule, a band 31 rows high (the lanes 19 each), four framed cells on the four beats' columns, VARY GAPS PICK (PUT on the FX row) CLR / CPY, the name small on top and the value under it, centred; FLEXOR: "rien n'est cadré"), the page one bar of every lane (`pl_dbar`, BAR n/N), the FX
  row's K2 the effect its keys put (`pl_fxsel`, `PL_FX_NAME` / `PL_FX_V`), letters `pl_fx_mark`; `pl_kname` the knobs'
  names. Probes pll plfx; scenario poly (the schemes, the FX row's key); engine test (LOOP + FX rolls). Image 555,344 B.
  Named BRK SEQ on the screen and in the docs (1 Dec 2026, FLEXOR: "Appelle l'onglet poly BRK SEQ"; the code keeps poly /
  pl_*), its black key BSQ (BKF_PLY; SCH the same). Its patterns BP1-BP16 (1 Dec 2026, FLEXOR: "pour break pattern"; app.c pl_name).
  Right after SPLIT (1 Dec 2026, FLEXOR: "Mets l'onglet BRK SEQ juste après SPLIT"): HOME's tabs PERFORM GEN SPLIT BRK
  SEQ CHAOS CHAOS+ SHRED; main.c `home_pos` / `home_go` / `home_next` (HOME's and the VST's SELECT round, BEGINNER
  without SPLIT, the TUTORIAL the first three), ui.chpg unchanged (3 BRK SEQ). The HOME counts in scenarios chaos,
  chaosplus, chskey, backup, brkcore, poly.
  Lanes 1-15 steps too (2 Dec 2026, FLEXOR: "d'autres nombres de step que 16, 32 et 64, mais seulement en dessous de 16
  ... ajusté pour faire toute la longueur de l'écran"): the LENGTH code 0 16, 1 32, 2 64 (as saved), 0x80 | n (app.c
  `pl_steps` / `pl_code`); the engine's brk_poly takes the steps (bits 0-6, 0: 16) | RATE << 8; K1 1 .. 15 16 32 64;
  a lane under 16 drawn across the width (poly_strip), its keys 1 .. n; the copy of the bars only from 16 up.
  The page to see it all (1 Dec 2026, FLEXOR: "le but, c'est de tout voir"): common.c `PL_PAGE`; screen.c draw_wave 20
  rows there (44..63), the grid 64..205 in three strips (draw_poly; the line P1 / ON / NEXT with BAR n/N at the right
  at y 65, above every row's outline, PRESET left out and NEXT as > when it would not fit; lanes 21 rows from y 79, then
  MIX with VARY, GAPS and on the FX row PUT and its effect), the foot its cards alone, no black keys' row: 34 rows at
  206, cv_oy -14 (FLEXOR: the cards down to the screen's bottom, 207..239); main.c redraws wave, blocks and foot when PL_PAGE changes.
  SEL + ALGORITHM the break there (1 Dec 2026, FLEXOR; main.c sel_bt_page leaves PL_PAGE out: no BREAK TIME).
  PICK (2 Dec 2026, FLEXOR: "un break scheme a tendance a jouer seulement les premières mesures du break ... plus de
  versatilité"): a K S H G token took bc_role's slice, the role's first (G its last snare); MIX K3 PICK, brk_poly_mix
  bits 2-3 (brk.h BRK_PL_PICKS), dsp brk.c `bc_pick` in on_step's POLY branch: FIRST (0, as ever, older saves), FOLLOW
  (the role's last at or before the break's own slice at that step), CYCLE (`cyc[]` from the pattern's start), RANDOM
  (ch_hash of the pattern's 16th); app.c `pl_pick` / `pl_pick_put`: BP1-BP16 in pl_pat_t.gaps bits 1-2, the presets'
  one set2.plpk; FOLLOW to start (FLEXOR: "j'aime bien le pick follow": pl_blank, a new pattern in pl_norm, set2_defaults' plpk; a saved one kept). MIX K4 CLEAR five detents left, COPY five right (K3 CLEAR until then). Probe plpick; scenario poly;
  engine test (FIRST one kick slice, the others both).
  More presets (3 Dec 2026, FLEXOR: "des presets de sequence de break et de schemes ... simples et efficaces, des
  classiques"): app.c `PL_NEW[PL_NNEW 14]` (BOOM BAP FOUR FLOOR DEMBOW FOOTWORK SPEEDCORE BREAKCORE, then with an FX row's
  runs: END ROLL REV END TAPE END SNARE BUILD CHOPPED OCT JUMP DIVE OUT STUTTER END; each bar written out, 32 steps),
  saved as codes after the schemes (pl_cur 42 ..: no saved code moves; append, never reorder) but on the wheel after the
  first twelve: `pl_ord` (a place to a code), `pl_pos`, `pl_turn` (PRESETS, REC + ALGORITHM, the drop's pick), LOAD
  walks the same order. Scenario poly (BP1 left 40: AMEN; ppat 42 BOOM BAP, 48 END ROLL).
  LOAD (2 Dec 2026, FLEXOR: "assigner un preset au pattern sur lequel je me trouve ... et ensuite le modifier"): the FX
  row's K4 (PL_NAME[2][3]), global.c `pl_load_turn` / `pl_load_name`: BP1-BP16 only, each detent `pl_pre_load` of preset
  or scheme pl_ld - 1 into set2.pl / plx (its PICK kept), 0 OWN the copy `pl_ld_p` / `pl_ld_x` taken at the first LOAD on
  that pattern (`pl_ld_at`, RAM). RESET › BREAK PATTERNS (track.c RST_BPAT, after SPLITS): BP1-BP16 pl_blank. Scenario
  poly.
  BREAK TIME HALF (2 Dec 2026, FLEXOR: "le séquenceur de break suive son rythme, indépendamment du reste"): its
  place in the break's own 16ths, (steps_total - pat_org) >> 1 (dsp brk.c on_step's `pp`; on_step runs every other
  16th then: the odd steps were never heard), a STOP's fall and every step ROLL (`bl`, SEQ's too) in the break's 16ths;
  global.c pl_step_now and poly_frame the same; the drums keep the tempo's. Engine test (a kick on every odd step).
  HALF FAST, BREAK TIME's third (2 Dec 2026, FLEXOR: "remettre le fonctionnement original avant correction mais comme
  une option"): bk[BK_BHALF] 3 (bit 0 the half time: an older firmware reads HALF), the break as HALF but BRK SEQ, its
  rolls and STOP and a SEQ step's ROLL in the tempo's 16ths as before (brk_half_time(3), brk.c `p_bslow` 0; global.c
  `bt_mode`, `BT_NAME`, `bt_seq_half`, `bt_bpos` since DOUBLE): twice as fast, one step in two heard. Probe bhalf 0 / 1 / 3; scenario breaktime;
  engine test (the odd steps never heard).
  DOUBLE, BREAK TIME's fourth (13 Dec 2026, FLEXOR: "rajoute une 4eme option pour le break time : DOUBLE"): bk[BK_BHALF]
  2 (an older firmware reads NORMAL), turned after HALF FAST (global.c `BT_B` {0, 1, 3, 2}, BT_NAME's fourth, bt_mode 3);
  the break at twice the tempo: dsp brk.c `p_bdbl`, on_step a second time at the 16th's middle (`dbl_p`: to_next <=
  step_in_len, which is half the 16th then; `dbl_h` 1 during it, steps_total the same 16th's), each step's ratio x2 and
  gate half (`bpos` / `bfac`: BRK SEQ's place 2 x the 16th + dbl_h, the rolls, STOP, ON 5+13 in the break's own steps;
  SHRED's moves on the tempo's 16ths); the drums, the clock and the swing at the tempo; brk_sync and the keys' snap read
  the 16th as 2 x step_in_len; app.c loop_len16 16 (the break's loop one bar of the tempo), global.c `bt_bpos` (BRK SEQ's
  place in the UI), main.c break_poll's step half. Probe bhalf 2; scenarios breaktime (g_breaktime_double.wav), btmkey;
  engine test test_double_time (32-33 break steps a bar, none skipped).
- SEQ's tabs and BRK SEQ by pattern (3 Dec 2026, FLEXOR: "dans le séquenceur ... un onglet avec le séquenceur du kick
  synthétisé ... et le séquenceur de break comme dans break seq, tous superposés dans un seul onglet. avec un systeme de
  break patterns assignables a chaque pattern classique. Le haut de l'écran affiche désormais P0 + BP0. Colore le
  séquenceur de l'onglet full ... pareil pour les couleurs du séquenceur de break"; his pick "SEQ + BRK SEQ seulement mais
  tu supprime full et tu le remplace par drum que tu nommera full ... et tu met groove tout a la fin des onglets"; FULL's
  rule "une barre horizontale de deux lignes de pixels, la ligne du haut avec la couleur du drum du haut, et la ligne du
  bas avec la couleur de drum du bas"; CHAOS, CHAOS+, SHRED stay on HOME, FLEXOR: "on change pas le menu home pour
  l'instant"): PATTERN's tabs P1+BP1 BAR LANE FULL STEP BRK SEQ GROOVE (seq.c `pat_tab_pos` / `pat_tab_go` /
  seq_view_turn, SELECT on PG_SEQ, GROOVE and PL_PAGE; main.c draw_tabs: no PATTERN label, the long names when they fit,
  else the first in full and BSQ GRV); FULL the drums alone (seq.c brk_shown always 0: the grid never shows the
  break's rows, set.brkv kept for an older firmware; seq_view_set(1)), each drum in common.c `DR_COL` (moved from
  seq.c), two lines between two drums; BRK SEQ (PG_CHAOS chpg 3) PATTERN's: HOME_PG leaves it out, dom_name PATTERN, the
  SEQ LED, SEQ there goes HOME as on SEQ, home_pos / home_go / home_next six tabs (PERFORM GEN SPLIT CHAOS CHAOS+ SHRED);
  KICK+BRK (the pattern's kick lane over BRK SEQ's, `ui.plk`) in 0.9.117-0.9.118 only (4 Dec 2026, FLEXOR: "enlève le
  kick plus break seq ... on va garder juste le séquenceur de break dans la page SEQ"); then BRK SEQ itself back on
  HOME, its last tab (4 Dec 2026, FLEXOR: "remets le séquenceur de break ... dans le menu home ... tout à la fin"):
  PATTERN's tabs P1+BP1 BAR LANE FULL STEP GROOVE (seq.c PAT_TABS 5), HOME PERFORM GEN SPLIT CHAOS CHAOS+ SHRED BRK SEQ
  (main.c HOME_N 7, home_pos 6 = chpg 3; BEGINNER without SPLIT nor BRK SEQ), HOME_PG all of PG_CHAOS, SEQ there goes to
  SEQ, the HOME LED; the scenarios reach it with six HOME presses from PERFORM; BRK SEQ's K S H in
  DR_COL, L green, FX violet. set2.pbp[64] (1 + the BRK SEQ code, 0 none) each pattern's own: app.c `pl_assign` as one is
  picked (poly_preset_turn, poly_frame, MIX's COPY, drop_ppick_in), main.c `pbp_poll` each frame puts a pattern's back as
  it comes in (none: the one playing stays), `pbp_drop`: a pick for the drop goes on the pattern the drop brings; SEL +
  SEQ copies it (seq.c clip_pbp). GROOVE K1 SWING, K2 FOLLOW (BREAK ROWS gone). BEGINNER (FLEXOR: "le séquenceur de break n'est pas dans le mode
  débutant ... il n'a pas a y être"): no BRK SEQ tab (seq.c `pat_tab_ok`, draw_tabs six), the first tab P1
  alone. FULL's rules across the steps only (FLEXOR: "être de la taille des 16 steps du séquenceur suffit"). SETUP's K3
  MODE lit (FLEXOR: "insister visuellement sur l'endroit dans GLO où changer de mode de complexité (surligner)"): its
  line on C_HI (global.c), its foot card framed (main.c draw_foot, fc_ctx 3). Probe pbp; scenario seqbsq;
  brkview rewritten (FULL, GROOVE); the HOME and SEQ counts in poly reclayer dropppat domains seqfollow chaos chskey
  backup chaosplus stepbrk brkcore recounted. The VST: STEP its own view (lb_view 7), BRK SEQ its grid on
  HOME (lb_bseq), neither a SeqPanel.
- NTE (8 Dec 2026, FLEXOR: "une touche noire qui me permette de changer la hauteur des notes pour jouer une autre note,
  donc avec un latch ou pas, et avec des notes assignables ... plusieurs black keys avec ... plusieurs notes
  différentes. Tout comme je peux mettre plusieurs harpes"): `BKF_NTE` last in BKF_* (BKF_N 50; BK_GRID's last cell,
  DRUMS row after BMX; the K3 left-of-R8 scenarios one more: sculptkeys octkeys drumkeys xsbkey peqkey drumkill). Each
  key its own, as the ARP keys: set2.nte[14] (appended after uname; [0] NTE_TAG 0xE7, [1 + j] NOTE + 24 in bits 0-5,
  TARGET bits 6-7 NT_KICK / NT_BREAK / NT_BOTH, [12..13] LATCH a bit a key; untagged +12 KICK no LATCH): app.c
  `ntk_note` / `ntk_tgt` / `ntk_latch` / `ntk_set` / `ntk_set_latch`. pads.c `nte_held` / `nte_lat` (one latched at a
  time) / `nte_ord` (the last pressed held sounds, else the latched one), `ntk_key`, `nte_poll` each frame (main.c's
  key loop): `nte_cur`, app.c `nte_kf` (the render multiplies every kick hit's kpm by it before kick_pitches) and
  `nte_bs` (brk_pitch(set.pitch + nte_bs), settings_apply too); `ntk_is` (any layer: a key no longer NTE drops its
  latch). Held: K1 NOTE, K2 TARGET, K4 LATCH (K3 the page's); lit by key (`ntk_on`, the four lit loops). Probes ntcur
  ntkf ntbs ntfoc; scenario notekeys. In the VST (lbcore lb_key_knobs: the key's NOTE, TARGET, LATCH); not yet in
  VST-X.
- A held step's setting puts the step (8 Dec 2026, FLEXOR: "quand je change de note sur une step et qu'il n'y a pas de
  tuile posée dessus ... poser une note, ça compte comme si j'avais posé une step"): seq.c `held_step_on` in lane_knob's
  NOTE, HH / OH, HITS / COND / NUDGE branches (the step on, its key's release no toggle as ever). The same day (FLEXOR: "qu'on voit les
  notes qu'on a posées même s'il n'y a pas de step dessus"): a step off shows its settings dimmed where they differ
  from the start, sv_cell (BAR) and sv_lane_picture's rows (LANE). Scenario stepnote.
- A pattern picked plays out the one playing (2 Dec 2026, FLEXOR: "si le pattern en cours fait un certain nombre de step,
  aller au bout des steps pour changer de pattern"): app.c `pat_next_full` (set by seq.c pattern_pick and the Studio's
  pick, cleared by a track's item), seq.c `pat_full16` (the break's loop, loop_len16, or the longest drum lane, 16 / 32 /
  64), main.c's pat_next switch on st.pat_pos then; a track keeps the break's loop end (its loops counted so). Scenario
  patfull.
- WRECK (2 Dec 2026, FLEXOR: "ok pour les distos envoie dans le test et fais une page d'écoute après. N'y a il pas
  d'autres types de drive"; the D+ TYPEs of 0.9.108 changed nothing at his kick 12's levels, D+ DRIVE at its bottom):
  KICK › DIST (KP_WRECK, part KP_PART_WRK = KP_BASE + 28, the chip WRECK; after D ENV since the same day), a stage of its own after TERROR 2, before the SUB SPLIT's lows come back: kick.h `kick_wr_t`
  {type, amt, tone, mix}, `KICK_WR_*` OFF DECIMATE BITS SUB OCT RING STAGES BIAS TAPE DIODE, `kick_set_wr` (app.c
  klab_send); kick.c kc_t wtype / wa / wmix / wg / wk / wk2 / wb / wlev, kv_t w* (kv_hit clears them), if / else (no
  switch: .ram_text); OFF or MIX 0 bit for bit. Each kick memory's in set2.kwr[20] (`KICK_MEMS`; kick_copy_from copies,
  a built-in PRESET, RESET KICK clear, kx2_defaults (ALL KICKS, RESET ALL) clears all); ui/kick.c `wr_value` /
  `wr_norm` / `wr_turn` (`WR_NAME`; from OFF: AMOUNT 50, TONE 50, MIX 100). Host `kset wr.type|wr.amt|wr.tone|wr.mix`;
  probes wrtype wramt; scenario wreck (prexsub's ALGORITHM count); engine test (MIX 0 bit for bit, each type another
  kick). In the VST's .lbkick blobs (sy_kick_t wr). Image 563,824 B, RAM code 35,584 B.
- MB DRIVE out (9 Dec 2026, FLEXOR: "enlève le mb drive"): no DIST part (KSECT's DIST row eight: DIST WT D+ SCR HARM
  XSUB D ENV WRECK), no engine (kick.c kpost gone), set2.kps mb[4] unread; KP_MBD and its part (KP_PART_PS + 3, ed_kpart
  refuses it) kept as numbers; BKF_MBD kept as a code (saved keys): out of BK_GRID (an empty cell), a key still set to it
  does nothing, unlit. Scenarios sculptkeys xsbkey peqkey breakmix (K3 one fewer), kickpost, prexsub recounted. Out of the
  VST (its 0.9.129); VST-X keeps its own (FLEXOR to say).
- HARMONICS, DRIVE ENV, MB DRIVE; KICK › EQ (2 Dec 2026, FLEXOR: "let's go pour les 4", after "les pre eq ... ça a été
  game changer": shape what goes into the distortion and what comes out; then "crée carrément un onglet EQ ... avec le pre
  eq et l'eq basique, en les séparant bien ... tous les réglages d'une fréquence ensemble"): DIST DISTO D+ SCR HARM XSUB
  D ENV WRECK MB DRV. HARMONICS (KP_HARM, part KP_PART_PS + 4: 2ND 3RD 4TH 5TH -100..100, Chebyshev of the input at its
  level followed, kv_tick after the PRE EQ, before the SUB SPLIT; `hen` / `hdc`); DRIVE ENV (KP_DENV, + 5: MODE OFF /
  ATTACK / TAIL, DEPTH, TIME 10 ms .. 1 s, TARGET ALL / DRIVE / DISTO: the drive's factor 1 + 4a down to its inverse or
  back, `dm`, de_d / de_x); MB DRIVE (KP_MBD, + 3: LOW MID HIGH drives, SPLIT 60 .. 600 Hz, MID to 5 x it; kick.c `kpost`,
  after the voices from flash: kick_render and the four pictures, not kv_tick's RAM). The section EQ (KS_EQ 5, KSECTS 9:
  P ATTACK BODY TAIL DIST EQ FX1 FX2 MORE; ui.kpos[9]): PRE L M H, a rule (ksect_row's `gap`, KS_EQ_SPLIT), then the KICK
  EQ (set.keq, brk_fx.c brk_fx_kick_eq) as EQ L / M / H (KP_EQL.., parts KP_PART_PS + 0..2, their names LOW MID HIGH:
  the header KICK EQ LOW): K1 DB (keq 0..2), K2 FREQ (keq 4 3 6), K3 Q (the MID's keq[5]; the shelves' set2.kps
  keq_q[2], 0.707 x 2^(q / 4), `brk_fx_set_kick_eq_q` from kick_apply, 0 as ever), K4 LEVEL (keq[7]); kpx_picture(post)
  their curve (shelves and bell, KICK EQ blue, PRE EQ orange). EQ B / EQ S out of MORE (PG_KEQ kept for the Studio's
  parts 11 / 12). A POST EQ (three bells in kpost) was in the first TEST only (FLEXOR: "si ils eq tous les deux après la
  disto c'est la même chose non ?"): kick_ps_t's `old[9]` its bytes, unread. Each kick's in set2.kps[20] (kick.h kick_ps_t;
  kick_set_ps from klab_send; COPY, a built-in PRESET, RESET KICK, ALL KICKS as WRECK); all 0 bit for bit. The picture's
  sig takes set2.kwr and kps (WRECK did not redraw it before). Host `kset ps.qN|mN|hN|eN`; probes psq0 psmb2 psh0 psde0
  psany keqlo; scenario kickpost (cross reorg kfxkick prereset peqkey prexsub kickknobs klab encfast wreck recounted).
  SRAM: kick.c's kp and perc.c's pp in one `brk_pic_mem` (never at once), OVL_LINE 256 -> 212 (JET reads 209 back):
  free 3,412 B (3,072 spare); image 567,512 B. Untested on the FM-1's CPU: MB DRIVE three soft clips a sample,
  HARMONICS one division.
- MIDI clock in without a Start (2 Dec 2026, issue #6, a player: Koala on an iPad and Ableton over USB, "bpm on fm1 flicker
  ... in 1 minute of playing it goes off beat"; the same on CHOPPAH, whose code it is; FLEXOR's own, started from the
  master, fine): the loop's phase (brk_sync every beat) only ran after FA / FB (`ext.run`), so a clock with no Start gave
  the tempo alone and drifted. app.c: transport(1) with a clock coming and no run sets `ext.pend` (and sends FA with CLOCK
  OUT): the next F8 starts the loop on itself, ext.n 0, run; a loop already playing when ticks come (FOLLOW turned on,
  the cable plugged in) takes them from brk_status play_pos (ext.n = play_pos x 6 + 3), nothing restarted; a clock gone
  250 ms clears run with its fit (its old count never jumps the loop). Probes extrun, clkerr (dsp brk.c `brk_sync_err`,
  thousandths of a 16th); scenario clocknostart (172 BPM, 1.5 ms of jitter: about -0.15 of a 16th, steady). The host's
  plat_midi_in_t24 is real time, not the script's: the simulator never fits the tempo (its EXT tempo stays as it was),
  only the phase is tested there. The BPM shown moving 0.1-0.2: the fit over an uneven USB / iPad clock, as it was.
  Then (3 Dec 2026, FLEXOR: "fais la correction ... qu'on en finisse"; the player on USB, FLEXOR on TRS, fine; SHRUB
  V1.59, which he follows well, read from its package: every tick stamped, queued, put at its sample + SYNC DELAY, the
  sequencer held to each): brk_sync each 8th (ext.n % 12; not a 16th: the swing moves the odd ones), the 8th's time in
  plat_ticks24's clock (`sync_t24`, the fit's `at` unrounded ms) and the render's age signed from plat_ticks24 (plat_ms's
  whole ms, unsigned, made an 8th the line put ahead of now ~4e9 ms old: that correction dropped, often with USB's
  uneven ticks); the 250 ms gap between the ticks' stamps (a main loop held while the clock ran restarted it all);
  the loop adopted at play_pos + its 16th's phase. SYSTEM › MIDI's CLOCK IN card SYNC +n MS (brk_sync_err). Untested
  on a USB clock by Claude (the host's stamps are real time): FLEXOR's FM-1 on USB, then the player's word.
- CLOCK IN X2 and /2 (3 Dec 2026, issue #7, a player: "an ext master running at 85 bpm ... while loaf runs double time";
  FLEXOR: "ok go pour le X2 et /2"): SYSTEM › MIDI K1 OFF / FOLLOW / FOLLOW X2 / FOLLOW /2, set.clk_in 0..3 (an older
  firmware follows 2 and 3 as FOLLOW); app.c `clk_mul` (the fitted tempo, or the VST's lb_hbpm, times 2 or 0.5: ext.bpm is
  the FM-1's tempo) and `clk_tp` (ticks a 16th: 6, X2 3, /2 12; the sync each 8th of the FM-1's, ext.n % 2tp; ext.n from
  play_pos x tp); a ratio turned: ext.run and the fit afresh. CLOCK OUT the FM-1's tempo. global.c CLK_IN_NAME. Probe
  clkin; scenario clockx2 (the simulator's frames give a steady offset growing with the ticks' rate, X1 the same at the
  same rate; a wrong ratio is never steady, so it holds clkerr between -0.2 and 1.2 16ths).
- Another firmware's saves (3 Dec 2026, issue #6, FLEXOR: "oui pour la protection des sauvegardes"; the player's kicks,
  claps and hats silent, no wave, after trying CHOPPAH: its settings share LOAF BREAKER's magic CHP7 and places): a
  mark, set2.ltok[2] ([0] 0x10..0xFF, never CHOPPAH's bta_on 0 / 1), made once at a SAVE (store_all) and copied into
  settings_t's unused bta_on and mel_vol; RESET ALL keeps it (set2_defaults). app_init: settings with SET_MAGIC but
  another mark than OBJ_KLAB's set2 has -> `st_alien`: the magic cleared (a new FM-1's start), every object read through
  app.c `lbs_size` / `lbs_load` refused this session (not OBJ_PANEL, OBJ_BLE: the drum samples), the store untouched
  until a SAVE; set2.lgrp the groups still another's (0x0F), cleared as each group is saved (grp_save, park_save: then
  klab_save at once). The screen says ANOTHER FIRMWARE'S SAVE / NOT READ: A FRESH START. Every new read of a store object
  in app.c goes through lbs_* (st_size / st_load are fm1-base's names on the device). No mark (a save before 0.9.113): read
  as before. The VST's fm1sync copies settings and OBJ_KLAB whole: their marks travel together. Probes alien lgrp ltok;
  the host's `alien_settings`; scenario alien.
- The rolls' presses (3 Dec 2026, FLEXOR: "les input des rolls sont incohérents", then in 0.9.114's TEST "plus aussi
  accurate qu'avant ... toujours pas fixé"): the real cause, there since CHOPPAH: a roll asked (`roll_arm`) began only
  in on_step's paths that triggered a hit; a step that plays none of its own (a slice two steps long: follow_slice -1,
  the pattern's step off, a REST, BRK SEQ's empty step, a chance missed, FREEZE / TAPE suppressed) returned first, so the
  roll waited one step more, or several: 1, 2, 3 steps late from one press to the next. dsp brk.c: on_step a wrapper
  round `on_step_in`: still armed after it, `roll_catch` begins the roll on that step from what sounds (the voice's
  slice and its place, `c->pos`; nothing sounding: the break's own audio at that step, voice_start). Quantised as
  before 0.9.114 (its start at once in a step's first half taken out: FLEXOR heard the rolls change, the step before's
  slice caught); `roll_tap`: let go before its step came, the roll for that one step, ended at the next on_step (the
  wrapper), the sequencer back there; let go once begun, at once as ever. Engine tests (quantised, a tap, a step with
  no hit). START (6 Dec 2026, FLEXOR: "un paramètre K2 sur les touches noires roll pour régler quand le roll s'active ...
  next grid"): each roll key's K2 (BRK FLT there 0.9.40-0.9.126: HOME's K2 still), NOW / NEXT GRID (the start, as ever) /
  NEXT 1/8 / NEXT BEAT, set.pads.rsv[1] (brk.h BRK_RS_TAG 0x80 | two bits a key, BRK_RS_*; untagged NEXT GRID); pads.c
  `RS_NAME`, `RS_ORD`, `roll_start_of` / `roll_start_turn`; dsp brk.c `roll_start` (the pressed pad's), pads_changed NOW
  roll_catch at once, on_step's wrapper holds an armed roll (`roll_hold`, suppressed() as while armed) until the break's
  next 8th / beat (step + 1 even / a multiple of 4). Probe rstart; scenarios pads kroll rollview; engine test (NOW step 2,
  NEXT 1/8 and NEXT BEAT from step 4).
- The VST's host tempo (3 Dec 2026, FLEXOR: "sur ableton mac le bpm ne se synchronise pas et ne s'actualise pas
  correctement avec la vst ... pour tous les supports imaginables"): the core fitted the tempo from the host clock's
  ticks stamped by the PC's wall clock (plat_ticks24 on the host): stopped it kept its own tempo, at a start it played
  two beats at the old one (48 ticks before a fit; nearly a 16th ahead, back in 1.5 s), uneven callbacks moved it, a
  bounce faster than real time could not fit at all. LB_BIG only (the FM-1's image the same): app.c `lb_hbpm` (lbcore
  lb_host_tempo, every block, playing or stopped, SYNC on) set as the engine's tempo in app_loop, no fit; each tick's
  frame (`lb_tk_ring`, pushed by lbcore's lb_midi_in at lb_frames, lb_audio's count) its time: the 250 ms gap and
  the sync's age (`sync_fr`) in the core's own samples.
- The VST's own outputs (3 Dec 2026, FLEXOR: "met tout"): LB_BIG only (the FM-1's image the same): app.c `lb_stem[3]
  [APP_BLOCK]` KICK, DRUMS, BREAK, each as it goes into the chain (the kick after its KICK EQ / FX and the drums' filter,
  the drums after it, the break after HOME's DJ filter: dsp brk_fx.c `brk_fx_tap`, fx_samples writing x there), the GAP's
  gating on them too, at the main's scale (gain / 8388608); the main output untouched. lbcore reads them (lb_audio_ex).
- SEL / REC + OCT- / OCT+ (2 Dec 2026, FLEXOR: "pour sel + octaves et rec + octaves tu peux les rajouter a gauche dans
  SEL black et SEL rec"): set2.oct[4] (SEL OCT-, SEL OCT+, REC OCT-, REC OCT+; 1 + BKF_*, 0 none), app.c selb_fn /
  recb_fn / bk_fn's keys 11 and 12, common.c `OCT_KBIT` 27 (bkf_mask over 13), main.c input(): OCT- / OCT+ pressed with
  SEL (or REC as SEL) and a function there: bit 27 / 28 among the keys and bk_sel_dn / bk_rec_dn's 11 / 12 until let go,
  the OCT button stripped (no pitch); ovl.c SEL BLK / REC BLK: O- O+ left of key 1 (BK_SL_PAGE, bk_slpos / bk_slsel: K2's
  order OCT- OCT+ 1..11; bk_sel_fix), every layout's own (no CUSTOM copy); RESET's SEL KEYS clears them. On SEL BLK
  and REC BLK (5 Dec 2026, FLEXOR: "que les octaves fonctionnent de la même façon sur sel black et rec"), OCT- / OCT+
  pressed pick themselves (ui.bk_sel 11 / 12, main.c's OCT block), as a black key there does: no pitch, no function.
  Scenario octkeys.
- The switches kept with SAVE (2 Dec 2026, FLEXOR: "quand je sauvegarde et que je rallume la machine le kick ou les drums
  se sont unmute"): set2.sw (its old rsv[2], set2's last bytes now): [0] SW_TAG 0x80 | bit 0 KIL (kick_hold), bit 1 KBR
  (kbrk_hold), bits 2-4 X2 X4 TRI (kick_x2), each only with its LATCH on; [1] drum_mute (KDR KSN KHH KCP). app.c
  `sw_put` (store_all, before klab_save) / `sw_get` (power-on, set2 read; untagged: all on as before); a latched toggle
  sets set_dirty (AUTO SAVE takes it). Scenario drumkill (SAVE, reboot).
- ROLL VIEW (2 Dec 2026, FLEXOR: "quand j'appuie sur les rolls des touches noires j'ai la waveform quand même ... la
  même vue du roll mais avec une waveform custom"): SYSTEM › SCREEN FX K3 (empty since 0.9.97), set2.rollv, common.c
  `RV_*` / `rv_mode`: ROLL the grey picture (as ever), COLOR pads.c `fx_slice_col` (wave_col over wave_b's columns of the
  slice's span, WAVE TYPE's style, the hit playing a white mark under it), WAVE main.c `foot_pad_hidden` (a roll held
  sets no ui.shown: the page and its strip stay) and `foot_pad` (the foot, fc_ctx and draw_foot's EDIT branch read the
  hidden roll's knobs). Probes rollv shown; scenario rollview.
- PRESETS as a key (30 Nov 2026, FLEXOR: "j'aimerais que PRESETS soit en blanc ou plus visible car là on dirait juste
  qu'il est marqué presets core"; "fais pareil pour les K1 K2 K3 etc"): common.c `cv_text_pr` (`#define cv_text
  cv_text_pr` for the UI after it), `key_tok`: in any text the words PRESETS (before a space, : or the end) and K1-K4
  (before a space or :), at its start or after a space, ( or , are drawn black on white within their own letters'
  room (FLEXOR: "priorité à ce que le reste ne soit pas dénaturé ou tronqué": the words keep their places as plain
  text, nothing over their neighbours) and as high as their lit rows a pixel round them (the font's FONT_TRIM boxes: gd[1] top, gd[2]
  rows; FLEXOR: "toutes les directions et surtout le bas et le haut"), never past the line ("HOME K4", a tab, and "K1-K4", a range, stay plain). New page words: write "K2 ..." or
  "PRESETS: ..." and the key comes with it. ALGORITHM the same since 19 Dec 2026 (FLEXOR: "que l'algorithme soit
  surligné en blanc comme preset, vu que c'est un knob"; common.c key_tok's KT_W, before a space, : or the end; +28 B: image 573,224 B, the
  CUSTOM BLACK 581,532 B, 32 B under the slot).
- Two cores, the kick from RAM, the packed SRAM (30 Nov 2026, FLEXOR: "ok pour les deux coeurs et le mode de secours,
  et pour la voix du kick en ram rapide"): fm1.toml `ram_layout = "packed"` (device/app_packed.ld: RAM code, .data/.bss
  and the pool one SRAM budget, 3,072 B kept spare; the 32 KiB of .ram_text was full), `cpu2 = true`,
  `cpu2_fallback = true` (a misread, a fault, a late job, a failed start: one core until power-off, never a restart),
  `cpu2_stack = 4096`. kick.c `kv_tick_in` (BRK_INL) in `kv_tick_ram` (BRK_RAM), reached through `kv_tick_p` (the
  `kv_tick` macro: kk_tick and the pictures). app.c `pj` / `perc_job` / `cpu2_go` / `cpu2_done` / `cpu2_state`
  (`CPU2_ON`: FM1B_CPU2, off in the VST's core): app_render hands perc_render to the second core before kick_render
  (the drums' hits filtered first), waits after it, or renders it there (off, given up, dropped); app_init
  plat_cpu2_set(1) unless set2.cpu1 (SYSTEM › SETUP PRESETS 2ND CORE: left off at once, plat_cpu2_set(0); right on from
  the next power-on; the page's PRESETS CORE line says 2 CORES / 1 CORE and why; the skin on PRESETS until then); the
  METER's "2C" / "1C". The simulator runs a job at once (plat_host.c). Probes cpu1 cores; scenario selcombo. Image
  579,512 B (577,304 with the kick in RAM alone), SRAM free 7,496 B.
- The drums from RAM (30 Nov 2026, FLEXOR: "avec le snare, le hh et le clap, j'atteins plus facilement le fx bypassed
  due to overload"): dsp/perc.c perc_render a voice at a time over the block (`voice_loop`: its hits, the vinyl's
  steps `tk`, its declick and room send; the same sums in the same order; a quiet voice with no hit costs nothing),
  the synthesis in `voice_run_ram` (BRK_RAM, .ram_text, everything BRK_INL, reached through `voice_run_p`, as
  fx_samples) and a sample voice in `voice_run_smp` (flash: adpcm_at); the pictures through the same (`pic_run`,
  `PIC_EACH`, `pic_c`: SOFT, no LIFT), no voice_tick any more; the settings (`pc_c`, RAM) worked out only when a setter
  moved `p_gen`, not each block; the HAT LAB's oscillators by wave, its sweep's exp2 only while it moves. Host:
  258k -> 222k instructions a block with the three labs; .ram_text 20,480 -> 28,300 of 32,768 (packed: the image
  580,264 -> 580,008 B), RAM 96,860 of 98,304. The noise's order changes (a voice at a time): the same sound, another
  draw.
- The black keys held, their settings (3 Dec 2026, FLEXOR: "quand je maintiens la touche noire de move de shred ...
  utiliser le knob K1 ... où que je sois pour changer les moves de shred ... comme par exemple je peux naviguer dans le
  menu arp à partir de la touche noire, tous les paramètres où c'est pertinent"): pads.c PAD_KNOB DST DISTO, DRV DRIVE,
  SDR SUB DRIVE, XSB X FREQ, PEQ K1 K2 K4 PRE LOW / MID / HIGH (the knob functions SK 3, 5, 21, SK_XO, SK_PRE + b through
  selk_turn / selk_value), SPL K1 BREAK B, K2 BAR OF A, K4 BAR OF B (global.c split_*), CHS K3 CHAOS / K4 ROLLS
  (chaos_* with ui.chpg 0), SHR (BKF_BRC) MOVE / EVERY (chpg 2), SCH and BSQ PATTERN (poly_preset_turn) / PICK / VARY /
  GAPS (poly_* with chpg 3 and ui.plane PL_MIX, put back after); main.c `bk_more` / `bk_more_sk` / `bk_more_value` /
  `bk_more_turn` (after every page; pads.c's pad_knob_value / turn hand them over), `HF[]` the keys whose press sets
  ui.pad_focus, the let-go loop over every key with knobs (not the first twelve alone). Scenario bkheld.
- HOME + SELECT, SEL + SELECT (4 Dec 2026, FLEXOR: "home + select pour naviguer dans les onglets de home. remplace sel +
  select (drum filter) par sel + select = bpm n'importe où"; HOME's SELECT stays the tempo, "le BPM c'est important"):
  main.c enc_one, HOME held + SELECT HOME's tabs both ways (home_next; ui.home_combo and cdj_skip: its release no next
  tab, no SLICES view; held from another page, PERFORM at once then the same), SEL + SELECT `tempo_turn` on any page
  (SELECT on HOME the same function); DRUM FLT HOME's K3 and a knob function. Probe hblocks; scenarios hometabs,
  sellock, trkflt (kill, drumflt by K3).
- The ergonomics' seven points (4 Dec 2026, FLEXOR, on his page https://claude.ai/artifact/21jTtfdQRRJueiD5rUtauQ and
  its questions): SEL + PRESETS the kick on every page but the KICK menu (PRESETS the kick there, SEL + PRESETS the
  pattern; KNOBS / ASSIGN / K SET / FX1 / FX2 the kick as before); SEL + ALGORITHM the break everywhere (main.c's
  sel_bt_page gone); REC + SELECT BREAK TIME from any page (hset_turn(3); REC + ALGORITHM's on 4 Dec only, then back to BRK SEQ's
  pattern, FLEXOR: "plus de raccourci qui me permet de changer de break pattern en live"); `BKF_BTM` last in BKF_* (a press NORMAL / the last other, `bt_last`; held K1 the
  three, bk_more; lit while not NORMAL; the K3 left-of-R8 scenarios one more); SYSTEM's ALGORITHM main.c `glo_algo`
  (MIDI CLOCK IN, SETUP SKIN, DISPLAY VIEW, SCREEN FX / SET the effect, LIGHTS GLOW, RESET what: K4); SHRED's PRESETS
  the MOVE (chaos_preset_turn); GROOVE's ALGORITHM and the page buttons pressed again kept, REC + PRESETS left free. Scenario btmkey; selcombo, reclayer, brkcore rewritten.
- The kick sculpted by black keys (4 Dec 2026, FLEXOR: "des touches noires pour les harmoniques ... le scream et le
  screech ... le disto plus ... sculpter le kick en live en rajoutant des layers, d'effets"): `BKF_HRM` SCR SCK DPL (D+)
  WRK MBD DEN PNC GRT `BKF_CLK` last in BKF_* (BKF_N 48; the K3 left-of-R8 scenarios ten more): switches of the kick
  playing, each kick its own in kx2.px: xoff bits 2-7 (app.c KO_HRM .. KO_MBD), xoff2 (the old rsv[0]: KO2_DEN, PNC, GRT,
  CLK), heard only with a key of the layout (or SEL / REC layer) doing it (`ko_off` / `ko2_off`, bk_has as DST's);
  applied on copies: kick_send's `kick_sw` (SCREAM, SCREECH, D+ DRIVE / TYPE / SCREECH / TAIL plain, the layers' level
  0, with DST DRV SUB), klab_send (WRECK's type, MB DRIVE's and HARMONICS' bytes, DRIVE ENV's MODE). Lit while heard
  (pads.c bkf_lit). Held (main.c HF, bk_more, `bk_kick_knob`: the pages' ps_* / wr_* with ui.kpage put back, selk 4 for
  D+, a layer's LEVEL): HRM 2ND-5TH, SCR SCREAM, SCK SCREECH, D+ DRIVE TYPE · TAIL, WRK TYPE AMOUNT · MIX, MBD LOW MID ·
  HIGH, DEN MODE DEPTH · TIME (K3 the page's), PNC GRT CLK LEVEL. Host `kset sw.hrm|scr|sck|d+|wrk|mbd|den|pnc|grt|clk`;
  probes sculpt (xoff | xoff2 << 8), sculit (lit, a bit each from HRM); scenario sculptkeys.
- BRK SEQ's SELECT, the bar (4 Dec 2026, FLEXOR: "si je veux bosser sur les 4 bars ... obligé de défiler ... un
  raccourci"; his pick of four: SELECT): on PL_PAGE (EXPERT), SELECT moves the bar and keeps the lane (global.c
  `poly_bar_turn`: ui.plane lane * 4 + bar, round within the lane's own bars; on MIX the bar its page shows, pl_dbar); the
  tempo SEL + SELECT there as everywhere; HOME's other tabs keep SELECT the tempo. In the VST (LB_BIG) only the FM-1's own
  SELECT (lb_hw_sel) does it, the VST's tabs still HOME's tabs. The row ALGORITHM is on framed white, its letter filled
  (poly_strip). Scenario polybar.
- The black keys' pages as a grid (4 Dec 2026, FLEXOR: "refaire les pages de sélection pour les touches noires ... une
  vue globale ... comme une liste déroulante, mais ... garder les touches noires en visuel"): ARP › BLACK, SEL BLK, REC
  BLK (common.c `BK_PAGE`, `TALL_PAGE` with BRK SEQ's PL_PAGE: the wave 20 rows, the page 64..205, the cards alone from
  206); ovl.c `bk_draw_at`: the keys (28 rows), the key, its family and its function, then `BK_GRID` 5 x 10 (BREAK, LIVE
  from the second row's fourth, KICK, SCULPT, DRUMS; `BKG_OWN` ITS OWN on SEL / REC BLK, `BKG_FAM`, `BKG_COL`), the
  key's lit, those on another key of the layer white. K3 walks the grid (`bkg_step`; SCH not in it), so the scenarios'
  K3 counts follow the grid (recounted from a log of the old order's starts and ends). Scenario sculptkeys
  (sculpt_black.png, sculpt_selblk.png).
- A safety detent at OFF (4 Dec 2026, FLEXOR: "un petit cran de sécurité qui dure quelques millisecondes pour que je
  puisse retourner à off rapidement"; "tous les paramètres comme ça ... quand je reparte, ça me le mette à fond"; it
  replaced the same day's back-from-OFF recall, his choice on https://claude.ai/artifact/QqsnQVPqKBTPwEUtjMnJeG, which
  jumped to the value before OFF, often the top): common.c `off_turn` (a setting whose text is OFF or CLEAN): turned
  onto OFF, it stays OFF `OFF_GUARD_MS` 300 whatever comes (off_gk / off_gt: the setting and when), then a detent at a
  time. Hooked in track.c selk_turn (every knob function, SEL / REC + K, the held keys', HOME's GATE, HOME K4; not DRUM
  FLT / BRK FLT, whose OFF is their middle swept live, nor `sk_quiet`), kick.c ps_turn (HARMONICS, MB DRIVE; HARMONICS
  -100..100 stops at OFF turned across it), kpx_turn (X FREQ, SUB DIRT), global.c chaos_turn (CHAOS, ROLLS). `off_hold`
  (the VST's lb_scan / lb_options / lb_set) skips it. Scenarios offback, kickpost (HARMONICS), prexsub (X FREQ).
- SHRED's EVERY OFF (5 Dec 2026, FLEXOR: "un paramètre OFF à every qui permette d'actionner la touche noire pour avoir
  accès aux paramètres mais sans déclencher le move"; he had first asked for a list of moves chained, then took it back
  for this): set2.bc[2] 7 (global.c BC_EV_OFF, `bc_ev_pos`: turned first, OFF BY KEY 1 BAR .. RANDOM; the engine and an
  older firmware read it as BY KEY), main.c's SHR press then says EVERY OFF and fires nothing; held, its K1 MOVE, K2
  EVERY as ever. Probe bcev; scenario brkcore. Then (FLEXOR: "ok pour lenght et where", of four ideas: LENGTH, WHERE,
  RATE, PITCH): K3 LENGTH AUTO / 1/4 / 1/2 / 1 BAR, K4 WHERE BAR END / BAR START / NEXT BEAT (global.c `BC_LEN_NAME`,
  `BC_WH_NAME`, `bc_lw`; set2.bc[3] bits 2-3, 4-5, 0 as ever), brk_bcore bits 24-25, 26-27; dsp brk.c bc_at: the move's
  first 16th `bc_from` (pattern-relative; forgotten when the pattern starts again), a place it may start BAR END's
  16 - L, BAR START's 0, NEXT BEAT's every beat (EVERY's bars at 0); a token `(i + (len - L % len) % len) % len` (cut
  to its end, or again ending on its end); AUTO at BAR END bit for bit as before. SHR held: K4 WHERE (K3 HOME's DRUM
  FLT). Probe bclw; scenario brkcore; engine test (LENGTH 1 BAR, BAR START, NEXT BEAT).
- BREAK TIME's guard (5 Dec 2026, FLEXOR: "jongler entre le half et le half fast sans retomber sur le normal ... une
  petite sécurité avec un nombre de millisecondes pertinent ... mais il faut que je puisse y retourner rapidement"):
  global.c hset_turn: come down from HALF FAST onto HALF, a detent left within BT_GUARD_MS 400 of the last is held there
  (each held one restarts the wait); after a pause, NORMAL. Every way it turns (REC + SELECT, BTM held, DISPLAY's K4);
  off_hold (the VST's lb_options) skips it. Scenario breaktime.
- BREAK MIX (5 Dec 2026, FLEXOR: "rajoute un FX ... mixer le break ... le kick, le snare, le hi-hat plus fort ou moins
  fort ... un fader qui commence à 0"; then, the same day, "break mix tu peux mettre dans LFO (un onglet brk mix avec
  exactement le même truc) ... une touche noire pour régler le FX break mix ... rajoute une option OFF parmi les options
  de k4 ... tu peux enlever le break mix des FX"; "le même principe que les filtres ... par rapport au cran de sûreté ...
  1,5x plus vite"): MIX's sixth tab BRK MIX (ui.mpage 5, EXPERT; mixer.c its faders from 0 dB in DR_COL and ACTIVE's
  four) and the black key `BKF_BMX`, last in BKF_* (BKF_N 49; the grid's DRUMS row after KCP; the K3 left-of-R8
  scenarios one more): a press OFF / back to its ACTIVE before (`bmx_last`), held K1-K4 its four (bk_more), lit while
  on. K1 KICK, K2 SNARE, K3 HAT 0..100 (50 0 dB, 0 OFF, below 0 dB x 0.48, above x 0.24: -24 .. +12 dB; 3 a detent),
  back at 0 dB held there while turned the same way until the knob rests 500 ms (HOME's filters' flt_turn; `BMX_LK`,
  `BMX_LT`); K4 ACTIVE OFF (the start) / WITH KICK / NO KICK / ALWAYS (named KICK PLAYS / KICK KILLED since 15 Dec 2026, FLEXOR: "si on ne lit pas le manuel, on ne sait pas la différence" with ON KICK; `bmx_heard`: KIL holding the kicks, app.c
  `bmix_kq`; main.c kil_link_poll applies the chain again when it changes). Stored in set2.ptest's unread bytes (30 Nov
  TEST's; no room in SRAM for set2 to grow by 4: the merged globals' padding took 32): [8..10] the hold (RAM in effect),
  [11] bmx_last, [12] BMX_TAG 0xB7, [13..16] `bmx_b` (1 + level, ACTIVE); untagged all 0 (`bmx_tag`, set2_defaults and
  load). fx.c `bmx_value` / `bmx_turn` / `bmx_norm`, `BMX_KNOB`, `BMX_ACT_NAME`. app.c fx_apply hands `bmx_gain(j)` to dsp
  brk.c `brk_role_gain` (each slice by its Slice Map role, a snare's first, then a kick's, then a hat's; `role_gains`
  once a block, ~80 ms glide; 1, 1, 1 bit for bit). 0.9.123 had it as an effect of the chain (brk_fx.h `FXT_BMIX` 16,
  kept for this): app.c `bmx_from_fx` at power-on moves a saved one here (when ACTIVE is still OFF), its slot EMPTY.
  Probes mpage bmkick bmsnare bmhat (the gains as heard, x 100); scenario breakmix; engine test test_break_mix.
  The DUCK spares a raised role (5 Dec 2026, FLEXOR's go for option 1 of four: "le duck suit BREAK MIX
  automatiquement"): dsp brk.c `rg_pr` (each slice's share, its role's dB / 12, 0 .. 1, only with `kk`), voice_tick's
  fourth sum `pa`, `brk_duck_part(p)` the render's `duck_pt[APP_BLOCK]` (set while DUCK is on and takes the break), the
  BREAK fader's and KILL BREAK's gains on it as on mono; the DUCK then mono * g + depth * de * duck_pt (all 0 at 0 dB:
  bit for bit as before). Engine test test_duck_part (none, +12 all, +6 half, a kick slice none). SRAM free 5,740 B.
  A choice since (5 Dec 2026, FLEXOR: "que le snare soit affecté ou non par le duck par un paramètre ... par une
  sélection plutôt que d'office"): MIX › DYNAMICS K4 D SPARE (DUCKS there before; ROUTING's K3 and the knob function
  DUCK's K4 still DUCKS): OFF (the start: nothing spared), SNARE, HAT, SN+HAT (those slices whole, the role as BREAK MIX
  takes it, a snare's first), RAISED (the dB share above); set2.ptest[5] app.c `DS_TAG` 0xD0 | it, `dspare`, `DSP_NAME`,
  brk_duck_part(p, mode) (dsp brk.c `ds_mode`; RAISED with `kk`, the others not); RESET MIX OFF. Probe dspare; scenario
  duckpick; engine test (OFF, SNARE at 0 dB whole, SN+HAT a kick slice none).
  ACTIVE's sixth, ON 5+13 (6 Dec 2026, FLEXOR: "les active snare soient juste effectifs sur le step 5 et 13 pour avoir cet
  effet snare sur la moitié de la mesure"): bmx_b[3] 5 (an older firmware reads OFF), brk_role_onkick(2, ..): dsp brk.c
  `rg_bb`, a voice's kk on the break's own 16ths 4 and 12 of a bar ((steps_total - pat_org) >> p_bslow: BRK SEQ's),
  `rg_slx` / `rg_prx` the gains of a voice begun elsewhere (every role's but the snare's); engine test bb_run; scenario
  breakmix (breakmix_on513.png). Heard only while the kicks play (7 Dec 2026, FLEXOR: "que le réglage 5 plus 13
  dépende des kicks ... ça monte pas le volume quand les kicks sont tués"): app.c bmx_heard ON 5+13 as WITH KICK.
  The page laid out (6 Dec 2026, FLEXOR: "le texte sort des cases ... que tout soit parfaitement cadré ... la ligne en
  bas qui montre les touches noires pour l'enlever"): common.c `BMX_PAGE`, mixer.c draw_mixer 118 rows (88..205) there,
  main.c draw_foot its cards alone from 206 (as SEQ); ACTIVE's six boxes 55 x 16, 17 apart from y 15, their names
  centred (FONT_T only past 51 px); the faders 100 rows from 15. Scenario breakmix.
  ACTIVE's fifth, ON KICK (5 Dec 2026, FLEXOR: "seuls les snares qui se joueront sur des kicks qui sont placés dans les
  steps du séquenceur seront plus forts ... un effet un peu crossbreed"): bmx_b[3] 4; the render hands dsp brk.c
  `brk_role_onkick` the pattern's kick steps each block (drum_now[DR_KICK]'s four bars, X2 / X4 as they add; KIL holding
  the kicks: none), `rg_km[2]` (all ones but in ON KICK, brk_init too); a voice begun keeps `kk` (its step's bit,
  voice_start_in), voice_tick takes the gains only with it. Probe bmact; engine test (no kick step, every step, every
  other).
- CROSS (5 Dec 2026, named XBREED in its first TEST, FLEXOR: "une fonction qui remplace ou invisibilise plus ou moins l'attaque du kick par un snare
  quand c'en est un, pour faire comme du crossbreed et garder bien la tail du kick"): MIX's seventh tab (ui.mpage 6,
  EXPERT; the tabs short LEVEL ROUTE MASTER DYN FILTER BRK MIX CROSS unless the long ones fit; the header CROSS):
  K1 AMOUNT OFF / 5-100 % (off_turn's safety detent), K2 LENGTH, K3 RETURN (XB_MS 2 .. 200 ms), K4 ON SNARE / SN+GHOST
  (the PERC role too) / ANY HIT / BRK MIX (same day, FLEXOR: "que le cross fonctionne avec le break mix ... sur les
  snares concernés par le break mix": a snare slice while bmx_gain(1) > 1, BREAK MIX heard and its SNARE above 0 dB;
  ON KICK's snares fall on the kick's steps anyway). dsp brk.c `brk_hit_events` (each step's slice begun by on_step, its offset and roles:
  voice_start_in's `hs_new` on the main voice); app.c after kick_render: a kick hit within XB_NEAR (12.5 ms) of such a
  slice (this block's or the last one's, `xb_sn`) lowers the kick buffer 1 - AMOUNT (1 ms in), held LENGTH, back over
  RETURN (smoothstep), the rest untouched (OFF: no work); not when the role is silent (bmx_gain < 0.06), the break's
  fader at 0, KILL BREAK or the GAP. A snare starting in the next block after a kick (a NUDGE earlier) is missed.
  The first kick back after KIL never lowered (5 Dec 2026, FLEXOR: "à la première activation et au premier kick, le kick
  passe avant le snare et même l'attaque"): the render's `xb_first` (set while kil_k, cleared by the next kick, CROSS
  OFF clears it), `xb_skips`; probe xbskip; scenario xbreed (KIL held and let go twice, ANY HIT).
  Stored in set2.ptest[0..4] (the 30 Nov TEST's unread bytes): XB_TAG 0xC8, AMOUNT 0..20, LENGTH, RETURN, ON (`xb_tag`,
  set2_defaults). ui/fx.c `xb_value` / `xb_turn` / `xb_norm`, `XB_KNOB`; mixer.c's picture. Probes xbamt xbhits;
  scenario xbreed.
- BRK SEQ's view 16 / 32 (6 Dec 2026, FLEXOR: "la vue 16/32 de BRK SEQ dans SYSTEM › DISPLAY"; the 16 he had taken out
  the day before back as an option): DISPLAY's ALGORITHM (K1 VIEW's twin until then; main.c glo_algo), set2.ptest[6]
  app.c `PLV_TAG` 0xE0 | 1 16 (`pl_v16`; untagged 32, the start; RESET SCREEN 32); global.c poly_strip's one bar of 16
  across the screen (the row framed white, as before 5 Dec 2026), poly_row_turn MIX after each bar; draw_hset's line
  ALGORITHM: BRK SEQ n STEPS (SELECT: SYSTEM'S PARTS out for it). Probe plv16; scenario plview.
- The header's BRK SEQ pattern (7 Dec 2026, FLEXOR: "à côté de P1 ... BP avec le nom du pattern de break ... pas en mode
  débutant"): screen.c draw_head after P1, EXPERT only, pl_name of pl_next (amber, ">") or set2.pl_cur (grey heard, dim
  off or empty), cut to the room left of the level meter (3 px clear); main.c redraws RG_HEAD when pl_cur / pl_next /
  poly_heard change (by pbp_poll). Scenario hdrbp.
- BEGINNER reworked, the TUTORIAL shorter, BRK SEQ's grid in 32 (5 Dec 2026, FLEXOR: "enlève chaos+ et shred et rajoute
  break seq en mode presets ... plus d'options game changer au kick ... prends le temps de tester plus souvent le mode
  débutant"; then "enlève chaos en mode débutant", "mettre quand même sur le kick les EQ", "le graphique des eq pour la
  page eq et pour le pre eq", "refaire le tuto logiquement en évitant qu'il y ait trop d'étapes"): BEGINNER's HOME
  PERFORM GENERATOR BRK SEQ (main.c home_next skips 2-5 in BEGINNER and the TUTORIAL; HB[3]); BRK SEQ in BEGINNER its
  presets alone (global.c `pe_*`, `draw_pe`, PE_NAME: K1 / PRESETS OFF then the built-ins in the wheel's order, `pe_pos`,
  from OFF at once, playing at the bar's end through pl_next; K2 BRK FLT, K3 DRUM FLT, K4 PICK; the name large, K S H L
  drawn as they play; ALGORITHM the break, the white keys the slices: common.c slices_page, main.c); poly_value /
  poly_turn / pl_kname / chaos_preset_turn / draw_poly hand over in BEGINNER. The KICK's five pages (ui/kick.c KEASY,
  KE_PAGES 5): KICK SHAPE SCULPT (KE_PREL..KE_XSUB: kpx_value / kpx_turn / kpx_norm with ui.kpage set to KP_PREQ.. for
  the call, `ke_kpage`) EQ (KE_EQL..KE_EQLV: ps_* on KP_EQL.., `ke_ki`) MIX; `ke_fq`: SCULPT and EQ drawn in frequency
  (kpx_picture 0 / 1). Blank knobs: a white key held in BEGINNER leaves the knobs to the page (no blank cards); BREAK's
  PITCH (glo_knob_ok); the drums' lanes any LENGTH; common.c `easy_no(name)`: the knob's name, IN EXPERT: SETUP K3.
  Seven KICK pages since (5 Dec 2026, FLEXOR: "plus d'options pour le kick dans le mode débutant ... que ça reste
  relativement facile (drive, etc)"): KICK DIST SHAPE TONE SCULPT EQ MIX (`KEP_*`), DIST K1 SCREAM K2 D+ DRIVE K3 D+ TYPE
  K4 WRECK (its type; from OFF AMOUNT 50, MIX 100), TONE K1 TUNE K2 PUNCH K3 RUMBLE K4 REV BASS: `KE_SK` the knob
  function and its knob (selk_value / selk_turn / sk_norm: the EXPERT knob functions' own, their says and OFF's safety;
  WRECK wr_*); the tabs 33 px. Scenarios beginnertour (bt_dist, bt_tone: wrtype), novice (nv_dist, nv_tone).
  TUTORIAL 18 steps (tutor.c TUT[]: PLAY, slices, ALGORITHM, a black key, HOME twice to BRK SEQ (TC_BSQPG), K1 a preset
  (TC_BSQ), SEQ, two kicks, a snare, EDIT, K1, K2 DISTO, SELECT the SNARE, K1, FX + PRESETS (one step), SEL + ENV, SAVE,
  the end; playing all along: the kick and snare steps heard while playing, no key 1 / key 2; TC_PLAY's way back HOME;
  lesson BRK SEQ). BRK SEQ's grid (EXPERT, global.c poly_strip): two bars side by side (HX 19 / 131, 6 px a step, the beats
  2 apart), the window pl_dbar / 2 (bars 1-2, 3-4), the bar edited framed over the five lanes, the row underlined under
  it, a lane's bar past its own bars dim; poly_row_turn: the left bar's rows, the right's, MIX, the next window. Scenario
  beginnertour (every BEGINNER page, in CI); novice, beginner, seqbsq, poly, tutorial, tutaway updated.
- The Studio 1:1 with the VST (5 Dec 2026, FLEXOR: "la molette de la souris ne change pas de paramètres ... copies
  vraiment la VST le plus possible ... échelle 1 sur 1"): editor.js's Panel is the VST's card (chip, title, ui::subtitle's
  words, the live part framed white with K1-K4); each setting drawn after its values (app/site/editor_opts.js, OPTS,
  generated from the VST core: lb_scan / lb_options / lb_fx_list over every page, the dumper the VST's core/optdump.c;
  keys K|PART|KNOB, SN/HH/CP|PART|KNOB, FX|EFFECT|PAGE|KNOB, P|DOMAIN|TAB|KNOB; site_style.py inlines it before
  editor.js; regenerate it when a knob's values change): the VST's kindOf, iconAt's tiles, a slider's OFF hatched, a
  click there turning the FM-1 by the difference (Panel.go / answered: on again when a detent is no value, OFF's safety
  waited). No wheel handler anywhere: it scrolls. The KICK view the VST's hero (soundPic: chips RGB SERATO 3 BAND BLUE
  FM-1, 60 MS 400 MS 1.5 S AUTO; the kick card: 20 memories, ÉCOUTER, COPIER / COLLER as SEL + ARP, SAVE, the layers'
  levels dragged) and the tab's parts as cards; EQ's PRE LOW and LOW the curves (eqView, the VST's eqGain); DIST the D+
  TYPE curve (drawDtype); FX1 / FX2 and EFFECTS fxGroup (the effects listed, the effect's pages as cards). DRUMS its
  picture and SN HH CP cards (pickDrum: EDIT presses), the section's pages (PSECT, the firmware's tables). MIX, SYSTEM,
  SONG's other tabs, the break: their card through ED_X 2 (pageAddr from MODEL) and the FM-1's screen live (fm1-base's
  mirror decoded as live.html's, kept on while shown). Firmware: ED_KNOB's drums every perc_pg (perc_pg_set, the labs
  too), ed_kpart WRECK / the KICK EQ / MB DRIVE / HARMONICS / DRIVE ENV (they read TERROR's places before).
- The player's breaks named in the save (4 Dec 2026, FLEXOR: "utiliser le fichier back de ma FM1 pour transférer
  absolument tous mes paramètres"): set2.un_tag (UN_TAG 0xD5), un_base (n_synth + n_bank), un_n, uname[8][12], written
  at each SAVE (app.c un_put in store_all): a backup read by the VST maps the player's own breaks by name (its 98)
  instead of its first break. klab + set2 3,720 of 3,840 B.
- BUILD's GAP to 1 BAR (29 Nov 2026, FLEXOR: "le max actuellement c'est 1/2 bar, c'est pas assez"): app.c DROP_GAP[6]
  (16 steps last; set.drop_gap 0..5, track.c G[6]; an older firmware reads 5 as NONE).
- Dead code out (29 Nov 2026, FLEXOR: "Enlève le code des fonctions retirées"): the REC key as a black key (rec_key_on,
  rec_fn, REC_KEY; kx2.selrec and rsv[50..51] stay in the layout, unread), ui/bta.c and ui/demo.c, screen.c mark / title,
  pads.c fx_ring / fx_line (-248 B). The compiler already drops unreferenced statics: what saves flash is code still
  reachable; a coverage build of the host over every scenario (gcov) lists what never runs (most of it the SysEx paths
  the page tests drive, the first start's question, RESET ALL).
- Numbers: LOAF_FROM 0.9.101 (29 Nov 2026, FLEXOR: "la prochaine version ne sera pas .100 mais .101").
- The reverb at 11.025 kHz (28 Nov 2026, 0.9.99, FLEXOR: "garder une reverb quand même même si elle est simplifiée",
  his choice A): brk_fx.c's plate (Dattorro) runs every fourth sample, `RV_SR` 11025 (RV() its lengths, RV_PRE 662,
  RV_EXC 6), `rv_step` (the input through a one-pole at ~7 kHz, summed over four, the outputs between two ticks
  interpolated; damping's pole squared, the low cut and the wobble at RV_SR): the REVERB slot and KILL BREAK's tail
  alike. rv_mem 18,048 B (36,034 before): RAM 78,608 of 98,304. The tail's decay as before to 0.1 dB, 2-5 kHz ~3.7 dB
  under. The engine test's second-slot check allows 3 % (an impulse's place among the four samples).
- The RAM put to use (28 Nov 2026, 0.9.99, FLEXOR: "ok pour 1 ... ok pour + de motion. ok pour le dub delay plus long"):
  (1) a changed group left while playing is parked: app.c `park` (on, g, its pats.p / kn+hits / steps.b), seq.c
  pat_go (playing and changed: copied there, the other group read in; back to it: `park_swap`, `grp_unsaved` keeps it
  changed), `park_save` once stopped (main.c app_frame) and in store_all; `grp_parked(g)` for the readers of another
  group (track.c's drop pattern, the Studio's edx_bank); one at a time: grp_blocked refuses past it (SAVE OR STOP, the
  parked one named); RESET ALL forgets it. Probe parked; scenarios grppark, pat64. (2) Eight motions: MO_N 8, motion_t
  fn[8][4], v[8][4][64] (km2 + mo 3,812 of 3,840 B); track.c's kinds are codes as saved (0-7 as before, 8-11 M5-M8, 12
  M5+M6, 13 M7+M8, 14 M5>M8), turned in `MO_ORD`'s order, `mo_code`, `mo_chain`; an older save's four read through
  MO_OLD_SIZE; COPY's pairs 56; M SET's eight blocks. (3) The DUB line CH_DUB_LEN 28666, 0.65 s (3/8 down to 104 BPM):
  perc.c's room combs `rm_c` and `kfxm` back in RAM, their pool to it. Taken back (30 Nov 2026, FLEXOR: "repasse-la comme avant"): 0.55 s, `rm_c`
  and `kfxm` in the pool again, RAM 87,868 of 98,304 with the drums from RAM. RAM 94,160 of 98,304 (4,144 B free), pool
  340,216 of 344,064.
- SPEAKER (28 Nov 2026, 0.9.98, a player's ask through FLEXOR, "une petite fonction pour aider ce monsieur": recording
  on a laptop over USB, the speaker played too): MIX › LEVELS K4 ON / USB OFF / OFF (set2.spk, `SPK_NAME`); app.c
  `spk_poll` (each frame): cut when OFF, or USB OFF and a computer connected (`usb_pc`: plat_battery 4 on the device,
  plat_usb_session on the host), never with headphones in (fm1.toml `headphones = true`, plat_headphones 1). Cut:
  `app_spk_cut` (app.h APP_GAIN 0) then plat_usb_audio_full(1); app_render puts MASTER's gain on itself, so the USB
  recording's level never moves; the speaker silent. LB_BIG: never. Probes spk spkcut; scenario speaker (its wavs: the
  speaker 0, the USB as ON).
- KDR KSN KHH KCP (27 Nov 2026, 0.9.96, FLEXOR: "une touche noire pour kill all drum, kill snare, kill clap, kill hh
  pour pouvoir les activer ou désactiver"): `BKF_KDR`..`BKF_KCP`, last in BKF_* (after PEQ; BKF_N 34: PAD_BIT is a
  mask of keys, not of functions, so BKF_N may pass 32; a function a byte, 1 + BKF_*, up to 254): switches, app.c
  `drum_mute` (kept with SAVE since 2 Dec 2026, set2.sw below; a bit a drum, 1u << PV_SNARE / PV_HAT / PV_CLAP, common.c
  `KDR_BIT`, `KDR_ALL`), the render's hits filtered before perc_render (the sequencer's, MIDI's, KCK..CLP's); KDR any
  on: all off, else all on; lit while off. CUSTOM / SEL BLACK / REC; probe dmute; scenario drumkill; the scenarios
  turning K3 left of R8 four more. Held, K1 LATCH (1 Dec 2026, FLEXOR: "un latch contextuel"): OFF the drum off only while
  held (set2.ch[4] bits 2-5 LATCH OFF, KDR KSN KHH KCP; common.c `KDR_LAT_OFF`; main.c ui.pad_focus, kup clears it).
  A held key's empty knobs (1 Dec 2026, FLEXOR: "plutôt que mettre une case vide"): every pad, a knob pad_knob_name
  leaves 0 stays the page's (main.c draw_foot's pad branch and enc_one's pad_knob_turn only for a named knob; drumkill
  K3 DRUM FLT with KSN held). Their cards framed (1 Dec 2026, FLEXOR: "ok pour le cadre", of four mock-ups): main.c `fc_ctx` (1 a
  key held, black or white but BEGINNER's blank, 2 SEL, 3 REC) set in draw_foot's loop, foot_card a 1 px frame in the
  skin's C_WHITE / C_AMB / C_HI; the page's cards none. The cards' look (2 Dec 2026, FLEXOR, on his Knob Cards Lab https://claude.ai/artifact/898f4vJ3wqqEf6VtXhsD4n, store
  `cartes/choix`: "un mix de bandeau et contour"): main.c foot_card every card outlined (C_LINE), its name centred in a
  band on top, the value centred under it, the fader at its foot; a context's card a 2 px frame and its band in the
  context's colour, the name black; common.c `big_card` the same for kick_cards / perc_cards (the band holds STYLE's
  value too). Not framed when the context's knob is the page's own in that place (2 Dec 2026, FLEXOR: "si ça
  fait doublon superposé ... pour l'utilisateur il n'a pas bougé. Fais ça pour tous les cas de figure similaire"):
  main.c `page_sk` (HOME's four as SK_*: GATE, BRK FLT, DRUM FLT, home_k4()) against SEL + K's / REC + K's function or a
  held key's (`pad_sk`: the rolls' BRK FLT, DRUM FLT only, a roll's DECAY is not the SUB's); probe fctx (the cards framed),
  scenario rollview. HOME's K2 named BRK FLT (FILTER until then).
- REC MODE, REC as a second SEL (27 Nov 2026, 0.9.93, FLEXOR: "une toute nouvelle section de touches noires grâce à la
  touche REC qui fonctionnera comme SEL ... si je reste appuyé sur rec, et il se bloquera lui aussi si je double clique
  ... rec + K1 jusqu'à K4 avec une page d'assignation ... les onglets relatifs à rec dans Arp s'afficheront seulement si
  le mode rec est sur black keys"; his choices: REC MODE on SEL BLK's K4, REC alone nothing, AMEN06 169 out for the
  room): app.c `rec_bk`, `rl_ok`, `rl_at`, `recb_fn` (1 + BKF_*), `reck_fn` (1 + SK_*), kx2.rsv[32] RL_TAG 0xB0 | bit 0
  BLACK KEYS (the KITS' old tempo bytes: untagged CLASSIC, cleared when tagged), rsv[33..43] the keys', rsv[44..47] the
  knobs'; `bk_rec_dn` (bk_fn after SEL's); main.c `rm_hold` / `rm_lock` / `rec_mod()` (the REC button stripped from
  btn, two clicks within 400 ms lock, a press frees, a key or knob with it no click), REC + K1-K4 before SEL's (none:
  the page's knob), ui.sel_foot 2 the REC foot, the REC LED lit held / blinking locked; ARP's tabs `OP_ORD` / `op_at`
  / `op_n` (7 REC BLK "REC", 8 REC ASN "REC K", after SEL BLK, BLACK KEYS only, pad 1 to fit nine), ovl.c's SEL BLK
  code for 7, track.c's ASSIGN for 8 (`as_rec`, `as_kf`, `AS_NONE`, -1 the NONE place). RESET's SEL KEYS clears the
  layer (mode kept), RESET ALL all. REC is no longer a black key (FLEXOR, the same day: "enlever la touche REC qui
  fonctionne comme une touche noire ... rec sera utilisé comme SEL"): app.c `rec_key_on` always 0, `nbk` 11, selb_fn
  no key 11 (kx2.rsv[50..51], kx2.selrec, FLX_REC, FLX_SEL[11] kept, unread; the REC_KEY code paths unreached), main.c's
  rk_key never; SEL + REC as ever (the clear, an effect back), REC not the modifier then; scenarios reckey and recsel
  gone, flexlay without its REC. REC + K1-K4 the same for every kick (FLEXOR: "généraux et ne dépendent pas d'un
  kick"; kx2.rsv, not kx_put's per-kick selk_asg as SEL + K1-K4's): reclayer checks it across a kick change. One
  locked at a time (0.9.94, FLEXOR: "les deux ne pourront pas clignoter comme si elles étaient activées en même temps"):
  SEL x2 frees REC's lock, REC x2 frees SEL's; then (FLEXOR: "les deux ne peuvent pas se croiser") a
  single press of one frees the other, locked or held (REC held: no longer the modifier, its release no click); REC is the modifier unless SEL is physically held (`sel_now`), so REC x2
  works with SEL locked. REC + ALGORITHM (1 Dec 2026, FLEXOR: "ok pour rec plus algorithme"; REC + SELECT and PRESETS left free for
  him to fill): BRK SEQ's pattern from any page (main.c enc_one, poly_preset_turn; SELECT / ALGORITHM / PRESETS with
  REC a combo, rm_combo, no click); scenario reclayer. REC + PRESETS (3 Dec 2026, FLEXOR: "sur mon pattern 1 le pattern
  de break jungle ... avec une combinaison"; "uniquement sur le BRK SEQ"): on BRK SEQ (PL_PAGE) only, the FX row's LOAD
  (global.c pl_load_turn), a preset or scheme into the BP pattern picked, OWN at the left end; on a preset played: LOAD ON
  BP1-BP16; elsewhere PRESETS as without REC. REC + SELECT BREAK TIME (4 Dec 2026). SEL + REC clears on SEQ only (the lane shown; 0.9.94, FLEXOR: "sur le séquenceur, pas sur
  le reste": elsewhere nothing, the pattern never wiped; the FX pages' effect reset kept). Probes recmode reclock recb
  reck1 bkfn0; scenario reclayer. Image 550,488 B
  (AMEN06 169 out, seven breaks: ~31 KB left; Break Lab 4's eight then: 573,380 B, ~8 KB left).
- FLEXOR LAYOUT's three layers (27 Nov 2026, 0.9.94, FLEXOR, on https://claude.ai/artifact/DXWx8YDeebqUcxRAc3PwRG, store
  `preset/flexor`: "le premier ... le live de base ... le deuxième ... chop le break à la CHOPPAH ... le dernier ... quand
  je sculpte des kicks"): alone as 0.9.78; app.c `FLX_SEL` key 4 ARP, 5 REV, 6 FLT, 7 FLT, 8 RND, 9 GAT, 10 VNL; `FLX_RL`
  (recb_fn while FLEXOR LAYOUT is in use) key 4 SPL, 5 CHS, 6 PEQ, 7 XSB, 8 DRV, 9 DST, 10 KBR; REC + K1-K4 the
  player's own (FLEXOR: "tout à assigner soi-même"). ovl.c flexor_lay_fix: the preset picked (force), or an FM-1 on it
  whose REC MODE was never set (untagged), REC MODE BLACK KEYS; bk_custom_of copies FLX_RL into the REC layer; REC BLK
  edited on FLEXOR LAYOUT makes a CUSTOM first. The host simulator tags REC MODE CLASSIC at app_ui_init (its scenarios
  record with REC); flexlay picks the preset again for the REC layer. Image 573,492 B.
- The PRE Qs as knob functions (27 Nov 2026, 0.9.94, FLEXOR: "réglages mid q low q et high q sur les knobs aussi"): track.c
  SK_N 34, `SK_PREQ` 31 + b (PRE LOW Q, PRE MID Q, PRE HIGH Q: kpx_q, a step a detent, -8 .. 12, shown as kpx_qv); SEL + K
  reaches them by SK_CODE's places 0, 2, 9 (codes 1, 3, 10: DUCK, COMP, TUNE, which no knob could be given since long
  before; a knob saved with one of those now gets a Q); KICK › MORE's K SET walks them last (selk_assign_k, QAT), the
  others' order as before; ARP › ASSIGN's PRE EQ family each band's gain, frequency, Q (AS_FAM_AT 0 8 18 27 28); HOME K4
  stores them as 0xC0 | band (home_k4, its five bits full); REC + K's bytes and the motions' 1 + SK_* hold them as
  any. Scenario skpreq (arpassign, skpre recounted). Image 573,792 B.
- SEQ without the black keys' row (26 Nov 2026, 0.9.86, FLEXOR: "enlève la ligne des touches noires au dessus des
  carrés de knob pour gagner de la place pour le séquenceur"): seq.c SQ_H 162 (44..205, 148 before), main.c draw_foot on
  PG_SEQ its cards alone, 34 rows blitted at 206 (cv_oy -15).
- SEQ's rows to the foot (27 Nov 2026, FLEXOR: "les 64 steps ne prennent pas toute la place il y a un écart en bas"):
  seq.c seq_picture spreads the height's remainder over the drum rows (each row's y and pitch from (SQ_H - y0) / nd,
  not one integer pitch); scenario seqfill (the break's two rows, every drum 64).
- PRE EQ anywhere, K4 RESET (27 Nov 2026, 0.9.92, FLEXOR: "placer les 3 points des EQ absolument où je veux ... une
  option reset, avec 5 tours de potard"): each PRE band's FREQ 20 Hz .. 12 kHz (ui/kick.c KPX_FLO / KPX_FHI {-24,-59,-87}
  .. {86,51,24} semitones from 80 / 600 / 3000 Hz, kick.c FLO / FHI the same; the knob functions' frequencies follow), K4
  RESET on PRE L / M / H (KN_KICK "RESET"; `kpx_rn` / `kpx_rt`: five detents right within 2 s, a detent left starts
  again, the foot TURN 5X > / n MORE >): the band's DB, FREQ and Q back to 0. Room: the splash's near-black dither
  specks smoothed (tools/make_egg.py `--smooth`, greys 0-2 only, nothing seen; regenerate it with `--fit 240x228
  --smooth`): 1,205 B; image 580,524 B (~1 KB left). Scenario prereset.
- Smoother for live (27 Nov 2026, 0.9.92, FLEXOR: "le changement se fait trop brut ... des settings adaptés au live ...
  plus doux"; for every player, no option for now): brk_fx.c HOME's DJ filter (`dj_s`) and the drums' (`djk_s`) 0.07 a
  block (~80 ms, 0.3 before); each slot's p[0..2] and MIX (p[3]: mix follows p[] in brk_fxslot_t, `pm`) glide in
  mod_block (`ps_s`, 0.15 a block, `glide()` lands exactly within 1e-3), before its MOD (a LFO as fast as ever); a new
  effect, or brk_fx_init (`ps_t` 0xFF), takes them as set. kick.c: the PRE EQ runs its bells by band (a band at 0 dB is
  no bell, bit for bit; one switched no longer shifts the others' state); the SUB SPLIT going OFF (X FREQ or XSB) keeps
  its last X FREQ (`xo_last`, kc_make) while a voice's weight (`kv_t.xw`, kv_tick, ~15 ms a sample at a time) sends
  its lows back into the drive. Engine tests: HOME's filter glides; X FREQ OFF mid-kick no step (1.04 a sample without
  the fade). The FX amount (MIX's FX) and the kick's other settings still step (flash: 581,468 B locally, ~96 B left).
- Black keys over the pictures (26 Nov 2026, 0.9.86, FLEXOR: "utiliser des touches noires par dessus la waveform, les eq,
  ou le xsub fait un flickering bizarre"): a held key's picture (ui.shown != -1) holds the strip; main.c drops RG_BLOCKS
  again right before drawing (kv_poll and the kick's live scope set it after the frame's first clear: the page drew over
  the key's picture a frame in two). Probe blkdraws (`blk_draws`), scenario bkflicker (8 draws in 1.5 s before, 0 now).
- LOAF RAIN, named LOAF LORD on the screen and in the docs (26 Nov 2026, 0.9.87, FLEXOR: "une pluie de loaf lord pixélisés ... rebondir ... tomberont en bas de l'écran
  après leur premier rebond"): SYSTEM › SCREEN FX's eighth (`SFX_RAIN`, set.sfx_on bit 7: the byte is full, a ninth
  effect needs another byte; white key 8; the cards' help card gone for its card). common.c `LOAF_PX` (FLEXOR's choice C
  of five, "moins pixélisées": the VST's loaflord_face.png, its shadows lifted, the whole face to the chin (FLEXOR: "il manque un bout du bas de son visage"), its outline the photo's own, the dome over the slice (FLEXOR: "moins droits, comme sur le dessin original"; under the crust the right side the left's mirror, the dip under the cheek too, "exactement comme le coté gauche", "mirror aussi le renfoncement", a pixel lower: "un tout petit peu plus bas"), 32 x 32 at the screen's pixels, 4 bits a
  pixel: 0 none, 1..15 `LOAF_PAL` near black to bone; 512 B; 12 x 12 doubled in the first TEST), `rain[RAIN_N 8]` (RAM),
  `rain_put` in crt_blit before the other effects; main.c `rain_frame` (33 ms at most): AMOUNT / 25 a second, ON A KICK its chance a kick, AT THE DROP 1 +
  DROP / 20; 700 px/s², one bounce (0.6), then through the bottom; it returns the RG_* the loaves were and are in
  (`rain_mask`): RG_HEAD before draw_head, the rest after the rows' forgetting (never a whole resend). Probes rain
  rainhop; scenario loafrain. Image 580,720 B (844 B left), RAM 96,284.
- PRL PRM PRH; the layers' effects beside their layer (26 Nov 2026, 0.9.87, FLEXOR: "PRL PRM PRH comme onglets avec
  chacun ... DB, FREQ, et Q ... faire des pics comme je veux"; "SFX, PFX, GFX et CFX après leur paramètre ... afin de
  libérer de la place dans DIST"): KICK › DIST's PRE EQ a part a band, KP_PREQ (PRE LOW, PRL), KP_PREQ2 (PRE MID, PRM),
  KP_PREQ3 (PRE HIGH, PRH; after KP_XSUB in the enum, its part KP_PART_PREQ + 3 = 38, KPARTS KP_BASE + 28), each K1 DB,
  K2 FREQ, K3 Q (ui/kick.c `kpx_knob`, `kpx_q`, `kpx_qv`); LOW's and HIGH's Q `kick_px_t.eq_qe[2]` (rsv[0..1]: 0.8 x
  2^(q / 4), -8 .. 12, 0 as always, bit for bit). KSECT rows of 11: ATTACK PRESET CLICK CFX PUNCH PFX STACK TOK, BODY MIX
  SUB SFX GRIT GFX SYNTH SYN+ MACRO OUT, DIST DIST D+ SCR PRE L PRE M PRE H XSUB (the chips; FLEXOR: "PRE L PRE M ET pre h", PRL PRM PRH at first). Host `kset px.ql / px.qh`; probes pxql pxqh;
  scenario prexsub (fxmem synth kpreset kickcopy klab kicklab2 encfast's ALGORITHM counts moved). Image 580,800 B (764 B
  left). The VST's PRE EQ card (eqPreFor) reads the new names (PRE LOW ..). 0.9.91 (FLEXOR: "la fréquence qui bouge ... le son reste
  pareil"): kick.c read the band's Q into the frequency's variable (`fs`), so FREQ did nothing in 0.9.87-0.9.90; its own
  `qs` now, and the engine test moves MID's FREQ and Q (each must change the kick).
- MOTION (26 Nov 2026, 0.9.85, a TEST, FLEXOR, from issue #5: "motion control recording ... in Edit Mode ... and for the
  white/black key effects"; his choices: SEL + K1-K4 and BRK FLT, four motions, each pattern its own, "utiliser un motion
  sur l'étendue d'un pattern de 64 steps"; he wants feedback before more): ARP's fifth tab (ui.opage 4 since ASSIGN, OPAGE_NAME,
  EXPERT), track.c's end `mo_*`: REC (`mo_arm`, RAM only) and playing, main.c's SEL + K1-K4 turn calls `mo_rec`: the
  function's sk_norm 0..254 written at st.bar64 into the pattern's motion (none: the first free taken; a lane with another
  function cleared first); main.c's frame `mo_frame`: each new step, the lanes' written values put back (`mo_put`:
  sk_set_norm, DRUM FLT and BRK FLT straight), a lane the hand turned within 400 ms left alone. app.c `motion_t` `mo`
  (tag MO_TAG, fn[4][4] 1 + SK_*, pat[64] 0 OFF / 1..4, v[4][4][64] MO_NONE nothing), RAM 1,108 B (the pool had no room),
  saved after km2 in OBJ_KMEM2 through lb_bu_buf (`km2_save`; read back the same way; an object of km2 alone: no motion);
  RESET ALL mo_defaults. K1 MOTION, K2 REC, K3 LANE (ALGORITHM too) K1-K4 / ALL, K4 CLEAR (five detents right within 2 s of each other, FLEXOR: `MO_CLR_N`, `mo_clr_n`). Probes mo morec mofn0
  mon0; scenario motion (blackkeys: four ARP tabs now). Image 574,188 B (~7.4 KB left), RAM 96,060 of 98,304.
- PRE EQ and SUB SPLIT (26 Nov 2026, 0.9.82, FLEXOR: "l'eq avant la disto ... et le sub séparé"; GABBERKIX's ideas
  only, its code GPL: never copied): KICK › DIST's last three parts (DIST: DIRT until 0.9.81, FLEXOR) (KP_PREQ, KP_PREQ2, KP_XSUB; parts KP_PART_PREQ
  35..37, KSECT rows of 10 now): PRE EQ K1 LOW, K2 LO FREQ, K3 MID, K4 MID FREQ; PRE EQ + HIGH, HI FREQ, MID Q (0.9.83,
  FLEXOR: each band beside its frequency, ui/kick.c `KPX_KNOB`; the KICK EQ's names: the VST draws its curve); SUB SPLIT X FREQ (OFF, 40..300 Hz), SUB LEVEL, SUB DIRT, SUB DECAY. kick.h
  `kick_px_t`, `kick_set_px` (klab_send); kick.c: bells on the layers' sum before `d = y * c->g`, an LR4 crossover
  (two Butterworth SVFs each side) whose lows come back after TERROR 2; all 0 bit for bit. Each kick's in `kx2.px`
  (appended to kx2_t, `kpx_at`, PX_TAG 0x82), copied with COPY, cleared as TOK. Drawn in frequency (ui/kick.c
  `kpx_picture`). The KICK and drum pages' layout (FLEXOR: "priorité à la forme d'onde et aux visuels ludiques"; gauges
  alone went too far, "remets les carrés d'avant mais optimise leur place", "n'affiche pas les effets des black
  keys", "remplacer la ligne de knob du bas par les carrés"): main.c `edit_page()` (the KICK menu but CLASSIC,
  the drums' big view): draw_foot draws the cards there (kick_cards, perc_cards: name, value in FONT_B, bar; 48 rows
  from y 192), no black keys' row; a key held or SEL (sel_foot, shown, x2_focus, kil_focus) its knobs as before;
  the picture KV_PH 148 rows (KV_MID, KV_AMP; perc.c PW_MID, PW_AMP). Every other page's foot (FLEXOR: "garder le
  carré sans la barre quand ce n'est pas pertinent"): main.c `foot_card`, each knob a card under the black keys'
  row, a fader where `foot_norm` (HOME, GENERATOR, CHAOS, ARP's AMOUNT, MIX, the FX slots) or `sk_norm` (SEL) knows
  it, from the middle for the DJ filters (`foot_bip`); the knobs' arc gone; GATE OFF at the top (0.9.83, FLEXOR: no jump to 95 %). A new
  continuous knob: give foot_norm it. DIST's chips short (DIST D+ SCR SFX .. CFX PRE PRE+ XSUB, FLEXOR). Host `kset px.*`; probes pxlow ..
  xdec; engine test; scenario prexsub. Image 567,556 B, RAM 94,892, pool 337,816.
- DROP BREAK NEXT (20 Nov 2026, 0.9.71, FLEXOR): SONG › DROP K3 SAME, NEXT, then each break; `DBRK_NEXT` 0xFF in set.drop_brk (an older firmware reads it as SAME), track.c `trk_drop_brk` the break after set.brk, round; probe dbrk; scenario dropnext.
- White keys per break; SEL WHITE and KITS gone (20 Nov 2026, 0.9.71, FLEXOR: "assigner des réglages de length de white key pour chaque break afin de mieux chopper ... tu peux supprimer la fonction d'assignation des white keys"; KITS too, his choice): set.keys is the break playing's, every break's in kx2.wk (24 x 16, packed 2 bytes: LENGTH, DECAY, MODE, PITCH, bit 15 set; appended to OBJ_KX2 after `selrec`), app.c `wk_follow` (break_ask), `wk_store` (store_all), `wk_fill` (an older save, RESET WHITE KEYS, RESET ALL); slice effects (set.slx) still shared. ARP's tabs ARP, BLACK, SEL BLACK (`ui.opage` 0..2); SETUP's PRESETS the skin again; RESET's KITS gone; kx2.kit and kx2.rsv[0..47] unused now (kept for the layout), set.rsv6[2] bit 3 free; the notes on SEL WHITE, KITS and the TRACK shortcut below are history. Scenario wkbreak.
- TAIL MODE SPLIT, DIRTY (20 Nov 2026, 0.9.71, FLEXOR: "rajoute les deux"; the Disto Lab's five waveshapers, https://claude.ai/artifact/8JWJMGtWgdtF8HrVJj854a, "rien ne rajoute réellement quelque chose": none added): KICK › TAIL K1 CLASSIC, CLEAN, SPLIT, DIRTY (kick.h `KTM_*`, ui/kick.c `ktm_turn`, `KTM_NAME`); SPLIT the body as CLASSIC then a clean sine on the SUB's phase (kick.c kv_tick: `sp_n`, `sp_env`, `sp_g`), DIRTY the drive 0.35x on the hit rising to 3x (`dr_k`, `dirt`, DISTO's `h` too); their setting TAIL + K4 SPLIT AT / DIRT RISE (`kick_lab_t.amt`, its old `rsv`; KLM_SPLIT, KLM_RISE; 50 when picked); host `kset tmode 0..4`, `kset tamt`; probe kl_amt; scenario tailmode. CHOP (25 Nov 2026, 0.9.80, FLEXOR: "un fondu assez brut pour couper le kick plus rapidement sans que ce soit comme s'il était juste coupé"): KTM_CHOP, after DIRTY: as CLASSIC, then from CHOP AT (KLM_CHOP 50 .. 800 ms, TAIL + K4) (1 - x)^2 over KICK_CHOP_MS 35 (kc_t `ch_n`, `ch_k`; END's cut ~10 ms); engine test, the scenario's tailchop.png.
- KICK menu by anatomy (10 Nov 2026, 0.205, FLEXOR's choice): KSECT ATTACK, BODY, TAIL, DIST (DIRT until 0.9.81), FX1, FX2, MORE (kick.c;
  0.9.29, FLEXOR: FX1 and FX2 sections of one part each, ALGORITHM there the effect's parts (`fx_part_turn`, the FX page's chips), no ksect_row on them; MORE (KNOBS until 0.9.28) 21 27 22-25 31 11 12: KNOBS, ASSIGN, K1-K4 SET, TOOLS, EQ B, EQ S, nine parts (KSECT rows of 9; `ksect_row` narrows its margins to fit); KNOBS' STYLE named ASSIGN in 0.9.2);
  app_ui_init opens it on ATTACK's PRESET (0.253, FLEXOR: KP_PRESET, part KP_PART_PRESET, K1 the built-in kicks alone; ui.ksect 0; 0.205-0.252 on BODY's MIX); the parts in a row at the
  picture's foot (0.264, FLEXOR: SELECT the tabs at the top, its sections, kick_sect_turn; ALGORITHM those at the
  bottom, its parts; EXPERT's drums: SELECT round SN HH CP, the KICK by SEL + EDIT; 0.266: EXPERT's EDIT goes round the sounds, KICK SN HH CP) (kick_chip; 0.207: a full-width bar of tabs, FONT_T if it fits, the wave up: its middle y 45, 29
  px each way). Views (ui.kview, EDIT held): RGB (kick_rgb, 500 ms), WAVE, then CLASSIC (ui.kclassic); 0.231 the drums'
  big view too (perc_rgb into kv_rgb, shared: kv_sig / pw_sig say whose), one state for all.
- HOME (0.9.2, FLEXOR: the main page): PERFORM, GENERATOR (SETTINGS its third tab until 0.9.55; 0.9.56, FLEXOR: SYSTEM's part after SETUP, global.c `GLO_HSET` in GLO_ORD, PG_HSET still its page, SYSTEM's tabs drawn on it, no SYSTEM label so the six fit; the TUTORIAL's HOME lesson GENERATOR, PERFORM, HOME held twice: 30 steps) (PG_HSET, global.c hset_*: K1 VIEW `ui.blocks` kept in
  `bkeys.bk[BK_VIEW]`, K2 WAVE TYPE `wstyle`, K3 WAVE ZOOM `wzoom` (SETUP's K2 before), K4 BREAK TIME (MIDI's K4 before)).
  Navigation (0.9.2): on pages with tabs SELECT the top ones, ALGORITHM those below (EFFECTS: the slot / MAIN MORE MOD;
  SONG, MIX, SYSTEM, OVERLAY: their tabs; PATTERN: SELECT the lanes as ALGORITHM, 0.9.3); where those two move everywhere,
  the page's button again goes HOME (FX, ENV, LFO, GLO, ARP, SEQ (held: the clear, as before); not EDIT, not the kick's FX; GLO still confirms RESET and quits the TUTORIAL). The drums go AROUND the
  FX by default (`drums_chain` 0 in the defaults; a saved THRU stays). On HOME, SEL + PRESETS the kick (0.9.26, FLEXOR;
  elsewhere the pattern).
- Release notes (24 Nov 2026, FLEXOR: "mettre à jour aussi le github"; this session can't edit releases): docs/NEXT.md
  lists, for the players, what the next firmware release adds (not the site's changes: they go up on their own); loaf.yml puts it at the top of the release's notes (its
  comment stripped). Add a line there with each change worth telling; empty it (the comment kept) after a release.
- To check on the FM-1 together (5 Dec 2026, FLEXOR: "met de côté pour les choses à vérifier sur la machine et d'ici
  pas longtemps on s'occupe de faire le test ensemble"): a session with FLEXOR at his FM-1, not before he says so. The
  list: MB DRIVE and HARMONICS' CPU (SYSTEM › MIDI K3 METER: CPU with several on, the drums' labs, two cores); the MIDI
  clock in over USB (issue #6: SYNC +n MS on SYSTEM › MIDI's CLOCK IN card, steady over minutes) and CLOCK IN X2 and /2
  (issue #7); then the players' replies on those two issues (drafted for FLEXOR to approve before posting).
- Issue #9 (10 Dec 2026, a player slaving the FM-1 dawless; FLEXOR: "si je lance un play en MIDI alors que je suis sur
  le menu Home, ça ne déclenche pas la track. Mais si je suis sur le menu track et sur le menu play, oui"): a MIDI Start
  / Continue (CLOCK IN on, as ever) on SONG › TRACKS or PLAY plays the track picked there from its first item (TRK_FROM)
  as PLAY pressed there (track.c `track_ext_start` / `track_play_ex(home, ext)`: ext the transport started without a
  Start sent back; app.c's 0xFA calls it first, forward-declared); elsewhere or an empty track, the pattern as before.
  The notes' channel: SYSTEM › MIDI's ALGORITHM (CLOCK IN, K1's twin, until then), ANY / 1-16, set2.ptest[7] app.c
  `NCH_TAG` 0xA0 | 1..16 (`notes_ch`, global.c `notes_ch_turn`), the NOTES IN card "ALL CH5"; a note on another channel
  no note-on (its note-off still lets a held slice go); the clock, Start, Stop any channel; the VST's core (LB_BIG) never
  filters. Probe notesch; scenario midistart (btmkey's MIDI ALGORITHM now the channel).
- A drop in a chain, HOME's chain bands (15 Dec 2026, FLEXOR: "si je fais une chaîne de 8 patterns ... juste en dessous
  des onglets du haut dans le menu Home ... des carrés ... qui suivent le nombre de patterns sur lesquels je suis ...
  quand je lance un drop ... ça arrive forcément donc sur le premier pattern ou sur le 5e pattern ... à la moitié et dans
  les temps"): screen.c draw_wave on HOME_PG, a chain playing (not a track): a 2-row band a place with a pattern over
  the wave's top rows (track.c `chain_rows`), the one playing C_HI, `chain_landing` places (the first, n / 2 when n is
  even) C_GRAY, the rest C_DIM, the drop's place blinking. A drop by hand (drop_start_k, item < 0) while a chain plays
  (ch_run, no ch_pend): track.c `chain_land(need)` walks the places' lengths (`chain_len16`: pat_full16, another
  group's the loop) from the one playing to the first landing place whose start leaves the build's 16ths (1: none);
  `to` its pattern (DROP's AFTER unused), `ch_drow` its place, app.c `ch_dm` / `ch_dt` the drop's step as play_pos
  (dsp brk.c `brk_step_abs`, each step event's steps_total, no RAM); the render: the build starts at ch_dt - 16 x bars,
  the drop (lend) on ch_dt - 1 whatever the loop's place; SEL + ENV again changes nothing (ON PLACE n); main.c's drop
  puts ch_pos on it (the chain's own advance does too); a start missed (late frame) or the chain left: the loop's end as
  before (chain_poll). Probes chdrop (the place as the drop came, + 1) chland (+ 1); scenario chaindrop. SRAM free 3,076
  of 3,072 kept spare: 4 B left.
  A pattern chain 4 or 8 (15 Dec 2026, FLEXOR: "il faut un nombre pair de patterns qui soit 4 ou 8 pour faire une
  chaîne. Voilà. Nouvelle règle."): seq.c `chain_count` / `chain_ok` (4 or 8 places filled); chain_pick refuses another
  count (4 OR 8 PATTERNS, ch_pend left as the wheel's place), track.c chain_poll starts only a chain_ok one, chain_turn's
  K3 says n PATTERNS, READY TO PLAY / PLAYS WITH 4 OR 8, chain_picture dims its name (C_LINE) meanwhile. Scenario
  chain (3 refused, 4 plays). BRK CHAIN free, a drop every four places (15 Dec 2026, FLEXOR: "laisser breakchain libre en
  termes de combien de patterns ... quand une chaîne est sur 4 ou sur 8, un drop arrive forcément au bon moment, donc à
  la fin de la chaîne ou tous les 4 patterns"): track.c `chain_landing` every four places (1 and 5 of eight, 1 of four:
  a 4-pattern chain no longer on its 3), both chains; BRK CHAIN any count, a drop on its places only with 4 or 8
  (chain_land, `chain_brk()` when no pattern chain: each place's bars `bch_bars_of` (presets loaded on the stack) times
  BREAK TIME's bar, 32 / 16 / 8 tempo 16ths; the place playing from bch_bars; a landing step a pattern bar's start);
  ch_drow 8 + the place (now in app.c), global.c poly_frame arms that place on the drop's last 16th, the chain on from
  there; DROP's AFTER pattern as ever; chain_rows shows BRK CHAIN's bands on HOME when no pattern chain plays. bch_at by
  play_pos, once a bar's last 16th (two of the tempo's in HALF: its bars were counted twice) and reset at a stop (a stale
  one skipped the first bar). Probes chdrop / chland 9-16 for BRK CHAIN's places. Scenarios chaindrop (four: place 1 to
  1; eight: 1 to 5), brkchaindrop (three: the loop's end; eight: 1 to 5).
- Loops too (15 Dec 2026, FLEXOR: "c'est pour des breaks, mais c'est aussi pour des loops ... mettre l'accent sur le fait
  que c'est aussi pour des loops"; "sampling", not sure: not used): the front page's title "Hardcore kicks, breakbeats
  and loops on your FM-1", its CHOP card, the BREAKS page (its title, card 4 "A loop of your own"), the manual's opening,
  README, fmhub.json's `what`, fm1.toml's tagline. Say "breaks and loops" where the player's own sound is meant.
  The break as a drum kit (same day, FLEXOR: "utiliser les breaks comme instruments et de les mixer ... les breaks sont
  reconnus comme étant des kicks, des snares ... c'est pour ça que dans ma version custom, je n'utilise pas de snare, de
  hi-hat et de clap"): the front page's section "Your break is your drum kit" (#kit: the Slice Map, BRK SEQ, BREAK MIX,
  CROSS; home-slices, brkseq, mix-brkmix) and the manual's opening paragraph. Tell it so: the break's hits first, the
  built-in drums an extra.
- Two FM-1s, theory only (15 Dec 2026, FLEXOR: "dans la théorie la plus pure ... un love breaker sur deux firmware
  qui communiquent entre eux ... pour un setup live"; "garde tout ça en mémoire ... continuons à théoriser, une machine
  break et une machine kick serait sympa"; nothing to build until he says so). Facts checked: no audio between two FM-1s
  (no audio input at all; USB audio is to a computer only: each FM-1 a sound card, a mixer or a laptop joins them); the
  TRS jack is MIDI in only (no MIDI out jack); fm1-base's USB MIDI host (fm1.toml `usb_host = true`, plat.h
  plat_usb_host, base/bsp/docs/USB_HOST.md) links two FM-1s directly, both ways, through a powered hub or powered USB-C
  adapter (the FM-1 gives no VBUS); the host then has no computer (no USB audio, site, VST) and its USB input ignores
  SysEx (notes, CCs, clock only). Measured: usb_host +3,776 B flash, +448 B RAM (the build refuses: SRAM free 2,628 of
  the 3,072 kept spare; ~450 B to free first), the link's own code besides. Without it: his gear (a USB-MIDI host box
  or a phone into the other's TRS), one way. Ideas given him: a BREAK machine and a KICK machine (his pick to theorise
  on), the break's DUCK on the other's kicks, shared SEL + ENV / KIL / pattern / tempo, the second FM-1 as a control
  surface (as CONTROLLER), the two trading bars. The split's sizes (15 Dec 2026 image): dsp kick.o 28.7 KB + its UI
  ~18 KB + tables, the drums 32.4 KB, dsp brk.o 20.6 KB, the bank 159.7 KB (five); the render's CPU kick ~46 %, break
  ~22 %, FX chain ~15 %.
  Live KITS, an idea (16 Dec 2026, FLEXOR: "un système de kit ... je choisis un paramètre et ça me choisit directement
  plein de trucs qui sont déjà faits ... un split en particulier, avec un kick en particulier, des breaks en
  particulier"; "probablement une fonction que je vais mettre dans un custom"; "il faudra réfléchir à ça"): his setup,
  two FM-1s on LOAF BREAKER on tracks 1 and 2 of a Teenage Engineering mixer (his "KO sidekick"), both on one MIDI
  clock: while one plays, pick a kit on the other quickly, to change its sound and move the live on. A kit a snapshot
  (to settle with him: the kick memory, the break(s) and their SPLIT, the BRK SEQ pattern, the pattern, maybe the FX
  chain, the layout), picked by a knob (not unnumbered keys), in at the loop's end like a break change. The 0.9.54-
  0.9.70 KITS (kick, break, tempo, pattern; ovl.c, kx2.kit) were its seed. Nothing built until he says so.
- Testing (27 Nov 2026, FLEXOR: "la machine est testée quotidiennement et pendant les sessions de clauding"): FLEXOR
  plays every TEST on his FM-1 daily and during the sessions; no separate stabilisation phase or hand testing to
  propose, the CI's scenarios and engine tests besides.
- **A saved setting never changes at a restart** (FLEXOR, 12 Nov 2026): defaults are for a new FM-1 and resets only;
  never force a value at power-on once it has been saved. The one exception, his own (0.9.73): the breaks' PITCH (`set.pitch`, OCT- / OCT+, SOUNDS ›
  BREAK K1) is 0 at every start (app_init; probe bpitch, scenario pitchboot).
- KICK 1-20 (0.9.2, FLEXOR): `KICK_MEMS` 20, `KMEM_A` 10 (the first ten's arrays as saved before); 11-20 in `km2`
  (OBJ_KMEM2 = OBJ_NG0, pool RAM); always reach a memory through `kmem_at`, `ksmem_at`, `kx_at`, `kxh_at`, `klmem_at`.
  Each kick's PRESET name: `kick_lab_t.pre` (1 + OUT K4's place; 0 the memory's own built-in, `kpre_mem`).
  Each kick's FX section (EQ B/S, FX1, FX2: set.keq, kfx, kfxx, kmbc) is its own since 0.9.26 (FLEXOR): `kfxm`, 16-bit
  packed, OBJ_KFXM = OBJ_NG0 + 1 (0xBA000), `kfx_put` / `kfx_get` in kick_mem_go and COPY; SAVE writes 9 objects. In the
  KICK menu PRESETS is the kick; SEL + PRESETS K1-K4 SET's function, ASSIGN's style; in its FX section (0.9.29, FLEXOR) PRESETS the effect (FX1, FX2; nothing on EQ B, EQ S), SEL + PRESETS the kick. SEL + ARP there (and on a drum's page) copies, then on another kick pastes (`kick_clip`, `perc_clip` in main.c; `kick_copy_from`), GROOVE elsewhere. SEL + ALGORITHM where ALGORITHM is the break: BREAK TIME (`sel_bt_page`); SEL + PRESETS the kick on HOME, PATTERN, BREAK, MIX, OVERLAY, SYSTEM but SETUP / EFFECTS; SETUP's PRESETS SEL WHITE on / off (0.9.70, FLEXOR: off for every mode, EXPERT only; app.c `swk_on`, set.rsv6[2] bit 3, untagged OFF; off, ARP's SEL WHITE tab is gone, SELECT passes over it; the skin before); SEQ's ALGORITHM every lane top to bottom, round (`seq_lane_step`), SELECT the views FULL, DRUMS, SETTINGS (`seq_view_turn`; SETTINGS is GP_FILL: SWING, BREAK ROWS, FOLLOW in bk[17] `BK_SEQ`; 0.9.31, FLEXOR). SONG › DROP K2 AFTER: SAME (0.9.55, FLEXOR: `DROP_SAME` 0xFF, the pattern playing again), NEXT, P1-64. TRACKS: a DROP item's K1 its build's kick, K3 its STUTTER (`b_stut`, bit 0 of its `trk_brk` byte), K4 GAP KEEPS (`b_gapm`, bits 1-2: NOTHING, BREAK, DRUMS, ECHOES); FLEXOR wants more drop settings later. SONG › DROPS (0.9.58, FLEXOR, tpage 7, last): DROP 1-8, each a whole drop (`steps.dm[8][12]`, dm_put's order: DROP's, BUILD's, BREAK's bk[18], [11] its GAP KEEPS, BREAK K3), the one selected in set (`steps.dsel`, `drop_go` swaps as kick_mem_go; store_all puts it back first; DM_TAG, an older save every drop as its settings, `drops_init`, RESET ALL too); keys 1-8 / K1 pick, K2-K4 BUILD, STYLE, AFTER; SEL + ARP copy / paste (`drop_clip`); a track's DROP item: K2 END, EMPTY, DROP 1-8, DROP, P1.. (its drop in bits 3-6 of its byte, `trk_dropn_of`, selected as its build begins; `trk_dbars` its bars); JET's line OVL_LINE 256 (it reads 208 at most) freed 3 KB of pool for it. SONG › BREAK (0.9.50, FLEXOR, tpage 6 after BUILD, TORDER): K1 the break in a build STILL / ROLL (main.c `build_stut`: the STUTTER style's R8 R16 R32 roll, over any style), K2 ROLL FROM (start, half way, last quarter); bk[18] `BK_BROLL` 0xE0 | bits.
- TERROR and SPINE, the seventh and eighth built-in kicks (0.9.32, FLEXOR, chosen by ear: PRD A-54i; SPINE TERROR with DRIVE 50,
  D+ TYPE RECT, SUB 766 ms): `KICK_PRESET_TERROR`, `KICK_PRESET_SPINE`, their kick_t part in
  kick.c PRESET / kick_preset, the rest (SYNTH, TAIL + DRIVE, KICK EQ LOW; TERROR's TAIL MODE CLEAN, 0.9.35) in app.c `kt_extra` (ui/kick.c `kpre_extra`); the kick memories
  begin as the eight in order, round (0.9.33, FLEXOR: KICK 7 TERROR, KICK 8 SPINE; 0.9.39: the eleven, `KMEM_ORD`; `kmem_extra` / `kmem_extras` their rest and
  their PRESET stored, on a new FM-1, RESET ALL, ALL KICKS; a saved memory never changed: a PRESET never stored is read as
  the first six, round, `KICK_PRESETS_MEM`). Kick listening pages: the host's
  `kset NAME VALUE` (ui/main.c) sets a kick exactly as its knobs show it (`kset sw.dst|sw.drv|sw.peq|sw.xsb 1|0` the
  black keys' switches, 2 Dec 2026). After a `restore` the simulator stays muted until PLAY (app_panic's `muted`): tap
  PLAY twice before recording.
- FLEXOR's kicks as he plays them (2 Dec 2026, his backup of the FM-1 he plays daily, read in the simulator: `restore
  FILE`, then the host's `kdump FILE` a kick at a time; FLEXOR: "le kick 12 est parfait, en live j'active progressivement
  et dans des ordres différents le drive, la distortion, le pre eq et le xsub split et il sonne bien à tous les niveaux,
  il faut que tu te serves de ça ... souvent les kicks dans les tests d'écoute sont complètement à côté de la plaque"):
  his reference is a TERROR-based kick with everything moderate so that DRV, DST, PEQ and XSB stack in any order: a 42 Hz
  SUB with a long CLEAN tail (~1.3 s, SUB layer DRIVE 50 %), PUNCH ~93 Hz short, no GRIT layer, a short CLICK; DRIVE
  (INTENSITY) low (~25 %), DISTO ~16 %, SCREAM ~12 %, D+ TYPE RECT with its DRIVE at the bottom and FIZZ below 0; a
  pitch DROP of ~20 over ~170 ms; the PRE EQ a wide low boost (+6 dB, Q 0.2) and a narrow resonant mid (+5 dB at ~340 Hz,
  Q 8) into the distortion; the SUB SPLIT at 40 Hz, clean; the KICK EQ lifting low, mid ~1.7 kHz and high a few dB. His
  other worked kicks share the PRE EQ's resonant mid (340-400 Hz) and an XSUB at 40-50 Hz. He plays at 230 BPM with BREAK
  TIME HALF, his BUILD KICK a short, dry copy of it (DST and DRV off) and AFTER DROP KICK the long one. Listening pages:
  start from such a kick (moderate, toggles off, then each and all on) rather than a built-in pushed hard.
- Built-in kicks remade (14 Nov 2026, 0.9.39, FLEXOR, by ear on https://claude.ai/artifact/GrjudTKC9s5nDRimcGXYEx, store `choix`;
  PRD A-54k): K1's round `KICK_PRESET_ORD` 909, 909 DRIVE, TECHNO, EARLY HC, ROTTERDAM, INDUSTRIAL, TERROR, SPINE, GABBER,
  MILLENNIUM, DOOMCORE; DISTORTO out of it (table index 5 kept, `KICK_PRESET_DISTORTO`: a kick saved from it keeps its name);
  the table's indices never move (`kick_lab_t.pre` stores them): append new kicks at the end. Each preset: kick.c PRESET +
  PRESET_X, app.c `KT_X` (SYNTH, LAB, KICK EQ: flat since 0.9.47 but TERROR's and SPINE's LOW +5 dB, FLEXOR: never a band above +5 dB on a built-in, now or later, `KT_EQ_MAX`; `on` 0: ROTTERDAM, DISTORTO, the EQ left as it was). The memories `KMEM_ORD`
  (ROTTERDAM KICK 4, the start's `kslot` 3; EARLY HC KICK 5). His taste for new ones: drive and distortion, SUB and tails
  medium to long, TAIL MODE CLEAN, tails not shrill (a page measures above 3 kHz in the tail: TERROR's -40 dB the mark).
  A built-in picked (K1 / OUT K4) turns DST back on when it has DISTO (selk_hi bit 4, 0.9.40, FLEXOR), DRV with a DRIVE,
  SUB with a SUB FX (bit 6, 0.9.43); SUB DRIVE is the SUB layer's effect, so the preset's own.
  The host's `kset LAYER.level|pitch|decay|tone|fx|fa|fb|wet`, `syn.*`, `lab.*`, `t.*`, `t2.*`, `csub` set any of a kick raw.
- WAVE TYPE (`set.wstyle`: REKORDBOX / SERATO; HOME › SETTINGS K2 alone since 0.9.25, GLO EFFECTS' K3 before; SYSTEM shows
  none of HOME's SETTINGS any more, FLEXOR; common.c serato_col; the kick's RGB and cdj.c) and EDIT
  VIEW (KICK › KNOBS › TOOLS K3 since 0.9.29, SYSTEM › EFFECTS K4 before; `set.kfocus`: the whole kick / the part edited: kick.c kv_ms, kv_kick) (10 Nov 2026, 0.206).
- TUTORIAL (0.211, FLEXOR: "a sober name"): ui/tutor.c (included before screen.c), TUT[] steps (lesson, condition TC_*,
  keys and buttons to blink, text), `set.tut` (appended: 0 off, 1..TUT_N the step, 0xFE done, 0xFD the mode asked (0.229); a new FM-1 asks,
  an older save not), the counters tut_* in common.c; the header draws the step (screen.c); SETUP K3 left of
  BEGINNER; GLO quits, SEL + GLO skips. 0.212 (FLEXOR): HOME first (on PERFORM already, HOME stays: tut_home_stay),
  OUT's K4 the built-in kicks (0.223: BEGINNER's KICK page, K1). 0.235: 23 steps in eight lessons (0.244: 25, the OVERLAY page; 0.246: 24, the ARP key's step gone, FLEXOR: not relevant; 0.252: 26, THE PATTERN before THE KICK, then the kick and the snare heard stopped on keys 1-4: `tut_heard`, a key after the last knob turn; 0.9.3: 31, lesson HOME after the break's: GENERATOR, SETTINGS, KNOB 1 the slices, PERFORM, HOME held, TC_HGEN..TC_HHOLD), BEGINNER as FLEXOR
  chose it (ALGORITHM a break, ARP + K1, K2 DISTO, EDIT to SHAPE and K3 TAIL, SELECT to the SNARE and its PRESET / FX,
  the FX page's PRESETS). 0.213: a step done waits 5 s (`TUT_WAIT`, the header counting) only where there is
  something to hear (TUT[].wait: slices, effects, kicks, DISTO, steps, the drop); a button step goes on at once. Off a step's page the header says the way back (0.248, `tut_away`); the page buttons a step doesn't ask for are held back (0.249, `tut_btn_ok`); the steps say KNOB 1, not K1. AUTO SAVE (0.250, FLEXOR): off while the tutorial runs, on at its end or quit; the first start's BEGINNER turns it on. Keep
  its steps true when a control they teach moves.
  The way out (18 Dec 2026, FLEXOR: "un moyen d'annuler le tutoriel ... un petit prompt qui apparaît au bon moment pour
  quitter le tutoriel et aller sur le mode débutant simple"): GLO asks (tutor.c `tut_glo`, QUIT THE TUTORIAL? GLO AGAIN:
  YES, TUT_GLO_MS 3 s, any other button lets it go), again: tut_quit (set.novice 1, BEGINNER MODE / TUTORIAL: SETUP K3)
  on PERFORM (home_back); a held-back button counts (`tut_stray`: FOLLOW THE STEP, from the second OR GLO: QUIT
  TUTORIAL); `tut_lost` (three held back, `tut_off_t` 8 s off the step's page, 90 s on one step): the header's second
  line LOST? GLO: QUIT THE TUTORIAL every other 2 s (`tut_lost_now`), GLO blinking. Scenario tutaway (tu_lost_a/b.png).
- EDIT ZOOM (0.216, FLEXOR: "a wider view"): `set.ezoom` (appended after `tut`; 0 AUTO), KICK › KNOBS › TOOLS K4 "DRUM ZOOM" (0.9.29; SYSTEM › EFFECTS PRESETS before),
  EZ_MS[] in common.c (250, 500, 750 (0.257), 1000, 1500, 2000 ms; read with `ez_idx()`: EZ_TAG | index, an older save's 3.. one on): kick.c kv_ms() and perc.c draw_perc_big's pw_ms; the time drawn under the HZ.
  The picture's cost grows with its time (kick_rgb ticks the kick: 2 s = 88,200 samples a redraw, main loop only).
- Skins (0.237, FLEXOR's for 1.0): 24 in common.c (SKIN_NAME, SKIN_RGB; picked and named on the artifacts
  https://claude.ai/artifact/QpXSifxqofMdzMw1AM23yr, .../KuYXSJbwFsLJJUTTZRCUU6, .../PZo1tMVjmi2HcoLLJtY3tV), RED
  (SKIN_DEFAULT 10; CHOPPAH 0.237-0.239) to start; names in full (0.239: a foot value wider than 54 px is drawn in FONT_T, 2 px left;
  BREADCRUMBZ, 11 letters, is the widest that fits); set.skin
  carries SKIN_NEW (bit 7), an older save's 0..17 mapped by SKIN_OLD; read it with `skin_idx()`. SETUP shows two rows
  of twelve swatches.
- SETUP (0.213, FLEXOR): the knobs in the screen's order, K1 SKIN, K2 KICK EQ (0.9.57, FLEXOR, EXPERT: OFF leaves every kick's EQ out, flat, the EQs untouched; app.c `keq_flat`, never saved, ON at every start: app_init; WAVE ZOOM until 0.9.1: HOME SETTINGS), K3 MODE, K4 AUTO SAVE
  (0.9.26, FLEXOR, asked several times: never while PLAY runs, once PLAY has been stopped 20 s, `AS_REST`; touching the
  FM-1 stopped holds nothing, his choice; never make it sooner);
  the METER moved to MIDI's K3, EXPERT only (BEGINNER turns it off).
- LIGHTS (16 Nov 2026, 0.9.57, FLEXOR: brightness, levels with a meaning, "pour les pulsations il faut que ce soit
  réglable"): SYSTEM › LIGHTS (`GP_LIGHTS` 7, global.c `lights_*`), main.c `leds()`: four levels, off, the glow (every
  button and key at rest; K1 GLOW OFF / 1-7, `plat_dim_ns` with app.h `APP_DIM_LEVELS`, 6 = 3,200 ns, plat_leds' glow
  before), mid (`plat_lights_mid`: the step playing on a lane's page, seq.c `lit_head`; the SEL functions while SEL is
  held or locked), lit (the FM-1 has no other strength for lit LEDs). K2 PULSE (LP_*: OFF, KICK, 1/8, 1/4, 1/2, BAR,
  while playing, not in a build or a drop), K3 PULSE ON (LO_*), K4 STYLE (LS_*: FLASH FADE BREATHE BLINK CHASE). Stored
  in `set.leds[4]` (the STAB's sslot and rsv8: LED_TAG 0xD0 | GLOW, untagged the defaults; app.c `led_cfg` / `led_put`);
  RESET SCREEN puts them back. PLAY lights green through plat_lights (LED_PLAY_GREEN), as plat_leds did. The page draws
  the lights live (`lt_*`, 20 a second). Probes lglow lpulse lon lstyle llitk lmidk ldimk llitb lmidb ldimb; scenario
  lights.
- Drum presets (11 Nov 2026, in progress): FLEXOR picks styled presets by ear on listening pages (rendered on the
  host); his picks, the prototype engine and the plan in `docs/sounds/PERC_PRESETS.md`. His aim: BEGINNER's drum pages
  only a PRESET and an FX, EXPERT every setting (accessibility: surf the machine first, the depth after).
  0.225: the engine's extras (perc.h PX_*: DROP, DTIME, DIRT, LIFT, ROOM; `perc_set_x`), per memory in `smem` (the
  MELODY's old place, `perc_x()`, `set.pxv` = PX_OK), FLEXOR's presets PP_SN / PP_CP in ui/perc.c with their FX,
  pages SOUND / SHAPE (K4 DIRT) / MORE, BEGINNER's PRESET / FX / LEVEL / TUNE.
- BLACK KEYS (11 Nov 2026, 0.244, FLEXOR): each black key a function (app.c `BKF_*`: PAD_* 0-10, FREEZE and DUB
  back from CHOPPAH, then BKF_ARP, KIL (0.9.50, FLEXOR: the kicks back, the drums' filter `kick_dj` OFF at once, `kil_back_flt`; 0.9.64, FLEXOR: SYSTEM › EFFECTS K4 KICK SWITCH, app.c `ksw_mode` in set.rsv 0x50 | it: SMART (the start) keeps it when turned while the kicks were quiet, pads.c `kdj_quiet`; FLT OFF always; FLT KEEP never), DST, SUB (0.9.43, FLEXOR: a switch, the kick's SUB FX off / on whichever effect, selk_hi bit 6, `subfx_off`, its name SUB FX; never SUB DRIVE itself any more), DRV: 0.9.43, FLEXOR, the kick's DRIVE switch, selk_hi bit 5, `drive_off`, as DST; X2: 0.9.48, FLEXOR, the kicks doubled, a kick on every odd step of a bar with kicks, `kick_x2` bit 0, its LATCH on K1, on at first, half_mt_off bit 3 = LATCH OFF; X4 and TRI: 0.9.55, FLEXOR, a kick on every step (bit 1, LATCH OFF bit 4) and the kicks in 8th-note triplets from the next beat (bit 2, the render's KICK ROLL with krp 4 at 4/3 of a 16th, the pattern's kicks out; LATCH OFF bit 5; 0.9.57-0.9.66 KIL turned TRI off and refused it; 0.9.67, FLEXOR: TRI exactly as X2 and X4, KIL only quiets its roll in the render while held), main.c's loop over the three; 14 Dec 2026, FLEXOR ("il peut y en avoir qu'un seul latché à la fois"): one of the three latched on at a time (app.c `x2_solo`: latching one on, by a press or K1, turns off the other latched ones, their LATCH kept; one held without LATCH leaves them; scenario x2solo); 0.9.80, FLEXOR ("le kill n'a pas de
  latch"): KIL, X2, X4, TRI's K1 LATCH in pads.c's PAD_KNOB / pad_knob_value / pad_knob_turn like the others' (main.c's
  kil_focus / x2_focus branches kept, the same bits); REC KEY: 0.9.58, FLEXOR, the REC button a twelfth black key (`REC_KEY`, bit 27 among the keys, injected in input(); `bk_fn(11)` = `rec_fn`, kx2.rsv[50] 0x80 | fn (untagged KILL BREAK), rsv[51] 0xA0 | assigned (`rec_key_on`); any function but ARP; ARP › BLACK its last key, right, `nbk()` 12 always); 0.9.70, FLEXOR: no SYSTEM › MIDI K4 REC KEY any more: NONE on BLACK (the start) REC records, a function there REC is that key whatever the layout (no CUSTOM copy); a SEL function alone (`kx2.selrec`), SEL + REC plays it, routed as REC goes down (main.c `rk_key`), REC alone records; KBR: 0.9.58, FLEXOR, KILL BREAK, the break out while held (LATCH: a press each), K1 MODE FADE (K2 TIME) / CUT / END FADE (0.9.60, FLEXOR: to the break's loop end, st.step % 32 round, then the fade, `kend`) / BAR END (its last 8th into the reverb, K3 REVERB, and (0.9.60, FLEXOR) into an echo, K2 ECHO OFF / 1/8 / 3/16 / 1/4 / 3/8 in set.rsv6 (0xE5 tag, `kb_echo`), the dub delay set by `brk_fx_kill_echo` while it rings; no REVERB in the chain: brk_fx.c's plate alone, `brk_fx_tail`, q.tail, 8 s), the render's gain `kbrk_g`, kx2.rsv[48..49] (`KB_TAG`, `kb_*`); SDR: 0.9.57, FLEXOR, SUB DRIVE on / off again as before 0.9.43, the SUB layer's effect DRIVE (its mix up from nothing, the SUB FX switch on) then OFF, `BKF_SDR`, last in BKF_*; DRV, SDR, KBR in no preset layout, CUSTOM only (X2, X4, TRI on FLEXOR LAYOUT since 0.9.58)); `bk_fn(j)`, `bkf_mask(f)` (= `PAD_BIT`) follow the layout in use:
  presets CHOPPAH (a new FM-1's and RESET ALL's; BEGINNER keeps the layout in use since 0.9.23, FLEXOR: `bk_preset` no longer forces it; DST's
  switch (`terror_off`: selk_hi bit 4 and a DST key in the layout, `bk_has`; 0.9.71, FLEXOR: a SEL BLACK function or the REC key's counts too, DRV and SUB alike, scenario seldst) and SUB's are each kick's own, FLEXOR 0.9.24), FLEXOR LAYOUT (FLEXOR's, 0.9.26:
  R8 R16 R32 DUB ARP TRI X4 X2 ARP CHS KIL since 0.9.78 (with its SEL layer and REC VNL: see SPL above; R8 R16 R32 ARP ARP TRI X4 X2 SUB DST KIL in 0.9.61-0.9.77, FLEXOR: KIL and SUB swapped; 0.9.58-0.9.60 KIL DST SUB) (FLEXOR: key 5's ARP effect RISE, ovl.c `flexor_lay_fix`, once (kx2.rsv[52] FLAY_TAG) and whenever the preset is picked; REC KILL BREAK; scenarios written on the one before start with the host's `layout_0953`; VNL GAT FLT ARP ARP from key 4 in 0.9.53-0.9.57, FLEXOR's page https://claude.ai/artifact/7m1HPizdCWv5PoPb7JjbgR, store `layout/choix`; RND HLF FLT ARP VNL from key 4 in 0.9.26-0.9.52); keep it exactly; on BLACK KEYS ALGORITHM moves along the keys as K2), CUSTOM (0.9.45, FLEXOR: several ARP keys, each its own effect and LATCH, together: pads.c `arpk_*` in settings' `rsv2`, tagged 0xA7; BLACK KEYS K4 ARP FX; the knobs and the OVERLAY page the one pressed last, `arpk_focus`); stored in `set.bkeys.bk` (the STAB's old 24 bytes: BK_TAG, preset, eleven functions; bk[15]
  BK_PLAT 0xA0 | the K4 LATCH bits of REVERSE, FREEZE, GATE, RANDOM, bk[16] BK_FTHRU 0xC0 | FILTER's K4 THRU BREAK / DRUMS /
  BOTH, 0.9.26, FLEXOR: no LATCH on FILTER; bk[18] BK_BROLL 0xE0 (0.9.50), bk[19..23] the ARP effects' THRU (0.9.51), none free now: older saves hold the STAB's leftovers there). ARP's
  tabs in EXPERT (`ui.opage`, ovl.c; SELECT both ways, 0.9.52): ARP EFFECTS (ALGORITHM the 16 effects in order, `ovl_step`, 0.9.52, FLEXOR; SEL + ALGORITHM the break there), BLACK KEYS (bk_turn, draw_bk), SEL BLK (0.9.49, FLEXOR, SEL KEYS at first: each black key a second function pressed with SEL held or locked, `kx2.selk` (1 + BKF_*, 0 its own) appended to OBJ_KX2; 0.9.70, FLEXOR: the REC key's too, `kx2.selrec` appended after `kit`, any function but ARP, bk_sel_dn bit 11), SEL WHITE (0.9.50, FLEXOR: each white key a shortcut with SEL, any kind on any key: NONE, KICK, PATTERN, BREAK, EFFECT, DROP, KIT, TRACK (0.9.63, FLEXOR: the whole track, stopped at once, playing at the break's loop end: main.c `trk_want`, track.c `trk_seam`, no restart; on the KICK and drum pages, stopped, keys 1-4 hear the drums first, SEL or not: `drum_hear_key`) and its value, `kx2.rsv` two bytes a key, ovl.c `sw_*`, main.c `sw_do` / `sw_held`; the tabs' names short, FLEXOR: ARP, BLK, SEL BLK, SEL WHITE (BLACK and SEL BLACK in full since 0.9.53, FLEXOR: there is room), KITS (0.9.54, FLEXOR: sixteen kits, a kick, a break, a tempo, a pattern each, 0 KEEP, `kx2.kit[16]` (kick, break, pattern) appended to OBJ_KX2 and their tempo in `kx2.rsv[32..47]` (`kit_bpm`: BPM - 49; for the pool, whose margin is then 3,076 B of the 3,072 the build wants; a shorter save: all KEEP), ovl.c `kit_*` / `draw_kits`, main.c `kit_apply`; SEL WHITE's kind SW_KIT loads one; RESET's KITS) (a fifth, SETTINGS, every white key at once, 0.9.50-0.9.51: gone, FLEXOR: the white keys set held, as ever, RESET's WHITE KEYS for all), no OVERLAY label; a white key held: K1 LENGTH, K2 PITCH, K3 MODE, K4 DECAY (0.9.50, FLEXOR: START gone, brk_keyset_t.start bits 4-7, each repeat fading, `brk_key_decay_ms`); 0.9.56, FLEXOR: SEL + a key with nothing assigned (white or black) plays as without SEL, SEL let go after it no tap; SEL + a roll no longer the kick alone; `bk_sel_dn` holds a key's SEL function until let go, app.c `bk_fn`; `bk_fn_shown` for the lights and the strip; 0.9.57, FLEXOR: SEL held or locked and a black key with knobs held, its knobs win over SEL + K1-K4, foot and knobs, main.c `bk_knobs_held`); MORE gone for now (0.259, FLEXOR; its idea: new black-key
  settings, e.g. the ARP effects one a key). SYSTEM › MIDI shows USB and TRS only (no BT box, 0.259). The simulator starts on FLEXOR LAYOUT (its scenarios).
- WT, DISTO's wavetable (9 Dec 2026, a TEST, FLEXOR: "une wavetable de distorsion ... changerait radicalement la façon
  dont je peux faire des kicks", after his Sub Lab https://claude.ai/artifact/3N7zfUqCkXvr9oENW8YSJS, store
  `sublab/choix`; then "dans la Wavetable ... tous les types de disto qu'il y a déjà dans Disto Plus ... remplacer
  complètement cet endroit par la table d'onde"; "plusieurs [tables] sélectionnables qui soient pertinentes"; "mets
  l'onglet wavetable après disto et avant disto +"): DISTO's shaper (TERROR, kick.c's per-sample type branches gone) is
  a wavetable: four tables of nine curves, CLASSIC (D+'s nine types in their order: FOLD CLIP CRUSH RECT TUBE HALF SINE
  WRAP FUZZ), FAT (SOFT TAPE WARM THICK DIODE HARD BUZZ GRIND SQUARE), FOLD (SINE ROUND FOLD 2 FOLD 3 TWIN SHARP FOLD 5
  RIPPLE FOLD 7), DIGITAL (STEPS BITS CRUSH 8 CRUSH 2 OCTAVE GATE SPIKE GLITCH PULSE); app/dsp/kick_wt.h made by
  tools/make_wavetable.py (27 x 129 int16, FAT FOLD DIGITAL: CLASSIC never read from it, kick.c wt_cls, 16 Dec 2026; periodic curves read over a period of h, the others over h / (1 + |h|);
  KICK_WT_DCB the curves DISTO takes the offset off; KICK_WT_LEGS each curve's nearest D+ TYPE; KICK_WT_NAMES_ONLY the
  names and counts alone, the UI's and the tests'; regenerate it, never edit it), kick.c `wt_one` / `wt_at` (two curves
  blended), `kick_wt_at` (the pictures). D+ TYPE is the place: kfxm.kwv[20] (kick.h kick_wv_t {pos 0..80, tag 0xD0 |
  table, scan}; app.c `kwv_at`, `dt_table` / `dt_pos` / `dt_set`: dt_set tags it and writes KICK_T_TYPE the nearest old
  type, for an older firmware and the VST); untagged (an older save, a built-in PRESET, RESET KICK, COPY of one) reads
  D+ TYPE n as CLASSIC n x 10, as it sounded (CLASSIC worked out by D+'s own formulas, kick.c `wt_cls`, not read from the table: bit for bit as before, every TYPE, checked on 81 kicks against 7b3facc's engine, FLEXOR: "si ... je peux toujours avoir les exacts mêmes résultats publie tout"; the table's 129 points had smoothed CRUSH's steps and WRAP's jump, heard; its RAM: the dub line 32 samples shorter). The DPL key off sends it untagged (D+ TYPE 0: FOLD), as before. KICK › DIST's second part WT (KP_WAVE,
  part KP_PART_WV KP_BASE + 35; DIST WT D+ SCR HARM XSUB D ENV WRECK MB DRV), the header DISTORTION WAVETABLE: K1
  POSITION (ten detents a curve), K2 DRIVE (D+ DRIVE, selk 4 0), K3 SCAN -70..70 (the position at the hit, back as the
  pitch envelope falls; off_turn's safety), K4 TABLE (the same place in another table); DISTO's AMOUNT is how much is
  heard. D+'s K2 TYPE (selk 4 1: the D+ page, the knob functions, BEGINNER's DIST K3, motions) a curve a detent, its
  table kept. ui/kick.c wv_*, `wv_picture` (the curve at DISTO's real drive, the table 3 x 3 (a waterfall, a perspective and curves stacked as on a photo were tried on 9 Dec 2026, FLEXOR: "revient à la wavetable avec les cases comme avant, rien ne me plaît"), the table's name; DISTO
  OFF grey), drawn on WT and D+ (kfq_page). Host `kset wv.pos|table|scan` (dtype: untagged); probes wvpos wvtab;
  scenario wavetable (kickpost wreck reorg prexsub encfast recounted); engine test. The first TEST's WAVE stage (its
  own DRIVE and MIX, after the DISTOs) gone; a kick saved from it reads untagged. The PRE EQ's bells skip a flat band
  (kc_t `pq_on`; bit for bit). Image 564,216 B. The VST (LB_BIG, 128 breaks, 192 since 15 Dec 2026: the library past 128; its saves of 128 remapped by app.c kx2_load / kfxm_load, lb_old): kfxm past PLAT_STORE_MAX, its rest in OBJ_KFXMB (app.c
  kfxm_save / kfxm_load; the FM-1 one object as ever); the VST's fm1sync translates kfxm's splits and kwv to the FM-1's
  24 breaks and back, its .lbkick carry kwv. Not in VST-X yet. Its curves kept whole (17 Dec 2026): half of each
  symmetric one stored (the same values read, -2.6 KB of flash) was tried and left out: on the FM-1 a curve's read
  goes from 28 instructions to 42-52 in every form tried (a sample reads two: +4-7 % of a WT kick's voice, where the
  overload sheds the FX) and kv_run_ram (.ram_text, SRAM) 120 to 418 B longer, with 212 B of SRAM over the spare;
  on the host +0.2 %. FLEXOR to
  say: keep, the curves by ear, and the Sub Lab's GROWL / HIGH TAME and the kick menu audit (the same page).
- The overload and the kick (9 Dec 2026, FLEXOR: "souvent en overload, donc FX bypassed ... beaucoup d'effets sur le
  kick ... le cœur de ce que j'utilise ... ce qui consomme le plus"): measured on the host (callgrind, a kick as his:
  TERROR, PRE EQ, XSUB, HARMONICS, MB DRIVE, WRECK) the kick's voice is ~46 % of the render, the break ~22 %, the FX
  chain ~15 %; a kick FX slot is 2-8 % of the voice. brk_fx.c's shedding (shed_lv up to BRK_FX_ALL) bypasses the chain's
  slots first and the kick's (FX2, then FX1) only once the chain has none left on (`shed_k`, brk_fx_shed_kick; it shed
  the kick's first before); the screen says KICK FX BYPASSED then; engine test test_overload_kick. kick.c: a layer at
  level 0 (KL_ON) computes nothing (its noise still drawn: bit for bit), the SUB SPLIT two SVFs (hi = the all-pass the
  LR4 sums to, y - 2 sqrt2 bp1, less lo; identical to the rounding): -16 % on such a kick's voice. Tried and left: a
  layer faded under -120 dB skipped (they live the whole beat at 230 BPM, and DRIVE's smoothing rings on: no gain).
  The kick's hits come from the break's steps (after brk_render), so it can't go to the second core ahead of the break.
  Then (10 Dec 2026, FLEXOR: "un moteur de kick qui peut difficilement monter et overload le CPU"), bit for bit (200 random
  kicks and 30 with everything on, rendered before and after, identical): kick_render hands the voice the block from hit
  to hit (kick.c `kv_run_ram`, the loop in RAM: one call from the flash a hit, not one a sample; `kv_tick` the pictures',
  STACK's and the vinyl's single sample through it), the SUB's sine once for the SUB and CLEAN SUB (`ss`), the wavetable's
  saturation once for its two curves (`wt_idx`), CLASSIC's fold only for FOLD and CRUSH, block constants in kc_make
  (`sub_k1`, CLEAN's `sg_c`, BIAS's `wbs`: three divisions a sample fewer): the voice -8 % with everything on, -10 % on
  random kicks (host instructions). The stages' cost with everything on (host, instructions a sample, 1,426 in all, a
  default kick ~546): DISTO 200, TERROR 2 87, the layers' effects 85, PRE EQ 85, SUB SPLIT 81, RUMBLE 62, HARMONICS 61,
  WRECK 58, TAIL MODE SPLIT 56, CLEAN SUB 45, SCAN 35, SCREECH 28. Not done (they'd change the sound or need FLEXOR's
  word): divisions by block constants as products (SUB's / sat, CLEAN's), a stage-at-a-time render over the block.
- KICK › MORE › CPU (10 Dec 2026, FLEXOR: "un onglet avec une vision d'ensemble des paramètres et de leur pourcentage
  ... pour pouvoir en éteindre un ou deux si jamais ils changent pas grand chose au son, mais que ils prennent de la
  place sur le CPU"): MORE's last part (KP_CPU, KP_PART_CPU KP_BASE + 36, chip CPU; kickknobs / klab's ALGORITHM counts
  one more). dsp kick.c `kick_cost` / `kc_cost` (kick.h KICK_CO_*): kc_make on the kick as the engine has it, each
  stage's weight a sample when on, host instructions measured 10 Dec 2026 (VOICE 476, DISTO 167 + SCAN 24, SCREAM 87,
  SCREECH 33, PRE EQ 28 a band, SUB SPLIT 80, HARMONICS 60, WRECK 61, DRIVE ENV 16, RUMBLE 64, CLEAN SUB 19, TAIL SPLIT
  55, a layer's FX 21, TAIL FILTER 21, ASYM 19; STACK its second voice's sum): re-measure (the scratch ablation, a
  stage taken out of a kick with all on) when the voice changes. app.c `kick_t24` / `kick_pk24` / `kick_nb` (plat_ticks24
  round kick_render each block); ui/kick.c `co_poll` (kv_poll, a second: the mean and longest block as tenths of % of the
  block, playing only), `co_picture` (two columns of eight in CO_ORD's order: bar against the kick's whole, the share
  of the CPU playing, of the kick stopped; "-" unused, OFF), K1 STAGE (`co_sel`), K2 ON / OFF, K3 GO TO (`co_go`: the
  stage's page), K4 nothing (ALL ON taken out the same day, FLEXOR: "dangereux"). The switches: each kick's set2.kps[].co (kick_ps_t's first test bytes: co_tag CO_TAG 0xC9,
  co[2] a bit a stage from DISTO; COPY, PRESET, RESET KICK as kps), app.c `co_mask` / `co_off` / `co_put`, applied on the
  copies handed to the engine (kick_sw, `kick_syn_sw`, klab_send, the CLEAN SUB): heard whatever the layout; a stage's own
  page turned clears it (`co_touch` in kick_knob_turn). Probes comask cosel codisto cotot; scenario kickcpu. Image 567,944 B.
- KICK › MORE › LEVEL (17 Dec 2026, FLEXOR: "les kicks souvent sonnent avec des volumes différents ... un procédé fiable
  pour avoir un volume similaire sur mes kicks"; his live: two FM-1s alike but their breaks, into a Teenage Engineering
  mixer at fixed levels, "il faudrait vraiment que le kick soit l'élément principal"; "Go mesure et MATCH"): MORE's
  last part (KP_LOUD, KP_PART_LOUD KP_BASE + 37, chip LEVEL; kickknobs / klab's ALGORITHM counts one more). The kick as
  heard measured on the FM-1 itself: one beat at the tempo (150-600 ms; a RUMBLE: the second beat, its line fed by the
  first), its KICK EQ (brk_fx.c `brk_fx_kick_eq_on`, on a state of its own), K-weighted as the breaks' -12 LUFS
  (`brk_fx_kweight`, BS.1770's). A slice a frame, playing or not, since 18 Dec 2026 (it was whole in one frame, its
  RUMBLE's 8 KB line on the stack, MATCH ALL a kick a frame): dsp kick.c `kick_hear_make` (the engine's kick at VOLUME
  1 into a kick_hc_t on the caller's stack, made again each slice, hashed; its RUMBLE's line in samples |
  KICK_HEAR_RUM), `kick_hear_start` (the voice in brk_pic_mem), `kick_hear` (n samples, the line in the caller's pieces:
  kick_line_t, up to KICK_LN_N 8), `kick_hear_hit`, `kick_hear_room` (brk_pic_mem past the voice); kc_make takes the
  beat (the render's p_spb, LEVEL's own). ui/kick.c `lu_run` (`lu_poll`, from kv_poll each frame): 128 samples at a
  time within KV_BUDGET_MS, its state `lu_job_t` in brk_pic_mem; the line (1,024-4,096 samples) in memory idle
  meanwhile (`lu_line`): brk_pic_mem's rest, the pictures' kv_*_n, then lb_bu_buf unless a group is parked (seq.c
  pat_go and a restore's scratch take it back: `lu_free_bu` drops the measure), then the view not shown's words (kv_rgb,
  or kv_px + kv_wave; `lu_cancel` clears what it took); not enough (a group parked, a long RUMBLE): `LU_WAIT`, MEASURED
  AT THE NEXT STOP. brk_pic_mem one user at a time: the measure waits while a picture shown is worked out
  (`lu_pic_busy`) and drops the others' jobs as it begins; a picture begun drops the measure (`lu_cancel`: kick.c
  draw_kick, perc.c draw_perc_big). Measured again when `lu_hash` changes (the kick, its KICK EQ, the beat: `lu_win`,
  `lu_tx`; under ext_active() the clock's fit moving the tempo less than `LU_HYST`, a BPM, changes nothing), the page
  shown or MATCH asked (`LU_PEND`, the Studio's headless too); until whole the reading grey, MEASURING ... (`LU_OLD`),
  K2's card WAIT. `lu_heard` (+ VOLUME + TRIM as dB). The RUMBLE's line pointer is kc_t `rbuf` and its place kv_t
  `rpos` (rum_pos gone: the voice's own; bit for bit). Each kick's LEVEL TRIM (app.c `lu_trim`, set2.kps[].old[0..1]:
  LU_TAG 0xD8, half dBs -48..24) on the kick handed to the engine (kick_sw: volume x it; kc_make's vol clamp 0..4 now),
  the TARGET set2.chn_off (`lu_target`: LU_TTAG 0x80 | (-4 - LUFS) x 2, untagged LU_TDEF -9.0; its name boxed within
  2 .. 238 px at either end). K1 TARGET, K2 MATCH (`lu_res`: LU_OK, LU_SILENT and LU_VOL0 no TRIM touched, LU_HIGH /
  LU_LOW the TRIM at +12 / -24 dB and the kick still under / over; `lu_say` two lines of 23 at most; a MATCH waiting,
  LU_PEND, is its kick's alone, `lu_back`: another kick picked or K4 TRIM turned drops it), K3 MATCH ALL (five right,
  stopped; `LU_ASK`, begun in lu_run where the page is the FM-1's own, else OPEN LEVEL ON THE FM-1, in BEGINNER (no
  LEVEL on its KICK menu) easy_no's IN EXPERT: SETUP K3; `lu_all` the kick + 1, `lu_back` the one it began on, `lu_cnt`
  those silent + 32 x those at a limit, told at its end; kick_mem_go takes no A/B meanwhile; `lu_all_end` /
  `lu_all_stop` back on its kick, MATCH ALL STOPPED: the page left, PLAY, a MIDI Start, SAVE (store_all; AUTO SAVE
  waits), a kick picked, the kick changed elsewhere; and first of all any press, any turn but LEVEL's own K1-K4 alone
  (main.c input(): `lus`, then the press or turn acts on the player's kick, never the one measured; one that leaves
  LEVEL says MATCH ALL STOPPED last, one that stays its own message), any Studio edit but LEVEL's own knobs
  (app_sysex's ed_turned); LEVEL's knobs wait), K4 TRIM. Its state one object, `lu_st` (in .data: its bytes merged
  among the others' cost 16 B of SRAM), cleared whole by `lu_reset` (app_ui_init). Measured on the host: the kicks
  matched at -12 come out within ~0.5 LU of each other (5 LU apart before), at -9 within 0.5 but the 909 (~1 LU under:
  the limiter, its peaks); breaks and kick share the scale (a kick at -12 about as loud as a break). Probes klu klu1
  klutrim klutgt kluall luon lubegun kabsig luclash luneed lufreed; host commands expect_msg, lu_step N, ext_tempo X10,
  kick_part P; scenarios kickloud levelslice levelall; tests/engine/fuzz_engine.c's level part (the line in pieces
  against one piece, bit for bit); tools/soak_wide.py's LEVEL (--no-level: the script as before). Image 572,680 B on
  c10bf64 (+2,896 B: lu_run 902, lu_done 376, lu_line 210, kick_hear 200, input() 188 ...), 559,240 B with the
  Huffman-coded bank (merged 18 Dec 2026), SRAM free 3,284 B (the CUSTOM BLACK SPLASH SFX VINYL 578,748 B, 558,668 B
  merged). Not in VST-X (its own engine).
- The rolls never cut (15 Dec 2026, FLEXOR: "des micro coupures en utilisant les touches noires de rolls", SMTHC4 and
  others): dsp brk.c voice_start_in: a start never cuts the louder voice still fading (a tapped roll's last repeat a sample
  before the step it ends on overwrote it at full: a click and 1 ms of nothing, ~2-4 % of short taps at 230 HALF);
  roll_begin / roll_catch: the roll owns its voice (no GATE, CUT or REST on it; a tape stop ended, bc_tape moved up);
  swap_keep: a roll held across the gapless change caught again on the new break's first step. Everything else bit for
  bit (engine wavs, every CI scenario). Engine test tests/engine/test_rolls.c (run.sh). Not yet in VST-X's own engine.
- HALF SPEED (HLF) crawls (7 Dec 2026, FLEXOR: "le half speed sur la touche noire ne fonctionne pas correctement"):
  since CHOPPAH the steps went on starting a slice each 16th while it was held, each read slowed for its 16th alone (the
  break moved on at full speed, the slices' starts slowed); dsp brk.c suppressed() takes PAD_HALF (the sequencer
  quiet, as the rolls), pads_changed: on, the voice playing runs on (no gate, round the break) or, none, the break's own
  audio from its place; let go, the next step on the grid. Engine test half_run (about 4 slices in 8 steps at 0.5).
- VINYL BREAK and the drums (17 Nov 2026, 0.9.67, FLEXOR: "le vinyl stop coupe le kick"): held with THRU BOTH or KICK,
  the drums' steps come from the render's record clock (app.c `v_pos`, from the pattern's last step `v_idx` + `v_since`,
  advancing by the tape's speed `spd`): kicks and drums further apart down to the stop, slowed by kick_speed/perc_speed.
- DRUM FILTER (17 Nov 2026, 0.9.67, FLEXOR: "moins agressifs, comme sur une DJM-A9"): SYSTEM › EFFECTS K3, the drums'
  filter's kind (brk_fx.c `brk_fx_drum_type` / `brk_fx_drum_hz`, BRK_DFT_*): CLASSIC (as always; untagged), SMOOTH
  (Butterworth, a mixer's taper, narrower), SOFT (6 dB one pole), RESO (a peak); app.c `dft_kind` in set.click_gone
  (0x60 | it: the metronome's old byte), pushed each block before `brk_fx_drums_dj`; the screen's Hz through
  `brk_fx_drum_hz` (pads.c kick_flt_text). SMOOTH: a detent two steps (0.9.68, FLEXOR: "pas assez réactif", kick_flt_turn). Free bytes left: the BT bytes (rsv6[2] bit 3 SEL WHITE's since 0.9.70) `bta_on` / `bta_codec`.
- NOTES IN (16 Nov 2026, 0.9.64, FLEXOR, a TR-8S cutting the break: its crash 49, high tom 50, ride 51 held slices): SYSTEM ›
  MIDI's PRESETS (the four knobs taken), ALL / DRUMS / OFF, app.c `notes_in` (set.rsv6[2]: 0xA0 | bits 0-1 it, bit 2
  VINYL BREAK's LATCH, `vnl_lat`; untagged ALL, no latch); app_loop's `mid_held`: a slice a note holds is let go by its
  note-off whatever NOTES IN says since. VINYL BREAK's K2 its LATCH since 0.9.64 (FLEXOR: HOME's break filter before):
  `lat_bit(PAD_TAPESTOP)` 4, `bk_lat` bit 4, write through `bk_lat_put`.
- BREAK TIME (11 Nov 2026, 0.256, FLEXOR): HOME › SETTINGS K4 (SYSTEM › MIDI K4 until 0.9.1) NORMAL / HALF, `set.bkeys.bk[BK_BHALF]` (the STAB's old
  bytes again: bk[14] BK_VIEW since 0.9.2, bk[15], bk[16] the latches and FILTER's THRU (0.9.26), bk[17..23] still free); brk.c `p_bhalf` (`brk_half_time`): the break a step every other 16th at half
  ratio, the drums' step events, the swing and the clock at the tempo (they count `steps_total - pat_org`, not `step`).
- RESET (0.209; its list since 0.9.52, FLEXOR: DROP, BUILD (with SONG › BREAK), KNOB, KICK, KICK TONE, ALL KICKS, DRUMS, MIX, FX CHAIN, STEPS, BLACK KEYS (was PADS: padset, latches, VINYL and FILTER THRU; the layout kept), ARP (amounts, each effect's THRU, RATE, SWEEP, LATCH, the ARP keys' effects), WHITE KEYS (was KEYS), WHITE LENGTH (0.9.71, FLEXOR: the break playing's keys one slice each, the rest kept), SPLITS (0.9.73, FLEXOR: every break's split OFF, B and bars kept; `RST_SPLITS`), SEL KEYS (`selk_clear`: SEL BLK and SEL WHITE), KITS (0.9.54, `kits_clear`), TRACK, SCREEN, WIPE MEMORY, EVERYTHING: track.c RST_*; add an item when a new setting is worth putting back): after a reset its page's knobs do nothing for 3 s (`RST_COOL`, `ui.rst_done`, rst_cool()), DONE shown.
  RESET ALL's screen (screen.c draw_lobotomy, ui.lobo_t: the names kept) plain words since 4 Dec 2026 (FLEXOR: "quelque
  chose de plus simple, comme du texte"): RESET ALL, ALL SETTINGS CLEARED; the brain and ice pick, LOBOTOMIZED, before
  (656 B of flash). Scenario site's site_reset.png (the manual's screen-reset-all).
  WIPE MEMORY (0.263, FLEXOR: V15 odd after LOAF BREAKER): RESET's item before EVERYTHING, erases every sector of the
  store map but the panel's (track.c `wipe_step`, a sector a frame, plat_data_erase), settings unreadable, `wiped`
  blocks saves until a restart; on the host the store is kept apart, so only the FM-1 really erases.
- Screen mirror (0.9.43, FLEXOR: a computer interface, then a bigger sequencer and kick editor on it later): fm1-base's
  `mirror = true` (fm1.toml; its web page at the site's mirror/, tools/fm1_mirror.py), `APP_REDRAW` (main.c app_redraw);
  for the RAM: app.h MR_SEGW 240 (whole rows), MRQ 2048 (4096 again since 0.9.74, FLEXOR: artefacts on the mirror; RAM 90,060), the CDJ `scope` in the pool: RAM 97,116 of 98,304, pool 340,712 (fm1.toml `pool_spare` 3072: the 8 KB margin spent on it, 3,352 B left; more in the pool frees room first). Image 566,192 B with the Studio: ~15.4 KB left.
- Studio (0.9.43, FLEXOR: "une interface efficace et complète", then "gérer séquenceur, banque de patterns et tracks ...
  comme si j'utilisais un DAW", the RGB waveforms as on the machine): the site's editor/ page (app/site/editor.html, its
  script app/site/editor.js inlined by tools/site_style.py `editor` at SCRIPT; the nav's "Studio"). SysEx (ui/main.c):
  ED_INFO 7 / ED_KNOB 8 (the kick's parts, FX1/FX2 with a fifth byte the part, knob 4 the effect, 5 on/off; the drums'
  pages) / ED_ACT 9 / ED_WAVE 10 (`ed_sysex`, headless: `ed_enter`/`ed_leave`, EXPERT forced); ED_SEQ 11 / ED_STEP 12
  (`ed_seq`, `ed_step`: SEQ's own lane_toggle / lane_knob / seq_turn, patterns as PRESETS, undo); ED_X 13 (`edx_sysex`):
  1 STATUS (early in app_sysex, no canvas: the transport, the track, `scope` columns since a count for the page's live
  deck; `ed_live_t` keeps `scope_on`), 2 any page's knobs through `knob_turn` / `knob_value` / `knob_name` (draw_foot's
  names, its own function since) / `foot_norm` (MIX, SONG's DROP and BUILD, SYSTEM but RESET, ARP and its black keys,
  the FX chain's slots, HOME, GENERATOR, SETTINGS), 3/4/5 a track read, written whole (each item checked), played, 6 a
  group's 16 patterns' pictures (another group read into the canvas, `dx_tp` for its bars 3-4), 7 RGB waveforms
  (kick_rgb, perc_rgb, the break from pcm_a with its slices), 8 transport (tempo, break, PLAY as the button, the breaks'
  names). 0.9.65 (FLEXOR: "très laggy"): knobs and faders move at once in the page (`Panel.loc`, `paint`, `learn`: a
  click's worth learned), the FM-1's value back `SETTLE` 450 ms after the hand stops; status, view reads and waves wait
  while it turns (`busyNow`); `ready` and `ask1` (an older request fails, never hangs) keep connecting clean. tests/editor_link.sh in CI. A local test bench (not in the repository): the host simulator reading its
  scenario from a FIFO (sysex, wait, sysex_log, said_none as a marker) drives the page live in Playwright.
- The Studio in the VST's look (27 Nov 2026, 0.9.87, FLEXOR: "quelque chose qui ressemble le plus possible à la VST ...
  contrôlé avec la machine ... mettre une emphase ... la VST c'est beaucoup mieux pour éditer"): app/site/editor.html
  restyled as the plugin (LOAF LORD skin, Barlow Condensed, the VST's skins BLOOD TOXIC ICE RUST PAPER in the theme menu;
  Studio's Loaf / Nexus / Acid gone, an old choice read as LOAF LORD), its header (the LOAF LORD, app/site/studio_img/face.png,
  copied by site_style.py `editor`; PLAY, TEMPO, BREAK, PATTERN, the master's live scope as the VST's), `CATS` the eight
  categories and `TABNAME` their tabs (editor.js buildNav; the views as before), every knob a card row with a value bar
  (Panel.knob: dragged sideways or up), the pads (the drums by ED_ACT 2, the black keys' functions by their short names
  BK_SHORT, a click their settings in ARP; the keys themselves stay on the FM-1: the mirror's remote needs the mirror on),
  the VST's word (`vstbar`, hidden for the visit by its ✕) and the welcome's STUDIO / VST side by side. Test
  tests/studio_page.sh (tests/studio_page.mjs: the simulator driven as a scenario through a FIFO, "sysex", "wait 30",
  a "sysex_log" file a cycle: --serve hands the app no SysEx), in CI.
- The Studio follows the FM-1 (4 Dec 2026, FLEXOR: "mettre à jour le studio ... contrôler la machine avec plus de visuel
  ... le calquer sur la VST le plus possible ... les patterns de break et tout"): main.c ED_X 9 MODEL (`edx_model`:
  draw_foot run with `ex_cap` set, `cap_tab` / `cap_part` / `cap_card` noting the tabs, the part and the foot's cards with
  their context, as the VST's lb_cap_*; the black keys, lit, where the hands are: seq_lane, pl_row, mo_lane ...), 10 VIEW
  {kind, op, a, b, c} (`edx_vedit` then `edx_view`: 1 black keys, 2 ARP, 3 MOTION, 4 CHAOS, 5 SPLIT, 6 DROP / BUILD, 7
  STEP, 8 BRK SEQ: lbcore's lb_view / lb_bseq in bytes), 11 NAMES (`EX_TBL`: BKF_NAME, BKF_LONG, OVL_NAME, SK_NAME,
  PL_FX_NAME, SROLL_NAME, BKG_FAM, BKP_NAME, MO_KIND_NAME), 12 INPUT (the Studio's hands: `ex_btn` / `ex_keys` OR'ed in,
  `ex_enc` added, through main.c's plat_keys / plat_buttons / plat_enc wrappers; let go 2 s after its last request, `ex_t`).
  global.c `pl_toggle` (poly_key's, the Studio's step). editor.js: `M` the model (~3 a second), `viewFor` the view its
  page wants (followed: categories its page buttons, tabs SELECT by the difference, LIVE HOME held + SELECT, SOUNDS SEL +
  EDIT, as the VST's goDomain / goSource), the K1-K4 bar `#kbar` (turns as EN_K1..), the pads (black keys, REC, white
  keys; Shift + click held), the views bseq bkeys arpfx motion chaos split drop step gen brk groove page; `.fm1` the FM-1's
  place framed, `.glow` what moved. An older firmware (no MODEL): the Studio's own views as before. Image 578,052 B
  (~3.5 KB left). Test tests/studio_page.sh (each view reached from the page, a BRK SEQ step, the row).
- Studio X (9 Dec 2026, FLEXOR: "un mode Studio X avec le layout de la VST X ... un petit menu ... discret sur le côté
  ... changer le layout"): app/site/editor_x.js (inlined after editor.js by site_style.py `editor`), the view "x":
  VST-X's one page (the break and its roles, the pattern grid BREAK / BRK SEQ's five / the four drums, the black keys,
  the step's settings, KICK DRUMS MIX cards, VST-X's floating windows: KICK, PRE EQ, KICK EQ, DISTO, SUB, SCULPT, the
  drums' editors, BRK MIX, CHAOS, SPLIT, BUILD, ARP, DUCK, CROSS, FILTER, MASTER, FX) over the same SysEx as the Studio,
  never moving the FM-1's page (ED_X 2's page, the ctx put back). The gear on the right edge (#xGear): LAYOUT STUDIO /
  STUDIO X, kept in localStorage `lb.layout`; body.studiox hides the Studio's rows. Firmware (dev, after 0.9.128): ED_X 2
  on PG_CHAOS / PG_SPLIT takes a = 1 + chpg / sppg (o[2] says which), ED_X 10 kind 9 COPY / PASTE (main.c `ed_clip`: the
  kick, a drum, the drop, as SEL + ARP); an older firmware: those parts say UPDATE THE FM-1. The replies checked (same
  day, FLEXOR: "le studio ... m'affiche des caractères qui n'existent pas ... quand la machine est très chargée"):
  editor.js `answers` (each request's answer head: a late one for an older request is dropped, never read as another's),
  `str` printable bytes only, the wait longer while answers come late (`slowMs`). Test tests/studio_page.mjs (Studio X
  after the Studio's checks; its firmware parts only when main.c has them).
- Site stats (27 Nov 2026, FLEXOR: "connaître la fréquentation du site"; his choice GoatCounter: no cookies, no consent
  banner): tools/site_style.py `GOATCOUNTER` (the account's code; empty: nothing added) and `stats`: its counter on every
  page but atelier/, and an event (`download: NAME`) for each link to a .fwsc, a .zip or a release page clicked. The
  dashboard: https://loafbreaker.goatcounter.com (FLEXOR's account, code loafbreaker).
- Start in 5 minutes (27 Nov 2026, FLEXOR: "la page start in 5 minutes ... un bouton blanc comme install ... dans la page
  d'accueil"): app/site/start.html at start/ (site_style.py page_of "Start", PAGE_OF, SECTIONS' Manual tab): the tutorial,
  five steps with the manual's screens (../manual/img/), three things to remember, the way on; the front page's hero and
  "Three steps" a white button to it (.btn.p); fmhub.json's `cheat` link to it. Keep its steps true when a control moves.
- The site in look A (27 Nov 2026, 0.9.88, FLEXOR: "une identité visuelle un petit peu plus marquée, un petit peu plus
  LOAF BREAKER, avec des onglets un peu plus digestes"; "des choses plus claires et plus simples"; "publie le site"):
  the VST's LOAF LORD look (app/site/site.css: near black, bone, a halftone grain; Barlow Condensed, Barlow, Pirata One
  for the name, JetBrains Mono; CHOPPAH's variable names kept, --amber the bone accent). tools/site_style.py `top`: every
  page's header, the LOAF LORD and the name, five entries (`SECTIONS`: VST; Firmware: Install · Update, Try it (emu/),
  Backup; Sounds: Breaks, Drum samples (import/); Tools: tools/, Studio, Live, Mirror, App; Manual: Start in 5 minutes,
  The manual, Control map), INSTALL, the entry's pages as tabs under it; `FOOT` the footer; its own CSS (TOP_CSS) so it
  holds on fm1-base's backup/ and mirror/ (`fm1_page`: their colours over theirs, a plain title) and the Studio (compact).
  The front page is app/site/home.html (`home`: make_site.py's replaced, its version read from it): the LOAF LORD's
  title and face (app/site/img/lord_title.png, lord_face.png, the VST's), "Hardcore kicks and breakbeats on your FM-1",
  three things you do, three steps, the VST, the genres; the machine's own words (DISTO, PRE EQ, R8 ...) stay in the
  manual. Every page opens on a plain sentence (`.intro-lb`, `.steps-lb`: install, emu, backup, mirror, breaks, import,
  vst, tools). app/site/tools.html (tools/): the four tools, the VST "far better" for editing. Still to come (FLEXOR's
  pages artifact): Start in 5 minutes as its own page, the manual's contents by task, What's new, Kicks.
- Drum samples (15 Nov 2026, 0.9.45, FLEXOR: "importer des samples type snare, hi-hat, clap", the site's IMPORT tab): a kit
  of three in OBJ_BLE's two sectors (0xDE000, 8 KB: no Bluetooth, nothing else writes there; app.c `KIT_AT`, `kit_scan`,
  `kit_ent`, `kit_name`, `kit_has`), IMA ADPCM read from flash as it plays (perc.c `perc_set_sample`, `sample_tick`;
  adpcm.c `adpcm_at`); a drum plays its sample while its perc_x PX_RSV is PX_SAMPLE (the last PRESET, ui/perc.c
  `pp_nb` / `pp_n`, `perc_smp`); SysEx zone 2 (`kit_sysex`: 1 INFO, 2 BEGIN, 3 DATA, 4 COMMIT, 5 READ, 6 DELETE);
  app/site/import.html (site_style.py `imp`, the nav's Import), tools/kit_frames.py the same kit in Python; tests
  drum_kit.sh, import_page.sh. WIPE MEMORY erases it (the store map's), RESET ALL keeps it.
- Kick Lab 2 (14 Nov 2026, 0.9.45, FLEXOR: "une refonte ou des additions ... qui changent vraiment la donne", by ear on
  https://claude.ai/artifact/DZpTr7uf1rQ1DB1kyH4Dww, store `lab2k/choix`: 11 ideas and 8 whole kicks prototyped in numpy
  over the built-in kicks recorded from the host; he liked HARD 909's dry attack and ROLL's chopped tail, turned down
  vowels, FM, metal, room, width, ZAAG "too acid"; the inventory (keep / merge / remove) not answered yet): ATTACK's TOK
  (part 33, KP_TOK) and TAIL's GATE (part 34, KP_GATE), each last in its section (the parts before kept where they were), kick.h `kick_x2_t` / `kick_set_x2` (kc_make reads p_x2; STACK's
  attack voice has none), each kick's in `kx2` (pool, OBJ_KX2 = OBJ_NG0 + 3, its own object so the KICK LAB's sizes and
  every save stay; a built-in PRESET, RESET KICK, ALL KICKS, RESET ALL clear it; COPY copies it); scenario kicklab2.
- No Bluetooth, ever (FLEXOR's rule). The GLOUPI BREAKS start-up photo must never come back into the repository. FLEXOR's
  sleeping photo (art/egg_sleep.png, commit afbbd5c, 6 Nov) stays in the history: FLEXOR, 12 Nov 2026, no purge.
- Fonts: `font_trim` is on (fm1.toml, 9 Nov 2026); `font_pack` too since 9 Dec 2026 (FLEXOR: "ok pour A2", for room:
  each glyph's alphas Huffman-coded, -1,196 B), read by tables since 17 Dec 2026 (ui/common.c `gt_text` / `gt_decode`:
  each alpha and its code's length at once from `gt_tab`, 64 entries a code for T XS B, 576 B of RAM, made at a face's
  first glyph by `gt_long`, font_alpha's own walk; a code longer than 6 bits walked as before): app.h's APP_FONT_CACHE
  (the glyphs drawn lately kept decoded, 9-17 Dec 2026, 1,412 B of RAM) and gfx.c's cv_text / font_cached no longer
  built; the same pixels (200,000 random strings against gfx.c's, every scenario's shots). Any code reading a glyph's
  rows itself goes through `gt_decode` (or gfx.c's `font_alpha`) under FONT_PACK (common.c cv_textn, the big text: it
  read the rows as nibbles, noise from 9 Dec to 14 Dec 2026, FLEXOR: "un espèce d'artefact bizarre ... pas le chiffre");
  the box's three header bytes (left, top, rows) stay plain. LOAF BREAKER draws in FONT_T, FONT_XS and FONT_B only
  (cv_text2 for bigger: those doubled). fm1-base still generates S, M (~5 KB trimmed) and L (~9 KB trimmed, 31 px), left
  out of the image as never read. FLEXOR asked to be reminded of them whenever bigger or other text would help (a big
  tempo, a title): say what one would cost then.
- The main loop's frame (17 Dec 2026, the ui track: the keys' and knobs' latency, the main loop's time the gapless
  glide and the drop's kick need; nothing seen changed): measured on the host with callgrind, a tour of every page and
  tab playing (10,312 frames), clang -Oz the FM-1's stand-in: from c10bf64 a steady frame 233 k -> 119 k instructions
  (-49 %), a page's first frame 2.18 M -> 1.29 M (-41 %), a frame after a knob or key 2.61 M -> 1.97 M (-24 %: the
  kick's pictures whole in it on the host). How: the text by tables (Fonts); the canvas filled two pixels a word
  (common.c lb_begin, lb_rect) and rows_send's row hash a word at a time (`LB_ROWW`, little-endian), both through
  `lb_px2` (may_alias) between `LB_FENCE()`s: the empty compiler barrier spelt `__asm__ volatile("" ::: "memory")`,
  the one inline asm base/tools/build.py's checks let through (`__volatile__` fails the device build); SCREEN FX's
  cards an effect a loop (global.c sfx_cards); pl_empty a byte at a time; PLAY's radio discs the strip's rows alone;
  SYSTEM › RESET drawn again only as it changes (it never set panel_drawn: every frame before). SCREEN FX moves only as
  strips are sent again (GRAIN, VHS draw sfx_rand; RGB, SHAKE, STROBE follow the kicks and drops): a page's periodic
  redraw taken out must stay while set.sfx_on, as RESET's. Proof each time: every CI scenario's screen hashed at every
  frame (the host's clock shimmed), shots, wavs, logs the same (the blit counts apart). Device: image +1,488 B, SRAM
  free 3,284 -> 4,100 B, RAM code the same.

## Layout

Porting to other hardware (FLEXOR's question, 10 Nov 2026): `docs/PORTING.md` (the 31 `plat_*` the app calls, 18
without Bluetooth; the screen, the controls, the order of the work). Keep it current when the app calls a new one.


`app/app.c` is the core (settings, patterns, MIDI, the render); it ends by including `app/ui/*.c` in order (common,
fx, pads, keys, global, ovl, seq, kick, perc, mixer, track, tutor, screen, cdj, main; bta.c and demo.c, CHOPPAH's Bluetooth
audio page and demo, removed 29 Nov 2026): one unity build, so a page file sees what the
files before it define. `app/dsp/*.c` are separate `o2` units (brk, brk_fx, kick, perc, ovl, …).

## Hard rules

- `app/dsp/` stays platform-free: no `plat_*`, no fm1-base headers, no libc beyond `<stdint.h>`. It must build with
  plain `cc` (tests/engine) and as fm1-base `o2` units.
- **No double precision** anywhere in `app/` (the device build rejects it): `f` suffix on every float literal,
  no `math.h` in dsp (use `brk_math.h`). `tests/engine/run.sh` builds with `-Wdouble-promotion -Werror`.
- No 64-bit division on the device (no libgcc `__udivdi3`): keep sample maths in 32 bits.
- The render (`app_render`, `brk_render`) runs in the audio interrupt: no flash writes, no blocking, no
  allocation. Main loop → render through `brk_*` setters (single words) and the key queue.
- Pool RAM budget (PRD 8.2): canvas 240×60 (28 KB) + PCM buffers; the build wants 8 KB of the 344 KB spare.
- Flash writes stall audio: only on SAVE or while stopped.
- Settings (`settings_t`, magic CHP7) only grow at the end: append new fields after the last one (`fxx`, each FX slot's extras) and
  give them defaults in `settings_defaults()`; a shorter (older) save loads into the front (`SET_SIZE_MIN`: the
  offset of the first appended field, `rsv2`, the dropped fills' bytes; keep it there).
  Anything else needs a new magic (saves lost). Patterns are their own object (`OBJ_PAT`, 0xDA000, magic PAT1).
- No Bluetooth in LOAF BREAKER (FLEXOR's rule): app/fm1.toml has `ble = false` and `bt_audio = false` (CHOPPAH's
  were true: ~40 KB and ~37 KB of flash). Their app hooks (`APP_BLE_AT_BOOT`, `BP_MQ_ATTR` in app.h) stay as
  CHOPPAH's, inert; never turn either back on.
- Flash: the app slot is 581,564 B (`APP_SLOT` 0x8DFBC in base/tools/fm1pkg_make.py: not 581 KiB); 577,288 B used at
  0.192 with a 357 KB bank; 561,424 B at 0.220 (9 breaks); 568,492 B at 0.225 (the drums' extras): **~13 KB left**. **580,660 B at 0.9.26 (the latches and FILTER's THRU): ~0.9 KB left; 581,312 B at 0.9.30 (GLO EFFECTS' cards): 252 B left; then AMEN15 174 out (FLEXOR): 554,144 B with the drums' 64 steps and VINYL BREAK's platter (its face 2 KB, app/face_data.h from tools/make_face.py): ~27 KB left; RAM 96,396 of 98,304; .ram_text 17,200 of 32,768. 556,928 B at 0.9.32 (the player's breaks in two zones, TERROR and SPINE): ~24.6 KB left; 557,160 B with KICK 7-8 TERROR, SPINE; 540,896 B at 0.9.34 with FLEXOR's five breaks (9, 282.3 KB): ~40 KB left; 573,120 B with his sixth, OBEDIENC165 (10, 313.8 KB): ~8.2 KB left; 560,368 B at 0.9.37 with THINK at 16 kHz (breaks.txt NAME `16000Hz`, a line's own rate; FLEXOR): ~20.7 KB left; 556,144 B at 0.9.38 with SHUFFLE 190 for OBEDIENC165: ~24.8 KB left; RAM 96,508; .ram_text 17,400. 557,312 B at 0.9.39 (the eleven built-in kicks): ~24.2 KB left; 529,044 B at 0.9.40 with AKIRA 190 out (9 breaks, 269.8 KB): ~51.3 KB left; 555,956 B at 0.9.43 (10 breaks, 296.1 KB: THINK out, FOCUZ and TIMES in): ~25.6 KB left; 573,148 B at 0.9.45 (TOK, TAIL GATE, the ARP keys, the drum samples): ~8.4 KB left; RAM 97,372 of 98,304; 573,832 B at 0.9.48 (X2): ~7.7 KB left; 574,520 B at 0.9.49 (SEL KEYS): ~7 KB left; 576,524 B at 0.9.50 (SEL WHITE): ~5 KB left; 578,052 B with ARP › SETTINGS and the keys' DECAY: ~3.5 KB left; RAM 97,436; 578,736 B with SONG › BREAK: ~2.8 KB left; 552,240 B with DETEST and TIMES out, BANGPHS 155 in (9 breaks): ~28.6 KB left. LFO held + K4: the FX fader (0.9.50, FLEXOR), the FX page's tabs FX MIX nn%.**
  RAM .data+.bss 93,292 of 98,304 B at 0.225 (the drums' room, 5.8 KB of 16-bit lines, is in RAM): ~5 KB left; the
  pool has ~10.8 KB (it could take the room's lines). The break bank (`CH_BANK`) is most of it (Huffman-coded since
  17 Dec 2026: 149,493 B for the five; image 556,344 B, ~25.2 KB left; 559,240 B with the LEVEL fix of 18 Dec 2026,
  ~22.3 KB left; 561,924 B on dev dc5200f, 18 Dec 2026, with HOME › KICKS' TEST and the optimisations merged: ~19.6
  KB left; SRAM free 4,356 B of the 3,072 kept spare).
  New features are welcome before 1.0 (FLEXOR, 11 Nov 2026: "not that close to 1.0, I want to perfect the firmware");
  anything big needs something taken out first (ask FLEXOR what).
  Block-rate engine code is `BRK_COLD` (built for size) and calls the shared maths (`brk_exp2f_c` and the like,
  brk_math.c; the UI too) instead of an inline copy; the FX chain's per-sample loop (`fx_samples`) is `BRK_RAM`:
  .ram_text on the FM-1 (fast, packed in flash), so nothing it reaches may be a call (`BRK_INL` in brk_fx.c forces
  inlining; the build fails on "ram_text contains calls"; flash code reaches it through a pointer). CPU: the render
  must stay under its 5.8 ms block, or audio glitches and the watchdog resets the FM-1 (0.9.26: brk_fx.c's slot_run works out
  one side while the two are the same, `mono`; an effect that makes them differ must be in `FX_STEREO`); `APP_OVERLOAD` sheds FX slots
  as a last resort (PRD E-7). Compare an engine change's cost on the host against the last release before shipping (`APP_SYS_TEXT` in app.h draws the platform's screens in CHOPPAH's faces,
  saving fm1-base's fonts): check `./build.sh`'s image line;
  the canvas is 240×60 (`APP_CANVAS_PX`), so draw in strips of ≤ 60 rows (draw_fx / draw_key draw two bands).
- Breaks: `breaks/breaks.txt` (paths relative to `breaks/`) marks with `*` the WAVs built into the firmware;
  `./build.sh` regenerates `app/bank_data.h` (never commit it, never edit it). The bank has 400 KB (`IMAGE_CAPACITY`
  in `tools/prep_breaks.py`, the bank as built into the image: Huffman-coded since 17 Dec 2026) and 16 slots, a break at most `CH_PCM_MAX` 106,496 samples (pool ~326 of 344 KB). The breaks are the bank's only: brk_synth is the no-bank fallback (and
  the tests'). The player's own breaks (0.9.32, FLEXOR, from CHOPPAH 1.4's custom break): two banks (zones, `CU_ZB`, `CU_MAX` 4 each, FLEXOR 14 Nov 2026): zone 0 0x93000 (XDATA0 + the data area up to OBJ_KLAB, 35 sectors, 140 KB), zone 1 0xE5000 (XDATA1, 23 sectors, 92 KB), five to seven breaks; in XDATA never "AT" at a sector's 0xF06 (the update loader's record: the page's `atFix`, the FM-1's `cu_at_ok`); a 0.9.32 TEST's bank at 0x97000 (`CU_OLD`) read until zone 0 is written, written whole over USB SysEx from the site's BREAKS page (`app/site/breaks.html` -> breaks/, its library breaks/lib/ made by `tools/break_lib.py` from breaks.txt's 70 at site build; `app_sysex` in ui/main.c, the canvas as scratch); present, they come AFTER the bank's, zone 0's then zone 1's (`slot_of`, `n_user`, `n_uz`, `n_bank`: saved break numbers keep theirs); tests/custom_break.sh and tests/page_parity.sh in CI. FLEXOR: no hiding of the built-in ones. The breaks stay 2 bars (32 steps; a one-bar break plays twice, LO-FI 165 was one in 0.196-0.199).
- Releases are automatic: every push to `loaf` is a release. Numbers A.B.C since 12 Nov 2026 (FLEXOR: "on passe en
  0.9.1"): the last `loaf-vA.B.C` tag's patch + 1 (`scripts/loaf_version.sh next`), or `./LOAF_FROM` if higher
  (0.9.21 now, FLEXOR: "on va dire 0.9.21"; then 0.9.22 ...; write 0.10.0 or 1.0.0 there for a new minor or major). Before: X.YY, 0.02 to 0.267. The package's own
  number (fm1-base's X.Y.Z, two digits each) is `scripts/loaf_version.sh pkg`: 0.267 is 1.0.68, A.B.C is A+2 . B . C
  (0.9.1 is 2.9.1, 1.0.0 is 3.0.0), always above the one before (`check` in CI). After 0.9.99 (28 Nov 2026, FLEXOR: "on
  reste en 0.9 dans tous les cas"): 0.9.100, 0.9.101 ... (the package A+2 . B + C/100 . C%100: 0.9.100 is 2.10.0, up to
  0.9.999); never a 0.10.x, it would sort under them. Don't tag by hand. (`scripts/next_version.sh` and
  `VERSION` are CHOPPAH's main branch's.)
- **Always push to GitHub after changes** (Laurens' standing rule, 4 Nov 2026): commit and push as soon as a change is
  done, before moving on: to `dev` (a TEST build for FLEXOR), never straight to `loaf` (FLEXOR, 12 Nov 2026); `loaf`
  takes dev when FLEXOR asks for a release. Work that doesn't build or fit yet goes to a branch of its own.

## The update screen

The screen the FM-1 shows while an update is written ("UPDATING", "DO NOT UNPLUG", the bar) is the update loader's,
built from felucca-bsp (`base/bsp/loader/`), which has no hook: `build.sh` copies `app/loader/ldr_screen.c` over
`base/bsp/loader/ldr_screen.c` for a device build and puts the original back when it ends (never commit the
submodule changed). Keep its function names, the panel's start and RAM-only buffers as felucca-bsp's: the loader runs
while the app area is rewritten. It ships in the package, so it shows when that package is installed.

## Site

`base/tools/make_site.py` builds the GitHub Pages site; `tools/site_style.py` then gives it CHOPPAH's look
(`app/site/site.css`; the installer and the emulator, fm1-base's pages, also `app/site/install.css` and
`app/site/emu.css`: only their style, never their markup, ids or script) and puts the interactive control map (`app/site/controlmap.html`) into the manual's section
"The control map". When a page's controls change, update that file's `PAGES` list with the manual. The manual (app/docs/MANUAL.md) was remade
on 7 Dec 2026 (FLEXOR: "une refonte TOTALE et pertinente"): 18 sections by task (Start in five minutes, install, the
FM-1 and its modes, getting around, HOME, the black keys by family, ARP, the sequencer, SONG, the kick, the drums, MIX,
EFFECTS, SYSTEM, the site and the plugins, every shortcut, the control map (site_style.py fills section 16 by its
title), saving, troubleshooting), each page a K1-K4 table from the code's own names; keep it so: a new page or knob
goes in its section's table, a new shortcut in §15. Manual screenshots
come from the host scenarios (`app/build/scenarios/*.png`, copied into `app/docs/img`). `tools/site_shots.sh` (its MAP: the manual's
name for each shot) does it, at every release too; `tools/readme_shots.py` then makes the README's grids (docs/img: screens,
pads, kick, live, menus: the newest menus), by hand when the menus change (0.9.57).

## Commands

```
./build.sh test        # engine tests (fast, run after every dsp change)
./build.sh             # firmware (needs scripts/bootstrap.sh, Docker/OrbStack on macOS)
./build.sh --host      # host simulator
./build.sh flash       # macOS Terminal only: the sandboxed shell has no USB access
```

## Platform facts (fm1-base 2d8ed74, Nov 2026)

44.1 kHz stereo, 256-frame blocks; 581,564 B app flash; 96 KB RAM + 336 KB pool; 240×240 screen; 27 keys
(16 white / 11 black, `PLAT_WHITE_KEYS` / `PLAT_BLACK_KEYS`); 14 buttons (`B_*`), 7 encoders (`EN_*`), MASTER pot.
Store objects ≤ 3840 B; data area 0x97000–0xDFFFF, XDATA0 0x93000–0x96FFF, XDATA1 0xE5000–0xFBFFF (keep bytes
0xF00–0xF07 of each XDATA sector erased).
