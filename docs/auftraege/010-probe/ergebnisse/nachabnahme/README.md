# 010 nach PR #36 · Abgebrochene Wiederherstellung und Wechsel zu LOOM

**0.4.64 m-card ist ein privater Teststand.** Mit einer Kopie der FAT32-Karte und einer unabhängigen Sicherung aller Projekte und Presets testen. Der [Rückweg](../../../../SHROOM-HANDBUCH.md#projektschutz-im-teststand-0464) braucht die Sicherung und Kartenkopie von vor dem Update. 0.4.63 kann Format 200 nicht laden.

## Befund am Host

| Probe mit zehn Sektoren | [Vor N1](before.log) | [Nach N1](after.log) |
|---|---|---|
| LOOM speichert nach SHROOM, beide auf Platz 1 | OK | OK |
| N2 · LOOM speichert nach SHROOM auf verschiedenen Plätzen | FAIL | FAIL |
| N1 · Nach abgebrochenem Restore und Firmwarewechsel ist Platz 2 weiter bei 133 BPM | FAIL | OK |

**N1.** Der [Fix](https://github.com/HeiaH/HeiaH-Shroom/commit/9cb229e60f4f332971873727f3129bae810b5e73) prüft beim Einbinden der Karte auf eigene und fremde interne Projekte. Nur wenn beides fehlt, wird die bisherige Wiederaufnahme eines abgeschlossenen Restores ausgeführt. Sonst entfernt SHROOM die angefangenen .NEW-Dateien **vor** der Freigabe fremder interner Plätze. Ein Fehler dabei sperrt den Import. Damit kann ein Neustart zwischen Freigabe und Aufräumen die Reste nicht nachträglich als gültigen Restore behandeln.

**N2.** Die rote Zeile für verschiedene Plätze ist weiterhin ein echter Befund in LOOM. Beide Firmwares im Test auf Platz 1 lassen. Beim unerwarteten Öffnen von Standardwerten nicht speichern. Bei `NOT SAVED` anhalten. LOOM wurde nicht geändert.

## Nachprüfen

Wie im [Nachbau nach #34](../nacharbeit/README.md#nachbau) temporäre FAT32-Abbilder verwenden. Für [nachabnahme.sh](../../nachabnahme.sh) den [Sektor-Patch](../../speicherplatz-host.patch) in den getrennten SHROOM- und LOOM-Hostkopien anwenden. Als SHROOM-Vergleich dienen die App vor dem Fix und `9cb229e`, als LOOM `4ac0f95`. Die Einzelurteile im Protokoll prüfen, das Skript liefert auch bei FAIL Exitcode 0.

```sh
sh "$P/nachabnahme.sh" "$H" "$L/loom-card_host" "$LIMIT/test.img"
```

- [Kartensuite](card-suite.log) und [Vier-Host-Probe](all4.log) mit den neuen Fällen in [protect.py](../../../../../tests/card/protect.py). Die Probe simuliert einen Löschauftrag und einen unvollständigen Austausch, vergleicht alle bestehenden Projektdateien byteweise und prüft bei Schreibschutz auch die internen Slots. Die Gegenprobe bei leerem Flash übernimmt den bestätigten Löschauftrag.
- [Platzmangel und kurzes K0](platz.log) und [drei Firmwarewechsel](switch.log) bestanden.
- [Installer](browser.log) in Chromium 151 über den lokalen Webserver und aus der entpackten HTML-Datei getestet. Bestätigungsdialog abgebrochen. Die FWSC, Ressourcen, der optionale Bootloader und 20 Werksdateien wurden beim Verpacken geprüft. Der Bootloader ist abgewählt.
- Keine Änderung am Standard-Pfad. Keine neue vollständige Standard- oder DSP-Abnahme. SD-Schreibzeiten, Stromausfall mitten im Sektor, m-apps Slots und die echte Installation bleiben am FM-1 zu prüfen.

## Geräte-Builds

| m-card | Quellstand | Kennung | Build | Flash frei | SRAM frei | Prüfsummen |
|---|---|---|---|---:|---:|---|
| [0.4.64](clean.log) | `9cb229e` | `FM-1_16000464` | `16A312D7` | 11.664 B | 10.672 B | [FWSC und HTML](pack64.log) |
| [0.4.63](basecard.log) | `aa71b53` | `FM-1_16000463` | `DC3DA547` | 13.392 B | 10.672 B | [FWSC und HTML](pack63.log) |

Beide Builds stammen aus getrennten Quellkopien mit der vorhandenen Toolchain und `sh build.sh --card --release VERSION`. Das Paket enthält die jeweilige Firmware und Ressourcen. Der Projektschutz benötigt gegenüber 0.4.63 insgesamt 1.728 der vereinbarten 1.800 B Flash. Der [statische Stack](stack.log) liegt für 0.4.64 bei 10.508 B im Hauptpfad, 6.396 B IRQ und 2.668 B auf dem zweiten Kern. Die Protokolle enthalten gekürzte lokale Pfade.
