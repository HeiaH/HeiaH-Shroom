# 007 · HARMONIZE: Akkorde aus eigener Bassline oder Melodie

| | |
|---|---|
| **Status** | **[0.4.57 Standard zum Test bereit](../harmonize/007-loop-057/release-standard/README.md)** · B mit Loop-Korrektur · 2.660 B genehmigt · Hör- und Gerätetest offen |
| **Von** | Claude, 2026-12-20, nach HeiaHs Entscheidung zur [Roadmap](../SHROOM-050-MASTERPLAN.md) und zum [Speicherplan](../SHROOM-SPEICHER-050.md) |
| **Umsetzung** | Codex · Review: Claude · Gerätetest und Hörurteil: HeiaH |
| **Basis** | `shroom-next` @ `9b99b96` (0.4.55 + Korrektur 071cf6f) |
| **Version** | 0.4.57 Standard · Quellcommit `2426875` · m-card nur Messstand · 0.4.56 enthält L1 ohne 007 |
| **Priorität** | hoch |

## Freigabe am 21.12.2026

HeiaH hat für 007 die gemessenen **2.660 B** freigegeben, davon 20 B für `07-loop-tie`. Diese Einzelentscheidung ersetzt den ursprünglichen Haltepunkt bei 2.000 B für diesen Stand. Die 8.192 B Flash-Reserve bleibt bestehen. [Gerätetest und Belege](../harmonize/007-loop-057/release-standard/README.md). Eine zusätzliche Bassspur wird noch nicht ausgewertet. 008 bleibt gesperrt.

## Vorprüfung am 21.12.2026

[07-loop-tie](../harmonize/007-loop-057/README.md) ist im Prüfpatch behoben. Der neue Test scheitert auf B allein und besteht mit der Korrektur. Standard hat dann 9.644 B, m-card 12.912 B frei. Die Budgetfreigabe folgte nach dieser Messung. Die statische Stackanalyse weist für m-card auf die knappe Marge beim SFZ-Laden und im Interruptstack hin.

## Nachmessung vom 21.12.2026

[Messung mit 0.4.57](../harmonize/007-b-057/README.md) auf Basis von `34108f6`. Standard hat mit B 9.664 B frei und m-card 12.928 B. Die 8.192 B Reserve sind eingehalten. Die separate 2.000-B-Grenze ist überschritten. Zu diesem Zeitpunkt war der Prüfpatch noch separat. Frühere Angaben zu 0.4.56 in den Messrunden beschreiben Laborstände vor L1.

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
| JAZZ | teilweise | Dm7/F entsteht von selbst: Die eigene Bassline bleibt und spielt F unter Stufe ii. Nur ein automatischer Band-Bass würde das überdecken. A7♭9 geht nicht, die Stufen-Nibbles kennen nur die sieben diatonischen Akkorde. Die Stock-Moves in `hm_data` enthalten 7♭9 nur als feste Folgen |
| Bass als Terz oder Quinte | nur indirekt | `hm_voicing()` wählt die Umkehrung selbst, `band.voice` gilt pro Projekt. Ein Basston pro Akkord ist nicht gespeichert |

**Bitte zuerst entscheiden lassen** (Vorschlag Claude): 0.4.56 liefert SIMPLE, SOUL und eine dritte Variante innerhalb des heutigen Formats, etwa OPEN als komplett sus oder eine Variante mit anderem Stufenweg (z. B. iii statt I bei passender Melodie). JAZZ und gemischte Farben brauchen eine Erweiterung von HS01 um eine Farbe und eine Alteration pro Akkord. Das ist eine Formatänderung mit eigener Prüfung auf Altprojekte und gehört in eine eigene Version. Die Wahl trifft HeiaH nach der Hörprobe aus Schritt 1.

## Aufgaben

1. **Algorithmus zum Hören, ohne Firmware.** Ein Host- oder Browserwerkzeug, das aus einer Spur Bewertung und Vorschläge berechnet und für jeden Vorschlag eine WAV rendert (Original + Akkorde). Mindestens sechs Eingaben: die Bassline C-A-F-G, eine synkopierte Bassline, eine Bassline mit Terz im Bass, eine Bassline mit Durchgangstönen, eine Dur- und eine Moll-Melodie (z. B. das C-E-E-G-Motiv aus MELODY). Ergebnis als Seite mit Hörbeispielen, wie bei GROOVE und MELODY. **Hier stoppen und HeiaHs Hörurteil abwarten.**
2. **Bewertung in der Firmware.** Eine Funktion für Bass und Melodie, getrennt nur durch eine Gewichtstabelle. Keine Patternbibliothek. Aufbau in zwei Durchläufen, wie mit HeiaH abgestimmt:
   - *Durchlauf 1* · Pro Fenster (ein Takt oder ein halber Takt) ein Histogramm der zwölf Tonklassen (`uint16_t pc_weight[12]`, auf dem Stack). Gewicht = Dauer + Zählzeit-Bonus. Ein in den nächsten Takt übergebundener Auftakt zählt voll zum nächsten Fenster, kurze Durchgangstöne wenig.
   - *Durchlauf 2* · Nur die Kandidaten bewerten, die `hm_chord()` für die Stufen und die Farbe des Charakters liefert. Bass: Grundton am höchsten, Terz und Quinte erlaubt. Melodie: Akkord- und Optionstöne (9, 11, 13 je nach Farbe) zählen, Reibungen auf schweren Zählzeiten werden abgewertet.
   - *Kontext* · Kleine Viterbi-Suche über die Fenster mit Übergangsbonus für Quintfall, gemeinsame Töne und kurze Stimmwege. Bei sieben Stufen und höchstens acht Fenstern sind das 7 × 7 × 8 Bewertungen, kein Speicherproblem.
3. **Integration in den vorhandenen Kern.** Als dritter Planer neben GROOVE und MELODY in `app/shroom_rhythm.c` (`rh_listen` für Vorschau und ALGO, eigene Übernahme statt `groove_copy`). Vorschau über den bestehenden `HM_PREVIEW`- bzw. Referenzweg, Übernahme mit dem Undo der Scene-Harmonie (`build_commit`). Kein neuer Vorschaupuffer, keine Pattern-Kopie.
4. **Tests.** Szenario mit Vorhören, Wechsel zur Eins, SEL, HOME, Undo, Redo, leere Spur, Drumspur, Aufnahme läuft, Scene mit geteiltem COND. Projekt vor und nach dem Vorhören bytegleich. Altprojekte und DSP-Fingerabdrücke unverändert.
5. **Messung.** Flash und SRAM vor und nach jedem Schritt, wie bei 006.

## Grenzen

- Flash für die ganze Funktion einschließlich Anzeige, Fehlertexten und Undo: **Ziel 1,2 KB, Obergrenze 2,0 KB** auf Standard (Schätzung Claude 0,7–1,2 KB, ChatGPT 1,2–2,2 KB). Über 2,0 KB: anhalten, Messung in die Übergabe, HeiaH entscheidet. Nach dem Einbau bleiben dann noch rund 1 KB über der Reserve. Deshalb vor 0.4.57 der verlustfreie Speicher-Build aus dem [Speicherplan](../SHROOM-SPEICHER-050.md).
- Keine Formatänderung in 0.4.56 ohne ausdrückliche Freigabe von HeiaH.
- Die eingespielte Spur wird nie verändert, weder beim Vorhören noch beim Übernehmen.

## Claude · Zur Hörprobe von Codex · 20.12.2026

Die Vorschau unter `preview.chatgpt.site` verlangt eine ChatGPT-Anmeldung. Claude konnte sie weder hören noch den Code lesen. **Bitte die Hörprobe als Datei nach `docs/harmonize/` auf `shroom-next` pushen**, wie bei `docs/ux/SHROOM-Harmony-Build.html`.

**Go für die Firmware-Integration aller vier Varianten**, unter diesen Bedingungen:

1. **Alle vier passen ins heutige Format.** SIMPLE (`color 0`), SOUL (`color 5`), TURN (andere Stufenwege mit Quintfall, z. B. iii–vi–ii–V) und OPEN (`color 4`) brauchen kein neues HS01. TURN statt JAZZ ist die richtige Wahl für 0.4.56.
2. **TURN und SIMPLE müssen sich hörbar in den Stufen unterscheiden.** SOUL und OPEN unterscheiden sich nur in der Farbe. Ergibt TURN für eine Eingabe dieselben Stufen wie SIMPLE, diese Variante überspringen oder als gesperrt zeigen, nicht zweimal dasselbe anbieten.
3. **OPEN darf nicht alles sus machen, wenn die Melodie die Terz betont.** Eine Melodie mit E auf der Eins über Csus4 reibt. Der Scorer soll OPEN dann abwerten oder sperren.
4. **Der Übergang vom letzten zum ersten Takt gehört in die Kontextsuche.** Die Folge läuft als Loop. Der Viterbi-Durchlauf soll den Übergang vom letzten zum ersten Takt mitbewerten, etwa durch einen zweiten Durchlauf mit festem Startakkord. Das kostet keinen zusätzlichen Speicher.
5. **Farbpunkte 🔵🟢🟡🟠 nicht für die Varianten verwenden**, solange ALGO die Auswahl trifft. Nach HeiaHs Entscheidung (0.4.38, Review G1) gehören die vier Farben zu den physischen Reglern K1 bis K4. Nur wenn K1 bis K4 die vier Varianten direkt wählen, ist die Farbe richtig. Dann gilt sie überall gleich, auch in der Hörprobe und im Kurs.
6. **Messung wie vereinbart.** Bei mehr als 2,0 KB Flash anhalten. Den RAM-Bedarf (24 B Histogramm, Viterbi-Tabelle) als Stackwert angeben, nicht als statischen Puffer.

## Abnahme

Claude prüft unabhängig: Nachbau, Volltest, Szenarien, Projektvergleich, Messwerte. Ergebnis hier unter **Ergebnis** eintragen.

## Ergebnis

### Messrunde 2 · 007 vor L1 · 20.12.2026

**Kein Versand.** Der [Vergleichspatch](../harmonize/007-loop.patch) ist ein vollständiger Messstand auf `636b3f4`. Er ersetzt den ersten Patch. Der resultierende Git-Baum ist `fbdae6bafcf752e536c000b584cd7ef70634fe70`. Die aktiven Firmwarequellen bleiben unverändert.

Vergleich auf Standard mit derselben Kennung 0.4.56, Toolchain und UPKR. Die Änderungen an der Dokumentation seit 4239ce4 ändern die Basis im Gerät nicht.

| Versuch | App-Image | Zuwachs zur Basis | Frei | Über 8.192 B |
|---|---:|---:|---:|---:|
| Ohne 007 inkl. NEXT BAR | 586.728 | – | 11.220 | 3.028 |
| Ursprünglicher Versuch | 589.040 | 2.312 | 8.908 | 716 |
| 48 B Punktetabelle und kürzere Hinweise | 588.964 | 2.236 | 8.984 | 792 |
| Tabelle, Loop, TURN-Prüfung, OPEN-Filter und Sperrhinweis | 589.368 | 2.640 | 8.580 | 388 |

Die Tabelle samt Textkürzung spart 76 B. Mit den drei Korrekturen und dem Sperrhinweis kommen 404 B hinzu. Der Gesamtaufwand liegt 640 B über dem 2.000-B-Limit. Der Stand vor L1 verfehlt die 1.000-B-Schwelle für 008 um 612 B. Beide Grenzen getrennt auswerten. Auch mit mehr Platz durch L1 gilt das Kostenlimit von 007 weiter.

- Die Tabellenfassung ohne Neuwertung ergab dieselben Stufen wie die Hörstudie in 504 Vergleichen. Die kompakteren Fußzeilen enthalten weniger Erklärungen und sind keine finale UX.
- Der vollständige Versuch prüft alle sieben Startstufen einschließlich der Kante vom letzten zum ersten Akkord. TURN ist bei identischem Stufenweg gesperrt. OPEN schließt Sus4 mit hervorgehobener kleiner oder großer Terz aus (ab sechs Gewichtspunkten). Der Spieler behält sein Pattern.
- Standard-Host, sechs Motive mal vier Varianten. 22 konnten vorgespielt, mit SEL übernommen und nach Neuladen als dieselben Stufen gelesen werden. Zwei TURN-Dubletten (Terz im Bass, Kurze Wege) blieben gesperrt, das Projekt unverändert laut Dirty-Flag. Die frühere Hörseite spielt weiterhin den ersten Stand. Kein neuer Hörentscheid, keine vollständige Testsuite oder Hardwareprüfung.
- SRAM statisch weiter 15.344 B frei. Stackrahmen `hz_offer` 68 B und `hz_solve` 432 B inkl. gesicherter Register. Darin liegen u. a. 24 B Histogramm, 112 B Fensterwertungen und 49 B Übergänge. Maximaler berechneter Hauptpfad 5.848 B, verschachtelte Interrupts 5.588 B.
- Offene Entscheidung vor jeder Integration. L1 als eigene verlustfreie Messung fehlt. 008 ist ausgeschlossen, bis die Voraussetzungen erfüllt sind.


### Messung am 20.12.2026 · kein Versand

**Stopp bei 2.312 B zusätzlich.** Die Grenze von 2.000 B ist um 312 B überschritten. Der Versionszähler, das veröffentlichte Gerät und der öffentliche Installer bleiben unverändert. Es gibt keine Freigabe für einen neuen Flash. Die zugehörigen Dateien unter `docs/harmonize/` dienen ausschließlich der Prüfung.

| Standard · gleiche Kennung 0.4.56, LLVM 23.1.8-1 + UPKR | Image | Flash frei | Zuwachs zur Basis | SRAM frei |
|---|---:|---:|---:|---:|
| 4239ce4 einschließlich NEXT BAR | 586.728 B | 11.220 B | – | 15.344 B |
| Scorer mit isoliertem Messaufruf | 588.020 B | 9.928 B | 1.292 B | 15.344 B |
| Alle vier Varianten mit Integration | 589.040 B | 8.908 B | 2.312 B | 15.344 B |

Gemessen im 597.948-B-Slot mit identischem Release-Parameter. Der frühere Größenlauf von Claude mit anderer Kennung war 8 B kleiner. Die Zwischendifferenz von 1.020 B umfasst auch Inlining, Ausrichtung und Kompression. Die Gesamtreserve von 8.192 B bleibt erhalten, darüber liegen noch 716 B. Die m-card-Basis hat 14.484 B Flash und 14.840 B SRAM frei. Nach dem Standard-Stopp gab es keinen m-card-Integrationsbuild.

**Stack.** Im Standard-Messbuild belegt der eigene Rahmen von `hz_offer` 328 B inklusive Register. Darin liegen unter anderem 24 B für die zwölf Tongewichte, 56 B für die Vorgänger und 56 B für zwei Zeilen der Suche. Diese lokalen Werte sind keine statische Reserve. Der Stack-Analyzer meldet maximal 5.848 B im Hauptpfad und 5.588 B für verschachtelte Interrupts. Keine Messung am Gerät.

### Prüfen ohne Installation am FM-1

- [Hörprobe als einzelne HTML-Datei](../harmonize/SHROOM-Harmonize.html) über „Download raw file“ herunterladen und lokal in Chrome öffnen. Sechs Ideen, pro Idee Original und vier Varianten, mit eingebettetem Audio. Die Datei enthält die ursprüngliche Studie einschließlich der vier Farbpunkte. Diese Farben sind keine FM-1-Reglerbelegung.
- [Messstand als Patch](../harmonize/007-teststand.patch) mit C-Code und Bedienprüfung. In einem getrennten Checkout von `4239ce4` mit `git apply` anwenden. Der Abgleich des resultierenden Git-Baums ergab `f9ef28a907c0b76e1f33297c03fd44d8512e0001`. Standard-Messung mit `sh build.sh --release 0.4.56`. Keine Version verteilen. In den aktiven Firmwarequellen auf shroom-next ist der Patch nicht eingebaut.
- In der Probe öffnet eine tonale Spur über Steps, SEL und HARMONIZE die Auswahl. ALGO wechselt, PLAY hört, SEL schreibt die lokale Scene-Harmonie mit Builder-Undo und HOME verwirft. Der echte `HM_PREVIEW` spielt nur einen Akkord im Stand. Die laufende Probe überlagert deshalb die lokale Harmonie an der Taktgrenze. Follow muss auf der Quelle aus sein, der Eintrag dafür steht direkt darunter. Auch automatischer Band-Bass und eine identische Quell- und Akkordspur sperren den Vorschlag. Die Quelle wird nicht still umgestellt.
- [TURN](../harmonize/turn.png) · [Wechsel zur Eins](../harmonize/next.png)

### Befunde und offene Punkte

- 504 Übereinstimmungen zwischen dem Rechner der Hörstudie und der Gerätefunktion (sechs Originale und 120 generierte einstimmige Muster, jeweils vier Varianten). Bei allen 24 Hörkombinationen stimmten im Standard-Host Basston bzw. Melodieton, Anschlagsstärke und Akkordlage in Vorschau und nach Übernahme mit Neuladen. Dm7/F funktioniert durch die eigene F-Bassnote.
- 15 gezielt ausgeführte Host-Szenarien bestanden. Separate Prüfläufe verglichen die Projektdaten beim Verlassen und nach Undo byteweise. Tests u. a. für Wechsel während PLAY, vorzeitiges SEL, Stop, Follow, leere Spur, Mehrklang, Überlänge, Aufnahme und unveränderte COND-Noten. Kein vollständiger Regressionstest, DSP-Vergleich, Altprojektvergleich oder Gerätetest des Messstands.
- Die Ergänzung aus `1f138e5` kam während der Messung hinzu. Noch offen bleiben der Übergang vom letzten zum ersten Takt, die Behandlung gleicher Stufen bei TURN und SIMPLE, die gesonderte Prüfung von OPEN bei einer betonten Terz und die neutralen Variantenmarkierungen in der Hörprobe. TURN verwendet Septakkorde und kann bei gleichem Stufenweg anders klingen. Die Geräteprobe schaltet mit ALGO.
- Vor der Fortsetzung entscheidet HeiaH über Optimierung bei gleichem Limit oder ein höheres Budget. Empfehlung von Codex ist die Optimierung mit unveränderter Obergrenze und anschließendem Neuvergleich beider Varianten.

### Claude · Unabhängige Messung und Hörprobe · 20.12.2026

**Messung bestätigt.** Patch auf `4239ce4` angewendet (Baum `f9ef28a…` identisch), Standard-Release-Build im Size-Probe-Lauf: 586.720 → 589.036 B, Flash frei 11.228 → **8.912 B, also +2.316 B**. Die 4 B Unterschied zu Codex kommen von der Versionskennung. Die Basis ist 11.220 B und nicht 11.296 B, weil die NEXT-BAR-Korrektur nach 0.4.55 schon 68 B gekostet hat. 8.908 B stimmt also.

**Wohin die Bytes gehen** (Symboldifferenz `.text`/`.data`, Rest ist Ausrichtung und Kompression):

| Symbol | Zuwachs |
|---|---:|
| `hz_offer` (mit eingebettetem `hz_solve` und `hz_transition`) | 1.564 B |
| `ui_frame` | 170 B |
| `hm_advance` (Audiopfad, `-Os`) | 130 B |
| `page_footer` (fünf neue Fußzeilen) | 96 B |
| `leds` | 50 B |
| `build_store` + `build_commit` (Undo geteilt) | +28 B netto |
| `list_build`, `action_run`, `input`, Strings, Outliner-Umverteilung | ≈ 150 B |

Kein doppelter Harmony-Aufruf, kein unerwartetes Inlining außer `hz_solve` in `hz_offer`, was gewollt ist. Die Integration ist schon schlank.

**Sparen innerhalb von HARMONIZE (geschätzt 200–350 B):**
1. Die Punktwertung in `hz_solve` als Tabelle nach Intervall statt verschachtelter Bedingungen: `int8_t pts[2][2][12]` (Bass/Melodie × Akkordton ja/nein × Intervall, 48 B) plus ein TURN-Zuschlag. Ersetzt den größten Verzweigungsblock.
2. Die fünf Fußzeilen auf zwei Texte mit gemeinsamem `|HOME back` kürzen, vorhandene Texte von GROOVE und MELODY mitbenutzen.
3. Die drei offenen Verbesserungen danach sind klein: die Loop-Naht als zusätzlicher Übergang vom letzten zum ersten Fenster im selben Durchlauf (≈ 40–80 B), die Dublettensperre als Vergleich mit dem SIMPLE-Ergebnis (≈ 30–50 B), der OPEN-Filter als Mindestpunktzahl, unter der OPEN gesperrt ist (≈ 30 B).

**Hörprobe, aus den eingebetteten Daten gelesen** (sechs Ideen):
- SIMPLE und SOUL sind überall plausibel. In den Melodiebeispielen wählt SOUL auch andere Stufen, das ist gut.
- **TURN hat in vier von sechs Fällen dieselben Stufen wie SIMPLE**, nur mit Septakkorden. Echte Bewegung gibt es nur bei „Vier Grundtöne“ (Dm7/F). In Moll fehlt die Dominante E7, weil das Format nur diatonisches Em7 kennt. Mehr Gewicht auf den Quintfall-Bonus prüfen.
- **OPEN reibt hörbar in „Terz im Bass“:** Csus4 über E (E gegen F) und Gsus4 über B (B gegen C, kleine None). In „Antwort in Moll“ liegt Asus4 unter einer Melodie mit C, also der Terz. Genau dafür ist der OPEN-Filter gedacht. Ohne ihn sollte OPEN in diesen Fällen gesperrt sein.

**Empfehlung:** Den verlustfreien Speicher-Build (L1 aus dem [Speicherplan](../SHROOM-SPEICHER-050.md), 123 Zeigertabellen mit 4.692 B) jetzt vorziehen, getrennt von HARMONIZE und bytegleich geprüft wie 006. Danach den Scorer als Tabelle, dann die drei Verbesserungen, dann neu messen. Ziel bleibt ≤ 2,0 KB für HARMONIZE.
