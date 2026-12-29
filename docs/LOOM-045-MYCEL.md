# LOOM-8 v0.45 für MYCEL: geprüft und gemessen (2026-12-29)

Gebaut als Testversion MYCEL 0.11.2, auf einem echten FM-1 noch nicht gelaufen. Ausgang ist
MYCEL 0.11.1 (eb473cd), Quelle ist charlesvestal/fm1-loom bei 052be23 (v0.45).

## Platz (Probebauten)

| | m-card | Standard |
|---|---|---|
| Flash frei, 0.11.1 | 97.112 B | 84.036 B |
| Flash frei, 0.11.2 | 128.788 B | 111.020 B |
| Gewinn | +31.676 B | +26.984 B |
| RAM frei, 0.11.1 | 27.048 B | 27.016 B |
| RAM frei, 0.11.2 | 20.576 B | 20.640 B |

Das RAM sinkt um rund 6,4 KB, weil oft gebrauchter Code jetzt aus dem RAM läuft.

Einzeln gemessen (m-card): Rechenhilfe des Chips (copex, 68b855f) +10,7 KB,
Compiler-Einstellungen +8,5 KB. Der Rest kommt aus den Funktionslisten, den
kürzeren Klangroutinen und dem Code im RAM.

Der klassische SHROOM-Bau (ohne `--mycel`) baut auf diesem Stand ebenfalls. Er
bekommt den Code im RAM nicht, dafür reicht sein RAM nicht.

## Tempo

Am Simulator nicht messbar. LOOM nennt auf dem FM-1 im Mittel 50,6 auf 40,5 % Last
für 0bf8286 (ohne die weiteren Schritte). Was MYCEL gewinnt, zeigt nur das Gerät.

## Fehler, die auch in MYCEL steckten und hier behoben sind

1. Zwei abgebrochene Speichervorgänge hintereinander verlieren die Patterns
   (c856ac2, fm1-base e4c1633). Test `savecuts.xy`: vorher 5 Fehler, danach 0.
2. Ein Drum-Schlag kann ausfallen, wenn der Sample-Zwischenspeicher neu belegt wird (b5758ee).
3. Eine Note auf MIDI-Note 0 bleibt hängen (7c84074).
4. Nach einem MIDI-Sprung mitten in einen Takt kommt der nächste Takt oder die
   nächste Szene bis zu einen Takt zu spät (0471a0a).

## Weggelassen

- 1f11f41 (MIDI-Start wartet auf den ersten Takt der Clock) bricht `shroom_stop` und
  `spp`. Nach dem Code starten die Steps deshalb weiter einen Clock-Tick zu früh.
- Gepackte Texte und Schriften (22,5 KB in LOOM): verlangt einen großen Umbau von
  `pages.c`, für MYCEL nicht gemessen.
- Riser und Stille am Teil-Ende: MYCELs Song hat beides schon am vierten Knopf
  (nichts, Wirbel, Anstieg, beides, Stille). Neu wäre nur die wählbare Länge. LOOM
  bietet Stille über 1 oder 2 Schläge oder einen Takt, Riser über 1, 2 oder 4 Takte.

## Geprüft

- 1.603 Klangfälle bitgleich mit 0.11.1. Im Simulator ist copex aus, kleine
  Unterschiede am Gerät sind möglich.
- 41 von 41 MYCEL-Szenarien bestanden, Standard und m-card.
- Klassische Szenarien: 257 von 259 gleich. `guard` weicht ab, weil sein Test mit
  LOOM geändert wurde. `shroom_figure` wich einmal ab, drei Wiederholungen waren gleich.
- Alle 12 Gruppen der Einzeltests bestanden. Kartentests und `tests/baukasten/run.py`
  liefen auf einem fast fertigen Stand.

- Stapeltiefe, aus dem Bau gerechnet (`tests/baukasten/stack.py`, neu geschrieben, m-card):
  Hauptschleife 9.584 von 12.288 B, zweiter Kern 3.032 von 4.096 B, Interrupts
  6.528 von 7.936 B. In 0.11.1 waren es 10.188, 2.584 und 6.016 B.

**Nicht geprüft:** Klang, Last, Bluetooth und Speichern am FM-1.
