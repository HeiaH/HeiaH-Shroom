# L1 · Namenstabellen · Messung vor HARMONIZE

Auf Standard und m-card spart der [Prüfpatch](L1.patch) jeweils **1.084 Byte App-Flash**, bei unverändertem freiem SRAM. Er liegt allein als Diff vor. Die Firmware auf `shroom-next`, die Installer und die Projektformate bleiben unverändert.

[Messwerte](data/memory.csv) · [Buildprotokolle](data/builds.log) · [Inventar](data/inventory.csv) · [Tests und Wiederholungen](data/tests.log) · [Anleitung zur Nachprüfung](checks/README.md)

## Messbasis

Isolierter Export von [4bf6d01](https://github.com/HeiaH/HeiaH-Shroom/commit/4bf6d018cc51ea527f2cba4972ce611bf54abea2), Version 0.4.56 vor 007. Die Bäume für `app`, `tools`, `tests` und `build.sh` stimmen mit [7980c86](https://github.com/HeiaH/HeiaH-Shroom/commit/7980c86167688740008104d0b95a7f2bcb2ff373) überein. Alle 36 Dateien des angewandten Diffs wurden gegen die tatsächlich gemessenen Quellen verglichen. Identische Compileroptionen, gleiches UI-Textbudget, identische Funktionsauswahl.

| Ziel | Build | App belegt | Flash frei | über 8.192 B | SRAM frei | SRAM über 8.192 B |
|---|---|---:|---:|---:|---:|---:|
| Standard Basis | A787FAF2 | 586.728 | 11.220 | 3.028 | 15.344 | 7.152 |
| Standard L1 | 6289B9C8 | 585.644 | 12.304 | 4.112 | 15.344 | 7.152 |
| m-card Basis | A787FAF2 | 677.672 | 14.484 | 6.292 | 14.840 | 6.648 |
| m-card L1 | 6289B9C8 | 676.588 | 15.568 | 7.376 | 14.840 | 6.648 |

Werte in Byte. Die Standardbasis wurde neu gebaut und stimmt als ELF bytegenau mit dem vorhandenen Referenzbuild überein. Für die m-card-Basis wurden das archivierte ELF, Größen und Protokoll aus `4239ce4` verwendet. L1 wurde für beide Targets neu gebaut. Die Git-Prüfung meldet in den Exporten ohne `.git` erwartungsgemäß `source unverified`. Es sind Messbilder mit derselben Paketversion, keine Upgrade-Pakete.

## Was tatsächlich Platz spart

Die [Schätzung für L1](../../SHROOM-SPEICHER-050.md) ging von 1,5 bis 2,5 KB aus. Das ELF bestätigt 123 Tabellen mit mindestens vier Einträgen und 4.692 Byte Zeigern. Der Linker teilt aber bereits gleiche Wörter und Wortenden. Ein zusammenhängender String kann dieselben Zeichen mehrfach speichern. Zusätzlich kostet das Auslesen Code.

| Versuch | Standard gespart | zusätzlicher SRAM | Einordnung |
|---|---:|---:|---|
| first | 424 B | 0 B | 58 Listen, vor allem DSP-Beschriftungen |
| broad | 908 B | 0 B | größere Auswahl mit UI-Listen |
| pick, der Prüfpatch L1 | **1.084 B** | **0 B** | gezielte Auswahl, Effektnamen aus dem vorhandenen Katalog |
| ptr, separater Messversuch | 2.488 B | 4.544 B | Zeigertabellen im UPKR-Datenstrom. Nur Standard gemessen |

Die vier Werte sind Alternativen. Nur `pick` hat die volle Prüfung durchlaufen. Der [Zeigerversuch](checks/pointers-experiment.patch) kostet mehr als die Hälfte des Spielraums im SRAM. Er lässt 10.800 B SRAM und 13.708 B Flash frei. Er ändert die Platzierung beim Booten, ohne die Build-ID der Basis zu ändern. Keine Freigabe, keine Prüfung der Frühstartpfade, kein m-card- oder Hardwaretest dafür. L2 und die Anhebung von `UI_TEXT_LIMIT` aus L3 blieben außen vor.

L1 ersetzt 77 der 123 Tabellen und 15 kleinere. 91 Listen sind durch Nullbytes getrennt. Die 20 Einträge von `EF_N` kommen direkt aus `EFX`. Häufig wiederholte oder stark geteilte Listen wie `EG_KNOB`, `dk_text` und `WORD` bleiben als Zeigertabellen erhalten. Die Standardsektion `.text` einschließlich schreibgeschützter Daten schrumpft um 1.076 B, der gepackte Bootteil um weitere 8 B.

## Nachweise und Grenzen

- [ELF-Abgleich](data/labels.log) · Beide Targets enthalten alle 720 umgestellten Namen in der bisherigen Reihenfolge. Auch alle übrigen erkannten Namenstabellen stimmen überein. [Prüfsummen je Liste](checks/labels.csv).
- [Display](data/screens.csv) · 17.445 PNGs sind bytegleich. Die 612 regulären Aufnahmen, fünf Startbilder und vier zusätzliche Layoutläufe mit je 4.207 Aufnahmen decken beide Schriftgrößen mit und ohne installierte Ressourcen ab. Verglichen wurden sämtliche Bytes der PNG-Dateien, ohne Maskierung. Im Debug-Bild hängt der angezeigte CPU-Spitzenwert von der Laufzeit des Hosts ab. Für den Bildvergleich erhielten beide Hosts dieselben Profilerticks.
- [Klang](data/dsp.txt) · Beide C-Läufe ergeben alle 1.603 Referenzwerte identisch. [Projekte](data/projects.csv) · 20 Testprojekte, darunter House, Neo Soul und neun Melodievarianten. Neuanlage, Speicherabbild, Laden des Referenzstands, PCM inklusive WAV-Header und erneutes Speichern sind jeweils bytegleich. Die Web- und Kit-Kataloge stimmen ebenfalls überein.
- [Wiederholungen](data/repeat.csv) · Im ersten Versuch gab es ein abweichendes Debug-Bild und einen abweichenden WAV-Vergleich für Melodie 6. Der CPU-Wert schwankt bereits auf der unveränderten Basis. Die WAV-Abweichung ließ sich in 40 Einzelwiederholungen nicht reproduzieren. Die genaue Ursache ist offen. Der vollständige Projektvergleich nutzt die Zeitvorgaben der bestehenden Groove- und Melodietests.
- [Host-Suite](data/tests.log) · Alle 300 regulären Gruppen, davon 239 Szenarien, sowie zwei zusätzliche Webprüfungen sind nach Einzelwiederholungen grün. Der erste Lauf scheiterte bei zwei Updatesimulationen am relativen Pfad der ausgelagerten Testkopie und beim Kompilieren des Stresstests an temporärem Speicherplatz. Die Wiederholungen mit normaler Verzeichnisstruktur und Compiler-Pipe bestanden einschließlich ASan, UBSan und TSan. Die 20 Projektvergleiche liefen zweimal mit identischen Prüfsummen.
- Hardware und reale UI-Latenz sind offen. Der Namenszugriff geht je nach Index bis zu 201 Byte durch eine einzelne Liste. Der physische FM-1, Kaltstart und SD-Karte wurden nicht getestet. Der m-card-Nachweis umfasst Build und ELF-Tabellen. Die Host-Suite lief für Standard.

## Für Claude und die nächste Entscheidung

1. Bitte bei `tp_name()` die dynamischen LFO-Ziele und die Zuordnung zum Effektkatalog prüfen. Auch die Grenzen der Aufrufer von `ui_label()` sind wichtig. Der Leser erwartet gültige Indizes. Bei neuen Listen müssen Reihenfolge und Anzahl erhalten bleiben. Das interne C-Interface für Aufrufer von `tp_info_t.names` hat sich geändert.
2. Nach dem Review steht der Hörvergleich R2 gegen B mit Pad und Pluck an. B wurde hier weder angewendet noch freigegeben. Bei exakt additiver Wirkung würden auf Standard 12.304 − 2.700 = **9.604 B** frei bleiben, davon **1.412 B** über der Reserve. Das ist eine Rechnung. Einen gemeinsamen Build gab es nicht. Der Aufpreis von 007 selbst bleibt bisher 700 B über dem 2.000-B-Limit.
3. Die Bassprüfung bekommt eine eigene, stilübergreifende Abnahme. 008 bleibt wegen der Downgrade-Verluste gesperrt. Die R3-Unterlagen bleiben bis zum Abschluss von 007 verfügbar.
