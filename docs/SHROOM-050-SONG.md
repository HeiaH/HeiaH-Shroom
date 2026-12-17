# Vom ersten Loop zum ganzen Stück

[Gesamtreview für 0.5.0](SHROOM-050-REVIEW.md) · [Bedienplan](SHROOM-050-MASTERPLAN.md) · [Handbuch 0.4.26](SHROOM-HANDBUCH.md)

**Im Songbetrieb** ergeben 20 Takte bei 120 BPM genau 40 Sekunden bis zum letzten Taktende. Ein Motiv bleibt wiedererkennbar, obwohl die Besetzung fünfmal anders klingt. Hör beim zweiten Durchgang besonders auf den letzten Takt vor dem Drop.

## Heute spielbar mit 0.4.26

Nimm ein leeres Übungsprojekt mit dem Standardkit, C-Dur, 4/4 und 16 Steps pro Takt. Arbeite zunächst im Stopp. **HOME** öffnet Arrange, dort stellt **K1** das Tempo auf 120. **W** zählt die weißen und **B** die schwarzen Tasten jeweils von links. **ALGORITHM** wählt die Spur.

> **REC aus lassen.** Im Sequencer-Test konnte eine über den Scene-Wechsel gehaltene Aufnahmenote beim Loslassen das falsche Pattern verändern. Für dieses Stück genügen Steps und Scene-Links.

### 1 · Erst den vollen Groove bauen

1. **T1 → SEQ → Steps.** B1 für die Kick wählen, W1, W5, W9 und W13 antippen. B2 für die Snare wählen, W5 und W13 setzen. B3 für die geschlossene Hi-Hat wählen, W3, W7, W11 und W15 setzen. PLAY zum Anhören und noch einmal zum Stoppen.
2. **T3 → Steps.** Im blauen PLAY einen einzelnen Ton spielen, etwa D4 auf W6 in der Standardlage. Loslassen. SEQ allein eine halbe Sekunde halten, bis WRITE erscheint. SEQ loslassen und W3, W7 und W11 antippen. Auf der vierten Hi-Hat bleibt Platz. Die drei kurzen Töne sind das Motiv. T3 folgt im neuen Projekt dem Conductor, daher kann der gehörte Ton mit jedem Akkord wechseln.
3. **T2 und T4** brauchen hier leere, eingeschaltete Patterns. T2 liefert den Bass, ein polyphoner Synth auf T4 die Akkorde. Steht dort „–“, in Arrange die Spur wählen und K4 auf ein leeres Pattern stellen.

### 2 · Der vierte Takt macht den Unterschied

HOME halten, **SEL** tippen, beide loslassen. Von Live Pitch aus **SELECT** einen Klick nach links zu Harmony. Prüfe, dass Out auf T4 steht. Nur falls nötig mit B4 wählen. Ein zweiter Tipp schaltet den Ausgang wieder aus.

| Platz | K1 Style | K2 Move | K3 Color | K4 Time | PRESETS | Aktion |
|---|---|---|---|---|---|---|
| 1 | Jazz | ii V I | Orig | Bar | C | W9 anhängen |
| 2 | Bridge | I | Orig | Bar | C | W9 anhängen |

Drücke **W14**. Zähle pro Akkord vier Schläge. Die ersten drei Takte sind **Dm7 → G7 → Cmaj7**. Im vierten Takt wird **Cmaj7** erneut angeschlagen. Erst danach kommt wieder Dm7. PLAY/STOP beendet die Probe.

**Warum zwei Plätze?** Time gilt pro Akkord. Die einzelne ii–V–I beginnt schon im vierten Takt wieder bei Dm7. Der zusätzliche Platz lässt die Auflösung länger stehen. Später brauchen wir deshalb **Chain** als Link. **Slot1** würde nur die drei Akkorde wiederholen.

Drehe SELECT einen Klick weiter nach links zu **Band**. Stelle K1 Bass auf **T2** und K2 Voice auf **Auto**. Wähle mit K3 nacheinander die Scene-Nummern **1 bis 5** und stelle K4 bei jeder auf **Chain**. Das geht bereits vor dem Anlegen der Scenes. K3 wählt nur das Ziel zum Bearbeiten.

### 3 · Fünf Teile aus demselben Material

Zurück zu **Arrange**. Der volle Groove liegt auf S1. Tippe im Stopp nacheinander **W2, W3, W4 und W5** an. Warte vor jedem nächsten Tipp auf die neue Scene-Nummer. Jede leere Scene übernimmt die aktuellen Pattern-Verweise. Lass zunächst alle Spuren eingeschaltet.

**Nur S5 bekommt mehr Schlagzeug.** Auf S5 T1 wählen, SEQ → Steps → SEL → **COPY TO EMPTY**. Im frischen Übungsprojekt sollte T1 jetzt P2 zeigen. Wähle B5 für Clap und setze W5 und W13. Wähle B3 und ergänze W1, W5, W9 und W13. In S3 muss weiterhin T1/P1 ohne Clap liegen. Zur Kontrolle beide Scenes einzeln abspielen.

In bestehenden Projekten zuerst den Zielplatz prüfen. Ein Pattern ohne Noten kann Automation enthalten oder als Pause einer anderen Scene dienen. Der Befehl [sucht nach leeren Steps](../app/pages.c) und [ersetzt die Automationsspuren des Ziels](../app/ui.c). Bei fehlendem Platz können Locks fehlen.

Nun in **Arrange** jede Scene einmal anwählen und die genannten schwarzen Tasten **einmal kurz** tippen. Das nimmt die Spur nur aus dieser Scene. GLO-Mutes wirken über alle Scenes hinweg.

| Takte | Teil | Scene | In Arrange stummschalten | Was du hören solltest |
|---|---|---|---|---|
| 1–4 | Intro | W1 | B1, B2, B3 | T4 spielt die vier Akkordanschläge allein. |
| 5–8 | Build | W2 | B3 | Beat und Bass kommen dazu. Die Bassgrundtöne sind D2, G2, C2, C2. |
| 9–12 | Drop | W3 | keine | Das Motiv antwortet auf die Kick. |
| 13–16 | Interlude | W4 | B1, B2 | Das Motiv läuft über den Akkorden ohne rhythmisches Fundament. |
| 17–20 | Climax | W5 | keine | Bass und Kick kehren mit Clap und dichteren Hi-Hats zurück. |

### 4 · Von Hand performen oder den Ablauf speichern

**Live.** In Arrange unter SEL den Scene-Wechsel auf **next bar** stellen. W1 wählen und PLAY drücken. Im vierten Takt W2 tippen. Sobald S2 läuft, mit **HOME + FX** zu Throws. Mit PRESETS **S3** wählen. K1 Build langsam über die Hälfte drehen, K2 Space etwas anheben. Im vierten Takt von S2 **W16 DROP** einmal tippen und auf Throws bleiben, bis S3 läuft. Dann HOME für Arrange. Im letzten Takt von S3 W4 und im letzten Takt von S4 W5 wählen. Nach vier weiteren Takten stoppen.

Wenn du den vorgemerkten DROP abbrechen willst, auf Throws **vor STOP B11 CANCEL** tippen. W15 BACK fährt zusätzlich die Makros zurück. In 0.4.26 kann ein vorgemerkter DROP ohne vorheriges CANCEL oder BACK beim Neustart noch die Ziel-Scene auslösen.

**Song.** Im Stopp von Arrange mit SELECT auf **Song** wechseln. Bei leerem Song W1 bis W5 der Reihe nach tippen. Jede Taste fügt hier einen Slot ein. Mit K1 die Slots durchgehen und mit K3 jeweils vier Takte einstellen. K4 auf Stop, K1 zurück zu Slot 1, **SAVE** kurz drücken und PLAY starten. Die fünf Besetzungen sind gespeichert. Die von Hand gefahrenen Makros aus dem Live-Durchgang sind im Song nicht aufgezeichnet. Im Songbetrieb bestimmt der Song den Wechsel, W16 DROP ist gesperrt.

**Nur den Übergang üben.** Auf Song im Stopp mit K1 Slot 3 wählen, SEQ halten und PLAY tippen. Bei vier Takten Vorlauf hörst du wiederholt den Build und die ersten zwei Takte des Drops. Das funktioniert bereits heute. [Song und Übergangsprobe](../app/ui.c) · [Kettenwiedergabe](../app/seq/harmony.c)

## Vorschläge für 0.5.0 · Noch keine Gerätefunktionen

| Moment | Hilfe auf dem Display | Probe ohne Erklärung |
|---|---|---|
| Der Groove soll eine Variante bekommen | Kettensymbol an geteilten Patterns. Zwei auseinanderlaufende Pfeile führen zu einer eigenen Kopie auf einem wirklich unbenutzten Platz. | Clap nur in S5 hinzufügen. S3 und alle früheren Automationen bleiben gleich. |
| Die Kadenz läuft einen Takt zu früh los | Drei Akkordfelder neben vier Taktstrichen. Nach dem Anhängen füllt sich der vierte Platz. | Den Wiederbeginn zeigen können, ohne die Akkordnamen zu lesen. |
| Ein Akkord soll sich erst beim Drop ändern | Stift für den Entwurf, Dreieck für die laufende Folge und Uhr für den vorgemerkten Start. | Den Platz im Lauf öffnen und ändern, ohne die Begleitung zu unterbrechen. |
| Der Übergang sitzt noch nicht | Schleifenpfeil über der Grenze zweier Song-Slots als sichtbarer Hinweis auf SEQ + PLAY. | Dieselben sechs Takte zweimal üben, ohne den ganzen Song neu zu starten. |

Der entscheidende Hörtest folgt nach dem erneuten Laden des Übungsprojekts. Stimmen Akkordfolge, Pausen und die zusätzliche Clap auf S5 noch? Für diese Probe benutzen wir gespeicherte Töne und die Harmony-Kette. Ein mit CHORD LEARN gelernter Griff ist kein gespeicherter Mehrton-Step. Er blieb in der Host-Probe sogar nach dem Laden eines anderen Projekts aktiv. Vor dem Vergleich den Griff abschalten oder nach gesichertem Speichern neu starten.
