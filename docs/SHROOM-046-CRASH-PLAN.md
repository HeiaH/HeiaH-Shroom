# Startabsturz von 0.4.6 eingrenzen · Flash-Plan

**Ziel:** herausfinden, welche Änderung zwischen 0.4.4 und 0.4.6 den Start mit `resources stopped` auslöst. 0.4.7b
läuft, weil es Compileroptionen, Schriftzugriff und Performance-Code von 0.4.4 zurückholt. Die Ursache ist aber
nicht bewiesen. Kommt eine der Änderungen später wieder (z. B. weil der Flash knapp wird), kann der Absturz
zurückkommen.

## Was bekannt ist

| Build | Commit | Ergebnis am FM-1 |
|---|---|---|
| 0.4.4 | 1bab71a | läuft |
| 0.4.5 | e92c6fb | nicht belegt |
| 0.4.6 · Build 40BB184E | 4ca463c | `resources stopped`, 4 Crash-Einträge, Rücksprung 02033F94 in `loom_adv` (Hinweiszeile), 0204291A in `bot_line` |
| 0.4.7 · Build 988B9FA3 | 5ced83c | nicht belegt |
| 0.4.7b · Build 1EB4B116 | 3c19454 | läuft |

0.4.5 (e92c6fb) hat vier Dinge geändert, die 0.4.7b wieder auf den Stand von 0.4.4 zurückgesetzt hat. Jede davon
ist ein Verdächtiger:

| Verdacht | Was | Dateien |
|---|---|---|
| **A** Compiler | zusätzliche Outliner- und Tail-Merge-Optionen (`-machine-outliner-reruns=2`, `-outliner-leaf-descendants`, `-tail-merge-threshold=1000`, `-tail-merge-size=2`) | `build.sh` |
| **B** Schrift | Zeichenmaße gepackt (`loom_font_t` ein Feld weniger, Bitfelder), Zugriff in `loom_adv` | `tools/gen_font.py`, `app/gfx_loom.c`, Schrift-Tabellen in `app/pages.c` |
| **C** Größen-Optimierung | `app/performance.c` und `app/midicc.c` zusätzlich auf `minsize` und Outliner | `tools/size_fns.py` |
| **D** Performance | Live-Offsets pro Ziel | `app/performance.c` |

Die Crash-Adresse in `loom_adv` spricht für **B** oder für **A** (der Outliner zerlegt genau solche Funktionen).
Bewiesen ist keins von beiden.

## Vorgehen

Jeder Testbuild ist **0.4.7b plus genau ein Verdächtiger**. Stürzt er ab, ist der Verdächtige gefunden. Läuft er,
ist er entlastet. Reihenfolge nach Wahrscheinlichkeit: A, B, C, D. Hört auf, sobald ein Build abstürzt; dann den
Absturz einmal mit demselben Build wiederholen, um Zufall auszuschließen.

Läuft keiner der vier einzeln, zum Schluss **alle vier zusammen** (entspricht 0.4.5/0.4.6). Stürzt nur die
Kombination ab, liegt es am Zusammenspiel, meist am Speicherlayout; dann zwei-und-zwei weiter halbieren.

Jeder Testbuild bekommt eine eigene Version, damit Startbild, Paketkennung und Crash-Einträge eindeutig sind
(`docs/SHROOM-BUILDS.md`, braucht #12):

| Schritt | Version | Inhalt | Branch |
|---|---|---|---|
| 1 | 0.4.8 | 0.4.7b + A | `crash/a-compiler` |
| 2 | 0.4.9 | 0.4.7b + B | `crash/b-font` |
| 3 | 0.4.10 | 0.4.7b + C | `crash/c-sizefns` |
| 4 | 0.4.11 | 0.4.7b + D | `crash/d-performance` |
| 5 | 0.4.12 | 0.4.7b + A + B + C + D | `crash/all` |

Die nächste reguläre Version ist danach 0.4.13.

### Branches anlegen (Claude oder Codex, nicht am Gerät)

Basis ist `shroom-next` mit dem Stand von 0.4.7b. A, C und D lassen sich direkt aus e92c6fb übernehmen:

```sh
git checkout -b crash/a-compiler origin/shroom-next
git diff 1bab71a e92c6fb -- build.sh | git apply
echo 0.4.8 > SHROOM_VERSION
git commit -am "crash test A: 0.4.5 compiler options on 0.4.7b"

git checkout -b crash/c-sizefns origin/shroom-next
git diff 1bab71a e92c6fb -- tools/size_fns.py | git apply
echo 0.4.10 > SHROOM_VERSION
git commit -am "crash test C: 0.4.5 size_fns files on 0.4.7b"

git checkout -b crash/d-performance origin/shroom-next
git diff 1bab71a e92c6fb -- app/performance.c | git apply
echo 0.4.11 > SHROOM_VERSION
git commit -am "crash test D: 0.4.5 performance offsets on 0.4.7b"
```

**B** lässt sich nicht direkt anwenden, weil 0.4.7b `tools/gen_font.py` danach weiter geändert hat (Schriftgröße M
aus L skaliert). B muss von Hand portiert werden: die gepackten Zeichenmaße aus e92c6fb
(`git diff 1bab71a e92c6fb -- tools/gen_font.py app/gfx_loom.c app/pages.c`) auf den heutigen Stand übertragen.
`tests/host/shroom_font.py` muss danach grün sein. `tests/host/shroom_boot_check.sh` meldet A absichtlich als
Fehler; für Branch A ist das erwartet.

Die `.fwsc` baut die CI: auf GitHub unter **Actions → Build and attest firmware → Run workflow** den Branch wählen.
Nach dem Lauf unter **Artifacts → packages** die Datei `build/release-assets/loom.fwsc` herunterladen. Die Build-ID
steht im Log des Schritts „Build“ in der Zeile `build XXXXXXXX`.

### Pro Build am FM-1 (HeiaH)

1. Backup der Projekte. 0.4.7b-Datei für den Rückweg bereithalten.
2. Crash-Verlauf leeren: `python3 base/tools/fm1_remote.py crashes --clear`.
3. Testbuild installieren. Startbild prüfen: richtige Version und Build-ID.
4. Warten bis `resources done` oder `resources stopped`. Ergebnis notieren.
5. Fünf Kaltstarts (abwechselnd mit und ohne USB), nach jedem 1 Minute warten. Danach Seiten mit Hinweiszeilen
   durchblättern (Steps, GLO, Settings), auch mit großer Schrift.
6. Crash-Verlauf lesen: `python3 base/tools/fm1_remote.py crashes --elf <loom.elf des Builds>`. Ausgabe sichern.
7. Ergebnis eintragen (Tabelle unten und `docs/SHROOM-BUILDS.md`), dann zurück auf 0.4.7b oder weiter zum
   nächsten Schritt.

Etwa 20 bis 30 Minuten pro Build.

## Ergebnisse

| Schritt | Version | Build-ID | Ressourcen | Kaltstarts ok | Crash-Einträge | Notiz |
|---|---|---|---|---|---|---|
| 1 · A | 0.4.8 | | | /5 | | |
| 2 · B | 0.4.9 | | | /5 | | |
| 3 · C | 0.4.10 | | | /5 | | |
| 4 · D | 0.4.11 | | | /5 | | |
| 5 · alle | 0.4.12 | | | /5 | | |

## Danach

- Schuldigen gefunden: im Code dauerhaft ausschließen und einen Test ergänzen. Für A prüft
  `tests/host/shroom_boot_check.sh` die Compileroptionen schon, ein Schritt in der PR-Prüfung wäre die feste Sperre.
- Nichts reproduziert: Ergebnis festhalten. 0.4.7b bleibt die Basis, und die vier Änderungen kommen nur einzeln
  mit Hardwaretest zurück.
