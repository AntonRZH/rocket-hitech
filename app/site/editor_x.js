/* SPDX-License-Identifier: MPL-2.0 */
/* LOAF BREAKER Studio X (9 Dec 2026, FLEXOR: "Rajoute, comme tu as fait dans la VST normale, un mode Studio X avec le layout
 * de la VST X ... un petit menu, un truc un peu discret sur le côté ... changer le layout"). The VST's mode X (its
 * plugin/Source/XMode.cpp) over the same SysEx as the Studio: one page, the break and its slices' roles, the pattern with
 * the break's lane, BRK SEQ's five and the four drums, the step's settings, the black keys, the KICK / DRUMS / MIX cards
 * and VST-X's floating windows (the kick's and each drum's editor, PRE EQ, KICK EQ, DISTO, SUB, SCULPT, BRK MIX, CHAOS,
 * SPLIT, BUILD, ARP, DUCK, CROSS, FILTER, MASTER, FX). Every knob is the FM-1's own setting, read and turned by its address
 * (ED_KNOB, ED_X 2): the FM-1's screen stays where it is. The layout is picked on the side's gear, kept in localStorage.
 * Inlined after editor.js (tools/site_style.py), so it sees everything that file defines. */
const XLAY = "lb.layout";
function studioX() { try { return localStorage.getItem(XLAY) === "x"; } catch (e) { return false; } }
const XC = { K: "#ff5848", S: "#ffb438", H: "#50ccec", C: "#b87cff", FX: "#96dc78", L: "#78c878" };
const XLANE = [["KICK", XC.K], ["SNARE", XC.S], ["HAT", XC.H], ["CLAP", XC.C]];
const XBSQ = [["B.KICK", XC.K], ["B.SNARE", XC.S], ["B.HAT", XC.H], ["B.LOOP", XC.L], ["B.FX", XC.FX]];
/* the kick's parts by name (ED_INFO's map), the numbers mode X uses when the FM-1 gives none */
const XKP = { MIX: 0, SUB: 1, "SUB FX": 2, PUNCH: 3, CLICK: 7, MACRO: 9, OUT: 10, DISTO: 15, "DISTO +": 16, SCREAM: 17,
  SYNTH: 18, TAIL: 28, PRESET: 32, "PRE LOW": 35, "PRE MID": 36, "SUB SPLIT": 37, "PRE HIGH": 38, WRECK: 39, LOW: 40,
  MID: 41, HIGH: 42, "MB DRIVE": 43, HARMONICS: 44, "DRIVE ENV": 45 };
function xPart(name) {
  if (info) for (const s of info.sects) { const p = s.parts.find((x) => x.name === name); if (p) return p.p; }
  return XKP[name] !== undefined ? XKP[name] : -1;
}

/* ---------------------------------------------------------------- a group of four round knobs over one address */
class XPanel extends Panel {
  async read() {
    if (!out) return;
    try {
      const r = await knobReq(this.addr, 0, 0);
      if (r.code) { if (this.x) this.x.none(true); return; }
      if (this.want0 !== undefined && r.ks.pa !== this.want0) { if (this.x) this.x.none(true, this.oldMsg); return; }
      if (this.x) this.x.none(false);
      this.show(r.ks);
    } catch (e) { /* lostLink says it */ }
  }
}
class XKnobs {
  constructor(parent, addr, title, opt = {}) {
    this.opt = opt;
    this.el = h("div", "xg" + (opt.cls ? " " + opt.cls : ""), `${title ? `<div class="xgh"><i></i><b>${esc(title)}</b><span class="xgsub"></span></div>` : ""}<div class="xks"></div>`);
    if (opt.col) this.el.style.setProperty("--xc", opt.col);
    parent.appendChild(this.el);
    this.p = new XPanel(addr, title, { headless: true, all: true, okey: opt.okey || (() => ""), onShow: () => this.paint(), onTurn: opt.onTurn });
    this.p.x = this;
    if (opt.want0 !== undefined) { this.p.want0 = opt.want0; this.p.oldMsg = opt.oldMsg; }
    this.box = this.el.querySelector(".xks");
    this.k = [0, 1, 2, 3].map((i) => this.knob(i));
    view.panels.push(this.p);
    xOwn(this.p);
  }
  none(on, msg) {
    this.el.classList.toggle("xnone", on);
    const s = this.el.querySelector(".xgsub");
    if (s) s.textContent = on ? msg || "NOT ON THIS FM-1" : "";
  }
  knob(i) {
    const e = h("div", "xk", `<svg viewBox="0 0 44 44" aria-hidden="true"><path class="tr"/><path class="ar"/><line class="pt" x1="22" y1="22" x2="22" y2="8"/></svg><span class="xn"></span><button class="xv" tabindex="-1"></button>`);
    e.tabIndex = 0; e.setAttribute("role", "slider");
    this.box.appendChild(e);
    const p = this.p, svg = e.querySelector("svg");
    let y0 = null, c0 = 0, acc = 0;
    svg.addEventListener("pointerdown", (ev) => {
      if (ev.button || !p.ks || !p.ks[i]) return;
      ev.preventDefault();
      const r = p.info(i);
      y0 = ev.clientY; acc = 0; c0 = r.n > 1 ? (p.loc[i] !== null ? p.loc[i] : r.cur) : 0;
      dragging = true; svg.setPointerCapture(ev.pointerId); e.focus();
    });
    svg.addEventListener("pointermove", (ev) => {
      if (y0 === null) return;
      const r = p.info(i), dy = y0 - ev.clientY;
      if (r.n > 1) {                         /* (a list: 180 px from end to end, at most 22 px a value) */
        const px = clamp(180 / r.n, 4, 22), j = clamp(c0 + Math.round(dy / px), 0, r.n - 1);
        const cur = p.loc[i] !== null ? p.loc[i] : r.cur;
        if (j !== cur) p.go(i, j);
      } else {
        const n = Math.trunc((dy - acc) / 6);
        if (n) { acc += n * 6; p.turn(i, n); }
      }
    });
    const up = () => { y0 = null; dragging = false; };
    svg.addEventListener("pointerup", up); svg.addEventListener("pointercancel", up);
    svg.addEventListener("dblclick", () => { const r = p.info(i); if (r.off >= 0) p.go(i, r.off); else if (r.centre >= 0) p.go(i, r.centre); });
    e.querySelector(".xv").onclick = (ev) => { const r = p.info(i); if (r.n > 2) p.menu(i, ev.currentTarget); else p.turn(i, 1); };
    e.addEventListener("keydown", (ev) => {
      const m = ev.shiftKey ? 5 : 1;
      if (ev.key === "ArrowUp" || ev.key === "ArrowRight") p.turn(i, m);
      else if (ev.key === "ArrowDown" || ev.key === "ArrowLeft") p.turn(i, -m);
      else return;
      ev.preventDefault(); ev.stopPropagation();
    });
    return e;
  }
  paint() {
    const p = this.p;
    if (!p.ks) return;
    p.ks.forEach((k, i) => {
      const e = this.k[i];
      if (!k.name || (this.opt.hide && this.opt.hide(k, i))) { e.classList.add("xoff"); return; }
      e.classList.remove("xoff");
      const r = p.info(i), cur = p.loc[i] !== null && r.n > 1 ? p.loc[i] : r.cur;
      const text = r.n > 1 && cur >= 0 ? r.v[cur] : k.text;
      let t = -1, from = 0;
      if (r.n > 1 && cur >= 0) { t = Panel.frac(r, cur); if (r.off >= 0) from = Panel.frac(r, r.off); if (r.centre >= 0) from = Panel.frac(r, r.centre); }
      else if (k.bar !== null) { t = clamp(p.loc[i] !== null ? p.loc[i] : k.bar, 0, 1); from = k.bip ? 0.5 : 0; }
      e.querySelector(".xn").textContent = k.name;
      e.querySelector(".xv").textContent = text;
      e.classList.toggle("isoff", r.off >= 0 ? cur === r.off : OFFS.includes(String(text).trim()));
      e.classList.toggle("busy", !!(p.knobs[i] && p.knobs[i].classList.contains("busy")));
      e.setAttribute("aria-label", (p.title || "") + " " + k.name);
      e.setAttribute("aria-valuetext", text);
      const A = (f) => (-135 + 270 * f) * Math.PI / 180, R = 16, pt = (f) => [22 + R * Math.sin(A(f)), 22 - R * Math.cos(A(f))];
      const arc = (a, b) => { if (b - a < 0.002) return ""; const [x0, y0] = pt(a), [x1, y1] = pt(b); return `M${x0.toFixed(2)} ${y0.toFixed(2)}A${R} ${R} 0 ${(b - a) * 270 > 180 ? 1 : 0} 1 ${x1.toFixed(2)} ${y1.toFixed(2)}`; };
      e.querySelector(".tr").setAttribute("d", arc(0, 1));
      e.querySelector(".ar").setAttribute("d", t < 0 ? "" : arc(Math.min(from, t), Math.max(from, t)));
      const ln = e.querySelector(".pt");
      ln.style.display = t < 0 ? "none" : "";
      if (t >= 0) { const a = A(t); ln.setAttribute("x2", (22 + 13 * Math.sin(a)).toFixed(2)); ln.setAttribute("y2", (22 - 13 * Math.cos(a)).toFixed(2)); }
    });
    if (this.opt.onShow) this.opt.onShow(p.ks, this);
  }
}
/* a setting as VST-X's header selectors: its name, ‹ the value ›, the value dragged sideways */
function xSel(parent, p, i, label) {
  const e = h("div", "xsel", `<span class="n">${esc(label)}</span><button aria-label="${esc(label)} down">‹</button><span class="v" role="slider" tabindex="0">—</span><button aria-label="${esc(label)} up">›</button>`);
  parent.appendChild(e);
  const [a, b] = e.querySelectorAll("button"), v = e.querySelector(".v");
  a.onclick = (ev) => p.turn(i, ev.shiftKey ? -5 : -1); b.onclick = (ev) => p.turn(i, ev.shiftKey ? 5 : 1);
  let x0 = null, acc = 0;
  v.addEventListener("pointerdown", (ev) => { x0 = ev.clientX; acc = 0; dragging = true; v.setPointerCapture(ev.pointerId); });
  v.addEventListener("pointermove", (ev) => { if (x0 === null) return; const n = Math.trunc((ev.clientX - x0 - acc) / 5); if (n) { acc += n * 5; p.turn(i, n); } });
  v.addEventListener("pointerup", () => { x0 = null; dragging = false; });
  v.addEventListener("dblclick", () => { const r = p.info(i); if (r.off >= 0) p.go(i, r.off); else if (r.centre >= 0) p.go(i, r.centre); });
  v.addEventListener("keydown", (ev) => { if (ev.key === "ArrowRight" || ev.key === "ArrowUp") p.turn(i, 1); else if (ev.key === "ArrowLeft" || ev.key === "ArrowDown") p.turn(i, -1); else return; ev.preventDefault(); });
  return { paint() { const k = p.ks && p.ks[i]; if (!k) return; const r = p.info(i), cur = p.loc[i] !== null && r.n > 1 ? p.loc[i] : r.cur; v.textContent = r.n > 1 && cur >= 0 ? r.v[cur] : k.text; e.title = k.name; } };
}

/* ---------------------------------------------------------------- the floating windows */
const xOwned = new Set();                    /* (the panels of the window being built: closed with it) */
let xBuilding = null;
function xOwn(p) { if (xBuilding) xBuilding.panels.push(p); }
const XWINS = {};
function xWinClose(name) {
  const w = XWINS[name];
  if (!w) return;
  view.panels = view.panels.filter((p) => !w.panels.includes(p));
  w.el.remove();
  delete XWINS[name];
  document.querySelectorAll(`[data-xwin="${CSS.escape(name)}"]`).forEach((b) => b.setAttribute("aria-pressed", "false"));
}
function xWinCloseAll() { Object.keys(XWINS).forEach(xWinClose); }
let xZ = 40;
function xWinOpen(name, toggle = true) {
  if (XWINS[name]) { if (toggle) { xWinClose(name); return; } XWINS[name].el.style.zIndex = ++xZ; return; }
  const def = XDEF[name];
  if (!def || !view || view.id !== "x") return;
  const n = Object.keys(XWINS).length;
  const el = h("div", "xwin", `<div class="xwt"><b>${esc(def.title || name)}</b><span class="xws">${esc(def.sub || "")}</span><button class="xwx" aria-label="Close">✕</button></div><div class="xwb"></div>`);
  el.style.width = (def.w || 640) + "px";
  el.style.left = Math.max(8, Math.min(innerWidth - (def.w || 640) - 8, 120 + 34 * n)) + "px";
  el.style.top = Math.max(80, Math.min(innerHeight - 200, 110 + 30 * n)) + "px";
  el.style.zIndex = ++xZ;
  document.body.appendChild(el);
  const w = { el, panels: [], body: el.querySelector(".xwb"), name };
  XWINS[name] = w;
  el.querySelector(".xwx").onclick = () => xWinClose(name);
  el.addEventListener("pointerdown", () => { el.style.zIndex = ++xZ; });
  const bar = el.querySelector(".xwt");
  let d = null;
  bar.addEventListener("pointerdown", (e) => { if (e.target.closest("button")) return; d = [e.clientX - el.offsetLeft, e.clientY - el.offsetTop]; bar.setPointerCapture(e.pointerId); });
  bar.addEventListener("pointermove", (e) => { if (!d) return; el.style.left = clamp(e.clientX - d[0], -el.offsetWidth + 80, innerWidth - 80) + "px"; el.style.top = clamp(e.clientY - d[1], 0, innerHeight - 40) + "px"; });
  bar.addEventListener("pointerup", () => { d = null; });
  w.fill = () => {
    view.panels = view.panels.filter((p) => !w.panels.includes(p));
    w.panels = []; w.body.innerHTML = "";
    xBuilding = w;
    try { def.build(w.body, w); } finally { xBuilding = null; }
    xRead(w.panels);
  };
  w.fill();
  document.querySelectorAll(`[data-xwin="${CSS.escape(name)}"]`).forEach((b) => b.setAttribute("aria-pressed", "true"));
}
async function xRead(list) { for (const p of list) { if (!view || view.id !== "x") return; await p.read(); } }
/* the groups: [title, address, okey] */
const kG = (name) => { const p = xPart(name); return p < 0 ? null : [name, { t: "k", snd: 0, part: p }, (n) => `K|${name}|${n}`, layerCol(name) || "var(--amber)"]; };
const pG = (title, pg, a, key, col) => [title, { t: "p", pg, a: a || 0 }, key ? (n) => `P|${key}|${n}` : () => "", col || "var(--amber)"];
function xGroups(box, list, opt = {}) {
  const g = h("div", "xgs" + (opt.cols ? " c" + opt.cols : ""));
  box.appendChild(g);
  return list.filter(Boolean).map(([t, a, k, c, o]) => new XKnobs(g, a, t, { okey: k, col: c, onTurn: opt.onTurn, ...(o || {}) }));
}
/* a sound's picture in a window (ED_X 7: 0 the kick, 1..3 a drum) */
function xPic(box, what, ms, cls = "") {
  const cv = h("canvas", "xpic " + cls);
  box.appendChild(cv);
  const o = { cv, cols: null, what, ms };
  o.read = async () => { if (!out) return; if (busyNow()) { clearTimeout(o.t); o.t = setTimeout(o.read, SETTLE); return; } try { const r = await ask(13, [7, o.what, o.ms & 255, o.ms >> 8]); o.cols = colsOf(r.data, 2, 240); o.paint(); } catch (e) { /* lost */ } };
  o.later = () => { clearTimeout(o.t); o.t = setTimeout(o.read, SETTLE + 100); };
  o.paint = () => { if (o.cols && cv.isConnected) drawRGB(cv, o.cols, { after: (g, W, H, dpr) => { g.fillStyle = "rgba(232,227,216,.4)"; g.font = `600 ${9 * dpr}px "Barlow Condensed", sans-serif`; g.fillText(o.ms >= 1000 ? o.ms / 1000 + " S" : o.ms + " MS", W - 40 * dpr, H - 5 * dpr); } }); };
  return o;
}
function xTabs(box, names, cur, fn) {
  const t = h("div", "xtabs");
  t.innerHTML = names.map((n, i) => `<button data-i="${i}"${i === cur ? ' aria-pressed="true"' : ""}>${esc(n)}</button>`).join("");
  t.querySelectorAll("button").forEach((b) => { b.onclick = () => fn(+b.dataset.i); });
  box.appendChild(t);
}
const xKickSect = { i: 1 };
const xDrumSect = [1, 1, 1];
function xEqWin(pre) {
  return { title: pre ? "PRE EQ" : "KICK EQ", sub: pre ? "BEFORE THE DISTORTION" : "AFTER THE DISTORTION", w: 720, build(box, w) {
    const gr = h("div", "xeq vgraph");
    box.appendChild(gr);
    const pn = { gEl: gr };
    const names = pre ? ["PRE LOW", "PRE MID", "PRE HIGH"] : ["LOW", "MID", "HIGH"];
    const pic = { later() {} };
    xGroups(box, names.map(kG), { cols: 3, onTurn: () => pic.later() }).forEach((x) => { x.opt.onShow = () => eqView(pn, pre); });
  } };
}
function xDrumWin(d) {
  return { title: DRUMN[d], sub: "EVERY PART OF THE " + DRUMN[d] + " MENU", w: 860, build(box, w) {
    const pic = xPic(box, d + 1, 400);
    const secs = PSECT[d];
    xTabs(box, secs.map((s) => s[0] === "P" ? "PRESET" : s[0]), xDrumSect[d], (i) => { xDrumSect[d] = i; w.fill(); });
    const s = secs[xDrumSect[d]] || secs[0], list = [];
    for (let pg = s[1]; pg < s[1] + s[2]; pg++) { const name = PPAGE[d][pg] || ""; list.push([name, { t: "k", snd: d + 1, part: pg }, (n) => `${DRK[d]}|${name}|${n}`, XLANE[d + 1][1]]); }
    xGroups(box, list, { cols: Math.min(3, list.length), onTurn: () => pic.later() });
    pic.read();
  } };
}
const XDEF = {
  KICK: { title: "KICK", sub: "EVERY PART OF THE KICK MENU", w: 900, build(box, w) {
    const pic = xPic(box, 0, 700);
    const sects = info ? info.sects : [];
    if (!sects.length) { box.appendChild(h("p", "hint", "Connect the FM-1 first.")); return; }
    if (xKickSect.i >= sects.length) xKickSect.i = 0;
    xTabs(box, sects.map((s) => s.name), xKickSect.i, (i) => { xKickSect.i = i; w.fill(); });
    const s = sects[xKickSect.i];
    pic.ms = autoMs(s.name);
    if (s.name === "FX1" || s.name === "FX2") {
      const p = s.parts[0];
      xFxSlot(box, { t: "k", snd: 0, part: p.p, fxp: 0 }, s.name, () => pic.later());
    } else xGroups(box, s.parts.map((p) => [p.name, { t: "k", snd: 0, part: p.p }, (n) => `K|${p.name}|${n}`, layerCol(p.name) || "var(--amber)"]), { cols: 3, onTurn: () => pic.later() });
    pic.read();
  } },
  "PRE EQ": xEqWin(true),
  "KICK EQ": xEqWin(false),
  DISTO: { title: "DISTO", sub: "THE DISTORTIONS, THEIR TAIL", w: 900, build(box) {
    const dt = h("div", "dtype xdt", `<b></b><canvas></canvas><small>IN &gt; OUT</small>`);
    box.appendChild(dt);
    xGroups(box, ["DISTO", "DISTO +", "SCREAM", "WRECK", "MB DRIVE", "TAIL"].map(kG), { cols: 3 }).forEach((x) => {
      if (x.p.title === "DISTO +") x.opt.onShow = (ks) => { const t = ks.find((k) => k.name === "TYPE"), d = ks.find((k) => k.name === "DRIVE"); if (t) drawDtype(dt, t.text, d ? d.text : "0"); };
    });
  } },
  SUB: { title: "SUB", sub: "THE LOW END, SPLIT OFF", w: 760, build(box) { xGroups(box, ["SUB SPLIT", "SUB", "SUB FX"].map(kG), { cols: 3 }); } },
  SCULPT: { title: "SCULPT", sub: "HARMONICS AND THE DRIVE IN TIME", w: 560, build(box) { xGroups(box, ["HARMONICS", "DRIVE ENV"].map(kG), { cols: 2 }); } },
  SNARE: xDrumWin(0), HAT: xDrumWin(1), CLAP: xDrumWin(2),
  "BRK MIX": { title: "BRK MIX", sub: "THE BREAK'S KICKS, SNARES, HATS", w: 340, build(box) { xGroups(box, [pG("BREAK MIX", PG.MIX, 5, "MIX|BRK MIX", XC.S)]); } },
  CHAOS: { title: "CHAOS", sub: "THE BREAK VARIED, THE SAME EVERY LOOP", w: 900, build(box) {
    const old = "THE FM-1'S PART: UPDATE THE FM-1";
    xGroups(box, [["CHAOS", "CHAOS"], ["CHAOS+", "CHAOS+"], ["SHRED", "SHRED"]].map(([t, k], j) => [t, { t: "p", pg: PG_CHAOS, a: j + 1 }, (n) => `P|LIVE|${k}|${n}`, XC.C, { want0: j + 1, oldMsg: old }]), { cols: 3 });
  } },
  SPLIT: { title: "SPLIT", sub: "A BAR OF THIS BREAK, A BAR OF ANOTHER", w: 620, build(box) {
    xGroups(box, [["SPLIT", "SPLIT"], ["SPLIT+", "SPL+"]].map(([t, k], j) => [t, { t: "p", pg: PG_SPLIT, a: j + 1 }, (n) => `P|LIVE|${k}|${n}`, XC.H, { want0: j + 1, oldMsg: "THE FM-1'S PART: UPDATE THE FM-1" }]), { cols: 2 });
  } },
  BREAK: { title: "BREAK SET", sub: "THE BREAK, ITS TIME, THE GENERATOR", w: 900, build(box) {
    xGroups(box, [pG("BREAK", PG.GLOBAL, 1, "SOUNDS|BREAK"), pG("DISPLAY", PG.HSET, 0, "SYSTEM|DISPLAY"), pG("PERFORM", PG.HOME, 0, "LIVE|PERFORM"), pG("GENERATOR", PG.GEN, 0, "LIVE|GENERATOR")], { cols: 2 });
  } },
  BUILD: { title: "BUILD & DROP", sub: "THE BUILD, THE DROP, WHAT COMES AFTER", w: 900, build(box) {
    const r = h("div", "xrowb", `<button class="go" data-a="drop">DROP</button><button data-a="c">COPY DROP</button><button data-a="p">PASTE DROP</button><span class="hint">DROP: the build, then the drop at the loop's end (SEL + ENV on the FM-1).</span>`);
    box.appendChild(r);
    r.querySelector('[data-a="drop"]').onclick = () => viewReq(6, 2).then(() => pollModel(true)).catch(() => {});
    r.querySelector('[data-a="c"]').onclick = () => viewReq(9, 1, 4).catch(() => {});
    r.querySelector('[data-a="p"]').onclick = () => viewReq(9, 2, 4).then(() => xRead(XWINS.BUILD ? XWINS.BUILD.panels : [])).catch(() => {});
    xGroups(box, [pG("DROP", PG.TRACK, 2, "SONG|DROP", XC.K), pG("BUILD", PG.TRACK, 4, "SONG|BUILD", XC.S), pG("BUILD BRK", PG.TRACK, 6, "SONG|BUILD BRK", XC.H)], { cols: 3 });
  } },
  ARP: { title: "ARP", sub: "THE SIXTEEN EFFECTS", w: 760, build(box, w) {
    const g = h("div", "xarp");
    box.appendChild(g);
    for (let i = 0; i < 16; i++) {
      const b = h("button", "ap", `<b>${esc(nm(2, i, "FX " + (i + 1)))}</b><span class="am"><i></i></span>`);
      b.addEventListener("pointerdown", (e) => {
        e.preventDefault();
        if (!(M && M.dom === "ARP" && tabNow() === "ARP")) { toast("The ARP pads play on the FM-1's ARP page: ARP ON THE FM-1 first."); return; }
        b.classList.add("down"); keyHand(WKEY[i], 1);
        const up = () => { b.classList.remove("down"); keyHand(WKEY[i], 0); soon(80); window.removeEventListener("pointerup", up); };
        window.addEventListener("pointerup", up);
      });
      g.appendChild(b);
    }
    const r = h("div", "xrowb", `<button data-a="arp">ARP ON THE FM-1</button><span class="hint">Its pads are the FM-1's white keys on its ARP page.</span>`);
    box.appendChild(r);
    r.querySelector("button").onclick = () => tap(B.ARP);
    xGroups(box, [pG("ARP", PG.OVL, 0, "ARP|ARP", XC.C)]);
    w.read = async () => {
      try {
        const d = await viewReq(2);
        if (d[1] !== 2) return;
        const on = d[2] | d[3] << 8, last = d[6];
        g.querySelectorAll(".ap").forEach((b, i) => { b.classList.toggle("on", !!(on >> i & 1)); b.classList.toggle("last", i === last); b.querySelector(".am i").style.width = clamp(d[8 + i], 0, 100) + "%"; });
      } catch (e) { /* lost */ }
    };
    w.read();
  } },
  DUCK: { title: "DUCK", sub: "THE KICK PUSHING THE REST DOWN", w: 620, build(box) { xGroups(box, [pG("DYNAMICS", PG.MIX, 3, "MIX|DYNAMICS"), pG("ROUTING", PG.MIX, 1, "MIX|ROUTING")], { cols: 2 }); } },
  CROSS: { title: "CROSS", sub: "THE KICK'S ATTACK UNDER A BREAK SNARE", w: 340, build(box) { xGroups(box, [pG("CROSS", PG.MIX, 6, "MIX|CROSS", XC.S)]); } },
  FILTER: { title: "FILTER", sub: "THE BREAK'S AND THE DRUMS' FILTERS", w: 620, build(box) { xGroups(box, [pG("PERFORM", PG.HOME, 0, "LIVE|PERFORM", XC.H), pG("FILTERS", PG.MIX, 4, "MIX|FILTERS", XC.H)], { cols: 2 }); } },
  MASTER: { title: "MASTER", sub: "LEVELS, MASTER, ROUTING, DYNAMICS", w: 620, build(box) { xGroups(box, [pG("LEVELS", PG.MIX, 0, "MIX|LEVELS"), pG("MASTER", PG.MIX, 2, "MIX|MASTER"), pG("ROUTING", PG.MIX, 1, "MIX|ROUTING"), pG("DYNAMICS", PG.MIX, 3, "MIX|DYNAMICS")], { cols: 2 }); } },
  FX: { title: "FX", sub: "THE CHAIN'S FOUR SLOTS", w: 1040, build(box) {
    const g = h("div", "xgs c4");
    box.appendChild(g);
    for (let s = 0; s < 4; s++) xFxSlot(g, { t: "p", pg: PG.FX, a: s, b: 0 }, "FX " + (s + 1));
  } },
};
/* an effect slot: its effect ‹ ›, ON, its pages (MAIN MORE MOD), the page's four knobs */
function xFxSlot(parent, base, label, onTurn) {
  const e = h("div", "xfx", `<div class="xfh"><span class="lab">${esc(label)}</span><button class="pv" aria-label="Effect before">‹</button><b class="fn">—</b><button class="nx" aria-label="Next effect">›</button><button class="pw">ON</button></div><div class="xfp"></div><div class="xfk"></div>`);
  parent.appendChild(e);
  const st = { page: 0, name: "" };
  const addr = () => { const a = { ...base }; if (a.t === "k") a.fxp = st.page; else a.b = st.page; return a; };
  const g = new XKnobs(e.querySelector(".xfk"), addr(), "", { onTurn, okey: (n) => `FX|${st.name}|${st.page}|${n}`, col: XC.FX,
    onShow: (ks) => {
      const f = ks.fx;
      if (!f) return;
      st.name = f.name; st.on = f.on;
      e.querySelector(".fn").textContent = f.name;
      const pw = e.querySelector(".pw");
      pw.textContent = f.name === "EMPTY" ? "EMPTY" : f.on ? "ON" : "BYPASS"; pw.setAttribute("aria-pressed", String(f.on && f.name !== "EMPTY"));
      e.classList.toggle("off", !f.on || f.name === "EMPTY");
      const pp = e.querySelector(".xfp"), sig = f.pages.join(",") + "|" + st.page;
      if (pp.dataset.sig !== sig) {
        pp.dataset.sig = sig;
        pp.innerHTML = f.pages.length > 1 ? f.pages.map((n, m) => `<button data-m="${m}"${m === st.page ? ' aria-pressed="true"' : ""}>${esc(n || "MAIN")}</button>`).join("") : "";
        pp.querySelectorAll("button").forEach((b) => { b.onclick = () => { st.page = +b.dataset.m; g.p.addr = addr(); g.p.read(); }; });
      }
    } });
  const again = () => setTimeout(() => { st.page = 0; g.p.addr = addr(); g.p.read(); }, 450);
  e.querySelector(".pv").onclick = () => { g.p.turn(4, -1); again(); };
  e.querySelector(".nx").onclick = () => { g.p.turn(4, 1); again(); };
  e.querySelector(".pw").onclick = () => { g.p.turn(5, st.on ? -1 : 1); setTimeout(() => g.p.read(), 400); };
  return g;
}

/* ---------------------------------------------------------------- the page */
const xs = { win: 0, sel: { k: "brk", r: 4, i: 0 }, bq: null, roles: [], rolesFor: -1, bqAt: 0, kpre: "" };
function xParseBq(d) {
  if (!d || d[1] !== 8) return null;
  const q = { off: d[2], cur: d[3], row: d[4], name: str(d, 5, 12), fxsel: d[17], fxn: d[18], n: [], head: [], st: [[], [], [], [], []], mark: [] };
  let k = 19;
  for (let l = 0; l < 5; l++) { q.n.push(d[k] || 16); q.head.push(d[k + 1] === 255 ? -1 : d[k + 1]); k += 2; }
  for (let l = 0; l < 4; l++) { for (let s = 0; s < 64; s++) q.st[l].push(d[k + (s >> 3)] >> (s & 7) & 1); k += 8; }
  for (let s = 0; s < 64; s++) { q.st[4].push(d[k + s]); q.mark.push(d[k + 64 + s] ? String.fromCharCode(d[k + 64 + s]) : ""); }
  return q;
}
async function xBq(op = 0, a = 0, b = 0, c = 0) {
  if (!out) return;
  try { xs.bq = xParseBq(await viewReq(8, op, a, b, c)); xs.bqAt = performance.now(); if (view && view.id === "x") view.draw(); } catch (e) { /* lost */ }
}
async function xRoles() {
  try { const d = await viewReq(4); if (d[1] === 4) { xs.roles = [...d.subarray(186, 186 + d[4])]; xs.rolesFor = S.brk; } } catch (e) { /* lost */ }
}
defView({ id: "x", title: "Studio X", every: 3000,
  render(root) {
    root.classList.add("xview");
    const top = h("div", "xtop");
    root.appendChild(top);
    const sels = h("div", "xsels");
    top.appendChild(sels);
    this.hp = new XPanel({ t: "p", pg: PG.HOME }, "PERFORM", { headless: true, okey: (n) => `P|LIVE|PERFORM|${n}`, onShow: () => (this.sels || []).forEach((s) => s.paint()) });
    this.hs = new XPanel({ t: "p", pg: PG.HSET }, "DISPLAY", { headless: true, okey: (n) => `P|SYSTEM|DISPLAY|${n}`, onShow: () => (this.sels || []).forEach((s) => s.paint()) });
    view.panels.push(this.hp, this.hs);
    this.sels = [xSel(sels, this.hs, 3, "TIME"), xSel(sels, this.hp, 0, "GATE"), xSel(sels, this.hp, 1, "FLT"), xSel(sels, this.hp, 2, "DRUMS")];
    const ch = h("div", "xchips");
    ch.innerHTML = ["SPLIT", "CHAOS", "BRK MIX", "BUILD", "ARP", "BREAK"].map((n) => `<button data-xwin="${n}">${n === "BREAK" ? "BREAK SET" : n}</button>`).join("");
    top.appendChild(ch);
    const ks = h("div", "xkick", `<span class="n">KICK</span><button aria-label="Kick before">‹</button><b id="xKn">—</b><button aria-label="Next kick">›</button><span class="pre" id="xKp"></span>`);
    top.appendChild(ks);
    const [kb, kn] = ks.querySelectorAll("button");
    kb.onclick = () => act(1, (S.kslot + 19) % 20).then(() => poll(true));
    kn.onclick = () => act(1, (S.kslot + 1) % 20).then(() => poll(true));
    /* the break, its slices and their roles */
    const bw = h("div", "xbrk", `<div class="xbh"><b id="xBn">—</b><span id="xBi"></span><span class="sp"></span><span class="lab">A CLICK: THE SLICE</span></div><canvas id="xBw"></canvas><canvas id="xBr"></canvas>`);
    root.appendChild(bw);
    $("xBw").addEventListener("pointerdown", (e) => {
      if (!brkSlices.length) return;
      const b = e.currentTarget.getBoundingClientRect(), c = (e.clientX - b.left) / b.width * 240;
      let s = 0; brkSlices.forEach((x, i) => { if (x <= c) s = i; });
      if (s > 15) return;
      keyHand(WKEY[s], 1); setTimeout(() => keyHand(WKEY[s], 0), 160);
    });
    /* the pattern bar */
    const pb = h("div", "xpbar", `<span class="lab">PATTERN</span><button data-a="pp" aria-label="Pattern before">‹</button><b id="xPn">P1</b><button data-a="pn" aria-label="Next pattern">›</button>
      <span class="lab">BRK SEQ</span><button data-a="bp" aria-label="BRK SEQ pattern before">‹</button><b id="xBq">—</b><button data-a="bn" aria-label="Next BRK SEQ pattern">›</button><button data-a="bo" id="xBo">ON</button>
      <span class="sp"></span><span class="lab">BARS</span><button data-a="w0">1-2</button><button data-a="w1">3-4</button><button data-a="un">UNDO</button>`);
    root.appendChild(pb);
    pb.addEventListener("click", (e) => {
      const b = e.target.closest("button"); if (!b) return;
      const a = b.dataset.a, sq0 = sq || { pat: S.pat };
      if (a === "pp") seqOp(5, (sq0.pat + 63) % 64, 0, 0, 0);
      else if (a === "pn") seqOp(5, (sq0.pat + 1) % 64, 0, 0, 0);
      else if (a === "bp") xBq(2, 0, 0, -1);
      else if (a === "bn") xBq(2, 0, 0, 1);
      else if (a === "bo") xBq(5);
      else if (a === "w0" || a === "w1") { xs.win = +a[1]; this.draw(); }
      else if (a === "un") seqOp(6, 0, 0, 0, 0);
    });
    /* the grid */
    const gw = h("div", "xgrid", `<div id="xG" role="grid" aria-label="The pattern: the break, BRK SEQ, the drums"></div>`);
    root.appendChild(gw);
    $("xG").addEventListener("click", (e) => this.gridClick(e, false));
    $("xG").addEventListener("contextmenu", (e) => { e.preventDefault(); this.gridClick(e, true); });
    /* the black keys and the step's settings */
    const mid = h("div", "xmid", `<div class="xpads" id="xPads"></div><div class="xinsp" id="xIn"></div>`);
    root.appendChild(mid);
    for (let j = 0; j < 12; j++) {
      const b = h("button", "xpad" + (j === 11 ? " rec" : ""), `<b>${j === 11 ? "REC" : j + 1}</b><small></small>`);
      b.dataset.j = j;
      const key = j === 11 ? "b" + B.REC : "k" + BKEY[j];
      b.addEventListener("pointerdown", (e) => {
        e.preventDefault(); b.classList.add("down"); padOut(key, 1);
        const up = () => { b.classList.remove("down"); padOut(key, 0); window.removeEventListener("pointerup", up); };
        window.addEventListener("pointerup", up);
      });
      $("xPads").appendChild(b);
    }
    $("xIn").addEventListener("click", (e) => { const b = e.target.closest("button"); if (b) this.insp(b, e.shiftKey ? 5 : 1); });
    /* the foot: KICK, DRUMS, MIX */
    const foot = h("div", "xfoot");
    root.appendChild(foot);
    const kc = h("div", "xcard xkc", `<div class="xch"><i style="background:${XC.K}"></i><b>KICK</b><span class="sub" id="xKs">—</span></div><div class="xkpic"></div>
      <div class="xchips sm">${["EDIT", "PRE EQ", "KICK EQ", "DISTO", "SUB", "SCULPT"].map((n) => `<button data-xwin="${n === "EDIT" ? "KICK" : n}">${n}</button>`).join("")}<button data-a="kc">COPY</button><button data-a="kp">PASTE</button><button data-a="kh" class="go">LISTEN</button></div><div class="xkk"></div>`);
    foot.appendChild(kc);
    this.kpic = xPic(kc.querySelector(".xkpic"), 0, 400, "sm");
    kc.querySelector('[data-a="kc"]').onclick = () => viewReq(9, 1, 0).then(() => pollModel(true)).catch(() => {});
    kc.querySelector('[data-a="kp"]').onclick = () => viewReq(9, 2, 0).then(() => { this.kickChanged(); pollModel(true); }).catch(() => {});
    kc.querySelector('[data-a="kh"]').onclick = () => act(2, 0);
    const kk = kc.querySelector(".xkk");
    this.kgs = xGroups(kk, [["LAYERS", { t: "k", snd: 0, part: xPart("MIX") }, (n) => `K|MIX|${n}`, XC.K], kG("DISTO")], { cols: 2, onTurn: () => this.kpic.later() });
    this.kpreP = new XPanel({ t: "k", snd: 0, part: xPart("PRESET") }, "PRESET", { headless: true, okey: (n) => `K|PRESET|${n}`, onShow: (k) => { xs.kpre = (k[0] && k[0].text) || ""; $("xKp").textContent = xs.kpre; $("xKs").textContent = "KICK " + (S.kslot + 1) + (xs.kpre ? " · " + xs.kpre : ""); } });
    view.panels.push(this.kpreP);
    const dc = h("div", "xcard xdc" + (CU & 1 ? " hidden" : ""), `<div class="xch"><i style="background:${XC.S}"></i><b>DRUMS</b><span class="sub">PRESET · FX · LEVEL · DECAY</span></div><div class="xdr"></div>`);
    foot.appendChild(dc);
    this.dpics = [];
    for (let d = 0; d < (CU & 1 ? 0 : 3); d++) {   /* (a CUSTOM without the drums: none) */
      const r = h("div", "xdrow", `<div class="xdn" style="--xc:${XLANE[d + 1][1]}"><b>${DRUMN[d]}</b><div class="xdb"><button data-xwin="${DRUMN[d]}">EDIT</button><button data-a="c">COPY</button><button data-a="p">PASTE</button><button data-a="h" aria-label="Listen">▶</button></div></div><div class="xdp"></div><div class="xdk"></div>`);
      dc.querySelector(".xdr").appendChild(r);
      this.dpics.push(xPic(r.querySelector(".xdp"), d + 1, 400, "xs"));
      r.querySelector('[data-a="c"]').onclick = () => viewReq(9, 1, d + 1).catch(() => {});
      r.querySelector('[data-a="p"]').onclick = () => viewReq(9, 2, d + 1).then(() => this.dpics[d].later()).catch(() => {});
      r.querySelector('[data-a="h"]').onclick = () => act(2, d + 1);
      new XKnobs(r.querySelector(".xdk"), { t: "k", snd: d + 1, part: 3 }, "", { okey: (n) => `${DRK[d]}|PRESET|${n}`, col: XLANE[d + 1][1], onTurn: () => this.dpics[d].later() });
    }
    const mc = h("div", "xcard xmc", `<div class="xch"><i style="background:${XC.H}"></i><b>MIX</b><span class="sub">THE LEVELS, THE WINDOWS</span></div>
      <div class="xchips sm">${["FX", "DUCK", "CROSS", "FILTER", "MASTER", "BRK MIX"].map((n) => `<button data-xwin="${n}">${n}</button>`).join("")}</div><div class="xmk"></div>`);
    foot.appendChild(mc);
    xGroups(mc.querySelector(".xmk"), [pG("LEVELS", PG.MIX, 0, "MIX|LEVELS", XC.H)]);
    root.addEventListener("click", (e) => { const b = e.target.closest("[data-xwin]"); if (b && root.contains(b)) xWinOpen(b.dataset.xwin); });
  },
  leave() { xWinCloseAll(); $("view").classList.remove("xview"); },
  kickChanged() { this.kpic.later(); xRead([...this.kgs.map((g) => g.p), this.kpreP]); Object.values(XWINS).forEach((w) => { if (["KICK", "PRE EQ", "KICK EQ", "DISTO", "SUB", "SCULPT"].includes(w.name)) xRead(w.panels); }); },
  async refresh(first) {
    try { sq = readSeq((await ask(11)).data); } catch (e) { return; }
    if (first || brkFor !== S.brk || !brkCols) await readBreakWave().catch(() => {});
    if (first || xs.rolesFor !== S.brk) await xRoles();
    await xBq();
    if (first) { await this.kpic.read(); for (const p of this.dpics) await p.read(); }
    this.draw(); this.wave();
  },
  tick() {                                    /* BRK SEQ's heads, while it plays; its pattern now and then */
    if (busyNow() || inflight) return;
    const every = S.playing ? 260 : 2000;
    if (performance.now() - xs.bqAt > every) xBq();
    Object.values(XWINS).forEach((w) => { if (w.read && performance.now() - (w.rAt || 0) > 400) { w.rAt = performance.now(); w.read(); } });
  },
  status(was) {
    if (was.pat !== S.pat || was.next !== S.next) { ask(11).then((r) => { sq = readSeq(r.data); this.draw(); xBq(); }).catch(() => {}); }
    else if (was.bar64 !== S.bar64 || was.bstep !== S.bstep || was.playing !== S.playing) this.head();
    if (was.brk !== S.brk) setTimeout(() => readBreakWave().then(xRoles).then(() => this.wave()).catch(() => {}), S.playing ? 2500 : 300);
    if (was.kslot !== S.kslot) this.kickChanged();
    $("xKn").textContent = String(S.kslot + 1);
  },
  model() {
    if (!M) return;
    document.querySelectorAll("#xPads .xpad").forEach((b) => {
      const j = +b.dataset.j;
      b.classList.toggle("on", !!(M.lit >> j & 1));
      if (j < 11) { b.querySelector("small").textContent = nm(0, M.fns[j], ""); b.title = `Black key ${j + 1}: ${nm(1, M.fns[j])}`; }
      else b.querySelector("small").textContent = M.locks & 8 ? "2ND SEL" : "RECORD";
    });
  },
  anim() { this.wave(); },
  redrawWaves() { this.wave(); if (this.kpic) this.kpic.paint(); (this.dpics || []).forEach((p) => p.paint()); },
  wave() {
    const cv = $("xBw"), rc = $("xBr");
    if (!cv || !brkCols) return;
    $("xBn").textContent = breakName(S.brk);
    $("xBi").textContent = `${brkSlices.length} SLICES · ${brkBars} BARS`;
    const pos = stepPos();
    drawRGB(cv, brkCols, { after: (g, W, H, dpr) => {
      g.font = `600 ${10 * dpr}px "Barlow Condensed", sans-serif`;
      brkSlices.forEach((s, i) => { const x = s / 240 * W; g.fillStyle = "rgba(255,255,255,.25)"; g.fillRect(x, 0, Math.max(1, dpr), H); g.fillStyle = "#e8dfcc"; g.fillText(String(i + 1), x + 3 * dpr, 12 * dpr); });
      for (let s = 0; s <= 32; s++) { g.fillStyle = s % 4 ? "rgba(255,255,255,.12)" : "rgba(255,255,255,.35)"; g.fillRect(s / 32 * W, H - (s % 4 ? 4 : 8) * dpr, dpr, (s % 4 ? 4 : 8) * dpr); }
      if (pos >= 0) { const x = pos / 32 * W; g.fillStyle = "#fff"; g.fillRect(x - dpr, 0, 2 * dpr, H); }
    } });
    const dpr = window.devicePixelRatio || 1, W = Math.round(rc.clientWidth * dpr), H = Math.round(rc.clientHeight * dpr);
    if (!W || !H) return;
    if (rc.width !== W || rc.height !== H) { rc.width = W; rc.height = H; }
    const g = rc.getContext("2d"), rh = H / 3;
    g.fillStyle = "#070706"; g.fillRect(0, 0, W, H);
    g.font = `700 ${9 * dpr}px "Barlow Condensed", sans-serif`;
    ["K", "S", "H"].forEach((n, j) => {
      brkSlices.forEach((s, i) => {
        if (!(xs.roles[i] >> j & 1)) return;
        const x0 = s / 240 * W, x1 = (i + 1 < brkSlices.length ? brkSlices[i + 1] : 240) / 240 * W;
        g.fillStyle = ROLEC[j]; g.fillRect(x0 + dpr, j * rh + dpr, Math.max(dpr, x1 - x0 - 2 * dpr), rh - 2 * dpr);
      });
      g.fillStyle = "rgba(232,227,216,.55)"; g.fillText(n, 3 * dpr, j * rh + rh - 2 * dpr);
    });
  },
  /* the grid: BREAK, B.KICK .. B.FX, KICK .. CLAP, the window's 32 steps */
  rows() {
    const R = [{ k: "brk", r: 4, name: "BREAK", col: "#e8e3d8" }];
    if (xs.bq) XBSQ.forEach(([n, c], l) => R.push({ k: "bsq", r: l, name: n, col: c }));
    XLANE.slice(0, DRN()).forEach(([n, c], r) => R.push({ k: "drum", r, name: n, col: c }));
    return R;
  },
  draw() {
    const G = $("xG");
    if (!G || !sq) return;
    $("xPn").textContent = "P" + (sq.pat + 1) + (sq.next !== 255 && sq.next !== sq.pat ? " › P" + (sq.next + 1) : "");
    const q = xs.bq;
    $("xBq").textContent = q ? q.name : "—";
    $("xBo").textContent = q && q.off ? "OFF" : "ON"; $("xBo").setAttribute("aria-pressed", String(!!q && !q.off));
    $("xKn").textContent = String(S.kslot + 1);
    document.querySelectorAll('.xpbar [data-a^="w"]').forEach((b) => b.setAttribute("aria-pressed", String(+b.dataset.a[1] === xs.win)));
    const w0 = xs.win * 32;
    let html = `<div class="xh"></div>`;
    for (let c = 0; c < 32; c++) html += `<div class="xh${c % 16 ? "" : " bar"}">${c % 16 ? (c % 4 ? "" : c % 16 + 1) : "BAR " + (xs.win * 2 + c / 16 + 1)}</div>`;
    for (const R of this.rows()) {
      let len, lenTxt, ctl = "";
      if (R.k === "brk") { len = 32; lenTxt = sq.slices + " SL"; }
      else if (R.k === "bsq") { len = q.n[R.r]; lenTxt = len; ctl = `<button data-len="${R.r}" data-d="-1" aria-label="${R.name} shorter">‹</button><button data-len="${R.r}" data-d="1" aria-label="${R.name} longer">›</button>`; }
      else { len = 16 * sq.bars[R.r]; lenTxt = len; ctl = `<button data-dlen="${R.r}" data-d="-1" aria-label="${R.name} shorter">‹</button><button data-dlen="${R.r}" data-d="1" aria-label="${R.name} longer">›</button>`; }
      const fm = R.k === "bsq" && q && (q.row >> 2) === R.r && q.row < 20;
      html += `<div class="xl${fm ? " fm1" : ""}${R.k === "bsq" ? " bsq" : ""}" style="--lc:${R.col}"><b>${esc(R.name)}</b><span class="ln">${lenTxt}</span>${ctl}</div>`;
      for (let c = 0; c < 32; c++) {
        const col = w0 + c;
        let i, echo, on, txt = "", cls = "xc" + (c % 4 === 0 ? " q" : "") + (c === 16 ? " b16" : "");
        if (R.k === "brk") {
          i = c; echo = false; const b = sq.brk[i];
          on = !!b.slice;
          txt = b.slice > 1 ? String(b.slice - 1) : b.slice === 1 ? "L" : "";
          if (b.pitch) txt += `<em>${signed(b.pitch, "")}</em>`;
          if (b.fl & 1) cls += " rev";
          if (b.fl >> 1 & 3) txt += `<em>x${(b.fl >> 1 & 3) + 1}</em>`;
        } else if (R.k === "bsq") {
          i = col % len; echo = col >= len;
          const v = q.st[R.r][i]; on = R.r === 4 ? v !== 0 : !!v;
          if (R.r === 4 && on) txt = esc(q.mark[i] || "•");
        } else {
          i = col % len; echo = col >= len;
          on = sqOn(R.r, i);
          const b = sbOf(R.r, i);
          if (on && (b & 3)) txt = "<i class='ht'>" + "|".repeat((b & 3) + 1) + "</i>";
          if (on && (b >> 2 & 7) && (b >> 2 & 7) < 6) cls += " cond";
          if (!R.r && sq.note[i]) txt += `<em>${signed(sq.note[i], "")}</em>`;
        }
        if (on) cls += " on";
        if (echo) cls += " echo";
        if (xs.sel.k === R.k && xs.sel.r === R.r && xs.sel.i === i && !echo) cls += " sel";
        html += `<div class="${cls}" data-k="${R.k}" data-r="${R.r}" data-i="${i}" style="--lc:${R.col}">${txt}</div>`;
      }
    }
    G.innerHTML = html;
    G.querySelectorAll("[data-len]").forEach((b) => { b.onclick = (e) => { e.stopPropagation(); xBq(4, +b.dataset.len * 4, 0, +b.dataset.d); }; });
    G.querySelectorAll("[data-dlen]").forEach((b) => { b.onclick = (e) => { e.stopPropagation(); seqOp(3, +b.dataset.dlen, 0, 3, +b.dataset.d); }; });
    this.head();
    this.inspector();
  },
  head() {
    const G = $("xG");
    if (!G || !sq) return;
    G.querySelectorAll(".xc.now").forEach((c) => c.classList.remove("now"));
    if (!S.playing) return;
    const lit = (sel, col) => { const c = G.querySelectorAll(sel)[col]; if (c) c.classList.add("now"); };
    if (S.bstep !== 255) lit('.xc[data-k="brk"]', S.bstep);
    const col = S.bar64 !== 255 ? (S.bar64 % 64) - xs.win * 32 : -1;
    if (col >= 0 && col < 32) for (let r = 0; r < 4; r++) lit(`.xc[data-k="drum"][data-r="${r}"]`, col);
    if (xs.bq) for (let l = 0; l < 5; l++) {
      const hd = xs.bq.head[l];
      if (hd >= 0) G.querySelectorAll(`.xc[data-k="bsq"][data-r="${l}"][data-i="${hd}"]`).forEach((c) => c.classList.add("now"));
    }
  },
  gridClick(e, pickOnly) {
    const c = e.target.closest(".xc");
    if (!c) return;
    const k = c.dataset.k, r = +c.dataset.r, i = +c.dataset.i;
    xs.sel = { k, r, i };
    if (pickOnly || k === "brk") { this.draw(); return; }
    if (k === "drum") seqOp(1, r, i, 0, 0);
    else if (k === "bsq") xBq(1, r, i);
  },
  ctl(name, val, op, k) {
    return `<div class="stp"><span class="n">${name}</span><button data-op="${op}" data-k="${k}" data-d="-1" aria-label="${name} down">‹</button><span class="v">${esc(val)}</span><button data-op="${op}" data-k="${k}" data-d="1" aria-label="${name} up">›</button></div>`;
  },
  inspector() {
    const box = $("xIn");
    if (!box || !sq) return;
    const { k, r, i } = xs.sel;
    if (k === "brk") {
      const b = sq.brk[i & 31];
      box.innerHTML = `<div class="xih"><b>BREAK</b> STEP ${(i & 31) + 1}</div><div class="xic">` + this.ctl("SLICE", sliceText(b), "brk", 0) + this.ctl("PITCH", signed(b.pitch, " ST"), "brk", 1) +
        this.ctl("REPEAT", "X" + ((b.fl >> 1 & 3) + 1), "brk", 2) + this.ctl("REVERSE", b.fl & 1 ? "ON" : "OFF", "brk", 3) + "</div>";
    } else if (k === "drum") {
      const b = sbOf(r, i);
      box.innerHTML = `<div class="xih"><b style="color:${XLANE[r][1]}">${XLANE[r][0]}</b> STEP ${i + 1}${sqOn(r, i) ? "" : " · OFF"}</div><div class="xic">` + (r ? "" : this.ctl("NOTE", signed(sq.note[i], " ST"), "step", 0)) +
        this.ctl("HITS", String((b & 3) + 1), "step", 1) + this.ctl("COND", COND[b >> 2 & 7], "step", 2) + this.ctl("NUDGE", b >> 5 ? "+" + (b >> 5) + "/16" : "ON TIME", "step", 3) + "</div>";
    } else if (k === "bsq") {
      const q = xs.bq;
      if (!q) { box.innerHTML = ""; return; }
      if (r === 4) {
        let fx = "";
        for (let j = 0; j < q.fxn; j++) fx += `<button data-op="fx" data-k="${j}" aria-pressed="${j === q.fxsel}">${esc(nm(4, j, "FX " + (j + 1)))}</button>`;
        box.innerHTML = `<div class="xih"><b style="color:${XC.FX}">B.FX</b> STEP ${i + 1} · PUT</div><div class="xfxp">${fx}</div>`;
      } else box.innerHTML = `<div class="xih"><b style="color:${XBSQ[r][1]}">${XBSQ[r][0]}</b> STEP ${i + 1}</div><div class="xic">` + this.ctl("LENGTH", String(q.n[r]), "bl", r) + `<p class="hint">A click on a step: on or off. The break's own ${["kick", "snare", "hat", "loop"][r]} slices.</p></div>`;
    }
  },
  insp(btn, m) {
    const op = btn.dataset.op, k = +btn.dataset.k, d = +btn.dataset.d * m, s = xs.sel;
    if (op === "brk") seqOp(4, 0, s.i & 31, k, d);
    else if (op === "step") seqOp(2, s.r, s.i, k, d);
    else if (op === "fx") xBq(3, k);
    else if (op === "bl") xBq(4, k * 4, 0, d);
  },
});

/* ---------------------------------------------------------------- the layout, picked on the side's gear */
function xLayout(x) {
  try { localStorage.setItem(XLAY, x ? "x" : ""); } catch (e) { /* no storage */ }
  document.body.classList.toggle("studiox", x);
  $("brandSub").innerHTML = x ? "<em>STUDIO X</em> · BY FLEXOR" : "<em>STUDIO</em> · BY FLEXOR";
  document.querySelectorAll("#xLay button").forEach((b) => b.setAttribute("aria-pressed", String((b.dataset.l === "x") === x)));
  if (x) openView("x", true);
  else { xWinCloseAll(); followOn = true; openView(hasModel && M ? viewFor(M) : (() => { try { return localStorage.getItem("lb.view") || "live"; } catch (e) { return "live"; } })(), true); }
  if (x && out && hasModel && M) onModel(null);
}
(() => {
  const g = h("div", "xgear", `<button id="xGear" aria-label="Settings" title="Settings" aria-expanded="false">⚙</button>
    <div class="xgm hidden" id="xGm" role="menu"><span class="lab">LAYOUT</span><div id="xLay"><button data-l="">STUDIO</button><button data-l="x">STUDIO X</button></div>
    <p>STUDIO X: the VST's mode X, one page and its windows.</p></div>`);
  document.body.appendChild(g);
  const m = $("xGm");
  $("xGear").onclick = () => { m.classList.toggle("hidden"); $("xGear").setAttribute("aria-expanded", String(!m.classList.contains("hidden"))); };
  document.addEventListener("pointerdown", (e) => { if (!g.contains(e.target)) { m.classList.add("hidden"); $("xGear").setAttribute("aria-expanded", "false"); } });
  m.querySelectorAll("#xLay button").forEach((b) => { b.onclick = () => { m.classList.add("hidden"); if ((b.dataset.l === "x") !== studioX()) xLayout(b.dataset.l === "x"); }; });
  if (studioX()) xLayout(true);
  else document.querySelectorAll("#xLay button").forEach((b) => b.setAttribute("aria-pressed", String(!b.dataset.l)));
})();
