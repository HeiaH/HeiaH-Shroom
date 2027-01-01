# MYCEL 0.15.1 · Testbau für den Gerätetest (m-card)

**Gerätetest offen.** Der Code ist der von 0.15.0 (4425644). Anders sind drei Dinge: die Nummer, der Compiler und
das Absturzprotokoll, das nach dem Ausschalten erhalten bleibt (`LOOM_CRASH_HIST=1`).

| | |
|---|---|
| Quellcommit | 36470b20c429d9686518fa625948a3288e7a5da3 |
| Branch | `claude/mycel-0.15.1`, auf `codex/mycel-0.15.0` (1ac4f0c) |
| Kennung und Build | `FM-1_1690001501` · `7BCBCD14` |
| FWSC | `mycel-card-0.15.1.fwsc`, 743.700 B |
| SHA-256 | `8788f16c2ce2c71c981039155ed6d04f9814065bec1968307545f08538a19ece` |
| Compiler | pi32v2-llvm **23.1.8-6** (tidelands/pi32v2-llvm b3832b5), Archiv-SHA-256 `18573c12d80b9c94d69b5a977e6a1f971d8c79729eec958a7bf882fe6d35a983` |

Aus dem sauberen Quellcommit gebaut und bytegleich mit der FWSC auf der öffentlichen Installer-Seite (`shroom-next`, 7983c8b).

[Buildprotokoll](build.txt) · [Stack](stack.txt) · [Review von 0.15.0](REVIEW-0.15.0.md) · [Prüfsumme](SHA256SUMS)

## Speicher

| m-card | 0.15.0 (ChatGPT) | 0.15.1 |
|---|---:|---:|
| Abbild | 654.524 B | 649.108 B |
| App-Flash frei | 37.632 B | 43.048 B |
| SRAM frei (davon 600 B Reserve) | 9.456 B | 9.904 B |
| Cache-RAM frei | 452 B | 452 B |
| Stack Hauptkern, von 12.288 B | 9.132 B | 9.112 B |
| Stack zweiter Kern, von 4.096 B | 3.156 B | 3.032 B |
| Stack Interrupts verschachtelt, von 7.936 B | 6.688 B | 6.528 B |

Stackwerte sind statisch gerechnet, nicht am Gerät gemessen.

## Was der Compilerwechsel ändern kann

ChatGPTs FWSC ist aus 4425644 mit pi32v2-llvm **23.1.7-3** (Archiv-SHA-256
`5776ba1842f72c91a1a4eb31535cd4c268f76a6835e34727dce36f2c616cd729`) hier bytegleich nachgebaut (`4dac22d7…`).
Zwischen den beiden Dateien liegen also nur Compiler, Absturzprotokoll und Nummer.

Verglichen wurde derselbe Quellstand 4425644 mit beiden Compilern, ohne Absturzprotokoll:

- Von 4.302 gemeinsamen Funktionen haben 1.992 dieselben Befehle (Adressen ausgeblendet). Die übrigen 2.310 sind
  anders übersetzt, darunter Sequenzer, Stimmen, Effekte und Master. Das ist kein kleiner Unterschied.
- **Zeitverhalten:** anders verteilte Befehle und Adressen ändern Last, Cache-Treffer und Interrupt-Zeiten. Richtung
  und Größe sind nicht gemessen.
- **Klang:** anders geordnete Gleitkommarechnung kann kleinste Abweichungen ergeben. Nicht gemessen.
- **Verdeckte Fehler:** ein Fehler, der von Speicherlage oder Timing abhängt, kann erscheinen oder verschwinden.
  Auch ein Fehler im Compiler selbst ist möglich. Der Simulator sieht beides nicht, er nutzt diesen Compiler nicht.
- **`d9d_to`:** mit 23.1.7-3 steht ein Laden neben der 64-Bit-Multiplikation (base/bsp/docs/CPU.md), mit 23.1.8-6 meldet
  die Prüfung nichts.
- **Absturzprotokoll:** schreibt nach einem Absturz in den Flash, kostet rund 2,2 KB Flash und wenig RAM.

23.1.8-6 ist seit 0.11.1 der Compiler von Claudes MYCEL-Bauten (docs/MYCEL.md). HeiaH sagt, 0.14.0 lief auf dem FM-1.
Welche Datei das war, wie lange und wie gründlich, ist nicht bekannt. Mehr folgt daraus nicht.

## Geprüft

- Derselbe Code im Simulator: run.py, held.py, card_save.py, Tutorial und Zufallsläufe bestanden (Einzelheiten im Review).
- Installer mit dieser FWSC im Browser gegen einen nachgestellten FM-1: 6 von 6 Prüfungen bestanden.
- Nicht geprüft: alles am Gerät, also Klang, Last, Bluetooth, Speichern und das Auslesen des Absturzprotokolls.

## Nachbauen

```sh
git checkout 36470b20c429d9686518fa625948a3288e7a5da3 && git submodule update --init --recursive
export FM1B_OPT_IR=1 LOOM_CRASH_HIST=1 FM1B_OPEN_TC=/pfad/zu/pi32v2-llvm-23.1.8-6-linux-x64/bin
./build.sh --mycel --card --release 0.15.1
python3 tests/baukasten/stack.py app/build/mycel-card.elf
```

## Gegencheck für ChatGPT

1. Quellcommit gegen 4425644 vergleichen: im Programm darf nur `MYCEL_VERSION` anders sein.
2. Nachbauen und die Prüfsumme vergleichen.
3. `build.txt` auf Warnungen lesen, besonders die Zeile zu 64-Bit-Multiplikationen.
4. Die Punkte zum Compilerwechsel bewerten.
