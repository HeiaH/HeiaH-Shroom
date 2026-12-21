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


class NamePointers(unittest.TestCase):
    table = "@TRACK_NAME = internal constant [3 x ptr] [ptr @.str.1, ptr null, ptr @.str.2], align 4\n"
    ir = (literal(1) + "@.str.2 = private unnamed_addr constant [1 x i8] zeroinitializer, align 1\n" + table)
    marker = ', section ".data.shroom_nameptr"'
    start = ("define void @fm1_cstart() #0 {\n"
             "  %1 = call ptr @boot_image(ptr @_rt_load, ptr @_rt_start, ptr @_rt_end)\n"
             "  %2 = call ptr @boot_image(ptr %1, ptr @_data_start, ptr @_data_end)\n"
             "  call void @fm1_main()\n}\n")

    def move(self, ir, unit=None, start=None):
        funcs, glob = size.ir_bodies(ir + (self.start if start is None else start))
        funcs["boot_upkr"] = ("", "")
        return size.pack_label_pointers(ir, unit, funcs, glob, size.reachable(funcs, glob))

    def test_only_section_changes(self):
        ir = self.ir + body("fm1_main", "TRACK_NAME")
        moved = self.move(ir)
        self.assertEqual(moved.count(self.marker), 1)
        self.assertEqual(moved.replace(self.marker, ""), ir)
        self.assertEqual(self.move(moved), moved)

    def test_early_and_interrupt_paths(self):
        ir = self.ir + body("before", "TRACK_NAME")
        start = self.start.replace("  %1 =", "  call void @before()\n  %1 =")
        self.assertEqual(self.move(ir, start=start), ir)
        irq = ir + body("audio_irq", "before")
        self.assertEqual(self.move(irq), irq)
        with self.assertRaises(SystemExit):
            self.move(ir, start="")
        self.assertEqual(size.pack_label_pointers(ir, None, {}, {}, set()), ir)
        with self.assertRaises(SystemExit):
            self.move(ir + body("audio_irq", "EG_KNOB"))

    def test_closed_selection(self):
        for old, new in (("TRACK_NAME", "other"), ("ptr null", "ptr @fn"),
                         ("ptr null", "ptr getelementptr (i8, ptr @.str.1, i32 1)"),
                         ("internal constant", "internal global"), ("align 4", "align 8"),
                         ("align 4", 'section ".explicit", align 4'),
                         ("[1 x i8] zeroinitializer", "[16 x i8] zeroinitializer")):
            ir = self.ir.replace(old, new)
            self.assertEqual(self.move(ir), ir)
        with patch.dict(size.LABEL_POINTERS, {None: (8, "TRACK_NAME")}):
            self.assertEqual(self.move(self.ir), self.ir)

    def test_nested_knobs_only_in_synth(self):
        ir = (literal(1) + "@EG_KNOB = dso_local constant [2 x [2 x ptr]] "
              "[[2 x ptr] [ptr @.str.1, ptr null], [2 x ptr] [ptr null, ptr @.str.1]], align 4\n")
        self.assertIn(self.marker, self.move(ir, "dsp/synth.c"))
        self.assertEqual(self.move(ir, "dsp/fx.c"), ir)
        self.assertEqual(self.move(ir, "dsp/sample.c"), ir)
        self.assertEqual(self.move(ir), ir)


class ControlTables(unittest.TestCase):
    marker = ', section ".data.shroom_control"'
    table = '@GROOVE_T = internal constant [11 x [16 x i8]] [' + ', '.join(
        ['[16 x i8] zeroinitializer'] * 11) + '], align 1\n'

    def test_exact_unit_type_and_placement(self):
        pack = size.pack_control_tables
        src = self.table
        out = pack(src, "seq/seq.c")
        self.assertEqual(out.count(self.marker), 1)
        self.assertEqual(out.replace(self.marker, ""), src)
        self.assertEqual(pack(out, "seq/seq.c"), out)
        for unit in (None, "dsp/synth.c", "seq/pattern.c"):
            self.assertEqual(pack(src, unit), src)
        for old, new in (("GROOVE_T", "OTHER"), ("internal", "dso_local"),
                         ("constant", "global"), ("11 x", "12 x"), ("align 1", "align 4"),
                         ("align 1", 'section ".own", align 1')):
            ir = src.replace(old, new)
            self.assertEqual(pack(ir, "seq/seq.c"), ir)

    def test_struct_layout(self):
        spec = "%struct.dm_spec_t = type { float, float, float }\n"
        src = "@SPEC = internal constant [30 x %struct.dm_spec_t] [" + ", ".join(
            ["%struct.dm_spec_t zeroinitializer"] * 30) + "], align 4\n"
        pack = size.pack_control_tables
        self.assertIn(self.marker, pack(spec + src, "dsp/drumline.c"))
        for layout in ("", spec.replace("float", "double"), spec.replace("float", "ptr")):
            self.assertEqual(pack(layout + src, "dsp/drumline.c"), layout + src)


if __name__ == "__main__":
    unittest.main()
