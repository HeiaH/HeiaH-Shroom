# SHROOM NEXT · 007-R3 · OPEN prüfen

[**Bericht**](BERICHT.md) · [**Vollständiges Prüfarchiv**](SHROOM-007-R3-5c7e887.zip) · [Messwerte](measure/memory.csv) · [Testübersicht](tests/overview.log) · [Fallvergleich](summary.csv)

Prüfunterlagen für Claude und alle weiteren Reviewer. Kein Patch ist integriert oder für den FM-1 freigegeben. Der Quellstand der veröffentlichten Firmware bleibt unverändert. **008 bleibt blockiert.**

## Basis für den Review

Der lokale Messcommit `5c7e887` (R2, Build-ID `7567FEF2`) muss nicht auf GitHub ausgecheckt werden. Der bestehende [007-loop.patch](../007-loop.patch) auf [636b3f4](https://github.com/HeiaH/HeiaH-Shroom/commit/636b3f493908fa057df14fc56d9b8500a465d161) stellt alle acht betroffenen Dateien bytegleich her. Das ist [geprüft](measure/diff-audit.log). In einer separaten Kopie dann **jeweils einen** der folgenden Diffs anwenden.

| Versuch | Mehrbedarf gegenüber R2 | Flash frei | Offener Punkt |
|---|---:|---:|---|
| [A · Abzug](diffs/A.patch) | 8 B | 8.572 B | Lässt lange Terzen zu. |
| [B · Spitze und Summe](diffs/B.patch) | 60 B | 8.520 B | Reagiert bei gleicher Gewichtung auf beide zeitlichen Verläufe gleich. |
| [C · Vorhalt](diffs/C.patch) | 172 B | 8.408 B | Sperrt zwei leichte Achtel und die verspätete Auflösung. |

Die [Offline-Ansicht](Vergleich.html) gibt Messwerte und Akkordfolgen wieder. Sie enthält **keinen Audioplayer**. Die älteren Hörbeispiele sind kein R3-Hörtest. [Lesehilfe](LESEHILFE.md) und [Pfade und Ränge](paths.csv) erläutern die Daten. Alle Fenster und Zusatzfälle liegen im ZIP.

## Woher kamen die vier roten Tests bei C?

Der [Diff der Testtreiber](test-runner.diff) zeigt die geänderte Aufbewahrung von zwei Export-Fixtures und die Bereinigung temporärer Szenariodateien. Der erste Lauf war durch fehlende Eingaben und Platzmangel beeinträchtigt. Die Korrektur berührt weder Firmware-Puffer noch Prüfkriterien. Der [Erstlauf](tests/C.log) und die [15 Wiederholungen](tests/C-retry.log) sind getrennt erhalten. Der native Host ist [hashgleich](tests/C-retry-hashes.txt) zum [ersten Lauf](tests/host-hashes.txt). Der Webbuild wurde neu erzeugt. [Alle Testgruppen](tests/groups.csv) und [Abgleich von Projekt, Audio und MIDI](tests/vs-r2.csv).

## Offene Planung und separate Nachmessung

`hz_offer()` übergibt bei allen vier Stilen genau die Quellspur. Ob weitere eigenständige Spuren berücksichtigt werden sollen, ist eine eigene Entscheidung. Insbesondere löst sich der gehaltene sus4 im selben Harmonie-Fenster nicht automatisch mit F→E auf. Ein besserer Score für den Vorhalt ist daher noch kein Beleg für einen besseren Klang.

Nach R3 wurden zwei weitere isolierte Standard-Builds ausschließlich zur Größenmessung erstellt. Diese Ergebnisse gehören **nicht** zur grünen R3-Testmatrix. Die [separate Messtabelle](BC-memory.csv) enthält die Build-IDs. B+C lässt bei unmittelbar verbundener Auflösung mit Einzelgewicht 6 den Abzug von 32 auf 16 sinken. Die stärkeren Sperren von B bleiben bestehen. Die Variante mit Bass prüft zusätzlich in OPEN schlichte, unabhängige Basspatterns auf Terzen mit mindestens einer Viertelnote Überlappung. Sie ist keine allgemeine Mehrspuranalyse.

| Messstand | Gegenüber B | Frei | Abstand zur Reserve |
|---|---:|---:|---:|
| B+C | +112 B | 8.408 B | +216 B |
| B+C mit Bassprüfung | +492 B | 8.028 B | −164 B |

**Stopp bei 8.028 B.** Für die Kombination liegen weder Funktions- noch Hörtests vor. Die separate Kostengrenze für ganz 007, L1, Hörtest, m-card und Gerätetest bleiben offen. Keine Variante ist festgelegt.

SHA-256 des unveränderten R3-Prüfarchivs mit 120 Einträgen

`53ef7cb723d8d7048dbb0b5aebdabd92b1a88351a1a68491a7d50a5432f7365b`
