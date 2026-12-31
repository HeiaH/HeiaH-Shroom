# MYCEL

MYCEL ist der Baukasten (Kern, HOME-Ebene, Harmony) als eigene Linie neben dem klassischen SHROOM. Der letzte Stand
unter altem Namen war „SHROOM 0.4.66“. HeiaH hat am 23.12.2026 entschieden: SHROOM bleibt erst einmal, wie es ist, der
Baukasten geht unter eigenem Namen weiter und wird später die Vorlage für SHROOM 0.5.

- Branch: `mycel`, abgezweigt von `shroom-next`. Das klassische SHROOM bleibt auf `shroom-next`.
- Version: `MYCEL_VERSION`. Register: [MYCEL-BUILDS.md](MYCEL-BUILDS.md).
- Bauen: `FM1B_OPT_IR=1 ./build.sh --mycel --card --release 0.1`, ohne `--card` für Standard. Simulator: `--host`
  statt `--release`. Ohne `--mycel` entsteht weiter das klassische SHROOM.
- Der Bau nutzt nur das offene LLVM. `JIELI_TOOLCHAIN` muss auf einen Ordner mit `pi32v2/bin/clang` zeigen, das
  Programm wird nie aufgerufen (Nachweis: 0.4.66 m-card aus `cc63afc` kam ohne JieLi-Werkzeuge bytegleich heraus).
- Bedienung und Prüfstand: [KONZEPT.md](ux/baukasten/KONZEPT.md) und
  [012-baukasten-firmware.md](auftraege/012-baukasten-firmware.md).

- Vor dem nächsten Build `MYCEL_VERSION` erhöhen, `tools/shroom_version.py record` trägt ihn danach ins Register ein.
- Seite zum Flashen: `tools/mycel_page.py PAKET docs/mycel` macht aus dem m-card-Paket eine einzelne HTML-Datei mit allem
  darin. Sie bietet keinen Bootloader an. Veröffentlicht wird sie aus `docs/mycel` auf `shroom-next` unter
  `/install/mycel/`, weil GitHub Pages nur von dort kommt.

## Projekte auf der m-card

| | MYCEL | SHROOM ab 0.4.64 |
|---|---|---|
| Ordner | `/FM1/MYCEL` | `/FM1/SHROOM` |
| Projektkennung | `MYCL`, Format 200 | `SHRM`, Format 200 |
| Werksklänge | `/FM1/SHROOM/FACTORY`, solange MYCEL keine eigenen hat | `/FM1/SHROOM/FACTORY` |

Beim ersten Start kopiert MYCEL die SHROOM-Projekte einmal in seinen Ordner. Danach arbeiten beide getrennt, MYCEL
schreibt nie in `/FM1/SHROOM/PROJ`.

Die eigene Kennung ist nötig, weil eine Installation aus dem Browser das offene Projekt im internen Speicher lässt.
Ohne sie hätte die andere Firmware es für ihr eigenes gehalten und über ihr Projekt im selben Platz geschrieben (im
Simulator nachgestellt). Jetzt legt jede das fremde Projekt unter `FREMD` in ihrem Ordner ab. Installieren über Slots
löscht den internen Speicher, dort gab es das Problem nicht.

Folgen:

- MYCEL öffnet Projekte und Backups von SHROOM. Umgekehrt geht es nicht. SHROOM 0.5 muss `MYCL` lesen können.
- Ändert sich das Format, braucht es eine neue Nummer.
- MYCEL Standard (ohne Karte) teilt sich die drei internen Plätze weiter mit SHROOM Standard.

## Tests

```
./build.sh --mycel --host && ./build.sh --mycel --card --host
python3 tests/baukasten/run.py --host app/build/host/mycel_host            # und mycel-card_host
python3 tests/baukasten/held.py app/build/host/mycel_host
python3 tests/card/protect.py --baukasten app/build/host/mycel-card_host
python3 tests/baukasten/card.py app/build/host/mycel-card_host CLASSIC_064_CARD_HOST
python3 tests/baukasten/slots.py mycel-0.1.fwsc mycel-card-0.1.fwsc
node tests/baukasten/page.mjs docs/mycel/index.html docs/mycel/mycel-card-0.1.fwsc app/build/mycel-card-0.1-res.bin
```

## 0.1

- Name, Version, Kennung und Projektordner wie oben.
- Kein hängender Ton mehr am MIDI-Ausgang, wenn sich die Oktave oder der Akkord unter gehaltenen Tasten ändert (F4 aus 012).
- Ohne Karte meldet ein Projekt, das nur dort liegt, „CARD NEEDED“ statt „EMPTY SLOT“ (F5 aus 012).
- Noch auf keinem echten FM-1 getestet.

## 0.2

- Ein gehaltenes Feld der Schlagzeugspur zeigt Anschlag, Chance und Tonhöhe des gewählten Klangs. In 0.1 wirkte K3 zwar,
  die Anzeige blieb aber auf 100, K1 konnte den falschen Wert zeigen, und über K4 stand nur „Tune“.

### Bedienen ohne Lesen, auf allen Seiten

- HeiaH am 23.12.2026: Es geht nicht nur um das Tutorial, sondern darum, wie MYCEL am Gerät erlebt wird.
- Bilder: `app/baukasten_signs.c`, gemeinsam für Tutorial und Seiten. Ein schwarzer Knopf mit weißer Schrift ist dieser
  Knopf am FM-1, K1 bis K4 haben ihre Farben, und das Bild ändert sich beim Drehen. Wörter und Zahlen stehen nur klein
  daneben, nichts hängt davon ab.
- Die acht Spuren stehen auf jeder Seite so wie ihre schwarzen Tasten. Die HOME-Karte ist die Tastatur selbst.
- Jede Akkordstufe hat eine Farbe, in den Kästen und auf der gezeichneten Tastatur.
- Lichter: Was blinkt, ist immer das, was als Nächstes hilft. Geht etwas nicht, blinkt der Knopf, der hilft. Nach sechs
  Sekunden ohne Eingabe blinkt PLAY (es gibt schon Noten) oder REC. PLAY blinkt sonst nur im Takt, während es läuft.
- Groove, Melody, Song, Live und die Tiefe (FX, ENV, LFO, ARP) waren leere Seiten. Bis es sie gibt, bleiben ihre Tasten
  dunkel, und ein Druck zeigt einen schlafenden Pilz.
- Bilder aller Seiten: `tests/baukasten/signs.xy`.

### Tutorial ohne Lesen

- MYCEL startet mit 21 Schritten nur aus Bildern, Farben und Lichtern. Dunkel = gesperrt, schwaches Licht = frei,
  Blinken = jetzt drücken. Jeder Schritt schaltet weitere Bedienelemente frei. Code: `app/baukasten_tutor.c` (Ablauf)
  und `app/baukasten_tutor_view.c` (Bilder und Lichter).
- Nach jedem Einschalten beginnt es von vorn. OCT-, OCT+, GLO und EDIT zusammen öffnen das letzte Projekt sofort. Erst
  nach dem Einschalten drücken: OCT- und OCT+ beim Einschalten öffnen die Kalibrierung des Geräts.
- Gespielt wird in einem eigenen, leeren Projekt. Gespeichert wird nur auf einen leeren Platz; ist keiner frei,
  entfällt der letzte Schritt.
- Im Host nur mit `MYCEL_TUTOR=1`, damit die übrigen Tests frei starten.

```
SHROOM_START=1 MYCEL_TUTOR=1 app/build/host/mycel_host tests/baukasten/tutor/walk.xy BILDERORDNER
./build.sh --mycel --web && node tests/baukasten/tutor/play.mjs app/build/emu/app.wasm
python3 tools/tutor_page.py      # Seite zum Ausprobieren: app/build/tutor
```

- Noch auf keinem echten FM-1 getestet.

## 0.2.1

Fehler aus der Gegenprüfung durch GPT und Gemini, am Code bestätigt:

- Das Tutorial hielt einen Platz für leer, den es nur nicht lesen konnte (fremdes Format, Lesefehler), und hätte darauf
  gespeichert. Leer heißt jetzt: sicher nichts da. Auch „Hier speichern“ fragt bei so einem Platz nach.
- Ein über USB zurückgespieltes Backup konnte im laufenden Tutorial überschrieben werden. Jetzt endet das Tutorial dabei.
- Belohnung und Finale endeten am Gerät manchmal sofort (Zeitstempel 1 ms in der Zukunft).
- Verliehene Tasten zählten bei der Aufnahme mit, HOME mit einem zweiten Knopf im selben Moment kam durch, ein
  fehlgeschlagenes Speichern wurde endlos wiederholt, Trommelklang 10 und 11 waren im Raster verdeckt, und Noten hinter
  Schritt 64 führten zum Vorschlag REC statt PLAY.
- Tests: `tests/baukasten/tutor/play.mjs` (erster Teil), `restore.xy` und `nosave.xy`. Der Zeitstempel ist nur
  am Code geprüft, der Simulator zeigt ihn nicht.

## 0.2.2

- Tutorial, HeiaH am echten FM-1: Der hüpfende Punkt links und der Kasten mit dem Finger waren nicht zu verstehen. Oben
  steht jetzt groß, was die Taste macht (Trommel, Becken, Pilz in der Kiste). Ein Faden führt von dort zur Taste auf dem
  gezeichneten FM-1, und die Hand drückt sie dort. Kleine Bilder links bewegen sich nicht mehr.
- Tutorial, aus zwei Durchläufen von GPT und Gemini im Simulator: Zweimal drücken steht als zwei Knöpfe da, der erste
  bekommt einen Haken. Stumm und wieder an stehen als zwei Trommeln da. Beim Drehen wächst ein Pilz bis zu einer Linie,
  vier Klicks genügen. Bei der Aufnahme leuchten alle weißen Tasten gleich, weil jede richtig ist. Im Finale läuft nur
  ein Licht hin und her.
- Bewegte Bilder nehmen ihre Zeit einmal für alle vier Streifen, damit keine Pilze zerschnitten erscheinen.

## 0.2.3

Aus einem Durchlauf am echten FM-1 (ein Bekannter von HeiaH, 0.2.1) und den Durchläufen von GPT und Gemini:

- Im Raster ist jede Wahl zu hören: der Klang auf den schwarzen Tasten immer, ein gesetzter Schritt, solange nichts läuft.
- HOME halten sieht anders aus als antippen: Die Hand bleibt unten, ein rosa Rahmen verbindet HOME mit der zweiten
  Taste, und die Lampe leuchtet fast durchgehend, statt zu blinken. Wer zu früh loslässt, sieht den Ring springen.
- Die Eins im Takt ist größer und rosa: in der Kopfzeile, beim Aufnehmen im Tutorial und als erstes Feld im Raster.
- Neue Songs spielen nur Töne ihrer Tonart (die der Akkorde, sonst C-Dur). Eine Taste außerhalb klingt wie ihre Nachbarin
  in der Tonart. SEL, letztes Feld (Klaviatur), schaltet auf alle Töne um. Das gehört zum Song (`proj.rsv[3]`,
  `BK_IN_KEY`). Songs aus älteren Versionen behalten alle Töne, Aufgenommenes ändert sich nie.
- Neues Kapitel nach dem Bass: HOME und REC nimmt die Aufnahme zurück, HOME und PLAY holt sie wieder. Das Tutorial hat
  damit 15 Schritte.
- Finale: ein großer grüner Haken zwischen den tanzenden Pilzen, alle Tasten leuchten ruhig.
- Tests: `tests/baukasten/in_key.xy`, dazu das neue Kapitel in `walk.xy`, `nosave.xy` und `play.mjs`.

## 0.2.4

Der Einstieg ins Raster, nach der Rückmeldung aus demselben Durchlauf („man wusste nicht, was passiert jetzt“):

- Vor dem ersten SEQ läuft oben ein Takt mit vier Pilzen, und man hört ihn: Licht trifft Pilz, Trommel klingt. Danach
  ist Ruhe, nach acht Sekunden kommt er wieder, höchstens viermal.
- Nach dem ersten gesetzten Pilz kommt gleich PLAY. Die übrigen drei setzt man, während es schon läuft. Das eigene
  PLAY-Kapitel entfällt, es sind wieder 14 Schritte.
- Im Tutorial klingt ein gesetzter Schritt auch bei laufender Musik sofort.
- Neben Knöpfen zum Antippen steht klein PRESS, neben HOME zum Halten HOLD.
- Test: `tests/baukasten/tutor/show.xy`.

## 0.2.5

Aus der dritten Runde von GPT und Gemini im Simulator:

- HOME halten: HOME leuchtet ruhig, die zweite Taste blinkt von Anfang an mit, alles andere ist solange dunkel. Vorher
  blinkte sie erst, wenn HOME unten war, und lag zwischen gleich hellen Nachbarn.
- Stummschalten zeigt immer nur eine Trommel: durchgestrichen, dann klingend.
- Auch neben Tasten zum Antippen steht klein PRESS.

## 0.2.6

Aus dem zweiten Durchlauf am echten FM-1 (0.2.5). Der Anfang bleibt, ab der Mitte ist das Tutorial kürzer, und jeder
Schritt hat eine Wirkung, die man gleich hört. Es sind 13 Schritte:

- Reihenfolge: Trommeln, Raster (drei Schritte), anderes Set, Tempo, Bass, wegwerfen und neu, Akkorde, Melodie, Klang,
  stumm, speichern. Oktave und K2 bis K4 der Klangseite sind keine Kapitel mehr, danach aber frei.
- Aufnehmen: so viele Noten, wie man will. Nach zweieinhalb Sekunden Pause bietet REC das Ende an, vorher beendet es
  auch. Statt Rückgängig und Wiederholen: ein Mülleimer (HOME und REC), danach spielt man neu ein.
- Wege zurück aus einer Seite sind keine Schritte mehr, das Tutorial geht selbst zurück.
- Regler wirken im Tutorial stärker: Tempo 6, Klang 12 je Klick. Vor dem Klangkapitel wird die Melodie dumpf gestellt,
  damit man das Öffnen hört. Steht die Musik, kommt vor solchen Schritten PLAY.
- Akkorde stehen als acht Farbfelder da, das klingende ist größer. Ein neues Instrument spielt beim Wählen einen Ton.
- Speichern: Auf einem leeren Platz ist „Hier speichern“ schon gewählt, auch außerhalb des Tutorials.
- Tasten: Passende leuchten, der Grundton heller, die übrigen sind dunkel. Neue Songs starten mit fünf Tönen
  (Pentatonik). SEL, letztes Feld, schaltet weiter: ganze Tonart, alle Töne (`proj.rsv[3]`, `BK_KEYS`). Songs aus 0.2.3
  bis 0.2.5 behalten die ganze Tonart, ältere alle Töne.
- Bass 3,4 dB lauter und heller, Metronom 6 dB leiser, nur in neuen Songs beziehungsweise nur in MYCEL.
- „Aufnehmen ging danach nicht mehr“: nachgestellt im Simulator. Aufnehmen geht, aber zurück geht nur ein Schritt, der
  zweite Druck tat still nichts. Das neue Kapitel zeigt darum gleich das neue Einspielen.

## 0.2.7

Aus HeiaHs Urteil zu 0.2.6 am echten FM-1 („schon ganz gut“). Danach soll am Tutorial nichts mehr geändert werden.

- Trommel-Raster: Vierecke statt Pilze, eine eigene Zeile für jeden Klang, mit Abstand dazwischen. Sechs der elf Klänge
  sind zugleich zu sehen, die Seite läuft mit dem gewählten mit; kleine Dreiecke zeigen, dass es darüber oder darunter
  weitergeht. Noten auf den anderen Spuren sind auch Vierecke, je höher der Ton, desto höher.
- Zeichen: Jeder der elf Klänge hat ein eigenes, wie auf Drum-Machines üblich (`sg_kit`): Bassdrum von vorn, Snare mit
  Stöcken, geschlossene und offene Hi-Hat, Hand, zwei Toms, Conga, Shaker, Saite, Glocke. Raster und Tutorial benutzen
  dieselben.
- Klangseite im Tutorial: K1 bis K4 sind je ein eigener Schritt auf der Melodie, mit eigenem Bild, das mitwächst: auf,
  lang, eckig, Raum. Jeder fängt niedrig an (36, 16, 0, 0) und geht je Klick um 12, ab K2 um 24 hinauf. Im Simulator
  gemessen: Ausklang von unter 0,2 auf über 0,6 s, Form bis 5 dB lauter und dunkler, Raum mit hörbarem Nachhall.
  Es sind damit 16 Schritte.

## 0.2.8

- K1 bis K4 beschleunigen (`bk_speed`): bis etwa 14 Klicks je Sekunde ein Schritt je Klick, darüber gleitend bis 13.
  16 schnelle Klicks gehen einmal durch den ganzen Weg. Das Tempo des Drehens wird über zwei Klicks gemittelt, der erste
  Klick in die andere Richtung ist immer ein einzelner Schritt. Gilt für alles, was ein Wert ist (Klang, Mixer, Tempo,
  Swing, Länge, Stärke, Chance). Listen (Muster, Teiler, Tonart, Akkordfolge) und die Tonhöhe eines Schritts bleiben bei
  einem Schritt je Klick (`bk_span`).

## 0.2.9

Tonart, Tonleiter und Akkorde liegen jetzt zusammen in Harmony (HOME und die zweite weiße Taste), HeiaH hat das am
24.12.2026 so entschieden.

- K4 in Harmony ist die Tonleiter: fünf Töne, die ganze Tonart, alle zwölf. Als Bild eine Treppe mit so vielen Stufen.
  Beim Drehen spielt die Leiter einmal von Grundton zu Grundton, und die passenden Tasten leuchten sofort mit.
- Es gilt dasselbe wie für die Akkorde: erst ausprobieren, SEL behält, HOME verwirft, HOME und REC nimmt zurück.
- Das letzte Feld im SEL-Menü (Klaviatur) gibt es nicht mehr.
- Der mitlaufende Bass saß vorher auf K4. Er ist jetzt das erste Feld, wenn man in Harmony SEL drückt (Bass mit Plus,
  oder durchgestrichen, wenn er schon mitläuft).

## 0.3.0

Der Baustein Groove. HeiaH am 24.12.2026 zum Entwurf im Browser: „passt soweit“, einzelne Rhythmen noch nicht beurteilt.

HOME und die 1. weiße Taste. Code: `app/baukasten_groove.c`, Bilder: `app/baukasten_groove_view.c`.

- K1 Rhythmus (acht, jeder mit eigenem Bild), K2 wenige bis viele Schläge, K3 Swing für alle Spuren, K4 Fill nie, jeden
  vierten, jeden zweiten oder jeden Takt. Fill-Schläge sind orange wie K4.
- Drehen probiert nur aus: Der Sequenzer borgt sich die Schritte (`rh_plan_t`), das Projekt bleibt gleich. SEL behält,
  HOME verwirft, HOME und REC nimmt zurück. Steht die Musik, klingt bei jeder Drehung ein Takt.
- Die Tasten spielen in Groove die Trommeln. Mit HOME geht es zum Instrument von vorher zurück.
- Ein selbst gebauter Beat steht als Hand vorn in der Reihe und wird nicht überschrieben: Der neue kommt in ein freies
  Pattern. Ist keins frei, wird gefragt.
- Kein neues Feld im Projekt: Welcher Rhythmus läuft, wird aus den Schritten gelesen (`bg_read`).
- Tests: `tests/baukasten/groove.xy`, `groove_own.xy`. Seite: `./build.sh --mycel --web && python3 tools/groove_page.py`.
- Gemessen gegen 0.2.9 mit derselben Werkzeugkette: m-card 5912 B Flash und 2160 B RAM mehr, Standard 5924 B und
  2152 B. Frei bleiben m-card 148452 B Flash und 27304 B RAM, Standard 136404 B und 27280 B.

## 0.3.1

Groove erklärt sich selbst. HeiaH am 24.12.2026: „ach ist das tutorial auch entsprechend erweitert?“

- Beim ersten Öffnen von Groove startet ein eigenes kleines Kapitel in den Zeichen des Tutorials: PLAY, dann K1 bis K4
  je ein Schritt, dann SEL. Das Tutorial beim Einschalten bleibt, wie es ist (`tu_open`, `tu_next_groove`).
- Jeder Schritt fängt dort an, wo das Aufdrehen am deutlichsten zu hören ist: wenige Schläge, kein Swing, kein Fill.
  Links steht der laufende Takt: Neue Schläge erscheinen, der Swing schiebt sie, der Fill ist orange.
- Es läuft im offenen Projekt. Vor SEL ändert sich darin nichts, HOME führt jederzeit hinaus und verwirft.
- Es kommt einmal je Einschalten und nur, wenn noch kein fertiger Rhythmus läuft. Dauerhaft gemerkt wird es nicht,
  das Tutorial beginnt ja auch bei jedem Einschalten neu.
- Tests: `tests/baukasten/groove_first.xy`, `groove_out.xy`, `tests/baukasten/tutor/groove.mjs`.
- Gemessen gegen 0.3.0: m-card 1344 B, Standard 1292 B Flash mehr, kein RAM.
- Offen: Test mit jemandem, der MYCEL nicht kennt.

## 0.3.2

Das Start-Tutorial wächst mit den Bausteinen mit. HeiaH am 24.12.2026: „erweitere auch das schrittweise tutorial
entsprechend“.

- Neuer Schritt 9 von 17, zwischen „wegwerfen und neu“ und den Akkorden: HOME und die 1. weiße Taste, dann die Lektion
  aus 0.3.1 (K1 bis K4, SEL). Es ist dieselbe, nichts ist doppelt gebaut. Für alles zusammen gibt es einen Pilz; zwischen
  den Reglern steht nur eine Sekunde ein Haken, damit es kurz bleibt.
- Der eigene Beat aus dem Raster bleibt in seinem Pattern, der fertige kommt in ein freies.
- Wer Groove hier hatte, bekommt es beim Öffnen nicht noch einmal erklärt (`tu_known`). Wer das Tutorial überspringt,
  schon.
- HOME mitten in der Lektion führt hinaus; gezeigt wird dann der Weg zurück, und es geht an derselben Stelle weiter.
- Weitere Bausteine einhängen: ihr Schritt in die Reihenfolge vor `TU_N`, eine Zeile in `tu_mods`, die Lektion selbst in
  `tu_next_lesson`, `tu_low` und `tu_middle_lesson`, ein Bild in `tu_picture`, frei danach in `tu_free_btn`,
  `tu_free_key` und `tu_free_enc`.

## 0.4.0

FX ist wach. HeiaH am 24.12.2026: „am ende wollen wir ja dahinkommen dass alle funktionen die in shroom zur verfügung
standen auch am ende verfügbar sein werden, nur halt mit einer intuitieren ui und ux“. Gebaut ist die erste Ebene aus dem
Plan: ein Effekt je Spur, mit Bild und vier Reglern.

- FX öffnet die Seite für die gewählte Spur (HOME und FX auch). Eine schwarze Taste mit HOME wechselt die Spur, FX bleibt
  offen.
- K1 der Effekt, oben als Reihe von Bildern: aus, Raum, Roboter, Echo, Zittern, Schere, Wirbel, Chor, Feuer. K2 wie viel.
  K3 und K4 sagen bei jedem Effekt etwas Eigenes, immer mit Bild:

  | Effekt | K3 | K4 |
  | --- | --- | --- |
  | Raum | Größe | Nachklang |
  | Roboter | grobe Punkte | Körnung |
  | Echo | Zeit, im Takt | wie oft |
  | Zittern | Tempo | links und rechts |
  | Schere | Muster, im Takt | wie weit offen |
  | Wirbel | Tempo | Kraft |
  | Chor | Tempo | wie viele |
  | Feuer | Hitze | hell |

- Drehen probiert nur, SEL behält, HOME verwirft, HOME und REC nimmt zurück. Im Projekt steht bis SEL der alte Klang.
- Steht das Gerät oder ist die Spur leer, spielt FX beim Drehen selbst ein paar Töne auf ihr. So ist jeder Dreh zu hören.
- Der Effekt liegt im zweiten Platz der Spur; im ersten bringen Werksklänge ihren eigenen mit. Bringt ein Klang auch im
  zweiten einen mit, den es hier nicht als Bild gibt, bleibt er stehen und heißt „eigener“. Ein anderer Klang mit PRESETS
  lässt den Effekt der Spur, wie er ist, außer er bringt selbst einen mit.
- Was nicht mehr in den Effektspeicher passt, steht nicht zur Wahl: Die m-card hat dafür 69 Blöcke, Standard 78. Räume und
  Echozeiten werden dann kürzer statt stumm.
- Lektion wie bei Groove (K1 bis K4 je ein Schritt, jeder fängt niedrig an, dann SEL): im Start-Tutorial Schritt 16 von
  18, nach den vier Klangreglern, sonst beim ersten Öffnen.
- Noch nicht vorn: die übrigen elf Effekte von SHROOM, der erste Platz, Feinwerte, gemeinsames Echo und gemeinsamer Raum.
  Sie kommen auf die tiefere Ebene, weggelassen wird nichts.
- Größe seit 0.3.1, mit beiden Lektionen: 7,5 KB Flash und 32 Byte RAM. Frei bleiben auf der m-card 139.608 Byte Flash und
  27.272 Byte RAM, bei Standard 127.584 und 27.216.
- Dateien: `app/baukasten_fx.c`, `app/baukasten_fx_view.c`. Tests: `fx.xy`, `fx_first.xy`,
  `tests/baukasten/tutor/groove.mjs app.wasm 1 20 fx`. Probierseite: `tools/groove_page.py fx`.

## 0.5.0

ARP ist wach, gebaut wie FX. HeiaH am 24.12.2026: „ach mach arp auch noch fertig und dann pack es mit dem aktualisierten
tutorial auf den fm1“.

- ARP öffnet die Seite für die gewählte Spur (HOME und ARP auch). Auf dem Schlagzeug gibt es nichts zu arpeggieren, von
  dort geht es zur Melodie.
- K1 die Form, oben als Reihe von Bildern: aus, hoch, runter, Hügel (hoch und wieder runter), Würfel, Gitarre (der Akkord
  gestrichen). K2 wie schnell, K3 wie hoch es klettert (1 bis 4 Oktaven), K4 wie lang jeder Ton ist. Bei der Gitarre: K2
  wie schnell gestrichen, K3 in welche Richtung, K4 nichts.
- Eine Taste genügt: Sie bringt ihren Akkord mit, passend zur Tonart des Songs und zum Akkord, der gerade läuft.
- Die Akkorde aus Harmony laufen durch ARP, wenn es auf ihrer Spur (T3) an ist, ebenso der Bass, der ihnen folgt (T2). Das
  ist neu in der Engine und gilt nur für MYCEL (`hm_give` in `app/seq/harmony.c`).
- Kurze Schritte im Raster sind wie kurz gehaltene Tasten: Die Figur beginnt mit dem Schritt und läuft mindestens vier
  Töne lang, bis zum nächsten. Sonst wäre auf kurzen Schritten kein ARP zu hören. Auch das nur in MYCEL und nur, wenn eine
  Taste ihren Akkord mitbringt. Ein SHROOM-Projekt mit ARP KEYS „chords“ klingt hier deshalb etwas dichter.
- Drehen probiert, SEL behält, HOME verwirft, HOME und REC nimmt zurück; ein anderer Klang mit PRESETS lässt ARP an. Wo
  gerade nichts klingt, hält die Seite beim Drehen selbst eine Taste.
- Lektion kürzer als die anderen (zwei Klicks je Regler, der letzte drei): im Start-Tutorial Schritt 17 von 19, direkt nach
  FX, sonst beim ersten Öffnen.
- Noch nicht vorn: wie gespielt, Hügel mit doppelten Enden, Stil, Glide, Stereo, Halten, Rhythmus, eigene Akkorde lernen,
  der Zufallsspieler. Bringt ein Projekt so etwas mit, bleibt es stehen und heißt „eigener“.
- Dateien: `app/baukasten_arp.c`, `app/baukasten_arp_view.c`. Tests: `arp.xy`, `arp_first.xy`, `groove.mjs app.wasm 1 20
  arp`.

## 0.6.0

Der Bass wird geführt gelernt (HeiaH, 24.12., nach dem Versuch einer Person, die MYCEL zum ersten Mal sah: beim Einspielen
des Basses per REC war nicht zu verstehen, dass nur vier Schläge kreisen).

- **Bass im Raster, ohne REC.** HOME + Bass, SEQ, SEQ, dann blinken vier feste Kästchen: Schritt 1, 4, 7, 11, alle auf dem
  Grundton. Kick und Snare stehen darüber, das Licht läuft über alle drei Zeilen: Man sieht, dass 16 Kästchen ein Takt sind,
  der wiederkommt. Danach ist eine Runde lang nichts zu drücken, nur zu hören. Andere Kästchen bleiben in diesem Schritt zu.
- **Akkorde, dann der Bass dazu** (neuer Schritt). Nach SEL bleibt Harmony offen. Das Bild zeigt die Akkorde in ihren Farben
  und darunter den Bass, der mitgeht. SELECT öffnet das Kästchen, SEL lässt den Bass stehen, SEL lässt ihn wieder mitgehen;
  dazwischen sind jeweils zwei Akkorde zu hören.
- **REC kommt erst bei der Melodie**, ebenso das Verwerfen mit HOME + REC.
- **Zwei Melodien im Wechsel** (neuer Schritt): SEQ, K1 ein Klick (Pattern 2), REC, zweite Melodie, REC, K1 noch ein Klick:
  beide abwechselnd. Es sind jetzt 21 Schritte, aber nicht mehr Eingaben als vorher (rund 325 statt 333, beides mit zufällig
  spielendem Kind gezählt), weil die Lektionen von Groove und FX mit zwei bis drei Klicks je Regler auskommen.

Dafür neu in MYCEL selbst:

- **K1 im Raster: 1, 2, 1+2, 3, 4, 3+4 …** „1+2“ heißt: Die beiden Patterns wechseln sich ab, jedes läuft einmal ganz durch,
  am Taktstrich geht es weiter. PLAY beginnt mit dem ersten. Solange man an der Spur arbeitet (Tasten im Raster geliehen oder
  Aufnahme), bleibt das Pattern stehen, das gerade läuft. Zwei kleine Felder oben zeigen, welches dran ist. Gespeichert im
  Projekt je Spur (`trk_t.rsv[2]` Bit 7, `BK_PAIR`); Taktwechsel in `seq.c` `bk_turns`.
- **Der Bass und die Akkorde:** Das Kästchen in Harmony (SELECT, SEL) gilt jetzt auch für eine eigene Basslinie: mitgehen oder
  stehen bleiben (`TP_BRAIN` von T2, ohne Rückfrage). Vorher legte es die eigene Linie still und hielt nur den Grundton. Das
  geschieht nun nur noch, wenn das Bass-Pattern leer ist. Das Kästchen bleibt nach SEL offen, so hört man den Unterschied.
- **Tonart:** Spuren, die mitgehen, rechnen vom Grundton der Akkorde aus. Vorher war es immer C, in jeder anderen Tonart lagen
  sie daneben.
- **Bass im Raster** bekommt ohne gespielte Taste das C eine Oktave tiefer (48 statt 60).

Geprüft: Simulator Standard und m-card, WASM (Kind-Test mit 14 Zufallsfolgen), Browser-Seite. Auf dem FM-1 noch nicht gehört.

## 0.6.1

Rückmeldung von HeiaH (24.12., nachdem mehrere Personen 0.6.0 am FM-1 gespielt hatten): Bei den bunten Reglern sprang das
Tutorial schon beim Antippen weiter, bei den Akkordfolgen genauso, und jede Ansicht hatte denselben Hintergrund.

- **Jeder Regler hat zwei Enden, und beide werden gehört.** Zuerst ganz nach oben, einen Takt hören, dann ganz nach unten,
  einen Takt hören (bei einer Melodie über zwei Takte beide). Erst dann kommt der nächste. Das Ziel am Rand des Reglers
  ist groß, das Licht läuft dorthin, zwei Pilze wachsen beim Zuhören, links für unten, rechts für oben. Solange man hört,
  tut der Regler nichts. Danach geht der Wert auf seinen guten Ausgangswert zurück. Das gilt für die vier Klang-Regler, für
  das Tempo (Hase 160, Schildkröte 80) und für K2 bis K4 von Groove, FX und ARP, auch in deren eigenen Lektionen
  (`tu_sweep`, `tu_at`). Der Filter geht dort nur bis 20 zu, weil darunter nichts mehr zu hören ist (`BK_DULL`).
- **Listen Klick für Klick:** Drum-Kits, Rhythmen, Effekte und ARP-Formen laufen je einen Takt, bevor der nächste Klick
  zählt (`tu_pick`).
- **Akkordfolgen:** Die erste läuft vier Takte, dann zwei weitere mit je vier Takten. Groß im Bild: welcher Akkord gerade
  klingt und welchen Ton der Bass dazu spielt. „Bass geht mit“ läuft je drei Takte, die stumme Trommel einen.
- **Jede Ansicht hat ihre Farbe** (`bk_colour`, in 0.7.0 ersetzt), in ganz MYCEL und im Tutorial. Kalte Farben: Die Tasten spielen Töne
  (Übersicht blau, Raster grün, Klang indigo, Mixer petrol, Harmony violett, Groove oliv, ARP türkis, FX stahlblau, Projekt
  grau). Warme Farben: Die Tasten tun jetzt etwas anderes (HOME zweimal oder gehalten: beere, SEQ zweimal: orange, GLO
  zweimal: rot, Plätze und Akkorde auf den Tasten: gold).

Durch das Zuhören dauert das Tutorial rund zwei bis drei Minuten länger als in 0.6.0.

Geprüft: Simulator Standard und m-card, WASM (Kind-Test mit 14 Zufallsfolgen), Browser-Seite. Auf dem FM-1 noch nicht gehört.

## 0.7.0

Eigener Branch `claude/mycel-lochstreifen`, abgezweigt von 0.6.1. HeiaH fand die Farben je Ansicht aus 0.6.1 schlecht, wollte
den Entwurf von ChatGPT haben und hat daraus „Lochstreifen“ in dunkel gewählt (24.12.).

- **Alles ist ein Lochstreifen.** Die acht Spuren sind acht Streifen, ihre Schritte die Löcher, ein heller Balken liest sie
  ab. Raster, Akkorde, Groove, Mixer, Speicherplätze und das Tutorial sehen genauso aus. Die Farbe je Ansicht
  (`bk_colour`) ist weg.
- **Zweiter Druck von HOME, SEQ oder GLO:** Die kleine Tastatur und die Streifen verschwinden, große Tasten füllen das Bild,
  und auf jeder steht, was sie jetzt tut. Oben liegt der Knopf doppelt.
- **Eine Farbe, eine Bedeutung:** Flieder ist gewählt, Creme klingt oder ist gesetzt, Rot nimmt auf, Grün spielt oder heißt
  Ja, Blau, Mint, Gelb und Orange sind die vier Regler. Jede Akkordstufe hat ihre eigene Farbe.
- **Neue Zeichen** für die acht Spuren (15 x 15 Punkte, `sg_role`) und ein eigenes für Harmony. Die Trommelzeichen bleiben.
- **Grundton tauschen:** `MYCEL_TONE` in `app/baukasten_signs.c`: 1 Anthrazit, 2 Blaugrau (Standard), 3 Tannengrün.

Ablauf und Länge des Tutorials sind wie in 0.6.1. ChatGPTs Bilder für die übrigen Ansichten (Runde 2) lagen beim Bau noch
nicht vor; diese Ansichten sind nach den Bildern für HOME und SEQ weitergebaut.

Geprüft: Simulator Standard und m-card, WASM (Kind-Test mit 14 Zufallsfolgen), Browser-Seite. Auf dem FM-1 noch nicht gesehen.

## 0.7.1

HeiaH (25.12.): Viele verstehen im Tutorial nicht, dass HOME unten bleiben muss und erst währenddessen die zweite Taste kommt.

- **Halten ist überall zu sehen** (`bk_held`, `sg_frame`): Solange der Finger auf HOME liegt (ab 180 ms, ein kurzer Druck
  zählt nicht), liegt ein Rahmen in Flieder um das ganze Bild. Oben steht statt Tempo und Takt: HOME mit Finger, Plus, Taste.
  Beim Loslassen ist er sofort weg. HOME zweimal gedrückt bleibt ohne Rahmen, mit doppeltem Knopf.
- **Tutorial in zwei Bildern statt einem** (`tu_hold`): Zuerst nur HOME, der Finger bleibt darauf und ein Streifen läuft mit;
  auch am Gerät leuchtet nur HOME. Liegt der Finger darauf, wird das Bild lila, und erst jetzt erscheint und blinkt die zweite
  Taste.
- **Zu früh losgelassen** (`tu.slip`): Der Finger ist ab, der Streifen bleibt rot stehen, daneben ein Kreuz, dann von vorn.
  Wer nur die zweite Taste drückt, sieht HOME wackeln.

Geprüft: Simulator Standard und m-card, WASM (Kind-Test mit 14 Zufallsfolgen), Browser-Seite. Auf dem FM-1 seit 25.12., 12:48, der erste
Bildschirm ist in Ordnung.

## 0.8.0

HeiaHs Rückmeldung vom 25.12.2026 zu 0.7.1, drei Teile in einer Version: Bass und Regler (hier), „Akkorde und Melodie ohne
Sprünge“ und „Melodien über alle Takte aufnehmen“ (die beiden nächsten Abschnitte).

- **Bass** (T2, neue Projekte und Tutorial): er spielt eine Oktave höher, eine zweite Säge eine Oktave darüber,
  weniger Sub, Filter offen. Vorher: C bei 33 Hz mit Sinus bei 16 Hz. Zwischen 120 und 600 Hz sind es 7 bis 9 dB mehr. Auch
  jedes andere Bass-Preset kommt mit PRESETS eine Oktave höher. Vorhandene Projekte klingen wie bisher.
- **Regler** feiner (`bk_speed`). Ruhig gedreht ist ein Klick ein Schritt, schnell bis 21. Im Tutorial 2 bis 3
  statt 6 bis 8 Schritte je Klick. Swing in Groove in Zweier- statt Sechserschritten.
- **Tutorial:** Das kleine PRESS im Tutorial ist creme statt graublau, am FM-1 war es kaum zu lesen.
- **Tutorial:** Beim Einspielen haben die Tasten die Farbe des laufenden Akkords, dieselbe wie sein Feld oben, und wechseln
  mit ihm (`tu_chord_ink`).

### Akkorde und Melodie ohne Sprünge

HeiaH am 25.12.2026: Akkorde hüpfen beim
Wechsel als ganzer Block, die Umkehrung soll einstellbar sein, und die Melodietasten sollen liegen bleiben, während „andere
Lichter leuchten, wenn der Akkord wechselt“.

- **Akkorde:** Jeder Ton der Tonart hat einen festen Platz, alle Akkorde benutzen dieselben Plätze (`hm_placed` in
  `app/seq/harmony.c`). Gemeinsame Töne bleiben also liegen, die übrigen gehen höchstens vier Halbtöne weit. Vorher suchte
  jeder Akkord die nächste Lage nur nach oben: Pop blieb ruhig, Soul und Turn stiegen Akkord für Akkord und fielen dann zurück.
- **OCT− und OCT+ in Harmony** drehen alle Akkorde um eine Umkehrung tiefer oder höher (zwei unter der Mitte, drei darüber).
  Man hört es sofort, auch mitten im Akkord. Wie immer: SEL behält, HOME verwirft, HOME und REC nimmt zurück.
- **Eng oder weit** ist das zweite Feld im SEL-Menü von Harmony. Die beiden alten Felder dahinter rücken eins weiter.
- **Das Bild** zeigt je Akkord seine Töne, je höher, desto weiter oben. Bleibt ein Ton im nächsten Akkord, geht ein heller
  Strich hinüber. Die Mitte bleibt die alte: vorhandene Songs klingen ohne Zutun ruhiger, ihre Töne sind dieselben.
- **Melodie:** Die Spuren 3 bis 8 laufen den Akkorden nicht mehr nach (`TP_BRAIN` 0 in neuen Songs, nur der Bass geht mit).
  Laufen Akkorde, spielt jede weiße Taste der Tonart immer ihren eigenen Ton. Hell leuchten die Töne des Akkords, schwach
  die übrigen der fünf, die zu ihm passen; dunkle Tasten der Tonart klingen trotzdem, auch im Tutorial.
- **Alte Songs:** Wo auf einer Melodiespur noch nichts steht, gilt das neue Verhalten ab dem Öffnen. Wo schon Noten stehen,
  bleibt es, wie es war, sonst klänge die Aufnahme anders.
- Neues Feld im Projekt: keins. `band.voice` bekommt Werte ab `HV_COUNT`; ältere MYCEL lesen sie als Mitte.
- Tests: `tests/baukasten/voicing.sh` (alle Tonarten, Farben, Lagen), `tests/baukasten/melody.xy`.
- Gemessen gegen 2df1e7b: m-card 2168 B, Standard 2200 B Flash mehr, kein RAM.

Geprüft: Simulator Standard und m-card, WASM (Kind-Test mit 14 Zufallsfolgen), Firmware-Bau. Auf dem FM-1 noch nicht gehört.

### Melodien über alle Takte aufnehmen

HeiaH am 25.12.2026: Beim Aufnehmen soll man Quantisierung ein- und ausschalten können, auch Raster
und Stärke, und man soll merken, dass der Clip der Melodie so lang sein muss wie die ganze Akkordfolge.

- **Aufnahme-Bild** (`app/baukasten_tape_view.c`): Bei REC zeigt der Bildschirm alle Takte nebeneinander, jeder mit Farbe und
  Namen seines Akkords, dazu Takt „3/4“, Schläge, Abspielstrich und Noten. Läuft der Streifen ein zweites Mal über Noten,
  erscheinen rechts oben Lagen. Takte, in denen die Akkorde weitergehen, das Band aber nicht, sind leer, mit K3 darin.
- **Regler dabei:** K1 Raster (Free, 1/4, 1/8, 1/8T, 1/16, 1/16T), K2 wie weit die Note zum Raster gezogen wird (0 bis 100 %),
  K3 Takte, K4 Pegel. HOME und Regler stellt zurück, bei K3 auf die Länge der Akkorde. HOME oder SEQ schließt das Bild,
  die Aufnahme läuft weiter. K3 kürzt nicht, wo Noten stehen.
- **Länge von selbst:** Ist die Spur leer und kürzer als die Akkordfolge, macht REC sie so lang. HOME und REC nimmt auch die
  Länge zurück.
- **Angebot in Harmony:** Nach SEL fragt ein Bild „ein Takt immer wieder“ (HOME) oder „so lang wie die Akkorde“ (SEL). SEL
  verlängert die Spuren 2 bis 8 und wiederholt, was schon da ist, es klingt also wie vorher. HOME gilt auch für REC, bis K3
  die Länge der Akkorde wieder erreicht. Gefragt wird nur, wenn sich die Zahl der Takte ändert.
- **Gleicher Takt, gleicher Akkord** (`bk_phase` in `app/seq/seq.c`): Akkorde, die beim Spielen gewählt werden, beginnen auf
  irgendeinem Takt. Spuren mit mehreren Takten beginnen jetzt mit ihnen, auch nach STOP und PLAY.
- **Bass über alle Akkorde aufgenommen:** Er bleibt, wie er gespielt wurde (`TP_BRAIN` 0). Ein einzelner Takt geht weiter mit.
- **1/16T** braucht sechs Plätze je Schlag. Die Spur bekommt dafür halb so lange Schritte (höchstens 8 Takte). Hat sie
  Regler-Bewegungen auf Schritten, bleibt sie, und die Triolen liegen über den Versatz nur ungefähr.
- **Tutorial:** Im Melodie-Schritt steht oben ein Streifen mit einem Feld je Akkord. Hört das Kind nach einem Takt auf, spielen
  die übrigen Takte dasselbe (`ta_fill`), keiner bleibt stumm. Bei zwei Mustern im Wechsel hört es länger zu.
- Gespeichert in `proj.swing` (Byte ohne Aufgabe seit den Grooves): 0 bedeutet 1/16 und 100 %, wie bisher.
- Tests: `tests/baukasten/tape*.xy`. Gemessen gegen 35f735a: rund 7,7 KB Flash, rund 100 B RAM mehr.

Geprüft: Simulator Standard und m-card, WASM (Kind-Test), Firmware-Bau. Auf dem FM-1 noch nicht.

## 0.9.0

Wunsch von HeiaH (25.12.2026, 17:52): die klareren Zeichen aus ChatGPTs zweiter Runde übernehmen, dazu ENV und LFO, das Tutorial passend dazu.

### Klarere Zeichen

Verglichen wurden ChatGPTs 40 Ansichten mit dem Stand 0.8.0. Übernommen ist, was ohne Lesen leichter zu verstehen ist:

| Wo | Bisher | Jetzt |
|---|---|---|
| Harmonie (Taste, Kopfzeile, Menü, Tutorial) | drei Stufen, fast gleich wie ARP | drei Ringe: drei Töne zugleich |
| Swing | vier versetzte Kugeln | eine Schaukel, sie schwingt weiter, je mehr Swing |
| Anschlagstärke eines Schritts | wachsender Pilz | vier steigende Balken |
| Länge eines Schritts | graues Lineal | ein Ton zwischen zwei Wänden, er füllt den Platz |
| Hi-Hat zu und offen | kaum zu unterscheiden | Deckel liegt auf, Deckel steht schräg offen |
| Stumme Spur (GLO zweimal) | Schrägstrich | durchgestrichener Lautsprecher |
| Kopieren, Einfügen, Verdoppeln | graue Vierecke | zwei Blätter, Pfeil in die Ablage, zwei gleiche Blöcke |
| Speichern und Öffnen | kleiner Pfeil | großer Pfeil hinein oder heraus |
| Papierkorb, schlafendes Modul, Bass mit den Akkorden | ragten über ihre Karte | passen auf die Karte, Plus als eigenes Zeichen |

Behalten sind Hase und Schildkröte fürs Tempo (sie wechseln mit dem Tempo und kommen im Tutorial vor), die Balken für die Geschwindigkeit (ein Doppelpfeil heißt schon „zweiter Druck") und HeiaHs übrige Schlagzeugzeichen.

Das Tutorial zeigt dieselben Zeichen: Groove und Harmonie stehen beim Festhalten von HOME neben der Taste, die drei Regler im Groove-Kapitel haben ihr Reglerzeichen über dem Takt, Stummschalten zeigt den Lautsprecher, Speichern den Pfeil in die Ablage.

### ENV: wie ein Ton anfängt und aufhört

Die Taste ENV öffnet den Verlauf der gewählten Spur als Bild. Jeder Regler hat darin seinen Teil in seiner Farbe:

| Regler | Bild | Was man hört |
|---|---|---|
| K1 Start | blaue Wand oder Schräge | sofort da oder weich herein |
| K2 Fall | grüner Bogen | kurz gezupft oder langsam leiser |
| K3 Hold | gelbe Höhe | so laut bleibt er, solange die Taste unten ist |
| K4 Release | oranges Dreieck | hört gleich auf oder klingt nach |

Der lila Balken darunter ist die gedrückte Taste. Klingt ein Ton, läuft ein heller Punkt auf der Kurve mit.

### LFO: was sich von selbst bewegt

| Regler | Bild | Auswahl |
|---|---|---|
| K1 Moves | Zeichenreihe oben | aus, Filter, Tonhöhe, Lautstärke, links und rechts, Wellenform |
| K2 How far | drei Punkte rücken auseinander | wie weit |
| K3 Speed | Balken wie bei ARP | ein Takt bis 1/32, im Tempo des Songs |
| K4 Shape | die Welle selbst | rund, an und aus, hinauf, hinab, Würfel |

Das gewählte Zeichen bewegt sich im Bild so, wie es sich im Klang bewegt.

### Für beide

- Drehen ist Ausprobieren: Nur die Klangerzeugung hört es, das Projekt ändert sich erst mit SEL. HOME verwirft, HOME+REC nimmt
  den letzten Schritt zurück. Ohne laufenden Song spielt ein kurzer Ton von selbst.
- Sie gehören zum Klang: Ein Druck auf PRESETS bringt den Verlauf und die Bewegung des neuen Klangs mit.
- Auf dem Schlagzeug gehen sie zur Melodie (jede Trommel hat ihren eigenen Verlauf, der kommt mit der zweiten Ebene). MIDI-Spuren haben keinen.
- Eine Bewegung, die ein Werksklang schon hat und die nicht in die fünf Ziele passt, bleibt als „Mine“ am Anfang der Reihe stehen.
- Der 303-Klang hat keinen Hold, dort ist K3 leer.
- Noch nicht vorn, geplant für die zweite Ebene: Filterverlauf, Verlauf je Trommel, die beiden freien Verläufe, Drift, der gemeinsame LFO.

### Im Tutorial

Zwei kurze Schritte nach den vier Klangreglern, vor FX (jetzt 23 Schritte): ENV drücken, K1 bis zum weichen Start und zurück, SEL;
LFO drücken, zwei Bewegungen anhören, K2 weit und wieder still, SEL. Beide Enden werden gehört, bevor es weitergeht. Die übrigen
Regler kommen im eigenen Kapitel beim ersten Öffnen nach dem Tutorial, das dort weitermacht, wo der Schritt aufgehört hat
(`knobs` in `tu_mods`, `tu_half`). Wer das Tutorial überspringt, bekommt dort alle vier. Der Start dreht im Tutorial nur bis 78
(rund 0,3 s) und Fall nur bis 40 herab: Darüber und darunter ist von einem kurzen Ton kaum etwas zu hören.

- Größe beider Module mit Tutorial: 7,1 KB Flash, 80 Byte RAM (geplant waren 13 KB). Danach frei: m-card 108.108 Byte Flash, 27.016 Byte RAM.
- Dateien: `app/baukasten_env.c`, `app/baukasten_env_view.c`. Tests: `env.xy`, `env_first.xy`, `lfo.xy`, `lfo_first.xy`,
  `groove.mjs app.wasm 1 20 env` und `lfo`.

## 0.10.0: Melodie geht weiter

Wunsch von HeiaH (24.12.2026): Nach der aufgenommenen Melodie schlägt MYCEL vor, wie sie weitergehen könnte. SEL behält, HOME
verwirft. Zusage zum Bau am 25.12.2026 („Ok gut weiter“). Der Baustein liegt auf HOME und der dritten weißen Taste.

Das Gespielte ist die Frage und bleibt, wie es ist. Dahinter war bisher nichts oder nur seine Wiederholung. Dort steht jetzt die
Antwort, sofort zu hören und zu sehen. Ein Takt über vier Akkorde wird Frage, Antwort, Frage, Antwort. Ist kein Platz mehr, wird
die Spur doppelt so lang (höchstens 16 Takte).

| Regler | Bild | Auswahl |
|---|---|---|
| K1 Idea | kleine Tonfolgen | aus, hinauf, hinab, umgedreht, Echo, Würfel (jeder Klick eine neue) |
| K2 Bars | helle und farbige Kästen | wie viele Takte |
| K3 New | Balken | nur der Schluss, die Hälfte oder alles ist neu |
| K4 Rhythm | Striche | weniger Töne, gleich, später, mehr |

- Creme ist gespielt, Lila ist vorgeschlagen, darüber die Farbe des Akkords in diesem Takt.
- Auf den starken Zählzeiten stehen Töne des Akkords, dazwischen Töne, die dazu passen. Die letzte Antwort endet auf dem Grundton.
- SEL behält, HOME+REC nimmt auch das noch zurück. HOME stellt genau das Gespielte wieder her. Speichern geht erst nach der Antwort.
- Ohne laufenden Song spielt der letzte gespielte Takt mit der Antwort einmal von selbst.
- Auf einer leeren Spur kommt ein Bild: erst spielen. Vom Schlagzeug geht es zur Melodiespur.
- Eine noch nicht behaltene Vorschau in einem anderen Baustein geht beim Öffnen verloren, wie bei FX, ARP, ENV und LFO.

Im Tutorial ein Schritt direkt nach der Melodie-Aufnahme (jetzt 24): HOME festhalten, dritte weiße Taste, Frage und Antwort einmal
anhören, dann HOME mit Kreuz oder SEL mit Haken. Beide blinken, beide gelten. Gibt es nichts zu beantworten, entfällt der Schritt.
Die vier Regler kommen im eigenen Kapitel beim ersten Öffnen danach.

- Größe mit Tutorial: Flash 6.888 Byte (m-card) und 7.008 Byte (Standard), kein RAM. Geplant waren 5 KB. Danach frei: m-card 101.208 Byte Flash, 27.016 Byte RAM.
- Dateien: `app/baukasten_melody.c`, `app/baukasten_melody_view.c`. Tests: `melody_more.xy`, `melody_first.xy`,
  `groove.mjs app.wasm 1 20 melody`, im Tutorial `walk.xy` (SEL) und `nosave.xy` (HOME).

Geprüft: Simulator Standard und m-card, WASM (Kind-Test mit 14 Zufallsfolgen), Firmware-Bau. Auf dem FM-1 noch nicht gehört.

## 0.10.0: Song und Live

HeiaH am 25.12.2026 („Ok gut weiter“): aus dem Loop soll ein Song werden, und Live baut Spannung auf, die auf der Eins fällt.
Beides gehört mit eigenen Schritten ins Tutorial, Live ist dessen Finale.

### Song: ruhig und voll im Wechsel

HOME und die vierte weiße Taste. Der Loop bleibt einer: Ein ruhiger Teil, in dem manches schweigt, und der ganze Loop
wechseln sich von selbst ab. Was man am Loop ändert, gilt in beiden Teilen.

| Regler | Auswahl |
|---|---|
| K1 | aus, ohne Kick, ohne Schlagzeug, nur Akkorde, nur Melodie, nur Schlagzeug |
| K2 Quiet | 1, 2, 4, 8 oder 16 Takte ruhig |
| K3 Whole | 1, 2, 4, 8 oder 16 Takte voll |
| K4 Into it | was hinüberführt: nichts, Wirbel, Rauschen, beides |

- Jeder Dreh ist sofort dort zu hören, wo er etwas ändert. SEL behält und spielt gleich den Übergang vor, HOME verwirft, HOME und
  REC nimmt zurück.
- K1 überspringt ruhige Teile, die es in diesem Loop nicht gibt (es bliebe nichts übrig oder es fehlte nichts).
- Beim Aufnehmen, in Live und wenn man an etwas arbeitet, das im ruhigen Teil schweigt, bleibt der ganze Loop an.
- Die Übersicht zeigt schweigende Spuren dunkel. Oben steht das Song-Zeichen, sobald der Loop ein Song ist.
- Gespeichert in zwei freien Bytes des Projekts (`pats.weave[0].rsv[0..1]`, beide 0: kein Song). Alte Projekte klingen wie vorher.

### Live: Spannung und Drop

HOME und die fünfte weiße Taste. K1 zieht an, SEL lässt fallen: Auf der nächsten Eins ist alles auf einmal wieder da, mit Kick
und offener Hi-Hat. HOME lässt ohne Drop los.

| Regler | Auswahl |
|---|---|
| K1 Tension | 0 bis 100 |
| K2 How | Rise (dünner, Rauschen), Dive (dumpf), Roll (Wirbel), Stuck (hängt, erst Schläge, dann Achtel), Empty (eins nach dem anderen geht) |
| K3 Drop in | in 1, 2 oder 4 Takten |
| K4 Silence | 0, 1 oder 2 Schläge Stille davor |

- Der Drop liegt im Sequencer (`app/seq/bk_song.c`), nicht in der Anzeige, und trifft das Sechzehntel genau.
- Wer erst im letzten Augenblick drückt, bekommt den Drop trotzdem auf dieser Eins, dann ohne die Stille.
- Im Projekt steht davon nichts.
- Nachgemessen (Simulator, 120 BPM, Standard): Einsatz genau auf der Eins, davor knapp ein Schlag Stille. Rise, Stuck und Empty
  sind auf der Eins vorher 8 bis 13 dB leiser als beim Drop, Dive und Roll fast gleich laut: dort macht es der Klang.

### Im Tutorial

Jetzt 26 Schritte. Song kommt vor dem Speichern: HOME und Taste, zwei ruhige Teile hören, SEL, einmal den Übergang hören. Live
kommt zuletzt: PLAY, anziehen, SEL, und der Drop geht ins Fest über. Ohne freien Platz entfällt nur das Speichern. Die übrigen
Regler kommen im eigenen Kapitel beim ersten Öffnen danach.

### Größe und Tests

- Gegen 139198b: 9.676 Byte Flash (m-card) und 9.584 Byte (Standard), 64 und 32 Byte RAM. Danach frei: m-card 91.444 Byte Flash und
  26.952 Byte RAM, Standard 79.436 und 26.920.
- Dateien: `app/seq/bk_song.c`, `app/baukasten_song.c`, `app/baukasten_song_view.c`, `app/baukasten_live.c`, `app/baukasten_live_view.c`.
- Tests: `song.xy`, `song_first.xy`, `drop.xy`, `drop_first.xy`, im Tutorial `walk.xy` und `nosave.xy`, dazu
  `groove.mjs app.wasm 1 20 song` und `live`.

Geprüft: Simulator Standard und m-card, WASM (Kind-Test mit 12 Zufallsfolgen), Firmware-Bau. Auf dem FM-1 noch nicht gehört.

### Noch nicht vorn

- selbst wählen, welche Spuren im ruhigen Teil schweigen
- mehr als zwei Teile, eigene Reihenfolge, Anfang und Schluss
- weitere Würfe in Live, gespeicherte Live-Einstellungen

## 0.11.0: Song aus Teilen

HeiaH am 25.12.2026: aus dem fertigen Loop (Patterns und Akkordfolge) soll eine Seite Vorschläge für Build, Drop, Climax,
Interlude, Intro machen, die man auswählt und aneinanderkettet. Sie ersetzt den Wechsel aus ruhig und voll von 0.10.0.

### Bedienung (HOME und vierte weiße Taste)

- Beim ersten Öffnen steht schon ein ganzer Song da. Wie in FX und ARP ist alles sofort zu hören, SEL behält, HOME verwirft.
- Jeder Teil hat ein Zeichen und eine Form, deren Höhe die Energie zeigt. Beides ist überall dasselbe: Bild, Leiste, Tutorial,
  Kopfzeile der Übersicht (dort steht der Teil, der gerade läuft).

| Griff | Wirkung |
|---|---|
| Weiße Taste 1 bis 8 halten | Intro, Loop, Build, Drop, Break, Interlude, Climax, Outro anhören; noch einmal: andere Fassung |
| dazu weiße Taste 9 bis 16 | setzt ihn auf diesen Platz (nie mit Lücke) |
| Weiße Taste 9 bis 16 allein | springt dorthin; steht alles still, beginnt PLAY dort |
| Schwarze Taste 1 bis 8 | Instrument in diesem Teil aus oder an, das letzte bleibt (LAST ONE) |
| K1 | Song: aus, eigener, fünf fertige, Würfel |
| K2 | Fassung des Teils, bis zu fünf; was der Loop nicht hergibt, fehlt |
| K3 | 1, 2, 4, 8, 16 Takte; darunter fällt der Teil weg |
| K4 | Übergang: nichts, Wirbel, Anstieg, beides, Stille |

- Der Teil, an dem man dreht, wiederholt sich, bis vier Sekunden Ruhe ist. Bei K4 hört man stattdessen sein Ende.
- Build zieht von selbst an (die Spannung aus Live), Drop und Climax landen mit Kick und offener Hi-Hat. Ein Outro am Ende hält
  den Song an, sonst geht er von vorn los.
- Der Loop bleibt einer: Wer eine Spur ändert, ändert sie in allen Teilen. Beim Aufnehmen, in Live und an einer Spur, die in
  einem Teil schweigt, läuft der ganze Loop.

### Gespeichert

- Drei Bytes je Teil in `pats.weave[0..7].rsv[0..2]`: 0x80 und Art und Fassung, Takte und Übergang, eigene Spuren (ein Bit je
  Spur). Erstes Byte 0: hier endet der Song.
- Der Song aus 0.10.0 (erstes Byte unter 0x80) wird beim Lesen zu Break und Loop. Fünf davon, gespeichert mit 0.10.0: als WAV Byte
  für Byte gleich.
- **Rückweg:** 0.10.0 liest die neuen Teile falsch. Der Loop ist davon nicht betroffen, der Song ist dort neu zu wählen.

### Im Tutorial

Der Song-Schritt bleibt einer: HOME und Taste, den Vorschlag hören, SEL. Es sind weiter 26 Schritte. Das eigene Kapitel zeigt
danach: anderer Song (K1), an einen Platz springen, andere Fassung (K2), Stern halten und auf einen Platz setzen, SEL.

Auf der Probier-Seite bleiben mit der Maus die ersten acht weißen Tasten in Harmony und Song unten, bis die nächste kommt
(`mycel_hold()` in `app/web.c`).

### Größe und Tests

- Gegen 44e9dc7: 5.616 Byte Flash (m-card), 5.640 Byte (Standard), je 192 Byte RAM. Danach frei: m-card 85.828 Byte Flash und
  26.760 Byte RAM, Standard 73.796 und 26.728.
- Dateien: `app/seq/bk_song.c`, `app/baukasten_song.c`, `app/baukasten_song_view.c`.
- Tests: `song.xy`, `song_first.xy`, `drop.xy` (Song und Live zusammen), `tutor/walk.xy`, `tutor/nosave.xy`, `groove.mjs app.wasm 1 20 song`.
  `expect` kennt jetzt sgkind1..8, sgway1..8, sgbars1..8, sglead1..8, sgn, sgat, sgkept, sgpending; sgpart, sgsoft, sgfull und
  sgkind, sglead ohne Nummer gibt es nicht mehr.
- Die Firmware hat kein `memmove`; nur der Bau für das Gerät merkt das.

Geprüft: Simulator Standard und m-card, WASM mit Kind-Test, Firmware-Bau. Auf dem FM-1 noch nicht gehört.

### Noch nicht vorn

- einen Teil dazwischenschieben oder verschieben (setzen ersetzt)
- mehr als acht Teile, andere Patterns je Teil

## 0.11.1: gleicher Inhalt, mehr freier Platz

Testversion auf eigenem Branch. Bedienung, Klang und Projekte sind die von 0.11.0, geändert ist nur der Bau. Drei Schritte:

| Schritt | m-card | Standard |
|---|---|---|
| Compiler pi32v2-llvm 23.1.8-6 statt 23.1.8-1 | +6.248 Byte | +5.312 Byte |
| `app/baukasten*.c` in `tools/size_fns.py` (die Liste kannte MYCELs Dateien nicht) | +1.904 | +1.792 |
| Bluetooth-Starttabelle gepackt (`tools/base_patches/`) | +3.136 | +3.140 |

- Den Compiler gibt es jetzt unter
  `https://github.com/tidelands/pi32v2-llvm/releases/download/pi32v2-23.1.8-6/pi32v2-llvm-23.1.8-6-linux-x64.tar.xz`,
  SHA-256 `18573c12d80b9c94d69b5a977e6a1f971d8c79729eec958a7bf882fe6d35a983`. Er gehört nach `~/.pi32v2-llvm`, `current`
  zeigt darauf (oder `FM1B_OPEN_TC=…/bin`). Mit dem alten baut MYCEL weiter, nur größer.
- `build.sh --mycel` legt den Patch für Geräte-Builds über `base/` und nimmt ihn wieder weg. Das klassische SHROOM, sein CI
  und seine Compiler-Version bleiben, wie sie sind.
- Der Simulator nutzt weder den Compiler noch den Patch: Klang, Tempo und Bluetooth zeigt nur der FM-1.

## 0.11.2: mehr Platz, weniger Last und vier Korrekturen aus LOOM-8 v0.45

Testversion auf eigenem Branch, aufgesetzt auf 0.11.1. Bedienung, Ansichten und Projektformat sind unverändert. Messwerte,
Herkunft und was weggelassen wurde: [LOOM-045-MYCEL.md](LOOM-045-MYCEL.md).

- Rund 31 KB mehr freier Flash (m-card), 26 KB (Standard). Dafür 6,4 KB weniger freies RAM.
- Behoben: Patterns weg nach zwei abgebrochenen Speichervorgängen, verschluckter Drum-Schlag, hängende MIDI-Note 0,
  verspäteter Takt nach einem MIDI-Sprung mitten im Takt.
- Zeigt der FM-1 einen Fehler, dieselbe Stelle mit 0.11.1 prüfen: Tritt er dort auch auf, kommt er nicht aus 0.11.2.

## 0.12.0: hinter jeder Seite geht es weiter

Testversion, aufgesetzt auf 0.11.2. HeiaH am 29.12.2026: „ne mach jetzt schon. inklusive tutorial update“. Alles, was MYCEL
aus SHROOM/LOOM noch fehlte, hat jetzt seinen Platz ([Funktionsplan](https://claude.ai/artifact/NHSSoDK61ntfPHRV5RnJyQ)).
**„SELECT drehen geht tiefer“ ist eine Annahme aus dem Plan, von HeiaH noch nicht bestätigt.**

Bedienung:

- SELECT nach rechts blättert tiefer, nach links zurück, HOME führt sofort nach vorn. Striche unter der Kopfzeile zeigen, dass
  es weitergeht und wo man ist. Die vorderen Seiten sind geblieben, wie sie waren.
- SEL öffnet, wenn kein Vorschlag offen ist, die Liste der Seite (kopieren, speichern, Klangerzeuger, Samples …).
- Ein Schritt im Raster gehalten: SELECT blättert durch Verschieben, Tricks, Bedingung, Akkord und Reglerwerte nur für diesen
  Schritt; SEL öffnet seine Liste.
- In der Übersicht wählt SELECT weiter die Spur, im Raster die Takte.

| Von hier | geht es tiefer zu |
|---|---|
| Sound | alle Seiten des Klangerzeugers, Filter, Trommel-Filter und -Hüllkurve; Liste: eigene Klänge und Sets, Zufall, Samples |
| Mixer | Solo und nur Hall, Klangregler, Effekt der Mischung, DJ-Filter, Kompressor und Pump |
| ENV, LFO | Filter- und freie Hüllkurven; Drift, Pump, gemeinsamer LFO |
| ARP | Akkordquelle, Akkord lernen, Hold, Rhythmus, Stil, Zufallsspieler |
| FX | Effekt 2, Feineinstellungen, FX I und FX II |
| Groove | Muster als Ganzes; Liste: Einzelrhythmen, Groove-Arten, drehen |
| Harmony | Kette aus acht Folgen, Lage, Akkordspur, wer folgt, Akkorde je Schritt |
| Song | Patterns und Stummschaltung je Teil, freie Reihenfolge der Teile |
| Live | 24 Throws auf den Tasten, Weave, beides aufgenommen, Automation (MOD) |
| Übersicht, SEL, Schraubenschlüssel | Werkstatt: Aufnahme, Einstellungen (MIDI, Bluetooth, USB), Farbton, Autosave, Tastenhelligkeit, Zustand und Version; Liste: neues Projekt |

Anders als in 0.11.2:

- Das Feld in Harmony und Groove (mitlaufender Bass, Ausblenden) öffnet SEL, nicht mehr SELECT.
- Regler, die während der Aufnahme gedreht werden, nehmen die Bewegung auf (ein Wert je Schritt).
- Nach der letzten Auswahl im SEL-Menü kommt ein sechstes Feld, der Schraubenschlüssel.

Tutorial: ein Schritt mehr nach den vier Klangreglern (jetzt 27): SELECT zweimal nach rechts, dann HOME zurück. Beim ersten
Öffnen einer tieferen Seite kommt ein kurzes eigenes Kapitel: SELECT noch einmal, dann SEL, und die Liste bleibt offen.

Noch nicht drin: große Schrift, Ansage für Screenreader, Farbthemen über die drei Töne hinaus, mehrfaches Rückgängig und was in
LOOM v0.45 neu ist (euklidischer Arp, Stereo-Einzelspuren). LOOMs Diagnoseseite ist auf vier Werte gekürzt; Absturzberichte liest
weiter der Browser.

- Dateien: `app/baukasten_deep.c` (Logik), `app/baukasten_deep_view.c` (Bild). Die klassischen Seiten werden geliehen:
  `dp_in()`/`dp_out()` stellen `ui.page` und die Spur nur für die Dauer eines Aufrufs um.
- MYCELs eigene Einstellungen: `rsv[0]` (0x40: Einzählen, Art der Aufnahme), `rsv[1]` (ab 0x30: Ton, Autosave).
- Tests: `deep.xy`, `deep_first.xy`, `deep_play.xy`, `deep_work.xy`, `tutor/walk.xy`, `tutor/nosave.xy`.
- `build.sh --mycel --web` legt den Base-Patch jetzt auch an (seit 0.11.2 ging der Browser-Bau nicht).
- Frei danach: m-card 50.848 Byte Flash und 9.904 Byte RAM, Standard 38.012 und 10.544.

Geprüft: Simulator Standard und m-card, Zufallsdrücken mit Speicherprüfung (ASAN), WASM mit Kind-Test, Stapeltiefe,
Firmware-Bau. **Auf dem FM-1 noch nicht gelaufen**, auch 0.11.1 und 0.11.2 nicht.

## 0.13.0: HOME wird nur noch getippt, der Pfeil zeigt die Richtung

Testversion, aufgesetzt auf 0.12.0. HeiaH am 29.12.2026: „das tutorial zeigt zu ungenau in welche richtung ein regler gedreht
werden soll … lieber ein pfeil der länger wird und sich dessen kopf in die richtung wächst“ und „home gedrückt halten plus was
anderes ist ein sehr schlechter shortcut, wir braucgen was anderes“. HeiaH hat keinen Ersatz genannt, dieser hier ist ein
Vorschlag und noch nicht bestätigt.

**Regler im Tutorial:** Ein Pfeil läuft am Regler entlang, wird länger und sein Kopf größer, in die Richtung, in die man dreht.
Er beginnt dort, wo der Regler gerade steht, und endet, wo es hingehen soll. Die weißen Punkte sind weg.

**HOME:** nie mehr halten, immer eins nach dem anderen und ohne Zeitlimit.

| Tippen | Wirkung |
|---|---|
| HOME | Die HOME-Karte öffnet sich über der Seite und bleibt offen |
| dann eine Taste, einen Knopf oder einen Regler | wie bisher HOME + diese Taste: Spur, Modul, Raster, Mixer, ENV/LFO/ARP/FX, REC = zurück, PLAY = wieder vor, im Raster kopieren/einfügen/verdoppeln, Regler auf Anfang. Danach ist die Karte zu |
| dann noch einmal HOME | ganz nach vorn in die Übersicht |
| HOME, solange etwas offen ist (Vorschlag, Frage, Liste, Kapitel) | nein: nur das wird geschlossen |

Lange gedrückt halten schadet nicht, es ist dasselbe wie antippen. Wer aus Gewohnheit HOME hält und die Taste dazu drückt,
bekommt dasselbe wie vorher.

Abgleich mit unseren Regeln (`docs/ux/MYCEL-GRIFFREGELN.md`, Branch `mycel`):

| Regel | Ergebnis |
|---|---|
| Tasten spielen; tun sie etwas anderes, füllen sie das Bild | passt, die Karte füllt das Bild |
| HOME = zurück | passt mit Abstrich: von einer Seite nach vorn sind es zwei Tipps statt einem |
| Derselbe Knopf noch einmal ändert nur, was die Tasten tun | HOME ist die eine Ausnahme: noch einmal führt nach vorn |
| Ein Vorschlag geht nur durch HOME verloren | passt. Dadurch gibt es die Karte erst, wenn der Vorschlag angenommen oder verworfen ist |
| HOME + Taste ist nur eine Abkürzung (Regel 6) | überholt, Halten gibt es nicht mehr |
| Was blinkt, ist der nächste Druck; ruhig leuchten = halten, blinken = tippen | einfacher: HOME blinkt immer |

Folgen:

- Einen einzelnen Regler auf Anfang stellen, während ein Vorschlag offen ist, geht nicht mehr: HOME verwirft den ganzen Vorschlag.
- In Harmony wählt man die Akkordtasten (HOME, W1 ein zweites Mal), bevor man an den Reglern dreht, oder nach SEL.
- Aus einem Modul führt HOME, HOME in die Übersicht, nicht mehr auf die Seite, von der man kam.
- Bei der Aufnahme liegt die Karte über dem Band. HOME, HOME führt nach vorn, REC läuft weiter.
- Weiter gehalten wird nur, was man dabei bearbeitet: ein Schritt im Raster (mit K1 bis K4, SELECT), ein Akkord oder Songteil,
  der auf seinen Platz soll.
- EDIT-Tasten B9 bis B11 sind auf der Karte dunkel, wenn man nicht im Raster ist.

Tests: `tests/baukasten/home_grip.xy` (neuer Griff), alle anderen Abläufe auf Tippen umgestellt. Nur im Simulator und im Browser
geprüft, auf keinem echten FM-1.

## 0.14.0: ein Papierkorb für alles

Testversion, aufgesetzt auf 0.13.0. HeiaH am 31.12.2026 über das Löschen: „achso und ich fand den shorcut zum löschrn cheiße“.
Welches Löschen gemeint war, stand nicht dabei. Gelesen als: der Griff, den das Tutorial mit dem Papierkorb zeigt (HOME, dann
REC). REC heißt aufnehmen, nicht löschen, und der Griff nahm in Wahrheit nur den letzten Schritt zurück. Der Ersatz ist ein
Vorschlag und noch nicht bestätigt.

**HOME antippen, dann die letzte weiße Taste: der Papierkorb.** Er steht auf der HOME-Karte immer an derselben Stelle. Über ihm
steht, was hineinfällt. Ist nichts da, bleibt die Taste dunkel.

| Wo man ist | Was wegkommt |
|---|---|
| Übersicht, Klang, Mixer, Groove, Melody | alle Töne der Spur (ihr Pattern in diesem Teil, auch aufgenommene Reglerbewegungen) |
| Raster beim Schlagzeug | die eine Trommel, die das Raster gerade zeigt |
| Harmony | die Akkorde dieses Teils |
| FX, ARP, LFO | der Effekt, das Arpeggio, die Bewegung |
| Song | die Songteile |
| während der Aufnahme | die Aufnahme endet, die Spur ist leer |

- Keine Rückfrage: HOME, REC holt es zurück. REC mit dem Pfeil auf der Karte heißt jetzt nur noch „ein Schritt zurück“.
- Ein einzelner Schritt geht wie bisher durch Antippen im Raster weg, ein Vorschlag durch HOME.
- Das Tutorial zeigt den Papierkorb statt HOME, REC.
- SEL in der Übersicht: das fünfte Feld ist derselbe Papierkorb. Vorher stand dort ein Besen, der nur auf das Raster verwies.
- Unverändert: „Entfernen“ in der Liste von Harmony und die Löschpunkte in den Listen der tieferen Seiten. Auf den tieferen
  Seiten, in Live und bei der Hüllkurve (ENV) ist die Taste dunkel.

Abgleich mit den Griffregeln: Die Karte füllt das Bild und zeigt, was die Taste tut; eine Taste, überall dieselbe Bedeutung;
dunkel heißt „nichts da“; gefragt wird nur, wo es kein Zurück gibt. Reibung: Es bleibt bei einem Schritt zurück. Wer danach
etwas anderes ändert, kann das Gelöschte nicht mehr holen.

Test: `tests/baukasten/bin.xy`. Nur Simulator und Browser, kein echter FM-1.

## Nach 0.14.0, noch ohne Versionsnummer: der Papierkorb in der Hand

HeiaH am 31.12.2026 zu 0.14.0: „ja aber auch clips i meditor seq und so weiter. also das man jedes platzierbare element von
mycel auch direkt löschen kann“.

**HOME, letzte weiße Taste: Der Papierkorb liegt in der Hand.** Jedes Ding der Seite liegt auf seiner Taste, mit einem kleinen
roten Papierkorb. Die Taste antippen, und dieses eine ist weg. SEL wirft alles auf einmal weg, HOME hört auf.

| Seite | Was auf den Tasten liegt | SEL |
|---|---|---|
| Übersicht, Klang, Mixer, Groove, Melody, ENV | die Clips der acht Spuren (schwarze Tasten) | der Clip der gewählten Spur |
| Raster | die Schritte, OCT- und OCT+ blättern | der ganze Clip |
| Raster beim Schlagzeug | die Schritte der gezeigten Trommel, schwarze Tasten zeigen eine andere | diese Trommel |
| Harmony | die Akkorde auf ihren acht Plätzen; ein leerer Platz wird übersprungen | alle Akkorde |
| Harmony, tiefer: Kette | die Akkordfolgen | alle |
| Song | die Teile, die übrigen rücken auf | der Song |
| Song, tiefer: Szenen | die Szenen und die Clips der jetzigen | der Clip der gewählten Spur |
| Song, tiefer: Reihenfolge | die Plätze | alle |
| Live, tiefer | Schritte von Weave, Throws und Bewegungen | alle |
| FX, ARP, LFO | nur eines da: Es geht sofort weg | |

- HOME, REC holt zurück, was in einem Zug wegkam, solange es eine Sorte war. Bei Clips verschiedener Spuren ist es der letzte.
- Passt mehr als 25 Seiten Automation nicht in den einen Schritt zurück, fragt der Papierkorb vorher (`bin_ask.xy`). In 0.14.0
  ging sie still verloren; gefunden im Review vom 31.12.2026, nachgestellt.
- Dunkel bleibt die Taste in Live und in der Werkstatt. Gespeicherte Projekte auf ihren Plätzen löscht der Papierkorb nicht.
- Ein weiteres Ding dazu: eine Zeile in `bin_kind`, `bin_has`, `bin_key`, `bin_all` (`app/baukasten_bin.c`).

Tests: `bin.xy`, `bin_deep.xy`, `bin_ask.xy`.

## Nach 0.14.0, noch ohne Versionsnummer: der Hinweisplatz

HeiaH: das Löschen sei „schwer zu finden“, es brauche „so einen kleinen hinweis space welche kombos was bewirken … mit den
symbolen also was plus was ergibt was“. Nach drei ruhigen Sekunden zeigt der Streifen der kleinen Klaviatur, was auf dieser
Seite gerade geht, alle 3,5 Sekunden etwas anderes, einmal pro Runde wieder die Klaviatur. Eine Berührung holt sie zurück. Nie
beim Aufnehmen, bei einer Frage oder einem offenen Vorschlag. Alle Griffe werden nacheinander getippt.

Bis jetzt: HOME + letzte weiße Taste (Papierkorb), HOME + REC und HOME + PLAY (zurück, wieder vor), HOME + schwarze Taste
(Instrument), HOME + HOME (Übersicht), HOME + zweite weiße Taste (Akkordtasten), HOME + Regler (Anfangswert), SEQ + SEQ
(Schritte), SAVE + SAVE (Plätze). Code: `app/baukasten_hint_view.c`, Test: `hint.xy`.

## Review von 0.14.0 (31.12.2026), nachgestellt

1. Automation ab 26 belegten Seiten nach Löschen und Zurück weg: stimmt, oben behoben.
2. Geänderter Song-Vorschlag nach EDIT oder SEQ weg: stimmt, offen.
3. Der erste Druck auf SAVE speichert sofort in den offenen Platz: stimmt, so gebaut, offen.
4. HOME, REC startet die Aufnahme, wenn es nichts zurückzunehmen gibt: stimmt, offen.

## Für den nächsten Build (gesammelt, noch nicht gebaut)

- Raster, Klang auswählen: Der pulsierende Ring um die Taste wurde als langes Drücken gelesen (GPT und Gemini, Runde 4
  mit 0.2.4). Im Raster fehlt das kleine PRESS noch.
- Rückgängig mit mehr als einem Schritt.
