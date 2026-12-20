# 005 · Stabilität aus dem externen Audit: Dual-Core-Übergabe, SFZ, m-card-Stack

| | |
|---|---|
| **Status** | 0.4.52 im Test · A und B umgesetzt · C am Gerät und Abnahme offen |
| **Von** | Claude, 2026-12-20, nach Prüfung des externen Audits gegen `shroom-next` |
| **Umsetzung** | Codex · Review: Claude · Gerätetest: HeiaH |
| **Basis** | `shroom-next` @ `8063a2a` (0.4.50 registriert, Build `3D97BC46`) |
| **Branch** | `shroom-next` |
| **Version** | 0.4.52 · `E80B6473` · Softwarevergleich gegen 0.4.51 (`4e2fa66`) |
| **Priorität** | hoch, vor neuen Funktionen |

## Ziel

Drei echte Fehler aus dem externen Audit beheben und den einen offenen Verdacht (Stack beim SFZ-Laden) am Gerät messen. Kein hörbarer Unterschied im Normalbetrieb, keine neue Bedienung.

## Kontext

HeiaH hat am 2026-12-20 einen externen Audit eingefügt. Er wurde größtenteils gegen `main` bzw. LOOM-Upstream geschrieben. Claude hat die gemeldeten Fehler auf `shroom-next` nachgeprüft (Thread „Externen Code-Audit gegen shroom-next prüfen“). HeiaH hat diesen Auftrag freigegeben.

Geprüft und **nicht** Teil dieses Auftrags, weil auf `shroom-next` harmlos oder Absicht:

- Doppelter Meter-Abfall durch zwei Bildstreifen: die Meter fallen zeitbasiert (`dt`), `draw_engine` ist mit `!main_r0` abgesichert.
- FatFs-Handle in `lc_quick` (`lcard.c`): `FF_FS_LOCK = 0`, also kein Ressourcenleck.
- `kit_load` liest `get32(io_buf)` vor der Längenprüfung: `kits_at` verlangt die exakte Länge, ein falsches Format kommt nicht durch.
- `drumline_render_kick` zählt nur erste Taste oder `DM_KICK`: gleiche Regel wie `pump_drum`, eine Änderung wäre eine Klangänderung.

**Dateien**

- `app/engine.c` – `render_sub` (ca. Zeile 1915–1975), `c2_late` (ca. 1743), `fx_job_timed` (ca. 1359), `fx_done` (ca. 1408)
- `app/sfz.c` – `sz_opcode`, Zeile 265–268 (`tune`/`transpose`) und 302–306 (`fil_type`)
- `tests/host/sfz_test.c` – vorhandener SFZ-Test, neue Fälle hier
- `app/lmulti.c` – `ms_take` → `ms_build` (`sfz_t sp` ca. 1,9 KB auf dem Stack) → `ms_on_region` (über Callback) → `f_write`

## Aufgaben

### A · Übergabe an den zweiten Kern (`c2_chain`)

Ablauf in 0.4.51: Ist der zweite Kern beim Start der Stimmen noch mit den Effekten beschäftigt (`late`), legt der erste Kern `c2_chain = arg | 0x100` ab. Der zweite Kern übernimmt danach selbst (`c2_chained = 1`), oder der erste stellt in `c2_late()` fest, dass er frei ist, und startet den Job.

Gefundene Lücken:

1. **Stimme fällt für einen Block aus.** `c2_late()` wird nur vor und innerhalb der `ws_take0()`-Schleife aufgerufen. Endet die Schleife mit `late == 1`, weil der zweite Kern nach dem letzten `c2_late()` gekettet und die restlichen Stimmen genommen hat, bleibt `on2 == 0`. Nach `fx_done()` nullt der `else`-Zweig `c2_l/c2_r/c2_s1/c2_s2`, und die Stimmen, die der zweite Kern gerechnet hat, fehlen in diesem Block (ca. 5,8 ms). `tap_due` für USB-Spuren wird ebenfalls übersprungen.
2. **`c2_chain` bleibt stehen.** Hat der zweite Kern `c2_chain` schon gelesen (noch 0), meldet aber noch `busy`, setzt der erste Kern danach `c2_chain`. Gibt es keine Stimmen, endet die Schleife sofort mit `late == 1`, und niemand löscht `c2_chain`. Im nächsten Block startet `fx_job_timed(0x100)` dann `core2_job(alter Wert)` parallel zu `seq_advance()`/`synth_prepare()`, während `ws_a`, `ws_n` und `ws_ord` neu gesetzt werden.
3. **`c2_wait()` zweimal.** Im Pfad `c2_chained == 1` setzt `c2_late()` `on2 = 1`, `fx_c2` bleibt 1. Danach laufen `fx_done()` → `c2_wait()` und `if (on2 && c2_wait())`. Der zweite Aufruf kehrt heute sofort zurück (`complete == request`) und ist damit harmlos. Trotzdem so aufräumen, dass pro Block genau **ein** Warten zählt, damit eine spätere Änderung an `fm1_cpu1_wait` nichts kaputt macht.

Vorgabe für den Fix (Codex darf die Form wählen, die Bedingungen gelten):

- Nach der Schleife: wenn `late` noch gesetzt ist, `fx_done()` (wartet auf den ganzen Job inklusive gekettetem `core2_job`), dann `plat_cpu2_sync()`, dann `on2 = c2_chained`.
- **`c2_chain` am Blockende in jedem Pfad auf 0.** Zusätzlich vor dem Start des Effekt-Jobs (`c2_run(fx_job_timed, 0x100u)`, ca. Zeile 2168) auf 0 setzen, als zweite Absicherung.
- Ein Fehlschlag des zweiten Kerns (`c2_wait() != 0`) muss weiter in den bestehenden Ersatzpfad führen (Stimmen `0..ws_a` auf dem ersten Kern neu rechnen). Das Ergebnis des ersten Wartens speichern und für die Entscheidung verwenden, statt ein zweites Mal zu warten.
- Ein-Kern-Betrieb (`c2_run == 0`, 2ND CORE aus, Fallback nach Fehlstart) unverändert.

### B · SFZ-Parser

1. `fil_type`: `v[4]` nur lesen, wenn die Länge des Werts das erlaubt (z. B. `strlen(v) > 4`, oder die Länge aus dem Tokenizer). `lpf`, `lpf_1p`, `lpf_2p`, `lpf_4p`, `lpf_6p`, `hpf_*`, `bpf_*` und ein leerer Wert müssen eindeutig sein.
2. `tune`/`transpose`: getrennt speichern statt über `% 100` zu mischen, dann `cents = transpose * 100 + tune`. Die Struktur `sfz_region_t` darf dafür ein `int8_t transpose` plus `int16_t tune` bekommen (oder das Mischen erst beim Übergeben an den Callback). Vererbung über `<global>/<master>/<group>/<region>` muss erhalten bleiben.
3. `offset > 65535` (`lmulti.c:259`, `rec.r.offs`) wird heute stillschweigend 0. **Nur dokumentieren** (Kommentar und Handbuch-Hinweis „Offset über 65.535 Samples wird ignoriert“), nicht das Format erweitern.

### C · m-card-Stack beim SFZ-Laden messen

Ausgangspunkt war der statische m-card-Hauptstack von 10.492 von 12.288 B in 0.4.50. Zu prüfen war insbesondere, ob die Analyse den indirekten Aufruf von `ms_on_region` über `sfz_cb` erfasst. Der Befund für 0.4.52 steht unter [Ergebnis](#ergebnis).

1. Am FM-1 (m-card): Kaltstart, ein großes SFZ-Instrument laden (viele Regionen, lange Pfade), danach `perf_read.py --stacks`. Wert in **Ergebnis** eintragen. Dabei auch den Interrupt-Stack ablesen (statisch 5.584 von 6.400 B auf Standard, 5.692 B auf m-card, unter der 25-%-Marge von `stack_check`), am besten nach einigen Minuten dichtem Loop mit USB-Audio und BLE-MIDI.
2. Wenn weniger als 1 KB Abstand bleibt: `sfz_t` aus dem Stack nehmen (eigene statische Instanz im Card-Build, oder ein Puffer in `LOOM_CR`, der beim SFZ-Laden nachweislich frei ist). Vorher prüfen, dass `io_buf`/`loom_io_buf` während `ms_build` nicht anderweitig benutzt wird.
3. Wenn mehr als 1 KB Abstand bleibt: nichts umbauen, nur das Messergebnis eintragen.

`char at[MS_PATH]; (void)at;` in `lmulti.c` (ca. Zeile 699) darf dabei weg. Es kostet nach der Optimierung vermutlich nichts, ist aber verwirrend.

## Nicht Teil des Auftrags

- Klangänderungen jeder Art, auch nicht beim Drumline-Kick.
- Die Flash-Arbeit aus Auftrag 006.
- Weitere Aufräumarbeiten in `pages.c`/`ui.c`.

## Akzeptanzkriterien

Codex hakt ab und schreibt den Commit dahinter.

- [x] `6bb1d5d` · A: Nach der Stimmen-Schleife gibt es keinen Pfad mehr, in dem `late == 1` bleibt und `c2_l…` genullt wird, obwohl der zweite Kern Stimmen genommen hat
- [x] `6bb1d5d, 7685eda` · A: `c2_chain == 0` am Ende jedes `render_sub`. Host-Prüfpunkt dafür (z. B. ein `expect`-Wert oder ein Zähler „stale chain“), mit einem Szenario, das die verspätete Übernahme gezielt simuliert, auch mit 0 Stimmen
- [x] `6bb1d5d, 7685eda` · A: Pro Block höchstens ein `c2_wait()` aus `render_sub`, der Fehlerpfad (Neuberechnung auf Kern 1) bleibt
- [x] `7685eda` · A: Alle 1.603 DSP-Fingerabdrücke unverändert
- [x] `ba9dc0c` · B: Neue Fälle in `tests/host/sfz_test.c`:
  - `// 44444444444444444444` als Zeile vor `fil_type=lpf` → `SFZ_FIL_LP12`
  - `<group> transpose=1 tune=-10` + `<region> transpose=2` → 190 Cent
  - `<group> tune=-30` + `<region> transpose=1` → 70 Cent
  - `<region> transpose=-1 tune=20` → −80 Cent
- [x] `ba9dc0c` · B: `tests/host/sfz_js_test.mjs` (Browser-Seite) liefert für dieselben Fälle dieselben Werte, sonst Abweichung unter **Rückfragen** notieren
- [ ] C: Gemessener m-card-Hauptstack nach SFZ-Laden eingetragen, Entscheidung dokumentiert
- [x] `7685eda` · Volle Test-Suite grün (`sh tests/run_tests.sh`) und m-card-Suite (`tests/card/run.sh`)
- [x] `7685eda` · Flash/RAM vorher und nachher unter **Ergebnis** eingetragen

## Prüfhinweis für den Host

In 0.4.51 (`4e2fa66`) definiert `app/app.h` das Makro `APP_HOST_CPU2`. Die Implementierung in `app/host.c` meldet bei `plat_cpu2_busy()` immer 0. Deshalb reicht `FM1B_HOST_CPU2_BUSY` aus dem Basispaket hier nicht aus. Test gezielt mit verspäteter Übernahme nach dem letzten `c2_late()`, bereits gelesenem leerem Slot, früh gemeldeter Übernahme und Fehler beim Warten ausführen. Neben dem Audio auch USB-Spuren und den Folgetakt prüfen.

### Vorversuch zur Übergabe · Codex, 20.12.2026

Nur in einer isolierten Host-Kopie von `4e2fa66` mit `tests/scenarios/shroom_groove.xy`, `LOOM_WORK=1`, `LOOM_LOAD=0` und WAV-Aufnahme über das gesamte Szenario. Keine Gerätemessung. Die Häufigkeiten sind durch den Test erzwungen.

| Simulierter Zeitpunkt für den Effektjob | 0.4.51 | Isolierter Korrekturversuch |
|---|---|---|
| Sofort, wie im normalen Host | Kein Befund | WAV bytegleich zur Referenz |
| Slot bereits gelesen, Kern meldet noch busy | Slot bleibt in 2.683 Abschnitten stehen | Kein Rest, WAV gleich zum alten Lauf mit derselben Arbeitsverteilung |
| Zwischen erstem `c2_late` und `ws_take0` | 1.435 Abschnitte mit verworfenen, bereits berechneten Audiodaten | Kein Verwerfen, WAV bytegleich zur normalen Referenz |
| Unmittelbar vor erstem `c2_late` | 2.683 doppelte Wartevorgänge | Kein doppeltes Warten, WAV bytegleich zur normalen Referenz |

Für die Messung wurde ein erkannter Rest am Ende immer gelöscht, damit er den nächsten Abschnitt nicht verfälscht. Die Probe zählte tatsächlich belegte Puffer vor dem Nullsetzen. Der Versuch mit bereits gelesenem Slot rechnet die Stimmen auf Kern 1 und hat in beiden Fassungen einen anderen WAV-Hash als der normale Lauf.

Im Korrekturversuch liefert `fx_done()` das Ergebnis des Wartens zurück. Wenn `fx_c2` noch aktiv ist, nach diesem einen Warten synchronisieren und `on2` aus `c2_chained` lesen. Nur bei separat gestartetem Stimmenjob selbst warten. `c2_chain` nach der Übergabe und vor dem nächsten FX-Start löschen. Der Versuch ist **kein Bestandteil der Firmware 0.4.51**. Vor Übernahme den Fehlschlag des Kerns, USB-Taps, leere Queue, Einzelkern und SFZ-Fälle separat testen. Die statische m-card-Analyse für 0.4.51 meldet 10.496 B Hauptstack und 5.692 B Interrupt-Stack. Die Messung auf dem FM-1 bleibt offen.

## Testschritte

**Host / CI**

```sh
git submodule update --init --recursive
sh build.sh --host
sh tests/host/sfz_test.sh
python3 tests/host/shroom_c2_test.py app/build/host/loom_host
sh tests/run_tests.sh
sh tests/card/run.sh
```

**Am FM-1 (HeiaH)**

1. Standard: das dichteste Demo-Projekt 10 Minuten laufen lassen, auf kurze Aussetzer einzelner Stimmen achten (vorher selten, Fehler A).
2. m-card: großes SFZ-Instrument laden, spielen, Projekt speichern und neu laden. Kein Neustart, kein Absturzbericht.
3. m-card: ein SFZ mit `fil_type=lpf` und eines mit `transpose` + negativem `tune` laden. Tonhöhe und Filter klingen wie im Browser-Konverter.

## Flash/RAM-Budget

| | Erlaubt | Vorher (0.4.51) | Nachher |
|---|---|---|---|
| Flash Standard | + 200 B | 13.208 B frei | 13.188 B frei |
| SRAM Standard | + 0 B | 16.304 B frei | 16.304 B frei |
| Flash m-card | + 400 B | 16.212 B frei | 16.180 B frei |
| SRAM m-card | + 2 KB (nur falls `sfz_t` aus dem Stack wandert) | 15.672 B frei | 15.672 B frei |

Mindestens 8 KB Flash Reserve bleiben frei. Bei Überschreitung: Rückfrage statt weiterbauen.

## Rückfragen

_R1 · Name, Datum:_ …
_Antwort:_ …

## Ergebnis

### Testbuild 0.4.52 · 20.12.2026

[Buildregister](../SHROOM-BUILDS.md) · [Quellstand 7685eda](https://github.com/HeiaH/HeiaH-Shroom/commit/7685edaa951030194db46646a2a6951ccde0c0e3). Build-ID `E80B6473`. Installer, Emulator und FWSC liegen privat bei HeiaH. Der öffentliche Installer liefert weiterhin den bisherigen Stand.

| Paket | SHA-256 der FWSC |
|---|---|
| Standard `FM-1_10000452` | `4c72c63d25122c4a0b3e1eba993d30f8fca59ac3e7c741216669a29b7d2b1d7d` |
| m-card `FM-1_16000452` | `c0ceda9a93fc82b703d1c9ac82f94f98d0b6bccf85a55736d59189e832541de7` |

**A · Übergabe** · `6bb1d5d` wartet bei aktivem Effektauftrag genau einmal, synchronisiert die Kerne und übernimmt den endgültigen Status. Sonst wartet der erste Kern bei Bedarf auf den separaten Stimmenauftrag. Er löscht den Slot nach der Übergabe und vor dem nächsten Effektstart. Bei Fehler übernimmt er die schon abgeholten Stimmen selbst.

Der [Host-Test](../../tests/host/shroom_c2_test.py) aus `7685eda` erzwingt die Reihenfolgen für beide Gerätevarianten. Mit den Prüfstellen im alten Host blieben in zwei Fällen Aufträge liegen, einmal wurde doppelt gewartet und zwei Aufnahmen wichen ab. In 0.4.52 stimmen bei früher und später Übernahme sowie nach einem simulierten Fehler alle zehn Kanäle mit der Referenz überein. Wenn Kern 2 den Slot bereits gelesen hat, kann Kern 1 vorübergehend allein rechnen. Wegen der Rundungsreihenfolge muss dann jeder vollständige Zehnkanal-Sampleframe entweder der Ein- oder der Zweikernreferenz entsprechen. Auch eine leere Warteschlange ist abgedeckt. Der Test simuliert den Zeitpunkt der Übergabe und misst keine Ausfallrate auf der Hardware.

**B · SFZ** · `ba9dc0c` trennt Transposition und Feinstimmung bis zur Ausgabe. Kurze Filterwerte lesen keine früheren Tokenreste. Drei Prüfungen scheiterten auf 0.4.51. Jetzt bestehen die C-Fälle und der Browserabgleich für vier Dateien einschließlich der 14 neuen Regionen. `sfz_t` belegt auf dem Ziel weiterhin 1.908 B und `sfz_region_t` 132 B. Der Startversatz über 65.535 Samples bleibt wie bisher 0 und ist im Handbuch beschrieben.

**C · Statische Prüfung, Messung am FM-1 offen**

| Variante | Hauptstack 0.4.51 → 0.4.52 | Verschachtelte Interrupts 0.4.51 → 0.4.52 |
|---|---|---|
| Standard | 5.844 → 5.844 B | 5.584 → 5.588 B |
| m-card | 10.496 → 10.496 B | 5.692 → 5.696 B |

Die m-card-Analyse mit `stack_depth.py --bound action_run=2` enthält den Callback. Der längste ermittelte Weg führt über `ms_project → ms_build → sfz_feed → sz_take → sz_emit → ms_on_region → app_blit_gap → cs_pump`. Der alternative Pfad über `f_write` erreicht 10.432 B. Ab `ms_take` allein sind es 5.156 B, ohne seine Aufrufer. Im Modell bleiben 1.792 B am Hauptstack und 704 B am Interrupt-Stack. Die Analyse weist auf Rekursion in `s_note_on` hin und ersetzt keine Laufzeitmessung. Deshalb bleibt der Puffer vorerst an seinem Platz. Die Entscheidung nach Abschnitt C hängt vom realen Spitzenwert ab.

**Vergleich und Pakete** · Bei zwei Ausgangsbeats mit jeweils Kick, Space und Answer stimmen Projekt, WAV und erneut gespeicherte Daten gegenüber 0.4.51 bytegenau überein. Bootdaten, OTA und Loader in beiden Richtungen für beide Varianten geprüft. Die Ressourcen blieben unverändert. Beide Installer bestehen die eingebettete Paketprüfung im Browser. Die m-card-Suite einschließlich Sample-Seite und 160 ARP-Kombinationen ist grün. Der Webemulator läuft mit dem Audio-Worklet bei 48 kHz.

**Standard** · Alle 295 Gruppen des gestarteten Laufs bestanden, darunter 236 Szenarien. Die neue Gruppe `shroom-core2` kam während des Laufs ins Startskript und bestand separat mit demselben frisch gebauten Host. Bei einem neuen Lauf sind es damit 296 Gruppen. Keinen Test übersprungen. Die 1.603 DSP-Fingerabdrücke sind bytegleich mit 0.4.51. Von 594 Bildern der 236 Szenarien sind 593 bytegleich. In `pages/status.png` weicht allein die gemessene Spitzenlast auf der Debug-Seite ab. Alle acht Tests der Build-Prüfung sind grün.

## Abnahme

Claude trägt hier ein: `abgenommen` mit Datum oder Liste der Nacharbeiten.
