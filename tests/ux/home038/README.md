# HOME · Bedienprobe für 0.4.38

Dieser Test baut einen separaten Webemulator aus dem [Quellstand 0.4.37](https://github.com/HeiaH/HeiaH-Shroom/tree/a3c46ec616798937955528065de0b72b9884d9be). Der Patch gehört ausschließlich in die Testkopie. Der Webteil startet mit zwei kurzen Testfiguren, ohne gespeicherte Projekte zu laden oder zu sichern. Die 240 × 240 Pixel der vergrößerten Ansicht stammen direkt aus dem C-Renderer. Die Beschriftungen über den Tasten und die vier zusätzlichen Reglerfelder rechts sind Browserhilfen.

## Nachbauen

Vorausgesetzt sind vollständige Git-Historie einschließlich des verlinkten Commits, das passende initialisierte Submodul, GNU patch, die [Host- und Web-Toolchain](../../../BUILDING.md) und aktiviertes Emscripten. Im Stammverzeichnis des Projekts ausführen.

```sh
sh tests/ux/home038/preview.sh
python3 -m http.server 8080 --bind 127.0.0.1 --directory build/ux-home038
```

[Lokale Vorschau](http://127.0.0.1:8080/) öffnen. Das Skript meldet den separaten Ordner mit den Testbildern. Jeder Lauf erzeugt eine eigene Kopie in `build/ux-home038/study.*/`. Für eine Weitergabe der Vorschau genügt die erzeugte `index.html`. Keine FWSC erzeugen oder den Patch auf den Firmwarezweig anwenden.

## Sichtprüfung

1. **Probe starten.** B1 ist hell, B2 und B5 sind mittel, B3 ist schwach. B10 bleibt ohne passende Kopie aus. Die Helligkeitsabstände im Browser sind angenähert.
2. **K2 drehen.** Die Bassspur öffnet sich. HOME bis „Release HOME“ halten und loslassen. Die Bereiche erscheinen wieder. B2 leuchtet jetzt hell. Unter gehaltenem HOME bleibt das Zurücksetzen unterstützter Werte erhalten.
3. **B9, dann erneut HOME einrasten und B10.** „NOTES ONLY“ und das Ziel erscheinen. HOME bricht ab. Auf der Karte kennzeichnet ein Papierkorb W5.
4. **Rollen.** K1 folgt Drums, K2 Bass, K3 Lead (Melody). Mehrere Treffer leuchten zur direkten Auswahl. Fehlt die Rolle, bleibt die Spurwahl offen. K4 öffnet Harmony. W1 führt bei vorhandenem Rückweg zurück.
5. **Grenzen.** Der Test `lights.xy` prüft zusätzlich leere und stumme Spuren, „–“, reine Automation, zwei Bassspuren und B11 am Ende von 256 Steps. Im Host zählen die Testschlüssel ab null, im Display ab eins.

Die vorhandene Rückfrage vor Schreibaktionen bleibt in dieser Probe aktiv. H3 und H8 sind getrennte Änderungen. Vor einer Firmwareintegration Flash, Laufzeit der Musterprüfung und die LEDs am Gerät prüfen. Die Speicheranalyse läuft auf dem unveränderten Stand 0.4.37.
