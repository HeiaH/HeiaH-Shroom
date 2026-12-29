#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Build LOOM-8 with fm1-base (base/, a git submodule) (see BUILDING.md).
#   ./build.sh [--card] [--dev] [--release X.Y] [--host | --web]   (--card: the card build, docs/card/STREAMING.md)   (--web: fm1-base's emulator page, app/web/emu/ its LOOM-8 bits)
#   --dev: a development build, no Bluetooth and the screen mirrored over USB (its RAM: Bluetooth's), NAME-usb.fwsc
#   JIELI_TOOLCHAIN  JieLi Linux toolchain (default: ~/.jieli/toolchain)
#   AC79_SDK         JieLi AC79 SDK checkout (default: ~/fw-AC79_AIoT_SDK)
#   PYTHON           a Python with Pillow (and libraqm, for the fonts; on macOS Homebrew's)
set -e
case $0 in */*) cd -- "${0%/*}";; esac      # (the repository: this script's folder, wherever it is called from)
: "${JIELI_TOOLCHAIN:=$HOME/.jieli/toolchain}" "${AC79_SDK:=$HOME/fw-AC79_AIoT_SDK}"
# ld.lld (the open toolchain, fm1.toml): strings that end another share its bytes (-O2), and functions of the same code
# are kept once (--icf=safe: never one whose address is taken, -faddrsig's tables). 3.7 KB of flash (2026-12-04)
llvm() { for o in "$@"; do printf ' -mllvm -%s' "$o"; done; }
: "${FM1B_OPEN_LDFLAGS=-O2 --icf=safe}" "${FM1B_OPEN_CFLAGS=-faddrsig -DFM_COPEX=1$(llvm enable-machine-outliner \
    machine-outliner-reruns=2 outliner-benefit-threshold=3)}" \
  "${FM1B_OPEN_UNITY_CFLAGS=$(llvm rotation-max-header-size=4 jump-threading-threshold=1 disable-block-placement=true \
    enable-load-pre=false disable-lsr=true tail-merge-size=1 min-jump-table-entries=8 \
    bonus-inst-threshold=0 phi-node-folding-threshold=0 machine-sink-split-probability-threshold=20 \
    scev-cheap-expansion-budget=0 aggressive-machine-cse=true split-spill-mode=size \
    two-entry-phi-node-folding-threshold=2 optsize-jump-table-density=80)}"
export JIELI_TOOLCHAIN AC79_SDK FM1B_OPEN_LDFLAGS FM1B_OPEN_CFLAGS FM1B_OPEN_UNITY_CFLAGS
PY="${PYTHON:-python3}"
# a release leaves the diagnostics out (app/diag.h LOOM_DIAG; tools/gen_build.py), DEVTEST keeps them
# --mycel (first): MYCEL, the kit front end with its own version (MYCEL_VERSION), identity, file names and card folder
# (docs/MYCEL.md). Without it: classic SHROOM.
SHROOM_BAUKASTEN=0
if [ "${1:-}" = --mycel ]; then SHROOM_BAUKASTEN=1; shift; fi
export SHROOM_BAUKASTEN
LOOM_RELEASE=0; prev=
for x in "$@"; do
    if [ "$prev" = --release ]; then case $x in [Dd][Ee][Vv]*) ;; *) LOOM_RELEASE=1;; esac; fi
    prev=$x
done
export LOOM_RELEASE
run_builder() {
    case " $* " in
        *" --host "*|*" --web "*|*" --rfm1 "*|*" --no-ble "*) ;;
        *" --release "*)
            if [ "$LOOM_RELEASE" = 1 ]; then
                with_base_patch "$PY" tools/shroom_device.py "$@"
                return $?
            fi;;
    esac
    case " $* " in
        *" --host "*|*" --web "*) with_base_patch "$PY" base/tools/build.py app "$@";;
        *) with_base_patch "$PY" base/tools/build.py app "$@";;
    esac
}
# MYCEL's device builds: fm1-base commits (tools/base_patches/README.md) laid over the submodule while they build
# and taken off again, so base/ stays at the commit this repository links
BASE_PATCH=tools/base_patches/mycel.patch
BSP_PATCH=tools/base_patches/mycel_bsp.patch           # (its own submodule, base/bsp)
base_patch_off() { git -C base/bsp apply -R "../../$BSP_PATCH" && git -C base apply -R "../$BASE_PATCH"; }
with_base_patch() {
    if [ "$SHROOM_BAUKASTEN" != 1 ]; then "$@"; return $?; fi
    # (left over from a build that was killed: off first)
    if git -C base/bsp apply -R --check "../../$BSP_PATCH" 2>/dev/null; then git -C base/bsp apply -R "../../$BSP_PATCH"; fi
    if git -C base apply -R --check "../$BASE_PATCH" 2>/dev/null; then git -C base apply -R "../$BASE_PATCH"; fi
    git -C base apply "../$BASE_PATCH" || { echo "build.sh: $BASE_PATCH does not fit base/"; return 1; }
    git -C base/bsp apply "../../$BSP_PATCH" || { echo "build.sh: $BSP_PATCH does not fit base/bsp/"; git -C base apply -R "../$BASE_PATCH"; return 1; }
    trap 'base_patch_off' EXIT
    trap 'exit 130' INT TERM
    wbp=0; "$@" || wbp=$?
    trap - EXIT INT TERM
    base_patch_off || return 1
    return $wbp
}
[ -f base/tools/build.py ] || { echo "build.sh: no fm1-base in base/ (git submodule update --init --recursive)"; exit 1; }
"$PY" -c 'import PIL' 2>/dev/null || { echo "build.sh: $PY has no Pillow (pip3 install Pillow)"; exit 1; }
case " $* " in                              # --dev: no Bluetooth, the screen mirrored (fm1-base's web/mirror/)
    *" --dev "*)
        FM1B_MIRROR=1; export FM1B_MIRROR
        args=; for x in "$@"; do [ "$x" = --dev ] && x=--no-ble; args="$args $x"; done
        set -- $args;;
esac
case " $* " in                              # --card: the card build (tools/card_conf.py: loom-card.fwsc, the SD card)
    *" --card "*)
        LOOM_CARD=1; export LOOM_CARD
        args=; for x in "$@"; do [ "$x" = --card ] || args="$args $x"; done
        set -- $args;;
esac
case "${LOOM_CARD:-0}$SHROOM_BAUKASTEN $* " in
    01*" --web "*) ;;
    1*|01*)
        # (fm1-base writes the repository's firmware.json from every build: the classic standard build's stays; the
        # card build's and MYCEL's own is app/build/firmware.json)
        cp firmware.json build-card-firmware.json.keep
        rc=0; run_builder "$@" || rc=$?
        mv build-card-firmware.json.keep firmware.json
        exit $rc;;
esac
case " $* " in
    *" --web "*)                            # the emulator: fm1-base's page with LOOM-8's bits (tools/emu_page.py)
        "$PY" base/tools/build.py app "$@"
        exec "$PY" tools/emu_page.py;;
esac
run_builder "$@"
