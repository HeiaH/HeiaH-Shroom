# SHROOM NEXT 0.4.57 · FM-1 Standard

**Privater Testbuild vom 21.12.2026.** HeiaH hat die 2.660 B für HARMONIZE B samt Loop-Korrektur genehmigt. Nur Standard ist vergeben. Das öffentliche Installationsangebot und die m-card-Ausgabe bleiben unverändert. Hörurteil und physischer Gerätetest sind offen.

[Quellen 2426875](https://github.com/HeiaH/HeiaH-Shroom/tree/24268758afba49b2c4b252a53a95e73e7b2097f8) · [Auftrag 007](../../../auftraege/007-harmonize.md) · [Buildlog](standard.log) · [Firmware-Prüfsummen](SHA256SUMS) · [Download-Prüfsummen](downloads.sha256) · [Tests](tests.log)

| Standard | Ergebnis |
|---|---|
| Paket und Build-ID | `FM-1_10000457` · `2B956E86` |
| FWSC | 723.220 B · SHA-256 `5da9d0e947f6283f6ffed89de1333237486a5f4d5f962239741df526536a8c84` |
| [App](sizes.json) | 588.304 von 597.948 B belegt |
| Mehrbedarf gegenüber L1 mit gleicher Kennung | 2.640 B für B und 20 B für `07-loop-tie` |
| Flash frei | 9.644 B · 1.452 B über der Reserve von 8.192 B |
| SRAM frei | 15.376 B einschließlich 1.520 B Poolreserve |

## Am FM-1 ausprobieren

1. Projekte sichern. Ein eigenes einstimmiges Bass- oder Melodiepattern wählen. Für die erste Probe 4/4, normale Geschwindigkeit, 16 oder 32 Steps, volle Looplänge, keine Step-Bedingungen. Follow, Arp, REC und automatischen Band-Bass ausschalten. Die Akkordausgabe soll auf einer anderen Spur liegen.
2. In **SEQ** kurz **SEL** drücken. Mit dem SELECT-Regler zu **HARMONIZE** gehen, direkt unter MELODY. **ALGO** wählt SIMPLE, SOUL, TURN oder OPEN. **PLAY** zum Vorhören. **HOME** verwirft die Vorschau. **SEL** übernimmt sie als Harmonie der Scene. **HOME + REC** macht die Übernahme rückgängig, **HOME + PLAY** stellt sie wieder her.
3. [Loop-Probe](../../../../tests/scenarios/shroom_harmonize_loop.xy) mit zwei Takten und E5 ab Step 31 für fünf Steps ausprobieren. Der Auftakt zählt zur ersten Eins. SIMPLE liefert in C-Dur hier C als Grundton. E5 bleibt auf Step 31. Mit Pad und Pluck prüfen, dann abbrechen beziehungsweise übernehmen, speichern und erneut laden.
4. Eine zweite, unabhängige Bassspur fließt bei einer Melodie als Quelle noch nicht ein. TURN kann bei gleicher Stufenfolge wie SIMPLE entfallen. OPEN kann wegen starker Terzen entfallen. Bei fehlender Vorschau zuerst Follow, Band und Zielspur prüfen.

## Nachweise für das Review

- Reproduktion auf dem Quellcommit vor dem Registereintrag mit der [vorhandenen Toolchain](../../007-b-057/README.md) und `FM1B_OPT_IR=1 sh build.sh --release 0.4.57`. Der Build hat dieselben vier Compilerwarnungen wie 0.4.56. In den Protokollen sind lokale Arbeitsverzeichnisse gekürzt.
- FWSC, Ressourcen, App und ELF stimmen per SHA-256 mit dem [Vorabtest](../devices.log) überein. Der neue Host hat ebenfalls die [geprüfte Prüfsumme der 304 Testgruppen](../suite.log). Die komplette Suite wurde für den identischen Host bereits im Vorabtest ausgeführt. Der damals separat geprüfte Slice-Editor ist mitgezählt.
- Erneut bestanden sind die zwei HARMONIZE-Szenarien, 378 Host-Prüfungen, 448 Längenfälle und 48 Grenzfälle für jeweils vier Stile sowie 1.603 DSP-Hashes gegen L1. Vier der 88 Eingaben ändern sich gegenüber B ohne Korrektur. Alle vier enthalten einen über die Eins gebundenen Auftakt aus den letzten beiden Steps. Töne, die auf der Eins enden, bleiben unberührt.
- Die synthetische [Projektprobe](../../007-b-057/roundtrip.py) lädt und speichert über 0.4.56 und 0.4.57 bei gleichem Bedienweg identisch. Abbruch schreibt nichts. Der Unterschied von einem Byte zwischen direktem Speichern und vorherigem HOME + W1 tritt in beiden Versionen auf. Es wurden keine Nutzerprojekte getestet.
- UPKR-Entpacken, OTA und Loader-Simulation in beide Richtungen mit 0.4.56 bestanden. Die Ressourcen sind identisch. Die Standard-HTML enthält das geprüfte Paket, Ressourcen, Bootloader und Werksklänge. Lokaler Chromium-Test von Installer und Emulator bestanden, ohne angeschlossenes Gerät.
- [Statische Pfade](path.log) und [Symbole](symbols.txt) am neuen ELF kontrolliert. Hauptstack 5.848 B, davon längster Pfad über HARMONIZE 5.024 B, zusammen verschachtelte Interrupts 6.172 B, zweiter Kern 2.712 B. Die [Analyse und Grenzen](../README.md) gelten unverändert. Vor einer m-card-Freigabe sind Stackmessungen am Gerät erforderlich.

008 bleibt wegen der Downgrade-Verluste gesperrt. Vor dem Song Builder die Zeigertabellen auf beiden Zielen neu messen.
