# 003 · 0.4.44 Einheitliches Harmoniesystem

| | |
|---|---|
| **Status** | umgesetzt in 0.4.44 (`66583a5`, Build `B17E185A`), Hardwaretest offen |
| **Von** | Claude, 2026-12-18, überarbeitet 2026-12-19 nach HeiaHs Vorgaben |
| **Umsetzung** | Codex (Implementierung und Speichermessung) · Review: Claude · Gerätetest: HeiaH |
| **Basis** | `shroom-next` @ `8cc2b09` (0.4.43 A + Griff-Befund) |
| **Branch** | |
| **Version** | 0.4.44 |
| **Priorität** | hoch |

## Ziel

Niemand soll darüber nachdenken müssen, welches Harmoniesystem gerade gilt. Der **Builder** legt fest, welche Akkorde es gibt. Der **Conductor** sagt, welche Harmonie gerade gilt. **CHORD**, **STRUM** und **ARP** spielen sie (gleichzeitig, angeschlagen, nacheinander). **CHORD LEARN** bleibt die Option für eigene Formen.

```text
            HARMONY BUILDER     Welche Akkorde?
                   │
               CONDUCTOR        Welche Harmonie gilt gerade?   = seq_chord()
                   │
       ┌───────────┼───────────┐
     CHORD       STRUM        ARP
       └───────────┼───────────┘
              CHORD LEARN       eigene Formen als Option
```

Langfristiges Ziel (HeiaH): mit einer Hand einen harmonisch zusammenhängenden Song spielen, mit der anderen die Performance gestalten. Die automatische Begleitung aller acht Rollen folgt **nach** 0.4.44.

**Praxisbeispiel (Zielbild, nicht alles in 0.4.44):** Builder Am → F → C → G.

| Spur | Rolle | Gespielt | Erklingt |
|---|---|---|---|
| T1 | Beat | Drum-Pattern | unverändert |
| T2 | Bass | Rhythmus auf einer Taste | passende Grundtöne |
| T3 | Chords | eine Taste | aktueller Akkord |
| T4 | Pad | gehaltene Taste | harmonische Fläche |
| T5 | Melody | einzelne Noten | Skalentöne als Orientierung, chromatisch erlaubt |
| T6 | Keys | rhythmische Anschläge | Akkorde in verschiedenen Lagen |
| T7 | Pluck | eine Taste | passendes Arpeggio |
| T8 | FX | Effekte | unabhängig |

## Kontext

**Heute in SHROOM (0.4.43 A):**

- `seq_chord()` in `app/seq/seq.h` ist schon die gemeinsame Quelle: `hm.word` (Builder-Folge pro Scene oder Projektkette läuft) vor `brain_chord` (COND-Pattern, Follow-Quelle, Tasten). Tartan (`app/engine.c`) und die COND-Seite (`draw_brain` in `app/pages.c`) lesen sie bereits.
- Der Builder speichert pro Scene eine eigene Folge (`HS01`) **über** dem COND, keine nativen COND-Patterns. Das bleibt so.
- Strum und Arp-Chords bauen Akkorde über `chord_at()` (`app/seq/seq.c`) aus einer Form plus Tonart und Skala des Conductors, **nicht** aus dem aktuellen Akkord. CHORD LEARN setzt dafür `player_t.grip` / `grip_mode` (1 = diatonisch, 2 = chromatisch; `app/shroom_nav.c`, LEARN-Seite in `app/pages.c`).
- **Befund (Codex/HeiaH, [8cc2b09](https://github.com/HeiaH/HeiaH-Shroom/commit/8cc2b09b4eb5f01be3b79c9e595ee61942cd2dba), von Claude nachgeprüft):** Gelernte Griffe werden **nicht gespeichert**. `app/ui.c:5952` setzt beim Laden und Anlegen `grip_mode` und `grip_n` auf allen Spuren auf 0. SAVE lässt den Griff aktiv, schreibt ihn aber nicht. Nach erneutem Laden, Projektwechsel oder Neustart bleibt nur der Grundton. Ausdrücklich gesetzte mehrstimmige Steps bleiben. `tests/host/shroom_grip_load.xy` belegt das und ist in `tests/run_tests.sh` (Claude: lokal grün auf 7842dd9 + 8cc2b09). Die Anzeige SAVED in CHORD LEARN ist irreführend.
- **Befund HeiaH:** Die Builder-Vorschau endet beim Loslassen und beim Seitenwechsel (`build_off()` in `app/shroom_harmony_ui.c`; `HM_PREVIEW` in `app/seq/harmony.c` setzt `hm.word` nur für etwa eine Sekunde und löscht ihn in `hm_end`). Für das Vorhören fehlt also ein eigener temporärer Akkordspeicher.

**Upstream LOOM-8** (Stand [81f2464](https://github.com/charlesvestal/fm1-loom/tree/81f24644015526bfcb0129998bab790eb89d9809)):

- [571e292](https://github.com/charlesvestal/fm1-loom/commit/571e292b883a28171f91b6d758cbc2b29f30907a) Strum KNOB 4 `cond`: aktueller Conductor-Akkord, jeder Ton an seiner ersten Lage ab der Taste. Ein-Ton-Steps nehmen die gewählte Form. Test `strumcond.xy`. Vorlage für AUTO.
- [81f2464](https://github.com/charlesvestal/fm1-loom/commit/81f24644015526bfcb0129998bab790eb89d9809) COND-Kopfzeile benennt jeden Akkord über `chord_shape()` („Am7, in C major“). Test `condhead.xy`. Vorlage für die Anzeige.
- [82d9ada](https://github.com/charlesvestal/fm1-loom/commit/82d9ada) (v0.37) Strum-Formen gehalten / skalenfolgend / fest. In SHROOM 0.4.21 in CHORD LEARN aufgegangen.
- Bei Charles fehlt das Vorhören bei gestopptem Transport. Das ist SHROOMs Vorteil.

## Die vier Akkordquellen

Ein Wert pro Spur für CHORD, STRUM und ARP mit Chords. Name in der UI: **SOURCE** (Vorschlag, Codex darf kürzer).

| Modus | Verhalten | Heute am nächsten |
|---|---|---|
| **AUTO** | Aktuelle Harmonie aus `seq_chord()`. Die gespielte Taste bestimmt die Lage (wie Upstream `cond`: jeder Akkordton an seiner ersten Lage ab der Taste). Ohne Harmonie: diatonischer Dreiklang auf der Taste. | Upstream `cond`, neu |
| **SCALE** | Diatonische Akkorde in der gewählten Skala auf der gespielten Taste. | `grip_mode` 1 / Strum-Standard |
| **FIXED** | Feste Intervalle, parallel verschoben. | `grip_mode` 2 (chromatisch) |
| **LEARN** | Selbst eingelernte Form aus CHORD LEARN. | CHORD LEARN |

- **Voreinstellung:** AUTO für neue harmoniebezogene Player. **Bestehende Projekte behalten ihr Verhalten**: Beim Laden wird der Modus aus dem bisherigen Zustand abgeleitet, nie auf AUTO gesetzt.
- Ob SCALE/FIXED/LEARN eigene Werte werden oder auf vorhandene Felder abgebildet werden, entscheidet Codex nach Speicher. Kein neues Projektformat, wenn ein freies Bit reicht (Upstream nutzt z. B. `rsv`-Bits).
- **Doppelte Transposition ausschließen:** Eine Spur in AUTO bekommt die Akkordtöne schon aus der Harmonie. `brain_note()` (Follow) darf sie nicht zusätzlich verschieben. Für SCALE/FIXED/LEARN bleibt das heutige Verhalten.

## Aufgaben

Reihenfolge = Priorität. Zuerst ein **Messbuild**, danach jede Erweiterung einzeln bauen und vermessen.

1. **AUTO** für STRUM (571e292 auf `seq_chord()` statt `brain_chord`) mit Einfingerbedienung: eine Taste spielt den aktuellen Akkord. Danach dieselbe Quelle für ARP mit Chords und CHORD.
2. **Spurübergreifendes Vorhören bei gestopptem Transport.** Neuer temporärer Referenzakkord (z. B. `hm.ref`): Eine im Builder angespielte Stufe setzt ihn. Der Klang verstummt beim Loslassen, die **harmonische Referenz bleibt** über Spur- und Seitenwechsel. `seq_chord()` liefert ihn, solange der Transport steht und keine Folge läuft. Beispiel: Builder Dm antippen, zu T7 wechseln, Taste halten: Arpeggio über Dm. Builder G7 antippen: dieselbe Figur über G7. Keine Aufnahme, keine Patternänderung, kein Undo-Schritt, kein SAVE-Licht. Regeln festlegen und im Ergebnis beschreiben: Was löscht die Referenz (PLAY? Builder verlassen? Projektwechsel)? Was zeigt das Display?
3. **Akkordname und Tonart im Display** (81f2464, auf `seq_chord()`), auch für die Vorhör-Referenz. Die Builder-Anzeige aus 0.4.42 darin aufgehen lassen, nicht doppelt halten.
4. **SCALE, FIXED, LEARN** als auswählbare Quellen neben AUTO. CHORD LEARN vollständig erhalten. Anzeige SAVED → ACTIVE (Codex' Vorschlag), solange sie nur den Sitzungszustand meint.
5. **Dauerhafte Speicherung (HeiaH, 19.12.).** Quelle (AUTO/SCALE/FIXED/LEARN) und gelernte Form pro Spur im Projekt speichern. Die Vorhör-Referenz bleibt temporär und wird nie gespeichert.
   - **Eine einzige versionierte Formaterweiterung**, als optionaler Anhang hinter den vorhandenen (`HC01/HC02`, `HB01`, `HS01`), eigene Kennung (Vorschlag `HG01`) mit Versionsbyte und Länge. Rohdaten etwa 8 Spuren × (Modus + Anzahl + bis zu 8 Töne) ≈ 80 B. Nur schreiben, wenn mindestens eine Spur vom Standard abweicht.
   - Altes Projekt ohne Anhang: Laden wie heute (Modus aus dem bisherigen Zustand, kein Griff), nie AUTO erzwingen.
   - Unbekannte Version oder ungültige Werte (Anzahl > 8, Modus außerhalb): ganzer Anhang verworfen, Projekt lädt trotzdem.
   - Ältere Firmware übergeht den Anhang. Im Ergebnis dokumentieren, ob sie ihn beim Speichern verliert (wie bei HS01), und im CHANGELOG warnen.
   - Undo/Redo, COPY/PASTE SOUND und Spur-Duplikat: festlegen und testen, ob der Griff mitgeht.
6. **Melodiespuren:** Skalenlicht auf den Tasten als Orientierung (vorhandene Lichtsprache: dim/mid/bright). Chromatisches Spielen bleibt möglich, keine Zwangsquantisierung in AUTO.
7. **Anbindungsregel** als Kommentar an `seq_chord()` und als Zeile in `docs/CLAUDE-CODEX.md`: Neue Conductor-Funktionen lesen `seq_chord()`, nie `brain_chord` direkt.
8. **Gemeinsamer Test:** Builder-Folge pro Scene, manuelles COND-Pattern, Projektkette, Follow-Quelle, Vorhören. Alle Spieler und die Kopfzeile hören denselben Akkord.

Wenn der Platz knapp wird, gilt: **AUTO, STRUM COND, spurübergreifendes Vorhören und die Speicherung (5) zuerst.** Die Speicherung behebt einen Datenverlust und wird nicht verschoben. Rest in 0.4.45.

## Nicht Teil des Auftrags

- Builder-Folgen in native COND-Patterns umwandeln
- Automatische Begleitung aller acht Rollen (danach)
- „Song bauen“, Vorschlagsseite
- Weitere Formatänderungen außer dem einen Griff-Anhang
- UPKR (002 Stufe B), weitere Upstream-Funktionen (Solo, Free Play, Player-Locks, Trick-Chancen)
- Änderungen an der HOME-Belegung

## Akzeptanzkriterien

- [ ] Messbuild vor der ersten Erweiterung, danach Flash/RAM je Aufgabe einzeln in der Tabelle
- [ ] `strumcond.xy` und `condhead.xy` (an SHROOM angepasst) grün
- [ ] Neues Szenario Vorhören: Transport gestoppt, Builder Dm, Wechsel auf T7 (ARP mit Chords, AUTO) und auf eine andere Seite, Taste gibt Dm-Töne; Builder G7, gleiche Taste gibt G7-Töne; danach Projekt, Patterns und Undo-Stapel unverändert, SAVE nicht lit
- [ ] Neues Szenario Gesamtsystem: Builder-Folge + Strum AUTO + Arp AUTO + Tartan hören denselben Akkord wie die Kopfzeile, auch nach Scene-Wechsel und Undo
- [ ] Keine doppelte Transposition: Spur in AUTO mit Follow ≠ off spielt exakt die Akkordtöne
- [ ] Altprojekte: gespeicherte Strum-/Arp-Einstellungen laden mit unverändertem Klang (DSP-/WAV-Vergleich der vorhandenen Szenarien)
- [ ] CHORD LEARN: bestehende LEARN-Tests grün, Verhalten in der Sitzung unverändert
- [ ] `shroom_grip_load.xy` umgekehrt: nach SAVE, erneutem Laden und `reboot` hat T3 seinen Griff (Modus und Töne), D4 auf Step 1 gibt wieder drei Stimmen, Step 9 bleibt C4 E4 G4
- [ ] **Pflichttest Altprojekte:** mit 0.4.43 gespeicherte Projekte (mindestens eins mit Builder-Folge HS01, eins mit Projektkette, eins mit Strum/Arp) laden unverändert: gleiche Noten, gleiche Player-Einstellungen, kein Griff, Modus wie vorher, und bytegleiche WAV-Ausgabe der vorhandenen Szenarien
- [ ] Laden, Speichern, Laden: Projektdatei ohne gelernte Griffe ist bytegleich zu 0.4.43 (kein leerer Anhang)
- [ ] Beschädigter oder unbekannter Anhang: Projekt lädt, Griffe leer, kein Absturz
- [ ] Melodiespur: Skalenlicht sichtbar, ein Ton außerhalb der Skala klingt wie gespielt
- [ ] HOME-Ebene und Lichtsprache unverändert (bestehende HOME-Tests grün)
- [ ] Volle Test-Suite grün (`sh tests/run_tests.sh`, `sh tests/card/run.sh`)

## Testschritte

**Host / CI**

```sh
sh build.sh --host
sh tests/run_tests.sh
```

**Am FM-1 (HeiaH)**

1. Transport gestoppt. HOME + W2, Dm antippen, loslassen: Klang aus, Display zeigt weiter Dm.
2. Zu T7 (ARP mit Chords, AUTO), Taste halten: Arpeggio über Dm. Zurück in den Builder, G7, wieder T7: dieselbe Figur über G7.
3. Am → F → C → G bauen, PLAY. T3 Strum AUTO mit einer Taste, Taste A und D vergleichen: gleicher Akkord, andere Lage.
4. T5 Melodie: Skalenlicht folgt, ein chromatischer Ton klingt wie gespielt.
5. Altes Projekt mit Strum/Arp laden: klingt wie in 0.4.43.
6. Akkord auf T3 einlernen, SAVE, Gerät aus und an, Projekt laden: Griff ist noch da.

## Flash/RAM-Budget

| | Standard | m-card |
|---|---:|---:|
| Aktuell frei (0.4.43 A) | 11.896 B | 14.688 B |
| Geschützte Reserve | 8.192 B | 8.192 B |
| **Verfügbares Budget** | **3.704 B** | **6.496 B** |

| Messpunkt | Flash Std | SRAM Std | Flash m-card |
|---|---|---|---|
| Messbuild (Basis) | | | |
| + AUTO / STRUM COND | | | |
| + Vorhören | | | |
| + Akkordname | | | |
| + SCALE/FIXED/LEARN-Auswahl | | | |
| + Speicherung Quelle und Griff (Anhang) | | | |
| + Skalenlicht Melodie | | | |

Bei Überschreitung des Budgets: anhalten und Rückfrage, keine Reserve absenken.

## Rückfragen

_R1 · Name, Datum:_ …
_Antwort:_ …

## Ergebnis

Codex trägt hier ein: Commits, Testergebnisse, Speicher je Messpunkt, Links zu Installer, Emulator und Hardwaretest.

## Abnahme

**Claude, 2026-12-19 · Go für den Hardwaretest.** Geprüft auf `66583a5` (Diff ab `8cc2b09`).

- **Tests selbst gelaufen:** `sh tests/run_tests.sh` alle 278 Gruppen grün, darunter `shroom-grip-load`, `shroom-grip-compat`, `strumcond`, `condhead`, `shroom_grip*`. Firmware-Build und m-card-Lauf nicht hier (Toolchain-Quellen im Cloud-Container gesperrt); Flash 9.852 B aus der Übergabe übernommen, also 2.044 B von 3.704 B Budget verbraucht, 1.660 B über der Reserve.
- **HG01-Format:** eine versionierte Erweiterung (Kennung, Version 1, Länge 88, zwei Nullbytes), nur geschrieben wenn eine Spur einen Griff oder Modus hat. Leser prüft alle acht Datensätze vor der Übernahme (Modus, Anzahl ≠ 1 und ≤ 8, Art passend zum Modus, Töne 1–127 ohne Doppelte), sonst bleiben die Standardwerte. `project_defaults()` nullt `proj` vor jedem Laden, ein Altprojekt erbt also keine Griffe vom vorher geladenen.
- **Rückwärts:** Die Markierung mit Bit 7 an jedem achten Byte und die Kennung selbst (`0x48` als `move`) ergeben in 0.4.43 nur ungültige HS01-Blöcke. Eigener Gegentest mit dem 0.4.43-Host (`8cc2b09`): eine mit 0.4.44 gespeicherte Datei mit Griff lädt, Griff leer, Spur und Harmonie intakt; 0.4.44 liest dieselbe Datei wieder mit Griff. Grenze wie dokumentiert: Bei Builder-Folgen über Scene 20 verwirft 0.4.43 das ganze HS01 (L + 12 Blöcke > 32).
- **Altprojekte:** Griffe starten auf OFF, AUTO wird nur gesetzt, wenn man den Player auf STRUM oder ARP mit Chords umstellt. Golden-Test gegen gespeicherte 0.4.43-Daten: drei WAVs und Neuspeicherung bytegleich, kein HG01 ohne Griff.
- **Doppelte Transposition:** In AUTO überspringen Einzeltrigger-Steps, Arp-Töne und Live-Tasten `brain_note()`. Geschriebene Akkorde bleiben wörtlich.
- **Vorhören:** `hm.ref` wird nur im Stopp gesetzt, nie gespeichert, und von PLAY, Scene-Wechsel, COND-Tasten und Projektladen gelöscht. `seq_chord()` nutzt es nur im Stopp.

**Hinweise (kein Blocker):**
1. Testschritt „K4 zeigt AUTO“ gilt nur, wenn K1 frisch auf STRUM gestellt wird. Ist T3 im Projekt schon STRUM, bleibt K4 auf OFF. Für den Hardwaretest K1 einmal weg- und zurückdrehen oder K4 von Hand auf AUTO.
2. Aufgaben 6 und 7 sind erfüllt: T5 behält Skalenlicht und Follow (für freie Tonwahl Follow aus), die Anbindungsregel steht an `seq_chord()` und in CLAUDE-CODEX.md.
3. Downgrade-Warnung im CHANGELOG ist da; beim öffentlichen Installer später gut sichtbar wiederholen.
