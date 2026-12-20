#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""GROOVE must sound the same when auditioned and copied. No pattern or undo writes on HOME."""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

SETUP = (Path(__file__).resolve().parents[1] / 'scenarios' / 'shroom_groove.xy').read_text().split('row RHYTHM')[0]
# 18 is the standalone rhythm figure. The two styles use the whole phrase.
IDS = (15, 16, 17, 19, 20)
BASS = tuple(tuple(x+d for d in (0, 16) for x in hits)
             for hits in ((1, 4, 7, 10, 15), (1, 10), (1, 3, 9, 12))) + (
    (3, 7, 11, 15, 19, 23, 27, 30), (1, 7, 10, 15, 17, 20, 27, 31))
KICK = ((1, 5, 9, 13, 17, 21, 25, 29), (1, 7, 11, 17, 20, 27, 31))


def render(host, mode, copy):
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)
        script = SETUP + 'row GROOVE\n' + 'turn ALGO 1\n' * mode
        script += f'expect rhhear {IDS[mode]}\nprojdump before\n'
        if copy is True:
            script += 'tap SEL\n'
        script += 'wait 400\ntap PLAY\n'
        if copy == 'live':
            script += 'wait 2570\ntap SEL\nexpect spat1.1 2\nwait 1450\n'
        else:
            script += 'wait 4100\n'
        script += 'tap PLAY\nwait 500\nexpect wireon 0\n'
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
    rows = [[(round((t-first)/125)+1, n, v) for t, ch, n, v in events if ch == i and t-first < 3960] for i in range(8)]
    if mode >= 3:
        assert tuple(s for s, n, _ in rows[0] if n == 36) == KICK[mode-3], rows
        assert [s for s, n, _ in rows[0] if n == 37] == [5, 13, 21, 29]
        assert len(rows[0]) == (20 if mode == 3 else 27)
    assert tuple(x[0] for x in rows[1]) == BASS[mode], rows
    assert len(rows[2]) == (15 if mode < 3 else 18) and len(rows[3]) == 2
    assert len(rows[4]) == 4 and max(x[0] for x in rows[4]) <= 16
    assert rows[5] and min(x[0] for x in rows[5]) > 16 and not rows[6] and not rows[7]
    return rows


if __name__ == '__main__':
    host = Path(sys.argv[1]).resolve()
    results = []
    for mode in range(len(IDS)):
        heard = render(host, mode, False)
        saved = render(host, mode, True)
        assert heard == saved, (heard, saved)
        if mode >= 3:
            live = render(host, mode, 'live')
            assert heard == live, (heard, live)
        results.append(heard)
    assert all(r[0] == results[0][0] and r[3] == results[0][3] for r in results[:3])
    assert all(r[3] == results[0][3] for r in results)
    assert all(results[3][t] != results[4][t] for t in (0, 1, 2, 4, 5))
    assert all(any(r[t] != results[0][t] for r in results[1:]) for t in (1, 2, 4, 5))
    print('GROOVE: all 5 previews match copies, including live style commits in bar two.')
