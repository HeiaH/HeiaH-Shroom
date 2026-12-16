# SHROOM · Changelog

Fortlaufende Liste aller Änderungen an SHROOM Next (Branch `shroom-next`), neueste oben. Ausführliche Notizen pro
Version stehen weiterhin in `docs/SHROOM-0xx.md` und bleiben unverändert. Aufbau und Regeln:
[docs/DOCS-STRUCTURE.md](docs/DOCS-STRUCTURE.md).

Jeder Eintrag nennt, soweit bekannt: Commit, Build-ID, Paketkennung, Hardwarestatus pro Variante und den Speicher
(App-Flash frei / SRAM frei) vor und nach der Änderung. „–“ heißt: nicht belegt.

## [Unveröffentlicht] · Kandidat 0.4.8

Keine Änderung am Firmware-Verhalten seit 0.4.7b.

### Tests und Werkzeuge
- Jeder PR gegen `shroom-next` baut Standard und m-card als Release-Build und führt Host- und Kartentests aus (`.github/workflows/pr.yml`, #11).
- Regressionstest für das Grundlicht in LIVE PADS/KEYS (`tests/scenarios/shroom_keyglow.xy`, #10).
- `modview`-Test an die adaptive ADSR-Kurve aus 0.4.6 angepasst (#9).

### Doku
- Hardware-Testprotokoll als Vorlage (`docs/HARDWARE-TEST.md`, #13).
- `docs/SHROOM-NEXT-UX.md` verweist auf 0.4.7b (#10).
- Changelog und Doku-Struktur (#14).
- Entwurf des SHROOM-Handbuchs (`docs/SHROOM-HANDBUCH.md`).

## 0.4.7b · Testbuild 1EB4B116 · 2026-12

- **Commit:** 3c19454 (Workshop-Stand 40398fa) · **Kennung:** FM-1_10000407 (gleich wie 0.4.7)
- **Hardware:** Standard läuft (HeiaH) · m-card nicht bestätigt
- **Speicher Standard:** 595.112 B App, 2.836 B Flash frei, 3.576 B SRAM frei (davon 1.520 B Reserve)
- Buildflags, Schriftzeichner und Performance-Verarbeitung wieder wie 0.4.4. Mittlere Schrift wird aus L bzw. B skaliert. Bedienabläufe aus 0.4.5/0.4.6 bleiben.
- Workshop „Erste Nacht“ für 0.4.7b aktualisiert.
- Notizen: [docs/SHROOM-047b.md](docs/SHROOM-047b.md)

## 0.4.7 · Testbuild 988B9FA3 · 2026-12

- **Commit:** 5ced83c · **Kennung:** FM-1_10000407 · **Hardware:** –
- Zeichenbreiten als direkt indizierte Tabelle statt gepackter Bitfelder (Reaktion auf die Startabstürze von 0.4.6).
- Notizen: [docs/SHROOM-047.md](docs/SHROOM-047.md)

## 0.4.6 · Build 40BB184E

- **Commit:** 4ca463c · **Hardware:** Standard ❌ Start endet mit `resources stopped`, vier Crash-Einträge in `loom_adv`/`bot_line`
- Akkord-Latch (K4), betonte Eins, musikalisches Drum-Raster, adaptive ADSR-Kurve, zentrale Rückfragen. HOME trennt Track, Pattern, Mute und Ziel-Scene; GLO-Mix-Navigation über KALG/KPRE/KSEL.
- m-card: zweiter Sample-Startcache mit fünf statt sechs Sektoren.
- Notizen: [docs/SHROOM-046.md](docs/SHROOM-046.md)

## 0.4.5

- **Commit:** e92c6fb · **Hardware:** –
- Platz gespart: gepackte Zeichenmaße, zusätzliche Outliner-/Tail-Merge-Optionen, mehr Dateien auf Größe optimiert; Live-Offsets pro Ziel.
- Notizen: [docs/SHROOM-045.md](docs/SHROOM-045.md)

## 0.4.4

- **Commit:** 1bab71a · **Hardware:** Standard läuft (Referenz für 0.4.7b)
- Throw-Tasten anlernen, Matrix-only-Gesten, Routen für Hüllkurven, LFO und Insert-Mix.
- Notizen: [docs/SHROOM-044.md](docs/SHROOM-044.md)

## 0.4.3

- **Commit:** f7d467a
- Performance-Routen werden gespeichert (optionaler MX01-Anhang; ältere Projekte erhalten Standardrouten), Spursteuerung, WEAVE-Gates.
- Notizen: [docs/SHROOM-043.md](docs/SHROOM-043.md)

## 0.4.2

- **Commit:** bb0a26c
- Conductor-Anzeige, Live-Lichter, SEQ-Hilfe beim Halten, SEQ-Puls im Tempo auch in Pause.
- Notizen: [docs/SHROOM-042.md](docs/SHROOM-042.md), [docs/SHROOM-LIVE-042.md](docs/SHROOM-LIVE-042.md)

## 0.4.1 · Build 5737DC3C

- **Commit:** f477226
- Drum Grid und Piano Roll aus 9328e39 (Lucien Kreiser) zurückgeholt, mit Ansichtstests.
- Notizen: [docs/SHROOM-041.md](docs/SHROOM-041.md)

## 0.4

- **Commit:** e951ddc
- Startbild und Animation, Themes, Performance-Routing mit vier Makros, Ziel-Scene und DROP im Takt.
- Notizen: [docs/SHROOM-04.md](docs/SHROOM-04.md), [docs/SHROOM-04-LIVE.md](docs/SHROOM-04-LIVE.md)

## 0.3

- **Commit:** 309506c
- LOOM-8 v0.36 als Grundlage. Live-Eingabe per SEQ-Doppeltipp, Mixer-Kurzwege, getrennte Installer für Standard und m-card.
- Notizen: [docs/SHROOM-03.md](docs/SHROOM-03.md)

## 0.1 und 0.2 (Vorschau)

- Latched SEQ-Live-Eingabe als Prototyp, CI für Firmware und Emulator, Bedienfeld-Übersicht.
- Notizen: [docs/SHROOM-NEXT-UX.md](docs/SHROOM-NEXT-UX.md), [docs/SHROOM-PANEL.md](docs/SHROOM-PANEL.md)
