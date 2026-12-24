# Auftrag: „Lochstreifen“ als dunkle Version (MYCEL, Runde 1b)

Du hast für MYCEL, eine Firmware für das kleine Musikgerät FM-1 (Bildschirm 240 x 240, vier farbige Drehregler, Klaviatur mit 16 weißen und 11 schwarzen Tasten), drei Stilrichtungen gezeichnet. Gewählt ist Richtung 3, **Lochstreifen** (`richtung-3.png`, Programm `runde1.py`). Urteil: „Lochstreifen ist gut, aber mach mal als dark version.“

Zeichne dieselben vier Ansichten in dunkel: A02 HOME, A03 HOME zweiter Druck, A05 SEQ (Musik läuft), A06 SEQ zweiter Druck. Die Idee mit den gestanzten Streifen, Reitern und Lochrändern bleibt erkennbar. Bitte nicht einfach die Farben umkehren: Entscheide neu, was Fläche, Streifen, Loch und Licht ist, damit es dunkel angenehm, warm und aus einem Guss wirkt. Auch ein sechsjähriges Kind, das nicht liest, soll es verstehen, und Erwachsene sollen es gern benutzen.

## Das muss anders werden
1. **Kein harter Wechsel beim zweiten Druck.** Auch der zweite Druck bleibt dunkel. Keine große helle Fläche, auch nicht die weißen Tasten: Sie dürfen heller sein als die schwarzen, aber nicht grell. `abgelehnt-A.png` war „zu krass“, weil das Bild von fast schwarz nach hell kippte. Der zweite Druck muss trotzdem sofort auffallen, durch Aufbau und Form.
2. **Zeichen auf den schwarzen Tasten sind zu eng.** Alle auf gleicher Höhe, nicht versetzt, jedes mindestens 15 px groß, mit Luft zum Nachbarn.
   - HOME zweimal: nur die ersten 11 weißen Tasten zeichnen, je etwa 22 px breit. Die acht Spurtasten (schwarze Tasten 1 bis 8) passen dann alle.
   - SEQ zweimal: alle 11 schwarzen Tasten werden gebraucht. Fächere sie auf je etwa 19 px auf, in gleicher Reihenfolge und in den Gruppen 3-2-3-2-1. Darunter bleiben alle 16 weißen Tasten als 16 Schritte in vier Vierergruppen.
3. HOME zweimal: Die zwei Zeichen auf den weißen Tasten (Groove, Harmonie) sind links abgeschnitten und von der Hand verdeckt. Mindestens 4 px Rand, die Hand liegt nie über einem Zeichen.
4. HOME zweimal: Die vier Regler tun hier nichts. Lass die Reglerreihe weg und gib den Platz der Klaviatur und den Knöpfen SEL, ARP, FX.
5. SEQ: Die Zeichen vor den Rasterzeilen berühren sich, und die beiden Becken sehen gleich aus. Höchstens 13 px hoch, 3 px Abstand, geschlossenes und offenes Becken klar verschieden.
6. Reglerfelder unten: keine großen bunten Flächen. Nur das Zeichen oder eine schmale Kante trägt die Reglerfarbe.
7. „Gewählt“ hat eine eigene Farbe, die man nicht mit Aufnahme-Rot oder Nein-Rot verwechselt, auch nicht mit den vier Reglerfarben oder den Akkordfarben.

## Das bleibt fest
- Genau 240 x 240 Pixel, RGB565-Farben, keine Transparenz, keine Kantenglättung, kein Weichzeichner. Alles aus Rechtecken, runden Ecken, Ovalen, Linien und kleinen Pixelzeichen.
- Text und wichtige Zeichen mit Kontrast mindestens 4,5 zu 1.
- Reglerfarben: K1 (144,212,255), K2 (115,240,162), K3 (255,209,42), K4 (255,109,40), nur für die Regler. Jede andere Farbe hat genau eine Bedeutung.
- Knöpfe wie am Gerät: dunkler Knopf mit heller Aufschrift, im Dunkeln durch einen hellen Rand abgesetzt.
- Immer sichtbar: gewählte Spur, wo man ist, Tempo, Takt, läuft oder steht, Aufnahme.
- Der Inhalt der Ansichten bleibt wie in Runde 1 (Spuren, gesetzte Schritte, Werte).

## So lieferst du ab
Arbeite nur in diesem Ordner, ohne Netz. Schreibe `runde1b.py` (nur Pillow und Standardbibliothek). Gehe von einer Kopie von `runde1.py` aus und entferne, was nur zu den Richtungen 1 und 2 gehört. Keine Bilder einkleben. Es erzeugt `d-A02.png`, `d-A03.png`, `d-A05.png`, `d-A06.png` in genau 240 x 240 und `dunkel.png` mit allen vier nebeneinander, dreifach vergrößert ohne Weichzeichnen.

Schreibe `farben.md` auf Deutsch: alle Farben als RGB mit ihrer einen Bedeutung, dazu schon die Farben für Aufnahme, Nein, Ja und sieben Akkordstufen, die zu diesem Dunkel passen und sich klar von „gewählt“ unterscheiden. Dazu zwei Sätze, wie der zweite Druck funktioniert.

Sieh dir deine Bilder in Originalgröße und vergrößert an und verbessere sie, bevor du fertig bist. Prüfe dabei jeden der sieben Punkte oben einzeln.
