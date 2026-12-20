#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""GROOVE must sound the same when auditioned and copied. No pattern or undo writes on HOME."""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

SETUP = (Path(__file__).resolve().parents[1] / 'scenarios' / 'shroom_groove.xy').read_text().split('row RHYTHM')[0]
BASS = ((1, 4, 7, 10, 15), (1, 10), (1, 3, 9, 12))


def render(host, mode, copy):
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)
        script = SETUP + 'row GROOVE\n' + 'turn ALGO 1\n' * mode
        script += f'expect rhhear {15 + mode}\nprojdump before\n'
        if copy:
            script += 'tap SEL\n'
        script += 'wait 400\ntap PLAY\nwait 3870\ntap PLAY\nwait 500\nexpect wireon 0\n'
        if not copy:
            script += 'tap HOME\nexpect rhhear 0\nprojdump after\n'
        (path / 'band.xy').write_text(script)
        run = subprocess.run([host, 'band.xy', '.'], cwd=path, text=True, stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT)
        if run.returncode:
            raise RuntimeError(run.stdout)
        if not copy and (path / 'before').read_bytes() != (path / 'after').read_bytes():
            raise AssertionError('Preview changed project')
        data = (path / 'midi_out.txt').read_text()
    events = [(int(t), int(ch), int(n, 16), int(v, 16)) for t, ch, n, v in
              re.findall(r'(\d+) ms: 9([0-7]) (..) (..) -> USB', data)]
    first = next(t for t, ch, n, _ in events if ch == 0 and n == 36)
    rows = [[(round((t-first)/125)+1, n, v) for t, ch, n, v in events if ch == i] for i in range(8)]
    assert [x[0] for x in rows[1]] == [x+d for d in (0, 16) for x in BASS[mode]], rows
    assert len(rows[2]) == 15 and len(rows[3]) == 2
    assert len(rows[4]) == 4 and max(x[0] for x in rows[4]) <= 16
    assert rows[5] and min(x[0] for x in rows[5]) > 16 and not rows[6] and not rows[7]
    return rows


if __name__ == '__main__':
    host = Path(sys.argv[1]).resolve()
    results = []
    for mode in range(3):
        heard = render(host, mode, False)
        saved = render(host, mode, True)
        assert heard == saved, (heard, saved)
        results.append(heard)
    assert all(r[0] == results[0][0] and r[3] == results[0][3] for r in results)
    assert all(any(r[t] != results[0][t] for r in results[1:]) for t in (1, 2, 4, 5))
    print('GROOVE: all 3 previews match copies. Drums and pad stay put, four voices respond.')
