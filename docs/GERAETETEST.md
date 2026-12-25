# MYCEL am echten FM-1 prüfen

Der Ablauf für jede Änderung an MYCEL: bauen, im Simulator prüfen, von zwei anderen Modellen gegenlesen lassen, auf dem
FM-1 vergleichen. Das FM-1 hängt dabei mit einem USB-Datenkabel am Mac. Eine Webcam oder ein Audiokabel braucht es nicht.
Sieht der Mac das FM-1 nicht: Kabel stecken lassen, FM-1 aus- und einschalten. Neues Zubehör muss in macOS erlaubt sein
(System Settings > Privacy & Security > Accessories).

- **Bedienen:** Die Firmware nimmt Tasten und Regler über USB-MIDI an (`base/tools/fm1_remote.py`).
- **Hören:** Das FM-1 ist am Mac ein Audioeingang mit zehn Kanälen, der Master auf 1 und 2, die acht Spuren auf 3 bis 10.
- **Sehen:** Eine Testversion schickt ihr Display als Bild. Normale Versionen können das nicht, und
  `fm1_remote.py screen` liefert bei MYCEL keinen Text.

Stand 23.12.2026: am echten FM-1 gelaufen (0.1 aufgenommen, gesichert, 0.2.1 aufgespielt, wieder aufgenommen, Bilder geholt).

## Einmal einrichten (Mac)

```
python3 -m venv ~/.fm1-lab && ~/.fm1-lab/bin/pip install numpy mido python-rtmidi sounddevice
~/.fm1-lab/bin/python tools/fm1_lab.py check
```

macOS fragt beim ersten Aufnehmen nach dem Mikrofon. Gemeint ist der USB-Eingang des FM-1. Ohne Erlaubnis ist die
Aufnahme still.

## Eine Änderung prüfen

1. **Bauen.** Testversion mit Display-Übertragung und ohne Bluetooth:
   `FM1B_OPT_IR=1 ./build.sh --mycel --card --dev --release X`. Sie passt in den Speicher (23.12.2026: 477.648 B).
   Bluetooth prüft man mit der normalen Version.
2. **Simulator.** Vorher und nachher aufnehmen und vergleichen:

   ```
   tools/fm1_lab.py run tests/geraet/klang.xy vorher --host app/build/host/mycel-card_host
   tools/fm1_lab.py compare vorher nachher --report bericht.md
   ```

3. **Gegenlesen.** `tools/zweitpruefung.sh` lässt GPT (Codex) und Gemini (Antigravity CLI) die Änderung gleichzeitig
   lesen, ohne sie zu ändern. Wer die Änderung geschrieben hat, prüft jeden Befund am Code, bevor er etwas umbaut.
4. **Aufs FM-1.** `tools/fm1_lab.py flash PAKET.fwsc --backup-dir ORDNER --yes` sichert erst den ganzen internen Speicher
   mit M-Flasher (macOS fragt nach dem Passwort) und installiert dann über USB-MIDI. Ohne vollständige Sicherung wird
   nichts installiert. Die Speicherkarte ist in der Sicherung nicht enthalten.
5. **Gerät.** Dieselben zwei Befehle wie im Simulator ohne `--host`. Ab MYCEL 0.2 kommt `--skip-tutorial` dazu, das
   überspringt das Tutorial mit OCT-, OCT+, GLO und EDIT. Am aussagekräftigsten ist der Vergleich FM-1 vorher
   gegen FM-1 nachher. Simulator gegen FM-1 passt nur, wenn auf beiden dasselbe Projekt offen ist.

`compare` meldet alles über diesen Grenzen: 1,5 dB Pegel, 3 dB Klangfarbe im Mittel oder 8 dB in einem Frequenzband,
40 ms Einsatz, 1 % der Bildpunkte. Das FM-1 schwankt aber von selbst, bei
den Trommeln um bis zu 20 dB in einem Frequenzband. Deshalb die alte Firmware zweimal aufnehmen und beide angeben:
`compare vorher nachher --again vorher2` erlaubt je Spur das Anderthalbfache dieser Schwankung.

## Schutz der Songs

- Vor einem Lauf den offenen Song speichern und einen leeren Platz öffnen. Die Szenarien ändern das offene Projekt nur
  im Arbeitsspeicher.
- `SAVE` ist in Szenarien gesperrt.
- Flashen, Zurückspielen und der Download-Modus brauchen jedes Mal HeiaHs Ja, solange nichts anderes vereinbart ist.

## M-Flasher auf der Kommandozeile

`/Applications/M-Flasher.app/Contents/MacOS/M-Flasher BEFEHL`

| Befehl | Wirkung |
|---|---|
| `find` | zeigt Geräte, ändert nichts |
| `download-mode --port NAME`, `restart` | in den Download-Modus und zurück |
| `info`, `backup ORDNER` | liest den internen Speicher (1 MiB) |
| `firmware PAKET --yes --restart` | installiert, sichert vorher selbst |
| `restore SICHERUNG.bin` | der Weg zurück |
| `run-ram BILD --addr 0x01C28000` | startet ein kleines eigenes Programm im RAM, nach Aus und Ein ist es weg |

`run-ram` eignet sich für kleine Hardware-Versuche. MYCEL selbst läuft so nicht, es wird aus dem Flash ausgeführt.

## Das Tutorial von GPT und Gemini spielen lassen

`tools/tutor_play.py` zeigt GPT oder Gemini nur, was ein Kind sieht: das Bedienfeld mit seinen Lichtern und das Display, in vier
Augenblicken, damit Blinken zu sehen ist. Das Modell sagt, was es drücken möchte, und das Werkzeug drückt es. Es bekommt
keine Anleitung und keinen Code. Wo es hängen bleibt, sind die Bilder vermutlich nicht deutlich genug.

```
FM1B_MIRROR=1 ./build.sh --mycel --card --host --no-ble
tools/tutor_play.py AUSGABE --player codex --model gpt-6.3-astra --card --host app/build/host/mycel-card-usb_host   # im Simulator
tools/tutor_play.py AUSGABE --player gemini --model gemini-4-neon-low                                       # auf dem FM-1
```

Den FM-1 vorher aus- und einschalten; er braucht eine Testversion mit `--dev`. SAVE wird dort nie gedrückt: Wer bis SAVE kommt,
hat es geschafft. In `AUSGABE` liegen alle Bilder und `log.jsonl` mit dem, was das Modell verstanden hat und was unklar war.
Python braucht dafür zusätzlich Pillow.

## Modelle

| Aufgabe | Modell |
|---|---|
| Schreiben | Claude Opus |
| Gegenlesen, Klang beurteilen, Bilder | GPT-6.3 Astra: `CODEX_MODEL=gpt-6.3-astra` |
| Gegenlesen, Tempo und Speicher | Gemini 4 Neon: `GEMINI_MODEL=gemini-4-neon-xhigh` |

Beide laufen über die eigenen Zugänge auf dem Mac. Das Skript findet sie auch in der ChatGPT- und der Gemini-App. T3 Code (`brew install --cask t3-code`) zeigt Claude Code, Codex und
Antigravity in einem Fenster. Für die Skripte hier ist es nicht nötig.
