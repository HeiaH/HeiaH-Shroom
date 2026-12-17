# SPDX-License-Identifier: MPL-2.0
"""Read-only FM-1 navigation probes. Run on a built Standard host from the repository root.

The report measures the specified 0.5 goals. Observed differences on 0.4.26 are
intentional findings, not assertions that future firmware must retain the bugs.
Use --strict for a nonzero exit on any unmet goal. An invalid starting state,
unknown command or host failure always fails the probe.
"""
import argparse
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
T3 = "turn ALGO 2\nexpect trk 3"
PITCH = "press HOME\ntap SEL\nrelease HOME\nexpect trk 9"
SCENES = """bpm 120
scenedef 1 1 1 1 1 1 1 1 1
scenedef 2 2 1 1 1 1 1 1 1
press HOME
tap FX
release HOME
expect page Throws
turn PRESET 1
tap PLAY
wait 120"""
DROP = SCENES + "\ntapkey w15\nexpect dropready 1\nexpect scene 1"


def origins():
    # Physical navigation, not a direct write of ui.page. T1 and T3 in NEW.
    for family, pages in {
        "HOME": "Arrange Song", "SEQ": "Steps Feel",
        "EDIT": "Engine Notes Output", "KNIT": "Engine Osc_2 Mod Levels Notes Output",
        "ENV": "Amp_env Filter Filter_env Mod_env_1 Mod_env_2",
        "FX": "Insert_1 Insert_2 Sends Throws", "LFO": "LFO", "ARP": "Players Weave",
        "GLO": "Mix FX_I FX_II Master_EQ Master_FX Master_filter Master_out LFO",
        "COND": "Engine Routing Follow Band Harmony",
        "KIT": "Engine Sound Sends", "PAD": "Amp_env Filter Filter_env Kit_filter",
    }.items():
        if family == "KNIT":
            start = T3 + "\nknob 3 engine 0\nwait 60\ntap EDIT"
        elif family in ("KIT", "PAD"):
            start = "expect trk 1\ntap " + ("EDIT" if family == "KIT" else "ENV")
        else:
            start = T3 + "\n" + (PITCH if family == "COND" else "tap " + family)
        for page in pages.split():
            yield family + "/" + page, start + "\nexpect page " + page
            start += "\nturn SELECT 1"


def probes():
    for name, source in origins():
        # Avoid a false success on Throws itself by jumping to a different target.
        button, page = ("ENV", "Notes") if name == "FX/Throws" else ("FX", "Throws")
        for running in (0, 1):
            for reverse in (0, 1):
                prefix = "tap PLAY\nwait 100\n" if running else ""
                release = f"release HOME\nrelease {button}" if reverse else f"release {button}\nrelease HOME"
                yield ("pages", f"{name} run={running} reverse={reverse}",
                       prefix + source + f"\nexpect playing {running}",
                       f"press HOME\npress {button}\n{release}",
                       f"page {page}", f"playing {running}", "tkmiss 0")
    for action, gesture in [("stop", ""), ("cancel", "tapkey b10"), ("back", "tapkey w14")]:
        yield ("stage", action, DROP + "\n" + gesture,
               "tap PLAY\nwait 100\nexpect playing 0\nexpect dropready 0\nexpect scene 1\ntap PLAY\nwait 100",
               "scene 1", "dropready 0")
    yield ("stage", "leave-drop", DROP, "tap ENV\nexpect page Amp_env", "dropready 1")
    yield ("stage", "leave-macro", SCENES + "\nturn K1 15\nexpect buildlevel 15",
           "tap ENV\nexpect page Amp_env", "buildlevel 15")
    yield ("stage", "stop-macro", SCENES + "\nturn K1 15\nexpect buildlevel 15",
           "tap PLAY\nwait 100\nexpect playing 0", "buildlevel 0")
    for name, setup in [
        ("list", "tap SEL\nexpect listopen 1"),
        ("held-note", "key w0 down\nwait 80\nexpect gridplay 1"),
        ("write-step", "press SEQ\nwait 600\nrelease SEQ\nexpect gridplay 0\nkey w0 down\nwait 80"),
    ]:
        suffix = "" if name == "list" else "\nkey w0 up\nwait 100"
        yield ("overlay", name, T3 + "\n" + setup,
               "press HOME\ntap FX\nrelease HOME" + suffix, "page Throws", "listopen 0", "tkmiss 0")
    yield ("return", "pitch-from-filter", T3 + "\ntap ENV\nturn SELECT 1\nexpect page Filter\n" + PITCH,
           "press HOME\ntap SEL\nrelease HOME", "trk 3", "page Filter")
    yield ("return", "pitch-from-live", T3 + "\ntap SEQ\ntap SEQ\nexpect keysmode 1\n" + PITCH,
           "press HOME\ntap SEL\nrelease HOME", "trk 3", "keysmode 1")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--host", type=Path, default=ROOT / "app/build/host/loom_host")
    parser.add_argument("--strict", action="store_true")
    parser.add_argument("--verbose", action="store_true")
    opts = parser.parse_args()
    totals = {}
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "probe.xy"
        for group, name, setup, gesture, *checks in probes():
            path.write_text("wait 380\nprojnew\n" + setup + "\n" + gesture + "\n"
                            + "".join(f"expect {x}\n" for x in checks))
            run = subprocess.run([opts.host.resolve(), path, folder], cwd=ROOT, timeout=15,
                                 stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            lines = [s.strip() for s in run.stdout.splitlines() if s.startswith(("  ok ", "FAIL "))]
            bad = [s for s in lines[-len(checks):] if s.startswith("FAIL ")]
            if (len(lines) != path.read_text().count("\nexpect ") or
                    any(s.startswith("FAIL ") for s in lines[:-len(checks)]) or
                    run.returncode != int(bool(bad)) or "LAYOUT " in run.stdout):
                raise SystemExit(f"Invalid probe: {name}\n{path.read_text()}\n{run.stdout}")
            counts = totals.setdefault(group, [0, 0])
            counts[0] += not bad
            counts[1] += 1
            if bad or opts.verbose:
                print(group, name, " | ".join(bad) if bad else "OK")
    for group, (passed, total) in totals.items():
        print(f"{group}: {passed}/{total} goals met")
    return int(opts.strict and any(p != t for p, t in totals.values()))


if __name__ == "__main__":
    raise SystemExit(main())
