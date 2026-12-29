#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Run the existing device builder and keep its memory and provenance checks together."""
import os
from pathlib import Path
import subprocess
import sys

import shroom_budget
import shroom_version


BASE_PATCH = Path("tools/base_patches/mycel.patch")
BSP_PATCH = Path("tools/base_patches/mycel_bsp.patch")   # (one new file)
BSP_NEW = "chip/fm1_copex.h"


def bsp_clean():
    """base/bsp changed by nothing but build.sh's patch"""
    def git(*args):
        return subprocess.check_output(["git", "-C", "base/bsp", *args], text=True)
    want = BSP_NEW if os.environ.get("SHROOM_BAUKASTEN") == "1" else ""
    if git("diff", "--no-ext-diff", "HEAD") or git("ls-files", "--others", "--exclude-standard").strip() != want:
        return False
    return not want or subprocess.run(["git", "-C", "base/bsp", "apply", "-R", "--check", f"../../{BSP_PATCH}"],
                                      capture_output=True).returncode == 0


def base_clean():
    """base/ at the commit this repository links, changed by nothing but build.sh's patch (MYCEL's builds)"""
    linked = subprocess.check_output(["git", "rev-parse", "HEAD:base"], text=True).strip()
    head = subprocess.check_output(["git", "-C", "base", "rev-parse", "HEAD"], text=True).strip()
    diff = subprocess.check_output(["git", "-C", "base", "diff", "--no-ext-diff", "--full-index",
                                    "--ignore-submodules=dirty", "HEAD"])   # (what is in base/bsp: bsp_clean)
    extra = subprocess.check_output(["git", "-C", "base", "ls-files", "--others", "--exclude-standard"])
    want = BASE_PATCH.read_bytes() if os.environ.get("SHROOM_BAUKASTEN") == "1" else b""
    return head == linked and diff == want and not extra and bsp_clean()


def source():
    try:
        # firmware.json and the card builder's temporary copy are generated.
        status = subprocess.check_output(
            ["git", "status", "--porcelain", "--untracked-files=normal", "--", ".",
             ":(exclude)firmware.json", ":(exclude)build-card-firmware.json.keep", ":(exclude)base"])
        if not status and base_clean():
            return subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        pass
    return "unverified"


def main(args):
    variant = "card" if os.environ.get("LOOM_CARD") == "1" else "standard"
    requested = args[args.index("--release") + 1]
    current = shroom_version.version()
    if requested not in (current, current + "-next", "0.0.0-pr"):
        raise SystemExit(f"Use SHROOM_VERSION ({current}) or {current}-next for this source tree")
    if shroom_version.check():
        return 1
    commit = source()
    path = Path("build") / f"shroom-{variant}.log"
    path.parent.mkdir(exist_ok=True)
    with path.open("w") as log:
        def emit(line):
            print(line, file=log, flush=True)
            print(line, flush=True)

        emit("SHROOM source " + commit)
        with subprocess.Popen([sys.executable, "base/tools/build.py", "app", *args],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              text=True, errors="replace") as process:
            for line in process.stdout:
                emit(line.rstrip())
        if process.returncode:
            return process.returncode
        rc = shroom_budget.main(["budget", variant, "app/build/sizes.json", str(path)])
        if rc:
            return rc
        if source() != commit:
            raise SystemExit("Source changed during build")
        emit("SHROOM budget passed")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
