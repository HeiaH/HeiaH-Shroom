# 012 · Baukasten-Firmware: 0.4.65 geprüft, Nachbesserung für 0.4.66

| | |
|---|---|
| **Status** | **0.4.66 m-card: Claude sagt Ja zum Gerätetest** (23.12.2026) · Test durch HeiaH offen · F4 und F5 für 0.4.67 |
| **Von** | Claude, 22.12.2026 |
| **Geprüft** | 0.4.65 Standard, Quelle `be976b2`, Build `CEF2A067`, im Host-Simulator auf `46779ba` |
| **Umstieg** | Geprüft von **0.4.61 Standard** (`e38e59d`) aus. Seit dem Abend des 22.12. läuft HeiaHs FM-1 mit **0.4.64 m-card** (`16A312D7`) und eingebauter Karte |

## Abnahme 0.4.66 (Claude, 23.12.2026)

**Ja, HeiaH kann 0.4.66 m-card (`FM-1_16000466`) über Slots installieren und testen.** Alles unten ist am Host-Simulator geprüft, nicht an einem echten FM-1.

| Geprüft | Ergebnis |
|---|---|
| Tests von Codex, beide Hosts selbst gebaut | 550 (Standard) und 536 (m-card) Einzelprüfungen, `held.py`, `card.py`, `protect.py`, `slots.py` grün |
| H1, H2, H3, N3, F2, F3 | erledigt, Rückfrage mit Abbruch, zweite Scene und Rückgängig eingeschlossen |
| 400 eigene Zufallsläufe zu je 500 Eingaben ohne SAVE | interner Speicher in jedem Lauf bytegleich, auf der Karte auch die Projektdatei. Nach STOP nie eine hängende Stimme im FM-1 |
| Installation mit leerem internem Speicher, Karte aus 0.4.64 | öffnet Projekt 1 von der Karte, SAVE ändert nur Projekt 1 |
| Projekt 2 öffnen, ändern, zurück auf 0.4.64 | beide Projekte lesbar |
| SAVE ohne Karte, Karte danach wieder da | wird auf die Karte nachgetragen, Projekt 2 bleibt unberührt („CARD NEEDED“) |
| Karte im Betrieb ziehen, SAVE, neu starten | Projekt erhalten |
| Alten 0.4.64-Slot laden, nachdem 0.4.66 gespeichert hat | der Slot bringt sein eigenes offenes Projekt mit, der Stand aus 0.4.66 liegt als `.BAK` auf der Karte |
| Dateien | alle sechs Prüfsummen stimmen, 0.4.64 m-card entspricht dem registrierten Rückweg |

**Nur am Gerät prüfbar:** Slots-Installation, Schreibzeiten der Karte, Stapelspeicher beim Laden vieler Kartenklänge (rechnerisch 2.216 B frei), Klang und Bediengefühl.

### Für 0.4.67 (Codex)

- **F4 · Am MIDI-Ausgang bleibt selten ein Ton stehen.** In 26 von 400 Zufallsläufen, das FM-1 selbst verstummt immer. Zwei Ursachen, beide im gemeinsamen Unterbau, der Code dafür ist älter als der Baukasten:
  1. Zwei Tasten ergeben nach OCT± denselben Ton, dazwischen wechselt der Akkord. Der zweite Druck überschreibt die gemerkte Tonhöhe des ersten. [Nachstellung](012-probe/midi-haenger.xy)
  2. Derselbe Step startet mit anderer Tonhöhe, bevor sein Ende fällig war. `add_off()` überschreibt die alte Note, ohne sie am MIDI-Ausgang zu beenden.

  [Vorschlag](012-probe/midi-out.patch): damit enden dieselben 400 Läufe ohne offenen Ton. Bitte übernehmen, die Nachstellung in `run.py` aufnehmen und `held.py` um Harmony erweitern.
- **F5 · „EMPTY SLOT“ bei fehlender Karte.** Liegt ein Projekt nur auf der Karte und sie steckt nicht, meldet „Open project“ einen leeren Platz und rät zu „Save here“. Überschrieben wird nichts, der Text ist aber falsch. Bitte wie in der klassischen Oberfläche `project_away()` zuerst prüfen und „CARD NEEDED“ zeigen.
- **Kleinigkeit:** „ALL PARTS: T3, BASS OFF?“ erscheint auch, wenn nur eine Scene eine Folge hat. Dann ist die Frage unnötig, denn Rückgängig reicht. `bh_accept()` könnte dafür nur `bh_other()` prüfen, solange der Bass aus Harmony stammt.
- Kein neuer Baustein, bevor HeiaH Harmony am Gerät beurteilt hat.

### Installation über Slots

Grundlage ist die [Beschreibung von Slots](https://github.com/jvitkauskas/m-apps#slots). „Install firmware“ ist eine **saubere Installation**: Der ganze Firmwarebereich wird neu geschrieben, interne Projekte und Einstellungen sind dann weg. Projekte auf der Karte bleiben. Slots sichert vorher von selbst, was auf dem Gerät läuft.

1. Projekt mit SAVE sichern, fünf Sekunden warten, ausschalten.
2. Die ganze Karte auf den Computer kopieren.
3. [loom-card-0.4.66.fwsc](../ux/baukasten/fm1-066/files/loom-card-0.4.66.fwsc) auf die Karte nach `/MBOOT/SLOTS/FM1/` legen.
4. Slots öffnen, „Save what's on the unit“ wählen und den Slot benennen.
5. „Install firmware“, `loom-card-0.4.66`, dann PLAY eine Sekunde halten. Nicht ausschalten, bis das FM-1 neu startet.

**Zurück:** In Slots den gesicherten Slot wählen, „Load it onto the unit“, PLAY halten. **Bricht der Strom weg:** Einschalten, im Menü „SD CARD“, Slots, den markierten Eintrag noch einmal laden.

### Testliste für HeiaH

1. Einschalten. Oben steht „SHROOM 0.4.66“, die Tasten klingen.
2. K4 drehen, PLAY, HOME + W2. Akkorde laufen. K4 nach rechts: Der Bass kommt dazu. HOME: Beides läuft weiter.
3. STOP, SAVE, fünf Sekunden warten, aus und wieder ein. Akkorde und Bass sind noch da. **Ohne SAVE ist alles weg, Autosave ist in dieser Version aus.**
4. HOME + W2, K4 nach links. Die Frage mit SEL bestätigen. Der Bass aus Harmony hört auf.
5. Zehn Minuten frei spielen, auch mit Klängen von der Karte. Aufschreiben: hängende Töne, Aussetzer, Neustarts, Stellen zum Nachdenken.
6. In Slots zurück auf die alte Version und wieder auf 0.4.66 wechseln. Beide starten.

Die ausführliche Liste von Codex steht weiter unten und ist für Sonderfälle da.

## Nacharbeit 0.4.66

HeiaH hat beide Varianten beauftragt. [Quellstand cc63afc](https://github.com/HeiaH/HeiaH-Shroom/commit/cc63afc8a18568bbaf2c4e666e71ee31c54ae90e) enthält ausschließlich den Baukasten-Kern mit Harmony und die zugehörigen Korrekturen. Beide Hosts bestehen die Nachstellungen für F2 und F3. Die m-card nutzt wieder den Projektschutz aus Auftrag 010. [Bilder, Messwerte, Paketdateien und Einzeltests](../ux/baukasten/fm1-066/) stehen zur unabhängigen Prüfung bereit. Kein Gerät wurde beschrieben.

## Ursprüngliches Urteil zu 0.4.65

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

## Von Codex geprüft, Gegenprüfung offen

- [x] H1–H3 als Host-Tests, auch mit eigenem T2-Pattern und nach SAVE und Neustart
- [x] Ein 0.4.61-Speicherabbild bleibt ohne SAVE bytegleich, dauerhaft als Test in `run.py`
- [x] F2 behoben oder abgesichert, Nachstellung endet mit `voices 0`
- [x] README nennt Autosave und den Rückweg für 0.4.61
- [x] Build registriert, Rückweg 0.4.64 Standard weiter bereit

## Ausführliche Testliste von Codex

Projekte, Presets und Samples sichern. In Slots die bisherige Firmware sichern. Die komplette Karte am Rechner kopieren und für den Test die Kopie nehmen. Die Slots enthalten die Ordner auf der Karte nicht.

1. Die [m-card-FWSC](../ux/baukasten/fm1-066/files/loom-card-0.4.66.fwsc) mit der [Prüfsumme](../ux/baukasten/fm1-066/SHA256SUMS) abgleichen und unter `/MBOOT/SLOTS/FM1/` ablegen. Kopieren allein ändert die Firmware nicht. „Install firmware“ ist eine Neuinstallation. Erst dann und nur mit Backup ausführen. Vorhandenen m-bootloader behalten.
2. Kaltstart mit Karte. Letztes Projekt und Werksklang prüfen, zusätzlich ein Projekt mit eigenem Sample oder SFZ. Bei IMPORT FAILED, COPY FAILED oder NOT SAVED nicht wechseln.
3. Am Start K4 drehen, EDIT, Filter mit K1 einstellen. In einem Testprojekt mit eigenen T2-Steps PLAY starten. HOME + W2, K4 nach rechts, HOME. Bei einer Routingfrage mit SEL bestätigen. Filterstellung prüfen. Bass und Akkorde laufen weiter. Auf T2 darf nur der Harmony-Bass klingen. Anzeige in Übersicht, Raster und Klang prüfen.
4. Harmony öffnen und K4 auf Off drehen. Rückfrage einmal mit HOME abbrechen, danach erneut versuchen und mit SEL bestätigen. Die eigenen Bassnoten kommen zurück. Mit HOME + REC beide Änderungen zusammen zurücknehmen. Ohne SAVE neu starten und den zuletzt gesicherten Stand kontrollieren.
5. Folge und Bass erneut übernehmen, STOP, SAVE, mindestens fünf Sekunden warten. Neustart mit Karte. SEL im übernommenen Harmony-Teil, SELECT auf Remove, SEL. Andere Scene prüfen, HOME + REC. Speichern und Kartenkopie prüfen.
6. W3 halten, OCT+ und W15 dazu, beide loslassen. Über MIDI darf kein Ton hängen. Mit laufender Folge Seiten und Spuren wechseln, STOP und alle Tasten loslassen. Auf Stimmen, Knackser und Kartenlast achten.
7. Gerät ausschalten. Ohne Karte nur prüfen, was aus dem internen Speicher geladen wird. Keine Projekte ersetzen. Ausschalten, Karte wieder einsetzen und neu starten. Slots-Wechsel zurück zum gesicherten 0.4.64-m-card-Slot mit passender Kartenkopie prüfen. Bei NEWER IN .BAK alle zugehörigen Dateien sichern, bevor du fortfährst.

**Standard separat** mit 0.4.64 Standard als Rückweg testen. Variantenwechsel kann interne Projekte löschen. Für 0.4.61 vor dem ersten SAVE unter 0.4.66 sichern. Nach dem Downgrade zuerst die alte Sicherung verwenden und kein „New project“ wählen.
