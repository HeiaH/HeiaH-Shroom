# 010 · Projektschutz auf der Karte

**Teststand 0.4.64** mit beiden Schutzmaßnahmen aus [Auftrag 010](../../010-projektschutz-karte.md). Die Quellbasis nach PR 33 und 32 ist `94646b7`. Die Firmware steht in `6a96852`, die ergänzten Tests in `0fb5485`. Die Werkzeuge haben ausschließlich Testabbilder beschrieben. Kein öffentliches Update, keine Hardwarefreigabe.

## Gerätebuilds

| Variante | Freies Flash 0.4.63 → 0.4.64 | Freies SRAM vorher und nachher | Flash über 8 KiB | SRAM über 8 KiB |
|---|---:|---:|---:|---:|
| [Standard](064-standard.log) | 10.224 → 10.304 B | 11.024 B | 2.112 B | 2.832 B |
| [m-card](064-card.log) | 13.392 → 12.000 B | 10.672 B | 3.808 B | 2.480 B |

[Referenz Standard](../../../navigation/063/memory.csv) · [Referenz m-card](063-card.log). Vergleich mit `aa71b53`. Die Karte kostet 1.392 B Flash zusätzlich, Standard gewinnt 80 B. Bei beiden bleibt der SRAM-Verbrauch gleich. Die Paketkennungen sind `FM-1_10000464` und `FM-1_16000464`. Der Versionsparameter wurde für die Messung übergeben. Register, öffentlicher Installer und `SHROOM_VERSION` bleiben beim bisherigen Stand.

| Statischer Pfad | Hauptstack von 12.288 B | IRQ von 7.936 B | Zweiter Kern von 4.096 B |
|---|---:|---:|---:|
| [Standard](stack-standard.log) | 5.852 | 6.168 | 2.712 |
| [m-card](stack-card.log) | 10.508 | 6.396 | 2.668 |

Auf der Karte führt der längste Hauptpfad über das Laden eines SFZ-Instruments. 1.780 B rechnerische Luft. Am FM-1 unter Last nachmessen. Die Buildprotokolle enthalten die Compilerwarnungen, Pfade auf die Arbeitskopien sind gekürzt.

Saubere Quellen `6a96852` mit Submodulen und pi32v2 LLVM 23.1.8-1 verwenden. Das Auswerteskript jeweils sofort nach dem zugehörigen Build aufrufen, weil das nächste Ziel das gemeinsame IR ersetzt.

```sh
export FM1B_OPT_IR=1
sh build.sh --release 0.4.64
python3 docs/navigation/063/analyse.py app/build app/build/loom.elf
sh build.sh --card --release 0.4.64
python3 docs/navigation/063/analyse.py app/build app/build/loom-card.elf
```

## Prüfung auf dem Host

- [Wechsel](switch.log) mit SHROOM und Charles' LOOM `4ac0f95`. Alle drei Fälle der ursprünglichen Probe bestanden.
- [Import und Kompatibilität](protect.log) mit dem [zusätzlichen Test](../../../../tests/card/protect.py). Drei alte Slots mit gelerntem Griff auf T3, SFZ auf T4 und Szenenakkord. Alter und neuer Host prüfen für jeden Slot den Griff und die Harmonie. Der WAV-Vergleich betrifft das gespielte SFZ. Der alte Ordner blieb bytegleich. Format 40 wurde ausgelassen. Die verfügbaren historischen Fixtures decken einzelne Versionen ab, darunter 10, 17, 36, 37 und 39.
- Der Test unterbricht die Kartenverbindung nach jeder der 14 kopierten Dateien und prüft beim nächsten Start die Bytes und `IMPORT.OK`. Außerdem prüft er eine volle Karte, eine schreibgeschützte Zieldatei, den Rückgriff auf alte Werksklänge, `.BAK`, Nachholen, zweimal drei Fehlversuche sowie die Reihenfolge K1 bis K6 und zuletzt K0. [Kopie bei gestopptem Transport](projback.log).
- Vier getrennte Backup-Rundreisen Standard → m-card → Standard für Griff, Matrix, Szenenharmonie und Band. Der 0.4.63-Standardhost überschreibt Format 200 im Autosave-Test nicht.
- [315 grüne Standardgruppen](suite.log) und [Kartensuite](suite-card.log). Im Standardlauf waren der Speicherzähler im Quelltext anders platziert und abschließende reine Kartenänderungen noch nicht enthalten. Die Release-Messungen stammen beide aus dem sauberen `6a96852`. Zwei alte Tests erwarteten eine Speicherung beim Öffnen. `migrate.xy` speichert vor dem Neustart explizit. `shroom_grip_compat.py` prüft Format 200 und die exakten Zähler, bevor es ausschließlich diese Werte für den historischen Bytevergleich zurücksetzt.
- [1.603 identische DSP-Fälle](dsp.log) gegen 0.4.63. [Slices, Karten-Samples und Kit im Browser](web.log) separat mit Playwright und axe-core erfolgreich nachgeholt. Die optionalen Emscripten-Tests `emu`, `export-wasm` und `export-web` blieben aus.

Für die Ergänzung in `0fb5485` je zwei Hostprogramme für 0.4.63 und den Teststand bauen. Der Test verwendet Python und mtools. Die vier Argumente bezeichnen die Programmdateien. Für die Wechselprobe und die beiden Testsuiten gelten die [Befehle im Auftrag](../../010-projektschutz-karte.md#testschritte).

```sh
python3 tests/card/protect.py app/build/host/loom-card_host \
  "$OLD/app/build/host/loom-card_host" app/build/host/loom_host "$OLD/app/build/host/loom_host"
```
