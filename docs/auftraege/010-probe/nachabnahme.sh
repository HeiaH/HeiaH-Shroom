#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Nachabnahme 010, N1 und N2.   sh nachabnahme.sh SHROOM-CARD-HOST LOOM-CARD-HOST CARD.IMG
# Beide Hosts vorher mit speicherplatz-host.patch bauen (git -C base apply). Arbeitet nur in einem temporären Ordner.
set -e
R=$(cd "$(dirname "$0")/../../.." && pwd); S=$(realpath "$1"); L=$(realpath "$2"); I=$(realpath "$3")
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT; cd "$W"
grep '^chord ' "$R/tests/card/proj.xy" > chords
lauf() { "$1" "$2" . >"$2.log" 2>&1 || true; }
urteil() { if grep -q "ok tempo" "$1.log" && ! grep -q FAIL "$1.log"; then echo "ok    $2"; else echo "FAIL  $2"; fi; }
besuch() { # Platz in LOOM, Platz in SHROOM: erst LOOM, dann SHROOM speichert
    cp "$I" card.img
    { printf 'sd card.img\ncardin\nprojnew\nbpm 90\nwait 50\n'; cat chords; printf 'projsave %s LOOM\nwait 800\nstoresave l.bin\n' "$1"; } > loom.xy
    { printf 'sd card.img\nstoreload l.bin\nreboot\nwait 1500\nprojnew\nbpm 133\nwait 50\n'; cat chords
      printf 'projsave %s SHROOM\nwait 1500\nstoresave s.bin\n' "$2"; } > shroom.xy
    lauf "$L" loom.xy; lauf "$S" shroom.xy
}
printf 'sd card.img\nstoreload s.bin\nlisten\nreboot\nwait 1500\nexpect tempo 90\nbpm 91\nwait 50\ntapkey w3\ntap SAVE\nwait 6000\nexpect dirty 0\n' > zurueck.xy
besuch 1 1; lauf "$L" zurueck.xy; urteil zurueck.xy "LOOM speichert nach SHROOM, beide auf Platz 1"
besuch 1 2; lauf "$L" zurueck.xy; urteil zurueck.xy "N2 LOOM speichert nach SHROOM, verschiedene Plätze"
# N1: Rest einer abgebrochenen Wiederherstellung, danach Start mit fremdem Projekt im internen Speicher
besuch 1 2; head -c 4 /dev/zero > rest; mcopy -o -i card.img rest ::/FM1/SHROOM/PROJ/S2K0.NEW
printf 'sd card.img\nstoreload l.bin\nreboot\nwait 1500\nexpect tempo 133\n' > rest.xy
lauf "$S" rest.xy; urteil rest.xy "N1 Abgebrochene Wiederherstellung kostet nach einem Wechsel kein Projekt"
