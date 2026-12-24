"""Bundle the original three directions and MYCEL references for offline use."""
import base64
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent


def images(files):
    return json.dumps([base64.b64encode(p.read_bytes()).decode("ascii") for p in files])


if __name__ == "__main__":
    frames = sorted(ROOT.glob("r?-A??.png"))
    assert len(frames) == 12
    refs = [ROOT / name for name in ("1-ansichten-0.6.1.png", "2-tutorial-0.6.1.png")]
    template = (ROOT / "review.tmpl").read_text(encoding="utf-8")
    html = template.replace("%%IMAGES%%", images(frames)).replace("%%REFS%%", images(refs))
    (ROOT / "MYCEL.html").write_text(html, encoding="utf-8")
