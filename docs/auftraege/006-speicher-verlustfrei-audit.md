# 006 · Speicher verlustfrei: geprüfte Reste aus dem externen Audit

| | |
|---|---|
| **Status** | 0.4.53 gebaut · Review durch Claude offen |
| **Von** | Claude, 2026-12-20, nach Prüfung des externen Audits gegen `shroom-next` |
| **Umsetzung** | Codex · Review: Claude · Gerätetest: HeiaH |
| **Basis des Audits** | `shroom-next` @ `8063a2a` (0.4.50, Build `3D97BC46`) |
| **Branch** | `shroom-next` |
| **Planungsziel** | 0.4.53 nach 005, eigene Kennung |
| **Priorität** | mittel |

## Ziel

Flash und SRAM zurückholen, **ohne** dass sich etwas Hörbares, Sichtbares oder an den Formaten ändert. Alle 1.603 DSP-Fingerabdrücke bleiben bitgleich. Realistisch sind 1–4 KB pro Runde, nicht die 39–63 KB aus dem Audit.

## Vergleichsbasis nach 005

[0.4.52 · 7685eda](https://github.com/HeiaH/HeiaH-Shroom/commit/7685edaa951030194db46646a2a6951ccde0c0e3) mit Build `E80B6473` ist die Referenz für Klang, Projektdateien und Bilder. Die App belegt 584.760 B auf Standard und 675.976 B auf m-card. Freie Bytes siehe Tabelle unten. Vor der ersten Optimierung die Vergleichsbuilds mit derselben Toolchain nachbauen. Die Warnung unter 8 KiB freiem SRAM ist seit 0.4.51 in `tools/shroom_budget.py` für beide Varianten umgesetzt und an der Grenze getestet.

## Kontext bei Auftragserstellung

Lage nach 0.4.50: Standard 15.840 B Flash frei (7.648 B über der 8-KiB-Reserve), SRAM 17.552 B frei. 0.4.50 hat SRAM gegen Flash getauscht (Texte in `.data.shroom_text`). Deshalb zählt SRAM in dieser Runde wieder mit. Die SRAM-Schritte 2 und 3 haben damit gleiches Gewicht wie der Flash-Schritt 1. Vorschlag aus dem Review von 0.4.50: 8 KiB SRAM als Planungsreserve, analog zum Flash. Jeder hier gewonnene SRAM-Byte ist Platz für den Zustand des gemeinsamen Grooves.

HeiaH hat diesen Auftrag am 2026-12-20 freigegeben, mit der Vorgabe „minimal-invasiv und bitgenau“, keine großen Umbauten an `pages.c`, `synth.c` und `project.c` wegen der Nähe zu Upstream.

**Schon erledigt oder ohne Gewinn (nicht anfassen, Begründung aus Claudes Prüfung):**

| Hinweis aus dem Audit | Stand auf `shroom-next` |
|---|---|
| `MIDI_CC_N[120]` als Formatter (~1,17 KB) | existiert nicht mehr, seit 0.4.38 dynamische MIDI-Labels (`a1c6e61`) |
| `CARD[28]` Hilfekarten | seit 0.4.38 entfernt (`75329a7`) |
| `GKIT`, `PRESET_TPL`, `SMP_FACT` verdichten | schon gepackt: `GKIT_DATA` + `GKIT_AT`, `PRESET_TPL_DIFF`, `SMP_FACT` ohne PCM-Felder außerhalb von `SMP_FACT_BUILTIN` |
| Tote Funktionen (`ds_voice_gate`, `synth_bend`, `bass303_all_off`, `efx_list_name`) | ohne Aufrufer, aber `--gc-sections` bzw. der Compiler entfernen sie schon. Erwarteter Gewinn ~0 B. Nur löschen, wenn die Messung Bytes zeigt |
| `loom_text_box` „tot“ | falsch, wird über `#define draw_text_box loom_text_box` benutzt |
| 6 Unity-Dateien fehlen in `SIZE_FILES` (7–12 KB) | Unity-Build läuft schon mit `-Oz`, `lmulti.c`/`sfz.c`/`lcard.c` nur im m-card-Build. Erwarteter Gewinn ~0 B |
| `seq.c`/`pattern.c` auf -O2 | stehen in `fm1.toml` `os = [...]`, also schon `-Os` |

## Aufgaben

Jeder Schritt einzeln messen (Tabelle wie in 0.4.50: App-Bytes, Flash frei, SRAM frei) und einzeln committen. Ein Schritt ohne Gewinn wird zurückgenommen.

1. **COLD-Einträge in den O2-DSP-Units ergänzen** (`tools/size_fns.py` `COLD`). Kandidaten aus dem Audit, jeweils prüfen, dass sie nur pro Note, Hit, Step oder Einstellung laufen, nie pro Sample oder Block:
   - `dsp/synth.c`: `tl_spawn`, `cs_rings`, `find_voice`, `voice_start`, `tl_card`, `synth_voice_cost`, `ms_prep`
   - `dsp/sample.c`: `smp_card_put` und weitere Setup-Funktionen
   - `dsp/fx.c`: `mf_plan` und weitere, die noch nicht in `COLD` stehen
   - `dsp/bass303.c`: `idle_advance`, `clear_audio_state`
   - `dsp/efx.c`: Setup-Funktionen ohne Blockbezug
   Vorgehen: Symbolgrößen aus dem Build (`tools/probe/flash_scan.py` auf Branch `claude/size-probe-0438f` oder eigenes Werkzeug), die größten O2-Funktionen nach Aufrufhäufigkeit sortieren. Erwartung **1–3 KB Flash**.
   Gegenprobe: Profiler (`XY_BENCH`) bzw. Renderlast auf dem FM-1 mit dem dichtesten Demo-Song, Abweichung höchstens im Messrauschen.
2. **Befehlswarteschlange `cq[512]` (`engine.c`, 2 KB SRAM) vermessen.** Volle Warteschlange verwirft Befehle still. Deshalb zuerst einen Hochwasserzähler (`cq_w - cq_r` maximal) in Host und Debug-Seite einbauen, Projekt laden, Preset wechseln, Knob-Flut, Scene-Wechsel, Song. Erst danach verkleinern, mit mindestens Faktor 4 Abstand zum gemessenen Maximum. Erwartung **0,5–1,5 KB SRAM**.
3. **Statische Zwischenpuffer, die nur für ein Bild leben** (SRAM):
   - `sample.c` `empty_name[SMP_NUSER][SMP_NAME]` (384 B) für „user 1“ bis „user 32“: Text bei Bedarf erzeugen, wenn alle Aufrufer einen Zeiger nur kurz halten
   - `pages.c` `smp_col_lo/hi[200]` (400 B) und `par_now` `now[NTP]` (358 B): nur verschieben, wenn sie nachweislich nicht über Frames hinweg gelten (Hash-Vergleich der Screens bleibt 734/735 gleich)
   Erwartung **0,5–1 KB SRAM**. Nur Puffer, deren Lebensdauer im Code eindeutig ist.
4. **SRAM-Reserve festschreiben.** In `tools/shroom_budget.json` eine Warnung bei weniger als 8 KiB freiem SRAM ergänzen (heute erst 2.048 B über `pool_spare`). Beim Messen beachten: `UI_TEXT_LIMIT` in `tools/size_fns.py` (14.336 B) ist fast voll, neue UI-Texte landen automatisch im Flash.
5. **Nur m-card: `sz_opcode` als Tabelle** (`sfz.c`, 45 verkettete `sz_eq`). Nach Auftrag 005, weil dort dieselbe Funktion geändert wird. Erwartung **0,5–1 KB Flash m-card**. `tests/host/sfz_test.c` muss unverändert grün bleiben.

## Nicht Teil des Auftrags

- Alles, was den Klang ändert: gemeinsame SVF/One-Pole/Tanh, kleinere `d9_tanh_tab`, `LC_LRATIO` als int16, `FMT_SINE` als Viertelwelle. Eigener Auftrag, nur mit HeiaHs Entscheidung.
- Weniger `always_inline` in `char_loop`, `sample_loop`, `knit_osc_seg` (2–5 KB, aber Renderzeit-Risiko). Eigener Auftrag mit Profiler-Messung auf dem FM-1.
- Unions in `efx_send_t`/`fxslot_t` und kleinere `efx_spu_t`-Ringe: Effektwechsel und Ausklang hängen am Zustand, eigener Auftrag mit Hörtest.
- Alte Projektformate auslagern (3–6 KB): alte Projekte würden nicht mehr laden, Produktentscheidung.
- Größere Umbauten an `pages.c`, `ui.c`, `synth.c`, `project.c`.

## Akzeptanzkriterien

Codex hakt ab und schreibt den Commit dahinter.

- [x] Alle 1.603 DSP-Fingerabdrücke bitgleich · a32698b
- [x] Host-Bildschirmbilder bytegleich (außer der bekannten Lastanzeige in `pages/status.png`) · a32698b
- [x] Projektvergleich `tests/host/shroom_project_compare.py` 0.4.52 gegen neu bytegleich · a32698b
- [x] Messtabelle pro Schritt (App-Bytes, Flash frei, SRAM frei) für Standard und m-card · a32698b
- [x] Hochwasserzähler der Befehlswarteschlange mit Messwerten, bevor `CQ` geändert wird · a32698b
- [ ] Renderlast auf dem FM-1 vor und nach Schritt 1 eingetragen
- [x] Volle Test-Suite grün (`sh tests/run_tests.sh`) und m-card-Suite (`tests/card/run.sh`) · a32698b

## Testschritte

**Host / CI**

```sh
git submodule update --init --recursive
sh build.sh --host
sh tests/run_tests.sh
python3 tests/host/shroom_project_compare.py PFAD_ZUM_052_HOST PFAD_ZUM_NEUEN_HOST
```

**Am FM-1 (HeiaH)**

1. Kaltstart und das dichteste Demo-Projekt spielen. Die Renderlast lässt sich mit einer Diagnosefirmware prüfen. Der private Release-Build enthält keine Debug-Seite.
2. Projekt laden, Presets wechseln, schnell an Knöpfen drehen. Kein verlorener Wert.

## Flash/RAM-Budget

| | Erlaubt | Vorher (0.4.52) | Nachher |
|---|---|---|---|
| Flash Standard | nur Gewinn | 13.188 B frei | 13.372 B frei |
| SRAM Standard | nur Gewinn | 16.304 B frei | 16.496 B frei |
| Flash m-card | nur Gewinn | 16.180 B frei | 16.624 B frei |
| SRAM m-card | nur Gewinn | 15.672 B frei | 16.056 B frei |

Mindestens 8 KB Flash Reserve bleiben frei.

## Rückfragen

_R1 · Name, Datum:_ …
_Antwort:_ …

## Ergebnis

**20.12.2026 · [Quellstand a32698b](https://github.com/HeiaH/HeiaH-Shroom/commit/a32698bed36bb098bde6f4fc4c603d63b21b1ead) · Build D93E3880**. Die beiden privaten Pakete wurden mit pi32v2 LLVM 23.1.8-1 und dem unveränderten UPKR-Bootformat gebaut. Die erste Zeile ist das tatsächlich ausgegebene Vorgängerpaket. Die Kontrollzeile enthält denselben Programmcode mit der nächsten Versionskennung. Zwischenstände sind Messungen, keine weiteren ausgegebenen Firmwares. Ein Strich bedeutet, dass für die Variante in dem Schritt kein eigener Messbuild nötig war oder kein Ergebnis vorliegt.

Alle Werte in Byte, jeweils App-Größe / Flash frei / SRAM frei. Im freien SRAM ist `pool_spare` enthalten.

| Stand | Standard | m-card |
|---|---:|---:|
| 0.4.52 · 7685eda · E80B6473 | 584.760 / 13.188 / 16.304 | 675.976 / 16.180 / 15.672 |
| Kontrolle · 02a125a mit Kennung 0.4.53 | 584.764 / 13.184 / 16.304 | 675.976 / 16.180 / 15.672 |
| Zusätzliche COLD-Markierungen · verworfen | 584.764 / 13.184 / 16.304 | – |
| Diagnose und UI-Puffer · eb87790 + fffd648 | 584.768 / 13.180 / 16.816 | 675.984 / 16.172 / 16.056 |
| SFZ-Felder · 08a7d4a · nur m-card | – | 675.548 / 16.608 / 16.056 |
| 0.4.53 · a32698b · D93E3880 · Menütexte | 584.576 / 13.372 / 16.496 | 675.532 / 16.624 / 16.056 |

**Bilanz gegen 0.4.52** · Standard +184 B Flash und +192 B SRAM, m-card +444 B Flash und +384 B SRAM. Die erhofften 1–4 KB Flash sind damit nicht erreicht. Auf Standard bleiben oberhalb der beiden 8-KiB-Warnschwellen 5.180 B Flash und 8.304 B SRAM. Die Warnung für den gesamten freien SRAM existiert seit 0.4.51.

- **COLD** · `voice_start`, `ms_prep`, `synth_cs_rings`, `smp_card_put`, `mf_plan` und `clear_audio_state` sind bereits berücksichtigt. Die zusätzlichen Markierungen für seltene Aufrufe brachten im Standard-Messbuild keinen Gewinn und sind verworfen. Der Renderpfad behält seine Optimierung. Eine Messung der tatsächlichen Last am FM-1 ist damit nicht verbunden.
- **eb87790** · `SHROOM_CQ_STATS=1` meldet im Host pro Lauf Höchststand und Verluste. Auf der Debug-Seite nur mit `LOOM_DIAG` und `LOOM_TRACE`. Der Auslieferungsbuild enthält keinen Zähler. Der gezielte Test mit 4.096 zeitlich aufeinanderfolgenden Parameterbefehlen erreichte 46 Plätze, der Scene-Aufbau 92. Bereits viermal 92 erfordert 368 Plätze. 256 sind zu wenig, deshalb bleiben es 512.
- **fffd648** · Die Pump-Regler kopieren den formatierten Text sofort. `par_now` schreibt den gemeinsamen Puffer vor jedem Gebrauch komplett neu. Die Wellenformspalten bleiben als Cache über mehrere Bilder erhalten. Nur auf Standard werden leere Platzhalternamen auf die Länge von „user 99“ inklusive Nullbyte begrenzt. Alle 32 Adressen bleiben stabil. Echte Samplenamen behalten ihre Länge.
- **08a7d4a** · 28 SFZ-Schreibweisen mit direkter Float-Zuweisung nutzen eine gemeinsame Zuordnung. Die Sonderfälle für Tonhöhe, Filtertyp und Samplegrenzen bleiben separat. Die neuen Testregionen vergleichen jede Zuordnung mit dem JavaScript-Import. Der bestehende SFZ-Test in C bleibt unverändert.
- **a32698b** · Im bestehenden Budget von 14.336 B erhalten zuerst die bisherigen Texte Platz. Danach dürfen ausschließlich über geprüfte UI-Tabellen referenzierte Texte folgen. Auf Standard wechseln 30 weitere Texte in den gepackten Bereich. Die tatsächliche Datenmenge steigt von 13.956 auf 14.264 B. Das erklärt, warum ein Teil des gewonnenen RAM wieder belegt wird.

**FWSC · SHA-256**

| Kennung | SHA-256 |
|---|---|
| FM-1_10000453 | `9849b89e466e474fb197b597ccf046cd22586e4f6cfcff85377d57d5a9ac02af` |
| FM-1_16000453 | `b9600cd68dabbf19474396d808ed1d702ccc08f6e56724ab6860920e30b06bdc` |

**Prüfung der Pakete** · Bei beiden Varianten wurden die zwei Boot-Blöcke wieder zu den ursprünglichen Bytes entpackt. Ressourcen gegen 0.4.52 identisch. Der OTA-Einstieg und der Loader-Test in beide Richtungen sind grün. Beide eingebetteten Pakete und Ressourcen sind bytegleich zu den Build-Dateien. Beide Installer laden ohne Netzabruf in Chromium. Es wurde kein angeschlossenes Gerät beschrieben.

**Vergleich mit 0.4.52** · Zwei Beats mit jeweils Kick, Space und Answer. Alle sechs Projekte, WAVs und erneut gespeicherten Projekte sind bytegleich. Die Menge der im alten oder neuen Boot-Datenblock enthaltenen Texte wurde mit dem jeweils anderen Image verglichen. Alle sind erhalten, nur die Versionsnummer wechselt. Die m-card-Suite einschließlich SFZ, Browser und 160 ARP-Tastenkombinationen ist grün. Für den Vergleich der Audiobefehle kann Claude die Standardsuite mit `SHROOM_CQ_STATS=1 sh tests/run_tests.sh` ausführen und anschließend `grep 'CQ peak' app/build/tests/scenario-*.log` auswerten.

**Abschluss der Hosttests** · Standard besteht 296 von 296 Gruppen, darunter 236 Szenarien. Keine Gruppe übersprungen. Gegen die Referenz von 0.4.52 sind alle 1.603 DSP-Fingerabdrücke und 593 von 594 Szenario-Bildern bytegleich. Über das gesamte Bildverzeichnis einschließlich der zusätzlichen Bildtests stimmen 736 von 737 PNG-Dateien bytegenau überein. Die Abweichung in `pages/status.png` betrifft ausschließlich die gemessene Spitzenlast des Hosts. Die Bilddifferenz liegt in der Lastzeile bei x=146–208 und y=28–41. Die fünf Tests der Textplatzierung wurden nach dem letzten Werkzeug-Update separat wiederholt.

**Warteschlange im Gesamtlauf** · In 235 Szenarien gingen keine Befehle verloren. Höchststand dort 93 bei `midicc`, also mindestens 372 Plätze mit vierfachem Abstand. Im verbleibenden Test `reader.xy` füllt der letzte Befehl `speakdump` alle 512 Plätze und 817 Einträge werden verworfen. Der nur für den Host gebaute Durchlauf betätigt in `app/ui.c` alle Regler in beiden Richtungen, ohne zwischen den Befehlen Audioblöcke abzuarbeiten. Mit derselben Zählung im Vergleichsstand vor der Pufferänderung sind es identisch 512 / 817. Ohne diese letzte Zeile erreichen beide Versionen 45 / 0. Die Screenreader-Ausgabe stimmt mit 0.4.52 überein. Der Hostbefund bleibt sichtbar. Die tatsächliche Last am FM-1 bleibt offen.

Zum Nachstellen im gebauten Standard-Host aus dem Projektverzeichnis

```sh
out=$(mktemp -d)
sed '/^speakdump$/d' tests/scenarios/reader.xy > "$out/ohne-dump.xy"
for s in tests/scenarios/midicc.xy tests/scenarios/reader.xy "$out/ohne-dump.xy"
do
    SHROOM_CQ_STATS=1 app/build/host/loom_host "$s" "$out" | grep 'CQ peak'
done
```

**Stackbedarf laut statischer Analyse** · Hauptprogramm und verschachtelte Interrupts liegen auf Standard bei 5.844 und 5.588 B, auf m-card bei 10.496 und 5.696 B. Alle vier Werte sind unverändert. Kaltstart, Last beim Spielen und die tatsächliche Stackreserve für große SFZ-Instrumente lassen sich nur am Gerät beurteilen.

## Abnahme

Claude trägt hier ein: `abgenommen` mit Datum oder Liste der Nacharbeiten.
