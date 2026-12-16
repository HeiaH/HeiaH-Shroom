#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Check a firmware build against SHROOM's memory budget (tools/shroom_budget.json).

  python3 tools/shroom_budget.py VARIANT SIZES_JSON BUILD_LOG

VARIANT is standard or card. SIZES_JSON is the build's app/build/sizes.json (flash = the app image, app_slot = its
room), BUILD_LOG the build's output, for the line fm1-base's check prints for the packed SRAM
("image N B; SRAM U B of S: ... free F B (K kept spare)"). fm1-base already refuses an image over the slot and SRAM
under the spare; this warns and fails earlier, so a shrinking margin shows in a pull request, not on the FM-1.
Prints a table (and adds it to $GITHUB_STEP_SUMMARY), ::warning:: under the warn limit, exit 1 under the fail limit.
"""
import json
import os
import re
import sys
from pathlib import Path

SRAM = re.compile(r"SRAM (\d+) B of (\d+):.*?free (-?\d+) B \((\d+) kept spare\)")


def measure(sizes_path, log_path):
    sizes = json.loads(Path(sizes_path).read_text())
    out = {"flash": sizes["app_slot"] - sizes["flash"], "flash_used": sizes["flash"], "flash_slot": sizes["app_slot"]}
    m = None
    for m in SRAM.finditer(Path(log_path).read_text(errors="replace")):
        pass                                         # (the last build in the log)
    if m:
        out["sram"] = int(m[3]) - int(m[4])
        out["sram_free"], out["sram_spare"] = int(m[3]), int(m[4])
    return out


def judge(have, limits):
    """[(name, headroom, status)]: status ok, warn or FAIL; a measure missing from the log is FAIL"""
    rows = []
    for name in ("flash", "sram"):
        v = have.get(name)
        if v is None:
            rows.append((name, None, "FAIL"))
        elif v < limits[name + "_fail"]:
            rows.append((name, v, "FAIL"))
        elif v < limits[name + "_warn"]:
            rows.append((name, v, "warn"))
        else:
            rows.append((name, v, "ok"))
    return rows


def main(argv):
    if len(argv) != 4:
        print(__doc__, file=sys.stderr)
        return 2
    variant, sizes_path, log_path = argv[1:]
    budget = json.loads((Path(__file__).with_name("shroom_budget.json")).read_text())
    if variant not in budget:
        print(f"shroom_budget: no budget for {variant!r}", file=sys.stderr)
        return 2
    limits = budget[variant]
    have = measure(sizes_path, log_path)
    rows = judge(have, limits)
    label = {"flash": "App-Flash frei", "sram": "SRAM über Reserve"}
    lines = [f"### Speicherbudget {variant}", "", "| | Byte | Warnung unter | Fehler unter | Status |", "|---|---:|---:|---:|---|"]
    for name, v, st in rows:
        lines.append(f"| {label[name]} | {'?' if v is None else v} | {limits[name + '_warn']} | {limits[name + '_fail']} | {st} |")
    if "sram_free" in have:
        lines.append("")
        lines.append(f"App {have['flash_used']} B von {have['flash_slot']} B. SRAM frei {have['sram_free']} B, "
                     f"davon {have['sram_spare']} B Reserve (pool_spare).")
    text = "\n".join(lines)
    print(text)
    if os.environ.get("GITHUB_STEP_SUMMARY"):
        with open(os.environ["GITHUB_STEP_SUMMARY"], "a") as f:
            f.write(text + "\n\n")
    for name, v, st in rows:
        if st == "warn":
            print(f"::warning title=Speicherbudget {variant}::{label[name]}: nur {v} B (Warnung unter {limits[name + '_warn']} B)")
        elif st == "FAIL":
            what = "nicht im Build-Log gefunden" if v is None else f"nur {v} B (Grenze {limits[name + '_fail']} B)"
            print(f"::error title=Speicherbudget {variant}::{label[name]}: {what}")
    return 1 if any(st == "FAIL" for _, _, st in rows) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
