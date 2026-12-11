# HeiaH-Shroom – Development Roadmap

## Projektdefinition

- Repository [HeiaH/HeiaH-Shroom](https://github.com/HeiaH/HeiaH-Shroom)
- Upstream [charlesvestal/fm1-loom](https://github.com/charlesvestal/fm1-loom)
- Hardware M-VAVE FM-1
- Projektname HeiaH-Shroom

HeiaH-Shroom entwickelt LOOM-8 zu einer leistungsfähigeren Groovebox weiter und verbindet dessen musikalische Architektur mit intuitiveren UI- und UX-Konzepten. LOOM-8 bleibt die technische Grundlage. SHRUB dient als Inspiration für Bedienung, Visualisierung, Sounddesign und Performance.

## Grundlegende Entwicklungsregeln

- Bestehende LOOM-8-Funktionen erhalten.
- Keine unnötigen parallelen Systeme entwickeln.
- Bestehenden Code und vorhandene Funktionen wiederverwenden.
- Abwärtskompatibilität mit bestehenden Projekten und Presets möglichst gewährleisten.
- CPU-, RAM- und Flash-Auslastung berücksichtigen.
- Audio-Thread und UI-Thread sauber voneinander trennen.
- Keine zusätzlichen Audio-Aussetzer oder Eingabelatenzen verursachen.
- Bestehende Shortcuts nicht unbemerkt überschreiben.
- Upstream-Updates weiterhin integrieren können.
- Lizenzbedingungen sämtlicher Abhängigkeiten beachten.
- Keinen proprietären SHRUB-Quellcode übernehmen.
- Neue Features einzeln entwickeln, testen und committen.
- Keine ungetestete Firmware als stabilen Release veröffentlichen.

## Phase 0 – Technische Bestandsaufnahme

Vor Änderungen prüfen und dokumentieren.

- [ ] Repository und sämtliche Submodule untersuchen.
- [ ] FM1-Base und Felucca-BSP in den vorgesehenen Versionen einbinden.
- [ ] Build-System analysieren.
- [ ] Unveränderten Host-Build erstellen.
- [ ] Unveränderten Web-Emulator kompilieren.
- [ ] Bestehende Tests ausführen.
- [ ] RAM-, Flash- und CPU-Auslastung dokumentieren, soweit messbar.
- [ ] Vollständige Übersicht aller Tastenbelegungen und Modifier erstellen.
- [ ] UI-State-Management untersuchen.
- [ ] Sequencer-Datenstruktur untersuchen.
- [ ] Recording-Logik untersuchen.
- [ ] Bestehende Renderer untersuchen.
- [ ] GitHub Actions und Firmware-Build-Prozess überprüfen.

Besonders relevant sind `app/ui.c`, `app/pages.c`, `app/app.h`, `app/seq/seq.c`, `app/render.c`, `keyboard_down()`, `key_down()`, `key_plays()` und `draw_steps_as()`. Alle genannten Funktionen und bisherigen Annahmen anhand des aktuellen Repository-Standes verifizieren.

## Phase 1 – Performance Input Modes

**Sehr hohe Priorität.** Instrumente spielen, während Sequencer und Playhead sichtbar bleiben.

### 1.1 Permanenter STEP Mode

- [ ] Bestehendes Step Editing erhalten.
- [ ] Steps aktivieren und deaktivieren.
- [ ] Step Tricks erhalten.
- [ ] Parameter Locks erhalten.
- [ ] Notenlänge, Velocity, Probability und Microtiming weiterhin bearbeiten können.

### 1.2 Permanenter PAD Mode

Inspiriert vom Drum-Workflow in SHRUB.

- [ ] Physische Klaviatur als Drum Pads verwenden.
- [ ] Drum-Sequencer bleibt sichtbar.
- [ ] Playhead bleibt sichtbar.
- [ ] Drum-Sounds ohne laufende Aufnahme spielen können.
- [ ] Live Recording und Overdub unterstützen.
- [ ] Neu aufgenommene Noten unmittelbar visualisieren.
- [ ] Gespielte Pads visuell hervorheben.
- [ ] Automatische Auswahl der zuletzt gespielten Drum-Lane.
- [ ] Keine versehentliche Veränderung von Steps bei deaktivierter Aufnahme.
- [ ] Schneller Wechsel zurück zum STEP Mode.

### 1.3 Permanenter KEYS Mode

- [ ] Melodische Instrumente direkt über die Klaviatur spielen.
- [ ] Sequencer bleibt sichtbar.
- [ ] Akkorde spielen und aufnehmen.
- [ ] Live Overdub unterstützen.
- [ ] Oktavwechsel ohne Transposition des gespeicherten Patterns.
- [ ] Bestehendes Scale Mapping berücksichtigen.
- [ ] Conductor-Kompatibilität sicherstellen.
- [ ] Gehaltene Noten bei Moduswechsel korrekt behandeln.

### 1.4 Entkopplung von Display und Eingabe

Display-Modus und Keyboard-Modus sollen getrennte Zustände werden.

| Zustand | Optionen |
| --- | --- |
| ViewMode | Step Sequencer, Drum Grid, Piano Roll, Automation |
| InputMode | STEP, PAD, KEYS |
| RecordingState | Bestehende Aufnahmezustände wiederverwenden |

Nicht jede Kombination muss auf jeder Bildschirmseite verfügbar sein. Arrangement, Mixer, Weave und andere spezialisierte Seiten behalten ihre notwendigen Tastenbelegungen.

### 1.5 Konflikte mit bestehender Bedienung lösen

- [ ] `key_plays()` und `key_down()` konsistent halten.
- [ ] Temporären SEQ-Keyboard-Modus berücksichtigen.
- [ ] Chord Editing priorisieren, wenn aktiv.
- [ ] Schwarze Tasten im Drum-Modus korrekt behandeln.
- [ ] OCT-Tasten kontextabhängig behandeln.
- [ ] Note-Off-Verarbeitung bei Moduswechsel sicherstellen.
- [ ] Keine hängenbleibenden Noten.
- [ ] Bestehende Modifier und Shortcuts erhalten.
- [ ] STEP/PAD/KEYS eindeutig im Display anzeigen.
- [ ] Optional temporären Wechsel zwischen Performance und Step Editing ermöglichen.

Konkrete neue Tastenkombinationen erst nach vollständiger Analyse der vorhandenen Belegung festlegen.

## Phase 2 – Erweiterte Sequencer-Visualisierung

**Sehr hohe Priorität.**

### 2.1 Drum Grid

- [ ] Mehrere Drum-Lanes gleichzeitig anzeigen.
- [ ] Horizontale Zeitachse.
- [ ] Vertikale Drum-Instrumente.
- [ ] Aktive Steps visualisieren.
- [ ] Aktuelle Drum-Lane hervorheben.
- [ ] Laufenden Playhead anzeigen.
- [ ] Live eingespielte Noten unmittelbar darstellen.
- [ ] Velocity visuell unterscheiden.
- [ ] Parameter Locks und Step Tricks kenntlich machen.
- [ ] Mehrtaktige Patterns unterstützen.
- [ ] Automatisches und manuelles Bar-Follow ermöglichen.

### 2.2 Piano Roll

- [ ] Horizontale Zeitachse.
- [ ] Vertikale Tonhöhenachse.
- [ ] Notenlängen darstellen.
- [ ] Akkorde darstellen.
- [ ] Überlappende Noten korrekt visualisieren.
- [ ] Aktuelle Oktave berücksichtigen.
- [ ] Scale Notes hervorheben.
- [ ] Playhead anzeigen.
- [ ] Live gespielte und aufgenommene Noten visualisieren.
- [ ] Zoom und Scrollen untersuchen.
- [ ] Microtiming berücksichtigen.
- [ ] Bestehende Step- und Chord-Editoren erhalten.

Die Piano Roll muss dieselben Pattern-Daten wie der bestehende LOOM-8-Sequencer verwenden.

### 2.3 Generative Sequencer-Darstellung

- [ ] Gespeicherte Noten von transformierten Noten unterscheiden.
- [ ] Auswirkungen von Weave visualisieren, sofern technisch sinnvoll.
- [ ] Auswirkungen von Conductor visualisieren.
- [ ] Originaldaten nicht unbeabsichtigt verändern.
- [ ] Optional transparente Ghost Notes für transformierte Noten darstellen.

### 2.4 Rendering-Optimierung

- [ ] Bestehendes Hash- und Caching-System wiederverwenden.
- [ ] Unnötige vollständige Bildschirm-Neuberechnungen vermeiden.
- [ ] Playhead möglichst effizient aktualisieren.
- [ ] Tatsächliche Displayauflösung berücksichtigen.
- [ ] Lesbarkeit auf dem kleinen FM-1-Display priorisieren.

## Phase 3 – Recording und Performance Workflow

**Hohe Priorität.**

### 3.1 Note Repeat

- [ ] 1/4
- [ ] 1/8
- [ ] 1/16
- [ ] 1/32
- [ ] Triolische Wiederholungen
- [ ] Synchronisation zur Master Clock
- [ ] Aufnahme wiederholter Noten
- [ ] Velocity-Steuerung

### 3.2 Recording

Bestehende Recording-Funktionen verbessern und leichter zugänglich machen.

- [ ] Overdub
- [ ] Replace
- [ ] Extend
- [ ] Quantisierung
- [ ] Unquantisierte Aufnahme
- [ ] Microtiming
- [ ] Aufnahmezustand eindeutig visualisieren.
- [ ] Automatisches Playhead-Follow.
- [ ] Schneller Wechsel zwischen Spielen, Aufnehmen und Editieren.

### 3.3 Performance-Parameter

Kontextabhängige Belegung der vier Encoder für Velocity, Quantize, Note Repeat, Swing, Gate und Octave untersuchen. Die tatsächliche Belegung muss mit den vorhandenen Encoder-Funktionen kompatibel sein.

## Phase 4 – Automation und Modulation

**Mittlere bis hohe Priorität.**

### 4.1 Automation View

- [ ] Parameter Locks grafisch darstellen.
- [ ] Zeitlichen Verlauf eines Parameters visualisieren.
- [ ] Parameter auswählen.
- [ ] Werte einzelner Steps bearbeiten.
- [ ] Basiswert und automatisierten Wert unterscheiden.
- [ ] Bestehende Automation-Daten wiederverwenden.

### 4.2 Erweiterte Modulationsmatrix

- [ ] Modulationsquellen auswählen.
- [ ] Modulationsziele auswählen.
- [ ] Modulationstiefe einstellen.
- [ ] Positive und negative Modulation.
- [ ] LFO-Routing.
- [ ] Envelope-Routing.
- [ ] Mehrere Ziele pro Quelle untersuchen.
- [ ] Mehrere Quellen pro Ziel untersuchen.
- [ ] Aktive Modulation visuell darstellen.
- [ ] Ressourcenverbrauch messen.

Mögliche Quellen sind LFOs, Envelopes, Velocity, Key Tracking, Random, Performance Macros und Sequencer-Modulation.

Die Priorität und Kombination von Preset-Basiswert, Performance Macros, Parameter Locks, Automation, LFOs, Envelopes und Modulationsmatrix eindeutig definieren. Die bestehende Parameterverarbeitung zuerst analysieren und eine neue Prioritätsreihenfolge erst nach Prüfung implementieren.

## Phase 5 – Performance Macros

**Mittlere Priorität.**

- [ ] Mehrere Parameter einem Macro zuweisen.
- [ ] Parameter unterschiedlicher Tracks gemeinsam steuern.
- [ ] Modulationsbereiche definieren.
- [ ] Positive und inverse Zuweisungen.
- [ ] Macro-Werte visualisieren.
- [ ] Schneller Zugriff über die vier Encoder.
- [ ] Kompatibilität mit Scenes untersuchen.
- [ ] Kompatibilität mit Throws untersuchen.
- [ ] Macro-Automation untersuchen.

Ziel ist die gleichzeitige Veränderung mehrerer musikalischer Parameter während einer Live-Performance.

## Phase 6 – Erweiterte Sound Engines

**Nach Abschluss der grundlegenden UI- und UX-Arbeiten.**

### 6.1 Wavetable-Synthese

Die vorhandene Jacquard-Engine zunächst vollständig analysieren und nach Möglichkeit erweitern.

- [ ] Zwei unabhängige Wavetable-Oszillatoren untersuchen.
- [ ] Oscillator Mix.
- [ ] Wavetable Position pro Oszillator.
- [ ] Unison.
- [ ] Detune.
- [ ] Phase.
- [ ] Oscillator Warp.
- [ ] Zusätzliche Modulationsmöglichkeiten.
- [ ] Bestehenden Wavetable-Import verbessern.

### 6.2 Filter

- [ ] Bestehende Filtermodelle dokumentieren.
- [ ] Zusätzliche Filtermodelle untersuchen.
- [ ] Filter Drive.
- [ ] Erweiterte Resonanz.
- [ ] Filter-Modulation.
- [ ] CPU-Verbrauch vergleichen.

### 6.3 Acid Engine

- [ ] Bestehende Acid-Engine analysieren.
- [ ] Accent verbessern.
- [ ] Slide-Verhalten überprüfen.
- [ ] Filtercharakteristik untersuchen.
- [ ] Bedienung optimieren.

Keine redundante 303-Engine implementieren.

### 6.4 Effekte

- [ ] Bestehende Insert- und Send-Architektur erhalten.
- [ ] Effektparameter besser zugänglich machen.
- [ ] Zusätzliche Effekte untersuchen.
- [ ] Performance-Effektsteuerung verbessern.
- [ ] FX-Routing-Erweiterungen auf Machbarkeit prüfen.

### 6.5 Preset-Import

- [ ] Externen Wavetable-Konverter untersuchen.
- [ ] Kompatibilität mit verbreiteten Wavetable-Formaten.
- [ ] Machbarkeit einer Serum-Preset-Konvertierung untersuchen.
- [ ] Nicht unterstützte Parameter eindeutig kennzeichnen.

Keine vollständige Serum-Kompatibilität versprechen.

## Funktionen, die erhalten bleiben müssen

Acht Instrumentenspuren, bestehende Sound Engines, Pattern-System, Parameter Locks, Step Tricks, Weave, Conductor, Scenes, Song Mode, Arrangement, Mixer, Throws, bestehende Effekte, Track-Farben, MIDI-Funktionalität und bestehende Projekte und Presets, soweit technisch möglich.

## Git-Strategie

`main` bleibt der stabile Entwicklungsstand. Experimentelle Änderungen gehören auf Feature-Branches. Upstream-Änderungen regelmäßig prüfen und kontrolliert integrieren.

- `feature/pad-mode`
- `feature/keys-mode`
- `feature/drum-grid`
- `feature/piano-roll`
- `feature/note-repeat`
- `feature/automation-view`
- `feature/mod-matrix`
- `feature/performance-macros`
- `feature/extended-engines`

## Testing

Für jedes Feature gelten diese Prüfpunkte.

- [ ] Host-Build erfolgreich.
- [ ] Bestehende Tests weiterhin erfolgreich.
- [ ] Neue automatisierte Tests erstellen.
- [ ] Web-Emulator testen.
- [ ] UI-Screenshots dokumentieren.
- [ ] Eingabekonflikte testen.
- [ ] Note-On und Note-Off testen.
- [ ] Recording testen.
- [ ] Track- und Pattern-Wechsel testen.
- [ ] Projektkompatibilität überprüfen.
- [ ] Speicherverbrauch vergleichen.
- [ ] Firmware-Build durchführen, sofern Toolchain verfügbar.
- [ ] Hardware-Test durch den Projektinhaber.

## Release-Roadmap

| Version | Schwerpunkt | Umfang |
| --- | --- | --- |
| v0.0 | Technische Grundlage | Build-System, Architektur und Tests |
| v0.1 | Performance Input | STEP/PAD/KEYS, permanenter Spielmodus, sichtbarer Sequencer und Live-Feedback ohne Änderungen an der Audio-Engine |
| v0.2 | Visual Sequencer | Drum Grid, Piano Roll und Playhead-Follow |
| v0.3 | Live Performance | Note Repeat, verbesserter Recording-Workflow und Performance-Parameter |
| v0.4 | Automation & Modulation | Automation View und erweiterte Modulationsmatrix |
| v0.5 | Performance Macros | Trackübergreifende Macros und erweiterte Live-Steuerung |
| v0.6 und später | Sound Design | Erweiterte Wavetable-Synthese, Filter, Effekte und Preset-Import |

Versionsnummern, Branch-Namen und Reihenfolge sind organisatorische Vorschläge. Technische Machbarkeit anhand des Quellcodes und der Hardware-Ressourcen verifizieren.

## Erster konkreter Arbeitsauftrag an Codex

Ausschließlich mit Phase 0 und anschließend Phase 1 beginnen.

1. Aktuelles Repository vollständig untersuchen.
2. Technische Bestandsaufnahme erstellen.
3. Relevante Dateien, Funktionen und Abhängigkeiten dokumentieren.
4. Annahmen dieser Roadmap anhand des Codes überprüfen.
5. Unveränderten Referenz-Build erstellen.
6. Konflikte bei der Einführung eines permanenten PAD- und KEYS-Modus identifizieren.
7. Feature-Branch anlegen.
8. Kleinstmögliche funktionierende Erweiterung implementieren.
9. Automatisierte Tests erstellen.
10. Änderungen dokumentieren.
11. Pull Request zur Überprüfung erstellen.

Die vollständige Roadmap in `ROADMAP.md` ablegen und abgeschlossene und offene Aufgaben, technische Probleme, Entscheidungen und Testergebnisse in `DEVELOPMENT_STATUS.md` festhalten.

Selbstständig arbeiten. Wesentliche Architekturentscheidungen, inkompatible Änderungen und nicht auflösbare Konflikte vor der Umsetzung abstimmen. Die Phasen nacheinander umsetzen.

Einen funktionierenden Browser-Emulator der Fork priorisieren, damit sich die neuen Bedienkonzepte auf dem iPhone vor dem Flashen ausprobieren lassen.
