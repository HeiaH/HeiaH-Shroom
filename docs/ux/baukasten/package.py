# SPDX-License-Identifier: MPL-2.0
"""Generate the portable offline ZIP, or verify its contents with --check."""
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
import sys
root = Path(__file__).resolve().parent
archive = root / 'SHROOM-Baukasten.zip'
files = ('index.html', 'panel.css', 'doors.js', 'kern.js', 'display.js', 'audio.js', 'panel.js')
if '--check' not in sys.argv:
    with ZipFile(archive, 'w') as package:
        for name in files:
            package.writestr(ZipInfo(name), (root/name).read_bytes(), ZIP_DEFLATED, 9)
with ZipFile(archive) as package:
    assert package.namelist() == list(files)
    for name in files:
        assert package.read(name) == (root/name).read_bytes(), name
print('OK', archive.name, len(files), 'files', archive.stat().st_size, 'bytes')
