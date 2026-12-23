# MYCEL

MYCEL ist der Baukasten (Kern, HOME-Ebene, Harmony) als eigene Linie neben dem klassischen SHROOM. Der letzte Stand
unter altem Namen war „SHROOM 0.4.66“. HeiaH hat am 23.12.2026 entschieden: SHROOM bleibt erst einmal, wie es ist, der
Baukasten geht unter eigenem Namen weiter und wird später die Vorlage für SHROOM 0.5.

- Branch: `mycel`, abgezweigt von `shroom-next`. Das klassische SHROOM bleibt auf `shroom-next`.
- Version: `MYCEL_VERSION`. Register: [MYCEL-BUILDS.md](MYCEL-BUILDS.md).
- Bauen: `FM1B_OPT_IR=1 ./build.sh --mycel --card --release 0.1`, ohne `--card` für Standard. Simulator: `--host`
  statt `--release`. Ohne `--mycel` entsteht weiter das klassische SHROOM.
- Der Bau nutzt nur das offene LLVM. `JIELI_TOOLCHAIN` muss auf einen Ordner mit `pi32v2/bin/clang` zeigen, das
  Programm wird nie aufgerufen (Nachweis: 0.4.66 m-card aus `cc63afc` kam ohne JieLi-Werkzeuge bytegleich heraus).
- Bedienung und Prüfstand: [KONZEPT.md](ux/baukasten/KONZEPT.md) und
  [012-baukasten-firmware.md](auftraege/012-baukasten-firmware.md).

- Prüfen am echten FM-1 und Gegenlesen durch andere Modelle: [GERAETETEST.md](GERAETETEST.md).
- Vor dem nächsten Build `MYCEL_VERSION` erhöhen, `tools/shroom_version.py record` trägt ihn danach ins Register ein.
- Seite zum Flashen: `tools/mycel_page.py PAKET docs/mycel` macht aus dem m-card-Paket eine einzelne HTML-Datei mit allem
  darin. Sie bietet keinen Bootloader an. Veröffentlicht wird sie aus `docs/mycel` auf `shroom-next` unter
  `/install/mycel/`, weil GitHub Pages nur von dort kommt.

## Projekte auf der m-card

| | MYCEL | SHROOM ab 0.4.64 |
|---|---|---|
| Ordner | `/FM1/MYCEL` | `/FM1/SHROOM` |
| Projektkennung | `MYCL`, Format 200 | `SHRM`, Format 200 |
| Werksklänge | `/FM1/SHROOM/FACTORY`, solange MYCEL keine eigenen hat | `/FM1/SHROOM/FACTORY` |

Beim ersten Start kopiert MYCEL die SHROOM-Projekte einmal in seinen Ordner. Danach arbeiten beide getrennt, MYCEL
schreibt nie in `/FM1/SHROOM/PROJ`.

Die eigene Kennung ist nötig, weil eine Installation aus dem Browser das offene Projekt im internen Speicher lässt.
Ohne sie hätte die andere Firmware es für ihr eigenes gehalten und über ihr Projekt im selben Platz geschrieben (im
Simulator nachgestellt). Jetzt legt jede das fremde Projekt unter `FREMD` in ihrem Ordner ab. Installieren über Slots
löscht den internen Speicher, dort gab es das Problem nicht.

Folgen:

- MYCEL öffnet Projekte und Backups von SHROOM. Umgekehrt geht es nicht. SHROOM 0.5 muss `MYCL` lesen können.
- Ändert sich das Format, braucht es eine neue Nummer.
- MYCEL Standard (ohne Karte) teilt sich die drei internen Plätze weiter mit SHROOM Standard.

## Tests

```
./build.sh --mycel --host && ./build.sh --mycel --card --host
python3 tests/baukasten/run.py --host app/build/host/mycel_host            # und mycel-card_host
python3 tests/baukasten/held.py app/build/host/mycel_host
python3 tests/card/protect.py --baukasten app/build/host/mycel-card_host
python3 tests/baukasten/card.py app/build/host/mycel-card_host CLASSIC_064_CARD_HOST
python3 tests/baukasten/slots.py mycel-0.1.fwsc mycel-card-0.1.fwsc
python3 tests/geraet/test_lab.py app/build/host/mycel-card_host   # tools/fm1_lab.py, braucht numpy
node tests/baukasten/page.mjs docs/mycel/index.html docs/mycel/mycel-card-0.1.fwsc app/build/mycel-card-0.1-res.bin
```

## 0.1

- Name, Version, Kennung und Projektordner wie oben.
- Kein hängender Ton mehr am MIDI-Ausgang, wenn sich die Oktave oder der Akkord unter gehaltenen Tasten ändert (F4 aus 012).
- Ohne Karte meldet ein Projekt, das nur dort liegt, „CARD NEEDED“ statt „EMPTY SLOT“ (F5 aus 012).
- Noch auf keinem echten FM-1 getestet.

## Für 0.2 (im Branch, noch nicht gebaut)

- Ein gehaltenes Feld der Schlagzeugspur zeigt Anschlag, Chance und Tonhöhe des gewählten Klangs. In 0.1 wirkte K3 zwar,
  die Anzeige blieb aber auf 100, K1 konnte den falschen Wert zeigen, und über K4 stand nur „Tune“.
