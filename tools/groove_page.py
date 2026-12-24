#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""A module to try in a browser: the tutorial's page (tools/tutor_page.py) with the tutorial skipped and its own text. After
./build.sh --mycel --web, writes app/build/groove or app/build/fx.   tools/groove_page.py [groove|fx]"""
import base64
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WHICH = sys.argv[1] if len(sys.argv) > 1 else "groove"
NAME, SEARCH, WAY, KNOBS, NOTE, TRACK = {
    "groove": ("Groove", "acht fertige Rhythmen, mehr oder weniger Schläge, Swing und Fills",
               "<li>Tipp auf HOME. Die Karte mit allen Bausteinen geht auf.</li><li>Tipp auf die erste weiße Taste. Beim "
               "ersten Mal startet das kleine Kapitel.</li>",
               ("welcher Rhythmus", "wenige oder viele Schläge", "Swing, für alle Spuren",
                "Fill nie, jeden vierten, jeden zweiten oder jeden Takt"),
               "SEL behält den Rhythmus, HOME verwirft ihn. Ein selbst gebauter Beat bleibt erhalten, der neue kommt auf "
               "einen freien Platz daneben.", 0),
    "fx": ("FX", "acht Effekte mit Bild, von Raum über Echo bis Feuer, mit vier Reglern",
           "<li>Tipp auf FX. Beim ersten Mal startet das kleine Kapitel.</li>",
           ("welcher Effekt: Raum, Roboter, Echo, Zittern, Schere, Wirbel, Chor, Feuer", "wie viel davon",
            "zum Beispiel wie groß der Raum ist oder wie schnell das Echo kommt",
            "zum Beispiel wie lange der Raum nachklingt oder wie oft das Echo kommt"),
           "Auf einer leeren Spur spielt FX von selbst ein paar Töne, damit du jeden Dreh hörst. SEL behält den Effekt, HOME "
           "verwirft ihn. Jede Spur hat ihren eigenen: HOME und eine schwarze Taste wechselt die Spur.", 4),
}[WHICH]
OUT = ROOT / "app" / "build" / WHICH
OUT.mkdir(parents=True, exist_ok=True)
page = (ROOT / "app/web/tutor/index.html").read_text()


def put(old, new, regex=False):
    global page
    found = len(re.findall(old, page, re.S)) if regex else page.count(old)
    assert found == 1, (found, old[:60])
    page = re.sub(old, lambda _: new, page, count=1, flags=re.S) if regex else page.replace(old, new)


put("<title>MYCEL-Tutorial</title>", f"<title>MYCEL {NAME}</title>")
put(r'<meta name="claude:search" content="[^"]*">',
    f'<meta name="claude:search" content="Spielbarer Entwurf des Bausteins {NAME} für die Groovebox-Firmware MYCEL auf dem '
    f'FM-1: {SEARCH}, auf einem gezeichneten FM-1.">', True)
put("<h1>MYCEL</h1>", f"<h1>MYCEL {NAME}</h1>")
put(r' <h2>Für die Großen</h2>.*?</ol>\n', f""" <h2>So kommst du zu {NAME}</h2>
 <ol class="way"><li>Tipp auf den Pilz.</li>{WAY}</ol>
 <p>Mach einfach, was blinkt: PLAY, dann ein Regler nach dem anderen, am Ende SEL. HOME führt jederzeit hinaus. Regler ziehst du mit dem Finger, am Computer geht auch das Mausrad.</p>
 <h2>Die vier Regler</h2>
 <ul><li><b>Blau:</b> {KNOBS[0]}</li><li><b>Grün:</b> {KNOBS[1]}</li><li><b>Gelb:</b> {KNOBS[2]}</li><li><b>Orange:</b> {KNOBS[3]}</li></ul>
 <p>{NOTE}</p>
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
# straight past the tutorial, to the eight tracks (FX: with the melody chosen, HOME + its black key)
put(r"\$\('skip'\)\.onclick = async .*?\n}\n", """async function past() {
  await wait(900)
  input(1 << 12 | 1 << 13 | 1 << 5 | 1 << 4); await wait(250); input(); await wait(150)
  input(1 << 1); await wait(90); input()
  const track = 0
  if (track) for (const k of [0, 1 << [1, 3, 5, 8, 10][track], 0]) { await wait(120); send({ t: 'in', b: 1 << HOME, k }) }
  await wait(60); input()
}
""".replace("track = 0", f"track = {TRACK}"), True)
put("$('go').hidden = true; boot() })", "$('go').hidden = true; boot(); return past() })")
put("on ? off() : boot() }", "if (on) off(); else { boot(); await past() } }")
put("off(); await wait(500); boot(); $('msg').textContent = 'Wieder am Anfang, wie am Gerät.'",
    "off(); store = {}; await wait(300); boot(); await past(); $('msg').textContent = 'Alles ist wieder leer.'")
panel = re.sub(r"^export\s+", "", (ROOT / "base/web/fm1panel.js").read_text(), flags=re.M)
put("{{PANEL_JS}}", panel)
(OUT / "index.html").write_text(page)
wasm = (ROOT / "app/build/emu/app.wasm").read_bytes()
assert b"mycel_tutor" in wasm, "not MYCEL's: ./build.sh --mycel --web first"
(OUT / "mycel-wasm.js").write_text(f'"use strict";\n// {ROOT.name}: app.wasm, MYCEL {NAME}\nconst MYCEL_WASM = "{base64.b64encode(wasm).decode()}";\n')
print(OUT, sum(f.stat().st_size for f in OUT.iterdir()), "B")
