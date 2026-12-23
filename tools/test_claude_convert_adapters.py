"""claude_convert.restore_saved, register_body and whole_file_body: the adapter of a converted function."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "convert"), str(ROOT / "tools" / "verify")]

import claude_convert as cc  # noqa: E402

TYPED = "static u32 f(u32 a) {\n    return a + 1;\n}\n\n"


def test_restore_saved_puts_the_registers_back_before_the_return():
    code = TYPED + "Next E(void) {\n    R0 = f(R5);   /* kept for the caller */\n    RETURN_TO_CALLER();\n}"
    out = cc.restore_saved("E", code, "- r5 may be left changed (x)\n- r4 may be left changed (x)\n- r5 may be left changed (y)")
    assert out is not None
    body = out.split("Next E(void) {\n")[1].splitlines()
    assert body[0].startswith("    u32 saved_r4 = R4, saved_r5 = R5;")
    assert body[1:4] == ["    R0 = f(R5);   /* kept for the caller */", "    R4 = saved_r4, R5 = saved_r5;", "    RETURN_TO_CALLER();"]
    assert cc.register_body("E", out) == ""


def test_restore_saved_leaves_what_it_cannot_judge():
    ret = "    RETURN_TO_CALLER();\n}"
    report = "- r4 may be left changed (x)"
    assert cc.restore_saved("E", TYPED + "Next E(void) {\n    R0 = f(R5);\n" + ret, "- c may be left changed (x)") is None
    assert cc.restore_saved("E", TYPED + "Next E(void) {\n    R4 = f(R5);\n" + ret, report) is None      # written on purpose
    assert cc.restore_saved("E", TYPED + "Next E(void) {\n    if (R0)\n        R0 = f(R5);\n" + ret, report) is None


def test_register_body_wants_a_thin_adapter():
    thin = TYPED + "Next E(void) {\n    R0 = f(R0);\n    SET_FLAGS_NZ(R0);\n    cpu.c = CARRY_FLAG();\n    RETURN_TO_CALLER();\n}"
    assert cc.register_body("E", thin) == ""
    noted = TYPED + "/* register form: C and V differ per path */\nNext E(void) {\n    if (R0)\n        R0 = f(R0);\n    RETURN_TO_CALLER();\n}"
    assert "register body" in cc.register_body("E", noted)


def test_whole_file_body(tmp_path, monkeypatch):
    (tmp_path / "npc.c").write_text('/* the file */\n#include "game.h"\n\n/* A does this. */\nNext A(void) {\n    RETURN_TO_CALLER();\n}\n\n'
                                    "/* B does that.\n * More. */\nIWRAM_CODE Next B(void) {\n    if (R0) { R0 = 1; }\n    RETURN_TO_CALLER();\n}\n")
    monkeypatch.setattr(cc, "GAME", tmp_path)
    file, text = cc.whole_file_body("B")
    assert file == "npc.c" and text.startswith("/* B does that.") and text.endswith("RETURN_TO_CALLER();\n}")


def test_an_entry_with_an_override_keeps_its_name(monkeypatch):
    lifted = """static Next L_U_08006270(u32 entry) {
        case 0x8006274: goto L_08006274;
    /* 08006270: push {r4,lr} */
    L_08006274:;
}
Next L_SetScreenFade(void) { return L_U_08006270(0x8006270); }
Next L_loc_8006274(void) { return L_U_08006270(0x8006274); }
"""
    monkeypatch.setattr(cc.farm, "find_lifted", lambda name: (lifted, ""))
    assert cc.extra_entries("SetScreenFade") == ["loc_8006274"]
    assert cc.entry_frame(lifted, "loc_8006274") == ["r4", "lr"]
