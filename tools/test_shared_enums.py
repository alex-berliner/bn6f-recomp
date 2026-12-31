"""Tests of tools/shared_enums.py: python3 -m pytest tools/test_shared_enums.py -q"""
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import shared_enums as se  # noqa: E402

STATE = {0: "CUR_STATE_INITIALIZE", 4: "CUR_STATE_UPDATE", 8: "CUR_STATE_DESTROY"}
SHARED = {"BattleObject.CurState": STATE, "BattleObject.CurStateActionPhaseAndPhaseInitialized": STATE,
          "BattleObject.PhaseInitialized": {4: "BATTLE_OBJECT_PHASE_INITIALIZED"}, "BattleObject.CurAnimCopy": {0xFF: "BATTLE_OBJ_ANIM_NONE"},
          "BattleObject.Flags": {1: "OBJECT_FLAG_ACTIVE", 2: "OBJECT_FLAG_VISIBLE"}, "AIAttackVars.StepInitialized": {4: "AI_STEP_INITIALIZED"}}
ALL_FIELDS = "\n".join(f"ldrb r0, [r5,#o{f.replace('.', '_')}]\ntst r0, r0" for f in SHARED)


@pytest.fixture(autouse=True)
def original(monkeypatch):
    """Every part's original names all fields, unless a test says otherwise."""
    asm = {n: ALL_FIELDS for n in ("part_a", "part_b")}
    monkeypatch.setattr(se, "asm_functions", lambda: asm)
    return asm


def run(code, part="part_a"):
    file = se.File("x.c", f"/* ── {part} ── */\n{code}")
    args = se.field_parameters([file], {f.partition(".")[2] for f in SHARED})
    edit = se.plan(file, SHARED, args)
    return se.rewrite(file, edit), edit


def test_a_switch_a_store_and_a_comparison_get_the_shared_name_and_the_enum_goes():
    new, edit = run("/* Byte offsets into the handler table. */\nenum {\n    S_INIT = 0, /* set up */\n    S_RUN = 4,\n    S_END = 8\n};\n\n"
                    "void f(BattleObject *o) {\n    switch (o->CurState) {\n    case S_INIT:\n        break;\n    case S_RUN:\n        break;\n    }\n"
                    "    o->CurStateActionPhaseAndPhaseInitialized = S_END;\n    if (o->CurState == S_RUN && a) {\n    }\n}\n")
    assert "enum" not in new and "Byte offsets" not in new and "S_" not in new.replace("CUR_S", "").replace("STATE_", "")
    assert "case CUR_STATE_INITIALIZE:" in new and "Initialized = CUR_STATE_DESTROY;" in new and "== CUR_STATE_UPDATE && a" in new
    assert len(edit.uses) == 4


def test_an_entry_with_another_use_stays():
    new, _ = run("enum { FOUR = 4 };\nvoid f(BattleObject *o) {\n    o->CurState = FOUR;\n    o->Timer = FOUR;\n}\n")
    assert "enum { FOUR = 4 };" in new and "CurState = CUR_STATE_UPDATE;" in new and "Timer = FOUR;" in new


def test_a_part_of_an_expression_is_no_use_of_the_field():
    code = "enum { FOUR = 4 };\nvoid f(BattleObject *o) {\n    o->CurState = FOUR + n;\n    x = o->CurState + FOUR;\n    y[o->CurState] = FOUR;\n}\n"
    assert run(code)[0].endswith(code)


def test_a_local_that_only_holds_the_field_counts_as_the_field():
    head = "enum { FOUR = 4 };\nvoid f(BattleObject *o) {\n    u32 s = o->CurState;\n"
    assert "s == CUR_STATE_UPDATE" in run(head + "    if (s == FOUR) {\n    }\n}\n")[0]
    assert "s == FOUR" in run(head + "    s = 3;\n    if (s == FOUR) {\n    }\n}\n")[0]


def test_an_inner_switch_on_another_value_keeps_its_names():
    new, _ = run("enum { A = 4, B = 8 };\nvoid f(BattleObject *o) {\n    switch (o->CurState) {\n    case A:\n        switch (n) {\n"
                 "        case B:\n            break;\n        }\n    }\n}\n")
    assert "case CUR_STATE_UPDATE:" in new and "case B:" in new and "enum { B = 8 };" in new.replace("  ", " ")


def test_other_types_and_undeclared_objects_are_left():
    new, edit = run("enum { A = 4 };\nvoid f(OverworldMapObject *o) {\n    o->CurState = A;\n}\nvoid g(Unknown *o) {\n    o->CurState = A;\n}\n")
    assert "CUR_STATE" not in new and [why for _, why in edit.left] == ["the object's type is not declared"]


def test_the_original_must_name_the_field(original):
    original["part_a"] = "ldrb r0, [r5,#8]"
    assert "CurState = A;" in run("enum { A = 4 };\nvoid f(BattleObject *o) {\n    o->CurState = A;\n}\n")[0]


def test_a_flag_needs_the_test_for_zero_in_the_original(original):
    code = "enum { A = 4 };\nvoid f(BattleObject *o) {\n    o->PhaseInitialized = A;\n}\n"
    assert "= BATTLE_OBJECT_PHASE_INITIALIZED;" in run(code)[0]
    original["part_a"] = "mov r0, #4\nstrb r0, [r5,#oBattleObject_PhaseInitialized]"
    assert "= A;" in run(code)[0]


def test_a_function_with_other_values_of_the_field_is_left():
    code = ("enum { A = 4, B = 8, C = 0xC };\nvoid f(BattleObject *o) {\n    switch (o->CurState) {\n    case A:\n    case B:\n    case C:\n"
            "        break;\n    }\n    o->CurAnimCopy = 0xFF;\n}\n")
    new, edit = run(code)
    assert "CUR_STATE" not in new and len(edit.left) == 2


def test_an_argument_that_only_goes_into_the_field():
    new, _ = run("enum { A = 4 };\nstatic void set(BattleObject *o, u32 v) {\n    o->CurState = v;\n}\n"
                 "static void both(BattleObject *o, u32 v) {\n    o->CurState = v;\n    o->Timer = v;\n}\n"
                 "void f(BattleObject *o) {\n    set(o, A);\n    both(o, A);\n}\n")
    assert "set(o, CUR_STATE_UPDATE);" in new and "both(o, A);" in new


def test_the_entry_after_a_removed_one_keeps_its_value():
    new, _ = run("enum { A = 4, B, C };\nvoid f(BattleObject *o) {\n    o->CurState = A;\n    o->Timer = B + C;\n}\n")
    assert "B = 5, C };" in new


def test_a_wrapped_entry_and_its_long_comment_go_whole():
    new, _ = run("enum {\n    /* about A */\n    A =\n        4, /* one\n            * two */\n    /* about B */\n    B = 5 /* b */\n};\n"
                 "void f(BattleObject *o) {\n    o->CurState = A;\n    o->Timer = B;\n}\n")
    assert "enum {\n    /* about B */\n    B = 5 /* b */\n};" in new and "about A" not in new and "two" not in new


def test_macros_and_wrong_shared_names():
    new, _ = run("#define A 0xFF /* none */\n#define KEEP 4\nvoid f(BattleObject *o) {\n    o->CurAnimCopy = A;\n"
                 "    o->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;\n}\n")
    assert "define A" not in new and "define KEEP 4" in new and "= BATTLE_OBJ_ANIM_NONE;" in new
    assert "= BATTLE_OBJECT_PHASE_INITIALIZED;" in new


def test_bits_get_the_or_of_their_names_and_an_unknown_bit_none():
    new, _ = run("enum { BOTH = 3, ODD = 0x42 };\nvoid f(BattleObject *o) {\n    o->Flags |= BOTH;\n    o->Flags &= ~BOTH;\n    o->Flags |= ODD;\n}\n")
    assert "Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;" in new and "&= ~(OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);" in new
    assert "Flags |= ODD;" in new and "BOTH" not in new


def test_bn6f_may_call_the_byte_by_its_old_name_or_the_header_field(original):
    code = "enum { A = 4, V = 2 };\nvoid f(AIAttackVars *v, BattleObject *o) {\n    v->StepInitialized = A;\n    o->Flags |= V;\n}\n"
    original["part_a"] = "ldrb r0, [r7,#oAIAttackVars_AttackElement]\ntst r0, r0\nldrb r0, [r5,#oObjectHeader_Flags]"
    new = run(code)[0]
    assert "= AI_STEP_INITIALIZED;" in new and "|= OBJECT_FLAG_VISIBLE;" in new


def flag(entry, field="o->PhaseInitialized", above=""):
    return run(f"{above}enum {{ {entry} }};\nvoid f(BattleObject *o, AIAttackVars *v) {{\n    {field} = {entry.split()[0]};\n    x = {field} == {entry.split()[0]};\n}}\n")[0]


def test_a_comment_that_says_more_stays_at_the_first_use():
    new = flag("A = 4 /* PhaseInitialized once the banner has been drawn */")
    assert new.count("banner") == 1 and "INITIALIZED; /* PhaseInitialized once the banner has been drawn */" in new
    assert "banner" in flag("A = 4", above="/* PhaseInitialized once the banner has been drawn. */\n")
    assert "damage effect" in flag("DAMAGE_EFFECT_STARTED = 4")


def test_a_comment_that_says_nothing_new_goes():
    assert "/*" not in flag("A = 4 /* the phase has started */").split("{", 1)[1]
    assert "/*" not in flag("PHASE_STARTED = 4").split("{", 1)[1]
    assert "/*" not in flag("A = 4 /* the attack's element: fire and water */", "v->StepInitialized").split("{", 1)[1]       # a disproved reading


def test_a_comment_about_all_entries_or_the_function_does_not_move():
    new, _ = run("enum {\n    /* offsets of the banner handler pointers */\n    A = 4,\n    B = 5\n};\nvoid f(BattleObject *o) {\n    o->CurState = A;\n    o->Timer = B;\n}\n")
    assert "UPDATE;\n" in new


def test_the_handler_a_case_runs_is_not_repeated():
    new, _ = run("enum { HOP_AWAY_FAST = 4 };\nvoid f(BattleObject *o) {\n    switch (o->CurState) {\n    case HOP_AWAY_FAST:\n        hop_away_fast(o);\n    }\n}\n")
    assert "case CUR_STATE_UPDATE:\n" in new


def test_a_name_another_part_uses_keeps_its_entry():
    file = se.File("x.c", "/* ── part_a ── */\nenum { A = 4 };\nvoid f(BattleObject *o) {\n    o->CurState = A;\n}\n"
                          "/* ── part_b ── */\nvoid g(BattleObject *o) {\n    o->Timer = A;\n}\n")
    new = se.rewrite(file, se.plan(file, SHARED, {}))
    assert "enum { A = 4 };" in new and "CurState = CUR_STATE_UPDATE" in new


def test_the_header_gives_one_enum_per_field_group():
    shared = se.shared_names(se.shared_enums())
    assert shared["BattleObject.CurState"] == STATE
    assert shared["BattleObject.CurAnimCopy"] == {0xFF: "BATTLE_OBJ_ANIM_NONE"}
    assert not {"BattleObject.CurAction", "BattleObject.CurPhase", "BattleObject.CurAnim"} & set(shared)


def test_disagree():
    assert se.disagree(["STATE_LOAD_SPRITE", "CUR_STATE_FADE"])
    assert not se.disagree(["STATE_DESTROY", "OBJECT_DESTROY", "X_DESTROY"])
