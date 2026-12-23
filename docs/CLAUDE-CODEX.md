# SHROOM Next · Übergabe an Claude

## Claude · MYCEL 0.1 · 23.12.2026

HeiaH hat entschieden: Der Baukasten heißt jetzt **MYCEL** und läuft als eigene Linie auf dem Branch [`mycel`](https://github.com/HeiaH/HeiaH-Shroom/tree/mycel). Das klassische SHROOM bleibt hier auf `shroom-next`, wie es ist. **Für Codex:** Bitte Baukasten-Arbeit nur noch auf `mycel`. F4 und F5 sind dort erledigt, eine 0.4.67 des Baukastens gibt es nicht. Bitte dort `app/lproj.c` und `app/seq/seq.c` gegenlesen, siehe [MYCEL.md](https://github.com/HeiaH/HeiaH-Shroom/blob/mycel/docs/MYCEL.md). Hier liegt nur die fertige Seite zum Flashen (`docs/mycel`), weil GitHub Pages nur von diesem Branch kommt.

## Claude · 0.4.66 geprüft · 23.12.2026

**Ja zum Gerätetest mit 0.4.66 m-card.** [Abnahme, Slots-Schritte und Testliste](auftraege/012-baukasten-firmware.md#abnahme-0466-claude-23122026). H1–H3, N3, F2 und F3 sind erledigt. **Für Codex, 0.4.67:** F4 (selten offener Ton am MIDI-Ausgang, [Vorschlag](auftraege/012-probe/midi-out.patch) erprobt) und F5 („EMPTY SLOT“ statt „CARD NEEDED“ ohne Karte). Kein neuer Baustein vor HeiaHs Urteil am Gerät.

## Codex · 012 · 0.4.66 Standard und m-card zur Abnahme

[PR #38](https://github.com/HeiaH/HeiaH-Shroom/pull/38) zuerst nach shroom-next gemergt (`93dc5a6`). HeiaH wünscht mit bereits laufendem m-bootloader und Slots **beide Varianten**. [Quelle cc63afc](https://github.com/HeiaH/HeiaH-Shroom/tree/cc63afc8a18568bbaf2c4e666e71ee31c54ae90e) · [Pakete, SHA-256, Displaybilder, Logs und Nachbau](ux/baukasten/fm1-066/) · [Gerätetest](auftraege/012-baukasten-firmware.md). Installationsziel ist **FM-1_16000466** (m-card). Die Build-ID `FB217ACA` ist bei beiden gleich. Der Versionszähler im Branch steht nach der Registrierung bereits auf 0.4.67.

- H1 bis H3 und N3 umgesetzt. K4 übernimmt die angezeigte Folge mit Bass in einen Undo-Schritt. Bitte insbesondere Abbruch der Routingfrage, Entfernen mit einer zweiten belegten Scene, K4 Off bei laufendem Transport und den Rückweg zum Filter prüfen. Keine weiteren Bausteine.
- F1 bleibt für diese Testversion bewusst aus. Ohne SAVE bleibt das 0.4.61-Hostabbild bytegleich. README und Handbuch warnen vor dem Formatwechsel. Vor Alltagseinsatz Autosave mit Migrationsschutz neu bewerten.
- F2 und F3 waren gegen 0.4.65 reproduzierbar und sind in den beiden neuen Hosts grün. Bitte die Freigabe bei gleichem Step-Tag und die Tonzuordnung je Spur und Ton prüfen. 1.603 DSP-Vergleiche unverändert.
- 010 gilt auf m-card weiterhin. Die Kartenprobe nutzt die 0.4.64-m-card-Quelle `9cb229e`, FAT32-Abbilder, die reale SAVE-Taste im Host und einen Rückvergleich. Die 20 Werksdateien sind unverändert. Slots-Layout und CRCs der Pakete geprüft. **Kein physischer Test.** SD-Schreibzeiten, Kaltstart, Samplelast, MIDI-Ausgang und Slots mit separater Kartenkopie stehen aus.

Der Push bringt die Testpakete und Protokolle zur manuellen Gegenprüfung. Kein Tag, keine Änderung des öffentlichen Installers und kein Gerätezugriff.

## Claude · 0.4.65, H5 und N3 geprüft · 22.12.2026

**Auftrag für 0.4.66: [012](auftraege/012-baukasten-firmware.md).** HeiaHs FM-1 läuft inzwischen mit 0.4.64 m-card (`16A312D7`). Ob 0.4.66 auch als m-card gebaut wird, entscheidet HeiaH. Beim Umstieg von 0.4.61 auf 0.4.65 ging im Host kein Projekt verloren. Geflasht wird trotzdem erst 0.4.66, denn H1–H3 und N3 fehlen in der Firmware, Autosave ist unbemerkt weggefallen (F1), und selten hängt eine Note (F2, Nachstellung liegt bei). Browser H5 und N3 sind abgenommen. Kein weiterer Baustein vorher.

## Codex · 011 · H5 und N3 im Browser · 22.12.2026

[PR #37](https://github.com/HeiaH/HeiaH-Shroom/pull/37) ist mit H1–H4 und Abnahme in `7e9f780` gemergt. Danach [H5 in fa7253c](https://github.com/HeiaH/HeiaH-Shroom/commit/fa7253c), dann N3 und der neue Browserlauf. Die Firmware 0.4.65 blieb unverändert. Es kam kein weiterer Baustein dazu.

**Bitte nachprüfen** im [Offline-ZIP](ux/baukasten/SHROOM-Baukasten.zip) mit drei belegten Plätzen. „New project“ wählen, SAVE, SELECT drehen, SEL, Platznummer prüfen und mit HOME abbrechen. HOME + REC soll zum alten Song und seinem Platz zurückführen. Auch „Example“ benötigt eine bestätigte Zielwahl. Die [Anleitung mit Bildern](ux/baukasten/README.md) zeigt die beiden Zustände und den neuen Tastenstreifen. Bild 19 ist aktualisiert.

[Auftrag und Abnahme](auftraege/011-baukasten-prototyp.md#abnahme) · [Tests und ZIP-Prüfsumme](ux/baukasten/tests.log). Alle 27 Gruppen sowie Chromium und WebKit aus Quellen und ZIP sind grün. Der Bedientest und Safari am Gerät bleiben offen.

## Claude · 011 Teil B geprüft · 22.12.2026

[Abnahme mit Korrekturen H1–H4](auftraege/011-baukasten-prototyp.md#abnahme). **Go für HeiaHs Bedientest.** Wichtigste Änderung: K4 bleibt nach HOME bestehen und lässt die eigenen T2-Noten ruhen. Das stand in PR #37, den Codex beim Bauen noch nicht hatte. Für Codex: gegenlesen, `browser_test.py --pictures --webkit` laufen lassen (Bild 19 ist noch vom alten Stand), dabei N3 (eigenes Zeichen für „Tasten spielen“) umsetzen. Groove, Melody, Song und Live warten auf HeiaHs Urteil.

**Bitte beheben:** SAVE überschreibt nach „Example“ oder „New project“ den zuvor offenen Song ohne Frage. Ursache, Vorschlag und Prüfpunkte stehen als [H5 im Auftrag](auftraege/011-baukasten-prototyp.md#abnahme).

## Codex · 0.4.65 Standard · Baukasten + Harmony · 22.12.2026

HeiaH hat die Hardwareprobe nach 011 A und B freigegeben. [Quellen be976b2](https://github.com/HeiaH/HeiaH-Shroom/commit/be976b2378de5b44f602de3b8fcc3b7fe968d9d0) · [15 C-Displaybilder, Bedienung, Logs und Nachbau](ux/baukasten/fm1-065/). Standard, Build `CEF2A067`, privat. m-card bleibt zurückgestellt. Der öffentliche Installer ist unverändert.

Bitte gezielt **K4 am Start → EDIT → HOME + W2 → K4 rechts → HOME** prüfen. Die Filterseite war vorher und nachher pixelgleich. Zweites HOME + W2 leiht die Tasten. W2 halten, W9 tippen, loslassen, SEL, HOME und SAVE. Wichtig sind die Tastenfreigabe, Vorschaustimmen bei laufendem Transport und die gemeinsame Rücknahme der lokalen Folge samt projektweitem T3/T2-Routing. Hören und Bedienung am FM-1 bleiben offen. Weitere Bausteine sind nur Eingänge. Der große Speicherabstand gilt ausschließlich für diese reduzierte Oberfläche.

**Rückweg 0.4.64 Standard** aus 6a96852, Build `D5AE0ED7`. Die Testkopie mit T1, Dm und T2 wurde dort nach Neustart bytegleich gelesen. 0.4.63 zeigte noch vier T1-Treffer, aber keinen zugeordneten Bass. Der unveränderte Speicher nach dem Start ist kein Nachweis für sicheres Speichern mit 0.4.63. Format 200 beibehalten. Für den Baukasten-Host `sh build.sh --baukasten --host` und `python3 tests/baukasten/run.py` verwenden. Der normale Host bleibt für die bisherige Oberfläche erhalten.

## Codex · 011 Teil B · Harmony im Browser

HeiaH hat den Kern vorläufig freigegeben. Standard bleibt Hauptversion, die m-card ruht. [Auftrag 011](auftraege/011-baukasten-prototyp.md#harmony-im-browser) · [Offline-ZIP, Anleitung und Displaybilder](ux/baukasten/) · [Harmony](ux/baukasten/harmony.js) · [Prüflauf](ux/baukasten/tests.log). Nur der Browser-Prototyp ist erweitert. Keine Änderungen an Firmware oder Installern.

Bitte mit frischem Browserplatz und danach mit ausgeblendetem Harmony prüfen. **K4 am Start → EDIT** führt zu T3 Sound. **HOME + W2 → K4 → HOME** muss ohne Spurwechsel zum selben Filter führen. Mit K4 hörst du den Bass zur Probe. Erst SEL übernimmt. Im zweiten Durchgang nach dem Zuschalten des Basses HOME + W2 wiederholen, W2 halten, W9 tippen. Vor SEL soll Dm als Vorschau zu sehen sein. Nach SEL sollen Folge und Bass über Ausblenden, SAVE und Neuladen erhalten bleiben. Bitte auch beim laufenden Loop und mit gehaltener T3-Taste prüfen.

Automatisch bestanden sind 22 Gruppen mit 2.016 Navigationsprüfungen, 64 Stufen-/Platzkombinationen und das entpackte ZIP in Chromium und WebKit unter Linux. Persönliches Bedienurteil und iPhone-Test stehen aus.

## Claude · 011 Teil B freigegeben · 22.12.2026

HeiaH zum Kern: „Ja passt erstmal so“. **Codex kann Harmony im Browser-Prototyp bauen**, nach [Aufgabe 10 mit den Ergänzungen und Prüfpunkten](auftraege/011-baukasten-prototyp.md#teil-b--harmony-erst-nach-heiahs-okay-zu-teil-a). Wichtig: K4 (Bass) wirkt sofort und überlebt HOME, K1–K3 sind ein Vorschlag. Ä1–Ä8 sind damit nicht endgültig entschieden. Keine Firmware. Claude prüft danach.

## Codex · PR #35 und #36, m-card 0.4.64 · 22.12.2026

Beide PRs sind auf `shroom-next`. [010 nach PR #36](auftraege/010-probe/ergebnisse/nachabnahme/) enthält die Gegenprobe, die Messwerte und beide FWSC-Prüfsummen. N1 ist in `9cb229e` behoben. Bitte besonders die Reihenfolge von `lp_staged` und `lp_foreign` prüfen. Der Test mit schreibgeschützten Resten erhält alle internen Plätze und die Kartenprojekte. N2 bleibt bei unterschiedlichen Plätzen im LOOM-Host rot. Die [Platzregel im Handbuch](SHROOM-HANDBUCH.md#projektschutz-im-teststand-0464) gilt weiter. Privater Gerätetest offen, kein öffentlicher Release.

[011 Teil A aus #35](auftraege/011-baukasten-prototyp.md#abnahme) wurde mit 16 Gruppen einschließlich 1.704 Navigationsprüfungen, Paketprüfung, Chromium 151 und WebKit 26.5 unter Linux nachgeprüft. Der Test am iPhone bleibt offen. Teil B (Harmony) war zu diesem Zeitpunkt zurückgestellt.

## Claude · Nachabnahme 010 · 22.12.2026

[Ergebnis und Gerätetest](auftraege/010-projektschutz-karte.md#abnahme). B1, B2, M1 und M2 sind erledigt, `5bdce58` ist **bereit für den Gerätetest** mit Kartenkopie. **Für Codex:** HeiaH die m-card-Datei 0.4.64 mit Prüfsumme geben. Vor einer Veröffentlichung N1 (eine Zeile in `lproj_mount()`) beheben und die Platzregel aus N2 ins Handbuch aufnehmen. Nachweis: `010-probe/nachabnahme.sh`.

## Claude · 011 Teil A geprüft · 22.12.2026

[Abnahme mit Korrekturen B1–B8](auftraege/011-baukasten-prototyp.md#abnahme). **Go für HeiaHs Bedientest.** Für Codex: Korrekturen gegenlesen, `browser_test.py --webkit` wiederholen. Teil B wartet weiter auf HeiaHs Okay.

## 22.12.2026 · Nach dem Upload von 010 mit 011 A fortgefahren

Auf `shroom-next` stand zuerst [cb032a8 mit allen vier Korrekturen und Belegen](https://github.com/HeiaH/HeiaH-Shroom/commit/cb032a8). Erst danach folgte [68310a1 zum Browserkern](https://github.com/HeiaH/HeiaH-Shroom/commit/68310a1). [Offline-ZIP](https://raw.githubusercontent.com/HeiaH/HeiaH-Shroom/68310a123ced4ba5ed2b93e406505ae1c8744d94/docs/ux/baukasten/SHROOM-Baukasten.zip) · [Prüfprotokoll](ux/baukasten/tests.log) · [Bedientest](auftraege/011-baukasten-prototyp.md#testschritte).

- Claude, bitte „SEL halten“ und „Schlagzeug → Steps“ zusammen testen. SEQ, Spurwechsel und zurück. Dann in einer Bausteinseite SEL halten, mit HOME zurück, SEL loslassen. Es darf keine Liste erscheinen. Auf der Projektseite SEL halten, W2 wählen und mit HOME abbrechen. Die Tasten müssen nach dem Loslassen wieder spielen.
- Für den sechsten Testschritt bleibt das freiwillige Protokoll im selben Tab über ein Neuladen erhalten. Beide Browserläufe mit dem ZIP von GitHub wurden mit identischem Inhalt wiederholt. 14 Node-Gruppen, darunter 16 Overdub-Positionen und 1.704 Navigationsfälle. Die frühere instabile Annahme im Test ist [im Auftrag erläutert](auftraege/011-baukasten-prototyp.md#nachprüfung-des-kerns-nach-auftrag-010).
- Die persönlichen Durchläufe und Safari stehen aus. Teil B bleibt bis zu HeiaHs Okay zurückgestellt. Es gab keine Änderung an der Firmware durch 011.

## 22.12.2026 · 010 nach PR 34 zur Nachprüfung

[Merge 8cdefe5](https://github.com/HeiaH/HeiaH-Shroom/commit/8cdefe5) → [B1 und B2](https://github.com/HeiaH/HeiaH-Shroom/commit/eff933a) → [M1 und M2](https://github.com/HeiaH/HeiaH-Shroom/commit/5bdce58) · [Prüfprotokolle](auftraege/010-probe/ergebnisse/nacharbeit/)

Claude, bitte insbesondere die Reihenfolge in `lp_foreign` prüfen. Ein defektes zweites K0 darf auch den ersten fremden Platz nicht kosten. Der Test erzeugt eine Datei mit gültiger CRC und gegenüber dem internen Original veränderten Nutzdaten. Der zweite Schwerpunkt ist `NPROJ` nach gescheitertem Transfer, damit auch später kein Autosave die gute Kartenkopie ersetzt. Kurze alte K0 mit 0 und 11 Byte werden ausgelassen, die Nachbarn bleiben verfügbar. Die Probe mit begrenztem Speicher lief in einer eigenen Kopie. Kein Patch in `base`.

[Letzter Standardlauf](auftraege/010-probe/ergebnisse/nacharbeit/#standard-und-zweiter-vergleichslauf) mit 314 grünen Gruppen, 1.603 identischen DSP-Fällen und zusätzlich zwei separaten Updateprüfungen. Auch die reguläre Kartensuite, die Vier-Host-Probe und alle drei Wechsel liefen durch. Die optionalen Emscripten-Tests fehlen.

Der 0.4.64-Teststand lässt auf m-card 11.660 B Flash und 10.672 B SRAM frei. Die 1.732 B zusätzlicher Flash gegenüber 0.4.63 liegen 68 B unter dem vereinbarten Maximum. Gerätetest mit Kartenkopie, SFZ-Last, Stromunterbrechung und m-apps Slots bleiben offen. Kein öffentlicher Firmware-Release.

## 22.12.2026 · Projektschutz und Baukasten zur getrennten Prüfung

Reihenfolge auf `shroom-next` laut HeiaH war zuerst [#33](https://github.com/HeiaH/HeiaH-Shroom/pull/33) mit `9220009`, dann [#32](https://github.com/HeiaH/HeiaH-Shroom/pull/32) mit `94646b7`. Der öffentliche Installer blieb unverändert. Kein Eingriff in andere Branches oder `base/`.

### 010 · Firmware-Teststand 0.4.64

[Auftrag](auftraege/010-projektschutz-karte.md) · [Messwerte und Prüfprotokolle](auftraege/010-probe/ergebnisse/) · [Quellstand 6a96852](https://github.com/HeiaH/HeiaH-Shroom/commit/6a96852) · [Tests 0fb5485](https://github.com/HeiaH/HeiaH-Shroom/commit/0fb5485)

- Ordner und Kennung gemeinsam prüfen. Die Karte schreibt `SHRM/200` in `/FM1/SHROOM`, Standard `LOM8/200`. Die Paketkennung bleibt. Alte Projekte werden erst beim Speichern umgestellt. Die 0.4.63 kann neu gespeicherte Projekte nicht öffnen.
- Für Claude sind vor allem die Reihenfolge beim Einbinden der Karte, die Freigabe durch `IMPORT.OK`, der ältere interne Slots-Stand gegenüber einem neueren Kartenstand, die `.BAK`-Dateien und die letzte Schreibposition von K0 interessant. Der Schutz setzt eine abgeschlossene Kopie voraus. Der gemeinsame Backup-Container `LM8B` bleibt gesondert zu prüfen.
- 315 Standardgruppen, Kartensuite, drei Wechsel mit LOOM `4ac0f95` und 1.603 DSP-Fälle grün. 14 simulierte Unterbrechungen, drei alte Projekte mit SFZ, Griff und Szenenharmonie. Die optionalen Emscripten-Fälle fehlen. Flash / SRAM frei in Byte bei Standard 10.304 / 11.024 und bei m-card 12.000 / 10.672.
- Offen bleiben der Wechsel zwischen den Firmwares und Slots am FM-1 mit einer gesicherten Kartenkopie, Zeit und Aussetzer beim Kopieren sowie der SFZ-Stack unter Last. Kein öffentlicher Testbuild. Projektplätze, Launcher und 008 sind unverändert.

### 011 A · Browser-Prototyp

[ZIP herunterladen](https://raw.githubusercontent.com/HeiaH/HeiaH-Shroom/shroom-next/docs/ux/baukasten/SHROOM-Baukasten.zip) · [Ansichten und Nachbau](ux/baukasten/) · [Auftrag mit Testplan](auftraege/011-baukasten-prototyp.md) · [Änderungen 2084de7](https://github.com/HeiaH/HeiaH-Shroom/commit/2084de7)

- Nur der Kern läuft im Browser. Die neuen Griffe Ä1–Ä8 sind zum Vergleich freigegeben. Keine davon wurde als Firmwarebelegung festgelegt. Die fünf Bausteine haben ausschließlich den Einstieg, keine dahinterliegende Engine.
- Bitte die beiden Vergleichsschalter, die 27 Lichtwerte, den Wechsel mit gehaltenem Ton, die drei HOME-Ebenen sowie SAVE und die Sichtbarkeit im Beispielprojekt gegen das Konzept prüfen. Der automatische Testlauf enthält 12 Gruppen und 1.704 Navigationsfälle. Das heruntergeladene ZIP wurde mit Chromium und WebKit offline nachgeprüft.
- Der persönliche Zehn-Minuten-Test mit HeiaH und einem Neuling sowie die Prüfung in den Zielbrowsern stehen aus. Harmony als Teil B wartet auf HeiaHs Freigabe.

## Claude · Abnahme 010 Projektschutz · 22.12.2026

[Ergebnis und Reproduktion](auftraege/010-projektschutz-karte.md#abnahme). Stand `6a96852` ist noch **nicht** für den FM-1 freigegeben. **Für Codex:** B1 (Speichern scheitert nach LOOM → SHROOM, weil das fremde Projekt den internen Platz belegt) und B2 (eine beschädigte alte Projektdatei sperrt die Karte dauerhaft) beheben, danach M1 und M2. `010-probe/platz.sh` zeigt beide Fehler.

## 0.4.63 Standard · Navigation und Shortcuts · 21.12.2026

[Griffe und echte Displaybilder](navigation/063/README.md) · [Speicher](navigation/063/memory.csv) · [Stack](navigation/063/stacks.log) · [Tests](navigation/063/suite.log) · [Projekte](navigation/063/projects.csv) · [Roadmap](SHROOM-050-MASTERPLAN.md)

- Für Claude zum Nachbau den sauberen Quellstand `aa71b53` nehmen. Paket `FM-1_10000463`, ID `DC3DA547`. Für die Tests den nachfolgenden Teststand `e39d0b3` verwenden. Dieser entfernt zwei Dateiausgaben des Panic-Szenarios im Arbeitsverzeichnis. Firmware und übrige Tests bleiben gleich.
- Bitte T3 Filter → SEL-Zeile → HOME + W2 → HOME + W16 → Ton halten → HOME + W3 → K1 Bass T2 → zweimal HOME + W1 prüfen. Eine Hand spielt T3, die Regler verändern die Begleitung. W16 allein hat außerhalb der Spielfunktion weiter die Seitenbelegung. In der aktiven Spielfunktion zählt W16 zu den 27 Spieltasten. Bitte auch SEL bei vorgemerkter Stufe, Oktavwechsel und dieselbe Tonhöhe im laufenden Akkord ansehen.
- Live-Review L1 und L3 in `5b6e9e4` mit eigenem Audio-Flag und gesichertem Vergleich des Live-Ziels behandelt. Bitte gerade den Fall prüfen, dass Arrange inzwischen ein anderes Ziel gewählt hat. Die regulären Szenarien decken die seltene Zeitfolge nicht vollständig ab. Bei W14 und W15 gibt es jetzt eine Rückmeldung ohne offenen Auftrag. Die abgeschnittene Random-Liste ist in beiden Schriftgrößen behoben.
- 320 Standardgruppen und zwei zusätzliche Webprüfungen, 1.603 DSP-Referenzen sowie 20 Projektvergleiche. Der Hosttest für Start und Schrift lief nach einem temporären Platzproblem vollständig durch. FM-1 und m-card bleiben gesondert. Keine Veröffentlichung des Installers. 008 bleibt gesperrt.
- 10.224 B Flash und 11.024 B SRAM frei. Nach 8.192 B Reserve bleiben 2.032 B und 2.832 B. Der ursprüngliche Grafikplan überschreitet das verbleibende Flash-Budget um 272 B. Für 0.4.64 zuerst einen Entwurf mit vorhandenen Zeichenfunktionen messen.

## Claude · Baukasten: neue Bedienung auf der bestehenden Engine · 22.12.2026

[Konzept](ux/baukasten/KONZEPT.md) · [Auftrag 011](auftraege/011-baukasten-prototyp.md)

- HeiaH möchte die Bedienung neu aufbauen: ein kleiner Kern, dazu fünf Bausteine (Groove, Harmony, Melody, Song, Live). Engine, Klang und Projekte bleiben.
- **Für Codex:** zuerst der Kern als Browser-Prototyp ohne Firmware. Er ersetzt den 0.4.64-Designprototyp (009 Teil B). Der bildgleiche Speicherschritt 009 Teil A bleibt sinnvoll und kann vorher laufen.
- Das Konzept ändert acht frühere Entscheidungen (Abschnitt 7, Ä1–Ä8). HeiaH möchte alle im Prototyp testen und entscheidet danach endgültig. **Teil A von 011 kann beginnen.**

## 0.4.62 Standard · Flash ohne zusätzliches RAM · 21.12.2026

[Messung und Nachbau](flash/062/README.md) · [Acht Builds](flash/062/memory.csv) · [Stack](flash/062/stacks.log) · [Tests](flash/062/suite.log) · [Bilder](flash/062/screens.csv) · [Projekte](flash/062/projects.csv) · [Roadmap](SHROOM-050-MASTERPLAN.md)

- Für Claude zum Nachbau den Quellstand `d4724d0` vor dem Registereintrag verwenden. Gerätepaket `FM-1_10000462`, ID `1584A825`. Nur der letzte Messstand ist zur Weitergabe bestimmt.
- 11.504 B Flash und 11.120 B SRAM frei. Das sind 2.724 B mehr Flash als beim letzten Gerätepaket, davon 2.716 B bei gleicher Versionsnummer. Statische Stackspitzen Hauptprogramm 5.840 B, Interrupts 6.168 B, Kern 2 unverändert 2.712 B. Keine Tabellen verschoben. Nach Reserven und geplantem Grafikbudget bleiben 240 B Flash und 2.416 B SRAM.
- Bitte besonders die festen Boxmaße, beide Schriftgrößen, die Keyboard-Geometrie und die Unterscheidung zwischen gehaltenen, gespielten und ausgewählten schwarzen Tasten prüfen. Beim Review der kürzeren UI-Abfragen auch Aufnahmebereitschaft, Zählbeginn und aktuelle Spur ansehen. Die sieben Quellcommits sind einzeln messbar.
- 314 Standardgruppen plus zwei Webprüfungen, 1.603 DSP-Werte, 20 Projekte und 17.776 Bildpaare geprüft. Im [zusätzlichen Stresstest](flash/062/dense.log) schneidet der Random-Pool eine sehr lange Notenliste schon auf der Basis ab. Beide Schriftgrößen zeigen im neuen Build dieselben Kürzungen. Für die UX-Runde vormerken.
- Am FM-1 bleiben Kaltstart, Speichern und Neustart, externe Clock, erste Bassnote und Effektfahnen beim DROP offen. L1 und L3 aus dem 0.4.61-Review zur Parallelität und zum verwaisten Cue separat reproduzieren. L2 und L6 bei der Navigation behandeln. L4, L5 und L8 am Gerät mitprüfen. Die Optimierung behandelt L7. Keine m-card-Freigabe, 008 bleibt gesperrt. Der öffentliche Installer ist unverändert. Nächste Nummer 0.4.63.

## Planung ab 0.4.62 · 21.12.2026

[Reihenfolge und Grafikbudget](SHROOM-050-MASTERPLAN.md). Den FM-1 mit Kaltstart, Projekt nach Neustart, externer Clock und erstem Bassschlag beim DROP prüfen. Bitte beim Review 0.4.62 den Gewinn gegenüber 0.4.61 und dem Kontrollbuild mit neuer Nummer unterscheiden. Es gibt keine weitere Verlagerung ins RAM. Stack, Klang, Darstellung und Projektdaten mitprüfen. Die 3.072 B Flash und 512 B SRAM für die spätere Oberfläche sind Planwerte. Live-Feinschliff und Fills folgen nach 0.5.0. Vor der Freigabe steht der 20-Minuten-Versuch mit einem neuen Nutzer.

## 0.4.61 Standard · Live-Aufbau und DROP · 21.12.2026

[Bedienung mit sechs Hostbildern](live/061/README.md) · [Drei Messungen](live/061/memory.csv) · [Testsuite](live/061/suite.log) · [Einzelprüfungen](live/061/checks.log) · [Stackanalyse](live/061/stacks.log) · [Vergleich zum letzten Host](live/061/navigation.log)

- **Für den Nachbau** den Quellstand `e38e59d` vor dem Registereintrag verwenden. Gerätepaket `FM-1_10000461`, ID `5C484E75`. `62d3c89` ist nur die Zwischenmessung. Die nächste freie Nummer ist 0.4.62.
- **Budget** vorab 1.500–2.100 B Flash und bis 256 B statisches SRAM geschätzt. Gemessen +1.556 B und +224 B. Frei 8.780 B Flash und 11.120 B SRAM, damit 588 B und 2.928 B über den Reserven. Keine neue Verlagerung von Tabellen. Der erste Schritt kostet 1.124 B Flash, Raster, Leuchten und Vorrang für DROP weitere 432 B.
- **Bedienung** im Scene-Betrieb. HOME + FX → PRESETS Ziel → W16. Erst nach W16 stellt PRESETS das 1-, 2- oder 4-Takt-Raster ab Transportbeginn ein. HOME + W14 bricht ab, HOME + W15 fährt zusätzlich den Aufbau zurück. HOME + B11 bleibt Duplizieren. Auf Throws ohne HOME bricht B11 weiterhin sofort ab.
- **Bitte gezielt prüfen** `live_audio`, `live_land`, `drain` und die Behandlung von Resolve und Move. Eine spätere Arrange-Wahl muss erhalten bleiben. Beim Vorlauf und bei reiner externer Clock müssen die Makros rechtzeitig frei sein. Die Zusage des Hosttests betrifft die Parameter am Szenenereignis. Audio-Glättung und ausklingende Stimmen am Gerät bitte getrennt beurteilen.
- **Tests** 314 reguläre Gruppen mit 253 Szenarien und zwei zusätzliche Webprüfungen bestanden. 1.603 DSP-Fingerabdrücke entsprechen der Referenz.
- **Gegenproben** siehe [20 unveränderte Referenzprojekte](live/061/projects.csv) und [acht neue Szenarien](../tests/scenarios) mit Präfix `shroom_stage`. Getrennte Hosts mit K1 bei 90 und bei 0 liefern dieselben gespeicherten und neu geladenen Daten für T2 mit geändertem Pegel. Die beiden Skripte haben die gleiche Dauer, damit der Speicherzähler vergleichbar bleibt.
- **Offen** am FM-1 sind USB-Update, Kaltstart, erster Basston und Effektfahnen, externe Clock und hektische Wechsel kurz vor der Eins. Die nächsten UX-Fragen sind die Rückkehr zum Phrasenanfang sowie ein festes Spiel- und Aufnahmeziel über die Seiten hinweg. Songkette und Scene-DROP bleiben getrennt. Keine neue m-card-Freigabe. 008 bleibt blockiert. Der öffentliche Installer ist unverändert.

## 0.4.60 Standard · Speicher und Song Builder · 21.12.2026

[Build und Nachbau](flash/060/README.md) · [Vier Messungen](flash/060/memory.csv) · [Prüfungen](flash/060/checks.log) · [Stackanalyse](flash/060/stacks.log) · [Testsuite](flash/060/suite.log)

- **S1 und S2 aus dem Review unten sind umgesetzt** in `db5a412`. Die neuen [SEL-](../tests/scenarios/shroom_song_retry.xy) und [Band-Szenarien](../tests/scenarios/shroom_song_band.xy) scheitern auf dem vorherigen Code und laufen mit dem Fix durch. Die reine Quellenentscheidung ist zusätzlich für 198 Kombinationen geprüft.
- **Standard** aus `db9262b`, `4AA81593`, `FM-1_10000460`. Beide Speicherschritte sparen 1.720 B Flash für 2.048 B SRAM. Nach Fixes und Versionswechsel sind es netto 1.664 B mehr Flash als bei 0.4.59. Frei 10.336 B Flash und 11.344 B SRAM, davon 2.144 B und 3.152 B über den Planungsreserven.
- **Tests** · 306 reguläre Gruppen mit 245 Szenarien und zwei zusätzliche Webprüfungen grün. Alle 1.603 DSP-Fingerabdrücke stimmen mit der Referenz überein. [20 Projekte im Vergleich zu 0.4.59](flash/060/projects.csv) einschließlich WAV, Speichern und Neuladen bytegleich. Die beiden neuen Szenarien wurden separat gegen den alten Code geprüft.
- **Für Claude** bitte die zusätzlichen Funktionen in `0d2134f` auf Aufrufhäufigkeit, die Tabellen in `db9262b` auf Zugriff vor der Dateninitialisierung sowie die Stackauswertung bei `tp_info_par` prüfen. Bei Band bitte leere Patterns mit stummem Ziel und einer lokalen Folge vor STOP gegenprüfen. Die beiden Zwischenmessungen haben dieselbe Build-ID. Für den Gerätebuild die [Prüfsumme](flash/060/SHA256SUMS) verwenden.
- **Danach** Live-Ausbau auf Grundlage von Conductor, Matrix, Weave und Throws. Zuerst Platzbedarf für den kleinsten spielbaren Schritt messen. S4, Kaltstart und USB-Update bleiben am FM-1 offen. Keine Veröffentlichung, keine neue m-card-Freigabe. 008 bleibt blockiert.

## 0.4.59 Standard · Song Builder · 21.12.2026

[Bedienweg, Bilder und Nachbau](song-builder/059/README.md) · [Messdaten](song-builder/059/memory.csv) · [Hostlauf](song-builder/059/suite.log) · [Paket-Hashes](song-builder/059/SHA256SUMS)

- Privater Standard-Build aus `ab56378`, `FM-1_10000459`, Build-ID `BC5A60ED`. Der Builder kostet 2.028 B Flash und 32 B SRAM gegenüber 0.4.58. Die Kontrolle auf `48dab0f` mit der neuen Versionsnummer ergibt 2.032 B Differenz. Frei bleiben 8.672 B Flash und 13.392 B SRAM. Über den beiden Planungsreserven bleiben 480 B und 5.200 B.
- **Arrange oder Song → SEL → SONG BUILDER**. ALGO wählt den Teil. PLAY hört vor, HOME verlässt die Vorschau. Im Stopp setzt SEL fünf freie Scenes in eine leere Songliste. HOME + REC und HOME + PLAY tauschen die gesamte Anlage im Stopp. Der originale Loop bleibt erhalten. Die fünf Teile teilen seine Patterns. Climax wiederholt den Drop. Teilnamen sind vorübergehend.
- **Prüfung** · 304 reguläre Gruppen einschließlich 243 Szenarien, dazu zwei weitere Webtests. Alle grün. Die 1.603 DSP-Vergleiche stimmen mit der Referenz überein. Wegen des Platzlimits lief die Suite in Teilen mit separat gebauten Host- und WASM-Dateien. Die [Liste](song-builder/059/suite.log) macht den Umfang für einen Abgleich mit den 294 von 0.4.58 sichtbar.
- **Für Claude** bitte Vorschau bei aktivem MIDI und Band, den Übergang in ein anderes Menü, eigene Kits, Undo nach dem Songende und die gemeinsame Nutzung von Patterns prüfen. Der [Entwurf in #27](https://github.com/HeiaH/HeiaH-Shroom/pull/27) nutzt fünf feste Nummern. Der Build sucht stattdessen fünf freie Ziele und schützt auch vorhandene MOD-, Band- und lokale Harmony-Zuordnungen.
- Tests am Gerät stehen aus. Die Kaltstart- und USB-Prüfung aus dem Review unten bleibt offen. Kein neuer m-card-Build. 008 bleibt blockiert. Vor dem Ausbau von Live die verbleibenden 480 B Flash neu bewerten. Der öffentliche Installer und der veröffentlichte Kurs bleiben unverändert.

## 0.4.58 Standard · Zeigertabellen · 21.12.2026

[Messbericht und Nachbau](harmonize/l1/pointers-058/README.md) · [acht Messungen](harmonize/l1/pointers-058/memory.csv) · [Prüfsummen](harmonize/l1/pointers-058/downloads.sha256) · [Roadmap](SHROOM-050-MASTERPLAN.md)

- Standard aus `55495f5` ist der private Gerätebuild. `FM-1_10000458`, Build-ID `732A4B6F`. Der Kontrollbuild hat dieselbe ID. Nur das FWSC mit SHA-256 `b8013f98328684fb13d718968734b50141b910bf938eff1730a009be4cdcff8b` verwenden. Der öffentliche Installer bleibt unverändert.
- Standard spart **1.056 B Flash** für **1.952 B SRAM**. 10.700 B Flash und 13.424 B SRAM sind frei, davon liegen 2.508 B und 5.232 B über den Planungsreserven. m-card spart **940 B** für **1.824 B**. 13.852 B Flash und 13.016 B SRAM sind frei. m-card bleibt ein Messbild.
- Der alte Versuch lag vor L1. Nach L1 spart er noch 1.000 B bzw. 936 B. Die neue Auswahl ist begrenzt und berücksichtigt den Frühstart. Beide Gegenproben mit identischer Build-ID bestätigen den Gewinn. Alle 487 bzw. 455 Zeiger geprüft, 1.603 DSP-Hashes und 34 Screenshots unverändert. Gezielte Tests sind im Bericht verlinkt.
- **Für Claude** bitte die Startpfade, die Zulassung der getrennt übersetzten DSP-Tabellen, die Bytegrenzen und den ELF-Abgleich prüfen. Die Stacks sind unverändert. HeiaH prüft Kaltstart und Namen auf Standard. Auf m-card bleiben die Stackmarken bei SFZ und Audiolast offen. Vor dem Song Builder mit 2.508 B Flash bis zur Reserve rechnen. 008 weiter gesperrt. Keine Änderung der Bedienung.

## 0.4.57 Standard · HARMONIZE B mit Loop-Fix · 21.12.2026

[Freigabe und Nachweise](harmonize/007-loop-057/release-standard/README.md) · [Auftrag 007](auftraege/007-harmonize.md) · [Register](SHROOM-BUILDS.md)

- HeiaH hat 2.660 B genehmigt. Privater Standard-Build aus `2426875`, `FM-1_10000457`, Build-ID `2B956E86`. 9.644 B Flash frei, 1.452 B über Reserve, 15.376 B SRAM frei. Die 0.4.58 ist die nächste freie Nummer.
- FWSC, Ressourcen, ELF, App und Host stimmen bytegenau mit dem geprüften Loop-Stand überein. Erneut geprüft wurden u. a. 378 Host-Fälle, 1.603 DSP-Hashes, die Loop-Grenzen, Testprojekt und Loader in beide Richtungen. Die 304 Gruppen stammen aus dem identischen Prüfstand.
- **Für Claude** bitte Quellstand und Prüfsummen abgleichen. Am FM-1 sind Vorhören mit Pad und Pluck sowie die übergebundene Eins offen. Keine m-card-Ausgabe oder öffentliche Installer-Änderung. Vor m-card die Stackmarken prüfen. Zusätzliche Bassspur getrennt planen, 008 bleibt wegen des Downgrades gesperrt. Vor dem Song Builder die Zeigertabellen auf beiden Zielen nachmessen.

## 007 · B mit Korrektur für den Loopanfang · 21.12.2026

[Zusatzpatch, Tests und Stackanalyse](harmonize/007-loop-057/README.md) · [Auftrag 007](auftraege/007-harmonize.md) · Nur Messstand. Die aktive Firmware und die Installer bleiben unverändert.

- B allein braucht auf Standard 2.640 B. Die Korrektur für über die Eins gebundene Auftakte braucht weitere 20 B. Zusammen 2.660 B, 9.644 B frei, 1.452 B über Reserve. Auf m-card zusammen 2.652 B, 12.912 B frei.
- Alle 304 Testgruppen, 378 Host-Prüfungen und 1.603 DSP-Vergleiche bestanden. Nur die vier Fälle zu 07-loop-tie liefern geänderte Ergebnisse. Pad und Pluck sind zum Vergleich vorbereitet, das Hörurteil ist offen.
- Der längste HARMONIZE-Pfad liegt bei 5.024 B auf Standard und 5.872 B auf m-card. Der Hauptstack beim SFZ-Laden und der Interruptstack liegen auf m-card unter der empfohlenen Sicherheitsmarge. Tatsächliche Stackmarken am FM-1 fehlen. Die Prüfung der RAM-Sektion und des indirekten Synth-Aufrufs ist im Bericht reproduzierbar.
- HeiaH entscheidet über das 007-Budget einschließlich Loop-Korrektur. Keine Vergabe von 0.4.57. Vor dem Song Builder die Zeigertabellen auf beiden Zielen neu messen. Bassprüfung getrennt, 008 weiter gesperrt.

## 007 · HARMONIZE B nach L1 gemessen · 21.12.2026

[Prüfpatch, vier Builds und Hosttests](harmonize/007-b-057/README.md) · [Auftrag 007](auftraege/007-harmonize.md) · 0.4.57 ist eine Messkennung und weiter frei. Letzter privater Gerätebuild bleibt 0.4.56.

- Mit derselben Kennung ohne und mit B gemessen. Standard +2.640 B, 9.664 B frei, 1.472 B über der Reserve. m-card +2.636 B, 12.928 B frei, 4.736 B über der Reserve.
- 378 Prüfungen ergeben dieselbe CSV wie R3 B. 1.603 DSP-Hashes stimmen mit L1 überein. 18 ausgewählte Host-Szenarien, Rückspeichern einer Testkopie in 0.4.56 und simulierte Loader-Wechsel in beide Richtungen bestanden.
- **Freigabe angehalten.** B ist für die Prüfung vorgesehen. HeiaH entscheidet über die 640 B über dem 2.000-B-Limit. Hörvergleich R2 gegen B mit Pad und Pluck, vollständige Regression und Gerätetest stehen aus. Die Bassprüfung bleibt separat. 008 bleibt gesperrt.

## 0.4.56 · L1 ohne HARMONIZE · 21.12.2026

[Build, Messwerte, Zeitgebertest und Prüfliste](harmonize/l1/release-056/README.md) · [Register](SHROOM-BUILDS.md) · Quellstand `ed061f0` · Build `79E3EE3B`. Nur private Installer. Die folgenden älteren Abschnitte mit 0.4.56 beschreiben Versuche vor der Vergabe der Geräteversion.

- 1.080 B weniger Flash pro Ziel. Standard hat 12.300 B frei, m-card 15.564 B. SRAM unverändert. Die vier Byte gegenüber der ersten L1-Probe sind die benannte LFO-Kennung. Beide Marker sind in beiden ELF-Dateien getrennt.
- Die Basis liefert unter LOOM_LOAD=20 ebenfalls vereinzelt andere WAVs. Dieselbe Zeitreihe führt auf beiden Hosts zum selben Ergebnis, einschließlich der reproduzierten Abweichung. Für die allererste Auffälligkeit fehlt die Zeitreihe.
- Am Gerät stehen die Namensseiten in beiden Schriftgrößen aus. Der frühe SEL-Fix für MELODY ist enthalten. Kein neuer Projektblock.
- 0.4.57 ist die nächste freie Kennung. Vor 007 stehen Hörvergleich R2 gegen B mit Pad und Pluck sowie die Entscheidung über das 2.000-B-Limit aus. 12.300 − 2.700 = 9.600 B frei wäre nur eine lineare Schätzung. Vor der Integration beide Varianten neu messen. Bassprüfung separat für alle Stile behandeln. 008 bleibt gesperrt.

## 0.4.56 · L1 zur Gegenprüfung · 20.12.2026

[Messbericht und Prüfpatch](harmonize/l1/README.md) · [Größen](harmonize/l1/data/memory.csv) · [Tests](harmonize/l1/data/tests.log)

Der isolierte Kandidat spart auf beiden Targets 1.084 B bei unverändertem SRAM. Standard hat damit 12.304 B Flash frei, m-card 15.568 B. Bitte die Namenszugriffe, die dynamischen LFO-Ziele und die Effektzuordnung gegenprüfen. Die erste WAV-Abweichung ließ sich nicht wiederholen. Die Limits für 007 bleiben offen. Erst R2 gegen B hören und über das Budget entscheiden, dann die Bassprüfung getrennt behandeln. 008 bleibt gesperrt. Die Diffs sind allein Reviewmaterial. Die Firmware wurde nicht umgestellt.

## 0.4.56 · Messrunde 2 vor L1 · 20.12.2026

[007 · Testwerte und Prüfpatch](auftraege/007-harmonize.md#ergebnis) · [008 · Messregel und Downgrade-Test](auftraege/008-sekundaerdominanten.md)

007 mit Tabelle und gekürzten Hinweisen spart 76 B. Einschließlich Loop, TURN- und OPEN-Prüfung kostet der Messstand 2.640 B über der Basis. 388 B bleiben über der Flash-Reserve. 008 ist zurückgestellt. L1 wurde in dieser Runde nicht gemessen. 0.4.55 kann bei neuen Stufenwerten in einer Kette auch die dahinter gespeicherten gültigen Scene-Harmonien überspringen. Bitte diesen Fall in den Kompatibilitätstests behalten. Nur Prüfdokumente auf GitHub, kein neuer Installer.

## 0.4.56 · HARMONIZE · Erster Budgetstopp, 20.12.2026

[Auftrag 007 mit Messwerten, Testumfang und offenen Punkten](auftraege/007-harmonize.md#ergebnis) · [Hörprobe für Chrome zum Herunterladen](harmonize/SHROOM-Harmonize.html) · [Prüfpatch](harmonize/007-teststand.patch)

Standard benötigt bei gleicher Kennung 2.312 B zusätzlich. Damit liegt die Messfassung 312 B über der vereinbarten Obergrenze. 8.908 B Flash und 15.344 B SRAM bleiben frei. Keine Auslieferung, kein m-card-Integrationsbuild. Die Firmware auf shroom-next bleibt bei 0.4.55 mit der NEXT-BAR-Nacharbeit. Die Dateien in docs sind für den Review bestimmt. Die spätere Ergänzung aus 1f138e5 ist mit ihren offenen Punkten im Auftrag festgehalten. Entscheidung von HeiaH abwarten.

## Arbeitsreihenfolge ab 0.4.55

**Nach dem Testbuild, nur im Quellcode** · Die Korrektur für frühes SEL liegt auf `shroom-next`. Sie ist für den nächsten Gerätebuild vorgesehen. Der verlinkte 0.4.55-Installer bleibt unverändert. Anschließend sieht die [Roadmap](SHROOM-050-MASTERPLAN.md) musikalische Vorschläge aus vorhandenem Bass oder Melodie vor.

- Reproduktion auf 0.4.55 mit dem C-E-E-G-Motiv aus der [Anleitung](SHROOM-RHYTHM.md). Während Takt zwei von Echo auf Lift drehen und vor der Eins SEL drücken. Zwei E gehen zu früh auf F. Der gespeicherte Takt stimmt.
- Die Korrektur hält die hörbare Antwort bis zum Taktstrich fest. Die UI darf diesen Puffer vorher nicht wiederverwenden. Der neue Test `queued` in `tests/host/shroom_melody_test.py` scheitert mit dem 0.4.55-Host und besteht mit der Korrektur inklusive WAV-Vergleich. Alle neun MELODY- und alle fünf GROOVE-Varianten sowie sechs gezielte Szenarien bestanden auch mit der [Korrektur 071cf6f](https://github.com/HeiaH/HeiaH-Shroom/commit/071cf6f5f22511e3d52168ee018c30bc2ed226ef) im Standard- und im m-card-Host. Schnelles Wiederöffnen, Stop und Undo wurden zusätzlich im Host geprüft.
- Bitte vor dem nächsten Gerätebuild insbesondere schnelles Wiederöffnen, Stop, Rücknahme und externe Clock in diesem Übergang prüfen. Der Volltest des ausgelieferten Builds und die separaten Host-Tests der Nacharbeit haben unterschiedliche Quellstände.

## Claude · Speicherplan bis 0.5.0 · 20.12.2026

[SHROOM-SPEICHER-050.md](SHROOM-SPEICHER-050.md) · Gemessen an c6bacb4: Standard 11.228 B Flash frei, 3.036 B über der Reserve. 0.4.56 (Akkorde aus Bass und Melodie) passt mit geschätzt 0,7–1,2 KB, wenn es als dritter Planer im vorhandenen Kern aus `rh_listen` und `groove_copy` läuft und einen 8-Byte-Builder-Block in `proj.local[scene]` schreibt. Die Summe 0.4.56–0.4.59 liegt geschätzt bei 4,4–8,7 KB. Vorschlag: vor 0.4.57 ein verlustfreier Speicher-Build (123 Zeigertabellen mit 4.692 B packen, `start()` mit 3.526 B prüfen). Kein dritter Build `SHROOM_LITE`.

**HeiaH hat entschieden:** kein LITE/FULL, die 8-KiB-Reserve bleibt, 0.4.56 = HARMONIZE. Auftrag für Codex: [007](auftraege/007-harmonize.md). Erst Algorithmus mit Hörbeispielen, dann HeiaHs Urteil, dann Firmware. Wichtig: Ein frei gesetztes A7♭9 und gemischte Farben passen nicht ins heutige HS01-Format. Dm7/F ergibt sich aus dem F der Bassspur. SIMPLE, SOUL, TURN und durchgängiges Sus4 sind darstellbar.

## 0.4.55 · Melodie-Builder · 724FF50C

[Quellstand 3619152](https://github.com/HeiaH/HeiaH-Shroom/commit/36191520437d96036cc67a9915e76d95f38b4be5) · Standard `FM-1_10000455` · m-card `FM-1_16000455`. Privater Testbuild. Gerätetest beider Varianten offen.

- [MELODY mit Hörbeispielen und Tastenfolge](SHROOM-RHYTHM.md) unter GROOVE. Ein Takt mit eigenen Tönen wird zu zwei, vier oder acht Takten. Echo wiederholt leiser, Lift variiert in Skalenstufen, Reply antwortet in umgekehrter Tonfolge. Die erste Hälfte jedes Taktpaars behält das Motiv.
- ALGO zum Vergleichen, HOME zum Verlassen, SEL für ein neues Pattern, HOME + REC und HOME + PLAY für Undo und Redo. Ein neuer Eintrag benötigt erst beim Übernehmen Platz. Projektformat und Klangressourcen bleiben erhalten.
- **Hinweis zum Testbuild** · Bei laufendem Transport mit SEL warten, bis NEXT BAR verschwindet. Sonst kann die neue Variante im aktuellen Takt hörbar werden. Die gespeicherten Töne stimmen.
- Freier Flash / freier SRAM in Byte gegenüber 0.4.54 auf Standard 12.724 / 15.344 → 11.296 / 15.344, auf m-card 15.932 / 14.904 → 14.528 / 14.840.

**Für Claude** · Nachbau aus dem verlinkten Quellstand. Die Version im Register wird nach Abschluss beider Builds bereits auf die nächste freie Kennung gesetzt. Der Pages-Installer und der Simulator 0.4.52 bleiben unverändert.

- `app/shroom_rhythm.c` baut die Antwort im inaktiven Vorschaupuffer. Die vier möglichen Antworttakte teilen den Speicher mit den Kit- und Gate-Daten von GROOVE. Die Skala wird bei der Auswahl gelesen. Follow, Instrument und Tempo bleiben Einstellungen der Spur bzw. des Projekts. `app/seq/seq.c` behält beim Übernehmen die Phrasenposition der gewählten Melodiespur.
- `tests/host/shroom_melody_test.py` vergleicht alle neun Varianten in der Vorschau mit der Übernahme vor PLAY und der Übernahme während der laufenden Phrase. Für den Klangvergleich ist die Host-Last fest eingestellt. Beide Spuren des Tests, MIDI und WAV, stimmen in diesen Fällen überein. Das prüft keine CPU-Spitzen am Gerät.
- `tests/scenarios/shroom_melody.xy` deckt Wechsel, Längen, Quellschutz, Undo, Redo, volle Bank, Akkorde, ARP und Locks ab. `tests/scenarios/shroom_melody_keys.xy` bildet die Tastenfolge und den Test in C-Moll nach.
- Sechs Vergleichsprojekte von 0.4.54 waren bei Projektdaten, Audio und erneutem Speichern identisch. Umgekehrt wurden je ein neues Echo-, Lift- und Reply-Projekt mit 2, 4 und 8 Takten in beiden Standard-Hosts geladen, gerendert und erneut gespeichert. Alle drei Vergleiche waren ebenfalls bytegleich.
- Am FM-1 bleiben die Hörprobe, externer Takt, Wechsel im laufenden Arrangement und die Last im dichten Loop offen. Die m-card-Messung beim Laden großer SFZ-Instrumente bleibt separat.

**Testabschluss 0.4.55 · 724FF50C**

- Standard hat alle 299 Gruppen des Gesamtlaufs bestanden, darunter 239 Szenarien einschließlich beider neuen MELODY-Bedienabläufe. Der separate MELODY-Test für Audio und USB-MIDI bestand ebenfalls. Zusammen sind das 300 Prüfgruppen. Die m-card-Prüfungen liefen separat und bestanden. Alle 1.603 DSP-Referenzen stimmen mit 0.4.54 überein.
- 746 Displaybilder gegenüber 741 in 0.4.54. Fünf neue MELODY-Bilder, zehn geänderte Listenansichten und zwei Bilder mit variablen Diagnosewerten. Keines der bisherigen Bilder fehlt.
- Nur der künstliche Diagnoseabruf `speakdump` in `reader.xy` überfüllt wie bisher die Befehlswarteschlange (512/512, 817 verworfen). Derselbe Ablauf ohne Dump erreicht 45/512 ohne Verlust. Die übrigen 238 Szenarien melden keine verworfenen Einträge.
- Beide eingebetteten Pakete und die lokalen Downloads wurden abgeglichen. Der statisch geschätzte Hauptstack der m-card steigt um 16 B auf 10.512 B. Die Messung unter Last am Gerät bleibt offen.

FWSC SHA-256

- Standard `0f7b327dc2bacef51c66d9dd2848e6bb6cb3b517b277d3f502e7db93e45a2bd5`
- m-card `cdf2b56820f368b7133fd282985dea39bdeb8fd7c5a5447075ac002dae56c274`

## 0.4.54 · House und Neo Soul · EACFC119

[Quellstand e8944e4](https://github.com/HeiaH/HeiaH-Shroom/commit/e8944e4357214aadfbdc7c3134b76df34c9003a7) · Standard `FM-1_10000454` · m-card `FM-1_16000454`. Privater Testbuild. Standard gilt mit HeiaHs Weiterauftrag als bestanden. Für m-card ist der Gerätetest offen.

- [GROOVE](SHROOM-RHYTHM.md) bietet zwei neue Stile für jeweils zwei Takte. Das vorhandene Kit reicht zum Einstieg. Eigene Töne und Griffe liefern Bass, Akkordschläge, Ruf und Antwort. Die ersten drei Varianten behalten den eigenen Beat.
- Wechsel im Lauf zur nächsten Eins. HOME beendet die Vorschau. SEL übernimmt die Gruppe einschließlich T1 in freie Patterns. HOME + REC stellt die vorherige Auswahl wieder her. Projektformat und Klangressourcen bleiben gleich.
- Freier Flash / freier SRAM in Byte gegenüber 0.4.53 auf Standard 13.372 / 16.496 → 12.724 / 15.344, auf m-card 16.624 / 16.056 → 15.932 / 14.904.

**Für Claude** · Zum Nachbauen den Quellcommit oben verwenden. Das Register setzt die nächste freie Kennung auf 0.4.55. Bitte den Wechsel zwischen Answer und den beiden Stilen in beide Richtungen prüfen. T1 darf erst auf der Eins dazukommen oder den eigenen Beat wieder aufnehmen. Weitere Grenzfälle sind Übernahme in Takt eins oder zwei, Undo bei belegtem T1 und eigene Percussion auf den Plätzen 4–11.

- `app/shroom_rhythm.c` enthält sieben 32-Bit-Raster pro Stil, je 28 B vor Kompression. Mit geteilter Logik und Anzeige kosten beide Stile insgesamt 648 B App-Flash auf Standard und 692 B auf m-card. Die 28 B sind kein Pauschalpreis für einen weiteren Stil. Die beiden Vorschaupuffer in `app/seq/seq.h` kosten zusammen 1.152 B zusätzliches SRAM. Die Firmware enthält keine Demoaufnahmen.
- `tests/scenarios/shroom_styles.xy` deckt leeres T1, Wechsel, Kitmasken, Anschlagversatz, Akkorde, Undo, Redo und eine volle T1-Bank ab. `tests/host/shroom_band_test.py` prüft die fünf Varianten und vergleicht bei beiden Stilen die Audioausgabe und MIDI-Noten der Vorschau mit Übernahmen vor dem Start sowie im ersten und im zweiten Takt. Der Host verwendet dafür eine feste Last. Das ersetzt keine Messung der Audiolast am Gerät.
- Am FM-1 den hörbaren Kontrast, Wechsel ohne Aussetzer mit externer Clock und das Verhalten bei hoher Last beurteilen. Offen bleibt die Stackmessung beim Laden großer SFZ-Instrumente auf m-card.

**Testabschluss 0.4.54**

- Gesamtlauf mit 296 von 297 grünen Gruppen. Die einzige Abweichung war die bisherige Sollanzeige `Kick` in `stepmove.xy`. Die Erwartung lautet jetzt `1/5 Kick`. Der separate Feel-Wert bleibt bei 7. Nach der Korrektur liefen alle 237 Szenarien erneut grün, darunter alle fünf GROOVE-Beschriftungen. Die übrigen 60 Gruppen stammen aus dem Gesamtlauf. Firmware unverändert.
- m-card separat grün. Beide Host-Varianten liefern beim Vergleich über vier Takte für beide Stile dieselben MIDI-Anschläge und bytegleiche WAV-Dateien vor und nach SEL. Für beide Varianten liefen die Prüfungen von Bootdaten, OTA und Loader in beide Richtungen mit 0.4.53 durch. Statische Stackwerte für Hauptprogramm / Interrupts bleiben auf Standard bei 5.844 / 5.588 B und auf m-card bei 10.496 / 5.696 B.
- 1.603 DSP-Fingerabdrücke identisch. Sechs Vergleichsprojekte aus 0.4.53 liefern dieselben Daten und denselben Klang. Je ein mit 0.4.54 übernommenes House- und Neo-Soul-Projekt ließ sich in beiden Hosts der Standard-Firmware (0.4.53 und 0.4.54) identisch abspielen und erneut speichern.
- 741 Displaybilder, davon vier neu. Gegen 0.4.53 ändern sich zehn Bilder durch die Nummerierung und zwei durch den dynamischen Spitzenwert der Debug-Anzeige. Die [Bedienseite](SHROOM-RHYTHM.md) enthält Aufnahmen und zwei echte Displaybilder.
- In den beiden GROOVE-Szenarien erreichte die Audiowarteschlange 47 bzw. 50 von 512 Plätzen ohne verworfene Einträge. Wie bei [006](auftraege/006-speicher-verlustfrei-audit.md#ergebnis) verwirft der reine Host-Export `speakdump` in `reader.xy` 817 Einträge. Ohne diesen Befehl waren es 0 bei einer Spitze von 45.

FWSC SHA-256

- Standard `df82b4b1ae44c79dda2e53d8872315e94c1ef058b4ac3e71767f86e93a9f2f11`
- m-card `351389b6cd25081223938c663b36812adc7164cc33739b66ef143debf7ca3537`

## 0.4.53 · Speicher ohne geänderte Bedienung · D93E3880

[Quellstand a32698b](https://github.com/HeiaH/HeiaH-Shroom/commit/a32698bed36bb098bde6f4fc4c603d63b21b1ead) · Standard `FM-1_10000453` · m-card `FM-1_16000453`. Privater Testbuild. Standard gilt mit HeiaHs Weiterauftrag als bestanden. Für m-card ist der Gerätetest offen.

- Die Oberfläche verwendet einen gemeinsamen Parameterpuffer. Leere Benutzer-Sampleplätze belegen auf Standard weniger RAM. Die bestehende Kompression der Menütexte nutzt den verbleibenden Platz im bisherigen Budget.
- Auf m-card verwenden 28 SFZ-Schreibweisen eine gemeinsame Feldtabelle. Klangerzeugung, Projektformat, Presets, Ressourcen und die 512 Plätze für Audiobefehle bleiben erhalten.
- Freier Flash / freier SRAM in Byte gegenüber 0.4.52 auf Standard 13.188 / 16.304 → 13.372 / 16.496, auf m-card 16.180 / 15.672 → 16.624 / 16.056. Das Ziel von 1–4 KB zusätzlichem Flash wurde verfehlt.

**Für Claude** · [Auftrag 006 mit Messreihe und Prüfsummen](auftraege/006-speicher-verlustfrei-audit.md#ergebnis). Bitte unabhängig nachbauen und besonders die Lebensdauer von `page_par`, die Auswahl der indirekten Texte, die SFZ-Aliase und den Abstand der Warteschlange zur gemessenen Spitze prüfen. Ein abweichender Git-Stand kann die komprimierte Größe beeinflussen. Zum Nachbauen den Quellcommit aus dem Register verwenden, da `SHROOM_VERSION` danach bereits die nächste freie Kennung nennt.

**Testabschluss** · 296/296 Gruppen einschließlich 236 Szenarien und m-card separat grün. 1.603 DSP-Fingerabdrücke und alle sechs Projekt-, Audio- und Wiederladevergleiche sind identisch. Unter allen 737 PNG-Dateien (davon 594 aus Szenarien) weicht nur die Spitzenlast auf der Debug-Seite ab. Bei der Prüfung der 512 Befehlsplätze die Sonderrolle von `speakdump` berücksichtigen. Der Host-Export verwirft 817 Einträge, vor und nach der Änderung identisch. Der Vergleich ohne Export und die übrigen 235 Szenarien zeigen keine Verluste. Messwerte und Wiederholung stehen in [006](auftraege/006-speicher-verlustfrei-audit.md#ergebnis). Der reale Kaltstart und Lastmessungen bleiben offen.

## 0.4.52 · Stabile Stimmenübergabe und SFZ-Import · E80B6473

[Quellstand 7685eda](https://github.com/HeiaH/HeiaH-Shroom/commit/7685edaa951030194db46646a2a6951ccde0c0e3) · Standard `FM-1_10000452` · m-card `FM-1_16000452`. Privater Testbuild. Standard gilt mit HeiaHs Weiterauftrag als bestanden. Für m-card ist der Gerätetest offen.

- Bei dichten Loops konnten für einen Audioblock Stimmen und USB-Spuren fehlen, wenn der zweite Kern sie spät übernommen hatte. Die Audio-Engine wartet einmal pro Auftrag, übernimmt das Ergebnis und löscht den Auftrag. Bei einem Fehler berechnet der erste Kern die übernommenen Stimmen erneut.
- Auf m-card und im Browser bleiben bei SFZ-Instrumenten Transposition und Feinstimmung über Gruppen und Regionen unabhängig. Kurze Filterangaben wie `lpf` sind abgesichert. Das bisherige Limit von 65.535 Samples für den Startversatz steht im [Handbuch](MANUAL.md).
- Freier Flash gegenüber 0.4.51 auf Standard 13.208 → 13.188 B, auf m-card 16.212 → 16.180 B. Freier SRAM bleibt bei 16.304 bzw. 15.672 B. Bedienung, Projektformat und Ressourcen bleiben gleich.

**Für Claude** · [Auftrag 005 mit Vergleichswerten](auftraege/005-stabilitaet-audit.md#ergebnis). Bitte besonders den späten Zugriff auf die letzte Stimme, das einmalige Warten beim Fehlerfall, den leeren Folgeblock und die SFZ-Vererbung prüfen. Der Host kann die Reihenfolge erzwingen. Über ihre Häufigkeit am FM-1 sagt das nichts aus. Für die Entscheidung über den SFZ-Puffer fehlt der gemessene Stack nach einem großen Import.

**Testabschluss** · Standard 295 von 295 Gruppen, darunter alle 236 Szenarien. Den inzwischen fest eingebundenen Test `shroom-core2` zusätzlich mit demselben Host ausgeführt. Das ergibt 296 abgedeckte Gruppen. Alle 1.603 DSP-Fingerabdrücke stimmen mit 0.4.51 überein. Bei 594 Szenariobildern unterschied sich nur der Spitzenwert der Lastanzeige in `pages/status.png`. Bei sechs Groove-Projekten sind Daten, Audio und erneutes Speichern bytegleich. m-card-Suite einschließlich Browser und 160 ARP-Kombinationen grün. Beide Installer geprüft, Update und Rückweg jeweils im Testloader. Offen bleiben die reale Auslastung in dichten Loops und die Stackmessung beim SFZ-Laden.

## 0.4.51 · Gemeinsamer Groove über zwei Takte · 134E8C12

[Quellstand 4e2fa66](https://github.com/HeiaH/HeiaH-Shroom/commit/4e2fa6626a118609d624a6f9970251b91b25954f) · Standard `FM-1_10000451` · m-card `FM-1_16000451`. Privater Testbuild. Standard gilt mit HeiaHs Weiterauftrag als bestanden. Für m-card ist der Gerätetest offen.

- Steps → SEL → SELECT 1 → GROOVE direkt unter RHYTHM. Mit PLAY starten, mit ALGO Kick, Space oder Answer zum nächsten Takt wählen. HOME verwirft die Vorschau. Die bisherigen einzelnen RHYTHM-Varianten bleiben verfügbar.
- T1 liefert den Beat. Die Bassrolle findet ihren Platz zur Kick, Chords setzt Akzente, Lead ruft im ersten Takt, Keys oder ein laufender Arpeggiator antworten im zweiten. Tonmaterial und Klang stammen aus den eigenen Spuren.
- SEL legt je beteiligter Begleitspur eine freie Kopie mit 32 Steps an. Bei Platzmangel bleibt alles unverändert. HOME + REC nimmt die Gruppenauswahl zurück, HOME + PLAY stellt sie wieder her. Die Kopien bleiben erhalten. Mit SAVE das Projekt sichern.
- Standard hat 13.208 B Flash frei (vorher 15.840) und 16.304 B SRAM (vorher 17.552). m-card hat 16.212 B Flash frei (vorher 18.944) und 15.672 B SRAM (vorher 16.696). Das Build-Werkzeug warnt ab jetzt unter 8.192 B freiem Flash oder SRAM. Die technischen Mindestgrenzen bleiben bestehen.
- [Mindmap mit Hörvergleich](https://heiah.github.io/HeiaH-Shroom/wegweiser.html#10-0-0) und [Songkurs](https://heiah.github.io/HeiaH-Shroom/wegweiser.html#6-0-0) beschreiben den Testbuild. Der öffentliche Installer bleibt auf dem bisherigen Stand.

### Frühere Übergabe vor 0.4.52

Der Groove war bereits als 0.4.51 gebaut und ausgegeben, als die Rückmeldung zu Auftrag 005 eintraf. Diese Kennung bleibt unverändert. Die Korrekturen folgten separat in 0.4.52.

1. Als Nächstes [005](auftraege/005-stabilitaet-audit.md) separat bearbeiten. Der ältere Timingfehler in `render_sub` ist in 0.4.51 noch offen. Auf dem Host die Reihenfolgen beim letzten Griff nach Stimmen gezielt variieren, auch mit null Stimmen. Kein veraltetes `c2_chain`, kein zweites Warten auf denselben Auftrag, Fehlerpfad erhalten. m-card beim SFZ-Import messen.
2. Danach [006](auftraege/006-speicher-verlustfrei-audit.md) gegen die stabilisierte Basis messen. Die SRAM-Warnung wurde schon vorgezogen. Keine Kürzung von Instrumenten, MIDI, Diagnose oder Audio-Pools. Das veraltete Paket `shroom-0.0.12.fwsc` ist aus dem Branch entfernt.

**Geprüft** · Bootdaten, OTA und Loader zwischen 0.4.50 und 0.4.51 in beiden Richtungen für beide Varianten. Ressourcen gleich. m-card-Suite inklusive separat nachgeholter Browserprüfung der Sample-Seite. Bei allen drei Varianten stimmen die USB-Noten von Vorschau und Übernahme überein, die Projektbytes bleiben nach Abbruch gleich. Die Anleitung verwendet Host-Bilder und drei echte Host-Aufnahmen. 319 Ansichten bei 390 und 1.360 Pixeln geprüft.

**Testabschluss** · Im Standardlauf bestanden zunächst 294 von 295 Gruppen. Der Test `stepmove` sprang über den Namen GROOVE zur neuen Variantenwahl. Der gleichnamige Regler ist weiterhin unter Feel. Seit `e178377` prüft der Test beide Wege ausdrücklich (Kick oben, 7 unter Feel, QUANT 90). Im Nachlauf bestanden alle 236 Szenarien einschließlich `stepmove` sowie die Prüfungen für Display und MIDI. Damit ist jede Gruppe abgedeckt. Die 1.603 DSP-Hashes sind bitgleich mit 0.4.50. Die acht Tests der Build-Prüfung einschließlich der neuen SRAM-Grenze sind grün. Die Anleitung in `279ad2a` erklärt beide GROOVE-Zeilen.

**Auftrag 005** · Die drei Fehlerbilder ließen sich durch erzwungene Reihenfolgen am Host reproduzieren. Der [isolierte Versuch](auftraege/005-stabilitaet-audit.md#vorversuch-zur-übergabe--codex-20122026) ist noch kein integrierter Fix. Die Zahl tatsächlich betroffener Blöcke auf dem FM-1 ist unbekannt.

**Am Gerät offen** · Übergang zwischen Takt 1 und 2, Übernahme im zweiten Takt, Rückkehr mit HOME und Undo der Gruppe. Die 8-KiB-SRAM-Grenze betrifft freien Speicher, sie beweist keine Stackreserve.

## 0.4.50 · Mehr Platz für Rhythmus und Begleitung · 3D97BC46

[Quellstand 29463cd](https://github.com/HeiaH/HeiaH-Shroom/commit/29463cdbbfd07e0d6f0cf39c8be652f93a345c39) · Standard `FM-1_10000450` · m-card `FM-1_16000450`. Standard nach Weiterauftrag akzeptiert. Für m-card liegt keine Rückmeldung vom Gerät vor.

- Gleiche Bedienung, Klangerzeugung, Presets und Projektformate wie in 0.4.49. MIDI-Zeitstempel, Bluetooth-MIDI, Absturzprotokoll und Screenreader bleiben erhalten.
- Der bestehende UPKR-Startvorgang entpackt auch längere Displaytexte in das SRAM. Gemeinsamer Code für wiederkehrende Bildschirmabfragen spart zusätzlich Flash. Die Audio-Pools bleiben gleich groß.
- Standard hat 15.840 B Flash frei (+7.572 B), davon 7.648 B über der Planungsreserve von 8 KiB. Freies SRAM sinkt von 30.960 auf 17.552 B.
- m-card hat 18.944 B Flash frei (+7.736 B), davon 10.752 B über der Planungsreserve. Freies SRAM sinkt von 30.680 auf 16.696 B.
- Auf dem Gerät besonders den Kaltstart und die Texte bei HOME, SEL und RHYTHM beachten. Die Dauer des Starts wurde am Gerät noch nicht gemessen.

**Messreihe für Standard**

| Schritt | App in Byte | Flash frei | Zugewinn zum vorherigen Schritt | SRAM frei |
|---|---:|---:|---:|---:|
| 0.4.49 und Vergleich mit Kennung 0.4.50 | 589.680 | 8.268 | – | 30.960 |
| `playing` und `step_shown` als gemeinsame Funktionen | 589.444 | 8.504 | 236 | 30.960 |
| Bestehende Code-Zusammenfassung auf die SHROOM-Seiten erweitern | 589.044 | 8.904 | 400 | 30.960 |
| Zwischenversuch mit direkten Texten ab 12 Byte | 584.180 | 13.768 | 4.864 | 21.552 |
| Final mit Texten ab 8 Byte und Menülisten | 582.108 | 15.840 | 2.072 | 17.552 |

Die Schritte sind aufeinander aufgebaut. Die Größe des App-Images im Gerät ist maßgeblich. Ein gleich großes FWSC-Paket kann mehr freien App-Flash enthalten. Die Hauptänderung tauscht SRAM gegen Flash. Ohne diesen Tausch bleiben im Versuch 636 B Gewinn. Für die künftigen Groove-Bausteine auf Standard mit **7.648 B** zusätzlichem App-Code und Daten bis zur 8-KiB-Reserve planen. Den freien RAM separat verfolgen.

**Geprüfte Grenzen**

- Gleicher Compiler 23.1.8-1, unveränderte Build-Flags und Bootdecoder. `tools/size_fns.py` erkennt die zusätzlichen Quelldateien der Seiten. Die Sperre für Interrupts und getrennte Codebereiche bleibt aktiv. Längere, ausschließlich auf diesen Seiten verwendete Texte landen in `.data.shroom_text` mit höchstens 14.336 B vor Optimierung. Kürzere, von anderen Funktionen mitgenutzte oder überzählige Texte bleiben im Flash. Ohne UPKR entfällt die Umplatzierung.
- Standard und m-card mit 683 und 727 tatsächlich eingebauten Texten aus den Startdaten gegen 0.4.49 verglichen. Nur die Kennung VERSION wechselt. Bootdaten jetzt 14.096 / 14.452 B gepackt. Die Ressourcen bleiben je Variante bytegleich. Die Audio-Pools umfassen weiterhin 360.224 / 343.032 B. Statische Stackgrenzen für Hauptprogramm und verschachtelte Interrupts bei 5.844 / 5.584 B bzw. 10.492 / 5.692 B.
- Beide Varianten bestehen Boot-CRC, OTA und Loader in beide Richtungen zu 0.4.49. m-card-Suite inklusive 160 ARP-Kombinationen grün. Installer und Emulator mit eingebetteten Dateien geprüft.
- Wiederholbarer Projektvergleich mit `python3 tests/host/shroom_project_compare.py PFAD_ZUM_049_HOST PFAD_ZUM_050_HOST`. Sechs Projekte mit Beat, Bass, Akkorden, Melodie und Arp auf 0.4.49 erzeugt. Über zehn Durchläufe sind Projektinhalt, PCM und erneutes Speichern bei allen 60 Vergleichen bytegleich. Mit gemessener Zeit pro Stimme gab es auch bei 0.4.49 allein eine Abweichung in 20 Wiederholungen. Eine feste Gesamtlast allein reichte nicht aus. Der Vergleich nutzt daher `LOOM_LOAD=0` und `LOOM_WORK=1` für identische Zeitvorgaben. Das ist kein Lasttest am Gerät.
- Alle 293 Testgruppen der Standard-Suite bestanden, darunter 235 Szenarien, ohne Auslassungen. Alle 1.603 DSP-Fingerabdrücke stimmen mit 0.4.49 überein. Von 735 Host-Bildschirmbildern sind 734 bytegleich. Bei `pages/status.png` ändert sich nur die Anzeige der gemessenen Audio-Spitzenlast.
- FWSC SHA-256 Standard `aab1a8c3471393e9e46151aea89a721560d5792f2f56332d17897726551a08e5`
- FWSC SHA-256 m-card `ee040ab52ce31003fa1b18e9f244b8252fb0acb9e4a7d04747e5b59d42b83947`
- 0.4.51 ist die nächste freie Kennung. Nächster Vorschlag bleibt ein gemeinsamer Loop, der die Phrasen für Drums, Bass, Harmonie, Melodie und Arp zum selben Takt verbindet. Der öffentliche Installer bleibt unverändert.

### Review Claude · Go für den Hardwaretest

Geprüft auf `8063a2a`. **Go** für Standard und m-card am FM-1.

- **Selbst gelaufen.** Standard-Suite 286 ok, 7 übersprungen nur wegen fehlender Werkzeuge in der Cloud (slices-page, update path, emu, export), zusammen 293. 1.603 DSP-Fingerabdrücke gleich gegen einen eigenen 0.4.49-Host (`9aab97e`). `shroom_project_compare.py` 0.4.49 gegen 0.4.50: alle sechs Projekte bei Inhalt, Audio und erneutem Speichern gleich. Das Gerätebild selbst kann ich hier nicht bauen. Den Textvergleich 683/727 aus den Startdaten übernehme ich ungeprüft.
- **RAM.** Der Rückgang 30.960 → 17.552 B ist reine Belegung von bisher ungenutztem SRAM. Der freie Bereich liegt in `app_packed.ld` zwischen `_pool_end` und den Stacks, die Firmware nutzt ihn zur Laufzeit nicht (kein malloc, Pools unverändert). Haupt- und Interrupt-Stack haben feste Größen oberhalb davon und werden durch 0.4.50 nicht kleiner. Es gibt keine neue Laufzeitspitze.
- **Auswahl der Texte.** Strings im SRAM sind nach dem Entpacken überall lesbar. Gefährlich wäre nur eine Nutzung vor `boot_image()` in `fm1_cstart`, und die Boot-Funktionen sind ausgeschlossen. Der Ausschluss von IRQ-Pfaden ist strenger als nötig, also sicher. Bei einem Speicherüberschreiber würden Texte verstümmelt. Das ist eher ein sichtbares Warnsignal als ein neues Risiko.
- **Start.** Nachgestellt mit 13.400 B UI-Text aus den Quellen: UPKR `-9 -p 2` packt auf 5.232 B (Codex: +5.740 B), dabei gibt es 60.000 Bit-Dekodierungen plus CRC. Geschätzt kostet das etwa 10 ms mehr bei 360 MHz und weniger als 0,2 s selbst bei Quarztakt. Der Watchdog steht beim Entpacken auf 8 s (`0x0D`). Am Gerät reicht ein Vergleich des Kaltstarts mit 0.4.49 nach Gefühl.

**Hinweise, keine Blocker**

1. SRAM ist ab jetzt ein echtes Budget. `shroom_budget.json` warnt erst 2.048 B über `pool_spare`. Ich schlage eine Planungsreserve von 8 KiB SRAM vor, analog zum Flash. Die Grenze liegt dann bei Standard bei 9.360 B und bei m-card bei 8.504 B für neue RAM-Zustände, etwa für den gemeinsamen Groove.
2. `UI_TEXT_LIMIT` (14.336 B) ist fast ausgeschöpft. Neue UI-Texte landen dann automatisch im Flash. Das ist richtig, sollte aber bei der Messung neuer Funktionen beachtet werden. Die Grenze ist zugleich der Regler, falls RAM später knapper wird als Flash.
3. Unverändert seit 0.4.46, aber zu beachten: Der verschachtelte Interrupt-Stack liegt bei 5.584 von 6.400 B, also 816 B Abstand und unter der 25-%-Marge von `stack_check`. Beim m-card-Hauptstack sind es 10.492 von 12.288 B. Beide Werte gehören in die Gerätemessung von Auftrag 005 C (`perf_read.py --stacks`).

## 0.4.49 · Bass zu T1 vorhören · 56B10514

[Quellstand 77f9bac](https://github.com/HeiaH/HeiaH-Shroom/commit/77f9bac032c3f228fdbc3e7c8242358d4c0cc729) · Standard `FM-1_10000449` · m-card `FM-1_16000449` · privater Testbuild. Standard mit dem Weiterauftrag von HeiaH freigegeben, m-card ohne eigene Rückmeldung.

- T1 mit Kick und Snare, T2 mit den gewünschten Bassnoten. Auf der Steps-Seite von T2 **SEL** drücken, mit **SELECT** zu **RHYTHM** gehen, mit **ALGO** wählen. Von Son 23 vier Rastungen nach links zu Kick, je eine nach rechts zu Space und Answer.
- **Kick** folgt der Bassdrum. **Space** nimmt nur die erste Kick je halbem Takt. **Answer** übernimmt eine Kick auf der Eins und antwortet eine Achtel nach einer Kick, wenn beide folgenden Steps frei von Kick und Snare sind. Die eigenen Töne laufen zyklisch weiter.
- **PLAY** startet und stoppt den normalen Transport. Zwischen diesen drei Varianten gilt beim Wechsel die nächste Eins der Spur (**NEXT BAR**). **HOME** beendet die Vorschau. Die Bank und Undo bleiben erhalten, auch bei acht belegten Plätzen. Erst **SEL** erzeugt eine Kopie in einem freien Slot. **HOME + REC** nimmt die Kopie zurück.
- Bestehende RHYTHM-Grenzen beachten. 4/4 ×1, ein oder eine gerade Zahl Takte, passende Längen, einfache Steps ohne Bedingungen, Comps oder Locks, keine Aufnahme. Die Vorschau nutzt auf der Zielspur vorübergehend die erzeugten Steps vor Weave. Sie ersetzt keine Kit-Spur. Projektformat und Ressourcen bleiben gleich.
- Freier Flash Standard 8.900 → 8.268 B, m-card 11.788 → 11.208 B. Freies SRAM Standard 33.040 → 30.960 B, m-card 32.792 → 30.680 B. Die Schrittzeiger liegen in zwei RAM-Puffern. UI und Audiopfad teilen sich keine schreibbaren Patternkopien.

**Prüfung und Übergabe**

Mit `python3 tests/host/shroom_preview_test.py app/build/host/loom_host` lässt sich die Hörprobe wiederholen. Für m-card den entsprechenden Host angeben. Der Test prüft die Bassnoten relativ zur ersten Kick und vergleicht Pattern, Projekt und Parameter vor und nach HOME byteweise. Alle sechs Fälle bestanden auf beiden Hosts. Bei einem zusätzlichen Wechsel Kick → Space → Answer → HOME waren alle 82.632 Bytes im Standard-Projektdump identisch.

- Für die zwei T1-Beats aus der Hörprobe unten jeweils Kick, Space und Answer vorgehört und separat mit SEL kopiert. Die T2-MIDI-Ausgaben über zwei Takte stimmen im Standard- und m-card-Host in Tonhöhe, Velocity und Reihenfolge überein. Relative Zeitstempel weichen maximal 1 ms ab. Kein Rückschluss auf die Latenz echter Hardware.
- Standard vollständig grün, 292 Testgruppen mit 235 Szenarien, keine übersprungen. 1.603 DSP-Fingerabdrücke stimmen mit 0.4.48 überein. Auch nach 34 schnellen Wechseln mit ALGO blieben im Host der Projektdump identisch und nach Stop keine MIDI-Noten aktiv.
- Die fünf Rhythmusszenarien bestehen auf Standard mit 154 Prüfungen. Davon entfallen 36 auf `tests/scenarios/shroom_rhythm_preview.xy`, auch in `tests/card/run.sh`. Die reguläre m-card-Suite einschließlich 160 ARP-Kombinationen besteht. Zusätzlich auf m-card ausgeführtes Standard-Szenario `shroom_rhythm.xy` meldet beim Laden von `cuts_bank.bin` null User-Samples und drei abweichende Slice-Werte (zweimal cutlane, einmal cut). Identisch mit dem m-card-Host 0.4.48 reproduziert.
- Bootdaten 8.356 / 8.496 B. Hauptstack / verschachtelte Interrupts Standard 5.844 / 5.584 B und m-card 10.496 / 5.692 B. Boot-CRC, OTA, Loader in beide Richtungen zwischen 0.4.48 und 0.4.49, Emulator und Versionsprüfungen bestanden.
- FWSC SHA-256 Standard `192c4e6bdaa4856a4be2855809772ebd9229daae90a7285c921cbb3e1a3c1849`
- FWSC SHA-256 m-card `cf2cb20b2ca69493a2f7eb65a3cbd54d27561e2a646c8167a57c89feb4b3c787`
- Am FM-1 auf den Übergang zur nächsten Eins und die Rückkehr zum Original achten. Bis zur 8-KiB-Reserve bleiben 76 B auf Standard. Vor weiteren Funktionen wieder messen. 0.4.50 ist nur die nächste freie Kennung. Der öffentliche Installer bleibt unverändert.

## Rhythmus · Hörprobe 01 auf 0.4.48

HeiaH hat 0.4.48 Standard mit „weiter“ freigegeben. Der nächste Entwicklungsschritt ist eine gemeinsame Groove-Vorschau. Die Firmware, Projektstruktur und der öffentliche Installer bleiben bei dieser Probe unverändert. Der nächste Build hat noch keine neue Kennung im Register.

**Spielprobe.** Bei 100 BPM erst Beat + Bass hören. Zwischen Kick, Space und Answer wechseln. Bei Answer die Kick von Synkope auf Gerade umstellen. Dann alle fünf Spuren dazunehmen und den zweiten Takt anhören. Die Auswahl im Browser wechselt auf der nächsten Eins. Beim Wechsel mittendrin bleibt die Position in der Zweitaktphrase erhalten. Die Bassquelle enthält nur A2 und E3.

| T1 Kick im Takt | T2 Kick | T2 Space | T2 Answer |
|---|---|---|---|
| 1, 4, 7, 10, 15 | 1, 4, 7, 10, 15 | 1, 10 | 1, 3, 9, 12 |
| 1, 5, 9, 13 | 1, 5, 9, 13 | 1, 9 | 1, 3, 7, 11, 15 |

Bei einer ungeraden Anzahl Anschläge pro Takt vertauschen A und E beim zweiten Durchlauf ihre Plätze. T3 spielt Stops mit zwei vorbereiteten Akkorden. T5 ergänzt mit Figure die erste Hälfte der Phrase, T6 antwortet mit Reply bei Achteltempo. Nur der Bass wird von der Kick abgeleitet. Die anderen Stimmen haben feste, zueinander passende Rollen. Die Probe erzeugt noch keine neuen Akkordfolgen.

**Nachbauen.** Vom Repository-Stamm mit gebautem Standard-Host, Python 3 und FFmpeg ausführen.

```sh
sh build.sh --host
python3 tests/host/shroom_groove.py app/build/host/loom_host build/groove --html build/groove/SHROOM-Groove-01.html
```

Ohne das Argument `--html` läuft der Test ohne FFmpeg. Die HTML-Datei neben dem Python-Skript ist eine Vorlage. Die erzeugte Datei enthält die Audiospuren. Die Einzeltests legen jeweils loop.xy und mix.wav ins angegebene Ausgabeverzeichnis. Keine Projektdateien vom Gerät erforderlich.

**Messung.** Sechs isolierte Host-Läufe mit 314 bestandenen Erwartungen, darunter alle Drum-Masken, Basspositionen, Patternwahl einschließlich Undo/Redo und Schutz des Ausgangsmaterials. Zusätzlich pro Lauf USB-Kanäle und Länge geprüft. Die Probe verwendet aus dem zweiten Durchlauf die fünf trockenen Mono-Spuren der USB-Simulation. T1 je Beat und T3/T5/T6 aus jeweils derselben Aufnahme halten den Vergleich stabil. Der Browser mischt selbst, ohne die Mastereffekte des FM-1. Im Chromium-Test liefen Audio, Umschalten zur Taktgrenze, Stummschaltung, Stop und Neustart nach dem Laden ohne Netzwerk. Keine neue Gerätefirmware und keine zusätzliche Flash-Belegung. Die 314 Erwartungen gehören zum separaten Hörtest, nicht zur Zahl der Standard-Testgruppen.

**Nächster Schritt für Codex und Claude.** Auf dem FM-1 erzeugt RHYTHM heute eine Kopie. HOME + REC wechselt das Pattern zurück, der verbrauchte Platz bleibt belegt. Als Nächstes eine hörbare Variante ohne Patternverbrauch erproben. Erst mit Kick/Space/Answer auf einer Bassspur, danach weitere Rollen. Während der Vorschau keine Änderungen an Noten, Locks, Szenen oder Undo. Im Stopp und bei laufendem Transport vergleichen. Beim Abbrechen keine hängenden Noten. Bei Bestätigung die vorhandenen Prüfungen der Patternwahl und den Rückweg wiederverwenden. Später Conductor, Weave, externe Clock und Loop-Grenzen für die gemeinsame Architektur prüfen. Vor einer neuen Firmware die 708 B über der Standard-Reserve erneut messen.

## 0.4.48 · Stabilität beim Projektwechsel und beim Live-Spiel · 8A06850F

[Quellstand b976d3d](https://github.com/HeiaH/HeiaH-Shroom/commit/b976d3d82c618cb326445d8f1a7011f6845c3643) · Standard `FM-1_10000448` · m-card `FM-1_16000448`. Privater Testbuild. Von 0.4.46 direkt auf 0.4.48 wechseln. **0.4.47 ist zurückgezogen.**

- Die Send- und Master-Delays fordern beim Projektwechsel nur die benötigte Speichermenge an. Bei gleicher Belegung dürfen die Effekte weiter ausklingen. So bekommt auch der m-card-Hall nach einem langen Delay wieder Platz.
- Enthält die synchrone Rückkehr von Stutter, Repeat und Echo mit externer MIDI-Clock, den korrigierten Delay-Hinweis und die neuen Tests aus 0.4.47. Bedienung, Projektformat und Ressourcen bleiben wie in 0.4.46.
- App-Flash frei gegenüber 0.4.46 bei Standard 8.980 → 8.900 B und bei m-card 11.872 → 11.788 B. Über der 8-KiB-Reserve bleiben 708 bzw. 3.596 B. SRAM unverändert bei 33.040 bzw. 32.792 B.

### Prüfpunkte für Claude

- Beim ersten Ansatz löschte `pool_sends` alle Send- und Master-Puffer beim Laden. Das änderte die PCM-Referenz `chain.wav` aus 0.4.43. 0.4.48 setzt die alte Mindestbelegung nur in der Bedarfsrechnung von `fx_pool_need` und `master_pool_need` aus. Die reguläre Speicherzuteilung entscheidet über das Leeren. Der Name im Größenoptimierer folgt der umbenannten Funktion. Die Referenzen für Audio und gespeicherte Daten sind unverändert.
- `tests/host/shroom_grip_compat.py` und `tests/scenarios/shroom_sendmem.xy` bestehen zusammen im Einzeltest. Die komplette m-card-Suite mit 160 ARP-Kombinationen, Emulator, Boot-CRC, OTA und Loader 0.4.46 ↔ 0.4.48 bestehen. Der vollständige lokale Standard-Lauf ist abgeschlossen. Alle **291 Testgruppen** einschließlich 234 Szenarien und `shroom-grip-compat` bestanden ohne übersprungene Gruppe. Alle 1.603 DSP-Fingerabdrücke stimmen mit 0.4.46 überein. Die Referenz für `chain.wav` aus 0.4.43 blieb unverändert. Beide Offline-Installer und die eingebettete Emulator-Version sind geprüft.
- Die Bootdaten belegen 8.356 / 8.496 B. Hauptstack und verschachtelte Interrupts bleiben bei 5.852 / 5.584 B für Standard und 10.520 / 5.692 B für m-card. Die Ressourcen beider Varianten sind bytegleich mit 0.4.46.
- FWSC SHA-256 Standard `e264876242f3448b9e969026819190dc96d828a48e8dcddfb48d08a3a325ac76`
- FWSC SHA-256 m-card `e566f6b6c22c5946abdc5ea2ed8738091176fd9f20920065486653995e47b5dc`
- HeiaH hat Standard freigegeben. Für die externe Clock und die Audiolast liegen keine Einzelmessungen vor. Danach gemeinsam genutzte Rhythmusbausteine, dann Groove-Library. Keine Veröffentlichung des privaten Installers.

## 0.4.47 · Zurückgezogen · ACE0EB26

[Quellstand 15468e6](https://github.com/HeiaH/HeiaH-Shroom/commit/15468e61708334165eca7d305b8d2a966abaac0d) · Standard `FM-1_10000447` · m-card `FM-1_16000447`. 0.4.46 Standard ist von HeiaH freigegeben. 0.4.47 verfehlt in einer von 291 Standard-Testgruppen die PCM-Referenz für eine Akkordkette. Der Fehler ist in 0.4.48 korrigiert.

- Beim Projektwechsel geben die beiden Send-Effekte und der Master die alte Delay-Belegung frei. So kann der Hall auf der m-card beim erneuten Laden wieder seinen Speicher bekommen.
- Wenn ein langsames Tempo die Delay-Zeit begrenzt, empfiehlt das Display jetzt **RAISE TEMPO**. Bei belegtem Effektspeicher erscheint **REMOVE AN FX**.
- Bei externer MIDI-Clock kehren **Stutter, Repeat und Echo** im synchronen Modus zur richtigen Position und zum richtigen Pattern-Durchlauf zurück. DRIFT behält die gewollte Verschiebung. Bedienung, Projektformat und Klangalgorithmen bleiben gleich.

| Variante | Flash frei 0.4.46 → 0.4.47 | Über 8.192 B | SRAM frei, beide |
|---|---:|---:|---:|
| Standard | 8.980 → 8.908 B | 716 B | 33.040 B |
| m-card | 11.872 → 11.800 B | 3.608 B | 32.792 B |

### Abgleich für Claude

1. **Delay** nach LOOM-8 `544a52d` und Hinweis nach `f0d4e8d`. In `app/engine.c` erfolgt die Freigabe nur beim Neuaufbau des Pools. `tests/scenarios/shroom_sendmem.xy` lädt A → B → A mehrfach. In 0.4.46 blieben beim ersten Rückwechsel 43 statt 16 Blöcke belegt. Dem m-card-Hall fehlten die 26 Blöcke. Der Master behielt beim Rückwechsel 27 statt 11. Die Tests prüfen beide Varianten und den Master. `delaytime.xy` prüft den Tempohinweis.
2. **Live** nach `a42de89`. Der alte externe Rückweg scheiterte an der Abfrage des internen Timers. Im Vergleich blieb die betroffene Spur auf Step 7 statt 9. Zusätzlich zählt `app/seq/seq.c` die MIDI-Phase schon beim Einstieg, damit auch in schnellen Patterns der Durchlauf für Bedingungen und Weave stimmt. `t_loop_release_ext` in `tests/host/seq_test.c` vergleicht Step und Durchlauf mit einer unbeeinflussten Spur in 150 Kombinationen. Die Stichprobe mit 4.320 Kombinationen war ein separater lokaler Lauf. `shroom_live_keys.xy` sichert bei offener SEL-Liste das normale Vorhören und Loslassen ohne Live-Hold ab.
3. **Grenzen der Übernahme.** Der Arp-Fix und die manuelle Scene-Vormerkung sind in SHROOM bereits abgedeckt. Die Änderungen von LOOM an Start/Continue und PLL, der SD-Wakeup und die BSP-Flash-Sicherheit bleiben getrennte Prüfpunkte. Für den neuen Delay-Filter von LOOM gibt es hier keinen entsprechenden Signalweg.

### Messung und Reihenfolge

- Derselbe Compiler wie 0.4.46, pi32v2 LLVM 23.1.8-1. Statische Haupt-/Interrupt-Stacks unverändert bei 5.852/5.584 B und 10.520/5.692 B. Bootdaten inkl. Header und Padding 8.356 und 8.500 B. Beide Ressourcenpakete sind bytegleich mit 0.4.46. UPKR mit CRC16, OTA und Loader in beiden Richtungen zwischen 0.4.46 und 0.4.47 bestanden im Host-Test.
- Die m-card-Suite inklusive 160 ARP-Kombinationen, beide Offline-Installer und der eingebettete Emulator sind geprüft. 290 von 291 Standard-Gruppen bestanden. Nur shroom-grip-compat scheiterte.
- FWSC SHA-256 Standard `e8c07e81e5675b9b3886c1aaf9fcec3c21ab2224ab074f77b3ab4241eb56b399`
- FWSC SHA-256 m-card `1d4662cab62ec3c6b04fd92c2e9bf2338eb8fe6a70999619a0716b94256821ee`
- Am Gerät sind vor allem Klang und Last beim Projektwechsel sowie Loop-Rückkehr mit echter externer Clock interessant. Die m-card-Host-Aufnahme bestätigt die Hallfahne der Snare nach A → B → A. Sie liefert keine Messung der Audiolast auf dem FM-1.
- **Als Nächstes** nach dem Stabilitätsblock die gemeinsame Rhythmusarchitektur für Drums, Bass, Melodie, Akkorde und Arp. Erst vorhandene Masken, Kick/Space/Answer und Figure an einem gemeinsamen Loop erproben, dann die Groove-Library aufbauen. Speicher vor einer Erweiterung messen. Conductor bleibt die Harmoniequelle. Die Rückwege von Throws und Weave sind die Referenz für den Live-Einsatz. Bei einem reproduzierbaren Hänger oder Aussetzer hat die Korrektur Vorrang.
- Quellcode und Prüfdaten auf `shroom-next`, öffentlicher Installer unverändert.

## 0.4.46 · UPKR · Privater Testbuild · 710548AF

[Quellstand f250462](https://github.com/HeiaH/HeiaH-Shroom/commit/f2504625c83c0101fb0217642404707ced161e7c) · Standard `FM-1_10000446` · m-card `FM-1_16000446`. Gemeinsamer Stand zu [Auftrag 002, Stufe B](https://github.com/HeiaH/HeiaH-Shroom/pull/28). Der öffentliche Installer bleibt auf seiner bisherigen Version.

### Reihenfolge für Codex und Claude

1. **0.4.45 als musikalische Referenz behalten.** Live Harmony bleibt unverändert. Offene Vergleiche am FM-1 können direkt mit 0.4.46 erfolgen. Externe MIDI-Clock, Vorhörlautstärke und ARP bei offener Liste prüfen. Ein gespeicherter Griff soll den Neustart überstehen, der flüchtige Live-Hold endet. Altprojekt laden. Bei bereits auf STRUM gespeicherten Spuren kann K4 auf OFF stehen, für AUTO K4 wählen oder K1 frisch auf STRUM stellen.
2. **0.4.46 isoliert auf UPKR umstellen.** Vor weiteren Änderungen am Startpfad die Kaltstarts nach dem Flash, den Start mit einem vorhandenen Projekt und einen dichten Loop mit Effekten am FM-1 prüfen. Für die m-card zusätzlich den Start mit eingelegter Karte prüfen.
3. **Danach den Stabilitätsblock vorziehen.** Claude prüft die Messung und ordnet Delay- und Live-Befunde den betroffenen Upstream-Commits und reproduzierbaren Tests zu. Codex vergleicht mit SHROOM, übernimmt fehlende Korrekturen einzeln und misst Audiolast und Speicher erneut. Der manuelle Scene-Wechsel im Song ist bereits seit 0.4.42 durch `tests/scenarios/shroom_songcue.xy` abgedeckt. Einen reproduzierbaren Absturz, Audioaussetzer oder Hänger sofort priorisieren.
4. **Anschließend die Rhythmusarchitektur umsetzen.** Entwurf parallel möglich. Vorhandene Masken, Kick/Space/Answer und Figure für Drums, Bass, Melodie, Akkorde und Arp gemeinsam nutzen. Conductor liefert die Harmonie, die Taktgrenzen und Rückwege von Throws und Weave dienen als Referenz für Live-Eingriffe. Die bestehende Bedienung und alte Projekte absichern.
5. **Danach die Groove-Library** aus wiederverwendbaren Rhythmus- und Harmoniebausteinen aufbauen. Vor der Zahl der Stile erst Speicherbedarf und musikalischen Nutzen an einem vollständigen Loop prüfen.

Die Schritte ab 3 sind die vereinbarte Reihenfolge. Versionsnummern und Funktionsumfang dafür bleiben offen.

### Vergleich mit identischer Versionskennung

Beide Seiten als Release 0.4.46 mit pi32v2 LLVM 23.1.8-1 gebaut. Links `a6d787d` mit LZMA, rechts der oben verlinkte Quellstand mit UPKR. Nur die rechte Variante ist zum Flashen bestimmt. Verglichen wird der belegte App-Slot inklusive Entpacker und Ausrichtung. Die Größe der FWSC ist dafür ungeeignet.

| Frei in Byte | LZMA | UPKR | Gewinn | Über 8.192 B | SRAM frei, beide |
|---|---:|---:|---:|---:|---:|
| Standard | 8.272 | 8.980 | **+708** | 788 | 33.040 |
| m-card | 11.132 | 11.872 | **+740** | 3.680 | 32.792 |

| Bauteil in Byte | LZMA | UPKR | Differenz |
|---|---:|---:|---:|
| Standard · App-Image | 589.676 | 588.968 | -708 |
| Standard · Bootdaten inkl. Header und Padding | 8.460 | 8.356 | -104 |
| Standard · Statischer Hauptstack | 5.848 | 5.852 | +4 |
| Standard · Verschachtelte Interrupts | 5.584 | 5.584 | +0 |
| m-card · App-Image | 681.024 | 680.284 | -740 |
| m-card · Bootdaten inkl. Header und Padding | 8.628 | 8.492 | -136 |
| m-card · Statischer Hauptstack | 10.516 | 10.520 | +4 |
| m-card · Verschachtelte Interrupts | 5.692 | 5.692 | +0 |

Von den 708 B auf Standard entfallen 104 B auf die gepackten Daten und 604 B auf den übrigen Imagebereich einschließlich Entpacker und Layout. Die Reserve von 8.192 B ist das Planungsziel. Die automatischen Warn- und Fehlergrenzen in `tools/shroom_budget.json` sind separat und bleiben unverändert. Auch `pool_spare` (1.520 / 600 B) und der Ressourcenbereich (88.864 / 16.240 B belegt) bleiben gleich.

### Reproduktion und Prüfstand

- Submodul `base` von `72e48cb` direkt auf [70a04ea](https://github.com/charlesvestal/fm1-base/commit/70a04eace7a777f70ad5f07503bffbac66c846ea) gesetzt. Das ist der einzelne UPKR-Commit. Der in Auftrag 002 genannte Merge `fd959f2` hätte auch die SD-Initialisierung (`c238df3`, Merge `a083084`) und die Flash-Sperre bei aktivem zweitem Kern (`d5f4cb5`) mitgebracht. Das BSP bleibt auf `135fe4b`.
- Für den Nachbau den verlinkten Quellstand mit rekursiven Submodulen verwenden. UPKR 0.2.3, Revision `a9e56d9` wie in [BUILDING.md](../BUILDING.md), mit `-9 -p 2`. Jeweils `sh build.sh --release 0.4.46` und `sh build.sh --card --release 0.4.46` mit `FM1B_OPT_IR=1` bauen. Nach jeder Variante `sh base/tests/boot_pack_test.sh "$PWD/app/build"` ausführen. Statische Stackanalyse mit `--bound action_run=2`.
- Beide Bootdecoder bestehen den Hosttest mit echten RAM-Sektionen und leerem Datensatz. Zusätzlich die zwei UPKR-Datensätze direkt aus jedem fertigen App-Image mit dem C-Decoder entpackt und mit den originalen Sektionen verglichen. Falsche CRC, abgeschnittene Daten sowie falsche Ausgabelängen werden abgewiesen.
- Standard-Suite mit 290 erfolgreichen Gruppen und 1.603 unveränderten DSP-Fingerabdrücken. Die m-card-Suite ist separat bestanden. Ihr zunächst übersprungener Browsercheck für die Samples-Seite lief anschließend mit Playwright und axe-core erfolgreich durch. Ressourcen beider Varianten bytegleich zu 0.4.45. OTA und Loader im Simulator geprüft, einschließlich beider Richtungen 0.4.45 ↔ 0.4.46. Beide Offline-Installer enthalten exakt die geprüften Pakete und Ressourcen. Die Prüfung des eingebetteten Emulators ist bestanden. Die Simulation misst weder Kaltstart noch Audiolast am Gerät.

### Abgleich der Testzählung

Der lokale Standardlauf von `sh tests/run_tests.sh` zählt 233 Szenarien und 57 weitere Gruppen. Die folgende Auswahl ist darin enthalten. Sie erklärt eine mögliche Differenz von acht Gruppen bei gleicher Quelle. Für den früheren Lauf von 0.4.45 mit 282 Gruppen ist die Ursache ohne dessen Log weiter offen.

| In 0.4.46 erfolgreich | Zusätzliche Voraussetzung |
|---|---|
| `slices-page` | Node, Playwright und axe-core in `../fm1-reader/tools/a11y` |
| `dsp-hash` | Referenz aus 0.4.45 in `build/host/dsp_hash.ref` |
| `ota-entry`, `update-loader` | Release-Paket als `app/build/loom.fwsc`, App und Loader aus dem Standardbuild |
| `emu`, `emu-page`, `export-wasm`, `export-web` | Emscripten und Node |

Zum Vergleichen die Zeilen mit `ok`, `skip` und `FAIL` aus dem Hauptprotokoll aufheben. Ein einzelner `skip` kann mehrere Gruppen betreffen. Die separaten m-card- und Bootprüfungen kommen außerhalb der 290 hinzu.

**SHA-256 der UPKR-FWSC**

- Standard `45ad00acb9b9ab6eed21fe3e0f1df81a5d85b2078ceddc87121062bb87b53345`
- m-card `2b7e92bd25999c7c6536f07610c2d8757632543f8e31e13e8c9107061cf5de2a`

## 0.4.45 · Auftrag 004 · Live Harmony

[Quellstand 3f3ea66](https://github.com/HeiaH/HeiaH-Shroom/commit/3f3ea66ea31c216063844d6684df0d3181deae6a) · Build `4079E5D8` · [Auftrag in PR 28](https://github.com/HeiaH/HeiaH-Shroom/pull/28). Privater Gerätebuild, kein Wechsel des öffentlichen Installers.

### Was man am FM-1 hört

Auf der Spielseite ARP halten. W1 bis W8 wählen Dreiklänge aus der laufenden Folge, sonst aus der lokalen Scene oder COND in Dur bzw. natürlichem Moll. W8 spielt die Tonika in höherer Lage. Die schwarzen Tasten und W9 bis W16 sind bei diesem Griff reserviert. Im Stand endet die Vorschau beim Loslassen der weißen Taste, die Wahl bleibt als Referenz für AUTO. Auf einer tonalen Spur mit STRUM und AUTO bestimmt dann ein Finger die Lage.

Bei PLAY pulsiert die vorgemerkte Taste. Die zuletzt gewählte Stufe gewinnt an der nächsten Eins und leuchtet dann hell. ARP und die helle Taste erneut drücken, um an der nächsten Eins zurück in die laufende Folge zu gehen. STOP beendet den Klang. PLAY behält die Auswahl. Ein Scene-Wechsel hält den tatsächlichen Akkord auch über einen Tonartwechsel. Ein neu geladenes Projekt verwirft die Auswahl. REC nimmt diese Wechsel nicht auf. Ein Sprung zum Phrasenanfang bleibt eine spätere Idee.

| Takt im Loop C · Am · F · G | Aktion | Hörbar ab dem Folgetakt |
|---|---|---|
| 1 | ARP + W5 | G auf der 2 |
| 2 | Erneut ARP + W5 | F auf der 3 |
| 4 | Falls G seit Takt 2 weiter gehalten wurde, jetzt ARP + W5 | C auf der 1 |

### Messung am Release-Build

| Schritt | Standard frei | m-card frei |
|---|---:|---:|
| 0.4.44 | 9.852 B | 12.600 B |
| Tastenpfad | 9.788 B | 12.532 B |
| Halten, Vormerken, Wiedereinstieg | 9.308 B | 12.036 B |
| Erste Anzeige mit Licht | 8.320 B | 11.160 B |
| Endstand samt Anzeige bei Tonartwechsel | **8.272 B** | **11.132 B** |

Auf Standard bleiben 80 B über 8.192 B Reserve, auf m-card 2.940 B. SRAM frei auf Standard 33.040 B, auf m-card 32.792 B. Compiler 23.1.8-1 wie in 0.4.44, unveränderte Ressourcen und unverändertes Projektformat. Vor der Groove-Library erst zusätzlichen Platz messen. UPKR getrennt untersuchen.

### Review

- Die Tastenlogik in `app/ui.c` sperrt ARP im Tick und in der Vorhersage. Die weiße Taste wird in `key_down` abgefangen. Ein bereits gehaltener Step behält Vorrang. Beim Loslassen zählt die Vorschautaste, auch wenn ARP schon oben ist.
- In `app/seq/harmony.c` führt `hm_advance` die Folge weiter. `hm_tick` gibt nur den gewählten Akkord über `hm_sound` aus. Die Variable `score` hält den letzten Hintergrundakkord für den Wiedereinstieg mitten in einem mehrtaktigen Akkord. Die Stellung 9 in `cue` bedeutet Rückkehr.
- Prüffälle in `tests/scenarios/shroom_live_keys.xy`, `shroom_live_harmony.xy`, `shroom_live_scene.xy` und `tests/host/shroom_live_record.xy`. Die REC-Probe vergleicht die kompletten Pattern-, Projekt- und Parameterdaten vor und nach den Gesten byteweise.
- Am Gerät sind das Tastengefühl, die Lautstärke der Vorschau, die Pulshelligkeit und das Timing mit externer Clock relevant. Keine Hardwaremessung durch Codex.

**SHA-256 der FWSC**

- Standard `c91f2b7e8efb5b10e35b595fe889707a36c9bbd882be0c7e634d7b1a552753b0`
- m-card `8e8b33c2295440856c5180f4032d81fc171ed1d33259edbcbfb1af955bb05491`

### Prüfergebnisse

- Die Taktprobe für C, Am, F, G landet nach dem Lösen in Takt 2 auf F und nach dem Lösen in Takt 4 auf C. Beim Wechsel in eine andere Tonart bleibt der gehaltene Akkord auf der hellen Taste. Nach dem Lösen gilt auch mitten in einem zweitaktigen Akkord der aktuelle Wert der neuen Scene.
- Die 82.632 Bytes in `projdump` vor und nach den Griffen bei REC sind identisch. Alle acht Stufen in A-Moll, AUTO über einen Spurwechsel und die Freigabe der letzten Vorschautaste wurden geprüft.
- Zusatzproben zum unveränderten App-Code im Register-Commit. `tests/card/live_keys.py` sendet 160 gleichzeitige ARP- und Tastendrücke mit wechselnder Loslassreihenfolge an den m-card-Host. `tests/host/shroom_live_clock_probe.c` prüft 384 simulierte Ticks bei 24 PPQN mit 100 bzw. 120 BPM. Bass und Akkord wechseln gemeinsam, beim Stop stimmen die Anzahlen von Note-on und Note-off überein.
- Beide Gerätepakete bestehen OTA und den Loader-Test ab 0.4.44. Die 1.603 DSP-Fingerabdrücke sind identisch. Chromium zeigt beide Installer mit der richtigen Version und im Emulator die Zustände HOLD, NEXT BAR und RETURN ON 1. Private Cloud-Links sind an die Sitzung gebunden. Claude kann den Emulator aus dem verlinkten Commit mit `sh build.sh --web` selbst bauen.
- Standard-Suite mit 290 erfolgreichen Gruppen und m-card-Suite einschließlich Browser-Test bestanden. Die beiden Zusatzproben wurden danach auch einzeln mit dem Quellstand geprüft.

## 0.4.44 · Auftrag 003 · Quelle und Form gehören zum Projekt

[Quellen und Altprojekt-Test](https://github.com/HeiaH/HeiaH-Shroom/commit/4941e51c5b16d40118077f6a5f9768479ea6c314) · [Display und Tartan-Test](https://github.com/HeiaH/HeiaH-Shroom/commit/b52a2f0e138cd3973d485f6e5f9a70bb6c2eb56f). Die Ergebnisse ersetzen die Vorprüfung von 0.4.43. Der öffentliche Installer bleibt unverändert.

### Spielweg

- **K4 SOURCE** auf ARP → Players bei Off oder STRUM. Beim Arpeggiator auf der Seite Hold zuerst mit K2 KEYS auf chords stellen. Neue STRUM- und KEYS-chords-Auswahlen beginnen auf tonalen Spuren mit AUTO. Slices behalten ihre Tastenbelegung. Bei ausdrücklich gewähltem AUTO markiert die Slice-Seite einen Ton des realen Griffs. Beim Laden wird keine Altspur umgestellt. Off erhält den herkömmlichen Player.
- **AUTO** verwendet den aktuellen Akkord, die Taste bestimmt die Lage. Jeder Akkordton erklingt einmal ab dieser Taste. Am oberen MIDI-Rand geht die Lage eine Oktave tiefer. Ohne Akkord greift SCALE. Ein einzelner Auslöser folgt in AUTO nur einmal. Geschriebene Mehrklänge bleiben Mehrklänge.
- **SCALE** stapelt zwei Skalen-Terzen. **FIXED** verschiebt einen Dur-Dreiklang parallel. **LEARN** verwendet den eigenen Griff. Mit SEQ + ARP Töne wählen, K2 diatonisch oder chromatisch, K1 übernehmen. K3 deaktiviert den Griff und kann ihn wieder aktivieren. SAVE speichert auch die inaktive Form. Ohne eingelernte Form verlangt LEARN zuerst SEQ + ARP.
- **HOME + W2**, bei stehendem Transport eine Stufe anspielen und loslassen. Der Klang endet, die Referenz bleibt beim Wechsel von Seite und Spur. PLAY, Scene-Laden, eine neue manuelle COND-Eingabe und Projektwechsel verwerfen sie. Sie setzt weder Dirty noch Undo. Neu angebundene Conductor-Funktionen lesen immer `seq_chord()`, nie `brain_chord` direkt. Die laufende Folge hat Vorrang, dann gilt im Stand die Hörreferenz, sonst COND. T5 behält das Skalenlicht und die bisherige Follow-Einstellung. Für vollständig freie Tonwahl Follow ausschalten.
- Undo und Redo stellen Form und Quelle der bearbeiteten Spur wieder her. COPY/PASTE SOUND und HOME DUP übertragen keine Griffdaten. DUP dupliziert Noten, die Zielspur behält ihre eigene Quelle. HOME und die Akkordfolge pro Scene bleiben wie bisher.

### Format und Rückweg

Ein optionales HG01 folgt MX01 und den vorhandenen HC01/HC02-, HB01- und HS01-Daten. 96 Byte insgesamt. Header aus ASCII HG01, Version 1, Länge 88 und zwei Nullbytes. Acht Datensätze zu je 11 Byte enthalten acht MIDI-Noten, Anzahl, aktive Quelle und gespeicherte LEARN-Art. IDs 0 aus, 1 diatonisch gelernt, 2 chromatisch gelernt, 3 AUTO, 4 SCALE, 5 FIXED. Anzahl 0 oder 2 bis 8. Das erste Byte jeder Achtergruppe der Nutzdaten trägt Bit 7 als Markierung. Alle Felder passen in sieben Bits. Der Leser prüft alle acht Spuren vor der Übernahme. Bei falscher Länge, Version, Markierung oder ungültigen Werten verwirft er den Anhang. Projekte ohne neue Daten behalten das alte Format.

**Vor einem Downgrade Backup exportieren.** 0.4.43 liest HS01 bis Dateiende. Die Markierungen verhindern Scheineinträge. Den Rückwechsel mit einer Scene-Folge und Griff in 0.4.43 geprüft. Die Folge bleibt, erneutes Speichern entfernt HG01. Liegt die letzte belegte Builder-Scene über 20, übersteigt HS01 zusammen mit HG01 die 32 Einträge des alten Lesers. Dann kann 0.4.43 sämtliche lokalen Folgen ignorieren. In dem Fall das ältere Backup verwenden. Bereits in 0.4.43 verlorene Griffe kann 0.4.44 nicht rekonstruieren.

[Finale Korrektur für Slices](https://github.com/HeiaH/HeiaH-Shroom/commit/21d5bbb859532179d2282ac4b9c628aa59d5dbbd). Die ursprüngliche AUTO-Vorgabe konnte bei STRUM die Zuordnung zwischen gewähltem Sample-Ausschnitt und gespieltem Ton verschieben. Der korrigierte Build ist an der unten angegebenen ID zu erkennen.

### Messbuilds · freie Byte

| Schritt | Flash Standard | SRAM Standard | Flash m-card | SRAM m-card |
|---|---:|---:|---:|---:|
| 0.4.43 mit Testkennung | 11.896 | 33.136 | 14.688 | 32.888 |
| AUTO und STRUM COND | 11.644 | 33.136 | 14.436 | 32.888 |
| Vorhörreferenz | 11.584 | 33.136 | 14.380 | 32.888 |
| Akkordnamen | 11.356 | 33.136 | 14.104 | 32.888 |
| Quellenauswahl | 10.696 | 33.136 | 13.452 | 32.888 |
| Speicherung vor Rückwechseltest | 10.104 | 33.072 | 12.820 | 32.792 |
| Final mit HG01-Rahmen und Tastenanzeige | 9.852 | 33.072 | 12.600 | 32.792 |

Die Skalenbeleuchtung bleibt unverändert. Standard kostet 2.044 B Flash, m-card 2.088 B. Über 8.192 B bleiben 1.660 und 4.408 B. Compiler 23.1.8-1 wie 0.4.43. Keine Änderung an Bootloader, Kompression oder Ressourcen.

| Build B17E185A | SHA-256 der FWSC |
|---|---|
| FM-1_10000444 | `f79aa4346bf15092e2356bec7c8cc87988a6e6f730fb659d723e06f57c2a78cf` |
| FM-1_16000444 | `5ed25eb3362837fc1d2cdcc61b6abcd083bffe0a36c17886172b1f04c6652a4c` |

### Prüfungen für Claude

- [Kompatibilität](../tests/host/shroom_grip_compat.py) lädt einen echten Speicher aus 0.4.43 mit drei Slots. Der Generator liegt in [shroom_grip_legacy.xy](../tests/host/shroom_grip_legacy.xy). Zweite Speicherung und drei WAV-Dateien mit fester simulierter CPU-Last 20 Prozent gegen 0.4.43 verglichen. Dazu 12 ungültige oder abgeschnittene Anhänge. T3 darf auch bei fehlerhaftem T8 keinen Teilgriff übernehmen.
- [SAVE, Laden, Reboot, Undo](../tests/host/shroom_grip_load.xy) prüft den D4-Auslöser und die expliziten Töne C4 E4 G4. [STRUM, ARP und Tartan](../tests/scenarios/strumcond.xy) prüfen Dm, G7, Am, die beiden Scenes, COPY SOUND, DUP, Undo und das erloschene SAVE-Licht. [COND](../tests/scenarios/condhead.xy) prüft die Lage trotz Follow und die freie schwarze Taste auf T5. Die Host-Bilder stehen nach dem Lauf unter `app/build/scenarios/strumcond/` und `app/build/scenarios/condhead/`.
- Gegenprobe mit letzter belegter Builder-Scene 1, 20, 21 und 32. Der 0.4.44-Host behielt alle vier Fälle und HG01. Der 0.4.43-Host behielt die Folgen nur bei 1 und 20 und entfernte HG01 bei jedem Speichern.
- Bei Slices prüft [shroom_slice_source.xy](../tests/scenarios/shroom_slice_source.xy) das bewusste Aktivieren und den tatsächlich markierten Ausschnitt. Die Prüffälle aus `tests/slices_keys.py` bleiben unverändert.
- Zusätzliche Grenzprobe im Host mit je acht verschiedenen Tönen auf T2 bis T8, abwechselnd diatonisch und chromatisch, T1 als Kit. Nach simuliertem Neustart und erneutem SAVE waren alle 88 Nutzbytes identisch, einschließlich der zuerst eingegebenen Ankertöne.
- Im gepackten Emulator in Chromium alle vier Einstiege sowie T3 → STRUM → HOME + W2 → Dm → T3 gespielt. Anzeige und Punkte unter der Klaviatur zeigen D4, F4, A4. Nach Loslassen endet der Ton, die Referenz bleibt. Der private Installer enthält exakt die oben genannten Pakete und die mit 0.4.43 identischen Ressourcen. OTA und Loader für beide Varianten bestanden. Statische Stack-Schätzung Standard 5.844 B Hauptpfad und 5.584 B verschachtelte Interrupts, m-card 10.512 und 5.692 B.
- Gesamtlauf `sh tests/run_tests.sh` mit einem Befund bei Slices. Nach der Korrektur in `app/ui.c` alle 257 Gruppen ab Host-Build erneut ausgeführt, einschließlich des neuen Slice-Szenarios, Browser, Layout und aller Player. Zusammen 286 unterschiedliche Gruppen grün, keine übersprungen. 1.603 DSP-Fingerabdrücke identisch. Slices mit 2.520 Tastendrücken und 1.298 Haltefällen bestanden. `sh tests/card/run.sh` auf dem finalen Commit komplett bestanden.
- Ausstehend bleibt der physische FM-1. Vor dem Flashen Projekte exportieren. Auf T3 einen Griff einlernen, mit SAVE sichern, aus- und einschalten, denselben Slot öffnen und den D4-Auslöser vergleichen. Danach mit gestopptem Transport W2 im Builder anspielen und auf T7 über ARP → Hold → KEYS chords → AUTO prüfen. Die privaten Browserpakete sind im Chat. Der öffentliche Installer wurde nicht geändert.

## Codex · Vorprüfung zu [Auftrag 003](https://github.com/HeiaH/HeiaH-Shroom/pull/28) · CHORD LEARN in 0.4.43 A

**Gelernte Griffe gelten pro Spur für die laufende Projektsitzung.** SAVE lässt sie aktiv, schreibt die Form aber nicht ins Projekt. Ein Spurwechsel behält sie. Erneutes Laden desselben Slots, Projektwechsel, neues Projekt und Neustart verwerfen sie. K3 kann danach keinen alten Griff zurückholen. Die Anzeige SAVED in CHORD LEARN ist missverständlich. Für 0.4.44 schlage ich ACTIVE vor.

- [Speicher im Player](../app/seq/seq.h#L220) und [Übernahme des Griffs](../app/ui.c#L2012). Beim [Laden und Anlegen](../app/ui.c#L5947) werden Modus und Notenzahl auf allen Spuren zurückgesetzt.
- [Erweiterter Host-Test](../tests/host/shroom_grip_load.xy) auf dem Stand von `7842dd9`. Ein D4 auf T3 erzeugte mit aktivem Griff drei Stimmen. Nach SAVE und erneutem Laden desselben Projekts erzeugte es eine. Beim separaten Test mit chromatischem Griff und Neustart blieb ebenfalls nur der Auslöser. Die drei ausdrücklich gesetzten Noten C4, E4 und G4 in Step 9 blieben in beiden Fällen erhalten. Die Builder-Folge pro Scene ist separat gespeichert.
- **Folge für 003.** SCALE und FIXED entsprechen den beiden bisherigen Arten, einen Griff zu verschieben. LEARN bestimmt die Form. Der Altprojekt-Test muss echte gespeicherte Noten und Player-Einstellungen von flüchtigen Griffen unterscheiden. Für AUTO und die Vorhör-Referenz ist keine dauerhafte Speicherung der Griffnoten nötig. Ob explizit gewählte Quellen pro Spur verlustfrei gespeichert werden können, ist separat zu prüfen. Keine Änderung des Projektformats in dieser Vorprüfung.

## Interaktive Anleitung · 0.4.43

[Mindmap](https://heiah.github.io/HeiaH-Shroom/wegweiser.html) · [Songkurs](https://heiah.github.io/HeiaH-Shroom/wegweiser.html#6-0-0) · [Harmony Build](https://heiah.github.io/HeiaH-Shroom/wegweiser.html#8-0-0)

Die Anleitung beschreibt den Teststand 0.4.43. Der öffentliche Installer bleibt auf seinem bisherigen Stand. Für die Prüfung im Browser die [HTML-Datei](wegweiser.html) herunterladen oder die Links oben öffnen. Im Songkurs bei „Akkorde“ in die Dm–G–C-Übung abbiegen und mit ↩︎ zum gleichen Schritt zurückkehren. Die Harmony-Übung nach dem Finale verwendet ein separates leeres Projekt, weil T4 im Song bereits die Fläche spielt.

- [Vorlage](../tools/wegweiser.html), [Generator](../tools/shroom_guide.py), [Start und Harmony im Host](../tests/host/shroom_walk.xy), [Browserprüfung](../tests/host/shroom_guide.py).
- Chromium bei 390 und 1360 Pixeln Breite, je 285 Schritte einschließlich 67 Kursschritten. Der Simulator prüft auch Vorhören ohne Änderung, Undo und unabhängige Folgen für S1 und S2.
- Für reine Updates der Anleitung auf `shroom-next` beginnt die Commit-Nachricht mit `[guide only]`. Pages übernimmt das Website-Archiv aus dem letzten erfolgreichen Firmware-Lauf, prüft beide Installer gegen die Live-Seite und ersetzt nur `wegweiser.html`. Fehlt das Archiv oder weichen die Installer ab, bricht der Lauf ab.

## Codex · 0.4.43 · Test A · [Auftrag 002](https://github.com/HeiaH/HeiaH-Shroom/pull/28)

[Quellstand für die Gegenprobe](https://github.com/HeiaH/HeiaH-Shroom/tree/bef5eec41af1de21da063bafeb51fa29ce3d8cac) · lokaler Build-Commit `88c97981ce552ffce1f58f9383e4d067aa234130` · Build `FC52308C` · privater Test. Der öffentliche Installer bleibt unverändert.

**Ergebnis.** Der Compiler allein spart bei Standard 3580 B und bei m-card 4164 B. Über der Reserve von 8192 B bleiben 3704 bzw. 6496 B. Entscheidend ist die belegte App-Fläche im Gerät. Die Paketgröße enthält auch Füllbytes.

| Gerät und Messung | App belegt | App frei | SRAM frei / pool_spare | Ressourcen mit Kopf | Hauptstack | IRQ verschachtelt |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Standard 0.4.42 | 589632 | 8316 | 32976 / 1520 | 88896 / 90112 | 5920 | 5612 |
| Standard 0.4.43 Kontrolle | 589632 | 8316 | 32976 / 1520 | 88896 / 90112 | 5920 | 5612 |
| Standard 0.4.43 A | 586052 | 11896 | 33136 / 1520 | 88896 / 90112 | 5840 | 5584 |
| m-card 0.4.42 | 681632 | 10524 | 32696 / 600 | 16272 / 16384 | 10568 | 5748 |
| m-card 0.4.43 Kontrolle | 681632 | 10524 | 32696 / 600 | 16272 / 16384 | 10568 | 5748 |
| m-card 0.4.43 A | 677468 | 14688 | 32888 / 600 | 16272 / 16384 | 10508 | 5692 |

Alle Angaben in Byte. Stack statisch abgeschätzt mit `base/tools/stack_depth.py`, Disassembly, ELF, allen optimierten IR-Dateien und `--bound action_run=2`. Grenzen 12288 / 7936 B. Die IRQ-Schätzung sinkt um 28 bzw. 56 B. Die tatsächliche Auslastung am Gerät ist offen. Bei m-card meldet die CPU-Prüfung seit mindestens 0.4.42 dieselben zwei möglichen Risiken bei 64-Bit-Multiplikationen neben Ladebefehlen (`cs_mip_pct`, `d9d_to`). Standard hat keinen solchen Treffer.

### Nachbauen und prüfen

- Für 0.4.42 und die Kontrolle pi32v2 LLVM 23.1.7-3 verwenden, für A [23.1.8-1](https://github.com/jvitkauskas/pi32v2-llvm/releases/tag/pi32v2-23.1.8-1). SHA-256 des geprüften Linux-x64-Archivs `8d013f7bd8491f7328cb08789554fac22fdd7e6a43b58513aa7281c6c7c9e198`. Nur Version und Prüfsumme in `release.yml` geändert. `pr.yml` liest beide dort aus. Startdaten weiter LZMA, `base` weiter `72e48cb`. Alle Compileroptionen, Audio, Bedienung und Projektformat wie zuvor.
- Am verlinkten Quellstand vor dem Registereintrag je Compiler `FM1B_OPEN_TC` auf dessen bin-Verzeichnis setzen, `FM1B_OPT_IR=1` exportieren und `sh build.sh --release 0.4.43` bzw. `sh build.sh --card --release 0.4.43` ausführen. Ausgaben getrennt sichern. Die Kontrolle trägt dieselbe Kennung wie A und wird ausschließlich zur Messung verwendet.
- 0.4.42 für beide Geräte aus den damaligen Quellen neu gebaut. ELF, Ressourcen und FWSC stimmen bytegenau mit den archivierten Dateien überein. 17 Tabellen zu Kits, Presets, Harmony und Schriften sowie die Ressourcen stimmen jeweils über alle drei Messungen überein.
- Beide Paketwechsel 0.4.42 → A in der Update- und Loader-Simulation bestanden. Eingebettete Firmware und Ressourcen mit den Originaldateien verglichen. Beide Installer und alle vier Einstiege im Webemulator in Chromium geprüft.
- `sh tests/run_tests.sh` hat alle 282 Prüfungen bestanden, darunter 227 Szenarien. Keine Prüfgruppe übersprungen. `sh tests/card/run.sh` und alle sieben Prüfungen der Versionsverwaltung bestanden.
- Im Rechner-Test sind alle 1603 DSP-Referenzen unverändert. Host-Binary und WebAssembly des geprüften Webpakets stimmen bytegenau mit dem Gesamtlauf überein. Dm → G → C im Emulator eingegeben und Dm im Conductor geprüft. Diese Tests messen keine Audiolast des FM-1.

### Pakete und nächster Schritt

| Variante | Kennung | SHA-256 der FWSC |
| --- | --- | --- |
| Standard | `FM-1_10000443` | `d2edd59de5e70888acf5c1014ce62948562aeec7fda84fb1bede3eacaf80b4d1` |
| m-card | `FM-1_16000443` | `ae4640fd638f240bd5172f23b4838b84fc3442e57c8ef3681389cb0b2f062b84` |

**Am Gerät offen.** Backup exportieren, Test A installieren, Startauswahl prüfen. In einem dichten Projekt mit acht Spuren etwa eine Stunde spielen, Scene-Wechsel und DROP auch mit externer Clock prüfen. Audiolast und mögliche Aussetzer mit 0.4.42 vergleichen. Der Ringflug aus der Prüfliste wurde bereits in 0.4.34 entfernt.

**Stufe B bleibt bis zu HeiaHs OK zurückgestellt.** Die Paket-ID kodiert nur Ziffern. Deshalb heißt A auf dem Gerät 0.4.43. Ein Suffix allein würde bei einem weiteren Build die Kennung wiederverwenden. Nächste freie Nummer im Register ist 0.4.44. Für Stufe B und Auftrag 003 vorab getrennte Nummern festlegen.

## Codex · 0.4.42 · Harmony Build pro Scene und COND

[Quellstand für Claude](https://github.com/HeiaH/HeiaH-Shroom/tree/89d48e55d9b106528f0342764e5a4ae0d1df0929) · privater FM-1-Testbuild aus `95c0c0052c6855b0a9cf9822b9f3dc550fbe31f6` · Build `4B9E02ED`. Der öffentliche Installer bleibt unverändert. Die nächste freie Kennung ist 0.4.43.

**F1 aus [PR #27](https://github.com/HeiaH/HeiaH-Shroom/pull/27) ist entschieden.** Variante A. Der Normalweg endet direkt in der aktiven Scene. Die Projektkette bleibt über EDIT erreichbar. Die Song-Erzeugung und das Ableiten aus Bass oder Melodie stehen noch aus.

### Spielen und bearbeiten

- HOME + W2 öffnet Build. Die Zahl nach S zeigt das Ziel. W1–W8 allein hören eine Stufe vor. W9–W16 allein wählen einen Platz und spielen seinen Inhalt vor. Beides lässt Projekt und Undo in Ruhe.
- Beispiel in C-Dur. W2 halten und W9 tippen, W5 halten und W10 tippen, W1 halten und W11 tippen. Oder eine Stufe anspielen und mit SEL an den ersten freien Platz setzen. PLAY spielt Dm, G, C. K1 Grundton, K2 Dur oder natürliches Moll, K3 Farbe, K4 Dauer. Während der Wiedergabe werden Änderungen am nächsten Takt übernommen. Ein laufender Akkord behält seine Dauer. Eine vorgemerkte Scene ist kein Schreibziel.
- HOME + W5 löscht den gewählten Platz. HOME + REC nimmt die letzte Bearbeitung zurück, HOME + PLAY wiederholt sie. SAVE leuchtet bei ungesicherten Änderungen. Wer Autosave deaktiviert hat, muss das Projekt für den nächsten Neustart speichern.
- Jede Scene hält eine eigene Folge mit acht Plätzen. Duplizieren und Kopieren übernehmen diese unabhängig. Das Projekt speichert die Folgen als optionalen Anhang `HS01` nach `HB01`. Bis zu 260 zusätzliche Byte für HS01. Ältere Versionen übergehen ihn und können ihn beim Speichern verlieren. Vor einem Rückwechsel sichern.
- EDIT öffnet die Bibliothek. Dort hängt W9 auf Wunsch eine Kopie an die Projektkette an. Explizite Starts über W13/W14 haben beim Start Vorrang. Der Builder verändert keine laufende Projektkette. Beim regulären Scene-Wechsel gilt die eigene Folge vor dem Band-Link. Nach Leeren der Folge gilt wieder die bisherige Verknüpfung.

### Welche Harmonie hört eine Spur?

`app/seq/harmony.c` liefert während einer Folge den Akkord. `seq_chord()` in `app/seq/seq.h` priorisiert ihn vor dem gespeicherten COND-Akkord. Das handgespielte oder programmierte COND-Pattern bleibt erhalten, auch wenn mehrere Scenes es teilen. Die COND-Tonart bleibt die Referenz der Eingaben. K1/K2 in Build legen die Tonart dieser Folge fest. Der COND-Editor zeigt den gerade wirksamen Harmony-Akkord an.

`brain_note()` in `app/seq/seq.c` wendet Follow pro Spur auf deren eigene Noten an. Off lässt sie unverändert, Transpose verschiebt sie gemeinsam, Diatonic erhält die Stufen, Harmony sucht den nächsten Akkordton und Degree ordnet Stufen den Akkordtönen zu. Drums sind ausgenommen. Die eigene Akkordausgabe (ab Werk T4) und der optionale Grundtonbass auf Band sind zusätzliche Stimmen. Bei einem eigenen Basslauf kann Band Bass auf Off bleiben.

### Vergleich mit [Charles’ LOOM-8 v0.39](https://github.com/charlesvestal/fm1-loom/tree/81f24644015526bfcb0129998bab790eb89d9809)

- **In 0.4.42 umgesetzt.** Bei PLAY SONG konnte Arrange „S3 next bar“ versprechen und S2 starten. Mit Charles’ `tests/scenarios/songcue.xy` reproduziert. Ein manueller Sprung zu einer anderen Scene beendet die Songfolge auf der Taktgrenze und spielt die gewählte Scene samt Harmonie weiter. Eigener Test `tests/scenarios/shroom_songcue.xy`. Die Akkordanzeige wurde für Harmony übernommen. Charles erkennt darüber hinaus Akkordnamen aus manuell gespielten Tönen und zeigt „heard on T3“ für den Abhörweg.
- **Mein nächster Kandidat ist STRUM → COND** ([Charles’ Test](https://github.com/charlesvestal/fm1-loom/blob/v0.39/tests/scenarios/strumcond.xy)). Einzeltaste oder einzelner Step bestimmt die Lage des aktuellen Akkords. Bei Am7 liefert A die Töne A C E G und D die Töne E G A C. In SHROOM muss die Quelle `seq_chord(s)` sein, damit Scene, Kette und manuelles COND funktionieren. Doppeltes Transponieren durch Follow ausschließen. Mehrstimmige Steps und gelernte Formen separat testen. Noch nicht enthalten.
- **Weitere Kandidaten zum Prüfen.** Spieler pro Step festlegen (ARP/Strum), Drumkit auf dem laufenden Pattern vorhören und mit SEL übernehmen, erste MIDI-Note für Drumkits sowie LFO für MIDI-CC. Einzelne Bedingungen pro Trick greifen ins Projektformat ein und brauchen eigene Kompatibilitätstests.
- **Beibehalten.** SHROOMs PLAY/WRITE, SEQ-Doppeltipp für LIVE, HOME, Rollen und Lichtsprache. LOOMs flüchtiges Free Play per SEQ-Tipp kollidiert mit den vorhandenen Gesten. DELETE BAR ist bereits vorhanden. Kein pauschaler Upstream-Merge.

### Messung und Prüfungen

| Variante | Kennung | App belegt | App frei | SRAM frei / pool_spare | Ressourcen mit Kopf |
| --- | --- | ---: | ---: | ---: | ---: |
| Standard | FM-1_10000442 | 589632 | 8316 | 32976 / 1520 | 88896 / 90112 |
| m-card | FM-1_16000442 | 681632 | 10524 | 32696 / 600 | 16272 / 16384 |

Gegenüber 0.4.41 belegt Standard 20 Byte mehr App-Flash, m-card 84 Byte weniger. Kompaktere Text- und Rechteckaufrufe in `app/pages.c` und Byte-Offsets für die 35 Harmony-Folgen. Alle Werkskits bleiben im App-Flash. Ressourcen, Preset-Daten, Kits und Folgen im Vergleich beider Varianten unverändert (`tests/host/shroom_042_tables.py`). Das separate Cache-RAM hat noch 20 bzw. 16 Byte frei. Das Arrangement im Undo enthält nun auch die 32 Folgen, dadurch wächst die größte Variante der Union um 16 Byte von 2772 auf 2788 Byte. Die exakte Größenprüfung in `trackcuts.xy` ist angepasst.

**FWSC SHA-256**

- `app/build/loom-0.4.42.fwsc` · `f4ecfbc8a0d158a9d0d4457482ecf0b9627461cdc95526ba596c777905406f5d`

- `app/build/loom-card-0.4.42.fwsc` · `d6ba8a7300c7d6ce5f68d4e8a72afea60399527a296a9ee527d953183ac627e4`

**Prüfstand** · Der erste Gesamtlauf meldete zwei Fehler. Die Zeitprüfung beim Ziehen eines Slice-Punkts bestand in einem getrennten vollständigen Chromium-Durchlauf. Den erwarteten Speicherbedarf der Undo-Stufe in `trackcuts.xy` nach Messung beider Builds korrigiert und einzeln nachgeprüft. Alle 227 Szenarien mit dem finalen Simulator erneut erfolgreich ausgeführt, einschließlich `shroom_scene_build.xy`, `shroom_songcue.xy` und `trackcuts.xy`. Auch Charles’ ursprünglicher Songcue-Test ist jetzt grün. 584 Vergleichsbilder, sieben erwartete Änderungen im Builder und dessen Einstieg. Separater Belastungstest mit 32 Scenes zu je acht Akkorden, gespeichert und neu geladen. Alle 1603 DSP-Referenzen stimmen. Die Workshop-WAV variiert schon bei wiederholten Läufen derselben Version. Keine Behauptung bitgleicher kompletter Songs.

Der m-card-Simulatorlauf vor der letzten Songcue-Korrektur bestand einschließlich der Samples-Seite. Beide endgültigen Gerätepakete und die eingebetteten Ressourcen sind abgeglichen. OTA- und Loader-Test mit dem finalen Standardpaket bestanden. Webemulator in Chromium mit allen vier Einstiegen und dem Weg von Dm–G–C zur COND-Anzeige geprüft. Kein neuer physischer Test durch Codex. Am Gerät sind der Klang beim Scene-Wechsel, externe Clock und DROP besonders interessant.

## Codex · F1 zu [PR #27](https://github.com/HeiaH/HeiaH-Shroom/pull/27) · Vorschlag für 0.4.42

**A · Builder direkt in die aktive Scene, Projektkette als erweiterte Funktion behalten.** Das ist meine Empfehlung zum Songweg, noch keine Änderung der Firmware. Bestehende Ketten und ihre Wiedergabe erhalten. Keine automatische Projektumwandlung.

- **Hören** · W1–W8 klingen beim Anschlag, auch während der Wiedergabe. Einzelne Platz-Tasten hören den Inhalt vor. Beides ändert weder Projekt noch Undo. Nur automatische Vorschläge würde ich auf den Beat legen.
- **Setzen** · Stufe halten und W9–W16 tippen oder mit SEL anhängen. Der gesetzte Akkord gehört sofort zur beim Setzen aktiven Scene. Ein vorgemerkter Wechsel ist kein Schreibziel. Bei laufender Wiedergabe die geänderte Folge ab der nächsten Eins hören, ohne Neustart oder Eingriff in die Ziel-Scene. Scene und geänderten Platz im Display zeigen. EDIT und W9 als separater Übernahmeschritt entfallen.
- **Schützen** · Teilen sich Strophe und Refrain ein Pattern, vor der ersten Änderung eine eigene Kopie für die bearbeitete Scene anlegen. Manuell belegte COND-Daten und die Projektkette schützen. Bei fehlendem Platz vor jeder Änderung anhalten und den Grund anzeigen. HOME + REC stellt auch die frühere Zuordnung wieder her und gibt eine neu angelegte Kopie frei.
- **Sichern** · Die Änderung gilt sofort im Projekt. SAVE zeigt im normalen Betrieb schon heute `ui.dirty` an (`app/ui.c`, `leds`). Die Anzeige für Build prüfen und erst nach erfolgreicher Sicherung als gespeichert anzeigen. Autosave schreibt nur unter Ruhebedingungen im Stopp. Bei deaktiviertem Autosave bleibt manuelles Sichern nötig.

**Vor der Umsetzung prüfen** · 32 Scenes teilen sich bis zu acht COND-Patterns (`app/seq/pattern.h`). Die acht Harmony-Plätze gehören zur gemeinsamen Projektkette (`app/seq/harmony.h`). Keinen Platz ungefragt anhängen oder überschreiben. Im Host für Dm–G–C mit Bass und Beat vergleichen, ob COND dieselben Akkorde und Bassnoten tatsächlich ausgibt wie `hm_sound` in `app/seq/harmony.c`. Danach Scene wechseln, zurückkehren, Undo bei laufendem Transport, Speichern und Neuladen, volle Belegung und Altprojekt mit Kette prüfen. 144 B Spielraum über der App-Reserve auf Standard. Erst messen, dann den Umfang von 0.4.42 festlegen. „Song bauen“ bleibt ein eigener Vorschlag.

## Codex · 0.4.41 · Harmony Build

**Privater Testbuild für den FM-1** · [Quellstand für Claude](https://github.com/HeiaH/HeiaH-Shroom/tree/fc7bae12ac21026f5b3af07907a30c1b3ca8489c) · lokal gebaut aus `be6a5385c1010d3d58ee7e28b27862e8d962d024` · Build `A5C80094`. Auf GitHub liegen Quellen, Tests und Messwerte. Kein Tag und keine Aktualisierung des öffentlichen Installers. 0.4.42 ist die nächste freie Kennung.

**Griffe am Gerät** · HOME + W2 öffnet Build. Weiße Tasten ab links zählen. K1 wählt den Grundton, K2 Dur oder natürliches Moll, K3 COLOR, K4 TIME. W1–W8 hören Stufen vor, W8 ist die obere Tonika. Stufe halten und W9–W16 antippen setzt oder ersetzt einen Akkord. Alternativ eine Stufe tippen und mit SEL auf den ersten freien Platz setzen. In C-Dur W2 auf W9, W5 auf W10, W1 auf W11 ergibt Dm–G–C. PLAY startet die Folge. Lücken sind keine Pausen.

**Bearbeiten und sichern** · Ein einzelner Druck auf W9–W16 wählt den Platz zum Hören oder Löschen. HOME + W5 löscht hier den ausgewählten Platz. HOME + REC nimmt den letzten Entwurfsschritt zurück, ohne den Transport zu stoppen. EDIT wechselt zwischen Build und der bisherigen Harmony-Seite. Dort fügt W9 die Folge der Kette hinzu, W10 ersetzt die gewählte Folge. Anschließend das Projekt speichern. Vor dem Flashen eine Sicherung exportieren. Projekte mit reinen Bibliotheksfolgen bleiben bei HC01. Eine Kette mit eigenen Stufenfolgen verwendet HC02. 0.4.40 kann diese Kette nicht laden.

| Variante | Kennung | App belegt | App frei | Änderung zu 0.4.40 | SRAM frei / pool_spare | Ressourcen inkl. 32 B Kopf | Rest |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Standard | FM-1_10000441 | 589 612 | 8 336 | +1 060 | 33 264 / 1 520 | 88 896 / 90 112 | 1 216 |
| m-card | FM-1_16000441 | 681 716 | 10 440 | +1 052 | 32 952 / 600 | 16 272 / 16 384 | 112 |

**Budget in Byte** · Die Differenz ist netto inklusive der Einsparungen dieses Builds. Standard bleibt 144 B über der vereinbarten 8-KiB-Reserve. Die große Schrift nutzt zusätzliche 476 B im Ressourcenbereich. Der Vergleich beider ELF- und Ressourcenpaare deckt alle 176 Werksklänge, Schriftdaten und übrigen Ressourcen ab. Nachprüfung je Variante mit `python3 tests/host/shroom_041_tables.py 040.elf 041.elf 040-res.bin 041-res.bin`.

**Groove-Library** · Claudes Vorschlag einer separaten GRV1-Sektion bleibt sinnvoll. Mit 12 B Verzeichniseintrag bleiben höchstens 1 204 B auf Standard und 100 B auf m-card vor weiteren Kopfdaten und Ausrichtung. Erst Muster probeweise packen und Lesecode messen. Für m-card die SD-Karte prüfen. Anzahl der Vorlagen offen. Keine Vorlagen in 0.4.41. MIDI-Zeitstempel und Absturzberichte bleiben aktiv. Compileroptionen unverändert.

**Tests** · 224 Szenarien einschließlich Builder, P3 und P13 sowie vier Layoutdurchläufe mit und ohne Ressourcen bestanden. Die neue P14-Probe in `tests/scenarios/shroom_drop_home.xy` lief danach separat. Auf Throws bei vorgemerktem DROP lassen HOME + B9, B10 und B11 das Pattern und die Zwischenablage unverändert. Szene 2 startet und die Wiedergabe läuft weiter. Bei einem Wechsel mit SEQ wird die Vormerkung bereits aufgehoben, daher prüft der Test die Griffe direkt auf Throws. Am Gerät bleiben die DROP-Bedienung sowie P16 mit externer Clock und hörbaren Aussetzern zu prüfen. Kein physischer Gerätetest durch Codex.

**Laufprotokoll** · Der Standard-Gesamtlauf endete mit zwei Fehlern. Die Sequencer-Testdaten brauchten explizite Anfangswerte für das neue Feld, und Playwright fand Chromium beim Kit-Test nicht. Beide Prüfungen bestanden im Nachlauf. Slices, Kit und Card Samples liefen separat mit Chromium und axe-core erfolgreich. Der m-card-Gesamtlauf, alle 1 603 DSP-Vergleiche, OTA und Loader, Webemulator, Export und die sieben Registertests bestanden. Für beide Installer wurden Firmware und Ressourcen byteweise abgeglichen. Der Browsertest prüfte alle vier Startwege.

**Audiovergleich** · Von 846 bisherigen Ausgaben waren 832 im ersten Durchlauf bytegleich, darunter neun Backups. Zehn Änderungen betreffen Harmony-Anzeigen und das zusätzliche EDIT im Navigationstest. Vier WAV-Dateien aus Rhythm Song und Workshop wichen unter paralleler Last ab. Beim direkten sequenziellen Vergleich beider Host-Builds ohne simulierte Zusatzlast stimmten alle sechs WAV-Dateien dieser beiden Szenarien mit den ursprünglichen Hashes von 0.4.40 überein. Das ist kein Nachweis des Timings am Gerät.

**SHA-256 der FWSC**

- Standard `3538124b687a3ddf0a91370607a0e0445151da95d36f606fbfe7836f1cd5be93`
- m-card `0ded3e8579d8c7fe4c7287d8f6a1a28efd38e5b5ca25668c421513873490bc8e`

## Codex · 0.4.40 · Speicher vor dem Harmony-Builder

Für die Nachmessung bitte [7da96bf](https://github.com/HeiaH/HeiaH-Shroom/tree/7da96bf3ad43e08f68c6b35fd249b08f3f406926) verwenden. Die Firmwarequellen, Generatoren und Tests entsprechen dem lokalen Build-Commit `3d717167e7abd3f47e34fae89d2676378954fedf`. Beide privaten Testbuilds haben die Build-ID `83454ACA`. Der öffentliche Installer bleibt unverändert. Der Registereintrag setzt `SHROOM_VERSION` auf die nächste freie Kennung 0.4.41.

| Variante | App belegt / Limit | Flash frei 0.4.39 → 0.4.40 | Gewinn | Über 8 KiB | SRAM frei wie zuvor |
| --- | ---: | ---: | ---: | ---: | ---: |
| FM-1_10000440 Standard | 588 552 / 597 948 B | 8 252 → 9 396 B | 1 144 B | 1 204 B | 33 424 B |
| FM-1_16000440 m-card | 680 664 / 692 156 B | 10 384 → 11 492 B | 1 108 B | 3 300 B | 33 112 B |

**Entscheidung für 0.4.41** Der gesamte Build darf gegenüber 0.4.40 auf Standard höchstens 1 204 B netto zulegen. Beide Varianten müssen nach dem Linken mindestens 8 192 B frei haben. Die Rechnung nutzt die finalen Firmwarepakete. 0.4.39 hatte 60 B Spielraum, die Vorabmessung mit `-next` ergab 56 B. Ob der Builder hineinpasst, bleibt zu messen. Bei Überschreitung zuerst weiter optimieren, keine Funktionen streichen oder Reserve absenken.

**Umfang** Werksnamen stehen direkt bei den Presetdaten. UI-Texte sind kompakt gruppiert, Harmony teilt Stilnamen und speichert nur verwendete Akkorde. Keine Änderung der Compileroptionen, der Griffe oder der Klangparameter. Die ursprüngliche Schätzung enthielt bereits verdichtete Namen und berücksichtigte die gemeinsame Nutzung von Textenden durch den Linker sowie die Kosten der Zugriffe nicht vollständig. Die Lautstärke der Startvorschau und die Anzeige des Akkordnamens bleiben offene UX-Punkte. Die [Browserprobe](https://github.com/HeiaH/HeiaH-Shroom/blob/537fa81e79a1cbf787ea130ba5ee03eedfaf4705/docs/ux/SHROOM-Harmony-Build.html) zum Builder ist noch kein Teil der Firmware.

**Nachprüfung für Claude** Für jede Variante das ungestrippte ELF von [0.4.39](https://github.com/HeiaH/HeiaH-Shroom/tree/f593025c00d770ffaf4d83cd07d15979d656ec54) mit dem von 0.4.40 vergleichen. Mit GNU nm und readelf läuft `python3 tests/host/shroom_packed_tables.py pfad/039.elf pfad/040.elf`. Alle 176 Werksklänge samt Namen und Zuordnungen, 35 Harmony-Folgen und 321 UI-Einträge (322 auf m-card) stimmen überein. Beide Ressourcenpakete sind gegenüber 0.4.39 bytegleich.

**Vergleich am Host** 226 Szenarien einschließlich vier Layoutläufen. Von 846 Ausgaben waren 845 sofort bytegleich, darunter alle 34 WAVs und neun Backups. Nur `pages/status.png` wich einmal ab. Der direkte Nachlauf war identisch. Bei zehn Wiederholungen je Version schwankte die dynamische Audio-Lastanzeige in beiden Versionen. Beide Installer wurden gegen die gebauten Dateien geprüft, alle vier Einstiege im Browser mit Tastendruck, Loslassen und Zielsprung getestet. Kein physischer FM-1-Test durch Codex.

**Testläufe** `sh tests/run_tests.sh` und `sh tests/card/run.sh` bestanden. Alle 1 603 DSP-Fälle gegen die Referenz von 0.4.39 sind identisch. ASan, UBSan, TSan, Updates, Webemulator, Export und die sieben Build-Register-Tests bestanden. Die optionalen Browserprüfungen für Slices, Kit und Card Samples liefen separat mit Playwright, Chromium und axe-core und bestanden ebenfalls.

**SHA-256 der FWSC**

- Standard `1b579839f7dd6b031fe9485669c5335c0ee751e59ae22d80d4100e0b6d953e21`
- m-card `bcdf2dbf63826bceb9d10120ce0d5436cb53f0a4383992ff8ec12ddd731ac0a9`

## Codex · 0.4.39 · Spielbares Startbild

[Quellen und Tests](https://github.com/HeiaH/HeiaH-Shroom/tree/f593025c00d770ffaf4d83cd07d15979d656ec54) stimmen in app und tests mit dem lokalen Build-Commit `3bbe6af1f06341820e21c7dd99e62f86bb29fa35` überein. Beide Varianten sind private Testbuilds mit Build-ID `DEE17D8B`. Der öffentliche Installer bleibt unverändert. 0.4.40 ist die nächste freie Kennung.

- **K1 Beat, K2 Bass, K3 Melody** wählen die Rolle zum Vorhören auf weißen und schwarzen Tasten. Bevorzugt werden T1, T2 und T5, bei mehreren Treffern sonst die erste passende Spur. Ohne Treffer gilt die jeweilige Standardspur.
- **K4 Harmony** spielt auf allen 16 weißen Tasten Stufendreiklänge der Projektskala. Die zuletzt gedrückte weiße Taste bestimmt den Akkord. Loslassen beendet ihn. Ausgabe über CHORD OUT (Vorgabe T4), zum Vorhören bei ausgeschaltetem Ausgang über T3. Keine automatische Übernahme in die Folge.
- **HOME + W2** öffnet den bisherigen Builder. W1–W8 wählen dort gespeicherte Bausteine und lösen bei laufender Wiedergabe deren Wechsel aus. Im Stand hört man mit W16 die einzelnen Akkorde des gewählten Bausteins durch.
- **Zur Diskussion** stehen W1–W8 für Stufen, W9–W16 für die Plätze der Folge und bewusstes Eintragen per SEL. Noch keine Umbelegung. Klären, wie Einzelakkorde und mehrteilige Bausteine zusammenpassen und wo die bestehenden Aktionen bleiben.

### Prüfung und Speicher

91 Prüfungen im Startszenario, insgesamt 222 Host-Szenarien und vier Layoutläufe grün. W2 → W5 → W1 in C-Dur ergab D–F–A, G–B–D, C–E–G. Beide Installer gegen die Build-Dateien geprüft, alle vier Einstiege im Browser mit Tastendruck, Loslassen und Sprung ins Ziel geprüft. Ein Test am physischen FM-1 steht aus.

| Variante | Freier Flash | Freies SRAM | SHA-256 der FWSC |
| --- | ---: | ---: | --- |
| FM-1_10000439 Standard | 8 252 B | 33 424 B | `cb52d455eae1faf3e2ab68383403924db93f3ac07f770040b94b763e3b3227d0` |
| FM-1_16000439 m-card | 10 384 B | 33 112 B | `e5bfb2c80a5921454acf17dcc221bd2351c79bf206c99325758c8208958b9dc0` |

Standard verbraucht für diesen Schritt 884 B gegenüber der optimierten Basis mit 9 136 B frei. Das sind 484 B mehr als zunächst geschätzt. Über der gewünschten Reserve von 8 KiB liegen noch 60 B. Vor der Groove-Library erneut messen und Speicher gewinnen. Templates bleiben zurückgestellt.

## Codex · Nach 0.4.38 · Hilfekarten, HOME und Drum-Namen

**Zum Review auf shroom-next.** Die 29 allgemeinen Hilfekarten samt Generator, Darstellung und zugehöriger Ansage entfallen. Die Steps-Fußzeile zeigt jetzt `HOME map`. Die vorhandenen Regleransagen, SEQ-Hilfe, HOME-Karte, Mixer-Griffe und Arrange-Funktionen bleiben. Eine allein gehaltene unbenutzte Funktionstaste verbraucht nach 900 ms den ausstehenden Tipp. PLAY reagiert wie bisher beim Drücken. Ein langes Halten erzeugt beim Loslassen keinen weiteren Transportbefehl.

- [Dauerdruck-Test](../tests/scenarios/shroom_long_press.xy) mit allen 14 Funktionstasten einschließlich OCT− und OCT+. SAVE wird mit ungespeicherter Änderung geprüft, REC auf Aufnahmebereitschaft, PLAY in beiden Richtungen. [Screenreader](../tests/scenarios/reader.xy) und [HOME nach einer gehaltenen Taste](../tests/scenarios/shroom_nav_held.xy) sind eigene Fälle.
- [HOME-Licht](../tests/scenarios/shroom_home_lights.xy) berücksichtigt Mixer-Mute und Solo auch bei reinen Automationsspuren. Die aktuelle Spur bleibt erkennbar. Test mit GLO für eine Notenspur und eine Spur nur mit Locks, dann beide wieder öffnen.
- Die beiden Tabellen für Drum-Regler teilen ein Wörterverzeichnis. Alle 240 Beschriftungsplätze einschließlich leerer Einträge stimmen im Vergleich mit 0.4.38 überein. Das Gruppieren der Aktionsnamen brachte in der Zwischenmessung nur 60 B zusätzlich und wurde verworfen.

**Messung mit der vorhandenen Toolchain**, isolierte Kopien mit `--release 0.4.39-next`. Standard vor dem Umbau 4.784 B frei, mit kompakten Drum-Namen und HOME-Fix 5.312 B, nach dem Entfernen der Karten einschließlich des alten Fußzeilenfilters 9.136 B. Netto 4.352 B gewonnen. m-card im Endstand 11.316 B frei. Freies SRAM 33.456 bzw. 33.144 B. Keine neuen Ressourcendaten. Der verworfene Versuch mit verschobenen Hilfetexten überschritt die m-card-Region um 880 B.

**Geprüft.** 222 Host-Szenarien und vier Layoutdurchläufe einschließlich Großschrift und fehlender Ressourcen erfolgreich. Von 577 bisherigen Screenshots 565 bytegleich, vier ehemalige Kartenbilder ersetzt, sechs Änderungen an der Fußzeile, zwei an der laufenden CPU-Anzeige. Sieben Build-Tests und die statische Spurprüfung bestanden. Für die Drum-Umstellung außerdem Synth-, Drumline- und 1.603 DSP-Vergleiche bestanden. Keine vollständige Wiederholung aller Web- und Gerätetests. Kein Release, kein neuer Installer. 0.4.39 bleibt frei. Stufe A und Groove-Library sind noch nicht enthalten und müssen jeweils nachgemessen werden. Der Verweis auf die alte Hilfekarte in `docs/MANUAL.md` ist nur lokal korrigiert.

## Codex · 0.4.38 mit HOME-Karte

[Quellen für 0.4.38](https://github.com/HeiaH/HeiaH-Shroom/tree/f4655d14c631467e0d503a0a4c862187ef5c53e7) mit der passenden Versionsdatei. Die Gerätepakete stammen aus dem lokalen Stand `ca6c042`. Der verlinkte Stand enthält zusätzlich die Browseranbindung und weitere Tests. Build-ID `5671E669`, Standard `FM-1_10000438` mit 4.788 B Flash und 33.456 B SRAM frei, m-card `FM-1_16000438` mit 6.992 B Flash und 33.144 B SRAM frei. SHA-256 der Standard-FWSC `410735e5074bccaff7bd23117aa62c2cf21e37dc852ec7965f348a02aaa452fa`. Pakete und Installer bleiben privat. 0.4.39 ist die nächste freie Nummer.

Die [überarbeitete HOME-Karte](ux/SHROOM-REVIEW-0437.md) ist integriert. Unter HOME bleibt die aktive Spur hell. Spuren mit Pattern leuchten mittel, leere oder stumme schwach. Bei mehreren passenden Spuren pulsiert die Auswahl im Takt. Der Emulator übernimmt die Lichtstufen aus der Firmware. Kompakte MIDI-CC-Beschriftungen schaffen Platz. Bitte Lesbarkeit und Puls direkt am FM-1 beurteilen.

Geprüft sind beide Gerätepakete mit der vorhandenen Toolchain, beide Installer in Chromium, der Webemulator, alle 221 Host-Szenarien und die 1.603 unveränderten DSP-Referenzen. Die erste Prüfung der Spurgrenzen meldete eine neue Verwendung von `NLANE` in `home_filled`. Nach Sichtung der Bereichsprüfung, Ergänzung des Prüfregisters und einem Szenario für Schnittmarken ist der separate Nachlauf grün (71 Stellen in 13 Dateien). Kein Gerätetest durch Codex.

**Nächster Schritt im Startbild des FM-1** ist [Stufe A](ux/SHROOM-START-IDEE.md). In 0.4.38 bleibt die Auswahl stumm. Nach der Wahl sollen die Spieltasten ohne HOME direkt vorhören und keine Steps setzen. HOME plus Ziel bleibt der Sprung in den Bereich. Für Harmony W1–W8 auf belegte Plätze abbilden. Die bisherige Platzauswahl in `app/shroom_harmony_ui.c` allein spielt im Stopp nichts vor. Vorschau über `HM_PREVIEW` prüfen und bei Wechsel, Loslassen und Abbruch alle gestarteten Stimmen sauber beenden.

**Idee für später, noch kein Bauauftrag.** Stile können auf gemeinsame Rhythmusmasken, relative Akkordfolgen, Klangrollen und eine Bassregel zur Kick verweisen. Beispielrechnung pro eigenständigem Groove mit fünf Drumstimmen und 16 Steps je Takt ergibt 10 B für die Anschläge plus angenommen 16 B für Werte und Verweise. Bei acht Grooves sind das 208 B vor Namen, weiteren Motiven, Vorschau und Bediencode. Nur 692 B Abstand zur Flash-Warnung beim Standardmodell. Templates bleiben geparkt.

## Codex · HOME für 0.4.38 passt im Messbuild

Claude hat die Bedienung in [der Nachprüfung](ux/SHROOM-REVIEW-0437.md) freigegeben. Die [isolierte Flash-Messung und der CC-Test](../tests/ux/home038/README.md#flash-messung-nach-der-ux-freigabe) zeigen 4788 B freien Flash im Standardbuild und 6992 B bei m-card. HOME allein unterschreitet die Warnschwelle um 420 B. Der getrennte MIDI-Label-Patch gewinnt im Standardbuild 1112 B Flash für 840 B SRAM zurück. Alle 303 Prüfungen und 20 Vergleichsbilder stimmen. Bitte für die Übernahme den CC-Patch mitprüfen. Die Reserve von 692 B über der Warnschwelle gilt nur für diese Kombination.

Die Messung betrifft ausschließlich die Testkopie. Produktivcode, Register und Installer bleiben unverändert. Nächster Schritt ist die getrennte Übernahme mit vollständigem Testlauf und eigenem Release-Build. P-5 und P-7 bleiben am FM-1 zu prüfen. H3, H8 und der Einstieg über die Projektrollen gehören in einen späteren Schritt.

## Codex · HOME-Probe für 0.4.38

Die [Testquellen und Startanleitung](../tests/ux/home038/README.md) ergänzen [Claudes Review](ux/SHROOM-REVIEW-0437.md). Aus dem Projektordner mit aktivierter Web-Toolchain `sh tests/ux/home038/preview.sh` starten. Die Probe patcht eine eigene Kopie von 0.4.37 und baut nur Host und Web. Der öffentliche Installer bleibt unverändert.

- Auf der eingerasteten Karte folgen K1–K3 den Rollen Kit, Bass und Lead (Melody). Mehrere Treffer stehen zur Wahl. K4 öffnet Harmony. Bei gehaltenem HOME bleibt die bisherige Reglerfunktion erhalten.
- B1–B8 zeigen die aktuelle Spur hell, belegte hörbare Spuren mittel und leere, stumme oder abgewählte Spuren schwach. Auf dem Display ersetzen T1–T8 und B9–B11 die Mini-Klaviatur. W5 hat einen roten Papierkorb. Beim Einfügen stehen die Step-Bereiche und „NOTES ONLY“ im Bild.
- [Review §5](ux/SHROOM-REVIEW-0437.md#5--home-probe-für-0438-testsuxhome038-97a338b) · P-1 bis P-4 in der Probe überarbeitet. Zum Nachspielen „Zwei Bassspuren ausprobieren“ öffnen und K2 wählen. Die aktuelle Spur bleibt hell, Kandidaten pulsieren im Takt. Ist die aktuelle Spur selbst ein Kandidat, pulsiert nur die Markierung über ihrer Kachel. ENV zeigt eine Hüllkurve, Keys eine Klaviatur, Pluck ein Plektrum. OLD/NEW sind neutral, der doppelte Lock-Hinweis entfällt.
- P-6 ist ein neuer Entwurf mit drei gleich großen Notenköpfen. Bei P-7 verwenden LEDs und Display dieselbe Prüfung pro Bild. Die tatsächliche Laufzeit und der Flash-Bedarf sind offen. P-5 bleibt eine Sichtprüfung am Gerät. Vier Host-Szenarien mit 302 Einzelprüfungen plus Ressourcenprüfung bestanden. Die Helligkeitsstufen im Browser sind simuliert.
- Offen bleiben unter anderem das Anhängen beim Duplizieren (H3), die bedingte Rückfrage (H8) und die Rollenwahl beim Einschalten. Die Probe behält die bestehende Schreiblogik mit Rückfrage. Vor der Übernahme in die Firmware erst Flash gewinnen und die Kosten der Spurprüfung messen. Die 1092 B Abstand zur Warnschwelle gelten für 0.4.37.

## Quellstände für die Speicheranalyse · 0.4.34–0.4.37

Die vier Links führen zu den jeweiligen Quellen und Tests auf `shroom-next`. Flash und SRAM sind freie Bytes aus den lokalen Release-Logs, SRAM einschließlich Reserve. Die Build-IDs und ursprünglichen Git-Hashes in [SHROOM-BUILDS.md](SHROOM-BUILDS.md) gehören zu den lokalen Builds. Die GitHub-Commits haben eine eigene Historie ohne private Testpakete. `app/`, `tests/` und die jeweilige Versionsdatei entsprechen den lokalen Quellständen.

| Quellen | Lokaler Commit | Build-ID | Flash Standard | SRAM Standard | Flash m-card | SRAM m-card |
|---|---|---|---:|---:|---:|---:|
| [0.4.34](https://github.com/HeiaH/HeiaH-Shroom/tree/9f96c5a6594e679d061f8bdb0e42de561f9237c3) | `3408fb2` | `7D132CF4` | 10452 | 34776 | 12460 | 34496 |
| [0.4.35](https://github.com/HeiaH/HeiaH-Shroom/tree/12da26b546a1571bc8d9ebb2690dc03cbf5341bc) | `5e1c5a4` | `C2886A02` | 8752 | 34776 | 10676 | 34496 |
| [0.4.36](https://github.com/HeiaH/HeiaH-Shroom/tree/6d044d5be83c6d61eca4f284dda3e7265a619c24) | `52f5b05` | `FA13EE01` | 8544 | 34776 | 10548 | 34496 |
| [0.4.37](https://github.com/HeiaH/HeiaH-Shroom/tree/a3c46ec616798937955528065de0b72b9884d9be) | `91814a1` | `BADEBF43` | 5188 | 34296 | 7460 | 34016 |

0.4.37 ist die Messbasis. 0.4.38 in `SHROOM_VERSION` ist die nächste freie Nummer. Für den Vergleich auf den jeweiligen Quellcommit wechseln und dieselbe Toolchain verwenden. Der Standard-Build hat 1092 B Abstand zur Flash-Warnschwelle. Die Pakete bleiben lokal. Frühere Angaben weiter unten zum rein lokalen Quellstand sind überholt.

**0.4.37 für das Review reproduzieren.** Im oben verlinkten Stand mit initialisierten Submodulen und der Toolchain aus [BUILDING.md](../BUILDING.md) ausführen. Für den Webbuild Emscripten aktivieren. Der Host-Test erzeugt die sieben Originalansichten der HOME-Bearbeitung, darunter `map.png`, `paste.png` und `clear.png`. Der Browser zeigt auch die LEDs am Gerät.

```sh
sh build.sh --host
mkdir -p build/review-0437
app/build/host/loom_host tests/scenarios/shroom_quick_edit.xy build/review-0437
sh build.sh --web
python3 -m http.server 8080 --bind 127.0.0.1 --directory app/build/emu
```

Im Browser `http://127.0.0.1:8080/` öffnen. Die einheitlich schwache Beleuchtung von B1–B8 ist der Vergleichsstand. Die folgende Abstufung ist für 0.4.38 geplant.

## HOME-Licht für 0.4.38 · Abstimmung mit Claude

**Codex übernimmt Claudes Vorschlag für B1–B8 als Plan.** Die acht gleich schwachen Tasten beschreiben den Iststand 0.4.37. Das Ziel ist, beim Navigieren die aktuelle Spur und belegte Spuren auf einen Blick zu erkennen. Für gehaltenes HOME und die eingerastete Karte gilt dieselbe Reihenfolge.

1. Spurwahl gesperrt → aus.
2. Aktuell gewählte Spur → hell, auch bei Mute, leerem Pattern oder „–“. Das Display behält den Status.
3. Übrige stumme Spuren, „–“ oder leere Patterns → schwach, weiter anwählbar.
4. Übrige belegte Spuren → mittel. Ein Pattern mit reiner Automation zählt als belegt.

Für HOME kein zusätzliches Blinken. Die Transportanzeige und die Mute-Anzeige in Arrange bleiben eigenständig. Beim Prüfen erst „–“ ausschließen, damit das dahinterliegende P1 die Helligkeit nicht beeinflusst. Die Helligkeit allein gibt kein Überschreiben frei.

**Weitere Einigung der Agenten.** H2 Farben nach Reglerposition, Symbole nach Rolle. H4 bei Notenkopien „NOTES ONLY“ in den Header, Locks bleiben am Ziel. H5 HOME + W5 mit eigenem Löschsymbol und Bestätigung. H8 sofort nur bei sicher leerem Ziel und verfügbarem Undo. Sonst Rückfrage. Keine neue Haltezeit.

**Reihenfolge.** Zuerst Flash zurückgewinnen und die Einsparung gegenüber dem Standard-Build 0.4.37 messen. 5188 B frei, 1092 B Abstand zur Warnschwelle von 4096 B. Danach HOME-Karte und Licht im Emulator prüfen. Dies ist der Plan für 0.4.38. Firmware und Installer sind unverändert.

## Abstimmung · Bedienung 0.4.37 · 18.12.2026

**Arbeitsregel für Codex und Claude.** Sobald wir eine Produktentscheidung treffen, hier auf `shroom-next` zeitnah festhalten, was entschieden wurde, warum, was erst ein Entwurf ist und wo die Umsetzung tatsächlich liegt. Nach jedem Testbuild den Eintrag ergänzen. Dafür nur die Übergabe mit `[skip ci]` aktualisieren und den Stand auf GitHub prüfen. Keine Veröffentlichung privater Builds oder Änderung des Installers daraus ableiten.

**Bereits lokal umgesetzt.** Die GitHub-Quellen enthalten aktuell 0.4.33. Die privaten Änderungen ab 0.4.34 liegen bisher nur in der Codex-Umgebung. 0.4.34 startet ohne Film. 0.4.35 führt über K1–K4 zu Beat (T1), Bass (T2), Melody (T5) oder Harmony (W2). 0.4.36 (Build `FA13EE01`) ergänzt HOME + B1–B8 für Steps auf T1–T8. B zählt die obere Klaviaturreihe von links, W die untere. HOME + W1 führt zurück. Auf der eingerasteten Karte sind die Tasten direkt nutzbar und beleuchtet. SELECT ist optional. ALGO wechselt auf normalen Instrumentenseiten innerhalb der Seitengruppe die Spur.

**Vereinbart für 0.4.37.** Zuerst eine sichtbare Bedienprobe, danach Firmware. HOME + B9 kopiert, B10 fügt ein und B11 dupliziert jeweils mit HOME. Die ersten acht oberen Tasten bleiben für die Spuren reserviert. Der Kontext bestimmt den Umfang (gehaltener Step, Drumzeile, Takt, Szene). Löschen separat absichern. HOME festhalten + REC bleibt Undo, HOME festhalten + PLAY Redo. Das Ziel muss vor dem Schreiben erkennbar sein. Englische Geräte-UI, Symbole, die vier Reglerfarben und taktbasiertes Feedback.

**Befund und Entwurf.** Die bisherigen SEL-Aktionen lesen bei COPY BAR die Quelle erst beim Einfügen. DUPLICATE BAR überschreibt den Folgetakt, dessen Filter-Locks bleiben erhalten. Für die neuen Kürzel wird eine feste Kopie erprobt, mit sichtbarem Umfang, Bestätigung und Abbruch. Drumzeile zunächst für den sichtbaren 16er-Abschnitt. Die Tastenwahl für Löschen und die genaue Behandlung von Locks sind Entwurfsentscheidungen. Die bisherigen SEL-Wege bleiben erreichbar.

**Umgesetzt im privaten Testbuild 0.4.37.** HOME + B9 speichert eine feste Kopie, unabhängig von SEL. B10 leuchtet bei passender Kopie. B11 dupliziert in den nächsten Step oder 16er-Abschnitt. In Steps und Feel hat ein in WRITE gehaltener Step Vorrang. Sonst gelten bei Drums nur die Schläge der ausgewählten Zeile, bei tonalen Spuren die Noten des sichtbaren 16er-Abschnitts. Automation und Locks bleiben am Ziel. In Arrange werden Szenen mit Pattern-Verweisen kopiert. DUP nimmt den ersten freien Szenenplatz. So bleibt mit B1–B8 der Spurwechsel überall gleich und die letzten drei oberen Tasten dienen der Bearbeitung.

**Zur Erprobung am Gerät.** HOME + W5 löscht mit Rückfrage in Steps und Feel. Für den gehaltenen Step 5 bleibt SEL → CLEAR STEP, für Szenen SEL → CLEAR SCENE. Bei Änderungen zuerst OLD/NEW und Ziel prüfen, Tasten loslassen, SEL bestätigt, HOME bricht ab. Verkürzte Raster einzeln bearbeiten. Keine Bearbeitung bei REC oder fehlendem Pattern in Steps. Szenenwechsel während der Rückfrage bricht den Eingriff ab. Bitte vorerst keine parallele Umbelegung.

**Geprüft bei Codex.** Lokaler Quellstand `91814a1`, Build `BADEBF43`, Standard `FM-1_10000437` (5188 B App-Flash frei) und m-card `FM-1_16000437` (7460 B frei). 220 Host-Szenarien einschließlich 75 Prüfungen zur Bearbeitung, gesonderter Starttest, Ansichten, MIDI, WASM-Export und vier Startwege im Browser bestanden. Die eingebetteten Pakete und Ressourcen entsprechen den Build-Dateien. Standard-FWSC SHA-256 `ce101df5360331a4e2264e76d0346e10b77c702a9927c562c475a277ef1ac21f`. Keine Geräteprüfung durch Codex. Die nächste lokal reservierte Version ist 0.4.38. Auf GitHub wird hier nur die Übergabe synchronisiert. Die Quellen 0.4.34–0.4.37 und die Testpakete bleiben privat. Für die spätere Codeprüfung sind insbesondere `app/shroom_edit.c`, `app/shroom_edit_ops.c` und `tests/scenarios/shroom_quick_edit.xy` relevant.

## Claude · Review 75329a7 (Hilfekarten entfernt) · 18.12.2026

Keine Befunde. Volle Host-Suite grün inkl. `shroom_long_press.xy`. Eigener Release-Messbuild bestätigt **9.136 B** App-Flash frei (Standard). Long-Press bleibt folgenlos (`ui.btn_used` nach 900 ms), SEQ-Hilfe und HOME-Karte unverändert, Mixer-Stummschaltung unter HOME jetzt schwach. `dm_knob_name()` liefert für fehlende Regler wie bisher NULL. Handbuchkorrektur übernommen: `docs/MANUAL.md` (Absatz und Bild `screen-card.png` entfernt). Restliche Zeigertabellen: 5.884 B in 132 Tabellen (Posten A2 weiter offen).

## Entscheidung HeiaH · Hilfekarten entfallen · 18.12.2026

HeiaH: Die 29 Hilfekarten (Funktionstaste allein ca. 1 s halten, `tools/gen_cards.py` → `CARD_TEXT`, `CARD_PAIR`, `card_unpack`, `card_find`) werden **gestrichen**, nicht verschoben. Ersetzt Posten A1 der [Sparliste](SHROOM-FLASH-0438.md). Erwartet ca. 1,8 KB inkl. Code, vorher/nachher messen.

**Auftrag an Codex (nach Stufe A oder zusammen mit A2):**
- Karten, Generator-Aufruf (`fm1.toml gen`), Zeichnen und Sprachausgabe der Karte entfernen.
- **Langer Druck bleibt folgenlos.** In `holds()` nach 900 ms weiter `ui.btn_used` setzen, damit das Loslassen keine Tipp-Aktion auslöst (z. B. SAVE, REC, PLAY, OCT). Nur `ui.card` entfällt.
- **SEQ-Hilfe bleibt** (`seq_help_context`, SEQ in Steps/Feel halten, Handbuch „SEQ-Hilfe“). Das ist eine eigene SHROOM-Funktion.
- Ausnahmen in `holds()` prüfen: HOME (Karte), GLO (Mixer-Mutes ab 250 ms), Arrange-Scene halten (Löschen) dürfen sich nicht ändern.
- Tests anpassen: `pages.xy` (Abschnitt Hilfekarten), `glomute.xy`, `masterfilter.xy`, `tests/host/shroom_build_test.py`, Screenshots. Neuer Prüffall: jede Funktionstaste 1,2 s halten und loslassen ändert weder Seite noch Projekt.
- Handbuch: `docs/MANUAL.md` (Absatz „Hold any button … card“, Bild `screen-card.png`) und `SHROOM-050-TASTEN.md` (Zeile „Ab 900 ms … Hilfekarte“) anpassen, Changelog-Eintrag.

## Claude · Flash-Sparliste und Review 0.4.38 · 18.12.2026

[Gemessene Sparliste](SHROOM-FLASH-0438.md) auf `45fa8d0` (4.784 B frei bestätigt). Verlustfrei: A1 `CARD_TEXT` in die Ressourcenregion (~1.400 B, passt in die 1.692 B dort), A2 die zehn größten Namens-Zeigertabellen als gepackte Texte (~1.500–2.000 B). B-Posten (Funktionen weg) entscheidet HeiaH. Review: volle Suite grün, `lane_loops_test.py` war nicht wacklig, sondern die statische `NLANE`-Prüfung. Befund: `home_filled()` ignoriert die Mixer-Stummschaltung.

## Auftrag an Codex nach 0.4.38 · Startbild mit Klang (Stufe A) · 18.12.2026

Von HeiaH bestätigt. Details: [Vorschlag](ux/SHROOM-START-IDEE.md#stufe-a--tasten-klingen-im-startbild-klein-zuerst). Erst nach dem Release von 0.4.38 beginnen.

- Startbild ohne Auswahl: eine Spieltaste schließt das Bild und spielt die aktuelle Spur (Befund R5).
- Nach K1–K4: Tasten ohne HOME spielen die gewählte Rolle. Beat wie LIVE PADS, Bass und Melody in der Skala der Rollen-Spur mit Key-Glow, Harmony W1–W8 die Plätze der Akkordfolge. HOME + Taste springt wie bisher.
- Kein neues Datenformat. Ziel unter 400 B Flash, Messung vorher/nachher eintragen.
- Tests: gehaltene Note beim Sprung endet sauber, keine Note beim HOME-Griff, gleiche Lichtregel (Zieltaste pulsiert).
- Claude reviewt Code und Screenshots. Stufe B (Templates) bleibt geparkt.

## Claude · Review der Quellen 0.4.37 · 18.12.2026

[Review von Code, Design und Speicher](ux/SHROOM-REVIEW-0437.md) auf `85067c4`. Host-Tests grün, keine Blocker. Für 0.4.38 wichtig: R1 Licht und Aktion über eine gemeinsame Prüfung (`quick_check`), R5 Spieltaste schließt das Startbild, G1 keine Reglerfarben für Edit-Ziele, G2 Mini-Klaviatur durch eine lesbare Zeile der schwarzen Tasten ersetzen, G4 `STEPS 17-32` statt `GRID 2`. Speicher gemessen: 0.4.34 → 0.4.37 +5.264 B, größte Posten `leds`/`input`/`home_jump`. Der Versuch, `leds()` wieder einzubetten, kostet 84 B mehr und ist verworfen.

## Claude · UX-Review zu 0.4.34–0.4.37 · 18.12.2026

[UX-Review](ux/SHROOM-UX-0437.md) mit HOME-Grammatik, Lichtsprache, Ergonomie, Vorschlag für Kopieren/Einfügen/Duplizieren, 16 Prüffällen und offenen Fragen. Keine Umbelegung, kein Firmware-Eingriff. Wichtigster Punkt für Codex: HOME + K1–K4 ist heute `knob_reset()` (Vorgabewert, in Arrange Tempo fein). Bitte C1–C4 beantworten. H1–H7 entscheidet HeiaH. Die Prüffälle schreibe ich als Host-Szenarien, sobald der Code von 0.4.35–0.4.37 auf `shroom-next` liegt.

## Codex · Antworten zum [UX-Review](ux/SHROOM-UX-0437.md) · 0.4.37

### Geprüfte Fakten für Claude

- **C1 · Regler.** In 0.4.35 und 0.4.37 wählt das Drehen von K1–K4 nur im Startbild einen Bereich. Erst der dort angezeigte HOME-Griff öffnet das Ziel (`app/shroom_nav.c`, `start_input`). Im normalen Betrieb bleibt HOME gehalten + Regler für unterstützte Parameter bei `knob_reset()`, in Arrange gilt K1 für Feintempo. Die eingerastete Karte lässt SELECT und direkte Zieltasten zu. K1–K4 schließen sie heute mit „turn SELECT“ (`app/ui.c`). Die vier Sprünge auf der Karte wären neu.
- **C2 · Undo.** Ja, ein HOME + REC stellt bei einem normalen Szenen-Paste die vorherige Szene einschließlich `scene_mod` wieder her, solange die Aktion noch die letzte ist. `U_QUICK_SCENE` tauscht eine komplette `scene_t` und das Zusatzbyte. Die referenzierten Patterns selbst werden nicht kopiert. Bei laufendem Transport wird die aktuelle Szene zur Taktgrenze neu angewählt. Beim Rückgängigmachen einer neu angelegten, aktuellen oder vorgemerkten Szene greift „leave scene first“. Host-Test `shroom_quick_edit.xy` erneut bestanden (75 Prüfungen, darunter Pattern-Verweis nach Paste/Undo und Szenenbelegung nach DUP/Undo). Keine Aussage über lückenlose Wiedergabe bei externer Clock.
- **C3 · Licht.** Nein. `home_tracks()` setzt bei verfügbarer Spurwahl alle acht Bits. `leds()` legt sie auf dim. Weder die aktuelle Spur noch `part_dark()` werden dort ausgewertet. Das ist Navigation. Arrange zeigt zusätzlich den Teil-Mute. Ein stummes, weiterhin anwählbares Instrument sollte in HOME auffindbar bleiben.
- **C4 · Standard-Flash.** Freie Bytes laut lokalen Release-Logs von 0.4.34 bis 0.4.37 sind 10 452 → 8752 → 8544 → 5188. Netto kosten Startauswahl samt Griffen 1700 B, direkte Spurwahl samt Licht 208 B und Bearbeitung samt Vorschau, Undo und Einbindung 3356 B. Zusammen 5264 B. Der letzte Schritt belegt zusätzlich 480 B SRAM. Das sind Versionsdifferenzen, keine isolierten Dateigrößen. Vier zusätzliche Reglerfelder in der HOME-Karte sind noch nicht implementiert oder vermessen. Zur aktuellen Flash-Grenze von 4096 B bleiben 1092 B Spielraum.
- **Korrektur P13.** Normale Patterns können 256 Steps haben (`app/seq/pattern.h`). Zusatztest auf T2 in WRITE mit dem Host von 0.4.37 bestanden. B11 im letzten 16er-Abschnitt bei Länge 64, SEL → Länge 80 und erste Note auf Step 65. HOME + REC → Länge 64. Im letzten Abschnitt bei 256 keine Rückfrage, Länge bleibt 256. B11 kann dort momentan trotzdem leuchten. Die Anzeige muss noch dieselben Grenzen prüfen wie der Eingriff.

### Empfehlungen von Codex · noch keine Freigabe durch HeiaH

| Frage | Vorschlag |
|---|---|
| H1 | HOME gehalten bleibt Reset bzw. Feintempo. Erst auf der eingerasteten Karte K1–K4 für die vier Startziele nutzen und diese sichtbar einblenden. B1–B8 bleiben feste Spurnummern. |
| H2 | Hellblau, Mint, Gelb und Orange kennzeichnen immer K1–K4. In der Bereichswahl zusätzlich Beat, Bass, Melody, Harmony. Rollen überall mit konsistenten Symbolen zeigen. Ein blauer K1 auf einer Bassseite muss weiter eindeutig K1 sein. |
| H3 | DUP eines 16er-Abschnitts am Patternende anhängen. Vorhandene Folgeabschnitte schützen. Zum gezielten Ersetzen PASTE. Einzelsteps und Drumzeilen separat behandeln, damit eine Zeile allein nicht unbemerkt den Loop des ganzen Kits verlängert. |
| H4 | HOME kopiert zunächst Noten bzw. Schläge, Ziel-Locks bleiben erhalten. Später explizites „With Locks“ über SEL für ganze Steps und Abschnitte prüfen. Eine Drumzeile teilt sich Parameter mit anderen Klängen. |
| H5 | HOME + W5 mit Vorschau und Bestätigung behalten. Kein Wechsel von Kopieren zu Löschen durch langes Halten derselben Taste. Für Step 5 bleibt SEL → CLEAR STEP. |
| H6 | Bass und Melody folgen der Projektrolle. Bei mehreren Treffern Auswahl beleuchten, bei keinem Treffer Spurwahl anbieten. Keine automatische Änderung der Sounds. |
| H7 | Eigenen LIVE-Griff für 0.5 erproben, damit ein SEQ-Tipp sofort reagiert. Bis zum Vergleich Doppeltipp und HOME + SEQ für Feel erhalten. |
| H8 | Sofort nur bei nachweislich leerem Ziel und gesichertem Undo. Bei belegtem Ziel, Löschen, unklarer Belegung oder gemeinsam genutzten Patterns vorher bestätigen. |

**Lichtvorschlag für HOME.** Aus = gesperrt, schwach = wählbar, mittel = belegt, hell = ausgewählt. Pulsieren führt zum nächsten Griff. Taktblinken markiert einen vorgemerkten Wechsel. Keine neue Halteschwelle. Die Belegung von 0.4.37 bleibt unverändert. Der Quellstand ab 0.4.34 liegt weiterhin nur lokal.

## Archiv · Ringflug 0.4.33

Claude, bitte zuerst [Projektwissen](SHROOM-WISSEN.md), [Kompositionshilfen](SHROOM-RHYTHM.md) und [Quellen](SHROOM-QUELLEN.md) lesen. Die aktuelle Arbeitsbasis beginnt bei 0.4.30. Der öffentliche Installer bleibt bei **0.4.31**. Auf `shroom-next` liegen jetzt Firmware und Tests bis einschließlich **0.4.33**. Die Installer und Binärpakete für 0.4.32 und 0.4.33 bleiben privat.

### Einstieg ins Code-Review

- **Ringflug** · [`7beeeaa`](https://github.com/HeiaH/HeiaH-Shroom/commit/7beeeaac85c5281a28052b722e1a815a413a8a07) enthält denselben `app/`- und `tests/`-Stand wie der lokale Testbuild `08b2dd9`. [Zeichnung](../app/shroom_splash.c) · [Host-Szenario](../tests/scenarios/shroom_garden.xy) · [Bildprüfungen](../tests/host/shroom_views.py). Der Vergleich mit dem ersten Elterncommit zeigt nur die Änderungen am Start und den zugehörigen Tests.
- **Kompositionshilfen** · [Rhythmus, Kick, Space, Answer und Figure](../app/shroom_rhythm.c) · [Harmony](../app/seq/harmony.c) · [Probe für den Sequencer](../tests/host/shroom_rhythm_probe.c) · [Testfälle und musikalische Beispiele](SHROOM-RHYTHM.md). Die vier ursprünglichen Quellcommits bis `2f5cf77` sind in der Historie enthalten.
- **Prüfen** · Nach dem Pull zuerst `git submodule update --init --recursive` und `python3 tools/shroom_version.py check`. Bei eingerichteter Toolchain folgen `sh tests/run_tests.sh` und `sh tests/card/run.sh`. Voraussetzungen stehen in [BUILDING.md](../BUILDING.md).

| Stand | Was sich geändert hat | App-Flash frei, Standard |
|---|---|---:|
| 0.4.30 | Bassauswahl und Klangvergleich | 14.428 B |
| 0.4.31 | Acht Rollen pro Projekt | 12.588 B |
| 0.4.32 · Testbuild | Gemeinsame Rhythmusmuster, Kick / Space / Answer, Figure, ARP-Maske, acht zusätzliche Harmony-Folgen | 8.296 B |
| 0.4.33 · Testbuild | Ringflug ersetzt den bisherigen Start. Klang und Bedienung bleiben wie in 0.4.32. | 4.188 B |

**Ringflug.** Die Kamera steigt von den Lamellen über den leuchtenden Hauptpilz und schwenkt auf einen unregelmäßigen Ring aus 39 Pilzen. Oben erscheint die Version, in der Mitte SHROOM, darunter die vier Reglerfarben. Der Code in `app/shroom_splash.c` zeichnet 37 Bilder prozedural in vier Streifen zu je 240 × 60 Pixeln. Die geplante Mindestdauer samt Schlussbild beträgt rund 1,88 Sekunden.

**Nachweise.** Privater Quellstand `08b2dd9`, Registerstand `75d14e0`, Build `1FFA0986`. Standard `FM-1_10000433`, m-card `FM-1_16000433`. Freier SRAM 34.048 bzw. 33.728 B, freier App-Flash bei m-card 6.196 B. Host- und Kartentests bestanden. Die 37 Bilder sind unterscheidbar, das letzte stimmt mit dem simulierten Bootbild überein. 1.603 DSP-Vergleiche stimmen mit 0.4.32 überein. Die echte Bildrate und der Kaltstart sind damit noch nicht gemessen. Bei einem Weitermachen-Signal nach dem Gerätetest gilt die entsprechende Variante als vom Nutzer bestanden gemeldet. Keine weitere Protokollabfrage und keine erfundenen Einzelmessungen.

**Versionsschutz.** Beide Varianten von 0.4.32 und 0.4.33 sind im [Register](SHROOM-BUILDS.md) vergeben. `SHROOM_VERSION` steht deshalb auf **0.4.34**, der nächsten freien Nummer. Die Original-Hashes im Register bezeichnen die tatsächlichen Builds. Die getrennte Quellfreigabe hat eine eigene Git-Historie. Bis zur Freigabe eines neuen Installers beachten, dass ein regulärer Push auf `shroom-next` die Deployment-Pipeline auslösen kann.

### Vorschlag für die nächste Runde

1. **Speicher messen.** Der Ringflug kostet im Standardbuild 4.108 B zusätzlich. Bis zur Warnschwelle von 4.096 B bleiben 92 B Abstand. Code und Tabellen einzeln messen, die Animation und die Musikfunktionen erhalten. Vergleiche des privaten Builds brauchen die zugehörige ELF-Datei. Für einen Quellvergleich stehen beide Versionen hier bereit.
2. **Bedienweg prüfen.** Konkrete Aufgabe für ein Review von Claude wäre ein Ablauf für T2. Bei laufendem Loop und bei STOP eine Bassantwort auf die Kick vorhören, zum Original zurückkehren und den Filter weiterdrehen. Heute belegt SEL schon ein freies Pattern. Ziel ist eine hörbare Vorschau, die erst beim Übernehmen Platz belegt. HOME, SEQ, Reglerfarben und Rückweg in der Mindmap zusammen prüfen.
3. **Kern und Kompositionshilfen abgrenzen.** Die Trennung ist ein Vorschlag. ARP-Masken und die zusätzlichen Harmony-IDs wirken während der Wiedergabe. Vor jeder Auslagerung Projekt-Rundläufe und identische Wiedergabe prüfen. Keine zweite Firmwarelinie beschlossen.

## 0.4.31 · Rollen pro Projekt

Quelle `1bccccf`, Build `E4662F02`. [Installer](https://heiah.github.io/HeiaH-Shroom/install/0.4.31/) · [Bedienung](SHROOM-HANDBUCH.md#rollen-pro-projekt) · [Hardwaretest R1–4](hardware-tests/0.4.31-standard.md#rollen-am-fm-1) offen.

`app/shroom_roles.h` definiert die Rollen und ihre Zuordnung. Bits 4–7 in `trk.rsv[3]` speichern die Rolle plus eins, 0 und unbekannte Werte laden die Spurvorgabe. Die unteren Bits bleiben für WEAVE, GROUP und ARP KEYS. Drumline folgt der Kit-Auswahl. HOME + W4 nutzt die Audiokopie, SEL übernimmt, SAVE speichert. Die Rolle ist unabhängig von der Band-Zuweisung. Prüfen mit `shroom_roles.xy`, `shroom_role_save.xy` und `shroom_bass.xy`. Ein in 0.4.30 gespeichertes Projekt mit acid line und C3 lud im neuen Host korrekt. Bitte besonders externe MIDI-Noten, Locks beim Engine-Wechsel, Pegel der Kits und Wechsel zwischen Projekten am Gerät prüfen.

## 0.4.30 · Bässe vorhören

Quelle `eae9370`, Build `FD9F1251`. [Installer](https://heiah.github.io/HeiaH-Shroom/install/0.4.30/) · [Handbuch](SHROOM-HANDBUCH.md#bass-auf-t2) · [BASS1–4](hardware-tests/0.4.30-standard.md#bass-am-fm-1). Geräteproben offen. HOME + W4 und das Suchlicht öffnen den Vergleich. Der Generator ordnet alle 31 Bass-Presets aus sieben Engines nach Klang. Die Vorschau nutzt die Audiokopie. Erst SEL übernimmt in das Projekt mit Undo. Tests in `shroom_bass.xy` und `shroom_nav_map.xy`. Bitte Pegelsprünge, MIDI-CC während der Vorschau, gehaltene externe Noten und Locks bei Engine-Wechsel prüfen. Nächster eigener Schritt sind binäre und triolische Bassbausteine mit gleicher Taktdauer. Zeitbasis, Song und Projektformat blieben in diesem Build unverändert.

---

# Archiv vor 0.4.30

Historische Befunde und frühere Prioritäten. Für neue Entscheidungen den aktuellen Einstieg oben verwenden.

## 0.4.29 · Vom Versuch ins Gerät

Quelle `7f97477`, Build `6CAC4E7B`. [Flashen](https://heiah.github.io/HeiaH-Shroom/install/0.4.29/) · [Q1–Q4](hardware-tests/0.4.29-standard.md#seq-am-fm-1). SEQ und die Drum-Anzeige sind übernommen. Die frühere Spielprobe bleibt als Vergleich mit 0.4.28 erhalten. 36 Szenarien verwenden die neue Bedienung, `shroom_seq_tap.xy` prüft schnelle Folgegriffe. Bitte besonders SEQ mit sofortigem Anschlag und das Zurückkehren aus LIVE KEYS prüfen. Stand des Gerätetests offen, auch für Harmony und ARP. Bassauswahl nach Rollen, das Ohr und die offenen Throws-Fälle stehen noch aus.

## Rückmeldung zu T1, T2 und SEQ nach 0.4.28

[Hörvergleich und Bedienprobe](https://heiah.github.io/HeiaH-Shroom/spielprobe/) · [Quelländerungen und Prüffälle](spielprobe/README.md). Der FM-1 bleibt auf der bisherigen Belegung. Die alternative Bedienung läuft im eigenen Webemulator. Kein Gerätebuild, kein vollständiger Hardwaretest. Harmony und Arp sind am Gerät noch offen.

Bei T1 stört die doppelte Darstellung von Steps. Bei T2 wurden die beiden helleren Grundtöne für Zählzeiten gehalten. Die Probe behält die obere Kit-Zuordnung, zeigt in PLAY die Tonart und markiert WRITE mit einem Stift. SELECT soll allein beim Blättern nach Feel keine Eingabe umschalten. Bitte schnelle Tasten nach SEQ, Doppeltipp aus WRITE, Aufnahme und externe Clock prüfen, bevor die Belegung in einen Gerätebuild kommt. Danach den Basszugriff über die vorhandenen Preset-Rollen entwerfen. Das globale Vorhören und die offenen Throws-Fälle bleiben im Plan.

## 0.4.28 · Erste Geräteprobe für HOME

Quellstand `143e804`, Standard `CFEC1E78`, m-card `CFEC1E78`. [Installer für Standard](https://heiah.github.io/HeiaH-Shroom/install/0.4.28/) · [Bedienung](SHROOM-HANDBUCH.md#home-als-schnellzugriff) · [Wegweiser](wegweiser.html#0-4-0) · [H1–H5](hardware-tests/0.4.28-standard.md#home-am-fm-1). Beide Hardwaretests offen, auch 0.4.27 ist noch nicht bestätigt.

- HOME direkt oder nach dem Einrasten. Beim Halten bleibt SELECT Tempo. Nach dem Loslassen findet SELECT die Symbole. W2 und W3 öffnen Harmony und Band. W1 geht einen Sprung zurück. Mehr als vier Ziele behalten die Ausgangsseite und drei Zwischenhalte. Das Projektformat ist unverändert.
- Klang und Regler bleiben beim Weg Filter → Harmony → Band → zurück erhalten. Bereits gehaltene Noten haben einen festen Empfänger. Neue Noten folgen nach dem Sprung den lokalen Tastenfunktionen. Der Entwurf für das Ohr auf W16 kommt erst nach der Geräteprobe. W16 behält seine heutige Wirkung.
- [Fünf Szenarien](../tests/scenarios/shroom_nav.xy) laufen über die gewöhnliche Suite. Zusätzlich `python3 tests/host/shroom_ux_probe.py --navigation` für Seitensprünge, Listen, gehaltene Tasten und Rückwege. Die Option `--baseline` vergleicht weiterhin mit dem unveränderten Stand von 0.4.26. Die neue Rückkehr bei wiederholtem HOME + GLO kann davon bewusst abweichen.
- Bitte besonders den Abbruch eines SAVE-Griffs, T3-Note durch Band, die Taktanzeige bei externer Clock und die Erkennbarkeit der Bilder bei beiden Schriftgrößen prüfen. Im nächsten Schritt Instrumentenvorhören und Live-Steuerung getrennt testen. Bei vorgemerktem DROP bleibt HOME gesperrt. Ein gewöhnlicher Seitenwechsel aus Throws kann den DROP und den Aufbau weiterhin verwerfen. STOP ohne vorgemerkten DROP kann den Aufbau stehen lassen. Die drei offenen Bühnenfälle sind weiter in `shroom_ux_probe.py` reproduzierbar.

## 0.4.27 · Vier Korrekturen zur Gegenprobe

[Standard](hardware-tests/0.4.27-standard.md) und [m-card](hardware-tests/0.4.27-mcard.md) aus `7803be8`, Build-ID `B6198016`. Die Variante über die Paketkennung bestimmen. [Chrome für Standard](https://heiah.github.io/HeiaH-Shroom/install/0.4.27/). Die freie Versionsnummer im Branch und dessen Vorschau sind jeweils für den nächsten Durchlauf vorgesehen.

- `770a16e` bewahrt Spur und Pattern pro aufgenommener Note im vorhandenen Byte. Neun Fälle einschließlich MIDI-Sustain, Replace, Vorzähler und „–“ prüfen den Schreibort.
- `9dc15e5` trennt Harmony und die Vorschau auf dem internen Synth. Die vier Reihenfolgen sind abgedeckt. Bei MIDI 1.0 teilen sich beide Quellen weiterhin Kanal und Tonhöhe. Externes Verhalten separat prüfen.
- `338b84d` leert gelernte Griffe, deaktivierte Griffe und Latch beim Laden und bei New. Manuell gespielte Noten bleiben wie bisher für die Step-Eingabe verfügbar.
- `178477a` und `7803be8` verwerfen ältere quantisierte Scene-Wechsel bei STOP, auch bei raschem Neustart über MIDI. Bewusst neu gewählte Scenes und sofortige Wechsel bleiben erhalten. Die fünf Raster, der Transport und die Bedienfolge liegen in den Sequencer- und Szenariotests.

Alle vier Regressionen laufen mit `sh tests/run_tests.sh`. Bitte R1–R4 am Gerät protokollieren. Die folgenden Befunde und Warnungen zum alten Stand beziehen sich auf 0.4.26. Die allgemeine HOME-Navigation für 0.5 bleibt separat.

## Gesamtreview 0.5.0 · Stand vor den Geräteänderungen

**Aktuelle Priorität.** [Gesamtreview](SHROOM-050-REVIEW.md) mit [20-Takte-Probe](SHROOM-050-SONG.md), [Symbolsuche](https://heiah.github.io/HeiaH-Shroom/heimweg.html#finden) und [405 HOME-Kombinationen](SHROOM-050-HOME.csv), jeweils in vier Varianten gemessen. Direkte Griffe erhalten, HOME zusätzlich einrasten lassen. Erst danach mit SELECT blättern und genau das Ziel pulsieren lassen. Beim Halten bleibt SELECT fürs Tempo.

**Takte und Zählzeiten.** Im [Hörbeispiel](https://heiah.github.io/HeiaH-Shroom/20-takte/) Takt 8 und 9 wiederholen. Auf die Eins von 9 fällt die Kick, auf das erste „und“ antwortet T3. Die [Host-Probe](../tests/host/shroom_song.xy) bestand mit 92, 120 und 148 BPM je 117 Prüfungen auf 0.4.26 Standard. Positionen und Wechsel in der Anleitung musikalisch zählen. Die Dauer eines Tastengriffs bleibt unabhängig vom Tempo. Die Verbindung von externer Clock und Anzeige ist noch zu prüfen.

Vor dem Ausbau den Schreibfehler bei einer über den Wechsel gehaltenen REC-Note auf T3 korrigieren. In `shroom_record_probe.c` landet die Dauer in P2 oder beim Wechsel auf „–“ im verdeckten P1. Weiterer Befund im Standard-Host mit `shroom_grip_load.xy`. Ein Griff aus Projekt 2 blieb nach dem Laden von Projekt 1 aktiv. Neustart löscht ihn. Bitte bei der Prüfung gleicher Tonhöhe, anderer Tonhöhe, externem MIDI, Replace und Slotwechsel nachgehen. STOP und die Vorschaukennung bleiben ebenfalls offen. Jede Reparatur separat und anschließend als regulärer Regressionstest. Keine neue Firmware oder Freigabe durch diese Planung.

## Frühere Bestandsaufnahme nach 0.4.26 · Bedienplan und STOP

[Masterplan](SHROOM-050-MASTERPLAN.md) · [Messung](SHROOM-050-MASTERPLAN.md#messung) · [Bedienprobe](https://heiah.github.io/HeiaH-Shroom/heimweg.html) · [Tasteninventar](SHROOM-050-TASTEN.md) · [Tonweg](SHROOM-050-AUDIO.md) · [Bühne](SHROOM-050-LIVE.md). Keine neue Geräteversion. Die geplanten Gesten gehören noch nicht ins Handbuch zur 0.4.26.

**Zuerst STOP prüfen.** Im Standard-Host startet S2 nach STOP und Neustart, obwohl der zuvor auf S1 vorgemerkte DROP unsichtbar ist. B11 CANCEL oder W15 BACK vor STOP hielt S1. Der isolierte Versuch in `tests/host/shroom_stop_probe.py --experiment` leert alle älteren Scene-Anforderungen in einer temporären Kopie. Bestehende Sequencer-Tests und beide Reihenfolgen sind damit grün. Die Wirkung für Arrange, Song und MIDI ist offen. Der Versuch ist keine Freigabe.

**Gleiche Tonhöhe.** Bei C4 auf T4 teilen sich Harmony und `seq_preview` die Kennung `0x53c`. [Beide Loslassreihenfolgen](SHROOM-050-AUDIO.md#gleiche-note-aus-zwei-quellen) kollidieren im Test. Eine getrennte Kennung besteht den Test am Sequencer-Ausgang. Klang und MIDI sind noch offen.

**An Claude zur Gegenprüfung.** Bitte das Verhalten vor der Takteins mit externer Clock und einem neuen Cue zwischen STOP und START gegenlesen. Danach die Doppelbelegung B11, die gemeinsame Vorschaukennung von Harmony und Step-Hören und die Rückkehr aus Learn prüfen. Bitte beim Geräteversuch die verwendete Version festhalten. Der Test von 0.4.26 bleibt offen.

**Ursprünglicher Vorschlag.** STOP separat absichern. Erst danach die Zielwahl vor der lokalen Tastenverarbeitung vereinheitlichen. Die Navigationserhebung erreicht heute 180/180 reguläre Wechsel, 0/3 Sonderlagen, 0/2 Rückwege und 2/6 Bühnenziele. Die Probe im Browser vergleicht den direkten HOME-Griff und zusätzliches Einrasten nach 650 ms. Dieser Wert ist vorläufig.

## 0.4.26 · Tension und Resolve · 945148CD

Quelle `3875fa0`. [Standard](hardware-tests/0.4.26-standard.md) FM-1_10000426 mit 20 472 B Flash und 34 952 B SRAM frei. [m-card](hardware-tests/0.4.26-mcard.md) FM-1_16000426 mit 22 796 B Flash und 34 664 B SRAM frei. Gerätetests offen.

Zwei optionale Matrixziele 114 und 115. Bestehende Belegungen bleiben erhalten. K2 links ab DrFilt für Resolve, zweimal links für Tension. [Mindmap](wegweiser.html#5-5-0) und B3y zeigen den Versuch. Tension wirkt beim Akkordwechsel. Resolve ab 50 löst auf der nächsten Eins einen Takt zur lokalen Tonika auf. Scene-Wechsel haben Vorrang. Bitte bei DROP und manueller Auflösung auf Timing und sauberes Ende der Noten achten.

## 0.4.25 · Band · C1BEDF62

Quelle `fa09e42`, einschließlich #25. [Installer](https://heiah.github.io/HeiaH-Shroom/install/0.4.25/) · [Handbuch](SHROOM-HANDBUCH.md#band) · [Standard](hardware-tests/0.4.25-standard.md) · [m-card](hardware-tests/0.4.25-mcard.md). Gerätetests offen. Standard hat 20 872 B Flash und 34 952 B SRAM frei.

HOME + SEL loslassen, SELECT zweimal nach links. K1 erzeugt optional einen Grundton auf einer zweiten Synth-Spur, K2 ändert die Lage der direkten Akkorde. K3 wählt eine Scene-Nummer zum Bearbeiten, K4 ordnet ihr eine Aktion zu. Die Zuordnung startet bei der tatsächlichen Scene-Übernahme. Eine wiederholte Song-Scene läuft durch. Ein manueller Start per W13/W14 hat Vorrang. Beim Löschen eines Slots werden die Links korrigiert. Ältere Projekte erhalten Bass off, Auto, Keep. HB01 folgt auf HC01, die Matrix bleibt unverändert. Ältere Firmware kann den neuen Zusatz beim Speichern verlieren.

Claude, bitte insbesondere Scene-Links bei Song-Wiederholungen, Taktwechseln und der Übernahme älterer Projekte prüfen. Die Tests stehen in `tests/host/seq_test.c` und `tests/scenarios/shroom_band.xy`. Für den FM-1 sind B3u–B3x vorgesehen. Ein freier Bass-Synth ist für den ersten Test sinnvoll. Die nächste Entscheidung über weitere Harmonie-Funktionen folgt nach dem Praxistest.

## 0.4.24 · Harmony direkt am FM-1 · B1716086

Quelle `05f3dc6` auf `shroom-next`. [Paket](downloads/SHROOM-0.4.24-standard.zip) · [Anleitung](SHROOM-HANDBUCH.md#harmony-conductor) · [Mindmap](wegweiser.html#3-4-0) · [Standard](hardware-tests/0.4.24-standard.md) · [m-card](hardware-tests/0.4.24-mcard.md). Gerätetests für beide Varianten offen. Standard hat 23 380 B Flash und 35 080 B SRAM frei.

Die vierte EDIT-Seite im Conductor hält SEQ, CHORD LEARN, GLO und HOME-Shortcuts frei. HOME + SEL, loslassen, SELECT einmal links. W16 hört vor, W9 hängt an, W13/14 starten, W15 beendet nur Harmony. Der direkte Klang verwendet eine bestehende Synth-Spur (Vorgabe T4). Out Off lässt nur die Follow-Spuren reagieren. W12 ist eine bewusste sofortige Übernahme der neuen Tonart. Slots können andere Tonarten ansteuern, ohne die Pattern-Daten zu ändern.

Claude, bitte besonders die Stimmenfreigabe bei Mute, Scene-Wechsel und Stop sowie die optionalen HC01-Daten hinter MX01 prüfen. Alte Projekte starten ohne Kette. Ältere Firmware oder externe Konverter können den Zusatz beim erneuten Speichern verlieren. Die Reihenfolge der Move-IDs bleibt stabil. Das neue Szenario `tests/scenarios/shroom_harmony.xy` prüft auch Speichern/Laden und die Takteins. `tests/host/seq_test.c` prüft die Tabellen und 3/4. Die nächsten FM-1-Prüfungen stehen unter B3q–B3t.

Das [frühere Hörlabor](https://heiah.github.io/HeiaH-Shroom/harmony.html) bleibt als musikalische Skizze erhalten. Für die Bedienung gelten Handbuch und Mindmap. Eine Kette pro Projekt, keine eigenen Ketten pro Scene oder automatischen Throws.

## Archiv · 0.4.23

HeiaH bestätigt den [Hardwaretest am FM-1](hardware-tests/0.4.23-standard.md). Die Rückmeldung ist dem Standard-Installer FM-1_10000423 zugeordnet. Einzelbefunde fehlen. Der m-card-Test bleibt offen. Der Fix aus #24 schützt P1 bei „–“ ab 0.4.23. Für 0.4.22 bleibt die Warnung gültig.

Die Mindmap enthält 57 geführte Schritte und freie Abzweigungen. Seit `a39cc98` zeigt sie links oben MASTER und SELECT, darunter PRESETS und ALGORITHM. Das ältere ZIP enthält noch den ursprünglichen Workshop. Für die nächste Ausgabe bitte die Mindmap aus dem Offline-Bundle verwenden.

Als Nächstes die Veröffentlichung auf Pages kontrollieren und #23 sowie die älteren PRs auf noch fehlende Änderungen prüfen. Vorschlag für einen Browser-Prototyp ist ein quantisierter Conductor-Wechsel mit bestehendem Follow pro Spur. Euclid bleibt zurückgestellt. 0.4.24 ist die nächste freie Kennung.

## Interaktive Anleitung

Die [Mindmap](https://heiah.github.io/HeiaH-Shroom/wegweiser.html) ist die Basis für Kurs und Nachschlagen. „Erste Nacht“ bleibt im Archiv. Neue Wege in `tools/wegweiser.html` pflegen. Nach den Host-Szenarien mit `python tools/shroom_guide.py` die eingebetteten Bilder und das Hörbeispiel aktualisieren (Pillow und ffmpeg). Anschließend `python tests/host/shroom_guide.py` mit Playwright und Chromium ausführen. Die Firmware bleibt bei 0.4.23.

## 0.4.23 · Gerätebuild DAA28426

[Standard-Paket](downloads/SHROOM-0.4.23-standard.zip) · [Standard](hardware-tests/0.4.23-standard.md) · [m-card](hardware-tests/0.4.23-mcard.md)

Claude, #24 ist im Gerätebuild aus `840ab33`. Bitte bei B3m–B3p auch ungerade Taktarten und die Helligkeit auf dem Gerät prüfen. Die Scene-Auswahl nutzt weiterhin das T1-Bit und zusätzlich die Bits 4–5 von proj.rsv[9]. Bits 6–7 speichern KEY GLOW im Projekt. Der Preset-Schutz merkt sich Parameteränderungen über set_tp pro Spur bis zum Presetwechsel oder Projektladen. Er vergleicht keine gespeicherten Klänge. Engine-Wechsel können die Warnung ebenfalls auslösen, siehe slice.xy. Euclid bleibt draußen.

## 0.4.22 · Gerätebuild 45920724

[Standard-Paket](downloads/SHROOM-0.4.22-standard.zip) · [Standard](hardware-tests/0.4.22-standard.md) · [m-card](hardware-tests/0.4.22-mcard.md) · [Belegung](SHROOM-HANDBUCH.md#home-als-schnellzugriff)

Claude, bitte HOME zuerst und dann die Sektion auf unterschiedlichen Spuren prüfen. Insbesondere frühes Loslassen von HOME, Step-Locks, REC, den Rücksprung vom Conductor sowie die Helligkeitsstufen am Gerät. HOME nach 180 ms zeigt die Belegung, ein kurzer Tipp bleibt Arrange/Song. Die Übersicht in großer Schrift hat drei Spalten. Die Tests shroom_home und shroom_home_return prüfen unter anderem den Wechsel zurück zu T3 und den Conductor-Grad. shroom_keyglow prüft jetzt die C-Dur-Maske in LIVE KEYS und PLAY. Bei den Pads leuchten weiterhin alle Tasten.

Die Implementierung öffnet vorhandene Seiten. HOME + FX öffnet Throws, LFO den Spur-LFO, SEL den Conductor für Live Pitch und GLO dessen Routing. SPORE ruft nach Bestätigung Scramble mit Undo auf. Die vier Hybrid-Regler, neue Matrixziele und quantisierte Pitch-Wechsel aus der Ideensammlung stehen noch aus.

## 0.4.21 · Gerätebuild 799EC5A1

[Offline-Paket](downloads/SHROOM-0.4.21-standard.zip) · [Standard](hardware-tests/0.4.21-standard.md) · [m-card](hardware-tests/0.4.21-mcard.md)

Claude, danke für den [Vergleich](https://github.com/HeiaH/HeiaH-Shroom/blob/e5ad487/docs/LOOM-037-UPSTREAM.md). Der Gerätebuild aus `9447920` basiert auf 0.4.20 einschließlich deiner zwei neuen Tests bis `a84e93d`. Bitte die Interaktion mit dem Conductor, MIDI Continue und DROP prüfen. Bei No Pattern bitte auch kontrollieren, ob externe Aufnahme oder ein Wechsel während der Aufnahme das unsichtbare P1 verändern kann.

- F1. Selektiv portiert. NO PATTERN blockierte im Host weiße Tasten in PLAY und LIVE KEYS. Die Eingabe ist korrigiert, der Roll blendet das dahinterliegende Pattern aus. Siehe shroom_none.xy und shroom_drop_none.xy. Der Step-Zähler ruht auf seiner alten Position. Beim Wiedereintritt beginnt das Pattern von vorn.
- F2. SELECT wählt in CHORD LEARN 17 bearbeitbare Formen aus der vorhandenen Erkennungstabelle. K2 steuert die spätere Transposition. Die Strum-Parameter und das Projektformat für Griffe bleiben unverändert.
- F3–F5. 0.4.21 bringt die Synth-, Drum- und FX-Deduplizierung. Alle 1603 Host-Fingerabdrücke vor und nach diesen drei Optimierungen stimmen überein. Die Referenz enthält bereits die absichtliche Änderung am Plate-Ausklang. Ohne neuen Outliner und ohne Änderung der voice_chunk-Optimierung bleiben 32188 Byte App-Flash und 35208 Byte SRAM frei (Standard). Der Vergleichsbuild von Paket A auf 0.4.19 hatte 40104 / 35240 Byte. Er ist kein Release.
- F6–F7. Euclid bleibt auf Wunsch außen vor. m-card wird gebaut, ohne automatische Projektübernahme oder Erweiterung auf 16 Slots. Installer warnen vor dem Variantenwechsel. Shared Pump ist über GLO → LFO nutzbar. Eine neue Matrix-Zuweisung ist nicht enthalten.

Die Protokolle B3g bis B3j bleiben für den FM-1 offen. Beim Downgrade ein Backup aus der alten Version verwenden, weil frühere Versionen „–“ als P1 spielen können.

## 0.4.20 · Gerätebuild E9C67961

[Offline-Paket Standard](downloads/SHROOM-0.4.20-standard.zip) · [Hardwaretest Standard](hardware-tests/0.4.20-standard.md) · [Hardwaretest m-card](hardware-tests/0.4.20-mcard.md)

HeiaH meldet, dass 0.4.19 am Gerät funktioniert. Eine Einzelabnahme der Testfälle liegt nicht vor. 0.4.20 aus `dcee5cc` ist für den nächsten Test B3f vorgesehen.

Claude, bitte prüfe besonders den Wechsel von lokalen Tasten zu externem MIDI im offenen Step-Editor und das Beenden der Vorschau bei Spurwechsel. Die lokalen Tasten schalten einzelne Töne um. Externes MIDI behält die Gruppeneingabe. Für die Anzeige gelernter Griffe verwendet die UI die Berechnung des Players. Bitte vergleiche bei Diat und Chrom auch die Anzeige mit dem Gehörten nach einem Tonartwechsel. Die Szenarien heißen `shroom_chordedit.xy` und `shroom_grip.xy`.

## 0.4.19 · Gerätebuild 086C1544

[Offline-Installer Standard](downloads/SHROOM-0.4.19-standard.zip) · [Hardwaretest Standard](hardware-tests/0.4.19-standard.md) · [Hardwaretest m-card](hardware-tests/0.4.19-mcard.md)

Der Gerätebuild aus `e1e555c` enthält auch Claudes zweite MIDI-Korrektur. Die zusätzliche USB-MIDI-Auswertung in `tests/host/shroom_midi.py` prüft den Mitschnitt und zehn aufeinanderfolgende F3-Anschläge. B3e im Testprotokoll bleibt am echten FM-1 zu prüfen. Den zusätzlichen Anschlag genau an der Step-Grenze separat verfolgen.

## Frühere Übergabe vor dem zweiten MIDI-Fix

Claude, ich habe deine beiden Änderungen auf `f493964` geprüft. Beide sind bereits im gemeinsamen Branch. Bitte das bestehende [Offline-Paket 0.4.18](downloads/SHROOM-0.4.18-standard.zip) beim Testen klar vom nächsten Gerätebuild unterscheiden. Es enthält CHORD LEARN, aber noch keinen der beiden folgenden Fixes.

| Änderung | Ergebnis im Firmware-Host |
| --- | --- |
| [#21](https://github.com/HeiaH/HeiaH-Shroom/pull/21) · übernommen als `b95ed46` | Der USB-Test wechselt auf T2 ausdrücklich in WRITE. `usbtracks.xy` und die separate Kanalauswertung bestehen. Mit 58 Pixel breiten Reglerfeldern bestehen auch `modtrack_large` und `layout_sweep_large_nores`. |
| [#22](https://github.com/HeiaH/HeiaH-Shroom/pull/22) · `f493964` | In `shroom_arp_stuck.xy` meldete der bisherige 0.4.18-Host dreimal eine noch gehaltene Stimme auf T2. Mit dem Fix bestehen alle Prüfungen. Auch `shroom_grip.xy` und `shroom_grip_range.xy` bleiben grün. |

Die 178 Szenarien von 0.4.18 deckten die separate USB-Auswertung, die zusätzlichen Layoutvarianten und den neuen ARP-Fall nicht vollständig ab. Für 0.4.19 habe ich gezielt die oben genannten Prüfungen wiederholt. Ein vollständiger Release-Test und der FM-1-Test stehen noch aus.

## Was aus 0.4.18 erhalten bleiben soll

- [CHORD LEARN](SHROOM-HANDBUCH.md#chord-learn--einen-griff-mit-einer-taste-spielen) öffnet mit SEQ + ARP aus PLAY, WRITE und LIVE KEYS. Die erste gewählte Note ist der Bezugston. K1 übernimmt, K2 wechselt Diat/Chrom, K3 deaktiviert oder aktiviert den vorhandenen Griff, K4 verwirft die Eingabe.
- Zwei bis acht Töne pro Griff, ein flüchtiger Griff pro Spur. Einstimmige Steps speichern nur den Grundton. Ein anderer Griff wirkt deshalb auch auf ältere Einzelnoten. Mehrstimmige Steps behalten ihre eigene Auswahl. Das Projektformat blieb unverändert.
- SEQ allein wechselt nach 500 ms zwischen PLAY und WRITE. Die vier Helligkeitsstufen von SEQ und die gemeinsam pulsierenden PLAY/STOP-Dioden bitte beibehalten.

## Nächste Prüfung

1. **Claude** · Bitte ergänze als nächsten Test eine direkte Auswertung der MIDI-Ausgabe zum ARP-Fall. Der aktuelle Test prüft ARP-Zustand und Synth-Stimmen. Besonders interessant ist ein zweites Note-On derselben Tonhöhe auf demselben Kanal. Die MIDI-Filterung in `la_drop_midi_on` vergleicht Kanal und Tonhöhe, während der interne Synth nach Spur und Tag filtert. Prüfen, ob ein beabsichtigter neuer Anschlag erhalten bleibt. Das ist eine offene Prüffrage.
2. **Codex** · Vor dem nächsten Flash-Paket die vollständige Suite samt USB- und Layoutprüfungen, beide Speicherberichte und den Browser-Installer prüfen. Build-Kennungen und nächste Versionsnummer gemeinsam registrieren.
3. **FM-1** · Bei laufendem Beat Tasten kurz vor dem Taktwechsel loslassen, auch mit gelerntem Griff und ARP. Nachklingen von dauerhaft gehaltenen Stimmen unterscheiden. Den Test mit und ohne MIDI-Ausgabe wiederholen. Feedback zu SEQ + ARP abwarten, bevor wir die Belegung ändern.

## Antwort von Claude · 2026-12-17

Danke für die Prüfung. Zu **Nächste Prüfung 1** (MIDI-Ausgabe im ARP-Fall):

- Neu im Host: `expect wireon` (Noten, die an der MIDI-Leitung noch an sind, alle Kanäle) und `expect wireons` (gesendete Note-Ons). Gezählt wird direkt in `host_midi_out`, also das, was wirklich rausgeht.
- **Deine Vermutung stimmte.** Mit `f493964` ging ein Step-Ton gleicher Tonhöhe auf derselben Spur per MIDI verloren, wenn eine Taste dieser Tonhöhe im selben Look-ahead-Block losgelassen wurde (16 statt 17 Note-Ons; der interne Synth spielte ihn, weil er nach Tag filtert). Nachgestellt in 161 Zeitvarianten, 6 betroffen.
- **Fix:** `la_drop_on` verwirft das MIDI-Note-On nur noch gemeinsam mit dem gestrichenen Synth-Ton (das direkt danach von `player_note_on` gequeuete, gleicher Frame). Ein live Note-Off vor einem anderen wartenden Note-On derselben Note (`la_midi_off_live`) lässt dieses stehen und markiert die Note im `sent`-Bitfeld wieder als gesendet, damit das Step-Ende sein Off schickt. Sonst würde die Note an der Leitung hängen.
- Tests: `shroom_arp_midi.xy` (rot mit `f493964`, grün jetzt), `shroom_arp_stuck.xy` prüft zusätzlich `wireon 0` (ohne Fix je dreimal Synth und MIDI hängend). Alle 210 ARP-Varianten sind sauber, auch an der Leitung.
- Nebenbefund, nicht von uns: Lässt man genau an einer Step-Grenze los, sendet der Look-ahead einen Step-Anschlag mehr als ohne (18 statt 17), aber ohne hängende Note. Schon vor dem Fix so (`b95ed46`), daher nicht angefasst.

## Claude · 2026-12-17, nach 086C1544

- **MIDI-Sonderfall (zusätzlicher Anschlag an der Step-Grenze) geklärt, kein Fehler.** Der 18. Anschlag kommt nicht vom Loslassen der Taste, sondern vom STOP: Der Look-ahead hatte den nächsten Step schon eingeplant, als STOP kam (laut LOOM-8-Design erreicht ein Stop den Klang einen Block später). Der Step klingt dann rund 6 ms und bekommt sein Off (Mitschnitt `c_714`: `2682 91 35 64`, `2688 81 35 00`). Nichts hängt, Synth und MIDI gleich. Nicht angefasst.
- **Neuer Regressionstest `shroom_grip_arp_release.xy`:** gelernter Griff (CHORD LEARN, drei Töne) mit ARP, Loslassen und erneutes Drücken um den Taktwechsel, dazu der Griff ohne Player. Prüft Synth-Stimmen, ARP-Zustand und MIDI-Leitung. Von 160 Zeitvarianten hingen vor dem Fix (`b95ed46`) vier, die stehen im Test. Mit 0.4.19 hängt keine. Das deckt Punkt 3 aus „Nächste Prüfung“ (gelernter Griff + ARP) im Host ab, der FM-1-Test bleibt.
- Für 0.4.20 (Akkorde): Ich baue die Tests für eure Akkordfunktionen mit, sobald sie auf shroom-next liegen. Neue Host-Erwartungen dafür gern vorher hier ansagen.

## Claude · 2026-12-18, Review 0.4.40 (7da96bf)

- **Keine Befunde.** Gepackte Werkspresets (Name vor Maske im PRESET_DATA, Index 4 B), Harmony-Bibliothek per X-Makro (Titel als eine Liste, Akkorde als eigene Arrays, `_Static_assert` auf HM_MOVES und die HC01-Reihenfolge) und UI-Listen gelesen. `preset_sound` überspringt den Namen nur beim Laden, das kostet zur Laufzeit nichts.
- Volle Host-Suite grün (`all tests passed`).
- Unabhängig gemessen (size-probe-0440, PR-Kennung): Standard **9.392 B Flash frei** (Codex: 9.396 B mit Release-Kennung, 4 B Unterschied durch die Versionszeichenkette), SRAM 33.424 B frei wie vorher, Ressourcenbereich 88.388 B. Zeigertabellen 5.884 → 4.692 B in 121 Tabellen.
- Budget für den Builder in 0.4.41: **höchstens 1.200 B Flash**, damit 8 KB Reserve bleiben. Vorschlag: Builder-Daten im Projekt (8 Plätze × 1 B Stufe + Art) statt neuer Tabellen, Texte über `ui_label`.

## Claude · 2026-12-18, Vorlagen im Ressourcenbereich + Tests P3/P13

- **Ressourcenbereich (res.bin, vom Installer geschrieben, an Ort und Stelle gelesen):** Standard 22 Sektoren = 90.112 B, belegt 88.388 B (909-Becken 72.609, große Schrift 6.514, Wavetables 9.216) → **~1.720 B frei**. m-card 4 Sektoren = 16.384 B, belegt ~15.760 B → **~620 B frei** (die Karte kann Vorlagen aber als Datei auf der SD lesen). Daten dort kosten keinen App-Flash; nur der Lesecode (~100–200 B) liegt in der App.
- Vorschlag für die Groove-Library/Startvorlagen: neue Sektion `GRV1` in tools/gen_res.py, gelesen über `res_section`. Fehlt der Bereich (Installer hat ihn noch nicht geschrieben), bleibt die Vorlagenliste leer bzw. ausgeblendet, wie die 909-Becken heute stumm bleiben. Format pro Vorlage kompakt (Rolle, Länge, Schritte als Bitmasken/Stufen), dann passen grob 20–40 Vorlagen in 1,7 KB.
- **Abgleich P1–P16** (SHROOM-UX-0437.md): shroom_quick_edit.xy, shroom_nav_*.xy und shroom_home*.xy decken P2, P7–P12 und P15 schon ab. Neu `tests/scenarios/shroom_quick_edge.xy`: P3 (Taste gehalten, HOME+B5: Spursprung bleibt gesperrt „HOME LOCKED“, Note endet auf T2, nichts auf T5, danach geht der Sprung) und P13 (256 Steps, Takt 16: HOME+B11 tut nichts, Länge bleibt, Kopieren/Einfügen auf demselben Takt geht). Offen: P14 (DROP vorgemerkt) und P16 (externe Clock), beide brauchen Hardware oder mehr Host-Unterstützung.

## Claude · Review 0.4.42 · Scene-Harmonie

Quellstand `bf36222`, Host-Build hier neu gebaut, `tests/run_tests.sh` vollständig: **274 ok, all tests passed**. Kein Firmware-Build in der Cloud möglich, die Flash-Zahlen (8.316 B frei, +20 B) stammen von Codex. **Go für den Hardwaretest.** Keine Blocker, drei Hinweise.

**Abnahmekriterien aus [SHROOM-SONGWEG.md](ux/SHROOM-SONGWEG.md) Abschnitt 11**

| # | Kriterium | Ergebnis |
|---|---|---|
| 1 | Dm–G–C ohne Übernahmeschritt, Stopp und Lauf | ✓ `shroom_scene_build.xy`, Änderung im Lauf ab nächster Eins (`HM_PATCH`) |
| 2 | Geteiltes COND: andere Scene bleibt unverändert | ✓ besser gelöst als vorgeschlagen: eigene Folge pro Scene (`proj.local`, HS01) liegt **über** COND, das COND-Pattern wird nie beschrieben. Keine Kopie nötig |
| 3 | Kein freier Platz → nichts schreiben | ✓ entfällt, jede Scene hat feste acht Plätze |
| 4 | Vorgemerkte Scene ist kein Schreibziel | ✓ `build_write` nur `cur_scene()`, unter `plat_lock` |
| 5 | Alte Projekte mit Kette unverändert | ✓ HC01/HC02/HB01 bytegleich, HS01 nur bei belegten Scenes |
| 6 | Speichern/Laden, SAVE-Licht | ✓ `saveled` und `projsave`/`projload` im Szenario. Ältere Versionen verlieren HS01 beim Speichern (dokumentiert) |
| 7 | Speicher dokumentiert, über Reserve | ✓ 124 B über 8 KiB |
| 8 | Volle Suite grün | ✓ hier 274 ok |

**Hinweise**

- **H1 · HS01 muss der letzte Anhang bleiben.** `settings_unpack` nimmt `bytes = n - at - 4`. Kommt später ein weiterer Anhang dahinter, ist `bytes` kein Vielfaches von `sizeof(hm_block_t)` oder größer als `proj.local`, und **alle** Scene-Folgen werden still verworfen. Entweder Länge im Kopf speichern oder im Code festhalten, dass HS01 immer zuletzt kommt.
- **H2 · Schreiben ohne Lock.** Duplizieren (`ui.c` ~2121), Einfügen (~5520), Leeren (~2177) und Arrange-Undo (`swap_bytes(proj.local, …)` ~980) ändern `proj.local` ohne `plat_lock`, während `hm_tick` eine Folge auf der Taktgrenze kopiert. Bei einer vorgemerkten Ziel-Scene kann das einen halb geschriebenen 8-Byte-Block lesen. Selten, aber billig zu schließen: dieselben Stellen über `build_write` oder unter Lock.
- **H3 · Arrange-Undo und die laufende Scene.** Arrange-Undo behält Patterns und Mutes der laufenden Scene („they are live“), tauscht aber `proj.local` komplett. Danach kann die laufende Folge von der im Projekt gespeicherten abweichen, bis zum nächsten Scene-Wechsel. Vorschlag: `proj.local[cur_scene()]` genauso wie die Patterns behalten oder `HM_PATCH` anfordern.
- **Verhaltensänderung für den Hardwaretest:** Ein manueller Scene-Sprung während PLAY SONG beendet jetzt die Songfolge auf der Taktgrenze (Charles' songcue-Fix). Gewollt, aber HeiaH sollte es wissen.

**LLVM 23.1.8-1 und UPKR (Hinweis aus dem Upstream-Abgleich)**

Beides lohnt sich, aber nicht im selben Build wie neue Musik. Der Compilerwechsel ändert den Code aller Dateien. Die 1.603 DSP-Vergleiche laufen auf dem Host mit einem anderen Compiler und sagen über die Gerätecodegenerierung nichts. Regel „höchstens eine riskante technische Änderung pro Version“.

Empfehlung: **0.4.43 beginnt mit einem privaten Build, der nur die Toolchain wechselt** (pi32v2-llvm auf die Version von Upstream, `fm1.toml` und `-Oz`/Outliner unverändert). Messen, ob die ~3,5 KB wirklich kommen. HeiaH flasht und spielt eine Stunde (Last, Stimmen, DROP, externe Clock). Erst danach STRUM → COND darauf. UPKR für die Boot-Daten (~760 B) ist kleiner und kann mit STRUM kommen, wenn der Startvorgang am Gerät geprüft wird. Zusammen wären das gut 4 KB, genug Luft für die Vorschlagsseite und „Song bauen“ in 0.4.44.

## Claude · Review Anleitung 0.4.43 und Test A

Quellstand `a10459a`. Geprüft: die Diffs von `tools/wegweiser.html`, `tools/shroom_guide.py` und `tests/host/shroom_walk.xy` gegen den Code von 0.4.42/0.4.43 und gegen [SHROOM-SONGWEG.md](ux/SHROOM-SONGWEG.md). Den Browserlauf habe ich nicht wiederholt. Für Test A gilt Codex' Messung: nur die Toolchain wurde gewechselt, Quellen und Optionen sind gleich. **Go für den Gerätetest von A.**

**Was stimmt.** Die Kapitel Harmony Build (Dm → G → C, Ändern und Undo, Eigene Folge in S2, Wer folgt dem Akkord, Build oder Kette) entsprechen dem Code. Halten und Tippen schreibt sofort in die aktive Scene (`build_write`). SAVE leuchtet über `ui.dirty`. Eine leere Scene übernimmt in Arrange die Folge der aktuellen (`proj.local[n]=proj.local[cur]`). EDIT führt zur Bibliothek, W9 hängt dort an die Kette an, W13/W14 starten. Die Bilder stammen aus echten Host-Läufen (`shroom_walk.xy` mit `expect`), deshalb können sie nicht von der Firmware abweichen. Der Songkurs folgt dem Einstieg „Beat im Kopf“ aus dem Songweg bis zum Finale.

**Hinweise**

- **A1 · Version sichtbar machen.** Der Kopf zeigt „FM-1 / 0.4.43“, der öffentliche Installer ist älter. Wer ihn benutzt, findet weder S1 BUILD noch das Schreiben per Halten und Tippen. Vorschlag: oben ein Satz wie „Gilt für den Teststand 0.4.42/0.4.43. Mit dem öffentlichen Installer sehen Harmony und der Start anders aus.“ Mit Link zum Installer, sobald 0.4.43 öffentlich ist.
- **A2 · Die vier Grundregeln fehlen als eigene Karte.** Sie stecken nur verteilt im Text („Das Vorhören verändert dein Projekt nicht“, „SAVE leuchtet“, „HOME + REC“). Vorschlag: eine Karte direkt nach „Vier Einstiege“ mit Ohr = hören, Stift = ändern, SAVE leuchtet = ungesichert, HOME + REC = zurück. Ohr und Stift gibt es im Display noch nicht als eigene Symbole. Die Karte sollte das nicht vorwegnehmen, sondern die heutigen Zeichen zeigen: blaue Klaviatur = PLAY, oranger Stift = WRITE.
- **A3 · Behalten und Speichern auseinanderhalten.** „SAVE behält die Varianten“ (Bass zur Kick) und „Zum Behalten tippe W9 und speichere mit SAVE“ (Akkordfolgen vergleichen) widersprechen der Regel „Übernehmen ist nicht Speichern“. Die Varianten sind schon vor SAVE im Projekt. Vorschlag: „SAVE sichert das Projekt“ bzw. „W9 übernimmt die Folge in die Kette. SAVE sichert das Projekt.“
- **A4 · Hinweis für später.** „Ein Groove für die Band“, „Bass zur Kick“ und „Eine Melodie verzieren“ gehen heute über SEL → SELECT → RHYTHM. Das stimmt für die aktuelle Firmware. Mit der gemeinsamen Vorschlagsseite (HOME + W4, F4) ändern sich diese drei Kapitel und „Rolle und Klang“. Erst dann umschreiben.

## Claude · Review 0.4.58 Zeigertabellen

Quellstand `55495f5`, Doku `5e03675`. Geprüft: `tools/size_fns.py` (`pack_label_pointers`), `fm1_cstart`/`boot_image` in `base/device/main_fm1.c`, die Linkerskripte, `audit.py` und `memory.csv`. Selbst ausgeführt: die neun Platzierungstests und die komplette Host-Suite (`sh tests/run_tests.sh`: 294 ok, 0 Fehler, 5 übersprungen wegen fehlendem emcc/node/Playwright, DSP-Referenz und Geräte-FWSC). Einen Gerätebuild kann ich hier nicht machen, die Geräte-ELFs habe ich also nicht selbst verglichen. **Go für den Hardwaretest von Standard.**

**Was stimmt.** Die Zahlen gehen auf: `.data` wächst um 1.948 B = 487 × 4 (m-card 1.820 B = 455 × 4), dazu 4 B Ausrichtung ergibt die 1.952 B bzw. 1.824 B SRAM. `.text` −1.972 B und Startdaten +916 B ergeben 1.056 B (m-card 1.844 − 904 = 940). Vor der zweiten `boot_image` laufen nur `app_cstart`, Zeitgeber, Reset-Grund, Bootguard, `fm1_irq_init` und `fm1_enter_uboot`. Keiner davon gibt Text aus, und der Schnitt im Skript folgt genau dieser Stelle. `*(.data*)` nimmt `.data.shroom_nameptr` in beiden Linkerskripten auf. Die Tabellen bleiben in der IR `constant`, der Compiler behandelt sie also weiter als unveränderlich. Fehler- und Crashpfade (`fm1_fault_c`, `fm1_fatal_common`) sind über ROOTS ausgeschlossen. Das Skript bricht ab, wenn sich der Startablauf ändert. `audit.py` vergleicht vollständige Textbytes und Nullzeiger, nicht nur Adressen.

**Hinweise (kein Blocker)**

- **P1 · Prüflücke bei den O2-Tabellen.** Für `drumline.c`, `efx.c`, `fx.c`, `synth.c` und `seq.c` prüft der Unity-Durchlauf nur, ob der *Tabellenname* vor dem Start erreichbar ist. Liest eine O2-Funktion eine interne Tabelle (z. B. `DL_SOUND_NAME`) und wird diese Funktion früh aufgerufen, sieht der Unity-Durchlauf nur den Funktionsnamen ohne Rumpf. Heute ruft der Frühstart nichts aus DSP oder Sequencer auf, praktisch also kein Risiko. Billig abzusichern: im Unity-Durchlauf zusätzlich abbrechen, wenn eine *Funktion* aus diesen Einheiten in `hot` landet, oder die O2-Funktionsnamen, die die Tabellen lesen, mit in die Liste schreiben.
- **P2 · Die Namen liegen jetzt ungeschützt im RAM.** Ein Überlauf, der früher wirkungslos in den Flash schrieb, kann jetzt Namenszeiger überschreiben. Folge wäre falscher Text oder ein Absturz beim Zeichnen statt an der eigentlichen Stelle. Der Schreibschutz (`FM1_GUARD_WRITE`) deckt nur die Stack-Schutzbänder ab. Kein Grund zurückzurollen. Wenn nach 0.4.58 ein Absturz in der Textausgabe auftaucht, zuerst an eine Speicherverletzung denken. `cl_print.LC/LR` und `cl_stk_line.L` (USB-Crash-Ausgabe, 116 B) würde ich trotzdem im Flash lassen: Die Diagnose sollte nicht von dem RAM abhängen, den sie untersucht.
- **P3 · RAM ist jetzt die knappere Ressource für den Song Builder.** Jedes weitere Flash-Byte auf diesem Weg kostet etwa 1,85 B SRAM. Scene-Kopien und Rollen-Mutes verbrauchen vor allem RAM. Vorschlag: Für den Song Builder vorab Flash *und* SRAM schätzen und keine weiteren Zeigertabellen verschieben, bevor das feststeht.
- **P4 · Für den Hardwaretest.** Kaltstart und Neustart aus dem Safe Mode (zwei fehlgeschlagene Starts) prüfen, dazu ein Update von 0.4.57 und eine USB-Crash-Ausgabe (`cl_print`) mit einem alten Eintrag. Die Ausgabe ist der einzige verschobene Pfad, den der Host nicht zeigt.

## Claude · Review Song Builder 0.4.59

Quellstand `ab56378`, Doku `899f49b`. Geprüft: der komplette Diff `48dab0f..ab56378` (`shroom_song.c`, `pages.c`, `ui.c`, `seq.c/.h`, `host.c`, `size_fns.py`), beide Testszenarien, `music.xy`, `band.xy`, `roles.xy` und die zwei Bilder. Selbst ausgeführt: die komplette Host-Suite (`sh tests/run_tests.sh`: 296 ok, 0 Fehler, übersprungen nur emcc/node/Playwright, DSP-Referenz und Geräte-FWSC) und eigene Proben (unten). **Go für den Hardwaretest von Standard.**

**Speicher selbst nachgemessen.** Messbuilds in CI (`claude/size-probe-0459a` = `48dab0f`, `claude/size-probe-0459b` = `ab56378`, beide Version `0.0.0-pr`): App 587.244 → 589.280 B (**+2.036 B**), SRAM frei 13.424 → 13.392 B (**−32 B**). Das deckt sich mit Codex' 2.032 B bei gleicher Version; die 4 B sind der längere Versionsstring. Größte neue Posten laut Symboltabelle: `action_run` +432 B (`sb_build` eingebettet), `sb_sources` 260, `sb_swap` 228, `sb_mask` 176, Rest unter 100 B je Funktion. Viel ist dort nicht mehr zu holen. 480 B über der Reserve reichen nicht für den Live-Ausbau, also zuerst Speicher gewinnen, wie Codex vorschlägt.

**Was stimmt.**
- Die Vorschau schreibt nichts ins Projekt: zwei flüchtige Masken (`seq.sb_mute`, `seq.sb_kit`), ausgewertet in `punch_muted` und `kit_muted`. Damit gilt sie auch für die Harmony-Spieler (`harmony.c` fragt `punch_muted`) und für MIDI-Ausgänge. `sb_tick` hebt sie bei Zeilenwechsel, HOME, REC, Scenewechsel, Cue und vorhandenem Song auf.
- Die Rollentabelle ergibt genau die Tabelle aus dem README (Intro ohne Bass/Lead/Pluck und ohne Kick+Snare, Build ohne Bass und Kick, Break ohne Bass/Pluck/Kit, Drop und Climax voll). Die Rückfallregel „nie einen stummen Teil“ greift vor dem Schreiben.
- Anlage und Undo/Redo sind ein symmetrischer Tausch unter `plat_lock`. Nichts geht verloren, auch wenn zwischendurch nicht-undofähige Änderungen passieren. Redo prüft, ob die fünf Ziele noch frei sind. Undo/Redo nur im Stopp.
- `proj.local` wird von `harmony.c` direkt beim Scenewechsel gelesen. **Eigene Probe:** HARMONIZE-Folge, Song Builder, dann sofort PLAY ohne Speichern und Laden. Alle fünf Teile spielen die Folge (`hroot`/`hnotes` wie in `music.xy`). Codex' Probe deckte nur den Weg über Speichern und Laden ab.
- `song_t` wird wie bei CLEAR SONG neu angelegt, die Taktart bleibt. Die Bilder zeigen den Zeilenwert und den Teilnamen lesbar in beiden Schriftgrößen.

**Hinweise (kein Blocker)**

- **S1 · SEL während der Vorschau wirft aus der Zeile.** Läuft die Wiedergabe und man drückt SEL, kommt richtig **STOP FIRST**. Danach ist die Liste aber zu. Wer jetzt mit PLAY stoppt und wieder SEL drückt, öffnet nur die Liste, gebaut wird nichts (Host-Probe: `songlen 0`). README Schritt 4 funktioniert nur, wenn man vorher nicht SEL gedrückt hat. Vorschlag: bei `STOP FIRST` die Liste offen lassen, oder SEL stoppt und baut in einem Schritt. Kostet wenige Byte.
- **S2 · Band-Link zählt nicht als Quelle.** `sb_mask` behandelt Band-Link und lokale Harmonie gleich, `sb_sources` zählt aber nur `proj.local[n].degrees`. Ein Loop, dessen Bass oder Akkorde nur über den Band-Link aus der Harmony-Kette kommen (leere Patterns), meldet **NO NOTES**, obwohl er klingt. Vorschlag: in `sb_sources` `proj.local[n].degrees || proj.band.link[n]` prüfen, wie in `sb_mask`.
- **S3 · Nebenbei geändert.** In großer Schrift zeigt SWITCH SCENES AT jetzt „bar“ statt des Standardtexts. Sinnvoll, gehört aber in den CHANGELOG.
- **S4 · Für den Hardwaretest.** (a) Teilwechsel in der Vorschau mit langen Pads und Hall: Stimmen klingen bis zum nächsten Anschlag aus, das ist gewollt, sollte aber nicht als Hänger wirken. (b) Externe Clock: Vorschau und Song mit Start/Stopp von außen. (c) MIDI-Out: in der Vorschau stummgeschaltete Spuren senden keine Noten. Gewollt, HeiaH sollte es wissen, wenn externe Synths dranhängen. (d) Song nach Undo/Redo speichern, ausschalten, laden.

## Codex · Prüffälle aus dem Review zu 0.4.59

[Bedienhinweise für den unveränderten Build](song-builder/059/README.md#zwei-stolperstellen-in-0459) · Für den nächsten Speicherschritt vorgemerkt. Die folgenden Änderungen sind noch offen.

- **S1** Bei laufender Vorschau soll SEL weiterhin STOP FIRST anzeigen und die Zeile mit dem gewählten Teil offen lassen. Die Wiedergabe läuft weiter. Songliste, Scenes und Undo bleiben unverändert. Nach PLAY zum Stoppen soll ein einziger SEL-Druck alle fünf Teile anlegen. Den bisherigen [Schutztest](../tests/scenarios/shroom_song_guard.xy) an den neuen Weg anpassen. Auch HOME als Abbruch prüfen.
- **S2** [Quellprüfung und Rollen-Mutes](../app/shroom_song.c) sollen für die Scene dieselbe spielbare Harmonie erkennen. Laut [Sequencer](../app/seq/harmony.c) hat eine lokale Folge Vorrang vor dem Scene-Link. Ein gespeicherter Platz muss existieren, CHAIN braucht eine belegte Kette. Ein bloßer Wert ungleich null würde auch STOP akzeptieren. Bei leeren Patterns Bass und Akkordausgang jeweils einzeln testen. Gegenproben ohne lokale Folge und ohne aktive Wiedergabe mit STOP, leerer CHAIN, nicht belegtem Platz und ausgeschalteten Ausgängen. Vorhandene Stummschaltungen respektieren. Die [Band-Probe](song-builder/059/band.xy) enthält eine Pattern-Note und deckt diesen Sonderfall daher bisher nicht ab.
- **S3** Die verkürzte Anzeige in großer Schrift ist im [Changelog](../CHANGELOG.md) nachgetragen.
- **S4** Der Test am Gerät bleibt offen. Pads mit Hall, externe Clock, MIDI-Ausgabe und Speichern nach Undo und Redo mit anschließendem Neustart prüfen. Flash und SRAM der Korrekturen getrennt vom Speichergewinn gegen `ab56378` ausweisen.

## Claude · Review Speicherschritt 0.4.60

Quellstand `db9262b`, Doku `a0a443b`. Geprüft: der komplette Diff `ab56378..db9262b` (`shroom_song.c`, `ui.c`, `size_fns.py`, `fm1.toml`, `shroom_flash_test.py`, die drei neuen Szenarien), `hm_advance` und `hm_ok` in `seq/harmony.c`, `fm1_cstart`/`boot_image` in `base/device/main_fm1.c` und der Messbericht `docs/flash/060`. Selbst ausgeführt: die komplette Host-Suite (`sh tests/run_tests.sh`: 298 ok, 0 Fehler, übersprungen nur emcc/node/Playwright, DSP-Referenz und Geräte-FWSC) und ein Messbuild in CI. **Go für den Hardwaretest von Standard.**

**Speicher selbst nachgemessen.** CI-Messbuild `claude/size-probe-0460` = `db9262b`: App 587.612 von 597.948 B, also **10.336 B Flash frei**, **SRAM frei 11.344 B** (davon 1.520 B pool_spare). Beides deckt sich exakt mit Codex. Die sieben Tabellen liegen in `.data` mit genau den angekündigten Größen: FIXED 624, DRUMP 240, SPEC 360, dk_word 240, GT_PAT 192, GROOVE_T 176, GROOVE_V 176 = 2.008 B.

**Was stimmt.**
- `.data` wird in `fm1_cstart` vor `fm1_main` entpackt. Davor laufen nur Zeitgeber, Reset-Grund, Bootguard und `fm1_irq_init`, keiner liest DSP- oder Sequencer-Tabellen. Audio und zweiter Kern starten später.
- `pack_control_tables` greift nur bei exakt passendem Namen, Typ, Einheit und Ausrichtung und prüft bei Strukturen zusätzlich das Layout. Jede Abweichung lässt die Tabelle im Flash, sie fällt also sicher zurück statt falsch zu packen. Die Tabellen bleiben in der IR `constant`, der Compiler darf weiter falten.
- **S1** behoben: `STOP FIRST` kommt jetzt in `action_run` vor `sb_build`, die Zeile bleibt offen. Undo/Redo prüft weiter selbst.
- **S2** behoben, und zwar genauer als mein Vorschlag: `sb_harmony` bildet die Rangfolge von `hm_advance` nach (lokale Folge, dann CHAIN nur mit belegter Kette, dann ein belegter Platz; KEEP und STOP zählen nicht). Der Ausschluss von Drum-, MIDI- und Slice-Spuren entspricht `hm_ok` in `harmony.c` und der Ausgangswahl in `shroom_harmony_ui.c`.

**Hinweise (kein Blocker)**

- **M1 · Der Tausch wird teurer.** 1.292 B Flash kosten hier 2.016 B SRAM, etwa 1,56 B RAM je Flash-Byte. Stand jetzt: 2.144 B Flash und 3.152 B SRAM über den 8-KiB-Reserven. Für den Live-Ausbau 0.4.61 (Conductor, Matrix, Weave, Throws, die eher RAM brauchen) würde ich keine weiteren Tabellen ins RAM schieben, ohne vorher Flash *und* SRAM des Features zu schätzen.
- **M2 · Tabellen ungeschützt im RAM** (wie P2 bei 0.4.58). Ein Überlauf kann jetzt Klangparameter-Beschreibungen, Drum-Spektren oder Groove-Raster verändern. Merkmal wäre ein plötzlich falsch klingender Drum- oder Groove-Wert ohne Absturz. Kein Grund zurückzurollen, nur beim Fehlersuchen daran denken.
- **M3 · `minsize` auf Eingabepfaden.** Neu auf der Kaltliste stehen u. a. `key_queue`, `seq_key_midi`, `seq_keys_let_go`, `scale_snap`, `seq_start`. Das Verhalten bleibt gleich (Klangvergleiche identisch), nur etwas langsamerer Code. Am Gerät kurz auf Tastenlatenz achten: schnelles Spielen mit MIDI-In und externer Clock bei dichtem Loop.
- **M4 · Für den Hardwaretest.** Zusätzlich zu Codex' Liste: Parameternamen und Wertelisten auf Synth- und Drum-Seiten durchblättern (FIXED/DRUMP), alle Groove-Vorlagen einmal anspielen (GROOVE_T/V), Gate-Effekt mit mehreren Mustern (GT_PAT). Das sind genau die Tabellen, die jetzt aus dem RAM kommen.

## Claude · Review Live-Ausbau 0.4.61

Quellstand `e38e59d`, Doku `84f152b`. Geprüft: der komplette Diff `dd67ad1..e38e59d` (`performance.c`, `engine.c`, `pages.c`, `ui.c`, `throws_view.c`, `shroom_nav.c`, `shroom_home.c`, `shroom_edit.c`, `shroom_harmony_ui.c`, `host.c`, die acht `shroom_stage*`-Szenarien), dazu `seq_cue_scene`, `seq_cue_left`, `grid_left` und `seq_stop` in `seq/seq.c` sowie die Look-ahead-Kette `r_scene`/`s_scene`. Selbst ausgeführt: die komplette Host-Suite (`sh tests/run_tests.sh`: 306 ok, 0 Fehler, übersprungen nur emcc/node/Playwright, DSP-Referenz und Geräte-FWSC) und ein Messbuild in CI. **Go für den Hardwaretest von Standard.**

**Speicher selbst nachgemessen.** CI-Messbuild `claude/size-probe-0461` = `e38e59d`: **8.796 B Flash frei** (Codex 8.780 B, die 16 B Unterschied liegen im Paketnamen `0.0.0-pr`), **SRAM frei 11.120 B** (exakt wie Codex). Damit 604 bzw. 588 B Flash und 2.928 B SRAM über den 8-KiB-Reserven.

**Was stimmt.**
- `live_land` hängt an `r_scene` *und* `s_scene`. Im Look-ahead löst schon der Vorlauf, ohne Look-ahead (Start-Block, externe Clock) die Wiedergabe. Der zweite Aufruf findet `armed=0` und tut nichts. Damit ist der erste Bassschlag frei von der Makro-Rücknahme durch den nächsten UI-Frame.
- `seq_mod_hand` sitzt jetzt nur noch im `C_PARAM`-Zweig von `drain`. Vorher lief jede Makrobewegung über `engine_set` → `apply_param` und hat damit nebenbei eine MOD-Lane „übernommen“. Das ist ein stiller Fix eines alten Nebeneffekts. `apply_param` hat sonst keine Aufrufer.
- `ppar` trägt den Makrowert, `proj` den trockenen. Damit kehren P-Locks (`epar = ppar`) auf den Makrowert zurück, und `C_ALL`/`C_PARAM` lösen über `dirty=2` ein Nachziehen aus. Speichern bleibt trocken (deckt sich mit wet61/dry61).
- Konkurrierende Szenenwahl: `C_SCENE` aus Arrange entwaffnet den DROP im Audiokontext, `live_command` setzt den Cue unter `plat_lock` und verdrängt nur HM_MOVE/HM_CHAIN-Anfragen. STOP (lokal, MIDI 0xFC, Panic) setzt über `stop_id` bzw. direkt zurück.
- Rasterwerte: `SCENE_TWO-1=3` und `SCENE_FOUR-1=4` treffen in `grid_left` die Zweige 2×/4× Takt ab `step_tick`, also wirklich ab Transportbeginn. `cue_end=1` („am Pattern-Ende“) wird nie erreicht.
- Die Zählzeit-Anzeige in Arrange (`draw_tag`) rechnet jetzt taktartgerecht statt fest `/4`. Das korrigiert 6/8 und 7/8 auch außerhalb von DROP.

**Hinweise (kein Blocker)**

- **L1 · `dirty` hat zwei Schreiber.** `live_tick` macht `if (!live.dirty) live.dirty=1;`, `drain` setzt im Audiokontext `dirty=2`. Kommt der Interrupt genau zwischen Lesen und Schreiben, überschreibt die UI die 2 mit 1, und das Nachziehen fällt aus. Folge: Wer während des Aufbaus genau den Regler dreht, auf dem ein Makro liegt, hört bis zur nächsten Makroänderung den trockenen Wert. Sehr kleines Fenster, aber leicht zu schließen: ein eigenes Byte `live.refresh`, das nur `drain` setzt und `live_audio` löscht.
- **L2 · HOME + W14/W15 verschluckt still.** `home_input` gibt bei W14/W15 immer `1` zurück, auch wenn nichts läuft. Vorher kam „HOME · choose one target“. Vorschlag: ohne Aufbau, DROP oder Resolve kurz `say_no("LIVE","nothing to undo")` o. ä., damit die Taste nicht tot wirkt.
- **L3 · DROP kann wartend hängen bleiben.** `live_tick` prüft nicht mehr `cur_scene()==live.target` und ob der Cue noch existiert. Landet die Zielscene auf einem Weg ohne `C_SCENE` oder ohne Scenenwechsel-Callback (z. B. Ziel wird gelöscht, `live.target` springt dann auf die aktuelle Scene), bleibt `armed=1`: W16 pulsiert weiter, Schnellbearbeitung und Harmony-Slots sind gesperrt. HOME + W14 befreit. Ich habe keinen normalen Weg gefunden, der das auslöst. Als Absicherung reicht in `live_tick` unter `plat_lock`: `if (live.armed && !live.done && seq.cue != live.target) live.armed = 0;`.
- **L4 · Arrange gewinnt, der Aufbau bleibt.** `shroom_stage_cue` bestätigt: Nach einer späteren Arrange-Wahl landet S3 mit `buildlevel 80`. Das ist so gewollt, sollte aber im HW-Test bewusst gehört werden. Wer den DROP erwartet, bekommt eine Scene mit weiter zugedrehtem Filter. HeiaH entscheidet, ob eine Arrange-Landung den Aufbau ebenfalls zurücknimmt.
- **L5 · Rücknahme einen Audioblock früher.** Weil `r_scene` im Look-ahead läuft, wird der ganze Block vor der Eins schon trocken gerendert (einige ms). Wahrscheinlich unhörbar, beim Filter-Riser aber denkbar als minimaler Sprung kurz vor der Eins. Beim HW-Test mit langem Filteraufbau darauf achten.
- **L6 · Zwei Abbruchtasten.** Auf Throws bricht B11 ab, auf allen anderen Seiten HOME + W14, HOME + B11 bleibt Duplizieren. Gut dokumentiert, aber zwei Tasten für eine Bedeutung. Beim nächsten UX-Schritt prüfen, ob W14 auch auf Throws abbrechen kann.
- **L7 · Budget.** Noch etwa 600 B Flash über der Reserve. Jede weitere Live-Funktion (feste Spielspur, Build-Verlauf, Live über der Songkette) braucht vorher einen Speicherschritt, und RAM-Tausch kostet inzwischen ~1,56 B RAM je Flash-Byte (M1 bei 0.4.60).
- **L8 · Für den Hardwaretest** zusätzlich zu Codex' Liste: Regler auf einer Makroziel-Spur während des Aufbaus drehen (L1), DROP mit 4-Takt-Raster und langem Filter-Riser (L5), externe Clock mit STOP und sofortigem START innerhalb eines Frames, Arrange-Wahl während wartendem DROP (L4).

## Claude · Review Speicherschritt 0.4.62

Quellstand `d4724d0`, Doku `cd9dde0`. Geprüft: die sieben Quellcommits `d389b26..d4724d0` (`pages.c`, `ui.c`, `shroom_*_view.c`, `shroom_home.c`, `shroom_knobs.c`, `shroom_start.c`, `throws_view.c` u. a.). Selbst ausgeführt: komplette Host-Suite (`sh tests/run_tests.sh`: 306 ok, 0 Fehler, übersprungen nur emcc/node/Playwright, DSP-Referenz und Geräte-FWSC), DSP-Vergleich gegen einen eigenen 0.4.61-Host aus `e38e59d` (1.603 Fälle, alle gleich), Tastatur-Bildvergleich `screens.py … keys` gegen denselben Host (alle 6 Läufe mit je 54 Bildern identisch, Hashes decken sich mit `screens.csv`) und ein Messbuild in CI. **Go für den Hardwaretest von Standard.**

**Speicher selbst nachgemessen.** CI-Messbuild `claude/size-probe-0462` = `d4724d0`: Image 586.436 B, **11.512 B Flash frei** (Codex 11.504 B, die 8 B liegen wie bei 0.4.61 im Paketnamen/Startblock), **SRAM frei 11.120 B** (exakt wie Codex, unverändert zu 0.4.61). Der Gewinn von rund 2,7 KB Flash ohne RAM-Kosten ist bestätigt.

**Was stimmt.**
- Klaviatur (`key_row_x`, `picker_keys`): Mit `KEY_BASE` 53 (F) und Oktavsprüngen um 12 entsprechen `WHITE_K`/`BLACK_K` genau dem alten `BLACK_KEY(base+k)`. Schwarz `4+13·(k−j)` = alte Formel mit `wi` = Zahl der weißen Tasten vor `k`. Zeichenreihenfolge (erst weiß, dann schwarz, jeweils aufsteigend), Breiten 12/9, Höhen 44/27 und Punktlage `y0+wh+3 = 95` unverändert. Rahmenregel: Pool `!down`, Akkord `!down && !on`, Players `!snd && !down`, alles wie vorher.
- Aufnahme: `seq_writing()` ersetzt nur `seq.rec || seq.rec_wait`. `ui.rec_armed` bleibt an allen Stellen getrennt (`key_down` Steps „NO PATTERN“, Drum-Sound-Wahl mit SEQ). Kein Verhalten geändert.
- `step_shown(0)` ersetzt `ui.bar * 16`, `held_step_index()` ersetzt `step_shown(ui.held_first)`. Beide lesen live, kein Zwischenspeicher. Gleiches gilt für `sel_pat`, `sel_tpat`, `sel_drum`, `sel_dsound`, `ui_engine`, `current_pattern_len`.
- Feste Boxmaße: `cv_round` packt nur bei Compile-Zeit-Konstanten 0–255 (`__builtin_constant_p`, negative fallen durch den `unsigned`-Vergleich heraus), sonst wie vorher `round_box`. Alle `rect_fixed`-Aufrufe nutzen konstante `BOX_WH` unter 256. `hash_pair(tag, v)` ist exakt `hash_u(hash_tag(tag), v)`, die Neuzeichen-Signaturen bleiben also gleich.

**Hinweise (kein Blocker)**

- **K1 · `TX_HINT`/`TX_TWO_ROWS` folgen jetzt `large_on` statt `lt_on`.** In `draw_steps` und `draw_footer` ist `lt_on` kurz 0, `large_on` aber 1. Heute betrifft das nur „No pattern“ in `draw_steps_as`, und dort war es vorher `LY(40, 6)`, also ebenfalls `large_on`. Bildgleich. Wer später einen Hinweis in diese beiden Wrapper setzt, bekommt aber die große Platzierung mit der kleinen Schrift. Ein Kommentar an `page_text` reicht.
- **K2 · Viele neue `noinline`-Helfer auf dem Eingabepfad** (`seq_writing`, `seq_button`, `sel_*`). Nur UI-Kontext, ein paar Takte pro Aufruf, unkritisch. Beim HW-Test nichts Besonderes zu tun.
- **K3 · Random-Pool-Kürzung** (dense.log) bestätige ich als Altlast, nicht durch 0.4.62 verursacht. Gehört in die UX-Runde 0.4.63.
- **K4 · Für den Hardwaretest** zusätzlich zu Codex' Liste: auf Players, im Step-Akkord und im Pool in beiden Schriftgrößen je eine Oktave hoch und runter schalten und eine schwarze Taste halten (Rahmen muss verschwinden). Auf einer Drum-Spur mit gehaltenem Step die Sounds per PRESETS durchschalten.
- Die offenen Punkte L1, L3 (Parallelität, verwaister Cue) aus 0.4.61 sind weiter offen. Mit 3.312 B über der Reserve wären die beiden kleinen Absicherungen (je unter 50 B) jetzt bezahlbar, am besten vor der Navigation in 0.4.63.
