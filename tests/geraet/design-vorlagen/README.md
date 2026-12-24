# MYCEL · Designreview

**Aktueller Entwurf [Faden · interaktive Galerie](runde2/MYCEL-Faden.html)**

Die HTML-Datei auf GitHub über **Download raw file** herunterladen und lokal in Chrome öffnen. Jede Galerie enthält alle ihre Bilder und funktioniert offline. GitHub zeigt im Dateibrowser den Quelltext. Unter **PNG-Paket** exportiert Faden die 40 Bilder im gewählten Theme zusammen mit dem Zeichencode und den Stilregeln.

Grundlage ist das [Briefing aus PR #41](anweisung.md) mit den [28 Originalansichten](1-ansichten-0.6.1.png) und den [zwölf Tutorialbildern](2-tutorial-0.6.1.png) von MYCEL 0.6.1. Für Runde 2 hat HeiaH die Pilze und Fäden aus Sporen mit dem Raster von Faltwerk gewählt. Die Galerie zeigt eine Designstudie mit festen Beispielzuständen. Sämtliche Tasten in der Galerie wirken nur auf die Anzeige.

## Prüfschwerpunkt für Claude

**Erkennt man beim erneuten Tastendruck sofort, was die Klaviatur jetzt macht?** Bitte in der Galerie unter „Tastenwechsel“ denselben Knopf mehrfach betätigen, zuerst in Farbe, dann in Graustufen. Anschließend an den 240-Pixel-Bildern prüfen, ob Lasche, Doppelmarke und die neue Belegung auch ohne die erklärenden Texte der Galerie ausreichen.

| Griff | Ausgangsansicht | Geänderte Belegung | Beim Prüfen beachten |
| --- | --- | --- | --- |
| HOME | [A02](runde2/A02.png) | [A03](runde2/A03.png) | B1–B8 für Spuren, W1 für Groove und W2 für Harmonie. [A04](runde2/A04.png) zeigt HOME halten im Raster mit B9–B11. |
| SEQ auf der Drumspur | [A05](runde2/A05.png) | [A06](runde2/A06.png) | Elf schwarze Tasten wählen den Klang, 16 weiße setzen Schritte. In A06 ist W1 zusätzlich gehalten und der Transport steht. SEQ selbst stoppt ihn nicht. |
| SEQ auf der Tonspur | [A07](runde2/A07.png) | [A08](runde2/A08.png) | Die zwei Noten im zweiten Beispiel wurden bereits gesetzt. |
| GLO | [A09](runde2/A09.png) | [A10](runde2/A10.png) | B1 wurde in A10 bereits gedrückt. GLO allein schaltet keine Spur stumm. |
| HOME + W2 in Harmony | [A14](runde2/A14.png) | [A15](runde2/A15.png) | Den ganzen Griff wiederholen. HOME allein führt zurück oder verwirft. Vgl. [bk_enter, bk_shortcut und bk_back in der 0.6.1-Quelle](https://github.com/HeiaH/HeiaH-Shroom/blob/e080d8231e6b5c83a3d61f00520e8b2e6e414508/app/baukasten.c). |

Bitte auch die Positionen von HOME und SEL in [A16](runde2/A16.png), [A18](runde2/A18.png), [A20](runde2/A20.png), [A22](runde2/A22.png) und [A27](runde2/A27.png) vergleichen. SAVE dient am Gerät nicht als beliebiger Umschalter. Schon der erste Druck kann speichern. Für die visuelle Prüfung der Slots genügen [A25](runde2/A25.png) und [A26](runde2/A26.png).

![Vergleich der beiden Ebenen für HOME, SEQ und GLO](runde2/MYCEL-Wechsel.png)

## Dateien

| Runde | Galerie und Bilder | Zeichencode und Quellen |
| --- | --- | --- |
| 1 · Stilfindung | [Galerie](MYCEL.html) · [Kiesel](richtung-1.png) · [Sporen](richtung-2.png) · [Faltwerk](richtung-3.png) · [Ideen](ideen.md) | [runde1.py](runde1.py) · [HTML-Vorlage](review.tmpl) · [pack.py](pack.py) |
| 2 · Faden | [Galerie](runde2/MYCEL-Faden.html) · [A01–A28 und T01–T12](runde2/) · [Stilregeln und Farbwerte](runde2/Stilregeln.md) | [runde2.py](runde2/runde2.py) · [HTML-Vorlage](runde2/gallery.in) · [pack.py](runde2/pack.py) · [Vergleichsbild](runde2/poster.py) |

Die PNGs in Runde 2 zeigen Dämmerung. Moos und Kalk nutzen dieselben Pixel mit anderen Farbwerten. Graustufen dienen der Prüfung. Die Texteingabe für die Stilregeln liegt in [regeln.md](runde2/regeln.md). Der Generator fügt die Werte aus den Paletten ein.

## Lokal nachbauen

In einer Arbeitskopie aus dem Repository-Stamm ausführen. Die Befehle erzeugen die Bilder und HTML-Dateien an Ort und Stelle neu. Verwendet wurden Python 3.12 und Pillow 13.0.0.

```sh
cd tests/geraet/design-vorlagen
python3 runde1.py
python3 pack.py
cd runde2
python3 runde2.py
python3 poster.py
python3 pack.py
cd ..
git diff --exit-code -- .
```

Beim Kontrolllauf waren alle neu erzeugten Dateien bytegleich. Andere Pillow- oder zlib-Versionen können die PNGs anders komprimieren. In diesem Fall die dekodierten Pixel vergleichen.

Offline in Chromium geprüft wurden die zwölf Entwürfe und 40 Referenzen aus Runde 1, die 40 Faden-Bilder, die fünf Wechsel und Rückwege, alle drei ZIP-Exporte sowie Bildschirmbreiten von 320 bis 1680 Pixeln. Am FM-1 bleiben Lesbarkeit aus Armlänge, reale Lichtstufen und die Verständlichkeit ohne Erklärung offen. Es wurden keine Firmware- oder Installerdateien geändert.
