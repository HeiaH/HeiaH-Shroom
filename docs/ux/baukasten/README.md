# SHROOM NEXT · Baukasten

[**Browser-Prototyp als ZIP herunterladen**](https://github.com/HeiaH/HeiaH-Shroom/raw/refs/heads/shroom-next/docs/ux/baukasten/SHROOM-Baukasten.zip) · [Konzept](KONZEPT.md) · [Auftrag 011](../../auftraege/011-baukasten-prototyp.md) · [Alle Displaybilder](img/)

Entpacke das ZIP vollständig und öffne `index.html` per Doppelklick. Die sieben Dateien bleiben im selben Ordner. Der Browser erzeugt die Klänge lokal. Das Gerät bleibt unberührt. Es gibt keine USB-, MIDI- oder Netzwerkverbindung.

![Bedienfeld des spielbaren Browser-Kerns](img/panel.jpg)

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
| Im Drum Grid mit geliehenen Tasten wählt Schwarz den Klang und Weiß den Schritt. | GLO, dann ALGO und K4. Erneut GLO und B1–B8 für Mute. | SAVE sichert. Der nächste SAVE öffnet die Plätze. W1–W3, SELECT drehen, SEL bestätigen. |

| Einblenden | Vorschau | Wirkt mit |
|---|---|---|
| ![Frage](img/11-question.png) | ![Einstieg](img/12-door.png) | ![Mitwirkung](img/15-example.png) |
| HOME + W1–W5 oder eine dunkle Sektionstaste. SEL nimmt an. | Die Bausteine haben je eine leere Zielseite. HOME führt zurück. | Übersicht → SEL → Example. Ein ausgeblendetes Harmony erscheint als Umriss und W2 leuchtet mittel. |

- Mausrad oder Regler ziehen. Ein Klick dreht einen Schritt, mit Umschalt in die Gegenrichtung. Rechtsklick oder Umschalt-Klick hält eine Taste fest. Ein weiterer Klick löst sie. Auf einem Touchscreen gehen mehrere Finger. Die Computertastatur steht unten unter „Tastatur“.
- REC wartet im Stopp auf den ersten gespielten Ton. Während der Aufnahme läuft ein Klick mit. Während der Wiedergabe nimmt REC sofort auf. Erneut REC beendet die Aufnahme. PLAY startet oder stoppt den Loop.
- HOME + REC macht rückgängig, HOME + PLAY wiederholt. HOME + B9 kopiert einen Takt, B10 fügt ihn mit HOME ein, B11 verdoppelt mit HOME das Pattern. HOME + K1–K4 setzt den jeweiligen Regler zurück.
- Über „Vergleich“ lassen sich zwei Fragen einzeln testen. Soll das Schlagzeug im Raster zuerst spielen oder Schritte setzen? Soll der zweite Druck die Tasten umschalten oder SEL nur für die Dauer des Haltens? Im zweiten Fall kehrt die Belegung beim Loslassen zurück. Bei „Schlagzeug → Steps“ spielt SEL vorübergehend die Klänge. SEQ allein belässt die Belegung in dieser Variante bei Steps.
- In der Übersicht führt SEL zu Modules. SELECT blättert, SEL ändert die Sichtbarkeit. Vier Detailtasten teilen den Schalter Depth. Das Beispiel enthält eine vorbereitete Akkordspur. Ein- und Ausblenden lässt die Musik unverändert. Alte Expertenziele außerhalb des Kerns zeigen nur den Einstieg.

</details>

## Für die Prüfung

[Zustandsmaschine](kern.js) · [Bausteinnamen und Tasten](doors.js) · [Display](display.js) · [Bedienfeld](panel.js) · [Browserklänge](audio.js) · [Testlauf](tests.log)

`kern.js` verarbeitet eine Eingabe mit `Kern.step(state, event)`. Die Rückgabe enthält einen neuen Zustand und Aktionen für die Browserumgebung. Die Anzeige und die 27 Tasten verwenden dasselbe Ergebnis von `Kern.lights`. Die Displaybilder stammen vom 240 × 240 großen Canvas. Sie zeigen den Prototyp, keine Firmware.

```sh
cd docs/ux/baukasten
node test.js
python3 package.py --check
python3 package.py --page /tmp/baukasten.html   # eine Datei, fürs Telefon
# Optional mit Playwright und den beiden Browsern
python3 browser_test.py --webkit
```

`python3 package.py` erzeugt das kleine Offline-Paket neu. `python3 browser_test.py --pictures --webkit` aktualisiert die Bilder. Die 1.704 Navigationsprüfungen kombinieren Ausgangsseiten, Bausteine, Listen, Rückfragen und Vergleichsschalter. Numerische Klangwerte zählen nicht als eigene Navigationsebene. Die Browserprüfung kontrolliert unter anderem die Pixel der Tastenleiste gegen die Lichtstufen. Beide Browser prüfen den Neustart im selben Tab, den Wechsel zurück von geliehenen Tasten und den Fall, dass der Browser beide Speicher sperrt. Chromium prüft zusätzlich zwei gleichzeitige Kontakte und den Inhalt des JSON-Exports. Der WebKit-Lauf unter Linux ersetzt keinen Geräteversuch mit Safari.

Die acht Änderungen Ä1–Ä8 bleiben Vorschläge. Der [Bedientest](../../auftraege/011-baukasten-prototyp.md#testschritte) mit HeiaH und einer Person ohne SHROOM-Erfahrung ist offen. Teil B ist zurückgestellt.
