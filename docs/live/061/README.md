# SHROOM NEXT 0.4.61 · Live-Aufbau und DROP

Privater FM-1-Standardbuild [e38e59d](https://github.com/HeiaH/HeiaH-Shroom/commit/e38e59d) · `FM-1_10000461` · Build-ID `5C484E75`. Vor dem Flashen Projekte sichern. Der öffentliche Installer bleibt unverändert. Kein m-card-Paket.

[Speichermessung](memory.csv) · [Builds](builds.log) · [Stackpfade](stacks.log) · [Testsuite](suite.log) · [Einzeltests](checks.log) · [Projektvergleich](projects.csv) · [Firmware-Prüfsummen](SHA256SUMS) · [Privates Paket](package.sha256)

## Ein Übergang am Gerät

Du brauchst zwei belegte Scenes, z. B. S1 mit wenig Bass und S2 mit dem vollen Loop. Starte S1 im Scene-Betrieb. Eine laufende Songkette behält ihre eigene Steuerung.

1. **HOME halten und FX antippen.** Du bist in Throws. Mit PRESETS S2 wählen. K1 Build aufdrehen. Bei der Werksbelegung öffnet sich die Filterbewegung, oberhalb der Hälfte wird der Bass auf T2 leiser. Mit K2 Space und K3 Move dosieren. K4 Fill wirkt auf den Snare-Send, solange Taste 8 der 27 Spieltasten gehalten wird.
2. **W16 tippen.** Der DROP wartet auf die nächste Eins. W16 pulsiert auf Throws. Jetzt ändert PRESETS das Zeitraster, das Ziel bleibt S2. Ein Schritt nach rechts wählt zwei Takte, der nächste vier. Zurückdrehen verkürzt das Raster. Jeder neue DROP startet mit einem Takt. Das Raster von Arrange bleibt unverändert.
3. **HOME + B3** wählt T3. Die Makros laufen weiter. Ein gehaltener Throw oder eine an seine Taste gebundene Route endet beim Verlassen von Throws. **HOME + SEL** führt zum vorhandenen Conductor, **HOME + W1** zurück. Die hervorgehobene Tempoanzeige kennzeichnet einen laufenden Eingriff. Bei vorgemerktem Wechsel bedeutet `>S2 /3` noch drei Zählzeiten bis S2. Warnungen, PIN und Rückfragen können Vorrang haben.
4. **Loslassen und hören.** Bei der Landung gibt der Audiopfad den aktuellen Grundwert wieder frei. Ändert man während des Aufbaus die Lautstärke, gilt anschließend die neue Lautstärke. Ein nachklingendes Pad oder Hall bleibt eine Hörfrage am Gerät.

**Das Raster zählt ab Transportbeginn.** Im dritten Takt kommt der nächste Viererwechsel auf der Eins von Takt fünf. Die Einstellung ist kein Timer für vier weitere Takte. Im 6/8-Takt zählt der FM-1 Achtel. Die weißen Tasten W und schwarzen Tasten B werden jeweils von links ab 1 gezählt.

| Absicht | Auf Throws | Auch auf anderen Seiten |
|---|---|---|
| Eigenen DROP und Resolve abbrechen, Aufbau behalten | B11 antippen | HOME + W14 |
| Zusätzlich die Makros in einer Zählzeit zurücknehmen und manuelle Throws lösen | W15 | HOME + W15 |
| Matrix bearbeiten | B11 halten, damit wird sofort auch ein wartender DROP abgebrochen | HOME + FX, dann B11 halten |
| Einen anderen Zielwechsel vorgeben | Erst abbrechen und mit PRESETS neu wählen | Eine neuere Wahl in Arrange hat Vorrang |

HOME + B11 bleibt Duplizieren. Während ein DROP wartet, bleiben die Schnellbearbeitungen gesperrt. Der Abbruch ist auch über eine geöffnete Liste möglich. Er schaltet nach der Eins nicht zur alten Scene zurück. STOP und ALL NOTES OFF verwerfen den Aufbau. Ein neuer Move- oder Chain-Start aus Harmony ist bei vorgemerktem DROP gesperrt. In umgekehrter Reihenfolge verdrängt der DROP die ältere Move- oder Chain-Anforderung. Ein explizit mit ARP gehaltener Live-Akkord ist separat.

| Throws | T3 nach Spurwechsel | HOME bei wartendem DROP |
|---|---|---|
| ![Viererraster](throws.png) | ![Drei Zählzeiten bis S2](steps.png) | ![Abbruch und Rücklauf](home.png) |
| ![Viererraster groß](throws-large.png) | ![Drei Zählzeiten groß](steps-large.png) | ![HOME groß](home-large.png) |

Die Aufnahmen stammen aus dem C-Host mit beiden Schriftgrößen. Je nach Platz blendet die große Schrift die aktuelle Scene aus. Das Ziel bleibt sichtbar.

## Was der Ausbau kostet

Vorab geschätzt waren 1.500–2.100 B Flash und bis 256 B statisches SRAM. Messung mit derselben Toolchain und Paketkennung. Nur die letzte Zeile ist das Testpaket.

| Stand | Geänderte Funktion | Flash frei | SRAM frei |
|---|---|---:|---:|
| 0.4.60 · db9262b | Referenz | 10.336 B | 11.344 B |
| dd67ad1 | Kontrolle mit 0.4.61 | 10.336 B | 11.344 B |
| 62d3c89 | Seitenwechsel, Abbruch, Rücklauf, Rücknahme im Audiopfad | 9.212 B | 11.120 B |
| e38e59d | Zusätzlich Zweier- und Viererraster, Licht, Harmony-Priorität | **8.780 B** | **11.120 B** |

Der erste Schritt kostet 1.124 B Flash. Der zweite kostet 432 B. Zusammen 1.556 B Flash und 224 B zusätzlich belegtes SRAM nach Ausrichtung. Die Struktur `live` selbst wächst laut Symboltabelle von 272 auf 504 B. Alle 60 bereits versetzten Namenstabellen bleiben in ihren bisherigen Speicherbereichen. Der Pool bleibt bei 360.224 B, Undo bei 2.812 B. Von je 8.192 B Reserve aus gerechnet bleiben **588 B Flash** und **2.928 B SRAM** zusätzlich frei. Die 1.520 B Poolreserve sind dabei im SRAM enthalten.

## Gegenprüfung für Claude

- [Navigation vorher und nachher](navigation.log) mit [identischem Ablauf](before61.xy). Auf 0.4.60 bleibt die Spurwahl bei T1 gesperrt, auf 0.4.61 erreicht sie T3 mit vorgemerktem DROP.
- [performance.c](../../../app/performance.c) summiert die gewählten Routen. [engine.c](../../../app/engine.c) übernimmt die Werte in der Audioverarbeitung und gibt sie beim Szenenereignis frei, auch im Vorlauf. Die Hostprüfung `droplanded` beobachtet T2 im Szenen-Callback, WEAVE und Tension. Sie misst keinen Schalldruck und keine Latenz am Ausgang.
- [Acht neue Szenarien](../../../tests/scenarios) mit Präfix `shroom_stage`. Im Host kommen MIDI-Clock-Pulse im Abstand von 20 ms an. Der Wechsel folgt 125 BPM bei einem 60-BPM-Projekt. Zusätzlich [vier volle Takte](bar4.xy), [Panic](panic61.xy), [3/4](meter34.xy), [6/8](meter68.xy), [7/8](meter78.xy) und [12/8](meter128.xy). Die Rücklaufkurve verwendet das aktuell ermittelte Tempo. Aussetzer und starke Temposprünge einer realen Clock sind offen.
- [K1 bei 90](wet61.xy) und [K1 bei 0](dry61.xy) mit derselben Dauer und demselben neuen T2-Pegel. Beide Testkopien ergeben bytegleiche Speicherbilder und nach dem Laden bytegleiche Projektdumps. Bei unterschiedlichen Laufzeiten kann der Autosave-Zähler abweichen. Den Vergleich immer in zwei frischen Hosts ausführen.
- 20 Referenzprojekte einschließlich Audio, gespeicherter und neu geladener Daten sowie der Katalogvergleich stimmen mit dem Kontrollhost überein. Alle 1.603 DSP-Fingerabdrücke entsprechen der Referenz. Bootdaten entpackt und geprüft, OTA und Loader in beiden Richtungen zwischen 0.4.60 und 0.4.61 simuliert. Ressourcen bytegleich. Die eingebettete FWSC und die Ressourcen wurden aus dem Installer zurückgelesen und mit dem Gerätebuild verglichen.
- Statische Pfade wie bei der Kontrolle. Hauptpfad 5.844 B, IRQ 6.172 B, zweiter Kern 2.712 B. [Analyse](analyse.py) wie bei 0.4.60. Sie prüft insbesondere die Sprungtabelle in `tp_info_par` bei 0x0204F080 sowie das indirekte Ziel in `s_note_on`. Reale Lastspitzen bleiben am Gerät zu prüfen.

Für einen Nachbau den Quellcommit vor dem Registereintrag verwenden. Das Analyseskript und den [Projektvergleich](../../harmonize/l1/checks/projects.py) außerhalb des sauberen Checkouts ablegen. Die genauen Einzelprüfungen stehen im [Suiteprotokoll](suite.log).

```sh
FM1B_OPT_IR=1 sh build.sh --release 0.4.61
python3 "$PRUEFUNG/analyse.py" app/build app/build/loom.elf
sh build.sh --host
sh tests/host/shroom_boot_check.sh
python3 "$PRUEFUNG/projects.py" "$HOST_060" app/build/host/loom_host
sh build.sh --web
sh tests/run_tests.sh
```

**Noch offen.** Am FM-1 Kaltstart, Update, erste Bassnote, Effektfahnen und externe Clock mit Stop und Neustart anhören. Das Raster startet keine Zielphrase von vorn. Ein festes Instrument für alle Seiten, ein automatischer Build-Verlauf und Live-Spiel über der Songkette bleiben spätere Schritte. Keine m-card-Freigabe. Auftrag 008 bleibt blockiert.
