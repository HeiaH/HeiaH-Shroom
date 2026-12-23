#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""MYCEL's tutorial as a page (app/web/tutor/index.html): after ./build.sh --mycel --web, writes app/build/tutor with the
page (fm1-base's panel drawing put in) and the firmware beside it.   tools/tutor_page.py"""
import base64
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "app" / "build" / "tutor"
OUT.mkdir(parents=True, exist_ok=True)
panel = re.sub(r"^export\s+", "", (ROOT / "base/web/fm1panel.js").read_text(), flags=re.M)
page = (ROOT / "app/web/tutor/index.html").read_text()
assert page.count("{{PANEL_JS}}") == 1
(OUT / "index.html").write_text(page.replace("{{PANEL_JS}}", panel))
wasm = (ROOT / "app/build/emu/app.wasm").read_bytes()
assert b"mycel_tutor" in wasm, "not MYCEL's: ./build.sh --mycel --web first"
(OUT / "mycel-wasm.js").write_text(f'"use strict";\n// {ROOT.name}: app.wasm, MYCEL {(ROOT / "MYCEL_VERSION").read_text().strip()}\nconst MYCEL_WASM = "{base64.b64encode(wasm).decode()}";\n')
print(OUT, sum(f.stat().st_size for f in OUT.iterdir()), "B")
