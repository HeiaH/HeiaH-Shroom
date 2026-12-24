# Auftrag: MYCEL Runde 2, „Lochstreifen Blaugrau“, alle Ansichten

Du hast für MYCEL, eine Firmware für das kleine Musikgerät FM-1 (Bildschirm 240 x 240, vier farbige Drehregler, Klaviatur mit 16 weißen und 11 schwarzen Tasten), den Stil „Lochstreifen im Dunkeln“ gezeichnet (`runde1b.py`). Der Aufbau ist angenommen. Der braune Grund ist abgelehnt, freigegeben ist **Blaugrau**: So sieht es aus in `stil/t2-A02.png`, `t2-A03.png`, `t2-A05.png`, `t2-A06.png`. Kein Rot- oder Braunstich im Grund.

Zeichne darin jetzt alle Ansichten. Inhalt und Aufbau der Funktionen stehen in `1-ansichten-0.6.1.png` (A01 bis A28) und `2-tutorial-0.6.1.png` (T01 bis T12), einzeln in Originalgröße in `original/`. Die alten Farben dort sind abgelehnt, übernimm nur, was gezeigt wird.

## Grundfarben (RGB565-fertig umrechnen)
Loch (6,10,16) · Grund (14,20,30) · Bedienfeld (24,34,48) · Papier (36,50,66) · verstärktes Papier (50,67,86) · weiße Taste (68,88,110) · Lichtkante (104,128,152) · inaktiv (134,156,178) · Orientierungslinie (176,196,214) · Schrift und Zeichen (255,243,214) · gewählt, Flieder (214,166,255) · Schatten der Auswahl (54,42,82) · inaktives Loch in der Auswahl (181,134,222).
Regler, nur für die Regler: K1 (144,212,255), K2 (115,240,162), K3 (255,209,42), K4 (255,109,40).
Aufnahme-Rot, Nein, Ja und sieben Akkordfarben legst du fest: Aufnahme-Rot deutlich weiter weg von K4 als (255,69,90). Nein ist immer ein Kreuz, Ja immer ein Haken, beide immer zusammen mit ihrem Knopf und immer an derselben Stelle (A14 nein, aber A16, A18, A20, A22, A27). Kein Akkord darf wie Flieder oder ein Regler aussehen.

## Was besser werden muss
1. HOME-Streifen haben vier klar verschiedene Zustände: leer, gesetzte Schritte, laufender Schritt, Spur stumm. **Leere Spuren sehen leer aus.** In A02 sind nur die Schlagzeugschritte 1, 5, 9, 13 gesetzt, alles andere ist leer.
2. Die Becken sahen aus wie Männchen. Zeichne geschlossenes und offenes Becken so, dass man Becken erkennt (zwei Teller zu, zwei Teller auf).
3. Benachbarte Grundtöne unterscheiden sich kaum. Das ist gut für Tiefe, aber nichts Wichtiges darf davon abhängen: Reiterspitzen, Tastenkanten und „Taste geht / geht nicht“ bekommen eine helle Kante oder mindestens 1,5 zu 1.
4. Harmonie hat ein anderes Zeichen als die Akkordspur. Jede Bedeutung hat genau ein Zeichen, überall dasselbe.
5. Die kleine Klaviatur zeigt: Tasten, die zur Tonleiter passen, den Grundton heller, gedrückte Tasten.
6. Die Hand kommt nur im Tutorial vor (T01 bis T12), nicht in A01 bis A28. Sie verdeckt nie ein Zeichen.
7. Zweiter Druck (A03, A04, A06, A08, A10, A15, A25): Bild bleibt gleich dunkel, doppelte Kontur um den Knopf, Pfeile, große Klaviatur mit Reitern. In A03 nur die ersten 11 weißen Tasten, in A04 alle 16 weißen und 11 schwarzen, weil dort alle etwas tun.
8. Wo die vier Regler nichts tun, fällt ihre Reihe weg.

## Damit es sich einbauen lässt
- Genau 240 x 240, RGB565, keine Transparenz, keine Kantenglättung. Nur Rechtecke, runde Ecken, Ovale, Linien, Vielecke und Zeichen.
- **Alle Zeichen als Pixeltabellen** in einer einzigen Tabelle `ZEICHEN = {name: [zeilen]}`, höchstens 15 x 15 (große Bilder wie Pilz, Hand, Hase bis 32 x 32), eine je Bedeutung. Keine Zeichen, die in einer Ansicht extra gezeichnet werden.
- Die Schrift als vollständige Pixeltabelle: A bis Z, a bis z, 0 bis 9, `# + - / . %` und Leerzeichen.
- Alle Farben in einer einzigen Tabelle `FARBEN = {rolle: rgb}`, Maße (Abstände, Radien, Höhen) in `MASSE`.
- Nichts, was ein volles Bild als Vorlage bräuchte. Bewegung nur um ganze Pixel.
- Wiederkehrende Bausteine als eigene Funktionen: Kopfzeile, Knopf, Streifen, Raster, kleine Klaviatur, große Klaviatur, Reglerfeld, Ja/Nein-Zeile.

## Tutorial
T01 bis T12 zeigen oben, was zu tun ist, und unten vereinfacht das Gerät. Zeichne sie im selben Stil: Wer nicht lesen kann, muss sehen, was er als Nächstes drücken, halten oder drehen soll. Das Nächste blinkt (im Bild: am hellsten, mit Hand). Bei Reglern zeigt ein Balken beide Enden, die man erreichen muss, und hakt erreichte ab.

## Teile und Abgabe
Arbeite nur in diesem Ordner, ohne Netz, nur Pillow und Standardbibliothek. Gehe von `runde1b.py` aus, Programm `runde2.py`.
- **Teil 1:** A01 bis A13 und A28.
- **Teil 2:** A14 bis A27 und T01 bis T12, im selben Programm.

Das Programm erzeugt je Ansicht `v-A01.png` usw. in genau 240 x 240 und je Teil ein Blatt `teil1.png` / `teil2.png` mit allen Ansichten, zweifach vergrößert ohne Weichzeichnen, vier nebeneinander, mit Nummer darunter. Schreibe `stil.md` auf Deutsch: Farben mit ihrer einen Bedeutung, Abstände, Radien, Zeichenliste mit Bedeutung, wie der zweite Druck und die vier Streifenzustände funktionieren.

Sieh dir jedes Bild in Originalgröße an und verbessere es, bevor du fertig bist. Prüfe: nichts abgeschnitten, nichts überlappt, jeder Text mit Kontrast mindestens 4,5 zu 1, und ein Kind versteht ohne Lesen, was die Tasten gerade tun.
