# SHROOM · Speicherplan 0.4.56 bis 0.5.0

**Claude · 20.12.2026** · Gemessen am Quellstand [c6bacb4](https://github.com/HeiaH/HeiaH-Shroom/commit/c6bacb4) (0.4.55 plus Korrektur 071cf6f), Standard-Release-Build mit pi32v2 LLVM 23.1.8-1 und UPKR im Size-Probe-Lauf [50674430753](https://github.com/HeiaH/HeiaH-Shroom/actions/runs/50674430753). Bezug: [Roadmap](SHROOM-050-MASTERPLAN.md).

## 1. Ausgangslage

| Standard | Wert |
|---|---:|
| App-Image / Slot | 586.720 / 597.948 B |
| Flash frei | **11.228 B** (0.4.55 ausgeliefert: 11.296 B, die Korrektur kostet 68 B) |
| Flash über der 8-KiB-Reserve | **3.036 B** |
| SRAM frei / über 8-KiB-Reserve | 15.344 / 7.152 B |
| m-card Flash über Reserve (0.4.55) | 6.336 B |

Der Engpass ist allein der Flash. SRAM hat noch gut 7 KB Luft über der Reserve. Das ist wichtig, weil sich SRAM gegen Flash tauschen lässt (Hebel L3).

## 2. Was es schon gibt · der Vorschlags-Kern existiert

ChatGPTs Vorschlag, einen gemeinsamen Vorschlags-Kern zu bauen, ist richtig, aber der Kern ist bereits da. GROOVE und MELODY laufen in `app/shroom_rhythm.c` über dieselbe Maschine:

- `rh_listen()` baut die Vorschau in einer von zwei Bänken (`rh_listen.bank`, 4.240 B SRAM) und veröffentlicht sie erst vollständig an den Sequencer. ALGO wechselt, die Eins wird abgewartet, HOME verwirft.
- `groove_copy()` übernimmt mit SEL in freie Patterns, mit Platzprüfung, Abbruchpfad und `undo_run(U_GROOVE…)` für HOME + REC.
- Gemessene Kosten: `rhythm_make` 1.638 B (Planer inline), Hilfsfunktionen rund 900 B. GROOVE-Stile kosteten 648 B für zwei Stile, MELODY rund 1,4 KB.

Für Akkord-Vorschläge ist die Ausgabe noch kleiner. Eine vorgeschlagene Folge ist ein **Builder-Block `hm_block_t` mit 8 Byte** (bis zu acht Stufen als Nibbles, Grundton, Farbe). Er gehört in `proj.local[scene]`, wie der Builder ihn seit 0.4.42 schreibt. Vorhören geht über den vorhandenen `HM_PREVIEW`-Weg, Übernehmen über `build_commit` mit dem Builder-Undo. Es braucht keinen neuen Vorschaupuffer und keine Pattern-Kopie.

**Empfehlung für Codex** · Keinen zweiten Kern bauen. Den Bedienablauf (ALGO · PLAY · SEL · HOME · HOME + REC) als gemeinsamen Zustand behalten und je Planer nur zwei Funktionen ergänzen: *plan* (Vorschau füllen) und *commit* (Ziel schreiben plus Undo-Eintrag). GROOVE/MELODY schreiben Patterns, Harmonie schreibt einen Builder-Block, der Song Builder später Scene-Zuordnung und Mutes. Der Speicherort ist je Planer verschieden, die Geste bleibt gleich.

## 3. Schätzung pro Version

Die Werte sind Schätzungen aus vergleichbaren, gemessenen Funktionen. Gemessen wird erst am Build.

| Version | Inhalt | Flash geschätzt | SRAM | Begründung |
|---|---|---:|---:|---|
| 0.4.56 | Bass → Akkorde, Melodie → Harmonisierung | 0,7–1,2 KB | ≈ 0 | Ein Bewerter für beide Wege: Töne je Halbtakt mit Zählzeit-Gewicht (16 B Tabelle), Abgleich gegen die Dreiklänge der sieben Stufen der Conductor-Skala, 3–4 Varianten (Grundton, Umkehrung, Pedal, Mollfarbe). Bass und Melodie unterscheiden sich nur in der Gewichtstabelle. Ausgabe 8 B je Variante. |
| 0.4.57 | Song Builder, 5 Teile aus einem Loop | 1,2–2,0 KB | < 100 B | Scene-Kopie und Rollen-Mutes gibt es. Neu: fünf Mute-Masken (5 B), Teilnamen und Symbole, Vorhören des ganzen Arrangements, eine Übernahme-Geste, Schutz geteilter Patterns. |
| 0.4.58 | Live Performance | 1,5–3,0 KB | < 200 B | Übergänge über mehrere Takte, Rückkehr zur Eins oder Phrase, mehrere Ziele gleichzeitig. Matrix, Throws, Weave existieren. Die Spanne ist groß, weil der Umfang noch offen ist. |
| 0.4.59 | Symbole, Licht, Navigation | 1,0–2,5 KB ohne Themes | ≈ 0 | 8×8-Symbole kosten 8 B Daten je Stück, der Zeichencode ist das Teure. Jedes Theme zusätzlich, je nach Art 0,2–1,5 KB. |
| **Summe** | | **4,4–8,7 KB** | | gegen **3,0 KB** über der Reserve |

**Ergebnis** · 0.4.56 passt sicher. Nach 0.4.57 ist der Platz über der Reserve aufgebraucht. Für 0.4.58 und 0.4.59 fehlen je nach Umfang **1,5 bis 6 KB**.

## 4. Hebel, nach Aufwand sortiert

| | Hebel | Gewinn | Kosten | Stand |
|---|---|---:|---|---|
| L1 | Restliche **123 Zeigertabellen** (4.692 B Zeiger, z. B. `EG_KNOB` 240 B, `dk_text` 184 B, `WORD` 152 B, `DM_NAME` 120 B) als gepackte Namenslisten wie bei Presets und Harmony in 0.4.40 | 1,5–2,5 KB | verlustfrei, Displaybilder müssen bytegleich bleiben | gemessen (Tabellen), Gewinn geschätzt |
| L2 | `start()` ist mit **3.526 B** die größte einzelne SHROOM-Funktion. Prüfen, ob das Startbild tabellengesteuert gezeichnet werden kann | 0,5–1 KB | verlustfrei | Vermutung, nicht geprüft |
| L3 | `UI_TEXT_LIMIT` (heute 14.336 B, belegt 14.264 B) erhöhen. Mehr Displaytext in den UPKR-Bootstrom | ≈ 0,5 B Flash je B SRAM, z. B. +3 KB SRAM → ≈ 1,5 KB Flash | SRAM über Reserve sinkt von 7,1 auf ≈ 4 KB, Kaltstart etwas länger | Verhältnis aus 0.4.50 abgeleitet, Restmenge passender Texte unbekannt |
| L4 | Flash-Reserve für 0.5.0 von 8 KiB auf 6 KiB senken | 2 KB | weniger Platz für Fehlerkorrekturen nach der Veröffentlichung | **abgelehnt, HeiaH 20.12.2026: Reserve bleibt** |
| L5 | Funktionen entfernen (Bluetooth-Zentrale ≈ 11,9 KB, Absturzprotokoll ≈ 2,3 KB, MIDI-Zeitstempel ≈ 0,4 KB) | groß | du hast entschieden, sie zu behalten | nur der Vollständigkeit halber |

L1 bis L3 zusammen ergeben realistisch **3,5–5 KB ohne Funktionsverlust**. Damit passt die Roadmap ohne Themes, mit einem Theme knapp.

## 5. Zu ChatGPTs drei Punkten

1. **Regeltabellen statt Bibliotheken** · Einverstanden, und es wird noch billiger als dort angenommen, weil die Ausgabe ein 8-Byte-Builder-Block ist.
2. **Feature-Flags `SHROOM_FULL` / `SHROOM_LITE`** · Ich rate ab. Mit Standard und m-card gibt es schon zwei Varianten, die getrennt getestet und dokumentiert werden. Eine dritte verdoppelt die Testmatrix und spaltet Handbuch und Songkurs. Besser ist eine Messung je Funktion vor dem Einbau und als einzige Ausnahme zusätzliche Themes nur auf m-card, falls der Platz auf Standard fehlt.
3. **Lichtzustände früh festlegen** · Einverstanden. Die Lichtsprache ist seit 0.4.38 entschieden (aus = gesperrt, schwach = verfügbar, mittel = hat Musik, hell = aktuell, Puls = vorgemerkt, Taktblinken = wartet). 0.4.56 und 0.4.57 sollen sie von Anfang an benutzen. Dann bleibt für 0.4.59 nur Gestaltung, keine neue Logik.

## 6. Vorschlag zur Reihenfolge

1. **0.4.56 wie geplant**, als dritter Planer im vorhandenen Kern. Messziel ≤ 1,2 KB Flash.
2. **Vor 0.4.57 ein reiner Speicher-Build** (L1, danach L2). Keine Bedienänderung, Displaybilder, DSP-Hashes und Projekte bytegleich, wie bei 006.
3. 0.4.57 und 0.4.58 danach. Vor 0.4.59 über L3 und die Zahl der Themes entscheiden.

**HeiaH 20.12.2026** · Kein LITE/FULL, 8-KiB-Reserve bleibt, 0.4.56 heißt HARMONIZE: [Auftrag 007](auftraege/007-harmonize.md).
