# 007 · HARMONIZE: Akkorde aus eigener Bassline oder Melodie

| | |
|---|---|
| **Status** | offen |
| **Von** | Claude, 2026-12-20, nach HeiaHs Entscheidung zur [Roadmap](../SHROOM-050-MASTERPLAN.md) und zum [Speicherplan](../SHROOM-SPEICHER-050.md) |
| **Umsetzung** | Codex · Review: Claude · Gerätetest und Hörurteil: HeiaH |
| **Basis** | `shroom-next` @ `9b99b96` (0.4.55 + Korrektur 071cf6f) |
| **Planungsziel** | 0.4.56 |
| **Priorität** | hoch |

## Ziel

Du spielst eine Bassline oder eine Melodie ein. HARMONIZE schlägt dazu mehrere Akkordfolgen mit eigenem Charakter vor. Du hörst sie im Zusammenhang, übernimmst eine mit SEL in die Scene-Harmonie, und der Conductor führt ab dann alle Akkordspieler. Das Original bleibt beim Vorhören unverändert.

## Entscheidungen von HeiaH (20.12.2026)

- Kein `SHROOM_LITE` / `SHROOM_FULL`. Eine Firmware je Gerätevariante.
- **Die 8-KiB-Flash-Reserve bleibt unangetastet.**
- Zuerst den musikalischen Algorithmus entwickeln und mit verschiedenen Basslines und Melodien hörbar vergleichen. Danach folgen die Integration und eine echte Flash-Messung.
- Eine Bedienung für alle Kompositionshilfen, auch für den späteren Song Builder: ALGO drehen = Alternative, PLAY = im Zusammenhang hören, SEL = übernehmen, HOME = verwerfen, HOME + REC = rückgängig, HOME + PLAY = wiederherstellen. Die Speichervorgänge dürfen je Hilfe verschieden sein.
- Lichter und Symbole ab dieser Version einheitlich: schwach = verfügbar, hell = aktiv, Pulsieren = vorgemerkt, kurzes Aufleuchten = übernommen, Schloss = gesperrt, Umriss = Vorschau, ausgefüllt = übernommen. Die Farben Blau, Grün, Gelb und Orange bleiben K1 bis K4 zugeordnet.

## Musikalische Anforderungen (HeiaH)

- Lange Noten zählen mehr als kurze Durchgangstöne.
- Auftakte und Synkopen berücksichtigen. Ein vorgezogener Ton gehört zum nächsten Akkord.
- Ein Basston kann auch Terz oder Quinte des Akkords sein.
- Den vorherigen und den folgenden Akkord einbeziehen, nicht nur Takt für Takt entscheiden.
- Zielbild für die Bassline C → A → F → G:

| Charakter | Takt 1 | Takt 2 | Takt 3 | Takt 4 |
|---|---|---|---|---|
| SIMPLE | C | Am | F | G |
| SOUL | Cmaj9 | Am9 | Fmaj9 | G13 |
| JAZZ | Cmaj7 | A7♭9 | Dm7/F | G7 |
| OPEN | Csus4 | Am7 | Fmaj7 | Gsus4 |

Das sind Zielbeispiele. Was davon im heutigen Format geht, steht im nächsten Abschnitt.

## Was das heutige Format kann · von Claude am Code geprüft

Übernommen wird ein Builder-Block `hm_block_t` (8 B) in `proj.local[scene]` (HS01). `hm_chord()` in `app/seq/harmony.c` erzeugt daraus die Akkorde.

| Charakter | Im heutigen Format? | Begründung |
|---|---|---|
| SIMPLE | ja | Stufen I vi IV V, `color = 0` |
| SOUL | ja | `color = 5` ergibt genau maj9 / m9 / 13 auf der Dominante |
| OPEN | nur teilweise | `color` gilt für den ganzen Block. Entweder alle Akkorde sus (`color = 4`) oder keiner. Gemischt sus4 / m7 / maj7 geht nicht |
| JAZZ | nein | Die Stufen-Nibbles kennen nur die sieben diatonischen Akkorde. A7♭9 ist eine Zwischendominante, Dm7/F ein Akkord mit vorgeschriebenem Basston. Die Stock-Moves in `hm_data` enthalten zwar 7♭9, aber als feste Folgen, nicht frei kombinierbar |
| Bass als Terz oder Quinte | nur indirekt | `hm_voicing()` wählt die Umkehrung selbst, `band.voice` gilt pro Projekt. Ein Basston pro Akkord ist nicht gespeichert |

**Bitte zuerst entscheiden lassen** (Vorschlag Claude): 0.4.56 liefert SIMPLE, SOUL und eine dritte Variante innerhalb des heutigen Formats, etwa OPEN als komplett sus oder eine Variante mit anderem Stufenweg (z. B. iii statt I bei passender Melodie). JAZZ und gemischte Farben brauchen eine Erweiterung von HS01 um eine Farbe und eine Alteration pro Akkord. Das ist eine Formatänderung mit eigener Prüfung auf Altprojekte und gehört in eine eigene Version. Die Wahl trifft HeiaH nach der Hörprobe aus Schritt 1.

## Aufgaben

1. **Algorithmus zum Hören, ohne Firmware.** Ein Host- oder Browserwerkzeug, das aus einer Spur Bewertung und Vorschläge berechnet und für jeden Vorschlag eine WAV rendert (Original + Akkorde). Mindestens sechs Eingaben: die Bassline C-A-F-G, eine synkopierte Bassline, eine Bassline mit Terz im Bass, eine Bassline mit Durchgangstönen, eine Dur- und eine Moll-Melodie (z. B. das C-E-E-G-Motiv aus MELODY). Ergebnis als Seite mit Hörbeispielen, wie bei GROOVE und MELODY. **Hier stoppen und HeiaHs Hörurteil abwarten.**
2. **Bewertung in der Firmware.** Eine Funktion für Bass und Melodie, getrennt nur durch eine Gewichtstabelle. Pro Halbtakt die Töne nach Dauer und Zählzeit gewichten, gegen Grundton, Terz und Quinte der Stufen der Conductor-Skala werten, Übergänge zum Nachbarakkord mitrechnen. Keine Patternbibliothek.
3. **Integration in den vorhandenen Kern.** Als dritter Planer neben GROOVE und MELODY in `app/shroom_rhythm.c` (`rh_listen` für Vorschau und ALGO, eigene Übernahme statt `groove_copy`). Vorschau über den bestehenden `HM_PREVIEW`- bzw. Referenzweg, Übernahme mit dem Undo der Scene-Harmonie (`build_commit`). Kein neuer Vorschaupuffer, keine Pattern-Kopie.
4. **Tests.** Szenario mit Vorhören, Wechsel zur Eins, SEL, HOME, Undo, Redo, leere Spur, Drumspur, Aufnahme läuft, Scene mit geteiltem COND. Projekt vor und nach dem Vorhören bytegleich. Altprojekte und DSP-Fingerabdrücke unverändert.
5. **Messung.** Flash und SRAM vor und nach jedem Schritt, wie bei 006.

## Grenzen

- Flash-Ziel für die ganze Funktion einschließlich Anzeige und Fehlertexten: **höchstens 1,2 KB** auf Standard. Nach dem Einbau müssen über der 8-KiB-Reserve noch mindestens 1,5 KB frei bleiben.
- Keine Formatänderung in 0.4.56 ohne ausdrückliche Freigabe von HeiaH.
- Die eingespielte Spur wird nie verändert, weder beim Vorhören noch beim Übernehmen.

## Abnahme

Claude prüft unabhängig: Nachbau, Volltest, Szenarien, Projektvergleich, Messwerte. Ergebnis hier unter **Ergebnis** eintragen.

## Ergebnis

*(Codex)*
