# SPDX-License-Identifier: MPL-2.0
"""Only run on the 0.4.55 Standard host. No physical device or real project files."""
from pathlib import Path
import subprocess
import sys
import tempfile

host = Path(sys.argv[1]).resolve()
source = Path(__file__).resolve().parents[2] / "tests/scenarios/shroom_builder.xy"


def run(path, script):
    (path / "test.xy").write_text(script)
    result = subprocess.run([host, "test.xy", "."], cwd=path, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if result.returncode:
        raise RuntimeError(result.stdout)


with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp)
    script = source.read_text().split("projsave 1", 1)[0]
    run(path, script + "projsave 1\nstoresave seed.bin\n")
    seed = (path / "seed.bin").read_bytes()
    for block, offset in ((None, 0), (b"HS01", 8), (b"HC02", 9)):
        for degree in (range(9, 16) if block else [2]):
            data = bytearray(seed)
            if block:
                assert data.count(block) == 1
                pos = data.index(block) + offset
                assert data[pos] == 0x52
                data[pos] = 0x50 + degree
            (path / "copy.bin").write_bytes(data)
            run(path, f"""wait 420
storeload copy.bin
projload 1
wait 450
press HOME
tapkey w1
release HOME
wait 450
expect hslots {int(block != b'HC02')}
expect hdraft {0 if block else 338}
projsave 1
storesave after.bin
""")
            saved = (path / "after.bin").read_bytes()
            assert (b"HS01" in saved) == (block is None)
            assert (b"HC02" in saved) == (block != b"HC02")
            print(block or b'control', degree, 'ok')
