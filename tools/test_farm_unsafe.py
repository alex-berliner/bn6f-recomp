#!/usr/bin/env python3
"""python3 tools/test_farm_unsafe.py: farm.unsafe_reads() on the two bugs it is for (needs a lift, as farm.py does)."""
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/convert")]
import farm  # noqa: E402

BELOW = """static void sort(u32 sp) { ST32(sp - 20, 1); }
Next shellSortByKey(void) {
    %ssort(SP);
    RETURN_TO_CALLER();
}
"""
RESTORED = """static u32 match(u32 id, u32 start) {
    call_encryption_applyPackAndSetEventFlag_802963C_result applied =
        call_encryption_applyPackAndSetEventFlag_802963C(id);
    return %s;
}
Next custMenu_matchChipComboPattern(void) {
    R1 = match(R0, R1);
    RETURN_TO_CALLER();
}
"""


class TestUnsafeReads(unittest.TestCase):
    def test_memory_below_the_stack_pointer(self):
        self.assertIn("below the stack pointer", farm.unsafe_reads("shellSortByKey", BELOW % ""))
        self.assertEqual("", farm.unsafe_reads("shellSortByKey", BELOW % "SP -= 72; "))

    def test_a_register_the_callee_only_restores(self):
        name = "custMenu_matchChipComboPattern"
        self.assertIn("saves r1 and restores it", farm.unsafe_reads(name, RESTORED % "applied.r1"))
        self.assertEqual("", farm.unsafe_reads(name, RESTORED % "start"))

    def test_a_table_between_the_iwram_routines(self):
        code = "static u32 f(u32 i) {\n    return LD32(%s + i);   /* A_iJumpTable3005D10 */\n}\n"
        self.assertIn("line 2: A_iJumpTable3005D10", farm.unsafe_reads("t1_dispatchJumpTable", code % "A_iJumpTable3005D10"))
        self.assertEqual("", farm.unsafe_reads("t1_dispatchJumpTable", code % "IWRAM_ROM(A_iJumpTable3005D10)"))

    def test_the_same_table_by_its_number(self):
        code = "#define TABLE %s\nstatic u32 f(u32 i) {\n    return LD8(TABLE + i);\n}\n"
        self.assertIn("line 1: 0x30069A0 is A_byte_30069A0", farm.unsafe_reads("sub_804AE04", code % "0x30069A0u"))
        self.assertEqual("", farm.unsafe_reads("sub_804AE04", code % "IWRAM_ROM(0x30069A0u)"))

    def test_a_copy_over_the_ports_iwram_code(self):
        copy = "static void init(void) {\n    copy(A_SoundMainRAM, A_byte_3005700, 0x400);\n}\n"
        self.assertIn("line 2: A_byte_3005700 lies in", farm.unsafe_reads("m4aSoundInit", copy))
        self.assertEqual("", farm.unsafe_reads("SoundMain", "static void run(void) {\n    R3 = A_byte_3005700 + 1;\n}\n"))

    def test_the_tree_writes_nothing_over_the_ports_iwram_code(self):
        import re
        for file in sorted((ROOT / "cport/src/game").rglob("*.c")):
            bare = farm.blank_comments(file.read_text())
            found = [m[1] for m in re.finditer(r"\b(A_\w+)(?!\w)(?!\s*[+|]\s*1\b)", bare) if m[1] in farm.port_iwram()
                     and not bare[:m.start()].endswith("IWRAM_ROM(")]
            self.assertEqual([], found, file.name)

    def test_the_tree_reads_no_iwram_table(self):
        import re
        for file in sorted((ROOT / "cport/src/game").rglob("*.c")):
            bare = farm.blank_comments(file.read_text())
            found = [m[0] for m in re.finditer(r"\bA_\w+", bare) if m[0] in farm.iwram_tables()
                     and not bare[:m.start()].endswith("IWRAM_ROM(")]
            self.assertEqual([], found, file.name)

    def test_the_tree_uses_no_memory_below_the_stack_pointer(self):
        """FillByEightWords was installed before the rule: its fill word lay there, an interrupt overwrote it during the
        fill, and battles2 failed for whatever shifted the timing (batch 421 took two correct functions out)."""
        import layout
        for file in sorted((ROOT / "cport/src/game").rglob("*.c")):
            text = file.read_text()
            parts = [(p.owner, p.text) for p in layout.parts_of(file.name, text)[1]] if layout.PART.search(text) else [(file.name, text)]
            found = [n for n, code in parts if farm.uses_memory_below_sp(n, farm.blank_comments(code))]
            self.assertEqual([], found, file.name)


if __name__ == "__main__":
    unittest.main()
