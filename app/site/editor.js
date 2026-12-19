/* SPDX-License-Identifier: MPL-2.0 */
/* LOAF BREAKER Studio's script (app/site/editor.html; tools/site_style.py inlines it at SCRIPT). The FM-1 over Web MIDI
 * SysEx, one request at a time; every knob turned by the FM-1's own code (ui/main.c ed_sysex, ed_seq, ed_step,
 * edx_sysex). */
const $ = (id) => document.getElementById(id);
const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" })[c]);
const str = (d, a, n) => { let s = ""; for (let i = a; i < a + n && i < d.length && d[i]; i++) { if (d[i] < 0x20 || d[i] > 0x7E) break; s += String.fromCharCode(d[i]); } return s; };   /* (9 Dec 2026: only the FM-1's own letters, never a stray byte's) */
const h = (tag, cls, html) => { const e = document.createElement(tag); if (cls) e.className = cls; if (html !== undefined) e.innerHTML = html; return e; };
const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
const PG = { HOME: 0, GEN: 1, FX: 2, GLOBAL: 3, KICK: 4, MIX: 5, SEQ: 6, PERC: 7, TRACK: 8, OVL: 9, KEQ: 10, HSET: 11 };
const LANE = ["KICK", "SNARE", "HAT", "CLAP"], LANEC = ["var(--k)", "var(--s)", "var(--h)", "var(--c)"];
const LANEHEX = ["#d8463a", "#e0a53a", "#5fae5a", "#5b9bd5"];   /* (0.9.87: the VST's layer colours) */
const DRUM = ["SNARE", "HAT", "CLAP"], DPAGE = ["SOUND", "SHAPE", "MORE"];

/* ================================================================== the link (as the BREAKS page's) */
function pack7(b) {
  const out = [];
  for (let i = 0; i < b.length; i += 7) {
    const g = b.slice(i, i + 7);
    out.push(g.reduce((a, v, j) => a | ((v >> 7) & 1) << j, 0));
    for (const v of g) out.push(v & 0x7F);
  }
  return out;
}
function unpack7(p) {
  const u = [];
  for (let i = 0; i < p.length; i += 8)
    for (let j = 1; j < 8 && i + j < p.length; j++) u.push(p[i + j] | ((p[i] >> (j - 1)) & 1) << 7);
  return Uint8Array.from(u);
}
let ready = false, midi = null, out = null, waiting = null, chain = Promise.resolve(), inflight = 0, lost = false;
function onMsg(e) {
  const d = e.data;
  if (d[0] === 0xF0 && d[1] === 0x00) { mrFeed(d); return; }   /* (the FM-1's screen: fm1-base's mirror) */
  if (d[0] !== 0xF0 || d[1] !== 0x7D || d[2] !== 0x43 || d[3] !== 0x48) return;
  if (waiting && (d[4] & 0x3F) === waiting.cmd) {
    const data = unpack7(d.subarray(6, d.length - 1));
    if (!waiting.ok(data)) { late++; slowMs = Math.min(8000, slowMs * 1.5 + 500); return; }   /* (an answer to an
                                             * earlier request, too late: never read as this one's; the wait made longer) */
    const w = waiting; waiting = null; w.done = true;
    const dt = performance.now() - w.t0;
    slowMs = Math.max(0, slowMs * 0.9 + (dt > 600 ? dt : 0) * 0.1);
    w.res({ code: d[5], data });
  }
}
/* (9 Dec 2026, FLEXOR: "le studio bug ... des caractères qui n'existent pas ... à partir du moment où la machine est très
 * chargée": the FM-1, busy, answered after the page had given up; its answer was taken for the next request's of the
 * same command and read as another structure. Each answer now must be the one asked: its command's own bytes) */
let late = 0, slowMs = 0;
function answers(cmd, q) {
  if (cmd === 8) return (d) => d.length > 1 && d[0] === q[0] && d[1] === q[1];
  if (cmd === 13) {                     /* (ED_X: each subcommand's answer head; 4 and 5 answer the track, 8 the status) */
    const head = { 4: [3], 5: [3], 8: [8, 1] }[q[0]] || [q[0]];
    return (d) => d.length > 0 && head.includes(d[0]) && (![2, 7, 10, 11].includes(q[0]) || d[1] === q[1]);
  }
  if (cmd === 11) return (d) => d.length > 1 && d[0] === 1;
  return () => true;
}
const REPLY = { 9: 7, 12: 11 };              /* (ED_ACT answers as ED_INFO, ED_STEP as ED_SEQ) */
function ask1(cmd, data, ms = 2500, port = out) {
  return new Promise((res, rej) => {
    const me = { cmd: REPLY[cmd] || cmd, res, done: false, ok: answers(REPLY[cmd] || cmd, Array.from(data)), t0: performance.now() };
    ms = Math.max(ms, Math.min(8000, slowMs * 3));   /* (the FM-1 slow: waited for longer) */
    if (waiting && !waiting.done) { waiting.done = true; waiting.rej(new Error("superseded")); }   /* (0.9.65: never a
                                             * request left hanging: one waits at a time, an older one fails) */
    me.rej = rej;
    waiting = me;
    port.send([0xF0, 0x7D, 0x43, 0x48, cmd, ...pack7(Array.from(data)), 0xF7]);
    setTimeout(() => { if (waiting === me) waiting = null; if (!me.done) { me.done = true; rej(new Error("no answer")); } }, ms);
  });
}
let fails = 0;                              /* (answers missed in a row: the toast at the third, a hiccup is no loss) */
function ask(cmd, data = [], ms = 2500) {    /* (one at a time: each waits for the one before) */
  inflight++;
  const p = chain.then(() => ask1(cmd, data, ms));
  chain = p.catch(() => {});
  p.then(() => { inflight--; fails = 0; if (lost) { lost = false; $("dot").className = "dot on"; } },
         () => { inflight--; if (++fails >= 3) lostLink(); });
  return p;
}
function lostLink() {
  if (!out || lost) return;
  lost = true;
  $("dot").className = "dot bad";
  toast("The FM-1 isn't answering. Check the cable, then Connect again.");
}
let toastT = 0;
function toast(t, ok) {
  const e = $("toast");
  e.textContent = t; e.className = "toast" + (ok ? " ok" : "");
  clearTimeout(toastT); toastT = setTimeout(() => e.classList.add("hidden"), ok ? 2200 : 5000);
}

/* ================================================================== colours: the FM-1's own (common.c serato_col, cdj.c) */
let accent = "#f4efe4";                    /* (the design's own, for the canvases) */
let wstyle = 0;                             /* 0 RGB, 1 SERATO, 2 3 BAND, 3 BLUE (the FM-1's WAVE TYPE; 0.9.70 the last two) */
const WS_NAMES = ["RGB", "Serato", "3 Band", "Blue"];
function colOf(v, bright) {                 /* v: lows, mids, highs, peak (0..255) -> [r, g, b] */
  const m = Math.max(v[0], v[1], v[2]);
  if (!m) return [0, 0, 0];
  const br = bright === undefined ? 110 + v[3] * 145 / 255 : bright;
  if (wstyle === 3) {                       /* (BLUE: dark blue, pale with the highs: common.c wave_col) */
    const s = v[0] + v[1] + v[2], q = Math.min(255, s ? v[2] * 560 / s : 0);
    return [(20 + 150 * q / 255) * br / 255, (70 + 155 * q / 255) * br / 255, (210 + 45 * q / 255) * br / 255];
  }
  if (wstyle === 2) {                       /* (3 BAND as one colour, where a column is a single rectangle: the strongest band's) */
    const C = [[36, 104, 255], [255, 150, 40], [245, 245, 245]], k = [v[0] * 1.5, v[1] * 0.95, v[2] * 0.45];
    const j = k[0] >= k[1] && k[0] >= k[2] ? 0 : k[1] >= k[2] ? 1 : 2;
    return C[j].map((c) => c * br / 255);
  }
  if (wstyle === 1) {
    const a = 3 * v[0], b = v[1], c = v[2], s = a + b + c, hh = (b * 120 + c * 240) / s;
    let r, g, bl;
    if (hh < 60) { r = 255; g = hh * 255 / 60; bl = 0; } else if (hh < 120) { r = (120 - hh) * 255 / 60; g = 255; bl = 0; }
    else if (hh < 180) { r = 0; g = 255; bl = (hh - 120) * 255 / 60; } else { r = 0; g = (240 - hh) * 255 / 60; bl = 255; }
    return [r * br / 255, g * br / 255, bl * br / 255];
  }
  let r = v[0] * 255 / m, g = v[1] * 255 / m, b = v[2] * 255 / m;
  r = r * r / 255; g = g * g / 255; b = b * b / 255;
  return [r * br / 255, g * br / 255, b * br / 255];
}
/* an RGB waveform (cols: [l, m, h, peak] each) into a canvas: each column as tall as its peak, both ways */
function drawRGB(cv, cols, opt = {}) {
  if (opt.style !== undefined && opt.style >= 0 && opt.style !== wstyle) {   /* (a picture's own colours: the VST's chips) */
    const w0 = wstyle; wstyle = opt.style;
    try { drawRGB(cv, cols, { ...opt, style: undefined }); } finally { wstyle = w0; }
    return;
  }
  const dpr = window.devicePixelRatio || 1, W = Math.round(cv.clientWidth * dpr), H = Math.round(cv.clientHeight * dpr);
  if (!W || !H) return;
  if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; }
  const g = cv.getContext("2d");
  g.fillStyle = "#070706"; g.fillRect(0, 0, W, H);
  const n = cols.length, mid = H / 2;
  let pk = 1;
  if (opt.norm !== false) for (const c of cols) pk = Math.max(pk, c[3]);
  else pk = 255;
  g.fillStyle = "#211e17"; g.fillRect(0, Math.floor(mid), W, Math.max(1, dpr));
  for (let x = 0; x < W; x++) {
    const c = cols[Math.min(n - 1, Math.floor(x * n / W))];
    if (!c || !c[3]) continue;
    const hh = c[3] / pk * (mid - 3 * dpr), br = 120 + c[3] * 135 / pk;
    if (wstyle === 2) {                     /* (3 BAND: the lows blue behind, the mids orange, the highs white in front) */
      const m = Math.max(c[0], c[1], c[2], 1), C = [[36, 104, 255], [255, 150, 40], [245, 245, 245]], K = [1.5, 0.95, 0.45];
      for (let j = 0; j < 3; j++) {
        const h3 = Math.min(hh, hh * c[j] * K[j] / m);
        g.fillStyle = `rgb(${C[j][0] * br / 255 | 0},${C[j][1] * br / 255 | 0},${C[j][2] * br / 255 | 0})`;
        g.fillRect(x, mid - h3, 1, 2 * h3 + 1);
      }
      continue;
    }
    const [r, gg, b] = colOf(c, br);
    g.fillStyle = `rgb(${r | 0},${gg | 0},${b | 0})`;
    g.fillRect(x, mid - hh, 1, 2 * hh + 1);
  }
  if (opt.after) opt.after(g, W, H, dpr);
}
function colsOf(d, at, n) { const c = []; for (let i = 0; i < n; i++) c.push([d[at + 4 * i], d[at + 4 * i + 1], d[at + 4 * i + 2], d[at + 4 * i + 3]]); return c; }
const patHue = (n) => (n * 47 + 8) % 360;
const patCol = (n, l = 58) => `hsl(${patHue(n)} 62% ${l}%)`;

/* ================================================================== knobs: any of the FM-1's, by its address */
/* addr: {t: "k", snd, part, fxp} the kick's (snd 0) or a drum's (1..3) part (ED_KNOB); {t: "p", pg, a, b} a page's
 * (ED_X 2). The FM-1 answers with the four knobs' names, texts and amounts (255: none, a choice) */
function parseKnobs(d, at, fxAt) {
  const ks = [];
  for (let i = 0; i < 4; i++) { const o = at + 29 * i, b = d[o + 28]; ks.push({ name: str(d, o, 12), text: str(d, o + 12, 16), bar: b === 255 ? null : b / 200 }); }
  if (d.length > fxAt + 14) {
    const n = d[fxAt + 14];
    ks.fx = { name: str(d, fxAt, 12), on: !!d[fxAt + 12], page: d[fxAt + 13], pages: Array.from({ length: n }, (_, m) => str(d, fxAt + 15 + 8 * m, 8)) };
  }
  return ks;
}
async function knobReq(a, knob, d) {
  if (a.t === "k") {
    const r = await ask(8, [a.snd, a.part, knob, d & 255, a.fxp || 0]);
    return { code: r.code, ks: parseKnobs(r.data, 2, 118) };
  }
  const r = await ask(13, [2, a.pg, a.a || 0, a.b || 0, knob, d & 255]);
  const ks = parseKnobs(r.data, 4, 120);
  ks.pa = r.data[2];                         /* (the page's part as the FM-1 read it: the Studio X's CHAOS / SPLIT parts) */
  return { code: r.code, ks };
}
/* ================================================================== the settings as the VST's menus (5 Dec 2026, FLEXOR:
 * "copies vraiment la VST le plus possible ... échelle 1 sur 1"; PluginEditor.cpp menus::kindOf, MenuContent). A card a
 * part, its chip in its layer's colour and a few words under its name; each setting drawn after the values it can take
 * (OPTS: the VST core's lb_options, the firmware's own values): two a switch, a few short ones buttons, names a list, numbers
 * a slider with its ends (a long one's OFF a wider hatched stretch, a value both ways filled from its 0, few steps each
 * marked), pictures as tiles (TAIL's MODE, D+ TYPE, the layers' effects ...). A click puts the value where it is clicked,
 * a drag follows the hand; the FM-1 is turned by the difference, its own answer shown once the hand is still. The mouse
 * wheel never changes a value (FLEXOR: "la molette de la souris ne change pas de paramètres ... ça évite les misclics"):
 * it scrolls the page, as in the VST. */
const optFor = (key) => { const e = key && OPTS.K[key]; return e ? { v: OPTS.L[e[0]], wrap: !!e[1] } : null; };
const optNumeric = (s) => { let t = s.trimStart(); if (/^[+\-X]/.test(t)) t = t.slice(1); return /^\d/.test(t); };
const optDigit = (s) => /\d/.test(s);
const optNamed = (s) => {
  const i = s.lastIndexOf(" "), w = i > 0 ? s.slice(0, i) : "", n = i > 0 ? s.slice(i + 1) : "";
  return (!!w && !optDigit(w) && /^\d+$/.test(n)) || (s.length <= 3 && s[0] === "P" && /^\d+$/.test(s.slice(1)));
};
function optKind(v) {
  const n = v.length;
  if (n <= 1) return "fixed";
  if (n === 2) return "seg";
  let num = 0, dig = 0, named = 0, longest = 0;
  for (const s of v) { num += optNumeric(s) ? 1 : 0; dig += optDigit(s) ? 1 : 0; named += optNamed(s) ? 1 : 0; longest = Math.max(longest, s.length); }
  if (n <= 5 && longest <= 8) return "seg";
  if (named * 10 >= n * 5) return "list";
  if ((num * 10 >= n * 7 || dig * 10 >= n * 8) && n > 5) return "slider";
  return "list";
}
/* the icons of some settings' values (PluginEditor.cpp iconAt): each a little picture of what it does, over u 0..1 */
function iconAt(v, u) {
  const pi = Math.PI, x = u * 2 - 1, env = (k) => Math.exp(-u * k), cl = (a) => Math.max(-1, Math.min(1, a)), s40 = Math.sin(u * 40);
  const tw = (f) => Math.sin(u * 2 * pi * f);
  switch (v.trim()) {
    case "CLASSIC": return env(2.2) * Math.tanh(1.8 * s40);
    case "CLEAN": return env(2.2) * s40;
    case "SPLIT": return env(2.2) * (u < 0.35 ? Math.tanh(2 * s40) : s40);
    case "DIRTY": return env(2.2) * cl(s40 * (0.4 + u * 3) * 3);
    case "CHOP": { const g = u < 0.45 ? 1 : Math.max(0, 1 - (u - 0.45) * 7); return env(2.2) * Math.tanh(1.8 * s40) * g * g; }
    case "EXP": return env(4) * 2 - 1;
    case "LINEAR": return 1 - 2 * u;
    case "SNAP": return (u < 0.55 ? 1 - u * 0.25 : Math.max(0, 0.86 - (u - 0.55) * 6)) * 2 - 1;
    case "SOFT": return Math.cos(u * pi);
    case "SHARP": return u < 0.5 ? 1 : -1;
    case "FOLD": return Math.sin(x * 2.6);
    case "CLIP": return cl(x * 1.8);
    case "CRUSH": return Math.round(x * 3) / 3;
    case "RECT": return Math.abs(x) * 2 - 1;
    case "TUBE": return x > 0 ? Math.tanh(x * 2.4) : Math.tanh(x * 1.1) * 0.85;
    case "HALF": return Math.max(0, x) * 2 - 0.3;
    case "SINE": return Math.sin(x * pi * 0.5);
    case "WRAP": { let y = x * 1.8; while (y > 1) y -= 2; while (y < -1) y += 2; return y; }
    case "FUZZ": return (x < 0 ? -1 : 1) * (1 - Math.exp(-Math.abs(x) * 5));
    case "SQUARE": return Math.sin(u * 18) > 0 ? 0.8 : -0.8;
    case "NOISE": return Math.sin(u * 517) * Math.sin(u * 211 + 1) * 0.9;
    case "DRIVE": return Math.tanh(3 * tw(2));
    case "CRUNCH": case "BITS": return Math.round(tw(2) * 2) / 2;
    case "FILTER": return u < 0.55 ? 0.6 : 0.6 - (u - 0.55) * 3.5;
    case "RING MOD": return tw(7) * Math.sin(u * pi);
    case "HARD": return cl(tw(2) * 3);
    case "OFF": case "EMPTY": return 0;
    case "PUNCH": case "MB COMP": case "MAGIC MBC": return (u < 0.15 ? u / 0.15 : 1 - (u - 0.15) * 0.5) * 1.6 - 0.8;
    case "FLANGER": return Math.sin(u * 2 * pi * 3 + tw(1) * 2) * 0.8;
    case "TREMOLO": return tw(9) * (0.5 + 0.4 * tw(2));
    case "REVERB": return Math.sin(u * 70) * Math.exp(-u * 3) * 0.9;
    case "DELAY": return u % 0.33 < 0.05 ? 0.9 * (1 - u) : 0;
    case "EQ": case "MAGIC EQ": return tw(1) * 0.6;
    case "TAPE": return Math.tanh(2 * Math.sin(u * 2 * pi * 2 + 0.3 * Math.sin(u * 9))) * 0.85;
  }
  return null;
}
const hasIcons = (v) => v.length >= 2 && v.length <= 12 && v.every((s) => iconAt(s, 0.5) !== null);
function iconSvg(v, cls = "") {
  let d = "";
  for (let i = 0; i <= 40; i++) { const u = i / 40, y = 20 - clamp(iconAt(v, u) || 0, -1, 1) * 17; d += (i ? "L" : "M") + (u * 100).toFixed(1) + " " + y.toFixed(1); }
  return `<svg class="ico ${cls}" viewBox="0 0 100 40" preserveAspectRatio="none" aria-hidden="true"><path d="${d}"/></svg>`;
}
/* the layers' colours, everywhere (Ui.cpp ui::layer) and the parts' few words (ui::subtitle) */
function layerCol(n) {
  const t = (n || "").toUpperCase();
  if (t.startsWith("SUB")) return "#e5484d";
  if (t.startsWith("PUNCH")) return "#f5a524";
  if (t.startsWith("GRIT")) return "#8fd14f";
  if (t.startsWith("CLICK")) return "#6cc4ff";
  if (t.startsWith("TOK")) return "#c99cff";
  return "";
}
const SUBTITLE = { PRESET: "LES KICKS INTÉGRÉS", CLICK: "LE CLAQUEMENT", PUNCH: "LE COUP", STACK: "L'ATTAQUE D'UN AUTRE KICK",
  TOK: "UN DEUXIÈME CLIC", MIX: "LES COUCHES", SUB: "LE GRAVE", GRIT: "LE GRAIN", SYNTH: "LA CHUTE DE HAUTEUR",
  "SYNTH +": "GRONDEMENT, ASYMÉTRIE", MACRO: "TOUT D'UN COUP", OUT: "LA SORTIE DU KICK", TAIL: "SON CARACTÈRE, SA NOTE, SA FIN",
  "TAIL +": "FILTRE ET DRIVE DE LA QUEUE", BASS: "GLISSE, BASSE INVERSÉE", "CLEAN MORPH": "VERS UN AUTRE KICK",
  "TAIL GATE": "LA QUEUE HACHÉE", DISTO: "LA TOUCHE DST", "DISTO +": "DRIVE, FORME, SCREECH", SCREAM: "LE HURLEMENT",
  "SUB FX": "L'EFFET DU GRAVE", "PUNCH FX": "L'EFFET DU COUP", "GRIT FX": "L'EFFET DU GRAIN", "CLICK FX": "L'EFFET DU CLIC",
  KNOBS: "K1-K4 DU FM-1", ASSIGN: "CE QUE TOURNENT K1-K4", TOOLS: "MUTER, COMPARER, VOIR", "EQ BANDS": "L'EQ DU KICK",
  "EQ SHAPE": "SES FRÉQUENCES", LOW: "L'EQ DU KICK, APRÈS LA DISTO", MID: "L'EQ DU KICK, APRÈS LA DISTO",
  HIGH: "L'EQ DU KICK, APRÈS LA DISTO", "PRE LOW": "AVANT LA DISTO", "PRE MID": "AVANT LA DISTO", "PRE HIGH": "AVANT LA DISTO",
  HARMONICS: "DES HARMONIQUES DANS LE DRIVE", "DRIVE ENV": "LE DRIVE DANS LE TEMPS", WRECK: "UNE AUTRE DISTORSION",
  "MB DRIVE": "CHAQUE BANDE SATURÉE", "SUB SPLIT": "LE GRAVE À PART", SOUND: "LE CORPS", SHAPE: "L'ATTAQUE, LA SALETÉ",
  SPACE: "CHUTE, MONTÉE, PIÈCE" };
const OFFS = ["OFF", "CLEAN", "OPEN"];
let lastTurn = 0, turnedAny = false, turnedAll = false, lastPollT = 0, polling = false;
const pending = new Map();                  /* panel -> [clicks per knob] */
let flushing = false;
let menuEl = null;                          /* (a list's values, open) */
function closeMenu() { if (menuEl) { menuEl.remove(); menuEl = null; } }
document.addEventListener("pointerdown", (e) => { if (menuEl && !menuEl.contains(e.target)) closeMenu(); }, true);
class Panel {
  constructor(addr, title, opt = {}) {
    this.addr = addr; this.title = title; this.opt = opt;
    const chip = opt.chip || layerCol(title);
    this.el = h("div", "vc" + (opt.wide ? " wide" : "") + (opt.headless ? " hidden" : ""));
    if (chip) this.el.style.setProperty("--chip", chip);
    const sub = opt.sub !== undefined ? opt.sub : SUBTITLE[title] || "";
    this.head = h("div", "vch", `${chip ? '<i class="chip"></i>' : ""}<b>${esc(title || "")}</b><span class="sub">${esc(sub)}</span><span class="r"></span>`);
    if (title || sub) this.el.appendChild(this.head);
    if (opt.graph) { this.gEl = h("div", "vgraph"); this.el.appendChild(this.gEl); }
    this.body = h("div", "vcb" + (opt.faders ? " faders" : ""));
    this.el.appendChild(this.body);
    this.rows = [0, 1, 2, 3].map(() => ({ el: null, sig: "" }));
    this.knobs = [];
    this.ks = null;
    this.loc = [null, null, null, null];    /* (the index shown while the hand moves it, ahead of the FM-1's answer) */
    this.want = [null, null, null, null];   /* (where the hand put it: the FM-1 turned on until it is there) */
    this.held = [0, 0, 0, 0];
    this.step = [0.02, 0.02, 0.02, 0.02];   /* (a detent's worth on a bar with no list: learned from the answers) */
  }
  key(i) {
    const k = this.ks && this.ks[i];
    if (!k || !k.name) return "";
    return this.opt.okey ? this.opt.okey(k.name, i, this) : "";
  }
  info(i) {                                 /* what the setting is: its values, where it is, how it is drawn */
    const k = this.ks[i], o = optFor(this.key(i));
    const r = { k, o, n: 0, cur: -1, kind: k.bar === null ? "step" : "bar", off: -1, offW: 1, centre: -1, tiles: false };
    if (!o) return r;
    const cur = o.v.indexOf(k.text);
    if (cur < 0) return r;                  /* (the list moved on: the FM-1's own text, turned a step at a time) */
    r.n = o.v.length; r.cur = cur; r.wrap = o.wrap; r.v = o.v;
    r.kind = optKind(o.v);
    if (r.kind === "fixed") { r.kind = k.bar === null ? "step" : "bar"; return r; }
    r.tiles = hasIcons(o.v) && r.n > 2;
    if (r.kind === "slider" && r.n > 12) { const j = o.v.findIndex((s) => OFFS.includes(s.trim())); if (j >= 0) { r.off = j; r.offW = Math.max(2.5, 0.14 * (r.n - 1)); } }
    if (r.kind === "slider" && r.off < 0 && /^\s*-/.test(o.v[0]) && /^\s*\+?[\d.]/.test(o.v[r.n - 1]) && !/^\s*-/.test(o.v[r.n - 1]))
      r.centre = o.v.findIndex((s) => parseFloat(s) === 0 && /0/.test(s));
    return r;
  }
  /* a slider's places: each value a unit wide, its OFF wider; where value i sits (0..1), the value at x (0..1) */
  static units(r) { const u = []; let a = 0; for (let i = 0; i < r.n; i++) { const w = i === r.off ? r.offW : 1; u.push(a + w / 2); a += w; } return u; }
  static frac(r, i) { const u = Panel.units(r); return r.n > 1 ? (u[i] - u[0]) / (u[r.n - 1] - u[0]) : 0; }
  static at(r, x) {
    const u = Panel.units(r), t = u[0] + clamp(x, 0, 1) * (u[r.n - 1] - u[0]);
    let best = 0, bd = 1e9;
    for (let i = 0; i < r.n; i++) { const d = Math.abs(u[i] - t); if (d < bd) { bd = d; best = i; } }
    return best;
  }
  show(ks) { this.ks = ks; this.paint(); }
  local(i) { const p = pending.get(this); return this.loc[i] !== null && ((p && p[i]) || performance.now() - this.held[i] < SETTLE); }
  label(i, name) { return (this.opt.live && this.opt.live(this) ? `<em>K${i + 1}</em> ` : "") + esc(name); }
  build(i, r) {                             /* a row's controls, made again only when what it is changes */
    const row = h("div", "vr " + (r.tiles ? "tiles" : r.kind) + (this.opt.faders ? " fd" : ""));
    row.dataset.i = i;
    const name = h("span", "vn"); row.appendChild(name);
    const ctl = h("div", "vctl"); row.appendChild(ctl);
    if (this.opt.faders && (r.kind === "slider" || r.kind === "bar")) {
      ctl.innerHTML = `<div class="ftrack"><i></i><em></em></div><span class="vv"></span>`;
      this.drag(ctl.querySelector(".ftrack"), i, true);
    } else if (r.tiles) {
      ctl.innerHTML = r.v.map((s, j) => `<button class="tile" data-j="${j}">${iconSvg(s)}<span>${esc(s)}</span></button>`).join("");
      ctl.querySelectorAll(".tile").forEach((b) => { b.onclick = () => this.go(i, +b.dataset.j); });
    } else if (r.kind === "seg") {
      ctl.innerHTML = r.v.map((s, j) => `<button class="seg" data-j="${j}">${esc(s)}</button>`).join("");
      ctl.querySelectorAll(".seg").forEach((b) => { b.onclick = () => this.go(i, +b.dataset.j); });
    } else if (r.kind === "list" && this.opt.listed) {   /* (a part of one list, PRESET: listed whole, as the VST's) */
      row.classList.add("listed");
      ctl.innerHTML = r.v.map((s, j) => `<button class="li" data-j="${j}">${esc(s)}</button>`).join("");
      ctl.querySelectorAll(".li").forEach((b) => { b.onclick = () => this.go(i, +b.dataset.j); });
    } else if (r.kind === "list") {
      ctl.innerHTML = `<button class="dd"><span class="vv"></span><i>▾</i></button>`;
      ctl.querySelector(".dd").onclick = (e) => this.menu(i, e.currentTarget);
    } else if (r.kind === "slider" || r.kind === "bar") {
      ctl.innerHTML = `<div class="track"><s></s><b></b><i></i><em></em><span class="vv"></span></div>`;
      const tr = ctl.querySelector(".track");
      if (r.off >= 0) { const s = tr.querySelector("s"); const a = Panel.frac(r, r.off), w = r.offW / (Panel.units(r)[r.n - 1] - Panel.units(r)[0] || 1); s.style.left = Math.max(0, a - w / 2) * 100 + "%"; s.style.width = Math.min(1, w) * 100 + "%"; }
      if (r.centre >= 0) tr.querySelector("b").style.left = Panel.frac(r, r.centre) * 100 + "%";
      if (r.n > 1 && r.n <= 33) for (let j = 1; j < r.n - 1; j++) { const m = h("u"); m.style.left = Panel.frac(r, j) * 100 + "%"; tr.appendChild(m); }
      this.drag(tr, i, false);
    } else {                                /* (a value the list doesn't hold: ‹ › a step) */
      ctl.innerHTML = `<button class="st1" data-d="-1">‹</button><span class="vv"></span><button class="st1" data-d="1">›</button>`;
      ctl.querySelectorAll(".st1").forEach((b) => { b.onclick = (e) => this.turn(i, +b.dataset.d * (e.shiftKey ? 5 : 1)); });
    }
    row.tabIndex = -1;
    row.addEventListener("keydown", (e) => {
      const m = e.shiftKey ? 5 : 1;
      if (e.key === "ArrowUp" || e.key === "ArrowRight") this.turn(i, m);
      else if (e.key === "ArrowDown" || e.key === "ArrowLeft") this.turn(i, -m);
      else return;
      e.preventDefault(); e.stopPropagation();
    });
    return row;
  }
  drag(tr, i, vert) {                       /* a click puts it there, a drag follows the hand */
    tr.tabIndex = 0; tr.setAttribute("role", "slider");
    let on = false;
    const pos = (e) => { const b = tr.getBoundingClientRect(); return vert ? 1 - (e.clientY - b.top) / b.height : (e.clientX - b.left) / b.width; };
    const put = (e) => {
      const r = this.info(i);
      if (r.n > 1) this.go(i, Panel.at(r, pos(e)));
      else if (this.ks[i].bar !== null) {   /* (no list: by the bar, a detent's worth learned) */
        const cur = this.loc[i] !== null ? this.loc[i] : this.ks[i].bar, d = Math.round((clamp(pos(e), 0, 1) - cur) / this.step[i]);
        if (d) this.turn(i, d);
      }
    };
    tr.addEventListener("pointerdown", (e) => { if (e.button) return; on = true; dragging = true; tr.setPointerCapture(e.pointerId); put(e); e.preventDefault(); });
    tr.addEventListener("pointermove", (e) => { if (on) put(e); });
    const up = () => { on = false; dragging = false; };
    tr.addEventListener("pointerup", up); tr.addEventListener("pointercancel", up);
    tr.addEventListener("dblclick", () => { const r = this.info(i); if (r.off >= 0) this.go(i, r.off); else if (r.centre >= 0) this.go(i, r.centre); });
    tr.addEventListener("keydown", (e) => {
      const m = e.shiftKey ? 5 : 1;
      if (e.key === "ArrowUp" || e.key === "ArrowRight") this.turn(i, m);
      else if (e.key === "ArrowDown" || e.key === "ArrowLeft") this.turn(i, -m);
      else return;
      e.preventDefault(); e.stopPropagation();
    });
  }
  menu(i, at) {                             /* a list's values, every one (the VST's popup) */
    closeMenu();
    const r = this.info(i);
    if (r.n < 2) { this.turn(i, 1); return; }
    const cur = this.loc[i] !== null ? this.loc[i] : r.cur;
    menuEl = h("div", "vmenu");
    menuEl.innerHTML = r.v.map((s, j) => `<button data-j="${j}"${j === cur ? ' aria-pressed="true"' : ""}>${esc(s)}</button>`).join("");
    menuEl.querySelectorAll("button").forEach((b) => { b.onclick = () => { closeMenu(); this.go(i, +b.dataset.j); }; });
    document.body.appendChild(menuEl);
    const b = at.getBoundingClientRect(), mh = Math.min(380, r.n * 30 + 8);
    menuEl.style.left = Math.min(b.left, innerWidth - Math.max(b.width, 180) - 8) + "px";
    menuEl.style.minWidth = b.width + "px";
    menuEl.style.top = (b.bottom + mh < innerHeight ? b.bottom + 2 : Math.max(8, b.top - mh - 2)) + "px";
    menuEl.style.maxHeight = mh + "px";
    const sel = menuEl.querySelector('[aria-pressed="true"]');
    if (sel) sel.scrollIntoView({ block: "center" });
  }
  go(i, j) {                                /* to value j: the FM-1 turned by the difference (a list that goes round: the
                                             * short way) */
    const r = this.info(i);
    if (r.n < 2) return;
    const cur = this.loc[i] !== null ? this.loc[i] : r.cur;
    let d = j - cur;
    if (r.wrap && Math.abs(d) > r.n / 2) d -= Math.sign(d) * r.n;
    if (!d) return;
    this.want[i] = j; this.tries = 0;
    this.loc[i] = j;
    this.held[i] = performance.now();
    this.paint();
    this.turn(i, d, true);
  }
  paint() {
    if (!this.ks) return;
    for (let i = 0; i < 4; i++) if (this.loc[i] !== null && !this.local(i)) this.loc[i] = null;
    const live = !!(this.opt.live && this.opt.live(this));
    this.el.classList.toggle("islive", live);
    this.knobs = [];
    this.ks.forEach((k, i) => {
      const R = this.rows[i];
      const hide = !k.name || !!(this.opt.hide && this.opt.hide(k, i));
      if (hide) { if (R.el) { R.el.remove(); R.el = null; R.sig = ""; } this.knobs.push(null); return; }
      const r = this.info(i);
      const sig = k.name + "|" + (r.tiles ? "t" : r.kind) + (this.opt.listed ? "L" : "") + "|" + r.n + "|" + (r.v ? r.v[0] + r.v[r.n - 1] : "");
      if (R.sig !== sig || !R.el) {
        const n = this.build(i, r);
        if (R.el) R.el.replaceWith(n); else {
          const after = this.rows.slice(i + 1).find((x) => x.el);
          if (after) this.body.insertBefore(n, after.el); else this.body.appendChild(n);
        }
        R.el = n; R.sig = sig;
      }
      const el = R.el;
      this.knobs.push(el);
      el.querySelector(".vn").innerHTML = this.label(i, k.name);
      const cur = this.loc[i] !== null && r.n > 1 ? this.loc[i] : r.cur;
      const text = r.n > 1 && cur >= 0 ? r.v[cur] : k.text;
      el.querySelectorAll(".vv").forEach((v) => { v.textContent = text; });
      el.classList.toggle("isoff", r.off >= 0 ? cur === r.off : OFFS.includes(text.trim()));
      el.querySelectorAll("[data-j]").forEach((b) => b.setAttribute("aria-pressed", String(+b.dataset.j === cur)));
      const tr = el.querySelector(".track, .ftrack");
      if (tr) {
        let t, from = 0;
        if (r.n > 1) { t = Panel.frac(r, cur); if (r.off >= 0) from = Panel.frac(r, r.off); if (r.centre >= 0) from = Panel.frac(r, r.centre); }
        else { t = clamp(this.loc[i] !== null ? this.loc[i] : k.bar, 0, 1); from = k.bip ? 0.5 : 0; }
        const fi = tr.querySelector("i"), em = tr.querySelector("em");
        if (tr.classList.contains("ftrack")) { fi.style.bottom = Math.min(from, t) * 100 + "%"; fi.style.height = Math.abs(t - from) * 100 + "%"; em.style.bottom = t * 100 + "%"; }
        else { fi.style.left = Math.min(from, t) * 100 + "%"; fi.style.width = Math.abs(t - from) * 100 + "%"; em.style.left = t * 100 + "%"; }
        tr.setAttribute("aria-valuenow", String(Math.round(t * 100)));
        tr.setAttribute("aria-valuetext", text);
        tr.setAttribute("aria-label", (this.title || "") + " " + k.name);
      }
    });
    if (this.opt.onShow) this.opt.onShow(this.ks, this);
    if (this.gEl && this.opt.draw) this.opt.draw(this);
  }
  async read() {
    if (!out) return;
    try { const r = await knobReq(this.addr, 0, 0); if (!r.code) this.show(r.ks); else this.el.classList.add("hidden"); } catch (e) { /* lostLink says it */ }
  }
  turn(i, n, keepWant) {
    if (!out) return;
    if (!keepWant) this.want[i] = null;
    const p = pending.get(this) || [0, 0, 0, 0, 0, 0];
    p[i] += n; pending.set(this, p);
    lastTurn = Date.now(); turnedAny = true;
    if (this.knobs[i]) this.knobs[i].classList.add("busy");
    const k = i < 4 && this.ks && this.ks[i];
    if (!keepWant && k) {                    /* (the value moves now; the FM-1 follows) */
      const r = this.info(i);
      if (r.n > 1) this.loc[i] = clamp((this.loc[i] !== null ? this.loc[i] : r.cur) + n, 0, r.n - 1);
      else if (k.bar !== null) this.loc[i] = clamp((this.loc[i] !== null ? this.loc[i] : k.bar) + n * this.step[i], 0, 1);
      this.held[i] = performance.now();
      this.paint();
    }
    clearTimeout(this.settleT);
    this.settleT = setTimeout(() => this.paint(), SETTLE + 30);
    flush();
  }
  answered(i, before, d) {                  /* the FM-1's answer to d detents: a detent's worth learned; not there yet
                                             * (a detent that is not a value: OFF's safety, a two-step knob), on again */
    const k = this.ks && this.ks[i];
    if (!k) return;
    if (k.bar !== null && before !== null && d) {
      const s = Math.abs(k.bar - before) / Math.abs(d);
      if (s > 0.0005 && k.bar > 0.001 && k.bar < 0.999) this.step[i] = clamp(s, 0.002, 0.5);
    }
    const w = this.want[i], p = pending.get(this);
    if (w === null || (p && p[i])) return;
    const r = this.info(i);
    if (r.n < 2 || r.cur === w) { this.want[i] = null; return; }
    if ((this.tries = (this.tries || 0) + 1) > 4) { this.want[i] = null; return; }
    let dd = w - r.cur;
    if (r.wrap && Math.abs(dd) > r.n / 2) dd -= Math.sign(dd) * r.n;
    const wait = OFFS.includes(k.text.trim()) ? OFF_GUARD + 20 : 0;   /* (held at OFF a moment: the FM-1's safety detent) */
    setTimeout(() => { if (this.want[i] === w) { const q = pending.get(this) || [0, 0, 0, 0, 0, 0]; q[i] += dd; pending.set(this, q); this.held[i] = performance.now(); flush(); } }, wait);
  }
}
const OFF_GUARD = 300;                      /* (common.c OFF_GUARD_MS) */
const SETTLE = 450;                         /* (ms after the last move: the FM-1's own value shown again) */
const busyNow = () => Date.now() - lastTurn < 600 || [...pending.values()].some((a) => a.some((x) => x));
async function flush() {
  if (flushing) return;
  flushing = true;
  try {
    for (;;) {
      let job = null;
      for (const [panel, p] of pending) { const i = p.findIndex((v) => v); if (i >= 0) { job = [panel, p, i]; break; } }
      if (!job) break;
      const [panel, p, i] = job, d = clamp(p[i], -60, 60);
      p[i] -= d;
      const before = panel.ks && panel.ks[i] ? panel.ks[i].bar : null;
      const r = await knobReq(panel.addr, i, d);
      if (!r.code) { panel.ks = r.ks; panel.answered(i, before, d); panel.paint(); }
      if (!p[i] && panel.knobs[i]) panel.knobs[i].classList.remove("busy");
      if (panel.opt.onTurn) panel.opt.onTurn(i, d);
      if (panel.opt.all) turnedAll = true;
      if (performance.now() - lastPollT > 700) await poll(true);
    }
  } catch (e) {                             /* (no answer: what moved here goes back to the FM-1's value) */
    for (const pn of pending.keys()) { pn.loc = [null, null, null, null]; pn.want = [null, null, null, null]; pn.paint(); }
    pending.clear(); document.querySelectorAll(".vr.busy").forEach((k) => k.classList.remove("busy"));
  }
  flushing = false;
}

/* ================================================================== the FM-1's state (STATUS) and the transport */
const S = { connected: false, playing: false, tempo: 0, ext: 0, brk: 0, nbrk: 0, bstep: 255, bar64: 255, pat: 0, next: 255,
  trk: 0, trkOn: 0, trkPos: 0, done: 0, total: 0, dropIn: -1, kslot: 0, novice: 0, dirty: 0, bhalf: 0, wstyle: 0, w: 0, bar: 0, t: 0 };
let breaks = [], scopeSince = 0;
const SCOPE = 4096, ring = new Uint8Array(SCOPE * 4);
let ringW = 0, anchor = null;               /* the columns we hold up to ringW; anchor: the column a step begins at */
function readStatus(d) {
  const o = { playing: !!d[2], tempo: d[3] | d[4] << 8, ext: d[5], brk: d[6], nbrk: d[7], bstep: d[8], bar64: d[9], pat: d[10], next: d[11],
    trk: d[12], trkOn: d[13], trkPos: d[14], done: d[15] | d[16] << 8, total: d[17] | d[18] << 8, dropIn: d[19] << 24 >> 24,
    kslot: d[20], novice: d[21], dirty: d[22], bhalf: d[23], wstyle: d[24], w: (d[25] | d[26] << 8 | d[27] << 16 | d[28] << 24) >>> 0,
    bar: d[29] | d[30] << 8, t: performance.now() };
  const n = d[31];
  for (let i = 0; i < n; i++) {
    const c = (o.w - n + i) >>> 0;
    ring.set(d.subarray(32 + 4 * i, 36 + 4 * i), (c % SCOPE) * 4);
  }
  const start = (o.w - n) >>> 0;
  if (n && ringW && start > ringW)            /* (columns never received: black, not an old lap's) */
    for (let c = Math.max(ringW, start - SCOPE); c < start; c++) ring.fill(0, (c % SCOPE) * 4, (c % SCOPE) * 4 + 4);
  if (n) ringW = o.w;
  if (o.playing && o.bar64 !== 255) {         /* (the grid under the scope: 15 columns a step, the bar's first lit) */
    const abs = o.bar * 16 + (o.bar64 % 16), base = o.w - abs * 15;
    if (!anchor || !S.playing || o.bar < S.bar || base < anchor.base - 30 || base > anchor.base + 30) anchor = { base };
    else anchor.base = Math.min(anchor.base, base);
  }
  return o;
}
async function poll(force) {               /* (force: between a view's own requests, which come first otherwise) */
  if (!out || !ready || polling || (!force && (inflight || flushing || busyNow()))) return;
  polling = true; lastPollT = performance.now();
  try {
    const since = scopeSince >>> 0;
    const r = await ask(13, [1, 1, since & 255, since >> 8 & 255, since >> 16 & 255, since >>> 24], 1000);
    const was = { ...S };
    Object.assign(S, readStatus(r.data));
    scopeSince = S.w;
    showStatus(was);
  } catch (e) { /* lostLink */ }
  polling = false;
}
function fmtTempo(t) { return (t / 10).toFixed(1); }
function showStatus(was) {
  $("play").textContent = S.playing ? "Stop" : "Play"; $("play").classList.toggle("on", S.playing);
  if (document.activeElement !== $("tempo") || !tempoDrag) $("tempo").textContent = fmtTempo(S.tempo) + (S.ext ? " EXT" : "");
  $("patNow").textContent = "P" + (S.pat + 1);
  $("patNext").textContent = S.next !== 255 ? "→ P" + (S.next + 1) : "";
  $("trkNow").textContent = String(S.trk + 1);
  $("trkProg").style.width = (S.trkOn && S.total ? Math.min(100, S.done / S.total * 100) : 0) + "%";
  $("dropIn").textContent = S.trkOn && S.dropIn > 0 ? "DROP IN " + S.dropIn : S.trkOn ? "TRACK ▶" : "";
  $("barNow").textContent = S.playing ? (S.bar + 1) + "." + (S.bar64 !== 255 ? ((S.bar64 % 16) >> 2) + 1 : 1) : "—";
  $("kickNow").textContent = String(S.kslot + 1);
  $("save").classList.toggle("dirty", !!S.dirty);
  $("save").title = S.dirty ? "Unsaved changes: Save (Ctrl+S)" : "Save (Ctrl+S)";
  if (S.wstyle !== wstyle) { wstyle = S.wstyle; $("wstyle").textContent = WS_NAMES[wstyle] || "RGB"; if (view && view.redrawWaves) view.redrawWaves(); }
  if ($("brkSel").value !== String(S.brk) && document.activeElement !== $("brkSel")) $("brkSel").value = String(S.brk);
  if (view && view.status) view.status(was);
}
/* the tempo: drag up and down, the arrows (Shift: ten times), a double-click to type it */
let tempoDrag = false;
function tempoBy(d) {
  if (!out || S.ext) return;
  S.tempo = clamp(S.tempo + d, 400, 3000);
  $("tempo").textContent = fmtTempo(S.tempo);
  clearTimeout(tempoBy.t);
  tempoBy.t = setTimeout(() => ask(13, [8, 1, S.tempo & 255, S.tempo >> 8]).catch(() => {}), 60);
}
(() => {
  const t = $("tempo");
  let y0 = null, acc = 0;
  t.addEventListener("pointerdown", (e) => { y0 = e.clientY; acc = 0; tempoDrag = true; t.setPointerCapture(e.pointerId); });
  t.addEventListener("pointermove", (e) => { if (y0 === null) return; acc += (y0 - e.clientY) / 4; y0 = e.clientY; const n = Math.trunc(acc); if (n) { acc -= n; tempoBy(n * (e.shiftKey ? 1 : 10)); } });
  t.addEventListener("pointerup", () => { y0 = null; tempoDrag = false; });
  t.addEventListener("keydown", (e) => {
    if (e.key === "ArrowUp" || e.key === "ArrowRight") tempoBy(e.shiftKey ? 100 : 10);
    else if (e.key === "ArrowDown" || e.key === "ArrowLeft") tempoBy(e.shiftKey ? -100 : -10);
    else return;
    e.preventDefault(); e.stopPropagation();
  });
  t.addEventListener("dblclick", () => {
    const v = prompt("Tempo (40 – 300 BPM)", fmtTempo(S.tempo));
    if (v && !isNaN(+v)) tempoBy(Math.round(+v * 10) - S.tempo);
  });
})();
async function transport(op, v = 0) {
  if (!out) return;
  try {
    const r = await ask(13, [8, op, v & 255, v >> 8]);
    const was = { ...S };
    const n = r.data;
    if (n[0] === 1) { Object.assign(S, readStatus(n)); showStatus(was); }
  } catch (e) { /* lostLink */ }
}
async function act(a, arg) {                /* ED_ACT: 1 KICK n, 2 a hit, 3 SAVE, 4 PLAY / STOP */
  if (!out) return null;
  try {
    const r = await ask(9, [a, arg]);
    if (a === 3) toast("Saved on the FM-1.", true);
    return r;
  } catch (e) { return null; }
}
$("play").onclick = () => transport(3);
$("save").onclick = () => act(3, 0);
$("brkSel").onchange = () => transport(2, +$("brkSel").value);
$("brkPrev").onclick = () => transport(2, (S.brk + S.nbrk - 1) % Math.max(1, S.nbrk));
$("brkNext").onclick = () => transport(2, (S.brk + 1) % Math.max(1, S.nbrk));
$("wstyle").onclick = async () => {                /* (HOME › SETTINGS K2, WAVE TYPE) */
  await knobReq({ t: "p", pg: PG.HSET }, 1, wstyle >= 3 ? -3 : 1).catch(() => {});   /* (round: RGB, SERATO, 3 BAND, BLUE) */
  poll();
};

/* ================================================================== the deck: the mix scrolling by, live, as the FM-1's CDJ view */
let deckSig = "";
function drawDeck() {
  const cv = $("deck"), dpr = window.devicePixelRatio || 1, W = Math.round(cv.clientWidth * dpr), H = Math.round(cv.clientHeight * dpr);
  if (!W || !H) return;
  const sig = S.playing ? "" : [W, H, ringW, S.tempo, wstyle, !!out].join();   /* (0.9.65: stopped, drawn again only
                                             * when something changed: the page's hand free for the knobs) */
  if (sig && sig === deckSig) return;
  deckSig = sig;
  if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; }
  const g = cv.getContext("2d");
  g.fillStyle = "#070706"; g.fillRect(0, 0, W, H);
  const px = 2 * dpr;                        /* (a column's pixels: 15 a step, about 4 s across a wide screen) */
  const cps = S.tempo ? S.tempo / 10 * 4 * 15 / 60000 : 0;   /* columns a millisecond */
  const lag = 160;                           /* (drawn this far behind: smooth between two answers) */
  const est = S.playing ? ringW + Math.min(260, performance.now() - S.t) * cps - lag * cps : ringW;
  const right = W - 6 * dpr, mid = Math.round(H * 0.56);
  const n = Math.ceil(right / px);
  let pk = 70;                               /* (the scale: the loudest column in sight, as a CDJ's auto gain) */
  for (let k = 0; k < n; k++) { const c = Math.floor(est) - k; if (c >= 0 && c < ringW && ringW - c < SCOPE) pk = Math.max(pk, ring[(c % SCOPE) * 4 + 3]); }
  const amp = H * 0.42 * 255 / pk / 255;
  for (let k = 0; k < n; k++) {
    const c = Math.floor(est) - k;
    if (c < 0 || c >= ringW || ringW - c >= SCOPE) continue;
    const o = (c % SCOPE) * 4, v = [ring[o], ring[o + 1], ring[o + 2], ring[o + 3]];
    if (!v[3]) continue;
    const hh = v[3] * amp, x = right - (k + (est - Math.floor(est))) * px;
    const [r, gg, b] = colOf(v);
    g.fillStyle = `rgb(${r | 0},${gg | 0},${b | 0})`;
    g.fillRect(x, mid - hh, Math.ceil(px), 2 * hh + 1);
  }
  if (anchor && S.playing) {                 /* the beats, the bar's first lit */
    for (let k = 0; k < 64; k++) {
      const beatCol = Math.floor((est - anchor.base) / 60) * 60 - k * 60 + anchor.base;
      const x = right - (est - beatCol) * px;
      if (x < 0) break;
      const bar = Math.round((beatCol - anchor.base) / 60) % 4 === 0;
      g.fillStyle = bar ? accent : "#4a4336";
      g.fillRect(x, 0, Math.max(1, dpr), bar ? 9 * dpr : 6 * dpr);
      g.fillRect(x, H - (bar ? 9 : 6) * dpr, Math.max(1, dpr), (bar ? 9 : 6) * dpr);
    }
  }
  g.fillStyle = "#fff"; g.fillRect(right, 4 * dpr, 2 * dpr, H - 8 * dpr);
  $("deckBar").textContent = S.playing ? `${S.bar + 1}.${S.bar64 !== 255 ? ((S.bar64 % 16) >> 2) + 1 : 1}` : out ? "STOPPED" : "";
}
function frame() {
  drawDeck();
  if (view && view.anim) view.anim();
  requestAnimationFrame(frame);
}
requestAnimationFrame(frame);

/* ================================================================== the views */
const VIEWS = [];
let view = null, viewTimer = 0;
function defView(v) { VIEWS.push(v); }
/* (0.9.87, as the VST: the categories, the FM-1's page buttons, and each one's tabs; where you are on the right) */
const CATS = [["Live", ["live"]], ["Sounds", ["kick", "drums"]], ["Pattern", ["seq", "pat"]], ["Song", ["trk"]], ["Mix", ["mix"]],
  ["Effects", ["fx"]], ["ARP", ["arp"]], ["System", ["sys"]]];
const TABNAME = { live: "Live", kick: "Kick", drums: "Drums", seq: "Sequencer", pat: "Patterns", trk: "Tracks", mix: "Levels",
  fx: "FX chain", arp: "ARP · Black keys", sys: "Settings" };
/* (19 Dec 2026, FLEXOR: "enlève dans le studio quand il repère qu'il est connecté à une custom tout ce qui est déjà enlevé
 * dans la custom": ED_INFO's last bytes {0xC5, what it leaves out}, CU its bits: 1 the drums, 4 MOTION, 8 TRACKS) */
let CU = 0;
const cuOff = (id) => (id === "drums" && (CU & 1)) || (id === "trk" && (CU & 8)) || (id === "motion" && (CU & 4));
const DRN = () => (CU & 1 ? 1 : 4);          /* the sequencer's lanes shown: the kick's alone without the drums */
const catList = () => CATS.map((c) => [c[0], c[1].filter((v) => !cuOff(v))]).filter((c) => c[1].length);
const catOf = (id) => catList().find((c) => c[1].includes(id)) || catList()[0];
const lastTab = {};
function buildNav(id) {
  if (hasModel && M) { drawNavModel(); return; }   /* (4 Dec 2026: the FM-1's own domains and tabs, as the VST's) */
  const cats = $("cats"), nav = $("nav"), cur = catOf(id || "live");
  cats.dataset.kind = ""; nav.dataset.kind = ""; nav.dataset.sig = "";
  cats.innerHTML = "";
  catList().forEach((c) => {
    const b = h("button", "", esc(c[0]));
    b.setAttribute("aria-current", String(c === cur));
    b.onclick = () => openView(lastTab[c[0]] || c[1][0]);
    cats.appendChild(b);
  });
  nav.innerHTML = "";
  cur[1].forEach((vid) => {
    const i = VIEWS.findIndex((v) => v.id === vid);
    const b = h("button", "", `${esc(TABNAME[vid] || vid)}<span class="k">⌥${(i + 1) % 10}</span>`);
    b.onclick = () => openView(vid);
    b.dataset.id = vid;
    b.setAttribute("aria-current", String(vid === id));
    nav.appendChild(b);
  });
  $("crumb").textContent = cur[0] + " / " + (TABNAME[id] || "");
}
function openView(id, auto) {
  if (cuOff(id)) id = id === "drums" ? "kick" : "live";
  const v = VIEWS.find((x) => x.id === id) || VIEWS[0];
  if (view && view.leave) view.leave();
  view = v;
  lastTab[catOf(v.id)[0]] = v.id;
  buildNav(v.id);
  if (!auto && hasModel && M) followOn = true;
  const root = $("view");
  root.innerHTML = "";
  root.scrollTop = 0;
  pending.clear();
  v.panels = [];
  if (!out) { welcome(root); return; }
  try { localStorage.setItem("lb.view", id); } catch (e) { /* no storage */ }
  v.render(root);
  refreshView(true);
}
function addPanel(parent, p) { parent.appendChild(p.el); view.panels.push(p); return p; }
async function refreshView(first) {
  if (!out || !ready || !view) return;
  const v = view;
  for (const p of v.panels) {
    if (view !== v || busyNow()) return;   /* (0.9.65: a knob in the hand first) */
    if (performance.now() - lastPollT > 150) await poll(true);   /* (the status between, the deck never starved) */
    await p.read();
  }
  if (view === v && v.refresh && !busyNow()) await v.refresh(first);
}
setInterval(async () => {                    /* the status ~8 times a second; a turn quiet: the view again; idle: now and then */
  if (!out || !ready || document.hidden) return;
  await poll();
  if (hasModel && performance.now() - modelAt > 280) await pollModel();   /* (4 Dec 2026: where the FM-1 is, ~3 a second) */
  if (view && view.tick && !flushing) view.tick();
  if (!view || flushing) return;
  const quiet = Date.now() - lastTurn;
  if (turnedAny && quiet > 700) {           /* (after a turn: the whole view again only where one knob moves others) */
    turnedAny = false;
    if (turnedAll) { turnedAll = false; refreshView(false); }
    return;
  }
  const every = Math.max(8000, view.every || 8000);   /* (idle: what the FM-1's own knobs did, now and then) */
  if (quiet > every && Date.now() - viewTimer > every && !inflight) { viewTimer = Date.now(); refreshView(false); }
}, 125);
function vh(root, title, sub, right) {
  const e = h("div", "vh", `<div><h1>${title}</h1><p>${sub}</p></div><div class="r"></div>`);
  if (right) right(e.querySelector(".r"));
  root.appendChild(e);
  return e;
}
function welcome(root) {                     /* (0.9.87, FLEXOR: "le studio c'est bien, mais la VST c'est beaucoup mieux") */
  root.innerHTML = `<div class="welcome"><h1>LOAF BREAKER <span>Studio</span></h1>
  <p>Your FM-1 on the computer, in the VST's look: the kick and the drums, the sequencer, the 64 patterns, the tracks of
  your set, the effects and the mix. Plug the FM-1 in by USB (LOAF BREAKER 0.9.43 or later), then <b>Connect</b> above.
  From 0.9.122 it follows the FM-1 page by page, as the VST does: its tabs, its K1-K4, its keys, BRK SEQ and every page's own view.
  Chrome or Edge, on a computer.</p>
  <div class="vs">
    <div><h2>Studio <small>THIS PAGE · THE FM-1 WORKS</small></h2>
      <ul><li><b>The FM-1's own power</b>: every sound and every step is worked out by the machine, over USB.</li>
      <li>A setting at a time, as fast as the cable and the FM-1 answer.</li>
      <li>Good to <b>tweak your machine</b> from a computer, see its patterns and tracks, check a setting.</li>
      <li>Nothing to install: a web page.</li></ul></div>
    <div class="win"><span class="tag">Recommended</span><h2>VST <small>YOUR COMPUTER WORKS</small></h2>
      <ul><li><b>The whole LOAF BREAKER firmware on your PC</b>, in your DAW (Ableton, FL Studio…) or on its own.</li>
      <li><b>A real sequencer and arranger</b>, every setting of a page at once, EQ curves you drag, the kick drawn big.</li>
      <li><b>134 breaks</b> in full quality, no wait, no cable in the way.</li>
      <li>Still made for the FM-1: <b>send your work to the machine</b>, or play the VST with it as a controller.</li></ul>
      <a class="go" href="../vst/">Get the VST</a></div>
  </div>
  <div class="feat"><div><b>SOUNDS</b><span>Every part of the KICK menu, FX1 and FX2, the EQ, its RGB waveform redrawn as you turn; the drums.</span></div>
  <div><b>PATTERN</b><span>The break's 32 steps over its own waveform, the kick, snare, hat and clap over four bars; the 64 patterns.</span></div>
  <div><b>SONG</b><span>Your set as blocks on a timeline: drag patterns, drops and gaps, loops, kicks and breaks.</span></div>
  <div><b>LIVE · MIX · EFFECTS</b><span>The launcher, the track and its next drop; the levels as faders; the effects chain as a rack.</span></div></div>
  <p class="hint">Every change is the FM-1's own: you hear it at once and its screen stays where it is. SAVE keeps it, as on the FM-1.
  <kbd>Space</kbd> play / stop · <kbd>Ctrl</kbd>+<kbd>S</kbd> save · <kbd>H</kbd> the kick · <kbd>Alt</kbd>+<kbd>1</kbd>…<kbd>0</kbd> the views.</p></div>`;
}

/* ================================================================== shared reads: the kick menu's map, the patterns, the tracks */
let info = null;                             /* ED_INFO: the KICK menu's sections and parts */
function readInfo(d) {
  const r = { kslot: d[1], playing: !!d[2], sects: [] };
  let k = 4;
  for (let s = 0; s < d[3]; s++) {
    const sect = { name: str(d, k, 8), parts: [] }, n = d[k + 8];
    k += 9;
    for (let j = 0; j < n; j++, k += 14) sect.parts.push({ p: d[k], name: str(d, k + 1, 12), ok: !!d[k + 13] });
    r.sects.push(sect);
  }
  r.cu = d[k] === 0xC5 ? d[k + 1] : 0;       /* (a CUSTOM: what it leaves out) */
  return r;
}
const bank = [null, null, null, null];       /* each group's 16 patterns: {bars[4], mask[4][4], brk} */
async function readBank(g) {
  const r = await ask(13, [6, g]), d = r.data, ps = [];
  for (let i = 0; i < 16; i++) {
    const o = 2 + 40 * i, mask = [];
    for (let dr = 0; dr < 4; dr++) mask.push([0, 1, 2, 3].map((b) => d[o + 4 + 8 * dr + 2 * b] | d[o + 5 + 8 * dr + 2 * b] << 8));
    const brk = (d[o + 36] | d[o + 37] << 8 | d[o + 38] << 16 | d[o + 39] << 24) >>> 0;
    ps.push({ bars: [d[o], d[o + 1], d[o + 2], d[o + 3]], mask, brk, empty: !mask.some((m) => m.some((x) => x)) });
  }
  bank[g] = ps;
  return ps;
}
const patOf = (n) => bank[n >> 4] && bank[n >> 4][n & 15];
/* a pattern's picture: its four drums over four bars (each its colour), the break's steps under them */
function drawPat(cv, p, opt = {}) {
  const dpr = window.devicePixelRatio || 1, W = Math.round(cv.clientWidth * dpr) || 140, H = Math.round(cv.clientHeight * dpr) || 44;
  if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; }
  const g = cv.getContext("2d");
  g.clearRect(0, 0, W, H);
  if (!p) return;
  const rows = 5, rh = H / rows, cw = W / 64;
  for (let dr = 0; dr < DRN(); dr++) {
    const bars = p.bars[dr] || 1;
    for (let i = 0; i < 64; i++) {
      const src = i % (16 * bars), on = p.mask[dr][src >> 4] >> (src & 15) & 1;
      if (!on) continue;
      g.fillStyle = LANEHEX[dr];
      g.globalAlpha = i >= 16 * bars ? 0.35 : 1;
      g.fillRect(i * cw + 0.5, dr * rh + rh * 0.18, Math.max(1, cw - 1), rh * 0.64);
    }
  }
  g.globalAlpha = opt.dark ? 0.9 : 0.7;
  g.fillStyle = opt.dark ? "#1a1712" : "#8fb3c9";
  for (let i = 0; i < 64; i++) if (p.brk >> (i & 31) & 1) g.fillRect(i * cw + 0.5, 4 * rh + rh * 0.35, Math.max(1, cw - 1), rh * 0.3);
  g.globalAlpha = 1;
}
const tracks = [];                           /* each track: {end, from, it[32], rep[32], tb[32], tk[32]} */
let loopBars = 2, dropBars = 4;
function readTrack(d) {
  const t = { n: d[1], end: d[5], from: d[6], it: [...d.subarray(7, 39)], rep: [...d.subarray(39, 71)], tb: [...d.subarray(71, 103)], tk: [...d.subarray(103, 135)] };
  loopBars = d[135] || 2; dropBars = d[136] || 4;
  t.len = t.it.indexOf(0); if (t.len < 0) t.len = 32;
  tracks[t.n] = t;
  return t;
}
async function loadTrack(n) { const r = await ask(13, [3, n]); return readTrack(r.data); }
const itemBars = (t, i) => t.it[i] === 0xFE ? dropBars : t.it[i] === 0xFD ? 0 : t.rep[i] * loopBars;
const trackBars = (t) => { let b = 0; for (let i = 0; i < t.len; i++) b += itemBars(t, i); return b; };
const breakName = (i) => breaks[i] || "BREAK " + (i + 1);
async function patGo(n) {                     /* (as PRESETS: playing, at the loop's end; another group: SAVE OR STOP) */
  try {
    const r = await ask(12, [5, n, 0, 0, 0]);
    if (r.code) toast("Pattern " + (n + 1) + " is in another group of 16: SAVE (or STOP) first, this group's changes would be lost.");
    return r;
  } catch (e) { return null; }
}

/* ================================================================== LIVE */
let brkCols = null, brkSlices = [], brkBars = 2, brkFor = -1;
async function readBreakWave() {
  const r = await ask(13, [7, 4, 0, 0]), d = r.data;
  brkCols = colsOf(d, 2, 240);
  brkBars = d[962] || 2;
  brkSlices = [...d.subarray(964, 964 + d[963])];
  brkFor = S.brk;
}
function stepPos() {                           /* the break's step now, with its fraction (from the last status) */
  if (!S.playing || S.bstep === 255) return -1;
  const ms = 60000 / (S.tempo / 10 * 4) * (S.bhalf ? 2 : 1);
  return S.bstep + Math.min(0.999, (performance.now() - S.t) / ms);
}
defView({ id: "live", title: "Live", every: 4000,
  render(root) {
    this.strip = breakStrip(root, "big");             /* (5 Dec 2026: as the VST's LIVE › PERFORM: the break big, its card) */
    const row = h("div", "cards");
    root.appendChild(row);
    addPanel(row, new Panel({ t: "p", pg: PG.HOME }, "PERFORM", { okey: (n) => `P|LIVE|PERFORM|${n}`, live: () => true, sub: "HOME" }));
    const tc = h("div", "vc cutrk", `<div class="vch"><b>TRACK</b><span class="sub">LE SET ET SON PROCHAIN DROP</span><span class="r"><button id="lvPlay">Play track</button><button id="lvStop">Stop</button></span></div>
      <div class="tabs" id="lvTrk" role="group" aria-label="Track"></div><div class="minitrk" id="lvMini" style="margin:10px 0"></div>
      <div class="row" style="justify-content:space-between"><span class="lab">Next drop</span><span class="count" id="lvDrop">—</span></div>`);
    row.appendChild(tc);
    const lc = h("div", "vc wide", `<div class="vch"><b>PATTERNS</b><span class="sub">UN CLIC : LE PROCHAIN</span></div><div class="launch" id="lvLaunch"></div>`);
    row.appendChild(lc);
    for (let t = 0; t < 8; t++) { const b = h("button", "", String(t + 1)); b.onclick = () => ask(13, [5, 3, t]).then(() => { poll(); this.drawTrack(); }).catch(() => {}); $("lvTrk").appendChild(b); }
    $("lvPlay").onclick = () => ask(13, [5, 1, S.trk]).then(poll).catch(() => {});
    $("lvStop").onclick = () => ask(13, [5, 2, S.trk]).then(poll).catch(() => {});
    const ln = $("lvLaunch");
    for (let g = 0; g < 4; g++) {
      ln.appendChild(h("span", "lab gl", `P${g * 16 + 1}–${g * 16 + 16}`));
      for (let j = 0; j < 16; j++) {
        const n = g * 16 + j, b = h("button", "", String(n + 1));
        b.dataset.n = n; b.setAttribute("aria-label", "Pattern " + (n + 1));
        b.onclick = () => patGo(n).then(poll);
        ln.appendChild(b);
      }
    }
  },
  async refresh(first) {
    if (first || brkFor !== S.brk || !brkCols) await readBreakWave();
    const trk = !(CU & 8);                    /* (a CUSTOM without TRACKS: none read) */
    if (first) { for (let g = 0; g < 4; g++) await readBank(g); if (trk) for (let t = 0; t < 8; t++) await loadTrack(t); }
    else { await readBank(S.pat >> 4); if (trk) await loadTrack(S.trk); }
    this.drawLaunch(); this.drawTrack(); if (this.strip) this.strip.paint();
  },
  redrawWaves() { if (this.strip) this.strip.paint(); },
  model() { view.panels.forEach((p) => p.paint()); },
  status(was) {
    if (was.brk !== S.brk) setTimeout(() => readBreakWave().then(() => this.strip.paint()).catch(() => {}), S.playing ? 2500 : 300);
    if (was.pat !== S.pat || was.next !== S.next) this.drawLaunch();
    if (was.trk !== S.trk && !(CU & 8)) loadTrack(S.trk).then(() => this.drawTrack()).catch(() => {});
    $("lvDrop").textContent = S.trkOn && S.dropIn > 0 ? S.dropIn + (S.dropIn > 1 ? " bars" : " bar") : "—";
  },
  anim() { if (this.strip) this.strip.paint(); this.trkHead(); },
  drawBreak() {
    const cv = $("lvWave");
    if (!cv || !brkCols) return;
    $("lvBrk").textContent = breakName(S.brk);
    $("lvSl").textContent = `${brkSlices.length} slices · ${brkBars} bars`;
    const pos = stepPos();
    drawRGB(cv, brkCols, { after: (g, W, H, dpr) => {
      g.font = `600 ${10 * dpr}px "IBM Plex Mono", monospace`;
      brkSlices.forEach((c, i) => {
        const x = c / 240 * W;
        g.fillStyle = "rgba(255,255,255,.28)"; g.fillRect(x, 0, Math.max(1, dpr), H);
        g.fillStyle = "#e8dfcc"; g.fillText(String(i + 1), x + 3 * dpr, 12 * dpr);
      });
      for (let b = 1; b < brkBars; b++) { g.fillStyle = accent; g.fillRect(b / brkBars * W, H - 6 * dpr, 2 * dpr, 6 * dpr); }
      if (pos >= 0) { const x = pos / 32 * W; g.fillStyle = "#fff"; g.fillRect(x - dpr, 0, 2 * dpr, H); }
    } });
  },
  drawLaunch() {
    document.querySelectorAll("#lvLaunch button").forEach((b) => {
      const n = +b.dataset.n, p = patOf(n);
      b.classList.toggle("has", !!p && !p.empty);
      b.setAttribute("aria-pressed", String(n === S.pat));
      b.classList.toggle("next", n === S.next);
      b.style.borderBottom = p && !p.empty ? `3px solid ${patCol(n)}` : "";
    });
  },
  drawTrack() {
    const t = tracks[S.trk], m = $("lvMini");
    document.querySelectorAll("#lvTrk button").forEach((b, i) => b.setAttribute("aria-pressed", String(i === S.trk)));
    if (!t || !m) return;
    const tot = Math.max(1, trackBars(t));
    m.innerHTML = "";
    for (let i = 0; i < t.len; i++) {
      const v = t.it[i], w = itemBars(t, i) / tot * 100;
      if (!w) continue;
      const d = h("div", "", v === 0xFE ? "DROP" : "P" + v + (t.rep[i] > 1 ? "×" + t.rep[i] : ""));
      d.style.width = w + "%";
      d.style.background = v === 0xFE ? "repeating-linear-gradient(135deg,#ff5a4a 0 6px,#c9392b 6px 12px)" : patCol(v - 1);
      if (v === 0xFE) d.style.color = "#fff";
      m.appendChild(d);
    }
    if (!t.len) m.appendChild(h("div", "", "EMPTY: build it on TRACKS")).style.cssText = "width:100%;color:var(--faint)";
    m.appendChild(h("i", "ph")).id = "lvPh";
  },
  trkHead() {
    const p = $("lvPh");
    if (!p) return;
    p.style.display = S.trkOn && S.total ? "" : "none";
    if (S.trkOn && S.total) p.style.left = Math.min(100, S.done / S.total * 100) + "%";
  },
});

/* ================================================================== SEQUENCER (ED_SEQ 11, ED_STEP 12) */
const COND = ["ALWAYS", "75%", "50%", "25%", "1:2", "2:2", "ALWAYS", "ALWAYS"];
let sq = null, sel = { row: 0, col: 0 };       /* row 0..3 a drum, 4 the break; col 0..63 */
function readSeq(d) {
  const r = { pat: d[1], playing: !!d[2], bar64: d[3], bstep: d[4], slices: d[5], blen: d[6], bars: [...d.subarray(7, 11)],
    kslot: d[11], pslot: [...d.subarray(12, 15)], novice: d[15], changed: d[16], next: d[17], mask: [], sb: [], note: [], brk: [] };
  for (let r0 = 0; r0 < 4; r0++) r.mask.push([0, 1, 2, 3].map((c) => d[18 + 8 * r0 + 2 * c] | d[19 + 8 * r0 + 2 * c] << 8));
  let k = 50;
  for (let r0 = 0; r0 < 4; r0++) { const n = r0 ? 32 : 64; r.sb.push([...d.subarray(k, k + n)]); k += n; }
  r.note = [...d.subarray(210, 274)].map((v) => v << 24 >> 24);
  for (let i = 0; i < 32; i++) r.brk.push({ slice: d[274 + 3 * i], pitch: d[275 + 3 * i] << 24 >> 24, fl: d[276 + 3 * i] });
  return r;
}
const sqOn = (r, i) => !!(sq.mask[r][i >> 4] >> (i & 15) & 1);
const sbOf = (r, i) => sq.sb[r][r ? i & 31 : i & 63];
const sliceText = (b) => (b.slice === 0 ? "OFF" : b.slice === 1 ? "LOOP" : String(b.slice - 1));
const signed = (v, u) => (v > 0 ? "+" : "") + v + u;
async function seqOp(op, a, b, c, d) {
  if (!out) return;
  try {
    const r = await ask(12, [op, a, b, c, d & 255]);
    sq = readSeq(r.data); lastTurn = Date.now();
    if (r.code) toast(op === 5 ? "That pattern is in another group of 16: SAVE (or STOP) first." : "Nothing to undo.");
    if (view && (view.id === "seq" || view.id === "x")) view.draw();
  } catch (e) { /* lost */ }
}
defView({ id: "seq", title: "Sequencer", every: 2500,
  render(root) {
    vh(root, "Sequencer", "Click a step: on or off, then its settings on the right. Right click: pick it without turning it. ← → ↑ ↓ move, Enter on / off, + − its HITS.", (r) => {
      r.innerHTML = `<button id="sqUndo">Undo</button>`;
    });
    $("sqUndo").onclick = () => seqOp(6, 0, 0, 0, 0);
    const ps = h("div", "pstrip", "");
    ps.id = "sqPats";
    for (let g = 0; g < 4; g++) {
      const box = h("div", "", `<span class="lab">P${g * 16 + 1}–${g * 16 + 16}</span><div class="g"></div>`);
      for (let j = 0; j < 16; j++) {
        const n = g * 16 + j, b = h("button", "", String(n + 1));
        b.setAttribute("aria-label", "Pattern " + (n + 1)); b.onclick = () => seqOp(5, n, 0, 0, 0);
        box.querySelector(".g").appendChild(b);
      }
      ps.appendChild(box);
    }
    root.appendChild(ps);
    root.appendChild(h("div", "seqwrap", '<div class="grid" id="grid" role="grid" aria-label="The pattern\'s steps" tabindex="0"></div>'));
    root.appendChild(h("div", "seqside", `<div class="card"><header><h2 id="stepT">Step</h2></header><div id="stepCtl"></div></div>
      <div class="card" id="barBox"><header><h2 id="barT">Bar</h2></header><div id="barCtl"></div></div>
      <div class="card"><h2>Groove</h2><div id="sqGroove"></div></div>`));
    addPanel($("sqGroove"), new Panel({ t: "p", pg: PG.GLOBAL, a: 6 }, ""));
    const grid = $("grid");
    grid.addEventListener("click", (e) => {
      const btn = e.target.closest("button");
      if (btn) { const r = +btn.dataset.r, d = +btn.dataset.d; seqOp(3, r, 0, btn.dataset.op === "snd" ? 1 : 3, d); return; }
      const c = e.target.closest(".cell");
      if (!c || c.classList.contains("echo")) return;
      sel = { row: +c.dataset.r, col: +c.dataset.i };
      if (sel.row < 4) seqOp(1, sel.row, sel.col, 0, 0); else this.draw();
    });
    grid.addEventListener("contextmenu", (e) => {
      const c = e.target.closest(".cell");
      if (!c || c.classList.contains("echo")) return;
      e.preventDefault(); sel = { row: +c.dataset.r, col: +c.dataset.i }; this.draw();
    });
    grid.addEventListener("keydown", (e) => {
      if (!sq || e.target.closest("button")) return;
      const rows = [4, 0, 1, 2, 3].slice(0, DRN() + 1), ri = rows.indexOf(sel.row), maxc = (r) => (r === 4 ? 32 : 16 * sq.bars[r]) - 1;
      let { row, col } = sel;
      if (e.key === "ArrowRight") col = Math.min(maxc(row), col + 1);
      else if (e.key === "ArrowLeft") col = Math.max(0, col - 1);
      else if (e.key === "ArrowDown") { row = rows[Math.min(rows.length - 1, ri + 1)]; col = Math.min(col, maxc(row)); }
      else if (e.key === "ArrowUp") { row = rows[Math.max(0, ri - 1)]; col = Math.min(col, maxc(row)); }
      else if (e.key === "Enter") { if (row < 4) seqOp(1, row, col, 0, 0); e.preventDefault(); return; }
      else if (e.key === "+" || e.key === "=" || e.key === "-") { const d = e.key === "-" ? -1 : 1; row === 4 ? seqOp(4, 0, col & 31, 0, d) : seqOp(2, row, col, 1, d); e.preventDefault(); return; }
      else return;
      e.preventDefault(); e.stopPropagation();
      sel = { row, col }; this.draw(); grid.focus();
    });
    for (const id of ["stepCtl", "barCtl"]) {
      $(id).addEventListener("click", (e) => { const b = e.target.closest("button"); if (b) this.insp(b, e.shiftKey ? 5 : 1); });
    }
  },
  async refresh(first) {
    const r = await ask(11);
    sq = readSeq(r.data);
    if (first || brkFor !== S.brk || !brkCols) await readBreakWave();
    this.draw();
  },
  insp(btn, m) {
    const op = btn.dataset.op, k = +btn.dataset.k, d = +btn.dataset.d * m;
    if (op === "step") seqOp(2, sel.row, sel.col, k, d);
    else if (op === "brk") seqOp(4, 0, sel.col & 31, k, d);
    else if (op === "bar") seqOp(3, sel.row, sel.col >> 4, k, d);
  },
  status(was) {
    if (!sq) return;
    if (was.pat !== S.pat || was.next !== S.next) { ask(11).then((r) => { sq = readSeq(r.data); this.draw(); }).catch(() => {}); return; }
    if (was.bar64 !== S.bar64 || was.bstep !== S.bstep || was.playing !== S.playing) this.head();
    if (was.brk !== S.brk) setTimeout(() => readBreakWave().then(() => this.breakRow()).catch(() => {}), S.playing ? 2500 : 300);
  },
  redrawWaves() { this.breakRow(); },
  model(was) { if (!was || was.seqLane !== M.seqLane) this.head(); },
  fm1Lane() {                                /* (4 Dec 2026: the FM-1's lane, ALGORITHM's: the break's half or a drum's bar, framed) */
    document.querySelectorAll("#grid .cell.fml").forEach((c) => c.classList.remove("fml", "fml0", "fml1"));
    if (!M) return;
    const L = M.seqLane, r = L < 2 ? 4 : (L - 2) >> 2, b = L < 2 ? L : (L - 2) & 3;
    for (let i = 0; i < 16; i++) {
      const c = document.querySelector(`#grid .cell[data-r="${r}"][data-i="${b * 16 + i}"]`);
      if (c) c.classList.add("fml", i ? "fmx" : "fml0", i === 15 ? "fml1" : "fmx");
    }
  },
  head() {                                   /* the steps playing, lit */
    this.fm1Lane();
    document.querySelectorAll("#grid .cell.now").forEach((c) => c.classList.remove("now"));
    if (!S.playing) return;
    if (S.bstep !== 255) { const c = document.querySelector(`#grid .cell[data-r="4"][data-i="${S.bstep}"]`); if (c) c.classList.add("now"); }
    if (S.bar64 !== 255) for (let r = 0; r < DRN(); r++) {
      const src = S.bar64 % (16 * sq.bars[r]), c = document.querySelector(`#grid .cell[data-r="${r}"][data-i="${src}"]`);
      if (c) c.classList.add("now");
    }
  },
  cell(r, i) {
    const echo = r < 4 ? (i >> 4) >= sq.bars[r] : i >= 32, src = r < 4 && echo ? i % (16 * sq.bars[r]) : i;
    let cls = "cell" + (i % 16 === 0 && i ? " b16" : "") + (i % 4 === 0 ? " q" : "") + (echo ? " echo" : ""), inner = "", lab;
    if (r === 4) {
      const b = sq.brk[i & 31];
      cls += " brk" + (b.slice ? " on" : " off") + (b.fl & 1 ? " rev" : "");
      inner = `<span class="t">${b.slice === 0 ? "" : b.slice === 1 ? "" : b.slice - 1}</span>` +
        `<span class="pi">${b.pitch ? signed(b.pitch, "") : ""}${(b.fl >> 1 & 3) ? " x" + ((b.fl >> 1 & 3) + 1) : ""}${b.fl & 1 ? " ◀" : ""}</span>`;
      lab = `Break step ${(i & 31) + 1}: ${sliceText(b)}`;
    } else {
      const o = sqOn(r, src), b = sbOf(r, src);
      if (o) {
        cls += (b >> 2 & 7) && (b >> 2 & 7) < 6 ? " on cond" : " on";
        if (b & 3) inner += '<span class="h">' + "<i></i>".repeat((b & 3) + 1) + "</span>";
        if (b >> 5) inner += `<span class="nd" style="left:${Math.round((b >> 5) / 16 * 100 + 12)}%"></span>`;
        if (!r && sq.note[src]) inner += `<span class="t">${signed(sq.note[src], "")}</span>`;
      }
      lab = `${LANE[r]} step ${i + 1}: ${o ? "on" : "off"}`;
    }
    if (sel.row === r && sel.col === i) cls += " sel";
    return `<div class="${cls}" style="--lc:${r < 4 ? LANEC[r] : "var(--b)"}${r === 4 ? `;grid-row:2;grid-column:${i + 2}` : ""}" role="gridcell" data-r="${r}" data-i="${i}" aria-label="${esc(lab)}" aria-selected="${sel.row === r && sel.col === i}">${inner}</div>`;
  },
  draw() {
    if (!sq || !$("grid")) return;
    document.querySelectorAll("#sqPats button").forEach((b, n) => { b.setAttribute("aria-pressed", String(n === sq.pat)); b.classList.toggle("next", n === sq.next); });
    let hh = '<div class="hd">SOUND · STEPS</div>';
    for (let i = 0; i < 64; i++) hh += `<div class="hd${i % 16 ? "" : " bar"}">${i % 16 ? (i % 4 ? "" : i + 1) : "BAR " + (i / 16 + 1)}</div>`;
    hh += `<div class="lh"><b style="color:var(--b)">BREAK</b><div class="mini">${esc(breakName(S.brk))}</div><div class="mini">${sq.slices} slices</div></div>`;
    hh += '<canvas class="brkwave" id="sqWave"></canvas>';
    for (let i = 0; i < 64; i++) hh += this.cell(4, i);
    for (const r of [0, 1, 2, 3].slice(0, DRN())) {
      const snd = "#" + ((r ? sq.pslot[r - 1] : sq.kslot) + 1);
      hh += `<div class="lh"><b style="color:${LANEC[r]}">${LANE[r]}</b><div class="mini">` +
        `<button data-op="snd" data-r="${r}" data-d="-1" aria-label="${LANE[r]}: the sound before">◀</button><span title="Its sound">${snd}</span>` +
        `<button data-op="snd" data-r="${r}" data-d="1" aria-label="${LANE[r]}: the next sound">▶</button>` +
        `<button data-op="len" data-r="${r}" data-d="-1" aria-label="${LANE[r]} shorter">◀</button><span title="Its steps">${16 * sq.bars[r]}</span>` +
        `<button data-op="len" data-r="${r}" data-d="1" aria-label="${LANE[r]} longer">▶</button></div></div>`;
      for (let i = 0; i < 64; i++) hh += this.cell(r, i);
    }
    $("grid").innerHTML = hh;                /* (row 2: the break's waveform, its cells over it) */
    this.breakRow();
    this.head();
    this.inspector();
  },
  breakRow() {                               /* the break's waveform under its 32 steps, each step's own columns, twice */
    const cv = $("sqWave");
    if (!cv || !brkCols || !$("grid")) return;
    const cells = [...document.querySelectorAll('#grid .cell[data-r="4"]')], box = cv.getBoundingClientRect();
    const dpr = window.devicePixelRatio || 1, W = Math.round(box.width * dpr), H = Math.round(box.height * dpr);
    if (!W) return;
    cv.width = W; cv.height = H;
    const g = cv.getContext("2d"), mid = H / 2;
    let pk = 1; for (const c of brkCols) pk = Math.max(pk, c[3]);
    cells.forEach((c, i) => {
      const r = c.getBoundingClientRect(), x0 = (r.left - box.left) * dpr, w = r.width * dpr, s = i & 31;
      g.globalAlpha = i >= 32 ? 0.35 : 1;
      const a = s * 240 / 32, n = 240 / 32;
      for (let x = 0; x < w; x++) {
        const col = brkCols[Math.min(239, Math.floor(a + x / w * n))];
        if (!col[3]) continue;
        const hh = col[3] / pk * (mid - 3 * dpr), [rr, gg, bb] = colOf(col, 120 + col[3] * 135 / pk);
        g.fillStyle = `rgb(${rr | 0},${gg | 0},${bb | 0})`;
        g.fillRect(x0 + x, mid - hh, 1, 2 * hh);
      }
    });
    g.globalAlpha = 1;
  },
  ctl(name, val, op, k) {
    return `<div class="ctl"><span class="n">${name}</span><button data-op="${op}" data-k="${k}" data-d="-1" aria-label="${name} down">−</button>` +
      `<span class="v" aria-live="polite">${esc(val)}</span><button data-op="${op}" data-k="${k}" data-d="1" aria-label="${name} up">+</button></div>`;
  },
  inspector() {
    const r = sel.row, i = sel.col;
    if (r === 4) {
      const b = sq.brk[i & 31];
      $("stepT").textContent = `Break step ${(i & 31) + 1}`;
      $("stepCtl").innerHTML = this.ctl("SLICE", sliceText(b), "brk", 0) + this.ctl("PITCH", signed(b.pitch, " ST"), "brk", 1) +
        this.ctl("REPEAT", "X" + ((b.fl >> 1 & 3) + 1), "brk", 2) + this.ctl("REVERSE", b.fl & 1 ? "REVERSE" : "FORWARD", "brk", 3);
      $("barBox").classList.add("hidden");
      return;
    }
    const b = sbOf(r, i);
    $("stepT").innerHTML = `<span style="color:${LANEC[r]}">${LANE[r]}</span> step ${i + 1}${sqOn(r, i) ? "" : " (off)"}`;
    $("stepCtl").innerHTML = (r ? "" : this.ctl("NOTE", signed(sq.note[i], " ST"), "step", 0)) +
      this.ctl("HITS", (b & 3) + 1 + ((b & 3) ? " HITS" : " HIT"), "step", 1) + this.ctl("COND", COND[b >> 2 & 7], "step", 2) +
      this.ctl("NUDGE", b >> 5 ? "+" + (b >> 5) + "/16" : "ON TIME", "step", 3);
    $("barBox").classList.remove("hidden");
    const bar = i >> 4;
    let n = 0; for (let x = sq.mask[r][bar]; x; x >>= 1) n += x & 1;
    $("barT").innerHTML = `<span style="color:${LANEC[r]}">${LANE[r]}</span> bar ${bar + 1}`;
    $("barCtl").innerHTML = this.ctl("FILL", n + " HITS", "bar", 0) +
      `<div class="row" style="margin-top:8px"><button data-op="bar" data-k="2" data-d="-1">Clear bar</button><button data-op="bar" data-k="2" data-d="1">4 × 4</button></div>`;
  },
});

/* ================================================================== PATTERNS */
defView({ id: "pat", title: "Patterns", every: 3000,
  render(root) {
    vh(root, "Patterns", "The 64 patterns, each with its picture: the kick, snare, hat and clap over four bars, the break's steps under them. Click: it plays next (at the loop's end). Double click: open it in the sequencer.");
    const b = h("div", "bank");
    b.id = "bank";
    root.appendChild(b);
    for (let g = 0; g < 4; g++) {
      b.appendChild(h("div", "st", `P${g * 16 + 1} – ${g * 16 + 16}<span class="lab" id="bkg${g}" style="letter-spacing:.06em"></span>`));
      const row = h("div", "grow");
      for (let j = 0; j < 16; j++) {
        const n = g * 16 + j, c = h("button", "pc", `<div class="top">P${n + 1}<small></small></div><canvas></canvas>`);
        c.dataset.n = n;
        c.onclick = () => patGo(n).then(poll);
        c.ondblclick = () => patGo(n).then(() => openView("seq"));
        row.appendChild(c);
      }
      b.appendChild(row);
    }
  },
  async refresh(first) {
    if (first) for (let g = 0; g < 4; g++) await readBank(g);
    else await readBank(S.pat >> 4);
    this.draw();
  },
  status(was) { if (was.pat !== S.pat || was.next !== S.next || was.dirty !== S.dirty) this.draw(); },
  draw() {
    document.querySelectorAll("#bank .pc").forEach((c) => {
      const n = +c.dataset.n, p = patOf(n);
      c.classList.toggle("cur", n === S.pat); c.classList.toggle("next", n === S.next); c.classList.toggle("empty", !p || p.empty);
      c.querySelector("small").textContent = p ? (p.empty ? "empty" : LANE.map((l, i) => l[0] + 16 * p.bars[i]).join(" ")) : "";
      drawPat(c.querySelector("canvas"), p);
      c.setAttribute("aria-label", `Pattern ${n + 1}${n === S.pat ? ", playing" : ""}${p && p.empty ? ", empty" : ""}`);
    });
    for (let g = 0; g < 4; g++) { const e = $("bkg" + g); if (e) e.textContent = g === S.pat >> 4 ? (S.dirty & 2 ? "  · IN THE FM-1'S MEMORY, NOT SAVED" : "  · IN THE FM-1'S MEMORY") : ""; }
  },
});

/* ================================================================== TRACKS: the set as blocks on a timeline */
const GAPK = ["NOTHING", "BREAK", "DRUMS", "ECHOES"], ENDM = ["LOOP", "STOP", "HOLD"];
const tv = { t: -1, sel: -1, ppb: 26, wt: 0 };
function trkSave() {                          /* (the page's whole track to the FM-1, a moment after the last change) */
  clearTimeout(tv.wt);
  tv.wt = setTimeout(async () => {
    const t = tracks[tv.t];
    if (!t) return;
    try {
      const r = await ask(13, [4, tv.t, t.end, t.from, ...t.it, ...t.rep, ...t.tb, ...t.tk]);
      readTrack(r.data);
      if (view && view.id === "trk") view.draw();
    } catch (e) { /* lost */ }
  }, 220);
}
function trkEdit(fn) {                        /* a change to the track shown: its items rebuilt, drawn, sent */
  const t = tracks[tv.t];
  if (!t) return;
  const items = [];
  for (let i = 0; i < t.len; i++) items.push({ it: t.it[i], rep: t.rep[i], tb: t.tb[i], tk: t.tk[i] });
  const r = fn(items, t);
  if (r === false) return;
  if (items.length > 32) { toast("A track holds 32 items at most."); return; }
  for (let i = 0; i < 32; i++) {
    const x = items[i];
    t.it[i] = x ? x.it : 0; t.rep[i] = x ? x.rep || 1 : 1; t.tb[i] = x ? x.tb || 0 : 0; t.tk[i] = x ? x.tk || 0 : 0;
  }
  t.len = items.length;
  if (t.from >= t.len) t.from = 0;
  if (view && view.id === "trk") view.draw();
  trkSave();
}
const newItem = (kind) => kind === "drop" ? { it: 0xFE, rep: 1, tb: 0, tk: 0 } : kind === "gap" ? { it: 0xFD, rep: 1, tb: 0, tk: 0 } : { it: +kind + 1, rep: 2, tb: 0, tk: 0 };
defView({ id: "trk", title: "Tracks", every: 3000,
  render(root) {
    if (tv.t < 0) tv.t = S.trk;
    vh(root, "Tracks", "Your set as blocks: drag patterns, DROPs and gaps in from the right, drag a block to move it. Click one to set its loops, kick and break. Delete removes it, Ctrl+D doubles it.");
    root.appendChild(h("div", "tlayout", `<div><div class="tlist" id="tList"></div></div>
      <div class="arr"><header class="row" style="margin-bottom:8px"><b class="mono" id="tTitle" style="font-size:15px"></b><span class="lab" id="tLen"></span>
        <span style="flex:1"></span><button id="tPlay" class="go">▶ Play track</button><button id="tStop">■ Stop</button>
        <span class="lab">At the end</span><div class="tabs" id="tEnd"></div><button id="tZo" aria-label="Zoom out">−</button><button id="tZi" aria-label="Zoom in">+</button></header>
        <div class="tl" id="tTl"><div class="inner" id="tIn"><div class="ruler" id="tRuler"></div><div class="lane" id="tLane"></div></div></div>
        <p class="hint" style="margin:6px 0 0">Played left to right, each block its loops; a DROP is the build, then the drop into the pattern after it; a gap is played past.</p></div>
      <div><div class="card insp" id="tInsp"></div><div class="card" style="margin-top:12px"><h2>Add</h2><div class="pal" id="tPal"></div></div></div>`));
    for (let t = 0; t < 8; t++) {
      const b = h("button", "", `TRACK ${t + 1}<small></small>`);
      b.onclick = () => { tv.t = t; tv.sel = -1; ask(13, [5, 3, t]).then(() => { poll(); this.draw(); }).catch(() => {}); };
      $("tList").appendChild(b);
    }
    ENDM.forEach((n, m) => { const b = h("button", "", n); b.onclick = () => { const t = tracks[tv.t]; if (t) { t.end = m; this.draw(); trkSave(); } }; $("tEnd").appendChild(b); });
    $("tPlay").onclick = () => ask(13, [5, 1, tv.t]).then(poll).catch(() => {});
    $("tStop").onclick = () => ask(13, [5, 2, tv.t]).then(poll).catch(() => {});
    $("tZo").onclick = () => { tv.ppb = Math.max(8, tv.ppb / 1.4); this.draw(); };
    $("tZi").onclick = () => { tv.ppb = Math.min(90, tv.ppb * 1.4); this.draw(); };
    const pal = $("tPal");
    const addBtn = (label, kind, cls, n) => {
      const b = h("button", cls || "", label);
      b.draggable = true;
      b.addEventListener("dragstart", (e) => { e.dataTransfer.setData("text/lb", "new:" + kind); e.dataTransfer.effectAllowed = "copy"; });
      b.onclick = () => trkEdit((items) => { items.splice(tv.sel >= 0 ? tv.sel + 1 : items.length, 0, newItem(kind)); tv.sel = tv.sel >= 0 ? tv.sel + 1 : items.length - 1; });
      if (n !== undefined) { b.dataset.n = n; b.setAttribute("aria-label", "Add pattern " + (n + 1)); }
      pal.appendChild(b);
    };
    addBtn("DROP", "drop", "wide");
    addBtn("GAP", "gap", "wide");
    for (let n = 0; n < 64; n++) addBtn(String(n + 1), String(n), "", n);
    const lane = $("tLane");
    lane.addEventListener("dragover", (e) => {
      e.preventDefault();
      const at = this.insAt(e.clientX), ins = $("tIns") || lane.parentNode.appendChild(Object.assign(h("div", "ins"), { id: "tIns" }));
      ins.style.left = (this.xs[at] !== undefined ? this.xs[at] : this.xEnd) - 2 + "px";
    });
    lane.addEventListener("dragleave", () => { const i = $("tIns"); if (i) i.remove(); });
    lane.addEventListener("drop", (e) => {
      e.preventDefault();
      const i = $("tIns"); if (i) i.remove();
      const what = e.dataTransfer.getData("text/lb"), at = this.insAt(e.clientX);
      if (what.startsWith("new:")) trkEdit((items) => { items.splice(at, 0, newItem(what.slice(4))); tv.sel = at; });
      else if (what.startsWith("blk:")) {
        const from = +what.slice(4);
        trkEdit((items) => { const [x] = items.splice(from, 1); const to = at > from ? at - 1 : at; items.splice(to, 0, x); tv.sel = to; });
      }
    });
    root.addEventListener("keydown", (e) => {
      if (e.target.closest("input, select") || tv.sel < 0) return;
      if (e.key === "Delete" || e.key === "Backspace") { trkEdit((items) => { items.splice(tv.sel, 1); tv.sel = Math.min(tv.sel, items.length - 1); }); e.preventDefault(); }
      else if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === "d") { trkEdit((items) => { items.splice(tv.sel + 1, 0, { ...items[tv.sel] }); tv.sel++; }); e.preventDefault(); }
      else if (e.altKey && (e.key === "ArrowLeft" || e.key === "ArrowRight")) {
        const d = e.key === "ArrowLeft" ? -1 : 1;
        trkEdit((items) => { const j = tv.sel + d; if (j < 0 || j >= items.length) return false; [items[tv.sel], items[j]] = [items[j], items[tv.sel]]; tv.sel = j; });
        e.preventDefault();
      } else if (e.key === "ArrowLeft" || e.key === "ArrowRight") {
        const t = tracks[tv.t]; if (!t) return;
        tv.sel = clamp(tv.sel + (e.key === "ArrowLeft" ? -1 : 1), 0, t.len - 1); this.draw(); e.preventDefault();
      }
    });
  },
  async refresh(first) {
    if (first) { for (let g = 0; g < 4; g++) await readBank(g); for (let t = 0; t < 8; t++) await loadTrack(t); }
    else if (!tv.wt || Date.now() - lastTurn > 1500) await loadTrack(tv.t);
    this.draw();
  },
  status(was) { if (was.trkOn !== S.trkOn || was.trkPos !== S.trkPos || was.trk !== S.trk) this.draw(); },
  anim() {
    const ph = $("tPh"), t = tracks[tv.t];
    if (!ph || !t) return;
    const on = S.trkOn && S.trk === tv.t && S.total;
    ph.style.display = on ? "" : "none";
    if (on) ph.style.left = this.barX(S.done) + "px";
  },
  insAt(clientX) {
    const lane = $("tLane"), x = clientX - lane.getBoundingClientRect().left;
    const t = tracks[tv.t];
    for (let i = 0; i < (t ? t.len : 0); i++) if (x < this.xs[i] + this.ws[i] / 2) return i;
    return t ? t.len : 0;
  },
  barX(b) {                                  /* a bar's place on the timeline (a gap takes room but no time) */
    const t = tracks[tv.t];
    let x = 0, acc = 0;
    for (let i = 0; t && i < t.len; i++) {
      const n = itemBars(t, i);
      if (n && b < acc + n) return this.xs[i] + (b - acc) / n * this.ws[i];
      acc += n;
    }
    x = this.xEnd;
    return x;
  },
  draw() {
    const t = tracks[tv.t];
    document.querySelectorAll("#tList button").forEach((b, i) => {
      b.setAttribute("aria-pressed", String(i === tv.t));
      const tt = tracks[i];
      b.querySelector("small").innerHTML = (S.trkOn && S.trk === i ? '<span class="pl">▶ </span>' : "") + (tt ? (tt.len ? trackBars(tt) + " bars" : "empty") : "");
    });
    if (!t || !$("tLane")) return;
    $("tTitle").textContent = "TRACK " + (tv.t + 1);
    $("tLen").textContent = `${t.len} items · ${trackBars(t)} bars · a loop ${loopBars} bars, a drop's build ${dropBars}`;
    document.querySelectorAll("#tEnd button").forEach((b, m) => b.setAttribute("aria-pressed", String(m === t.end)));
    const lane = $("tLane"), ruler = $("tRuler");
    lane.innerHTML = ""; ruler.innerHTML = "";
    this.xs = []; this.ws = [];
    let x = 0;
    for (let i = 0; i < t.len; i++) {
      const v = t.it[i], bars = itemBars(t, i), w = Math.max(v === 0xFD ? 30 : 44, bars * tv.ppb);
      this.xs.push(x); this.ws.push(w);
      const b = h("div", "blk");
      b.style.left = x + "px"; b.style.width = (w - 3) + "px";
      b.tabIndex = 0; b.draggable = true;
      if (v === 0xFE) {
        b.classList.add("drop");
        b.innerHTML = `<b>DROP</b><small>build ${bars} bars${t.tb[i] & 1 ? " · STUTTER" : ""}</small><small>gap: ${GAPK[t.tb[i] >> 1 & 3]}${t.tk[i] ? " · K" + t.tk[i] : ""}</small>`;
      } else if (v === 0xFD) {
        b.classList.add("gap");
        b.innerHTML = "<b>GAP</b><small>fill me</small>";
      } else {
        b.style.background = patCol(v - 1);
        const extra = [t.tk[i] ? "K" + t.tk[i] : "", t.tb[i] ? breakName(t.tb[i] - 1) : ""].filter(Boolean).join(" · ");
        b.innerHTML = `<b>P${v}</b><small>×${t.rep[i]} · ${bars} bars${extra ? " · " + esc(extra) : ""}</small><canvas></canvas>`;
      }
      b.classList.toggle("sel", i === tv.sel);
      b.classList.toggle("playing", S.trkOn && S.trk === tv.t && S.trkPos === i);
      b.setAttribute("aria-label", `Item ${i + 1}: ${v === 0xFE ? "DROP" : v === 0xFD ? "GAP" : "P" + v + " ×" + t.rep[i]}`);
      b.onclick = () => { tv.sel = i; this.draw(); b.focus(); };
      b.addEventListener("dragstart", (e) => { e.dataTransfer.setData("text/lb", "blk:" + i); e.dataTransfer.effectAllowed = "move"; b.classList.add("drag"); });
      b.addEventListener("dragend", () => b.classList.remove("drag"));
      lane.appendChild(b);
      const cv = b.querySelector("canvas");
      if (cv) drawPat(cv, patOf(v - 1), { dark: true });
      x += w;
    }
    this.xEnd = x;
    const end = h("div", "endm", `<span class="lab">${t.len ? "END · " + ENDM[t.end] : "Drag a pattern here, or click one on the right"}</span>`);
    end.style.left = x + "px";
    lane.parentNode.querySelectorAll(".endm, .from, .ph").forEach((e) => e.remove());
    lane.parentNode.appendChild(end);
    $("tIn").style.width = Math.max(x + 240, $("tTl").clientWidth) + "px";
    const total = trackBars(t);
    for (let b = 0; b <= total; b += 4) { const s = h("span", "", String(b + 1)); s.style.left = this.barX(b) + "px"; ruler.appendChild(s); }
    if (t.len) { const f = h("div", "from", "▶ START"); f.style.left = (this.xs[t.from] || 0) + 2 + "px"; ruler.appendChild(f); }
    const ph = h("div", "ph"); ph.id = "tPh"; lane.parentNode.appendChild(ph);
    this.anim();
    this.inspector();
    document.querySelectorAll("#tPal button[data-n]").forEach((b) => { const p = patOf(+b.dataset.n); b.style.boxShadow = p && !p.empty ? `inset 0 -3px 0 ${patCol(+b.dataset.n)}` : ""; });
  },
  ctl(name, val, k) {
    return `<div class="ctl"><span class="n">${name}</span><button data-k="${k}" data-d="-1" aria-label="${name} down">−</button>` +
      `<span class="v">${esc(val)}</span><button data-k="${k}" data-d="1" aria-label="${name} up">+</button></div>`;
  },
  inspector() {
    const box = $("tInsp"), t = tracks[tv.t];
    if (!box || !t) return;
    if (tv.sel < 0 || tv.sel >= t.len) {
      box.innerHTML = `<h2>Item</h2><p class="hint" style="margin:0 0 10px">Click a block to set it. The track's DROPs and builds:</p>`;
    } else {
      const i = tv.sel, v = t.it[i];
      let c = "";
      if (v === 0xFE) c = this.ctl("BUILD KICK", t.tk[i] ? "KICK " + t.tk[i] : "SAME", "tk") + this.ctl("STUTTER", t.tb[i] & 1 ? "ON" : "OFF", "st") + this.ctl("GAP KEEPS", GAPK[t.tb[i] >> 1 & 3], "gk");
      else if (v === 0xFD) c = `<p class="hint" style="margin:0">A gap: played past. Drag a pattern or a DROP onto it, or delete it.</p>` + this.ctl("FILL WITH", "P1", "fill");
      else c = this.ctl("PATTERN", "P" + v, "pat") + this.ctl("LOOPS", "×" + t.rep[i], "rep") + this.ctl("KICK", t.tk[i] ? "KICK " + t.tk[i] : "SAME", "tk") +
        this.ctl("BREAK", t.tb[i] ? breakName(t.tb[i] - 1) : "SAME", "tb");
      box.innerHTML = `<h2>Item ${i + 1} · ${v === 0xFE ? "DROP" : v === 0xFD ? "GAP" : "PATTERN"}</h2>${c}
        <div class="row" style="margin:10px 0 12px"><button data-a="from">▶ Start here</button><button data-a="dup">Double</button><button data-a="del">Delete</button></div>`;
    }
    const drop = h("div"); box.appendChild(drop);
    if (!this.dp || !this.dp.el.isConnected || this.dp.el.parentNode !== drop) {
      view.panels = view.panels.filter((p) => p !== this.dp && p !== this.bp);
      this.dp = addPanel(drop, new Panel({ t: "p", pg: PG.TRACK, a: 2 }, "Drop"));
      this.bp = addPanel(drop, new Panel({ t: "p", pg: PG.TRACK, a: 4 }, "Build"));
      if (this.dpKs) this.dp.show(this.dpKs); else this.dp.read();
      if (this.bpKs) this.bp.show(this.bpKs); else this.bp.read();
      this.dp.opt.onShow = (ks) => { this.dpKs = ks; }; this.bp.opt.onShow = (ks) => { this.bpKs = ks; };
    }
    box.querySelectorAll(".ctl button").forEach((b) => { b.onclick = (e) => this.change(b.dataset.k, +b.dataset.d * (e.shiftKey ? 5 : 1)); });
    box.querySelectorAll("button[data-a]").forEach((b) => {
      b.onclick = () => {
        if (b.dataset.a === "from") { t.from = tv.sel; this.draw(); trkSave(); }
        else if (b.dataset.a === "dup") trkEdit((items) => { items.splice(tv.sel + 1, 0, { ...items[tv.sel] }); tv.sel++; });
        else trkEdit((items) => { items.splice(tv.sel, 1); tv.sel = Math.min(tv.sel, items.length - 1); });
      };
    });
  },
  change(k, d) {
    trkEdit((items) => {
      const x = items[tv.sel];
      if (!x) return false;
      if (k === "pat") x.it = clamp(x.it + d, 1, 64);
      else if (k === "rep") x.rep = clamp(x.rep + d, 1, 16);
      else if (k === "tk") x.tk = clamp(x.tk + d, 0, 20);
      else if (k === "tb") x.tb = clamp(x.tb + d, 0, Math.max(0, S.nbrk));
      else if (k === "st") x.tb = (x.tb & ~1) | (d > 0 ? 1 : 0);
      else if (k === "gk") x.tb = (x.tb & 1) | clamp((x.tb >> 1 & 3) + d, 0, 3) << 1;
      else if (k === "fill") { x.it = 1; x.rep = 2; }
    });
  },
});

/* ================================================================== ARP and the black keys */
defView({ id: "arp", title: "ARP · Keys", every: 6000,
  render(root) {
    vh(root, "ARP · Black keys", "The ARP key's effects, and what each of the eleven black keys does: click a key, then turn its function.");
    const c = h("div", "card", "<h2>ARP effects</h2>");
    addPanel(c, new Panel({ t: "p", pg: PG.OVL, a: 0 }, "", { big: true }));
    root.appendChild(c);
    const k = h("div", "card", `<h2>Black keys</h2><div class="bkeys" id="bk"></div><div id="bkP" style="margin-top:12px;max-width:620px"></div>`);
    k.style.marginTop = "12px";
    root.appendChild(k);
    this.key = this.key || 0;
    for (let i = 0; i < 11; i++) {
      const b = h("button", "", `<span>${i + 1}</span><small>…</small>`);
      b.onclick = () => { this.key = i; this.pick(); };
      $("bk").appendChild(b);
    }
    this.pick();
  },
  pick() {
    document.querySelectorAll("#bk button").forEach((b, i) => b.setAttribute("aria-pressed", String(i === this.key)));
    const box = $("bkP");
    view.panels = view.panels.filter((p) => p !== this.kp);
    box.innerHTML = "";
    this.kp = addPanel(box, new Panel({ t: "p", pg: PG.OVL, a: 1, b: this.key }, "Key " + (this.key + 1), { big: true, onTurn: () => setTimeout(() => this.keys(), 300) }));
    this.kp.read();
  },
  async refresh() { await this.keys(); },
  async keys() {
    for (let i = 0; i < 11; i++) {
      try {
        const r = await knobReq({ t: "p", pg: PG.OVL, a: 1, b: i }, 0, 0);
        const b = document.querySelectorAll("#bk button")[i];
        if (b) b.querySelector("small").textContent = r.ks[2].text;
        if (i === 0) this.layout = r.ks[0].text;
      } catch (e) { return; }
    }
  },
});

/* ================================================================== the FM-1 as the VST sees it (4 Dec 2026, FLEXOR: "il
 * faut que tu mettes à jour le studio ... afin de contrôler la machine avec plus de visuel ... le calquer sur la VST le
 * plus possible ... les patterns de break et tout"). The firmware's ED_X 9 MODEL (where it is: its domain, tabs, part,
 * the foot's four cards and their context, the black keys, where its hands are), 10 VIEW (the pages' own views: the
 * black keys, ARP, MOTION, CHAOS, SPLIT, DROP / BUILD, STEP, BRK SEQ), 11 NAMES, 12 INPUT (its buttons, keys and
 * encoders, as the VST's hands on the core). The Studio follows the FM-1 as the VST follows its core: a category its
 * page button, a tab SELECT turned by the difference (LIVE: HOME held), the K1-K4 bar its knobs */
const B = { FX: 0, SEL: 1, ENV: 2, LFO: 3, EDIT: 4, GLO: 5, HOME: 6, SAVE: 7, ARP: 8, SEQ: 9, PLAY: 10, REC: 11, OCTDN: 12, OCTUP: 13 };
const EN = { SELECT: 0, ALGO: 1, PRESET: 2, K1: 3 };
const WKEY = [0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26], BKEY = [1, 3, 5, 8, 10, 13, 15, 17, 20, 22, 25];
const DOMS = [["LIVE", B.HOME], ["SOUNDS", B.EDIT], ["PATTERN", B.SEQ], ["SONG", B.ENV], ["MIX", B.LFO], ["EFFECTS", B.FX], ["ARP", B.ARP], ["SYSTEM", B.GLO]];
const ROLEC = ["#ff5848", "#ffb438", "#50ccec", "#b87cff"];   /* (the slices' roles K S H P, as the VST's) */
const BSQ_COL = [LANEHEX[0], LANEHEX[1], LANEHEX[2], "#6fd37e", "#b87cff"];   /* (BRK SEQ: K S H in the drums' colours, L green, FX violet) */
const BSQ_NAME = ["KICK", "SNARE", "HAT", "LOOP", "FX"];
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
let M = null, hasModel = false, modelAt = 0, NAMES = {};
const nm = (t, i, d = "") => (NAMES[t] && NAMES[t][i]) || d;
async function hand(op, a, b) { if (!out) return; try { await ask(13, [12, op, a, b & 255], 1000); } catch (e) { /* lost */ } }
const hold = (b, d) => hand(1, b, d ? 1 : 0);
const keyHand = (k, d) => hand(2, k, d ? 1 : 0);
async function tap(b) { await hold(b, 1); await sleep(70); await hold(b, 0); soon(); }
async function turnEnc(e, n) { while (n) { const s = clamp(n, -100, 100); await hand(3, e, s); n -= s; } soon(); }
let soonT = 0;
function soon(ms = 110) { clearTimeout(soonT); soonT = setTimeout(() => { pollModel(true); if (view && view.kind) view.readView(); }, ms); }
function readModel(d) {
  const m = { page: d[1], novice: d[2], dom: str(d, 3, 8), label: str(d, 11, 8), part: str(d, 19, 16), tabs: [], on: d[36] === 255 ? -1 : d[36], cards: [] };
  for (let i = 0; i < d[35]; i++) m.tabs.push(str(d, 37 + 10 * i, 10));
  for (let i = 0; i < 4; i++) {
    const o = 197 + 31 * i;
    m.cards.push({ name: str(d, o, 12), text: str(d, o + 12, 16), bar: d[o + 28] === 255 ? null : d[o + 28] / 200, bip: !!d[o + 29], ctx: d[o + 30] });
  }
  let k = 197 + 124;
  m.locks = d[k++];
  m.say = [str(d, k, 16), str(d, k + 16, 16)]; k += 32;
  m.sayId = d[k] | d[k + 1] << 8; k += 2;
  m.fns = [...d.subarray(k, k + 11)]; k += 11;
  m.lit = d[k] | d[k + 1] << 8; k += 2;
  const W = ["seqLane", "seqv", "plRow", "moLane", "chpg", "opage", "bkSel", "tpage", "mpage", "gpage", "einst", "kslot", "recStep", "plBar", "playing"];
  W.forEach((n) => { m[n] = d[k++]; });
  return m;
}
async function loadNames() {
  for (let t = 0; t < 9; t++) {
    try { const r = await ask(13, [11, t], 1200), d = r.data; NAMES[t] = Array.from({ length: d[2] }, (_, i) => str(d, 3 + 16 * i, 16)); } catch (e) { return; }
  }
}
let modelBusy = false;
async function pollModel(force) {
  if (!hasModel || !out || !ready || modelBusy || (!force && (inflight > 1 || flushing))) return;
  modelBusy = true; modelAt = performance.now();
  try { const r = await ask(13, [9, 0], 1200); const was = M; M = readModel(r.data); onModel(was); } catch (e) { /* lost */ }
  modelBusy = false;
}
/* the view the FM-1's page wants, as the VST's Root picks its body */
function viewFor(m) {
  const t = m.on >= 0 ? m.tabs[m.on] || "" : "";
  switch (m.dom) {
    case "LIVE": return t === "PERFORM" ? "live" : /^GEN/.test(t) ? "gen" : /^SPL/.test(t) ? "split" : t === "BRK SEQ" || t === "BSQ" ? "bseq" : /CHAOS|CHS|SHRED/.test(t) ? "chaos" : "live";
    case "SOUNDS": return m.label === "KICK" ? "kick" : m.label === "DRUMS" ? "drums" : "brk";
    case "PATTERN": return t === "STEP" ? "step" : t === "GROOVE" || t === "GRV" ? "groove" : /BAR|LANE|FULL/.test(t) ? "seq" : m.on === 0 ? "pat" : "seq";
    case "SONG": return t === "TRACKS" ? "trk" : /^(DROP|BUILD)/.test(t) && t !== "DROP BANK" ? "drop" : "page";
    case "MIX": return "mix";
    case "EFFECTS": return "fx";
    case "ARP": return t === "ARP" ? "arpfx" : /BLK|BLACK|^REC$/.test(t) ? "bkeys" : /MOTION|M SET/.test(t) ? "motion" : "page";
    case "SYSTEM": return "sys";
  }
  return "live";
}
let followOn = true, navGlow = [0, 0, 0];
function onModel(was) {
  const m = M, now = performance.now();
  if (!was || was.dom !== m.dom) navGlow[0] = now;
  if (!was || was.on !== m.on || was.dom !== m.dom) navGlow[1] = now;
  if (!was || was.part !== m.part) navGlow[2] = now;
  drawNavModel();
  drawKbar();
  drawPadsModel();
  if (m.say[0] && (!was || was.sayId !== m.sayId)) { $("deckTxt").textContent = (m.say[0] + " " + m.say[1]).trim(); clearTimeout(onModel.st); onModel.st = setTimeout(() => { $("deckTxt").textContent = "MASTER · LIVE FROM THE FM-1"; }, 2200); }
  if (followOn && !dragging && !studioX()) {   /* (Studio X: its one page, whatever the FM-1 shows) */
    const id = viewFor(m);
    if (!view || view.id !== id) openView(id, true);
  }
  if (view && view.model) view.model(was);
}
let dragging = false;
/* the categories and the tabs as the FM-1 has them */
function drawNavModel() {
  const m = M, cats = $("cats"), nav = $("nav"), now = performance.now();
  if (!m) return;
  if (cats.dataset.kind !== "fm1") {
    cats.dataset.kind = "fm1"; cats.innerHTML = "";
    DOMS.forEach(([n, b], i) => {
      const e = h("button", "", esc(n));
      e.onclick = () => goDomain(i);
      cats.appendChild(e);
    });
  }
  [...cats.children].forEach((e, i) => {
    const on = DOMS[i][0] === m.dom;
    e.setAttribute("aria-current", String(on));
    e.classList.toggle("glow", on && now - navGlow[0] < 900);
  });
  const sig = m.dom + "|" + m.label + "|" + m.tabs.join(",") + "|" + m.on;
  if (nav.dataset.sig !== sig) {
    nav.dataset.sig = sig; nav.dataset.kind = "fm1"; nav.innerHTML = "";
    if (m.dom === "SOUNDS") {
      ["KICK", "DRUMS", "BREAK"].filter((s) => s !== "DRUMS" || !(CU & 1)).forEach((s) => {
        const e = h("button", "src", s);
        e.setAttribute("aria-current", String(m.label === s));
        e.onclick = () => goSource(s);
        nav.appendChild(e);
      });
      nav.appendChild(h("span", "sep"));
    }
    m.tabs.forEach((t, i) => {
      const e = h("button", "", esc(t));
      e.setAttribute("aria-current", String(i === m.on));
      e.onclick = () => goTab(i);
      e.dataset.i = i;
      nav.appendChild(e);
    });
    nav.appendChild(h("span", "sp"));
    const tool = (txt, title, fn, up) => { const e = h("button", "tool", txt); e.title = title; e.addEventListener("pointerdown", (ev) => { ev.preventDefault(); fn(); }); if (up) { e.addEventListener("pointerup", up); e.addEventListener("pointerleave", up); } nav.appendChild(e); return e; };
    tool("SHIFT", "SEL held while pressed: the SEL + K1-K4 functions on the bar below", () => { shiftDn = true; hold(B.SEL, 1); }, () => { if (shiftDn) { shiftDn = false; hold(B.SEL, 0); soon(); } });
    tool("‹", "ALGORITHM back: the part before", () => turnEnc(EN.ALGO, -1));
    tool("PART", "", () => {}).classList.add("lab");
    tool("›", "ALGORITHM on: the next part", () => turnEnc(EN.ALGO, 1));
    tool("‹", "PRESETS back", () => turnEnc(EN.PRESET, -1));
    tool("PRESET", "", () => {}).classList.add("lab");
    tool("›", "PRESETS on", () => turnEnc(EN.PRESET, 1));
    tool("SAVE", "The FM-1's SAVE", () => tap(B.SAVE));
  }
  nav.querySelectorAll("button[data-i]").forEach((e) => e.classList.toggle("glow", +e.dataset.i === m.on && now - navGlow[1] < 900));
  const path = [m.dom];
  if (m.label && m.label !== m.dom) path.push(m.label);
  if (m.on >= 0 && m.tabs[m.on]) path.push(m.tabs[m.on]);
  if (m.part) path.push(m.part);
  const cr = $("crumb");
  cr.textContent = path.join(" / ");
  cr.classList.toggle("glow", now - navGlow[2] < 900);
}
let shiftDn = false;
async function goDomain(i) {
  if (!M) return;
  if (M.dom === DOMS[i][0] && DOMS[i][0] === "LIVE") {   /* (18 Dec 2026: HOME held, its other page, as on the FM-1) */
    await hold(B.HOME, 1); await sleep(550); await hold(B.HOME, 0); soon();
  } else if (M.dom !== DOMS[i][0] || !/PATTERN|SOUNDS/.test(DOMS[i][0]))
    await tap(DOMS[i][1]);                   /* (on its domain already, the button again: its other page, as on the
                                               * FM-1 (EXPERT); SEQ one page: nothing; FX, BEGINNER: HOME) */
}
async function goSource(s) {
  if (!M) return;
  if (M.dom !== "SOUNDS") { await tap(B.EDIT); await sleep(150); await pollModel(true); }
  for (let n = 0; n < 4 && M && M.label !== s; n++) {      /* (SEL + EDIT: KICK > DRUMS > BREAK, as the VST does) */
    await hold(B.SEL, 1); await sleep(40); await tap(B.EDIT); await sleep(40); await hold(B.SEL, 0);
    await sleep(160); await pollModel(true);
  }
}
async function goTab(i) {
  if (!M || M.on < 0 || i === M.on) return;
  const d = i - M.on;
  if (M.dom === "LIVE") {                    /* (HOME's SELECT is the tempo: HOME held + SELECT its tabs) */
    await hold(B.HOME, 1); await sleep(40); await turnEnc(EN.SELECT, d); await sleep(80); await hold(B.HOME, 0);
  } else await turnEnc(EN.SELECT, d);
  soon(60);
}
/* the K1-K4 bar, the FM-1's foot as it draws it: a key held (white), SEL (amber), REC (red) framed (dragged; the wheel scrolls) */
const CTXN = ["", "KEY", "SEL", "REC"];
function buildKbar() {
  const k = $("kbar");
  k.innerHTML = `<div class="ksay"><span class="kbt">K1-K4</span><b id="kbSay"></b><span id="kbLocks"></span></div>`;
  for (let i = 0; i < 4; i++) {
    const c = h("div", "kc", `<div class="kb"><span class="kk">K${i + 1}</span><span class="kn2"></span></div><div class="kv"></div><div class="kf"><i></i><em></em></div>`);
    c.tabIndex = 0; c.setAttribute("role", "slider"); c.setAttribute("aria-label", "K" + (i + 1));
    let x0 = 0, y0 = null, acc = 0;
    c.addEventListener("pointerdown", (e) => { y0 = e.clientY; x0 = e.clientX; acc = 0; c.setPointerCapture(e.pointerId); dragging = true; });
    c.addEventListener("pointermove", (e) => {
      if (y0 === null) return;
      acc += ((e.clientX - x0) + (y0 - e.clientY)) / (e.shiftKey ? 16 : 6); x0 = e.clientX; y0 = e.clientY;
      const n = Math.trunc(acc); if (n) { acc -= n; kTurn(i, n); }
    });
    const up = () => { y0 = null; dragging = false; };
    c.addEventListener("pointerup", up); c.addEventListener("pointercancel", up);
    c.addEventListener("keydown", (e) => {
      const s = e.shiftKey ? 5 : 1;
      if (e.key === "ArrowUp" || e.key === "ArrowRight") kTurn(i, s); else if (e.key === "ArrowDown" || e.key === "ArrowLeft") kTurn(i, -s); else return;
      e.preventDefault(); e.stopPropagation();
    });
    k.appendChild(c);
  }
}
const kLit = [0, 0, 0, 0];
let kq = [0, 0, 0, 0], kBusy = false;
async function kTurn(i, n) {
  kq[i] += n; kLit[i] = performance.now(); lastTurn = Date.now();
  if (kBusy) return;
  kBusy = true;
  for (;;) {
    const j = kq.findIndex((v) => v);
    if (j < 0) break;
    const d = clamp(kq[j], -40, 40); kq[j] -= d;
    await hand(3, EN.K1 + j, d);
    await sleep(25);
    await pollModel(true);
  }
  kBusy = false;
}
function drawKbar() {
  const m = M, k = $("kbar");
  if (!m || !k) return;
  if (!k.children.length) buildKbar();
  k.classList.remove("hidden");
  $("kbSay").textContent = m.say[0] ? (m.say[0] + " " + m.say[1]).trim() : (m.part || (m.on >= 0 ? m.tabs[m.on] : m.dom));
  const L = [];
  if (m.locks & 1) L.push("SEL LOCKED"); else if (m.locks & 16) L.push("SEL");
  if (m.locks & 4) L.push("REC LOCKED"); else if (m.locks & 2) L.push("REC");
  $("kbLocks").textContent = L.join(" · ");
  $("kbLocks").className = m.locks & 6 ? "rec" : m.locks & 17 ? "sel" : "";
  const now = performance.now();
  [...k.querySelectorAll(".kc")].forEach((c, i) => {
    const d = m.cards[i];
    c.querySelector(".kn2").textContent = d.name || "—";
    c.querySelector(".kv").textContent = d.text;
    c.dataset.ctx = CTXN[d.ctx] || "";
    c.classList.toggle("empty", !d.name);
    c.classList.toggle("lit", now - kLit[i] < 700);
    const f = c.querySelector(".kf");
    f.classList.toggle("hidden", d.bar === null);
    if (d.bar !== null) {
      const v = clamp(d.bar, 0, 1), i0 = d.bip ? Math.min(v, 0.5) : 0, w = d.bip ? Math.abs(v - 0.5) : v;
      f.querySelector("i").style.left = i0 * 100 + "%"; f.querySelector("i").style.width = w * 100 + "%";
      f.querySelector("em").style.left = v * 100 + "%";
    }
    c.setAttribute("aria-label", `K${i + 1} ${d.name}`); c.setAttribute("aria-valuetext", d.text);
  });
}
/* the pads, as the VST's: the eleven black keys (the layout's functions, lit as on the FM-1) and REC, the sixteen white
 * keys; held while pressed (Shift + click: held until clicked again, its knobs on the K1-K4 bar) */
const padHeld = new Set();
function buildPadsModel() {
  const p = $("pads");
  if (p.dataset.kind === "fm1") return;
  p.dataset.kind = "fm1";
  p.innerHTML = `<div class="prow"><span class="lab" title="Shift + click: held until clicked again (its knobs on K1-K4)">PADS</span><span id="bkPads"></span><span class="pgap"></span><span id="wkPads"></span><span id="hitPads" class="hidden"></span></div>`;   /* (5 Dec 2026: one row,
                                             * as the VST's strip: the black keys and REC, then the sixteen white keys) */
  const mk = (box, label, key, cls) => {
    const b = h("button", cls, label);
    const dn = (e) => {
      e.preventDefault();
      if (e.shiftKey) { if (padHeld.has(key)) { padHeld.delete(key); b.classList.remove("held"); padOut(key, 0); } else { padHeld.add(key); b.classList.add("held"); padOut(key, 1); } return; }
      if (padHeld.has(key)) return;
      b.classList.add("down"); padOut(key, 1);
      const up = () => { b.classList.remove("down"); padOut(key, 0); window.removeEventListener("pointerup", up); };
      window.addEventListener("pointerup", up);
    };
    b.addEventListener("pointerdown", dn);
    box.appendChild(b);
    return b;
  };
  for (let j = 0; j < 11; j++) mk($("bkPads"), String(j + 1), "k" + BKEY[j], "bk").dataset.j = j;
  mk($("bkPads"), "REC", "b" + B.REC, "bk rec").dataset.j = 11;
  for (let i = 0; i < 16; i++) mk($("wkPads"), String(i + 1), "k" + WKEY[i], "wk");
  ["Kick", "Snare", "Hat", "Clap"].forEach((n, d) => { const b = h("button", "hit", n); b.dataset.d = d; b.onclick = () => act(2, d); $("hitPads").appendChild(b); });
}
function padOut(key, d) { if (key[0] === "k") keyHand(+key.slice(1), d); else hold(+key.slice(1), d); soon(160); }
function drawPadsModel() {
  if (!M) return;
  buildPadsModel();
  document.querySelectorAll("#bkPads .bk").forEach((b) => {
    const j = +b.dataset.j;
    if (j < 11) { b.textContent = nm(0, M.fns[j], String(j + 1)); b.title = `Black key ${j + 1}: ${nm(1, M.fns[j])}`; }
    else b.title = M.locks & 8 ? "REC: a second SEL (REC MODE BLACK KEYS)" : "REC";
    b.classList.toggle("on", !!(M.lit >> j & 1));
  });
}
/* ---------------------------------------------------------------- the views' reads (ED_X 10) */
async function viewReq(kind, op = 0, a = 0, b = 0, c = 0) {
  const r = await ask(13, [10, kind, op, a & 255, b & 255, c & 255], 1500);
  return r.data;
}
function kindView(o) {                       /* a view of the FM-1's own (kind), read now and then and after each move */
  return Object.assign({ every: 2500, kind: o.kind, rate: o.rate || 300, d: null,
    async readView(op = 0, a = 0, b = 0, c = 0) {
      if (!out) return;
      try { this.d = await viewReq(this.kind, op, a, b, c); this.vat = performance.now(); if (view === this) this.draw(); } catch (e) { /* lost */ }
      if (op) pollModel(true);
    },
    async refresh() { await this.readView(); },
    tick() { if (performance.now() - (this.vat || 0) > this.rate && !busyNow() && !inflight) this.readView(); },
    edit(op, a = 0, b = 0, c = 0) { lastTurn = Date.now() - 500; return this.readView(op, a, b, c); },
  }, o);
}
const roleOf = (r) => ["K", "S", "H", "P"].filter((_, i) => r >> i & 1).join("") || "·";
const roleCol = (r) => { for (let i = 0; i < 4; i++) if (r >> i & 1) return ROLEC[i]; return "#4a4842"; };
function stepper(name, val, fn, cls = "") {
  const e = h("div", "stp " + cls, `<span class="n">${esc(name)}</span><button aria-label="${esc(name)} down">‹</button><span class="v">${esc(val)}</span><button aria-label="${esc(name)} up">›</button>`);
  const [a, b] = e.querySelectorAll("button");
  a.onclick = (ev) => fn(ev.shiftKey ? -5 : -1); b.onclick = (ev) => fn(ev.shiftKey ? 5 : 1);
  return e;
}
function hintFm1(root, t) { root.appendChild(h("p", "hint fm1h", t)); }

/* ---------------------------------------------------------------- LIVE › BRK SEQ: the break's sequencer, every step */
defView(kindView({ id: "bseq", title: "BRK SEQ", kind: 8, rate: 250,
  render(root) {
    vh(root, "BRK SEQ", "The break's own sequencer: its kick, snare and hat slices, the loop and the FX row. Click a step; a lane's name: the FM-1's row (ALGORITHM); K1 its LENGTH. The row framed white is where the FM-1's keys and knobs are.", (r) => {
      r.innerHTML = `<button id="bqPrev" aria-label="Pattern before">‹</button><span class="pname" id="bqName">—</span><button id="bqNext" aria-label="Next pattern">›</button><button id="bqOn" class="go">ON</button>`;
    });
    $("bqPrev").onclick = () => this.edit(2, 0, 0, -1); $("bqNext").onclick = () => this.edit(2, 0, 0, 1); $("bqOn").onclick = () => this.edit(5);
    root.appendChild(h("div", "bq", `<div class="bqgrid" id="bqGrid"></div>`));
    root.appendChild(h("div", "bqfoot", `<div class="card"><h2>FX row: the effect the keys put</h2><div class="fxpal" id="bqFx"></div></div><div class="card"><h2>MIX</h2><div class="bqmix" id="bqMix"></div></div>`));
    $("bqGrid").addEventListener("click", (e) => {
      const c = e.target.closest("[data-l]");
      if (!c) return;
      if (c.dataset.s !== undefined) this.edit(1, +c.dataset.l, +c.dataset.s);
      else this.edit(7, +c.dataset.l * 4 + (+c.dataset.b || 0));
    });
  },
  parse() {
    const d = this.d; if (!d || d[1] !== 8) return null;
    const q = { off: d[2], cur: d[3], row: d[4], name: str(d, 5, 12), fxsel: d[17], fxn: d[18], n: [], head: [], st: [[], [], [], [], []], mark: [], mix: [] };
    let k = 19;
    for (let l = 0; l < 5; l++) { q.n.push(d[k]); q.head.push(d[k + 1] === 255 ? -1 : d[k + 1]); k += 2; }
    for (let l = 0; l < 4; l++) { for (let s = 0; s < 64; s++) q.st[l].push(d[k + (s >> 3)] >> (s & 7) & 1); k += 8; }
    for (let s = 0; s < 64; s++) { q.st[4].push(d[k + s]); q.mark.push(d[k + 64 + s] ? String.fromCharCode(d[k + 64 + s]) : ""); }
    k += 128;
    for (let i = 0; i < 4; i++) { q.mix.push([str(d, k, 8), str(d, k + 8, 12)]); k += 20; }
    q.bar = d[k];
    return q;
  },
  draw() {
    const q = this.parse(), g = $("bqGrid");
    if (!q || !g) return;
    $("bqName").textContent = q.name; $("bqOn").textContent = q.off ? "OFF" : "ON"; $("bqOn").classList.toggle("off", !!q.off);
    let html = "";
    for (let l = 0; l < 5; l++) {
      const n = q.n[l], bars = n > 16 ? n / 16 : 1, per = n > 16 ? 16 : n;
      html += `<div class="lane" style="--lc:${BSQ_COL[l]}">`;
      for (let b = 0; b < bars; b++) {
        const r = l * 4 + b, fm = q.row === r;
        html += `<div class="brow${fm ? " fm1" : ""}">`;
        html += b ? `<div class="lname sub" data-l="${l}" data-b="${b}">BAR ${b + 1}</div>` : `<div class="lname" data-l="${l}" data-b="0" title="The FM-1's row: click. Its LENGTH: K1"><b>${BSQ_NAME[l]}</b><small>${n} STEPS</small></div>`;
        html += `<div class="steps" style="grid-template-columns:repeat(${per},1fr)">`;
        for (let i = 0; i < per; i++) {
          const s = b * 16 + i, v = q.st[l][s], on = l === 4 ? v !== 0 : !!v;
          const cls = "bs" + (on ? " on" : "") + (i % 4 === 0 ? " q" : "") + (q.head[l] === s ? " now" : "");
          html += `<div class="${cls}" data-l="${l}" data-s="${s}" title="${BSQ_NAME[l]} step ${s + 1}">${l === 4 && on ? esc(q.mark[s]) : ""}</div>`;
        }
        html += "</div></div>";
      }
      html += "</div>";
    }
    if (q.row >= 20) html += `<div class="brow fm1 mixrow"><div class="lname"><b>MIX</b></div><div class="lab">THE FM-1 IS ON MIX: K1 VARY · K2 GAPS · K3 PICK · K4 CLEAR / COPY</div></div>`;
    g.innerHTML = html;
    const fx = $("bqFx");
    if (fx.dataset.n !== String(q.fxn)) {
      fx.dataset.n = String(q.fxn); fx.innerHTML = "";
      for (let i = 0; i < q.fxn; i++) { const b = h("button", "", esc(nm(4, i, "FX " + (i + 1)))); b.onclick = () => this.edit(3, i); fx.appendChild(b); }
    }
    [...fx.children].forEach((b, i) => b.setAttribute("aria-pressed", String(i === q.fxsel)));
    const mx = $("bqMix"); mx.innerHTML = "";
    q.mix.forEach(([n, v], i) => {
      if (i === 3) { mx.appendChild(h("div", "stp", `<span class="n">NEXT</span><span class="v">${esc(v || "—")}</span>`)); return; }
      mx.appendChild(stepper(n, v, (d) => this.edit(4, 20, i, d)));
    });
  },
}));

/* ---------------------------------------------------------------- the black keys: three layers, the grid by family */
defView(kindView({ id: "bkeys", title: "Black keys", kind: 1, rate: 500,
  render(root) {
    vh(root, "Black keys", "Each black key's function, on its three layers: alone, with SEL, with REC. Click a key, then a function in the grid: it goes on that key of the layer shown.", (r) => {
      r.innerHTML = `<button id="bkPrev">‹</button><span class="pname" id="bkLay">—</span><button id="bkNext">›</button>`;
    });
    $("bkPrev").onclick = () => this.edit(3, 0, 0, -1); $("bkNext").onclick = () => this.edit(3, 0, 0, 1);
    root.appendChild(h("div", "card", `<header><h2 id="bkLayer">Layer</h2></header><div class="bkrow" id="bkKeys"></div>`));
    root.appendChild(h("div", "card bkg", `<header><h2>Functions</h2><div class="r"><span class="lab" id="bkWhat"></span></div></header><div class="bkgrid" id="bkGrid"></div>`));
    $("bkKeys").addEventListener("click", (e) => { const b = e.target.closest("[data-k]"); if (b) this.edit(1, +b.dataset.k); });
    $("bkGrid").addEventListener("click", (e) => {
      const b = e.target.closest("[data-f]"); if (!b || !this.q) return;
      this.edit(2, this.q.sel, this.q.layer, +b.dataset.f);
    });
  },
  parse() {
    const d = this.d; if (!d || d[1] !== 1) return null;
    const q = { layer: d[2], sel: d[3], preset: d[4], recmode: d[5], nf: d[6], fn: [[], [], []], grid: [], arp: [] };
    for (let l = 0; l < 3; l++) for (let j = 0; j < 13; j++) q.fn[l].push(d[7 + 13 * l + j]);
    q.lit = d[46] | d[47] << 8;
    for (let c = 0; c < 50; c++) q.grid.push(d[48 + c]);
    for (let j = 0; j < 11; j++) q.arp.push(d[98 + j]);
    return q;
  },
  draw() {
    const q = this.q = this.parse();
    if (!q) return;
    const LAY = ["BLACK KEYS", "SEL + A KEY", "REC + A KEY"];
    $("bkLay").textContent = nm(7, q.preset, "LAYOUT");
    $("bkLayer").textContent = LAY[q.layer] + (q.layer === 2 && !q.recmode ? " (REC MODE CLASSIC: not played)" : "");
    const nk = q.layer ? 13 : 11, fns = q.fn[q.layer];
    let html = "";
    for (let j = 0; j < nk; j++) {
      const f = fns[j], lab = j >= 11 ? (j === 11 ? "OCT-" : "OCT+") : String(j + 1);
      const name = f === 255 ? (q.layer ? "OWN" : "—") : nm(0, f, "?");
      const long = f === 255 ? (q.layer ? "its own function" : "") : nm(1, f) + (f === 11 && j < 11 ? " · " + nm(2, q.arp[j]) : "");
      html += `<button data-k="${j}" class="${j === q.sel ? "sel" : ""}${!q.layer && q.lit >> j & 1 ? " on" : ""}" title="${esc(long)}"><small>${lab}</small><b>${esc(name)}</b></button>`;
    }
    $("bkKeys").innerHTML = html;
    const cur = fns[q.sel], used = new Set(fns.filter((f, j) => j !== q.sel && f !== 255));
    $("bkWhat").textContent = `KEY ${q.sel >= 11 ? (q.sel === 11 ? "OCT-" : "OCT+") : q.sel + 1}: ${cur === 255 ? (q.layer ? "ITS OWN" : "—") : nm(1, cur)}`;
    const FAMC = ["#ffb438", "#b87cff", "#ff5848", "#ff6eaa", "#50ccec"];
    let gh = "";
    for (let r = 0; r < 5; r++) {
      gh += `<div class="fam" style="--fc:${FAMC[r]}">${esc(nm(6, r, ""))}</div>`;
      for (let c = 0; c < 10; c++) {
        const g = q.grid[r * 10 + c];
        if (g === 255) { gh += "<span></span>"; continue; }
        if (g === 254 && !q.layer) { gh += "<span></span>"; continue; }
        const f = g === 254 ? -2 : g, on = g === 254 ? cur === 255 : cur === g;
        gh += `<button data-f="${f}" style="--fc:${FAMC[r]}" class="${on ? "cur" : ""}${used.has(g) ? " used" : ""}" title="${esc(g === 254 ? "The key's own function" : nm(1, g))}">${esc(g === 254 ? "OWN" : nm(0, g))}</button>`;
      }
    }
    $("bkGrid").innerHTML = gh;
  },
}));

/* ---------------------------------------------------------------- ARP: the sixteen effects as pads */
defView(kindView({ id: "arpfx", title: "ARP", kind: 2, rate: 220,
  render(root) {
    vh(root, "ARP", "The sixteen ARP effects: hold a pad to play it (the FM-1's white key on this page), its amount and where it goes under it. The one framed white is the last touched: its settings on K1-K4.");
    root.appendChild(h("div", "arpgrid", ""));
    const g = root.lastChild;
    for (let i = 0; i < 16; i++) {
      const b = h("button", "ap", `<b></b><span class="am"><i></i></span><small></small>`);
      b.dataset.i = i;
      b.addEventListener("pointerdown", (e) => {
        e.preventDefault(); b.classList.add("down"); keyHand(WKEY[i], 1); soon(80);
        const up = () => { b.classList.remove("down"); keyHand(WKEY[i], 0); soon(80); window.removeEventListener("pointerup", up); };
        window.addEventListener("pointerup", up);
      });
      g.appendChild(b);
    }
  },
  draw() {
    const d = this.d; if (!d || d[1] !== 2) return;
    const on = d[2] | d[3] << 8, lat = d[4] | d[5] << 8, last = d[6], latchmode = d[7];
    const RT = ["THRU", "BREAK", "KICK", "THRU"];
    document.querySelectorAll(".arpgrid .ap").forEach((b, i) => {
      b.querySelector("b").textContent = nm(2, i, "FX " + (i + 1));
      b.querySelector(".am i").style.width = clamp(d[8 + i], 0, 100) + "%";
      b.querySelector("small").textContent = `${d[8 + i]}% · ${RT[d[24 + i]] || d[24 + i]}${lat >> i & 1 ? " · LATCHED" : ""}`;
      b.classList.toggle("on", !!(on >> i & 1));
      b.classList.toggle("last", i === last);
    });
    this.lm = latchmode;
  },
}));

/* ---------------------------------------------------------------- MOTION: the motion playing's four lanes */
defView(kindView({ id: "motion", title: "Motion", kind: 3, rate: 300,
  render(root) {
    vh(root, "Motion", "The pattern's motion: its four lanes, each a knob function's moves over the steps. REC, then SEL + K1-K4 on the FM-1 (or the K1-K4 bar with SHIFT) while it plays: written step by step.", (r) => {
      r.innerHTML = `<button id="moPrev">‹</button><span class="pname" id="moKind">—</span><button id="moNext">›</button><button id="moRec" class="rec">REC</button>`;
    });
    $("moPrev").onclick = () => this.edit(1, 0, 0, -1); $("moNext").onclick = () => this.edit(1, 0, 0, 1);
    $("moRec").onclick = () => this.edit(1, 1, 0, this.q && this.q.rec ? -1 : 1);
    root.appendChild(h("div", "molanes", ""));
  },
  draw() {
    const d = this.d; if (!d || d[1] !== 3) return;
    const q = this.q = { kind: d[2], cur: d[3], rec: d[4], pos: (d[5] | d[6] << 8) << 16 >> 16, len: d[7] | d[8] << 8, off: d[9], lane: d[10], name: str(d, 11, 8) };
    $("moKind").textContent = q.name + (q.cur ? ` · M${q.cur}` : "") + (q.off ? " · MOT OFF" : "");
    $("moRec").classList.toggle("on", !!q.rec);
    const box = document.querySelector(".molanes");
    if (!box) return;
    if (!box.children.length) for (let l = 0; l < 4; l++) box.appendChild(h("div", "molane", `<div class="mn"><b>K${l + 1}</b><span></span></div><canvas></canvas>`));
    [...box.children].forEach((e, l) => {
      const fn = str(d, 19 + 12 * l, 12);
      e.querySelector(".mn span").textContent = fn || "—";
      e.classList.toggle("fm1", q.lane === l || q.lane === 4);
      const cv = e.querySelector("canvas"), dpr = window.devicePixelRatio || 1, W = Math.round(cv.clientWidth * dpr), H = Math.round(cv.clientHeight * dpr);
      if (!W) return;
      if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; }
      const g = cv.getContext("2d");
      g.fillStyle = "#0b0b0a"; g.fillRect(0, 0, W, H);
      for (let s = 0; s < 64; s++) {
        const v = d[67 + 64 * l + s], x = s * W / 64;
        if (s % 16 === 0) { g.fillStyle = "#2c2b29"; g.fillRect(x, 0, dpr, H); }
        if (v === 255 || !fn) continue;
        const hh = v / 254 * (H - 4 * dpr);
        g.fillStyle = LANEHEX[l]; g.fillRect(x + dpr, H - hh, W / 64 - 2 * dpr, hh);
      }
      if (q.pos >= 0) { const x = (q.pos % 64) * W / 64; g.fillStyle = "#fff"; g.fillRect(x, 0, 2 * dpr, H); }
    });
  },
}));

/* ---------------------------------------------------------------- CHAOS, CHAOS+, SHRED: the loop as written, as heard */
defView(kindView({ id: "chaos", title: "Chaos", kind: 4, rate: 300,
  render(root) {
    vh(root, "Chaos", "The loop's 32 steps as the pattern writes them, then as CHAOS plays them this time round: another slice of the same role, reversed (◀), ratcheted (×). The slices' roles from the Slice Map: K S H P.");
    root.appendChild(h("div", "card", `<header><h2 id="chT">CHAOS</h2><div class="r"><span class="lab" id="chOn"></span></div></header>
      <div class="chrow"><span class="lab">WRITTEN</span><div class="chsteps" id="chPlain"></div></div>
      <div class="chrow"><span class="lab">HEARD</span><div class="chsteps" id="chHeard"></div></div>
      <div class="chrow"><span class="lab">SLICES</span><div class="chroles" id="chRoles"></div></div>`));
    root.appendChild(h("div", "card", `<h2>Its four knobs</h2><div class="chk" id="chK"></div>`));
  },
  draw() {
    const d = this.d; if (!d || d[1] !== 4) return;
    const page = d[2], on = d[3], ns = d[4], step = d[5], P = ["CHAOS", "CHAOS+", "SHRED"];
    const roles = [...d.subarray(186, 186 + ns)];
    $("chT").textContent = P[page] || "CHAOS"; $("chOn").textContent = on ? "ON" : "OFF"; $("chOn").className = "lab " + (on ? "onl" : "");
    const cell = (sl, i, extra) => `<div class="cs${i === step ? " now" : ""}${i % 4 === 0 ? " q" : ""}" style="--rc:${sl === 255 ? "transparent" : roleCol(roles[sl] || 0)}">${sl === 255 ? "" : sl + 1}${extra || ""}</div>`;
    let a = "", b = "";
    const rv = d[70] | d[71] << 8 | d[72] << 16 | d[73] << 24;
    for (let i = 0; i < 32; i++) {
      a += cell(d[6 + i], i);
      const ch = d[38 + i] !== d[6 + i] || (rv >>> i & 1) || d[74 + i] > 1;
      b += cell(d[38 + i], i, `${rv >>> i & 1 ? "<em>◀</em>" : ""}${d[74 + i] > 1 ? "<em>×" + d[74 + i] + "</em>" : ""}`).replace('class="cs', `class="cs${ch ? " ch" : ""}`);
    }
    $("chPlain").innerHTML = a; $("chHeard").innerHTML = b;
    $("chRoles").innerHTML = roles.map((r, i) => `<span style="--rc:${roleCol(r)}"><b>${i + 1}</b>${roleOf(r)}</span>`).join("");
    const kk = $("chK"); kk.innerHTML = "";
    for (let i = 0; i < 4; i++) {
      const n = str(d, 106 + 20 * i, 8), v = str(d, 114 + 20 * i, 12);
      if (!n) continue;
      kk.appendChild(stepper(n, v, (x) => this.edit(1, i, page, x)));
    }
  },
}));

/* ---------------------------------------------------------------- SPLIT: A's bar, then B's */
defView(kindView({ id: "split", title: "Split", kind: 5, rate: 400,
  render(root) {
    vh(root, "Split", "The loop as two bars: a bar of this break (A), then a bar of another (B). Each break keeps its own split.");
    root.appendChild(h("div", "spl", `<div class="card spa"><header><h2>A · THIS BREAK</h2></header><div class="big" id="spA">—</div><div id="spAb"></div></div>
      <div class="card spb"><header><h2>B · THE OTHER</h2></header><div class="big" id="spB">—</div><div id="spBb"></div></div>
      <div class="card"><header><h2>SPLIT</h2></header><button class="go" id="spOn">ON</button><div class="sploop" id="spLoop"><span>A</span><span>B</span><i></i></div></div>`));
    $("spOn").onclick = () => this.edit(1, 0, 0, this.on ? -1 : 1);
  },
  draw() {
    const d = this.d; if (!d || d[1] !== 5) return;
    const ok = d[2], on = this.on = d[3];
    $("spA").textContent = str(d, 6, 12); $("spB").textContent = str(d, 18, 12);
    $("spOn").textContent = !ok ? "NOT ON THIS BREAK" : on ? "ON" : "OFF"; $("spOn").classList.toggle("off", !on);
    const bars = (el, which, v, knob) => { el.innerHTML = ""; el.appendChild(h("span", "lab", "BAR ")); for (let b = 0; b < 2; b++) { const e = h("button", "", String(b + 1)); e.setAttribute("aria-pressed", String(v === b)); e.onclick = () => { if (v !== b) this.edit(1, knob, 0, b - v); }; el.appendChild(e); } };
    bars($("spAb"), "A", d[4], 2); bars($("spBb"), "B", d[5], 3);
    if (!$("spBb").querySelector(".bn")) {
      const p = h("button", "bn", "‹"), n = h("button", "bn", "›");
      p.onclick = () => this.edit(1, 1, 0, -1); n.onclick = () => this.edit(1, 1, 0, 1);
      $("spBb").prepend(p, n);
    }
  },
  anim() {
    const i = document.querySelector("#spLoop i"); if (!i) return;
    const p = stepPos(); i.style.display = p < 0 ? "none" : ""; if (p >= 0) i.style.left = (p / 32 * 100) + "%";
  },
}));

/* ---------------------------------------------------------------- SONG › DROP, BUILD, BUILD BRK side by side */
defView(kindView({ id: "drop", title: "Drop", kind: 6, rate: 350,
  render(root) {
    vh(root, "Drop · Build", "The drop and its build, side by side: what the build does, what comes after the drop. DROP launches it (SEL + ENV on the FM-1). The column framed is the FM-1's tab.", (r) => {
      r.innerHTML = `<button class="go" id="drGo">DROP</button>`;
    });
    $("drGo").onclick = () => this.edit(2);
    root.appendChild(h("div", "drcols", ""));
    root.appendChild(h("div", "card drstate", `<header><h2>The build</h2><div class="r"><span class="lab" id="drSt"></span></div></header><div class="prog"><i id="drProg"></i></div><p class="hint" id="drMore"></p>`));
  },
  draw() {
    const d = this.d; if (!d || d[1] !== 6) return;
    const box = document.querySelector(".drcols"), T = ["DROP", "BUILD", "BUILD BRK"], TP = [2, 4, 6];
    box.innerHTML = "";
    for (let p = 0; p < 3; p++) {
      const c = h("div", "card" + (M && M.dom === "SONG" && M.tpage === TP[p] ? " fm1" : ""), `<h2>${T[p]}</h2>`);
      for (let k = 0; k < 4; k++) {
        const o = 2 + 96 * p + 24 * k, n = str(d, o, 12), v = str(d, o + 12, 12);
        if (n) c.appendChild(stepper(n, v, (x) => this.edit(1, p, k, x)));
      }
      box.appendChild(c);
    }
    const st = d[310], ST = ["READY", "WAITING FOR THE LOOP'S END", "BUILDING"];
    $("drSt").textContent = ST[st] + (d[312] ? "" : " · STOPPED");
    $("drProg").style.width = (st === 2 ? d[311] / 2 : 0) + "%";
    $("drMore").textContent = `CRASH ${str(d, 290, 8)} · BUILD KICK ${str(d, 298, 12)}`;
  },
}));

/* ---------------------------------------------------------------- PATTERN › STEP: the break step by step, dragged */
defView(kindView({ id: "step", title: "Step", kind: 7, rate: 300,
  render(root) {
    vh(root, "Step", "The break written step by step, stopped: click a step (the next written), then a slice, REST or LOOP. Or drag a slice onto a step; a step onto another copies it. ROLL: the step's own roll.", (r) => {
      r.innerHTML = `<span class="lab">ROLL</span><button id="stRp">‹</button><span class="pname" id="stRoll">—</span><button id="stRn">›</button>`;
    });
    $("stRp").onclick = () => this.edit(3, 0, 0, -1); $("stRn").onclick = () => this.edit(3, 0, 0, 1);
    root.appendChild(h("div", "card", `<header><h2>Steps</h2><div class="r"><span class="lab" id="stNote"></span></div></header><div class="ststeps" id="stSteps"></div>`));
    root.appendChild(h("div", "card", `<header><h2>Slices</h2><div class="r"><span class="lab">click: written at the step framed · drag: onto any step</span></div></header><div class="stpal" id="stPal"></div>`));
    const write = (to, code) => { this.edit(2, to, code); };
    let drag = null;
    const start = (e, code, from) => { drag = { code, from, x: e.clientX, y: e.clientY, moved: false }; };
    window.addEventListener("pointermove", (e) => { if (drag && Math.hypot(e.clientX - drag.x, e.clientY - drag.y) > 6) { drag.moved = true; document.body.classList.add("dragging"); } });
    window.addEventListener("pointerup", (e) => {
      if (!drag) return;
      const dd = drag; drag = null; document.body.classList.remove("dragging");
      const t = document.elementFromPoint(e.clientX, e.clientY), cell = t && t.closest("#stSteps [data-s]");
      if (dd.moved && cell) write(+cell.dataset.s, dd.code);
      else if (!dd.moved && dd.from < 0 && this.q) write(this.q.cur, dd.code);
      else if (!dd.moved && dd.from >= 0) this.edit(1, dd.from);
    });
    $("stSteps").addEventListener("pointerdown", (e) => { const c = e.target.closest("[data-s]"); if (c && this.q) { e.preventDefault(); start(e, this.q.v[+c.dataset.s], +c.dataset.s); } });
    $("stPal").addEventListener("pointerdown", (e) => { const c = e.target.closest("[data-c]"); if (c) { e.preventDefault(); start(e, +c.dataset.c, -1); } });
  },
  draw() {
    const d = this.d; if (!d || d[1] !== 7) return;
    const q = this.q = { n: d[2], cur: d[3], playing: d[4], head: d[5], ns: d[6], v: [...d.subarray(7, 71)], roll: [...d.subarray(71, 135)], roles: [...d.subarray(135, 199)] };
    $("stNote").textContent = q.playing ? "PLAYING: STOP TO WRITE" : `STEP ${q.cur + 1} / ${q.n} NEXT`;
    $("stRoll").textContent = nm(5, q.roll[q.cur], "OFF");
    let html = "";
    for (let s = 0; s < q.n; s++) {
      const v = q.v[s], sl = v - 2, col = v >= 2 ? roleCol(q.roles[sl]) : "transparent";
      const txt = v >= 2 ? sl + 1 : v === 1 ? "LOOP" : "";
      html += `<div data-s="${s}" class="ss${s === q.cur ? " cur" : ""}${s === q.head ? " now" : ""}${s % 4 === 0 ? " q" : ""}${v === 0 ? " rest" : ""}" style="--rc:${col}">${txt}${q.roll[s] ? "<i></i>" : ""}</div>`;
    }
    $("stSteps").innerHTML = html;
    $("stSteps").style.gridTemplateColumns = `repeat(${Math.min(32, q.n)}, 1fr)`;
    let p = "";
    for (let i = 0; i < q.ns; i++) p += `<div data-c="${i + 2}" class="ps" style="--rc:${roleCol(q.roles[i])}"><b>${i + 1}</b><small>${roleOf(q.roles[i])}</small></div>`;
    p += `<div data-c="0" class="ps rest"><b>REST</b></div><div data-c="1" class="ps"><b>LOOP</b></div>`;
    $("stPal").innerHTML = p;
  },
}));

/* ================================================================== SOUNDS, MIX, EFFECTS, SYSTEM as the VST draws them
 * (5 Dec 2026, FLEXOR: "que le studio ressemble en tout point à la VST ... les visuels sur les EQ"): under the tabs the
 * sound drawn big (the kick, a drum; the break elsewhere), the tab's parts as cards under it, the live one framed white
 * with K1-K4; KICK › EQ the PRE EQ's and the KICK EQ's curves, their points dragged; DIST the D+ TYPE's curve; an effect's
 * page its list first; the pages with no picture of their own the FM-1's screen beside their card */
const tabNow = () => (M && M.on >= 0 ? M.tabs[M.on] || "" : "");
const sameKnobs = (p) => {                  /* (a card whose four knobs are the FM-1's foot, as it turns them) */
  if (!M || !p.ks || M.cards.some((c) => c.ctx)) return false;
  const a = p.ks.map((k) => k.name).join("|"), b = M.cards.map((c) => c.name).join("|");
  return !!a.replace(/\|/g, "") && a === b;
};
const liveFor = (title) => (p) => {        /* (the part the FM-1's knobs turn: its part named, or its four knobs the foot's) */
  if (!M) return false;
  if (M.part) return M.part === title;
  if (!p.ks || M.cards.some((c) => c.ctx)) return false;
  const a = p.ks.map((k) => k.name).join("|"), b = M.cards.map((c) => c.name).join("|");
  return !!a.replace(/\|/g, "") && a === b;
};
const pageKey = (name) => `P|${M ? M.dom : ""}|${tabNow()}|${name}`;
const KZ = [["60 MS", 60], ["400 MS", 400], ["1.5 S", 1500], ["AUTO", 0]];
const WSN = ["RGB", "SERATO", "3 BAND", "BLUE", "FM-1"];
let kZoom = 3, picStyle = 4;                /* (AUTO; the FM-1's WAVE TYPE) */
const autoMs = (t) => ({ ATTACK: 60, BODY: 400, DIST: 400, TAIL: 1500, P: 700 })[t] || 700;
function chips(box, list, cur, fn) {
  box.innerHTML = list.map((n, i) => `<button class="chipb" data-i="${i}"${i === cur ? ' aria-pressed="true"' : ""}>${esc(n)}</button>`).join("");
  box.querySelectorAll("button").forEach((b) => { b.onclick = () => { box.querySelectorAll("button").forEach((x) => x.setAttribute("aria-pressed", String(x === b))); fn(+b.dataset.i); }; });
}
/* the picture: a sound's RGB waveform (ED_X 7: 0 the kick, 1-3 a drum), its time under it */
function soundPic(root, what, label) {
  const p = h("div", "pic", `<div class="phead"><span class="pcrumb"></span><span class="sp"></span><span class="chs sty"></span><span class="chs zm"></span></div>
    <div class="pbox"><canvas class="wave"></canvas><div class="dtype hidden"><b></b><canvas></canvas><small>ENTRÉE &gt; SORTIE</small></div></div>`);
  root.appendChild(p);
  const o = { el: p, cv: p.querySelector("canvas"), cols: null, ms: 400, what, crumb: p.querySelector(".pcrumb"), dt: p.querySelector(".dtype") };
  chips(p.querySelector(".sty"), WSN, picStyle, (i) => { picStyle = i; o.paint(); });
  if (what === 0) chips(p.querySelector(".zm"), KZ.map((z) => z[0]), kZoom, (i) => { kZoom = i; o.read(); });
  o.msNow = () => (what ? 400 : KZ[kZoom][1] || autoMs(tabNow()));
  o.read = async () => {
    if (!out) return;
    if (busyNow()) { clearTimeout(o.t); o.t = setTimeout(o.read, SETTLE); return; }   /* (after the hand: the picture costs
                                             * the FM-1 the most) */
    o.ms = o.msNow();
    try { const r = await ask(13, [7, what, o.ms & 255, o.ms >> 8]); o.cols = colsOf(r.data, 2, 240); } catch (e) { return; }
    o.paint();
  };
  o.later = () => { clearTimeout(o.t); o.t = setTimeout(o.read, SETTLE); };
  o.paint = () => {
    if (!o.cols) return;
    o.crumb.textContent = label();
    drawRGB(o.cv, o.cols, { style: picStyle < 4 ? picStyle : -1, after: (g, W, H, dpr) => {
      g.fillStyle = "rgba(232,227,216,.45)"; g.font = `600 ${10 * dpr}px "Barlow Condensed", sans-serif`;
      for (let k = 0; k <= 8; k++) {
        const x = k / 8 * W, t = o.ms * k / 8;
        g.fillRect(Math.min(W - dpr, x), H - 5 * dpr, dpr, 5 * dpr);
        if (k < 8) g.fillText((t >= 1000 ? (t / 1000).toFixed(2) + " S" : Math.round(t) + " MS"), x + 4 * dpr, H - 8 * dpr);
      }
    } });
  };
  return o;
}
/* the D+ TYPE's curve, big, bent by its DRIVE (DIST's picture) */
function drawDtype(box, type, drive) {
  const cv = box.querySelector("canvas"), dpr = window.devicePixelRatio || 1, W = Math.round(cv.clientWidth * dpr), H = Math.round(cv.clientHeight * dpr);
  if (!W || !H) return;
  if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; }
  box.querySelector("b").textContent = "D+ TYPE " + type;
  const g = cv.getContext("2d");
  g.clearRect(0, 0, W, H);
  g.strokeStyle = "rgba(255,255,255,.12)"; g.lineWidth = dpr;
  g.beginPath(); g.moveTo(0, H / 2); g.lineTo(W, H / 2); g.moveTo(W / 2, 0); g.lineTo(W / 2, H); g.stroke();
  const k = 1 + clamp((parseFloat(drive) || 0) + 50, 0, 100) / 100;
  g.strokeStyle = "#fff"; g.lineWidth = 2 * dpr; g.beginPath();
  for (let i = 0; i <= 120; i++) {
    const u = i / 120, x = clamp((u * 2 - 1) * k, -1, 1), y = iconAt(type, (x + 1) / 2);
    const px = u * W, py = H / 2 - clamp(y === null ? x : y, -1, 1) * (H / 2 - 6 * dpr);
    if (i) g.lineTo(px, py); else g.moveTo(px, py);
  }
  g.stroke();
}
/* the EQs' curves (PluginEditor.cpp drawEq, eqGain): the PRE EQ (three bells, each its Q; its points up / down and
 * sideways), the KICK EQ (a low shelf, a bell, a high shelf, each its Q, then LEVEL; its points up / down only) */
const parseHz = (t) => (parseFloat(t) || 0) * (/KHZ/i.test(t) ? 1000 : 1);
function eqView(pn, pre) {
  const names = pre ? ["PRE LOW", "PRE MID", "PRE HIGH"] : ["LOW", "MID", "HIGH"], B = ["LOW", "MID", "HIGH"];
  const band = (t) => view.panels.find((p) => p.title === t && p.ks);
  const val = (j, what) => { const p = band(names[j]); if (!p) return null; const i = p.ks.findIndex((k) => k.name === B[j] + " " + what); return i < 0 ? null : { p, i, t: p.loc[i] !== null && p.info(i).n > 1 ? p.info(i).v[p.loc[i]] : p.ks[i].text }; };
  const pts = () => [0, 1, 2].map((j) => {
    const db = val(j, "DB"), f = val(j, "FREQ"), q = val(j, "Q");
    return { db: db ? parseFloat(db.t) || 0 : 0, hz: f ? parseHz(f.t) || [126, 999, 5700][j] : [126, 999, 5700][j], q: q ? parseFloat(q.t) || 0.7 : (pre ? 0.8 : [0.707, 1.1, 0.707][j]), dbK: db, fK: f };
  });
  const range = pre ? 18 : 12;
  const gain = (P, hz) => {
    if (pre) return P.reduce((a, e) => a + e.db / (1 + Math.pow(Math.max(0.2, e.q) * (hz / e.hz - e.hz / hz), 2)), 0);
    let db = 0;
    P.forEach((e, j) => {
      if (Math.abs(e.db) < 0.25) return;
      const a = Math.pow(10, e.db / 40), w = hz / e.hz, w2 = w * w, Q = Math.max(0.1, e.q), aq = a * w2 / (Q * Q);
      let nu, de;
      if (j !== 1) { const lo = (a - w2) * (a - w2) + aq, hi = (1 - a * w2) * (1 - a * w2) + aq; nu = a * a * (j === 0 ? lo : hi); de = j === 0 ? hi : lo; }
      else { const b = (1 - w2) * (1 - w2); nu = b + (w * a / Q) ** 2; de = b + (w / (a * Q)) ** 2; }
      db += 10 * Math.log10(nu / Math.max(1e-9, de));
    });
    const lv = band("LOW") && band("LOW").ks.find((k) => k.name === "LEVEL");
    return db + (lv && /DB/i.test(lv.text) ? parseFloat(lv.text) || 0 : 0);
  };
  let cv = pn.gEl.querySelector("canvas");
  if (!cv) {
    pn.gEl.innerHTML = `<canvas></canvas><div class="eqv"></div>`;
    cv = pn.gEl.querySelector("canvas");
    let drag = -1;
    const at = (e) => { const b = cv.getBoundingClientRect(); return [(e.clientX - b.left) / b.width, (e.clientY - b.top) / b.height]; };
    const toHz = (x) => 20 * Math.pow(1000, clamp(x, 0, 1)), toDb = (y) => clamp((0.5 - y) / (0.5 - 6 / cv.clientHeight) * (range + 3), -range, range);
    const nearest = (K, want, hz) => {     /* the value of that setting nearest where the point is put */
      const r = K.p.info(K.i);
      if (r.n < 2) return;
      let best = r.cur, bd = 1e9;
      r.v.forEach((s, j) => { const x = hz ? Math.log(Math.max(1, parseHz(s))) : parseFloat(s); const d = Math.abs(x - (hz ? Math.log(want) : want)); if (d < bd) { bd = d; best = j; } });
      K.p.go(K.i, best);
    };
    cv.addEventListener("pointerdown", (e) => {
      const [x, y] = at(e), P = pts();
      let best = -1, bd = 1e9;
      P.forEach((p, j) => { const px = Math.log(p.hz / 20) / Math.log(1000), py = 0.5 - p.db / (range + 3) * 0.45, d = Math.hypot((px - x) * 2, py - y); if (d < bd) { bd = d; best = j; } });
      if (best < 0) return;
      drag = best; dragging = true; cv.setPointerCapture(e.pointerId);
    });
    cv.addEventListener("pointermove", (e) => {
      if (drag < 0) return;
      const [x, y] = at(e), P = pts();
      if (P[drag].dbK) nearest(P[drag].dbK, toDb(y), false);
      if (pre && P[drag].fK) nearest(P[drag].fK, toHz(x), true);
    });
    const up = () => { drag = -1; dragging = false; };
    cv.addEventListener("pointerup", up); cv.addEventListener("pointercancel", up);
  }
  const dpr = window.devicePixelRatio || 1, W = Math.round(cv.clientWidth * dpr), H = Math.round(cv.clientHeight * dpr);
  if (!W || !H) return;
  if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; }
  const g = cv.getContext("2d"), P = pts(), X = (hz) => Math.log(hz / 20) / Math.log(1000) * W, Y = (db) => H / 2 - db / (range + 3) * (H / 2 - 6 * dpr);
  g.fillStyle = "#070707"; g.fillRect(0, 0, W, H);
  g.strokeStyle = "rgba(255,255,255,.07)"; g.lineWidth = dpr;
  g.fillStyle = "rgba(232,227,216,.4)"; g.font = `600 ${9.5 * dpr}px "Barlow Condensed", sans-serif`;
  [50, 100, 200, 500, 1000, 2000, 5000, 10000].forEach((f) => { const x = X(f); g.beginPath(); g.moveTo(x, 0); g.lineTo(x, H); g.stroke(); g.fillText(f >= 1000 ? f / 1000 + "K" : String(f), x + 3 * dpr, H - 4 * dpr); });
  [-12, -6, 0, 6, 12].forEach((d) => { if (Math.abs(d) > range) return; const y = Y(d); g.strokeStyle = d ? "rgba(255,255,255,.07)" : "rgba(255,255,255,.22)"; g.beginPath(); g.moveTo(0, y); g.lineTo(W, y); g.stroke(); g.fillText((d > 0 ? "+" : "") + d, 3 * dpr, y - 3 * dpr); });
  const col = pre ? "#f5a524" : "#6cc4ff";
  g.beginPath();
  for (let i = 0; i <= W; i += 2) { const y = Y(clamp(gain(P, 20 * Math.pow(1000, i / W)), -range - 3, range + 3)); if (i) g.lineTo(i, y); else g.moveTo(i, y); }
  g.strokeStyle = col; g.lineWidth = 2 * dpr; g.stroke();
  g.lineTo(W, H / 2); g.lineTo(0, H / 2); g.closePath(); g.fillStyle = col + "22"; g.fill();
  P.forEach((p, j) => {
    const x = X(p.hz), y = Y(clamp(p.db, -range, range));
    g.beginPath(); g.arc(x, y, 7 * dpr, 0, 7); g.fillStyle = "#0a0a0a"; g.fill(); g.lineWidth = 2 * dpr; g.strokeStyle = col; g.stroke();
    g.fillStyle = "#fff"; g.textAlign = "center"; g.fillText(B[j][0], x, y + 3.5 * dpr); g.textAlign = "left";
  });
  pn.gEl.querySelector(".eqv").innerHTML = P.map((p, j) => `<span><b>${B[j]}</b> ${esc(p.db > 0 ? "+" + p.db : String(p.db))} DB · ${p.hz >= 1000 ? (p.hz / 1000).toFixed(1) + " KHZ" : Math.round(p.hz) + " HZ"} · Q ${p.q}</span>`).join("") +
    `<em>${pre ? "UN POINT : GLISSÉ EN HAUT / EN BAS SON GAIN, SUR LE CÔTÉ SA FRÉQUENCE" : "UN POINT : GLISSÉ EN HAUT / EN BAS SON GAIN (LES FRÉQUENCES : LEURS RÉGLAGES)"}</em>`;
}
/* an effect's page (a kick's FX1 / FX2, a slot of the chain): the effects in a list first, then its parts as cards */
function fxGroup(root, base, list, ctx) {
  const wrap = h("div", "fxg"), lc = h("div", "vc fxlist", `<div class="vch"><b>EFFET</b><span class="sub">PRESETS : L'EFFET</span><span class="r"><button class="pw">ON</button></span></div><div class="fxl"></div>`);
  wrap.appendChild(lc);
  const parts = h("div", "fxparts");
  wrap.appendChild(parts);
  root.appendChild(wrap);
  const g = { name: "", pages: [], panels: [], on: true };
  const head = new Panel({ ...base }, "", { headless: true, okey: () => "" });
  view.panels.push(head);
  const fl = lc.querySelector(".fxl");
  fl.innerHTML = list.map((n, j) => `<button data-j="${j}">${iconSvg(n)}<span>${esc(n)}</span></button>`).join("");
  fl.querySelectorAll("button").forEach((b) => { b.onclick = () => { const j = +b.dataset.j, c = list.indexOf(g.name); if (c >= 0 && j !== c) { head.turn(4, j - c); setTimeout(() => g.sync(), 500); } }; });
  lc.querySelector(".pw").onclick = () => { head.turn(5, g.on ? -1 : 1); setTimeout(() => g.sync(), 400); };
  g.sync = async () => {
    await head.read();
    const f = head.ks && head.ks.fx;
    if (!f) return;
    g.on = f.on;
    const pw = lc.querySelector(".pw");
    pw.textContent = f.name === "EMPTY" ? "VIDE" : f.on ? "ON" : "BYPASS"; pw.setAttribute("aria-pressed", String(f.on && f.name !== "EMPTY"));
    fl.querySelectorAll("button").forEach((b) => b.setAttribute("aria-pressed", String(list[+b.dataset.j] === f.name)));
    const sig = f.name + "|" + f.pages.join(",");
    if (g.sig === sig) return;
    g.sig = sig; g.name = f.name;
    view.panels = view.panels.filter((p) => !g.panels.includes(p));
    parts.innerHTML = "";
    g.panels = f.pages.map((pn, m) => {
      const a = { ...base };
      if (a.t === "k") a.fxp = m; else a.b = m;
      const title = (f.name === "EMPTY" ? "" : f.name) + (m ? " " + (pn || "") : "");
      const p = new Panel(a, title.trim() || f.name, { sub: m === 0 ? "" : "", okey: (n) => `FX|${f.name}|${m}|${n}`, live: (pp) => !!(ctx && ctx.live && ctx.live()) && sameKnobs(pp) });
      p.el.classList.toggle("off", !f.on);
      parts.appendChild(p.el); view.panels.push(p);
      p.read();
      return p;
    });
  };
  g.sync();
  return g;
}
/* the FM-1's screen, live (fm1-base's mirror, as the site's live/ page): the VST's "L'ÉCRAN DU FM-1 SUR CETTE PAGE" */
const MR_REQ = 0x50;
function mrPack7(bytes) { const o = []; let acc = 0, nb = 0; for (const b of bytes) { acc |= b << nb; nb += 8; while (nb >= 7) { o.push(acc & 0x7F); acc >>= 7; nb -= 7; } } if (nb) o.push(acc & 0x7F); return o; }
function mrUnpack7(src) { const o = []; let acc = 0, nb = 0; for (const b of src) { acc |= (b & 0x7F) << nb; nb += 7; if (nb >= 8) { o.push(acc & 0xFF); acc >>= 8; nb -= 8; } } return o; }
const mrRequest = (op) => [0xF0, ...mrPack7([0x00, 0x59, MR_REQ, 1, 0, 0, op, ~op & 0xFF]), 0xF7];
const mrHash = (c) => (Math.imul(c, 40503) >>> 10) & 63;
const MIR = { screen: new Uint16Array(240 * 240), seq: -1, dirty: false, want: 0, heard: 0, last: 0 };
function mrRect(b) {
  const x = b[0], y = b[1], w = b[2], hh = b[3], total = w * hh, cache = new Uint16Array(64), s = MIR.screen;
  let i = 5, p = 0, cur = 0;
  if (!w || !hh || x + w > 240 || y + hh > 240) return false;
  const put = (c, n) => { if (p + n > total) return false; for (let k = 0; k < n; k++, p++) s[(y + (p / w | 0)) * 240 + x + p % w] = c; return true; };
  while (i < b.length) {
    const op = b[i++];
    if (op < 0x80) { if (!put(cur, op + 1)) return false; }
    else if (op < 0xC0) { cur = cache[op & 63]; if (!put(cur, 1)) return false; }
    else { if (i + 2 > b.length) return false; cur = b[i] << 8 | b[i + 1]; i += 2; cache[mrHash(cur)] = cur; if (!put(cur, (op & 63) + 1)) return false; }
  }
  return p === total;
}
function mrFrame(raw) {
  const m = mrUnpack7(raw);
  if (m.length < 7 || m[0] !== 0 || m[1] !== 0x59) return;
  const n = m[3] | m[4] << 8 | m[5] << 16;
  let sum = 0;
  for (let i = 6; i < 6 + n; i++) sum += m[i];
  if (n + 7 !== m.length || (~sum & 0xFF) !== m[6 + n]) return;
  const cmd = m[2], b = m.slice(6, 6 + n);
  MIR.heard = performance.now();
  if (cmd === 0x51 || cmd === 0x52) { if (MIR.seq >= 0 && b[4] !== MIR.seq) mrAsk(); MIR.seq = (b[4] + 1) & 255; }
  if (cmd === 0x51) { if (!mrRect(b)) mrAsk(); MIR.dirty = true; }
  else if (cmd === 0x52 && n >= 7) { const c = b[5] << 8 | b[6]; for (let j = b[1]; j < Math.min(240, b[1] + b[3]); j++) MIR.screen.fill(c, j * 240 + b[0], j * 240 + Math.min(240, b[0] + b[2])); MIR.dirty = true; }
}
function mrAsk() { const t = performance.now(); if (t - MIR.last < 1000 || !out) return; MIR.last = t; MIR.seq = -1; try { out.send(mrRequest(2)); } catch (e) { /* gone */ } }
function mrFeed(d) {                         /* (the mirror's SysEx: 00 59 ...; the Studio's own: 7D 43 48) */
  if (d[0] !== 0xF0 || d[1] === 0x7D) return;
  const raw = [];
  for (let i = 1; i < d.length && d[i] !== 0xF7; i++) raw.push(d[i]);
  mrFrame(raw);
}
setInterval(() => {                          /* (the mirror kept on while a screen is shown: it stops 6 s without a word) */
  if (!out || !document.querySelector(".fm1scr canvas")) return;
  try { out.send(mrRequest(1)); } catch (e) { /* gone */ }
  if (performance.now() - MIR.heard > 3000) mrAsk();
}, 2000);
function fm1Screen(root) {
  const c = h("div", "vc fm1scr", `<div class="vch"><b>L'ÉCRAN DU FM-1</b><span class="sub">SUR CETTE PAGE, EN DIRECT</span></div><canvas width="240" height="240"></canvas>`);
  root.appendChild(c);
  if (out) { try { out.send(mrRequest(1)); } catch (e) { /* gone */ } mrAsk(); }
  return c;
}
(function paintMirror() {
  const cv = MIR.dirty && document.querySelector(".fm1scr canvas");
  if (cv) {
    const g = cv.getContext("2d"), img = g.createImageData(240, 240), s = MIR.screen, d = img.data;
    for (let i = 0, j = 0; i < s.length; i++, j += 4) { const c = s[i]; d[j] = (c >> 11 & 31) * 255 / 31; d[j + 1] = (c >> 5 & 63) * 255 / 63; d[j + 2] = (c & 31) * 255 / 31; d[j + 3] = 255; }
    g.putImageData(img, 0, 0);
    MIR.dirty = false;
  }
  requestAnimationFrame(paintMirror);
})();

/* ---------------------------------------------------------------- SOUNDS › KICK */
const KICK_TABS = ["P", "ATTACK", "BODY", "TAIL", "DIST", "EQ", "FX1", "FX2", "MORE"];
let kickTabLocal = "ATTACK";
const kickTab = () => (M && M.dom === "SOUNDS" && M.label === "KICK" && M.on >= 0 ? M.tabs[M.on] : kickTabLocal);
defView({ id: "kick", title: "Kick", every: 6000,
  render(root) {
    const hero = h("div", "hero kickhero");
    root.appendChild(hero);
    this.pic = soundPic(hero, 0, () => [`KICK ${S.kslot + 1}`, this.pre || "", kickTab(), this.pic.ms >= 1000 ? (this.pic.ms / 1000) + " S" : this.pic.ms + " MS"].filter(Boolean).join("  /  "));
    const kc = h("div", "kcard", `<div class="kt"><b id="kNum">KICK —</b><span id="kPre"></span></div>
      <p class="kl">PRESETS (POTARD) : KICK 1-20  /  LISTE PRESET : UN KICK INTÉGRÉ DANS CE KICK</p>
      <div class="kslots" id="kSlots"></div>
      <div class="kact"><button id="kHit" class="go">ÉCOUTER</button><button id="kCopy">COPIER / COLLER</button><button id="kSave">SAVE</button></div>
      <div class="klev" id="kLev"></div>`);
    hero.appendChild(kc);
    for (let n = 0; n < 20; n++) {
      const b = h("button", "", String(n + 1));
      b.setAttribute("aria-label", "KICK " + (n + 1));
      b.onclick = () => act(1, n).then(() => { poll(); this.cards(); });
      $("kSlots").appendChild(b);
    }
    $("kHit").onclick = () => act(2, 0);
    $("kSave").onclick = () => act(3, 0);
    $("kCopy").onclick = async () => { await hold(B.SEL, 1); await sleep(40); await tap(B.ARP); await sleep(60); await hold(B.SEL, 0); soon(); };
    const LAY = ["SUB", "PUNCH", "GRIT", "CLICK", "TOK"];
    $("kLev").innerHTML = LAY.map((n, i) => `<div class="lv" data-i="${i}" style="--c:${layerCol(n)}"><div class="lt"><i></i></div><span>${n}</span></div>`).join("");
    this.mix = new Panel({ t: "k", snd: 0, part: 0 }, "MIX", { headless: true, okey: (n) => `K|MIX|${n}`, onShow: () => this.levels() });
    this.tok = new Panel({ t: "k", snd: 0, part: 33 }, "TOK", { headless: true, okey: (n) => `K|TOK|${n}`, onShow: () => this.levels() });
    this.preP = new Panel({ t: "k", snd: 0, part: 32 }, "PRESET", { headless: true, okey: (n) => `K|PRESET|${n}`, onShow: (ks) => { this.pre = ks[0] && ks[0].text; $("kPre").textContent = this.pre || ""; if (this.pic) this.pic.paint(); } });
    view.panels.push(this.mix, this.tok, this.preP);
    $("kLev").querySelectorAll(".lv").forEach((e) => {
      const i = +e.dataset.i, p = i < 4 ? this.mix : this.tok, k = i < 4 ? i : 0, t = e.querySelector(".lt");
      let on = false;
      const put = (ev) => { const b = t.getBoundingClientRect(), f = 1 - (ev.clientY - b.top) / b.height, r = p.info(k); if (r.n > 1) p.go(k, Panel.at(r, f)); };
      t.addEventListener("pointerdown", (ev) => { on = true; dragging = true; t.setPointerCapture(ev.pointerId); put(ev); });
      t.addEventListener("pointermove", (ev) => { if (on) put(ev); });
      t.addEventListener("pointerup", () => { on = false; dragging = false; });
    });
    this.box = h("div", "cards");
    root.appendChild(this.box);
    this.cards();
  },
  levels() {
    const L = [0, 1, 2, 3].map((i) => this.mix.ks && this.mix.ks[i]).concat([this.tok.ks && this.tok.ks[0]]);
    document.querySelectorAll("#kLev .lv").forEach((e, i) => {
      const p = i < 4 ? this.mix : this.tok, k = i < 4 ? i : 0, K = L[i];
      if (!K) return;
      const r = p.info(k), f = r.n > 1 ? Panel.frac(r, p.loc[k] !== null ? p.loc[k] : r.cur) : K.bar || 0;
      e.querySelector("i").style.height = clamp(f, 0, 1) * 100 + "%";
      e.title = `${["SUB", "PUNCH", "GRIT", "CLICK", "TOK"][i]} ${K.text}`;
    });
  },
  cards() {                                 /* the tab's parts, a card each (FX1 / FX2: the effect's page) */
    const tab = kickTab();
    this.tab = tab;
    view.panels = view.panels.filter((p) => p === this.mix || p === this.tok || p === this.preP);
    this.box.innerHTML = "";
    this.box.className = "cards" + (tab === "P" ? " one" : "");
    this.pic.el.querySelector(".dtype").classList.toggle("hidden", tab !== "DIST");
    const onTurn = () => this.pic.later();
    const sect = info && info.sects.find((s) => s.name === tab);
    if (!sect) { this.box.appendChild(h("p", "hint", "—")); return; }
    if (tab === "FX1" || tab === "FX2") {
      fxGroup(this.box, { t: "k", snd: 0, part: sect.parts[0].p, fxp: 0 }, OPTS.FXK || OPTS.FXL, { live: () => !!M && M.label === "KICK" && M.on >= 0 && M.tabs[M.on] === tab });
      return;
    }
    for (const p of sect.parts) {
      const title = p.name;
      const graph = tab === "EQ" && (title === "PRE LOW" || title === "LOW");
      const pn = new Panel({ t: "k", snd: 0, part: p.p }, title, {
        onTurn, okey: (n) => `K|${title}|${n}`, live: liveFor(title), all: tab === "MORE" || title === "PRESET" || title === "OUT",
        listed: title === "PRESET", graph, wide: graph,
        faders: title === "MIX" || title === "MACRO",
        draw: graph ? (q) => eqView(q, title === "PRE LOW") : null,
        onShow: tab === "EQ" ? () => this.eqs() : tab === "DIST" && title === "DISTO +" ? (ks) => this.dt(ks) : null,
      });
      addPanel(this.box, pn);
    }
  },
  eqs() { view.panels.forEach((p) => { if (p.opt.graph && p.opt.draw) p.opt.draw(p); }); },
  dt(ks) { const t = ks.find((k) => k.name === "TYPE"), d = ks.find((k) => k.name === "DRIVE"); if (t) drawDtype(this.pic.dt, t.text, d ? d.text : "0"); },
  async refresh(first) {
    $("kNum").textContent = "KICK " + (S.kslot + 1);
    document.querySelectorAll("#kSlots button").forEach((b, n) => b.setAttribute("aria-pressed", String(n === S.kslot)));
    if (first) await this.pic.read(); else this.pic.later();
  },
  model(was) {
    if (kickTab() !== this.tab) { this.cards(); refreshView(false); if (!kZoom) this.pic.later(); }
    else if (!was || was.part !== M.part) view.panels.forEach((p) => p.paint());
  },
  status(was) { if (was.kslot !== S.kslot) { $("kNum").textContent = "KICK " + (S.kslot + 1); refreshView(true); } },
  redrawWaves() { if (this.pic) this.pic.paint(); this.eqs(); },
});

/* ---------------------------------------------------------------- SOUNDS › DRUMS: the drum's sections, as the KICK menu */
const DRUMN = ["SNARE", "HAT", "CLAP"], DRK = ["SN", "HH", "CP"];
const PSECT = [[["P", 3, 1], ["SOUND", 0, 1], ["SHAPE", 1, 1], ["SPACE", 2, 1], ["TONE", 4, 3], ["CLAP", 7, 2], ["GATE", 9, 1], ["MAKE", 10, 1]],
  [["P", 3, 1], ["SOUND", 0, 1], ["SHAPE", 1, 1], ["SPACE", 2, 1], ["TONE", 4, 3], ["MOVE", 7, 1], ["GATE", 8, 1], ["MAKE", 9, 1]],
  [["P", 3, 1], ["SOUND", 0, 1], ["SHAPE", 1, 1], ["SPACE", 2, 1], ["BURST", 4, 2], ["TONE", 6, 2], ["GATE", 8, 1], ["MAKE", 9, 1]]];
const PPAGE = [["SOUND", "SHAPE", "SPACE", "PRESET", "CRACK", "BODY", "NOISE", "CLAP", "CLAP +", "GATE", "MAKE"],
  ["SOUND", "SHAPE", "SPACE", "PRESET", "METAL", "FILTER", "CRACK", "MOVE", "GATE", "MAKE"],
  ["SOUND", "SHAPE", "SPACE", "PRESET", "BURSTS", "BAND", "CRACK", "BODY", "GATE", "MAKE"]];
let drumLocal = 0, drumTabLocal = "P";
const drumNow = () => (M && M.dom === "SOUNDS" && M.label === "DRUMS" && M.einst >= 1 && M.einst <= 3 ? M.einst - 1 : drumLocal);
const drumTab = () => (M && M.dom === "SOUNDS" && M.label === "DRUMS" && M.on >= 0 ? M.tabs[M.on] : drumTabLocal);
async function pickDrum(d) {                 /* (EDIT presses: KICK SN HH CP round, as the VST's pickDrum) */
  drumLocal = d;
  for (let n = 0; n < 4 && M && drumNow() !== d; n++) { await tap(B.EDIT); await sleep(160); await pollModel(true); }
}
defView({ id: "drums", title: "Drums", every: 6000,
  render(root) {
    const hero = h("div", "hero drumhero");
    root.appendChild(hero);
    this.pic = soundPic(hero, drumNow() + 1, () => [DRUMN[drumNow()], this.pres[drumNow()] || "", drumTab(), "400 MS"].filter(Boolean).join("  /  "));
    const side = h("div", "dcards");
    hero.appendChild(side);
    this.pres = ["", "", ""];
    this.dp = DRUMN.map((n, d) => {
      const c = h("div", "dcard", `<b style="color:${LANEHEX[d + 1]}">${DRK[d]}</b><span class="dn">${n}</span><span class="dpre">—</span><div class="dl"><i style="background:${LANEHEX[d + 1]}"></i></div><button>ÉCOUTER</button>`);
      c.onclick = (e) => { if (e.target.closest("button")) return; pickDrum(d); };
      c.querySelector("button").onclick = () => act(2, d + 1);
      side.appendChild(c);
      const p = new Panel({ t: "k", snd: d + 1, part: 3 }, "PRESET", { headless: true, okey: (k) => `${DRK[d]}|PRESET|${k}`, onShow: (ks) => {
        this.pres[d] = ks[0] && ks[0].text;
        c.querySelector(".dpre").textContent = this.pres[d] || "—";
        c.querySelector(".dl i").style.width = ((ks[2] && ks[2].bar) || 0) * 100 + "%";
        if (d === drumNow()) this.pic.paint();
      } });
      view.panels.push(p);
      return { c, p };
    });
    this.box = h("div", "cards");
    root.appendChild(this.box);
    this.cards();
  },
  cards() {
    const d = drumNow(), tab = drumTab();
    this.key = d + "|" + tab;
    this.dp.forEach((x, j) => x.c.classList.toggle("on", j === d));
    this.pic.what = d + 1;
    view.panels = view.panels.filter((p) => this.dp.some((x) => x.p === p));
    this.box.innerHTML = "";
    const s = PSECT[d].find((x) => x[0] === tab) || PSECT[d][0];
    for (let pg = s[1]; pg < s[1] + s[2]; pg++) {
      const name = PPAGE[d][pg] || "";
      addPanel(this.box, new Panel({ t: "k", snd: d + 1, part: pg }, name, { chip: LANEHEX[d + 1], okey: (n) => `${DRK[d]}|${name}|${n}`, live: liveFor(name),
        listed: name === "PRESET", sub: name === "PRESET" ? "LES SONS INTÉGRÉS, LEUR EFFET" : undefined, onTurn: () => this.pic.later() }));
    }
  },
  async refresh(first) { if (first) await this.pic.read(); else this.pic.later(); },
  model(was) {
    if (drumNow() + "|" + drumTab() !== this.key) { const dc = drumNow() + 1 !== this.pic.what; this.cards(); refreshView(false); if (dc) this.pic.read(); }
    else if (!was || was.part !== M.part) view.panels.forEach((p) => p.paint());
  },
  redrawWaves() { if (this.pic) this.pic.paint(); },
});

/* ---------------------------------------------------------------- the break's strip, over the pages that have none */
function breakStrip(root, big) {
  const c = h("div", "bstrip" + (big ? " big" : ""), `<div class="phead"><span class="pcrumb"></span><span class="sp"></span><span class="chs sty"></span></div><canvas class="wave"></canvas>`);
  root.appendChild(c);
  const o = { el: c, cv: c.querySelector("canvas") };
  chips(c.querySelector(".sty"), WSN, picStyle, (i) => { picStyle = i; o.paint(); });
  o.paint = () => {
    if (!brkCols) return;
    c.querySelector(".pcrumb").textContent = `${breakName(S.brk)}  /  ${brkSlices.length} SLICES  /  ${brkBars} BARS`;
    const pos = stepPos();
    drawRGB(o.cv, brkCols, { style: picStyle < 4 ? picStyle : -1, after: (g, W, H, dpr) => {
      g.font = `600 ${10 * dpr}px "Barlow Condensed", sans-serif`;
      brkSlices.forEach((s, i) => { const x = s / 240 * W; g.fillStyle = "rgba(255,255,255,.25)"; g.fillRect(x, 0, Math.max(1, dpr), H); g.fillStyle = "#e8dfcc"; g.fillText(String(i + 1), x + 3 * dpr, 12 * dpr); });
      for (let s = 0; s <= 32; s++) { g.fillStyle = s % 4 ? "rgba(255,255,255,.12)" : "rgba(255,255,255,.35)"; g.fillRect(s / 32 * W, H - (s % 4 ? 4 : 8) * dpr, dpr, (s % 4 ? 4 : 8) * dpr); }
      if (pos >= 0) { const x = pos / 32 * W; g.fillStyle = "#fff"; g.fillRect(x - dpr, 0, 2 * dpr, H); }
    } });
  };
  o.read = async () => { if (!brkCols || brkFor !== S.brk) { try { await readBreakWave(); } catch (e) { return; } } o.paint(); };
  return o;
}
/* ---------------------------------------------------------------- a page as the VST shows it: its card, the FM-1's screen */
const PG_SPLIT = 12, PG_CHAOS = 13;
function pageAddr() {
  if (!M) return null;
  const pg = M.page;
  if (pg === PG.MIX) return { t: "p", pg, a: M.mpage };
  if (pg === PG.TRACK) return { t: "p", pg, a: M.tpage, b: 0 };
  if (pg === PG.GLOBAL) return M.gpage === 5 ? null : { t: "p", pg, a: M.gpage };
  if (pg === PG.OVL) return { t: "p", pg, a: M.opage, b: M.bkSel };
  if (pg === PG.FX) return null;
  if ([PG.HOME, PG.GEN, PG.HSET, PG_SPLIT, PG_CHAOS].includes(pg)) return { t: "p", pg };
  return null;
}
function pageCards(view0, root, opt = {}) {
  const row = h("div", "cards pagecards");
  root.appendChild(row);
  const a = pageAddr(), t = tabNow();
  view0.sig = (M ? M.dom + "|" + t + "|" + M.page : "");
  if (a) {
    const title = t || (M ? M.dom : "");
    addPanel(row, new Panel(a, title, { okey: pageKey, live: () => true, faders: opt.faders, all: true, sub: opt.sub || "" }));
  }
  if (opt.screen !== false) fm1Screen(row);
  return row;
}
const pageView = (id, title, o = {}) => defView({ id, title, every: 3000,
  render(root) {
    if (o.strip) this.strip = breakStrip(root, o.strip === "big");
    this.root = root;
    this.box = h("div");
    root.appendChild(this.box);
    this.fill();
  },
  fill() { view.panels = []; this.box.innerHTML = ""; pageCards(this, this.box, o.cards ? o.cards() : {}); },
  async refresh() { if (this.strip) await this.strip.read(); },
  model() { const s = M ? M.dom + "|" + tabNow() + "|" + M.page : ""; if (s !== this.sig) { this.fill(); refreshView(false); } else view.panels.forEach((p) => p.paint()); },
  anim() { if (this.strip) this.strip.paint(); },
  redrawWaves() { if (this.strip) this.strip.paint(); },
});
pageView("brk", "Break", { strip: "big" });
pageView("gen", "Generator", { strip: "big" });
pageView("groove", "Groove", { strip: true });
pageView("page", "Page", { strip: true });
pageView("sys", "System", { strip: true });
pageView("mix", "Mix", { strip: true, cards: () => ({ faders: tabNow() === "LEVELS" }) });

/* ---------------------------------------------------------------- EFFECTS: a slot of the chain, its effect and parts */
defView({ id: "fx", title: "Effects", every: 4000,
  render(root) {
    this.strip = breakStrip(root, false);
    this.box = h("div", "cards");
    root.appendChild(this.box);
    this.fill();
  },
  fill() {
    const slot = M && M.dom === "EFFECTS" && M.on >= 0 ? M.on : 0;
    this.slot = slot;
    view.panels = []; this.box.innerHTML = "";
    fxGroup(this.box, { t: "p", pg: PG.FX, a: slot, b: 0 }, OPTS.FXL, { live: () => !!M && M.dom === "EFFECTS" && M.on === this.slot });
  },
  async refresh() { await this.strip.read(); },
  model() { const s = M && M.dom === "EFFECTS" && M.on >= 0 ? M.on : 0; if (s !== this.slot) { this.fill(); } else view.panels.forEach((p) => p.paint()); },
  anim() { this.strip.paint(); },
  redrawWaves() { this.strip.paint(); },
});

/* ================================================================== connecting, the keys */
async function readBreaks() {
  const r = await ask(13, [8, 4, 0, 0]), d = r.data;
  breaks = Array.from({ length: d[1] }, (_, i) => str(d, 2 + 12 * i, 12));
  $("brkSel").innerHTML = breaks.map((n, i) => `<option value="${i}">${esc(n)}</option>`).join("");
}
$("connect").onclick = async () => {
  try { midi = midi || await navigator.requestMIDIAccess({ sysex: true }); }
  catch (e) { toast("No MIDI with SysEx here: use Chrome or Edge, and allow it."); return; }
  $("connect").textContent = "Looking…";
  ready = false;                             /* (0.9.65: no status asked while it looks: one request at a time) */
  await chain;
  midi.inputs.forEach((i) => { i.onmidimessage = onMsg; });
  const outs = [...midi.outputs.values()].filter((o) => o.state !== "disconnected");
  const likely = outs.filter((o) => /loaf|choppah|fm-?1/i.test(o.name));
  out = null;
  for (const o of likely.concat(outs.filter((o) => !likely.includes(o)))) {
    try { const r = await ask1(7, [], 800, o); if (r.data[0] >= 1) { out = o; info = readInfo(r.data); break; } } catch (e) { /* not it */ }
  }
  cuSet(out && info ? info.cu : 0);
  if (out) {                                 /* (0.9.43 or later: ED_X answers) */
    try { await ask1(13, [1, 0, 0, 0, 0, 0], 800); } catch (e) { out = null; toast("This LOAF BREAKER is too old for the Studio: update it (the site's installer) to 0.9.43 or later."); }
  }
  $("connect").textContent = out ? "Refresh" : "Connect";
  if (!out) { $("dot").className = "dot bad"; if (!$("toast").textContent.includes("old")) toast("No LOAF BREAKER found. Plug it in by USB, update it if needed, and connect again."); return; }
  $("dot").className = "dot on"; lost = false; ready = true;
  ["play", "brkPrev", "brkNext", "brkSel", "wstyle", "save"].forEach((id) => { $(id).disabled = false; });
  document.querySelectorAll("#pads .hit").forEach((b) => { b.disabled = false; });
  await readBreaks().catch(() => {});
  hasModel = false; M = null;
  try { const r = await ask1(13, [9, 0], 900); if (r.data[0] === 9) { hasModel = true; M = readModel(r.data); } } catch (e) { /* older: its own views */ }
  if (hasModel) {
    await loadNames();
    buildPadsModel(); drawPadsModel(); drawKbar();
    await poll();
    openView(studioX() ? "x" : viewFor(M), true);
    onModel(null);
    return;
  }
  $("kbar").classList.add("hidden");
  bkPads().catch(() => {});
  await poll();
  let v = "live"; try { v = localStorage.getItem("lb.view") || "live"; } catch (e) { /* no storage */ }
  openView(studioX() ? "x" : v);
};
function cuSet(c) {                        /* a CUSTOM connected: its cuts out of the page (the CSS's body.cu-*) */
  CU = c | 0;
  const b = document.body.classList;
  b.toggle("cu", !!CU); b.toggle("cu-drums", !!(CU & 1)); b.toggle("cu-trk", !!(CU & 8)); b.toggle("cu-motion", !!(CU & 4));
  const t = $("cuTag"); if (t) { t.classList.toggle("hidden", !CU); t.title = CU ? "A CUSTOM: what it leaves out (" + [CU & 1 && "the drums", CU & 8 && "TRACKS", CU & 4 && "MOTION"].filter(Boolean).join(", ") + ") is left out here too" : ""; }
}
/* the pads (0.9.87, at the foot as the VST's): the drums heard on the FM-1 (ED_ACT 2), the black keys' functions as the
 * layout has them, a click their settings (ARP); the keys themselves are played on the FM-1 */
document.querySelectorAll("#pads .hit").forEach((b) => { b.onclick = () => act(2, +b.dataset.d); });
/* (the FM-1's own short names, app/ui/common.c BKF_NAME, for its long ones, BKF_LONG: the pads as on its screen) */
const BK_LONG = ["ROLL 1/8", "ROLL 1/16", "ROLL 1/32", "REVERSE", "FREEZE", "HALF SPEED", "VINYL BREAK", "GATE", "RANDOM", "FILTER",
  "DUB", "ARP (OVERLAY)", "KICKS OFF", "DISTO", "SUB FX", "DRIVE", "KICKS X2", "KICKS X4", "KICK TRIPLETS", "SUB DRIVE", "KILL BREAK",
  "CHAOS", "SPLIT", "KICK", "SNARE", "HAT", "CLAP", "SUB SPLIT", "MOTION"];
const BK_SHORT = ["R8", "R16", "R32", "REV", "FRZ", "HLF", "VNL", "GAT", "RND", "FLT", "DUB", "ARP", "KIL", "DST", "SUB", "DRV", "X2",
  "X4", "TRI", "SDR", "KBR", "CHS", "SPL", "KCK", "SNR", "HAT", "CLP", "XSB", "MOT", "PEQ", "KDR", "KSN", "KHH", "KCP", "SHR", "SCH"];
async function bkPads() {
  const box = $("bkPads");
  box.innerHTML = "";
  for (let i = 0; i < 11; i++) {
    const r = await knobReq({ t: "p", pg: PG.OVL, a: 1, b: i }, 0, 0);
    const long = r.ks[2].text || "", j = BK_LONG.indexOf(long);
    const b = h("button", "", esc(j >= 0 ? BK_SHORT[j] : long.slice(0, 4) || String(i + 1)));
    b.title = "Black key " + (i + 1) + ", " + long + ": its settings (ARP)";
    b.onclick = () => { const v = VIEWS.find((x) => x.id === "arp"); v.key = i; openView("arp"); };
    box.appendChild(b);
  }
}
(() => {                                     /* the VST's word: hidden for this visit, back the next */
  let off = false; try { off = sessionStorage.getItem("lb.vstbar") === "0"; } catch (e) { /* no storage */ }
  if (off) $("vstbar").classList.add("hidden");
  $("vstX").onclick = () => { $("vstbar").classList.add("hidden"); try { sessionStorage.setItem("lb.vstbar", "0"); } catch (e) { /* no storage */ } };
})();
document.addEventListener("keydown", (e) => {
  if (e.target.closest && e.target.closest("input, select, textarea")) return;
  if (e.altKey && studioX()) return;
  if (e.altKey && /^[0-9]$/.test(e.key)) { const i = (+e.key + 9) % 10; if (VIEWS[i]) { openView(VIEWS[i].id); e.preventDefault(); } return; }
  if (e.altKey && /^Digit[0-9]$/.test(e.code)) { const i = (+e.code.slice(5) + 9) % 10; if (VIEWS[i]) { openView(VIEWS[i].id); e.preventDefault(); } return; }
  if (!out) return;
  if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === "s") { e.preventDefault(); act(3, 0); return; }
  if (e.ctrlKey || e.metaKey || e.altKey) return;
  if (e.key === " " && !(e.target.closest && e.target.closest("button, [role=slider], [role=grid]"))) { e.preventDefault(); transport(3); }
  else if (e.key === "h" || e.key === "H") act(2, 0);
  else if (["1", "2", "3"].includes(e.key) && !(CU & 1) && !(e.target.closest && e.target.closest("[role=grid]"))) act(2, +e.key);
});
window.addEventListener("resize", () => { if (view && view.redrawWaves) view.redrawWaves(); if (view && view.id === "trk") view.draw(); });
buildNav("live");
(() => {                                     /* the design, as left */
  let t = ""; try { t = localStorage.getItem("lb.theme") || ""; } catch (e) { /* no storage */ }
  const set = (v) => {
    if (v) document.body.dataset.theme = v; else delete document.body.dataset.theme;
    accent = getComputedStyle(document.body).getPropertyValue("--amber").trim() || "#f4efe4";
    try { localStorage.setItem("lb.theme", v); } catch (e) { /* no storage */ }
  };
  if (![...$("theme").options].some((o) => o.value === t)) t = "";   /* (the Studio's designs before 0.9.87: LOAF LORD) */
  $("theme").value = t; set(t);
  $("theme").onchange = () => { set($("theme").value); if (view && view.redrawWaves) view.redrawWaves(); };
})();
openView("live");
if (!navigator.requestMIDIAccess) toast("This browser has no Web MIDI: use Chrome or Edge on a computer.");
