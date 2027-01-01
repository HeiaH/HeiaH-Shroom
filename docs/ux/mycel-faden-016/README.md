# MYCEL · Faden für den Auswahl-Papierkorb

**Designentwurf für Claude und HeiaH, Ziel 0.16.0.** Stand der Zeichendaten ist [0.15.1, cafa694](https://github.com/HeiaH/HeiaH-Shroom/tree/cafa694/app). Die Löschziele stammen aus [Claudes Entwurf cb7cddb](https://github.com/HeiaH/HeiaH-Shroom/blob/cb7cddb/app/baukasten_bin.c). Der Entwurf enthält ausschließlich eine Bedienprobe im Browser. Die Umsetzung in C liegt bei Claude.

**Nur im Modell üben. Auf dem FM-1 mit 0.15.1 kann HOME → W16 den Inhalt sofort löschen.** Siehe [bk_bin_it](https://github.com/HeiaH/HeiaH-Shroom/blob/cafa694/app/baukasten.c#L413-L427).

[Einzeldatei für Chrome herunterladen](https://raw.githubusercontent.com/HeiaH/HeiaH-Shroom/codex/mycel-faden-016/docs/ux/mycel-faden-016/index.html) · [17 Hinweisstreifen](proof/hints.png) · [Start](proof/start.png) · [Clips](proof/desktop.png) · [Kleines Display](proof/phone.png) · [Prüflauf](review.log)

Die HTML-Datei lokal speichern und in Chrome öffnen. Zeigt der Browser nur Quelltext, die Seite als `index.html` sichern. Die Beispiele brauchen weder Gerät noch Login. Ein Klick auf das LCD vergrößert die Ansicht. Über „17 Symbolhinweise“ öffnet sich die Zeichentafel. „Neu starten“ setzt alle drei Beispiele zurück.

![Die drei Bereiche und ihr Verhalten nach dem Löschen](proof/wall.png)

## In einer Minute ausprobieren

Bereich oben wählen, danach nacheinander auf die Tasten des Modells tippen. W zählt unten die weißen, B oben die schwarzen Tasten von links. HOME einmal antippen und loslassen. Die drei Aufgaben lassen sich unabhängig voneinander zurücksetzen.

| Bereich | Tasten im Modell | Erwartete Rückmeldung |
|---|---|---|
| Akkorde | HOME → W16 → W10 | G verschwindet. W10 bleibt leer, Am auf W11. W16 öffnet zuerst nur die Auswahl. Ein späterer eigener Druck auf W16 trifft den achten Akkord. |
| Songteile | HOME → W16 → W10 | Der Aufbau verschwindet. Der Drop rückt von W11 nach W10. Der Hinweis nennt den neuen Platz. |
| Clips | HOME → W16 → B5 | Clip T5 / P2 wird geleert, T3 bleibt gewählt. Die Instrumente bleiben im Modell erhalten. |
| Geteiltes Pattern | Clips → HOME → W16 → B3 | T3 / P1, Kettensymbol und „2 SCENES“. HOME bricht ab, SEL bestätigt. |
| Zu wenig Undo-Platz | Clips → HOME → W16 → B7 | Schloss und „UNDO FULL“. HOME führt in die Auswahl zurück. Der Clip und das bisherige Undo bleiben erhalten. |
| Ganze Folge | Akkorde oder Songteile → HOME → W16 → SEL | Die Anzahl der belegten Plätze und das Ziel erscheinen. Erst ein eigener Druck auf SEL löscht. HOME bricht ab. |
| Rückweg | In der Auswahl HOME, danach HOME → REC | Holt den letzten Schritt zurück. HOME → PLAY wiederholt ihn. Bei leerer Reihe oder bestätigtem SEL endet die Auswahl bereits automatisch. |

**Vorschläge zur Entscheidung.** Für einen gewöhnlichen Einzelplatz reicht ein Druck. Eine ganze Folge, das Leeren über SEL, ein geteiltes Pattern und das Verwerfen des Undo für einen anderen Clip verlangen im Modell eine Bestätigung. Dabei erscheinen das konkrete Ziel und die betroffenen Szenen. Das ergänzt Claudes Entwurf, der SEL direkt ausführt. Derselbe Browser-Doppelklick darf weder die Frage selbst bestätigen noch nach dem Nachrücken einen zweiten Teil entfernen. Für die Firmware müssen die Tastenflanken und das Loslassen separat getestet werden.

Innerhalb derselben Auswahl lassen sich mehrere gelöschte Akkorde oder Teile zusammen zurückholen. Für verschiedene Clips bleibt ein Schritt erhalten. Der Modellzustand ist flüchtig. Das Modell bildet den Effekt der Änderung ab. Es berechnet keine echten Referenzen, Speichergrenzen oder Klänge, arbeitet mit einer Beispielsituation bei 120 BPM und schreibt nichts auf das Gerät.

## Zeichen und Licht

- Die kleine Klaviatur leiht ihren Platz nach zwei Takten an eine Karte aus. In der Probe wechselt sie alle zwei Takte zurück. Nach einer Änderung hat der Rückweg Vorrang. Die Reglerleiste bleibt dabei stehen. In der Firmware weiterhin die bestehenden Bedingungen in [bk_hint](https://github.com/HeiaH/HeiaH-Shroom/blob/cafa694/app/baukasten_hint.h) beachten, etwa beim Aufnehmen, Lernen oder Halten.
- Die Tastenkappen zeigen die Eingabe, der Winkel trennt zwei einzelne Tastendrücke, rechts steht das Ergebnis. Der Ringpfeil an SELECT und PRESETS bleibt auch ohne Animation lesbar. Die 17 Karten übernehmen die Belegung aus der C-Quelle. In der Probe sind nur die Löschwege, passende Wechsel, Rückgängig und Wiederholen aktiv.
- HOME → B1–B8 zeigt acht Spuren mit der aktiven Spur. HOME → W16 zeigt Papierkorb und Ziel. Das Wort TRACK für zwei verschiedene Vorgänge entfällt.
- Verfügbare Ziele sind ruhig markiert. Im geführten Beispiel zeigt der violette Rahmen den nächsten Griff. Löschziele und SEL zur Bestätigung blinken nie. Das Schloss kennzeichnet Schutz, die Kette ein gemeinsam verwendetes Pattern. Rot und Gelb ergänzen die Formen.
- Pro LCD sind 240 × 240 Pixel verfügbar. Die Probe übernimmt 60 Masken, 63 Schriftzeichen und die drei Farbvarianten. Die roten Papierkörbe, die freie Zelle und der nachgerückte Songteil sind die zentralen Prüfstellen am Gerät.

## Übergabe an Claude

Im [verworfenen Probebau](https://github.com/HeiaH/HeiaH-Shroom/blob/cafa694/docs/ux/mycel-fm1-0151/REVIEW-0.15.0.md#L30-L32) stürzte `bin_deep.xy` ab. Beim Übertragen auf Faden gibt es **zwei** kurze Tabellen, [HOME](https://github.com/HeiaH/HeiaH-Shroom/blob/cafa694/app/baukasten_view.c#L569-L592) und [Hinweis](https://github.com/HeiaH/HeiaH-Shroom/blob/cafa694/app/baukasten_hint.h#L80-L84). Für beide dieselbe geprüfte Zuordnung von ID, Symbol und Ziel verwenden. Für eine unbekannte ID keinen Papierkorb aktivieren. Vor jedem Indexzugriff den Bereich prüfen. Die Übersicht unten gibt die Belegung in cb7cddb wieder. Spätere Änderungen müssen erneut mit der tatsächlichen Aufzählung abgeglichen werden.

| BIN-ID | Bereich | Einzelziel | Umfang von SEL bzw. direkter Aktion |
|---|---|---|---|
| 0 NO | kein Ziel | – | aus |
| 1 NOTES | Clips | B1–B8 | Clip der gewählten Spur |
| 2 SOUND | Drum | W1–W16, B wechselt Drum | angezeigte Trommel |
| 3 CHORDS | Akkorde | W9–W16 | Akkordfolge |
| 4 FX | Effekt | – | direkt aus |
| 5 ARP | Arpeggio | – | direkt aus |
| 6 LFO | Modulation | – | direkt aus |
| 7 SONG | Songteile | W9–W16 | alle Teile |
| 8 STEPS | Raster | W1–W16 | gewählter Clip |
| 9 BLOCKS | Kette | vorhandene Blöcke auf W | ganze Kette |
| 10 SLOTS | Songreihenfolge | W1–W8 | ganze Reihenfolge |
| 11 SCENES | Szenen | W1–W16, B1–B8 für Clips | gewählter Clip |
| 12 LANE | Steuerung | W1–W16 | betroffene Spur des Patterns |
| 13 WEAVE | Weave | W1–W16 | ganzes Weave-Pattern |
| 14 MOD | Automation | W1–W16 | ganze gewählte Automationsreihe |

Im Browser sind **1, 3 und 7** nachgebildet. Für die anderen Ziele ist die Tabelle eine Prüfliste. Insbesondere vor einer Übernahme prüfen, dass ein einzelner Druck auf HOME → W16 bei FX, ARP und LFO noch direkt wirkt. Die drei direkten Aktionen dürfen nicht wie eine folgenlose Auswahl angekündigt werden.

1. Vor dem Verwerfen der bisherigen Undo-Daten prüfen, ob der neue Schritt vollständig hineinpasst. In cb7cddb ist die Reihenfolge `bin_stage()` vor `bin_asks()` dafür kritisch. Bei zu vielen Automationsseiten oder fehlenden Patternseiten ohne Datenänderung abbrechen. Die bisherige 0.15.1-Schranke beibehalten.
2. Spur, Pattern und betroffene Szenen vor der Rückfrage bestimmen. Beim Bestätigen erneut prüfen. Ein inzwischen gewechseltes Ziel darf nicht unter einer alten Bestätigung gelöscht werden. Ein pauschales `bin_ask.sure` für die restliche Auswahl wäre zu weitreichend.
3. `bin.xy`, `bin_ask.xy` und `bin_deep.xy` am echten C-Stand wiederholen. HOME und Leerlaufhinweis für alle 15 IDs prüfen. Zusätzlich einen Szenenwechsel während der Rückfrage, einen gehaltenen W16-Druck und aufeinanderfolgende Löschungen auf zwei Spuren prüfen.

## Nachzeichnen und prüfen

Im Repository in diesem Ordner mit Python 3, Node, Playwright und Chromium ausführen. Für abweichende Browserpfade kann `CHROMIUM` gesetzt werden.

```sh
python3 pack.py
node review.cjs
```

`pack.py` liest aus dem Repository `app/baukasten_faden.h`, `app/baukasten_signs.c` und `app/baukasten_hint.h`. Es verbindet die Zeichendaten mit `layout.in`, `panel.css`, `display.js` und `study.js`. Die fertige `index.html` ist eigenständig. Der Browserlauf prüft das eingebettete HTML mit ausgeschaltetem Netz. Mit einer URL als Argument prüft er zusätzlich dieselbe Seite über HTTP. In dieser Cloud sperrt Chromium direktes Öffnen von `file://`. Der lokale Doppelklick auf einem privaten Rechner ist deshalb hier ungeprüft.

Die Bilder in `proof/` stammen aus der Browserprobe. Offene Punkte bleiben die echte LED-Helligkeit, das Verhalten der Tasten am FM-1, der C-Speicherbedarf und das Zusammenspiel mit Transport, Aufnahme und Projektdaten.
