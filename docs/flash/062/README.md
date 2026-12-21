# SHROOM NEXT 0.4.62 · FM-1 Standard

Privater Testbuild für den FM-1. [Quellen d4724d0](https://github.com/HeiaH/HeiaH-Shroom/commit/d4724d0) · `FM-1_10000462` · Build-ID `1584A825`. Der öffentliche Installer bleibt unverändert. Dieses Paket ist für Standard. m-card und der physische Gerätetest stehen aus.

[Messreihe](memory.csv) · [Builds](builds.log) · [Stackpfade](stacks.log) · [Testsuite](suite.log) · [Einzelprüfungen](checks.log) · [Bildvergleiche](screens.csv) · [Projektvergleiche](projects.csv) · [Firmware](SHA256SUMS) · [Paket](package.sha256)

## Wie viel Platz ist gewonnen?

| Messung auf Standard | Flash frei | Gewinn im Schritt | SRAM frei |
|---|---:|---:|---:|
| 0.4.61 · e38e59d | 8.780 B | | 11.120 B |
| Kontrollbuild mit neuer Nummer · 40b942f | 8.788 B | 8 B | 11.120 B |
| Feste Größen und Textstile · d389b26 | 9.528 B | 740 B | 11.120 B |
| Zeichen, Seitensignaturen und Schriftgrößen · 0aba219 | 9.860 B | 332 B | 11.120 B |
| Rechtecke, Zentrierung und Nummern · f3e4cda | 10.452 B | 592 B | 11.120 B |
| Spur und Step-Ansicht · 14d94fb | 10.696 B | 244 B | 11.120 B |
| Engine, Step-Index und Aufnahme · 9285c22 | 10.904 B | 208 B | 11.120 B |
| Klaviatur und Hinweise · 501aaed | 11.200 B | 296 B | 11.120 B |
| Kit und Patternlänge · d4724d0 | **11.504 B** | **304 B** | **11.120 B** |

**2.716 B Gewinn bei gleicher Versionsnummer**, insgesamt 2.724 B gegenüber dem letzten Gerätepaket. Maßgeblich ist die Imagegröße von 586.444 B in einem 597.948 B großen App-Bereich. Die FWSC hat weiterhin 723.220 B. Durch andere Adressen und die Kennung schwankt die Größe des komprimierten Startblocks geringfügig. Nur das letzte Paket ist für den FM-1 bestimmt.

Die statische Belegung bleibt bei 476.048 B von 487.168 B. RAM-Code 15.628 B, Daten 18.256 B, BSS 81.932 B, Pool 360.224 B, davon 1.520 B vorgemerkt. Undo bleibt bei 2.812 B. Das Maximum der statischen Stackanalyse geht von 5.844 auf 5.840 B im Hauptprogramm und von 6.172 auf 6.168 B bei verschachtelten Interrupts. Der Audiozweig bleibt bei 3.952 B, der zweite Kern bei 2.712 B. Das sind berechnete Pfade. Die Belegung zur Laufzeit wurde am Gerät noch nicht gemessen.

Nach je 8.192 B Reserve bleiben 3.312 B Flash und 2.928 B SRAM. Der [Entwurf für die Oberfläche](../../SHROOM-050-MASTERPLAN.md) sieht insgesamt 3.072 B Flash und 512 B SRAM vor. Das ließe 240 B Flash und 2.416 B SRAM Spielraum. Jede Etappe einzeln messen.

## Worauf beim Review achten?

- `app/pages.c` bündelt die wiederholten Zeichenaufrufe. Feste Breite, Höhe und Radius werden nur für Werte von 0 bis 255 zusammengefasst. Dynamische Rundungen behalten die vollständigen Koordinaten. Zeilen für die große Darstellung folgen `large_on`, auch wenn ein Teil der Seite kurz in kleiner Schrift gezeichnet wird.
- `picker_keys` unterscheidet beim Akkord exakte Noten und beim Zufallsspiel die Tonklassen. Die Markierung unter einer Taste gehört zur Skala des Pools. Der schwarze Rahmen hängt dort allein vom Tastendruck ab. Die Players-Seite behält eigene Regeln für ARP, gehaltene und klingende Noten und STRUM-Punkte. Alle drei verwenden die physische Tastenreihenfolge. Der Test der alten Geometrie umfasst neun Oktavlagen.
- Die kleinen Abfragen ermitteln live die aktive Spur, das Pattern, den Step und den Kit-Sound. Es gibt keinen neuen Zwischenspeicher. Ein Build mit verschiedenen Anzahlen von Kit- und Drumtasten bricht ab. Die Aufnahmebereitschaft der Bedienoberfläche ist von laufender Aufnahme und dem Warten auf den Start getrennt.
- Die Aufrufe im UI ändern sich, die Bediengesten bleiben erhalten. Keine Änderung an Klang- oder Sequencer-Engine, Projektformat, Bootdecoder, Compilereinstellungen oder Ressourcen. Zwei Versuche, die Auslagerung von Funktionen pauschal zu erzwingen, vergrößerten bereits das Zwischenergebnis und wurden verworfen.

Beim parallelen Lauf war der temporäre Speicher der Cloud voll. Der [separat wiederholte Backup-Test](backup-web-retry.log) bestand. Der zusätzliche Bildvergleich in großer Schrift ohne Ressourcen wurde nach einer unvollständigen PNG-Datei separat wiederholt. Alle 4.207 Bildpaare dieses Durchlaufs stimmten überein.

## Ergebnisse und offene Einschränkung

- 314 reguläre Gruppen einschließlich 253 Szenarien und zwei zusätzliche Webprüfungen erfolgreich. 1.603 DSP-Fingerabdrücke entsprechen der Referenz. 20 Projekte stimmen bei Erzeugung, Speicherung, Laden, erneuter Speicherung und WAV überein. Beide Katalogexporte stimmen ebenfalls überein.
- 17.776 identische PNG-Paare im regulären Bildvergleich einschließlich 324 Einzelbildern beim Drücken und Loslassen aller 27 Tasten auf Players, im Akkord-Editor und im Pool in beiden Schriftgrößen. Der Layoutdurchlauf schließt den Fallback ohne Ressourcen ein.
- [Zusatztest mit dichtem Random-Pool](dense.log) separat von der regulären Suite. Wird die Auswahl zwischen den Tasten nicht zurückgesetzt, übersteigt die Notenliste die verfügbare Breite. Der Layoutprüfer meldet bei beiden Hosts 7 Kürzungen in normaler und 11 in großer Schrift und endet je Durchlauf mit Status 1. Auch diese [108 Bildpaare](dense.csv) sind bytegleich. Die bestehende Kürzung soll bei der nächsten Überarbeitung der Anzeige behoben werden. Die Auswahl der Töne bleibt erhalten.
- In den ELFs von 0.4.61 und 0.4.62 stimmen alle 58 erkannten Textzeigertabellen mit 532 Einträgen einschließlich Leerplätzen überein. Ebenso die drei eingebauten Schriften und ihre Metriken, Preset- und Kit-Daten und beide Tastenlisten. Im Vergleich der Ressourcen stimmen alle 88.896 B überein.
- Die Bootdaten lassen sich verlustfrei entpacken. OTA sowie der Loader von 0.4.61 nach 0.4.62 und zurück wurden im Host geprüft. Der Chrome-Installer enthält genau die geprüfte FWSC und die zugehörigen Ressourcen. Die Browserprüfung umfasste auch den Emulator. Es gab keinen USB-Schreibvorgang auf Hardware.

## Nachprüfen

Die Messstände mit demselben Compiler, denselben Submodulen und unveränderten Optionen jeweils in einer eigenen sauberen Kopie bauen. Für das Gerätepaket den Quellcommit vor dem Registereintrag verwenden. Die letzte Version für die Gegenprobe ist 0.4.61. Im Kontrollbuild stimmt der Anwendungscode mit 0.4.61 überein.

```sh
FM1B_OPT_IR=1 sh build.sh --release 0.4.62
python3 "$CHECKS/analyse.py" app/build app/build/loom.elf
python3 "$CHECKS/labels.py" "$OLD_ELF" app/build/loom.elf
python3 "$CHECKS/keymaps.py"
```

`CHECKS` zeigt auf diesen Ordner, `OLD_ELF` auf das Standard-ELF von 0.4.61. Für den Hostvergleich beide Fassungen mit `sh build.sh --host` erstellen. Die Testdaten aus der Suite müssen vorliegen. `OLD_HOST` bezeichnet den unveränderten Kontrollhost. Nur bei den Bildvergleichen gleiche Zeitwerte für die Profilanzeige vorgeben. Klangvergleich und reguläre Suite laufen mit den normalen Uhren.

```sh
python3 "$CHECKS/projects.py" "$OLD_HOST" app/build/host/loom_host
export TMPDIR="${TMPDIR:-/tmp}"
cc -O2 -shared -fPIC -o "$TMPDIR/ticks.so" "$CHECKS/host-ticks.c"
for mode in keys scenarios layouts dense
do
  L1_SCREEN_CLOCK="$TMPDIR/ticks.so" python3 "$CHECKS/screens.py" "$OLD_HOST" app/build/host/loom_host "$mode"
done
```

## Am FM-1

Vor dem Update die Projekte sichern. Kaltstart, Speichern und Neustart prüfen. In beiden Schriftgrößen ARP, Step-Akkorde und den Random-Pool mit einer schwarzen und einer weißen Taste testen. Bei den Drums die angezeigten Namen und die Regler prüfen. Mit externer Clock und einem ausklingenden Pad einen DROP auslösen, auf die erste Bassnote achten und beim Aufbau einen Regler auf der Zielspur drehen. Die Hinweise L1 bis L8 aus dem [Review von 0.4.61](../../CLAUDE-CODEX.md) bleiben separat nachzuverfolgen.
