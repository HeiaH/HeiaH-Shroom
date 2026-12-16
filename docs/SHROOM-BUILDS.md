# SHROOM · Builds und Kennungen

Jeder Build, der auf ein FM-1 geht, bekommt eine **eigene Paketkennung**. Die Kennung ist `FM-1_10` plus Major, Minor
und Patch mit je zwei Stellen (`--release 0.4.8` → `FM-1_10000408`). Ein Buchstabe oder Suffix wie `0.4.7b` oder
`-next` ändert die Kennung **nicht**. Deshalb melden 0.4.7 und 0.4.7b beide `FM-1_10000407`.

## Regeln

1. Die nächste Version steht in `SHROOM_VERSION` (nur `X.Y.Z`, keine Buchstaben).
2. `python3 tools/shroom_version.py check` lehnt ab, wenn die Kennung dieser Version unten schon vergeben ist.
   Die PR-Prüfung und `release.yml` führen das aus.
3. Nach einem Build für einen Hardwaretest: `python3 tools/shroom_version.py record BUILD_LOG "Notiz"`
   trägt Version, Kennung, Build-ID und Commit unten ein. Danach `SHROOM_VERSION` hochzählen.
4. Vorschau-Builds von `shroom-next` (CI) heißen `X.Y.Z-next` und tragen die Kennung der kommenden Version. Sie
   sind keine Hardware-Testbuilds und stehen nicht in der Tabelle.
5. Zur Diagnose am Gerät zählen Startbild, Paketkennung und Build-ID (`build XXXXXXXX` im Build-Log, in Crash-Einträgen).

## Bekannte Builds

| Version | Paketkennung | Build-ID | Commit | Variante | Notiz |
|---|---|---|---|---|---|
| 0.4.1 | FM-1_10000401 | 5737DC3C | f477226 | Standard | laut docs/SHROOM-041.md |
| 0.4.4 | FM-1_10000404 | – | 1bab71a | Standard | lief am Gerät, Referenz für 0.4.7b |
| 0.4.6 | FM-1_10000406 | 40BB184E | 4ca463c | Standard | Startabsturz `resources stopped`, siehe docs/SHROOM-047.md |
| 0.4.7 | FM-1_10000407 | 988B9FA3 | 5ced83c | Standard | Testbuild |
| 0.4.7b | FM-1_10000407 | 1EB4B116 | 3c19454 | Standard | läuft am Gerät; Kennung doppelt mit 0.4.7 |
