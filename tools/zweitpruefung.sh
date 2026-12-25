#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Two other models read a finished change, side by side: Codex (GPT) and the Antigravity CLI (Gemini), each with its own
# sign-in on this computer (docs/GERAETETEST.md). Their findings land in build/zweitpruefung/COMMIT/codex.md and
# gemini.md; whoever wrote the change checks each finding before acting on it.
#   tools/zweitpruefung.sh [BASE]        BASE: the branch the change goes to (default: origin/mycel)
#   CODEX_MODEL, GEMINI_MODEL            a model by its slug (default: the one each program is set to; agy models)
set -eu
cd "$(dirname "$0")/.."
base=${1:-origin/mycel}
git rev-parse --verify -q "$base^{commit}" >/dev/null || { echo "no such base: $base" >&2; exit 2; }
if git diff --quiet "$base...HEAD"; then echo "nothing to review against $base" >&2; exit 2; fi
out=build/zweitpruefung/$(git rev-parse --short HEAD)
mkdir -p "$out"
git diff "$base...HEAD" -- . ':(exclude)docs/mycel' ':(exclude)*.fwsc' >"$out/change.diff"
ask="Review the change in $out/change.diff (firmware for a small synth: C without an OS, an audio interrupt, little \
flash and RAM left). Read the surrounding source where you need it. Change no file. Report only real defects, worst \
first: wrong behaviour, a stuck note, a blocked audio interrupt, memory overrun, a lost or overwritten song, wasted \
time or memory in the audio path. For each: file and line, how it happens, how sure you are. Say plainly if you find \
none."

# on a Mac both come inside their apps, not as commands
codex=$(command -v codex || true)
[ -n "$codex" ] || codex=/Applications/ChatGPT.app/Contents/Resources/codex-cli/bin/codex
agy=$(command -v agy || true)
[ -n "$agy" ] || agy=/Applications/Gemini.app/Contents/Helpers/agy

codex_pid=
gemini_pid=
if [ -x "$codex" ]; then
    "$codex" exec --sandbox read-only -c 'model_reasoning_effort="high"' ${CODEX_MODEL:+--model "$CODEX_MODEL"} "$ask" \
        >"$out/codex.md" 2>"$out/codex.log" </dev/null &
    codex_pid=$!
else
    echo "codex is not installed: no GPT review"
fi
if [ -x "$agy" ]; then
    "$agy" -p "$ask" --sandbox --print-timeout 20m ${GEMINI_MODEL:+--model "$GEMINI_MODEL"} \
        >"$out/gemini.md" 2>"$out/gemini.log" </dev/null &
    gemini_pid=$!
else
    echo "agy (Antigravity CLI) is not installed: no Gemini review"
fi
[ -n "$codex_pid$gemini_pid" ] || exit 3

rc=0
finish() {                                          # NAME PID
    [ -n "$2" ] || return 0
    if wait "$2" && [ -s "$out/$1.md" ]; then
        echo "$1: $out/$1.md"
    else
        echo "$1: failed, see $out/$1.log"
        rc=1
    fi
}
finish codex "$codex_pid"
finish gemini "$gemini_pid"
exit $rc
