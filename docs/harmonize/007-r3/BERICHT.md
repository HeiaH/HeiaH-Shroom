# SHROOM NEXT · 007-R3 · Die Terz im OPEN-Vorschlag

**Vergleich zur Prüfung, keine Auswahl oder Freigabe.** Die Arbeitsumgebung war vorhanden. Der isolierte Nachbau von `5c7e887` erzeugt wieder `7567FEF2`, einschließlich eines bytegleichen Standard-ELF. Alle drei Varianten halten die 8-KiB-Flash-Reserve. Keine schützt vor einer langen Terz auf einer zweiten, gleichzeitig spielenden Bassspur, solange nur die Melodiespur analysiert wird.

Zum Durchsehen [Vergleich.html](Vergleich.html) lokal öffnen. Die Seite läuft offline und enthält die 88 Hauptfälle sowie zwei Beispiele mit identischen Tonhöhen und unterschiedlich langer erster Note. Die Messdaten liegen auch als [CSV](summary.csv) vor. Den Aufbau erläutert die [Lesehilfe](LESEHILFE.md).

## Was die drei Regeln bewirken

| Stand | Geprüfte Regel in OPEN | Wo sie an Grenzen stößt |
|---|---|---|
| R2 | Ab Gewicht 6 pro kleiner oder großer Terz ist die Stufe gesperrt. | Der kurze aufgelöste Vorhalt trifft die gleiche Sperre wie ein langer Reibungston. |
| [A](diffs/A.patch) | An dieser Schwelle 32 Punkte abziehen. | Lässt selbst stark gehaltene Terzen zu. Das verändert auch die gewählte Folge in einem vorhandenen Bassmotiv. |
| [B](diffs/B.patch) | Sperren bei Einzelspitze ≥ 10 oder Summe beider Terzarten ≥ 12. Sonst 32 Punkte Abzug bei Summe ≥ 6 oder bei mehreren Beiträgen ab Summe 4. | Zwei leichte Wiederholungen und vier kurze werden abgewertet. Die Abfolge der Noten spielt dabei keine Rolle. Auch ein E nach einer Pause ist zugelassen. |
| [C](diffs/C.patch) | R2 mit Ausnahme für die Quarte am Fensteranfang und die direkt anschließende einzige leichte Terz bis Gewicht 6. Dann 32 Punkte Abzug. Keine Ausnahme für eine Bassquelle. | Erkennt den unmittelbaren Übergang. Sperrt auch zwei leichte Achtel und die verspätete Auflösung nach Pause. |

32, 6, 10 und 12 sind Versuchsparameter. Bei allen vier Ständen schließt die bestehende Formprüfung Akkorde ohne sus4 aus. Eine gesperrte Stufe erhält −4096. Die Suche kann dann immer noch eine andere Stufe wählen. Erst wenn in mindestens einem Fenster alle Stufen gesperrt sind oder das ganze Pattern kein Gewicht liefert, entfällt hier OPEN.

## Die entscheidenden Fälle

Lokale Scores für **Csus4 im ersten Takt**. Getestet wurde ein zweitaktiges Pattern in C-Dur mit 16 Schritten pro Takt. „Zu“ entspricht −4096. Die Spalten „Summe“ und „Spitze“ beziehen sich auf die beiden möglichen Terzen dieser Stufe. Die Spalte „vorher“ enthält bereits die normale Bewertung von Akkordtönen und Reibungen.

| Eingabe | Summe | Spitze | Vorher | R2 | A | B | C |
|---|---:|---:|---:|---:|---:|---:|---:|
| Leichter Durchgang | 1 | 1 | 97 | 97 | 97 | 97 | 97 |
| F ab 0, E direkt ab 4 | 6 | 6 | 64 | zu | 32 | 32 | 32 |
| F ab 0, E auf Schlag 4 ab 12 | 6 | 6 | 64 | zu | 32 | 32 | zu |
| F ab 0, E ab 4 für vier Schritte | 10 | 10 | 46 | zu | 14 | zu | zu |
| Zwei leichte Achtel | 8 | 4 | −41 | zu | −73 | −73 | zu |
| Vier leichte Sechzehntel | 4 | 1 | −41 | −41 | −41 | −73 | −41 |
| Drei leichte Achtel | 12 | 4 | −41 | zu | −73 | zu | zu |
| E einen Takt oder über beide Takte | 38 | 38 | −41 | zu | −73 | zu | zu |
| E als gewählte Bassquelle | 38 | 38 | −101 | zu | −133 | zu | zu |
| C als Lead, E nur auf T2 | 0 | 0 | 109 | 109 | 109 | 109 | 109 |
| F ohne Terz | 0 | 0 | 109 | 109 | 109 | 109 | 109 |
| C, G, D ohne Terz | 0 | 0 | 92 | 92 | 92 | 92 | 92 |

**Schritt 4 und Schlag 4 sind zwei verschiedene Eingaben.** Bei Zählung ab Index 0 fällt Schrittindex 4 auf den zweiten Viertelschlag. Für beide Lesarten wiegt das E 6. Die Unterscheidung ist für C entscheidend. Im Eintaktmuster gelten zwei halbtaktige Fenster. Eine dort über das ganze erste Fenster gehaltene Terz wiegt 22. In a-Moll wurde D→C geprüft.

**Akkordzulassung und Wiedergabe.** Beim einfachen F→E gewinnen in allen vier Ständen Fsus4 → Csus4 mit 163 Punkten. OPEN liegt im Vergleich hinter TURN (242) und SIMPLE (181). Auf der ersten Stufe ändert sich durch das Veto also zunächst nur die Auswahlmöglichkeit. Am vorhandenen viertaktigen Beispiel „Terz im Bass“ ist die Wirksamkeit von A hörrelevant. Im dritten Takt liegt ein langes B unter Gsus4 (Gewicht 20). A wählt dort Gsus4 mit lokal −41 statt des Dsus4 aus R2, B und C. Der OPEN-Gesamtscore steigt von 160 auf 165. Das ist anhand der Akkorddaten und des geänderten Host-Audios nachweisbar. Ein musikalisches Werturteil ist damit offen.

### Wann der Vorhalt wirklich den gespielten Akkord verändert

In 756 synthetischen Paaren wurde nur das erste F gekürzt. Im ersten Durchlauf schließt E direkt an, im zweiten liegen zwei Sechzehntel Pause dazwischen. Die restliche Phrase ist pro Paar gleich. Die Zahlen sind keine Häufigkeiten aus realen Songs.

| Erstes Fenster mit gewähltem Csus4 | R2 | A | B | C |
|---|---:|---:|---:|---:|
| F → E direkt, von 756 | 0 | 180 | 180 | 180 |
| F → Pause → E, von 756 | 0 | 144 | 144 | 0 |

Im Beispiel `pair-0001` folgen auf F als Viertel und E als Achtel ein kurzes C und im zweiten Takt ein langes D. R2 liefert Fsus4 → Gsus4. Alle drei Varianten liefern Csus4 → Gsus4. Im gepaarten Fall `pair-0757` kehrt nur C zur R2-Wahl zurück. Die separaten Hostproben in `tests/*-wiring.log` prüfen Grundton und Akkordform während F und während E, beide gehaltenen Spuren sowie das Ende der Vorschau.

## Noch offene Abnahmepunkte

1. **Welche Spur muss die Sperre schützen?** In `app/shroom_harmonize.c` von R2 wählen Zeilen 143–150 genau ein Pattern mit `tpat(t)`. Die Messung bestätigt das. T2 mit C oder mit E ergibt bei gleichbleibendem C auf T5 jeweils Csus4. T2 und T5 sind dabei gleichzeitig aktiv. Falls der Auftrag eine zweite Spur zwingend einschließt, verfehlen alle drei Varianten Fall 5. Für die ausgewählte Bassquelle erfüllen B und C das Sperrkriterium.
2. **Ist ein zeitlicher Zusammenhang Pflicht?** B erfüllt die vorgegebenen kurzen und wiederholten Gewichte auf der gewählten Quelle. C trennt Pause und direkte Auflösung, scheitert aber an den zwei leichten Achteln. Für die lange Auflösung mit Gewicht 10 bleibt die Entscheidung offen. A und C geben den vier Sechzehnteln keinen zusätzlichen Abzug gegenüber dem vorhandenen negativen Grundscore.
3. **Was soll bei einem leeren Fenster passieren?** Ein einzelnes leeres Fenster wird in allen Ständen harmonisch ergänzt, solange ein anderes Fenster Gewicht hat. Falls bereits ein leeres Fenster OPEN unterdrücken soll, erfüllt kein Stand diese Forderung. Ein komplett leeres Pattern liefert keine Folge. Der Test `07-tied` verschiebt die Terz an der inneren Taktgrenze ins zweite Fenster, mit Gewicht 16. Ein einziger entsprechender Auftakt am Loop-Ende (`07-loop-tie`) geht dagegen bei allen vier Stilen schon in R2 verloren. Der Scan in Zeilen 48–63 überspringt ihn im letzten Fenster und zieht ihn nicht ins erste zurück. Diese Stelle wurde nicht verändert.
4. **Alle Stufen gesperrt.** In der monophonen dichten Linie `07-dense` entfällt OPEN in R2 und C. A und B lassen wieder Kandidaten zu. Im ausdrücklich getrennten Stresstest `07-saturate` mit überlappenden Längen entfällt OPEN auch in B. A kann anhand von Terzen allein keinen vollständigen Ausschluss mehr erzeugen. Bei tatsächlich fehlenden Vorschlägen blieben in den geprüften Abläufen keine aktiven Vorschauakkorde oder hängenden MIDI-Noten zurück.
5. **Welche Bytegleichheit gilt?** Die acht terzfreien Kontrollen liefern identische gewählte OPEN-Blöcke und Voicings. Die Berechnung verworfener Alternativen kann abweichen, weil z. B. ein F für Csus4 die Quarte und für Dsus4 eine Terz ist. Unter den acht Kontrollen unterscheiden sich interne OPEN-Bewertungen bei A in acht, bei B in zwei und bei C in keinem Fall. Das ist in `paths.csv` als `identical_R2_trace` getrennt von `same_block_voicing_R2` protokolliert.

## Flash und SRAM

| Standard | Build-ID | App | .text gesamt | Δ .text | Δ .rodata | Frei | Über 8.192 | hz_solve |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| R2 | 7567FEF2 | 589.368 | 575.136 | 0 | 0 | 8.580 | 388 | 1.306 |
| A | 15D9C77F | 589.376 | 575.144 | +8 | 0 | 8.572 | 380 | 1.312 |
| B | 4E22DDF9 | 589.428 | 575.196 | +60 | 0 | 8.520 | 328 | 1.366 |
| C | CD2454EB | 589.540 | 575.308 | +172 | 0 | 8.408 | 216 | 1.478 |

Alle Angaben in Byte. Die Ausgangssektion .text enthält in jedem Stand 52.493 Byte .rodata und 7 Byte Ausrichtung. Der Bootblock belegt weitere 14.232 Byte. `hz_offer` bleibt bei 618 Byte, `pts` bei 48 Byte. Für A beträgt die Differenz der Gesamtgröße 8 Byte, die einzelne Funktion wächst um 6. Statisches SRAM frei jeweils 15.344 Byte. Das ist keine Messung des maximalen Stackverbrauchs. B legt im C-Code ein lokales Feld mit 12 Byte an.

Der Stopp bei weniger als 8.192 freien Byte wurde in keinem Messlauf ausgelöst. Die ältere Kostengrenze für ganz 007 ist separat zu betrachten. Gegen den archivierten Stand vor 007 (586.728 Byte, A787FAF2) kosten R2, A, B, C insgesamt 2.640, 2.648, 2.700 und 2.812 Byte. Schon R2 liegt über der ursprünglich diskutierten 2-KB-Grenze. Das ist keine Freigabe dieses Mehrbedarfs.

Alle Messungen betreffen Standard. In den Build-Logs stehen dieselben vier Compilerwarnungen wie im Referenzlauf. Der Export ohne Git-Metadaten wird vom Versionswerkzeug als ungeprüft bezeichnet. Die Identität wurde über den Git-Baum, die Dateihashes, das archivierte ELF und eine bytegleiche erneute Verlinkung mit Map geprüft.

## Prüfprotokoll

- Für 88 Hauptfälle sind alle Fenster, Stufen und Stile erfasst. Der instrumentierte C-Scorer und der unveränderte Rechenweg des jeweiligen Stands ergeben identische Blöcke und Voicings. Die Kontrollrechnung aller 240.423 zulässigen Pfade bestätigt die gewählten Maxima einschließlich der Loop-Naht. Sie prüft die Pfadsuche anhand der lokalen Scores. Die musikalische Richtigkeit der Gewichte bleibt eine eigene Frage.
- In den 1.512 Zusatzfällen und den 88 Hauptfällen blieben die Rechenspuren von SIMPLE, SOUL und TURN identisch zu R2. In der Hauptreihe wurde TURN pro Stand in 15 Fällen als Dublette von SIMPLE unterdrückt. Die Deduplizierung ist unverändert. Der Rang in der Auswertung dient zum Vergleich, die Firmware bestimmt daraus keinen automatischen Sieger.
- Je Variante blieben 264 von 264 Übernahmeversuchen der drei anderen Stile und alle acht terzfreien OPEN-Kontrollen gegenüber R2 bytegleich. Geprüft wurden Speicherabbild, gerenderte WAV-Datei und MIDI-Protokoll. Über alle 88 OPEN-Fälle änderten sich diese drei Ausgaben bei A fünfmal, bei B zweimal und bei C in keinem der Fälle. Die Zusatzpaare zeigen, warum auch C musikalisch einen Unterschied machen kann.
- Die gezielten Hostläufe ergeben 380 Prüfungen für R2, 376 für A, 378 für B und 380 für C. Alle 1.514 bestanden. Enthalten sind jeweils 352 Übernahmeversuche und 24 Abbrüche. Weitere Fälle prüfen das Zurückziehen einer gültigen Vorschau beim Wechsel auf einen nicht verfügbaren OPEN-Vorschlag. Deren Anzahl hängt von den tatsächlich gesperrten Folgen ab. Dazu kommen vier Wiedergabeproben je Stand, insgesamt 16.
- Die 1.603 DSP-Fingerabdrücke sind je Stand identisch zur Referenz aus dem 0.4.55-Testarchiv und zum neuen R2-Durchlauf. Das schützt die geprüften Klangerzeuger vor unbeabsichtigten Änderungen. Geänderte OPEN-Akkorde dürfen selbstverständlich andere Audioausgaben erzeugen.
- Die reguläre App-Testsuite umfasst 301 Gruppen. Davon liefen 27 gemeinsame Prüfungen einmal, 274 je Variante, einschließlich 240 Szenarien. Pro Variante kamen zwei weitere Webtests nach dem WASM-Build hinzu. Das Endergebnis ist für A, B und C grün. Die Übersicht steht in [tests/overview.log](tests/overview.log), der Einzelnachweis in [tests/groups.csv](tests/groups.csv).
- Beim ersten C-Lauf waren vier technische Fehler aufgetreten. Für den Webexport hatte der Platz sparende Testtreiber zwei Eingaben zu früh gelöscht. Beim Erzeugen der Bild- und Audiodaten wurde der temporäre Speicher voll. Nach Korrektur der Aufräumlogik liefen alle 15 betroffenen und abhängigen Gruppen mit demselben C-Host und erneuertem C-Webbuild durch. Die ursprünglichen Fehlläufe sind in `tests/C.log` enthalten, die Wiederholung in `tests/C-retry.log`. Keine Änderung an der Variante oder an den Testanforderungen.

## Übergabe

Alle Diffs gelten einzeln gegen den lokalen Laborstand `5c7e887`. Die acht geänderten Dateien lassen sich auch mit dem in `4bf6d01` hinterlegten `docs/harmonize/007-loop.patch` auf `636b3f4` bytegleich herstellen. Die Nachweise stehen in [measure/diff-audit.log](measure/diff-audit.log). Nur die isolierte Kopie diente für Builds und Tests. Ihr Quelltext steht wieder auf R2. Es gab keine Downloads, Installationen, Commits, Pushes, Veröffentlichung oder Gerätezugriffe.

Die Messergebnisse entscheiden weder die musikalischen Schwellen noch die Frage, ob HARMONIZE weitere Spuren auswerten soll. Der Hörtest mit Pad und Pluck, FM-1-Hardware, m-card und Speicheroptimierung bleiben ausgenommen. **008 bleibt wegen der ungeklärten Downgrade-Verluste blockiert.**
