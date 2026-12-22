#!/usr/bin/env python3
"""python3 tools/test_synth_calls.py: the static parts of tools/synth_calls.py."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import synth_calls as sc  # noqa: E402


class TestSynthCalls(unittest.TestCase):
    def test_offset_walks_the_snapshot_regions(self):
        self.assertEqual(sc.offset(0x02000010), 0x10)
        self.assertEqual(sc.offset(0x03000000), 0x40000)
        self.assertEqual(sc.offset(0x0E000001), 0x40000 + 0x8000 + 0x400 * 2 + 0x18000 + 0x400 + 1)
        self.assertIsNone(sc.offset(0x08000000))

    def test_entry_state_changes_only_pc_lr_and_mode(self):
        hdr = [sc.MAGIC, 1, *range(100, 115), 0x08001234, 0xF000001F]
        got, _ = sc.entry_state(hdr, bytearray(), 0x08005678)
        self.assertEqual(got[17], 0x08005678)
        self.assertEqual(got[16], sc.RETURN_TO | 1)
        self.assertEqual(got[18], 0xF00000BF)
        self.assertEqual(got[2:16], hdr[2:16])
        self.assertEqual(hdr[17], 0x08001234)

    def test_captured_and_synthetic_calls_are_told_apart(self):
        with tempfile.TemporaryDirectory() as d:
            for f in ("snap_battle_0.bin", "snap_battle_0.exit.bin", "snap_synth_0.bin"):
                open(os.path.join(d, f), "w").close()
            self.assertEqual([os.path.basename(p) for p in sc.calls(d)], ["snap_battle_0.bin"])
            self.assertEqual([os.path.basename(p) for p in sc.synthetic(d)], ["snap_synth_0.bin"])

    def test_a_call_that_only_meets_a_null_object_counts(self):
        with tempfile.TemporaryDirectory() as d:
            self.assertTrue(sc.null_only(d, 0, "bad 0 0"))
            self.assertTrue(sc.null_only(d, 0, "bad 2 64"))
            self.assertFalse(sc.null_only(d, 0, "bad 2 a0851c0"))
            with open(os.path.join(d, "snap_1.bus"), "w") as f:
                f.write("open bus: Bad BIOS Load16: 0x00000024\n1 in all\n")
            self.assertTrue(sc.null_only(d, 1, "bad 0 0"))
            with open(os.path.join(d, "snap_2.bus"), "w") as f:
                f.write("open bus: Bad memory Load8: 0x283ec9ea\n1 in all\n")
            self.assertFalse(sc.null_only(d, 2, "bad 0 0"))

    def test_a_unit_with_several_entries_has_a_body(self):
        self.assertEqual(sc.SHARED.match("static Next U_080013AA(u32 entry) {\n")[1], "080013AA")
        m = sc.ENTRY.match("Next loc_8001440(void) { return U_080013AA(0x8001440); }\n")
        self.assertEqual((m[1], int(m[3], 16)), ("loc_8001440", 0x8001440))
        self.assertEqual(sc.JUMP.match("bne loc_8001440")[1], "loc_8001440")
        self.assertIsNone(sc.JUMP.match("bl sub_80013AA"))
        self.assertIsNone(sc.JUMP.match("bx r1"))


if __name__ == "__main__":
    unittest.main()
