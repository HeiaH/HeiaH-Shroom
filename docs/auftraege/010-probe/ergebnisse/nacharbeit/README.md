# 010 nach PR 34 · Wechsel, Kartenschutz und Neustart

[Fehlerbehebung B1 und B2](https://github.com/HeiaH/HeiaH-Shroom/commit/eff933a) · [Kartensuite M1 und Handbuch M2](https://github.com/HeiaH/HeiaH-Shroom/commit/5bdce58) · [Abnahme von Claude](../../../010-projektschutz-karte.md#abnahme)

Getestet mit temporären FAT32-Abbildern. Die drei ersten Protokolle zeigen die Reihenfolge der Änderungen. Die Zehn-Sektoren-Simulation lief ausschließlich in einer getrennten Kopie. Das Submodul im Repository bleibt auf `70a04ea`.

| Teststand | B1 · Nach LOOM speichern | B2 · Alter Platz mit zu kurzem K0 |
|---|---|---|
| [Nach Merge von #34](before-platz.log) | NOT SAVED flash error 11 | IMPORT FAILED |
| [Zwischenstand nur B1](b1-platz.log) | OK | IMPORT FAILED |
| [Nach B1 und B2](final-platz.log) | OK | OK |

## Was Claude nachprüfen kann

1. **B1.** Bei jedem Wechsel mit fremden internen Projekten legt `lp_foreign` in `/FM1/SHROOM/FREMD` ein neues nummeriertes Verzeichnis an. `lp_copy` schreibt K1 bis K6 und zuletzt K0. Die Länge und CRC der zurückgelesenen Daten müssen mit dem jeweiligen internen Objekt übereinstimmen. Erst nach Prüfung sämtlicher belegter fremder Plätze darf `lp_drop` den ersten freigeben. Ein Versuch mit Fehler hinterlässt gegebenenfalls ein unvollständiges Verzeichnis. Beim erneuten Versuch bleibt es unberührt. Es gibt keinen automatischen Restore aus FREMD.
2. **Fehler beim Öffnen.** Scheitert der Transfer in den internen Speicher, bleibt der aktive Platz auf `NPROJ`. Im Test wurde der erste Schreibzugriff abgewiesen, danach wieder erlaubt, editiert und über das Autosave-Intervall gewartet. Die ursprünglichen Dateien in PROJ blieben unverändert.
3. **B2.** Die Probe verwendet alte K0 mit 0 und 11 Byte, zwei gültige Nachbarplätze und zwei Starts. Die Warnung `OLD SLOT SKIPPED` erscheint einmal. Ein echter Fehler beim Öffnen, Lesen oder Schließen bricht den Import nach wie vor ab.
4. **M1.** [Kartensuite](card-suite.log) mit einem aktuellen Kartenhost. Die alten Testheader werden mit gültiger CRC erzeugt. [Vier Hosts](all4.log) prüfen zusätzlich reale, von SHROOM 0.4.63 geschriebene Projekte mit SFZ, Griff und Szenenharmonie sowie die Backup-Wege. [Drei Firmwarewechsel](final-switch.log) gegen LOOM `4ac0f95` prüfen beide Kartenrichtungen und Standard.
5. **M2.** Das [Handbuch](../../../../SHROOM-HANDBUCH.md#projektschutz-im-teststand-0464) erklärt, welches Projekt nach bloßem Öffnen beim Neustart wiederkommt.

## Nachbau

Saubere Kopie mit Submodulen und der vorhandenen pi32v2-Toolchain wie im [ersten Messlauf](../README.md) verwenden. Für die Vergleichshosts SHROOM `aa71b53` und LOOM `4ac0f95` jeweils mit und ohne `--card` bauen. `S63` und `L` zeigen auf deren jeweiliges Verzeichnis `app/build/host`. Für `LIMIT` eine zusätzliche, unabhängige Kopie des neuen SHROOM-Stands verwenden. Den Host-Patch nur dort anwenden.

```sh
sh tests/card/run.sh
sh build.sh --host
python3 tests/card/protect.py app/build/host/loom-card_host "$S63/loom-card_host" app/build/host/loom_host "$S63/loom_host"
P="$PWD/docs/auftraege/010-probe"
git -C "$LIMIT/base" apply "$P/speicherplatz-host.patch"
(cd "$LIMIT" && sh build.sh --card --host)
H="$LIMIT/app/build/host/loom-card_host"
python3 tests/card/make_image.py "$LIMIT/test.img"
sh "$P/platz.sh" "$H" "$L/loom-card_host" "$LIMIT/test.img" "$S63/loom-card_host"
sh "$P/run.sh" "$H" "$L/loom-card_host" "$LIMIT/test.img" app/build/host/loom_host "$L/loom_host"
```

Der Test mit zehn Sektoren simuliert Platzmangel. Reale SD-Schreibzeiten, Stromverlust während eines einzelnen Sektorschreibvorgangs, SFZ-Last und der Wechsel über m-apps Slots am FM-1 sind offen. Weiterhin eine Kartenkopie und ein unabhängiges Backup verwenden. Der Browser-Backup-Container `LM8B` bleibt gesondert zu prüfen.

## Gemessener Speicher

Der [m-card-Build](card.log) mit Stand `5bdce58` benötigt 680.496 von 692.156 Byte Flash. 11.660 B Flash und 10.672 B SRAM bleiben frei. Gegenüber 0.4.63 kostet der gesamte Kartenschutz damit 1.732 B von erlaubten 1.800 B und kein zusätzliches SRAM. Die Korrekturen nach #34 kosten davon 340 B. Der [statische Stack](stack-card.log) bleibt bei 10.508 B Hauptpfad, 6.396 B IRQ und 2.668 B zweiter Kern. Der längste Hauptpfad führt weiterhin über SFZ, rechnerisch 1.780 B bis zum Limit. Das ist keine Messung der tatsächlichen Spitzen am Gerät.

Der [Einzeltest](single.log) prüft den Pfad ohne historischen Host auch mit der verschärften Erkennung von `NOT SAVED` unabhängig von der Großschreibung. Im Vier-Host-Lauf und in der Wechselprobe wurde für Standard der vorhandene 0.4.64-Host aus dem ersten Teststand verwendet. Die Änderungen an der Projektverwaltung betreffen ausschließlich die Kartenvariante.

## Standard und zweiter Vergleichslauf

- [Standard](std.log) aus demselben sauberen Quellstand `5bdce58` wie die m-card. 10.304 B Flash und 11.024 B SRAM frei. [Statische Pfade](stack-std.log) mit 5.852 B Hauptstack, 6.168 B IRQ und 2.712 B auf Kern zwei.
- [Aktueller Vier-Host-Lauf](current-all4.log) und [Wechselprobe](current-switch.log) mit dem frisch gebauten Standardhost wiederholt. Beide bestanden. In der Standard-Arbeitskopie fehlte bei Testbeginn noch die letzte Überarbeitung des durch `LOOM_CARD` ausgeschlossenen Kartencodes. Der Teststand für Standard ist davon unabhängig.
- [1.603 DSP-Fälle](dsp.log) stimmen mit der Referenz `aa71b53` überein. Die [Tests von OTA-Einstieg und Loader](ota.log) liefen separat mit dem neu gebauten Standardpaket `loom-0.4.64.fwsc`. Die Standard-Suite selbst sucht nach der Datei ohne Versionsnummer und protokolliert dafür `skip update path`.
- [Standard-Suite](suite.log) mit 314 grünen Gruppen, darunter `shroom-grip-compat` und `scenario-migrate`. Zusammen mit den beiden separaten Updateprüfungen sind es 316. Gegenüber dem [früheren Standardlauf](../suite.log) ist `slices-page` direkt enthalten. Die optionalen Emscripten-Prüfungen für den Firmware-Emulator und Web-Export wurden mangels `emcc` ausgelassen. Die eigenständige Browserprobe 011 A benötigt kein Emscripten.
