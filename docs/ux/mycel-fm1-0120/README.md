# MYCEL 0.12.0 · FM-1 mit m-card

**Teststand für HeiaH und Claude.** Basis ist MYCEL 0.11.0 (`8658730`), Quellstand [01e702f](https://github.com/HeiaH/HeiaH-Shroom/commit/01e702fc5fff9d69a4ac104fcecc7d74d01d46d8). Die [Griffregeln](https://github.com/HeiaH/HeiaH-Shroom/blob/mycel/docs/ux/MYCEL-GRIFFREGELN.md) und die [Faden-Studie](https://github.com/HeiaH/HeiaH-Shroom/tree/mycel/docs/ux/mycel-r3) kommen vom Designzweig. Das Gerät verwendet eine angepasste dunkle Palette. SAVE → SEL bleibt ein Vorschlag für den Praxistest.

## Installation

Projekte und bisherigen Slot vorher sichern. Der Weg über Slots kann den internen Speicher löschen. Für die Projekte auf der Karte gelten die [MYCEL-Regeln](../../MYCEL.md#projekte-auf-der-m-card). Auf der Karte liegt MYCEL unter `/FM1/MYCEL`.

- Für Chrome die [Installer-Datei](index.html) über „Download raw file“ herunterladen. Die Firmware ist eingebettet. Der Installer bietet keinen Bootloaderwechsel an.
- Für m-bootloader und Slots gibt es dasselbe [FWSC-Paket](mycel-card-0.12.0.fwsc). Eine Installation genügt.
- Das Paket hat die Kennung `FM-1_1690001200` und die Build-ID `965914BE`. [SHA-256 für beide Dateien](SHA256SUMS). Die erste Zeile im Buildprotokoll nennt die allgemeine Versionsprüfung. Maßgeblich für die Variante sind die Paketzeile und der geprüfte FWSC-Header.

## Bitte am Gerät prüfen

1. Im Kurs den Filter öffnen und schließen. Folgt der Pfeil der richtigen Drehrichtung am abgebildeten Regler und verschwindet er beim Zuhören? Der Pfeil läuft im Tempo, auch bei stehendem Transport. Nach dem Start lässt sich der Kurs mit OCT−, OCT+, GLO und EDIT zusammen verlassen.
2. Aus der Übersicht SEQ zweimal drücken. Sind die Schritte sofort erkennbar? Auf GLO wechselt der zweite Druck zu MUTE. Die Spur bleibt an ihrer Position.
3. HOME + W2 zweimal für die beiden Harmony-Ebenen, W2 halten und W9 antippen. Während der offenen Vorschau mit EDIT oder einem Spurwechsel versuchen wegzuspringen. Der Entwurf soll bis HOME oder SEL bleiben.
4. SAVE öffnet die Plätze. Auch ein zweites SAVE darf nichts schreiben. HOME bricht ab, SEL bestätigt. An einem Testprojekt einen anderen Platz wählen, den Schutz von belegten Plätzen prüfen und nach beendetem Schreibvorgang neu laden. Nach einem fehlgeschlagenen Wechsel muss der bisherige Platz erhalten bleiben.

## 28 Displayzustände aus dem C-Host

Die Bilder zeigen reale Renderausgaben mit 240 × 240 Pixeln. Die Collage ist keine Aufnahme vom LCD. Der Bildschirmaufbau ist an die Firmware angepasst.

![Start, HOME, SEQ, GLO, EDIT, Harmony, Groove, FX, ARP, Werkzeuge, Speichern und Aufnahme](Display.png)

Oben Filter auf, Filter zu und Zuhören. Unten zwei Phasen des ARP-Pfeils und eine Speicherbestätigung.

![Drehrichtung und Rückmeldung](Regler.png)

## Messungen und Grenzen

- [Build](Build.txt) mit 78.736 B freiem App-Flash und 26.600 B freiem SRAM einschließlich 600 B Poolreserve. Sieben Compilerwarnungen sind im Protokoll sichtbar.
- [Tests](Tests.txt) mit 50 Hostfällen und 1.768 Prüfungen, zusätzlich 255 Prüfungen im Tutorial und 30 auf einem temporären FAT32-Abbild. 36 × 180 zufällige Bedienereignisse endeten ohne hängende Stimmen, Tasten oder MIDI-Noten. Alle drei Paketbereiche bestehen die CRC- und Bereichsprüfung. Chromium hat den Installer auf localhost geladen, die eingebettete Firmware verglichen und den Download geprüft. Die USB-Installation wurde nicht gestartet.
- [Stack](Stack.txt) enthält beide Ergebnisse. Der allgemeine Prüfer `stack.py` scheitert an angenommenen Rekursionen über `fls_erase → bk_load`. Die [Ergänzung](../../../tests/baukasten/stack_card.py) prüft für das gelinkte m-card-Bild die indirekten Aufrufe mit ELF, Disassembly und optimierter LLVM-IR. Der Lösch-Callback ist `card_gap_pump`, der optionale BLE-Stream-Callback bleibt leer. Die Grenzen bleiben unverändert.

| Stack | Statisch ermittelt | Grenze |
|---|---:|---:|
| Hauptkern | 8.468 B | 12.288 B |
| Kern 2 | 2.708 B | 4.096 B |
| Verschachtelte Interrupts | 6.196 B | 7.936 B |

Physischer FM-1, Kaltstart mit m-bootloader, SD-Schreibvorgänge am Gerät, USB-Übertragung und tatsächliche Stapelauslastung sind offen. Dieses Paket ist ausschließlich für m-card. Die öffentliche Installerseite bleibt beim bisherigen Stand.

## Nachprüfung

Quellstand `01e702f` mit passenden Submodulen und vorhandener Toolchain verwenden. Die zusätzliche Stackprüfung liegt im nachfolgenden Prüfcommit und kann von dort separat ausgeführt werden. Der Release-Befehl erwartet das Register vor der Eintragung von 0.12.0.

```sh
FM1B_OPT_IR=1 ./build.sh --mycel --card --release 0.12.0
python3 tools/mycel_page.py app/build/mycel-card-0.12.0.fwsc build/installer
python3 tests/baukasten/stack.py app/build/mycel-card.elf
python3 tests/baukasten/stack_card.py app/build/mycel-card.elf
./build.sh --mycel --card --host
python3 tests/baukasten/run.py --host app/build/host/mycel-card_host
python3 tests/baukasten/card_save.py app/build/host/mycel-card_host
python3 tests/baukasten/held.py app/build/host/mycel-card_host
```

Der zusätzliche Kurslauf nutzt `tests/baukasten/tutor/walk.xy` mit einem frischen FAT32-Testabbild, davor die Hostbefehle `sd card.img` und `cardin`, mit `SHROOM_START=1 MYCEL_TUTOR=1`. Für die konkreten Griffe siehe [grips.xy](../../../tests/baukasten/grips.xy) und [faden.xy](../../../tests/baukasten/faden.xy).
