// SPDX-License-Identifier: MPL-2.0
// The BREAKS page's order on ALGORITHM (1 Dec 2026, FLEXOR: "glisser, déposer et ranger l'ordre ... je prends une
// tuile, je la mets entre deux, ça les écarte"), in Chromium, its Web MIDI an FM-1 stand-in answering as ui/main.c's
// app_sysex does (INFO, ORDER 0E, ORDER written 0F): connect, a tile dragged with the mouse between two others, saved
// (the numbers the FM-1 gets), BY TEMPO, AS BUILT. tests/order_page.sh runs it on the site built bare.
//   node tests/order_page.mjs SITE OUTDIR
import { createRequire } from "node:module";
const require = createRequire(import.meta.url);
const { chromium } = require("playwright");
import http from "node:http";
import fs from "node:fs";
import path from "node:path";

const [site, outdir] = process.argv.slice(2);
const srv = http.createServer((q, r) => {
  let f = path.join(site, decodeURIComponent(q.url.split("?")[0]));
  if (fs.existsSync(f) && fs.statSync(f).isDirectory()) f = path.join(f, "index.html");
  if (!fs.existsSync(f)) { r.writeHead(404); r.end(); return; }
  r.writeHead(200, { "content-type": f.endsWith(".html") ? "text/html" : f.endsWith(".json") ? "application/json" : "application/octet-stream" });
  fs.createReadStream(f).pipe(r);
}).listen(0);
const port = srv.address().port;
const browser = await chromium.launch();
const page = await browser.newPage({ viewport: { width: 1100, height: 900 } });
await page.addInitScript(() => {
  const NAMES = ["AMEN10 135", "UPDOWN 165", "AMEN19 172", "FOCUZ 175", "DETEST 175", "AMEN14 175"];
  const st = { list: [0, 1, 2, 3, 4, 5], custom: 0, got: [] };
  window.__ord = st;
  const pack7 = (b) => { const o = []; for (let i = 0; i < b.length; i += 7) { const g = b.slice(i, i + 7); let hi = 0; g.forEach((v, j) => { if (v & 128) hi |= 1 << j; }); o.push(hi, ...g.map((v) => v & 127)); } return o; };
  const unpack7 = (p) => { const o = []; for (let i = 0; i < p.length; i += 8) { const hi = p[i]; for (let j = 1; j < 8 && i + j < p.length; j++) o.push(p[i + j] | ((hi >> (j - 1)) & 1) << 7); } return o; };
  const input = { name: "LOAF BREAKER", state: "connected", onmidimessage: null };
  const reply = (cmd, code, data = []) => setTimeout(() => input.onmidimessage &&
    input.onmidimessage({ data: Uint8Array.from([0xF0, 0x7D, 0x43, 0x48, 0x40 | cmd, code, ...pack7(data), 0xF7]), target: input }), 5);
  const output = { name: "LOAF BREAKER", state: "connected", send(b) {
    const cmd = b[4], d = unpack7([...b.slice(5, b.length - 1)]);
    if (cmd === 1) reply(1, 0, [2, 0, 0, 2, ...Array(32).fill(0)]);
    else if (cmd === 14) {
      const n = NAMES.length, nm = [];
      NAMES.forEach((s) => { for (let k = 0; k < 12; k++) nm.push(k < s.length ? s.charCodeAt(k) : 0); });
      reply(14, 0, [1, n, 0, st.custom, ...st.list, ...nm]);
    } else if (cmd === 15) {
      st.got.push(d.slice(0, 1 + d[0]));
      if (d[0]) { st.list = d.slice(1, 1 + d[0]); st.custom = 1; } else { st.list = [0, 1, 2, 3, 4, 5]; st.custom = 0; }
      reply(15, 0);
    }
  } };
  navigator.requestMIDIAccess = async () => ({ inputs: new Map([["i", input]]), outputs: new Map([["o", output]]) });
});
const fail = (m) => { console.error("order_page: FAIL " + m); process.exitCode = 1; };
await page.goto(`http://127.0.0.1:${port}/breaks/`);
await page.click("#connect");
await page.waitForSelector("#order .tile:nth-child(6)", { timeout: 15000 });
const names = () => page.$$eval("#order .tile .nm", (e) => e.map((x) => x.firstChild.textContent));
const before = await names();
if (before.join() !== "AMEN10 135,UPDOWN 165,AMEN19 172,FOCUZ 175,DETEST 175,AMEN14 175") fail("read: " + before);
await page.$eval("#order", (e) => e.scrollIntoView({ block: "center", behavior: "instant" }));
// the last tile dragged between the first two, slowly (the others move aside on the way)
const a = await (await page.$("#order .tile:nth-child(6)")).boundingBox();
const b = await (await page.$("#order .tile:nth-child(2)")).boundingBox();
await page.mouse.move(a.x + 30, a.y + a.height / 2);
await page.mouse.down();
for (let i = 1; i <= 20; i++) await page.mouse.move(a.x + 30 + (b.x + 10 - a.x - 30) * i / 20, a.y + a.height / 2 + (b.y - a.y) * i / 20);
await page.mouse.up();
await page.waitForFunction(() => document.querySelectorAll("#order .tile").length === 6 && !document.querySelector(".tile.drag"));
const after = await names();
if (after.join() !== "AMEN10 135,AMEN14 175,UPDOWN 165,AMEN19 172,FOCUZ 175,DETEST 175") fail("dragged: " + after);
if (await page.$eval("#ordSave", (e) => e.disabled)) fail("Save the order stays off after a move");
await page.screenshot({ path: path.join(outdir, "order_page.png"), clip: await (await page.$("#order")).boundingBox().then((r) => ({ x: r.x - 10, y: r.y - 60, width: r.width + 20, height: r.height + 120 })) });
await page.click("#ordSave");
await page.waitForFunction(() => window.__ord.got.length === 1);
let got = await page.evaluate(() => window.__ord.got[0]);
if (got.join() !== "6,0,5,1,2,3,4") fail("saved: " + got);
if (!(await page.$eval("#ordSave", (e) => e.disabled))) fail("Save the order still on once saved");
// a keyboard move: the second tile's › once
await page.click("#order .tile:nth-child(2) button:nth-of-type(2)");
if ((await names())[2] !== "AMEN14 175") fail("› didn't move it");
await page.click("#ordTempo");
if ((await names()).join() !== "AMEN10 135,UPDOWN 165,AMEN19 172,AMEN14 175,FOCUZ 175,DETEST 175") fail("by tempo: " + await names());
await page.click("#ordReset");
await page.waitForFunction(() => window.__ord.got.length === 2);
got = await page.evaluate(() => window.__ord.got[1]);
if (got.join() !== "0") fail("as built: " + got);
await page.waitForFunction(() => document.querySelector("#order .tile:nth-child(4) .nm").firstChild.textContent === "FOCUZ 175");
if ((await names()).join() !== before.join()) fail("as built: " + await names());
// (2 Dec 2026, FLEXOR: "que les tuiles se mettent à jour toutes seules ... au fur et à mesure que je les ajoute"): a
// break added to the list shows at once, dashed, last, and can be dragged like the others
const ok = await page.evaluate(() => add("MINE 170", new Uint8Array(4000), { bpm: 170 }));
if (!ok) fail("the test break wasn't added");
await page.waitForFunction(() => document.querySelectorAll("#order .tile").length === 7);
const pend = await page.$eval("#order .tile:nth-child(7)", (e) => [e.classList.contains("pend"), e.querySelector(".nm").firstChild.textContent, e.querySelector(".kd").textContent]);
if (!pend[0] || pend[1] !== "MINE 170" || pend[2] !== "NOT SENT YET") fail("the added break's tile: " + pend);
const c = await (await page.$("#order .tile:nth-child(7)")).boundingBox();
const d = await (await page.$("#order .tile:nth-child(1)")).boundingBox();
await page.mouse.move(c.x + 30, c.y + c.height / 2);
await page.mouse.down();
for (let i = 1; i <= 20; i++) await page.mouse.move(c.x + 30 + (d.x + d.width - 10 - c.x - 30) * i / 20, c.y + c.height / 2 + (d.y - c.y) * i / 20);
await page.screenshot({ path: path.join(outdir, "order_drag.png"), clip: await (await page.$("#order")).boundingBox().then((r) => ({ x: r.x - 10, y: r.y - 60, width: r.width + 20, height: r.height + 120 })) });
await page.mouse.up();
await page.waitForFunction(() => !document.querySelector(".tile.drag"));
if ((await names())[1] !== "MINE 170") fail("the added break dragged: " + await names());
await page.evaluate(() => { mine.splice(0); renderMine(); });
await page.waitForFunction(() => document.querySelectorAll("#order .tile").length === 6);
// (14 Dec 2026, FLEXOR: a CUSTOM's breaks): the library's "in the firmware" marks follow the FM-1 read, not the site's
const fw = await page.$$eval("#lib .item.in-fw .nm", (e) => e.map((x) => x.textContent).sort().join());
if (fw !== "AMEN10 135,DETEST 175,FOCUZ 175") fail("in the firmware, as the FM-1 holds them: " + fw);
if (!(await page.$eval("#builtWhere", (e) => e.textContent))) fail("no word that the FM-1's breaks differ from the site's");
const tags = await page.$$eval("#built .tag", (e) => e.map((x) => x.textContent).join());
if (tags !== "AMEN10 135,UPDOWN 165,AMEN19 172,FOCUZ 175,DETEST 175,AMEN14 175") fail("built in: " + tags);
if (!process.exitCode) console.log("order_page: read, a tile dragged between two, saved (6 0 5 1 2 3 4), ‹ ›, by tempo, as built; an added break's tile at once, dashed, dragged, gone with it; the built-in breaks as the FM-1 holds them");
await browser.close();
srv.close();
