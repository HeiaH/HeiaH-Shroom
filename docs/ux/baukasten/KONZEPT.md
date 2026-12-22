# SHROOM-Baukasten · Kern und Bausteine

Claude, 22.12.2026, auf HeiaHs Auftrag. Konzept, kein Code. Grundlage ist `shroom-next` @ `e057091` (0.4.63), eigene Host-Bilder dieses Stands, die Dokumente in [docs/ux](..) und HeiaHs Entscheidungen vom 18. bis 21.12.2026. Codex baut daraus den Browser-Prototyp, siehe [Auftrag 011](../../auftraege/011-baukasten-prototyp.md).

**In einem Satz:** Die Bedienung beginnt neu mit fünf Dingen (Spur wählen, spielen, aufnehmen, Klang ändern, speichern), alles Weitere kommt in fünf Bausteinen dazu, und die Engine darunter bleibt, wie sie ist.

## 1 · Warum SHROOM heute erschlägt

Gemessen an einem neuen Projekt in 0.4.63:

| Beobachtung | Zahl |
|---|---|
| Ziele auf der HOME-Karte | 32 (4 Regler, 12 Knöpfe, 5 weiße, 11 schwarze Tasten) |
| Wählbare Zeilen in der SEL-Liste | Steps 19 (tonal), FX 20, Arrange 18, EDIT 15 |
| Zeitschwellen im [Tasteninventar](../../SHROOM-050-TASTEN.md) | acht, von 180 bis 900 ms |
| Griffe für „Akkord auf T3 hören, Bass dazu, zurück zum Filter“ (HeiaHs Beispiel) | 7 |

Die Zahlen sind nicht das eigentliche Problem. Schwerer wiegt, dass **dieselbe Taste je nach Seite etwas anderes tut**: W16 ist ein Step, eine Scene, ein Akkord-Vorhören, ein DROP oder ein Ton. Und es gibt mehrere Wege zurück: HOME, HOME + W1, dieselbe Taste noch einmal, SEQ, HOME + W16.

## 2 · Vier Regeln

Sie gelten im Kern und in jedem Baustein, ohne Ausnahme. Was nicht hineinpasst, wird umgebaut oder bleibt draußen.

### Regel 1 · Die Tasten spielen dein Instrument

Auf jeder Seite, auch in Harmony oder im Mixer. Das gewählte Instrument wechselt nur, wenn du bewusst eine andere Spur wählst. Nie, weil du eine Seite öffnest.

### Regel 2 · Erster Druck öffnet, zweiter Druck leiht die Tasten

Wer eine Seite öffnet, spielt weiter. Derselbe Griff noch einmal leiht die Tasten der Seite, ein dritter gibt sie zurück.

| Griff | 1. Mal | 2. Mal: Tasten sind jetzt … |
|---|---|---|
| SEQ | Raster, du spielst | Steps setzen (das heutige WRITE) |
| HOME + W2 | Harmony, du spielst | Akkordstufen |
| HOME + W5 | Live, du spielst | Throws |

Bei SEQ gibt es das auf tonalen Spuren schon. Neu ist, dass es überall gleich funktioniert. Es braucht keine Haltezeit und lässt eine Hand frei. Der **Tastenstreifen** im Display (Abschnitt 4) zeigt immer, wem die Tasten gerade gehören.

### Regel 3 · HOME geht zurück, SEL nimmt

**HOME tippen** erledigt immer genau eine Sache, die oberste zutreffende:

1. Offene Frage, Liste, Vorschau oder vorgemerkten Wechsel schließen und verwerfen.
2. Baustein verlassen, zurück auf die Kernseite, von der du kamst.
3. Von jeder Kernseite (Raster, Klang, Mixer, Projekt) zur Übersicht.

Ein Baustein öffnet nie einen zweiten Baustein „darüber“. Von Harmony zu Groove und dann HOME führt direkt zum Filter, nicht zu Harmony. Damit ist man nie mehr als drei Tipps von der Übersicht entfernt. Geliehene Tasten gehen beim Verlassen der Seite automatisch zurück.

**SEL tippen** nimmt an, was gerade vorgeschlagen oder gefragt wird. Ist nichts offen, öffnet es eine kurze Liste. **PLAY** startet und stoppt. **ALGO** wechselt die Spur, bei offenem Vorschlag zur nächsten Variante. So steht es schon in der Absprache vom 20.12.

### Regel 4 · HOME halten zeigt den Weg

| Mit HOME | Bedeutung |
|---|---|
| B1–B8 | Spuren T1–T8 |
| W1–W5 | die fünf Bausteine |
| B9 / B10 / B11 | Kopieren / Einfügen / Duplizieren |
| REC / PLAY | Rückgängig / Wiederholen |
| K1–K4 | Regler auf Vorgabe |

Mehr nicht. Fünf Tastengruppen, je eine Bedeutung. Heutige HOME-Kürzel für erfahrene Nutzer (HOME + SEL, GLO, EDIT …) bleiben vorerst wirksam, stehen aber nicht auf der Karte. Mit einer Hand: Auf der Übersicht HOME tippen, dann bleibt die Karte bis zur nächsten Taste offen.

## 3 · Der Kern

### Was du siehst und drückst

| Ich will … | Griff | Was passiert |
|---|---|---|
| spielen | Taste drücken | Klingt sofort, auf jeder Seite |
| die Spur wechseln | ALGO drehen oder HOME + B1–B8 | Neue Spur, ihre zuletzt benutzte Seite |
| einen anderen Klang | PRESETS drehen | Klang wechselt, Tasten spielen ihn sofort. HOME + REC holt den alten zurück |
| den Klang ändern | EDIT, dann K1–K4 | Vier Hauptregler, siehe unten |
| aufnehmen | REC tippen | Läuft die Musik, nimmt SHROOM sofort auf. Steht sie, beginnt es mit deinem ersten Ton. REC noch einmal beendet |
| Schritte setzen | SEQ, noch einmal SEQ | Weiße Tasten sind Steps, beim Schlagzeug wählen die schwarzen den Klang |
| Lautstärken | GLO, dann ALGO und K4 | Mixer. Zweites GLO leiht die Tasten: B1–B8 schalten stumm |
| auf dem eigenen Platz sichern | SAVE tippen | Projekt gesichert, Licht aus |
| nach Example oder New project sichern | SAVE, bei Bedarf SELECT drehen, SEL | Erster freier Platz vorgewählt. Bei belegtem Ziel fragt „Replace slot?“ mit Platznummer. HOME bricht ab, SEL bestätigt. |
| ein anderes Projekt | SAVE zweimal | Weiße Tasten wählen einen Platz: öffnen oder hierhin sichern, SEL bestätigt |

Im Kern leuchten acht Funktionstasten: HOME, SEQ, EDIT, GLO, SEL, SAVE, PLAY, REC. **ENV, LFO, ARP und FX sind dunkel**, bis du sie einblendest (Abschnitt 6).

### Die vier Hauptregler unter EDIT

Vorhandene Parameter, keine neue Klangerzeugung. Vorschlag zum Hören im Prototyp:

| | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| Synth-Spur | Helligkeit (`TP_CUT`) | Ausklang (`TP_R`) | Charakter (`TP_E1` der Engine) | Raum (`TP_SEND2`) |
| Schlagzeug, gewählter Klang | Tonhöhe | Länge | Druck | Farbton |

Das Schlagzeug hat genau diese vier Regler heute schon. Bei den Synths muss Codex vor der Firmware je Engine prüfen, ob `TP_E1` hörbar „Charakter“ ist und ob `TP_CUT` und `TP_R` überall wirken. Wo nicht, bekommt die Engine einen passenden Ersatz.

### Sieben Bildschirme

| Bild | Inhalt | K1–K4 |
|---|---|---|
| **Start** | Vier Felder Beat, Bass, Melody, Harmony wie in 0.4.63, dazu „weiter mit dem letzten Projekt“ | wählen den Einstieg |
| **Übersicht** | Acht Spuren mit Rollensymbol und laufendem Muster, gewählte Spur gefüllt | Tempo, Länge, Swing, Lautstärke der Spur |
| **Raster** | Piano Roll oder Drum Grid mit Abspielposition | Pattern, Länge, Zeitteilung, Swing. Step gehalten: Stärke, Länge, Chance, Tonhöhe |
| **Klang** | Name, einfache Klangkurve, bewegt sich beim Drehen | Hauptregler |
| **Mixer** | Acht Pegel | Pan, Raum, frei, Pegel |
| **Projekt** | Plätze mit belegt / leer / offen | – |
| **HOME-Karte** | Acht Spuren, fünf Bausteine, drei Bearbeitungstasten | zurücksetzen |

PRESETS blendet beim Drehen den Klangnamen groß über die aktuelle Seite. Dafür ist kein eigener Bildschirm nötig.

### Was der Kern bewusst nicht zeigt

Scenes, Song, Harmonie, Player, Weave, Throws, Matrix, MOD, Locks, Hüllkurven-Details, Master, MIDI-Routing. Nichts davon wird gelöscht. Die SEL-Liste zeigt im Kern **höchstens fünf Zeilen** je Seite, auf dem Raster zum Beispiel: Leeren, Länge verdoppeln, Verschieben, Takt kopieren, Einstellungen.

## 4 · Ein Bildschirmaufbau für alles

```text
240 × 240
┌────────────────────────────┐
│ T3 ♪ Klang         120  ●  │  Kopf (28)          Wo bin ich, welche Spur
├────────────────────────────┤
│                            │
│        ein großes Bild     │  Bild (116)         Was passiert gerade
│                            │
├────────────────────────────┤
│ ↓ T3 ▯▮▯▮▯▯▮▯▮▯▮▯▯▮▯▮▯     │  Tastenstreifen (36) Was tun die Tasten
├──────┬──────┬──────┬───────┤
│ K1 ● │ K2 ●●│ K3   │ K4    │  Regler (60)        Was drehe ich
└──────┴──────┴──────┴───────┘
```

- **Der Tastenstreifen ersetzt die zwei Hinweiszeilen** („WHITE steps“, „SELECT page“). Ein Pfeil auf eine gedrückte Taste bedeutet, dass du dein Instrument spielst. Bei geliehenen Tasten steht dort das Symbol der Seite. Die Noten bleiben das Rollensymbol für Lead. Darunter eine kleine Klaviatur mit denselben Helligkeiten wie die echten Tasten. Was auf dem Streifen hell ist, ist auch an der Taste hell.
- **Reglerdarstellung nach Charles:** Wert ohne Vorzeichen füllt von links, Wert mit Mitte wächst von der Mitte, Auswahl zeigt Positionsmarken, lange Liste einen Schieber.
- **Farbe heißt Regler.** Hellblau, Mint, Gelb und Orange kommen nur bei K1–K4 vor, wie am 18.12. entschieden. Rot heißt Aufnahme. Alles andere ist hell oder dunkel, Spuren erkennt man an Nummer und Rollensymbol.
- **Umriss heißt Vorschau, gefüllt heißt übernommen**, wie am 20.12. festgelegt.

### Licht

Die Tabelle vom 18./21.12. bleibt: aus = nicht verfügbar, schwach = möglich, mittel = hat Inhalt, hell = gewählt oder klingt, kurzes Aufleuchten = erledigt. **Pulsieren heißt bei Tasten nur noch „vorgemerkt“.** Auswahlmöglichkeiten leuchten schwach. PLAY pulsiert weiter mit dem Transport, SEQ wird beim Spielen über vier Schläge dunkler und leuchtet beim Steps-Setzen konstant.

## 5 · Die fünf Bausteine

Jeder Baustein ist **eine** Seite mit demselben Aufbau, vier Reglern, einer Aufgabe für geliehene Tasten und einem Vorschlag, den SEL nimmt und HOME verwirft. SELECT blättert zu weiteren Einstellungen, wenn „Tiefe“ eingeblendet ist.

| Griff | Baustein | Frage | K1 · K2 · K3 · K4 | Geliehene Tasten | SEL nimmt |
|---|---|---|---|---|---|
| HOME + W1 | **Groove** | Wie bewegt es sich? | Vorschlag (Kick, Space, Answer, House, Neo Soul) · Swing · Drehen · Notenlänge | Schlagzeug von T1, egal welche Spur gewählt ist | das neue Pattern |
| HOME + W2 | **Harmony** | Welche Akkorde? | Tonart · Folge · Farbe · Bassspur | W1–W8 Stufe hören, Stufe halten + W9–W16 auf einen Platz setzen | die Folge für diesen Songteil |
| HOME + W3 | **Melody** | Wie geht die Linie weiter? | Idee (Echo, Lift, Reply) · 2/4/8 Takte · Rhythmus · Skala | weiße Tasten spielen nur Töne der Skala | das neue Pattern |
| HOME + W4 | **Song** | Was kommt danach? | Teil · Scene · Takte · was am Ende passiert | W1–W16 Scenes, B1–B8 Spuren stumm | die fünf Teile des Song Builders |
| HOME + W5 | **Live** | Wie führe ich hin? | Build · Space · Move · Fill | 24 Throws. PRESETS wählt das Ziel | DROP zur nächsten Eins, HOME bricht ihn ab |

Die Funktionen dahinter gibt es in 0.4.63 schon, meist an anderen Stellen. Neu sind die Anordnung und einzelne Tastenbelegungen, etwa das Schlagzeug von T1 aus jeder Spur. Die Reihenfolge folgt der Arbeit: erst der Beat, dann Akkorde, Melodie, Song, Bühne.

### Wohin heutige Funktionen ziehen

| Baustein | Nimmt auf |
|---|---|
| Groove | RHYTHM, GROOVE, Feel |
| Harmony | Harmony Builder, Band, HARMONIZE, Conductor, Follow, Griffe, ARP und STRUM (Taste ARP) |
| Melody | MELODY, Figure, Klavierlicht der Skala |
| Song | Arrange, Scenes, Songliste, Song Builder |
| Live | Throws, Makros, DROP, Matrix, Weave, Live Harmony |
| **Tiefe** (Schalter, kein Baustein) | ENV, LFO, FX, weitere EDIT-Seiten, MOD, Locks, Master, Step-Aufnahme, Aufnahmeoptionen, MIDI |

### HeiaHs Beispiel, neu gegriffen

Du bist auf T3 bei der Helligkeit und willst Akkorde und Bass dazu.

1. **HOME + W2.** Harmony ist offen, die Tasten spielen weiter T3.
2. **K4 drehen.** T2 spielt den Bass zur Folge. Du spielst T3 darüber.
3. **HOME.** Du bist wieder bei der Helligkeit von T3.

Drei statt sieben Griffe, und keiner davon schaltet einen Spielmodus ein oder aus.

## 6 · Ein- und Ausblenden

**Drei Zustände auf der HOME-Karte:**

| Zustand | Karte und Taste | Bedeutung |
|---|---|---|
| ausgeblendet | Plus-Zeichen, Licht aus | noch nicht in deinem Baukasten |
| **wirkt mit** | Umriss, Licht mittel | ausgeblendet, aber dieses Projekt benutzt ihn |
| eingeblendet | Symbol, Licht schwach oder hell | normal erreichbar |

- **Einblenden durch Ausprobieren.** Drückst du HOME + W2 oder eine dunkle Taste wie ENV, fragt das Display in einer Zeile mit Symbol: „Harmony dazunehmen?“ SEL nimmt ihn dazu und öffnet ihn, HOME lässt es. Niemand muss ein Menü finden.
- **Ausblenden** über SEL-Liste der Übersicht → Bausteine. Dort steht auch **Alles zeigen**.
- **Ausblenden verändert nie den Klang.** Akkordfolgen, Scenes und Makros eines alten Projekts laufen weiter. Der Zustand „wirkt mit“ verhindert, dass du eine Ursache nicht findest.
- **Die Auswahl gehört zum Gerät, nicht zum Projekt**, wie die Lichteinstellung. Sonst sieht SHROOM nach jedem Laden anders aus.
- **Platz dafür ist noch zu klären.** Gebraucht werden 6 Bits. In den Geräte-Einstellungen von `settings_t` (`rsv[2]`, `rsv[3]`, `rsv[9]`) habe ich nur 2 freie gefunden. Codex schlägt vor der Firmware einen Ort vor, ohne das Projektformat zu ändern.
- **Speicher spart das nicht.** Flash wird erst frei, wenn ein Baustein beim Bauen der Firmware weggelassen wird.

## 7 · Was bleibt, was aufgeht, was sich ändert

### Bleibt

Reglerfarben für K1–K4 · Lichtstufen · HOME + B1–B8, B9–B11, REC und PLAY · Vorhören verändert nichts · SAVE leuchtet bei Ungesichertem · Rollen mit Symbolen · Rückfrage nur bei Datenverlust · Folge gehört zur Scene · Song Builder erhält den Original-Loop · Makros laufen beim Seitenwechsel weiter · 8 KiB Reserve.

### Geht im Konzept auf

| Bisher | Jetzt |
|---|---|
| 0.4.64 Visuelle Identität und [Auftrag 009](https://github.com/HeiaH/HeiaH-Shroom/pull/31), Teil B und C | Teil des neuen Prototyps. Die sechs Fragen der Prüfliste gelten weiter |
| Auftrag 009, Teil A (bildgleich Speicher sparen) | bleibt eigenständig und lohnt sich weiterhin zuerst |
| Vergleich der 47 Bedienwege | wird zur Umzugsliste: Jeder Weg muss am Ende ein neues Zuhause haben |
| 0.4.65 Test mit einer unvertrauten Person | kommt früher, schon am Prototyp |

### Ändert frühere Entscheidungen von HeiaH

| # | Bisher | Vorschlag | Grund |
|---|---|---|---|
| **Ä1** | HOME tippen öffnet Arrange, dann Song. HOME + W1 geht bis zu vier Schritte zurück | HOME tippen geht zurück, am Ende zur Übersicht. Arrange und Song liegen in HOME + W4 | ein Rückweg statt mehrerer |
| **Ä2** | HOME + W3 Band, W4 Vorschlagskarte (F4), W5 Löschen (H5) | W1–W5 sind die Bausteine. Vorschläge stehen im jeweiligen Baustein, Band in Harmony, Löschen in der SEL-Liste mit Undo | eine Tastengruppe, eine Bedeutung |
| **Ä3** | HOME + W16 schaltet das Spielen in Harmony und Band ein | Spielen ist überall der Normalfall, zweiter Druck leiht die Tasten | HeiaHs Beispiel mit W16 |
| **Ä4** | SEQ doppelt öffnet LIVE KEYS/PADS, Schlagzeug startet mit Steps | SEQ schaltet nur noch zwischen Spielen und Steps, auch beim Schlagzeug | SEQ reagiert sofort, drei Modi werden zwei |
| **Ä5** | REC kurz im Stopp startet die Step-Aufnahme | REC heißt immer Aufnehmen in Echtzeit. Step-Aufnahme zieht nach „Tiefe“ | eine Taste, eine Bedeutung |
| **Ä6** | SAVE + weiße Taste sichert auf Klangseiten einen Klang, sonst das Projekt | SAVE sichert immer das Projekt. Klang sichern steht in der SEL-Liste | kein Überschreiben am falschen Ort |
| **Ä7** | Blaues Ohr = hören, oranger Stift = ändern. Mögliche Spuren pulsieren | Umriss = hören, gefüllt = geändert. Mögliches leuchtet schwach | Blau und Orange sind K1 und K4, Pulsieren heißt vorgemerkt |
| **Ä8** | Eingerastete HOME-Karte: K1–K4 springen zu Beat, Bass, Melody, Harmony (H1) | entfällt auf der Karte, bleibt auf dem Startbild | HOME + Regler heißt immer zurücksetzen |

**HeiaH, 22.12.2026: Alle neuen Griffe im Prototyp testen.** Der Prototyp ändert keine Firmware. HeiaH entscheidet nach dem Ausprobieren, welche Zeilen gelten. Wo es strittig ist, zeigt der Prototyp beide Varianten (Auftrag 011).

## 8 · Wie der Code umzieht

### Heute

`app.c` bindet alles zu einer Übersetzungseinheit zusammen. `ui.c` (8.281 Zeilen) und `pages.c` (9.560) enthalten Kern und Bausteine gemischt, die eigenen SHROOM-Dateien haben zusammen rund 3.200 Zeilen. Jede neue Seite greift an denselben Stellen ein: `input()`, `key_down()`, `knob_do()`, `leds()` und Zeichnen. In diesen beiden Dateien liegen nach Codex' Zählung auch 369 von 413 Konfliktstellen mit LOOM.

### Ziel

Jeder Baustein ist eine Datei und meldet sich mit einer kleinen, festen Beschreibung an:

```c
/* Entwurf, Namen offen */
typedef struct {
    uint8_t id, icon;
    void (*open)(void);
    void (*draw)(void);
    void (*lights)(uint32_t *dim, uint32_t *mid, uint32_t *full);
    void (*key)(int k, int down);     /* nur bei geliehenen Tasten */
    void (*knob)(int k, int turn);
    int  (*take)(void);               /* SEL */
    int  (*discard)(void);            /* HOME: 1 = es war etwas offen */
    int  (*in_use)(void);             /* „wirkt mit“ */
} module_t;
```

Drei Grenzen: Ein Baustein liest und schreibt Musik nur über die vorhandenen Wege zu Engine und Sequencer, mit derselben Sperre wie heute. Er kennt keinen anderen Baustein. Kern und Bausteine zeichnen nur über gemeinsame Bauteile (Kopf, Tastenstreifen, Regler).

### Schritte

Jeder Schritt ist ein spielbarer Build mit grüner Test-Suite. Klang und Projektdateien bleiben bytegleich. Der alte Teil verschwindet im selben Schritt, in dem der neue kommt, denn für zwei Oberflächen nebeneinander reicht der Flash nicht (0.4.63 Standard: 10.224 B frei, 2.032 B über der Reserve).

| Schritt | Inhalt | Sichtbar? |
|---|---|---|
| U0 | Auftrag 009 Teil A: Symbolsatz, Tastennamen, Meldungen. Größe der heutigen UI-Teile messen | nein |
| U1 | **Eine Funktion entscheidet, wem eine Taste gehört.** `tk_predict`, Eingabe und Licht fragen dieselbe Stelle | nein |
| U2 | HOME-Regel und Karte, Bausteine als Beschreibung um die alten Seiten gelegt | ja |
| U3 | Kern: Bildschirmaufbau, Tastenstreifen, Übersicht, Raster, Klang, Mixer, Projekt | ja |
| U4–U8 | je ein Baustein: Harmony, Groove, Melody, Song, Live | ja |
| U9 | Bausteine beim Bauen weglassbar, Größe je Baustein messen | nein |

**U1 ist der riskanteste Schritt.** Die Tasten lösen Töne schon im 1-kHz-Takt aus, bevor die Seite gefragt wird (`tk_predict`). Die Spielfunktion aus 0.4.63 geht außerdem am normalen Weg vorbei: ohne Aufnahme, ohne MIDI, ohne ARP. Wird Spielen überall zum Normalfall, muss es der normale Weg sein. Dazu gehören Tests für gehaltene Töne über Seiten-, Spur- und Transportwechsel.

Die Funktionszeiger in `module_t` können Flash kosten, weil der Compiler weniger zusammenlegt. U2 misst das zuerst an einem Baustein. Wird es zu teuer, bleibt die Trennung in Dateien und ein `switch` ersetzt die Tabelle.

### Ablage

Mein Vorschlag bleibt dasselbe Repo: Der Prototyp liegt unter `docs/ux/baukasten/`, der Umbau später auf einem eigenen Branch von `shroom-next`. Tests, Installer und Speichermessung laufen dort schon, und ein zweites Repo müsste jede Fehlerkorrektur doppelt bekommen.

## 9 · Reihenfolge und Haltepunkte

1. **Prototyp Kern.** Bestanden, wenn die Aufgaben in Auftrag 011 ohne Erklärung gelingen, zuerst bei HeiaH, dann bei einer Person ohne SHROOM-Erfahrung.
2. **Prototyp Harmony** als erster Baustein. Er enthält alles Schwierige: geliehene Tasten, Vorschlag, Wirkung auf andere Spuren.
3. **HeiaH entscheidet Ä1–Ä8.**
4. **Firmware U0–U3**, Gerätetest. Weitere Bausteine einzeln, erst im Browser, dann in der Firmware.

Der Gerätetest von 0.4.63 und der Schutz der SD-Projekte laufen unabhängig davon weiter. Bis U2 bekommt die alte Oberfläche nur noch Fehlerkorrekturen, sonst bauen wir Dinge zweimal.

## 10 · Offen

- **O1** · Ist `TP_E1` auf jeder Engine ein brauchbarer „Charakter“? Hören am Gerät. (Codex, HeiaH)
- **O2** · Wo liegen die 6 Bits für die Sichtbarkeit? (Codex)
- **O3** · Soll ein Update bestehender Geräte mit dem Kern oder mit „Alles zeigen“ starten? Mein Vorschlag: Kern, mit einem einmaligen Hinweis auf „Alles zeigen“. (HeiaH, nach dem Prototyp)
- **O4** · Das Schlagzeug startet nach Ä4 im Spielmodus. Fühlt sich das beim Beatbauen richtig an? Beide Varianten sind im Prototyp. (HeiaH)
