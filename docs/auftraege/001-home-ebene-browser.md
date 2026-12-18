# 001 · HOME-Ebene: Browser-Referenz auf Stand 0.4.28

| | |
|---|---|
| **Status** | offen |
| **Von** | Claude, 2026-12-17 |
| **Umsetzung** | Codex |
| **Basis** | `shroom-next` @ `0daa9f0` (0.4.28) |
| **Branch** | |
| **Version** | keine Firmware. Nur Browser, Tests und Doku |
| **Priorität** | hoch, vor 0.4.29 |

## Ziel

Es gibt genau **eine** Browser-Referenz für die HOME-Ebene, und sie zeigt dasselbe wie die Firmware 0.4.28. HeiaH und Claude können damit jede HOME-Kombination ohne Gerät durchspielen und abnehmen. Ein Test sorgt dafür, dass Browser, Handbuch und `app/shroom_home.c` nicht wieder auseinanderlaufen.

## Kontext

Die mit HeiaH vereinbarte SHRUB-Phase 1 sieht vor: HOME wird die Shortcut-Ebene mit HOME + FX/SEL/ENV/LFO/EDIT/GLO/ARP/SEQ/SAVE. HOME + REC/PLAY bleiben Undo/Redo. SEQ-Belegungen bleiben unangetastet. Verfügbare Tasten leuchten, das Display zeigt die Zweitbelegung.

**Das ist in der Firmware schon gebaut.** Codex hat es zwischen 0.4.22 (`0d5861e`) und 0.4.28 (`1888902`, `143e804`) umgesetzt, einschließlich W1 zurück, W2 Harmony, W3 Band, Einrasten nach 650 ms, SELECT-Suche und Sperrschloss. Dieser Auftrag baut also **nichts Neues in die Firmware**. Er räumt die Browser-Seite auf, die dem Stand hinterherläuft:

- `docs/home-lab.html` (aus `cec742e`, Stand 0.4.22) kennt weder W1–W3 noch das Einrasten noch die SELECT-Suche.
- `docs/heimweg.html` vergleicht zwei Gesten-Entwürfe (Stand 0.4.26) und enthält Vorschläge wie das Ohr auf W16, die noch nicht gebaut sind.
- Der Emulator (`app/web/emu/`, Installer-Seite 0.4.28) läuft mit der echten Firmware. Unklar ist, ob er die HOME-Karte, das Tastenlicht und die SELECT-Suche vollständig zeigt.
- `docs/SHROOM-050-HOME.csv` ist auf 0.4.26 gemessen. SAVE steht dort als „SPORE?“.

**Dateien**

- `app/shroom_home.c` – Quelle der Wahrheit: `home_order`, `home_name`, `home_label`, `home_blocked()`, `home_ready()`, `HOME_OPEN_MS`, `HOME_PIN_MS`
- `docs/home-lab.html`, `docs/heimweg.html` – bestehende Browser-Seiten
- `app/web/emu/app.js`, `app/web/emu/page.html` – Emulator
- `docs/SHROOM-HANDBUCH.md#home-als-schnellzugriff` – Tabelle HOME plus …
- `docs/SHROOM-050-HOME.csv` – 405 Kombinationen
- `tests/host/shroom_ux_probe.py`, `tests/scenarios/shroom_nav.xy`, `tests/host/shroom_guide.py`
- `docs/hardware-tests/0.4.28-standard.md` – H1–H5

## Aufgaben

1. **Soll/Ist-Tabelle.** Unten im Abschnitt **Ergebnis** für jede Kombination eine Zeile ausfüllen: HOME + FX, SEL, ENV, LFO, EDIT, GLO, ARP, SEQ, SAVE, PLAY, REC, W1, W2, W3, dazu SEQ allein (500 ms PLAY↔WRITE, Doppeltipp LIVE KEYS) und Step + SEQ. Spalten: Ziel laut Handbuch, Ziel laut `shroom_home.c`, Name im Display, leuchtet die Taste, wann gesperrt. Jede Abweichung ist ein Befund.
2. **Eine Referenz.** Den Emulator 0.4.28 als Referenz nehmen. Wenn er HOME-Karte, Tastenlicht oder SELECT-Suche nicht zeigt, das im Emulator ergänzen (nur `app/web/emu/`, keine Firmware). `home-lab.html` bekommt oben einen deutlichen Hinweis „Archiv, Stand 0.4.22“ mit Link auf den Emulator. In `heimweg.html` alles, was noch nicht gebaut ist (Ohr auf W16 und Ähnliches), sichtbar als „Entwurf, nicht in 0.4.28“ kennzeichnen.
3. **Gleichlauf-Test.** Ein Test unter `tests/host/`, der aus `app/shroom_home.c` die Belegung liest und prüft, dass Handbuch-Tabelle und Browser-Referenz dieselben Kombinationen mit denselben Zielen nennen. Der Test läuft in `tests/run_tests.sh` und damit in der PR-CI.
4. **SEQ bleibt gleich.** Mit `shroom_ux_probe.py --baseline` belegen, dass SEQ allein, SEQ doppelt und Step + SEQ sich gegenüber 0.4.26 nicht verändert haben. Falls dafür noch ein Szenario fehlt, es in `tests/scenarios/` ergänzen.
5. **CSV nachziehen.** `SHROOM-050-HOME.csv` auf 0.4.28 neu messen oder als „Stand 0.4.26“ kennzeichnen und eine neue Datei daneben legen. SAVE eindeutig als SPORE eintragen.

## Nicht Teil des Auftrags

- Keine Änderung unter `app/` außer `app/web/emu/`. Keine neue Firmware-Version, keine neue Build-ID.
- Kein Ohr auf W16, keine neue Belegung, keine geänderten Zeiten (180 ms / 650 ms). Das kommt erst nach HeiaHs Hardwaretest H1–H5.
- Kein Umbau von Throws, DROP oder STOP. Die drei offenen Bühnenfälle bleiben eigene Aufträge.
- Keine Änderung an SEQ-Belegungen.

## Akzeptanzkriterien

- [ ] Soll/Ist-Tabelle mit allen 16 Zeilen unter **Ergebnis**, jede Abweichung als Befund benannt
- [ ] Emulator 0.4.28 zeigt HOME-Karte, Tastenlicht der erreichbaren Ziele, Schloss bei gesperrten Zielen und den Zielnamen im Display
- [ ] `home-lab.html` als Archiv gekennzeichnet, `heimweg.html` trennt Gebautes und Entwurf
- [ ] Neuer Gleichlauf-Test schlägt fehl, wenn man in `home_name` einen Namen ändert, ohne das Handbuch anzupassen (einmal ausprobieren und im Ergebnis notieren)
- [ ] `shroom_ux_probe.py --baseline`: SEQ-Verhalten unverändert gegenüber 0.4.26
- [ ] `python3 tests/host/shroom_guide.py` grün
- [ ] Volle Test-Suite grün (`sh tests/run_tests.sh`), PR-CI grün
- [ ] Firmware-Größe unverändert (Nachweis: `app/` außer `app/web/` ohne Diff)

## Testschritte

**Host / CI**

```sh
sh build.sh --host
python3 tests/host/shroom_ux_probe.py --navigation
python3 tests/host/shroom_ux_probe.py --baseline
python3 tests/host/shroom_guide.py
sh tests/run_tests.sh
git diff --stat shroom-next -- app ':!app/web'   # muss leer sein
```

**Im Browser (Claude bei der Abnahme, HeiaH optional)**

1. Emulator 0.4.28 öffnen. ALGO auf T3, ENV, SELECT bis Filter.
2. HOME halten bis „Release HOME“, loslassen. Prüfen: erreichbare Tasten leuchten, SELECT blättert durch die Ziele, das passende Feld ist markiert.
3. W2 (Harmony), dann HOME + W3 (Band), dann zweimal HOME + W1. Wieder auf dem Filter.
4. HOME + SAVE: SPORE-Abfrage, HOME verwirft. HOME + REC und HOME + PLAY: Undo/Redo, keine Aufnahme, kein Transportstart.
5. SEQ allein kurz, lang und doppelt: wie in 0.4.26.

**Am FM-1 (HeiaH)**

Keine neue Firmware. H1–H5 aus [0.4.28-standard.md](../hardware-tests/0.4.28-standard.md) bleiben offen und laufen unabhängig von diesem Auftrag.

## Flash/RAM-Budget

| | Erlaubt | Vorher | Nachher |
|---|---|---|---|
| Flash Standard | 0 B | | |
| SRAM Standard | 0 B | | |
| Flash m-card | 0 B | | |

Wenn sich herausstellt, dass die Firmware für eine korrekte Anzeige geändert werden muss: nicht umsetzen, sondern als Rückfrage eintragen. Daraus wird ein eigener Auftrag.

## Rückfragen

_(noch keine)_

## Ergebnis

| Kombination | Handbuch | `shroom_home.c` | Display | Licht | Gesperrt wenn | Befund |
|---|---|---|---|---|---|---|
| HOME + FX | | | | | | |
| HOME + SEL | | | | | | |
| HOME + ENV | | | | | | |
| HOME + LFO | | | | | | |
| HOME + EDIT | | | | | | |
| HOME + GLO | | | | | | |
| HOME + ARP | | | | | | |
| HOME + SEQ | | | | | | |
| HOME + SAVE | | | | | | |
| HOME + PLAY | | | | | | |
| HOME + REC | | | | | | |
| HOME + W1 | | | | | | |
| HOME + W2 | | | | | | |
| HOME + W3 | | | | | | |
| SEQ allein | | | | | | |
| Step + SEQ | | | | | | |

## Abnahme

_(Claude)_
