# Auftrag an ChatGPT: neues Aussehen für MYCEL

Du bist Grafik- und Interface-Designer mit eigenem Stil. Entwirf das Aussehen von **MYCEL**, einer eigenen Firmware für das kleine Musikgerät FM-1. Du bist in der Gestaltung frei. Fest sind nur die Punkte unter „Was bleiben muss“ und „Technische Grenzen“.

## Worum es geht
MYCEL macht aus dem FM-1 ein Gerät, mit dem man ohne Vorwissen Musik baut: Schlagzeug, Bass, Akkorde, Melodie, Effekte. Auch ein sechsjähriges Kind, das noch nicht lesen kann, soll zurechtkommen. Erwachsene sollen es ebenfalls gern benutzen, also bitte nicht babyhaft. Das Maskottchen ist ein Pilz, der Name kommt vom Myzel.

## Das Gerät
- Bildschirm: quadratisch, 240 x 240 Pixel, klein. Man schaut aus Armlänge darauf.
- Rechts daneben vier farbige Drehregler: K1 hellblau (144,212,255), K2 mint (115,240,162), K3 gelb (255,209,42), K4 orange (255,109,40). Die vier Felder unten im Bild zeigen, was sie gerade tun.
- Knöpfe mit englischer Aufschrift: HOME, SEQ, EDIT, GLO, SAVE, SEL, FX, ARP, PLAY, REC und weitere. Dazu die Drehregler SELECT und PRESETS.
- Unter dem Bildschirm eine Klaviatur mit 16 weißen und 11 schwarzen Tasten. Jede Taste hat ein Licht mit vier Helligkeiten.
- Die Bilder in `2-tutorial-0.6.1.png` zeigen unten eine vereinfachte Zeichnung des Geräts.

## Was die Ansichten tun
- **HOME:** Übersicht der acht Spuren (Schlagzeug, Bass, Akkorde, Fläche, Melodie, Tasten, Zupfen, Effektklang), Tasten spielen Töne.
- **HOME, zweiter Druck oder halten:** Die schwarzen Tasten wählen eine Spur, die weißen öffnen Groove und Harmonie.
- **SEQ:** Raster mit 16 Schritten, Tasten spielen Töne.
- **SEQ, zweiter Druck:** Die 16 weißen Tasten sind jetzt die 16 Schritte und setzen oder löschen sie. Die schwarzen wählen den Trommelklang.
- **GLO:** Mischpult. **Zweiter Druck:** Tasten schalten Spuren stumm.
- **EDIT:** Klang formen.
- **Harmonie:** acht Plätze für Akkorde. **Zweiter Druck auf HOME:** Tasten 1 bis 8 sind Akkorde, 9 bis 16 die Plätze.
- **Groove, FX, ARP:** etwas ausprobieren, dann SEL (behalten) oder HOME (verwerfen).
- **SAVE, zweiter Druck:** drei Speicherplätze.

## Was bisher nicht gefiel
1. **Version 0.6.1** (`1-ansichten-0.6.1.png`): Jede Ansicht hat eine eigene kräftige Hintergrundfarbe. Urteil: Die Farben gefallen nicht, es braucht ein klares, nutzerfreundliches Design. Nachgemessen: Bis zu 94 Prozent des Bildes sind bunt, dieselbe Farbe bedeutet mehreres, die Beschriftungen der Regler sind kaum lesbar.
2. **Entwürfe A und B** (`3-abgelehnt-entwurf-A.png`, `4-abgelehnt-entwurf-B.png`): Beim zweiten Druck kippt das ganze Bild zwischen fast schwarz und hell. Urteil: zu krass. Unsere Vermutung, warum: der harte Wechsel und die starken Kontraste. Mach daraus bitte keine Variante, sondern finde etwas Eigenes.
3. **Vorher** sah der zweite Druck auf HOME oder SEQ fast gleich aus wie der erste, und niemand merkte, dass die Tasten jetzt etwas anderes tun.

Gesucht ist also der Mittelweg: angenehm, freundlich und aus einem Guss, und trotzdem sofort klar, wo man ist.

## Was bleiben muss
- Ohne Lesen bedienbar: Zeichen, Formen und Licht erklären alles. Wörter dürfen nur klein daneben stehen.
- Der zweite Druck auf HOME, SEQ oder GLO fällt sofort auf, auch ohne harten Hell-Dunkel-Wechsel und auch für Menschen, die Farben schlecht unterscheiden. Zum Beispiel durch Aufbau, Form, Tiefe oder Bewegung.
- Man sieht, was die Tasten gerade tun.
- Die vier Reglerfarben gehören nur zu den vier Reglern. Jede andere Farbe hat genau eine Bedeutung.
- Knöpfe werden im Bild wie am Gerät gezeigt: dunkler Knopf mit heller Aufschrift.
- Immer sichtbar: gewählte Spur, wo man ist, Tempo, Takt, läuft oder steht, Aufnahme.
- Ja (SEL) und Nein (HOME) sehen immer gleich aus und stehen immer an derselben Stelle.
- Funktionen und Knopfbelegung bleiben, wie sie sind. Es geht nur um das Aussehen.

## Technische Grenzen
- Genau 240 x 240 Pixel, 16-Bit-Farbe (RGB565), keine Transparenz auf dem Gerät.
- Alles wird vom Programm gezeichnet: Rechtecke, runde Ecken, Ovale, Linien, kleine Pixelzeichen. Einfache Farbverläufe und kleine Pixelbilder mit wenigen Farben gehen. Fotos, Weichzeichner, große Bilder und feine Texturen gehen nicht.
- Schrift: eine schmale Schrift in vier Größen, nur einfache lateinische Zeichen.
- Kleine Bewegungen sind möglich, wenn sich nur ein Teil des Bildes ändert.
- Zeichen mindestens 15 Pixel groß, Text gut lesbar (Kontrast mindestens 4,5 zu 1).

## Was du liefern sollst
**Runde 1, bitte nur diese:** drei wirklich verschiedene Stilrichtungen, jeweils mit einem kurzen Namen. Zeige zu jeder dieselben vier Ansichten: A02 HOME, A03 HOME zweiter Druck, A05 SEQ, A06 SEQ zweiter Druck. Pro Richtung ein Bild mit allen vier Ansichten nebeneinander, dazu zwei Sätze zur Idee. Danach wird eine Richtung gewählt oder es kommt eine Rückmeldung, was nicht passt.

**Runde 2, erst nach der Wahl:** alle Ansichten A01 bis A28 und die Tutorialbilder T01 bis T12 in der gewählten Richtung, jede genau 240 x 240 Pixel als PNG, ohne Kantenverwischung. Dazu eine kurze Stilregel: alle Farben als RGB mit ihrer Bedeutung, Abstände, Eckenradien, die Zeichen, und wie der zweite Druck funktioniert. Am besten zeichnest du die Bilder mit Code (SVG, HTML oder Python) und lieferst ihn mit, dann können wir es genau nachbauen.

Kontrolliere vor dem Abgeben selbst: Würde ein Kind ohne Lesen verstehen, was die Tasten gerade tun? Merkt man den zweiten Druck sofort? Wirkt es angenehm und nicht grell?

## So lieferst du jetzt ab
Nur Runde 1. Arbeite nur in diesem Ordner, ohne Netz. Schreibe ein Python-Programm `runde1.py` (nur Pillow und Standardbibliothek, Zeichen und Schrift selbst als Pixel gezeichnet, keine Schriftdateien vom Rechner, keine Vorlagenbilder einkleben). Es erzeugt für jede Richtung 1 bis 3 die vier Ansichten als `r<Nr>-A02.png`, `r<Nr>-A03.png`, `r<Nr>-A05.png`, `r<Nr>-A06.png`, jede genau 240 x 240 Pixel ohne Kantenglättung, und ein Blatt `richtung-<Nr>.png` mit allen vier nebeneinander, dreifach vergrößert ohne Weichzeichnen. Schreibe `ideen.md`: Name und zwei Sätze je Richtung, auf Deutsch. Sieh dir deine Bilder an und verbessere sie, bevor du fertig bist.

## Anhänge
- `1-ansichten-0.6.1.png`: alle Ansichten, echte Bildschirmbilder
- `2-tutorial-0.6.1.png`: Auswahl aus dem Tutorial
- `A02-home.png`, `A03-home-zweiter-druck.png`, `A05-seq-schlagzeug.png`, `A06-seq-zweiter-druck.png`: die vier Ansichten im Original
- `3-abgelehnt-entwurf-A.png` und `4-abgelehnt-entwurf-B.png`: abgelehnt, nur zum Vergleich
