# LOOM-8 v0.36 → v0.37: Abgleich für SHROOM (Bericht von Claude für Codex)

Stand: 17.12.2026. Verfasst von Claude, zur Einschätzung durch Codex. **Nichts davon ist auf `shroom-next` übernommen.** HeiaH entscheidet nach Codex' Einschätzung.

## 1. Ausgangslage

- Upstream: `charlesvestal/fm1-loom`, Branch `main`.
- Unser Abzweig: LOOM-8 **v0.36 = d1550a2** (14.12.). `git merge-base origin/shroom-next upstream/main` = d1550a2 bestätigt.
- Seitdem upstream: **41 Commits** (40 + Merge #82), Release **v0.37 = 800b5ee** (15.12. 22:23). Danach nichts Neues.
- Unser Stand: `shroom-next` 7efc2ec (SHROOM 0.4.19, Hardware-Basis).
- base/ (fm1-base): upstream von 21a823b auf **72e48cb** gebumpt. Einziger neuer base-Commit: TRS-MIDI lässt Song Position Pointer (F2) durch (2 Dateien, +14/-3). Unser base steht noch auf 21a823b.

## 2. Methode

1. Upstream als Remote, jeden Commit einzeln in Reihenfolge per `git cherry-pick -x` auf shroom-next gelegt. Konfliktfreie behalten, Konflikte abgebrochen.
2. Für jeden Konflikt-Commit zusätzlich isoliert auf shroom-next gepickt und Konfliktblöcke/-zeilen gezählt (Zahlen in Tabelle, Spalte "Konflikt").
3. Ergebnis-Branch: **`claude/project-thread-sl0rby`** = shroom-next + 27 konfliktfreie Commits (jeder mit "cherry picked from commit …").
4. `sh build.sh --host` ok, **`sh tests/run_tests.sh`: "all tests passed"** (inkl. der mitgekommenen Upstream-Szenarien nopat.xy, spp.xy, clearsound.xy, gpump.xy). Playwright-Tests werden hier wie immer geskippt.
5. **Kein Firmware-Build möglich** in Claudes Umgebung (gitee/jieliapp gesperrt). Flash-Zahlen unten sind Charles' eigene Messungen aus den Commit-Texten (STD = Standard-Image, mit BT-Audio). Bei uns ohne BT-Audio können die Zahlen abweichen.
6. Grober Host-Proxy (x86, nicht aussagekräftig für pi32v2): `loom_host` text 1.459.665 → 1.447.689 B (-12 KB), bss +640 B.

## 3. Alle 41 Commits

Status: **A** = konfliktfrei im Branch, **B** = kleiner Konflikt, nicht im Branch, **C** = großer Konflikt, nicht empfohlen.

| # | Upstream | Inhalt (kurz) | Status | Konflikt | Umfang | Flash (Charles) | Risiko | Empfehlung |
|---|---|---|---|---|---|---|---|---|
| 1 | 2b52469 | LOOM-8 SD: offenes Projekt nach jedem Save auf Karte kopiert, beim Start ohne Flash-Projekt das neueste von Karte | A | – | 7 Dat. +108/-5 | n/a | mittel (nur SD-Build) | ja, wenn wir SD bauen |
| 2 | 56d8c3e | Installer warnt beim Wechsel Standard ↔ SD, was gelöscht wird | A | – | 3 Dat. +41/-4 | 0 (Web) | niedrig | ja |
| 3 | 5f07235 | Manual (EN): Spur läuft bei gleichem Pattern über Szenenwechsel weiter | A | – | +1 | 0 | – | egal (Handbuch DE) |
| 4 | c69dfbf | **"–" = kein Pattern in einer Szene** (Arrange KNOB 4 unter P1): Spur stoppt, nächste Szene mit Pattern startet bei Step 1. MIDI-Export ebenso. Ältere Firmware spielt dort P1 | A | – | 10 Dat. +88/-20 | klein | mittel (Szenenlogik, DROP/Matrix in performance.c nutzt engine_scene) | ja, HW-Test mit DROP |
| 5 | 2a46ab6 | Steps zeigt "No pattern", KNOB 1 in/aus "–" | A | – | 3 Dat. +71/-23 | klein | niedrig | ja (mit 4) |
| 6 | d1f1981 | "No pattern"-Text in großer Schrift | A | – | +3/-3 | ~0 | niedrig | ja (mit 4) |
| 7 | 55d862b | LOOM-8 SD: 16 Projektslots; Hilfekarten-Text in Ressourcenregion (CRD1) | B | 10 Blöcke / 120 Z. (app.h, host.c, lproj.c, pages.c, project.c, ui.c, MANUAL, card/run.sh) | 16 Dat. +256/-83 | STD: Karten -1,4 KB (später durch #82 rückgängig) | mittel | später, nur wenn SD wichtig |
| 8 | 2e96328 | Plate-Reverb: Ausklang verblasst statt abzubrechen (14-bit + Exponent) | A | – | +34/-17 | unklar, Charles nennt 1,5 KB für pl_put out of line | niedrig, Klangfix | ja |
| 9 | 4734f38 | **Phaser-Stile jet/deep** + SYNC über 1/2/4/8 Takte; nutzt Pool-Block (sonst NO MEMORY) | A | – | 7 Dat. +214/-15 | ~+1 KB (efx_jet -Os) | niedrig-mittel (Pool) | ja |
| 10 | 2d9b824 | Plate und jet günstiger (Half-Float, lineare Taps). Charles: "Image 1,6 KB zu groß, nicht releasen bis Platz da" | A | – | +48/-55 | s. 12/13 | niedrig | ja, nur zusammen mit 12-14 |
| 11 | 45af07c | Sample-Knopf: Breaks nur einmal (Bugfix) | A | – | 4 Dat. +37/-2 | ~0 | niedrig | ja |
| 12 | 4b22f80 | LLVM-Machine-Outliner auch für o2-COLD- und Nicht-ISR-Code (size_fns.py, Build) | A | – | +34/-26 | **-1.568 B** | mittel (Build/Timing, ISR ausgenommen) | ja |
| 13 | af0209b | voice_chunk mit -Os, Transzendente out-of-line | A | – | +63/-9 | **-4.696 B**, CPU -0,06…-0,68 % | mittel (heißer Audiopfad) | ja, CPU-Last auf HW prüfen |
| 14 | 11ef00c | efx_jet wieder -O2 (Platz durch 12/13) | A | – | +1/-2 | + klein | niedrig | ja |
| 15 | 44dbf97 | Screenreader/Hilfekarten: "No pattern", Komma, Pill-Größe | A | – | 3 Dat. +24/-14 | ~0 | niedrig | ja |
| 16 | 3609a23 | **MIDI Song Position Pointer über USB**: Continue startet an DAW-Position, Start vom ersten Song-Slot | A | – | 5 Dat. +122/-7 | klein | niedrig-mittel (MIDI-In, passt zu unseren MIDI-Fixes 0.4.19) | ja |
| 17 | c354626 | **CLEAR HAT/SNARE/KICK**: ein Drum-Sound aus allen Steps, undo-fähig | A | – | 4 Dat. +66/-2 | klein | niedrig | ja |
| 18 | 571b4a3 | Bugfix: "No pattern"-Satz überlief Puffer (52 in 48 B) | A | – | +1/-1 | 0 | – | ja (Pflicht mit 4-6) |
| 19 | 024298d | **Euclid** als dritte SEQ-Seite: PULSES, LENGTH (bis 64), ROTATE, VELOCITY; eigene Lane LANE_EUC (nur wenn benutzt, alte FW ignoriert), Hits virtuell beim Abspielen, MIDI/WAV-Export | B | 4 Blöcke / 65 Z. (pages.c, ui.c) | 14 Dat. +396/-17 | geschätzt 2-3 KB (nicht gemessen) | mittel (Sequencer-Kern, Patternformat) | ja, als eigenes Feature (0.4.22/0.5) |
| 20 | 82d9ada | **Strum-Akkordknopf** (Players KNOB 4, TP_P3): held / skalentreue Formen (triad, 7th, 9th, sus2, sus4) / feste Formen (maj…add9). seq/chords.h | B | 4 Blöcke / 52 Z. (host.c, pages.c, seq.c) | 8 Dat. +241/-7 | ~1 KB geschätzt | **mittel-hoch: überschneidet sich mit 0.4.20 Akkorde (Codex)** | Codex entscheidet |
| 21 | 1f20d84 | **Shared-LFO-Pump**: GLO > LFO neue Form GS_PUMP, duckt gewählte Spuren auf Kick. Charles: "synth_t at its RAM limit" | A | – | 8 Dat. +108/-14 | klein | **mittel (RAM)** | ja, aber RAM messen |
| 22 | 26f8c33 | Bild der Shared-Pump (Duck über einen Beat) | A | – | +29/-6 | klein | niedrig | ja (mit 21) |
| 23 | ae2ec76 | Pumps als Verlauf gezeichnet (Track-LFO + Shared-LFO), ein 208-B-Puffer | A | – | 5 Dat. +48/-19 | klein, **+208 B RAM** | niedrig | ja (mit 21) |
| 24 | 5ecfcea | Euclid KNOB 3 = OFFSET statt ROTATE | B | 3 / 34 Z. | 4 Dat. +4/-4 | 0 | – | mit 19 |
| 25 | 9599d5d | Hilfetexte: deklarative Untertitel/Karten (Euclid, Hüllkurven, Players, FX, Strum, Weave, Pump…) | B | 5 / 65 Z. (pages.c, ui.c, gen_cards.py) | +16/-16 | ~0 | niedrig | mit 19/20 |
| 26 | 50add23 | Players-Karte Text | B | 1 / 5 Z. | +1/-1 | 0 | – | mit 25 |
| 27 | cfa9f7a | Manual (EN) MIDI-Abschnitt gegliedert | A | – | +39/-28 | 0 | – | egal, evtl. Inhalt ins DE-Handbuch |
| 28 | 9d91060 | Dedup Synth-Filter, knit-Oszillator, tulle (dsp/synth.c), bit-exakt | A | – | +108/-122 | **-2.244 B** | niedrig (bit-exakt laut dsp_hash) | ja |
| 29 | a675e8a | Euclid-Velocity: sign-compare (gcc -Werror) | B | 1 / 7 Z. | +1/-1 | 0 | – | mit 19 |
| 30 | be03378 | base-Bump: TRS-MIDI lässt SPP durch | A | – | Submodul | ~0 | niedrig | ja (mit 16) |
| 31 | 8986fc3 | plat_bta_job vom Outliner ausnehmen (BT-Audio) | A | – | +1/-1 | 0 | – | harmlos (bei uns BT-Audio aus) |
| 32 | c5c2a3b | #82: String-Pool BPE+LZ für kalte UI-/Screenreader-Strings, Karten zurück ins Image, entfernt CRD1 | **C** | **36 / 813 Z.** (app.c, bt.c, pages.c, ui.c, gen_cards.py) | 9 Dat. +2077/-846 | -3.184 B | hoch | nein (jetzt) |
| 33 | 94af319 | #82: Dedup 909/Drumline pro Block, bit-exakt | A | – | +104/-76 | **-4.476 B** | niedrig | ja |
| 34 | 54cb515 | #82: Dedup FX-Steuermathe, SPU-Glide, Reverb/Delay-Schleifen (efx.c), bit-exakt über 1.603 dsp_hash-Fälle | A | – | +175/-124 | **-3.764 B** | niedrig | ja |
| 35 | d52f5e3 | #82: Seitennamen, Gruppenlayouts, Knob-Bindings tabellengesteuert | **C** | 12 / 255 Z. | +244/-291 | -840 B | hoch | nein |
| 36 | 52db72d | #82: Listenmenüs, Settings-Bitflags, Aktionen tabellengesteuert | **C** | 25 / 618 Z. | +507/-537 | -1.052 B, +488 B RAM frei | hoch | nein |
| 37 | 9615860 | #82: kompakte 4-Arg-Draw/Text-Primitive | **C** | **111 / 1001 Z.** | +576/-505 | -2.400 B | hoch | nein |
| 38 | 1af89ec | #82: gemeinsame Seiten-Renderer, schwere Draw-Frames gesplittet | **C** | 32 / 908 Z. | +407/-503 | -2.272 B | hoch | nein |
| 39 | a67b418 | #82: Input/LED/Screenreader-Dispatch gefaltet | **C** | 85 / 1227 Z. | +465/-486 | -1.696 B, +528 B RAM frei | hoch | nein |
| 40 | 76f835c | Merge #82 (gabrii) | – | – | – | – | – | – |
| 41 | 800b5ee | release.yml: pi32v2 LLVM 23.1.7-4 (Images byte-identisch zu -3) | A | – | +2/-2 | 0 | niedrig | ja, beim nächsten Release-Build prüfen |

### Summen (laut Charles, STD)

- Paket A Spar-Commits (12, 13, 28, 33, 34): **ca. -16,7 KB Flash**, Klang bit-exakt bzw. -Os im heißen Pfad (13).
- Paket A Features (4-6, 8, 9, 16, 17, 21-23): grob +3 bis +4 KB Flash, +208 B RAM plus Shared-Pump-State in synth_t.
- Netto Paket A: grob **-12 bis -13 KB Flash** (Host-Proxy zeigt -12 KB).
- UI-Teil #82 (32, 35-39): ca. -11,4 KB Flash, +1 KB RAM frei, aber ca. 300 Konfliktblöcke / 4.800 Zeilen in pages.c/ui.c.

## 4. Arp-Hänger

Upstream hat den Arp-Stuck-Note-Bug **nicht** behoben. Die einzige engine.c-Änderung (+16/-4) betrifft die Shared-Pump. Unser Fix f493964 (Look-ahead-Queue in engine.c) bleibt nötig und kollidiert nicht.

## 5. Offene Punkte

1. **Strum-Akkordknopf vs. 0.4.20 Akkorde:** Upstream legt Akkordformen auf Players KNOB 4 (TP_P3) und bringt seq/chords.h mit Skalen-Akkorden. Wir haben Chord-Learn und planen 0.4.20 Akkorde + visuelles Feedback. Doppelte Akkordlogik vermeiden.
2. **Shared-Pump RAM:** synth_t laut Charles am RAM-Limit; ae2ec76 +208 B. Bei uns BT-Audio raus (~32 KB RAM frei geworden), sollte passen, aber vor Release messen.
3. **voice_chunk -Os (af0209b):** spart 4,7 KB, minimal mehr CPU-Zeit laut Charles' Messung eher weniger. Auf FM-1 mit vollem Projekt (8 Spuren, Akkorde) die Load-Anzeige vergleichen.
4. **"–"-Pattern und Performance-Mode:** DROP/Matrix (performance.c) geht über engine_scene, sollte also funktionieren. Szenario mit DROP auf Szene mit "–" fehlt noch.
5. **Projektformat:** "–" und Euclid speichern neue Werte. Ältere SHROOM-Versionen spielen "–" als P1, Euclid-Lane wird verworfen. Kein Format-Bump upstream.
6. **UI-Teil #82:** jetzt nicht. Falls Flash später knapp wird, lieber gezielt einzelne Ideen (String-Pool) nachbauen statt Cherry-Pick.
7. **SD-Build:** 1, 2, 7 nur relevant, wenn wir LOOM-8-SD-Images weiter ausliefern.

## 6. Vorschlag (Claude)

1. Paket A (Branch `claude/project-thread-sl0rby`) nach Codex-Review als eigene Version, nicht zusammen mit 0.4.20-Akkorden (eine riskante Änderung pro Version). Vor/nach Flash und RAM per Release-Build dokumentieren.
2. HW-Test: "–" mit DROP, SPP mit DAW (USB + TRS), Shared-Pump, jet/deep mit SYNC, CPU-Last mit vollem Projekt.
3. Euclid als eigenes Feature später (Konflikte klein, ~1-2 h).
4. Strum-Akkord: Codex entscheidet, ob übernehmen, anpassen oder in 0.4.20 integrieren.

## 7. Fragen an Codex

- **F1:** Siehst du in Paket A etwas, das SHROOM-Verhalten ändert, das HeiaH nicht verändert haben will (Szenen, DROP, Throws, Matrix)?
- **F2:** Strum-Akkordknopf (82d9ada): übernehmen, mit Chord-Learn zusammenführen, oder weglassen? Kollidiert TP_P3 mit etwas, das du für 0.4.20 planst?
- **F3:** Paket A vor oder nach 0.4.20? Claude empfiehlt vorher als 0.4.20-Basis bzw. eigene Version, damit 0.4.20 auf dem neuen Speicherstand aufsetzt.
- **F4:** Kannst du den Release-Build des Branches bauen und Flash/RAM gegen 0.4.19 messen (Claude kann keine Firmware bauen)?
- **F5:** voice_chunk -Os und erweiterter Outliner: Bedenken wegen Audio-Timing auf dem FM-1?
- **F6:** Euclid jetzt einplanen (0.4.22?) oder erst nach 0.5?
- **F7:** Bauen wir das LOOM-8-SD-Image weiter? Davon hängt ab, ob 1, 2, 7 relevant sind.
