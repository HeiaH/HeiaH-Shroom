# 008 · Sekundärdominanten im Builder-Format

| | |
|---|---|
| **Status** | Vorschlag · Einplanung nach Messregel (unten) |
| **Von** | Claude, 2026-12-20, nach HeiaH: „Sekundärdominanten sind mir sehr wichtig“ |
| **Umsetzung** | Codex · Review: Claude · Hörurteil und Gerätetest: HeiaH |
| **Basis** | `shroom-next` nach dem verlustfreien Speicher-Build und HARMONIZE ([007](007-harmonize.md)) |

## Ergebnis der Prüfung: Das Format muss nicht wachsen

Ein Builder-Block `hm_block_t` speichert bis zu acht Stufen als 4-Bit-Werte in `degrees`. Benutzt werden heute nur 0 (Pause) und 1–8 (Stufe I–VII und I oben). `hm_valid()` lehnt jeden Wert über 8 ab. **Die Werte 9–15 sind also frei** und waren in keinem gespeicherten Projekt je erlaubt.

Vorschlag für die Belegung, jeweils als Dominantseptakkord eine Quinte über dem Ziel:

| Wert | Bedeutung | in C-Dur | in a-Moll |
|---:|---|---|---|
| 9 | V/ii | A7 → Dm | – (V/iv: A7 → Dm) |
| 10 | V/iii | B7 → Em | – (V/v: B7 → Em) |
| 11 | V/IV | C7 → F | – (V/VI: C7 → F) |
| 12 | V/V | D7 → G | – (V/VII: D7 → G) |
| 13 | V/vi | E7 → Am | **V/i: E7 → Am** |
| 14, 15 | frei für später (z. B. ♭VII oder iv aus Moll) | | |

Moll nutzt dieselben Werte, weil `hm_chord()` natürliches Moll über die parallele Dur-Tonart abbildet. Damit ist die wichtigste Moll-Dominante E7 → Am automatisch dabei.

**Farbe (Vorschlag):** Mit `color` 3 und 5 (SOUL) wird eine Sekundärdominante zu einem Ziel in Moll zu 7♭9, also A7♭9 → Dm, das Beispiel aus HeiaHs JAZZ-Zeile. Zu einem Ziel in Dur wird sie zu 13. Mit `color 4` (OPEN) bleibt sie 7sus4.

## Kompatibilität

- **Alte Projekte auf neuer Firmware:** unverändert. Sie enthalten keine Werte über 8. Blockgröße, HC02, HB01, HS01 und HG01 bleiben gleich. Der Projektvergleich muss bytegleich sein.
- **Neue Projekte auf alter Firmware (Downgrade):** Eine alte Firmware verwirft beim Laden eine Scene-Phrase mit Sekundärdominante (`proj.local[j]` wird leer) und bei der Projektkette sogar die ganze Kette (`count = 0`). Musik geht dabei nicht verloren, nur die Harmonie dieser Scene. Das im Handbuch und im Changelog nennen. Mit der Speicherung ändert sich nichts.

## Kosten, geschätzt

| Teil | Flash |
|---|---:|
| `hm_valid` auf 13 erweitern, `hm_chord` für Werte 9–13 | 60–100 B |
| Anzeige „A7“ bzw. „V/ii“ in Builder und Harmony | 0–80 B |
| Eingabe am Gerät im Builder (Geste siehe unten) | 100–250 B |
| HARMONIZE: TURN wertet zusätzlich fünf Dominanten, mit Strafe, wenn das Ziel nicht folgt | 150–250 B |
| **Summe** | **≈ 350–650 B**, SRAM 0 B, Projektgröße unverändert |

## Einplanung (HeiaH, 20.12.2026)

Nach dem verlustfreien Speicher-Build, der Scorer-Tabelle und den drei HARMONIZE-Korrekturen neu messen. **Bleiben mindestens 1.000 B über der 8-KiB-Reserve, kommt 008 direkt in 0.4.56** und TURN bekommt echte Zwischendominanten. Sonst folgt 008 als eigene Version direkt nach 0.4.56. Kein Feature-Flag (HeiaH: kein LITE/FULL).

## Offene Bedienfrage (HeiaH)

Zweiter Vorschlag (ChatGPT, von HeiaH weitergegeben): kein neuer Griff, sondern ein Slot-Zyklus. Bei gehaltenem Platz schaltet ein Regler die Stufe von diatonisch auf „Dominante von“ weiter, PLAY hört, SEL übernimmt. Bis zur Übernahme Umriss, danach ausgefüllt. Der Builder kennt heute kein ALGO je Platz, nur Stufe halten + Platz tippen. Beide Varianten in der Browserprobe vergleichen.

### Erster Vorschlag (Claude)

Wie gibt man im Builder eine Sekundärdominante ein? Vorschlag Claude: **Stufe halten und zweimal auf den Platz tippen** schreibt „Dominante von dieser Stufe“, ein drittes Tippen nimmt sie wieder zurück. Dabei entsteht keine neue Haltezeit. Alternativ HOME + Stufe. Das vor der Umsetzung in einer Browserprobe vergleichen.

## Tests

- `hm_chord` für alle Werte 9–13 in Dur und Moll, mit jeder Farbe, gegen eine Tabelle.
- Laden und Speichern alter Projekte bytegleich, DSP-Fingerabdrücke gleich.
- Downgrade-Fall dokumentiert und mit dem 0.4.55-Host nachgestellt.
- HARMONIZE: C-A-F-G ergibt mit TURN eine Folge mit Zwischendominante, die sich auflöst. Keine Dominante ohne folgendes Ziel. In Moll erscheint E7 vor Am.
