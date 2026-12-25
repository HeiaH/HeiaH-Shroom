// SPDX-License-Identifier: MPL-2.0
// MYCEL's tutorial played by a child: the real firmware (./build.sh --mycel --web), pressing wildly, then what blinks.
//   node tests/baukasten/tutor/play.mjs app/build/emu/app.wasm [first seed] [seeds]
// Checks: it can always be finished, whatever was pressed before; a saved project's bytes never change; with no free slot
// nothing is written at all; the four buttons open the last project from every chapter; power off and on starts again.
import fs from 'node:fs'
const [file, first = '1', count = '12'] = process.argv.slice(2)
const mod = await WebAssembly.compile(fs.readFileSync(file))
const WHITE = [0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26]
const HOME = 1 << 6, SKIP = 1 << 12 | 1 << 13 | 1 << 5 | 1 << 4
const fail = (t) => { console.log('FAIL', t); process.exit(1) }
const same = (a, b) => a.length === b.length && a.every((v, i) => v === b[i])

async function power(store = {}) {
  const zero = new Proxy({ clock_time_get: () => 0 }, { get: (t, k) => t[k] || (() => 0) })
  const { exports: x } = await WebAssembly.instantiate(mod, { wasi_snapshot_preview1: zero, env: zero })
  x._initialize?.()
  for (const [o, b] of Object.entries(store)) {
    new Uint8Array(x.memory.buffer, x.web_store(+o), b.length).set(b)
    x.web_store_set_len(+o, b.length)
  }
  x.web_master(2800); x.web_boot()
  const d = { x, btn: 0, keys: 0,
    run(ms) { for (let n = Math.round(ms * 44.1); n > 0; n -= 1024) x.web_render(Math.min(n, 1024)) },
    set(btn, keys) { d.btn = btn; d.keys = keys; x.web_buttons(btn); x.web_keys(keys) },
    tap(btn, keys = 0, ms = 90) { d.set(btn, keys); d.run(ms); d.set(0, 0); d.run(60) },
    hint() { const v = x.mycel_tutor() >>> 0; return { on: v & 15, step: v >> 4 & 255, kind: v >> 12 & 15, id: v >> 16 & 255, hold: v >> 24 & 1, way: v >> 25 & 1 ? -1 : 1 } },
    store() { const s = {}; for (let o = 0; o < x.web_nobj(); o++) { const n = x.web_store_len(o); if (n >= 0) s[o] = new Uint8Array(x.memory.buffer, x.web_store(o), n).slice() } return s } }
  d.run(600)
  return d
}
function follow(d) {                                 // one press of what the tutorial asks for
  const h = d.hint()
  if (h.kind === 1 && h.hold) { d.set(HOME, 0); d.run(420); d.set(HOME | 1 << h.id, 0); d.run(90); d.set(HOME, 0); d.run(60); d.set(0, 0); d.run(60) }
  else if (h.kind === 1) d.tap(1 << h.id, 0, 260)         // (a child's slow finger)
  else if (h.kind === 4) { for (let n = 0; n < 4 && d.hint().kind === 4; n++) { d.x.web_enc(h.id, h.way); d.run(60) } }   // (a hand turns, it does not click)
  else if (h.kind === 3) { d.tap(0, 1 << WHITE[Math.floor(rnd() * 16)]); if (rnd() < .3) d.run(2700) }   // (then REC offers the end)
  else if (h.kind === 2 && !h.hold) d.tap(0, 1 << h.id)
  else if (h.kind === 2) { d.set(HOME, 0); d.run(420); d.set(HOME, 1 << h.id); d.run(90); d.set(HOME, 0); d.run(60); d.set(0, 0); d.run(60) }
  else d.run(200)
}
function wild(d) {                                   // anything at all, several fingers, never the four together
  const r = rnd()
  if (r < .3) { let b = d.btn ^ 1 << Math.floor(rnd() * 14); if ((b & SKIP) === SKIP) b = 0; d.set(b, d.keys) }
  else if (r < .8) d.set(d.btn, d.keys ^ 1 << Math.floor(rnd() * 27))
  else d.x.web_enc(Math.floor(rnd() * 7), Math.floor(rnd() * 9) - 4)
  if (rnd() < .2) d.set(0, 0)
  d.run(20 + rnd() * 200)
}
let seed = 1
const rnd = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return (seed >> 8) / 0x800000 }
function finish(d, mess, note) {
  let presses = 0, last = 0, stuck = 0
  while (d.hint().on === 1) {
    if (rnd() < mess) for (let n = rnd() * 12; n > 0 && d.hint().on === 1; n--) wild(d)   // (the drop falls by itself: the finale may come right then)
    if (d.hint().on === 2) break
    d.set(0, 0); d.run(40)
    if (d.hint().on !== 1) break
    follow(d)
    const step = d.hint().step
    stuck = step === last ? stuck + 1 : 0
    last = step
    if (++presses > 3000 || stuck > 1200) fail(`${note}: stuck in chapter ${step + 1}, hint ${JSON.stringify(d.hint())}`)
  }
  if (d.hint().on !== 2) fail(note + ': no finale')
  return presses
}

// What a second look found (0.2.1), each played out once
{
  const until = (d, step) => { for (let n = 0; d.hint().step < step && n < 3000; n++) follow(d) }
  const blank = await power(), empty = blank.store()
  finish(blank, 0, 'first song')
  // a slot with something it cannot read is not empty
  const song = blank.store(), odd = {}
  for (const o in song) if (!empty[o] || !same(empty[o], song[o])) odd[o] = song[o].slice()
  for (const o in odd) for (let i = 0; i < odd[o].length; i += 3) odd[o][i] ^= 0x5a
  let d = await power({ ...odd })
  finish(d, 0, 'an unreadable slot')
  if (d.x.mycel_slot() !== 1) fail(`an unreadable slot: saved in ${d.x.mycel_slot()}`)
  // the keys lent out while it records: nothing counts, and the way back is shown
  d = await power(); until(d, 10); follow(d); while (d.hint().kind !== 3) follow(d)
  for (let n = 0; n < 2 && d.hint().kind === 3; n++) d.tap(1 << 9, 0, 80)
  const h = d.hint()
  if (h.kind !== 1 || h.id !== 9) fail(`keys lent out while recording: ${JSON.stringify(h)}`)
  finish(d, 0, 'after lending the keys')
  // HOME and another button in one pass: only HOME
  d = await power(); until(d, 14); d.set(0, 0); d.run(300)
  const dirty = JSON.stringify(d.hint())
  d.set(HOME | 1 << 11, 0); d.run(60); d.set(0, 0); d.run(1700)
  if (d.x.web_lit_buttons() >> 11 & 1 && d.hint().id !== 11) fail('HOME+REC in one pass recorded')
  finish(d, 0, 'after HOME+REC')
  console.log('second look: unreadable slot kept, lent keys, HOME+REC')
}
for (let s = +first; s < +first + +count; s++) {
  seed = s * 7919
  let store = {}, line = []
  for (let slot = 0; slot < 3; slot++) {             // three days, three songs
    const d = await power(store), before = d.store()
    if (d.hint().on !== 1 || d.hint().step) fail('no fresh start')
    line.push(finish(d, slot ? .35 : 0, `seed ${s}, song ${slot + 1}`))
    if (d.x.mycel_slot() !== slot) fail(`seed ${s}: song ${slot + 1} saved in ${d.x.mycel_slot()}`)
    store = d.store()
    for (const o in before) if (!same(before[o], store[o])) fail(`seed ${s}: object ${o} changed by song ${slot + 1}`)
  }
  const full = await power(store), writes = full.x.web_store_writes()
  finish(full, .35, `seed ${s}, all slots full`)
  if (full.x.web_store_writes() !== writes) fail(`seed ${s}: written with all slots full`)
  const d = await power(store), w = d.x.web_store_writes(), stop = Math.floor(rnd() * 12)
  for (let n = 0; d.hint().step < stop && n < 3000; n++) follow(d)
  for (let n = 0; n < 10; n++) wild(d)
  d.set(0, 0); d.run(40); d.set(SKIP, 0); d.run(100)
  if (d.hint().on || d.x.mycel_slot() !== 2) fail(`seed ${s}: the four buttons in chapter ${stop + 1}: ${JSON.stringify(d.hint())} slot ${d.x.mycel_slot()}`)
  d.set(0, 0); d.run(300)
  if (d.x.web_store_writes() !== w) fail(`seed ${s}: the four buttons wrote`)
  console.log(`seed ${s}: finished after ${line.join(', ')} presses, songs untouched, way out from chapter ${stop + 1}`)
}
