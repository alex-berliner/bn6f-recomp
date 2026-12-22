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


if __name__ == "__main__":
    unittest.main()
