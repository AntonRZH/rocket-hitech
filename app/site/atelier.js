/* LOAF BREAKER (0.9.75, FLEXOR: "un onglet secret sur le site pour facilement installer ... les firmware de test ou les
   firmwares perso du git"): the ATELIER, the installer (fm1-base's install/, restyled) with any LOAF BREAKER package
   instead of the site's own. tools/site_style.py `atelier` copies install/index.html to atelier/ and puts this inside
   its module, before the Install button's handler: it sees the installer's image, meta, writing, say, $, productOf,
   logicalImage, checkUfw. A .fwsc, or a zip holding one (a GitHub Actions artifact, the site's zip), dropped or
   chosen; only LOAF BREAKER's identity (meta.product) is taken, so the resources and the confetti stay right. */
const AT_REPO = "https://github.com/FLEXOR-R/loaf-breaker";
const atSite = meta.product;             /* (the site's release's identity, kept: meta.product becomes the package's) */
const atFamily = (p) => String(p || "").replace(/\d{6}$/, "");
const atSay = (txt, bad) => { const el = $("atstate"); el.textContent = txt; el.classList.toggle("bad", !!bad); };

/* a zip's entry ending in .fwsc (stored or deflated: what GitHub's artifacts and release zips use) */
async function atFromZip(buf) {
  const v = new DataView(buf.buffer, buf.byteOffset, buf.byteLength);
  let e = buf.length - 22;
  while (e >= 0 && v.getUint32(e, true) !== 0x06054b50) e--;
  if (e < 0) throw new Error("zip illisible");
  let p = v.getUint32(e + 16, true);
  const n = v.getUint16(e + 10, true);
  for (let i = 0; i < n; i++) {
    if (v.getUint32(p, true) !== 0x02014b50) break;
    const method = v.getUint16(p + 10, true), csize = v.getUint32(p + 20, true);
    const nl = v.getUint16(p + 28, true), xl = v.getUint16(p + 30, true), cl = v.getUint16(p + 32, true);
    const off = v.getUint32(p + 42, true);
    const name = new TextDecoder().decode(buf.subarray(p + 46, p + 46 + nl));
    p += 46 + nl + xl + cl;
    if (!/\.fwsc$/i.test(name) || /m-bootloader|uboot/i.test(name)) continue;
    const start = off + 30 + v.getUint16(off + 26, true) + v.getUint16(off + 28, true);
    const data = buf.subarray(start, start + csize);
    if (method === 0) return { name: name.split("/").pop(), raw: data };
    if (method !== 8) throw new Error(`${name}: compression ${method}`);
    const out = new Response(new Blob([data]).stream().pipeThrough(new DecompressionStream("deflate-raw")));
    return { name: name.split("/").pop(), raw: new Uint8Array(await out.arrayBuffer()) };
  }
  throw new Error("aucun .fwsc dans ce zip");
}

async function atTake(file) {
  if (!file || writing) return;
  atCuK = null;                          /* (a CUSTOM card sets it again once its file is taken) */
  image = null;
  $("go").disabled = true;
  try {
    let name = file.name, raw = new Uint8Array(await file.arrayBuffer());
    if (raw[0] === 0x50 && raw[1] === 0x4b) ({ name, raw } = await atFromZip(raw));
    const product = productOf(raw);
    /* (0.9.83: the identity is the id_prefix then the package's version, six digits, FM-1_2623 + 020983: a TEST or an
       older version is another number. LOAF BREAKER's family is the prefix; the package then goes in under its own
       identity, not the site's release's) */
    if (!product || atFamily(product) !== atFamily(atSite)) {
      atSay(`${name} : ce n'est pas un LOAF BREAKER (${product || "pas un paquet FM-1"}). Ici, seulement les LOAF BREAKER ` +
            `(${atFamily(atSite)}…) ; le firmware d'origine se remet sur la page Install.`, true);
      return;
    }
    meta.product = product;
    const img = logicalImage(raw);
    try { checkUfw(img); } catch (_) { atSay(`${name} : paquet abîmé, ne l'installe pas.`, true); return; }
    image = img;
    const v = (name.match(/loaf-breaker-(.+)\.fwsc$/i) || [])[1];
    atSay(`Prêt : ${name}${v ? ` (version ${v})` : ""}, ${Math.round(raw.length / 1024)} Ko. Appuie sur Install.`);
    say(`LOAF BREAKER ${v || name}`);
    $("go").disabled = false;
  } catch (e) { atSay(`${file.name} : ${e && e.message || e}`, true); }
}
$("atfile").addEventListener("change", (e) => atTake(e.target.files && e.target.files[0]));
const atDrop = $("atdrop");
["dragenter", "dragover"].forEach((k) => atDrop.addEventListener(k, (e) => { e.preventDefault(); atDrop.classList.add("over"); }));
["dragleave", "drop"].forEach((k) => atDrop.addEventListener(k, () => atDrop.classList.remove("over")));
atDrop.addEventListener("drop", (e) => { e.preventDefault(); atTake(e.dataTransfer.files && e.dataTransfer.files[0]); });
document.querySelectorAll("a[data-at]").forEach((a) => { a.href = AT_REPO + a.dataset.at; });

/* (14 Dec 2026, FLEXOR: "pouvoir télécharger le dernier build custom depuis la page atelier"): loaf.yml puts each
   CUSTOM build on its own branch (one commit: loaf-breaker-custom.fwsc and custom.json, its version, date and commit);
   read here at the branch's commit (the API), so raw's cache never serves an older one, else by name.
   (16 Dec 2026, FLEXOR: "j'ai 2 machines ... custom 1 c'est custom black et custom 2 c'est custom orange"): two cards,
   perso/custom-black -> custom-build-black, perso/custom-orange -> custom-build-orange (BLACK falls back on
   custom-build, perso/custom's, until its first build). */
const AT_RAW = "https://raw.githubusercontent.com/FLEXOR-R/loaf-breaker/";
/* (16 Dec 2026, FLEXOR: "sur l'atelier ... que ça me mette tous les breaks que j'ai choisis en firmware et en mémoire et
   qu'il n'y ait aucun problème et que ce soit fluide"): a CUSTOM installed from its card, the installer's after hook
   (APP: install_app's confetti, then this) opens its breaks page, ../breaks/#custom-K-auto, which finds the restarted FM-1
   and sends the memory breaks by itself, only with its card's box ticked (18 Dec 2026). Another file dropped: nothing more. */
let atCuK = null;
const atAfter = async (midi, ui) => {
  if (!atCuK) return;
  const k = atCuK;
  if (!$("atcauto-" + k) || !$("atcauto-" + k).checked) { ui.say(`${AT_NM[k]} installée.`); return; }
  ui.say(`CUSTOM ${k.toUpperCase()} installée. Étape 2 : ses breaks en mémoire, la page BREAKS s'ouvre et te demande de confirmer l'envoi…`);
  setTimeout(() => { location.href = "../breaks/#custom-" + k + "-auto"; }, 3500);
};
if (APP) { const own = APP.after; APP.after = async (m, u, st) => { if (own) await own(m, u, st); await atAfter(m, u); }; }
else APP = { after: atAfter };          /* (a site without install_app: site_style.py made it a let) */
const AT_CU = { black: ["custom-build-black", "custom-build"], orange: ["custom-build-orange"],
                kicker: ["custom-build-kicker"], break: ["custom-build-break"],
                gk: ["custom-build-gabberkix"] };   /* (20 Dec 2026, FLEXOR: "met la version gabberkix sur l'atelier,
                                           nommée loaf breaker GK": perso/custom-gabberkix, GPL-3.0) */   /* (18 Dec 2026: FLEXOR's two live
                                           editions, LOAF KICKER and LOAF BREAKER BREAK, no breaks in memory to send) */
const AT_NM = { black: "CUSTOM BLACK", orange: "CUSTOM ORANGE", kicker: "LOAF KICKER", break: "LOAF BREAKER BREAK",
                gk: "LOAF BREAKER GK" };
const atCu = {};
async function atCustomFile(k) {
  const c = atCu[k];
  if (c.raw) return c;
  const r = await fetch(AT_RAW + c.ref + "/loaf-breaker-custom.fwsc", { cache: "no-store" });
  if (!r.ok) throw new Error(`téléchargement : ${r.status}`);
  c.raw = new Uint8Array(await r.arrayBuffer());
  return c;
}
async function atCustomInfo(k) {
  const info = $("atcinfo-" + k);
  try {
    for (const br of AT_CU[k]) {
      let ref = br;
      try {
        const b = await fetch("https://api.github.com/repos/FLEXOR-R/loaf-breaker/branches/" + br, { cache: "no-store" });
        if (b.status === 404) continue;
        if (b.ok) ref = (await b.json()).commit.sha;
      } catch (_) { /* (the API's hourly limit: the branch by name) */ }
      const r = await fetch(AT_RAW + ref + "/custom.json", { cache: "no-store" });
      if (!r.ok) continue;
      const m = await r.json();
      atCu[k] = { ref, name: String(m.file || "loaf-breaker-custom.fwsc").replace(/[^\w.-]/g, ""), m };
      const d = new Date(m.date);
      info.textContent = `${String(m.version || "?")}, ${isNaN(d) ? "" : d.toLocaleString("fr-FR", { dateStyle: "medium", timeStyle: "short" }) + ", "}commit ${String(m.commit || "?")}.`;
      $("atcload-" + k).disabled = $("atcdown-" + k).disabled = false;
      return;
    }
    info.textContent = "pas encore de build (la prochaine la met ici).";
  } catch (e) { info.textContent = `introuvable (${e && e.message || e}).`; }
}
for (const k of Object.keys(AT_CU)) {
  const nm = AT_NM[k];
  $("atcload-" + k).addEventListener("click", async () => {
    try {
      const c = await atCustomFile(k); await atTake(new File([c.raw], c.name));
      if (image) { atCuK = k; atSay(`${nm} prête (${c.name}). Appuie sur Install` + ($("atcauto-" + k) && $("atcauto-" + k).checked ? " : le firmware, puis la page BREAKS pour ses breaks en mémoire (tu confirmes l'envoi)." : ".")); }
    }
    catch (e) { atSay(`${nm} : ${e && e.message || e}`, true); }
  });
  $("atcdown-" + k).addEventListener("click", async () => {
    try {
      const c = await atCustomFile(k);
      const a = document.createElement("a");
      a.href = URL.createObjectURL(new Blob([c.raw], { type: "application/octet-stream" }));
      a.download = c.name; document.body.appendChild(a); a.click(); a.remove();
      setTimeout(() => URL.revokeObjectURL(a.href), 60000);
    } catch (e) { atSay(`${nm} : ${e && e.message || e}`, true); }
  });
  const ck = $("atcauto-" + k);           /* (18 Dec 2026, FLEXOR: "un truc à cocher ... si j'ai pas coché ce truc ... ça ne me
                                           redirige pas vers la page des breaks"): off to start, kept in this browser */
  if (ck) {
    try { ck.checked = localStorage.getItem("lb.at.auto." + k) === "1"; } catch (_) {}
    ck.addEventListener("change", () => { try { localStorage.setItem("lb.at.auto." + k, ck.checked ? "1" : "0"); } catch (_) {} });
  }
  atCustomInfo(k);
}
