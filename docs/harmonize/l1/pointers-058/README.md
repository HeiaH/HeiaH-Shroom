# SHROOM NEXT 0.4.58 · Zeigertabellen

**Privater Testbuild für FM-1 Standard, 21.12.2026.** [Quellcommit 55495f5](https://github.com/HeiaH/HeiaH-Shroom/commit/55495f54d43aacb710f91ba33405514203166a2c) · `FM-1_10000458` · Build-ID `732A4B6F`. Die m-card dient hier nur zur Messung. Der öffentliche Installer bleibt unverändert.

**FWSC SHA-256** `b8013f98328684fb13d718968734b50141b910bf938eff1730a009be4cdcff8b`. Die lokale Gegenprobe verwendet dieselbe Build-ID. Für den Geräteversuch ist die [Paketprüfsumme](downloads.sha256) maßgeblich.

## Ergebnis

Alle Werte in Byte, beide Vergleichsseiten mit 0.4.58 und gleicher Build-ID. Die Basis enthält L1, HARMONIZE B und die Loop-Korrektur.

| Ziel | Flash vorher frei | Flash jetzt frei | Gewinn | SRAM vorher frei | SRAM jetzt frei | Mehrbedarf SRAM |
|---|---:|---:|---:|---:|---:|---:|
| Standard | 9.644 | **10.700** | **1.056** | 15.376 | **13.424** | 1.952 |
| m-card | 12.912 | **13.852** | **940** | 14.840 | **13.016** | 1.824 |

- Für die weitere Entwicklung bleiben über den Planungsreserven von je 8.192 B auf Standard **2.508 B Flash und 5.232 B SRAM**, auf m-card **5.660 B und 4.824 B**. Die Linkerreserve von 1.520 bzw. 600 B zählt bereits zum freien SRAM. Die Audiopools bleiben bei 360.224 bzw. 343.032 B.
- In Standard verkleinert sich die Flash-Sektion `.text` um 1.972 B. Die komprimierten Startdaten wachsen um 916 B. Für m-card ergeben 1.844 B minus 904 B den Nettogewinn. Beim SRAM kommen jeweils vier Byte Ausrichtung zum Umfang der verschobenen Zeiger hinzu.
- Die oft genannten 2.488 B stammen aus dem [Versuch vor L1](../README.md). L1 ersetzte bereits viele dieser Tabellen. Die Einsparungen überlappen sich. Der [damalige Patch](../checks/pointers-experiment.patch) allein spart heute 1.000 B bzw. 936 B und kostet 1.920 B bzw. 1.856 B SRAM.

## Was geändert wurde

Der [Buildschritt](../../../../tools/size_fns.py) gibt ausgewählten konstanten Listen von Textzeigern eine eigene Eingabesektion in `.data`. Der bestehende UPKR-Startcode entpackt sie vor `fm1_main`. Das Programm greift weiter direkt auf die Zeiger zu. Inhalt und Reihenfolge der Texte, Klangerzeugung, Bedienung und Projektformat bleiben erhalten.

Die Auswahl ist je Übersetzungseinheit auf geprüfte Namen und eine feste Bytezahl begrenzt. Sie akzeptiert auch explizite leere Strings, Nullzeiger und die zweidimensionale Reglerliste. Gemeinsam genutzte Knopfbeschriftungen bleiben im Flash. Die Prüfung folgt vor der zweiten Entpackung den Referenzen in der Startfunktion sowie den bekannten Interrupt-, Fehler- und Zweitkernpfaden. Änderungen am erwarteten Startablauf müssen neu geprüft werden. Der Kommentar in `app/fm1.toml` dokumentiert die Platzierung und unterscheidet den Build vom ersten Experiment. Der Compiler berücksichtigt diese Datei bei der Build-ID, das Python-Skript allein nicht.

## Prüfen und nachbauen

[Alle acht Messungen](memory.csv) · [Buildlogs und Paket-Hashes](builds.log) · [Statische Stackpfade](stacks.log) · [Tests](tests.log) · [Standard-Tabellen](standard-labels.csv) · [m-card-Tabellen](card-labels.csv)

Für jeden Stand die [vorhandene Toolchain](../../007-b-057/README.md) verwenden. In einer sauberen Kopie mit initialisierten Submodulen `sh build.sh --release 0.4.58` und separat `sh build.sh --card --release 0.4.58` ausführen. ELF und Pass-IR je Ziel vor dem nächsten Build sichern. Nicht vom Folgecommit mit der nächsten freien Nummer bauen.

| Kennung im CSV | Reproduktion |
|---|---|
| base | `5d40f07` unverändert, ID `35B18420` |
| trial | base mit dem obigen ursprünglichen Zeigerpatch, ID `35B18420` |
| control | base mit ausschließlich `app/fm1.toml` aus `55495f5`, ID `732A4B6F` |
| safe | `55495f5` einschließlich Auswahl, Grenzen und Tests, ID `732A4B6F` |

Die Quellhashes von trial und control im Log sind lokale Messcommits. Die Tabelle gibt ihre vollständigen Unterschiede zu base an. Für die Stapelanalyse wurde `FM1B_OPT_IR=1` gesetzt, bei control blieb die zusätzliche IR-Ausgabe aus. Die vier Pakete pro Ziel haben dieselbe numerische Versionskennung. Nur das Standard-Paket aus safe wird weitergegeben.

- [ELF-Abgleich](audit.py) mit Python, readelf und nm. Direkt nach dem Gerätebuild z. B. `python3 audit.py control.elf app/build/loom.elf app/build/unity.pass.ll app/build/o2/*.pass.ll`. Für m-card das zugehörige Referenz-ELF und `loom-card.elf` verwenden. Beide Vergleiche gegen base und control ergaben gleiche CSV-Dateien. Die Prüfung umfasst auch eingebettete Nullbytes. Standard 51 Tabellen mit 487 Zeigern, m-card 48 mit 455.
- Alle neun [Tests der Platzierungsregeln](../../../../tests/host/shroom_flash_test.py) bestanden. Die echten Startdaten von base, trial und safe wurden je Ziel mit dem C-Decoder rekonstruiert und beschädigte Eingaben getestet. Das Ressourcenabbild ist unverändert. OTA und Loader-Simulation in beiden Richtungen bestanden, Standard gegen 0.4.57, m-card gegen 0.4.56.
- 1.603 DSP-Hashes stimmen mit L1 überein. 40 Host-Ausgaben, davon 34 PNGs, stimmen mit 0.4.57 überein. Die Hostprogramme unterscheiden sich nur bei den Build-Kennungen. Start, Ressourcen, Workshop, Latch, Navigation, HARMONIZE, Loop-Korrektur und [Projekt-Rundlauf](../../007-b-057/roundtrip.py) auf Testkopien bestanden. Die Dateinamen mit 56 und 57 im Rundlauf sind feste Skriptbezeichnungen für alt und neu, hier 0.4.57 und 0.4.58. Die komplette Gerätesimulation wurde nicht erneut durchlaufen. Die geänderte Platzierung ist nur im Geräte-ELF sichtbar.
- Installer und Emulator wurden lokal in Chromium geladen. Das eingebettete Paket, die Ressourcen, der Bootloader und die Werksklänge wurden geprüft. Die vier Standard- und sechs m-card-Compilerwarnungen gab es bereits auf der Basis.
- Die statischen Maxima für Hauptstack, verschachtelte Interrupts und zweiten Kern bleiben auf Standard bei 5.848 / 6.172 / 2.712 B, auf m-card bei 10.516 / 6.400 / 2.668 B. Zusätzlicher freier SRAM vergrößert die reservierten Stacks nicht.

## Was noch offen ist

Am Standard-FM-1 den Kaltstart sowie die Namen in beiden Schriftgrößen prüfen, besonders Regler, Drums, Effekte, SELECT und HOME. Ein HARMONIZE-Loop mit Auftakt ist ein sinnvoller Musiktest. Startdauer und physische Stackmarken sind ungemessen. Vor einer m-card-Freigabe bleibt die [Stackprüfung beim SFZ-Laden und bei hoher Audiolast](../../007-loop-057/README.md) offen. 008 bleibt wegen der Downgrade-Verluste gesperrt. Beim Song Builder zunächst den Aufwand für Scene-Kopien und Rollen-Mutes gegen das verbleibende Budget messen.
