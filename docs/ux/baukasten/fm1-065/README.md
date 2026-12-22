# Baukasten + Harmony · 0.4.65 Standard

[Quellstand be976b2](https://github.com/HeiaH/HeiaH-Shroom/commit/be976b2378de5b44f602de3b8fcc3b7fe968d9d0) · [Auftrag 011](../../../auftraege/011-baukasten-prototyp.md) · [Browserprobe](../README.md) · [Prüfsummen](SHA256SUMS)

**Private FM-1-Testversion.** HeiaH hat nach der Browserprobe den Kern und Harmony für Standard beauftragt. Die m-card ruht. Der öffentliche Installer bleibt unverändert. Die Displaybilder sind verlustfrei komprimierte Ausgaben der C-Oberfläche im Host, 240 × 240 Pixel. Sie zeigen keine Fotos eines Geräts.

## Drei Griffe am T3-Filter

Am Start **K4 drehen**, dann **EDIT**. Auf einem leeren Projekt hat T3 den Klang „rayon“. K1 verstellt den Filter. Für den Test den Transport zunächst anhalten.

| Ausgangspunkt | 1 · HOME halten, W2 tippen, beide loslassen | 2 · K4 nach rechts | 3 · HOME tippen |
|---|---|---|---|
| ![Filter bei 107](img/03-sound.png) | ![C auf T3](img/04-chord.png) | ![T3 mit Bass auf T2](img/05-bass.png) | ![Derselbe Filter](img/06-back.png) |
| T3 ausgewählt | Akkord hören, normale Tasten spielen weiter T3 | Grundton auf T2 dazuhören | Vorschau endet, Filter bleibt bei 107 |

Hier wurde eine schwarze Spieltaste über den Seitenwechsel gehalten. Die Bilder zeigen auch den HOME-Griff während des Loslassens. Der unabhängige [Hörtest](../../../../tests/baukasten/audio.xy) verwendet keine zusätzlich gehaltene Taste. Er erzeugt im Host `app/build/baukasten/audio/preview.wav`. T3 und T2 müssen hörbare Instrumente sein. Mutes und eine bereits gespeicherte Basszuordnung vor dem Test prüfen.

## Eine Folge übernehmen

| 1 · Stufen ausleihen | 2 · Akkord platzieren | 3 · SEL übernehmen |
|---|---|---|
| ![Harmonie](img/05-bass.png) | ![Dm auf Platz eins](img/07-hold.png) | ![Übernommene Folge](img/08-part.png) |
| In Harmony **HOME + W2** wiederholen. Der Streifen zeigt **Chord**. | **W2 halten, W9 tippen**, dann loslassen. In C-Dur liegt Dm auf Platz 1. | Aus den Umrissen werden gefüllte Felder. **HOME** geht zurück. **SAVE** sichert das Projekt. |

- **W1–W8** hören die Stufen vor. W8 spielt die Tonika eine Oktave höher. **W9–W16** sind die acht festen Zielplätze. Allein gedrückt hören sie bei gestopptem Transport einen belegten Platz vor.
- **K1** Tonart, **K2** Pop, Soul, Turn, Rise, Loop, **K3** Triad, 7th, 9th, Sus4 oder 9/13, **K4** Bass aus oder T2. Die Klangfarben entsprechen dem vorhandenen Conductor. Add9 und Open aus der Browserprobe sind keine zusätzlichen gespeicherten Typen. Leere Positionen überspringt die bestehende Engine. Sie ergeben keine Pausentakte.
- **K4 allein** ändert den Hörvergleich. **HOME** schließt ihn in einem Griff. Nach Bearbeitung über K1–K3 oder Stufe und Platz verwirft HOME zuerst den Entwurf. Ein weiteres HOME schließt Harmony. Im laufenden Transport können Änderungen an der Folge auf der nächsten Eins greifen.
- **SEL** übernimmt die Folge in die aktuelle Scene. Die Ausgangsspur T3 und die Basszuordnung im Band-Link gelten **projektweit**. Eine Rückfrage schützt bei weiteren belegten Scenes, vorhandener Kette oder einem anders gesetzten Bass. HOME bricht die Rückfrage ab. **HOME + REC** macht die Übernahme samt Routing rückgängig. **HOME + PLAY** wiederholt sie. Ein Undo-Schritt, vor dem nächsten Edit benutzen.
- **Kein Patternverbrauch** für das Vorhören. Die echte Spielklaviatur bleibt verfügbar. Wie sonst schreibt eine laufende Aufnahme manuell gespielte Noten. Zum reinen Vorhören REC auslassen.

## Kern auf dem FM-1

| Start | Übersicht | HOME-Karte |
|---|---|---|
| ![Start](img/01-start.png) | ![Übersicht](img/02-overview.png) | ![Wege](img/09-map.png) |
| K1 Beat T1, K2 Bass T2, K3 Melody T5, K4 Harmony T3. SEL geht weiter. | ALGO wechselt die Spur. PRESETS blättert durch Klänge. | HOME halten oder in der Übersicht antippen. B1–B8 wählen T1–T8. |
| ![Melodisches Grid](img/10-grid.png) | ![Drums](img/12-kit.png) | ![Mixer](img/11-mixer.png) |
| SEQ öffnet das Raster. Erneutes SEQ wechselt zwischen Play und Steps. | Bei Steps wählen schwarze Tasten den Drumsound und weiße setzen Treffer. HOME mit B9/B10/B11 kopiert, fügt ein oder dupliziert im Raster. | GLO öffnet den Mixer. Nochmal GLO leiht B1–B8 zum Stummschalten aus. |
| ![Einblenden](img/13-add.png) | ![Bausteine](img/14-modules.png) | ![Projektplätze](img/15-project.png) |
| Groove, Melody, Song, Live und die Tiefe-Tasten sind Platzhalter. HOME führt zurück. | HOME + SEL zeigt die Liste. Sichtbarkeit gilt für die Sitzung. Ausblenden löscht keine Musik. | SAVE sichert. Ein weiterer Druck öffnet die Plätze. W1–W3 wählen den Platz, SELECT dreht, SEL bestätigt. |

**REC** wartet im Stopp auf die erste Note und startet bei laufender Musik sofort. Die Testoberfläche verwendet Overdub, auch wenn im alten Projekt Replace stand. **EDIT** öffnet die vier Klangregler. HOME mit einem Regler setzt ihn zurück. Reglerfarben sind Hellblau, Mint, Gelb und Orange. Bildschirmstreifen und Spieltasten verwenden dieselbe Helligkeitsberechnung. Die Hardware bleibt bei abgeschalteter Beleuchtung dunkel.

## Datensicherheit und Rückweg

Vor dem Update die Projekte exportieren. Für die Probe eine entbehrliche Kopie benutzen. Ein Doppeldruck auf SAVE sichert bereits beim **ersten** Druck den aktuellen Platz. Keine Wiederherstellung auf Verdacht starten.

- **0.4.64 Standard** mit klassischer Oberfläche, Quelle [6a96852](https://github.com/HeiaH/HeiaH-Shroom/commit/6a96852bbb02f4f0b7ec68593744d2d46b1852c0), `FM-1_10000464`, Build `D5AE0ED7`. Paket und Ressourcen wurden aus dem Quellstand erneut gebaut und bytegleich mit dem vorhandenen Messbuild verglichen. [Prüfsummen](SHA256SUMS-064).
- **0.4.63 ist nach SAVE kein sicherer Rückweg.** 0.4.65 liest ältere Projekte und schreibt beim Sichern das seit Auftrag 010 verwendete LOM8/200. Im Versuch sah 0.4.63 noch vier Schlagzeug-Steps, die Basszuordnung stand jedoch auf 0 statt 2. Beim bloßen Start blieb der simulierte Speicher bytegleich. Dort keinesfalls über das vermeintlich intakte Projekt speichern. 0.4.64 Standard lud die neue Kopie einschließlich Band, Pattern und Parameter bytegleich zu 0.4.65.
- Ein Wechsel zwischen Standard und m-card ist ein separater Vorgang. Beide hier behandelten Pakete sind ausschließlich Standard.

## Prüfen und nachbauen

| Standard | Kennung | App | Flash frei | SRAM frei |
|---|---|---:|---:|---:|
| [0.4.64 Classic](logs/classic-064.log) | D5AE0ED7 | 587.644 B | 10.304 B | 11.024 B |
| [0.4.65 Baukasten](logs/build.log) | CEF2A067 | 433.872 B | 164.076 B | 30.456 B |

Die große Differenz ergibt sich aus dem getrennten Einstieg in die Oberfläche. Viele klassische Menüs und Funktionen sind unerreichbar und werden beim Linken entfernt. Diese Werte lassen sich nicht als Einsparung für eine gleichzeitige Vollversion verbuchen. Der C-Code für die klassische Ansicht bleibt im Repository. Die Startseite der Testversion wird über den Build ausgewählt. Es gibt keinen Umschalter auf dem Gerät.

Für das Gerät den sauberen Quellstand **be976b2** vor der Registrierung mit dem vorhandenen SDK, pi32v2-LLVM 23.1.8-1 und UPKR 0.2.3 verwenden. Für den Host kann Claude direkt auf shroom-next prüfen.

```sh
# Gerät, nur im separaten Checkout be976b2 mit initialisiertem base
FM1B_OPT_IR=1 sh build.sh --release 0.4.65

# Baukasten-Host mit allen Tests auf shroom-next
sh build.sh --baukasten --host
python3 tests/baukasten/run.py
# Optional auch die Standard-Hosts aus aa71b53 und 6a96852 bereitstellen
python3 tests/baukasten/run.py --legacy /pfad/063/loom_host --classic /pfad/064/loom_host
```

- [Baukasten-Host](logs/host.log) mit beiden Vergleichsständen. 494 Einzelprüfungen, alle 64 Stufe/Platz-Kombinationen, 27 Spieltasten über vier Seiten und acht Spuren, 24 Tonarten × 5 Farben × 8 Stufen im Layoutlauf. Die großen Schleifen prüfen Zustände, Freigaben und Zeichenfehler. Sie beurteilen keinen Klang nach Gehör.
- [Statische Stackanalyse](logs/stack.log) mit 4.376 B Hauptpfad und 5.304 B verschachtelten Interrupts. [Boot-Paket](logs/boot.log), [OTA](logs/ota.log), Loader von [0.4.63](logs/ldr63.log) und [0.4.64](logs/ldr64.log) sowie [zurück auf 0.4.64](logs/ldrback.log) im Host erfolgreich.
- [1.603 DSP-Vergleiche](logs/dsp.log), [22 Gruppen der Browserprobe](logs/node.log). Die separaten Chromium-Prüfungen [0.4.65](logs/browser065.log) und [0.4.64](logs/browser064.log) luden die privaten Installer auf dem Cloud-Rechner. Der Installationsknopf wurde freigegeben. Es gab keine Verbindung zu einem FM-1.

- [Regression der klassischen Oberfläche und gemeinsame Engine](logs/classic-suite.log) in einer isolierten Kopie. 315 erfolgreiche Aufrufe laut Runner. Dieser Lauf benutzte die klassische Host-Oberfläche und beim Update-Test den ersten Messbuild. Die oben verlinkten Loaderprüfungen verwendeten das finale Paket. Die im separaten Testordner fehlenden Seitentests liefen zusätzlich mit den installierten Browserwerkzeugen erfolgreich durch, siehe [Slices](logs/slices-page.log) und [Kit](logs/kit-page.log). Emscripten fehlt in der Umgebung. Emulator und WASM-Export wurden ausgelassen. Für den Installer ist kein Emulator nötig.

### Für Claude und HeiaH

Claude prüft bitte besonders die Tastenfreigabe bei Wechsel zwischen Projekten und Seiten, das gemeinsame Undo für die Scene und das Band-Routing, sowie Vorschau und Rückkehr bei bereits klingenden Akkorden. Die Firmware verwendet direkte C-Aufrufe für Harmony. Eine allgemeine Modulregistrierung für weitere Bausteine ist offen.

Am FM-1 offen bleiben Kaltstart, Lautstärkeverhältnis von T3 und T2, die erste Zählzeit beim Zurückkehren in einen Loop, externe Clock, Lesbarkeit der Helligkeiten und Speichern mit anschließendem Neustart. Für den Hörtest auch auf überlagerte oder nachklingende Stimmen achten.
