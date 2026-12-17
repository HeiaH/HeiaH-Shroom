# SHRUB V2.43 und SHROOM · Vergleich und Ideen

Stand 17.12.2026, verglichen mit SHROOM Next 0.4.20 (`shroom-next`, a84e93d) und der Planung bis 0.5.0. Quelle für
SHRUB ist das Operation Guide 1.2 zu Firmware V2.43 (Xfer Records, shrub.audio/guide). Reine Analyse, kein Code.
Grundsatz: Wir übernehmen Ideen und Prinzipien, keine Oberfläche, Namen, Grafiken oder Klangmodelle von SHRUB.

Die Flash-Angaben sind grobe Schätzungen aus vergleichbaren SHROOM-Änderungen (z. B. 0.4.17: 4 B, 0.4.15: ~1 KB,
0.4.18 CHORD LEARN: ~2 KB). Frei sind auf Standard 0.4.20 rund 28,5 KB App-Flash, vor den LOOM-0.37-Picks in 0.4.21.

## 1 · Die Kurzfassung

SHRUB und SHROOM sind verschiedene Instrumente auf derselben Hardware. SHRUB ist ein Serum-artiger Synth (ein Klang,
Wavetables, Modulationsmatrix, FX-Rack) mit angebautem Motion-Sequencer, 303-Bass und Drumcomputer. SHROOM ist eine
8-Spur-Groovebox (LOOM-8) mit Scenes, Song, Conductor, Weave, Throws und unserer Performance-Schicht.

SHRUB ist uns voraus bei **Live-Sicherheit und Komfort** (Schutz vor versehentlichem Preset-Wechsel, Skala auf den
Tasten, feinere Wechsel-Quantisierung, Ketten-Automatik), bei **Robustheit rund ums Gerät** (gestufter Bootschutz,
Installer mit Wiederaufnahme, Diagnose) und beim **Web-Ökosystem** (Live-Editor, Farbthemen-Patcher, MIDI-Import,
Teilen per Link). Klanglich und strukturell ist SHROOM breiter: 13 Engines, Samples, 8 Spuren, Scenes, Song,
Conductor, Tricks, Weave, Throws mit DROP.

Die wertvollsten Ideen für uns sind klein: Matrix-Ziel „Mute“, mehr Optionen für den Scene-Wechselzeitpunkt,
Skala im Grundlicht, Ketten-Vorlagen für Scenes, ein Akkordtasten-Modus und Robustheit beim Start.

## 2 · Was SHRUB anders oder besser macht

### Bedienung und Live-Sicherheit

| SHRUB | Was es bringt | SHROOM heute |
|---|---|---|
| PRESETS auf bearbeitetem Klang zeigt „EDITED / TURN AGAIN“, erst der zweite Dreh wechselt | Kein Klangverlust durch einen versehentlichen Dreh, live wichtig | Wechsel sofort, ein Undo-Schritt (HOME + REC) |
| Gestufte Werte (Typ, Modus) erscheinen kurz groß über dem Display | Lesbar aus Spielhaltung | Name im Reglerfeld, große Schrift global |
| Kopfzeile zeigt Teile der Sektion als Pillen, Knopf erneut drücken springt weiter | Orientierung, wo man ist | Unterseiten pro Spur gemerkt, KSEL blättert |
| KEYS LIT: Skalentöne leuchten auf allen Seiten schwach, gespielte voll | Skala sichtbar beim Spielen | Grundlicht gleichmäßig auf allen Tasten |
| OUT OF KEY: CORRECT, MUTE oder THRU für skalenfremde Töne | Sicheres Spielen in der Tonart | Conductor-SNAP für folgende Spuren, nicht für die Live-Tasten |
| KEY LIGHT in Stufen (PNO 1–5, ALL 1–5) | Dunkle Bühne, Akku | Licht an/aus |
| CHORD-Modus: weiße Tasten = Stufen der Skala, schwarze Tasten wählen den Akkordtyp (Terz, Dreiklang, 7, 9, sus2, sus4, 6, Power, offen, Oktave) | Akkordfolgen mit einer Hand, Typ live wechselbar | Strum (Dreiklang im Key), CHORD LEARN (gelernter Griff), Step-Akkordeditor, in 0.4.21 Akkordvorlagen aus LOOM 0.37 |
| Taste halten + OCT+ / OCT− = Pitch-Bend- bzw. Mod-Schwung, federt zurück | Ausdruck trotz fester Anschlagstärke | OCT = Oktave bzw. Bereich |
| Latch über beide OCT, eine gelatchte Taste erneut drücken löst nur diesen Ton | Liegende Töne einzeln lösen | K4-Latch und Hold-Player, keine Einzelfreigabe |
| Kindersicherung beim Einschalten (nur Tasten, OCT, PRESETS, Lautstärke) | Gerät in fremde Hände geben | – |

### Sequenzen, Wechsel und Generatoren

| SHRUB | Was es bringt | SHROOM heute |
|---|---|---|
| Sequenz- und Patternwechsel auf BAR, BEAT oder 1/16 | Schnelle, enge Wechsel | Nächster Takt oder T1-Ende, im Handbuch als Grenze notiert |
| PATCHAIN: ABCD, AABB, 4X EACH, PINGPONG, ABAC, AAAB, FILL 8, VERSE 4/8, BREAK 8, RANDOM | Lebendige Abläufe ohne Song-Programmierung | Song-Kette oder manuelle Scene-Wahl |
| Matrix-Ziele LANE 1–8: ein Makro über halbem Weg schaltet eine Lane ein oder stumm, sie läuft im Takt weiter | Spuren mit einem Regler rein- und rausnehmen | Matrix-Ziel Vol (stufenlos), WEAVE-Gate mit Hysterese 60/50 |
| Makrobewegungen werden in Lanes aufgenommen | Aufbau wiederholbar | „Matrixbewegungen werden mit REC nicht aufgenommen“ |
| PARAMS RETURN: Regler springen nach Sequenzwechsel zurück | Variation als Moment | Makros und Throws gehen nach DROP zurück (gleiche Idee, haben wir) |
| TRANSPOSE SEQ: Tasten transponieren die laufende Sequenz, Commit per ALGORITHM | Akkordfolge mit einem Finger | Conductor mit Keys, Follow und Aufnahme (mächtiger, aber tiefer im Menü) |
| RND BEAT (Drums) und RND BASS (Stil, Dichte, in Key und Skala) | Sofort ein Startpunkt zum Jammen | Random-Player (spielt, schreibt nicht), RANDOMIZE SOUND / BAND. Euclid aus LOOM 0.37 wurde bewusst ausgelassen |
| Sequenz kopieren: aktive Taste halten, leere drücken | Variation in einem Griff | Arrange: freie weiße Taste übernimmt die Scene (haben wir) |

### Robustheit, Diagnose, MIDI

| SHRUB | Was es bringt | SHROOM heute |
|---|---|---|
| Bootschutz in drei Stufen: ohne Nutzerdaten, SAFE START, USB-Recovery | Ein kaputtes Projekt sperrt das Gerät nicht | LOOM: zwei Crashes beim Start → SAFE MODE ohne Ton, danach Chip-Update-Modus. Eine Stufe „ohne letztes Projekt starten“ fehlt |
| INFO zeigt Watchdog-Reset, zweiten Kern aus, Takt | Fehlerberichte ohne Rätselraten | Crash-Verlauf im Code, Build-ID, Speicherwarnung. Keine Seite für den Nutzer |
| Stimmen-Governor misst CPU-Last und stiehlt Stimmen ohne Knacken, QUALITY DRAFT | Keine Aussetzer bei dichten Patterns | Audiolast mit acht Spuren noch nicht am Gerät bestätigt |
| SYNC DELAY (ms) und geglätteter Clock-Folger | DAW-Sync ohne Versatz | Clock in/out, kein Versatz-Regler |
| Bluetooth-MIDI mit Zeitstempel-Ausgleich, LEAD verbindet zwei Geräte und sendet Clock | Zwei Geräte drahtlos im Takt, gleichmäßiges Timing | BT-MIDI inkl. Central bleibt (0.4.9). Zeitstempel-Ausgleich prüfen |
| USB LEVEL: MASTER, FIXED, SPK OFF | Kein Doppelhören beim Monitoring am Rechner | USB-Audio vorhanden, Lautsprecher-Option prüfen |
| A4-Stimmung 415–466 Hz | Mit akustischen Instrumenten spielen | – |
| MPE, eigene Kanäle für Bass und Drums, MIDI OCT, NRPN für alles | Externe Controller voll nutzen | Kanal pro Spur, CC 113–116 auf die vier Regler, Scenes per PC auf Kanal 11 |

### Web, Installer, Doku

| SHRUB | Was es bringt | SHROOM heute |
|---|---|---|
| Installer setzt nach Abbruch fort, kehrt ohne Schreibvorgang selbst zurück, erkennt Original-Firmware | Kein Ziegelstein-Risiko | LOOM-Installer, Rescue-Skript, unser eigener Installer ist für 0.5.0 geplant |
| Lehre aus SHRUB bis V1.39: Der Installer löschte einen M-VAVE-Einstellungsdatensatz, danach spielte V15 nur noch einstimmig | Konkrete Falle für unseren Installer | Für 0.5.0 als Prüfpunkt aufnehmen |
| Colorhack: Farbthemen im Browser wählen, die .fwsc wird lokal umgefärbt, Themen per Link teilen | Eigene Themes ohne Firmware-Änderung | Drei feste Themes (Spore, Glut, Lagune) |
| Live-Editor im Browser, Bildschirm groß, Screenreader, Feedback-Knopf mit Versions- und Systemdaten | Fehlerberichte mit allen Daten | Emulator, Performance Lab, Screenreader von LOOM, Hardwaretest-Vorlage |
| MIDI-Datei importieren in Lanes, Export pro Lane | DAW-Ideen aufs Gerät | Export MIDI, WAV und Stems (LOOM), kein Import |
| Handbuch mit Knopftabelle pro Seite, Anhang aller Griffe („Do this / Where / What happens“), Recovery-Anhang, CC-Tabelle | Nachschlagen in Sekunden | Handbuch beschreibt Unterschiede zu LOOM, Rest im LOOM-Handbuch |

## 3 · Was SHROOM schon hat (gleichwertig oder besser)

| Thema | SHRUB | SHROOM |
|---|---|---|
| Makros mit Zielanzeige | 4 Makros, Ziele kurz sichtbar | Build, Space, Move, Fill mit Zielen und Summe auf der Throws-Seite |
| Modulationsmatrix | 16 Slots, Quelle, Ziel, Menge, Kurve, Aux | 16 Zeilen mit Makro-, Tasten- und Only-Quellen, Bedingung „Taste gehalten“, WEAVE-Gates |
| Hilfe auf Halten | SEQ halten zeigt Kurzbefehle | SEQ-Hilfe (0,25 s) und LOOM-Hilfekarten |
| Wahrscheinlichkeit und Bedingungen | Chance, 1:2–8:8 | Chance, A:B, dazu FILL, LAST, NOT FILL vor Scene-Wechseln |
| Step-Parameter | P-Locks (Drums, max. 64) | Locks auf jedem Modul, 15 Tricks, Nudge, zwei Tricks pro Step |
| Polymetrie | Lane-Länge in 1/16 | Pattern-Länge pro Step, eigene Länge pro Drumklang |
| Akzent und Slide | 303-Bass mit Accent und Glide | Acid-Engine, Glide-Trick, Akzent ab Velocity 112 |
| Drums | 12 synthetische Stimmen, 6 Kits | Kit mit 11 Modellen pro Taste inkl. 909 und Samples, eigene Kits |
| Sidechain | PUMP im Rack | Pump am Master, Pump-LFO pro Spur, ab 0.4.21 shared pump |
| Rückkehr nach Variation | PARAMS RETURN | DROP setzt Makros und Throws zurück, BACK in einem Beat |
| Zustand nach Ausschalten | Arbeitsklang wird gespeichert | Autosave drei Sekunden nach der letzten Änderung |
| Notfall | SAFE START, USB-Recovery | SAFE MODE, Rescue-Skript, Crash-Datensatz |

## 4 · Was SHROOM hat und SHRUB fehlt

- **Acht Spuren** mit 13 Engines (Synths, Physical Models, Sample, Slice, Tulle-Granular, Kit, MIDI) und Samples auf der m-card. SHRUB hat einen Klang plus Bass und Drums.
- **32 Scenes und Song** mit Taktarten. SHRUB hat 27 Sequenzen und für Drums PATCHAIN, aber keinen Arranger.
- **Conductor:** Key, Skala und Akkorde für alle Spuren, fünf Folgemodi, Akkorde aus einer Spur übernehmen.
- **Weave:** zwei Patterns live kreuzen und als Pattern behalten.
- **Throws** (24) und die SHROOM-**Throws-Seite** mit Ziel-Scene, DROP auf der nächsten Eins, BACK und CANCEL.
- **CHORD LEARN** (beliebiger Griff, diatonisch oder chromatisch), **Step-Akkordeditor** mit Akkordnamen, **K4-Latch**.
- **PLAY/WRITE im Raster, LIVE PADS und LIVE KEYS** mit sichtbarem Raster, Drum Grid und Piano Roll, Licht im Tempo.
- **Mixer:** zwei Inserts pro Spur aus 19 Effekten, zwei Sends, Master-EQ, Master-FX, drei DJ-Filter, Mute, Solo, Wet-only.
- **Vier Reglerfarben mit Punkten** auf Display und Kappen.
- **Prozess:** Build-IDs, Speicherbudget, Host-Regressionstests, Hardware-Testprotokoll pro Build.

## 5 · Ideen für SHROOM, priorisiert und auf die Roadmap gelegt

Priorität A = hoher Nutzen bei wenig Flash, B = hoher Nutzen bei mittlerem Aufwand, C = ohne Firmware-Flash (Web, Doku)
oder später. „Risiko“ meint das Risiko für Stabilität und Projektformat.

| # | Idee (in eigener SHROOM-Form) | Prio | Version | Flash grob | Risiko | Hinweis |
|---|---|---|---|---|---|---|
| 1 | **Matrix-Ziel „Tn Mute“** (und gewählter Kit-Klang) mit der WEAVE-Hysterese: Build über 60 % nimmt Hats oder Bass raus, die Spur läuft stumm im Takt weiter | A | 0.4.22 | 0,3–0,6 KB | niedrig | Nutzt die vorhandene Gate-Logik. Neue Zielnummern, ältere Firmware verliert die Zeile wie bisher |
| 2 | **Scene-Wechsel auch auf BEAT, 2 und 4 Takte** neben „next bar“ und „T1 end“ | A | 0.4.22 | 0,2–0,4 KB | niedrig | Behebt eine Grenze aus Handbuch Kap. 10. DROP nutzt dieselbe Auswahl |
| 3 | **Skala im Grundlicht** in PLAY und LIVE KEYS: Skalentöne des Conductors schwach, Grundton etwas heller, gespielte voll | A | 0.4.21 (visuelle Rückmeldung) | 0,2–0,4 KB | niedrig | Passt zur Akkord- und Licht-Arbeit, kein Formatwechsel |
| 4 | **Grundlicht in Stufen** (aus, 1–5) statt an/aus | A | 0.4.21 | ~0,1 KB | niedrig | Geräteeinstellung, nicht im Projekt |
| 5 | **Start ohne letztes Projekt** als Stufe vor SAFE MODE: Nach einem Crash beim Laden öffnet SHROOM ein leeres Projekt und meldet es | A | Härtung (0.4.21 oder 0.4.22) | 0,3–0,5 KB | mittel (Startpfad) | Allein in einer Version, mit Gerätetest. Base-Code (fm1-base) zuerst prüfen |
| 6 | **„Bearbeitet, nochmal drehen“** auf PRESETS, wenn der Spurklang verändert wurde | A | 0.4.22 | 0,2–0,3 KB | niedrig | Abschaltbar in SETTINGS > PLAYING |
| 7 | **Akkordtasten-Modus**: weiße Tasten = Stufen der Conductor-Skala, schwarze Tasten wählen den Typ (Dreiklang, 7, 9, sus2, sus4, 6, Power, offen) | B | nach 0.4.21, Codex (Akkorde) | 1–1,5 KB | mittel | Baut auf den LOOM-0.37-Akkordvorlagen in CHORD LEARN auf. Eigene Typenliste und Anordnung wählen |
| 8 | **Scene-Ketten** für die Performance ohne Song: AABB, AAAB, „7+1 Fill“, Ping-Pong, Zufall ohne Wiederholung | B | 0.4.22 (Übergänge) | 0,8–1,2 KB | mittel | Zusammen mit FILL/LAST-Steps entstehen automatisch Fills vor jedem Wechsel |
| 9 | **Makro-Aufnahme**: Build, Space, Move, Fill als MOD-Lane-Ziel, mit REC aufnehmbar | B | 0.4.22 oder 0.5 | 1,5–2,5 KB | mittel bis hoch (Format) | Macht Aufbauten im Song wiederholbar. Max. eine riskante Änderung pro Version beachten |
| 10 | **Kurve pro Matrixzeile** (linear, spät, früh, S) statt fester 50-%-Schwelle nur bei Build → Vol | B | 0.4.22 | 0,3–0,5 KB | niedrig | Ein Byte pro Zeile im Anhang |
| 11 | **Ausdruck über OCT in LIVE KEYS**: Taste halten + OCT+ = Tonhöhen-Schwung, OCT− = Filter-Schwung, federt zurück | B | 0.4.22 (Performance) | 0,4–0,8 KB | niedrig | Nur solange eine Taste gehalten ist, sonst bleibt OCT Oktave |
| 12 | **Info-Seite für Hardwaretests**: Build-ID, Akku %, letzte Crash-Ursache, Watchdog, Spitzenlast | B | 0.4.21 oder 0.4.22 | 0,4–0,8 KB | niedrig | Spart Fotos und Rückfragen bei Gerätetests |
| 13 | **Clock-Versatz in ms** für DAW-Sync, Clock-Glättung und BT-Zeitstempel prüfen | B | Claude, MIDI-Randfälle (parallel) | ~0,2 KB | niedrig | Passt zu Claudes MIDI-Testarbeit |
| 14 | **Würfel-Pattern** (Drum-Beat nach Stil und Dichte, Basslinie in der Conductor-Skala), schreibt Steps, mit Undo | C | 0.5 oder später | 2–3 KB | niedrig | Produktentscheidung nötig, weil Euclid bewusst ausgelassen wurde |
| 15 | **Live-Visualisierung „Myzel“**: eigene Ansicht, Pilze und Fäden leuchten mit den Spurpegeln, vier Regler formen sie | C | 0.4.21 Identität oder 0.5 | 2–4 KB | niedrig | Eigenes Motiv aus dem Startbild weiterentwickeln, kein Baum |
| 16 | **Theme-Editor im eigenen Installer**: Farbtabelle in der .fwsc lokal umfärben, Themen als Datei oder Link teilen | C | 0.5.0 Installer | ~0 KB (Markierung der Tabelle) | niedrig | Prüfen, ob Prüfsummen der .fwsc neu berechnet werden müssen |
| 17 | **Installer-Prüfpunkte**: Fortsetzen nach Abbruch, Original-Firmware erkennen, M-VAVE-Einstellungsdatensatz nie löschen, Fehlerbericht-Knopf mit Build-ID und Crash-Daten | C | 0.5.0 Installer | 0 KB | – | Punkt „Datensatz nie löschen“ vor dem ersten eigenen Installer testen |
| 18 | **Handbuch-Aufbau**: Knopftabelle pro Seite, Anhang aller Griffe, Recovery-Anhang, MIDI-Tabelle | C | 0.5.0 Handbuch | 0 KB | – | Gilt für das deutsche Handbuch |
| 19 | **MIDI-Import** in Patterns im Web (LOOM exportiert nur) | C | nach 0.5.0 | 0 KB | – | Über das vorhandene Backup-Format |

### Bewusst nicht übernehmen

- Serum-Engine, Wavetables, Serum-Import und -Export: anderes Instrument, zu groß für unser Flash.
- FX-Rack mit Bussen, SPLIT und MERGE: Inserts, Sends, Master-FX und DJ-Filter decken das für eine Groovebox ab.
- MPE: Die FM-1-Tasten haben keine Anschlagdynamik. Hoher Aufwand für wenige externe Controller.
- CPU-Takt-Umschaltung und QUALITY-Modus: tief in der Engine. Erst nach dem Lasttest mit acht Spuren neu bewerten.
- Kindersicherung: geringer Nutzen. Eine spätere „Bühnensperre“ nur auf der Throws-Seite wäre die SHROOM-Variante.
- Unterstützung für das SMK-37 (gleicher Chip): eigenes Projekt, nur als langfristige Frage notiert.

## 6 · Vorschlag für die nächsten Schritte

1. **0.4.21** (Codex integriert LOOM 0.37): dazu nur die risikoarmen Lichtpunkte 3 und 4, falls Flash und Zeit reichen.
2. **0.4.22** (Performance und Übergänge): 1, 2, 10 als Paket „Übergänge“, danach 8. Punkt 6 und 11 für Live-Sicherheit
   und Ausdruck. Zusammen etwa 2,5–4 KB.
3. **Härtung zwischendurch:** 5 und 12 als eigene kleine Version mit Gerätetest.
4. **Akkorde (Codex):** 7 nach den Akkordvorlagen aus 0.4.21.
5. **0.5.0:** 16, 17, 18 im eigenen Installer und Handbuch. 14 und 15 nur nach Produktentscheidung.

## 7 · Abgleich mit Codex' Analyse (17.12.2026, Code-Stand 0.4.21 `f2aa716`)

**Einig:** Auffindbarkeit ist der größte Hebel. Skalenlicht, weitere Matrixziele, Wechsel-Quantisierung und ein
Browser-Prototyp vor der Firmware. Live Transpose über den Conductor ist eine starke Idee.

**Kollisionen im Code:**

- **SEQ 500 ms** (`holds()` in `app/ui.c`, `mode_hold()` in `app/pages.c`): Der Wechsel PLAY/WRITE feuert beim
  Erreichen der Schwelle, solange SEQ allein und ungenutzt gehalten wird. Eine zweite Taste vor 500 ms verhindert ihn
  (`btn_used`). Wer länger überlegt, wechselt also den Modus. Abhilfe: Eine Kombitaste nach dem Wechsel macht ihn
  rückgängig, oder die neue Ebene liegt auf HOME.
- **SEQ ist schon Modifier:** SEQ + Tasten (Noten merken), SEQ + OCT (Pattern-Oktave), SEQ + PRESETS (Klänge),
  SEQ + ARP (CHORD LEARN), SEQ + PLAY auf Song, Step + SEQ (Akkordeditor), Doppeltipp, Hilfe nach 250 ms außerhalb
  des tonalen Rasters. SEQ + K1–K4 und SEQ + Sektionstasten sind frei.
- **HOME** ist Shift für Knöpfe: HOME + K1–K4 setzt auf Standard zurück, HOME + SELECT Tempo, HOME + PRESETS
  Scenes, HOME + REC/PLAY Undo/Redo. HOME + Sektionstasten sind frei.
- **SEL:** SEL + Knopf löscht Automation, SEL + PLAY = All Notes Off, auf Mix SEL + schwarz = Wet only.
  „Step halten + SEL“ öffnet die Step-Liste. SEL + weiße Taste für Akzente hinge also an der Reihenfolge.
- **GLO halten** zeigt nach 250 ms auf jeder Seite die Mixer-Mutes. Ein Generator auf „GLO lang“ kollidiert.
- **Schon vorhanden:** Mixer-Mutes und Solo von jeder Seite (GLO halten), Mutes einzelner Kit-Klänge (GLO halten,
  Kit-Taste halten, weiße Tasten), Pattern-Werkzeuge in der SEL-Liste von Steps, Hilfekarte bei 0,9 s Halten jeder
  Taste, RANDOMIZE SOUND pro Engine.

**Flash grob für Codex' Liste** (frei auf 0.4.21 Standard: 32 188 B, Warnschwelle 4 096 B):

| # | Punkt | Flash grob |
|---|---|---|
| 1 | Shortcut-Ebene mit Tastenlicht und Fußzeile | 1–2 KB plus die Funktionen dahinter |
| 2 | Registerkarten | 1–1,5 KB |
| 3 | Grafische Regler mit Symbolen (Farben gibt es seit 0.4.14) | 2–4 KB |
| 4 | Live Transpose über den Conductor | 1–2 KB |
| 5 | Drum-Akzente per SEL (Mutes gibt es schon) | 0,2–0,4 KB |
| 6 | Skalenlicht | 0,2–0,4 KB |
| 7 | Weitere Matrixziele | 0,3–0,8 KB |
| 8 | SPORE-Generator mit Animation | 3–6 KB |
| | Summe | etwa 9–17 KB |
