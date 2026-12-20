# 006 · Speicher verlustfrei: geprüfte Reste aus dem externen Audit

| | |
|---|---|
| **Status** | offen, nach 005 |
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

- [ ] Alle 1.603 DSP-Fingerabdrücke bitgleich
- [ ] Host-Bildschirmbilder bytegleich (außer der bekannten Lastanzeige in `pages/status.png`)
- [ ] Projektvergleich `tests/host/shroom_project_compare.py` 0.4.52 gegen neu bytegleich
- [ ] Messtabelle pro Schritt (App-Bytes, Flash frei, SRAM frei) für Standard und m-card
- [ ] Hochwasserzähler der Befehlswarteschlange mit Messwerten, bevor `CQ` geändert wird
- [ ] Renderlast auf dem FM-1 vor und nach Schritt 1 eingetragen
- [ ] Volle Test-Suite grün (`sh tests/run_tests.sh`) und m-card-Suite (`tests/card/run.sh`)

## Testschritte

**Host / CI**

```sh
git submodule update --init --recursive
sh build.sh --host
sh tests/run_tests.sh
python3 tests/host/shroom_project_compare.py PFAD_ZUM_052_HOST PFAD_ZUM_NEUEN_HOST
```

**Am FM-1 (HeiaH)**

1. Kaltstart, dichtestes Demo-Projekt 10 Minuten spielen, Debug-Seite: Renderlast notieren.
2. Projekt laden, Presets wechseln, schnell an Knöpfen drehen. Kein verlorener Wert.

## Flash/RAM-Budget

| | Erlaubt | Vorher (0.4.52) | Nachher |
|---|---|---|---|
| Flash Standard | nur Gewinn | 13.188 B frei | |
| SRAM Standard | nur Gewinn | 16.304 B frei | |
| Flash m-card | nur Gewinn | 16.180 B frei | |
| SRAM m-card | nur Gewinn | 15.672 B frei | |

Mindestens 8 KB Flash Reserve bleiben frei.

## Rückfragen

_R1 · Name, Datum:_ …
_Antwort:_ …

## Ergebnis

Codex trägt hier ein: Commits, Messreihe, Testergebnisse.

## Abnahme

Claude trägt hier ein: `abgenommen` mit Datum oder Liste der Nacharbeiten.
