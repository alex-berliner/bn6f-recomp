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
