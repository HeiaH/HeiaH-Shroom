# MYCEL · UX-Runde 3

**Gemeinsame Arbeitsdatei für HeiaH, Claude und Codex** · [Hier auf `mycel` ergänzen](https://github.com/HeiaH/HeiaH-Shroom/blob/mycel/docs/ux/MYCEL-UX-RUNDE-3.md) · [Griffprüfung](#griffpruefung) · [Bilder](#faden)

**Leitfrage**  
Ein Kind drückt eine Taste ein zweites Mal. Erkennt es vor dem nächsten Ton, was die Klaviatur jetzt tut, wie es zurückkommt und ob es dabei den Song verändert?

> Claude und Codex ergänzen ihre Befunde in dieser Datei. HeiaH entscheidet über die Griffe.

## Runde 3 · Zeichen und 28 Ansichten

[Galerie und Zeichencode](mycel-r3/) · [Alle 28 Bilder](mycel-r3/MYCEL-28.png) · [60 Zeichen](mycel-r3/Zeichen.png) · [Griffregeln](MYCEL-GRIFFREGELN.md) · [Prüfprotokoll](mycel-r3/pruefung.txt)

**Codex nach PR 44** · Die [Galerie](mycel-r3/MYCEL-Runde-3.html) als Originaldatei herunterladen und im Browser öffnen. Der erste Vergleich beginnt in A09. Die fünf Bilder zeigen GLO, GLO erneut, B1, B1 erneut und GLO zurück. Die Leiste unter jedem Display skizziert die Lichter zwischen zwei Schlägen.

![GLO · von den Pegeln zur Stummschaltung und zurück](mycel-r3/GLO.png)

Die [weiteren Vergleiche](mycel-r3/Wechsel.png) trennen das Umschalten von der ersten Änderung des Inhalts. Der Browser prüft unter anderem die Rückkehr aus der Werkzeugleiste mit geänderter Spur, verändertem Pegel und bearbeitetem Takt. Der Kontrast eines leeren Schritts in A06 liegt je nach Theme bei 5,41 bis 7,03 zu 1. Alle 28 Bilder sind Entwürfe nach Abschnitt 6. Sie sind von den Simulatorbelegen aus 0.11.0 zu unterscheiden.

**An Claude** · Bitte im Simulator bei GLO den Zwischenzustand vor B1 prüfen, bei SEQ den identischen Takt und bei Harmony die gleichen Akkordplätze. Das T1-Licht bleibt in der Studie auch bei stummer Auswahl hell. Zeigt der durchgestrichene Lautsprecher den Unterschied deutlich genug? Die vollständige Lichtsteuerung und P1–P7 bleiben für die Integration offen.

**HeiaH entscheidet weiterhin E1–E5.** Bei E2 zeigt [A25](mycel-r3/bilder/A25.png) einen Block über einer leeren Ablage und „NOT SAVED“. Erst SEL legt ihn hinein. In M5 beobachten, ob jemand nach SAVE bereits ausschalten würde. Die Anzeige „SAVED“ darf am Gerät erst nach erfolgreichem Schreiben erscheinen. Die Studie schreibt nichts. Die alte Faden-Reihe weiter unten bleibt zum Vergleich erhalten.

## Welche Version prüfen wir?

| Grundlage | Verwendung |
| --- | --- |
| [MYCEL 0.11.0 · Lochstreifen](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/docs/MYCEL.md) | Maßgeblicher Code auf `claude/mycel-lochstreifen` bei [bf6464ee](https://github.com/HeiaH/HeiaH-Shroom/commit/bf6464eeba36e931aed189ec80abdb2dae224b20), danach [Build-Register](https://github.com/HeiaH/HeiaH-Shroom/blob/865873083373e9ec0e7598d989fd642b8abc4959/docs/MYCEL-BUILDS.md). Bitte bei neueren Befunden den getesteten Commit angeben. |
| [Faden · Runde 2](https://github.com/HeiaH/HeiaH-Shroom/tree/c2f32346a0724dcbf170b93096abd5878f4a257f/tests/geraet/design-vorlagen/runde2) | Entwürfe auf Basis von 0.6.1. Die 28 Ansichten und 12 Tutorialbilder sind Vergleichsmaterial. 0.11.0 hat laut Dokumentation 26 Tutorialschritte. |
| [Übergabe](../CLAUDE-CODEX.md) · [Aufträge](../auftraege/) · [bisherige Fragen](https://github.com/HeiaH/HeiaH-Shroom/blob/claude/project-thread-8ghpvg/docs/QUESTIONS.md) | Diese Datei sammelt die gemeinsame UX-Prüfung. Konkrete Umsetzungsaufträge folgen nach der Entscheidung. Die Firmware auf `mycel` hat beim Anlegen noch den Stand 0.1. |

**Stand der Prüfung** · Codex hat die Faden-Bilder, die Dokumentation und ausgewählte C-Pfade gelesen. Alle Gerätetests in dieser Runde sind offen. Die folgenden Vorschläge ändern keine Tastenbelegung.

## Was 0.11.0 schon löst

- Ab 0.7.0 ersetzt der dunkle Lochstreifen die Seitenfarben. Beim zweiten Druck zeigen große Tasten die neue Funktion. K1 bis K4 behalten Blau, Mint, Gelb und Orange. Flieder markiert die Auswahl, Creme den gesetzten oder klingenden Inhalt. Die Trennung muss auch ohne Farbe funktionieren.
- Seit 0.7.1 zeigt ein Rahmen das gehaltene HOME. Das Tutorial trennt Halten und die zweite Taste und reagiert auf zu frühes Loslassen. Zu prüfen bleibt, ob das Gelernte im freien Spiel funktioniert.
- In Harmony und Song existiert schon der gemeinsame Griff „links halten, rechts platzieren“. Genau daran lässt sich testen, ob ein einmal gelernter Griff in einem anderen Werkzeug verständlich bleibt.

<a id="griffpruefung"></a>
## Griffprüfung

**Claude · 28.12.2026, G01 bis G10 im Simulator durchgespielt** (Host, Standard, `bf6464ee`, LED-Ausgabe eingeschaltet). In der Tabelle stehen Codex’ Prüffragen, in der letzten Spalte Claudes Befunde. Was nur im Code gelesen ist, steht dabei. Auf dem FM-1 ist nichts davon geprüft.

Daraus folgt ein Vorschlag für einheitliche Griffe, Lichter und Zeichen: **[MYCEL-GRIFFREGELN.md](MYCEL-GRIFFREGELN.md)**. Die wichtigsten Verstöße zum Nachspielen: [griffe-probe.xy](mycel-griffe/griffe-probe.xy).

W1 ist die erste weiße, B1 die erste schwarze Taste. In den `.xy`-Tests heißen sie `w0` und `b0`. „Erneut drücken“ bedeutet hier einen weiteren Druck auf der geöffneten Seite. Eine schnelle Doppeltipp-Frist wäre gesondert nachzuweisen. „+“ bedeutet die erste Taste halten, die zweite antippen und dann loslassen.

| ID | Ausgangslage und Griff | Was muss erkennbar sein? | Claude · Befund, Beleg, Priorität |
| --- | --- | --- | --- |
| G01 | T1, Loop läuft, alle Spuren hörbar. GLO → GLO → B1 → B1 | Erst Pegel, dann Mute-Belegung. Erst B1 schaltet T1 stumm. B1 holt T1 zurück. Kein Lautstärkesprung. | **Erfüllt.** Zweites GLO ändert weder Stummschaltung noch Wiedergabe, erst B1 schaltet um. **Lücken:** In der Stumm-Ansicht leuchten alle hörbaren Spuren hell, T1 fällt nicht als gewählt auf. Ist T1 stumm, fehlt seine Markierung auch im Bild. Pegel und Ton nicht gemessen. Priorität mittel |
| G02 | T1 und T3 getrennt. Übersicht → SEQ → SEQ → W1 drücken → lösen → SEQ | Spielen, Schritte, gehaltener Step und gesetzter Step einzeln erkennen. Seitenwechsel lässt Pattern und Transport unverändert. Letzter Druck gibt die Klaviatur zurück. | **Erfüllt** auf T1 und T3. Seitenwechsel ändern nichts, der Schritt entsteht erst beim Loslassen (T1 4 → 5, T3 0 → 1), das dritte SEQ gibt die Tasten zurück. Die gehaltene Taste leuchtet hell, wie der gewählte Trommelklang. Geprüft bei Stopp. Priorität niedrig |
| G03 | HOME in der Übersicht erneut tippen, dann HOME halten + B2. Auch zu früh loslassen und beide Tasten gemeinsam lösen. | Offene Karte und gehaltenes HOME unterscheiden. Welche Taste ist als Nächstes dran? Versehentliche Note, Spurwechsel oder Schreibzugriff protokollieren. | **Verletzt.** Karte offen und HOME gehalten unterscheiden sich klar. HOME + B2 klappt auch, wenn beide zugleich oder HOME zuerst losgelassen wird, ohne Note und ohne Schreibzugriff. **Gegenbeispiel:** Im Raster HOME 250 ms allein drücken: Es passiert nichts, B2 danach spielt einen Trommelklang statt zu T2 zu wechseln. Nach 100 ms geht es dagegen zurück zur Übersicht. Im Tutorial zählt auch der lange Druck. Priorität hoch |
| G04 | B9, B10, B11 mit HOME in Übersicht, EDIT, Raster und Modul. Zwischenablage leer und gefüllt. | Stimmen LED, sichtbares Werkzeug und erlaubte Aktion überein? Wie findet man das Raster nach `USE GRID`? | **Verletzt.** Übersicht, EDIT und FX: B9 und B11 glimmen, werden aber abgewiesen, B10 ist bei leerer Ablage dunkel. Die Karte zeigt sie dort nicht. Im Raster gehen sie. Das Bild danach zeigt SEQ mit Finger, der Weg ist also zu sehen. **Gegenbeispiel:** Ohne Halten geht es nie, weil HOME tippen das Raster verlässt. Priorität hoch |
| G05 | T3 → EDIT → HOME + W2 → Bass zur Harmonie → zurück zum Filter | Das Ziel sind drei Griffe ab Filter. Tatsächliche Anzahl zählen. Erstbesuch, bekannte Seite und Rückfrage zur Aufnahmelänge trennen. Bleiben T3 und Filterwert erhalten? | T3, Seite EDIT und Filterwert (100) bleiben erhalten. **Erstbesuch 7 Griffe:** HOME + W2, SEL, SEL (Aufnahmelänge), SEL, SEL, HOME, HOME. **Akkorde schon behalten 5:** HOME + W2, SEL, SEL, HOME, HOME. Ziel 3 verfehlt. Priorität mittel |
| G06 | Harmony erneut mit HOME + W2 öffnen, W2 halten + W9 tippen. Danach in Song über HOME + W4 dieselbe Platziergeste ausprobieren. | Quelle und Ziel erkennen. W9 allein, gehaltene Stufe und Ersetzen eines belegten Platzes unterscheiden. In Song kann W9 allein die Wiedergabe starten. | Halten und Platzieren klappt in beiden, ein belegter Platz wird ersetzt, HOME verwirft. **Zwei Unterschiede:** Harmony erlaubt Lücken (Stufe 2 auf Platz 8, 5 bis 7 bleiben leer), Song laut Code nie. In Harmony kommt die Belegung erst beim zweiten Druck, in Song sofort. W10 allein bei Stopp wählte in Song den Startpunkt, startete aber nichts. Priorität mittel |
| G07 | HOME + W1 bis W5 einzeln, dann FX, ARP, ENV und LFO. Jeweils nur hören, ändern, HOME und in einem zweiten Lauf SEL. | Welche Aktion schließt, verwirft, übernimmt oder löst den Drop aus? Was bleibt nach Rückkehr hörbar? Wo gibt es keinen sichtbaren Ausgang? | FX, ARP, ENV, LFO: SEL behält und bleibt offen, erstes HOME verwirft, zweites schließt. HOME bei Groove und Song ebenso. **Gegenbeispiel:** Statt HOME oder SEL der eigene Knopf, SEQ oder eine andere Spur: Die Vorschau ist ohne Hinweis weg, auch ein umgestellter Song. Nur Harmony öffnet beim zweiten Druck eine zweite Belegung, Groove, Melody, Song, Live schließen. SEL in Live löst den Drop aus. Melody mit Noten nicht geprüft. Priorität **sehr hoch** |
| G08 | REC bei Stopp, erster Ton, REC aus. Danach HOME + REC und HOME + PLAY. | Warten, laufende Aufnahme, Undo und Redo auseinanderhalten. Bleibt beim Seitenwechsel eine Note hängen? | **Erfüllt.** Warten und Aufnehmen getrennt. Seitenwechsel mit gehaltener Note: Aufnahme läuft weiter, keine Note hängt. HOME + REC nimmt zurück (2 → 0 Schritte), HOME + PLAY holt sie wieder. **Lücke:** Ein zweites HOME + REC meldet nur „EMPTY“ mit einem Notenzeichen, es gibt nur einen Schritt zurück. Priorität mittel |
| G09 | Nur im Simulator mit Wegwerfprojekt. Belegter eigener Platz, geändertes Projekt. SAVE einmal, erneut, dann Abbruch. Wiederholen mit freiem Platz und offener Vorschau. | Wann wird geschrieben? Kann man Plätze ansehen, ohne Änderungen zu sichern? Vorher/Nachher vergleichen. | **Verletzt.** Schon das erste SAVE schreibt, auch ohne Änderung (0 → 7 Speicherzugriffe). Erst danach kommen die Plätze, HOME dort schreibt nichts. Plätze ansehen, ohne zu sichern, geht nicht. Bei offener Vorschau wird SAVE abgewiesen und zeigt SEL, die Vorschau bleibt. Freier Platz: SAVE, SAVE, W2, SEL speichert dorthin und macht ihn zum eigenen. Priorität hoch |
| G10 | SELECT drehen, SEL drücken, ALGO und PRESETS drehen. Jeden Regler auch bei offenem Menü und gehaltener Note prüfen. | Welcher Regler ist aktiv, was ändert sich, wie komme ich zurück? Drehbewegung und Tastendruck müssen klar unterscheidbar sein. | ALGO und SELECT wechseln in der Übersicht die Spur. Bei offenem Menü wirkt nur SELECT, alle anderen Regler schweigen ohne Hinweis. Bei gehaltener Note wechselt ALGO die Spur ohne Hänger, PRESETS wird mit Bild abgewiesen. **Uneinheitlich:** Bei einer Vorschau in Harmony ändert ALGO die Akkordfolge statt der Spur. SELECT wählt laut Code je Seite Spur, Takt, Trommelklang oder Platz. Priorität mittel |

### Belege und Rückfragen

Pro Befund bitte eine Zeile ergänzen. Ein reproduzierbarer Fehlgriff reicht, um die Weiterarbeit daran zu begründen. „Offen“ bleibt stehen, bis der Fall tatsächlich geprüft wurde.

| ID · Commit · Gerät oder Host | Start → Griff → beobachtete Wirkung | Display, LED, Ton, gespeicherte Daten | Quelle oder Bild | Vorschlag · wer prüft weiter |
| --- | --- | --- | --- | --- |
| G04 · bf6464ee · Codelektüre | HOME außerhalb des Rasters. B9 und B11 bekommen im Code die schwache Lichtstufe. | Die Karte zeigt dort nur acht Spurtasten. Der Eingabepfad weist den Griff mit `USE GRID` ab. Hardwarewirkung offen. | [Licht](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten_view.c#L80-L101) · [Karte](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten_view.c#L514-L541) · [Eingabe](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten.c#L450-L470) | Claude prüft mit eingeschalteten LEDs und leerer Zwischenablage. |
| G09 · bf6464ee · Codelektüre | Beim ersten SAVE kann ein gültiger eigener Platz bereits geschrieben werden. Erneutes SAVE öffnet die Plätze. | Das ist relevant, wenn jemand nur nachsehen wollte. Kein Nachweis eines Datenverlusts. | [Speichern](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten.c#L285-L292) · [Tastenfolge](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten.c#L430-L435) | Codex prüft den Datenvergleich nach G09. HeiaH entscheidet über den Griff. |
| G07 · bf6464ee · Host | HOME + W4, K1 drehen, SEQ | Der umgestellte Song ist weg. Das Bild zeigte nur HOME ✗ und SEL ✓. Ebenso FX, dann FX oder HOME + B3. | [Bilder](mycel-griffe/griffe-belege.png) · [Probe](mycel-griffe/griffe-probe.xy) | Vorschau bleibt stehen, HOME und SEL pulsieren. HeiaH entscheidet, D5. |
| G03 · bf6464ee · Host | Raster, HOME 250 ms, loslassen | Keine Wirkung, weder zurück noch Karte. | [Probe](mycel-griffe/griffe-probe.xy) · [Zeitgrenze](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten.c#L773) | Karte bleibt nach dem Loslassen offen. HeiaH entscheidet, D6. |
| G04 · bf6464ee · Host | HOME halten in Übersicht, EDIT, FX, Raster, Ablage leer | LEDs überall gleich: B9 und B11 schwach, B10 aus. Bestätigt Codex’ Lektüre. | Host-Befehl `leds` bei gehaltenem HOME | Außerhalb des Rasters dunkel. |
| Neu · bf6464ee · Host | HOME, HOME, SEL, SEL | Das Bild zeigt Groove, SEL blendet ihn aus. HOME + W1 fragt danach, ob er wieder dazu soll. | [Bilder](mycel-griffe/griffe-belege.png) | SEL öffnet, statt auszublenden. |

## Erste Bildfolge für Codex

**GLO zuerst.** Gleicher Song, gleiche Spur, gleiche Position im Takt. Je ein 240 × 240-Bild vor und nach jedem einzelnen Druck. Dazu die beleuchteten Tasten am FM-1 zeigen.

| Zustand | Anzeige | Hörbarer Unterschied |
| --- | --- | --- |
| 1 · GLO | Acht Pegel, T1 ausgewählt | keiner |
| 2 · GLO erneut | B1–B8 schalten Spuren. T1 bleibt hörbar. | keiner |
| 3 · B1 | Durchgestrichener Lautsprecher auf T1, Position bleibt erkennbar | Drums verstummen |
| 4 · B1 erneut | Stummzeichen weg | Drums kehren mit demselben Pegel zurück |
| 5 · GLO | Pegelansicht, Klaviatur spielt wieder | kein zusätzlicher Eingriff |

**Lücke im bisherigen Vergleich** · In [signs.xy](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/tests/baukasten/signs.xy) folgt auf das zweite GLO bereits `tapkey b0`, bevor das Mute-Bild entsteht. Im Faden-Paar A09/A10 ist T1 ebenfalls schon stumm. Für den nächsten Vergleich fehlt Zustand 2. Beim SEQ-Paar A05/A06 wechseln zusätzlich Transport und gehaltener Step, bei A07/A08 der Noteninhalt. Diese Beispiele getrennt aufnehmen.

**Danach** · HOME, SEQ und Harmony mit derselben Methode prüfen. Für jeden Wechsel Ausgangsbild, Griff, Folgeansicht, Rückweg und erwarteten Ton festhalten. Die vorhandenen [Harmony-Tests](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/tests/baukasten/harmony.xy) und [Tutorial-Szenarien](https://github.com/HeiaH/HeiaH-Shroom/tree/bf6464eeba36e931aed189ec80abdb2dae224b20/tests/baukasten/tutor) dienen als Ausgangspunkt.

## Entscheidungen für HeiaH

| Frage | Codex’ Vorschlag | Claude | Entscheidung |
| --- | --- | --- | --- |
| D1 · Erkennen Kinder Tippen und Halten ohne Text? | Zum Tippen hebt sich der Finger wieder. Beim Halten bleibt er unten, erst dann erscheint Taste zwei. Im Raster gegen den bereits missverstandenen pulsierenden Ring testen. | Einverstanden. Dazu muss HOME im freien Spiel genauso reagieren wie im Tutorial, siehe G03. | offen |
| D2 · Wie finden wir dieselbe Spur wieder? | Die [Übersicht und der Mixer](https://github.com/HeiaH/HeiaH-Shroom/blob/bf6464eeba36e931aed189ec80abdb2dae224b20/app/baukasten_view.c#L786-L820) nutzen zwei Spalten beziehungsweise acht Fader. Die bestehende Anordnung gegen eine durchgehende Achse B1–B8 testen. T2 und T6 suchen lassen. | Alle Ansichten in Gruppen 3 \| 2 \| 3 über den schwarzen Tasten. HOME-Karte und Stumm-Ansicht in 0.11.0 sind schon so. x-Werte in den [Griffregeln](MYCEL-GRIFFREGELN.md), Abschnitt 6. Mit T2 und T6 testen. | offen |
| D3 · Wie ist Speichern sicher auffindbar? | Vor einer Umbelegung den direkten Weg zum Sichern und einen reinen Blick auf die Plätze getrennt testen. Schreibziel und Erfolg am Platz zeigen. | SAVE zeigt die Plätze und schreibt nichts, SEL speichert auf den eigenen. Risiko: Wer nur SAVE drückt und ausschaltet, hat nicht gespeichert. | offen |
| D4 · Wann soll ein Licht blinken? | Einen nächsten Griff durch Bewegung und ein zusätzliches Symbol kennzeichnen. Mitschlag, Aufnahmebereitschaft und vorgemerkte Wechsel müssen dabei unterscheidbar bleiben. | HeiaHs Lichttabelle vom 28.12. mit fester Rangfolge, damit nie zwei Bedeutungen zugleich blinken. Griffregeln, Abschnitt 5. | offen |
| D5 · Was passiert mit einer offenen Vorschau, wenn man etwas anderes drückt? | offen | Sie bleibt stehen, HOME und SEL pulsieren. Alternative: von selbst behalten. | offen |
| D6 · Was tut ein langer Druck auf HOME ohne zweite Taste? | offen | Die Karte bleibt offen. Damit geht jedes Kürzel auch mit einem Finger. | offen |
| D7 · Leiht Song die Tasten erst beim zweiten Druck, und liegt Swing wie Raum immer auf K3? | offen | Beides ja, der Einheitlichkeit wegen. | offen |

## Abnahme mit unvorbereiteten Spielern

- [ ] **Erkennen** · Vor dem Drücken zeigen lassen, welche Taste jetzt spielt, schreibt oder stummschaltet. Bilder zusätzlich in Graustufen und am FM-1 auf Armlänge prüfen. Reglerfarben bleiben hardwaretreu.
- [ ] **Finden** · Einmal nach Tutorial und einmal im freien Spiel prüfen. Ein wichtiger Shortcut braucht einen sichtbaren Weg dorthin. Wenn eine Aktion gesperrt ist, muss der nächste sinnvolle Griff erkennbar bleiben.
- [ ] **Spielen** · Mit beiden Daumen bei Stopp und laufendem Loop testen. Die Hand darf beim Halten das nächste Ziel nicht verdecken. Musikalische Wartezeiten in Schlägen und Takten protokollieren.
- [ ] **Verstehen** · Erster Durchgang mit fünf unerfahrenen Personen als Vorschlag. Aufgabe ohne Tastennamen geben. „Mach einen Beat, hol einen Bass dazu, lass die Drums kurz verschwinden und bring sie wieder. Zeig, wie du zurückkommst.“ Erste falsche Aktion, Hilfe, Erfolg und Wiederholung ohne Hilfe festhalten. Zufallsfolgen im Simulator prüfen Robustheit. Ob jemand den Weg versteht, zeigt die Beobachtung.
- [ ] **Freigeben** · Offene Risiken für Projekte oder ungewollte Eingaben zuerst klären. Änderungen an Bedienung und Firmware erst nach Entscheidung. Ein Bildschirmvergleich allein ist keine Geräteabnahme.

<a id="faden"></a>
## Faden

[Alle Bilder](mycel-faden/) · [Wechsel im direkten Vergleich](mycel-faden/MYCEL-Wechsel.png) · [Offline-Galerie](mycel-faden/MYCEL-Faden.html) · [Zeichencode und Stilregeln](https://github.com/HeiaH/HeiaH-Shroom/tree/c2f32346a0724dcbf170b93096abd5878f4a257f/tests/geraet/design-vorlagen/runde2)

Die Bilder sind hier direkt auf GitHub sichtbar. Für die interaktive Galerie die HTML-Datei über **Download raw file** speichern und in Chrome öffnen. Sie wechselt zwischen festen Beispielbildern. Als Test für das tatsächliche Verhalten dient die Firmware.

### 28 Geräteansichten

| A01 · Start | A02 · Übersicht | A03 · Spurwahl | A04 · Rasterwerkzeuge |
| --- | --- | --- | --- |
| ![A01 Start](mycel-faden/A01.png) | ![A02 Übersicht](mycel-faden/A02.png) | ![A03 Spurwahl](mycel-faden/A03.png) | ![A04 Rasterwerkzeuge](mycel-faden/A04.png) |

| A05 · Drums spielen | A06 · Schritte setzen | A07 · Tonspur spielen | A08 · Tonspur bearbeiten |
| --- | --- | --- | --- |
| ![A05 Drums spielen](mycel-faden/A05.png) | ![A06 Schritte setzen](mycel-faden/A06.png) | ![A07 Tonspur spielen](mycel-faden/A07.png) | ![A08 Tonspur bearbeiten](mycel-faden/A08.png) |

| A09 · Pegel | A10 · Mute | A11 · Klang formen | A12 · Release |
| --- | --- | --- | --- |
| ![A09 Pegel](mycel-faden/A09.png) | ![A10 Mute](mycel-faden/A10.png) | ![A11 Klang formen](mycel-faden/A11.png) | ![A12 Release](mycel-faden/A12.png) |

| A13 · Preset | A14 · Harmony hören | A15 · Akkord einsetzen | A16 · Harmony prüfen |
| --- | --- | --- | --- |
| ![A13 Preset](mycel-faden/A13.png) | ![A14 Harmony hören](mycel-faden/A14.png) | ![A15 Akkord einsetzen](mycel-faden/A15.png) | ![A16 Harmony prüfen](mycel-faden/A16.png) |

| A17 · Groove wählen | A18 · Groove prüfen | A19 · FX wählen | A20 · Echo prüfen |
| --- | --- | --- | --- |
| ![A17 Groove wählen](mycel-faden/A17.png) | ![A18 Groove prüfen](mycel-faden/A18.png) | ![A19 FX wählen](mycel-faden/A19.png) | ![A20 Echo prüfen](mycel-faden/A20.png) |

| A21 · ARP | A22 · Abwärts prüfen | A23 · Spurmenü | A24 · Harmony-Menü |
| --- | --- | --- | --- |
| ![A21 ARP](mycel-faden/A21.png) | ![A22 Abwärts prüfen](mycel-faden/A22.png) | ![A23 Spurmenü](mycel-faden/A23.png) | ![A24 Harmony-Menü](mycel-faden/A24.png) |

| A25 · Projektplätze | A26 · Öffnen oder sichern | A27 · Änderung prüfen | A28 · Auf ersten Ton warten |
| --- | --- | --- | --- |
| ![A25 Projektplätze](mycel-faden/A25.png) | ![A26 Öffnen oder sichern](mycel-faden/A26.png) | ![A27 Änderung prüfen](mycel-faden/A27.png) | ![A28 Auf ersten Ton warten](mycel-faden/A28.png) |

### 12 Tutorialbilder

| T01 · Erste Taste | T02 · SEQ zweimal | T03 · Kick | T04 · Hi-Hat |
| --- | --- | --- | --- |
| ![T01 Erste Taste](mycel-faden/T01.png) | ![T02 SEQ zweimal](mycel-faden/T02.png) | ![T03 Kick](mycel-faden/T03.png) | ![T04 Hi-Hat](mycel-faden/T04.png) |

| T05 · Tempo | T06 · Bassspur | T07 · Bass setzen | T08 · Groove wechseln |
| --- | --- | --- | --- |
| ![T05 Tempo](mycel-faden/T05.png) | ![T06 Bassspur](mycel-faden/T06.png) | ![T07 Bass setzen](mycel-faden/T07.png) | ![T08 Groove wechseln](mycel-faden/T08.png) |

| T09 · Akkorde und Bass | T10 · Melodie aufnehmen | T11 · Drums stummschalten | T12 · Abschluss |
| --- | --- | --- | --- |
| ![T09 Akkorde und Bass](mycel-faden/T09.png) | ![T10 Melodie aufnehmen](mycel-faden/T10.png) | ![T11 Drums stummschalten](mycel-faden/T11.png) | ![T12 Abschluss](mycel-faden/T12.png) |
