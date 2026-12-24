#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Groove to try in a browser: the tutorial's page (tools/tutor_page.py) with the tutorial skipped and its own text. After
./build.sh --mycel --web, writes app/build/groove.   tools/groove_page.py"""
import base64
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "app" / "build" / "groove"
OUT.mkdir(parents=True, exist_ok=True)
page = (ROOT / "app/web/tutor/index.html").read_text()


def put(old, new, regex=False):
    global page
    found = len(re.findall(old, page, re.S)) if regex else page.count(old)
    assert found == 1, (found, old[:60])
    page = re.sub(old, lambda _: new, page, count=1, flags=re.S) if regex else page.replace(old, new)


put("<title>MYCEL-Tutorial</title>", "<title>MYCEL Groove</title>")
put(r'<meta name="claude:search" content="[^"]*">',
    '<meta name="claude:search" content="Spielbarer Entwurf des Bausteins Groove für die Groovebox-Firmware MYCEL auf dem '
    'FM-1: acht fertige Rhythmen, mehr oder weniger Schläge, Swing und Fills, auf einem gezeichneten FM-1.">', True)
put("<h1>MYCEL</h1>", "<h1>MYCEL Groove</h1>")
put(r' <h2>Für die Großen</h2>.*?</ol>\n', """ <h2>So kommst du zu Groove</h2>
 <ol class="way"><li>Tipp auf den Pilz.</li><li>Tipp auf HOME. Die Karte mit allen Bausteinen geht auf.</li><li>Tipp auf die erste weiße Taste. Beim ersten Mal startet das kleine Kapitel.</li></ol>
 <p>Mach einfach, was blinkt: PLAY, dann ein Regler nach dem anderen, am Ende SEL. HOME führt jederzeit hinaus. Regler ziehst du mit dem Finger, am Computer geht auch das Mausrad.</p>
 <h2>Die vier Regler</h2>
 <ul><li><b>Blau:</b> welcher Rhythmus</li><li><b>Grün:</b> wenige oder viele Schläge</li><li><b>Gelb:</b> Swing, für alle Spuren</li><li><b>Orange:</b> Fill nie, jeden vierten, jeden zweiten oder jeden Takt</li></ul>
 <p>SEL behält den Rhythmus, HOME verwirft ihn. Ein selbst gebauter Beat bleibt erhalten, der neue kommt auf einen freien Platz daneben.</p>
 <div class="acts"><button id="cycle">Von vorn anfangen</button></div>
 <p id="msg" role="status"></p>
 <p>Hier läuft die echte MYCEL-Firmware, das Tutorial ist übersprungen. Hältst du HOME kurz gedrückt, bleibt es unten, bis du die zweite Taste antippst. So geht mit einem Finger auch HOME und REC, das nimmt den letzten Schritt zurück.</p>
""", True)
put("#msg{", ".way{columns:1}\n#msg{")
# HOME held for a moment stays down for the second press: one finger is enough
put("held.set(id, [kind, i]); input()\n", "held.set(id, [kind, i]); since = kind === 'b' && i === HOME ? performance.now() : 0; input()\n")
put("    if (!held.delete(id)) return\n",
    "    if (!held.delete(id)) return\n    if (kind === 'b' && i === HOME && since && performance.now() - since > 300) stick = true\n")
put("let stick = false ", "let since = 0, stick = false ")
put("stick = !stick && (state.tu >>> 24 & 1) === 1 ", "{ if (stick) id = 'off'; stick = false } ")
put("    held.set(id, [", "    if (id === 'off') { input(); return }\n    held.set(id, [")
# straight past the tutorial, to the eight tracks
put(r"\$\('skip'\)\.onclick = async .*?\n}\n", """async function past() {
  await wait(900)
  input(1 << 12 | 1 << 13 | 1 << 5 | 1 << 4); await wait(250); input(); await wait(150)
  input(1 << 1); await wait(90); input()
}
""", True)
put("$('go').hidden = true; boot() })", "$('go').hidden = true; boot(); return past() })")
put("on ? off() : boot() }", "if (on) off(); else { boot(); await past() } }")
put("off(); await wait(500); boot(); $('msg').textContent = 'Wieder am Anfang, wie am Gerät.'",
    "off(); store = {}; await wait(300); boot(); await past(); $('msg').textContent = 'Alles ist wieder leer.'")
panel = re.sub(r"^export\s+", "", (ROOT / "base/web/fm1panel.js").read_text(), flags=re.M)
put("{{PANEL_JS}}", panel)
(OUT / "index.html").write_text(page)
wasm = (ROOT / "app/build/emu/app.wasm").read_bytes()
assert b"mycel_tutor" in wasm, "not MYCEL's: ./build.sh --mycel --web first"
(OUT / "mycel-wasm.js").write_text(f'"use strict";\n// {ROOT.name}: app.wasm, MYCEL Groove\nconst MYCEL_WASM = "{base64.b64encode(wasm).decode()}";\n')
print(OUT, sum(f.stat().st_size for f in OUT.iterdir()), "B")
