# 009 · Symbole statt Text, erster Schritt bildgleich

| | |
|---|---|
| **Status** | Vorschlag · wartet auf HeiaHs Freigabe |
| **Von** | Claude, 2026-12-21, nach HeiaHs Frage, ob eine eigene Bildsprache Flash sparen kann |
| **Umsetzung** | Codex · Review: Claude · Bildurteil und Gerätetest: HeiaH |
| **Basis** | `shroom-next` @ `84f152b` (0.4.61, Quellstand `e38e59d`) |
| **Branch** | `shroom-next` |
| **Planungsziel** | Teil A in 0.4.62, Teil B als Browserprobe, Teil C nach HeiaHs Urteil |
| **Priorität** | hoch für Teil A (Flash nur 588 B über Reserve), mittel für B und C |
| **Analyse** | [SHROOM-SYMBOLE.md](../SHROOM-SYMBOLE.md) · [Textinventur](../flash/061-symbole/texte.tsv) |

## Ziel

Speicher zurückgewinnen und zugleich die Grundlage für eine Bedienung ohne Lesen legen. **Teil A** ändert kein einziges Pixel. **Teil B** zeigt HeiaH die Bildsprache im Browser. **Teil C** baut nur das ein, was HeiaH dort freigibt.

## Kontext bei Auftragserstellung

- Standard 0.4.61: 8.780 B Flash frei (588 B über 8 KiB), 11.120 B SRAM frei (2.928 B über 8 KiB).
- ~28 KB sichtbare Texte, davon ~14 KB im SRAM (`.data.shroom_text`, UPKR). Ein dort entferntes Byte spart 1 B SRAM und ~0,48 B Flash (Verhältnis aus 0.4.50).
- Vier getrennte Bitmap-Formate und Zeichenschleifen: `kit_icon` (9×7), `home_glyph` (7×7), `start_icon` (13×13), `draw_home_map.marks` (7×7). Zwei 7×7-Bitmaps sind identisch.
- Die Ringflug-Animation ist seit 0.4.34 entfernt. Es gibt keine Einzelbild-Animationen mehr.
- Seit 0.4.58/0.4.60 keine weiteren Tabellen ins RAM (Review 0.4.60, M1).

## Aufgaben

Jeden Schritt einzeln messen und committen: App-Bytes, Flash frei, SRAM frei sowie die Füllung von `UI_TEXT_LIMIT`. **Jeden Text-Schritt zweimal messen**: einmal mit unverändertem `UI_TEXT_LIMIT` und einmal mit um den SRAM-Gewinn gesenktem Limit. Sonst wandern still andere Texte ins SRAM nach und der Gewinn erscheint nur als Flash. Einen Schritt ohne Gewinn zurücknehmen.

### Teil A · bildgleich (0.4.62)

1. **S0 Ein Symbolsatz.** Neue Datei `app/shroom_icons.c` mit einem Atlas (1 Bit, zeilenweise, je Symbol Breite/Höhe im Kopf) und `ico(id, x, y, zoom, ink)`. `kit_icon`, `home_glyph` (inkl. Schloss und Transport), `start_icon` und die Marken der HOME-Karte darauf umstellen. Identische Bitmaps nur einmal speichern. Schätzung −150 … −300 B Flash, SRAM 0.
2. **S1 Stufe 1 Tastenkappen als Token.** Tastennamen in Texten (WHITE, BLACK, SEL, SELECT, HOME, PLAY, REC, OCT, ALGO, SEQ, PRESET(S), KNOB n, KNOBS, KEY(S), ARP, EDIT …) als ein Byte `0x80 + id`. `bot_part`, `segs`, `page_text` und `sp_text` lösen das Token über die vorhandenen Wörter (`CTL_WORD`) auf. Bild und gesprochener Text bleiben **bytegleich**. Ein Generator- oder Makroweg ist besser als Handarbeit in 336 Literalen, etwa `K_WHITE "add steps"` mit `#define K_WHITE "\x81"`. Schätzung −300 … −600 B Flash, −800 … −900 B SRAM.
3. **S3 Meldungsart als Code.** `say_k(kind, a, b)` mit `AL_DONE`, `AL_UNDO`, `AL_REDO`, `AL_INFO`, `AL_NO` und dem Undo-Hinweis als Flag. Die Präfixvergleiche mit `DONE[]` und `UNDOABLE[]` in `say_as` entfallen. Anzeige unverändert. Schätzung −150 … −300 B Flash, −100 … −150 B SRAM.

### Teil B · Browserprobe (keine Firmware)

4. HTML-Probe nach dem Muster der HOME- und Builder-Proben, auf GitHub unter `docs/ux/` (keine ChatGPT-Vorschaulinks). Auf echten Bildschirmen aus dem Host, normale und große Schrift:
   - Tastenkappen als Tastensymbol (weiße Taste, schwarze Taste, Regler in K1–K4-Farbe, Drehgeber als Ring)
   - ~20 Verb-Symbole: hören (Ohr, blau), ändern (Stift, orange), hinzufügen, löschen, stumm, solo, zurück, Undo, Redo, aufnehmen, abspielen, kopieren, einfügen, verschieben, sperren, wählen, Szene, Kette, Weben, Werfen
   - Statussymbole: erledigt, nicht möglich, Undo, Redo, gesperrt, zuerst stoppen, Speicher voll
   - ein gemeinsamer Leerzustand (leerer Rahmen und die Kappe der hilfreichen Taste)
   - Drum-Pads mit Silhouette und Familienmarke x/9 statt `PAD`/`PAD4`
   - Neben jedem Bildschirm der heutige Text zum Vergleich
5. Prüffrage an HeiaH je Fußzeile: In 5 Sekunden ohne Lesen verständlich?

### Teil C · sichtbar, nur nach HeiaHs Urteil

6. Was HeiaH in Teil B freigibt: S1b Tastensymbol, S2 Verben, S3 Statussymbol, S4 Leerzustand, S5 Pads. Schätzung zusammen −0,8 … −1,7 KB Flash und −1,9 … −2,9 KB SRAM.

## Nicht Teil des Auftrags

- **S6 Beschreibungssätze streichen** (~110 Sätze, ~3,6 KB). Nur mit ausdrücklicher Entscheidung von HeiaH, eigener Schritt.
- **S9 Schriften kürzen.** Erst eine Host-Spur der gezeichneten Zeichen je Schrift, dann eigener Vorschlag.
- Tabellen ins RAM, Bitmap-Animationen, Parameternamen der Klangbearbeitung, Projektformat, Klang, Bedienwege.
- K1–K4-Farben und die beschlossene Lichtsprache bleiben, wie sie sind.

## Akzeptanzkriterien

Codex hakt ab und schreibt den Commit dahinter.

- [ ] Teil A: alle Host-Bildschirmbilder bytegleich zu 0.4.61 (außer der bekannten Lastanzeige)
- [ ] Teil A: Screenreader-Ausgabe (`sp_msg`/`sp_text`) für alle Szenarien textgleich zu 0.4.61
- [ ] Alle 1.603 DSP-Fingerabdrücke bitgleich, Projektvergleich 0.4.61 gegen neu bytegleich
- [ ] Messtabelle je Schritt mit beiden Limit-Varianten, Standard und m-card
- [ ] Kein Schritt kostet SRAM, ohne dass die Tabelle den Flash-Gewinn dagegenstellt
- [ ] Teil B liegt als Datei in `docs/ux/`, HeiaHs Urteil steht unter Rückfragen
- [ ] Teil C: neue Host-Bilder, `gfx_audit` ohne neue Überlappungen, große Schrift geprüft
- [ ] Volle Test-Suite grün (`sh tests/run_tests.sh`)

## Testschritte

**Host / CI**

```sh
git submodule update --init --recursive
sh build.sh --host
sh tests/run_tests.sh
python3 tests/host/shroom_project_compare.py PFAD_ZUM_0461_HOST PFAD_ZUM_NEUEN_HOST
# Textinventur wiederholen (ELF aus dem Gerätebuild):
python3 docs/flash/061-symbole/text_scan.py app/build/loom.elf > /tmp/str.txt
```

**Am FM-1 (HeiaH)**

1. Teil A: Kaltstart, HOME-Karte, Startbildschirm, Drum-Seite, eine Meldung mit Undo-Hinweis. Alles sieht aus wie in 0.4.61.
2. Teil C: jede Fußzeile einmal ohne Lesen bedienen. Große Schrift einschalten und dieselben Seiten ansehen.

## Flash/RAM-Budget

| | Erlaubt | Vorher (0.4.61) | Nachher |
|---|---|---|---|
| Flash Standard | nur Gewinn | 8.780 B frei | |
| SRAM Standard | nur Gewinn | 11.120 B frei | |
| Flash m-card | nur Gewinn | (nachmessen) | |
| SRAM m-card | nur Gewinn | (nachmessen) | |

Teil C darf einzelne Symbole kosten, wenn derselbe Commit mehr Text entfernt. Mindestens 8 KiB Flash- und SRAM-Reserve bleiben frei.

## Rückfragen

_R1 · Claude, 21.12.2026:_ Soll ein SRAM-Gewinn aus Teil A im SRAM bleiben (Limit senken) oder als Flash-Gewinn nachrutschen (Limit lassen)? Vorschlag: Limit lassen, solange Flash knapper ist.
_Antwort (HeiaH):_ …

## Ergebnis

## Abnahme
