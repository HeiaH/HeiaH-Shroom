# 007 · HARMONIZE B und der Auftakt vor der Eins

**Aktuell** · [0.4.57 Standard zum privaten FM-1-Test freigegeben](release-standard/README.md). HeiaH hat 2.660 B genehmigt. Die folgenden Messungen dokumentieren die Vorprüfung. Für m-card gibt es weiterhin nur den Messstand.

**Prüfstand vom 21.12.2026.** Der [Zusatzpatch](loop.patch) auf [Variante B](../007-b-057/README.md) korrigiert `07-loop-tie` und enthält einen Regressionstest. Bei dieser Vorprüfung lag der aktive Firmwarestand noch bei 0.4.56.

| Messung in Byte | Standard | m-card |
|---|---:|---:|
| Mehrbedarf von B allein | 2.640 | 2.636 |
| zusätzliche Loop-Korrektur | 20 | 16 |
| Mehrbedarf gesamt gegenüber L1 mit gleicher Kennung | **2.660** | **2.652** |
| Flash frei | 9.644 | 12.912 |
| Über 8.192 B Flash-Reserve | **1.452** | **4.720** |
| SRAM frei | 15.376 | 14.840 |

[Messwerte](memory.csv) · [Gerätebuilds, Hashes und Update-Simulation](devices.log) · [Stack](stack.log) · [Vergleiche](comparisons.log) · [Testsuite](suite.log)

## Was sich hörbar ändert

Setzt die einzige Note auf Step 31 eines 32-Step-Loops ein und hält fünf Steps, ließ der bisherige Scorer sie am Ende aus und erfasste sie im ersten Takt nicht. Das Ergebnis war keine angebotene Folge. Bei weiteren Noten kann es eine andere Akkordwahl sein. Im [Test](loop.patch) schlägt SIMPLE jetzt für das übergebundene E die Folge C → Em vor. Der ursprüngliche Ton bleibt erhalten.

Der Scorer betrachtet die letzten beiden Steps als Positionen −2 und −1 des vorigen Durchlaufs. Er liest sie stets über positive Pattern-Indizes. Die vorhandene Prüfung des Notenendes verhindert eine Dopplung. Eine genau auf der Eins endende Note gehört weiter zum alten Fenster. Für den Auftakt mit fünf Steps Dauer ergibt sich im ersten Fenster das Gewicht 16 und im letzten 0. Die OPEN-Schwellen aus B bleiben gleich. Für früher als zwei Steps vorgezogene Töne gilt weiter die alte Logik.

- Die ursprüngliche Fassung verfehlte im neuen Test Vorschau, Übernahme und wieder geladene Folge. Die korrigierte Fassung besteht alle drei Prüfungen.
- 88 Eingaben in vier Stilen. Die 84 Eingaben außerhalb von `07-loop-tie` haben dieselben Bewertungen, Vorschläge und Stimmführungen. Die vier Änderungen betreffen C-Dur und a-Moll mit je einem und zwei Takten.
- 378 Host-Prüfungen bestanden. 16 geänderte Vorschauen und Speicherstände sowie 20 geänderte MIDI-Hashes, davon vier beim Abbruch. Alle Änderungen liegen in diesen vier Eingaben. Zusätzlich 448 Fälle mit unterschiedlichen Längen und 48 Fälle unmittelbar vor, auf und nach der Grenze, jeweils in vier Stilen.
- 304 Gruppen bestanden, alle 302 der L1-Prüfung und die beiden HARMONIZE-Szenarien. Der erste Durchlauf übersprang den Slice-Editor wegen des fehlenden lokalen Verweises auf Playwright und axe-core. Die gleiche Browserprüfung wurde nach Anbindung der vorhandenen Pakete separat bestanden. Der [temporäre Runner](runner.diff) räumt Testdateien nach ihrer letzten Verwendung auf, setzt beim Sanitizertest cc -pipe und führt zwei Webtests nach dem Web-Build erneut aus. Die 1.603 DSP-Hashes stimmen mit der L1-Referenz überein. Der Abgleich einer Testkopie mit 0.4.56 und die simulierten Paketwechsel in beiden Richtungen auf beiden Zielen bestanden.
- Eine ausgewählte Melodiespur wird weiter für sich analysiert. Die Prüfung eines unabhängigen Basses bleibt getrennt. 008 bleibt wegen des Downgrades gesperrt.

## Statische Stackanalyse

Alle Werte in Byte für den korrigierten Stand. Die letzte Spalte gibt den festen Platz laut Linker bzw. Konfiguration an. Die Pfade beginnen am Programmeinstieg und enthalten die aufgerufenen Funktionen. Die drei Stackbereiche sind getrennt zu bewerten.

| Pfad | Standard | m-card | Platz |
|---|---:|---:|---:|
| Hauptstack insgesamt | 5.848 | 10.516 | 12.288 |
| darin längster Pfad über `hz_offer` | 5.024 | 5.872 | 12.288 |
| darin längster Pfad über `hz_solve` | 4.828 | 5.676 | 12.288 |
| Verschachtelte Interrupts einschließlich Fehleranzeige | 6.172 | 6.400 | 7.936 |
| Zweiter Kern, Job einschließlich 20 B Aufrufer | 2.712 | 2.668 | 4.096 |

`hz_offer` und `hz_solve` selbst beanspruchen 68 und 448 B. Ihr längster gemeinsamer Pfad beinhaltet die Akkordberechnung. Der längere Pfad über `hz_offer` allein führt über den Sperrhinweis und die Sprachausgabe.

**m-card bleibt prüfbedürftig.** Der längste Hauptpfad läuft über Projektladen, SFZ-Import und Kartenlesen. Er lässt 1.772 B frei. Für verschachtelte Interrupts bleiben 1.536 B. Die Empfehlung aus `base/tools/stack_depth.py::need` beträgt mindestens 25 % des jeweiligen Verbrauchs oder 1.024 B, je nachdem, was größer ist. Damit fehlen zur Empfehlung am Hauptstack 857 B und beim Interruptstack 64 B. Standard hält beide Empfehlungen ein. Vor einer m-card-Freigabe die tatsächlichen Stackmarken beim Laden eines großen SFZ-Projekts und bei hoher Audiolast am Gerät prüfen. Kein physischer Stackwert wurde hier gemessen.

### Warum das Werkzeug andere Zahlen meldet

Die unveränderte Analyse und die ergänzende Prüfung sind in [stack.log](stack.log) getrennt aufgeführt. Die unveränderte Analyse liefert für die Interrupts nur 5.588 bzw. 5.696 B. Zwei Beobachtungen erklären den Unterschied und die m-card-Warnung.

1. Im Disassembly folgt die niedriger adressierte RAM-Sektion auf Flash. Die Bereichsgrenze einer Sprungtabelle bleibt beim Sektionswechsel aktiv. Dadurch stehen bei 32 Funktionen keine dekodierten Instruktionen im Parsergebnis. Die [Kontrolle](analyse.py) liest die Abschnitte nach Adresse. Nun haben alle Funktionen dekodierte Instruktionen.
2. Auf m-card hält die Analyse des indirekten Aufrufs in `s_note_on` auch `s_note_on` und `r_note_on` für mögliche Ziele. Der erzeugte Code lädt ausschließlich die Adresse von `synth_note_on` in r3, speichert sie bei sp+8, liest sie in r6 und ruft r6 auf. Das Prüfskript kontrolliert diesen Pfad und den einzelnen indirekten Aufruf im optimierten IR vor der Eingrenzung. Es verwirft keine anderen Kanten. Danach meldet die Analyse keine offenen Zyklen. Die Firmware und das Werkzeug in `base` wurden dafür nicht geändert.

Das ist eine statische Abschätzung unter den Annahmen des Werkzeugs. Für den zweiten Kern wurde der Aufrufer von `core2_job` hinzugezählt.

## Zum Nachprüfen

1. In einer Testkopie von [c367787](https://github.com/HeiaH/HeiaH-Shroom/commit/c367787f23e2fffba4ee0ba7b7cb2b3d9d5aa0f5) zuerst [B](../007-b-057/007-B-057.patch), dann [loop.patch](loop.patch) anwenden. Mit `git apply --index --whitespace=error` ergibt sich der Gesamtbaum `2cd50e777da4cd6c80e5be659d7cf7f0f695629c`. Der Messcommit `ab45baf` war lokal auf der früheren Dokumentation aufgebaut. Die Quellen unter `app` und `tests` sind identisch.
2. Die bestehende Toolchain wie im [Messbericht](../007-b-057/README.md) nutzen. Für die Stackanalyse `FM1B_OPT_IR=1` setzen. Vor dem nächsten Build aus dem Repository mit `python3 /pfad/analyse.py app/build app/build/loom.elf` auswerten, bei m-card mit `loom-card.elf`. Die Kontrollbuilds von B mit IR-Ausgabe ergaben dieselben SHA-256 für ELF, App, Ressourcen und FWSC wie ohne IR-Ausgabe.
3. Für [cases.py](cases.py) ein leeres Testverzeichnis mit `src` als Verweis auf die Testkopie bereitstellen. Die jeweilige `app/shroom_harmonize.c` vor und nach dem Zusatzpatch als `B.c` und `tie.c` dort ablegen. Kopien von `cases.json` und `offers.json` aus dem [R3-Archiv](../007-r3/SHROOM-007-R3-5c7e887.zip) in `out/` ablegen. `python3 cases.py` ausführen. Es ergänzt die lokale Angebotstabelle. Für die 378 Prüfungen `out/tests` anlegen und `python3 repro/hostcases.py tie /pfad/loom_host` aus dem Archiv nutzen.
4. [render.py](render.py) mit den drei Pfaden zu den Hosts R2, B und B mit Loop-Korrektur aufrufen. Die [Vorlage](player.html.in) daneben belassen. Benötigt NumPy und ffmpeg. Es entsteht eine eigenständige `listen.html` mit 20 Audioclips. Die ersten beiden Beispiele sind gezielt ausgewählte Unterschiede, C ist eine Nullkontrolle, D und E prüfen die Loop-Korrektur. Alle vier Clips eines Beispiels nutzen dieselbe Verstärkung. Das Hörurteil ist offen.

Den Zeigertabellenversuch erst vor dem Song Builder neu messen. Die [ältere Messung](../l1/README.md) mit 2.488 B weniger Flash und 4.544 B mehr SRAM gilt für Standard vor diesem Stand. Die Ersparnis ist hier nicht eingerechnet.
