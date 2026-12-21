# SHROOM · Symbole statt Text: Bestandsaufnahme und Sparkonzept

Claude, 21.12.2026 · Basis `shroom-next` @ `84f152b` (0.4.61, Quellstand `e38e59d`) · Auftrag für Codex: [009](auftraege/009-symbole-und-speicher.md)

## Kurzfassung

**Ja, eine eigene Bildsprache kann Speicher sparen. Die Grafik selbst spart aber nichts.** Ein 7×7-Symbol kostet 7 B, ein 13×13-Symbol 26 B. Die Ersparnis kommt aus den **Texten, die ein Symbol ersetzt**, und daraus, dass **eine gemeinsame Zeichenroutine** vier verstreute ersetzt.

- Im Image stehen rund **3.000 Texte mit ~28 KB**. Etwa die Hälfte liegt seit 0.4.50 im **SRAM** (`.data.shroom_text`, gepackt im Flash). Jedes dort entfernte Byte spart **1 B SRAM und ~0,48 B Flash**.
- Realistisch ohne Inhaltsverlust (S0–S5 unten): **Flash ≈ −1,4 bis −2,9 KB, SRAM ≈ −2,8 bis −3,9 KB**. Alle Werte sind **Schätzungen**.
- Nur wenn die erklärenden Beschreibungssätze wegfallen (S6, HeiaH-Entscheidung wie bei den Hilfekarten): zusätzlich **Flash ≈ −1,6 bis −2 KB, SRAM ≈ −2,5 bis −3 KB**.
- **Keine** Maßnahme verschiebt Tabellen ins RAM. Alle Symbole liegen im Flash. Der SRAM-Gewinn ist echt.
- **Die Ringflug-Animation gibt es nicht mehr.** Sie wurde mit 0.4.34 entfernt (`9f96c5a`, „direct startup without the splash“). Im heutigen Image stecken keine Bitmap-Animationen.

## 1 · Messbasis

Messbuild über die CI-Probe `claude/size-probe-0461v` (Standard, Release ohne Diagnose, Toolchain wie `release.yml`). App `flash` 589.152 B, identisch mit der Probe `claude/size-probe-0461` auf `e38e59d`. Das Werkzeug [`text_scan.py`](flash/061-symbole/text_scan.py) liest jeden NUL-terminierten Text aus `.text` und `.data`, der nicht in einer Funktion liegt. [`classify.py`](flash/061-symbole/classify.py) ordnet ihn über die Quelltexte einer Art zu. Ergebnis mit allen 3.009 Zeilen: [`texte.tsv`](flash/061-symbole/texte.tsv).

Die Zuordnung ist heuristisch. Bei benannten Tabellen in `.text` erscheinen auch Binärdaten als „Text“ (Spalte `binary?`, ~1,3 KB). Diese sind unten **nicht** mitgezählt.

## 2 · Bestand, nach Größe sortiert

### 2.1 Texte

| Art | im SRAM (`.data`) | im Flash (`.text`) | Beispiele |
|---|---:|---:|---|
| Namenstabellen (Klang, Parameterwerte) | 518 B | 6.283 B | `PRESET_DATA`-Namen 2.071, `DM_NAME` 211, `hm_titles` 187, `PAD`+`PAD4` 298 |
| Kurze Beschriftungen (1–3 Wörter) | 3.949 B | 5.111 B | „Drive“, „high cut“, „Scene “ |
| Statusmeldungen (`say`, `say_no`) | 3.303 B | 726 B | „STOP FIRST“, „LOSE UNSAVED CHANGES?“, „play a note to start“ |
| Beschreibungssätze | 3.135 B | 481 B | „a throbbing vintage phase“, „one voice, held keys glide“ |
| Hinweiszeilen (`WHITE add steps\|ARP tricks`) | 2.726 B | 45 B | 83 Zeilen in der Fußzeile |
| System, USB, BLE, URL | 338 B | 328 B | Reader-Link, Watchdog-Texte |
| **Summe sichtbarer Text** | **≈ 13.970 B** | **≈ 12.970 B** | |

Querschnitte, die sich mit den Zeilen oben überlappen:

- **Tastennamen im Text** (WHITE, BLACK, SEL, HOME, PLAY, REC, OCT, ALGO, KNOBS, KEYS …): 336 Vorkommen mit 1.402 Zeichen, davon 208 in Hinweiszeilen.
- **Leerzustände und Handlungsaufforderungen** („No scenes in the song yet“, „Press a white key to add scene 1-16“): 120 Texte mit 2.132 B, davon 1.919 B im SRAM.
- **Großbuchstaben-Kopfzeilen der Meldungen**: 208 Texte mit 2.033 B, davon 1.594 B im SRAM.
- **Doppelte Listen nur für große Schrift**: `PAD4` 140 B, `draw_drum_grid.compact_name` 51 B.

### 2.2 Schriften

| Objekt | Bytes (Flash) |
|---|---:|
| `LFONT_B_DATA` (Terminus 16 fett) | 2.585 |
| `LFONT_S_DATA` (16) | 2.505 |
| `LFONT_XS_DATA` (12) | 1.981 |
| drei `*_METRICS` | 1.140 |
| **Summe** | **8.211** |

Die große Schrift L liegt in der Ressourcenregion, nicht im App-Flash.

### 2.3 Symbole und Bilder

![Vorhandene Symbole](ux/img-symbole/bestand-0461.png)

| Objekt | Format | Daten | Zeichenroutine |
|---|---|---:|---:|
| `kit_pic` (11 Drum-Silhouetten) | 9×7, `uint16_t` | 154 B | `kit_icon` 88 B |
| `home_glyph.icon` + Schloss + Transport | 7×7, `uint8_t` | 126 B | `home_glyph` 118 B |
| `start_icon.shapes` (BEAT/BASS/MELODY/HARMONY) | 13×13, `uint16_t` | 104 B | `start_icon` 82 B |
| `draw_home_map.marks` (T1–T8, B9–B11) | 7×7 | 77 B | inline in `draw_main` |
| `COMP_GLYPH` (Begleitformen als Buchstaben) | Text | 32 B | – |
| **Summe Bitmaps** | | **≈ 490 B** | **≈ 290 B + inline** |

Befund: **Vier Formate, vier Zeichenschleifen, zwei identische 7×7-Bitmaps.** Die Harmonie-Treppe gibt es dreimal (HOME-Taste W2, T2 auf der HOME-Karte, 13×13 im Start). BASS im Start und T1 auf der Karte sind beide eine Welle, aber verschieden gezeichnet.

Bereits prozedural und gut so: die Klangbilder `pic_wave`, `pic_organ`, `pic_knit`, `pic_acid` … (in `draw_main` eingebettet, keine Bilddaten), die Knopffarben (`shroom_knobs.c`, `cap_ink` 8 B) und die Themes (`THEMES`, 3 × 44 B).

### 2.4 Zeichencode

`draw_main` 33.608 B und `ui_frame` 20.760 B enthalten fast alle Seiten per Inlining. Einzelne Seiten lassen sich deshalb nicht über `nm` messen, nur über A/B-Builds. `leds` 5.144 B, `bot_part` 520 B (Fußzeile mit Tastenkappen), `say_as` 294 B.

## 3 · Gestaltungsregeln für die Bildsprache

Die Regeln bauen auf den schon getroffenen Entscheidungen auf (Lichtsprache 879ae52, Grundregeln aus #27, K1–K4-Farben physisch).

1. **Ein Raster.** Grundmaß 7×7, großes Maß 13×13. Große Schrift zeichnet dasselbe Symbol mit Zoom 2. Eigene Listen für große Schrift entfallen.
2. **Form = Bedeutung, Farbe = Rolle.** Spurfarbe für Spuren, K1–K4-Farbe nur für die vier Regler, Rot nur für Aufnahme, Sperre und Datenverlust.
3. **Die Taste zeigt, wo sie sitzt.** Eine Tastenkappe in der Fußzeile ist ein Symbol der echten Taste (weiße Taste, schwarze Taste, Regler in seiner Kappenfarbe, Drehgeber als Ring), kein englisches Wort.
4. **Wenige Verben.** Ein fester Satz von ~20 Handlungssymbolen: hören (Ohr, blau), ändern (Stift, orange), hinzufügen, löschen (Papierkorb), stumm, solo, zurück, Undo, Redo, aufnehmen, abspielen, kopieren, einfügen, verschieben, sperren, wählen, Szene, Kette, Weben, Werfen.
5. **Status hat eine Form.** Erledigt ✓, nicht möglich ✗, Undo/Redo als Pfeil, gesperrt als Schloss, zuerst stoppen als Quadrat, Speicher voll als volles Gefäß.
6. **Jedes Symbol spricht.** Der Screenreader (LOOM, `sp_msg`) liest heute den Bildschirmtext vor. Jedes Symbol bekommt ein gesprochenes Wort. Für die Tasten gibt es die Wörter schon (`CTL_WORD`, 97 B).
7. **Bewegung nur gerechnet.** Animationen nur aus `cv_dotf`/`cv_linef` mit höchstens 300 B Code, keine Einzelbilder.

## 4 · Maßnahmen mit Schätzung

Vorzeichen: minus = gespart. Alle Zahlen sind **Schätzungen** aus der Textinventur und dem Verhältnis aus 0.4.50 (13.408 B SRAM gegen 6.936 B Flash → ~0,48 B Flash je SRAM-Textbyte). Gemessen wird erst im Auftrag.

| # | Maßnahme | Flash | SRAM | Sichtbar? | Wer entscheidet |
|---|---|---:|---:|---|---|
| S0 | **Ein Symbolsatz, eine Routine** `ico(id, x, y, zoom, ink)`. `kit_icon`, `home_glyph`, `start_icon` und die Kartenmarken nutzen sie, Duplikate fallen weg | −150 … −300 | 0 | nein, bildgleich | Codex |
| S1 | **Tastenkappen als Token.** Die 336 Tastennamen in Texten werden je 1 Byte (`0x80+id`). Stufe 1 zeichnet daraus dieselbe beschriftete Kappe wie heute. `ctl_len`/`s_eq`-Abfragen in `bot_part` entfallen | −300 … −600 | −800 … −900 | Stufe 1 nein | Codex |
| S1b | Stufe 2: Kappe als Tastensymbol statt Wort (+~130 B Symbole) | +100 … +150 | 0 | ja | HeiaH nach Probe |
| S2 | **Verb-Symbole in Hinweiszeilen** (~20 Symbole, siehe Regel 4) für die häufigen Wörter back, set, play, choose, record, mute, add, hear, copy, clear | −200 … −400 | −800 … −1.000 | ja | HeiaH nach Probe |
| S3 | **Meldungsart als Code.** `say_k(ART, …)` statt Präfixvergleich mit `DONE[]` und `UNDOABLE[]`. Kopfwort wird Statussymbol | −400 … −800 | −600 … −1.000 | ja | HeiaH nach Probe |
| S4 | **Ein Leerzustand.** Leerer Rahmen + Kappe der Taste, die hilft, statt Satz („No MOD pattern in this scene“) | −300 … −600 | −600 … −1.000 | ja | HeiaH nach Probe |
| S5 | **Drum-Pads mit Silhouette** statt `PAD`/`PAD4` (30 Modelle → 11 Silhouetten + Familienmarke x/9) | −200 … −260 | 0 | ja | HeiaH nach Probe |
| | **Summe S0–S5** (S1b eingerechnet) | **≈ −1,4 … −2,9 KB** | **≈ −2,8 … −3,9 KB** | | |
| S6 | **Beschreibungssätze** (~110, z. B. „worn tape's warmth and wow“) streichen oder durch das vorhandene Klangbild ersetzen | −1.600 … −2.000 | −2.500 … −3.000 | ja, Inhaltsverlust | **HeiaH** |
| S7 | Formnamen (LFO-, Lane-, 909-Formen) als gezeichnete Kurve | 0 … +150 | 0 | ja | nur für die Identität |
| S8 | Weitere Themes je ~50 B, gerechnete Startanimation ≤ 300 B | +50 … +300 | 0 | ja | HeiaH |
| S9 | Schriften auf tatsächlich gezeichnete Zeichen kürzen (Host-Spur über `ga_text`) | −300 … −900 | 0 | nein | erst messen |

Überlappung: S1, S2 und S4 treffen teilweise dieselben Texte. Die Summe ist deshalb vorsichtig gerechnet und nicht die Addition der Höchstwerte.

### Wichtige Falle: das Textlimit füllt sich selbst wieder auf

`tools/size_fns.py` legt Texte ≥ 8 B bis `UI_TEXT_LIMIT` (14.336 B) ins SRAM und ist fast voll. Wird dort Text frei, wandern **automatisch** weitere Flash-Texte ins SRAM. Der SRAM-Gewinn wird dann still zum Flash-Gewinn (~0,52 B Flash je B SRAM). Deshalb im Auftrag jeden Schritt **zweimal** messen: mit unverändertem Limit und mit um den Gewinn gesenktem Limit. HeiaH entscheidet, wohin der Gewinn geht. Heute ist Flash knapper (588 B über Reserve) als SRAM (2.928 B über Reserve).

## 5 · Was ich nicht empfehle

- **Bitmaps für ganze Bildschirme oder Animationen.** Die Ringflug-Animation hat 4.108 B gekostet.
- **Weitere Tabellen ins RAM** (siehe Review 0.4.60, M1).
- **Symbole ohne Wort.** Der Screenreader würde stumm werden. Auch Sample- und Projektnamen bleiben Text.
- **Parameternamen in der Klangbearbeitung ersetzen.** Sie sind kurz, oft Fachbegriffe und kaum als Symbol lesbar. Der Gewinn wäre klein.
- **Eine Schrift entfernen.** Namen von Samples und Projekten brauchen alle Zeichen in mindestens einer Größe.

## 6 · Reihenfolge

1. **0.4.62, bildgleich** · S0, S1 Stufe 1 und S3 nur als Code-Umbau. Host-Bilder bleiben bytegleich. S3 dabei nur als Art-Code ohne neues Symbol. Erwarteter Gewinn ~0,6–1,2 KB Flash und ~1 KB SRAM (Schätzung). Damit läge Flash wieder 1,2–1,8 KB über der Reserve.
2. **Browserprobe** wie bei HOME: Tastenkappen-Symbole, ~20 Verben, Statussymbole, Leerzustand und Drum-Pads auf echten Bildschirmen, normale und große Schrift. Test: Ist jede Fußzeile in 5 Sekunden ohne Lesen verständlich?
3. **Nach HeiaHs Urteil** · S1b, S2, S3-Symbole, S4, S5 in einer sichtbaren Version.
4. **S6 nur nach ausdrücklicher Entscheidung.** S9 nur nach Messung.
