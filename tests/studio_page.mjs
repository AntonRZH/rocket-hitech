// SPDX-License-Identifier: MPL-2.0
// The Studio (LOAF BREAKER 0.9.87, app/site/editor.html + editor.js, the VST's look) end to end: the page in Chromium at
// a computer's size, its Web MIDI wired to the host simulator run as an FM-1 (its scenario read from this script's pipe:
// "sysex HEX" in, "wait 30", and the frames it sent meanwhile from a "sysex_log" file a cycle, closed and so whole when
// the next one opens). Before connecting: the Studio and the VST side by side, the VST's word at the top. Connect finds
// it; the eight categories, each one's tabs; a card's value turned on the FM-1; the pads: the black keys' names; PLAY.
// Screenshots of each category. Run by tests/studio_page.sh (it skips when there is no Playwright).
//   node tests/studio_page.mjs SITE_DIR OUT_DIR
import { spawn, execFileSync } from "node:child_process";
import { createServer } from "node:http";
import { readFileSync, existsSync, statSync, mkdirSync, createWriteStream, rmSync } from "node:fs";
import { join, extname, resolve } from "node:path";
import { createRequire } from "node:module";
const require = createRequire(import.meta.url);
const { chromium } = require("playwright");
const [site, out] = process.argv.slice(2);
let fails = 0;
const check = (ok, what) => { console.log((ok ? "  ok " : "FAIL ") + what); if (!ok) fails++; };

// the simulator, as an FM-1 at the other end of the cable: its scenario, this pipe
const logs = resolve(out, "studio_sx");
rmSync(logs, { recursive: true, force: true });   // (the cycles' files of a run before)
mkdirSync(logs, { recursive: true });
const fifo = join(logs, "scenario.fifo");          // (a named pipe: Node's own stdin pipe is a socket, no file to open)
if (!existsSync(fifo)) execFileSync("mkfifo", [fifo]);
const host = spawn("app/build/host/loaf-breaker_host", [fifo, out], { stdio: ["ignore", "pipe", "inherit"] });
const toSim = createWriteStream(fifo);
let said = "";
host.stdout.on("data", (d) => { said += d; });
let cyc = 0;
const logOf = (n) => join(logs, `c${n}.bin`);
toSim.write(`wait 4200\nhome_pages 1\nwait 100\ntap SAVE\nwait 100\nsysex_log ${logOf(0)}\n`);   // (18 Dec 2026: the page buttons the FM-1's way; WHAT'S NEW let go)
let toHost = [];                                   // what the page sent, for the next cycle
const frames = (b) => { const f = []; let s = -1; for (let i = 0; i < b.length; i++) { if (b[i] === 0xF0) s = i; else if (b[i] === 0xF7 && s >= 0) { f.push(b.subarray(s, i + 1)); s = -1; } } return f; };
async function cycle(extra = "") {                 // the page's bytes in, 30 ms of the FM-1, what it sent back
  const send = toHost; toHost = [];
  const n = cyc++;
  toSim.write(send.map((h) => "sysex " + h + "\n").join("") + extra + `wait 30\nsysex_log off\nsysex_log ${logOf(n + 1)}\n`);
  const t0 = Date.now();
  while (!existsSync(logOf(n + 1))) await new Promise((r) => setTimeout(r, 3));
  if (Date.now() - t0 < 25) await new Promise((r) => setTimeout(r, 25 - (Date.now() - t0)));   // (18 Dec 2026: the
  // FM-1's time about the page's: a button tapped (70 ms) not seen held 0.7 s, SEQ's clear instead of its page 2)
  return frames(readFileSync(logOf(n)));
}
// the site, served
const types = { ".html": "text/html", ".js": "text/javascript", ".png": "image/png", ".webmanifest": "application/manifest+json" };
const srv = createServer((q, r) => {
  let p = join(site, decodeURIComponent(q.url.split("?")[0]));
  if (existsSync(p) && statSync(p).isDirectory()) p = join(p, "index.html");
  if (!existsSync(p)) { r.writeHead(404); r.end(); return; }
  r.writeHead(200, { "content-type": types[extname(p)] || "application/octet-stream" }); r.end(readFileSync(p));
}).listen(0);
const port = srv.address().port;

const browser = await chromium.launch();
const page = await browser.newPage({ viewport: { width: 1440, height: 900 }, deviceScaleFactor: 1 });
page.on("console", (m) => { if (m.type() === "error" || m.type() === "warning") console.log("  console: " + m.text()); });
page.on("pageerror", (e) => console.log("  pageerror: " + e.message));
await page.exposeFunction("__toHost", (hex) => { toHost.push(hex); });
await page.addInitScript(() => {                   // Web MIDI: one FM-1, its bytes to and from the simulator
  const input = { id: "i", name: "LOAF BREAKER", state: "connected", onmidimessage: null };
  const output = { id: "o", name: "LOAF BREAKER", state: "connected",
                   send(d) { window.__toHost(Array.from(d, (b) => b.toString(16).padStart(2, "0")).join("")); } };
  window.__fromHost = (hex) => { const d = Uint8Array.from(hex.match(/../g).map((h) => parseInt(h, 16))); input.onmidimessage?.({ data: d }); };
  navigator.requestMIDIAccess = async () => ({ inputs: new Map([["i", input]]), outputs: new Map([["o", output]]), onstatechange: null });
});
let running = true, extra = "", extraDone = null;
const loop = (async () => {                        // the cable, a cycle after another
  while (running) {
    const x = extra, done = extraDone; extra = ""; extraDone = null;
    const got = await cycle(x);
    if (done) done();
    for (const f of got) await page.evaluate((h) => window.__fromHost(h), Buffer.from(f).toString("hex")).catch(() => {});
  }
})();
const settle = (ms) => new Promise((r) => setTimeout(r, ms));
const expect = async (what, v) => {               // a probe of the FM-1's, checked in the next cycle
  const was = said.length;
  await new Promise((r) => { extra = `expect ${what} ${v}\n`; extraDone = r; });
  await settle(50);
  return said.slice(was).includes(`ok ${what}`);
};

await page.goto(`http://localhost:${port}/editor/`);
await settle(300);
check(/far better/.test(await page.textContent("#vstbar")), "the VST's word at the top");
check((await page.getAttribute("#vstbar a", "href")) === "../vst/", "its link: the site's VST page");
check(/Recommended/.test(await page.textContent("#view")), "before connecting: the Studio and the VST side by side");
await page.screenshot({ path: join(out, "studio_welcome.png") });
await page.click("#connect");
await settle(3500);
check(await page.evaluate(() => document.getElementById("dot").className.includes("on")), "Connect finds the FM-1");
check((await page.$$("#cats button")).length === 8, "the eight categories");
await settle(2500);
const pads = await page.$$eval("#bkPads button", (b) => b.map((x) => x.textContent));
check(pads.length === 12 && pads.every((t) => t.length) && pads[11] === "REC", `the pads: the eleven black keys\' functions and REC (${pads.join(" ")})`);
const shot = async (cat, tab, name) => {
  await page.click(`#cats button:nth-child(${cat})`);
  await settle(400);
  if (tab) await page.click(`#nav button:nth-child(${tab})`);
  await settle(2600);
  await page.screenshot({ path: join(out, name) });
};
await shot(1, 0, "studio_live.png");
await shot(2, 1, "studio_kick.png");
const crumb = await page.textContent("#crumb");
check(/Sounds \/ Kick/i.test(crumb), `where you are: ${crumb}`);
await page.click('#nav button[data-i="1"]');            // (the KICK menu opens on P: ATTACK, as the VST's)
await settle(2500);
const bars = await page.$$eval(".vc .vr .track", (b) => b.length);
check(bars > 8, `the kick's cards as the VST's, a slider a value (${bars})`);
const k = await page.$(".vc .vr.slider .track");
const v0 = await k.$eval(".vv", (e) => e.textContent);
await k.focus();
for (let i = 0; i < 3; i++) await page.keyboard.press("ArrowRight");
await settle(1500);
const v1 = await k.$eval(".vv", (e) => e.textContent);
check(v1 !== v0, `a value turned on the FM-1 (${v0} -> ${v1})`);
const tb = await k.boundingBox();                    // (5 Dec 2026: the wheel scrolls, never turns)
await page.mouse.move(tb.x + tb.width / 2, tb.y + tb.height / 2);
await page.mouse.wheel(0, -300);
await settle(1200);
check((await k.$eval(".vv", (e) => e.textContent)) === v1, "the mouse wheel on a setting changes nothing");
await page.mouse.click(tb.x + tb.width * 0.9, tb.y + tb.height / 2);   // (a click: the value where it is clicked)
await settle(2000);
const v2 = await k.$eval(".vv", (e) => e.textContent);
check(v2 !== v1, `a click on the slider puts the value there (${v1} -> ${v2})`);
check((await page.$$(".vr.tiles .tile, .vr.seg .seg")).length > 0, "tiles and buttons where the values are few");
await page.screenshot({ path: join(out, "studio_kick_attack.png") });
await page.click('#nav button[data-i="5"]');            // EQ: the PRE EQ's and the KICK EQ's curves
await settle(3500);
check((await page.$$(".vgraph canvas")).length === 2, "KICK › EQ: the PRE EQ's and the KICK EQ's curves");
await page.screenshot({ path: join(out, "studio_kick_eq.png") });
await page.click('#nav button[data-i="4"]');            // DIST: the D+ TYPE's curve
await settle(3500);
check(!(await page.$eval(".dtype", (e) => e.classList.contains("hidden"))), "KICK › DIST: the D+ TYPE's curve");
await page.screenshot({ path: join(out, "studio_kick_dist.png") });
await page.click('#nav button[data-i="6"]');            // FX1: the effects listed
await settle(3500);
check((await page.$$(".fxlist .fxl button")).length > 10, "KICK › FX1: the effects listed");
await page.screenshot({ path: join(out, "studio_kick_fx1.png") });
await shot(2, 2, "studio_drums.png");
await shot(3, 1, "studio_seq.png");
await page.click("#nav button:nth-child(2)");        // (18 Dec 2026: PATTERN clicked again would be its page 2)
await settle(2600);
await page.screenshot({ path: join(out, "studio_patterns.png") });
await shot(4, 0, "studio_tracks.png");
await shot(5, 0, "studio_mix.png");
await shot(6, 0, "studio_fx.png");
await shot(7, 0, "studio_arp.png");
await shot(8, 0, "studio_system.png");
// (4 Dec 2026, FLEXOR: the Studio "calqué sur la VST", following the FM-1: its tabs, the K1-K4 bar, the pages' views)
const tabTo = async (cat, name, file) => {          // a category (its page button), then a tab (SELECT, LIVE: HOME held)
  await page.click(`#cats button:nth-child(${cat})`);
  await settle(1500);
  let tabs = await page.$$eval("#nav button[data-i]", (b) => b.map((x) => x.textContent));
  if (tabs.indexOf(name) < 0) {                    // (18 Dec 2026: on the other page: the button again, as on the FM-1)
    await page.click(`#cats button:nth-child(${cat})`);
    await settle(2000);
    tabs = await page.$$eval("#nav button[data-i]", (b) => b.map((x) => x.textContent));
  }
  const i = tabs.indexOf(name);
  if (i >= 0) await page.click(`#nav button[data-i="${i}"]`);
  await settle(2500);
  const crumb = await page.textContent("#crumb");
  check(crumb.includes(name), `the FM-1 taken to ${name} (${crumb})`);
  if (file) await page.screenshot({ path: join(out, file) });
};
await tabTo(3, "BRK SEQ", "studio_bseq.png");     // (18 Dec 2026: BRK SEQ, CHAOS, SPLIT SEQ's second page)
check((await page.$$(".bqgrid .lane")).length === 5, "BRK SEQ: its five lanes");
const on0 = await page.$$eval(".bqgrid .bs.on", (b) => b.length);
await page.click('.bqgrid .bs[data-l="1"][data-s="2"]');
await settle(1500);
check((await page.$$eval(".bqgrid .bs.on", (b) => b.length)) !== on0, "BRK SEQ: a step clicked, on the FM-1");
await page.click('.bqgrid .lname[data-l="2"][data-b="0"]');
await settle(1500);
check(await page.$eval('.bqgrid .lname[data-l="2"]', (e) => e.closest(".brow").classList.contains("fm1")), "BRK SEQ: the FM-1's row framed where clicked");
const k1 = await page.$eval("#kbar .kc .kn2", (e) => e.textContent);
check(k1 === "LENGTH", `the K1-K4 bar: the FM-1's foot (${k1})`);
await page.screenshot({ path: join(out, "studio_bseq_row.png") });
await tabTo(3, "CHAOS", "studio_chaos.png");
check((await page.$$("#chPlain .cs")).length === 32, "CHAOS: the loop's 32 steps");
await tabTo(3, "SPLIT", "studio_split.png");
await tabTo(4, "DROP", "studio_drop.png");
check((await page.$$(".drcols .card")).length === 3, "DROP / BUILD / BUILD BRK side by side");
await tabTo(3, "STEP", "studio_step.png");
check((await page.$$("#stSteps .ss")).length >= 32, "STEP: the steps");
await tabTo(7, "BLACK", "studio_bkeys.png");
check((await page.$$("#bkGrid button")).length > 30, "the black keys: the grid by family");
await tabTo(7, "MOTION", "studio_motion.png");
check((await page.$$(".molane")).length === 4, "MOTION: four lanes");
await page.click("#cats button:nth-child(1)");
await settle(2000);
await page.click("#play");
await settle(800);
await settle(1200);
check(/stop/i.test(await page.textContent("#play")), "PLAY: it plays (the header's PLAY says STOP)");
await page.click("#cats button:nth-child(3)");
await settle(3000);
await page.screenshot({ path: join(out, "studio_seq_playing.png") });
// (9 Dec 2026, FLEXOR: "un mode Studio X avec le layout de la VST X ... un petit menu ... discret sur le côté") the gear,
// the layout STUDIO X: VST-X's one page over the same FM-1, its windows
await page.click("#xGear");
await settle(200);
check(await page.isVisible("#xGm"), "the side's gear opens its menu");
await page.click('#xLay button[data-l="x"]');
await settle(4000);
check(await page.evaluate(() => document.body.classList.contains("studiox") && localStorage.getItem("lb.layout") === "x"), "STUDIO X picked, kept");
check(!(await page.isVisible("#cats")) && !(await page.isVisible("#kbar")), "STUDIO X: no categories, no K1-K4 bar");
const rows = await page.$$eval("#xG .xl", (r) => r.map((e) => e.querySelector("b").textContent));
check(rows.join(" ") === "BREAK B.KICK B.SNARE B.HAT B.LOOP B.FX KICK SNARE HAT CLAP", `STUDIO X: the grid's rows (${rows.join(" ")})`);
check((await page.$$eval('#xG .xc[data-k="drum"][data-r="0"]', (c) => c.length)) === 32, "STUDIO X: a window of 32 steps");
const pn = await page.$$eval("#xPads .xpad small", (b) => b.map((x) => x.textContent));
check(pn.length === 12 && pn.slice(0, 11).every((t) => t.length), `STUDIO X: the black keys' functions (${pn.join(" ")})`);
check((await page.$$(".xfoot .xcard")).length === 3, "STUDIO X: KICK, DRUMS, MIX");
const ks0 = await page.$$eval('#xG .xc[data-k="drum"][data-r="1"].on', (c) => c.length);
await page.click('#xG .xc[data-k="drum"][data-r="1"][data-i="6"]');
await settle(1500);
check((await page.$$eval('#xG .xc[data-k="drum"][data-r="1"].on', (c) => c.length)) !== ks0, "STUDIO X: a snare step clicked");
check(/SNARE/.test(await page.textContent("#xIn")), "STUDIO X: the step's settings");
const xk = await page.$(".xkc .xg .xk:not(.xoff)");
const xv0 = await xk.$eval(".xv", (e) => e.textContent);
await xk.focus();
for (let i = 0; i < 4; i++) await page.keyboard.press("ArrowUp");
await settle(1500);
const xv1 = await xk.$eval(".xv", (e) => e.textContent);
check(xv1 !== xv0, `STUDIO X: a round knob turned on the FM-1 (${xv0} -> ${xv1})`);
const xb = await (await xk.$("svg")).boundingBox();
await page.mouse.move(xb.x + xb.width / 2, xb.y + xb.height / 2);
await page.mouse.down();
await page.mouse.move(xb.x + xb.width / 2, xb.y - 40, { steps: 6 });
await page.mouse.up();
await settle(1500);
check((await xk.$eval(".xv", (e) => e.textContent)) !== xv1, "STUDIO X: a knob dragged up");
await page.screenshot({ path: join(out, "studiox.png") });
const win = async (name, file, sel, what) => {
  await page.click(`.xview [data-xwin="${name}"]`);
  await settle(3500);
  check(await page.isVisible(".xwin"), `STUDIO X: the ${name} window`);
  if (sel) check((await page.$$(sel)).length > 0, `STUDIO X: ${what}`);
  await page.screenshot({ path: join(out, file) });
  await page.click(".xwin .xwx");
  await settle(300);
};
await win("KICK", "studiox_kick.png", ".xwin .xtabs button", "the kick's sections as tabs");
await win("PRE EQ", "studiox_preeq.png", ".xwin .xeq canvas", "the PRE EQ's curve");
await win("DISTO", "studiox_disto.png", ".xwin .xdt canvas", "the D+ TYPE's curve");
await page.click('.xview [data-xwin="CHAOS"]');
await settle(3500);
const chs = await page.$$eval(".xwin .xg", (g) => g.map((e) => (e.classList.contains("xnone") ? "-" : "") + (e.querySelector(".xk:not(.xoff) .xn") || { textContent: "" }).textContent));
/* (the firmware's parts by number came with the Studio X: a site pushed before them shows "UPDATE THE FM-1" instead) */
const fwX = /ui\.chpg = \(uint8_t\)\(\(a - 1u\)/.test(readFileSync("app/ui/main.c", "utf8"));
if (fwX) check(chs.length === 3 && chs.every((t) => !t.startsWith("-")), `STUDIO X: CHAOS, CHAOS+ and SHRED each its own knobs (${chs.join(" / ")})`);
else check(chs.length === 3 && chs.every((t) => t.startsWith("-")), "STUDIO X: CHAOS on an older firmware: UPDATE THE FM-1");
await page.screenshot({ path: join(out, "studiox_chaos.png") });
await page.click(".xwin .xwx");
await page.click('.xview [data-xwin="SNARE"]');
await settle(3500);
check((await page.$$(".xwin .xtabs button")).length === 8, "STUDIO X: the snare's sections");
await page.screenshot({ path: join(out, "studiox_snare.png") });
await page.click(".xwin .xwx");
await win("FX", "studiox_fx.png", ".xwin .xfx", "the chain's four slots");
await win("BUILD", "studiox_build.png");
await page.click('.xkc [data-a="kc"]');
await settle(1200);
if (fwX) check(/COPIED/.test(await page.textContent("#deckTxt")), "STUDIO X: COPY the kick (the FM-1 says COPIED)");
await page.click("#xGear");
await page.click('#xLay button[data-l=""]');
await settle(3000);
check(await page.isVisible("#cats") && !(await page.evaluate(() => document.body.classList.contains("studiox"))), "back to STUDIO");
running = false;
await loop;
toSim.end();
await browser.close();
srv.close();
host.kill();
console.log(fails ? `studio_page: ${fails} failed` : "studio_page: all passed");
process.exit(fails ? 1 : 0);
