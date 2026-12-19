# 004 · 0.4.45 Live Harmony: ARP halten + W1–W8

| | |
|---|---|
| **Status** | umgesetzt in 0.4.45 (`3f3ea66`, `a6d787d`), Hardwaretest offen |
| **Von** | Claude, 2026-12-19, nach HeiaHs Entwurf und Simulatortest |
| **Umsetzung** | Codex (Implementierung, Speichermessung) · Review: Claude · Gerätetest: HeiaH |
| **Basis** | `shroom-next` @ `66583a5` (0.4.44, Build `B17E185A`) |
| **Branch** | |
| **Version** | 0.4.45 |
| **Priorität** | hoch |

## Ziel

Mit einem Daumen die Harmonie bestimmen, mit der anderen Hand die Figuren spielen. **ARP halten + W1–W8** wählt einen Stufenakkord, und alles, was dem Conductor folgt (Bass, STRUM/ARP auf AUTO, Tartan, Follow-Spuren, Akkordausgabe), reagiert gemeinsam. Vorhandene Werkzeuge verbinden statt neue anbauen.

Drei Arbeitsweisen (HeiaH), davon **zwei in 0.4.45**:

| Arbeitsweise | Was | Version |
|---|---|---|
| **Vorhören** | gestoppt: Akkord sofort hören, nichts speichern | 0.4.45 |
| **Performen** | laufend: Akkordwechsel zur nächsten Eins vormerken, halten, zurück in die Folge | 0.4.45 |
| **Komponieren** | gespielte Wechsel mit REC als Progression aufnehmen, mit Undo | **nicht in 004**, nach 0.4.46 |

Der Builder bleibt für die gezielte Bearbeitung zuständig.

## Verbindliche Richtung (HeiaH, 2026-12-19)

- **Hell leuchtend**: aktiver Akkord
- **Pulsierend**: vorgemerkter Akkord
- **Schwach leuchtend**: verfügbare Stufen
- **Aktive Stufe erneut antippen**: Rückkehr zur programmierten Folge vormerken (nächste Eins)
- **STOP und PLAY** halten die Auswahl. STOP beendet nur den Klang
- **Projektwechsel** beendet LIVE HOLD
- **Keine dauerhafte Veränderung** der Akkordfolge
- Die programmierte Folge **läuft im Hintergrund weiter** (Vorschlag A)
- Speicher zuerst mit echter Implementierung messen, UPKR bei Bedarf als separaten Schritt vorziehen

Beispiel (HeiaH), Folge über vier Takte:

| Takt | Programmierte Folge | Hörbar |
|---|---|---|
| 1 | C | C |
| 2 | Am | **G · LIVE HOLD** |
| 3 | F | **G · LIVE HOLD** |
| 4 | G | **G · LIVE HOLD** |
| 1 | C | **C · DROP!** (Rückkehr an der Eins) |

## Belegung

| W | in C-Dur | | W | in C-Dur |
|---|---|---|---|---|
| ARP + W1 | C | | ARP + W5 | G |
| ARP + W2 | Dm | | ARP + W6 | Am |
| ARP + W3 | Em | | ARP + W7 | Bdim |
| ARP + W4 | F | | ARP + W8 | C ↑ (obere Tonika, wie Builder-W8) |

- Tonart und Skala: die der **gerade gültigen Harmonie** (laufende Builder-Folge mit ihrem K1/K2, sonst COND). Moll entsprechend (Am: Am, Bdim, C, Dm, Em, F, G, Am ↑).
- Farbe: Dreiklänge. Wenn Bytes übrig sind: Builder-K3 (COLOR) übernehmen. Sonst 0.4.46.
- W9–W16 und schwarze Tasten mit ARP gehalten: **stumm, reserviert** (spätere Erweiterung, z. B. Farbe oder Umkehrung). Keine Note, kein Step.
- **HOME wird nicht verwendet**: HOME + W1–W5 sind Back, Harmony, Band, Bass, Löschen.

## Befund zur Belegung (Claude, Code auf `66583a5`)

HeiaHs Simulatorbefund bestätigt und um drei Stellen ergänzt.

| Bedienung | Heute | Stelle |
|---|---|---|
| ARP kurz | öffnet Players beim **Loslassen** (`button_up`, nur wenn `ui.btn_used` das Bit nicht hat) | `input()`, `app/ui.c` ~6580–6700 |
| ARP halten + Taste | `input()` setzt beim Tastendruck `ui.btn_used |= btn`, ARP öffnet beim Loslassen also schon heute **keine** Seite. `key_down()` hat aber keinen ARP-Fall: PLAY spielt die Note, WRITE schreibt einen Step ⚠ | `key_down()`, `app/ui.c:2501` |
| **schneller Tastenpfad** | `app_tick()` spielt die Note **vor** `input()` aus `tk_route[k]`, gesperrt nur bei HOME (`plat_buttons() & HOME_BIT`). `key_plays()` sperrt SAVE und GLO, nicht ARP. Ohne Änderung klingt bei ARP + W ein Ton an, bevor die Geste erkannt wird ⚠ | `app/ui.c:2432`, `key_plays()` `app/ui.c:2822` |
| Step halten + ARP | Step-Tricks. Reihenfolge Step zuerst, dann ARP (`ui.held`) | `app/ui.c` ~6631 |
| SEQ + ARP | CHORD LEARN, nur wenn genau SEQ und ARP gedrückt sind und **keine** Taste (`!ui.keys`) | `app/ui.c` ~6594 |
| COND-Tasten im laufenden REC | `brain_key_in()` schreibt Akkorde auf COND-Steps, wenn `s->rec && s->playing` ⚠ | `app/seq/seq.c` `brain_key_in` |

**Folgerungen für die Umsetzung:**

1. In `key_down()` direkt nach dem GLO-Fall: Ist **genau ARP** gehalten (`ui.btn == 1u << B_ARP`) und keine Liste, Rückfrage, LEARN oder HOME aktiv, gehört die Taste der Live-Harmonie. `ui.kmode[k]` auf einen eigenen oder den Idle-Modus, damit `key_up()` nichts loslässt. `return`, bevor Spiel- oder Schreiblogik läuft.
2. `key_plays()` gibt bei gehaltenem ARP 0 zurück (wie SAVE/GLO), **und** `app_tick()` sperrt wie bei HOME auch über das ARP-Bit in `plat_buttons()`, damit ein schneller Druck im selben Frame keinen Ton auslöst.
3. Die Reihenfolge entscheidet und bleibt: Step zuerst + ARP = Tricks. ARP zuerst + Taste = Live Harmony, auch auf Steps (die weißen Tasten sind dort Steps, mit ARP gehalten aber Akkorde). SEQ + ARP ohne Taste = CHORD LEARN unverändert.
4. Kein Weg über `brain_key_in()`: Die Live-Harmonie darf auch bei laufendem REC **nichts** auf COND-Steps oder in Patterns schreiben.
5. **Keine neue Haltezeit.** ARP ist schon eine Taste, die beim Loslassen wirkt. Die Geste entsteht beim Tastendruck, solange ARP unten ist.
6. ARP kurz öffnet weiter Players. ARP gehalten + Taste und dann losgelassen: Seite bleibt, wie heute.

## Verhalten

**Gestoppt (Vorhören).** ARP + W klingt sofort auf der Akkordausgabe (wie `build_hear`, Klang endet beim Loslassen der W-Taste) und setzt die Hörreferenz `hm.ref` aus 0.4.44. Danach folgt jede Spur auf AUTO diesem Akkord, über Spur- und Seitenwechsel. Kein Dirty, kein Undo.

**Laufend (Performen).** ARP + W merkt den Akkord **zur nächsten Eins** vor (Takt, nicht Beat, wie Scene- und Builder-Wechsel). An der Eins: alle folgenden Spuren, Bandbass und Akkordausgabe wechseln gemeinsam (`hm_sound`). Ein zweites ARP + W vor der Eins ersetzt die Vormerkung.

**Halten (HeiaH-Entscheidung).** Ein live gewählter Akkord bleibt, bis man wieder eingreift. Die programmierte Folge (Builder pro Scene, Kette oder COND) wird so lange überstimmt, etwa um einen Drop hinauszuzögern.

### Rückkehr in die programmierte Folge

- **Geste:** ARP + **die hell leuchtende Taste** (der gehaltene Akkord) noch einmal = loslassen. Rückkehr zur nächsten Eins. Keine neue Taste, keine Haltezeit. Ein anderer W wechselt direkt zum nächsten Live-Akkord.
- **Wo steigt die Folge wieder ein?** **Entschieden A: Die Folge läuft darunter weiter**, wie unter einem Mute. Man landet dort, wo der Song gerade ist. Struktur und Taktlängen bleiben synchron zu Drums, Scenes und Song. (B, Pausieren, verworfen.)
- **Scene-Wechsel** (auch DROP) während des Haltens: Der Live-Akkord **bleibt** (genau der Drop-Fall), die neue Scene-Folge läuft darunter an. Lösen wie oben.
- **Ohne programmierte Folge:** Der Live-Akkord bleibt, bis man einen anderen wählt oder löst. Dann gilt wieder COND.
- **Was löscht den Live-Akkord sonst:** Projekt laden oder neu (entschieden). ALL NOTES OFF (SEL + PLAY) beendet nur den Klang, Vorschlag: Auswahl bleibt wie bei STOP. **STOP und PLAY löschen nicht** (entschieden): Wer gestoppt einen Akkord wählt und PLAY drückt, startet auf diesem Akkord. `do_start()` setzt heute `hm.ref=0`; der Live-Akkord muss davon getrennt sein und überleben.
- **Nicht gespeichert**, nie im Projekt, nie im Undo.

**Technischer Hinweis:** Es gibt schon ein Vorbild im Code. `hm.resolve` (LIVE_RESOLVE aus `app/performance.c`) setzt in `hm_tick()` an der nächsten Eins einmalig den Tonika-Akkord. Ein Live-Akkord ist dasselbe, nur gehalten: z. B. `hm.live` (Akkordbyte, 0 = aus) plus `hm.live_next` für die Vormerkung. `seq_chord()` bekommt die Reihenfolge **live > Folge (`hm.word`) > Hörreferenz (nur gestoppt) > COND**. Die Folge in `hm_tick()` zählt weiter (Vorschlag A), klingt aber nicht, solange `hm.live` gesetzt ist.

## Anzeige und Licht

Solange ARP gehalten ist:

- Display: die acht Akkordsymbole über W1–W8 (Charles' Namen aus 0.4.44, „Dm“, „G“, „Bdim“), darüber Tonart. Klein: „LIVE“ und ob gehalten.
- Tasten: verfügbar **schwach**, aktueller Akkord **hell** (gewinnt), vorgemerkt **pulsierend**, W9–W16 und schwarz **aus**. Eine vorgemerkte Rückkehr: die helle Taste pulsiert.
- Losgelassen: Die bisherige Seite ist unverändert da. Ein gehaltener Live-Akkord ist auf der COND-Seite und im Builder erkennbar (z. B. „LIVE Am“ statt Folgenakkord).

## Aufgaben

1. Belegung nach den Folgerungen 1–6 oben, inklusive schnellem Tastenpfad.
2. `hm.live` / Vormerkung in `app/seq/harmony.c`, Wechsel an der Eins über `hm_sound`, `seq_chord()` erweitern.
3. Gestoppt: sofort hören, Referenz setzen (bestehende `hm.ref`-Regeln aus 0.4.44 beachten).
4. Halten und Rückkehr nach dem Vorschlag oben (A, entschieden).
5. Anzeige und Licht.
6. Tests (unten). Speicher messen.

## Nicht Teil des Auftrags

- **Aufnahme mit REC** (Komponieren), Undo für Live-Akkorde
- Rhythmusbausteine, Groove-Library (0.4.46)
- Neue Haltezeiten, Änderungen an HOME, SEQ + ARP, Step + ARP
- Änderungen an Patterns, COND-Patterns, Builder-Folgen oder der Kette
- UPKR (002 Stufe B), außer als Platzreserve, siehe Budget

## Akzeptanzkriterien

- [ ] ARP kurz öffnet Players wie bisher. ARP + W und loslassen: Seite unverändert
- [ ] ARP + W1–W8 in **PLAY** und **WRITE**, auf Steps und anderen Seiten: **kein** Ton der Spur, **kein** Step geschrieben (Pattern vorher/nachher bytegleich), auch bei Druck im selben Frame (schneller Pfad)
- [ ] ARP + W9–W16 und schwarze Tasten: stumm, nichts geschrieben
- [ ] Step halten + ARP = Tricks, SEQ + ARP = CHORD LEARN, HOME-Shortcuts: bestehende Tests grün
- [ ] Gestoppt: ARP + W2 in C-Dur klingt Dm, T3 STRUM AUTO spielt danach Dm, auch nach Spur- und Seitenwechsel
- [ ] Laufend: ARP + W5 mitten im Takt, Wechsel genau an der nächsten Eins für Bandbass, Akkordausgabe, STRUM/ARP AUTO, Follow-Spur
- [ ] Halten über mehrere Takte und über einen Scene-Wechsel, Rückkehr mit ARP + heller Taste an der nächsten Eins, Folge an der Song-Position (A)
- [ ] Laufendes REC: ARP + W schreibt nichts in COND, Patterns oder Folgen
- [ ] STOP und PLAY: gehaltener Live-Akkord bleibt, PLAY startet auf ihm
- [ ] Projekt, Undo-Stapel, SAVE-Licht nach allen Live-Wechseln unverändert. Projekt laden oder neu: kein Live-Akkord
- [ ] Moll-Tonart: Stufen richtig (Am: Am Bdim C Dm Em F G Am ↑)
- [ ] Volle Test-Suite grün (`sh tests/run_tests.sh`, `sh tests/card/run.sh`)
- [ ] Flash/RAM vorher und nachher unter **Ergebnis**

## Testschritte

**Host / CI**

```sh
sh build.sh --host
sh tests/run_tests.sh
```

Neue Szenarien, Vorschlag: `shroom_live_keys.xy` (Belegung, PLAY/WRITE, schneller Pfad, Kollisionen), `shroom_live_harmony.xy` (gestoppt, Eins, Halten, Scene-Wechsel, Rückkehr, REC).

**Am FM-1 (HeiaH)**

1. Gestoppt, T3 auf STRUM AUTO. ARP halten, W6: Am klingt. Loslassen, auf T3 spielen: Am in verschiedenen Lagen.
2. In WRITE auf Steps: ARP + W3. Kein Step entsteht, Em klingt.
3. Builder-Folge Dm–G–C, PLAY. ARP + W6 mitten im Takt: Am an der nächsten Eins, Bass und Strum gemeinsam.
4. Am vier Takte halten, Scene wechseln, weiter Am. ARP + W6: an der nächsten Eins zurück in die Folge, passend zur Song-Position.
5. Schnell ARP und W gleichzeitig drücken, zehnmal: nie ein Fremdton.

## Flash/RAM-Budget

| | Standard | m-card |
|---|---:|---:|
| Frei nach 0.4.44 | 9.852 B | 12.600 B |
| Geschützte Reserve | 8.192 B | 8.192 B |
| **Verfügbar** | **1.660 B** | **4.408 B** |

| Messpunkt | Flash Std | SRAM Std | Flash m-card |
|---|---|---|---|
| 0.4.44 | 9.852 | 33.072 | 12.600 |
| + Belegung und schneller Pfad | | | |
| + Live-Akkord, Eins, Halten | | | |
| + Anzeige und Licht | | | |

Knapp. Wenn 1.660 B nicht reichen: zuerst **UPKR (002 Stufe B, ~760 B)** als eigenen Schritt vorziehen und am Gerät prüfen, dann 004. Keine Reserve absenken, keine Funktionen streichen ohne Rückfrage. Priorität bei Platzmangel: Belegung + Performen + Halten vor Anzeige-Extras (Farbe aus K3).

## Rückfragen

_R1 · Claude, 2026-12-19:_ STOP und PLAY: Soll ein gehaltener Live-Akkord einen Neustart überleben, oder startet PLAY immer mit der programmierten Folge?
_Antwort HeiaH, 2026-12-19:_ Ja, er überlebt STOP und PLAY. STOP beendet den Klang, die harmonische Auswahl bleibt.

_R2 · Claude, 2026-12-19:_ Rückkehr A (Folge läuft darunter weiter) oder B (Folge pausiert)?
_Antwort HeiaH, 2026-12-19:_ A. Die Folge läuft im Hintergrund weiter, so baut man Spannung auf, während das Arrangement weiterläuft.

## Ergebnis

Codex trägt hier ein: Commits, Testergebnisse, Speicher, Links zu Installer, Emulator und Hardwaretest.

## Abnahme

**Claude, 2026-12-19 · Go für den Hardwaretest.** Geprüft auf `a6d787d` (Diff ab `66583a5`).

- **Tests selbst gelaufen:** `sh tests/run_tests.sh` alle 282 Gruppen grün, darunter `shroom_live_keys`, `shroom_live_harmony`, `shroom_live_scene`, `shroom-live-record`, `liverec`. Firmware und m-card nicht hier gebaut; 8.272 B frei aus der Übergabe, also 80 B über der Reserve.
- **Schneller Tastenpfad:** `app_tick()` sperrt jetzt bei HOME **und** ARP über `plat_buttons()`, `key_plays()` zusätzlich bei ARP. Kein Fremdton, auch im selben Frame.
- **WRITE/PLAY:** `live_keys()` (genau ARP, kein gehaltener Step, keine Liste, keine Rückfrage, kein LEARN) greift in `key_down()` vor jeder Spiel- und Schreiblogik, `kmode` idle, also auch kein Loslassen. W9–W16 und schwarz stumm. Step zuerst + ARP bleibt Tricks.
- **REC:** Live-Wechsel laufen nur über `hm.live/cue`, nie über `brain_key_in()`. Test mit laufendem REC: dirty 0, nichts geschrieben.
- **Halten:** Die Folge läuft in `hm_advance()` weiter (`score`), klingt aber nicht, solange `live` gesetzt ist. Rückkehr (cue 9) setzt an der nächsten Eins den aktuellen Folgenakkord, auch mitten in einem Zwei-Takt-Akkord. Scene-Link ohne Folge beendet bei Hold nur die Folge, nicht den Akkord.
- **STOP/PLAY:** `do_stop()` übernimmt den gehaltenen Akkord in `hm.ref`, der nächste Takt nach PLAY spielt ihn wieder. **Projektwechsel:** `project_apply()` löscht `live`, `cue` und `ref` unter Sperre. Beides im Test belegt (hlive, hnext, dirty, saveled).
- Licht: verfügbar schwach, aktiv hell, vorgemerkt pulsierend, vorgemerkte Rückkehr lässt die aktive Taste pulsieren. Wie entschieden.

**Hinweise (kein Blocker):**
1. Der schnelle Pfad ist bei gehaltenem ARP **immer** stumm, auch in Lagen, in denen `live_keys()` nicht greift (z. B. ARP + Liste offen). Harmlos, aber am Gerät darauf achten, ob irgendwo ein erwarteter Ton fehlt.
2. 80 B über der Reserve: keine weiteren Funktionen vor der Speicheroptimierung 0.4.46. UPKR (002 Stufe B, ~760 B) ist der günstigste erste Schritt.
3. Live-Akkorde sind Dreiklänge (Farbe 0). Farbe aus Builder-K3 wie geplant später.
