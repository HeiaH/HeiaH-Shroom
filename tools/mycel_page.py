#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""MYCEL's installer as one HTML page (docs/MYCEL.md): fm1-base's installer with the m-card package, its resource region
and the factory sounds inside, so it works from any site and as a local file. It never offers m-bootloader: an FM-1 that
has it keeps it, and one that has not keeps M-VAVE's.

  tools/mycel_page.py app/build/mycel-card-0.1.fwsc OUT_DIR      -> index.html and the package beside it"""
import base64
import json
import re
import shutil
import sys
import tempfile
from pathlib import Path

import make_pages as mp

REPO = "https://github.com/HeiaH/HeiaH-Shroom/tree/mycel"
VERSION = (mp.SRC / "MYCEL_VERSION").read_text().strip()


def uri(data, mime="application/octet-stream"):
    return f"data:{mime};base64," + base64.b64encode(data).decode("ascii")


def once(text, old, new):
    if text.count(old) != 1:
        raise SystemExit(f"mycel_page: {old[:60]!r} is there {text.count(old)} times, not once")
    return text.replace(old, new)


def steps():
    """the page's steps around the install (app/web/install_card.js), MYCEL's: its sounds inside the page, a user's
    samples from a standard build into MYCEL's own tables, its name in what is said"""
    js = mp.card_js("install_card.js")
    js = once(js, 'const CARD_DIR = "/FM1/SHROOM";', 'const CARD_DIR = "/FM1/MYCEL";')
    # (FACTORY_CARD stays: MYCEL reads SHROOM's factory folder, so a card that has it needs no copy)
    with tempfile.TemporaryDirectory() as d:
        mp.factory_files(Path(d))
        files = {f.name: uri(f.read_bytes()) for f in sorted((Path(d) / "firmware" / "factory").iterdir())}
    js = once(js, 'const FACTORY_URL = "../../firmware/factory/";', "const FACTORY_FILES = " + json.dumps(files) + ";")
    js = once(js, 'FACTORY_URL + "index.json"', 'FACTORY_FILES["index.json"]')
    js = once(js, "FACTORY_URL + encodeURIComponent(f.name)", "FACTORY_FILES[f.name]")
    js = js.replace("Installing SHROOM m-card", "Installing MYCEL").replace("LOOM-8 is installed", "MYCEL is installed")
    js = js.replace("Waiting for LOOM-8 to start", "Waiting for MYCEL to start")
    return "(() => {\n" + js + "\nreturn { before, after };\n})()"


def main(pkg, out):
    pkg, out = Path(pkg), Path(out)
    raw = pkg.read_bytes()
    product = mp.product_of(raw)
    number = "".join("%02d" % int(n) for n in (VERSION + ".0").split(".")[:3])
    if product != "FM-1_1690" + number or b"FELUCCA-LOADER-1" not in raw:
        raise SystemExit(f"{pkg}: identity {product!r}: build it with ./build.sh --mycel --card --release {VERSION}")
    res = pkg.with_name(pkg.stem + "-res.bin").read_bytes()
    from fm1_resources import payload_of
    payload_of(res)
    meta = {"version": VERSION, "product": product, "pkg": uri(raw), "res": uri(res), "backup": False}
    base = mp.SRC / "base" / "web"
    page = (base / "installer.html").read_text(encoding="utf-8")
    lib = "\n".join(mp.strip_module((base / f).read_text(encoding="utf-8")) for f in ("fm1ports.js", "fm1pkg.js", "fm1ota.js"))
    conf = mp.base_site.read_conf(mp.SRC / "app" / "fm1.toml")
    credits = conf.get("credits", "").replace("Built on fm1-base and felucca-bsp, from Felucca by Leo Kuroshita (Hügelton "
                                              "Instruments). ", "")
    page = once(page, '<p data-t="warn">', f"""<p class="note"><b>MYCEL {VERSION} für FM-1 mit m-card.</b> Teststand, noch auf keinem
  echten FM-1 erprobt. Eigene Linie neben SHROOM, mit eigenem Projektordner auf der Karte.</p>
  <ul>
    <li>Die Karte bleibt im FM-1. SHROOM-Projekte auf der Karte werden nicht verändert, MYCEL öffnet eine Kopie davon.</li>
    <li>Vorher den aktuellen Stand in Slots sichern (oder das SHROOM-Paket bereithalten): Das ist der Weg zurück.</li>
    <li>Ein vorhandener m-bootloader bleibt, diese Seite schreibt keinen Bootloader.</li>
    <li>Für Slots: <a href="mycel-card-{VERSION}.fwsc" download>mycel-card-{VERSION}.fwsc</a></li>
  </ul>
  <p data-t="warn">""")
    page = once(page, '<p><a href="../" data-t="manual">Back to {{NAME}}</a></p>', "")
    page = page.replace("</style>", "  .note { border-left: 4px solid var(--accent); padding: 4px 0 4px 12px; }\n</style>", 1)
    for key, val in (("RES", conf["resources_what"]), ("RES_JA", conf["resources_what_ja"]), ("NAME", "MYCEL"),
                     ("REPO", REPO), ("REPO_SHORT", REPO.replace("https://", "")),
                     ("LICENSE", conf.get("licence", "MPL-2.0")), ("CREDITS", " A fork of LOOM-8. " + credits)):
        page = page.replace("{{" + key + "}}", val)
    page = once(page, "${meta.res} did not load", "The resources did not load")   # (here the file itself, not its name)
    page = once(page, "/*LIB*/", lib)
    page = once(page, "/*APP*/", steps())
    page = once(page, "/*META*/", json.dumps(meta))
    if re.search(r"\{\{[A-Z_]+\}\}", page):
        raise SystemExit("mycel_page: a {{NAME}} left")
    out.mkdir(parents=True, exist_ok=True)
    (out / "index.html").write_text(page, encoding="utf-8")
    shutil.copy(pkg, out / f"mycel-card-{VERSION}.fwsc")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(*sys.argv[1:])
