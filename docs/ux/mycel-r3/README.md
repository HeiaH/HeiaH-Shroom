# MYCEL · Zeichen und Ansichten für Runde 3

[Galerie als HTML](MYCEL-Runde-3.html) · [28 Bilder](MYCEL-28.png) · [60 Zeichen](Zeichen.png) · [Wechsel](Wechsel.png) · [Gemeinsame UX-Prüfung](../MYCEL-UX-RUNDE-3.md)

**Öffnen** · Auf GitHub bei [MYCEL-Runde-3.html](MYCEL-Runde-3.html) die Originaldatei über „Download raw file“ herunterladen und in Chrome öffnen. Die eine HTML-Datei enthält den Zeichencode und alle Ansichten. Die Galerie funktioniert offline, ohne Anmeldung, Ton, Gerätekontakt oder Zugriff auf Projekte.

Die Bilder zeigen eine mögliche Umsetzung der [Griffregeln aus PR 44](../MYCEL-GRIFFREGELN.md), insbesondere Abschnitt 6. Die Entscheidungen E1 bis E5 sind offen. Bei der visuellen Prüfung hilft die Ansicht **240 px**. In **Graustufen** lässt sich kontrollieren, welche Zustände auch ohne Farbe erkennbar sind. Der PNG-Export übernimmt die Originalfarben des gewählten Themes.

## Beim zweiten Druck

Die Galerie startet im Mixer. Benutze die Knöpfe unter „Im Bild ausprobieren“. Die Bilder unter „Wechsel“ zeigen die Zustände auch nebeneinander. Die Sprungknöpfe und die Bildauswahl laden jeweils ein eigenes Beispiel.

| Einstieg | Griff | Worauf es ankommt |
| --- | --- | --- |
| A09 · GLO | GLO → B1 → B1 → GLO | Fader werden Lautsprecher. Erst B1 schaltet stumm. Auch stumm behält die gewählte Spur ihr Dreieck und ihre helle Spalte. Mit ALGO und K4 eine andere Spur prüfen. |
| A05 · SEQ | SEQ → B2 → W1 | Das zweite SEQ lässt alle Schläge stehen. B2 wählt die Snare. Erst W1 ändert den ersten Schlag. |
| A07 · SEQ | SEQ → SEQ | Gleiche Töne, Abspielposition und Regler. Die weißen Tasten werden zu Schritten und wieder zu Spieltasten. |
| A14 · Harmony | HOME + W2 → Stufe halten | Die zweite Ebene zeigt links die Stufen und rechts die Plätze. Der Inhalt oben bleibt sichtbar. |
| A18 · Groove | K1 bewegen → GLO → SEL | Der Versuch bleibt nach GLO offen. HOME verwirft ihn, SEL übernimmt ihn im Beispiel. |
| A06 · Raster | SEL → SEL → SEL → SELECT › → SEL | Kopieren, dann über dieselbe Werkzeugleiste zur Vorschau für Einfügen. Auch nach HOME bleibt die zuvor bearbeitete Reihe sichtbar. |
| A25 · SAVE | SAVE → SEL | Der Einstieg zeigt den Zustand nach dem ersten SAVE. Ein weiteres SAVE ist gesperrt. Erst SEL zeigt die gefüllte Ablage. W2 zeigt die Auswahl für einen anderen Platz. |
| Song · Zusatzbilder | HOME + W4 zweimal | Im ersten Bild bleibt die Klaviatur frei. Der zweite Aufruf zeigt Teile, Plätze und Spuren. Der dritte gibt die Tasten wieder frei. |

**SAVE ist ein Versuch.** Die leere Ablage mit dem offenen Quadrat und „NOT SAVED“ bleibt stehen, bis die Person sich entscheidet. Nach SEL liegt der Block in der Ablage. Im echten Gerät darf das erst nach erfolgreichem Schreiben passieren. Bei einem Fehler müssen die ungesicherten Änderungen erhalten bleiben. Im Versuch endet W2 vor dem Öffnen oder Überschreiben eines fremden Songs. Für M5 zuerst beobachten, ob jemand nach einem einzigen SAVE ausschalten würde. Dann fragen, woran die Person erkennt, ob der Song gesichert ist.

### GLO mit Tastenlicht

Von links nach rechts zeigen die fünf Bilder den Mixer, GLO erneut, B1 stumm, B1 wieder hörbar und GLO zurück zum Mixer. Darunter liegt jeweils die Klaviatur außerhalb des Displays. Die Helligkeit ist schematisch, zwischen zwei Schlägen. Die Instrumententasten auf T1 sind dann schwach. In Mute ist B1 hell, weil ausgewählt, B2 bis B8 sind mittel und alle unbenutzten Tasten aus. Das Stummschalten ändert nur den Lautsprecher und die Rückmeldung im Display. Die Auswahl gewinnt beim Licht. Bei einer anderen, stummen Spur wäre deren Taste schwach.

![GLO in fünf Schritten mit Tastenlichtern](GLO.png)

![Vier Vergleiche mit GLO, SEQ, Harmony, SAVE und Song](Wechsel.png)

## Zeichen und Daten

Die 28 Grundbilder sind 240 × 240 Pixel groß. Die Spuren stehen in drei Gruppen mit den Mitten 21, 43, 65 / 109, 130 / 174, 196, 218. Der Doppelpfeil kennzeichnet eine geänderte Tastenbelegung. Die Wolke steht für Pad. Die Reglerwerte ändern in den Beispielen Kurve, Fader oder Symbol. Die Themes Nacht, Moos und Kalk verwenden RGB565-Farben.

![Zeichen in Originalgröße und vergrößert, mit Kennung aus dem Code](Zeichen.png)

[zeichen.js](zeichen.js) zeichnet alle Ansichten und Zeichen. Die acht Rhythmusbeispiele verwenden die Schlagmasken bis MORE 2 aus [baukasten_groove.c](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten_groove.c). Die acht Zeichen für Songteile basieren auf den 13 × 13 Matrizen aus [baukasten_song_view.c](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten_song_view.c). Die Pixelschrift stammt aus [Faden](https://github.com/HeiaH/HeiaH-Shroom/tree/c2f32346a0724dcbf170b93096abd5878f4a257f/tests/geraet/design-vorlagen/runde2). Der Export [zeichen-15.json](zeichen-15.json) enthält die 60 Masken mit 15 Zeilen pro Zeichen, Bit 0 links. [studio.js](studio.js) beschreibt die anklickbaren Beispiele, [layout.in](layout.in) die Galerie.

## Nachprüfen

Mit Node.js ab 20 im Verzeichnis dieser Datei ausführen. Der letzte Lauf steht in [pruefung.txt](pruefung.txt).

```sh
node export.cjs
node test.cjs
node browser-test.cjs
```

Die ersten beiden Befehle benötigen nur Node. Der Browserlauf verwendet Playwright und Chromium. Bei Bedarf den Pfad zur ausführbaren Datei über die Umgebungsvariable CHROMIUM setzen.

Die Prüfungen vergleichen unter anderem Rasterausschnitte vor und nach SEQ, Spurmitten und die Markierung einer stummen Spur, alle 60 Masken und die Beschriftungen. Der gemessene Kontrast eines leeren Schritts in A06 beträgt 6,48 zu 1 in Nacht, 7,03 zu 1 in Moos und 5,41 zu 1 in Kalk. Das sind Messpunkte im gerenderten Bild. Tageslicht, die Helligkeitsstufen am Gerät und das Verständnis der Zeichen sind offen.

Der Browserlauf prüft die Beispielwege und den Offline-Export. Die Ansicht simuliert ausgewählte Griffe. Sie bildet weder sämtliche Tastenkombinationen noch die LED-Steuerung, das Timing, den Sound oder das Dateisystem des FM-1 ab. Die vollständigen P1–P7 und M1–M5 gehören in Claudes Simulator und in den anschließenden Praxistest. Die Firmware bleibt unverändert.

## Alle 28 Grundbilder

![Alle 28 Grundbilder im Theme Nacht, von links oben nach rechts unten](MYCEL-28.png)

