// SPDX-License-Identifier: MPL-2.0
// A module's own chapter (Groove's, FX's, ARP's, ENV's, LFO's, Melody's, Song's or Live's) played by a child: the real firmware (./build.sh --mycel --web), pressing wildly, then what blinks.
//   node tests/baukasten/tutor/groove.mjs app/build/emu/app.wasm [first seed] [seeds] [groove|fx|arp|env|lfo|melody|song|live]
// Checks: from an empty kit it can always be finished; pressed wildly it never hangs, and HOME is always the way out;
// it comes once per power-on; it saves nothing.
import fs from 'node:fs'
const [file, first = '1', count = '20', which = 'groove'] = process.argv.slice(2)
const mod = await WebAssembly.compile(fs.readFileSync(file))
const HOME = 1 << 6, SKIP = 1 << 12 | 1 << 13 | 1 << 5 | 1 << 4, STEP = ({ groove: 27, fx: 33, arp: 39, env: 45, lfo: 51, melody: 57, song: 63, live: 69 })[which]   // (six steps, the last one is over at once)
const KEY = { groove: 1, melody: 1 << 4, song: 1 << 6, live: 1 << 7 }   // (HOME's: W1, W3, W4, W5)
const OPEN = { fx: 0, env: 2, lfo: 3, arp: 8 }
const fail = (t) => { console.log('FAIL', t); process.exit(1) }
let seed = 1
const rnd = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return (seed >> 8) / 0x800000 }

async function chapter() {                           // past the tutorial, the module opened for the first time
  const zero = new Proxy({ clock_time_get: () => 0 }, { get: (t, k) => t[k] || (() => 0) })
  const { exports: x } = await WebAssembly.instantiate(mod, { wasi_snapshot_preview1: zero, env: zero })
  x._initialize?.(); x.web_master(2800); x.web_boot()
  const d = { x, btn: 0, keys: 0,
    run(ms) { for (let n = Math.round(ms * 44.1); n > 0; n -= 1024) x.web_render(Math.min(n, 1024)) },
    set(btn, keys) { d.btn = btn; d.keys = keys; x.web_buttons(btn); x.web_keys(keys) },
    tap(btn, keys = 0, ms = 90) { d.set(btn, keys); d.run(ms); d.set(0, 0); d.run(60) },
    open() { if (!KEY[which]) return d.tap(1 << OPEN[which]); d.set(HOME, 0); d.run(300); d.set(HOME, KEY[which]); d.run(90); d.set(HOME, 0); d.run(60); d.set(0, 0); d.run(90) },
    hint() { const v = x.mycel_tutor() >>> 0; return { on: v & 15, step: v >> 4 & 255, kind: v >> 12 & 15, id: v >> 16 & 255, way: v >> 25 & 1 ? -1 : 1 } } }
  d.run(700); d.set(SKIP, 0); d.run(250); d.set(0, 0); d.run(150); d.tap(2)
  if (d.hint().on) fail('the tutorial was not skipped')
  if (which === 'song') {                            // (a loop first: Groove's, by its own chapter)
    d.set(HOME, 0); d.run(300); d.set(HOME, 1); d.run(90); d.set(0, 0); d.run(90)
    for (let n = 0; d.hint().on === 1 && n < 400; n++) follow(d)
    d.tap(HOME); d.tap(1 << 5); d.tap(1 << 5); d.tap(0, 1); d.tap(0, 1 << 14); d.tap(HOME)
    d.set(HOME, 0); d.run(300); d.set(HOME, 1 << 3); d.run(90); d.set(0, 0); d.run(90)   // (and a bass, so that something is left)
    d.tap(1 << 9); d.tap(1 << 9); d.tap(0, 1); d.tap(HOME); d.tap(HOME)
  }
  if (which === 'melody') {                          // there has to be one: track 5, three notes recorded
    d.set(HOME, 0); d.run(300); d.set(HOME, 1 << 10); d.run(90); d.set(HOME, 0); d.run(60); d.set(0, 0); d.run(200)
    d.tap(1 << 11); d.run(200); for (const k of [7, 11, 14]) { d.tap(0, 1 << k); d.run(300) } d.tap(1 << 11); d.run(200)
  }
  d.open()
  if (d.hint().on !== 1 || d.hint().step !== STEP) fail(`no chapter: ${JSON.stringify(d.hint())}`)
  return d
}
function follow(d) {
  const h = d.hint()
  if (h.kind === 1) d.tap(1 << h.id, 0, 260)
  else if (h.kind === 2) {                           // a key; Song: one stays down, and then the other with it
    d.set(0, 1 << h.id); d.run(120)
    const next = d.hint()
    if (next.kind === 2 && next.id !== h.id) { d.set(0, 1 << h.id | 1 << next.id); d.run(90) }
    d.set(0, 0); d.run(60)
  } else if (h.kind === 4) { for (let n = 0; n < 4 && d.hint().kind === 4; n++) { d.x.web_enc(h.id, h.way); d.run(60) } }   // (a hand turns, it does not click)
  else d.run(200)
}
function wild(d, home) {
  const r = rnd()
  if (r < .3) { let b = d.btn ^ 1 << Math.floor(rnd() * 14); if (!home) b &= ~HOME; if ((b & SKIP) === SKIP) b = 0; d.set(b, d.keys) }
  else if (r < .7) d.set(d.btn, d.keys ^ 1 << Math.floor(rnd() * 27))
  else d.x.web_enc(Math.floor(rnd() * 7), Math.floor(rnd() * 9) - 4)
  if (rnd() < .2) d.set(0, 0)
  d.run(20 + rnd() * 200)
}
let out = 0
function mine(d) {                                   // still in this chapter
  const h = d.hint()
  if (h.on !== 1 || h.step < STEP || h.step > STEP + 5) return false
  d.last = h.step
  return true
}
for (let s = +first; s < +first + +count; s++) {
  seed = s * 7919
  let d = await chapter()
  const writes = d.x.web_store_writes(), left = s % 3 === 0      // every third: HOME among the wild presses
  let n = 0
  for (; d.hint().on === 1; n++) {
    if (n > 1500) fail(`seed ${s}: stuck, ${JSON.stringify(d.hint())}`)
    if (rnd() < (s % 3 ? .3 : .5)) for (let i = rnd() * 12; i > 0 && mine(d); i--) wild(d, left)
    if (!mine(d)) break                            // (it was over, and the wild presses opened another module's)
    d.set(0, 0); d.run(40)
    if (d.hint().on === 1) follow(d)
  }
  if (!left && d.last < STEP + 4) fail(`seed ${s}: over in step ${d.last}`)
  if (d.hint().on === 2) fail(`seed ${s}: a finale`)
  if (left) out++
  if (d.x.web_store_writes() !== writes) fail(`seed ${s}: something was saved`)
  for (let i = 0; i < 5; i++) d.tap(HOME)
  d.open()
  if (d.hint().on) fail(`seed ${s}: the chapter a second time`)
  // out by one tap, from any step
  d = await chapter()
  for (let i = Math.floor(rnd() * 12); i > 0; i--) follow(d)
  if (d.hint().on === 1) { d.tap(HOME); if (d.hint().on) fail(`seed ${s}: HOME did not lead out`) }
}
console.log(`PASS ${count} chapters, ${out} of them with HOME pressed at random, nothing saved, never twice`)
