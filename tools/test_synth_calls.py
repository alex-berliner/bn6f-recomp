#!/usr/bin/env python3
"""python3 tools/test_synth_calls.py: the static parts of tools/synth_calls.py."""
import os
import random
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

    def test_no_free_slot_sets_only_the_slot_words(self):
        mem = bytes(0x40000 + 0x8000)
        got = sc.no_free_slot(mem)
        self.assertEqual(sc.slot_bits(), (0x02034000, 0x02034F54, 0x02036710))      # object types 1, 3 and 4
        self.assertEqual([k for k in range(0, len(got), 4) if got[k:k + 4] != bytes(4)], [0x34000, 0x34F54, 0x36710])
        self.assertEqual(mem, bytes(len(mem)))

    def test_a_branch_to_the_next_instruction_has_one_outcome(self):
        got = sc.goals({"blocks": [0x080CDAFC], "conds": [0x080CDB02, 0x080CDB08]})      # bne, and `bge` over nothing
        self.assertEqual(got, {0x080CDAFC, ("next", 0x080CDB02), ("jump", 0x080CDB02), ("next", 0x080CDB08)})

    def test_sweep_sets_what_the_branch_compares_with(self):
        self.assertEqual(sc.immediates(0x080CDB08)[0], 2)                                  # cmp r0, #2
        hdr, mem = [0] * 19, bytearray(0x48000)
        states = sc.sweep((hdr, mem), {"loads": [(0x02000010, 1, 0, True)]}, 0x080CDB08, [2])
        self.assertIn(2, {m[0x10] for _h, m in states})
        self.assertIn(3, {m[0x10] for _h, m in states})
        self.assertEqual(mem, bytearray(0x48000))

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

    def test_goals_are_blocks_and_both_outcomes_of_a_branch(self):
        t = {"blocks": [0x100, 0x106, 0x10A], "conds": [0x104]}
        want = sc.goals(t)
        self.assertEqual(len(want), 5)
        # `if` without an else: every block runs, and still the path that skips the middle one does not
        r = {"pcs": {0x100, 0x102, 0x104, 0x106, 0x108, 0x10A}, "next": {0x100, 0x102, 0x104, 0x106, 0x108}, "jump": set()}
        self.assertEqual(want - sc.reached(r, want), {("jump", 0x104)})

    def test_scramble_leaves_what_the_original_reads(self):
        hdr = [sc.MAGIC, 1, *range(100, 115), 0x08001234, 0x2000001F]
        got = sc.scramble(hdr, {"r5", "r10", "lr"}, random.Random(1))
        self.assertEqual([got[2 + 5], got[2 + 10], got[2 + 13], got[2 + 14], got[17]], [105, 110, 113, 114, 0x08001234])
        self.assertTrue(all(got[2 + r] >> 24 == 0xA5 for r in (0, 1, 4, 6, 12)))
        self.assertEqual(sc.scramble(hdr, {"c"}, random.Random(1))[18], hdr[18])

    def test_fill_calls_are_not_captured_ones(self):
        with tempfile.TemporaryDirectory() as d:
            for f in ("snap_battle_0.bin", "snap_fill_0.bin"):
                open(os.path.join(d, f), "w").close()
            self.assertEqual([os.path.basename(p) for p in sc.calls(d)], ["snap_battle_0.bin"])


if __name__ == "__main__":
    unittest.main()
