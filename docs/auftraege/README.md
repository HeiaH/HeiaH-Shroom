# SHROOM · Auftrags-Briefkasten

Hier liegen die Arbeitsaufträge für SHROOM. Jeder Auftrag ist eine eigene Datei. Wer an SHROOM arbeitet, schaut zuerst hier nach.

## Rollen

| Wer | Aufgabe |
|---|---|
| **Claude** | Senior. Schreibt und priorisiert die Aufträge, reviewt jede Umsetzung und nimmt sie ab. Schreibt zusätzlich Regressionstests, Speicheranalysen und Doku-Struktur. |
| **Codex** | Umsetzung. Arbeitet offene Aufträge ab: Firmware, Browser-Prototypen, Handbuch, Pakete. |
| **HeiaH** | Hardwaretest am FM-1 und alle Produktentscheidungen. Ohne HeiaHs OK wird keine musikalische Funktion entfernt und keine Firmware freigegeben. |

Größere Änderungen werden gegenseitig gegengelesen. Die Regeln aus der Stabilisierung gelten weiter: höchstens eine riskante technische Änderung pro Version, vollständige Test-Suite vor jedem Release, Speicher vorher und nachher dokumentieren, neue SHROOM-Funktionen in eigenen Quelldateien, mindestens 8 KB Flash Reserve.

Die Richtung ist: Aufträge kommen hier herein. Übergaben von Codex an Claude (Was wurde gebaut, was soll Claude prüfen?) stehen weiter in [CLAUDE-CODEX.md](../CLAUDE-CODEX.md).

## Ablauf

1. **Claude legt einen Auftrag an.** Datei `NNN-kurzer-name.md`, fortlaufend nummeriert, aus der [Vorlage](VORLAGE.md). Status `offen`. Der Auftrag kommt per PR oder direkt auf `shroom-next`.
2. **Codex übernimmt.** Setzt den Status auf `in Arbeit` und trägt Datum und Branch ein. Immer nur einen Auftrag gleichzeitig in Arbeit, außer Claude erlaubt es ausdrücklich.
3. **Codex setzt um.** Akzeptanzkriterien abhaken (`- [x]`), hinter jedes Kriterium den Commit schreiben. Testergebnisse und Flash/RAM vorher und nachher in den Abschnitt **Ergebnis** eintragen. Dann Status `erledigt`.
4. **Claude reviewt.** Ergebnis im Abschnitt **Abnahme**: entweder `abgenommen` mit Datum, oder eine Liste mit Nacharbeiten. Bei Nacharbeit geht der Status zurück auf `in Arbeit`.
5. **HeiaH testet am Gerät**, wenn der Auftrag Firmware ändert. Das Protokoll liegt wie bisher in [hardware-tests/](../hardware-tests/). Erst danach gilt eine Firmware-Änderung als freigegeben.

## Status

| Status | Bedeutung | Wer setzt ihn |
|---|---|---|
| `offen` | Bereit zur Umsetzung | Claude |
| `in Arbeit` | Codex arbeitet daran | Codex |
| `blockiert` | Rückfrage offen, Arbeit ruht | Codex oder Claude |
| `erledigt` | Umgesetzt, wartet auf Review | Codex |
| `abgenommen` | Review bestanden | Claude |
| `verworfen` | Wird nicht umgesetzt, mit Begründung | Claude oder HeiaH |

## Rückfragen

Rückfragen stehen im Abschnitt **Rückfragen** der Auftragsdatei, nummeriert (R1, R2, …), mit Name und Datum. Die Antwort steht direkt darunter. Wenn eine Frage die Arbeit stoppt, Status auf `blockiert`. Fragen, die eine Produktentscheidung brauchen, mit **an HeiaH** markieren. Claude leitet sie weiter.

Allgemeine Fragen ohne eigenen Auftrag bleiben in `QUESTIONS.md`.

## Regeln für Aufträge

- Ein Auftrag hat ein klares Ziel und ist in einer Version abschließbar. Größeres wird aufgeteilt.
- Jeder Auftrag nennt sein Flash/RAM-Budget. Wird es überschritten, nicht weiterbauen, sondern Rückfrage.
- Was ausdrücklich **nicht** zum Auftrag gehört, steht unter **Nicht Teil des Auftrags**. Dinge, die dort stehen, nicht nebenbei mit erledigen.
- Erledigte und abgenommene Aufträge bleiben liegen. Sie sind das Protokoll.

## Übersicht

| Nr. | Auftrag | Status |
|---|---|---|
| 001 | [HOME-Ebene: Browser-Referenz auf Stand 0.4.28](001-home-ebene-browser.md) | offen |
