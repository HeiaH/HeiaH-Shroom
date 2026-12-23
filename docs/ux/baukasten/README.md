# SHROOM NEXT · Baukasten

[**FM-1 0.4.66 · Standard und m-card** · Harmony, Slots, Projektschutz und Prüfberichte](fm1-066/) · Teststand ohne Autosave. Bitte von Hand mit SAVE sichern.

[**FM-1 Standard 0.4.65** · Griffe, Displaybilder, Prüfberichte und Rückweg mit 0.4.64](fm1-065/)

[**Browser-Prototyp als ZIP herunterladen**](https://github.com/HeiaH/HeiaH-Shroom/raw/refs/heads/shroom-next/docs/ux/baukasten/SHROOM-Baukasten.zip) · [Konzept](KONZEPT.md) · [Auftrag 011](../../auftraege/011-baukasten-prototyp.md) · [Alle Displaybilder](img/)

Entpacke das ZIP vollständig und öffne `index.html` per Doppelklick. Die acht Dateien bleiben im selben Ordner. Der Browser erzeugt die Klänge lokal. Das Gerät bleibt unberührt. Es gibt keine USB-, MIDI- oder Netzwerkverbindung.

![Bedienfeld des spielbaren Baukastens](img/panel.jpg)

## Harmony in drei Griffen

Am Start **K4** für T3 wählen, dann **EDIT**. Du bist jetzt auf **Sound**. Dreh K1 auf eine Helligkeit, die du gut wiedererkennst. Für einen frischen Browser ist Harmony eingeblendet. Falls du die Seite früher ausgeblendet hast, bestätige beim ersten Öffnen einmal „Add Harmony?“ mit SEL.

| 1 · HOME + W2 | 2 · K4 nach rechts | 3 · HOME |
|---|---|---|
| ![Vorschau der Folge mit C auf T3](img/16-chord.png) | ![Bass auf T2 zum C auf T3](img/17-bass.png) | ![Zurück auf T3 im Klangfilter](img/18-filter.png) |
| Der erste Akkord klingt auf T3. Die Klaviatur bleibt spielbar. | Bei **Bass T2** spielt T2 den Grundton dazu. Das gilt sofort. | Du bist am selben Filter. Eine gehaltene Spieltaste klingt weiter. |

Auf der Computertastatur ab Sound **Leertaste + S** gemeinsam drücken und loslassen, **4** drücken, **Leertaste** antippen. Der Griff funktioniert auch bei laufendem PLAY. Im Stopp hörst du einen Akkord, mit PLAY läuft die Folge.

**Der Bass bleibt.** K4 nimmt die gezeigte Folge gleich mit, HOME + REC macht beides rückgängig. Solange Harmony den Bass spielt, ruhen deine eigenen Noten auf T2 und kommen mit K4 auf OFF zurück. Willst du nur die Akkorde ohne Bass, übernimm sie mit **SEL**. Entfernen: auf der Harmony-Seite SEL, dann „Remove“. **SAVE** sichert den Projektplatz im Browser.

### Eine eigene Folge bauen

Öffne Harmony mit **HOME + W2**. Wiederhole den Griff, um der Seite die Tasten zu leihen. Links im Tastenstreifen zeigt ein Pfeil auf eine gedrückte Taste, solange du die Spur spielst. Beim Ausleihen erscheint dort das Akkordsymbol. Die Noten oben bezeichnen die Rolle Lead. Ein dritter Griff gibt die Klaviatur zurück.

| Stufe hören | Platz wählen | Übernehmen |
|---|---|---|
| ![W2 Dm in C-Dur](img/19-degree.png) | ![Dm im ersten Takt als Vorschlag](img/20-placed.png) | ![Gefüllte Plätze nach SEL](img/21-part.png) |
| Halte W2 für Dm in C-Dur. | Tippe dabei W9 und lass beide Tasten los. Dm liegt im Vorschlag auf Platz 1. | SEL füllt die Felder. HOME + REC macht die Übernahme rückgängig, HOME + PLAY wiederholt sie. |

- **W1–W8** spielen die sieben Stufen und die Tonika eine Oktave höher. **W9–W16** stehen für die acht festen Taktplätze. Jede Spalte dauert einen Takt. Lücken sind Pausen. Im Stopp spielt ein Druck auf einen belegten Platz dessen Akkord vor.
- **K1 Key** wählt Dur oder natürliches Moll in zwölf Tonarten. **K2 Phrase** wechselt zwischen fünf Ausgangsfolgen. **K3 Color** wählt Dreiklang, Septakkord, eine zusätzliche leitereigene None oder offene Lage. Wo die None reiben würde, bleibt der Dreiklang. **K4 Bass** schaltet die Begleitung auf T2 ein oder aus. [Beispiel mit Dm7](img/22-proposal.png).
- Bei **PREVIEW** blättert ALGO durch Vorschläge. Nach einer Änderung an K1–K3 oder einem gesetzten Akkord verwirft der erste HOME-Tipp den Entwurf. Der zweite kehrt zur Ausgangsseite zurück. K4 ist kein Vorschlag und bleibt bestehen.
- Ein Browserprojekt enthält hier genau einen Songteil. Die Folge läuft gemeinsam mit vorhandenen Pattern. T3 und T2 nutzen ihre gewählten Klänge und Mixerwerte. Die Noten in beiden Pattern bleiben erhalten. Ausgeblendete, übernommene Folgen klingen weiter.

## Bedientest

**Für den ersten Versuch** kannst du oben unter „Protokoll“ die Aufzeichnung einschalten. Ein Punkt am Knopf zeigt die laufende Aufzeichnung an. Sie bleibt im selben Tab beim Neuladen erhalten. So kannst du den Versuch bis nach SAVE und dem erneuten Öffnen verfolgen. „Kopieren“ legt sie in die Zwischenablage, praktisch am Telefon. „Export .json“ liefert Zeit, Eingabe, Bildschirm vorher und nachher, Spur und Tastenbelegung. Der Eintrag `reload` markiert den Neustart. Nichts wird gesendet.

- Häkchen entfernen pausiert die Aufzeichnung. „Protokoll löschen“ beendet sie und leert nur das Protokoll. Die Projektplätze bleiben erhalten.
- Exportiere vor dem Schließen des Tabs. Bei gesperrtem Tab-Speicher erscheint ein Hinweis, dann schon **vor dem Neuladen** exportieren.
- SAVE sichert die drei Plätze separat im lokalen Browserspeicher. Verschieben der HTML-Datei oder ein anderer Browser kann zu anderen Speicherplätzen führen. Bei „Nur im RAM“ gehen die Plätze beim Schließen oder Neuladen verloren.

<details>
<summary>Erst nach dem freien Ausprobieren öffnen · Bedienung und Bilder</summary>

| Einstieg | Übersicht | HOME-Karte |
|---|---|---|
| ![Start](img/01-start.png) | ![Spuren](img/02-overview.png) | ![HOME](img/06-home.png) |
| K1–K4 wählen Beat, Bass, Melody oder Harmony als Spielspur. SEL setzt fort. | ALGO oder HOME + B1–B8 wechseln die Spur. PRESETS wählt den Klang. | HOME halten oder in der Übersicht einmal tippen und loslassen. |

| Klang | Raster | Step ändern |
|---|---|---|
| ![Klang](img/03-sound.png) | ![Raster](img/04-grid.png) | ![Step](img/05-held.png) |
| EDIT öffnet vier Klangregler. | SEQ öffnet das Raster. Noch einmal SEQ leiht die Tasten für Steps aus. | Eine weiße Taste halten und K1–K4 drehen. |

| Beat | Mixer | Projekte |
|---|---|---|
| ![Drum Grid](img/07-drum.png) | ![Mixer](img/08-mixer.png) | ![Slots](img/09-project.png) |
| Im Drum Grid mit geliehenen Tasten wählt Schwarz den Klang und Weiß den Schritt. | GLO, dann ALGO und K4. Erneut GLO und B1–B8 für Mute. | Auf dem eigenen Platz sichert SAVE sofort. Der nächste Druck öffnet die Plätze. W1–W3, SELECT drehen, SEL bestätigen. |

### Nach „Example“ oder „New project“ sichern

| 1 · SAVE | 2 · Belegter Platz |
|---|---|
| ![Platz 3 ist frei und vorgewählt](img/23-save-target.png) | ![Rückfrage für Platz 2](img/24-replace.png) |
| Der erste freie Platz leuchtet hell. Mit **SELECT** kannst du das Ziel wechseln. **SEL** sichert auf einem freien Platz. | Bei **Replace slot?** prüfe die Nummer. **HOME** lässt alle Songs und den Entwurf stehen. Erst ein zweites **SEL** ersetzt den gewählten Song. |

Sind alle drei Plätze belegt, ist Platz 1 vorgewählt. Auch zweimal **SAVE** schreibt hier nichts. Nach dem Sichern genügt wieder ein Druck auf **SAVE**. Die Frage „Discard edits?“ beim Wechsel betrifft nur ungesicherte Änderungen am bisherigen Song.

**HOME + REC** macht „New project“ rückgängig und holt den alten Song mit seinem Platz zurück. Wenn du den Platz inzwischen ausdrücklich ersetzt hast, kommt der alte Song als ungesicherter Entwurf zurück. „Example“ leert den Rückgängig-Verlauf.

| Einblenden | Vorschau | Wirkt mit |
|---|---|---|
| ![Frage](img/11-question.png) | ![Einstieg](img/12-door.png) | ![Mitwirkung](img/15-example.png) |
| HOME + W1–W5 oder eine dunkle Sektionstaste. SEL nimmt an. | Harmony ist spielbar. Die anderen Bausteine zeigen nur den Einstieg. HOME führt zurück. | Übersicht → SEL → Example. Ein ausgeblendetes Harmony erscheint als Umriss und W2 leuchtet mittel. |

- Mausrad oder Regler ziehen. Ein Klick dreht einen Schritt, mit Umschalt in die Gegenrichtung. Rechtsklick oder Umschalt-Klick hält eine Taste fest. Ein weiterer Klick löst sie. Auf einem Touchscreen gehen mehrere Finger. Die Computertastatur steht unten unter „Tastatur“.
- REC wartet im Stopp auf den ersten gespielten Ton. Während der Aufnahme läuft ein Klick mit. Während der Wiedergabe nimmt REC sofort auf. Erneut REC beendet die Aufnahme. PLAY startet oder stoppt den Loop.
- HOME + REC macht rückgängig, HOME + PLAY wiederholt. HOME + B9 kopiert einen Takt, B10 fügt ihn mit HOME ein, B11 verdoppelt mit HOME das Pattern. HOME + K1–K4 setzt den jeweiligen Regler zurück.
- Über „Vergleich“ lassen sich zwei Fragen einzeln testen. Soll das Schlagzeug im Raster zuerst spielen oder Schritte setzen? Soll der zweite Druck die Tasten umschalten oder SEL nur für die Dauer des Haltens? Im zweiten Fall kehrt die Belegung beim Loslassen zurück. Bei „Schlagzeug → Steps“ spielt SEL vorübergehend die Klänge. SEQ allein belässt die Belegung in dieser Variante bei Steps.
- In der Übersicht führt SEL zu Modules. SELECT blättert, SEL ändert die Sichtbarkeit. Vier Detailtasten teilen den Schalter Depth. Das Beispiel enthält eine vorbereitete Akkordspur. Ein- und Ausblenden lässt die Musik unverändert. Alte Expertenziele außerhalb des Kerns zeigen nur den Einstieg.

</details>

## Für die Prüfung

[Harmony](harmony.js) · [Zustandsmaschine](kern.js) · [Bausteinnamen und Tasten](doors.js) · [Display](display.js) · [Bedienfeld](panel.js) · [Browserklänge](audio.js) · [Testlauf](tests.log)

`kern.js` verarbeitet eine Eingabe mit `Kern.step(state, event)`. Die Rückgabe enthält einen neuen Zustand und Aktionen für die Browserumgebung. Die Anzeige und die 27 Tasten verwenden dasselbe Ergebnis von `Kern.lights`. Die Displaybilder stammen vom 240 × 240 großen Canvas. Sie zeigen den Prototyp, keine Firmware.

```sh
cd docs/ux/baukasten
node test.js
python3 package.py --check
python3 package.py --page /tmp/baukasten.html   # eine Datei, fürs Telefon
# Optional mit Playwright und den beiden Browsern
python3 browser_test.py --webkit
```

`python3 package.py` erzeugt das kleine Offline-Paket neu. `python3 browser_test.py --pictures --webkit` aktualisiert die Bilder. Die 2.048 Navigationsprüfungen kombinieren Ausgangsseiten, Bausteine, Listen, Rückfragen und Vergleichsschalter. Numerische Klangwerte zählen nicht als eigene Navigationsebene. Die Browserprüfung vergleicht die Pixel der Tastenleiste mit den Lichtstufen und unterscheidet das Spielsymbol von Lead, Keys und Harmony. Sie vergleicht die gespeicherten Daten vor und nach abgebrochener und bestätigter Platzwahl. Beide Browser prüfen den Neustart im selben Tab, den Wechsel zurück von geliehenen Tasten und den Fall, dass der Browser beide Speicher sperrt. Chromium prüft zusätzlich zwei gleichzeitige Kontakte und den Inhalt des JSON-Exports. Der WebKit-Lauf unter Linux ersetzt keinen Geräteversuch mit Safari.

HeiaH hat den Kern vorläufig freigegeben. Die acht Änderungen Ä1–Ä8 bleiben Vorschläge. Der [Bedientest](../../auftraege/011-baukasten-prototyp.md#testschritte) mit HeiaH und einer Person ohne SHROOM-Erfahrung ist offen. Teil B ist von Claude geprüft. Die integrierte Klangvorschau nutzt Browser-Oszillatoren. Das Projektformat des FM-1 bleibt unverändert.
