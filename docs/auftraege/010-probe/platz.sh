#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Abnahme 010, B1 und B2.   sh platz.sh SHROOM-CARD-HOST LOOM-CARD-HOST CARD.IMG SHROOM-0463-CARD-HOST
# SHROOM-CARD-HOST vorher mit speicherplatz-host.patch bauen (git -C base apply): der Simulator kennt sonst die
# 10 Sektoren des internen Projektspeichers nicht. Jede Zeile muss "ok" sein. Arbeitet nur in einem temporären Ordner.
set -e
H=$(cd "$(dirname "$0")" && pwd); R=$(cd "$H/../../.." && pwd)
S=$(realpath "$1"); L=$(realpath "$2"); I=$(realpath "$3"); O=$(realpath "$4")
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT; cd "$W"
grep '^chord ' "$R/tests/card/proj.xy" > chords
lauf() { "$1" "$2" . >"$2.log" 2>&1 || true; }
urteil() { if grep -q "ok tempo" "$1.log" && ! grep -q FAIL "$1.log"; then echo "ok    $2"; else echo "FAIL  $2"; fi; }
cp "$I" card.img
{ printf 'sd card.img\ncardin\nprojnew\nbpm 90\nwait 50\n'; cat chords; printf 'projsave 1 LOOM\nwait 500\nstoresave l.bin\n'; } > loom.xy
{ printf 'sd card.img\ncardin\nprojnew\nbpm 133\nwait 50\n'; cat chords; printf 'projsave 2 SHROOM\nwait 800\n'; } > shroom.xy
printf 'sd card.img\nstoreload l.bin\nlisten\nreboot\nwait 1500\nexpect tempo 133\nbpm 134\nwait 50\ntapkey w3\ntap SAVE\nwait 6000\nexpect dirty 0\n' > speichern.xy
lauf "$L" loom.xy; lauf "$S" shroom.xy; lauf "$S" speichern.xy
urteil speichern.xy "B1 Speichern nach einem Wechsel LOOM -> SHROOM"
grep -h "NOT SAVED" speichern.xy.log || true
cp "$I" card.img
printf 'sd card.img\ncardin\nprojnew\nbpm 107\nwait 50\nprojsave 1\nprojsave 2\nprojload 1\nwait 300\n' > alt.xy
printf 'sd card.img\nlisten\ncardin\nwait 500\nexpect sd_present 1\nexpect tempo 107\n' > start.xy
lauf "$O" alt.xy; : > leer; mcopy -o -i card.img leer ::/FM1/FM-1_16/PROJ/S1K0
lauf "$S" start.xy; lauf "$S" start.xy
urteil start.xy "B2 Karte nutzbar trotz einer beschädigten alten Projektdatei"
grep -h "IMPORT FAILED" start.xy.log || true
