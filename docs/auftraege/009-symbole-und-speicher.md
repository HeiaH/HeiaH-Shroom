# 009 · Symbole statt Text, erster Schritt bildgleich

| | |
|---|---|
| **Status** | Vorschlag · wartet auf HeiaHs Freigabe |
| **Von** | Claude, 2026-12-21, nach HeiaHs Frage, ob eine eigene Bildsprache Flash sparen kann |
| **Umsetzung** | Codex · Review: Claude · Bildurteil und Gerätetest: HeiaH |
| **Basis** | `shroom-next` @ `e057091` (0.4.63, Quellstand `aa71b53`). Die Textinventur stammt aus 0.4.61 und ist vor Teil A neu zu messen. |
| **Branch** | `shroom-next` |
| **Planungsziel** | Teil A bildgleich vor der Grafik von 0.4.64, Teil B im 0.4.64-Designprototyp, Teil C nach HeiaHs Urteil |
| **Priorität** | hoch für Teil A (dem Grafikplan fehlen 272 B Flash), hoch für B als Teil des Prototyps, C nach Urteil |
| **Analyse** | [SHROOM-SYMBOLE.md](../SHROOM-SYMBOLE.md) · [Textinventur](../flash/061-symbole/texte.tsv) |

## Ziel

Speicher zurückgewinnen und zugleich die Grundlage für eine Bedienung ohne Lesen legen. **Teil A** ändert kein einziges Pixel. **Teil B** zeigt HeiaH die Bildsprache im Browser. **Teil C** baut nur das ein, was HeiaH dort freigibt.

## Kontext bei Auftragserstellung

- Standard 0.4.63: 10.224 B Flash frei (2.032 B über 8 KiB), 11.024 B SRAM frei (2.832 B über 8 KiB). Der ursprüngliche Grafikplan (2.304 B Flash) überschreitet das um 272 B.
- 0.4.62 hat statt Teil A gemeinsame UI-Aufrufe umgesetzt (+2.724 B Flash). S0, S1 und S3 sind auf 0.4.63 weiterhin offen: vier Bitmap-Routinen, `DONE[]`/`UNDOABLE[]`-Präfixvergleiche in `say_as` (ui.c), Tastennamen als Text.
- ~28 KB sichtbare Texte, davon ~14 KB im SRAM (`.data.shroom_text`, UPKR). Ein dort entferntes Byte spart 1 B SRAM und ~0,48 B Flash (Verhältnis aus 0.4.50).
- Vier getrennte Bitmap-Formate und Zeichenschleifen: `kit_icon` (9×7), `home_glyph` (7×7), `start_icon` (13×13), `draw_home_map.marks` (7×7). Zwei 7×7-Bitmaps sind identisch.
- Die Ringflug-Animation ist seit 0.4.34 entfernt. Es gibt keine Einzelbild-Animationen mehr.
- Seit 0.4.58/0.4.60 keine weiteren Tabellen ins RAM (Review 0.4.60, M1).

## Aufgaben

Jeden Schritt einzeln messen und committen: App-Bytes, Flash frei, SRAM frei sowie die Füllung von `UI_TEXT_LIMIT`. **Jeden Text-Schritt zweimal messen**: einmal mit unverändertem `UI_TEXT_LIMIT` und einmal mit um den SRAM-Gewinn gesenktem Limit. Sonst wandern still andere Texte ins SRAM nach und der Gewinn erscheint nur als Flash. Einen Schritt ohne Gewinn zurücknehmen.

### Teil A · bildgleich (vor der Grafik in 0.4.64)

1. **S0 Ein Symbolsatz.** Neue Datei `app/shroom_icons.c` mit einem Atlas (1 Bit, zeilenweise, je Symbol Breite/Höhe im Kopf) und `ico(id, x, y, zoom, ink)`. `kit_icon`, `home_glyph` (inkl. Schloss und Transport), `start_icon` und die Marken der HOME-Karte darauf umstellen. Identische Bitmaps nur einmal speichern. Schätzung −150 … −300 B Flash, SRAM 0.
2. **S1 Stufe 1 Tastenkappen als Token.** Tastennamen in Texten (WHITE, BLACK, SEL, SELECT, HOME, PLAY, REC, OCT, ALGO, SEQ, PRESET(S), KNOB n, KNOBS, KEY(S), ARP, EDIT …) als ein Byte `0x80 + id`. `bot_part`, `segs`, `page_text` und `sp_text` lösen das Token über die vorhandenen Wörter (`CTL_WORD`) auf. Bild und gesprochener Text bleiben **bytegleich**. Ein Generator- oder Makroweg ist besser als Handarbeit in 336 Literalen, etwa `K_WHITE "add steps"` mit `#define K_WHITE "\x81"`. Schätzung −300 … −600 B Flash, −800 … −900 B SRAM.
3. **S3 Meldungsart als Code.** `say_k(kind, a, b)` mit `AL_DONE`, `AL_UNDO`, `AL_REDO`, `AL_INFO`, `AL_NO` und dem Undo-Hinweis als Flag. Die Präfixvergleiche mit `DONE[]` und `UNDOABLE[]` in `say_as` entfallen. Anzeige unverändert. Schätzung −150 … −300 B Flash, −100 … −150 B SRAM.

### Teil B · im 0.4.64-Designprototyp (keine Firmware)

HeiaH und Codex bauen 0.4.64 zuerst als interaktiven Vorher-Nachher-Prototyp aus den 47 Bedienwegen und 201 Displayaufnahmen. Teil B ist ein Kapitel dieses Prototyps, keine eigene Probe. Prototyp, Atlas und Entscheidungen liegen als Dateien unter `docs/ux/064/` auf GitHub.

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

- [ ] Teil A: alle Host-Bildschirmbilder bytegleich zu 0.4.63 (außer der bekannten Lastanzeige)
- [ ] Teil A: Screenreader-Ausgabe (`sp_msg`/`sp_text`) für alle Szenarien textgleich zu 0.4.63
- [ ] Alle 1.603 DSP-Fingerabdrücke bitgleich, Projektvergleich 0.4.63 gegen neu bytegleich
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
python3 docs/navigation/063/projects.py PFAD_ZUM_0463_HOST PFAD_ZUM_NEUEN_HOST
# Textinventur wiederholen (ELF aus dem Gerätebuild):
python3 docs/flash/061-symbole/text_scan.py app/build/loom.elf > /tmp/str.txt
```

**Am FM-1 (HeiaH)**

1. Teil A: Kaltstart, HOME-Karte, Startbildschirm, Drum-Seite, eine Meldung mit Undo-Hinweis. Alles sieht aus wie in 0.4.63.
2. Teil C: jede Fußzeile einmal ohne Lesen bedienen. Große Schrift einschalten und dieselben Seiten ansehen.

## Flash/RAM-Budget

| | Erlaubt | Vorher (0.4.61) | Nachher |
|---|---|---|---|
| Flash Standard | nur Gewinn | 10.224 B frei (0.4.63) | |
| SRAM Standard | nur Gewinn | 11.024 B frei (0.4.63) | |
| Flash m-card | nur Gewinn | (nachmessen) | |
| SRAM m-card | nur Gewinn | (nachmessen) | |

Teil C darf einzelne Symbole kosten, wenn derselbe Commit mehr Text entfernt. Mindestens 8 KiB Flash- und SRAM-Reserve bleiben frei.

## Prüfliste für den 0.4.64-Prototyp (Claude, 21.12.2026)

Jeder Bildschirm im Vorher-Nachher-Vergleich wird an denselben sechs Fragen gemessen. Eine Antwort pro Frage muss ohne Lesen eines Satzes sichtbar sein.

| Frage | Wo die Antwort stehen soll |
|---|---|
| Wo bin ich? | Kopfzeile: Bereichssymbol + Seitenname |
| Welches Instrument spiele ich? | Spurfarbe + T-Nummer, im Spielmodus zusätzlich hell markiert (siehe Review 0.4.63, N2) |
| Was kann ich hier machen? | Tastenlicht schwach = möglich, Fußzeile mit Tastensymbol |
| Was passiert bei dieser Taste? | Symbol auf dem Ziel im Display, gleiches Licht auf der Taste |
| Wie komme ich zurück? | Immer HOME + W1, im Display mit Zurück-Symbol |
| Wie komme ich musikalisch weiter? | Ein vorgemerktes Ziel pulsiert (höchstens eines je Bildschirm) |

Lichtsprache (HeiaH, 21.12.2026, ergänzt 879ae52 um „kurz aufleuchten“): aus = nicht verfügbar, schwach = möglich, mittel = mit Inhalt, hell = ausgewählt, pulsierend = vorgemerkt, kurz aufleuchten = erfolgreich. Pulsieren und Blinken laufen im Beat bzw. Takt. Der Prototyp zeigt die Tabelle einmal und jede Seite verweist darauf. Abweichungen im heutigen `leds()` als eigene Liste aufführen.

Jedes neue Element im Prototyp trägt eine Byte-Schätzung (Symbol, Code, Text gespart). Am Ende steht eine Summe gegen 2.032 B Flash über der Reserve plus das, was Teil A gemessen gewinnt.

## Rückfragen

_R1 · Claude, 21.12.2026:_ Soll ein SRAM-Gewinn aus Teil A im SRAM bleiben (Limit senken) oder als Flash-Gewinn nachrutschen (Limit lassen)? Vorschlag: Limit lassen, solange Flash knapper ist.
_Antwort (HeiaH):_ …

## Ergebnis

## Abnahme
