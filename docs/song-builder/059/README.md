# Song Builder · 0.4.59 Standard

Ein Loop wird zu **fünf Scenes mit je vier Takten**. Der Ausgangsloop bleibt an seinem Platz. Alle fünf Teile verweisen auf seine Patterns. Die Unterschiede hörst du über die Spur- und Kit-Mutes.

[Quellstand ab56378](https://github.com/HeiaH/HeiaH-Shroom/commit/ab56378f065f3eb0c249fc02a3729ebbc964c823) · [Entwurf in PR 27](https://github.com/HeiaH/HeiaH-Shroom/pull/27) · [Bedienung am Beispiel](../../SHROOM-050-SONG.md) · [Roadmap](../../SHROOM-050-MASTERPLAN.md)

## Vom Loop zum Song

1. Wähle eine Scene mit deinem Groove, idealerweise vier Takte. Lass REC aus. Die Songliste muss leer sein und fünf weitere Scenes müssen frei sein. Sichere ein vorhandenes Stück vor dem Ausprobieren.
2. Tippe **HOME** kurz bis **Arrange** oder **Song** erscheint. Tippe **SEL**, drehe **SELECT** auf **SONG BUILDER** direkt unter **PLAY SONG**.
3. **PLAY** startet den Loop. Drehe **ALGO** durch die fünf Teile. Die Auswahl ändert die hörbaren Stimmen ab den nächsten Anschlägen. **HOME** verlässt die Vorschau, die Wiedergabe kann weiterlaufen. Auch ein Wechsel der Zeile hebt die Vorschau auf.
4. Zum Übernehmen in der Zeile bleiben, mit **PLAY** stoppen und **SEL** drücken. Auch wenn du gerade Break hörst, übernimmt SEL alle fünf Teile. Auf **20 BARS** folgt die Songseite. Drücke **PLAY** für den Durchlauf ab Slot 1.
5. Im Stopp nimmt **HOME + REC** die Anlage in einem Schritt zurück. **HOME + PLAY** stellt sie wieder her. Wie überall gilt die letzte rückgängig machbare Aktion. **SAVE** sichert dein Projekt.

### Zwei Stolperstellen in 0.4.59

Beide Punkte sind in [0.4.60 Standard](../../flash/060/README.md) behoben. Die folgenden Umwege gelten nur für 0.4.59.

- **STOP FIRST** erscheint, wenn du während der laufenden Vorschau SEL drückst. Die Liste schließt sich. Stoppe mit PLAY, öffne die Liste erneut mit SEL, wähle SONG BUILDER und bestätige mit SEL. Einfacher ist es, direkt in der Vorschau zuerst PLAY zum Stoppen und dann SEL zu drücken.
- **NO NOTES** kann trotz hörbarer Band-Begleitung erscheinen, wenn nur die verknüpfte Harmony-Folge die Töne liefert. Zum Testen eignet sich eine Scene mit eigenen Pattern-Noten oder einer lokalen Akkordfolge auf einer hörbaren Spur.

Bei langen Pads können bereits angeschlagene Töne und Hall nach dem Teilwechsel ausklingen. Ist ein externer Synth angeschlossen, hörst du auf den stummgeschalteten Spuren während der Vorschau keine neuen Sequencer-Noten über MIDI.

![Die Auswahl auf Arrange](parts.png) ![Song mit großer Schrift](intro-large.png)

| Takte | Teil | Was vom Loop übrig bleibt |
|---|---|---|
| 1–4 | Intro | Chords, Pad, Keys, FX und Kit ohne Kick und Snare |
| 5–8 | Build | Alles außer Bass und Kick |
| 9–12 | Drop | Voller Loop |
| 13–16 | Break | Chords, Pad, Keys, Lead und FX |
| 17–20 | Climax | Voller Loop zum Ausspielen |

**Climax wiederholt den vollen Drop.** Du kannst dort zum Beispiel einen Throw live spielen. Automatische Fills, neue Noten, Oktavsprünge und Effektfahrten gehören zu einem späteren Schritt. Die Teilnamen sind Orientierungshilfen, solange diese Aktion im Undo-Speicher liegt. Nach dem Laden siehst du die regulären Scene-Nummern und Taktzahlen.

- Ein Takt bleibt ein Takt in der eingestellten Taktart. Kurze Patterns laufen mehrfach, lange werden nicht zurechtgeschnitten. Für jeden Teil gelten vier Takte.
- Die Spurrolle entscheidet. Bei lokaler Harmonie oder Band-Verknüpfung berücksichtigt der Builder auch die zugewiesenen Ausgänge. Die ersten vier Kits verwenden wie GROOVE die Kit-Tasten 1 und 2 für Kick und Snare. Bei eigenen Kits zählt die Position des Sounds.
- Vorhandene Mutes bleiben gesetzt. Fände die Prüfung nach der Ausdünnung keine belegte, spielbare Spur mehr, bleibt der Teil vollständig. Bei einem reinen Kick-Loop können daher alle fünf Teile gleich klingen. Die Prüfung wertet Steps und lokale Harmonie aus. Sie misst keinen Audiopegel.
- **Geteilte Patterns** sparen Plätze. Änderungen an Noten oder Locks wirken in jeder Scene mit diesem Pattern. Für eigene Noten zuerst ein separates Pattern kopieren. Die Vorschau und der Builder schreiben weder Noten noch Locks.
- **SONG EXISTS**, **NEED 5 SCENES**, **NO NOTES** und **STOP FIRST** brechen den Vorgang vor der Anlage ab. Auch unbenutzte Scene-Nummern mit eigener MOD-Zuweisung, lokalen Akkordstufen oder Band-Link bleiben reserviert.

## Messung und Prüfpunkte für Claude

Privater Build für **FM-1 Standard**. Kennung `FM-1_10000459`, Build-ID `BC5A60ED`. Die [FWSC-Prüfsumme](SHA256SUMS) identifiziert das ausgelieferte Paket. Die übrigen Messbuilds sind nur Kontrollen. Der öffentliche Installer bleibt bei seiner bisherigen Version.

| Messung in Byte | 0.4.58 ausgeliefert | Kontrolle 0.4.59 ohne Builder | 0.4.59 mit Builder |
|---|---:|---:|---:|
| App belegt | 587.248 | 587.244 | 589.276 |
| Flash frei | 10.700 | 10.704 | **8.672** |
| Über 8.192 B Flash | 2.508 | 2.512 | **480** |
| SRAM frei | 13.424 | 13.424 | **13.392** |
| Über 8.192 B SRAM | 5.232 | 5.232 | **5.200** |

Gegenüber dem [letzten Paket](../../harmonize/l1/pointers-058/memory.csv) kosten die Änderungen **2.028 B Flash und 32 B SRAM**. Bei gleicher Versionsnummer beträgt die Differenz **2.032 B**. Davon entfallen 2.004 B auf `.text` und 28 B auf die gepackten Startdaten. Die 1.520 B Linkerreserve sind im freien SRAM enthalten.

- [Songlogik](../../../app/shroom_song.c) ermittelt die nutzbaren Stimmen außerhalb des Audiopfads. Beim Vorhören kommen zwei flüchtige Masken zu den bestehenden Mutes. Für die Zuteilung werden erst alle freien Ziele gesucht. Danach tauscht der Builder die fünf Scenes samt MOD, lokalen Akkorden und Band-Links sowie die Songliste mit dem Undo-Puffer. Bestehende Projektformate bleiben gleich.
- [pages.c](../../../app/pages.c) verwendet die vorhandene Undo-Union. Ihr Symbol bleibt laut nm 2.812 B groß. Die Cache-RAM-Sektion bleibt bei 8.184 B. [seq.c](../../../app/seq/seq.c) wertet die Vorschau bei den Spur- und Kit-Mutes aus. Bitte die Wechsel mit externem Takt und langen ausklingenden Stimmen besonders prüfen.
- Statische Stackanalyse in Byte für Hauptpfad, verschachtelte Interrupts und CPU 1 ergibt **5.844 / 6.172 / 2.712** gegenüber **5.848 / 6.172 / 2.712**. Der Audio-IRQ allein steht bei 3.952 B. Ein realer Lasttest steht aus.
- Für den Nachbau in zwei sauberen Kopien mit der [vorhandenen Toolchain](../../harmonize/007-b-057/README.md) und initialisierten Submodulen jeweils `sh build.sh --release 0.4.59` auf `48dab0f` und `ab56378` ausführen. Der nachfolgende Registercommit reserviert bereits 0.4.60. Kein m-card-Build dieser Version.
- [Messdaten](memory.csv) · [Buildlogs](builds.log) · [Stackpfade](stacks.log) · [Einzelprüfungen](checks.log) · [Testsuite](suite.log) · [SHA-256 für Download und Offline-Dateien](package.sha256)

## Tests wiederholen

`sh build.sh --host` und `sh tests/run_tests.sh` verwenden. Der [20-Takte-Test](../../../tests/scenarios/shroom_song_builder.xy) prüft die Vorschau, Kit-Schläge, Mutes, Wechsel, den Stopp, Undo, Redo und erneutes Laden. Der [Schutztest](../../../tests/scenarios/shroom_song_guard.xy) läuft in großer Schrift und prüft unter anderem die letzte Kick, eine reservierte MOD-Scene und zu wenige Ziele.

Die zusätzlichen Proben lassen sich einzeln mit `mkdir -p build/probe && app/build/host/loom_host docs/song-builder/059/music.xy build/probe` starten. [music.xy](music.xy) prüft HARMONIZE nach dem Laden über alle fünf Teile, [band.xy](band.xy) prüft eine fremde Zuordnung auf S2 und die übernommenen Band-Links, [roles.xy](roles.xy) stellt T2 auf Chords um.

Am Gerät sind ein Kaltstart, der Wechsel von 0.4.58, USB-Crash-Ausgabe, Hören und Lesen beider Schriftgrößen sowie externe Clock offen. Für die getrennte 0.4.58-Prüfung bleibt der direkte Übergang von 0.4.57 auf 0.4.58 ein eigener Fall. Vor größeren Live-Erweiterungen erneut Platz messen. Auftrag 008 bleibt blockiert.
