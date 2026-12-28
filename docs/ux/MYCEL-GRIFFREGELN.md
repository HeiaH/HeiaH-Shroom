# MYCEL · Griffregeln für Runde 3

Stand 28.12.2026, Vorschlag von Claude. Grundlage sind HeiaHs UX-Prüfung vom selben Tag, der Code von MYCEL 0.11.0 (`bf6464e`) und ChatGPTs Entwurf „Faden“ (`codex/mycel-design-faden`, `c2f3234`). Die Firmware bleibt unverändert.

Die Prüfung der einzelnen Griffe und die offenen Entscheidungen der Runde stehen in der gemeinsamen Arbeitsdatei [MYCEL-UX-RUNDE-3.md](MYCEL-UX-RUNDE-3.md). Hier steht nur der Vorschlag, der daraus folgt.

Dieses Dokument legt fest, **was ein Griff bedeutet**. Wie es aussieht, entwirft ChatGPT. Entscheiden kann beides nur HeiaH, Abschnitt 8 nennt die offenen Punkte.

## 1 · Sechs Regeln

1. **Die Tasten spielen.** Tun sie etwas anderes, füllen sie groß das Bild und jede zeigt, was sie tut.
2. **Derselbe Knopf noch einmal wechselt nur, was die Tasten tun.** Er schließt nichts, speichert nichts und verwirft nichts.
3. **HOME geht einen Schritt zurück.** Auf der Übersicht, wo es kein Zurück gibt, zeigt HOME alle Wege.
4. **SEL heißt Ja.** Ist nichts gefragt, zeigt SEL, was man hier tun kann.
5. **Ausprobiertes geht nur verloren, wenn man HOME drückt.**
6. **HOME halten ist nur eine Abkürzung.** Alles dahinter ist auch einzeln, sichtbar und ohne Halten erreichbar.

Vieles davon gilt heute schon. Abschnitt 2 zeigt, wo nicht.

## 2 · Was heute dagegen verstößt

F1 bis F6 sind im Simulator (Host, Standard) nachgestellt: [griffe-probe.xy](mycel-griffe/griffe-probe.xy). F7 bis F9 stehen im Code.

![Belege aus dem Simulator](mycel-griffe/griffe-belege.png)

| | Befund in 0.11.0 | Verletzt |
|---|---|---|
| **F1** | Wer etwas ausprobiert und dann SEQ, EDIT, GLO, einen anderen Baustein oder eine andere Spur drückt, verliert es ohne Hinweis. Das Bild zeigt dabei nur HOME ✗ und SEL ✓. Auch ein ganzer umgestellter Song geht so verloren. SAVE und (außer in Harmony) REC warnen dagegen. | 5 |
| **F2** | Der erste Druck auf SAVE speichert sofort. Die Plätze kommen erst beim zweiten. | 2 |
| **F3** | Kopieren, Einfügen und Verdoppeln gehen nur mit gehaltenem HOME. Tippt man HOME im Raster, landet man auf der Übersicht, und von der Karte dort kommt nur „erst SEQ“. Auch „HOME und Regler = zurück auf Anfang“ steht nirgends. | 6 |
| **F4** | Derselbe Knopf noch einmal hat vier Bedeutungen: Tasten wechseln (SEQ, GLO, Harmony), schließen (FX, ARP, ENV, LFO, Groove, Melody, Song, Live), Plätze zeigen (SAVE), nichts (EDIT). In Song sind die Tasten schon beim ersten Öffnen umgeschaltet. | 1, 2 |
| **F5** | HOME, HOME, SEL zeigt die Bilder von Groove und Harmony. SEL **blendet sie aus**, statt sie zu öffnen. Das SEL-Menü der Übersicht führt auf dieselbe Liste, die übrigen Felder sind fast nur Knöpfe, die es am Gerät schon gibt. | 4 |
| **F6** | Ein langsamer Druck auf HOME tut nichts. Unter 180 ms geht es zurück, darüber gilt er als Halten, und beim Loslassen verschwindet die Karte wieder. Im Tutorial zählt auch der lange Druck, im freien Spiel nicht. Ein Kind lernt dort also einen Griff, der danach oft ins Leere geht. | 3 |
| **F7** | ALGO wechselt überall die Spur, nur bei einer Vorschau in Harmony die Akkordfolge. | – |
| **F8** | Swing liegt auf der Übersicht und in Groove auf K3 (gelb), im Raster auf K4 (orange). Raum liegt im Klang auf K4, im Mixer auf K2. Die feste Reglerfarbe hilft so nicht. | – |
| **F9** | EDIT halten und PRESETS drehen blättert in einer anderen Klangliste. Das steht in keinem Bild. | 6 |

## 3 · Jeder Griff, heute und neu

„=“ heißt: bleibt.

### Einmal drücken

| Knopf | Heute | Neu |
|---|---|---|
| HOME | kurz: zurück; auf der Übersicht die Karte. Über 180 ms: nichts | kurz: =. Länger: Die Karte bleibt nach dem Loslassen auf dieser Seite offen, bis zur nächsten Taste. HOME schließt sie |
| SEL | Ja; sonst Menü | Ja; sonst die Werkzeuge dieser Seite (Abschnitt 4) |
| SEQ, EDIT, GLO | Raster, Klang, Mixer | =, bei offener Vorschau siehe unten |
| FX, ARP, ENV, LFO | Baustein öffnen | =, bei offener Vorschau siehe unten |
| PLAY, REC | Start und Stopp, Aufnahme | = |
| SAVE | speichert sofort | zeigt die Plätze, der offene ist gewählt, SEL pulsiert, noch nichts ist gespeichert |
| OCT−, OCT+ | Oktave; Takt in den Schritten; Umkehrung in Harmony | =, das Bild zeigt beide Pfeile mit dem, was sie gerade bewegen |

### Derselbe Knopf noch einmal

| Knopf | Heute | Neu |
|---|---|---|
| SEQ | Tasten sind Schritte | = |
| GLO | Tasten schalten stumm | = |
| HOME + Harmony | Tasten sind Akkorde | = |
| HOME + Song | schließt | Tasten sind Teile und Instrumente. Beim ersten Öffnen spielen sie noch |
| SAVE | zeigt die Plätze | gesperrt (zwei Blitze). Gespeichert wird mit SEL, wie jedes Ja: SAVE, SEL ist das schnelle Speichern. Ein anderer Platz fragt weiter: öffnen oder hierhin speichern |
| FX, ARP, ENV, LFO, HOME + Groove, Melody, Live | schließt und verwirft | keine zweite Belegung, also gesperrt (zwei Blitze). Hinaus geht es mit HOME |
| EDIT | nichts | gesperrt (zwei Blitze) |

### HOME halten und dazu …

| | Bedeutung | Weg ohne Halten heute | Neu |
|---|---|---|---|
| schwarze 1–8 | Spur | Karte, SELECT, ALGO | = |
| weiße 1–5 | Groove, Harmony, Melody, Song, Live | Karte | dazu SEL auf der Übersicht |
| REC, PLAY | zurücknehmen, wiederholen | Karte, aber man verlässt dafür die Seite | Karte auf jeder Seite, dazu SEL |
| schwarze 9–11 | Kopieren, Einfügen, Verdoppeln | **keiner** | Karte im Raster, dazu SEL im Raster |
| K1–K4 | Regler auf Anfang | Karte, dort nicht gezeigt | die vier Regler stehen mit auf der Karte |
| SEL | Bausteine ausblenden | Karte | entfällt, die Liste zieht in die Werkstatt |
| SEQ, EDIT, GLO, FX, ARP, ENV, LFO | wie ohne HOME | der Knopf selbst | =, steht nicht mehr auf der Karte |

### Etwas anderes halten

| Griff | Neu |
|---|---|
| Schritt halten und K1–K4 | = |
| Akkord oder Teil halten und dazu einen Platz | = |
| EDIT halten und PRESETS | entfällt als Griff, die zweite Klangliste kommt unter SEL auf der Klangseite |

### Drehen

| Regler | Neu |
|---|---|
| ALGO | immer die Spur |
| PRESETS | immer der Klang |
| SELECT | immer: im Bild wählen |
| K1–K4 | gleiche Sache, gleicher Regler: Swing überall K3, Länge überall K2, Pegel überall K4. Im Raster tauschen Speed und Swing. Raum überall K3: im Mixer tauscht er mit Echo, im Klang mit Shape |

### Vorschau offen und man drückt etwas anderes

Der Druck wird nicht ausgeführt. Das Bild bleibt, HOME ✗ und SEL ✓ pulsieren, der gedrückte Knopf blitzt zweimal. PLAY, OCT, Spielen und die Regler gehen weiter. In Live gilt das nicht: Wer Live verlässt, lässt die Spannung los, gespeichert war dort nie etwas.

Mit der offen bleibenden Karte braucht kein einziges Kürzel mehr zwei Finger zugleich: HOME drücken, loslassen, Taste. Eine neue Zeitgrenze kommt nicht dazu.

## 4 · SEL zeigt die Werkzeuge der Seite

Damit bekommt jede Abkürzung einen Weg, den man sehen kann. Es ist die vorhandene Liste: SELECT wählt, SEL nimmt, HOME schließt. Höchstens sechs Bilder, das nützlichste zuerst. Unter jedem Bild steht klein seine Abkürzung. So lernt man sie nebenbei.

| Seite | Bilder |
|---|---|
| Übersicht | Groove, Harmony, Melody, Song, Live, Zurücknehmen |
| Raster | Kopieren, Einfügen, Verdoppeln, Leeren, Zurücknehmen |
| Klang | andere Klangliste, Klang auf Anfang, Zurücknehmen |
| Mixer | alle wieder laut, Zurücknehmen |
| Harmony | Bass geht mit, eng oder weit, Entfernen, Zurücknehmen |
| Groove, FX, ARP, ENV, LFO, Melody, Song | Zurücknehmen |

„Klang auf Anfang“ und „alle wieder laut“ sind neu. „Zurücknehmen“ wird zu „Wiederholen“, wenn gerade etwas zurückgenommen wurde. Es bleibt bei einem Schritt, mehr kann die Firmware heute nicht.

## 5 · Licht

### Was das Gerät kann

Jede Taste und jeder Knopf hat ein Licht in **vier Stufen**: aus, schwach, mittel (rund 12 % von hell), hell. Eine Farbe je Licht, nur PLAY hat ein zweites, grünes. Für die Regler kennt die Firmware kein Licht: Sie lassen sich nur im Bild und durch ihre aufgedruckte Farbe zeigen. Ob man schwach und mittel bei Tageslicht unterscheidet, muss am Gerät geprüft werden.

### Die Bedeutungen

HeiaHs Tabelle vom 28.12. gilt. Sie passt zur Entscheidung vom 18.12. und ergänzt sie um die beiden Blitze.

| Licht | Bedeutung | Vorschlag für die Zeit |
|---|---|---|
| aus | hier ohne Funktion | – |
| schwach | verfügbar, leer oder stumm | – |
| mittel | belegt, enthält Musik | – |
| hell | gewählt | – |
| langsam pulsierend | das hilft als Nächstes | alle 2 s, wie heute |
| im Takt pulsierend | vorgemerkt, kommt auf der Eins | Viertel |
| ein kurzer Blitz | hat geklappt | 120 ms |
| zwei kurze Blitze | gerade gesperrt | 2 × 80 ms |

Passt mehreres zugleich, gewinnt das Oberste: gesperrt, geklappt, Nächstes, vorgemerkt, gewählt, belegt, verfügbar. Ein Licht pulsiert langsam, nie mehrere, außer Ja und Nein zusammen.

Zwei Ausnahmen, beide nur bei laufender Musik: PLAY geht im Takt mit, und der Abspielpunkt läuft hell über die Schritte.

### Jede Taste in jedem Zustand

| Tasten sind … | aus | schwach | mittel | hell |
|---|---|---|---|---|
| Instrument | – | passt zur Tonart; Trommelklang | Ton des Akkords oder Grundton | gedrückt oder klingt |
| Spuren (HOME) | – | leer oder stumm | hat Musik | gewählt |
| Bausteine (HOME) | nicht da | verfügbar | benutzt | offen |
| Kopieren … (HOME) | nicht möglich | möglich | – | – |
| Schritte | hinter dem Ende | leer | gesetzt | gehalten; Abspielpunkt |
| Trommelklänge | – | leer | hat Schläge | gewählt |
| Stumm (GLO) | – | stumm oder leer | zu hören | gewählt |
| Akkorde, Teile | – | zur Wahl | – | gehalten oder klingt |
| Ihre Plätze | nicht erreichbar | nächster freier | belegt | aktueller |
| Projektplätze | – | leer | belegt | gewählt |

**Das ändert sich gegenüber 0.11.0:** In der Stumm-Ansicht leuchten heute alle hörbaren Spuren hell, die gewählte fällt nicht auf. Ist sie stumm, fehlt ihre Markierung auch im Bild. B9 und B11 glimmen auf der HOME-Karte auch dort, wo sie abgewiesen werden. Trommelklänge mit Schlägen sind heute so schwach wie leere. Ja und Nein blinken heute schnell statt langsam. Den Doppelblitz gibt es noch nicht, stattdessen blinkt heute der Knopf, der weiterhilft. Das bleibt, nach dem Doppelblitz.

## 6 · Zeichen und Ordnung

1. **Die Spuren stehen immer in Gruppen 3 | 2 | 3**, senkrecht über ihren schwarzen Tasten. Ihre Mitten liegen auf dem 240er-Bild bei x = 21, 43, 65, 109, 130, 174, 196, 218. In 0.11.0 halten sich HOME-Karte und Stumm-Ansicht daran. Die Übersicht (zwei Spalten) und der Mixer (gleichmäßig verteilt) nicht, in Faden auch die Stumm-Ansicht nicht. Der Preis: Eine Spur ist höchstens 20 Pixel breit, im Mixer sind es heute 28.
2. **GLO zweimal ändert nur den Inhalt der Spalte**, nicht ihren Platz: Fader wird Lautsprecher.
3. **Ein Zeichen, eine Bedeutung.** Der Doppelpfeil heißt nur „Tasten umgeschaltet“, ✓ und ✗ nur Ja und Nein.
4. **Ein Zeichen zeigt den Wert**, wo es einen gibt: Es ändert sich beim Drehen.
5. **Wörter sind Beiwerk, aber richtig.** Etablierte Begriffe, wo sie zum Parameter passen:

| Heute | Neu | Wo |
|---|---|---|
| Much | Mix | FX K2, ist der Mischanteil |
| Again | Feedback | FX Echo K4 |
| Tail | Decay | FX Raum K4 |
| High | Octaves | ARP K3, ist der Umfang, nicht die Lage |
| Long | Gate | ARP K4 |

6. **Kontrast:** mindestens 3:1 für alles, was man erkennen muss. HeiaHs Werte für Faden stimmen (nachgerechnet: 1,47 / 1,57 / 1,28). In 0.11.0 hat der Rand eines leeren Schritts 3,2:1 auf dunklen und 2,5:1 auf hellen Vierteln, die leeren Schritte der Übersicht nur 1,8:1. Auch dort ist also nachzubessern.
7. **Ein Bild zeigt nur, was der Griff bewirkt.** In Faden brechen A06, A08 und A10 diese Regel, das Tutorial am Gerät nicht: Dort läuft die echte Firmware. Im Simulator geprüft: SEQ und GLO zum zweiten Mal ändern weder Wiedergabe noch Stummschaltung.
8. **Bewegung erklärt, ist aber nie nötig.** Das Endbild muss allein verständlich sein.

Noch zu zeichnen sind die Bilder für Pads (die Wolke), die Rhythmen und die Werkzeuge aus Abschnitt 4. Das ist Schritt 2 der Designrunde.

## 7 · Woran wir merken, dass es stimmt

**Vom Rechner prüfbar**

- P1 · Bei offener Vorschau jeden Knopf und jedes HOME-Kürzel drücken: Außer nach HOME ist sie danach noch da.
- P2 · Jeden Knopf zweimal drücken: Kein Projektwert ändert sich, außer nach REC und Ja.
- P3 · Von jeder Stelle führt HOME nach höchstens vier Drucken zur Übersicht.
- P4 · Jede HOME-Abkürzung ist auch ohne Halten erreichbar, mit gleichem Ergebnis.
- P5 · Jedes Licht folgt der Tabelle aus Abschnitt 5, für alle Zustände.
- P6 · HOME zwischen 50 und 1000 ms drücken und loslassen: Es passiert immer etwas Sichtbares.
- P7 · Die Spurmitten liegen in allen Ansichten auf denselben x-Werten.

**Nur mit Menschen prüfbar** (fünf Personen ohne Vorwissen, keine Hilfe, wir schauen nur zu)

- M1 · Einen Beat, dann einen Bass zum Klingen bringen.
- M2 · Eine Spur stumm schalten und wieder zurückholen.
- M3 · Etwas ausprobieren und behalten.
- M4 · Einen Takt kopieren, ohne dass jemand das Kürzel nennt.
- M5 · Speichern und sagen, ob es gespeichert ist.

Notiert wird, wo jemand länger als zehn Sekunden stockt und was zuerst gedrückt wurde.

**Beide Daumen:** HOME liegt rechts vom Display, die Spurtasten links bis Mitte. HOME und Spur ist also ein Griff mit zwei Händen. Regel 6 macht ihn verzichtbar. Wie gut das am Gerät liegt, wissen wir erst nach M1 bis M5.

## 8 · Was HeiaH entscheidet

| | Frage | Vorschlag | Dagegen spricht |
|---|---|---|---|
| **E1** | Vorschau offen, anderer Knopf | bleibt stehen und fragt | Ein Druck mehr. Die Alternative, von selbst behalten, wäre flüssiger, ändert aber den Song ungefragt |
| **E2** | SAVE zeigt zuerst die Plätze | ja | Wer nur einmal drückt und ausschaltet, hat nicht gespeichert. Es gibt kein automatisches Speichern. SAVE leuchtet deshalb weiter, bis es getan ist |
| **E3** | Song leiht die Tasten erst beim zweiten Druck | ja | Der Weg zum Umbauen ist einen Griff länger, das Song-Kapitel des Tutorials ist anzupassen |
| **E4** | Karte bleibt nach längerem HOME offen | ja | Wer nur kurz auf die Karte schauen will, muss sie mit HOME schließen |
| **E5** | Swing und Raum immer auf K3 | ja | Wer 0.11.0 kennt, muss umlernen |

Größe in der Firmware: noch nicht gemessen. Frei sind in 0.11.0 85.828 Byte Flash (m-card) und 73.796 Byte (Standard).

## 9 · Reihenfolge

1. HeiaH beurteilt Abschnitt 1 und 8.
2. Claude baut die Griffe und Lichter in die Browser-Fassung, mit dem Aussehen von 0.11.0. So lässt sich die Bedienung getrennt vom Aussehen beurteilen.
3. ChatGPT zeichnet die Zeichen und überarbeitet die 28 Ansichten nach Abschnitt 6.
4. Beides zusammen in den Simulator, dann M1 bis M5.
5. Erst danach die Firmware für das Gerät.
