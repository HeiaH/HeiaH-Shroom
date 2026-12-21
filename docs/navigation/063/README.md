# SHROOM NEXT 0.4.63 · Ein Instrument in Harmony und Band spielen

Privater FM-1 Standard-Testbuild aus [aa71b53](https://github.com/HeiaH/HeiaH-Shroom/commit/aa71b532f570317677d00c0b5b04e557a1c99ec9) · Paket `FM-1_10000463` · Build-ID `DC3DA547`. [Änderungen gegenüber 0.4.62](https://github.com/HeiaH/HeiaH-Shroom/compare/d4724d0...aa71b53) · [Roadmap](../../SHROOM-050-MASTERPLAN.md)

## Vom Filter zum Bass und zurück

Beginne auf einer lokalen Synth-Spur wie T3, beispielsweise im Filter bei Resonance. Lass REC aus. W1 ist die erste weiße Taste links, W16 die letzte rechts. Für einen direkten Sprung HOME halten, die weiße Taste antippen und beide loslassen.

1. **HOME + W2** öffnet Harmony. Unten steht das Instrument, etwa `T3 HOME+W16 play`. Solange PLAY für die Klaviatur aus ist, bleiben die gewohnten Griffe für die Begleitung erhalten.
2. **HOME + W16** schaltet die Klaviatur auf dein Instrument. Spiele weiße und schwarze Tasten. Die Tasten leuchten beim Spielen hell. Die Spur steht bei PLAY. Du kannst im Stopp und bei laufendem Transport spielen. Die Regler bedienen weiterhin die aufgerufene Seite.
3. **HOME + W3** öffnet Band. Lass einen Ton stehen und drehe K1 auf den Bass von T2. Die Klaviatur spielt weiter T3. Die große Tastaturgrafik von Band zeigt die Begleitung. Die separate Notenanzeige gibt eine gehaltene Spieltaste an.
4. **HOME + W16** gibt die Tasten an die Seite zurück. **HOME + W1** führt einmal zu Harmony und ein zweites Mal zum Filter, auf Wunsch bis in die zuvor geöffnete SEL-Zeile. Beim Verlassen von Harmony und Band endet das Spielen auch automatisch.

| Vor dem Einschalten | In Harmony | In Band | Große Schrift |
|---|---|---|---|
| ![T3 und Griff](play.png) | ![Instrument spielt](build.png) | ![T2 Bass und T3 PLAY](band.png) | ![Große Schrift](large.png) |

Die Bilder sind Host-Ausgaben mit den Displaymaßen des FM-1. Die vier Anzeigezustände stammen aus derselben Bedienprobe. Die Abbildung des Akkords und der einzeln angezeigte Ton können bewusst verschieden sein.

## Was die Tasten tun

- Unter HOME leuchtet W16 bei verfügbarer Spielfunktion schwach und bei eingeschalteter Funktion hell. Auch auf der eingerasteten HOME-Karte ist die Wahl möglich. Die bisherige Belegung von W16 ohne HOME außerhalb dieser Spielfunktion bleibt erhalten, etwa DROP auf Throws.
- Der Wechsel belegt keinen weiteren Platz im Rückweg. Der zuletzt verwendete Sprung führt bei Wiederholung auch aus der SEL-Liste seines Ziels zurück. Ein Rücksprung aus Harmony initialisiert den Kettenentwurf dabei nicht neu.
- Die 27 Tasten spielen direkt auf dem lokalen Synth. Keine neuen Steps, kein Versenden der Tasten über MIDI, keine ARP-, Follow- oder Griffumsetzung. Die Stimmenzahl des Instruments bleibt maßgeblich. Kits, Slices und externe Ausgänge sind ausgeschlossen. Klangänderungen über Drehregler und die normale Band-Zuordnung bleiben echte Einstellungen.
- STOP, Panic (SEL + PLAY), Aufnahme, eine Liste oder ein Wechsel aus den beiden Seiten beendet das lokale Spielen. Die gehaltenen Tasten bleiben bis zum Loslassen für andere Funktionen gesperrt. Zum Bearbeiten der Stufen erst mit HOME + W16 ausschalten.
- HOME + W14 und HOME + W15 melden bei fehlendem Ziel `no cue` beziehungsweise `no build`. Die bisherigen Live-Griffe auf Throws und die HOME-Bearbeitungstasten bleiben belegt wie zuvor.

## Weitere Änderungen und Grenzen

Für den Random-Pool stehen alle zwölf Tonklassen ohne eine künstliche Oktavzahl in der Zeile. Die Auswahl der Töne bleibt gleich. Der dichte Test mit 27 Tastendrücken ergab in normaler und großer Schrift 7 bzw. 11 Kürzungsmeldungen auf 0.4.62 und je 0 auf 0.4.63. [Protokoll](pool.log) · [normal](keys-pool-large0.xy) · [groß](keys-pool-large1.xy)

| 0.4.62, große Schrift | 0.4.63, große Schrift |
|---|---|
| ![Liste gekürzt](pool-old.png) | ![Zwölf Tonklassen](pool.png) |

Für L1 hat der Audiopfad ein eigenes Refresh-Flag. Für L3 löst der Live-Pfad eine verwaiste Vormerkung unter der Sperre und erhält ein anders gewähltes Ziel. Die normalen DROP-, STOP- und Rückwege sind im Host geprüft. Den seltenen Zeitablauf von L1 und das Löschen genau während der Vormerkung haben wir im Gerät nicht reproduziert. Externe Clock, ausklingende Pads und der erste Bassschlag beim DROP bleiben Hörprüfungen.

## Messung und Nachbau

| Standard | Flash frei | SRAM frei | Flash über 8.192 B | SRAM über 8.192 B |
|---|---:|---:|---:|---:|
| 0.4.62 | 11.504 B | 11.120 B | 3.312 B | 2.928 B |
| 0.4.63 | 10.224 B | 11.024 B | 2.032 B | 2.832 B |

Die gesamte Runde kostet 1.280 B Flash und 96 B SRAM, einschließlich der Live- und Pool-Korrekturen. Gegenüber den angesetzten 768 B Flash für Navigation sind das 512 B mehr. Für die optischen Bausteine waren noch 2.304 B geplant. Dafür fehlen 272 B Flash. Vor 0.4.64 zuerst einen kleinen Entwurf mit der vorhandenen Grafik messen. Keine weitere Tabelle ins RAM verschieben. Die statische Stackanalyse ergibt 5.852 B Hauptprogramm, 6.168 B Interrupts und 2.712 B für den zweiten Kern.

- Im sauberen Quellstand `aa71b53` mit der vorhandenen Toolchain und initialisierten Submodulen `sh build.sh --release 0.4.63` ausführen. Für die Stackpfade direkt danach `python3 docs/navigation/063/analyse.py app/build app/build/loom.elf` aus dem späteren Doku-Commit verwenden. [Build](build.log) · [Speicher](memory.csv) · [Stack](stacks.log) · [Prüfsummen](SHA256SUMS) · [Installer und Simulator](package.sha256)
- Die vier Compilerwarnungen stehen schon in den [Buildlogs zu 0.4.62](../../flash/062/builds.log). Der Ressourcenblock stimmt mit 0.4.62 überein. Boot-Daten, OTA, Loader in beide Richtungen, eingebettete Dateien und Seitenstart wurden getrennt geprüft. Der erste zusätzliche Starttest lief beim Schreiben der Bilder in die Speichergrenze der Cloud. Vollständiger Wiederholungslauf bestanden. [Prüfprotokolle](checks.log)
- [Host-Suite](suite.log) mit sechs neuen Szenarien in `tests/scenarios/`. `shroom_ear` prüft den Weg von der Filterliste bis zum Rückweg mit gehaltenem Ton und Oktavwechsel. `shroom_ear_guard`, `shroom_ear_live`, `shroom_ear_owner`, `shroom_ear_panic` und `shroom_nav_repeat` decken Schreibschutz, laufende Begleitung, gleich hohe Stimmen, Notstopp und Listensprünge ab. Im zusätzlichen Panic-Vergleich blieben die Projektdumps vor und nach dem Spielen bytegleich.
- Mit [projects.py](projects.py) und den beiden Hostprogrammen als Argumente wurden 20 Projekte einschließlich Speicherabbild, Laden, erneuter Speicherung und WAV sowie zwei Kataloge verglichen. Alle [Prüfsummen](projects.csv) und 1.603 DSP-Referenzen stimmen überein. Die UI-Bilder wurden wegen geänderter Anzeigen gezielt verglichen.
- Kein physischer Gerätetest und kein m-card-Build in dieser Runde. Im Web-Simulator liest der Browser den Bildschirm als einfachen Text, der optionale FM-1-Reader war beim Web-Build nicht eingebunden. Privater Installer, kein neues öffentliches Deployment. Das interaktive Tutorial bekommt den neuen Weg beim Abgleich für 0.4.66.
