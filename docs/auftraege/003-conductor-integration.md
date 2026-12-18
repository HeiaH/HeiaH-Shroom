# 003 · 0.4.44 Musikalische Integration: Conductor, STRUM → COND, Akkorderkennung

| | |
|---|---|
| **Status** | wartet auf [002](002-speicher-compiler-upkr.md) (0.4.43 am Gerät abgenommen) |
| **Von** | Claude, 2026-12-18 |
| **Umsetzung** | Codex · Prüfung: Claude · Gerätetest: HeiaH |
| **Basis** | `shroom-next` nach 0.4.43 |
| **Branch** | |
| **Version** | 0.4.44 |
| **Priorität** | mittel |

## Ziel

Alles, was Charles am Conductor baut, soll auch mit SHROOMs Harmony-Folgen funktionieren. Dafür gibt es **eine gemeinsame Akkordquelle**, `seq_chord(s)`, und neue Conductor-Funktionen werden ausdrücklich daran angebunden. Erste zwei: STRUM spielt den Conductor-Akkord, und die COND-Seite benennt jeden Akkord, auch manuell gespielte.

## Kontext

In 0.4.42 speichert der Builder pro Scene eine eigene Folge (`HS01`), die **über** dem COND-Pattern liegt, kein natives COND-Pattern. Das schützt bestehende COND-Patterns. Wer welchen Akkord hört (siehe `docs/CLAUDE-CODEX.md`, Abschnitt 0.4.42):

- `seq_chord()` in `app/seq/seq.h`: `hm.word` (Folge oder Kette läuft) vor `brain_chord` (COND, Follow-Quelle, Tasten).
- `brain_note()` in `app/seq/seq.c`: Follow pro Spur. Schon an `seq_chord` angebunden.
- Tartan (`app/engine.c:1901`) und die COND-Seite (`app/pages.c`, `draw_brain`) lesen schon `seq_chord`. `brain_chord` wird außerhalb der Setzer nur noch in `seq.c:764` direkt gelesen.
- Strum und Arp-Chords bauen ihre Akkorde über `chord_at()` (`seq.c:3149`) aus der gelernten Form plus Tonart und Skala des Conductors, **nicht** aus dem aktuellen Akkord. Genau das ändert `cond`.

Upstream LOOM-8 seit v0.37 (Stand [81f2464](https://github.com/charlesvestal/fm1-loom/tree/81f24644015526bfcb0129998bab790eb89d9809)):

| Upstream | Was | In SHROOM |
|---|---|---|
| [571e292](https://github.com/charlesvestal/fm1-loom/commit/571e292b883a28171f91b6d758cbc2b29f30907a) | Strum KNOB 4 = `cond`: der aktuelle Conductor-Akkord, jeder Ton an seiner ersten Lage ab der Taste (Taste wählt die Lage). Ohne Akkord: Dreiklang. Ein-Ton-Steps nehmen die gewählte Form. Test `strumcond.xy`. | offen |
| [81f2464](https://github.com/charlesvestal/fm1-loom/commit/81f24644015526bfcb0129998bab790eb89d9809) | COND-Kopfzeile benennt **jeden** Akkord über `chord_shape()` („Am7, in C major“), der Dreiklang der Tonart bleibt „C major“. KNOB 3 „keys to“ → „hear“, „heard on T3“. Test `condhead.xy`. | nur für Builder-Akkorde (0.4.42) |

HeiaH-Entscheidung (2026-12-18): 0.4.44 = musikalische Integration. Unsere HOME-Belegung bleibt. Nicht übernehmen: LOOMs Solo auf HOME + schwarze Taste in Mix, Free Play per SEQ-Tipp.

**Dateien**

- `app/seq/seq.h` – `seq_chord()`
- `app/seq/seq.c` – Strum-Rolle (`sroll`), Arp-Chords, `brain_note`
- `app/seq/chords.h` – Strum-Formen, `cond` ans Ende (gespeicherte Formen behalten ihre Werte)
- `app/pages.c` – `draw_brain()`, `brain_tones()`
- `app/seq/harmony.c` – `hm_sound`, `hm.word`
- `tests/scenarios/` – `strumcond.xy`, `condhead.xy` von Upstream als Ausgangspunkt

## Aufgaben

1. **STRUM → COND.** 571e292 übernehmen, Quelle aber `seq_chord(s)`, nicht `s->brain_chord`. Beispiel aus Codex' Analyse: bei Am7 liefert Taste A die Töne A C E G, Taste D E G A C.
2. Doppeltes Transponieren ausschließen: Eine Strum-Spur auf `cond` mit Follow ≠ off darf ihre Töne nicht zusätzlich durch `brain_note` schieben lassen. Entscheiden und im Ergebnis begründen (Follow ignorieren oder `cond` nur ohne Follow).
3. **Akkorderkennung.** 81f2464 übernehmen, ebenfalls auf `seq_chord`. Bestehende Builder-Anzeige aus 0.4.42 darin aufgehen lassen, nicht doppelt halten (Flash).
4. **Anbindungsregel festhalten.** Neue Conductor-Funktionen lesen `seq_chord`, nie `brain_chord` direkt. Den einen Leser in `seq.c:764` prüfen und begründen. Die Regel als Kommentar an `seq_chord()` und als Zeile in `docs/CLAUDE-CODEX.md`.
5. **Gemeinsam testen**: Builder-Folge pro Scene, manuelles COND-Pattern, Projektkette, Follow-Quelle. Szenario mit Dm–G–C aus dem Builder, dazu eine Strum-Spur auf `cond`, und Tartan auf Conductor-Akkord: beide hören denselben Akkord wie die Kopfzeile.

## Nicht Teil des Auftrags

- Builder-Folgen in native COND-Patterns umwandeln (bewusst nicht, schützt bestehende Patterns)
- „Song bauen“ und Vorschlagsseite (Songweg 0.4.43/0.4.45 neu zu planen)
- LOOM-Solo, Free Play, Player-Locks, Trick-Chancen (eigene Kandidaten, später)
- Compiler/UPKR ([002](002-speicher-compiler-upkr.md))

## Akzeptanzkriterien

- [ ] `strumcond.xy` und `condhead.xy` (an SHROOM angepasst) grün
- [ ] Neues Szenario: Builder-Folge + Strum `cond` + Tartan (Conductor-Akkord) hören denselben Akkord wie die Kopfzeile, auch nach Scene-Wechsel und Undo
- [ ] Manuelles COND ohne Builder-Folge verhält sich wie Upstream
- [ ] Altprojekt mit gespeicherter Strum-Form lädt mit unveränderter Form
- [ ] Anbindungsregel an `seq_chord()` und in CLAUDE-CODEX.md
- [ ] Volle Test-Suite grün (`sh tests/run_tests.sh`, `sh tests/card/run.sh`)
- [ ] Flash/RAM vorher und nachher unter **Ergebnis** eingetragen
- [ ] HOME-Ebene und Lichtsprache unverändert (bestehende HOME-Tests grün)

## Testschritte

**Host / CI**

```sh
sh build.sh --host
sh tests/run_tests.sh
```

**Am FM-1 (HeiaH)**

1. HOME + W2, Dm–G–C bauen, PLAY.
2. Eine Spur auf Strum, KNOB 4 auf `cond`, Taste A und Taste D halten: dieselben Akkorde in anderer Lage.
3. COND-Seite öffnen: Kopfzeile nennt den Akkord („Dm, in C major“).
4. Scene duplizieren, zwei Akkorde ändern, zurück: Strum folgt jeweils der Scene.
5. Builder-Folge leeren, eigenes COND-Pattern spielen: Strum und Kopfzeile folgen dem COND.

## Flash/RAM-Budget

| | Erlaubt | Vorher | Nachher |
|---|---|---|---|
| Flash Standard | + 600 B | | |
| SRAM Standard | + 16 B | | |
| Flash m-card | + 600 B | | |

Upstream: 571e292 +107/−12 Zeilen, 81f2464 +59/−11 Zeilen. Mindestens 8 KB Flash Reserve bleiben frei. Bei Überschreitung: Rückfrage statt weiterbauen.

## Rückfragen

_R1 · Name, Datum:_ …
_Antwort:_ …

## Ergebnis

Codex trägt hier ein: Commits, Testergebnisse, Speicher, Links zu Installer, Emulator und Hardwaretest.

## Abnahme

Claude trägt hier ein: `abgenommen` mit Datum oder Liste der Nacharbeiten.
