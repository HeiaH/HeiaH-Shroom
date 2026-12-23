# SHROOM NEXT 0.4.66 · Baukasten und Harmony

[Testauftrag 012](../../../auftraege/012-baukasten-firmware.md) · [Quellstand cc63afc](https://github.com/HeiaH/HeiaH-Shroom/tree/cc63afc8a18568bbaf2c4e666e71ee31c54ae90e) · [Änderungen ab PR #38](https://github.com/HeiaH/HeiaH-Shroom/compare/93dc5a6...cc63afc) · [SHA-256](SHA256SUMS)

**Teststand zur Prüfung vor dem Flashen.** Die Hardwareabnahme steht aus. Der Baukasten umfasst den Kern und Harmony. **Kein Autosave.** Bis zum nächsten manuellen SAVE sind Änderungen flüchtig. Vor dem Wechsel Projekte, Presets, Samples und die ganze Karte sichern. Den öffentlichen Standard-Installer haben wir unverändert gelassen.

## Pakete

| FM-1 | Paket | Firmwarekennung | Bytes | App-Flash frei | SRAM frei inkl. pool_spare |
|---|---|---|---:|---:|---:|
| **m-card** | [loom-card-0.4.66.fwsc](files/loom-card-0.4.66.fwsc) | `FM-1_16000466` | 743.700 | 175.384 | 29.496 |
| Standard | [loom-0.4.66.fwsc](files/loom-0.4.66.fwsc) | `FM-1_10000466` | 723.220 | 163.132 | 29.464 |

Beide Builds heißen im Crashlog `FB217ACA`. Zur Unterscheidung immer die Firmwarekennung mit angeben. [m-card-Build](logs/devcard-build.log) · [Standard-Build](logs/devstd-build.log) · [ELF und Ressourcen zur Diagnose](files/SHROOM-0.4.66-Diagnose.zip)

**Mit installierten m-apps Slots** die m-card-Datei in GitHub über „Download raw file“ herunterladen, die [Prüfsumme](SHA256SUMS) vergleichen und die Datei unverändert nach `/MBOOT/SLOTS/FM1/loom-card-0.4.66.fwsc` kopieren. Sie erscheint unter „Install firmware“. Das Kopieren allein lässt die laufende Firmware in Ruhe. Erst die Installation schreibt den Firmwarebereich neu. Den bisherigen Slot und die SD-Karte vorher separat sichern. Slots enthält keine Kartenordner. Den vorhandenen m-bootloader beibehalten.

**Für Chrome über USB** das [Offline-ZIP](files/SHROOM-0.4.66-Offline.zip) entpacken. Für m-card `shroom-card-installer.html`, für Standard `shroom-installer.html` öffnen. Die 20 Werksdateien unter `FM1/SHROOM/FACTORY` im ZIP sind bytegleich mit 0.4.64 m-card. Bei vollständigem Altbestand nichts kopieren. Bei Bedarf nur fehlende Klänge ergänzen. Kein Austausch von Projektordnern.

**Rückweg** auf den gesicherten Slot mit seiner Kartenkopie. Für die klassische Oberfläche stehen auch [0.4.64 m-card · 16A312D7](files/loom-card-0.4.64.fwsc) und [0.4.64 Standard · D5AE0ED7](files/loom-0.4.64.fwsc) zur Verfügung. Die Firmwaredateien enthalten keine persönlichen Projekte. Beide stimmen mit den registrierten Prüfsummen überein ([Karte](../../../auftraege/010-probe/ergebnisse/nachabnahme/pack64.log), [Standard](../fm1-065/SHA256SUMS-064)). Variantenwechsel kann interne Projekte löschen. Nach SAVE im Format 200 kann 0.4.61 den Platz als leer anzeigen. Vor jeder Neuanlage das ursprüngliche Backup einspielen.

## Vom Filter zum Akkord und zurück

Am Start K4 drehen, dann EDIT. In einem leeren Projekt mit T3-Synth und spielbarem T2 genügen drei Griffe. Die Bilder stammen aus dem C-Host. Alle 13 gespeicherten Ansichten sind zwischen beiden Varianten pixelgleich.

| Filter | 1 · HOME + W2 | 2 · K4 rechts | 3 · HOME |
|---|---|---|---|
| ![T3 Filter](img/03-sound.png) | ![Vorschau C G Am F](img/04-chord.png) | ![Übernommen mit Bass](img/05-bass.png) | ![Filter wieder 107](img/06-back.png) |

K4 übernimmt die angezeigte Folge und die Basszuordnung sofort in den Arbeitsspeicher. „TAKEN“ bestätigt die Übernahme. Bei einer Routingfrage SEL zum Bestätigen oder HOME zum Abbrechen. HOME + REC nimmt die Änderung zusammen zurück, HOME + PLAY wiederholt sie. Erst SAVE schreibt ins Projekt. K1 bis K3 bleiben Vorschau, bis du mit SEL übernimmst oder den Bass wechselst.

| Übersicht T2 | Raster T2 | Klang T2 | Harmony · SEL |
|---|---|---|---|
| ![T2 HM](img/t2-overview.png) | ![Raster pausiert](img/t2-grid.png) | ![Harmony plays](img/t2-sound.png) | ![Hide und Remove](img/remove.png) |

- **H2** · T2 spielt den Bass der Folge. Das eigene Pattern bleibt sichtbar, seine Noten ruhen. Mit K4 auf Off und gegebenenfalls SEL kommen sie zurück. Live-Tasten bleiben spielbar.
- **H3** · SEL ohne offenen Entwurf öffnet die Details. SELECT auf „Remove“, SEL entfernt die lokale Folge auch nach SAVE und Neustart. „Hide“ blendet nur aus. Die letzte lokale Folge gibt den Bass frei, sofern keine Kette oder weitere Scene die Zuordnung braucht.
- **N3** · Ein Pfeil auf einer Taste markiert „Play“. Die Musiknote bleibt für „Melody“ auf dem [Startbild](img/01-start.png).

## Prüfpunkte für Claude

- **F1** · [Standard](logs/kit-std.log) hat 550 Einzelprüfungen, [m-card](logs/kit-card.log) 536. Der Standard-Host lädt zusätzlich ein echtes 0.4.61-Hostabbild, ändert Filter und Harmonie und stoppt sechs Sekunden. Ohne SAVE bleibt der Speicher bytegleich. 0.4.64 Standard liest das explizit gespeicherte Projekt bytegleich zurück.
- **H1–H3** · [T2 mit vier eigenen Steps](../../../../tests/baukasten/bass.xy) zählt echte Step-Anschläge am Synth. [Zwei Scenes](../../../../tests/baukasten/scenes.xy) prüfen Bestätigen, Abbruch und Entfernen ohne Nebenwirkung auf den anderen Teil. [Neustart](../../../../tests/baukasten/remove.xy) prüft Entfernen, Undo, Redo und zweites SAVE.
- **F2** · [Vorher](logs/f2-before.log) blieb eine Stimme im [Originalfall](../../../auftraege/012-probe/haengende-note.xy) aktiv. Nach einem Tonwechsel konnte dieselbe Step-Kennung zweimal im Mono-Stapel vorkommen. Die Freigabe entfernt nun alle Einträge mit der Kennung. Andere gehaltene Tasten bleiben im Stapel.
- **F3** · [Vorher](logs/f3-before.log) blieb eine externe Note offen. Der Baukasten merkt die gespielte Tonhöhe je Spur und Eingangston. Dadurch teilen sich W3 und W15 nach OCT+ keinen Eintrag mehr. Die Tabelle braucht 992 B mehr SRAM als die bisherige Zuordnung. Beide Nachstellungen sind Teil von run.py. Zusätzlich je 36 reproduzierbare Läufe mit je 180 Eingaben in [Standard](logs/std-held.log) und [m-card](logs/card-held.log). [1.603 DSP-Vergleiche](logs/dsp.log) unverändert.
- **Karte** · [0.4.64 m-card → 0.4.66 → zurück](logs/card-064.log) mit temporärem FAT32-Abbild. SHRM/200 und CRC nach SAVE, Neustart, Laden von Karte mit leerem internen Speicher, Rückvergleich des Projekts, Start ohne Karte mit internem Projekt, Klavier-WAV von der Karte. [Projektschutz 010](logs/protect.log) umfasst abgebrochenen Restore, fremde Plätze, abgebrochene Kopien, Schreibschutz, vollen Datenträger, defekte Alt-Header und Rücklesefehler.
- **Pakete** · [FWSC-Prüfung](logs/slots.log) nach dem [FM-1-Layout von Slots](https://github.com/jvitkauskas/m-apps/blob/main/apps/slots/slotfile.rs) mit Paketkennung, Header-, Listen- und Daten-CRCs, Sektorgrenzen und überlappungsfreien Regionen. Die Ressourcen sind eingebettet. C-Tests für Boot-Paket, OTA und Loader in beide Richtungen liegen unter [logs](logs/). [Chromium](logs/installers.log) hat beide entpackten HTML-Dateien über lokales HTTP mit aktiver Installationsschaltfläche und abgewähltem Bootloader geöffnet. Direkte file-URLs sind in der Testumgebung gesperrt. Kein MIDI-Zugriff, kein Flashen.
- **Grenzen** · Noch ausstehend sind die unabhängige Prüfung und der [FM-1-Test mit Slots](../../../auftraege/012-baukasten-firmware.md). Hosttests belegen keine SD-Latenzen, Stromausfallsicherheit oder die Bedienbarkeit am echten Gerät.

## Ergänzende Regression und Downloads

Die [klassische Standard-Suite](logs/classic-std.log) und die [klassische Karten-Suite](logs/classic-card.log) endeten mit Exitcode 0. Sie prüfen den gemeinsamen Unterbau mit der bisherigen Oberfläche. Die oben genannten Baukastenläufe sind separat. Alle 259 Standard-Szenarien liefen durch. Mangels Emscripten blieben die WebAssembly-Emulator- und Exporttests aus. Die Browserprüfungen der Slices-, Kit- und Karten-Sample-Seiten erfordern die spezielle Playwright/axe-Umgebung von fm1-reader. Auch „kit-page“ wurde intern übersprungen, obwohl der äußere Runner „ok“ ausgibt.

Die sechs Dateien in [files](files/) wurden nach dem Push von [3382933](https://github.com/HeiaH/HeiaH-Shroom/commit/3382933c92434d5c64ba4549932bb2ef5cf1fac2) ohne Anmeldung von GitHub zurückgeladen. [Alle sechs antworteten mit HTTP 200 und stimmten per SHA-256 überein](logs/downloads.log). Die Downloads lassen sich auch direkt über [m-card](https://raw.githubusercontent.com/HeiaH/HeiaH-Shroom/3382933c92434d5c64ba4549932bb2ef5cf1fac2/docs/ux/baukasten/fm1-066/files/loom-card-0.4.66.fwsc), [Standard](https://raw.githubusercontent.com/HeiaH/HeiaH-Shroom/3382933c92434d5c64ba4549932bb2ef5cf1fac2/docs/ux/baukasten/fm1-066/files/loom-0.4.66.fwsc) und das [Offline-Paket](https://raw.githubusercontent.com/HeiaH/HeiaH-Shroom/3382933c92434d5c64ba4549932bb2ef5cf1fac2/docs/ux/baukasten/fm1-066/files/SHROOM-0.4.66-Offline.zip) abrufen.

## Statische Stackanalyse in Byte

| Ziel | Hauptpfad / 12.288 | IRQ verschachtelt / 7.936 | Zweiter Kern / 4.096 |
|---|---:|---:|---:|
| [Standard](logs/std-analysis.log) | 4.380 | 5.900 | 2.712 |
| [m-card](logs/card-analysis.log) | 10.072 | 6.144 | 2.668 |

Für den indirekten Aufruf in s_note_on prüft [stack.py](../../../../tests/baukasten/stack.py) das Ziel in der optimierten LLVM-Ausgabe und im Disassembly. Auf der Karte verbleiben rechnerisch 2.216 B am Hauptpfad. Reale Spitzen beim Laden eigener Instrumente am FM-1 beobachten.

## Nachbau

Für die Gerätepakete einen separaten sauberen Checkout von `cc63afc` samt Submodulen verwenden. Im aktuellen Branch ist die nächste Nummer nach der Registrierung bereits 0.4.67. Bestehende Toolchain pi32v2 LLVM 23.1.8-1 mit UPKR und SDK wie in [BUILDING.md](../../../../BUILDING.md) verwenden. Für die Analyse die Testskripte aus diesem Review auf die zwei getrennten Build-Verzeichnisse anwenden.

```sh
FM1B_OPT_IR=1 sh build.sh --release 0.4.66
FM1B_OPT_IR=1 sh build.sh --card --release 0.4.66
```

Die zusätzlichen Prüfskripte liegen im aktuellen [Testordner](../../../../tests/baukasten/). Für die Altstände jeweils den Host aus dem angegebenen Quellstand separat bauen. Die Variablen zeigen auf die absoluten Pfade der Hostprogramme und der Gerätepakete.

```sh
sh build.sh --baukasten --host
sh build.sh --baukasten --card --host
python3 tests/baukasten/run.py --host "$STD" --from061 "$STD061" --classic "$STD064"
python3 tests/baukasten/run.py --host "$CARD"
python3 tests/baukasten/held.py "$STD"
python3 tests/baukasten/held.py "$CARD"
python3 tests/baukasten/card.py "$CARD" "$CARD064"
python3 tests/card/protect.py --baukasten "$CARD"
python3 tests/baukasten/slots.py "$FWSC_STD" "$FWSC_CARD"
python3 tests/baukasten/stack.py "$ELF_STD"
python3 tests/baukasten/stack.py "$ELF_CARD"
```

**Quellen und Lizenzen** · Firmware als Gesamtwerk GPL-3.0-only. [Lizenztext](../../../../COPYING), [Einzelnachweise](../../../../LICENSING.md), [Quellen 0.4.66](https://github.com/HeiaH/HeiaH-Shroom/tree/cc63afc8a18568bbaf2c4e666e71ee31c54ae90e), [0.4.64 m-card](https://github.com/HeiaH/HeiaH-Shroom/tree/9cb229e60f4f332971873727f3129bae810b5e73), [0.4.64 Standard](https://github.com/HeiaH/HeiaH-Shroom/tree/6a96852bbb02f4f0b7ec68593744d2d46b1852c0), [0.4.61 Standard](https://github.com/HeiaH/HeiaH-Shroom/tree/e38e59d).
