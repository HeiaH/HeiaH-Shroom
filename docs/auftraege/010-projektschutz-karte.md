# 010 · SHROOM-Projekte auf der Karte schützen

| | |
|---|---|
| **Status** | umgesetzt in `6a96852` · Nacharbeit nötig (B1, B2), noch kein Gerätetest |
| **Von** | Claude, 2026-12-22, HeiaHs „Ja“ zu Schritt 2 der neuen Reihenfolge |
| **Umsetzung** | Codex · Review: Claude · Gerätetest: HeiaH |
| **Basis** | `shroom-next` @ `e057091` (0.4.63) · LOOM verglichen mit `4ac0f95` |
| **Branch** | `shroom-next` |
| **Version** | nächste freie Nummer, eigener Stand ohne andere Funktionen |
| **Priorität** | hoch, vor 16 Projektplätzen und Launcher |
| **Probe** | [`010-probe/`](010-probe/) |

## Ziel

SHROOM und LOOM können abwechselnd auf demselben FM-1 und derselben Karte laufen, ohne dass eine Firmware Projekte der anderen verändert oder überschreibt. Das offene Projekt liegt nach dem Speichern zusätzlich auf der Karte. Vorhandene Projekte bleiben erhalten.

**Bis dahin gilt:** für jede m-card-Firmware eine eigene Karte verwenden.

## Befund

Im Simulator nachgestellt, nicht am Gerät. Beide Firmwares haben ein Projekt in Platz 1. Gewechselt wird wie mit dem Installer, der interne Projektspeicher bleibt also stehen.

| Variante | LOOMs Projekt nach SHROOM → LOOM | SHROOMs Projekt nach LOOM → SHROOM | Standard: SHROOMs Projekt nach Besuch von LOOM |
|---|---|---|---|
| 0.4.63 | verloren | verloren | nicht mehr ladbar |
| eigener Ordner + eigene Formatnummer | verloren | verloren | bleibt |
| eigener Ordner + eigene Kennung in beiden Varianten | bleibt | bleibt | verloren |
| **Vorschlag:** Karte eigene Kennung, Standard eigene Formatnummer | bleibt | bleibt | bleibt |

**Ein eigener Ordner allein reicht nicht.** Beide m-card-Versionen halten das offene Projekt an derselben Stelle im internen Speicher. Beim Start verschiebt `lp_settle()` jedes dort gefundene Projekt mit der Kennung `LOM8` in den eigenen Kartenordner, ohne das Format zu prüfen. Dabei wird der gleiche Platz überschrieben. Das passiert in beide Richtungen.

**Warum Standard und Karte verschieden sind**

- Standard hat keine Karte als zweite Kopie. LOOM schützt ein `LOM8`-Projekt mit unbekannter Formatnummer: `project_load()` setzt `proj_slot = NPROJ`, und Autosave schreibt nicht. Bei fremder Kennung hält LOOM den Platz für leer und überschreibt ihn.
- Auf der Karte soll LOOM den internen Platz gerade für leer halten und sein eigenes Projekt von der Karte öffnen. SHROOMs Stand liegt dann bereits als Kopie in `/FM1/SHROOM`. Voraussetzung ist eine fertige Kopie: Ohne Karte oder direkt nach dem Speichern ist das offene Projekt bei einem Wechsel über den Installer ungeschützt. Das gehört ins Handbuch.

**Paketkennung bleibt.** `CS_DIR` lässt sich in `app/app.h` direkt nach `#include "plat.h"` neu setzen (vier Zeilen, in der Probe gebaut). `id_prefix` bleibt `FM-1_16`. Installer, Updates, Backup-Seite, Register und USB-Name brauchen deshalb keine neue Identität. HeiaHs Entscheidung, `loom`, USB und `LOM8` zu behalten, bleibt für Standard vollständig bestehen. Auf der m-card ändert sich nur die Kennung im gespeicherten Projekt.

**m-apps Slots** tauscht den internen Bereich `0x4000` bis `0xFF000` und nimmt das offene Projekt mit. Die Kartenordner sind nicht enthalten.

## Teil A · Ordner, Übernahme, Kopie

Vor dem ersten Schritt die m-card auf 0.4.63 messen. Der letzte registrierte Kartenbuild ist 0.4.56.

1. **Ordner.** `CS_DIR` wird in der m-card-Version `/FM1/SHROOM`. Ebenfalls umstellen:
   - `app/web/card_migrate.js:10`, `app/web/install_card.js:5` und `:11`
   - `tests/card/`: `factory.xy`, `fresh.xy`, `make_image.py`, `migrate_test.mjs`, `run.sh`
   - `tests/host/install_web.mjs:395` und `:419`, Kommentar in `tools/factory_files.py`, Pfade in `docs/card/`

   `FM-1_16` als Paketkennung in `tools/card_conf.py`, `tools/make_pages.py`, `tools/shroom_version.py` und `docs/SHROOM-BUILDS.md` **nicht** ändern. SHROOMs Exportseite enthält keinen festen Kartenpfad.

2. **Bestand übernehmen.** Einmal je Karte, in der Firmware und vor jedem anderen Schreibzugriff in `/FM1/SHROOM`, also vor `lproj_mount()` und `lcard_boot()`. Der Weg über die Firmware funktioniert auch bei Installation über Slots.
   - Quelle `/FM1/FM-1_16` wird **nur gelesen**. Nichts verschieben, umbenennen oder löschen.
   - `PROJ/S1..S3` mit allen Objekten übernehmen, wenn `S?K0` die Kennung `LOM8` und Format 10 bis 39 hat. Format 40 und höher überspringen.
   - `TAB/CUR` und `INST/CUR` kopieren, dazu `TAB/PROJn` und `INST/PROJn` für jedes übernommene Projekt und für das offene Projekt im internen Speicher.
   - `LIST`, `ORDER`, `PACK`, `KEEP` und `INST/R*` nicht kopieren. Prüfen, dass sie neu entstehen.
   - Jede Kopie zurücklesen und vergleichen. Erst danach eine Fertig-Markierung schreiben. Fehlt sie beim nächsten Start, alles von vorn.
   - Scheitert die Übernahme (Karte voll, schreibgeschützt, gezogen), bleiben Kartenprojekte in dieser Sitzung gesperrt wie bei gezogener Karte, mit kurzer Meldung. In den neuen Ordner wird dann nichts gespeichert.

   Ob ein altes Projekt mit Format 39 aus LOOM oder SHROOM stammt, ist nicht erkennbar. Übernommen wird beides, das Original bleibt.

3. **Werksklänge** (801 KB). Der Installer schreibt sie nach `/FM1/SHROOM/FACTORY`. Fehlt der Ordner, liest die Firmware aus `/FM1/FM-1_16/FACTORY`. So bleiben die Klänge auch ohne Web-Installer da.

4. **Kopie des offenen Projekts.** `2b52469` übernehmen. Der Commit lässt sich auf 0.4.63 ohne Konflikt anwenden, und `tests/card/projback.xy` besteht mit eigenem Ordner und eigener Kennung. Vier Ergänzungen:
   - **Reihenfolge:** Einstellungen (`K0`) zuletzt schreiben. Charles schreibt sie zuerst, ein Stromausfall ließe neue Einstellungen neben alten Patterns stehen.
   - **Fehlerfall:** `lproj_tick()` versucht eine gescheiterte Kopie bei jedem Durchlauf erneut. Auf voller oder defekter Karte höchstens drei Versuche mit Abstand, dann eine Meldung. Der nächste Speichervorgang versucht es neu.
   - **Nachholen:** Beim Einbinden den Speicherzähler (`rsv[4..7]`) vergleichen. Ist der interne Stand neuer oder fehlt die Kopie, eine Kopie vormerken. So wird auch das offene Projekt nach dem Update gesichert.
   - **Älterer interner Stand:** Wird ein alter Slots-Stand geladen, überschreibt er nach dem nächsten Speichern die neuere Kartenkopie (im Simulator nachgestellt, `kopie_neu.xy` und `kopie_alt.xy`). Ist die Karte neuer, ihre Dateien vor dem ersten Überschreiben einmalig als `.BAK` sichern und das melden.

## Teil B · Kennung und Format (R1 entschieden)

5. **Schreiben**

   | | Kennung | Format |
   |---|---|---|
   | Standard | `LOM8` | 200 |
   | m-card | `SHRM` | 200 |

   Die Nummern ab 200 gehören SHROOM. LOOM zählt ab 40 weiter.

6. **Lesen.** Beide Varianten laden `LOM8` und `SHRM` mit Format 10 bis 39 oder 200. Damit funktionieren alte Projekte und Backups zwischen Standard und m-card. Alles andere gilt als fremd.
   - Alle Vergleiche mit `PROJ_MAGIC` und `FORMAT_OK` durchgehen, dazu `fmt == 39` in `settings_unpack()`. Ohne diese Stelle fehlen MATRIX, Harmonie und Griffe.
   - `load_format` ist ein `uint8_t`. 200 passt, Nummern über 255 nicht.
   - `lp_in_flash()` prüft Kennung **und** Format. Ein fremdes Projekt wird nie in den SHROOM-Ordner verschoben.
   - Findet die m-card-Version im internen Speicher nur ein fremdes Projekt, öffnet sie das neueste eigene von der Karte.

7. Ein altes Projekt wird erst beim ersten Speichern umgestellt, nicht beim Laden.

**Folge für Auftrag 008:** Ältere Versionen lehnen Format 200 ab, statt Harmonie still zu verlieren. Damit entfällt der bisherige Grund für die Sperre. 008 bleibt trotzdem ein eigener Schritt.

## Nicht Teil des Auftrags

- 16 Projektplätze (`55d862b`), Sampler-Übernahme, Launcher, Setlists, Themes
- LOOM-Format 40 lesen
- Änderungen an `base/` oder an der Paketkennung
- Backups anderer Firmwares beim Wiederherstellen abweisen. Bekannte Lücke: Beide nutzen `LM8B`. Ein LOOM-Backup mit Format 40 wird angenommen, danach ist das Projekt nicht ladbar. Eigener Auftrag.
- Projekte aus LOOM SD bis 0.37 (Format 39) im internen Speicher unterscheiden. Sie sehen aus wie alte SHROOM-Projekte.

## Akzeptanzkriterien

Codex hakt ab und schreibt den Commit dahinter.

**Teil A**

- [ ] Nach der Übernahme sind alle Dateien in `/FM1/FM-1_16` bytegleich zu vorher
- [ ] Drei alte Projekte mit Kartensamples, SFZ, Szenenharmonie und Griffen klingen und laden wie in 0.4.63
- [ ] Format 40 im alten Ordner wird übersprungen, die übrigen Projekte kommen an
- [ ] Abbruch nach jeder einzelnen Datei: Der nächste Start vollendet die Übernahme
- [ ] Volle, schreibgeschützte und gezogene Karte: kein Hänger, keine halbe Kopie als fertig markiert
- [ ] Ein zweiter Start kopiert nichts erneut und überschreibt keine neueren SHROOM-Projekte
- [ ] Werksklänge spielen mit und ohne `/FM1/SHROOM/FACTORY`
- [ ] `projback.xy` und eigene Tests für die vier Ergänzungen bestehen
- [ ] Kopieren verursacht keine Aussetzer. Dauer der Kopie eines großen Projekts gemessen

**Teil B**

- [ ] `010-probe/run.sh` meldet dreimal `ok`
- [ ] Format 10 bis 39 lädt wie bisher (vorhandene Fixtures)
- [ ] Backup Standard → m-card und zurück behält MATRIX, Harmonie, Band, Szenen und Griffe
- [ ] 0.4.63 lehnt ein neues Projekt ab und überschreibt es nicht von selbst (Standard)

**Beide**

- [ ] Alle DSP-Fingerabdrücke unverändert
- [ ] `sh tests/run_tests.sh` und `sh tests/card/run.sh` grün
- [ ] Handbuch und CHANGELOG: Ordner, Übernahme, Rückweg

## Testschritte

**Host**

```sh
git submodule update --init --recursive
sh build.sh --host && sh build.sh --card --host
python3 tests/card/make_image.py /tmp/card.img
# LOOM-Hosts genauso aus charlesvestal/fm1-loom @ 4ac0f95 bauen
sh docs/auftraege/010-probe/run.sh app/build/host/loom-card_host LOOM/app/build/host/loom-card_host /tmp/card.img \
   app/build/host/loom_host LOOM/app/build/host/loom_host
sh tests/run_tests.sh
sh tests/card/run.sh
```

`010-probe/kennung.patch` ist nur ein Messaufbau. Er lädt auf der m-card keine alten Projekte und gehört nicht in die Firmware.

**Am FM-1 (HeiaH, mit einer kopierten Karte)**

1. Karte am Computer vollständig sichern. Backup über die Backup-Seite anlegen.
2. SHROOM m-card installieren. Alle drei Projekte öffnen und anhören.
3. Ein Projekt ändern, stoppen, speichern, fünf Sekunden warten. Aus- und einschalten.
4. LOOM SD installieren, dort Platz 1 ändern und speichern.
5. SHROOM m-card wieder installieren. Alle drei SHROOM-Projekte sind unverändert, LOOMs Projekt liegt weiter in seinem Ordner.
6. Schritte 4 und 5 mit m-apps Slots wiederholen.

## Flash/RAM-Budget

Schätzungen, noch kein Gerätebuild. Nach jedem Schritt messen.

| | Erlaubt | Vorher | Nachher |
|---|---|---|---|
| Flash Standard | + 150 B | 10.224 B frei (0.4.63) | |
| SRAM Standard | + 0 B | 11.024 B frei (0.4.63) | |
| Flash m-card | + 1.800 B | nachmessen (0.4.56: 15.564 B frei) | |
| SRAM m-card | + 64 B | nachmessen (0.4.56: 14.840 B frei) | |

Kopierpuffer ist das vorhandene `io_buf`. 8 KiB Flash und SRAM bleiben frei. Bei Überschreitung Rückfrage statt weiterbauen.

## Rückfragen

_R1 · Claude an HeiaH, 22.12.2026:_ Dürfen neu gespeicherte Projekte in SHROOM bis 0.4.63 nicht mehr ladbar sein? Das ist der Preis dafür, dass LOOM sie nicht verändern kann. Auf der m-card bleiben die alten Projekte im alten Ordner. Bei Standard ist vor dem Update ein Backup nötig. Empfehlung: ja. Ohne Teil B können sich SHROOM und LOOM beim Wechsel über den Installer weiter Projekte überschreiben.
_Antwort (HeiaH, 22.12.2026):_ Ja, eigene Projektkennung. 
_Claude:_ Teil A und B deshalb zusammen als Teststand an HeiaH geben. Teil A allein schützt beim Wechsel nicht.

## Ergebnis

## Abnahme

**Claude, 22.12.2026, Stand `6a96852`: noch keine Freigabe. Zwei Fehler vor dem Gerätetest beheben.**

### Zu beheben

**B1 · Nach einem Wechsel LOOM → SHROOM lässt sich nicht mehr speichern.** SHROOM lässt das fremde Projekt im internen Speicher unangetastet, gibt aber auch dessen Platz nicht frei. Die m-card hat dort nur 10 Sektoren für alle Projekte und Presets. Mit je einem mittelgroßen Projekt (40 % eines Platzes) meldet SHROOM `NOT SAVED flash error 11`. Bei einem großen LOOM-Projekt lädt auch das eigene Projekt nicht mehr und SHROOM zeigt Standardwerte. Die Kartenkopie blieb in beiden Fällen unverändert.

- Ursache: `lp_settle()` räumt nur Plätze, die `lp_in_flash()` als eigene erkennt. Diese Lücke stand schon in meinem Auftrag, dort fehlte das Freigeben.
- Vorschlag: Beim Einbinden das fremde Projekt geprüft nach `/FM1/SHROOM/FREMD/` kopieren und erst danach intern löschen. Nie nach `PROJ/`, nie ohne geprüfte Kopie löschen. Scheitert die Kopie, nichts löschen und melden.
- Der Simulator zeigt den Fehler nicht, weil er den internen Speicher als unbegrenzt behandelt. `010-probe/speicherplatz-host.patch` bildet die 10 Sektoren nach.
- Wenn `lp_in()` scheitert, darf `project_load()` den Platz nicht als leer weiterführen. `proj_slot = NPROJ` setzen, damit Autosave keine Standardwerte über ein gutes Projekt schreibt.

**B2 · Eine beschädigte alte Projektdatei sperrt die Karte dauerhaft.** Ist `S?K0` im alten Ordner kürzer als 12 Byte, bricht `lp_header(..., legacy)` die Übernahme ab. Jeder weitere Start scheitert genauso, auch Samples bleiben gesperrt. Den Platz stattdessen überspringen, die übrigen übernehmen und einmal melden. Echte Lesefehler dürfen weiter abbrechen.

Beides prüft `010-probe/platz.sh`. Es muss zweimal `ok` melden.

### Offen

- **M1 · Speicher:** Im Commit steht keine Messung. Standard und m-card im Auftrag eintragen, m-card gegen 0.4.63.
- **M2 · Die Standard-Suite ist rot.** 328 Prüfungen bestanden, zwei nicht. Beide kommen aus gewollten Änderungen, nicht aus Datenverlust:
  - `shroom-grip-compat`: `resaved.bin` weicht nur in Formatnummer (39 → 200) und Speicherzähler ab, die drei Klangdateien sind gleich. Referenz auf diese Felder eingrenzen statt den Prüfwert blind zu ersetzen.
  - `scenario-migrate`: Das alte Projekt wird nur geöffnet, nicht gespeichert, und ist nach dem Neustart nicht mehr das zuletzt benutzte. Mit `projsave 1` vor dem Neustart (Zeile 45) besteht der Test. Das Verhalten folgt aus Punkt 7. Ins Handbuch: Ein altes Projekt einmal speichern, damit es nach dem Einschalten wieder erscheint.
- **M3 · Test in der Suite:** `tests/card/protect.py` läuft nicht in `tests/card/run.sh`. Die Fälle ohne alten Host (Abbruch, `.BAK`, Wiederholung) dort aufnehmen.

### Geprüft

- `010-probe/run.sh`: dreimal `ok` gegen LOOM `4ac0f95`
- `tests/card/protect.py`: alles bestanden, darunter 14 Abbrüche mit Neustart, volle und schreibgeschützte Karte, `.BAK`, Wiederholungen, Backup in beide Richtungen
- `tests/card/run.sh`: grün
- `tests/run_tests.sh`: zwei Fehler, siehe M2. DSP-Fingerabdrücke wurden hier nicht verglichen, weil die Referenz fehlte
- Alter Ordner bleibt bytegleich, Paketkennung unverändert, `K0` wird zuletzt geschrieben
