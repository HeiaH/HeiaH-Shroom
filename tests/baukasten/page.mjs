// SPDX-License-Identifier: MPL-2.0
// MYCEL's one-file installer (tools/mycel_page.py) in Chromium, opened as a local file, against a stand-in FM-1 on a fake
// Web MIDI: classic SHROOM m-card 0.4.64 running, its update entry, the update loader reading the whole package, MYCEL
// coming back, the resource region, then the card's files. It answers as the tests in base/tests do. No device.
//   node tests/baukasten/page.mjs PAGE.html PACKAGE.fwsc RES.bin [SCREENSHOT.png]
import fs from "fs";
import path from "path";
import { createRequire } from "module";
import { logicalImage, productOf } from "../../base/web/fm1pkg.js";

const { chromium } = createRequire(import.meta.url)("playwright");
const [html, pkg, res, shot] = process.argv.slice(2);
const raw = new Uint8Array(fs.readFileSync(pkg)), image = logicalImage(raw), region = new Uint8Array(fs.readFileSync(res));
const product = productOf(raw).replace(/\}+$/, "");
let fails = 0;
const check = (ok, msg) => { console.log(`${ok ? "PASS" : "FAIL"} ${msg}`); if (!ok) fails++; };

function device({ product, size, resLen, haveFactory }) {
  const pack = (m) => { const o = []; let a = 0, n = 0; for (const b of m) { a |= b << n; n += 8; while (n >= 7) { o.push(a & 127); a >>= 7; n -= 7; } } if (n) o.push(a & 127); return o; };
  const unpack = (m) => { const o = []; let a = 0, n = 0; for (const b of m) { a |= (b & 127) << n; n += 7; if (n >= 8) { o.push(a & 255); a >>= 8; n -= 8; } } return o; };
  const crc32 = (d) => { let c = -1; for (const b of d) { c ^= b; for (let k = 0; k < 8; k++) c = c & 1 ? (c >>> 1) ^ 0xEDB88320 : c >>> 1; } return ~c >>> 0; };
  const le = (v) => [v & 255, v >>> 8 & 255, v >>> 16 & 255, v >>> 24 & 255], rd = (b, o) => (b[o] | b[o + 1] << 8 | b[o + 2] << 16 | b[o + 3] << 24) >>> 0;
  const F = window.__fm1 = { mode: "shroom", got: new Uint8Array(size), res: new Uint8Array(resLen), files: new Map(), log: [], writes: [], upgrades: 0 };
  const inp = { id: "i", name: "LOOM-8 SD FM-1", type: "input", state: "connected", onmidimessage: null, open: async () => {} };
  const out = { id: "o", name: "LOOM-8 SD FM-1", type: "output", state: "connected", open: async () => {}, send: (d) => rx([...d]) };
  const tx = (b) => setTimeout(() => inp.state === "connected" && inp.onmidimessage && inp.onmidimessage({ data: Uint8Array.from(b), target: inp }), 0);
  const frame = (cmd, body) => { let s = 0; for (const b of body) s += b; return [0xF0, ...pack([0, 0x59, cmd, body.length & 255, body.length >> 8, 0, ...body, ~s & 255]), 0xF7]; };
  let queue = [], waiting = null, sink = null, over = null;
  const next = () => { waiting = queue.shift(); if (waiting) tx(frame(0x30, [0, ...le(waiting[0]), waiting[1] & 255, waiting[1] >> 8, 0])); };
  const reads = (n, buf, end) => { queue = []; for (let a = 0; a < n; a += 512) queue.push([a, Math.min(512, n - a)]); queue.push([end, 8]); sink = buf; };
  const restart = (mode, name) => { setTimeout(() => { inp.state = out.state = "disconnected"; }, 20);
    setTimeout(() => { F.mode = mode; inp.name = out.name = name; inp.state = out.state = "connected"; }, 1500); };
  const id = () => ({ shroom: "FM-1_16000464", loader: "ota-FM-1_16", mycel: product })[F.mode];
  function rx(d) {
    if (out.state !== "connected") throw new Error("disconnected");
    if (d[1] === 0 && d[2] === 0x32 && d[3] === 0x45 && (d[4] === 0 || d[4] === 8)) {
      const t = [...id()].map((c) => c.charCodeAt(0));
      F.log.push("hs"); tx([0xF0, ...pack([0, 0x59, 0x11, 0, 0, 0, ...t, ...new Array(28 - t.length).fill(0)]), 0xF7]); return;
    }
    if (d.join() === "240,34,36,53,127,247") {
      F.upgrades++;
      if (F.mode === "shroom") { queue = [[0, 512], [512, 512], [0xE0000000, 8]]; sink = F.got; over = () => restart("loader", "Felucca Update"); }
      else { reads(size, F.got, 0xF0000000); over = () => restart("mycel", "LOOM-8 SD FM-1"); }
      next(); return;
    }
    const u = unpack(d.slice(1, -1)), cmd = u[2], b = u.slice(6, 6 + u[3] + (u[4] << 8));
    if (waiting) {
      const [a, n] = waiting;
      if (a >= 0xC0000000) { waiting = null; const f = over; over = null; if (f) f(); return; }
      sink.set(u.slice(14, 14 + n), a); next(); return;
    }
    if (cmd === 0x44 && F.mode === "mycel") { reads(rd(u, 6), F.res, 0xC0000000); over = null; next(); return; }
    if (cmd < 0x70 || cmd > 0x76 || F.mode === "loader") return;
    const dec = new TextDecoder(), str = (x, o) => { const e = x.indexOf(0, o); return [dec.decode(Uint8Array.from(x.slice(o, e))), e + 1]; };
    if (cmd === 0x70) tx(frame(cmd, [0, 255, 255]));
    else if (cmd === 0x71) { const f = F.files.get(str(b, 0)[0]); tx(frame(cmd, f ? [0, 0, ...le(f.length), ...le(0), ...le(crc32(f))] : [2])); }
    else if (cmd === 0x73) { const off = rd(b, 0), n = b[4], p = dec.decode(Uint8Array.from(b.slice(5, 5 + n))), x = b.slice(5 + n);
      const f = new Uint8Array(off + x.length); if (off) f.set(F.files.get(p)); f.set(x, off); F.files.set(p, f); tx(frame(cmd, [0])); }
    else if (cmd === 0x75) { const [p, e] = str(b, 0), [q] = str(b, e); F.files.set(q, F.files.get(p)); F.files.delete(p); F.writes.push(q); tx(frame(cmd, [0])); }
    else tx(frame(cmd, [0]));
  }
  if (haveFactory) for (const [k, v] of haveFactory) F.files.set(k, Uint8Array.from(atob(v), (c) => c.charCodeAt(0)));
  navigator.requestMIDIAccess = async () => ({ inputs: new Map([["i", inp]]), outputs: new Map([["o", out]]), addEventListener() {}, onstatechange: null });
}

const browser = await chromium.launch();
async function install(haveFactory) {
  const page = await browser.newPage({ viewport: { width: 900, height: 1000 }, deviceScaleFactor: 2 }), errors = [], outside = [];
  page.on("pageerror", (e) => errors.push(String(e)));
  page.on("request", (r) => { if (!/^(data|file):/.test(r.url())) outside.push(r.url()); });
  await page.addInitScript(device, { product, size: image.length, resLen: region.length - 32, haveFactory });
  await page.goto("file://" + path.resolve(html));
  await page.waitForFunction(() => !document.getElementById("go").disabled);
  const boot = await page.locator("#mbootopt").isVisible();
  if (shot && !haveFactory) await page.screenshot({ path: shot });
  await page.click("#go"); await page.check("#bakok"); await page.click("#confirmgo");
  await page.waitForFunction(() => document.getElementById("appask").open, null, { timeout: 120000 });
  await page.click('#appaskrow button[value="mcard"]');
  await page.waitForFunction(() => /Turn the FM-1 off/.test(document.getElementById("status").textContent) || document.getElementById("alert").textContent, null, { timeout: 240000 });
  const r = await page.evaluate(() => { const F = window.__fm1, b = (x) => { let s = ""; for (const c of x) s += String.fromCharCode(c); return btoa(s); };
    return { got: b(F.got), res: b(F.res), files: [...F.files].map(([k, v]) => [k, b(v)]), writes: F.writes, upgrades: F.upgrades, mode: F.mode,
      status: document.getElementById("status").textContent, alert: document.getElementById("alert").textContent }; });
  await page.close();
  return { ...r, errors, outside, boot };
}
const same = (b64, want) => Buffer.compare(Buffer.from(b64, "base64"), Buffer.from(want)) === 0;
const a = await install(null);
console.log(a.status || a.alert);
check(a.mode === "mycel" && same(a.got, image) && !a.alert, "the loader got the package byte for byte, MYCEL came back");
check(same(a.res, region.subarray(32)), "the resource region byte for byte");
check(!a.boot && a.upgrades === 2, "no bootloader offered, none sent (the firmware's update entry and its loader, nothing more)");
check(a.writes.length === 20 && a.writes.every((f) => f.startsWith("/FM1/SHROOM/FACTORY/")), `the ${a.writes.length} factory files, no other file written`);
check(!a.errors.length && !a.outside.length, `no page error, nothing fetched from elsewhere ${[...a.errors, ...a.outside].join(" ").slice(0, 300)}`);
const b = await install(a.files);
check(b.writes.length === 0 && !b.alert, "a card that has the factory files (SHROOM's): nothing written to it");
await browser.close();
process.exit(fails ? 1 : 0);
