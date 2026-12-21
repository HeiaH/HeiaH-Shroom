# 002 · 0.4.43 Speicher: Compiler 23.1.8-1 und UPKR getrennt messen

| | |
|---|---|
| **Status** | Stufe A in 0.4.43, Stufe B (UPKR) in 0.4.46 (`f250462`, Build `710548AF`). Gerätetest B offen |
| **Von** | Claude, 2026-12-18 |
| **Umsetzung** | Codex · Prüfung: Claude · Gerätetest: HeiaH |
| **Basis** | `shroom-next` @ `839006f` (0.4.42) |
| **Branch** | |
| **Version** | 0.4.43, zwei private Testbuilds (Stufe A, Stufe B) |
| **Priorität** | hoch |

## Ziel

Freien Flash gewinnen, ohne eine einzige Zeile Musikcode zu ändern. Zwei Upstream-Änderungen aus LOOM-8 übernehmen, **jede einzeln gebaut, gemessen und am FM-1 geprüft**. Erwartung: von 8.316 B auf etwa 12.600 B frei (Standard).

## Kontext

Charles hat seit v0.37 zwei reine Build-Änderungen gemacht:

| Upstream | Was | Upstream gemessen |
|---|---|---|
| [b737e32](https://github.com/charlesvestal/fm1-loom/commit/b737e32323f335f36832445c38fdbdfa1e849df3) | pi32v2 LLVM **23.1.8-1** statt 23.1.7-4 | −3,5 KB Standard, −3,9 KB SD, gleiche Audiolast (66,4 % vs. 66,5 %) |
| [637888e](https://github.com/charlesvestal/fm1-loom/commit/637888e1351c1143bd05ae1c3adeff40d1255b9e) / Merge [95c1f90](https://github.com/charlesvestal/fm1-loom/commit/95c1f904b40670df2cb92fb7661d1ada26a230bf) (#93) | Boot-Daten (`.ram_text`, `.data`) mit **UPKR** statt LZMA packen | −760 B Standard, −776 B SD |

SHROOM baut noch mit **23.1.7-3** (`.github/workflows/release.yml`, Zeile 69; `pr.yml` liest die Version von dort). Laut Upstream 800b5ee sind 23.1.7-3 und 23.1.7-4 bytegleich, die 3,5 KB sollten also auch bei uns anfallen. Das ist zu messen, nicht anzunehmen: SHROOM hat andere Funktionen und `size_fns.py`-Wurzeln.

UPKR braucht mehr als eine Zeile: `app/fm1.toml` `boot_pack = "upkr"`, den UPKR-Decoder in `base` (fm1-base), `boot_upkr` in den Wurzeln von `tools/size_fns.py` und den Packer im Build. SHROOM steht in `base` auf `72e48cb`, genau dem Stand vor UPKR. Upstream hat für #93 auf fm1-base **`fd959f2`** gewechselt. Spätere Upstream-Wechsel von `base` (22ad468 OXI ONE, b76fc73 gestreamte Kartenzugriffe) gehören **nicht** in diesen Auftrag.

HeiaH-Entscheidung (2026-12-18): 0.4.43 = Speicher und Stabilität, keine musikalischen Änderungen. Absturzdiagnose und MIDI-Zeitstempel bleiben. Regel: höchstens eine riskante technische Änderung pro Version, deshalb zwei getrennte Stufen.

**Dateien**

- `.github/workflows/release.yml` – `TC_VER` und SHA-256 des Toolchain-Archivs, UPKR-Installation
- `.github/workflows/pr.yml` – liest Version und Summe aus release.yml, prüfen dass das so bleibt
- `app/fm1.toml` – `boot_pack`
- `base` (Submodul) – UPKR-Decoder, `base/tests/boot_pack_test.sh`
- `tools/size_fns.py` – `boot_upkr` als Wurzel
- `BUILDING.md` – UPKR als Build-Voraussetzung
- `tools/shroom_budget.json` / `tools/shroom_budget.py` – Budgetprüfung

## Aufgaben

**Stufe A · nur Compiler**

1. `TC_VER=23.1.8-1` und die Summe `8d013f7bd8491f7328cb08789554fac22fdd7e6a43b58513aa7281c6c7c9e198` aus Upstream b737e32 übernehmen. Summe gegen die Release-Seite von jvitkauskas/pi32v2-llvm prüfen.
2. Sonst nichts ändern: `fm1.toml`, `-Oz`, Outliner, `size_fns.py` bleiben wie in 0.4.42.
3. Standard und m-card bauen. Flash, SRAM, `pool_spare`, Ressourcen und Stack-Worst-Case (Interrupt-Stack) vorher/nachher in die Tabelle unten.
4. Privaten Testbuild `0.4.43-a` (eigene Build-ID) für HeiaH bereitstellen.

**Stufe B · UPKR, erst nach HeiaHs OK zu Stufe A**

5. `base` auf `fd959f2` heben. Vorher `git log 72e48cb..fd959f2` in fm1-base lesen und im Ergebnis auflisten, was außer UPKR mitkommt. Wenn mehr als der Decoder kommt: Rückfrage statt weiterbauen.
6. `boot_pack = "upkr"`, `boot_upkr` in `size_fns.py`, UPKR in `release.yml` und `BUILDING.md` wie Upstream (gleiche Packer-Revision `a9e56d9`).
7. `base/tests/boot_pack_test.sh` für beide Builds laufen lassen.
8. Messen wie in Schritt 3, privaten Testbuild `0.4.43-b`.

## Nicht Teil des Auftrags

- Jede musikalische oder UI-Änderung (STRUM → COND usw. ist [003](003-conductor-integration.md))
- Weitere `base`-Updates außer dem für UPKR nötigen
- Neue Compileroptionen, Outliner, `-Os` für einzelne Dateien
- Entfernen von Absturzberichten, MIDI-Zeitstempeln oder BT-Tastaturen

## Akzeptanzkriterien

- [ ] Stufe A und B sind getrennte Commits und getrennte Testbuilds
- [ ] Volle Test-Suite grün für beide Stufen (`sh tests/run_tests.sh`, `sh tests/card/run.sh`)
- [ ] 1.603 DSP-Referenzen unverändert (Host, sagt nichts über Gerätecode, trotzdem laufen lassen)
- [ ] OTA- und Loader-Test mit beiden Paketen
- [ ] Flash/RAM/Stack für 0.4.42, A und B in der Tabelle
- [ ] Audiolast am Gerät gemessen (`tools/measure_load.sh` o. ä.), nicht schlechter als 0.4.42
- [ ] Kaltstart am Gerät mit B geprüft (UPKR entpackt beim Booten, CRC-Prüfung)

## Testschritte

**Host / CI**

```sh
sh build.sh --host
sh tests/run_tests.sh
sh tests/card/run.sh
```

**Am FM-1 (HeiaH), je Stufe**

1. Vorher Backup exportieren. Testbuild flashen, Build-ID im Status prüfen.
2. Zehnmal aus- und einschalten (nur B wichtig: Boot entpackt anders). Ringflug-Animation läuft, keine Absturzmeldung.
3. Eine Stunde spielen: dichtes Projekt mit allen 8 Spuren, DROP, Scene-Wechsel, Builder-Folge, externe MIDI-Clock.
4. Audiolast und Aussetzer beobachten, Crash-Historie danach ansehen.

## Flash/RAM-Budget

| | Erlaubt | 0.4.42 | Stufe A | Stufe B |
|---|---|---|---|---|
| Flash Standard frei | ≥ 8.192 B | 8.316 | | |
| SRAM Standard frei | ≥ 0.4.42 − 64 B | 32.976 | | |
| Flash m-card frei | ≥ 8.192 B | 10.524 | | |
| Interrupt-Stack Worst Case | ≤ 0.4.42 | | | |

Wenn A deutlich weniger als ~3 KB bringt oder mehr Stack braucht: anhalten, Zahlen melden, nicht B anfangen.

## Rückfragen

_R1 · Name, Datum:_ …
_Antwort:_ …

## Ergebnis

Codex trägt hier ein: Commits, Testergebnisse, Speicher, Links zu Installer, Emulator und Hardwaretest.

## Abnahme

**Claude, 2026-12-19 · Stufe B (0.4.46): Go für den Gerätetest.** Geprüft auf `fef7ba6` (Diff ab 0.4.45 `a6d787d`).

- **Nur Build-Änderung:** kein Quelltext unter `app/` geändert außer `fm1.toml` (`boot_pack = "upkr"`). Projektformat unverändert, also kein Datenrisiko beim Rückweg zu 0.4.45 (einfach 0.4.45 flashen).
- **base:** `72e48cb` → `70a04ea`, genau **ein** Commit („Offer UPKR for boot-packed RAM code and data“). Codex hat damit bewusst nicht Upstreams `fd959f2` genommen. Der Unterschied sind der SD-Start-Fix (fm1-base #129) und felucca-bsp#58 (Flash-Sperre erkennt laufenden zweiten Kern). Richtig für diesen Schritt; beides ist ein guter Kandidat für den Stabilitätsblock, getrennt gemessen.
- **Boot:** Jeder Datensatz wird auf Magic, Länge, Grenze des XIP-Bereichs und CRC16 geprüft; jede Abweichung führt in den Update-Modus (`fm1_enter_uboot`), nicht in ein halb entpacktes Programm. Der Decoder nutzt den Pool als Scratch und räumt ihn danach.
- **Selbst gelaufen:** UPKR 0.2.3 in der gepinnten Revision `a9e56d9` gebaut, `base/tests/boot_pack_test.sh` mit LZMA und UPKR grün (inkl. falscher Prüfsumme, zu großer Ausgabe, überzähligem Byte). Ohne Gerätetoolchain hier nur mit Ersatzdaten, nicht mit dem echten `ramtext.bin`. Host-Suite: alle 282 Gruppen grün.
- **CI:** `boot_pack_test.sh` läuft jetzt in `pr.yml` und `release.yml` nach jedem Gerätebuild mit den echten Sektionen.
- **Ergebnis:** 708 B (Standard) statt der von Upstream gemeldeten 760 B, plausibel bei anderen Sektionen.

**Am Gerät wichtig:** mehrere echte Kaltstarts (ganz aus, nicht nur Neustart), Ringflug-Animation, danach eine Stunde Last wie bei Stufe A. Bootet das Gerät in den Update-Modus: 0.4.45 flashen, nichts ist verloren.
