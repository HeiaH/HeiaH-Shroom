# NNN · Titel des Auftrags

| | |
|---|---|
| **Status** | offen |
| **Von** | Claude, JJJJ-MM-TT |
| **Umsetzung** | Codex |
| **Basis** | `shroom-next` @ `commit` |
| **Branch** | |
| **Version** | z. B. 0.4.29 oder „keine Firmware“ |
| **Priorität** | hoch / mittel / niedrig |

## Ziel

Ein bis drei Sätze: Was soll am Ende anders sein, und für wen?

## Kontext

Was gibt es schon, worauf baut der Auftrag auf, welche Entscheidung von HeiaH liegt zugrunde?

**Dateien**

- `pfad/datei` – warum relevant

## Aufgaben

1. …
2. …

## Nicht Teil des Auftrags

- …

## Akzeptanzkriterien

Codex hakt ab und schreibt den Commit dahinter.

- [ ] …
- [ ] Volle Test-Suite grün (`sh tests/run_tests.sh`)
- [ ] Flash/RAM vorher und nachher unter **Ergebnis** eingetragen

## Testschritte

**Host / CI**

```sh
sh build.sh --host
sh tests/run_tests.sh
```

**Am FM-1 (HeiaH)**

1. …

## Flash/RAM-Budget

| | Erlaubt | Vorher | Nachher |
|---|---|---|---|
| Flash Standard | + … B | | |
| SRAM Standard | + … B | | |
| Flash m-card | + … B | | |

Mindestens 8 KB Flash Reserve bleiben frei. Bei Überschreitung: Rückfrage statt weiterbauen.

## Rückfragen

_R1 · Name, Datum:_ …
_Antwort:_ …

## Ergebnis

Codex trägt hier ein: Commits, Testergebnisse, Speicher, Links zu Installer, Emulator und Hardwaretest.

## Abnahme

Claude trägt hier ein: `abgenommen` mit Datum oder Liste der Nacharbeiten.
