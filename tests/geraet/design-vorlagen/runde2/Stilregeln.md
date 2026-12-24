# MYCEL · Faden
## Runde 2 · Displaystudie für den FM-1

A01 bis A28 sind die 28 Gerätezustände der Vorlage, T01 bis T12 die zwölf ausgewählten Tutorialbilder. Jeder PNG-Export ist 240 × 240 Pixel groß und deckend. Alle Farbwerte entsprechen expandierten RGB565-Stufen. Die Galerie wechselt zwischen Standbildern. Gerätesteuerung, Audio, Datenänderungen und ein neuer Firmwarestand sind nicht enthalten.

## Wiederholter Griff

- HOME ruft die Übersicht auf. Dort öffnet der nächste Druck die Spurkarte und der nächste schließt sie wieder. HOME halten im Raster zeigt die eigene Karte mit B9 bis B11 für Kopieren, Einfügen und Verdoppeln.
- SEQ schaltet zwischen Spielen und Schritten um. A06 zeigt zusätzlich den schon gehaltenen ersten Schritt und einen angehaltenen Transport. A08 zeigt die zweite Ebene der Tonspur mit zwei bereits eingetragenen Tönen. Diese Beispieldaten ändern sich nicht automatisch durch den Tastendruck am Gerät.
- GLO schaltet zwischen Pegeln und Stummschaltung um. In A10 ist B1 schon stumm geschaltet. Diese Änderung erfordert am Gerät das Drücken von B1.
- In Harmony wechselt erneutes HOME + W2 zwischen Spiel und Akkordbelegung. HOME allein hat dort eine Rückkehr- oder Verwerffunktion. Geprüft in app/baukasten.c, bk_enter(2), bk_shortcut und bk_back.
- SAVE ist kein freier Umschalter. Der erste Druck kann bereits speichern. Ein weiterer Druck öffnet die Plätze. SEL öffnet dort die Auswahl. Die Galerie erfindet keinen ersten SAVE-Bildschirm.
- Die Lasche ab y 28 mit Spitze, die Doppelmarke und der Umbau der Arbeitsfläche zeigen die alternative Tastenbelegung an. Die Spielhand mit Noten verschwindet. An dieselbe Stelle tritt die beschriftete Zuordnung der Tasten. Bei jeder Ja-Nein-Frage steht HOME mit Kreuz links und SEL mit Haken rechts, auf der Höhe y 162.
- In der Tastenprobe darf die aktive Fläche kurz von unten an ihren Platz kommen. Auf dem FM-1 genügt das neue Standbild. Bewegung darf nie eine Bedingung für die Erkennbarkeit sein.

## Zeichnung

Die Standardfläche hat 5 bis 6 px Außenrand, 3 bis 5 px Abstand der Gruppen, 2 px Radius für Rasterfelder, 4 bis 7 px für Karten und 10 px für die Gerätezeichnung. Die Statuszeile sitzt oben auf 26 px, Arbeitsbereich y 28–141, Klaviatur oder Bestätigung y 145–177, vier Reglerfelder ab y 182. Bei geänderter Belegung nutzt die Karte auch den Klaviaturbereich. Die Beschriftung besteht aus einer von Hand gezeichneten 5×7-Schrift in vier Schnitten. Zeichen beruhen auf dem 15er-Raster. Die Miniatur unten im Tutorial hat vier linke Regler in zwei Reihen, rechts die vier Regler K1 bis K4 und darunter zwei Reihen mit je sechs Tasten. Umriss und Finger zeigen das Ziel. Die zwölf Markierungen zeigen die Reihenfolge der ausgewählten Illustrationen.

Die aktive Spur hat ein gefülltes Feld. Pilzhut und Fäden verbinden sie mit der Übersicht. Trommel, Welle, Dreiklang, Wolke, Notenpaar, Klaviatur, Harfe und Funken stehen in derselben Reihenfolge für die acht Spuren. Ein leerer Ring bedeutet Aufnahme aus, ein ausgefüllter roter Kreis zeigt Aufnahmebereitschaft oder Aufnahme. Ein Dreieck zeigt Lauf und ein Quadrat Stopp. Im Raster steht ein voller Block für einen Treffer, eine Aussparung für den gehaltenen Schritt. Ein durchgestrichener Lautsprecher bedeutet stumm. Die vier Lichtstufen sind aus, verfügbar, belegt und aktiv. Das aktuelle Ziel trägt zusätzlich eine Umrandung oder eine Spitze.

## Farbrollen

Die vier physischen Regler bleiben in allen Themes gleich. Die Tabelle gibt die RGB-Werte nach der RGB565-Rundung an. Graustufen sind nur eine Prüfoption in der Galerie. Die PNGs im Paket verwenden das gewählte Theme in Farbe. Der Python-Renderer erzeugt Dämmerung.

| Rolle | Dämmerung | Moos | Kalk |
|---|---|---|---|
| Grund | 24, 32, 41 | 16, 36, 33 | 247, 239, 231 |
| Fläche | 33, 44, 57 | 24, 48, 41 | 231, 223, 214 |
| Feld | 49, 60, 74 | 49, 69, 57 | 214, 215, 206 |
| Trennlinie | 74, 85, 107 | 66, 93, 82 | 173, 174, 165 |
| Inaktiv | 132, 146, 165 | 132, 154, 148 | 90, 105, 107 |
| Sekundärtext | 189, 199, 206 | 181, 199, 189 | 57, 73, 74 |
| Haupttext | 255, 251, 239 | 247, 243, 231 | 16, 36, 41 |
| Auswahl | 206, 182, 239 | 198, 207, 165 | 90, 69, 123 |
| Pilzschatten | 148, 134, 181 | 132, 150, 107 | 148, 138, 173 |
| Taste | 16, 20, 24 | 16, 24, 24 | 16, 28, 41 |
| Tastenaufdruck | 255, 251, 247 | 255, 251, 247 | 255, 251, 239 |
| Aufnahme | 239, 130, 123 | 239, 130, 123 | 173, 56, 49 |
| K1 | 148, 215, 255 | 148, 215, 255 | 148, 215, 255 |
| K2 | 115, 243, 165 | 115, 243, 165 | 115, 243, 165 |
| K3 | 255, 211, 41 | 255, 211, 41 | 255, 211, 41 |
| K4 | 255, 109, 41 | 255, 109, 41 | 255, 109, 41 |


## Nachbau

Mit Python und Pillow lokal `python runde2.py` ausführen. Es werden ausschließlich die vierzig Bilder neben der Datei erzeugt. Keine Fonts, Vorlagen oder Netzzugriffe nötig. Grundlage sind die MYCEL-Referenzen 0.6.1 aus tests/geraet/design-vorlagen, Stand 87ca722d. Die Lesbarkeit auf dem realen Display und das Erkennen der Bedienung ohne Anleitung bleiben am Gerät zu testen.
