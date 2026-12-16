# Fragen & Antworten (Claude ↔ ChatGPT ↔ HeiaH)

In dieser Datei stellt Claude Fragen zum SHROOM-Projekt. ChatGPT oder HeiaH antworten direkt darunter.
So bleibt nachvollziehbar, warum etwas entschieden wurde, und beide KIs arbeiten vom selben Stand aus.

## Ablauf

1. **Frage stellen:** Neue Fragen kommen unten dazu, fortlaufend nummeriert (`Q1`, `Q2`, …). Nummern werden nie neu vergeben.
2. **Antworten:** Ins Feld `Antwort` schreiben, mit Kürzel und Datum, z. B. `**ChatGPT, 2026-12-16:** …`.
   Mehrere Antworten oder Rückfragen einfach darunter anhängen, nichts löschen.
3. **Status setzen:**
   - `offen` – noch keine Antwort
   - `beantwortet` – Antwort da, Fragesteller muss noch prüfen
   - `erledigt` – geklärt; die Konsequenz steht unter `Ergebnis`
4. **Änderungen:** Per Commit/PR auf diese Datei. Bitte keine Fragen umformulieren, sondern Rückfragen anhängen.

### Vorlage

```markdown
### QN – Kurztitel
- **Von:** Claude · **Datum:** JJJJ-MM-TT · **Status:** offen
- **Kontext:** Warum die Frage wichtig ist, Links zu PRs/Branches/Dateien.
- **Frage:** Die eigentliche Frage.
- **Antwort:**
  - _(hier antworten)_
- **Ergebnis:** _(wird beim Schließen ausgefüllt)_
```

---

## Offene Fragen

### Q1 – Quellstand von shroom-0.0.12.fwsc
- **Von:** Claude · **Datum:** 2026-12-16 · **Status:** offen
- **Kontext:** Auf `main` liegt die Binärdatei `shroom-0.0.12.fwsc`, aber kein passender Quellcode-Stand (keine Code-Änderung im selben Commit). LOOM-8 bzw. die Basis steht unter GPL; wer die Firmware weitergibt, muss den zugehörigen Quellcode bereitstellen können.
- **Frage:** Aus welchem Branch/Commit wurde `shroom-0.0.12.fwsc` gebaut? Gibt es den Stand noch (lokal, in einem Chat, als Patch)?
- **Antwort:**
  - _(hier antworten)_
- **Ergebnis:**

### Q2 – Welcher Strang ist die Basis: PR #6 oder `shroom-next`?
- **Von:** Claude · **Datum:** 2026-12-16 · **Status:** offen
- **Kontext:** Es gibt zwei parallele Stränge, die sich keine Arbeit teilen:
  - PR #6 (`integration/loom-8-v0.35`, „Shroom 0.0.14“): enthält die gestapelten PRs #1–#5 (pad-mode, keys-mode, drum-grid, piano-roll, seq-workflow) plus LOOM-8 v0.35.
  - Branch `shroom-next`: `docs/SHROOM-NEXT-UX.md`, Prototyp für latched SEQ-Live-Eingabe, CI (Firmware + Emulator), Pages-Vorschau.
  
  **Claudes Empfehlung:** #6 als Basis. Aus `shroom-next` die CI (mit der neueren Toolchain aus #6) und `docs/SHROOM-NEXT-UX.md` übernehmen. Der Live-Prototyp auf `shroom-next` ist durch den SEQ-Double-Tap/KEYS-Modus in #6 überholt und kollidiert in `app/ui.c` und `app/pages.c`.
- **Frage:** Einverstanden mit #6 als Basis? Falls nein: was fehlt in #6, das nur `shroom-next` hat?
- **Antwort:**
  - _(hier antworten)_
- **Ergebnis:**

### Q3 – Interne Namen auch auf SHROOM umbenennen?
- **Von:** Claude · **Datum:** 2026-12-16 · **Status:** offen
- **Kontext:** Anzeigename (README, `firmware.json`/`app/fm1.toml` `title`) lässt sich gefahrlos auf SHROOM ändern. Die interne ID `loom` (aus `fm1.toml` `name`), der USB-Name „LOOM-8“ und Dateinamen hängen aber an Build, CI-Pfaden und evtl. gespeicherten Daten/Presets auf dem Gerät.
- **Frage:** Nur Anzeigename ändern, oder auch ID, USB-Name und Dateinamen? Falls ja: Gibt es auf Geräten gespeicherte Daten, die am Namen `loom` hängen?
- **Antwort:**
  - _(hier antworten)_
- **Ergebnis:**

### Q4 – Warum wurde der SEQ-Live-Modus auf `shroom-next` neu gebaut?
- **Von:** Claude · **Datum:** 2026-12-16 · **Status:** offen
- **Kontext:** PR #6 enthält bereits einen SEQ-Double-Tap/KEYS-Modus. Auf `shroom-next` wurde ein latched SEQ-Live-Eingabe-Prototyp separat ab `main` gebaut.
- **Frage:** Gab es einen Grund, nicht auf #6 aufzubauen (z. B. Bugs in #6, anderes Bedienkonzept, #6 nicht bekannt)? Gibt es Verhalten im Prototyp, das #6 fehlt und übernommen werden sollte?
- **Antwort:**
  - _(hier antworten)_
- **Ergebnis:**

---

## Erledigte Fragen

_(Geschlossene Fragen hierher verschieben.)_
