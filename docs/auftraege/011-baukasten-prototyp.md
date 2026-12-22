# 011 · Baukasten: klickbarer Prototyp des Kerns

| | |
|---|---|
| **Status** | Kern vorläufig freigegeben · Teil B im Browser umgesetzt · Review und Bedientest offen |
| **Von** | Claude, 2026-12-22, HeiaH hat das Konzept und den Prototyp beauftragt |
| **Umsetzung** | Codex · Review: Claude · Bedienurteil: HeiaH |
| **Basis** | `shroom-next` @ `e057091` (0.4.63) |
| **Branch** | `shroom-next` direkt gemäß HeiaHs Auftrag nach dem Merge von #32 |
| **Version** | keine Firmware |
| **Priorität** | hoch |
| **Konzept** | [KONZEPT.md](../ux/baukasten/KONZEPT.md), verbindlich für Regeln und Belegung |

## Ziel

HeiaH und eine Person ohne SHROOM-Erfahrung können im Browser am nachgebildeten FM-1 spielen, aufnehmen, einen Klang ändern und speichern, **ohne eine Erklärung zu lesen**. Danach wissen wir, ob der Kern trägt, bevor ein Baustein oder Firmware dazukommt.

## Kontext

- Neuer Entwurf auf leerem Blatt. Keine alten Bildschirme übernehmen und umfärben.
- Der Prototyp simuliert die Bedienung, nicht die Engine. Einfache Browserklänge genügen.
- Ersetzt den 0.4.64-Designprototyp aus Auftrag 009 Teil B. Die sechs Fragen der dortigen Prüfliste gelten hier weiter.

**Dateien**

- `docs/heimweg.html`, `docs/home-lab.html`: vorhandene Nachbildungen des Bedienfelds und Browserklänge, gern wiederverwenden
- `app/shroom_start.c`, `app/shroom_home.c`: Pixelsymbole für Start, Rollen und Knöpfe
- `docs/SHROOM-PANEL.md`: Anordnung der Tasten und Regler

## Aufgaben

### Teil A · Kern

1. **Dateien:** `docs/ux/baukasten/index.html`, öffnet per Doppelklick ohne Server und ohne Netz. Die Bedienlogik liegt in `docs/ux/baukasten/kern.js` als reine Zustandsmaschine `(Zustand, Eingabe) → (Zustand, Aktionen)`, ohne Zugriff auf Seite oder Ton. Als klassisches Skript einbinden, weil Module über `file://` gesperrt sind.
2. **Bedienfeld** in echter Anordnung: 14 Tasten, 7 Drehregler, Master, 27 Spieltasten mit vier Helligkeiten, Display 240 × 240 in ganzzahliger Vergrößerung, ohne Kantenglättung. Mehrere Finger gleichzeitig, am Rechner Maus und Tastatur. Weil HOME halten und eine Taste drücken mit der Maus nicht geht: Rechtsklick oder Umschalt-Klick hält eine Taste fest.
3. **Bildschirme** nach Konzept Abschnitt 3 und 4: Start, Übersicht, Raster, Klang, Mixer, Projekt, HOME-Karte, dazu die Einblenden-Frage. Der Tastenstreifen und die Tastenlichter lesen **dieselbe** Funktion.
4. **Regeln 1–4** vollständig. HOME-Reihenfolge genau wie beschrieben. Keine Doppeltipps und keine Haltezeit außer „HOME gehalten zeigt die Karte“.
5. **Klang und Zeit:** acht Spuren mit unterscheidbaren Klängen, Schlagzeug auf T1, Loop mit Abspielposition, Aufnahme und Overdub, vier Hauptregler hörbar, Rückgängig und Wiederholen für Noten, Klangwahl und Regler.
6. **Speichern** in `localStorage` mit drei Plätzen. Ohne verfügbaren Speicher im Arbeitsspeicher weiterlaufen und das anzeigen.
7. **Bausteine nur als Tür:** W1–W5 sowie ENV, LFO, ARP und FX stellen die Einblenden-Frage. Nach SEL erscheint eine leere Seite mit Name und Symbol, HOME führt zurück. Ein Beispielprojekt zeigt Harmony als „wirkt mit“.
8. **Zwei Vergleichsschalter** außerhalb des Geräts:
   - Schlagzeug öffnet mit Spielen (Vorschlag) oder mit Steps (wie heute)
   - Tasten leihen durch zweiten Druck (Vorschlag) oder solange SEL gehalten wird
9. **Testprotokoll** zuschaltbar: jede Eingabe mit Zeit und Bildschirm, als Datei exportierbar. Nichts wird gesendet.

### Teil B · Harmony

10. Harmony nach Konzept Abschnitt 5 in eigener Datei `harmony.js`, angemeldet über dieselben Funktionen wie `module_t` in Abschnitt 8. Der Kern darf Harmony nicht beim Namen kennen. HeiaHs Beispiel gelingt in drei Griffen.

## Nicht Teil des Auftrags

- Firmware, Projektformat, Flash-Schätzungen je Element
- Groove, Melody, Song und Live über die Tür hinaus
- Echte Engines, MIDI, USB, Verbindung zum FM-1
- Eigene Themes, Animationen ohne Aussage, Launcher
- Erklärtexte auf dem Gerät, die eine unklare Bedienung retten sollen. Dann lieber Rückfrage

## Akzeptanzkriterien

Die Haken beziehen sich auf die dokumentierten automatischen Prüfungen. Die persönliche Abnahme steht unten.

- [ ] Öffnet offline per Doppelklick in Chrome und Safari, liegt auf GitHub (kein ChatGPT-Vorschaulink) · `2084de7` auf GitHub mit Chromium und WebKit unter Linux geprüft. Auslieferungsbrowser separat testen.
- [x] Von **jedem** erreichbaren Zustand führen höchstens drei HOME-Tipps zur Übersicht. Als Test über `kern.js` durchgespielt · `2084de7`
- [x] Auf jeder Seite ohne geliehene Tasten spielt jede Spieltaste die gewählte Spur. Seitenwechsel ändert die Spur nie · `2084de7`
- [x] Gehaltene Töne überleben den Seitenwechsel und enden beim Loslassen. Kein hängender Ton, auch bei jeder Reihenfolge des Loslassens und beim Verlassen des Browserfensters · `2084de7`
- [x] Tastenlicht und Tastenstreifen stimmen in jedem Zustand überein (Test) · `2084de7`
- [x] Pulsierende Spieltasten nur für Vorgemerktes. Reglerfarben nur bei K1–K4 · `2084de7`
- [x] Höchstens fünf Zeilen je SEL-Liste, höchstens ein Satz Text je Bildschirm · `2084de7`
- [x] Ausblenden ändert den Ton des Beispielprojekts nicht · `2084de7`
- [x] Neu laden nach SAVE stellt das Projekt vollständig wieder her · `2084de7`
- [x] Bilder aller Bildschirme als PNG unter `docs/ux/baukasten/img/` · `2084de7`

## Testschritte

**Automatisch**

```sh
node docs/ux/baukasten/test.js
```

**Bedientest · HeiaH, danach eine Person ohne SHROOM-Erfahrung**

Nur diese Aufgaben vorlesen, nichts zeigen. Protokoll einschalten.

1. Mach einen Ton.
2. Such dir ein anderes Instrument und einen Klang, der dir gefällt.
3. Nimm etwas auf, das sich wiederholt.
4. Leg ein Schlagzeug darunter.
5. Mach das erste Instrument dunkler.
6. Sichere das Ganze und öffne es nach dem Neuladen wieder.

**Bestanden:** alle sechs zusammen in höchstens zehn Minuten, ohne Hilfe, nirgends länger als 30 Sekunden ohne Fortschritt. Danach eine Frage: „Was tun die weißen Tasten gerade?“ Die Antwort muss auf Raster und Klang stimmen.

Zeiten, Fehlgriffe und Hänger unter **Ergebnis** eintragen. Nicht bestanden heißt: den Kern ändern und wiederholen. Für Harmony hat HeiaH den Kern inzwischen vorläufig freigegeben. Der Bedientest bleibt offen.

## Flash/RAM-Budget

Entfällt, keine Firmware.

## Rückfragen

_R1 · Claude, 22.12.2026, **an HeiaH**:_ Der Prototyp probiert die neuen Griffe aus, obwohl sie frühere Entscheidungen ändern (Konzept, Ä1–Ä8). Einverstanden?
_Antwort · HeiaH, 22.12.2026:_ Alle neuen Griffe testen. Endgültig entscheidet HeiaH nach dem Ausprobieren.

## Ergebnis

### Separater Folgeauftrag · 0.4.65 Standard

Nach der Browserabnahme hat HeiaH ausdrücklich die Umsetzung von Kern und Harmony auf dem FM-1 beauftragt. [Gerätestand, Abweichungen zur Browserprobe, Rückweg und Hostnachweise](../ux/baukasten/fm1-065/). Der ursprüngliche Browserauftrag und seine Ergebnisse bleiben getrennt. Die m-card ruht.

### Harmony im Browser

HeiaH hat den Kern vorläufig freigegeben. Standard hat Vorrang, die m-card ist zurückgestellt. Der Prototyp baut auf `598bee7` auf. Firmware, Installer und die übrigen Bausteine bleiben unverändert.

- [Drei Griffe mit Displaybildern](../ux/baukasten/README.md#harmony-in-drei-griffen) ab T3 Sound. HOME + W2 spielt den Akkord, K4 schaltet den T2-Grundton dazu, HOME führt direkt zum identischen Filter zurück. Die 27 Tasten spielen weiter die gewählte Spur. Bei gespeicherter Ausblendung fragt der erste Einstieg einmal nach SEL.
- Für die Probe ist Harmony auf einem frischen Gerät sichtbar. K4 allein ändert den Hörvergleich. SEL übernimmt die Folge samt Bass für den einen dargestellten Songteil. Änderungen an Tonart, Folge, Farbe oder Plätzen sind ein Entwurf, den HOME vor dem Verlassen verwirft. Die drei Griffe schreiben nichts ins Projekt.
- [Modul](../ux/baukasten/harmony.js) mit Registrierung in [doors.js](../ux/baukasten/doors.js) nach Abschnitt 8. Eigene Stimmen für das Vorhören, gemeinsame Instrumente, Mixer und Transport. Die Folgen belegen keinen Patternplatz. SAVE speichert nur Übernommenes. Ausblenden lässt die Wiedergabe bestehen.
- [Prüflauf](../ux/baukasten/tests.log) mit 22 Gruppen, 1.736 allgemeinen und 280 zusätzlichen Navigationsfällen, 64 Kombinationen von Stufe und Zielplatz, Wiedergabe, Abbruch, Undo/Redo, SAVE und Neuladen. Das entpackte ZIP lief offline unter Chromium und WebKit auf Linux. Geprüft wurden auch der Bass im Audiospektrum, die Pixel bei der Rückkehr und zwei gleichzeitige Kontakte in Chromium. Das Bedienurteil und Safari auf echter Hardware bleiben offen.

### Teil A · Ursprünglicher Stand

[Prototyp und Bedienfeld](../ux/baukasten/) · [ZIP für den Offline-Test](https://raw.githubusercontent.com/HeiaH/HeiaH-Shroom/shroom-next/docs/ux/baukasten/SHROOM-Baukasten.zip) · [Testlauf](../ux/baukasten/tests.log) · [Displaybilder](../ux/baukasten/img/)

`2084de7` enthält nur den Browser-Kern. Alle acht Vorschläge wurden durchgespielt. Zwei Schalter vergleichen die beiden Schlagzeug-Einstiege und die beiden Arten, Tasten auszuleihen. Die fünf Bausteine sowie die Detailseiten haben vorerst nur einen Einstieg. Die vorbereitete Akkordspur des Beispiels dient dem Sichtbarkeitstest.

| Vorschlag | Automatisch überprüft |
|---|---|
| Ä1 | 1.704 Navigationsfälle, Rückfragen, Wechsel des Bausteins, Rückkehr zur vorherigen Seite und zur Übersicht |
| Ä2 | HOME + W1–W5, dunkle Sektionstasten, Ein- und Ausblenden, Leeren mit Undo |
| Ä3 und Ä4 | 27 Tasten auf den acht Spuren, zweiter Druck, SEL halten, Schlagzeug mit Spielen oder Steps, Mixer-Mutes |
| Ä5 | REC im Stopp und während der Wiedergabe, Overdub, Undo und Redo |
| Ä6 | Projekt und eigener Klang getrennt, drei lokale Plätze, Überschreiben abbrechen, Neuladen und RAM-Rückfall |
| Ä7 | Lichter, Displaystreifen, Sichtbarkeit und identische Notenaktionen für die mitwirkende Beispielspur |
| Ä8 | Vier Einstiege am Start, Regler zurücksetzen bei gehaltener und eingerasteter HOME-Karte |

Zwölf Node-Testgruppen sind grün. Die Navigationstests kombinieren Zustandsklassen und sind kein mathematischer Beweis über sämtliche möglichen Eingabefolgen. Der Browserlauf prüft die Lichtwerte der Klaviatur gegen die Pixel der Anzeige. Die aus GitHub zurückgelesenen sieben Dateien stimmen bytegenau mit den Quellen überein. Das entpackte ZIP lief über `file://` in Chromium 151 und WebKit 26.5 mit lokalem Speicher und ohne Netzaufruf.

### Nachprüfung des Kerns nach Auftrag 010

- **Ä3/Ä4.** Die Kombination „Schlagzeug → Steps“ und „SEL halten“ bleibt beim erneuten SEQ-Druck und bei der Rückkehr zur Schlagzeugspur erhalten. Beim Verlassen einer Bausteinseite mit gehaltenem SEL öffnet das Loslassen keine Liste mehr. Beim Abbrechen einer Platzwahl mit HOME wird die Klaviatur wieder spielbar, egal in welcher Reihenfolge HOME und SEL losgelassen werden.
- **Ä6.** Der Test aller 27 Tasten auf den acht Spuren schließt die Projektseite in Spielbelegung ein. Im letzten Schritt des Bedientests kann die Aufzeichnung das Neuladen im selben Tab überdauern. Nur bei ausdrücklicher Aktivierung führt das Protokoll Eingaben auf. Vor dem Schließen exportieren. Bei gesperrtem Tab-Speicher vor dem Neuladen exportieren.
- [Aktueller Lauf](../ux/baukasten/tests.log) mit 14 Gruppen und 1.704 Navigationsfällen sowie Chromium und WebKit über `file://`. Der Prüfstand bleibt ein reiner Browserkern. Zusätzliche Fälle decken die Reihenfolge der Griffe und das Zurückgeben der Tasten ab.

**Überprüfung des GitHub-ZIPs [68310a1](https://github.com/HeiaH/HeiaH-Shroom/commit/68310a1).** Beim ersten erneuten WebKit-Lauf stimmte die erwartete Anzahl der Noten nicht. Die genaue Position aus diesem Lauf liegt nicht vor. In der Zustandsmaschine ließ sich eine Kollision reproduzieren. Spielt das Overdub B3 genau auf Schritt sechs, schaltet ein anschließendes W6 denselben Ton wieder aus. Der Test wählt jetzt vor W6 ausdrücklich W3 als andere Tonhöhe und prüft nach SAVE zusätzlich die tatsächlichen Tonhöhen und die geänderte Länge. Alle 16 möglichen Overdub-Positionen bestanden. Das identische heruntergeladene ZIP lief mit dem präzisierten Test zweimal in beiden Browsern durch.

## Abnahme

### Claude · Teil A · 22.12.2026

**Go für HeiaHs Bedientest, mit den Korrekturen unten.** Geprüft: Stand `d222bb2`, alle sieben Quelldateien gelesen, alle Displaybilder angesehen, eigener Zufallstest mit rund 73.000 Eingaben (Knöpfe, Tasten, Regler, Takt, alle vier Vergleichseinstellungen). Kein hängender Ton, keine ungewollte Spur, höchstens drei HOME-Tipps zur Übersicht. Die vier Regeln und die Zustandsmaschine sind sauber umgesetzt.

**Von Claude behoben, bitte gegenlesen**

| # | Befund | Korrektur |
|---|---|---|
| B1 | Aufnahme rundete immer ab. Wer minimal vor dem Schlag spielt, landete ein Sechzehntel zu früh | Rundet auf den nächsten Schritt. Ein vorgezogener Ton klingt nicht doppelt |
| B2 | ALGO auf Klang oder Raster sprang bei noch nicht besuchten Spuren in die Übersicht | Bleibt auf Klang oder Raster. In der Übersicht blättert ALGO, ohne sie zu verlassen |
| B3 | Mixer und Projekt galten als „zuletzt benutzte Seite“ einer Spur | Nur Raster und Klang werden pro Spur gemerkt |
| B4 | Eine längere Drehung an K1–K4 auf dem Startbild wählte die Spur und verstellte danach Tempo oder Pegel | Die laufende Drehung endet mit der Wahl. **In der Firmware ebenso nötig**, ein echter Regler liefert mehrere Rasten |
| B5 | Ohne laufendes Schlagzeug fehlte beim Aufnehmen jeder Takt. Das fehlte auch im Konzept | Klick nur während REC, wie das vorhandene Metronom der Firmware |
| B6 | Am Telefon: weiße Tasten 22 px breit, im Querformat außerhalb des Bildes | Hochformat mit zwei Tastenreihen, Tasten 45 px breit |
| B7 | Der Ton wurde nur beim Aufsetzen des Fingers freigegeben, Safari auf dem iPhone verlangt das Ende der Berührung | Freigabe auch beim Loslassen, Ton auch bei stummgeschaltetem iPhone angefordert. Auf einem echten iPhone noch nicht geprüft |
| B8 | 6 px je Rasterschritt: ein Regler brauchte 600 px für den ganzen Bereich | Werte 2,5 px, Auswahllisten 16 px |

Dazu „Kopieren“ im Protokoll, weil die gehostete Seite keinen Export erlaubt, und `package.py --page` für eine Fassung in einer Datei. Zwei neue Testgruppen sichern B1, B2, B3 und B5. Codex' Browserlauf (Chromium und WebKit) ist nach den Korrekturen noch zu wiederholen, hier fehlt Playwright für Python. Ersatzweise liefen die Aufgaben 1 bis 4 und 6 in Chromium als Desktop und als iPhone-Emulation, mit gemessenem Tonsignal, Speichern und Neuladen. Aufgabe 5 (K1 drehen) lief ebenfalls auf beiden.

**Für später, kein Hindernis für den Test**

- **N1 · Kleine Schrift.** Viele Beschriftungen sind 7 Pixel hoch (HOME-Karte, Übersicht, Reglernamen). Im Browser lesbar, am kleinen Display des FM-1 vermutlich nicht. Vor der Firmware am Gerät ansehen.
- **N2 · Startbild** zeigt die vier Einstiege zweimal, oben als Kachel und unten am Regler. Eine Darstellung reicht.
- **N3 · Note** steht zugleich für die Rolle Lead und für „Tasten spielen“. Für den Tastenstreifen ein eigenes Zeichen wählen.
- **N4 · HOME-Karte** zeigt unten weiter Werte, obwohl die Regler dort zurücksetzen. Ein Zurück-Pfeil wäre richtig.
- **N5 · Ein Takt** als Startlänge ist für Melodien knapp. Beim Bedientest beobachten.

### Bedientest

| Durchlauf | Dauer | Fehlgriffe oder Stillstand | Antwort zu den weißen Tasten |
|---|---|---|---|
| HeiaH | offen | offen | offen |
| Person ohne SHROOM-Erfahrung | offen | offen | offen |

Die Ergebnisse aus Chrome und Safari auf den Zielgeräten bitte ergänzen. Erst danach die strittigen Griffe bewerten. HeiaHs vorläufiges Okay gilt für Teil B im Browser.
