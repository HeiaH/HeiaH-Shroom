#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Wechsel zwischen SHROOM und LOOM im Simulator (Auftrag 010).
#   sh run.sh SHROOM-CARD-HOST LOOM-CARD-HOST CARD.IMG [SHROOM-STD-HOST LOOM-STD-HOST]
# CARD.IMG: python3 tests/card/make_image.py CARD.IMG. Beide Projekte liegen in Platz 1: SHROOM Tempo 107, LOOM 90.
# Jede Zeile muss "ok" sein. Mit 0.4.63 schlagen alle drei fehl. Arbeitet nur in einem eigenen temporären Ordner.
set -e
H=$(cd "$(dirname "$0")" && pwd); W=$(mktemp -d); trap 'rm -rf "$W"' EXIT
S=$(realpath "$1"); L=$(realpath "$2"); I=$(realpath "$3")
[ -z "$5" ] || { A=$(realpath "$4"); B=$(realpath "$5"); }
step() { "$1" "$H/$2" . >"$2.log" 2>&1 || true; }
urteil() { if grep -q "ok tempo" "$1.log" && ! grep -q FAIL "$1.log"; then echo "ok    $2"; else echo "FAIL  $2"; fi; }
mkdir "$W/1" "$W/2" "$W/3"
cd "$W/1"; cp "$I" card.img
step "$L" loom_neu.xy; step "$S" shroom_neu.xy; step "$L" loom_start.xy
urteil loom_start.xy "LOOMs Projekt lebt nach einem Wechsel SHROOM -> LOOM"
cp l.bin ../2/; cd ../2; cp "$I" card.img
step "$S" shroom_zwei.xy; step "$S" shroom_start.xy
urteil shroom_start.xy "SHROOMs Projekt lebt nach einem Wechsel LOOM -> SHROOM"
if [ -n "$5" ]; then
    cd ../3; step "$A" std_shroom.xy; step "$B" std_loom.xy; step "$A" std_zurueck.xy
    urteil std_zurueck.xy "Standard: SHROOMs Projekt lebt nach einem Besuch von LOOM"
fi
