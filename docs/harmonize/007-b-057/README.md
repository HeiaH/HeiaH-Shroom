# 007 · HARMONIZE B nach L1 · 21.12.2026

**Messstand für die Entscheidung über das Funktionsbudget.** Auf Standard belegt HARMONIZE B zusätzlich **2.640 B**. Damit überschreitet der Stand das Limit aus [Auftrag 007](../../auftraege/007-harmonize.md) um **640 B**. Nach Abzug der 8.192 B Flash-Reserve bleiben **1.472 B**. HeiaH entscheidet über die Ausnahme. Die zuletzt ausgegebene Geräteversion ist weiterhin [0.4.56](../l1/release-056/README.md).

[Prüfpatch](007-B-057.patch) · [Messwerte](memory.csv) · [Vier Buildprotokolle mit Symbolen](builds.log) · [Host- und Pakettests](tests.log)

## Vergleich mit derselben Gerätekennung 0.4.57

| Ziel | App ohne 007 | App mit B | Mehrbedarf | Flash frei mit B | Über 8.192 B | SRAM frei mit B |
|---|---:|---:|---:|---:|---:|---:|
| Standard | 585.644 | 588.284 | +2.640 | 9.664 | 1.472 | 15.376 |
| m-card | 676.592 | 679.228 | +2.636 | 12.928 | 4.736 | 14.840 |

Alle Werte in Byte. Die Rechnung mit 9.600 B ging von 12.300 B frei auf Standard in 0.4.56 und geschätzten 2.700 B für 007 aus. Die Kontrollmessung mit 0.4.57 ohne 007 ergab 12.304 B frei. Der Mehrbedarf für B fiel um 60 B geringer aus als geschätzt. Die Größenangaben beziehen sich auf das App-Image. Die FWSC-Paketgröße bleibt je Ziel gleich.

- Beide Gerätevarianten halten die Flash- und SRAM-Reserve ein. Gegenüber der Kontrolle weist der Linker 32 B mehr freies SRAM auf Standard und gleich viel auf m-card aus. Die Ressourcen sind je Ziel bytegleich mit 0.4.56.
- Beide Messungen mit B liefern 1.366 B für `hz_solve` und 622 B für `hz_offer`. Die Funktionsanfänge zeigen jeweils 13 gesicherte Register und 396 bzw. 16 weitere Byte auf dem Stack. Zusammen 516 B für diese beiden gleichzeitig aktiven Funktionen. Der maximale Stackverbrauch des Geräts ist damit noch offen.
- In beiden Zielen liegen `lfo_labels` und `effect_labels` weiterhin getrennt. Die Warnungen des Compilers liegen auch im jeweiligen Vergleichsbuild vor.

## Inhalt und Grenzen

Runde 2 mit gepackten Namen aus L1 und [OPEN-Variante B](../007-r3/diffs/B.patch). HARMONIZE bewertet die gewählte Spur und nutzt das bestehende Builder-Format. In OPEN sperrt eine einzelne Terz ab Gewicht 10 oder die Summe ab 12 den sus4-Kandidaten. Ein leichterer Konflikt kostet 32 Punkte ab Summe 6 oder bei mehreren Beiträgen ab Summe 4. Die Schwellen sind musikalisch noch zu beurteilen.

Eine unabhängige Bassstimme auf T2 bleibt bei der Analyse von T5 außen vor. Die spurübergreifende Prüfung braucht später eigene Tests für alle Stile. Das Verhalten von Überbindungen am Loop-Ende bleibt wie in R3. Auftrag 008 bleibt wegen der Verluste beim Downgrade gesperrt.

## Was tatsächlich geprüft wurde

- Die Ergebnisdatei der 378 Host-Prüfungen ist bytegleich mit `tests/B-host.csv` im [R3-Archiv](../007-r3/SHROOM-007-R3-5c7e887.zip). 88 Eingaben in vier Stilen ergeben 352 Prüfungen mit Speichern und Laden, dazu kommen 24 Abbrüche und zwei zurückgezogene Vorschauen. Verglichen wurden 352 WAV-, 352 Speicher- und 378 MIDI-Hashes. Das belegt das Verhalten der bisherigen B-Probe, die musikalische Entscheidung bleibt offen.
- Die 1.603 DSP-Fälle stimmen mit der [L1-Referenz](../l1/data/dsp.txt) überein. Alle 18 gezielt ausgewählten Szenarien bestanden, darunter Vorschau, Wechsel zum Takt, Übernahme, Undo, Redo und Abbruch.
- [Projektvergleich](roundtrip.py) mit einer synthetischen Testkopie. 0.4.56 und der B-Host laden das gleiche Altprojekt identisch. Abbruch lässt den Projektzustand unverändert. Nach Übernahme und erneutem Laden durch 0.4.56, Speichern und Wiederöffnen mit B sind die 82.632 Byte des geladenen Zustands identisch. Bei beidseitigem HOME + W1 vor dem Speichern stimmen die Versionen ebenfalls überein. Nur einseitiges HOME + W1 ändert Byte 71.971 von 1 auf 8, laut [Layoutprüfung](offset.c) die Spurauswahl `trk_sel`. Verglichen wurden gleichermaßen geladene Zustände. Zwischen Neuanlage und erstem Laden ändern sich 152 Byte in beiden Versionen identisch. Die Ursache dafür ist hier nicht untersucht.
- Boot-Dekompression, OTA und Loader-Simulation 0.4.56 ↔ B auf beiden Zielen bestanden. Die vollständige Regression der Geräteversion, der Hörvergleich R2 gegen B mit Pad und Pluck und ein echter FM-1-Test sind offen. Keine Versionsvergabe, kein Installer und keine Änderung an den aktiven Firmwarequellen.

## Nachmessen

Basis [34108f6](https://github.com/HeiaH/HeiaH-Shroom/commit/34108f6b372f1e2623ac53322e08bf94a1621206) mit `base` auf `70a04eace7a777f70ad5f07503bffbac66c846ea`. Zwei isolierte Kopien verwenden. In der zweiten Kopie den Patch aus dieser Prüfmappe anwenden. Das erneute Anwenden mit `git apply --cached --whitespace=error` ergibt den geprüften Baum `72594eec7d3b8b538477a675ad3f783b3f63eecf`. Zum Bauen auch die Arbeitsdateien aktualisieren, etwa mit `git apply --index` in einer frischen Kopie. Die im Log genannte lokale Messrevision `91084ab` ist kein Remote-Commit. Ein eigener Messcommit kann eine andere Kennung ergeben.

Mit vorhandener pi32v2-LLVM-Toolchain 23.1.8-1 und UPKR pro Kopie aus dem Projektstamm ausführen. Die Messung verwendete die regulären Dateinamen einschließlich `unity.pass.ll`.

```sh
export FM1B_OPT_IR=0
sh build.sh --release 0.4.57
sh build.sh --card --release 0.4.57
sh build.sh --host
```

Für den Hostvergleich aus der B-Kopie `python3 /pfad/roundtrip.py /pfad/056/loom_host app/build/host/loom_host` ausführen. Für die R3-Prüfung in einem separaten Testverzeichnis mit dem Unterordner `out/tests` die Dateien `cases.json` und `offers.json` aus dem Archiv nach `out/` kopieren. Dann `python3 repro/hostcases.py B /pfad/zum/B/loom_host` mit dem Skript aus dem Archiv starten und `out/tests/B-host.csv` mit der Referenz vergleichen.
