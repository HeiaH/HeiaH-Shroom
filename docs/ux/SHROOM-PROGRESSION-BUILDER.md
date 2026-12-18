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
