# SPDX-License-Identifier: MPL-2.0
"""Linux host only. Run at repository root with baseline and release loom_host paths."""
import hashlib
import os
from pathlib import Path
import subprocess
import sys
import tempfile

sys.path.insert(0, "tests/host")
from shroom_melody_test import SETUP

hosts = [Path(h).resolve() for h in sys.argv[1:]]
if len(hosts) != 2:
    raise SystemExit("usage: timing.py BASE_HOST RELEASE_HOST")
env = dict(os.environ, LOOM_LOAD="20")
env.pop("LOOM_WORK", None)
env.pop("LD_PRELOAD", None)
setup = SETUP + "row MELODY\n" + "turn ALGO 1\n" * 5 + """expect rhhear 26
wait 340
tap SEL
wait 400
projdump ref.created
projsave 1 Groove
storesave ref.store
"""
playback = """wait 380
storeload ref.store
projload 1
wait 400
projdump ref.loaded
wav ref.wav
tap PLAY
wait 8500
tap PLAY
wait 500
wavstop
expect wireon 0
projsave 1 Groove
storesave ref.resaved
"""


def run(host, script):
    (folder / "test.xy").write_text(script)
    subprocess.run([host, "test.xy", "."], cwd=folder, env=env, check=True,
                   stdout=subprocess.DEVNULL)


def digest(name):
    return hashlib.sha256((folder / name).read_bytes()).hexdigest()


with tempfile.TemporaryDirectory() as tmp:
    folder = Path(tmp)
    lib = folder / "test-clock.so"
    subprocess.run(["cc", "-std=c11", "-O2", "-fPIC", "-shared",
                    Path(__file__).with_name("tick.c"), "-o", lib], check=True)
    run(hosts[0], setup)
    first = digest("ref.store")
    print("tick_ns,index,extra_gap_ns,base,L1,stores")
    saved = set()
    for step in (30, 50, 100, 200, 500, 1000, 2500, 5000):
        for gap in (0, 34176570 - step):
            env.update(LD_PRELOAD=str(lib), TICK_NS=str(step), GAP_NS=str(gap), EVENT="230810")
            hashes = []
            for h in hosts:
                for out in ("ref.wav", "ref.resaved"):
                    (folder / out).unlink(missing_ok=True)
                run(h, playback)
                if digest("ref.store") != first:
                    raise SystemExit("input store changed")
                saved.add(digest("ref.resaved"))
                hashes.append(digest("ref.wav"))
            if hashes[0] != hashes[1] or len(saved) != 1:
                raise SystemExit(f"mismatch at {step} ns, gap {gap}")
            print(step, 230810, gap, *hashes, "equal", sep=",")
