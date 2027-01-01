"""tools/dispatch_check.py on a table of two handlers."""
import struct

import dispatch_check

PARTS = {"first": "void run_first(u8 *p) {\n}\n", "second": "Result\nrun_second(void) {\n}\n"}
SWITCH = """/* Selectors of table (a byte offset; the ROM words, in order: 0x08000011, 0x08000021). */
enum {
    FIRST = 0,
    SECOND = 4,
};
void f(void) {
    switch (x) {
    case FIRST:
        run_first(p);
        break;
    case SECOND:
        run_second();
        break;
    default:
        break;
    }
}
"""
ROM = struct.pack("<II", 0x08000011, 0x08000021)
ADDRESS = {"table": 0x08000000, "first": 0x08000010, "second": 0x08000020}


def said(switch):
    return dispatch_check.check({**PARTS, "f": switch}, ADDRESS, ROM)


def test_right_wrong_and_missing_cases():
    assert said(SWITCH) == (2, [])
    good, wrong = said(SWITCH.replace("run_second();", "run_first(p);"))
    assert good == 1 and "SECOND does not call" in wrong[0]
    good, wrong = said(SWITCH.replace("    case SECOND:\n        run_second();\n        break;\n", ""))
    assert good == 1 and "entry 1 of table has no case" in wrong[0]
    assert "holds" in said(SWITCH.replace("0x08000021)", "0x08000031)"))[1][0]


def test_a_handler_left_out_without_the_enum():
    """chatbox_FE_numberinput, 2027-01-01: the C called six handlers, the table had four more after seven empty words."""
    rom = bytearray(0x60)
    struct.pack_into("<HH", rom, 0, 0x4800, 0x4770)              # f: ldr r0, [pc, #0]; bx r0
    struct.pack_into("<I", rom, 4, 0x08000010)                   # its literal: the table
    struct.pack_into("<5I", rom, 0x10, 0x08000031, 0x08000041, 0, 0, 0x08000051)
    address = {"f": 0x08000000, "jt": 0x08000010, "a": 0x08000030, "b": 0x08000040, "c": 0x08000050}
    others = {n: f"void do_{n}(void) {{\n}}\n" for n in "abc"}

    def left_out(body: str) -> list[str]:
        return dispatch_check.left_out({"f": body, **others}, address, bytes(rom))

    assert left_out("switch (x) { case 0: do_a(); case 1: do_b(); }") == ["f: c, entry 4 of jt, is neither called nor is the table read"]
    assert left_out("do_a(); do_b(); do_c();") == []
    assert left_out("do_a(); call(jt[x]);") == []
    assert left_out("other();") == []
    struct.pack_into("<HH", rom, 0x50, 0xB500, 0xBD00)           # c: push {lr}; pop {pc}
    assert left_out("do_a(); do_b();") == []
