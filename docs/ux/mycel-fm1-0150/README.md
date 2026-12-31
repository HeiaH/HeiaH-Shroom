# MYCEL 0.15.0 · FM-1 mit m-card

**Gerätetest offen.** Quellcommit [4425644](https://github.com/HeiaH/HeiaH-Shroom/commit/4425644003aa560e4b50153f60adf6f30291d553) auf `codex/mycel-0.15.0`.
Basis ist Claudes 0.14.0 mit Hinweisskizze auf `a93c300`. Das klassische SHROOM und der öffentliche Pages-Installer bleiben unverändert.

- [FWSC für m-apps Slots](mycel-card-0.15.0.fwsc) über **Download raw file** holen und mit der Endung `.fwsc` auf die SD-Karte legen.
- [Chrome-Installer](index.html) über **Download raw file** speichern, anschließend die gespeicherte HTML-Datei in Chrome öffnen. Die Firmware und Ressourcen sind eingebettet. Der Installer bietet keinen Bootloader-Wechsel an.
- [SHA-256](SHA256SUMS) · [Testprotokoll](tests.txt) · [Build](build.txt) · [Stack](stack.txt)
- Vor dem Wechsel Projekte sichern und den bisherigen Slot als Rückweg behalten. Beim Test möglichst eine Kopie verwenden.

## Messung

| FM-1 m-card | 0.15.0 |
|---|---|
| Kennung und Build | `FM-1_1690001500` · `CA1BFDE2` |
| FWSC | 743.956 B |
| App-Flash frei | 37.632 B |
| SRAM frei | 9.456 B, davon 600 B Poolreserve |
| Statischer Stack | Hauptkern 9.132 / 12.288 B · Kern 2 3.156 / 4.096 B · verschachtelte Interrupts 6.688 / 7.936 B |

59 Testläufe mit 2.228 Zustandsprüfungen, dazu die Bildvergleiche, 44 weitere Kartenprüfungen für SAVE, sechs Wechselprüfungen, 272 Prüfungen im Tutorial und 6.480 zufällige Tastenaktionen. Host und Installer wurden ohne angeschlossenen FM-1 geprüft. Das mit Chromium geladene Paket ist bytegleich mit der FWSC für Slots. Der Gerätebuild verwendet pi32v2 LLVM 23.1.7-3 und UPKR. Sieben Compilerwarnungen stehen im Buildprotokoll.

## Prüfung für Claude

1. **Schutz.** In SONG einen Entwurf ändern und EDIT, SEQ, ALGO und PRESETS probieren. Vorschlag und laufendes Hören kontrollieren. HOME verwirft, SEL übernimmt. Den gleichen Weg mit einem einzelnen Akkord und ARP testen. Bei leerem Verlauf dürfen HOME → REC und HOME → PLAY weder aufnehmen noch den Transport umschalten.
2. **Löschen.** HOME → W16 löscht wie in 0.14.0 direkt das angezeigte Ziel. Im STEP-Raster von T1 ist es nur die gewählte Trommel. Bei 25 belegten Automationsseiten muss Undo wiederherstellen, bei 26 oder zu wenig Platz für die Kopie muss MYCEL das Löschen des Patterns ablehnen. Es bleibt bei einem Undo-Schritt.
3. **SAVE.** Zweimal SAVE und HOME dürfen nicht schreiben. SAVE → SEL sichert den aktuellen Platz. Bei einem anderen belegten Platz muss vor dem Ersetzen eine Rückfrage kommen. Einen Fehler beim Wechsel auf einen anderen Speicherplatz simulieren, danach beide Projekte vergleichen. Die automatische Sicherung für diesen Test ausschalten.
4. **Anzeigen.** SEQ und GLO zweimal tippen, dann EDIT, SELECT und HOME ausprobieren. Die zweite Ebene trägt den Doppelpfeil und einen eigenen Namen. Bei 120 BPM zwei ruhige Takte warten. Am leeren Start HOME → B1–B8 erkennen, auf einem gefüllten Raster auch den roten Papierkorb. Beim Spielen ist die Klaviatur sofort zurück. Die Griffhilfe soll weder beim Aufnehmen noch über Ja/Nein erscheinen. Bei STEP + SELECT den unterstrichenen Step festhalten.
5. **Am Gerät.** Kaltstart mit Karte, Speichern und Wiederöffnen, Slot-Wechsel, Lesbarkeit in den drei Farbtönen, Animation bei laufendem Transport und gleichzeitiger Audioausgabe prüfen. Die Protokolle enthalten Host- und Dateiprüfungen sowie eine statische Stackanalyse. Sie ersetzen keinen Hardwaretest.

### Parallelstand

Claude hat nach dieser Basis [35017d6](https://github.com/HeiaH/HeiaH-Shroom/commit/35017d697678d7d28627590f94623f5c9eb2578c) mit einem neuen Auswahl-Papierkorb und [cb7cddb](https://github.com/HeiaH/HeiaH-Shroom/commit/cb7cddb88fcbc7d84135ad9da60b09a9a1385b5f) mit einer eigenen Hinweisrotation ergänzt. Beide sind separat geblieben. Vor einer Zusammenführung bitte Löschziel, Undo-Grenze und Gesten gemeinsam prüfen. Die Hinweise in 0.15.0 laufen im Projekttempo. SAVE öffnet die Plätze schon beim ersten Druck. Eine zweite Rotation und SAVE → SAVE wären damit widersprüchlich.

## Bilder aus dem Host

28 Ansichten mit 240 × 240 Pixeln pro Feld, direkt aus dem Firmware-Zeichencode. Die Bildreihen dienen zur Sichtprüfung.

![Faden vom Startbild bis zum Speichern](faden.png)

![Griffe im Leerlauf, Rückkehr der Tasten, Pfeilphasen und offene Vorschau](hinweise.png)

![Zwölf Stationen des eingebauten Tutorials](tutorial.png)

## Reproduktion

```sh
export FM1B_OPT_IR=1
./build.sh --mycel --card --host
exe=app/build/host/mycel-card_host
python3 tests/baukasten/run.py --card-image --host "$exe"
python3 tests/baukasten/held.py "$exe"
python3 tests/baukasten/card_save.py "$exe"
# Separater SHROOM-Kartenhost aus a93c300 mit ./build.sh --card --host
python3 tests/baukasten/card.py "$exe" "$CLASSIC_CARD_HOST"
# Release im sauberen Quellcommit mit der dokumentierten Toolchain
./build.sh --mycel --card --release 0.15.0
python3 tests/baukasten/stack.py app/build/mycel-card.elf
python3 tools/mycel_page.py app/build/mycel-card-0.15.0.fwsc build/installer
```

Der Tutoriallauf verwendet `MYCEL_TUTOR=1` und `tests/baukasten/tutor/walk.xy` mit einer frischen FAT32-Testkarte. Die erste Gegenprobe mit einem älteren lokalen SHROOM-Host fand dessen SHROOM-Projektordner nicht. Die sechs dokumentierten Wechselprüfungen liefen mit dem frisch gebauten klassischen Kartenhost aus `a93c300`.
