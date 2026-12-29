#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""The static stack depth of a MYCEL device build against its stacks. From the build's root, built with FM1B_OPT_IR=1:
  python3 tests/baukasten/stack.py app/build/mycel[-card].elf
A bound from above: calls whose target is only known by its signature count with every function that fits."""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path("base/tools").resolve()))
import stack_depth as sd
import stack_ir

MAIN, CPU1, IRQ = 12288, 4096, 7936          # device/app.ld's stacks, fm1.toml's second core
elf = Path(sys.argv[1])
parts = re.split(r"(?=Disassembly of section )", elf.with_suffix(".dis").read_text())
ram = [p for p in parts if ".ram_text:" in p[:60]]      # (the RAM's addresses are the lower ones)
dis = "\n".join(ram + [p for p in parts if ".ram_text:" not in p[:60]])
# tools/ram_far.py's calls through a register: the address is a plain copy of the function's
FAR = re.compile(r'(%far\.[\w.]+ = )(?:tail )?call ptr asm "", "=r,0"\(ptr (?:\w+ )*(@"?[\w.$]+"?)\)[^\n]*')
CMP = re.compile(r'(= icmp (?:samesign )?(?:eq|ne) ptr [^,\n]+, )@"?[\w.$]+"?')      # (compared with, not called)
units = [CMP.sub(r"\1null", FAR.sub(r"\1select i1 true, ptr \2, ptr \2", f.read_text()))
         for f in sorted(elf.parent.rglob("*.opt.ll"))]
flows = []


class Sets(dict):
    def get(self, k, d=None):
        return {k[1]} if k[0] == "F" else dict.get(self, k, d)


def solve(self, inner=stack_ir.Flow.solve):
    flows.append(self)
    return Sets(inner(self))


def targets(irs, inner=stack_ir.targets):
    out, stats = inner(irs)
    for f, info in flows[-1].funcs.items():  # (a function that calls known addresses only reaches just those)
        keys = [k for _, ks in info["icalls"] for k in ks]
        if keys and all(k[0] == "F" for k in keys):
            out[f.split("#")[0]] = {k[1] for k in keys}
    if "synth_note_on" in out.get("s_note_on", ()):     # (DSP_FAR: a volatile local that holds this one)
        out["s_note_on"] = {"synth_note_on"}
    return out, stats


stack_ir.Flow.solve, stack_ir.targets = solve, targets
r = sd.analyse(dis, sd.elf_words(str(elf)), units, {})
print("cycles", sorted(r["cycles"]))
print("main", r["main"][0], " > ".join(r["main"][1]))
for lvl, n, path in r["irq"]:
    print(lvl, n, " > ".join(path))
second, path = r["depth"]("core2_job")
second += r["frames"]["fm1_cpu1_main"]
print("second core", second, " > ".join(path))
print(f"main {r['main'][0]} of {MAIN}, second core {second} of {CPU1}, interrupts nested {r['irq_total']} of {IRQ}")
assert not sd.STRADDLE and not r["ir_calls"]["any"]
sys.exit(not (r["main"][0] < MAIN and second < CPU1 and r["irq_total"] < IRQ))
