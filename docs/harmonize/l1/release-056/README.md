# SHROOM Next 0.4.56 · L1 für den FM-1

Privater Testbuild aus [ed061f0](https://github.com/HeiaH/HeiaH-Shroom/commit/ed061f07ed1e7818732e92697907073dc349fc50), Build-ID `79E3EE3B`. Der öffentliche Installer bleibt unverändert. Die ältere [L1-Probe](../README.md) und die 007-Messungen mit der gleichen Versionsnummer waren Laborstände. Für den Gerätetest Paketkennung und [SHA-256](SHA256SUMS) abgleichen.

L1 packt 92 Namenslisten. Gegenüber 0.4.55 enthält dieser Build auch den bereits eingecheckten Melodie-Fix [071cf6f](https://github.com/HeiaH/HeiaH-Shroom/commit/071cf6f). Wer die nächste Variante vor der Eins mit SEL übernimmt, hört bis dahin die bisherige Antwort. Projektformat, Harmony Builder, Conductor, Live Harmony, Groove Library und Melodie-Builder bleiben erhalten. Die automatische Akkordsuche aus Bass oder Melodie (007) ist separat. 008 bleibt wegen der Verluste beim Downgrade gesperrt.

## Gerätebuilds

| Ziel | Paketkennung | App in B | Flash frei | über 8.192 B | SRAM frei | Gewinn |
|---|---|---:|---:|---:|---:|---:|
| [Standard](standard-build.log) | FM-1_10000456 | 585.648 | 12.300 | 4.108 | 15.344 | 1.080 |
| [m-card](card-build.log) | FM-1_16000456 | 676.592 | 15.564 | 7.372 | 14.840 | 1.080 |

Verglichen mit der [Basis 4bf6d01](../data/memory.csv) bei identischer Versionsnummer. Bis zum Elterncommit ee94761 gab es in app, tools und tests keine Änderung. SRAM unverändert. Das nichtleere LFO-Kennzeichen kostet vier Byte gegenüber der ersten L1-Probe. Ein verworfener Kontrollbuild hatte 7.672 B frei auf Standard. Der temporäre Dateiname pass.ll verhinderte die Erkennung von unity.pass.ll nach Auflösung des Symlinks. Mit dem erwarteten Namen greift der reguläre Machine Outliner wieder. Die Build-ID allein unterscheidet diese Builds nicht. Nur die beiden hier verzeichneten Pakete werden verteilt.

## Prüfung der Namen

| Auszug aus llvm-nm und Disassembly | lfo_labels | effect_labels |
|---|---|---|
| [Standard](standard-nm.txt) | 02086ABA | 02086ABE |
| [m-card](card-nm.txt) | 0209CD3E | 0209CD42 |

Die Werte LFO und FX sind im jeweiligen ELF mit Abschlussbyte 4 bzw. 3 Byte lang. Beide Adressen kommen in tp_name vor, die LFO-Adresse auch in lparam_of. [Der Vergleich](labels.txt) mit [check_elf.py](../checks/check_elf.py) prüft 720 Namen in bisheriger Reihenfolge und die übrigen erkannten Listen. Die längste Suche bleibt auf 201 Byte begrenzt.

## Melodie 6 und die Zeitmessung am Host

Mit LOOM_LOAD=20 und ohne LOOM_WORK wich bei 60 Wiederholungen ein WAV auf [L1](l1.csv) ab, keines auf der [Basis](base.csv). Bei je zwölf zusätzlichen Durchläufen mit LOOM_WORK=1 waren alle gleich. Im zweiten Versuch liefen Basis und L1 abwechselnd mit demselben Testprojekt, je 120 Mal. Die [Basis wich in Durchgang 25 und 37 ab](paired.csv), L1 in keinem dieser 120 Durchgänge. Die gespeicherten Testprojekte stimmten immer überein. Das ist keine Schätzung einer Fehlerrate am FM-1.

In einem weiteren Versuch wurden die Ablesungen von CLOCK_MONOTONIC eines abweichenden L1-Laufs aufgezeichnet. Das [Wiedergeben derselben Zeitreihe](controls.csv) ergab in beiden Hosts dasselbe abweichende WAV mit SHA-256-Anfang 8926d328. Eine gleichmäßige Uhr ergab in beiden Hosts 00c352c1. Beim Begrenzen der Zeitabstände auf 100 µs wurden die 24 zusätzlich benötigten Messwerte mit 10 µs Abstand ergänzt.

Die [kleine Reproduktion](timing.py) verwendet einen [Test-Zeitgeber](tick.c) nur im zweiten Linux-Hostprozess. Bei 100 ns pro Ablesung genügt ein einzelner Abstand von 34.176.570 ns an Index 230810, um in beiden Builds den gleichen abweichenden Hash zu erzeugen. Das [Ergebnis](timing.csv) hängt auch vom Grundabstand ab. Der Index gilt für diese Host-Builds. LOOM_LOAD fixiert den Eingang des Überlastschutzes, weitere Zeitmessungen laufen in app/host.c und app/engine.c weiter. Das belegt einen Timing-Einfluss im Host. Die genaue Ursache der allerersten Abweichung aus der L1-Probe bleibt ohne deren Zeitreihe offen.

Aus dem Repository-Stamm mit zwei separat gebauten Host-Programmen ausführen.

```sh
python3 docs/harmonize/l1/release-056/timing.py /pfad/zur/basis/loom_host /pfad/zu/L1/loom_host
```

## Weitere Prüfungen

- [302 Host-Testgruppen](tests.log) in zwei Teilen mit denselben Testfällen und Aufräumen temporärer Dateien. Der getrennt gebaute Host und die DSP-Referenz wurden vor der Wiederverwendung auf Identität geprüft.
- 1.603 DSP-Hashes identisch zur [Referenz](../data/dsp.txt). [20 Projektvergleiche und Katalogexporte](../data/projects.csv) mit LOOM_LOAD=0 und LOOM_WORK=1 erneut bytegleich. Die [17.445 PNGs](../data/screens.csv) stimmen bei gleicher Profileruhr byteweise überein. Darunter sind 16.828 Layoutbilder mit beiden Schriftgrößen, mit und ohne Ressourcen. Alle drei neu erzeugten Ergebnisdateien stimmen mit den verlinkten Dateien überein.
- [Bootstream, OTA und Loader-Simulation](upgrade.txt) auf beiden Varianten. Ressourcen wie 0.4.55. Update und Rückweg wurden mit Testabbildern geprüft. Die Offline-Installer enthalten die passenden Firmwarepakete, Ressourcen, Bootloader und Werkssounds. Beide Installer und der Emulator starteten im lokalen Chromium-Test.

## Kurzer Test am FM-1

Vorher Projekte sichern. In normaler und großer Schrift nacheinander LFO-Ziel, Effektslots und Reverb durchdrehen. Danach die Namen unter GROOVE und MELODY prüfen. Auf leere oder vertauschte Zeilen, Platzhalter und die Reaktion beim schnellen Drehen achten. Optional im zweiten Takt von Echo auf Lift drehen und vor der Eins SEL drücken. Die hörbare Antwort soll erst an der Eins wechseln. Ein Hardwareergebnis liegt noch nicht vor.
