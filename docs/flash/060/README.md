# SHROOM NEXT 0.4.60 · FM-1 Standard

Privater Gerätebuild [db9262b](https://github.com/HeiaH/HeiaH-Shroom/commit/db9262b) · `FM-1_10000460` · `4AA81593`. Vor dem Flashen Projekte sichern. SHA-256 der eingebetteten FWSC

```text
9f88554867c4d589377dc84255f81cf074a2cad561e8e915f046a6fd43ab3aff
```

[Messdaten](memory.csv) · [Vier Buildprotokolle](builds.log) · [Stackpfade](stacks.log) · [Testsuite](suite.log) · [Einzelprüfungen](checks.log) · [Firmware](SHA256SUMS) · [Prüfsummen des privaten Pakets](package.sha256)

## Was tatsächlich wieder frei ist

| Standard | Flash frei | Änderung zum Schritt davor | SRAM frei |
|---|---:|---:|---:|
| 0.4.59, ab56378 | 8.672 B | | 13.392 B |
| 0.4.60, cd109db ohne neuen Code | 8.684 B | +12 B | 13.392 B |
| S1 und S2, db5a412 | 8.616 B | −68 B | 13.392 B |
| Größenoptimierung, 0d2134f | 9.044 B | +428 B | 13.360 B |
| Sieben Tabellen, db9262b | **10.336 B** | **+1.292 B** | **11.344 B** |

**1.720 B** durch die beiden Speicherschritte. Nach den Korrekturen bleiben **1.652 B** Gewinn bei gleicher Versionsnummer. Mit dem Unterschied der Kennung sind es **1.664 B** mehr als bei 0.4.59. Die beiden Zwischenmessungen mit ID 6DFFB78C haben unterschiedliche Binärinhalte. Nur der letzte Stand ist das Testpaket.

Über den Planungsreserven von je 8.192 B bleiben 2.144 B Flash und 3.152 B SRAM. Die vom Linker bereits ausgewiesenen 1.520 B Poolreserve zählen beim SRAM in die 8.192 B hinein. Der Pool bleibt bei 360.224 B, Undo bei 2.812 B. Keine Änderung an Projektformat, Samples, Ressourcen, Stimmenzahl, Stacks oder Funktionsumfang.

## Woher die Einsparung kommt

1. [size_fns.py](../../../tools/size_fns.py) wendet die vorhandene Größenoptimierung auf zusätzliche Bedien-, MIDI-, Sequencer- und Effektsteuerung an. Keine neuen globalen Compilerflags. Der erste Schritt verschiebt zusätzlich 20 B in den Startdatenbereich und kostet einschließlich Ausrichtung 32 B SRAM.
2. Die bestehende UPKR-Dekompression stellt jetzt auch FIXED, DRUMP, dk_word, SPEC, GT_PAT, GROOVE_T und GROOVE_V beim Start wieder her. Nur interne, konstante Tabellen aus benannten Übersetzungseinheiten mit festem Layout. Diese 2.008 B sparen 1.292 B Flash und kosten inklusive Ausrichtung 2.016 B SRAM zusätzlich. Die Leser greifen direkt auf die Tabellen zu. Beim Spielen ist keine Dekompression nötig.

[compare.py](compare.py) prüft in beiden ELFs Speicherort und Länge, alle Felder der 72 Parameterbeschreibungen, ihre aufgelösten Namen und Wertelisten sowie die übrigen fünf Tabellen byteweise. Die tatsächlichen Startdaten wurden separat entpackt und mit den Linkerausgaben verglichen. Die geänderte Platzierung ist erst im Gerätebuild wirksam. Die Host-Klangtests allein würden sie nicht prüfen.

**Vergleich am Host mit 0.4.59** · [20 Testprojekte und beide Kataloge](projects.csv) mit dem [bestehenden Prüfskript](../../harmonize/l1/checks/projects.py). Für jedes Projekt stimmen die Daten beim Erstellen, Speichern, Neuladen und erneuten Speichern sowie die WAV-Ausgabe byteweise überein. Verglichen wurden ab56378 und der Host mit S1 und S2. Der Test umfasst Groove und Melodie. Die neuen Song-Builder-Pfade werden separat geprüft.

## Song Builder am Gerät prüfen

[Bedienweg](../../SHROOM-050-SONG.md) · [Fehler vor den Korrekturen](before.log) · [Wiederholen](../../../tests/scenarios/shroom_song_retry.xy) · [Band](../../../tests/scenarios/shroom_song_band.xy)

- **S1** In Arrange die SEL-Liste öffnen, SONG BUILDER wählen und PLAY drücken. Mit ALGO etwa Build anwählen und während der Vorschau SEL drücken. STOP FIRST lässt die Liste, den gewählten Teil und die Wiedergabe bestehen. PLAY stoppt. Einmal SEL legt die fünf Teile an. HOME verlässt die Vorschau ohne Übernahme.
- **S2** Bei leeren Patterns eine gespeicherte Folge per LINK oder eine belegte CHAIN verwenden. Akkordausgang und Smart Bass einzeln probieren. Eine lokale Folge hat Vorrang. Ein leerer Platz, STOP oder KEEP allein erzeugen keine Begleitung. Stumme Spuren, fehlende Patterns und ausgeschaltete Ausgänge bleiben geschützt. [198 Kombinationen](band-matrix.sh) prüfen die reine Quellenentscheidung. Die Host-Szenarien prüfen zusätzlich, ob die Ausgänge tatsächlich spielen.
- **Offen am FM-1** Kaltstart und USB-Update, Parameternamen und Werte von Synth und Drums, Gate und Groove bei dichtem Loop, Hallfahnen beim Teilwechsel, externe Clock und MIDI-Out. Undo und Redo, SAVE, Neustart und Projekt neu laden. Keine m-card-Freigabe.

## Nachbau und Review

Jeweils mit sauberem Quellstand und der bestehenden pi32v2-Toolchain wie in 0.4.59 bauen. Für den Nachbau vor dem Registereintrag auf db9262b gehen. Die beiden Python-Prüfer und das Shellskript aus diesem Ordner außerhalb des Checkouts aufbewahren. Für den ELF-Vergleich zuvor den Stand db5a412 mit derselben Version bauen und dessen ELF separat sichern.

```sh
FM1B_OPT_IR=1 sh build.sh --release 0.4.60
python3 "$PRUEFUNG/analyse.py" app/build app/build/loom.elf
python3 "$PRUEFUNG/compare.py" "$FIXES_ELF" app/build/loom.elf
sh "$PRUEFUNG/band-matrix.sh"
python3 tests/host/shroom_flash_test.py
sh build.sh --host
sh tests/host/shroom_boot_check.sh
sh build.sh --web
sh tests/run_tests.sh
```

Zwei getrennte Builds von db9262b lieferten identische SHA-256 für alle sieben Einträge in SHA256SUMS. Beide Loader-Richtungen zwischen 0.4.59 und 0.4.60 sowie OTA liefen in der Simulation. Der öffentliche Installer bleibt unverändert.

Der Disassembler liest vier Adressen in tp_info_par teilweise als Befehle. [analyse.py](analyse.py) prüft die Maske `r0 & 3`, die Ladeanweisung, das Ende der Tabelle und alle vier Sprungziele innerhalb der Funktion, bevor es die 16 Datenbytes überspringt. Im finalen ELF beginnen sie bei 0x0204EADC. Es gibt keinen Aufruf in efx_pool. Die statischen Tiefen bleiben gegenüber der Kontrolle gleich, Hauptpfad 5.844 B, IRQ 6.172 B, zweiter Kern 2.712 B. Die Messung unter Last am Gerät bleibt offen.
