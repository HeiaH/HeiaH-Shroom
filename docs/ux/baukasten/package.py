# SPDX-License-Identifier: MPL-2.0
"""Generate the portable offline ZIP, or verify its contents with --check.

--page OUT.html writes the same prototype as one file, for a hosted page on a phone.
Such a page may not start downloads, so its log offers copy without export."""
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
import sys
root = Path(__file__).resolve().parent
archive = root / 'SHROOM-Baukasten.zip'
files = ('index.html', 'panel.css', 'harmony.js', 'doors.js', 'kern.js', 'display.js', 'audio.js', 'panel.js')
if '--check' not in sys.argv:
    with ZipFile(archive, 'w') as package:
        for name in files:
            package.writestr(ZipInfo(name), (root/name).read_bytes(), ZIP_DEFLATED, 9)
with ZipFile(archive) as package:
    assert package.namelist() == list(files)
    for name in files:
        assert package.read(name) == (root/name).read_bytes(), name
print('OK', archive.name, len(files), 'files', archive.stat().st_size, 'bytes')
if '--page' in sys.argv:
    page = (root/'index.html').read_text()
    def swap(old, new):
        global page
        assert page.count(old) == 1, old
        page = page.replace(old, new)
    swap('<link rel="stylesheet" href="panel.css">', '<style>\n' + (root/'panel.css').read_text() + '</style>')
    for name in files[2:]:
        swap(f'<script src="{name}"></script>', '<script>\n' + (root/name).read_text() + '</script>')
    swap('<button id="export">', '<button id="export" hidden>')
    swap('</title>', '</title>\n<meta name="claude:search" content="Playable browser prototype of the SHROOM NEXT '
         'core on a drawn FM-1 groovebox: choose a track, play, record, shape the sound and save. Dark panel with a '
         'pixel display, four coloured knobs and 27 keys. Also called Baukasten.">')
    Path(sys.argv[sys.argv.index('--page')+1]).write_text(page)
