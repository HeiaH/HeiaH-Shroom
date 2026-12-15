# HeiaH-Shroom – Entwicklungsstand

## Stand und Umfang

Die [Roadmap](ROADMAP.md) beschreibt den Gesamtplan. Dieser Arbeitsstand umfasst die technische Referenz aus Phase 0 und die erste PAD-Etappe aus Phase 1. Der PAD-Commit `531b55b` entstand vor der vollständigen Roadmap. Die Referenz wurde deshalb separat aus dem unveränderten Fork-`main` aufgebaut. KEYS und weitere Ansichten sind eigene Schritte.

| Referenz | Version |
| --- | --- |
| Fork-`main` | `b34c0c8a4891f36f0738fbb8070d7857dfc1fa5f` |
| PAD-Implementierung | `531b55b8a1d114c17b3828b2c620ff13053b8427` |
| fm1-base, `base/` | `56d998ee08edf456e52baa501ff2e2a6b1829c6e` |
| felucca-bsp, `base/bsp/` | `eb01a61b0a0fb0a356aadd34838ae6f215f1654b` |
| AC79 SDK für Paketdaten | `d179b4484759423312073f5fbb232501aa491047` |
| Build-Werkzeuge | Host-C-Compiler, Python/Pillow mit libraqm, pi32v2 LLVM `23.1.6-2`, Emscripten `6.0.10` |
| Optionaler Screenreader des Emulators | fm1-reader `2f49d91c142b1304fc5654496b35d40607d8511e` |

## Phase 0 – Technische Bestandsaufnahme

### Quellcode, Daten und Ausführung

| Bereich | Aktuelle Implementierung und Relevanz |
| --- | --- |
| Plattform | [app/app.h](app/app.h) und [app/app.c](app/app.c) verbinden die App mit fm1-base. Das Gerät baut die UI in `base/device/unity.c` ein, der native Host in `base/host/plat_host.c`. Die hardwareabhängigen Zusätze liegen in [app/plat_loom.c](app/plat_loom.c). |
| UI- und Eingabezustand | [app/pages.c](app/pages.c) enthält `ui`, Seiten- und Gruppentabellen, Labels und Renderer. [app/ui.c](app/ui.c) verarbeitet Tasten, Modifier, Encoder, Menüs, Transport und UI-Aktionen. `ui.kmode[]` und `ui.knote[]` speichern die Rolle und Note einer gedrückten Taste für ihr Loslassen. `ui.step_mode_mask` speichert die manuell auf STEP gestellten Spuren als flüchtigen UI-Zustand. |
| Zwei Eingabepfade | `app_tick()` liest die Tastatur mit 1 kHz und schickt Note-On/Off aus `tk_route[]` und `tk_on[]` früh an die Engine. `key_plays()` prognostiziert die Route. `key_down()` entscheidet im UI-Loop über die Aktion, `keyboard_down()` übernimmt Spielaktionen und Schrittaufnahme. `tk_take()` vermeidet doppelte Noten. `tk_settle()` korrigiert eine abweichend prognostizierte Route. |
| Sequencer und Pattern | [app/seq/pattern.h](app/seq/pattern.h), [pattern.c](app/seq/pattern.c), [seq.h](app/seq/seq.h) und [seq.c](app/seq/seq.c) definieren gemeinsame Pattern für Anzeige, Bearbeitung und Wiedergabe. `step_t` besteht aus 12 Bytes und enthält Noten oder eine Drum-Bitmaske, Velocity, Länge, Nudge, bis zu zwei Tricks und eine Bedingung. `tpat_t` verweist auf gepoolte Step-Seiten und hat bis zu 256 Steps. `pat_st()` liest, `pat_stw()` weist bei Bedarf Speicher zu. Locks und Drumsound-spezifische Werte nutzen Lanes. Scenes wählen Track-Pattern. Weave und Conductor transformieren bei der Wiedergabe. |
| Recording und Audio | `rec_down()`, `rec_up()`, `rec_tap()` und `rec_begin()` steuern Aufnahmestatus und Undo. Schrittaufnahme im Stillstand läuft mit `step_rec_key()` in der UI. [app/engine.c](app/engine.c) übernimmt `C_KEY` aus der Queue und reicht ihn an `seq_key()` für Timing, Live-Spiel und Aufnahme weiter. Auto, Overdub, Replace und Extend existieren bereits. [app/dsp/](app/dsp/) implementiert Sound Engines und FX. |
| Display | `draw_steps_as()` zeichnet die 240 × 240-LCD-Ansicht mit 16 Steps pro Takt und übernimmt den Playhead aus `eng_step[]`. `draw_tag()` und der Steps-Kopf ergänzen Takt und Klang. `begin_main()` und die Panel-Signaturen überspringen unveränderte Regionen. [app/gfx_loom.c](app/gfx_loom.c) zeichnet Text und UI-Elemente und unterstützt den Layout-Audit. |
| Web und Export | fm1-base erzeugt WASM, Panel und AudioWorklet. [tools/emu_page.py](tools/emu_page.py) ergänzt die Fork-Hilfe aus [app/web/emu/page.html](app/web/emu/page.html). [app/web/emu/app.js](app/web/emu/app.js) ergänzt die Browser-Eingaben. [app/render.c](app/render.c) dient dem WAV-Export aus einer Szene oder einem Song im Browser. Der LCD-Renderer liegt in `app/pages.c` und `app/gfx_loom.c`. |
| Speicherung und MIDI | [app/project.c](app/project.c) serialisiert versionierte Projekte, Pattern und Presets und migriert alte Stände. [app/lz.c](app/lz.c) komprimiert deren Daten und [app/midicc.c](app/midicc.c) behandelt CC und Program Change. [app/samples.c](app/samples.c) pflegt den getrennten Samplespeicher. PAD schreibt über die vorhandene Aufnahme und hat kein eigenes Dateiformat. |
| Build und Lizenz | [build.sh](build.sh) und [app/fm1.toml](app/fm1.toml) konfigurieren Host, Web, Standard- und SD-Firmware. [.github/workflows/release.yml](.github/workflows/release.yml) verwendet den geteilten Builder, initialisiert Submodule und baut Test-Artefakte bei manuellem Start sowie Releases für Versions-Tags. Der Workflow testet, prüft Prüfsummen und attestiert Pakete. [LICENSING.md](LICENSING.md) listet die Ursprünge und Lizenzen. Firmware und Emulator als Ganzes stehen unter GPL-3.0-only. |

### Tasten und Modifier

Das [Handbuch](docs/MANUAL.md#the-buttons) führt die Bedienung pro Seite. Die Zuordnung unten fasst die physischen Bedienelemente und die für Performance-Eingaben relevanten Vorränge aus `input()`, `key_down()`, `button_up()`, `knob()` und `holds()` zusammen.

| Steuerung | Normal | Kontext und Modifier |
| --- | --- | --- |
| HOME | Arrange, dort Song | Anfrage abbrechen bzw. Liste schließen. Gehalten mit REC Undo, PLAY Redo, SELECT Tempo, PRESETS Szenen und Drehreglern Standardwerte auf geeigneten Seiten. Unterdrückt normale Klaviaturaktionen. |
| SEQ | Steps, auf MOD Lanes | Gehalten temporäre Klaviatur und Soundwahl. Bei Kit und schwarzer Taste im STEP-Modus klangloses Anwählen. Mit PLAY vom angezeigten Takt starten bzw. Song-Wechsel loopen. Mit OCT Pattern oktavieren und mit PRESETS Sound wählen. Gehaltener melodischer Step und SEQ aktiviert Chord Editing. |
| SEL | Seitenliste, Zeile ausführen oder bestätigen | Gehaltener Step und SEL öffnet seine Liste. Gehalten und Drehregler löscht Locks bzw. Automation, auf Mix mit schwarzer Taste Wet-only und mit PLAY All Notes Off. SEQ gehalten und SEL gedrückt wechselt STEP/PAD auf Kit-Steps ohne gehaltenen Step oder offene Liste. |
| PLAY | Transport starten oder stoppen | Mit REC Live-Aufnahme, mit SEQ Taktstart oder Song-Loop, mit HOME Redo, mit SEL All Notes Off. |
| REC | Gestoppt Schrittaufnahme. Laufend gedrückt Momentaufnahme oder als Tap eingerastet. | PLAY startet eine Aufnahme. REC plus Regler sind je nach Seite und Transport Aufnahmeoptionen oder aufgenommene Reglerbewegungen. In Schrittaufnahme mit OCT Step leeren oder Cursor versetzen. |
| EDIT | Engine und Sound-Seiten | Gehaltener Step plus EDIT öffnet Engine-Locks. Auf der Sound-Seite spielt gehaltenes EDIT die Klaviatur und ALGORITHM wählt die Engine. |
| ENV, FX, LFO | Envelope/Filter, Effekte/Sends/Throws und LFO | Mit gehaltenem Step öffnen sie die passenden Lock-Seiten. Gehalten zeigen die Seitentasten ihre Hilfe. |
| ARP | Players und Weave | Mit gehaltenem Step öffnet ARP die Tricks. |
| GLO | Mix, globale FX/Master, globaler LFO und Setup | SELECT navigiert zwischen den Seiten. Die schwarze Klaviatur schaltet u. a. Track-Routing im globalen LFO. |
| SAVE | Speichern | Mit weißer Taste Projekt-Slot oder User-Preset. Die Speicherfunktion übernimmt den Tastendruck vor dem Spielmodus. |
| OCT− / OCT+ | Spieloktave auf Sound-Seiten, Takt auf Steps, Szenenbank auf Arrange/Song | Chord Editing nutzt die Spieloktave. Gehaltener Step nudgt. REC bewegt oder leert den Schrittaufnahme-Cursor. SEQ transponiert das Pattern. Slices verarbeiten Split/Merge im eigenen Kontext. Der Geräte-Update-Modus ist ein separater Plattform-Shortcut. |
| SELECT | Seite wechseln | In Listen Zeile wählen, in Lock-Ansicht Lock-Seite wechseln, mit HOME Tempo setzen. |
| ALGORITHM | Track auswählen | In Listen Wert setzen, bei gehaltenem EDIT Engine wählen, auf MOD Lanes auswählen. |
| PRESETS | Kontextabhängig Preset, Sample, Pattern oder Drum-Sound wählen | HOME wählt Szenen. Auf Kit-Steps wechselt PRESETS bei gehaltenem Step zwischen seinen Drum-Sounds, sodass Chance und Tricks deren jeweilige Werte erreichen. |
| KNOB 1–4 | Angezeigte Werte bearbeiten | HOME setzt geeignete Parameter zurück, SEL löscht Locks/Automation, REC steuert Aufnahmeoptionen bzw. nimmt auf, ein gehaltener Step priorisiert Step- oder Lock-Werte. |
| Weiße und schwarze Tasten | Weiß editiert Steps im STEP-Modus, Schwarz bedient auf Kit-Steps Klangwahl/Vorhören und bei gehaltenem Step die Sound-Bits | PAD spielt beide Reihen. Temporäres SEQ, Chord Editing und Aufnahme haben eigene Kontexte. Arrange/Song nutzt Szenen und Mutes, Mix nutzt Mute/Solo und Drum-Key-Mutes, MOD und Weave eigene Steps, Throws eigene Effekttriggers. Dialog, SAVE und offene Menüs haben Vorrang. |

### Konflikte für STEP, PAD und KEYS

- Das Tick-Routing muss genau die Fälle vorhersagen, in denen der UI-Loop über `keyboard_down()` spielt. Ausnahmen wie die klanglose schwarze Kit-Taste mit SEQ auf Steps sind in beiden Funktionen abgebildet. Der PAD-Zweig geht auf beiden Wegen vor dieser STEP-Ausnahme. `tkmiss` prüft falsche Vorhersagen. Loslassen muss nach Route und Note des Drückens geschehen, besonders bei einem Modus-, Track- oder Engine-Wechsel.
- Auf Steps schreibt SEQ mit gehaltenem melodischem Step bereits Chords oder den Random-Pool. Das muss vor einer zukünftigen KEYS-Route bleiben. Auf den Aux-Tracks gelten Conductor-, Weave-, Throw- oder MOD-Aktionen. Eine zukünftige KEYS-Freigabe muss Instrumententracks und diese Sonderrollen explizit unterscheiden.
- OCT verändert auf Steps normalerweise den angezeigten Takt. Mit SEQ kann es die gespeicherten Pattern-Noten transponieren. Mit gehaltenem Step nudgt es, und in Schrittaufnahme steuert es den Cursor. KEYS braucht einen klar erkennbaren Oktavkontext, der vorhandene Funktionen erreichbar hält. Die Tastenwahl für KEYS ist noch offen.
- `REC` und Zeichnen verwenden gemeinsame Pattern-Daten. Live-Spiel darf bei deaktivierter Aufnahme keinen Step verändern. Overdub soll bestehende Sounds behalten. Für Drum Grid, Piano Roll und Automation sind dieselben Datenquellen vorgesehen. Der PAD-Inkrement verwendet die bestehende Steps-Ansicht.
- PAD und KEYS gelten auf Steps und Steps 2. Die manuelle Wahl von STEP bleibt pro Spur über Spur-, Seiten- und Pattern-Wechsel erhalten. Projektwechsel oder Neustart stellen die Performance-Defaults wieder her.

## Phase 1 – PAD-Inkrement

- [x] PAD als Standard auf Kit-Steps und KEYS auf melodischen Steps. Gehaltenes SEQ + SEL wechselt zu STEP und zurück.
- [x] Weiße und schwarze Tasten mit dem bestehenden Live-Eingabepfad spielen. Die Step-Lane zeigt den gewählten Klang und folgt bei laufendem PAD-Modus dem Playhead über Taktgrenzen.
- [x] Bei eingeschaltetem Key-Licht blinken in PAD die schwarzen Tasten der tatsächlich ausgelösten Sounds. Das gilt auch für Anschläge auf weißen Tasten, leise Hits und gleichzeitig abgespielte Sounds. Die zuletzt gespielte Drum-Lane bleibt in der Anzeige ausgewählt.
- [x] REC übernimmt den vorhandenen Aufnahmezustand. Die Regression prüft Overdub auf einem belegten Step, damit der vorhandene Sound erhalten bleibt.
- [x] Rückkehr zu STEP bei laufendem Transport und gehaltener Taste, unveränderte Step-Bearbeitung und Parameter Locks. Das Testszenario prüft außerdem Pattern- und Track-Wechsel.
- [x] Der Projektinhaber hat den PAD-Wechsel sowie den anschließenden Aufnahme- und STEP-Test auf seinem FM-1 bestätigt.
- [x] Der Projektinhaber hat die schwarzen LED-Pulse auf seinem FM-1 bestätigt.
- [ ] iPhone-Safari separat prüfen.
- [x] KEYS als separate Etappe auf `feature/keys-mode`. Sie nutzt die vorhandene Klaviatur- und Aufnahme-Route und behält die Steps-Ansicht bei.
- [ ] KEYS auf dem echten FM-1 prüfen. Scale Mapping und Conductor verwenden weiterhin den vorhandenen Sequencer-Pfad.
- [x] Nach Installation des Codex-Connectors wurde [Pull Request #1](https://github.com/HeiaH/HeiaH-Shroom/pull/1) gegen `main` geöffnet.

## Referenzmessungen

| Messung | Unverändertes `main` | PAD-Implementierung |
| --- | ---: | ---: |
| Standard-Firmware, App-Image mit Release-Konfiguration | 594.740 B | 595.000 B |
| Freier Platz im App-Slot, 597.948 B | 3.208 B | 2.948 B |
| Standard-Firmware, SRAM belegt von 487.168 B | 483.944 B | 483.944 B |
| Standard-Firmware, SRAM frei | 3.224 B | 3.224 B |
| Browser-WASM, Emscripten 6.0.10 | 1.353.178 B | 1.353.755 B |
| Host-Lastmodell, identischer zweisekündiger Kit-Loop | Ø 14,6 %, Spitze 35,0 % | Ø 14,6 %, Spitze 35,0 % |

Der Lastvergleich nutzt Kick auf 1/5/9/13, Snare auf 5/13 und Hi-Hat auf den ungeraden Steps bei 120 BPM. Er prüft dieselbe Sequencer-Wiedergabe im Host und ersetzt keine Messung von CPU-Last, Audio-Aussetzern oder Eingabelatenz auf dem Gerät. Der PAD-Entwicklungsbuild mit Diagnosefunktionen lag 724 B über dem App-Slot. Der Standard-Release-Build ohne Diagnostik bestand die Größenprüfungen. `0.0.1` ist die Kennung des privaten Testbuilds, kein veröffentlichter Release.

## Testergebnisse

| Prüfpunkt | Ergebnis |
| --- | --- |
| Native Host-Szenarien | 130 von 130 auf der Referenz, 131 von 131 auf PAD. Der zusätzliche PAD-Test prüft die tatsächliche Pattern-Umschaltung. |
| DSP-Fingerabdrücke | 1.603 Fälle aus `tests/host/dsp_hash.sh` sind zwischen Referenz und PAD identisch. |
| Browser-Audio und AudioWorklet | WASM-Soundtest und Worklet-Zeitbasis bei 48 kHz bestanden auf beiden Ständen. |
| Web-Tests mit Unterprozessen | `presets-web`, `convert-web`, `install-web` und `export-web` wurden in der Shell-Sandbox durch `spawnSync python3` mit `EPERM` blockiert. Alle vier bestanden auf beiden Ständen im separaten Lauf mit zugelassenen lokalen Unterprozessen. |
| Slice-Stresstest | ASan/UBSan und der geschützte TSan-Teil bestanden auf der Referenz. In der absichtlich ungeschützten Negativkontrolle beobachtete der Host-Lauf ohne TSan keine teilweise geschriebene Änderung und das Testskript meldete `FAIL: not noticed`. Auf PAD bestand der Stresstest einschließlich Negativkontrolle. |
| Update-Simulation | OTA- und Loader-Simulation bestanden für beide Standard-Firmware-Pakete `loom-0.0.1.fwsc`. Die Testsuite selbst sucht an dieser Stelle standardmäßig nach der Entwicklungsdatei `loom.fwsc`. |
| Ausgelassene optionale Checks | Der separate Browser-Slice-Editor-Test braucht Playwright und axe-core im erwarteten fm1-reader-Nebenrepo. LeakSanitizer wurde für die Shell-Suite wegen der Einschränkung unter Ptrace deaktiviert. Hardware, echtes iPhone-Safari und ein stabiler Release bleiben offen. |

Die Gesamtläufe von `tests/run_tests.sh` waren wegen der protokollierten Abweichungen rot. Die einzeln wiederholten Web-Tests, DSP-Fingerabdrücke und Update-Simulationen ergänzen das Ergebnis.

## Vorschau und Regression

- Referenz und PAD-Stand wurden als nativer Host und Browser-WASM gebaut. Die Standard-Firmware beider Stände wurde mit gepinnten Werkzeugen gebaut.
- Die gezielte Regression [tests/scenarios/padmode.xy](tests/scenarios/padmode.xy) prüft Live-Spiel ohne Step-Änderung, Playhead über zwei Takte, Overdub, Note-Off, Track-/Patternwechsel, STEP-Eingabe und Parameter Locks. Der Simulator schreibt `step_before.png`, `pad_bar1.png`, `pad_bar2.png` und `step_after.png`.
- Bestehende Projektmigrationen und Speicherformate bleiben in der Host-Suite abgedeckt. Der Geräte-Ladepfad wurde zusätzlich mit dem Firmware-Paket in `base/tests/ota_test.c` und `base/tests/ldr_test.c` simuliert.
- Die private Cloud-Vorschau wurde mit Chromium bei 844 × 390 CSS-Pixeln und Multi-Touch geprüft. STEP → PAD → STEP, die sichtbare Playhead-Bewegung und die Auswahl der Snare per Touch waren erfolgreich. LCD-Aufnahmen [STEP](docs/img/shroom-step.png) und [PAD bei Wiedergabe](docs/img/shroom-pad.png).
- Browser-Build lokal im Repo mit `./build.sh --web` erzeugen und `app/build/emu/` über HTTP oder HTTPS bereitstellen. Auf dem iPhone das Panel quer öffnen, **Switch on** antippen, auf dem Kit-Track **SEQ** antippen und danach mit zwei Fingern **SEQ halten und SEL tippen**. PLAY startet den sichtbaren Playhead.

### LED-Testbuild 0.0.2

In PAD leuchtet die schwarze Taste des erklingenden Kit-Sounds für ungefähr 100 ms. Die Trigger kommen aus demselben Pfad wie die EDIT-Pad-Anzeige. `padleds.xy` prüft die Zuordnung mit einer weißen Taste, einen leisen Hit, gleichzeitige Sequencer-Hits, das Erlöschen und die Rückkehr zur STEP-Beleuchtung. Alle 132 Host-Szenarien bestanden. Die OTA- und Loader-Simulationen bestanden für das Update von 0.0.1 auf 0.0.2.

Das Standard-App-Image belegt 595.124 B Flash und 484.040 B SRAM. Gegenüber PAD 0.0.1 sind das 124 B mehr Flash und 96 B mehr SRAM. Der Projektinhaber hat den LED-Testbuild 0.0.2 auf seinem FM-1 bestätigt.


### KEYS-Browsertest

Auf einem Instrumententrack schaltet **SEQ + SEL** zwischen STEP und KEYS, auf einem Kit weiterhin zwischen STEP und PAD. In KEYS ändern **OCT−** und **OCT+** die Spieloktave. Im gestoppten Step-Recording behalten sie die Cursor-Funktion. Pattern-Transposition und manuelle Taktnavigation bleiben in STEP erreichbar.

`keysmode.xy` prüft einen Akkord-Overdub auf einem belegten Step, unveränderte gespeicherte Noten bei Oktavwechsel, sichtbaren Taktwechsel und Loslassen gehaltener Noten nach dem Moduswechsel. Alle 133 Host-Szenarien, der WASM-Soundtest und der AudioWorklet-Test bestanden. Test-Firmware 0.0.3 enthält PAD und KEYS.


### Performance-Defaults und Noten-LEDs in 0.0.4

Die Steps-Seite startet in PAD auf Kit-Spuren und in KEYS auf melodischen Instrumentenspuren. **SEQ + SEL** schaltet die aktuelle Spur auf STEP oder zurück. Der Modus bleibt pro Spur für die laufende Projektsitzung erhalten.

In KEYS blinken die Tasten vom tatsächlichen Note-on für etwa 100 ms. Ein Akkord beleuchtet mehrere Tasten. Nur Noten im aktuell sichtbaren Klaviaturbereich haben eine zugehörige LED. Der Playhead bleibt im Display sichtbar. Die Licht-Einstellung bleibt wirksam.

Alle 134 Host-Szenarien wurden geprüft. Bestehende STEP-Fixtures wählen für ihre Bearbeitungstests den bisherigen Startzustand. Die neue Regression `performancelights.xy` prüft die tatsächlichen Defaults, Live-Hits, Sequencer-Akkorde nach Oktavwechsel und das Merken des Modus pro Spur. Die OTA- und Loader-Simulation von 0.0.3 auf 0.0.4 bestand. Das Standard-App-Image belegt 595.584 B Flash und 484.104 B SRAM. Die neuen Funktionen warten auf den Test am echten FM-1.

### Conductor und Modus-Anzeige in 0.0.5

Der Conductor startet auf Steps in KEYS. Die LEDs zeigen den aktiven Akkord nach Live-Eingabe, bei einem Conductor-Step oder durch dessen Follow-Quelle. In KEYS pulsiert die SEQ-LED bei eingeschalteten Lichtern. In STEP leuchtet sie auf der Steps-Seite konstant.

Zwei kurze SEQ-Tipps innerhalb von 300 ms wechseln zwischen STEP und dem Spielmodus der Spur. Gehaltenes SEQ + SEL funktioniert weiterhin. Der Einzel-Tipp öffnet weiterhin Steps. Andere Eingaben zwischen den Tipps brechen die Geste ab. Die Layout- und Sequencer-Daten bleiben unverändert.

Alle 135 Host-Szenarien und die Sequencer-Unit-Tests bestanden. `conductorinput.xy` prüft den Doppeltipp, die Modus-LED, live und sequenziert ausgelöste Akkorde, Oktavwechsel und den Wechsel beim Kit. Die OTA- und Loader-Simulation von 0.0.4 auf 0.0.5 bestand. Der neue Build wartet auf den FM-1-Hardwaretest.

### Tempo-Anzeige und A4-Prüfung in 0.0.6

- Die SEQ-LED folgt im KEYS-Modus auf Instrumentenspuren und dem Conductor dem Viertelpuls des Transports. Bei gestopptem Transport pulsiert sie im eingestellten Tempo. Die Pattern-Länge bestimmt den Puls nicht.
- Die melodische Steps-Ansicht zeigt im KEYS-Modus den aktuellen Tonbereich der Klaviatur. Bei Standardoktave reicht er von F3 bis G5.
- `keysbeat.xy` prüft auf T2 Pattern 1 mit 64 Steps und A4 auf den Steps 1 und 49. Im Simulator blinkt dieselbe Taste wie beim direkten Anschlagen von A4. Nach OCT+ erhält A4 die zwölf Halbtöne weiter links liegende LED. Der Test prüft zudem den SEQ-Puls bei 60 BPM mit ungerader Pattern-Länge auf T1.
- Der gemeldete LED-Versatz ließ sich im Simulator mit diesen Einstellungen nicht reproduzieren. Die physische LED-Zuordnung bleibt am FM-1 zu prüfen.

### Conductor-Transposition und KEYS-Feedback

Die Transposition in LOOM-8 ist beabsichtigt. Bei C-Dur, Diatonic und Degree +5 wird C4 zu A4. Ein gespeichertes A4 wird bei demselben Degree zu F5. Die beiden Ergebnisse verwenden dieselbe diatonische Verschiebung, aber unterschiedliche Halbtonabstände.

- `app/ui.c` ordnet den physischen Tastenindex in `key_note()` mit der aktuellen Spieloktave einer MIDI-Eingabenote zu. `keyboard_down()` meldet die physische Taste in KEYS separat. Während eines Eingabeblitzes haben die gedrückten Tasten Vorrang. Anschließend zeigen die LEDs wieder die Noten von Pattern und Player.
- `app/seq/seq.c` schreibt in `key_in()` die Eingabenote über `rec_key_on()` ins Pattern. Erst danach wird die Live-Ausgabe über `brain_note()` harmonisiert. Der Synth erhält die Ausgangsnote und einen stabilen Voice-Tag mit der ursprünglichen Note. Note-off benutzt beim direkten Spiel die beim Note-on gemerkte Ausgangsnote; ein Degree-Wechsel während des Haltens ändert diese Zuordnung nicht. In `app/engine.c` verwendet `s_note_on()` für direkte Live-LEDs die Eingabenote im Tag und für Sequencer-Ereignisse weiterhin die Ausgangsnote.
- Diatonic verschiebt um Skalenstufen. Transpose verschiebt chromatisch anhand des Skalenintervalls. Harmony rastet auf Akkordtöne ein und Degree ordnet Skalenstufen Akkordtönen zu. Der Follow-Quelltrack folgt seiner eigenen Harmonie nicht. Keys To leitet Conductor-Tastendrücke zusätzlich an ein Instrument weiter. Es steuert die Degree-Quelle nicht.
- Degree wird von `brain_set_root()` (Conductor-Live-Tasten und Pattern-Events), `brain_set_near()` (Quelltrack live, als Pattern oder Zufallsgenerator) und beim Scene-Abruf von `scene_read()` gesetzt. Taktgrenzen können Scene-Abrufe auslösen. Pattern-Wechsel können neue Events zur Ausführung bringen. Leere Schritte behalten die Harmonie. Parameter-Locks haben keinen direkten Degree-Schreibpfad, können aber das Verhalten eines Steps oder seiner Ausgabe beeinflussen. Ein stummgeschalteter Follow-Quelltrack setzt gemäß LOOM-8 weiterhin seine Harmonie.
- Der Vergleich mit `origin/main` zeigt den zusätzlichen LED-Pfad der Fork und einen geerbten Song-Pfad. `bar_end()` rief auch bei fortlaufender identischer Song-Scene den gespeicherten Degree und dessen Dreiklang an jeder Taktgrenze erneut ab. Die laufende Harmonie bleibt nun innerhalb derselben Scene erhalten. Beim Songstart, bei echtem Scene-Wechsel und beim expliziten Laden einer Scene wird deren Harmonie weiterhin abgerufen.
- Ein Projektwechsel ruft die gespeicherte Scene des Zielprojekts ab. Der gemeinsame Panic-Pfad leert jetzt zusätzlich `brain_phys`, damit eine im alten Projekt gehaltene Conductor-Taste das nächste Live-Akkordereignis nicht beeinflusst. Das Projektformat bleibt unverändert.

Der ursprüngliche Projektstand mit dem Sprung auf +5 liegt hier nicht vor. Ein Conductor-Event nach vier Vierteln und ein Song-Scene-Abruf an der Taktgrenze sind reproduzierbare Ursachen mit unterschiedlichen Auslösern. Für den Abgleich am FM-1 sind die tatsächlich aktive Song-Scene, das aktive Conductor-Pattern, seine Schrittauflösung und der Follow-Quelltrack relevant.

Der Host-Test `conductortranspose.xy` prüft neutrale Eingabe, aktive und ausgeschaltete Diatonic-Transposition, Notenende nach Degree-Wechsel, Overdub und Wiedergabe ohne doppelte Transposition, acht neutrale Takte, C–Am–F–G mit unveränderten Bassnoten, eine wiederholte Song-Scene und das Laden eines neutralen Projekts mit zuvor gehaltener Conductor-Taste. Alle 137 Host-Szenarien und die Sequencer-Unit-Tests bestanden. Der FM-1-Build 0.0.7 belegt 596.184 B Flash und 484.136 B SRAM. OTA und Loader wurden von 0.0.6 auf 0.0.7 simuliert.

### Grundlicht in 0.0.8

Bei `LIGHTS on` und `LIGHTS keys` leuchten alle 27 Klaviaturtasten auf der schwächsten regulären Stufe des FM-1 (DIM LO). Mittlere und helle Anzeigen bleiben darüber sichtbar. `LIGHTS off` schaltet die Klaviaturbeleuchtung aus. Die Hardware nutzt dieselbe Dimmstufe für das Grundlicht der Funktionstasten. In Arrange und Mix belegen inaktive Tasten jetzt ebenfalls die bisherige schwächste Stufe.

### Erstes Drum Grid in 0.0.9

Die erste SEQ-Seite zeigt bei Drum-Tracks im PAD-Modus ein Grid mit 16 Steps pro Takt und sechs Drum-Lanes. Bei Large Type sind fünf Lanes sichtbar. Das zuletzt gespielte Pad wählt und markiert die Lane. Bei Pads außerhalb des sichtbaren Ausschnitts wechselt das Grid zum passenden Ausschnitt. Die Playhead-Spalte und der bestehende Taktwechsel bleiben sichtbar. Die Grid-Ansicht liest die vorhandenen Kit-Masken direkt aus dem Pattern. Dadurch erscheinen neue Hits während der Aufnahme ohne Kopie der Sequencer-Daten. SEQ doppelt wechselt zur gewohnten Step-Bearbeitung. SELECT öffnet Steps 2 mit der ursprünglichen Ansicht und den vorhandenen Taktreglern.

`drumgrid.xy` prüft PAD, den Taktwechsel bei laufendem Transport, Live-Aufnahme, Steps 2 und den Wechsel zu STEP. Screenshots decken beide Lane-Ausschnitte und Large Type ab. Lautstärke, Parameter-Locks und Step Tricks sind in diesem ersten Grid noch ohne eigene Kennzeichnung. Die Detailansicht erreicht man weiter über STEP oder Steps 2. Anzeige und Bedienung am FM-1 stehen zum Test aus.

Alle 138 Host-Szenarien bestanden. Der Firmware-Build 0.0.9 belegt 596.880 B im Flash und 484.136 B SRAM. OTA und Loader wurden beim Wechsel von 0.0.8 auf 0.0.9 simuliert.

### Dynamische Drum-Lanes und Taktleiste in 0.0.10

Die PAD-Ansicht zeigt für jeden im aktuellen Pattern verwendeten Drum-Sound eine Zeile in der Reihenfolge der Pads. Das gewählte Pad ist auch ohne gesetzte Hits sichtbar. Die Liste gilt über alle Takte des Patterns. Die Zeilenhöhe passt sich der Anzahl an, damit alle elf Sounds ins Grid passen. In engen Zeilen verwendet das Grid kurze Namen. Die gewählte Lane ist farblich markiert.

Oben rechts zeigt das Grid die vertraute Vierergruppe der Taktleiste. Die Füllung markiert den gerade abgespielten Takt, die Umrandung den im Display geöffneten Takt. Bei längeren Patterns wechselt die Leiste wie in Steps gruppenweise. Der Test `drumgrid.xy` enthält Screenshots eines sparsamen Patterns mit einer erst in Takt vier verwendeten Lane sowie eines Patterns mit elf Sounds in beiden Schriftgrößen.

Der öffentliche [SHRUB Operation Guide](https://shrub.audio/guide/#drums) beschreibt zwölf feste Zeilen, die durchgehende Markierung der aktiven Lane und vier Taktindikatoren. Für HeiaH-Shroom übernehmen wir diese visuelle Orientierung mit einer durch Pattern-Nutzung gefilterten Lane-Liste. Ein manuell aufgeklappter Detailbereich für Velocity, Chance und Locks ist eine mögliche spätere Ergänzung.

### Live-Harmonie auf Conductor → SEQ in 0.0.11

Die Steps-Ansicht zeigt live Tonart und Skala, die aktive römische Stufe mit Referenznote (Dur groß, Moll klein) und den Follow-Modus der zuletzt gewählten Instrumentenspur. Ist sie selbst die Harmoniequelle, steht dort `source`. Im Transpose-Modus ist der Halbtonabstand sichtbar. In großer Schrift stehen dieselben Infos im Bereich unter den Steps. Der Test `conductorstatus.xy` prüft den Wechsel von I auf V beim Abspielen, die direkte Auswahl von VI per Live-Taste und die Darstellung mit anderer Spurrolle und Schriftgröße.

Der FM-1-Build 0.0.11 belegt 597.940 von 597.948 Bytes im App-Slot. Im Simulator wurden 139 Host-Szenarien ausgeführt. Die OTA- und Loader-Simulation von 0.0.10 auf 0.0.11 ist bestanden. Die Lesbarkeit der beiden Zeilen bleibt am FM-1 zu prüfen.

### Erste Piano Roll in 0.0.12

Die erste SEQ-Seite zeigt bei melodischen Patterns im KEYS-Modus eine Piano Roll. Die 27 sichtbaren Halbtöne folgen der Spieloktave. Die Ansicht zeigt die gespeicherte Tonhöhe und Gate-Länge als Balken, Akkorde als mehrere gleichzeitige Balken und den Playhead als Spalte. Über die Taktgrenze gehaltene Noten bleiben im Folgetakt sichtbar. Live-Aufnahmen erscheinen aus denselben Pattern-Daten. SEQ doppelt wechselt zum Step-Editor. Steps 2, Chord-Editor und die speziellen Random-Pattern-Zellen bleiben erreichbar.

Der Open-LLVM-Build verwendet Machine Outlining für die gemeinsame App- und Plattform-Einheit. Der Referenz-Build ohne Piano Roll schrumpfte von 597.940 auf 594.780 Bytes. Die separat kompilierten DSP- und Sequencer-Einheiten behalten ihre Optimierungseinstellungen. Auf dem FM-1 sind die Bildschirmlesbarkeit sowie Audio und Eingaben während einer längeren Session zu prüfen.

Die Firmware 0.0.12 belegt 595.596 von 597.948 Bytes im App-Slot, mit 2.352 Bytes Reserve. Alle 140 Host-Szenarien bestanden. `pianoroll.xy` prüft laufenden Transport, den Taktwechsel, die Live-Aufnahme, OCT, große Schrift und den Wechsel zu STEP. OTA und Loader wurden beim Wechsel von 0.0.11 auf 0.0.12 simuliert.

### SEQ-Hilfe und Follow/Hold in 0.0.13

Auf drum-, melodischen und Conductor-Steps zeigt SEQ nach 250 ms eine temporäre Shortcut-Hilfe. Beim Loslassen kehrt die Ansicht zurück. Die Eingabepfade bleiben während der Wartezeit aktiv.

SEQ halten und am SELECT-Encoder drehen wählt den angezeigten Takt und hält ihn fest. Auf PAD und STEP kann man den Takt wie bisher auch mit OCT ± wählen. In KEYS bleibt OCT ± der Spieloktave zugeordnet. Beide OCT-Tasten zusammen, ohne SEQ, aktivieren Follow und holen während des Spielens den laufenden Takt ins Display. Gehaltene Steps und die Cursor-Eingabe im gestoppten Step Recording behalten Vorrang.

### Integrationsstand LOOM-8 v0.35

Der Integrationsbranch `integration/loom-8-v0.35` baut auf Shroom 0.0.13 und dem offiziellen LOOM-8-Tag `v0.35` auf. Die Integration verwendet den übernommenen Conductor-Fix. Shrooms Eingabemodi und SEQ-Hilfe bleiben erhalten. Die zweite SEQ-Seite heißt wie im Upstream jetzt Feel. Die bestehenden Shroom-Szenarien verwenden diesen Seitennamen.

Der Host-Build ist verfügbar. Der Gerätebuild misst 601.892 Bytes bei 597.948 Bytes Platz im App-Slot, also 3.944 Bytes Überhang. Der Speichercheck verhindert ein installierbares Paket. Das Drum Grid verwendet in diesem Integrationsstand weiterhin den Pattern-Playhead. Eine separate Playhead-Anzeige pro Drum-Lane und die unabhängige Pattern-Bearbeitung stehen noch aus.

### Shroom 0.0.14 mit LOOM-8 v0.35

Der FM-1-Build passt wieder in den App-Slot. Er belegt 597.284 von 597.948 Bytes und lässt 664 Bytes Reserve. Der Open-LLVM-Build kann identische Befehlsfolgen auch in separat kompilierten Einheiten zusammenfassen. Die beim Build geprüften RAM-Pfade bleiben vor dieser Optimierung geschützt. Die mittlere Schrift verwendet dieselbe Glyphengrafik wie die große Schrift und erscheint dadurch etwas kräftiger.

Im Drum Grid laufen Lanes mit eigener Länge separat um. Die vier Taktindikatoren zeigen weiterhin den Pattern-Transport. Gespeicherte Steps außerhalb der Lane-Länge sind gedimmt und bleiben beim späteren Verlängern verfügbar. Bei aktivem Weave folgt die Anzeige dem bestehenden Verhalten der Steps-Ansicht.

Alle 149 Host-Szenarien bestanden. Das neue Szenario kombiniert eine fünf Steps lange Hi-Hat-Lane mit einer Kick-Lane in Pattern-Länge. Web-Build und WASM-Smoke-Test waren erfolgreich. Die OTA-Paketprüfung und die Loader-Simulation von 0.0.13 auf 0.0.14 bestanden. Chromium validierte das eingebettete Firmwarepaket und aktivierte Install.

Am FM-1 stehen der tatsächliche Flash-Vorgang, die Lesbarkeit der mittleren Schrift sowie Timing und Audio unter Last mit unterschiedlich langen Drum-Lanes aus. Die Bearbeitung eines anderen Patterns während der Wiedergabe bleibt offen.
