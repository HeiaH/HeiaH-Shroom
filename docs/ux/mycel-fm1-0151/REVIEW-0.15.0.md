# Review MYCEL 0.15.0 (4425644 / 1ac4f0c, Build CA1BFDE2), 2026-12-31

Alles im Simulator oder am Binärcode geprüft, 0.15.0 und 0.15.1 noch nicht auf einem FM-1.

## Vier Korrekturen: halten
- Papierkorb bei 26 Automationsseiten: lehnt ab („NO UNDO SPACE“), Daten bleiben. Folge: so ein Pattern lässt sich über den Papierkorb gar nicht löschen.
- Song- und Groove-Entwurf bleiben bei EDIT, SEQ, GLO, FX, SAVE, REC, ALGO, PRESETS. HOME verwirft, SEL nimmt an.
- SAVE, SAVE, HOME schreibt nichts. SAVE, SEL schreibt. Ein anderer belegter Platz fragt nach, Öffnen bei ungesicherten Änderungen auch.
- HOME, REC und HOME, PLAY ohne Verlauf: weder Aufnahme noch Start.

## FWSC, Installer, Quelle
- Das Paket im Installer ist bytegleich mit der FWSC. Kennung, Build und Ressourcen stimmen mit dem eigenen Nachbau überein, ebenso alle lesbaren Texte im Code.
- Nicht bytegleich mit dem Nachbau: ChatGPT nutzte pi32v2-llvm 23.1.7-3, docs/MYCEL.md nennt für MYCEL 23.1.8-6 (7.628 B kleineres Abbild).

## Läufe
run.py, held.py (36 Seeds), card_save.py, Tutorial (walk 272, nosave 80, restore, show): bestanden. 12 Zufallsläufe zu je 600 Aktionen mit Adressprüfung: keine Fehler.

## Zweites Audit, Hardwarepunkte
- d9d_to: stimmt für die FWSC von ChatGPT. Dort steht ein 32-Bit-Laden zwei Befehle vor der 64-Bit-Multiplikation (base/bsp/docs/CPU.md: 2 Fehler in 4 Milliarden; schlimm sind 16-Bit-Loads). Betrifft gepackte 909-Becken von der Karte. Mit 23.1.8-6 meldet die Prüfung nichts, auch nicht für 0.11.0 und 0.14.0. Empfehlung: Bau abbrechen, wenn diese Meldung kommt.
- copex: seit 0.11.2 (0.14.0 lief laut HeiaH schon auf dem FM-1, Umfang unbekannt). Exponent und Logarithmus werden vorher in den gültigen Bereich gebracht. Klangabweichung zum Simulator möglich.
- Cache 6 von 8 Ways: seit 0.11.2 (davor 2). Die 452 B Rest sind fest verteilter Speicher, der im Betrieb nicht wächst. Offen ist nur das Tempo.
- ram_far.py: seit 0.11.2. „Ohne reale Messung“ stimmt nicht: die Liste stammt laut Datei aus LOOM-Messungen auf einem FM-1 vom 2026-12-27. Für MYCEL selbst fehlt die Messung.
- Stacks: Rechnung für den schlimmsten Fall. 0.15.1-Testbau: 9.112/12.288, 3.032/4.096, 6.528/7.936 B.
- Absturzprotokoll: auf der m-card aus, auch schon in 0.11.0. Der Absturzbildschirm bleibt.

## Kleinere Befunde
- Hinweisbereich: „TRACK“ steht einmal für Auswählen (HOME, B1-B8) und einmal in Rot für Löschen (HOME, W16).
- Die Hinweise bestehen vor allem aus Wörtern, gewünscht waren Symbole.

## Auswahl-Papierkorb 35017d6 auf 0.15.0 (Probebau, weggeworfen)
- 8 Konfliktstellen, davon 7 im Code. bin.xy (62), bin_ask.xy (15) und zehn weitere geprüfte Szenarien bestanden.
- bin_deep.xy stürzte ab: die HOME-Karte kennt nur acht Löscharten (what[bin] braucht die neuen). Löschbild neu im Faden-Stil zeichnen.

## Aufräumen (später)
Doppelte Zeichen, lange Zeilen und rund 115 MB Dateien im Stand treffen zu, haben aber keinen Einfluss auf den Gerätetest.
