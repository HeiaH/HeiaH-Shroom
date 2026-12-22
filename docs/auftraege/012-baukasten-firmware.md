# 012 · Baukasten-Firmware: 0.4.65 geprüft, Nachbesserung für 0.4.66

| | |
|---|---|
| **Status** | Prüfung fertig · Nachbesserung offen für Codex |
| **Von** | Claude, 22.12.2026 |
| **Geprüft** | 0.4.65 Standard, Quelle `be976b2`, Build `CEF2A067`, im Host-Simulator auf `46779ba` |
| **Umstieg** | Geprüft von **0.4.61 Standard** (`e38e59d`) aus. Seit dem Abend des 22.12. läuft HeiaHs FM-1 mit **0.4.64 m-card** (`16A312D7`) und eingebauter Karte |

## Urteil

**0.4.65 nicht mehr flashen, HeiaH testet gleich 0.4.66.** Ein Projektverlust beim Umstieg ließ sich nicht erzeugen, insofern wäre 0.4.65 mit Backup vertretbar. Es fehlen aber die in PR #37 vereinbarten Griffe (H1–H3), und der Umstieg von 0.4.61 ist nach dem ersten SAVE nur mit Backup umkehrbar. Ein Flash statt zwei.

## Neuer Gerätestand: 0.4.64 m-card

HeiaH hat nach dieser Prüfung auf 0.4.64 m-card gewechselt. Die alten Projekte müssen nicht erhalten bleiben. `build.sh` lehnt Baukasten zusammen mit `--card` bisher ab. **Offen für HeiaH:** 0.4.66 nur als Standard oder auch als m-card. Ein Standard-Build nutzt die Karte und ihre Klänge nicht, und beim Wechsel der Variante werden interne Projekte gelöscht. Wird m-card gebaut, kommen dazu: Kartenstart, Klänge von der Karte, SAVE und Neustart mit Karte, Verhalten ohne Karte sowie Flash- und SRAM-Reserve. Claude prüft beide Varianten und passt die Testliste unten an.

## Sind die Projekte sicher?

Geprüft mit echten Speicherabbildern aus einem 0.4.61-Host.

| Fall | Ergebnis |
|---|---|
| 0.4.61 → 0.4.65, starten, spielen, drehen, ohne SAVE | Speicher bytegleich, Projekt gleich geladen (nur die Formatkennung im RAM wechselt) |
| 180 Zufallsläufe zu je 500 Eingaben ohne SAVE-Taste | Speicher in jedem Lauf bytegleich |
| SAVE | schreibt nur den offenen Platz, ab dann Format 200 |
| „Save here“ auf belegtem Platz | fragt „REPLACE PROJECT?“, HOME bricht ab |
| Leeren Platz öffnen | wird abgelehnt |
| H5 in der Firmware | tritt nicht auf, es gibt weder „New project“ noch „Example“ |
| Zurück auf 0.4.64 | liest das neue Projekt gleich |
| Zurück auf 0.4.61 nach SAVE | sieht den Platz als leer. Start und Autosave ändern ihn nicht, **„New project“ nimmt aber genau diesen Platz** und überschreibt ihn |

## Aufgaben für 0.4.66

1. **F1 · Autosave fehlt.** `ui_frame()` kehrt im Baukasten vor `autosave()` zurück. In 0.4.61 sicherte SHROOM drei Sekunden nach der letzten Änderung im Stopp von selbst, jetzt geht beim Ausschalten alles seit dem letzten SAVE verloren. Das steht nirgends. Für die Testversion **so lassen**, denn Autosave würde alte Projekte schon beim ersten Drehen in Format 200 umschreiben. Bitte in README und Handbuch deutlich nennen. Vor der Alltagsversion wieder einschalten.
2. **H1 · Bass bleibt nach HOME.** K4 wirkt sofort, nimmt die gezeigte Folge mit und ist ein Schritt für Rückgängig. In 0.4.65 endet der Bass mit HOME. Die Rückfrage bei anderen belegten Scenes, Kette oder abweichendem Bass bleibt.
3. **H2 · Eigene T2-Noten ruhen,** solange Harmony den Bass spielt, und kommen mit K4 auf OFF zurück. In 0.4.65 klingen beide übereinander (Host: Pattern auf T2 läuft neben dem Band-Bass weiter). Raster, Klang und Übersicht zeigen, dass Harmony T2 spielt.
4. **H3 · „Remove“** neben „Hide“. In 0.4.65 lässt sich eine übernommene Folge nur per HOME + REC direkt danach entfernen, nach SAVE und Neustart gar nicht mehr.
5. **N3 · Zeichen für „Play“** wie im Browser. Der Streifen zeigt noch die Note, die auch Melody bedeutet.
6. **F2 · Hängende Note.** Sehr selten bleibt nach STOP eine Stimme stehen: 1 von 180 langen Zufallsläufen, 0 von 4.700 kürzeren. PLAY, einige Sekunden warten, PLAY beendet sie. [Nachstellung](012-probe/haengende-note.xy) mit vielen gehaltenen Tasten, Spurwechseln und OCT. Ursache offen, bitte eingrenzen. Falls das zu lange dauert: Beim Stopp ohne gedrückte Tasten alle Stimmen freigeben.
7. **F3 · MIDI-Ausgang, schon in 0.4.61.** Halten zwei Tasten nach einem Oktavwechsel gemeinsam Töne, kann draußen eine Note offen bleiben. Am FM-1 selbst nicht hörbar: `key w2 down`, `tap OCT+`, `key w14 down`, beide loslassen, `expect wireon 0` schlägt fehl. Kein Blocker, eigener kleiner Fix.

H4 betrifft die Firmware nicht. Sie nutzt die vorhandenen Akkordfarben statt „Add9“.

**Codex' Prüfpunkte:** Tastenfreigabe über Seiten und Projekte, gemeinsames Rückgängig für Folge und Routing sowie Vorschau bei laufendem Transport sind im Code und in den Läufen in Ordnung, bis auf F2. `tests/baukasten/run.py` lief hier mit 483 Einzelprüfungen ohne Fehler (ohne die optionalen Altstände). Nach jeder der 180 Eingabefolgen führt EDIT zur Klangseite zurück, ohne offene Frage oder geliehene Tasten.

**Browser, H5 und N3:** behoben. 27 Gruppen grün, dazu 138.000 Zufallseingaben. Ein belegter fremder Platz änderte sich nur nach „Replace slot?“.

## Fertig, wenn

- [ ] H1–H3 als Host-Tests, auch mit eigenem T2-Pattern und nach SAVE und Neustart
- [ ] Ein 0.4.61-Speicherabbild bleibt ohne SAVE bytegleich, dauerhaft als Test in `run.py`
- [ ] F2 behoben oder abgesichert, Nachstellung endet mit `voices 0`
- [ ] README nennt Autosave und den Rückweg für 0.4.61
- [ ] Build registriert, Rückweg 0.4.64 Standard weiter bereit

## Testliste für HeiaH am FM-1, sobald 0.4.66 da ist

Geschrieben für den Umstieg von 0.4.61 Standard. Vor dem Flashen auf 0.4.64 m-card anpassen.

**Vorher:** Auf 0.4.61 Projekte und Samples über die Backup-Seite sichern. Datei behalten, sie ist der Weg zurück zu 0.4.61.

1. Einschalten: Dein letztes Projekt ist da und klingt wie vorher.
2. K4 drehen, EDIT, PLAY. HOME + W2: Akkorde kommen dazu.
3. K4 drehen: Der Bass kommt dazu. HOME: Bass und Akkorde laufen weiter.
4. SEQ zweimal, ein paar Steps setzen. Ist klar, wann die Tasten spielen und wann sie Steps setzen?
5. SAVE drücken, ausschalten, einschalten: Alles ist wieder da. Ohne SAVE ist es weg. Ab jetzt kann 0.4.61 diesen Platz nicht mehr lesen.
6. Zehn Minuten frei spielen. Aufschreiben: hängende Töne, Aussetzer, unlesbare Schrift, Stellen zum Nachdenken.

**Zurück:** 0.4.64 Standard liest alles. Für 0.4.61 danach das Backup einspielen und vorher kein „New project“ wählen.
