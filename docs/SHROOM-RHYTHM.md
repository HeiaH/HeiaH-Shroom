# Aus einer Phrase mehrere spielbare Varianten machen

[Arbeitsstand](SHROOM-WISSEN.md) · [Quellen und Seiten](SHROOM-QUELLEN.md)

## Melodie-Builder · 0.4.55

**Aus einem Takt eine Frage und eine Antwort machen.** MELODY sitzt in Steps unter GROOVE. Die Antwort entsteht aus deinen Tönen. Klang, Tempo und Conductor-Einstellungen bleiben erhalten.

[Echo, Lift und Reply direkt vergleichen](spielprobe/melody-055.mp3) · [Acht Takte Reply mit Neo Soul und Conductor](spielprobe/melody-055-soul.mp3)

| Dein Motiv in WRITE | Zwei Takte mit Antwort | Wechsel zur nächsten Eins |
|---|---|---|
| ![T5 mit C5, E5, E5 und G5](img/melody-055-seed.png) | ![MELODY mit 2 bars Reply](img/melody-055-reply.png) | ![NEXT BAR unter MELODY](img/melody-055-next.png) |

### In einem frischen Projekt ausprobieren

1. **Steps** öffnen und mit **HOME + B5** zu T5 wechseln. B5 ist die fünfte schwarze Taste von links. Die weißen Tasten zählen wir von W1 bis W16. Im blauen PLAY hörst du den Ton, im orangefarbenen WRITE setzt du Steps. Ein kurzer Druck auf **SEQ** wechselt zwischen beiden. Nach jedem Wechsel die Anzeige abwarten.
2. **OCT+** in Standardlage einmal tippen. Nacheinander die drei Zeilen spielen. Die letzte Spalte enthält die Nummern der weißen Tasten, die du im WRITE antippst. Sie bestimmen jetzt den Einsatz im Takt.

| Im PLAY einen Ton vorhören und loslassen | Danach | Im WRITE setzen |
|---|---|---|
| W5 für C5 | SEQ kurz | W1 |
| SEQ zurück zu PLAY, W7 für E5 | SEQ kurz | W5 und W9 |
| SEQ zurück zu PLAY, W9 für G5 | SEQ kurz | W13 |

3. Alle Tasten loslassen und **SEL** drücken. Auf SELECT 1 mit dem SELECT-Regler zu **MELODY** gehen. Ein leeres Kit genügt. Die Melodie braucht keine Kick.
4. **PLAY** startet den Transport. **ALGO** wählt nacheinander Echo, Lift und Reply für zwei, vier und acht Takte. Für den ersten Versuch ab `2 bars Echo` zweimal nach rechts auf `2 bars Reply` drehen. Bei laufendem Transport kündigt **NEXT BAR** die nächste Eins an. Zum Vergleich beide Takte hören. **Bei 0.4.55 mit SEL warten, bis NEXT BAR verschwindet.** Sonst können einzelne Töne der gewählten Antwort vor der Eins erklingen.
5. **HOME** verwirft die Vorschau. **SEL** übernimmt die gewählte Phrase in ein freies Pattern derselben Spur. **HOME + REC** holt die vorige Auswahl zurück. **HOME + PLAY** wählt die Kopie erneut. Beide Patterns bleiben erhalten. **SAVE** sichert das Projekt.

### Was du hörst

| Auswahl | Antwort auf C5 E5 E5 G5 in C-Dur bei zwei Takten |
|---|---|
| Echo | Dieselbe Folge, leiser gespielt |
| Lift | D5 F5 F5 G5. Aufwärts in der Conductor-Skala, am Schluss zurück zum letzten Zielton |
| Reply | G5 E5 E5 C5. Wenn die letzten zwei Steps frei sind, kommt der erste Ton eine Achtel später |

In ungeraden Takten kehrt das Original zurück. Auf vier oder acht Takten verändert sich die Antwort. Lift geht in Takt vier zwei Stufen nach oben. Reply geht dort eine Stufe tiefer, in Takt sechs eine höher. Das Ende der letzten Antwort bei mehreren Ausgangstönen hat Vorrang. Der Builder verwendet die Tonart und die Skala bei der Auswahl. Die normale Follow-Einstellung der Spur bestimmt weiterhin, ob die gespielten Noten den Akkordwechseln folgen.

**Mit der Band kombinieren.** Im zweiten Hörbeispiel zuerst Bass und Akkorde einspielen und T5 noch leer lassen. Über GROOVE mit Neo Soul die Begleitung übernehmen. Danach auf T5 den ersten Takt eingeben und MELODY auf `8 bars Reply` drehen. In der Aufnahme folgt T5 dem Conductor mit C, F, G und C über jeweils einen Takt. Die vorhandene GROOVE-Funktion verarbeitet nur ein oder zwei Takte pro beteiligter Stimme. Darum beim Aufbau mit der Begleitung beginnen.

**Grenzen.** Ein Takt mit 16 Steps in 4/4 bei x1, ein Ton pro belegtem Step. Das Ausgangsmotiv kann auf jeder tonalen Spur ohne aktiven Player liegen. REC, Song und ARP ausschalten und vorgemerkte Wechsel abschließen. Für Akkorde, Locks, Bedingungen, Komponenten, längere Patterns und abweichende Loop-Grenzen wird keine Kopie erstellt. Bei voller Bank bleibt das Vorhören möglich. Für eine andere Variante erst mit HOME + REC wieder das eintaktige Motiv auswählen.

Die [Tastenfolge](../tests/scenarios/shroom_melody_keys.xy) ist im Host getestet. Die Aufnahmen kommen aus dem Simulator bei 120 BPM. Für den MP3-Vergleich wurden die drei Solobeispiele um denselben Pegel angehoben und die Enden kurz ausgeblendet.

## Groove-Library · 0.4.54

Derselbe Loop bei 120 BPM im Host-Simulator · [House anhören](spielprobe/groove-054-house.mp3) · [Neo Soul anhören](spielprobe/groove-054-neo-soul.mp3)

Beide Aufnahmen verwenden die Ausgangsnoten aus [shroom_groove.xy](../tests/scenarios/shroom_groove.xy) vor der Zeile `row RHYTHM`. Je vier Takte, gleiche Klänge, gleicher Pegelaufschlag von 17 dB für den MP3-Export, kurze Ausblendung am Ende.

**Erster Versuch auf dem FM-1** · T1 mit einem Kit wählen. Das Pattern darf leer sein. REC und Song ausschalten.
In **Steps** alle Tasten loslassen und **SEL** antippen. Auf **SELECT 1** mit dem SELECT-Regler zu **GROOVE** gehen, direkt unter RHYTHM. Unter Feel gibt es einen gleichnamigen Regler mit einer Zahl. Hier steht ein Name.

1. Ab **1/5 Kick** den Regler **ALGO** einmal nach links für **5/5 Neo Soul** drehen, zweimal nach links für **4/5 House**. Auf leerem Kit gilt der Hinweis auf die fehlende Kick nur für die ersten drei Varianten.
2. **PLAY** drücken. Die Stile jeweils zwei Takte hören. Mit ALGO wechseln. **NEXT BAR** kündigt den Wechsel zur nächsten Eins an.
3. **HOME** beendet den Vergleich ohne Kopie. Alternativ mit **SEL** den ausgewählten Stil in neue Patterns übernehmen. Dabei bekommt auch T1 ein neues Pattern. Für jede beteiligte Spur muss ein freier Platz vorhanden sein. Fehlt einer, bleibt die ganze Gruppe unverändert. Vorhören geht auch bei voller Bank.
4. **HOME + REC** holt die vorherige Patternwahl zurück. **HOME + PLAY** wählt die Kopien erneut. Beide Fassungen bleiben erhalten. **SAVE** speichert das Projekt.

| Neo Soul bei gestopptem Transport | House für die nächste Eins vorgemerkt |
|---|---|
| ![ALGO auf 5/5 Neo Soul, PLAY zum Anhören](img/groove-054-neo-soul.png) | ![ALGO auf 4/5 House, NEXT BAR unten links](img/groove-054-house.png) |

| Was du hörst | House | Neo Soul |
|---|---|---|
| Kit | Kick auf jedem Viertel, Hat dazwischen | Synkopierte Kick, etwas spätere Snare, leise Zwischenschläge |
| Bass | Gegen die Kick, mit Variation am Ende von Takt zwei | Teilweise mit der Kick, teilweise vorgezogen oder versetzt |
| Akkorde | Kurze Schläge in den Lücken | Längere Schläge mit kleinen Verzögerungen |
| Lead und Keys oder Arp | Ruf im ersten Takt, Antwort im zweiten | Anderes Ruf- und Antwortmuster mit weicheren Zwischentönen |

**Dein Material** · Die ersten drei Kitplätze übernehmen Kick, Snare und Hat. Andere Percussion bleibt auf ihren Steps. Treffen mehrere Sounds auf einem Step zusammen, teilen sie sich Anschlagstärke und Zeitversatz. Bei eigenen Kits zählt die Platznummer, unabhängig vom geladenen Sound. Die schwarzen Tasten zeigen die Gruppe. Weiß zeigt das Bassraster oder ohne Bass das Kit.

Für den Vergleich mit der ganzen Band zuerst eigene Basstöne, Akkorde und ein kurzes Motiv setzen. Der Stil verteilt die vorhandenen Töne und Griffe in ihrer Reihenfolge neu und wiederholt sie bei Bedarf. Er übernimmt Tempo, Instrumente, Rollen und die bisherige Harmonie. Der Conductor und der Arpeggiator arbeiten weiter. Ohne Noten auf den anderen Spuren hörst du nur das Kit. Pads ohne Arp bleiben unverändert.

**Grenzen** · Leeres Kit-Pattern bedeutet ein ausgewähltes Pattern auf T1, kein Strich in der Scene. Einfache 16 oder 32 Steps, volle Takte, 4/4 bei x1, keine Locks, Bedingungen, Komponenten oder Zufallswiedergabe auf den beteiligten Spuren. Vorher vorgemerkte Wechsel abschließen. Für einen eigenen Beat mit unveränderter Kick die drei bisherigen Varianten wählen.

## Kick, Space und Answer · seit 0.4.51

[Anhören und ausprobieren](https://heiah.github.io/HeiaH-Shroom/wegweiser.html#10-0-0) · [Einbau im Songkurs](https://heiah.github.io/HeiaH-Shroom/wegweiser.html#6-5-6)

1. T1 mit Kit und Kick belegen und mindestens eine Bass-Spur mit Noten füllen. Optional Chords, Lead, Keys oder einen Arpeggiator ergänzen. Für den ersten Versuch einfache Steps in 4/4 mit x1 und einem oder zwei vollen Takten verwenden. Keine Locks, Bedingungen oder Komponenten. REC und Song aus, keine vorgemerkten Wechsel.
2. In Steps alle Tasten loslassen, SEL antippen. Auf SELECT 1 mit SELECT eine Zeile unter RHYTHM zu GROOVE drehen. Hier steht ein Variantenname. Unter Feel heißt auch der Regler für das Timing GROOVE. Dort steht eine Zahl. PLAY startet bei Bedarf den Transport. Die schwarzen Tasten markieren die Gruppe, die weißen das Bassraster.
3. Die ersten drei ALGO-Positionen sind Kick, Space und Answer. Im laufenden Loop kommt der Wechsel zur nächsten Eins. Bass orientiert sich am Kit, Akkordschläge suchen Lücken. Lead ruft im ersten Takt, Keys oder Arp antworten im zweiten. Eine Bassrolle behält auch mit Arp die Bassaufgabe. Leere Spuren werden übersprungen.
4. HOME kehrt ohne Eintrag zum bisherigen Loop zurück. Das funktioniert selbst bei voller Bank. SEL übernimmt die ganze Begleitung, wenn für jede beteiligte Spur ein freies Pattern und insgesamt genug Platz vorhanden sind. Die Drums bleiben erhalten.
5. HOME + REC bzw. HOME + PLAY wechseln zwischen alter und neuer Auswahl. Beide Fassungen bleiben im Projekt. SAVE sichert sie.

Für eine einzelne Spur weiterhin RHYTHM wählen. Die ursprünglichen Versuche ab 0.4.32 sind unten als Hintergrund beschrieben.

## Der musikalische Zusammenhang

Eine Basslinie enthält verschiedene Entscheidungen. Welcher Ton gehört zum Akkord? Greift er mit der Kick an, lässt er Raum oder antwortet er ihr? Wie lange klingt er? Dieselben Fragen stellen sich bei einer Melodie oder einem Arpeggio. Deshalb bleiben Tonhöhe, Anschlag, Dauer und Klang getrennt. Der hörbare Vergleich verwendet dieselben Ausgangstöne und dasselbe Tempo. Die Beispiele sind eigene Übungen.

| Ich möchte … | Einstieg | Ergebnis und Grenze |
|---|---|---|
| meinen Klang finden | HOME + W4, K1 bis K4 | Rollen und Vergleich aus 0.4.31. Ein Rollenwechsel ist keine neue Begleitspur. |
| eine zweite Fassung erzeugen | Steps, Tasten loslassen, SEL, mit SELECT zu RHYTHM unter DOUBLE PATTERN, ALGO wählen, SEL | Ein freies Pattern auf derselben Spur. Die Auswahl davor ändert nichts. HOME bricht ab. |
| den Bass an meinen Beat anpassen | T2, RHYTHM, Kick / Space / Answer | Liest das aktuelle T1-Kit einmal. Spätere Drum-Änderungen erfordern eine neue Variante. |
| die Melodie ausarbeiten | T5, RHYTHM, Figure | Ergänzt einige Zwischenräume mit Stufen der aktuellen Conductor-Skala. Die Zieltöne kommen vom Spieler. |
| einen Arpeggio-Rhythmus hören | ARP einschalten, mit SELECT zu Hold, K3 RHYTHM | Laufende Maske pro Spur. Off führt zur normalen Spielweise. |
| eine Kadenz oder Folge anhören | HOME + W2, K1 Forms, K2 Folge, K3 Farbe, K4 Dauer, PRESETS Tonart | W16 hört im Stopp einzeln vor. W9 hängt an, W10 ersetzt, W13 startet eine Folge, W14 die Kette und W15 beendet die Harmonie. |

**Vergleichen.** Bei laufendem Transport den Taktwechsel abwarten. Direkt danach in derselben Szene HOME + REC für die Vorlage, HOME + PLAY für die Variante. Undo wechselt die Auswahl. Beide Pattern bleiben gespeichert, auch nach dem Rücksprung ist der Platz belegt. SAVE sichert das Projekt. Es gibt acht Patterns pro Spur. Bei weiterem Probieren kann der Vorrat schnell erschöpft sein.

## Drei Basslinien zu einem Beat

4/4, 16 Steps, REC aus. Kick auf 1, 4, 7, 10, 15. Snare auf 5 und 13. Hi-Hat auf 3 und 11. Kurze A2 und E3 auf T2. Jeweils von derselben Vorlage starten.

| Variante | Bassanschläge im ersten Takt | Was man hört |
|---|---|---|
| Kick | 1, 4, 7, 10, 15 | Alle fünf Kick-Anschläge einschließlich der Sechzehntel. A und E wechseln fortlaufend, daher beginnt Takt zwei mit E. |
| Space | 1, 10 | Nur die erste Kick jedes halben Taktes. Die Lücke lässt dem Schlagzeug Platz. Die Noten werden dabei nicht automatisch länger. |
| Answer | 1, 3, 9, 12 | Die Eins bleibt gemeinsam, wenn dort eine Kick liegt. Sonst antwortet der Bass zwei Steps nach einer Kick, wenn weder im Zwischenschritt noch am Ziel eine Kick oder Snare steht. Hi-Hats bleiben frei. |

Das ist ein SHROOM-Entwurf aus dem Zusammenspiel von Bass, Kick, Backbeat und Unterteilung. Diese drei Algorithmen stammen nicht wörtlich aus einem Buch. T1 wird über Kit-Tasten 1 und 2 gelesen, nicht über Audioerkennung. Verschobene Drum-Anschläge, die tatsächliche Hüllkurve des Sounds und eine spätere Stummschaltung sind keine Eingaben. Die Basislängen beider Schleifen müssen ineinander aufgehen. Bei unpassenden Schleifen oder fehlender Kick wird nichts geschrieben. Für einen klaren Vergleich Smart Bass auf der Zielspur ausschalten.

## Figur statt Zufall

In C-Dur in T5 auf Step 1, 5, 9, 13 jeweils kurz C5, E5, E5, G5 schreiben. Figure ergibt auf den Achteln **C5 D5 E5 F5 E5 F5 G5 –**. D verbindet C mit E. Das erste F geht zum E zurück, das zweite führt weiter zum G. Der größere Sprung von G zurück zu C bleibt frei.

Die Anker müssen auf zwei aufeinanderfolgenden Vierteln liegen, einzeln, unverschoben und in der aktuellen Skala. Die drei Schritte dazwischen müssen frei sein. Die linke Note darf höchstens eine Achtel lang sein. Zwei Stufen Abstand ergeben eine Durchgangsnote, Wiederholung einen oberen Nachbarn. Das gilt auch über die Loop-Grenze. Der Zusatz klingt anderthalb Steps und hat rund drei Viertel der Anschlagstärke. Die Spielrichtung abwärts, Akkorde, lange Noten und belegte Zwischenräume werden im Test unterschieden. Es ist keine automatische Harmonisierung und keine Prüfung aller gleichzeitig klingenden Stimmen.

## Rhythmus für alle Instrumente

Die beiden Gruppen zeigen je acht Achtel. `x` ist ein Anschlag, `.` bedeutet kein neuer Anschlag. Eine Note darf weiterklingen. In der Vorschau stehen W1–W8 für Takt eins und W9–W16 für Takt zwei. Die hellsten Tasten markieren die letzten Anschläge vor einer Lücke, einschließlich der Grenze zurück zur Eins. Für die T1-bezogenen Verfahren fasst das Licht zwei Sechzehntel zusammen. Die tatsächlichen Steps können feiner sein.

| Wahl | Takt 1 | Takt 2 | Zweck |
|---|---|---|---|
| Son 23 | `..x.x...` | `x..x..x.` | zwei Anschläge, dann drei |
| Son 32 | `x..x..x.` | `..x.x...` | umgekehrte Richtung |
| Tres | `x..x..x.` | `x..x..x.` | 3+3+2 im binären Raster |
| Bossa | `x..x..x.` | `..x..x..` | veränderte zweite Hälfte |
| Stops | `..x.x..x` | `...x..x.` | ausgewählte Gruppenenden |
| Hook | `.xx.x..x` | `..xx..x.` | Auftakt und Wiedererkennung |
| Reply | `....xx..` | `.x....x.` | späte Antwort |
| Skip | `x.x...x.` | `x..xx.x.` | Lücken und Doppelanschlag |
| Back | `..x...x.` | `..x...x.` | zwei und vier |
| Offbeat | `.x.x.x.x` | `.x.x.x.x` | die Und-Zählzeiten |
| Beat | `x.x.x.x.` | `x.x.x.x.` | vier Viertel |
| Run | `x.xx..xx` | `..xx.xxx` | dichterer Abschluss |

**Pattern.** Nichtleere Quellsteps werden der Reihe nach gelesen. Ein Akkord bleibt zusammen. Bei mehr Anschlägen beginnt die Folge wieder von vorn, bei weniger kommt nur ihr Anfang zum Einsatz. Länge, Velocity und Nudge wandern mit. Ohne Vorlage auf einer tonalen Spur dient die aktuelle W5-Note als Ausgangston. Im Kit ändert sich der gewählte Klang. Bei gemeinsam belegten Steps bleibt die vorhandene gemeinsame Dynamik maßgeblich.

**ARP.** Die zwölf Figuren laufen mit 16 ARP-Impulsen. Bei 1/8 in 4/4 sind es zwei Takte, bei 1/16 einer. Eine Pause verbraucht keinen Akkordton. Die gewählte Rate ist entscheidend. 3+3+2 ist keine Triolenquantisierung. Off und die zwölf Masken belegen die oberen fünf Bits von `trk.rsv[1]`. Die unteren drei bleiben für das WEAVE-Pattern.

**Pull 23 und Pull 32.** Vorhandene Anschläge werden selektiv vorgezogen. Auf der Zweierseite kann die Eins ein Viertel nach vorn rücken, auf der Dreierseite die Eins oder Drei ein Achtel. Seltener besetzte Gruppenenden werden zusätzlich geprüft. Belegte Wege einschließlich dazwischenliegender Sechzehntel blockieren die Bewegung. Die zweite Richtung vertauscht die beiden Hälften. Am Loop-Anfang kann eine Note am Ende landen.

**Schutz und Grenzen.** Ein voller Takt wird auf zwei erweitert. Ansonsten braucht es gerade Taktzahlen bis 16, 4/4, ×1 und den vollen Loop. REC, fehlendes Pattern, gehaltene Steps, ein noch ausstehender Wechsel, Locks, eigene Kit-Längen, Bedingungen oder Step-Tricks können die Bearbeitung blockieren. Szenenreferenzen, WEAVE und reine Automations-Patterns werden bei der Suche nach einem freien Ziel berücksichtigt. Kein automatisches Löschen. Für Shuffle, echte 12/8-Figuren, Arrangement, Modulation oder beliebige Taktarten besteht kein allgemeiner Rhythmusgenerator.

## Acht zusätzliche Folgen

Die bisherigen 27 Harmony-IDs bleiben erhalten. Forms fügt 27–34 in dieser Reihenfolge an. K3 auf Orig. Gleiche Basstöne in Standard und Rag machen die Wirkung der Zwischendominanten hörbar.

| Auswahl | Beispiel mit Grundton C |
|---|---|
| Vamp | C – Am |
| Doo Wop | C – Am – F – G |
| Standard | Cmaj7 – Am7 – Dm7 – G7 |
| Rag | C – A7 – D7 – G7 |
| Lydian | C – D – F – C |
| Ballad | C – Em – F – G |
| Blues 8 | C7 C7 F7 F7 · C7 G7 C7 G7 |
| Minor 12 | Cm7 ×4 · Fm7 ×2 Cm7 ×2 · Gm7 Fm7 Cm7 Cm7 |

Die Längen 8 und 12 gelten bei K4 Bar. Die Folge Lydian bezeichnet die Farbe der großen II. Der F-Dur-Akkord verlässt reines C-Lydisch. Das Modell kennt weder alle Stilmerkmale noch freie Akkorddauern pro Eintrag. Eine einzelne Zwischendominante ändert nicht automatisch die Projekttonart.

## Quellcode und wiederholbare Tests

| Quellcommit | Inhalt | Wiederholbare Probe |
|---|---|---|
| `2cb081e` | `app/shroom_rhythm.c`, `app/seq/shroom_rhythm.h`, Einbindung in UI und Sequencer, eigener Undo-Typ | `tests/scenarios/shroom_rhythm.xy`, `tests/host/shroom_rhythm_probe.c`, Lane-Prüfung einschließlich Slice-Daten |
| `96a6b7e` | `app/seq/harmony.c`, Harmony-Auswahl und Grenzen | `shroom_forms.xy`, `shroom_rhythm_song.xy`, 10 Takte bei 120 BPM |
| `d5c127d` | T1-Kit als Quelle für drei Bassvarianten | `shroom_pair.xy`, 6 Takte |
| `2f5cf77` | Figure mit unveränderten Zielnoten, Tests für Rücksprung und Sperren | `shroom_figure.xy`, 4 Takte |

Die letzten drei Zeilen verwenden ebenfalls `tests/scenarios/`. Die privaten Hörbeispiele stammen vom Host und liegen in der lokalen Sicherung unter `docs/spielprobe/` als rhythm-0432.mp3, pair-0432.mp3 und figure-0432.mp3. Im privaten Wegweiser führen die Pfade `#2-6-0`, `#2-7-0`, `#2-8-0` und `#3-9-0` zu Band, Kick, Melodie und Forms. Im öffentlichen Wegweiser der 0.4.31 fehlen diese Kapitel.

| Build F7151942 | Freier Flash | Freies SRAM | SHA-256 der FWSC |
|---|---:|---:|---|
| Standard 10000432 | 8296 B | 34776 B | `58c3c0ad31ccf45a36ced4821b0bf264ab39d5fd5dd4107054ff69a46a88b0de` |
| m-card 16000432 | 10304 B | 34496 B | `f4b9f0592bacfc476b41e3ad2bc764a0ea249a5cc1063698d0e3f416c061018f` |

Bei der m-card-Probe muss die Slice-Spur auf ein Kartensample zeigen. Die Standard-Testbank allein führte zu falschen Fehlern. Mit einer simulierten Karte und pad.wav blieben neun Slice-Punkte einschließlich Position 41343 erhalten. Ein Test am physischen FM-1 ist davon unabhängig.

**Offene Arbeit.** Weniger Menüsuche, Vorschau ohne Patternverbrauch, nachvollziehbarer Rückweg, klare Kennzeichnung von Kopie und laufender Verknüpfung. Vor neuen Stilpaketen die drei Bassantworten bei laufendem und pausiertem Transport vergleichen. Die Hilfen müssen den Klang des geladenen Projekts bewahren, wenn sie später optional werden.

## Was tatsächlich geprüft ist

Die lokale Gesamtsuite für die Firmwarequelle `2f5cf77` meldete 272 bestandene Prüfungen einschließlich der fünf neuen Szenarien. Zwei optionale Vergleiche entfielen. Für die barrierefreie Slices-Seite fehlte die separate axe-core-Umgebung, für den DSP-Hash eine vorher gesicherte Referenz. Der erste Durchlauf während der Entwicklung hatte zwei neu eingeführte Schleifen über die Automationsspuren beanstandet. Nach Prüfung des reservierten Slice-Typs und einem Fall mit gemischten Kit- und Schnittdaten liefen alle 70 geprüften Stellen durch.

Das Paket wurde mit dem vorhandenen Werkzeug für Standard und m-card erstellt. Die eingebetteten Pakete wurden gegen die FWSC-Dateien verglichen. Chromium startete beide Installerseiten und den Webemulator. Die private Mindmap umfasst 45 Wege mit 218 Schritten und 95 Displaybildern. Beim Ergänzen von Forms hatte sich der erste Abzweig zur Mollkadenz verschoben. Die Reihenfolge ist wiederhergestellt und die Navigation bei 390 und 1360 Pixeln geprüft. Das belegt die Erreichbarkeit der Wege, nicht ihre Verständlichkeit für neue Spieler.
