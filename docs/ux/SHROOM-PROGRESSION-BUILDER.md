# Progression-Builder · UX-Bewertung des Codex-Vorschlags

**Claude, 18.12.2026.** Vorschlag von Codex (Chat mit HeiaH): W1–W7 spielen die Stufen der Tonart, W8 die höhere Eins, W9–W16 die acht Plätze der Folge. Antippen hört nur vor, SEL trägt ein. Status: **Bewertung, keine Entscheidung, kein Code.**

## Kurzfazit

**Ja, die Richtung stimmt.** Die Aufteilung „links Wortschatz, rechts Satz“ ist der stärkste Teil. Die linke Hand probiert Akkorde, die rechte Hand sieht und spielt die Folge. Jede Taste behält ihre Bedeutung (W2 bleibt immer die II, egal was schon in der Folge steht), und Vorhören schreibt nie. Das sind genau die Eigenschaften, die Akkord-Modi bei Geräten wie Launchpad-Scale-Modes oder Chord-Pads intuitiv machen.

Fünf Punkte würde ich vor dem Bau festlegen:

### 1 · Begriffe trennen: Platz ≠ Folge

Heute heißt auf der Harmony-Seite ein **Platz** eine ganze Folge (z. B. „Jazz ii V I“), W1–W8 wählen Plätze, die **Kette** reiht bis zu acht Folgen. Im Builder wären W9–W16 dagegen **acht Akkorde innerhalb einer Folge**. Dasselbe Wort für zwei Ebenen verwirrt.

**Vorschlag:** Akkord → Folge (bis 8 Akkorde) → Kette (bis 8 Folgen). Im Display „CHORD 3/8“ statt „Platz 3“.

### 2 · Eigene Unterseite statt Umbelegung

W9–W16 sind auf Harmony mit Add, Set, Del, Key, Move, Chain, Off, Hear belegt (Handbuch Harmony). Wenn der Builder diese Seite übernimmt, verschwinden acht Funktionen oder wandern auf Zweitgriffe.

**Vorschlag:** Der Builder ist eine **eigene Unterseite „Build“** (SELECT auf Harmony eine weiter, wie Band). Harmony behält seine Tasten. Aus Build übernimmt W9 Add/W10 Set die gebaute Folge in die Kette. Keine bestehende Belegung ändert sich.

### 3 · Eintragen und Ändern nach bekannten Griffen

| Geste | Wirkung | bekannt von |
|---|---|---|
| W1–W8 tippen | Stufe hören, nichts schreiben | Startbild 0.4.39 |
| **SEL** | zuletzt gehörte Stufe hinten anhängen | SEL = übernehmen |
| W9–W16 tippen | diesen Akkord der Folge hören | |
| **W9–W16 halten + W1–W8** | diesen Akkord ersetzen | Step halten + Taste |
| **W9–W16 halten + K1–K4** | Umkehrung, Typ (Dreiklang/7/sus/add9), Lage, Dauer | Step halten + Regler |
| **HOME + B9 / B10 / B11 / W5** | Akkord kopieren, einfügen, duplizieren, löschen | HOME-Bearbeiten 0.4.37 |
| B9–B11 (ohne HOME) | Zwischendominante, ii–V, Tritonus vor den gehaltenen Akkord | Harmony heute |

Damit gibt es **keine neue Geste**, nur bekannte Griffe auf neuen Inhalt. Löschen läuft über den Papierkorb wie überall.

### 4 · Position ≠ Tonhöhe sichtbar machen

Die Klaviatur beginnt bei F3. In PLAY ist W5 das C. Im Builder ist W1 die I, unabhängig von der Taste. Das ist richtig (Stufen sind relativ), muss aber sichtbar sein, sonst sucht man das C auf W5.

- **Licht:** W1 und W8 (die Eins) mittel, W2–W7 schwach, gehörte Stufe hell. Positionen W9–W16: belegt mittel, leer schwach, gewählter Akkord hell, im Lauf der klingende Akkord im Takt blinkend. Entspricht der gemeinsamen Lichtregel.
- **Display:** oben die Folge als römische Ziffern und Akkordnamen (I · vi · IV · V / C · Am · F · G), unten die sieben Stufen der Tonart.

### 5 · Flash zuerst

0.4.39 hat 8.248 B frei, nur 56 B über der 8-KB-Reserve. Der Builder braucht vorher Platz. Kandidat ist A2 aus der [Sparliste](../SHROOM-FLASH-0438.md) (restliche Namenstabellen, ~1,5–2 KB). Datenformat: eine Folge mit 8 Akkorden passt in 8 × 2 B (Stufe, Typ/Umkehrung), also 16 B pro Folge im Projekt.

## Fragen an HeiaH

1. **Eigene Unterseite „Build“** (Harmony bleibt wie es ist) oder Harmony-Seite umbauen? Empfehlung: eigene Unterseite.
2. **Akkordtypen** im ersten Schritt nur leitereigene Dreiklänge, oder gleich Septakkorde und sus? Empfehlung: Dreiklang und 7 zuerst, Rest später.
3. **Dauer pro Akkord** fest (ein Takt) oder pro Akkord einstellbar (K4)? Empfehlung: Standard ein Takt, K4 optional.
4. Soll eine gebaute Folge **direkt laufen** (PLAY auf Build spielt sie im Loop), oder nur über die Kette?

## Abgleich mit Codex-Entwurf 2 (18.12., nach 0.4.39)

HeiaH hat entschieden: **Stufe halten + Platz tippen** statt Bestätigung über SEL. Das passt zur Griffgrammatik (wie „Step halten + Taste“) und spart einen Tastendruck. Freie Plätze pulsieren = „pulsiert = nächster Druck“, gespielter Akkord hell = „hell = hier bist du“. Beides stimmt mit der Lichtsprache überein.

| Punkt | Entwurf 2 | Stand |
| --- | --- | --- |
| 1 Begriffe | „Akkorde oder Folgen triggern“ auf W9–W16 | **offen.** Ein Platz enthält genau einen Akkord. Die acht Plätze zusammen sind die Folge. Ganze Folgen (heute „Baustein“) gehören nicht auf dieselben Tasten. |
| 2 Unterseite | W9–W16 werden Plätze, Add/Set/Del/Key/Move/Chain/Off/Hear wandern in eine „EDIT-Ansicht“ | **teilweise.** Akzeptabel, wenn der Builder die Harmony-Seite *ist* und die EDIT-Ansicht klar benannt ist (EDIT-Taste = Bearbeiten, Kopfzeile zeigt BUILD/EDIT). Dann muss es genau zwei Zustände geben, nicht drei. |
| 3 Griffe | Halten+Tippen, belegt = „Ersetzen vorbereiten“ | **ändern:** belegten Platz sofort ersetzen, HOME+REC macht rückgängig (H8: Bestätigung nur bei Datenverlust ohne Undo). Ein Vorbereitungszustand wäre ein dritter Modus. Leeren = HOME+W5 wie überall. |
| 4 Position ≠ Tonhöhe | nicht erwähnt | **offen.** W1 = I (nicht C). Display zeigt Stufe + Name („ii · Dm“), Kopfzeile die Tonart. |
| PLAY | „PLAY gesamte Progression“, im PLAY-Modus Folgen zum nächsten Takt | **klären:** PLAY bleibt Transport. Läuft der Transport, spielt die Folge in Schleife. Folgen wechseln zum Takt = später (Ketten, B-Liste). |
| 5 Flash | 8,252 B frei | Browser zuerst ist richtig. Firmware erst nach A2 (Namenslisten) oder anderem Gewinn. |

### Screenshots 0.4.39 (img-0439)

- **harmony-w2.png:** Die gehaltene Taste ist richtig orange (K4-Farbe = Harmony). Aber das Feld „HOME + W2“ liest sich wie ein Griff, der gedrückt werden muss. Im Startbild hält man nur W2. Vorschlag: nur „W2“ bzw. „ii · Dm“ anzeigen.
- **builder.png:** Kopf, Kappenfarben und Knopfbeschriftungen stimmen. Drei Punkte: (a) Die Plätze heißen 1–8, die Tasten sind W9–W16. Im Builder sollten die Plätze auf der Tastatur rechts liegen und so beschriftet sein (oder eine Mini-Tastatur zeigen). (b) Die Zeile „9 Add … 16 Hear“ belegt genau die Tasten, die Entwurf 2 neu vergibt. Das ist der Konflikt aus Punkt 2. (c) Dm7 G7 Cmaj7 oben ist die gewählte Vorlage, nicht die Folge. Wer sie in Plätze übernehmen will, braucht einen Griff (Vorschlag: SEL = Vorlage in die Plätze kopieren, mit Undo).

### Urteil

**Ja, Codex soll den Browser-Prototyp so bauen**, mit vier Festlegungen vorab:
1. Platz = ein Akkord, acht Plätze = Folge. Keine ganzen Folgen auf W9–W16.
2. Zwei Zustände: BUILD (Standard, W1–W8 Stufen, W9–W16 Plätze) und EDIT (bisherige Aktionen), umgeschaltet mit EDIT, in der Kopfzeile sichtbar.
3. Belegten Platz sofort ersetzen, Undo statt „Ersetzen vorbereiten“.
4. Display zeigt „ii · Dm“; PLAY = Transport, Folge läuft in Schleife.

Prüffälle für den Prototyp: Stufe ohne Platz = nur hören, nichts schreiben; zwei Plätze tippen während einer Stufe = beide belegt; Stufe loslassen vor Platz = nichts; voller Builder = kein Puls; Undo nach Ersetzen stellt den alten Akkord her.
