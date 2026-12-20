#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Check the UI literal placement rules without an FM-1 compiler."""
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import size_fns as size


def literal(idx, text="abcdefgh"):
    return (f'@.str.{idx} = private unnamed_addr constant [{len(text) + 1} x i8] '
            f'c"{text}\\00", align 1\n')


def pack(ir, *, upkr=True):
    funcs, glob = size.ir_bodies(ir)
    if upkr:
        funcs["boot_upkr"] = ("", "")
    hot = size.reachable(funcs, glob)
    return size.pack_ui_text(ir, funcs, glob, {"page", "shared"} - hot)


def body(name, *refs):
    uses = "".join(f"  call void @draw(ptr @{r})\n" for r in refs)
    return f"define internal void @{name}() #0 {{\n{uses}  ret void\n}}\n"


class UiText(unittest.TestCase):
    def test_round_trip(self):
        ir = literal(1, "1234567") + literal(2, "123456") + body("page", ".str.1", ".str.2")
        self.assertEqual(pack(ir, upkr=False), ir)
        marker = ', section ".data.shroom_text"'
        self.assertEqual(pack(ir), ir.replace('", align 1', '"' + marker + ', align 1', 1))
        self.assertEqual(pack(ir).replace(marker, ""), ir)
        self.assertEqual(pack(pack(ir)), pack(ir))

    def test_non_ui_and_irq(self):
        ir = ("".join(literal(i) for i in range(1, 6))
              + body("page", ".str.1", ".str.2", ".str.3")
              + body("fm1_cstart", ".str.1") + body("audio_irq", "shared")
              + body("shared", ".str.2", ".str.4") + body("other", ".str.5")
              + "@table = internal constant ptr @.str.3, align 4\n")
        self.assertEqual(pack(ir), ir)

    def test_action_labels(self):
        ir = (literal(1) + "@ACTION_ROWS = internal constant [1 x ptr] [ptr @.str.1], align 4\n"
              + body("page", "ACTION_ROWS"))
        self.assertIn(".data.shroom_text", pack(ir))
        for ref in ("ACTION_ROWS", ".str.1"):
            mixed = ir + body("other", ref)
            self.assertEqual(pack(mixed), mixed)

    def test_menu_tables_only_use_remaining_space(self):
        ir = (literal(1) + literal(2)
              + "@MIDI_CC_ROW = internal constant [1 x ptr] [ptr @.str.1], align 4\n"
              + body("page", "MIDI_CC_ROW", ".str.2"))
        self.assertEqual(pack(ir).count(".data.shroom_text"), 2)
        self.assertIn(literal(1), pack(ir.replace("internal constant", "internal global")))
        nested = ir + "@SM_NAME = internal constant ptr @MIDI_CC_ROW, align 4\n"
        self.assertIn(literal(1), pack(nested))
        with patch.object(size, "UI_TEXT_LIMIT", 17):
            self.assertIn(literal(1), pack(ir))
            self.assertNotIn(literal(2), pack(ir))
        for ref in ("MIDI_CC_ROW", ".str.1"):
            self.assertIn(literal(1), pack(ir + body("audio_irq", ref)))
            self.assertIn(literal(1), pack(ir + f"@other = internal constant ptr @{ref}, align 4\n"))

    def test_alignment_and_budget(self):
        ir = (literal(1).replace("align 1", "align 4") + literal(2) + literal(3)
              + body("page", ".str.1", ".str.2", ".str.3"))
        with patch.object(size, "UI_TEXT_LIMIT", 9):
            self.assertEqual(pack(ir).count(".data.shroom_text"), 1)
            self.assertIn(literal(3), pack(ir))
        with patch.object(size, "UI_TEXT_LIMIT", 8):
            self.assertEqual(pack(ir), ir)


if __name__ == "__main__":
    unittest.main()
