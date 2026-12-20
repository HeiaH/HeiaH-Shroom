# L1 nachprüfen

Die beiden Diffs sind **Alternativen**. Nur [L1.patch](../L1.patch) enthält den Kandidaten. [pointers-experiment.patch](pointers-experiment.patch) ist der separate Größenversuch mit zusätzlichem SRAM. Er wurde ausschließlich im Standard-Messbuild verwendet.

## Isolierte Builds

Zwei getrennte Exporte desselben Stands verwenden. Basis ist `4bf6d018cc51ea527f2cba4972ce611bf54abea2`, der Patch lässt sich auch auf dem dokumentierten Quellstand von `7980c86` anwenden. Den vorhandenen Stand von `base` (70a04ea), BSP (135fe4b), pi32v2 LLVM 23.1.8-1 (clang 580601c), AC79 SDK und UPKR verwenden. Für die Kandidatenkopie gilt dieser zusätzliche Schritt.

```sh
git apply --check --whitespace=error /pfad/zu/L1.patch
git apply /pfad/zu/L1.patch
```

In beiden Kopien die normalen Build-Optionen verwenden. Im Messlabor war `FM1B_OPT_IR=0` gesetzt. Die Standardbasis war damit bytegleich zum archivierten ELF. Der Release-Befehl dient hier ausschließlich der Größenmessung. Firmware und Metadaten verbleiben in den Wegwerfkopien.

```sh
sh build.sh --release 0.4.56
llvm-nm -S --size-sort app/build/loom.elf > names.txt
llvm-readelf -SW app/build/loom.elf > sections.txt
cp app/build/sizes.json standard-sizes.json
sh build.sh --card --release 0.4.56
cp app/build/sizes.json card-sizes.json
```

Für die Verlustprüfung je Ziel das alte und neue ELF zusammen mit [labels.csv](labels.csv) in Reichweite von [check_elf.py](check_elf.py) halten. Nur die CSV muss direkt neben dem Skript liegen. Das Skript liest auch die bisherige Liste `EF_N` gegen die Namenszeiger im Effektkatalog. Die Nummer des zweiten lokalen Symbols `log_frame.L.*` kann je Übersetzung wechseln. Nur dieses Suffix wird normalisiert. Es werden sämtliche Einträge verglichen.

```sh
python3 check_elf.py /basis/app/build/loom.elf /l1/app/build/loom.elf
python3 check_elf.py /basis/app/build/loom-card.elf /l1/app/build/loom-card.elf
```

## Hosttests und Vergleich

In der Basiskopie `sh build.sh --host` und `sh tests/host/dsp_hash.sh save` ausführen. Die erzeugte `build/host/dsp_hash.ref` in die Kandidatenkopie übernehmen. Den Test nur in einer frischen Kandidatenkopie ausführen. Sie benötigt das **Standardpaket** in `app/build/loom.fwsc` auch für die simulierten Updates. Die vorhandenen Abhängigkeiten für die Webtests müssen verfügbar sein.

```sh
cd /l1
mkdir -p build/host
cp /basis/build/host/dsp_hash.ref build/host/
cp app/build/loom-0.4.56.fwsc app/build/loom.fwsc
sh tests/run_tests.sh
cmp /basis/build/host/dsp_hash.txt build/host/dsp_hash.txt
```

Im Messlabor liefen die Befehle aus `tests/run_tests.sh` wegen des geringen temporären Speicherplatzes in zwei Teilen. Große Zwischenergebnisse wurden jeweils nach dem letzten Verbraucher gelöscht. DSP lief in eigenen Kopien, die Browserprüfungen für Konvertierung und Presets zusätzlich nach dem Web-Build. Im [Testprotokoll](../data/tests.log) stehen die Rohresultate und die einzeln wiederholten Gruppen. Die Negativkontrollen im Stresstest müssen ohne Sperre einen Fehler nachweisen.

Die folgenden Vergleiche aus der Kandidatenkopie starten. Sie verwenden die erzeugten Beispieldaten aus der Host-Suite, zwei absolute Hostpfade und ausschließlich Testkopien der Projekte. Für alle Messungen der Projektdaten und WAV-Dateien setzen die Skripte die vom Groove- und Melodietest verwendeten Werte `LOOM_LOAD=0` und `LOOM_WORK=1`. [repeat.py](repeat.py) variiert diese Einstellungen ausdrücklich für den Wiederholungsversuch.

```sh
CHECKS=/pfad/zu/checks
OLD=/basis/app/build/host/loom_host
NEW=/l1/app/build/host/loom_host
python3 "$CHECKS/projects.py" "$OLD" "$NEW" > projects.csv
python3 "$CHECKS/repeat.py" "$OLD" "$NEW" > repeat.csv
cc -std=c11 -O2 -Wall -Wextra -Werror -fPIC -shared "$CHECKS/host-ticks.c" -o "$PWD/host-ticks.so"
L1_SCREEN_CLOCK="$PWD/host-ticks.so" python3 "$CHECKS/screens.py" "$OLD" "$NEW" > screens.csv
```

Der Debug-Bildschirm zeigt den gemessenen CPU-Spitzenwert. Dieser schwankt bei identischem Programm auf demselben Rechner. Deshalb lädt ausschließlich der Linux-Bildvergleich [host-ticks.c](host-ticks.c) als Testuhr in seine beiden Kindprozesse. Sie erhöht die monotone Zeit pro Abfrage um 10 µs. Die Uhr ist für funktionale Bildvergleiche gedacht. Zeitmessungen lassen sich daraus nicht ableiten. Die reguläre Suite und die Projekt- und Klangvergleiche laufen ohne diese Uhr.

[screens.py](screens.py) nummeriert Ausgabedateien zusätzlich nach Zeile, weil etwa der Workshop mehrfach `keys.png` schreibt. So wird jedes Bild geprüft. Die vier zusätzlichen Durchläufe bauen auf `tools/layout_sweep.py` auf und ergänzen Bilder nach Wartezeiten und Bedienaktionen. PNGs werden nur im Arbeitsspeicher verlustfrei verdichtet und vor dem Bytevergleich wieder ausgepackt. Pro Lauf wird eine Prüfsumme über die sortierten Dateinamen mit Nullbyte und jeweils 32 rohen SHA-256-Bytes des vollständigen PNG gespeichert.
