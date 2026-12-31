#!/usr/bin/env python3
"""python3 tools/test_branch_calls.py: the static parts of tools/branch_calls.py."""
import os
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import branch_calls as bc  # noqa: E402
import synth_calls as sc  # noqa: E402

MEM = 0x40000 + 0x8000


def state() -> bc.State:
    return [sc.MAGIC, 1, *[0] * 17], bytearray(MEM)


class TestBranchCalls(unittest.TestCase):
    def test_edits_change_a_copy(self):
        old = state()
        hdr, mem = bc.edited(old, "r5 = 0x02000010; b[r5 + 1] = 0x1FF; h[r5 + 2] = 7; w[r5 + 4] = w[r5] + 1; sp = 0x03007D00")
        self.assertEqual(mem[0x10:0x18].hex(), "00ff070001ff0700")
        self.assertEqual((hdr[7], hdr[15]), (0x02000010, 0x03007D00))
        self.assertEqual(old, state())

    def test_only_an_aligned_place_in_ram_is_written(self):
        for edit in ("w[0x02000002] = 1", "b[0x08000000] = 1", "b[0] = 1"):
            with self.assertRaises(ValueError):
                bc.edited(state(), edit)

    def test_a_call_is_never_stored_through_a_link(self):
        with tempfile.TemporaryDirectory() as t:
            there, link = Path(t, "main", "f"), Path(t, "tree", "f")
            there.mkdir(parents=True)
            link.parent.mkdir()
            (there / "snap_fill_0.bin").write_text("0")
            link.symlink_to(there)
            d = bc.own_folder(link)
            (d / "snap_fill_1.bin").write_text("1")
            self.assertFalse(d.is_symlink())
            self.assertEqual(sorted(p.name for p in d.iterdir()), ["snap_fill_0.bin", "snap_fill_1.bin"])
            self.assertEqual([p.name for p in there.iterdir()], ["snap_fill_0.bin"])

    def test_the_frame_at_a_label_counts_the_locals(self):
        lifted = ("\nL_08000000:\n/* 08000000: push {r4-r7,lr} */\n/* 08000002: sub sp, #4 */\nL_08000004:\n/* 08000004: mov r0, #0 */\n"
                  "Next loc_8000004(void) { return U_x(0x08000004); }\n")
        import claude_convert as cc
        self.assertEqual(sc.frame_bytes(cc.entry_frame, lifted, "loc_8000004", 0x08000004), 24)


if __name__ == "__main__":
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "convert"))
    unittest.main()
