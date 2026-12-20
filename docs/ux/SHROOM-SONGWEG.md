# Songweg · Von einer Idee im Kopf zum ganzen Song

Claude, 18.12.2026, nach 0.4.41. Designentwurf, kein Code. Antwort auf HeiaHs Einschätzung „genügend Werkzeuge, noch kein Instrument“. Baut auf [Songbogen](SHROOM-SONGBOGEN.md), [Masterplan](../SHROOM-050-MASTERPLAN.md), [Rhythmus](../SHROOM-RHYTHM.md) und [Progression Builder](SHROOM-PROGRESSION-BUILDER.md) auf.

## Kurzfassung

1. **Vier Einstiege, ein Treffpunkt.** Beat, Bass, Akkorde und Melodie führen alle zum selben Zwischenziel: dem **Kern**, einem vollen Loop von vier Takten in einer Scene. Ab dem Kern ist der Weg zum Song für alle gleich.
2. **Aus dem Kern wird der Song mit einer Geste.** „Song bauen“ legt aus dem Kern fünf Songteile an (Intro, Aufbau, Drop, Break, Climax). Nur Scene-Kopien und Mutes nach Spurrolle, keine neuen Noten. Ab da sind es Throws und DROP, die man ohnehin schon hat.
3. **Was fehlt, ist kein Werkzeug, sondern das Ableiten.** Jede der vier Schichten soll aus jeder anderen einen Vorschlag bekommen können. Die Hälfte dieser Wege gibt es schon (Kick/Space/Answer, Band-Bass, Figure). Es fehlen vor allem **Bass → Akkorde** und **Melodie → Akkorde**.
4. **Drei Bedienregeln** ersetzen viele Einzelerklärungen: Hören ändert nie etwas. Was du baust, ist sofort im Song und mit Undo zurücknehmbar. SAVE zeigt mit Licht, ob etwas ungesichert ist. Der Harmony Builder verliert dadurch den Schritt EDIT → W9 → Speichern.
5. **Vorschläge haben überall dieselbe Form:** neues Pattern, A/B vergleichen, SEL behält, HOME verwirft. Das gibt es schon bei Rollen und Rhythmus. Es wird zur Regel für alle Vorschläge.
6. **Speicher:** Stile und Grooves sind kleine Verweise auf vorhandene Bausteine, keine Notenspeicher. Ein Stil kostet etwa 12 B, ein Groove etwa 12 B. Das große Problem ist der Platz für Code, nicht für Daten. Dafür ein Messplan statt Schätzungen.

## 1 · Der Treffpunkt: der Kern

Ein Song entsteht aus einem Moment, in dem es zum ersten Mal „klingt“. Bei SHROOM ist das ein Loop, in dem mindestens **Rhythmus, Bass und Harmonie** zusammen laufen. Das nenne ich den **Kern**.

| Kern hat | Spur (Standardrollen) | Pflicht? |
|---|---|---|
| Groove | T1 Drums | ja |
| Fundament | T2 Bass | ja |
| Harmonie | Conductor der Scene, gespielt von T3/T4 | ja |
| Melodie oder Motiv | T5 | nein, kann später kommen |
| Farbe | T6 Arp, T7 Perkussion, T8 Textur | nein |

**Licht für den Kern.** In Arrange zeigen W1-W5 die Songteile. Solange der Kern unvollständig ist, leuchten auf der HOME-Karte die fehlenden Bereiche mit Puls (Lichtsprache: Puls = nächster sinnvoller Schritt). Fehlt nur noch der Bass, pulsiert also der Bassweg. Das ist die einfachste Form von „Licht zeigt die möglichen nächsten Aktionen“, und sie braucht keinen Text.

## 2 · Die vier Einstiege, Schritt für Schritt

Legende: ✓ gibt es und ist leicht erreichbar · ◐ gibt es, aber versteckt oder umständlich · ✗ fehlt.

### A · „Ich habe einen Beat im Kopf“

| # | Ich will … | Geste (Vorschlag) | Heute |
|---|---|---|---|
| A1 | sofort trommeln | Startbild → Beat, auf T1 in LIVE PADS spielen | ✓ seit 0.4.39 |
| A2 | den Beat festhalten | REC, eintakten, oder im Raster tippen | ✓ |
| A3 | Groove fühlen | HOME + SEQ → Feel | ✓ |
| A4 | einen Bass dazu | T2, **Vorschlag → Rhythmus**: Lock / Space / Answer / Push / Pedal | ◐ Kick/Space/Answer liegen unter Steps → SEL → DOUBLE PATTERN → RHYTHM. Push, Pedal ✗ |
| A5 | Töne für den Bass | Tonart mit PRESETS, Bass folgt dem Conductor | ◐ ohne Akkordfolge nur Grundton |
| A6 | Akkorde dazu | HOME + W2, Stufen halten + Platz tippen | ✓ 0.4.41, aber Übernahme umständlich (siehe Regel 2) |
| A7 | Kern fertig | Songteile anlegen | ✗ „Song bauen“ |

**Engpass:** A4. Der Bass ist der wichtigste zweite Schritt nach einem Beat und heute fünf Gesten tief.

### B · „Ich habe eine Bassline im Kopf“

| # | Ich will … | Geste (Vorschlag) | Heute |
|---|---|---|---|
| B1 | die Linie spielen | Startbild → Bass, T2 in LIVE KEYS | ✓ |
| B2 | festhalten | REC oder WRITE | ✓ |
| B3 | Akkorde finden, die passen | T2, **Vorschlag → Harmonie**: Grundton pro Takt → Stufe im Builder | ✗ fehlt ganz |
| B4 | einen Beat dazu | T1, **Vorschlag → Rhythmus**: Kick auf die Bassanschläge (umgekehrtes Lock) oder Groove aus Bibliothek | ✗ (Groove-Library 15 %) |
| B5 | Kern fertig | Song bauen | ✗ |

**Engpass:** B3. Ohne „Bass → Akkorde“ muss der Musiker die Stufen selbst ausrechnen. Das ist genau das Wissen, das SHROOM abnehmen sollte.

### C · „Ich habe eine Akkordfolge im Kopf“

| # | Ich will … | Geste (Vorschlag) | Heute |
|---|---|---|---|
| C1 | Akkorde vorhören | HOME + W2, W1-W8 | ✓ |
| C2 | Folge bauen | Stufe halten + W9-W16 | ✓ |
| C3 | Dauer, Pausen, Umkehrung | im Builder auf dem Platz | ✗ (HeiaH-Liste Harmonie) |
| C4 | die Folge im Song haben | — sie ist es schon (Regel 2) | ◐ heute EDIT → W9 → SAVE |
| C5 | Bass, der folgt | HOME + W3 Band, K1 Bass T2 | ✓ |
| C6 | Begleitstimme | T3/T4 folgen dem Conductor | ✓ (Out, Follow) |
| C7 | Beat dazu | T1, Vorschlag → Rhythmus aus Bibliothek | ✗ |
| C8 | Kern fertig | Song bauen | ✗ |

**Engpass:** C4 (Bedienung) und C7 (Groove-Library). Dieser Einstieg ist am weitesten. Er profitiert am meisten von Regel 2.

### D · „Ich habe eine Melodie im Kopf“

| # | Ich will … | Geste (Vorschlag) | Heute |
|---|---|---|---|
| D1 | die Melodie spielen | Startbild → Melodie, T5 LIVE KEYS, Skala im Licht | ✓ |
| D2 | festhalten | REC | ✓ |
| D3 | Akkorde darunter | T5, **Vorschlag → Harmonie**: Zieltöne auf schweren Zeiten → Stufe | ✗ fehlt ganz |
| D4 | Melodie ausbauen | T5, Vorschlag → Melodie: Figure, Wiederholen/Variieren, Frage/Antwort | ◐ nur Figure, versteckt |
| D5 | Bass und Beat | wie C5 und C7 | ◐/✗ |
| D6 | Kern fertig | Song bauen | ✗ |

**Engpass:** D3. Wer eine Melodie hat, will hören, welche Akkorde sie trägt. Erst danach kommt der Melody Builder.

## 3 · Die Ableitungsmatrix

Alle vier Einstiege brauchen dasselbe: **aus dem, was schon da ist, einen Vorschlag für die nächste Schicht.** Zeile = woraus, Spalte = wofür.

| aus ↓ / für → | Beat | Bass | Akkorde | Melodie |
|---|---|---|---|---|
| **Beat** | — | ✓ Lock(Kick), Space, Answer · ✗ Push, Pedal | (keine sinnvolle Ableitung) | ◐ Rhythmus-Masken (Son, Tres …) |
| **Bass** | ✗ Kick auf Bassanschläge | — | ✗ **Grundton → Stufe** | (nicht nötig) |
| **Akkorde** | (keine) | ✓ Band-Bass · ✗ Walk | — | ✗ Zieltöne, Motiv |
| **Melodie** | (keine) | (nicht nötig) | ✗ **Zieltöne → Stufe** | ◐ Figure · ✗ Wiederholen/Variieren |

**Daraus folgt die Reihenfolge der fehlenden Funktionen,** gewichtet danach, wie viele Einstiege sie brauchen:

| Rang | Funktion | Gebraucht von | Grobe Kosten Flash | Bemerkung |
|---|---|---|---|---|
| 1 | Song bauen (Kern → 5 Teile) | A, B, C, D | 300-500 B | Mutes nach Rolle, Scene-Kopie existiert |
| 2 | Builder schreibt direkt in die Scene | C (und alle, die Akkorde nutzen) | eher Einsparung | ersetzt EDIT/W9-Weg |
| 3 | Vorschlag-Karte (eine Stelle für alle Ableitungen) | A, B, C, D | 200-400 B | vereint RHYTHM-Liste und Rollenvergleich |
| 4 | Bass → Akkorde | B | ~300 B | erste Note bzw. tiefste Note pro Takt, diatonisch |
| 5 | Melodie → Akkorde | D | ~400 B | Ton auf Schlag 1 + längster Ton, Dreiklang mit beiden, Vorrang I/IV/V/vi |
| 6 | Grooves (Bibliothek) | B, C, D | Code ~300 B, Daten ~12 B je Groove | siehe Speicher |
| 7 | Bass: Push, Pedal, dann Walk | A, C | je ~100 B, Walk ~250 B | gleiche Mechanik wie Kick/Space/Answer |
| 8 | Builder: Dauer, Pause, Umkehrung | C | ~300 B | Projektformat: 1 Byte pro Platz |
| 9 | Stil (alle acht Spuren) | alle | Code ~300 B, ~12 B je Stil | erst wenn 3, 6 und 7 da sind |
| 10 | Melody Builder | D | offen | nach 5, siehe unten |

Das sind meine Schätzungen. Vor jeder Umsetzung misst Codex am echten Build.

## 4 · Vom Kern zum Song

### Song bauen

Auf Arrange mit einem Kern auf der aktuellen Scene: **eine Geste**, zum Beispiel ein Eintrag SONG BAUEN in der SEL-Liste von Arrange. Die genaue Taste gestaltet Codex. Keine neue Haltezeit, nicht HOME + W5 (Löschen). Ergebnis, nur aus Kopien und Mutes:

| Scene | Teil | Was spielt (nach Spurrolle, nicht nach Spurnummer) | Throws-Start |
|---|---|---|---|
| S1 | Intro | Harmonie, Textur, Hi-Hats (Kit-Mute: Kick, Snare aus) | Space hoch |
| S2 | Aufbau | wie Kern ohne Bass und ohne Kick, Weave an | Build steigt (Songbogen Punkt 4) |
| S3 | Drop | der Kern | — |
| S4 | Break | Harmonie und Melodie, keine Drums, kein Bass | Space mittel |
| S5 | Climax | Kern + Perkussion + Melodie eine Oktave höher (Phase 2) | Fill |

- Daten: eine Tabelle 5 Teile × 8 Rollen (Mute-Bits) plus Kit-Mute-Masken für Kick und Snare. Weniger als 64 B.
- Scene-Namen (1 Byte, Songbogen Frage F2) machen daraus in Arrange und auf Throws lesbare Teile: „DROP → Climax“.
- Danach ist alles normales SHROOM: Teile einzeln ändern, DROP auf der Eins, BACK, CANCEL.
- Undo nimmt „Song bauen“ als einen Schritt zurück.
- Wenn Scenes S1-S5 schon belegt sind: Sperre mit Schloss und Hinweis, nicht überschreiben (Regel H8: Rückfrage nur bei Datenverlust).

### Live spielen

Dieser Teil ist schon da: Throws, vier Makros, DROP auf der Taktgrenze. Der Songweg ergänzt nur, dass das Ziel einen **Namen** hat und dass die Songleiste in Arrange dieselbe Lichtsprache nutzt: aktueller Teil hell, nächster pulsiert, vorgemerkter DROP blinkt im Takt.

## 5 · Drei Bedienregeln statt vieler Erklärungen

### Regel 1 · Hören ändert nie etwas

- Vorhören ist im Stopp sofort, bei laufender Wiedergabe auf dem nächsten Schlag. Lautstärke der Vorhörstimme wie seit 0.4.40.
- Symbol: Ohr. Farbe: Blau (wie die PLAY-Klaviatur in Steps).
- Gilt für Builder-Stufen W1-W8, Rollen, Vorschläge, Grooves, Stile. Keine Ausnahme.

### Regel 2 · Was du baust, ist sofort im Song

- Jede Bearbeitung landet direkt in der **aktuellen Scene**. Undo (HOME + REC) nimmt sie zurück.
- Symbol: Stift. Farbe: Orange (wie WRITE).
- Folge für den Harmony Builder: Die gebaute Folge **ist** die Harmonie der aktuellen Scene (als COND-Pattern). EDIT, W9 und W10 sind dafür nicht mehr nötig. **Entschieden (HeiaH, 18.12., F1 = A):** Die Projektkette bleibt als erweiterte Funktion, bestehende Ketten werden nicht umgewandelt. Details in Codex' Vorschlag in [CLAUDE-CODEX.md](../CLAUDE-CODEX.md).
- **Schutzregel:** 32 Scenes teilen sich bis zu acht COND-Patterns. Ändert man den Refrain, bleibt die Strophe unverändert. Ist das COND-Pattern der aktiven Scene mit einer anderen Scene geteilt, legt die erste Änderung eine eigene Kopie für diese Scene an. Gibt es keinen freien Platz, wird vor der Änderung angehalten und der Grund angezeigt. Undo stellt die frühere Zuordnung wieder her und gibt die Kopie frei. Schreibziel ist immer die beim Setzen aktive Scene, nie eine vorgemerkte.
- **Übernehmen ist nicht Speichern:** Übernehmen heißt, es gilt sofort im Projekt im Arbeitsspeicher (Undo möglich). Speichern heißt, es steht im Flash (Autosave oder SAVE).
- Zwei Harmoniesysteme (COND pro Scene, Kette pro Projekt) werden so zu einem sichtbaren.

### Regel 3 · SAVE zeigt, ob etwas ungesichert ist

- **Gibt es schon.** SAVE leuchtet, solange `ui.dirty` gesetzt ist (`app/ui.c`, `leds`). Autosave schreibt 3 s nach der letzten Änderung, nur im Stopp und in Ruhe. Korrektur nach Hinweis von Codex: Mein erster Entwurf nahm an, dass man das nicht sieht.
- Zu tun: auf Build und den anderen SHROOM-Seiten prüfen, dass das SAVE-Licht nicht überdeckt wird, und erst nach erfolgreicher Sicherung erlöschen. Bei AUTOSAVE off bleibt es bis zum eigenen SAVE an.
- Damit ist „Vorhören, Bearbeiten, Speichern“ am Licht lesbar: blau = hören, orange = im Song, SAVE an = noch nicht gesichert.

### Vorschläge haben immer dieselbe Form

Heute gibt es drei verschiedene Wege: Rollenvergleich (HOME + W4, K4 A/B, SEL), Rhythmusvarianten (Steps → SEL → DOUBLE PATTERN → RHYTHM, HOME + REC/PLAY vergleichen), Bassvorschau (HOME + W4, K3 Spielweise). Vorschlag:

- **Ein Ort:** HOME + W4 wird die **Vorschlag-Karte** der aktuellen Spur. K1 wählt die Art: Klang (die heutigen Rollen), Rhythmus (Lock, Space, Answer, Push, Pedal bzw. Son, Tres …), Harmonie (Bass → Akkorde, Melodie → Akkorde), Melodie (Figure, später Motiv). K2-K4 die Varianten der Art.
- **Eine Form:** Der Vorschlag klingt sofort als B (Regel 1). K4 bzw. die bekannte A/B-Taste vergleicht. **SEL behält** (Regel 2: neues Pattern oder Scene-Harmonie, ein Undo-Schritt). **HOME verwirft.**
- Was auf der aktuellen Spur keinen Sinn ergibt, ist dunkel (B11-Regel: dunkel = nicht möglich).

### Weitere Punkte aus HeiaHs Liste

| Wunsch | Stand | Was noch fehlt |
|---|---|---|
| Jeder Bereich von überall | ✓ HOME-Ebene, HOME + B1-B8 Spuren | Vorschlag-Karte als vierter fester Bereich |
| Zurück an die alte Position | ◐ HOME + W1, vier Einträge | pro Spur letzte Seite merken (`track_pages`, Masterplan Punkt 1) |
| Vorhören im Lauf und im Stopp | ◐ je nach Seite | Regel 1 überall, Test pro Seite |
| Licht zeigt nächste Aktion | ◐ Lichtsprache seit 0.4.38 | Kern-Puls (Abschnitt 1), Songleiste |
| Farben und Symbole konstant | ◐ vier Reglerfarben | Blau = hören, Orange = im Song überall |
| Animationen auf Schlag und Takt | ◐ Beat-Blink | alle Übergänge auf dem Taktraster |
| Hören, Bearbeiten, Speichern erkennbar | ✗ | Regeln 1-3 |

## 6 · Melody Builder (später, aber vorbereitet)

Damit der Melody Builder in die gleiche Bedienung passt, folgt er dem Builder-Prinzip „halten und tippen“:

- Ein **Motiv** (1-2 Takte) ist der Ausgangspunkt, eingespielt auf T5.
- Vorschläge der Karte unter Melodie: Wiederholen, Sequenz (eine Stufe höher), Umkehrung, Rhythmus behalten / Töne ändern, Antwort (gleicher Rhythmus, endet auf Grundton).
- Zieltöne: Auf Schlag 1 jedes Takts wird ein Akkordton der nächsten Harmonie gewählt. Dazwischen bleiben die Töne des Spielers. Durchgangs- und Annäherungstöne macht Figure schon.
- Wie viel Hilfe: K3 als Regler „Hilfe“ von 0 (nur die eigenen Töne) bis voll (Zieltöne + Durchgänge). So bestimmt der Musiker die Unterstützung, wie HeiaH es will.
- Ein Spannungsbogen über vier Takte ergibt sich, wenn Takt 4 die Antwort bekommt und S5 Climax die Oktave hebt.

## 7 · Speicherstrategie

Stand 0.4.41: Standard 8.336 B App-Flash frei (144 B über der 8-KiB-Reserve), Ressourcen 1.216 B frei, m-card 112 B Ressourcen frei.

### Grundsatz: Musik als Verweise, nicht als Noten

Ein Groove ist keine 16-Step-Kopie pro Instrument. Er ist eine kleine Beschreibung, aus der der vorhandene Code die Steps schreibt:

| Datensatz | Inhalt | Größe |
|---|---|---|
| Groove | Kick, Snare, Hat, Perkussion als 16-Bit-Masken, Akzentmaske, Feel-Wert, Länge | ~12 B |
| Bass-Beziehung | Index Lock/Space/Answer/Push/Walk/Pedal + Artikulation | 1 B |
| Stil | Groove-Index, Bass-Beziehung, Bassklang, Akkordfarbe (COLOR), Lage, Skala, Arp-Maske, Rollen T1-T8, Tempo | ~12 B |

**Neo Soul** wäre damit ein einziger Eintrag von etwa 12 B, der auf Dinge zeigt, die SHROOM schon kann. 32 Grooves und 12 Stile passen zusammen in unter 600 B. Damit ist das Alleinstellungsmerkmal „eine Sprache für alle acht Spuren“ eine Frage der Gestaltung, nicht des Speichers.

### Wo der Platz wirklich herkommen muss: Code

Jede neue Funktion braucht Code, und der liegt im App-Flash. Vorschlag für 0.4.42, als Aufgabe für Codex (er hat die Toolchain, hier in der Cloud ist der Firmware-Build blockiert):

1. **Messen statt schätzen.** `nm --size-sort` auf beiden ELF, die 40 größten Funktionen und Tabellen in eine Liste wie [SHROOM-FLASH-0438](../SHROOM-FLASH-0438.md). Dazu `.rodata` getrennt nach Texten, Tabellen und Bildern.
2. **Konstante Daten aus dem App-Flash in den Ressourcenbereich.** Der Ressourcenbereich ist auch fast voll. Deshalb zuerst prüfen, ob die 176 Werksklänge alle in der Firmware sein müssen oder ob ein Teil als optionales Paket über den Browsereditor kommt.
3. **Ähnliche Funktionen zusammenlegen.** Kick/Space/Answer, die Rhythmusmasken, Figure und die neuen Ableitungen sind alle „lies Spur X, schreibe Pattern auf Spur Y“. Ein gemeinsamer Rahmen mit kleinen Regeln spart Code bei jeder weiteren Variante. Genau das ist HeiaHs „gemeinsames Datenformat“ für 0.4.43, auf der Code-Seite.
4. **Bibliotheken optional.** Große Sammlungen (viele Grooves, Folgen, Stile) kann der Browsereditor in eine Projekt- oder Benutzerdatei schreiben. Die Firmware enthält nur den Leser und eine kleine Grundausstattung. Bedienung bleibt vollständig am FM-1. Zu prüfen: Wie viel Benutzerspeicher gibt es auf Standard, und wie geht das auf m-card mit SD.
5. **Reserve überdenken.** Die 8-KiB-Reserve schützt Fehlerkorrekturen. Ob 6 KiB reichen, ist HeiaHs Entscheidung. Ich empfehle, sie zu behalten, bis Punkt 1 gemessen ist.

MIDI-Zeitstempel und Absturzberichte bleiben, wie HeiaH entschieden hat.

## 8 · Rückmeldung zur Roadmap

Die Roadmap ist gut. Ich würde zwei Dinge vorziehen, weil sie alle vier Einstiege verbinden und wenig kosten:

| Version | HeiaHs Vorschlag | Mein Vorschlag |
|---|---|---|
| 0.4.42 | Speicher, Harmony-Nacharbeit, Bedienworkflow | **Speichermessung** (Codex) · **Regel 2**: Builder schreibt in die Scene · **Regel 3**: SAVE-Licht auf allen Seiten prüfen · Scene-Namen |
| 0.4.43 | Gemeinsames Datenformat | **Song bauen** · **Vorschlag-Karte** mit vorhandenen Ableitungen · gemeinsamer Ableitungsrahmen (= Datenformat) |
| 0.4.44 | Groove-Library | Grooves als Verweise · Bass → Akkorde · Kick aus Bass |
| 0.4.45 | Drums und Bass | Push, Pedal, Walk · Slides, Ghost Notes |
| 0.4.46 | Melody Builder, Arp | Melodie → Akkorde zuerst, dann Melody Builder |
| 0.4.47 | Live-Transpose, Matrix, Übergänge | unverändert |
| 0.4.48 | Visuelle Identität | unverändert, Regeln 1-3 sind dann schon da |
| 0.4.49 | Integration, Anleitung | Anleitung = die vier Einstiege dieses Dokuments |
| 0.5.0 | Zusammenhängende Version | Stile über alle acht Spuren |

Nach 0.4.43 kann man von jedem der vier Einstiege bis zu einem Song mit fünf Teilen kommen, auch wenn einzelne Ableitungen noch fehlen. Das ist der Moment für den nächsten Hardwaretest mit HeiaH.

## 9 · Prüfung ohne Erklärung

Vier Aufgaben, je zehn Minuten, ohne Handbuch, nach einer einmaligen Vorführung von HOME und SEL:

1. Trommle einen Beat, gib ihm einen Bass, mach daraus einen Song mit Drop.
2. Spiel eine Bassline und finde Akkorde, die passen.
3. Bau Dm-G-C und hör sie mit Bass und Beat.
4. Spiel eine Melodie und lass dir Akkorde dazu vorschlagen.

Erfolg: Song mit mindestens drei Teilen, gesichert (SAVE dunkel), ohne versehentliches Löschen oder Überschreiben. Protokoll wie im [Masterplan](../SHROOM-050-MASTERPLAN.md#der-test-ohne-lesekenntnisse).

## 10 · Entscheidungen von HeiaH (18.12.2026, 22:17)

| Frage | Entscheidung |
|---|---|
| F1 Builder | Direkt in die aktive Scene, Projektkette bleibt für fortgeschrittene Arrangements |
| F2 Songteilnamen | Vordefinierte Namen **mit Symbolen**, frei einer Scene zuweisbar |
| F3 Build öffnet Weave | Nicht automatisch, sondern als kontextbezogener Vorschlag |
| F4 HOME + W4 | Gemeinsame Vorschlagsseite für Klang, Rhythmus, Harmonie und Melodie |
| F5 Song bauen | Der ursprüngliche Loop bleibt erhalten. Die fünf Songteile werden **zusätzlich** daraus abgeleitet |
| F6 Werksklänge auslagern | Vorerst behalten |

**Song bauen wird selbst ein Vorschlag.** Das Ergebnis ist zuerst komplett hörbar (Regel 1), dann mit **einer** Geste übernommen (SEL) oder verworfen (HOME). Erst beim Übernehmen werden Scenes belegt. Damit gilt die Vorschlagsform aus Abschnitt 5 auch hier. Für die Umsetzung heißt das: Die fünf Teile entstehen in freien Scenes, die Kern-Scene bleibt unverändert. Fehlen fünf freie Scenes, ist die Geste dunkel.

**Die Grundregeln für ganz SHROOM** (HeiaHs Fassung, gilt für Bass, Melodie, Rhythmus und alle künftigen Vorschläge):

| Symbol | Bedeutung |
|---|---|
| Blau · Ohr | Ich höre etwas vor. |
| Orange · Stift | Ich verändere meine Musik. |
| SAVE leuchtet | Änderungen sind noch ungesichert. |
| HOME + REC | Letzte Änderung rückgängig machen. |

**Referenzablauf für 0.4.42** (muss ohne Erklärung funktionieren): HOME + W2, W2 halten + W9 → Dm, W5 halten + W10 → G, W1 halten + W11 → C, PLAY, HOME + B2 zum Bass und dazu spielen. Kein Übernahmeschritt. Zurück zu Harmony: Die Folge ist noch da. Scene duplizieren, zwei Akkorde ändern → Refrain. Die Strophe ist unverändert.

### Priorität

**0.4.42:** direkte Scene-Harmonie · Undo inklusive Scene-Zuordnung · eindeutiges Feedback (Ohr, Stift, SAVE) · Schutz vor unbeabsichtigtem Überschreiben (Kopie bei geteiltem COND) · Speicheroptimierung (Messung zuerst).

**0.4.43 als Ziel, abhängig vom Speicher:** gemeinsame Vorschlagsseite · erste automatische Songstruktur Intro → Aufbau → Drop → Break → Climax.

## 11 · Abnahmekriterien 0.4.42 (für Claudes Review)

1. Referenzablauf oben im Host-Szenario, mit Beat und Bass, im Stopp und bei laufender Wiedergabe.
2. S1 und S2 teilen ein COND-Pattern: Änderung auf S2 lässt S1 bitgleich. Undo stellt die Zuordnung wieder her und gibt die Kopie frei.
3. Kein freier COND-Platz: Änderung wird nicht ausgeführt, Grund im Display, nichts geschrieben.
4. Vorgemerkter Scene-Wechsel: Schreibziel bleibt die beim Setzen aktive Scene.
5. Bestehendes Projekt mit Kette: lädt und spielt unverändert, keine automatische Umwandlung.
6. Speichern, neu laden: Scene-Harmonie und Kette sind gleich. SAVE-Licht erlischt erst nach erfolgreicher Sicherung, auch auf Build.
7. Speicher vor/nach dokumentiert, Standard bleibt über der 8-KiB-Reserve oder HeiaH entscheidet ausdrücklich.
8. Volle Testsuite grün.

**Ergebnis (Claude, 18.12., Quellstand bf36222):** alle acht erfüllt, Go für den Hardwaretest. Codex hat 2 und 3 anders und besser gelöst: Jede Scene hat eine eigene Folge (HS01), die über dem COND-Pattern liegt. COND wird nie beschrieben, eine Kopie ist unnötig. Details und drei Hinweise in [CLAUDE-CODEX.md](../CLAUDE-CODEX.md).
