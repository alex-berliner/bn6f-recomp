"""Tests of tools/contract_outputs.py: python3 -m pytest tools/test_contract_outputs.py -q

Each test gives the analysis a small assembly file and reads what the callers of a function read after it
returns. A function with no call site (Top) is an entry the analysis cannot see the callers of: they read
everything, so whatever Top itself does not overwrite stays live through it."""
import functools
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import contract_outputs as co  # noqa: E402


def analyse(asm: str) -> co.Analysis:
    return co.Analysis(co.Program(texts={"t.s": asm}))


def regs(a: co.Analysis, name: str) -> set[str] | None:
    m = a.caller_live(name)
    return None if m is None else set(co.names_of(m))


def fn(name: str, body: str) -> str:
    return f"\tthumb_func_start {name}\n{name}:\n" + "".join(f"\t{x}\n" for x in body.strip().splitlines()) + \
        f"\tthumb_func_end {name}\n"


LEAF = "mov r0, #1\nmov r1, #2\nbx lr"


def test_dead_output_is_not_read():
    a = analyse(fn("Top", "push {lr}\nbl F\nmov r1, #1\nstr r1, [r0]\npop {pc}") + fn("F", LEAF))
    live = regs(a, "F")
    assert live is not None
    assert "r0" in live            # the caller stores through r0
    assert "r1" not in live        # overwritten before any read
    assert "nz" not in live        # `mov r1, #1` sets N and Z


def test_live_output_through_the_caller_return():
    # Mid returns F's r1 untouched to Top, which reads it: r1 is live after F (through Mid's own callers)
    a = analyse(fn("Top", "push {lr}\nbl Mid\nmov r0, #0\nstr r1, [r0]\npop {pc}")
                + fn("Mid", "push {lr}\nbl F\npop {pc}") + fn("F", LEAF))
    assert "r1" in regs(a, "F")
    assert "r0" not in regs(a, "Mid")


def test_tail_call_chain_passes_the_callers_reads_on():
    # G tail-calls F: what G's caller reads after G is what F's callers read
    a = analyse(fn("Top", "push {lr}\nbl G\nmov r0, #5\nstr r1, [r0]\npop {pc}")
                + fn("G", "mov r2, #0\nb F") + fn("F", LEAF))
    live = regs(a, "F")
    assert "r1" in live and "r0" not in live


def test_address_taken_function_is_unknown():
    asm = fn("Top", "push {lr}\nbl F\nmov r0, #0\nmov r1, #0\npop {pc}") + fn("F", LEAF) + \
        "table:\n\t.word F+1\n"
    a = analyse(asm)
    assert regs(a, "F") is None
    assert any("address" in w for w in a.why["F"])


def test_indirect_call_after_the_site_keeps_everything():
    a = analyse(fn("Top", "push {lr}\nbl F\nldr r3, [r2]\nmov lr, pc\nbx r3\nmov r0, #0\nmov r1, #0\npop {pc}")
                + fn("F", LEAF))
    assert {"r0", "r1"} <= regs(a, "F")


def test_flags_read_by_a_branch_and_killed_by_cmp():
    a = analyse(fn("Top", "push {lr}\nbl F\nbeq .x\nbl G\ncmp r0, #0\nbeq .x\nmov r0, #0\n.x:\nmov r0, #0\nmov r1, #0\npop {pc}")
                + fn("F", LEAF) + fn("G", LEAF))
    assert "nz" in regs(a, "F")      # beq right after the call
    assert "nz" not in regs(a, "G")  # cmp sets the flags before the beq
    assert "r0" in regs(a, "G")      # cmp reads r0


def test_prologue_push_is_not_a_read_and_pop_restores():
    # Saver pushes r4 in its prologue and pops it: r4 passes through it, and the caller overwrites r4 later,
    # so F's r4 is dead; a mid-function push is a read (its value can come back in another register)
    a = analyse(fn("Top", "push {lr}\nbl F\nbl Saver\nmov r4, #0\nmov r0, #0\nmov r1, #0\nbl H\npush {r1}\npop {r2}\n"
                          "str r2, [r4]\nmov r1, #0\nmov r2, #0\npop {pc}")
                + fn("F", "mov r4, #1\nbx lr") + fn("Saver", "push {r4, lr}\nmov r4, #1\npop {r4, pc}") + fn("H", LEAF))
    assert "r4" not in regs(a, "F")
    assert "r1" in regs(a, "H")      # pushed, popped into r2, stored


def test_function_that_unwinds_is_unknown():
    a = analyse(fn("Top", "push {lr}\nbl F\nmov r0, #0\nmov r1, #0\npop {pc}")
                + fn("F", "push {lr}\nadd sp, #8\npop {pc}"))
    assert regs(a, "F") is None
    assert any("return" in w for w in a.why["F"])


def test_must_kill_ignores_restored_registers():
    a = analyse(fn("Top", "push {lr}\nbl F\npop {pc}")
                + fn("F", "push {r4, lr}\nmov r4, #1\nmov r0, #1\npop {r4, pc}"))
    k = set(co.names_of(a.kill["F"]))
    assert "r0" in k and "r4" not in k


TABLE = "off_T:\n\t.word F+1, G+1\n"


def dispatcher(after: str, tail: str = "") -> str:
    return fn("Top", f"push {{lr}}\nldr r1, pool\nldr r0, [r1,r0]\nmov lr, pc\nbx r0\n{after}\npop {{pc}}") + \
        "pool:\n\t.word off_T\n" + tail


def test_a_table_function_is_called_where_the_table_is_read():
    a = analyse(dispatcher("mov r0, #0\nstr r2, [r0]\nmov r1, #0") + TABLE + fn("F", LEAF) + fn("G", LEAF))
    live = regs(a, "F")
    assert live is not None and "r2" in live and not {"r0", "r1"} & live and live == regs(a, "G")


def test_a_table_handed_on_is_unknown():
    # the reader makes no indirect call: whoever gets the table does, and that is not followed
    a = analyse(fn("Top", "push {lr}\nldr r1, pool\nbl H\npop {pc}") + "pool:\n\t.word off_T\n" + TABLE
                + fn("F", LEAF) + fn("G", LEAF) + fn("H", LEAF))
    assert regs(a, "F") is None


def test_a_table_kept_in_the_object_is_unknown():
    # Top makes an indirect call too, but it also stores the table: someone else may call through it later
    kept = "push {lr}\nldr r1, pool\n%s\nldr r0, [r1,r0]\nmov lr, pc\nbx r0\nmov r0, #0\nmov r1, #0\npop {pc}"
    rest = "pool:\n\t.word off_T\n" + TABLE + fn("F", LEAF) + fn("G", LEAF)
    assert regs(analyse(fn("Top", kept % "str r1, [r5,#4]") + rest), "F") is None
    assert regs(analyse(fn("Top", kept % "str r1, [sp]") + rest), "F") is not None
    assert regs(analyse(fn("Top", kept % "ldr r2, [r1,#4]\nstr r2, [r5]") + rest), "F") is None      # a word of it
    assert regs(analyse(fn("Top", kept % "ldrb r2, [r1,#4]\nstr r2, [r5]") + rest), "F") is not None


def test_a_table_given_to_a_reader_is_unknown():
    given = fn("Top", "push {lr}\nldr r1, pool\nbl H\nldr r1, pool\nldr r0, [r1,r0]\nmov lr, pc\nbx r0\nmov r0, #0\nmov r1, #0\npop {pc}")
    rest = "pool:\n\t.word off_T\n" + TABLE + fn("F", LEAF) + fn("G", LEAF)
    assert regs(analyse(given + rest + fn("H", "ldr r0, [r1]\nbx r0")), "F") is None
    assert regs(analyse(given + rest + fn("H", LEAF)), "F") is not None


def test_an_address_kept_outside_a_table_is_unknown():
    a = analyse(dispatcher("mov r0, #0\nmov r1, #0", fn("K", "ldr r0, other\nbx lr") + "other:\n\t.word F+1\n") + TABLE
                + fn("F", LEAF) + fn("G", LEAF))
    assert regs(a, "F") is None and regs(a, "G") is not None


def test_a_call_through_a_table_reads_what_its_functions_read():
    # F reads r3: live after H, which comes before the call through the table; r2 is not
    a = analyse(fn("Top", "push {lr}\nbl H\nldr r1, pool\nldr r0, [r1,r0]\nmov lr, pc\nbx r0\nmov r0, #0\nmov r1, #0\n"
                          "mov r2, #0\nmov r3, #0\npop {pc}") + "pool:\n\t.word off_T\n" + TABLE
                + fn("F", "mov r0, r3\nbx lr") + fn("G", LEAF) + fn("H", LEAF))
    assert "r3" in regs(a, "H") and "r2" not in regs(a, "H")


def test_falling_into_the_next_function_is_a_tail_call():
    a = analyse(fn("Top", "push {lr}\nbl E\nmov r0, #0\nstr r1, [r0]\npop {pc}") + fn("E", "mov r0, #3") + fn("F", LEAF))
    assert "r1" in regs(a, "E") and "r1" in regs(a, "F") and "r0" not in regs(a, "F")


def test_shared_tail_with_a_frame_is_followed():
    a = analyse(fn("Top", "push {lr}\nbl E\nbl D\nmov r0, #0\nmov r1, #0\npop {pc}")
                + fn("E", "push {r4, lr}\nmov r4, #1\nb Tail") + fn("D", "push {lr}\nb Tail") + fn("Tail", "mov r0, #2\npop {r4, pc}"))
    assert regs(a, "E") is not None          # push {r4,lr} ... pop {r4,pc}
    assert regs(a, "D") is None              # pops more than it pushed


def test_sp_sub_with_three_operands_and_a_named_slot():
    a = analyse(".equiv slot, 4\n" + fn("Top", "push {lr}\nbl F\nmov r0, #0\nmov r1, #0\npop {pc}")
                + fn("F", "push {lr}\nsub sp, sp, #8\nstr r0, [sp,#slot]\nadd sp, sp, #8\npop {pc}"))
    assert regs(a, "F") is not None


def whole(asm: str) -> co.Analysis:
    return co.Analysis(co.Program(texts={"t.s": asm}, whole=True))


# a call through memory (Open), a function whose address is only in data (Cb: reads r1), and Mid, which Cb's kind calls
OPEN = fn("Open", "push {lr}\nldr r2, [r0]\nmov lr, pc\nbx r2\nmov r3, #0\nstr r3, [r3]\npop {pc}")
CB = fn("Cb", "push {r4,lr}\nstr r1, [r1]\nbl Leaf\npop {r4,pc}") + fn("Leaf", LEAF)
DATA = "table:\n\t.word Cb+1\n"


def test_a_call_nobody_traced_reaches_the_functions_whose_address_is_taken():
    a = whole(OPEN + CB + DATA)
    assert set(co.names_of(a.live0["Open"][3])) >= {"r1"}          # what Cb reads, not every register
    assert "r7" not in set(co.names_of(a.live0["Open"][3]))
    assert regs(a, "Cb") is not None and "r3" not in regs(a, "Cb")  # its caller is Open, which writes r3 first
    assert regs(analyse(OPEN + CB + DATA), "Cb") is None            # not a whole program: unknown


def test_a_literal_pool_call_is_a_plain_call():
    top = fn("Top", "push {lr}\nldr r1, pool\nmov lr, pc\nbx r1\nmov r0, #0\nstr r2, [r0]\npop {pc}") + "pool:\n\t.word F+1\n"
    a = whole(top + fn("F", LEAF))
    assert a.direct == [("Top", 3, "F")]
    assert a.p.funcs["Top"].steps[3].kind == "call"


def test_a_function_that_never_runs_asks_nothing_of_its_callees():
    text = fn("Never", "push {lr}\nbl F\nstr r1, [r0]\npop {pc}") + OPEN + DATA + CB + fn("F", LEAF)
    a = whole(text)
    assert regs(a, "Never") is None
    assert "r1" in regs(a, "F") and "r4" not in regs(a, "F")


def test_a_bios_call_reads_its_own_arguments_only():
    a = analyse(fn("Div", "svc 6\nmov pc, lr") + fn("Odd", "svc 0x99\nmov pc, lr"))
    assert set(co.names_of(a.live0["Div"][0])) == {"r0", "r1"}
    assert set(co.names_of(a.live0["Odd"][0])) == {"r0", "r1", "r2", "r3"}


def test_a_push_that_ends_in_mov_pc_lr_is_a_save():
    a = analyse(fn("F", "push {r1}\nmov r1, #1\nand r0, r1\npop {r1}\nmov pc, lr"))
    assert "r1" not in set(co.names_of(a.live0["F"][0]))


def test_a_comment_mark_inside_a_line_comment_opens_nothing():
    # `// symdb: void f(u32 r5 /* object *);` swallowed the functions behind it (2026-12-23)
    a = analyse(fn("Top", "push {lr}\nbl F\nmov r1, #1\nstr r1, [r0]\npop {pc}")
                + "// symdb: void F(u32 r5 /* object *);\n" + fn("F", LEAF) + "/* a real\nblock */\n" + fn("G", LEAF))
    assert {"F", "G"} <= set(a.p.fns)
    assert "r1" not in regs(a, "F")


def test_a_call_that_gets_its_table_on_two_paths_reaches_both():
    # (RunAIAttack: the caller's table in r0, or its own) here two tables of its own: the call reaches F and G
    two = "poolT:\n\t.word off_T\npoolU:\n\t.word off_U\noff_T:\n\t.word F+1\noff_U:\n\t.word G+1\n"
    body = "push {lr}\nldr r1, poolT\ncmp r0, #0\nbeq join\nldr r1, poolU\njoin:\nldr r0, [r1,r0]\nmov lr, pc\nbx r0\npop {pc}"
    a = analyse(fn("Top", body) + two + fn("F", LEAF) + fn("G", LEAF))
    assert [set(v) for v in a.itargets.values()] == [{"F", "G"}]


def test_a_table_from_the_caller_leaves_the_call_open():
    body = "push {lr}\ncmp r1, #0\nbeq join\nldr r0, poolT\njoin:\nldr r0, [r0,r1]\nmov lr, pc\nbx r0\npop {pc}"
    a = whole(fn("Top", body) + "poolT:\n\t.word off_T\noff_T:\n\t.word F+1\n" + fn("F", LEAF))
    assert not a.itargets and len(a.open_sites) == 1


def test_an_unknown_arm_function_with_an_indirect_branch_is_an_error():
    # it left the analysis with a partial list of call sites, without a word (2026-12-23)
    import pytest
    arm = "\tarm_func_start NewArm\nNewArm:\n\tmov lr, pc\n\tbx r3\n\tbx lr\n\tarm_func_end NewArm\n"
    with pytest.raises(ValueError, match="NewArm is ARM code"):
        whole(arm + fn("F", LEAF))


def test_a_label_nobody_names_is_the_rest_of_the_table_before_it():
    a = whole(fn("Top", "push {lr}\nldr r1, poolT\nldr r0, [r1,r0]\nmov lr, pc\nbx r0\npop {pc}")
              + "poolT:\n\t.word off_T\noff_T:\n\t.word F+1\noff_U:\n\t.word G+1\n" + fn("F", LEAF) + fn("G", LEAF))
    assert [set(v) for v in a.itargets.values()] == [{"F", "G"}]


def test_a_table_with_a_label_inside_a_function_is_entered_there():
    a = whole(fn("Top", "push {lr}\nldr r1, poolT\nldr r0, [r1,r0]\nmov lr, pc\nbx r0\npop {pc}")
              + "poolT:\n\t.word off_T\noff_T:\n\t.word F+1\n\t.word mid+1\n" + fn("F", LEAF) + fn("G", "mov r0, #0\nmid:\nmov r1, r3\nbx lr"))
    assert not a.open_sites and [set(t) for t in a.ientries.values()] == [{("F", 0), ("G", 1)}]
    assert "r3" in co.names_of(a._liveness(a.p.funcs["Top"], 0, True, a.live0)[0])


def frame(body: str) -> list[list[str]]:
    p = co.Program(texts={"t.s": fn("F", body)})
    r = co.frame_reads(p.resolve("F")[0] if not isinstance(p.resolve("F")[0], str) else p.fns[p.resolve("F")[0]])
    return None if r is None else [sorted(v) for _, v in sorted(r.items())]


def test_frame_reads_tell_an_argument_from_a_saved_register():
    assert frame("push {r0, r4, lr}\nldr r0, [sp, #0]\nadd sp, #4\npop {r4, pc}") == [["r0"]]
    assert frame("push {r4, lr}\nmov r4, #1\npop {r4, pc}") == [[]]


def test_labels_with_two_colons_or_none():
    a = analyse(fn("Top", "push {lr}\nbl F\nmov r1, #1\nstr r1, [r0]\npop {pc}").replace("Top:", "Top::")
                + fn("F", "cmp r0, #0\nbeq loc_8001234\nmov r0, #1\nloc_8001234\nmov r1, #2\nbx lr").replace("\tloc_8001234\n", "loc_8001234\n"))
    live = regs(a, "F")
    assert "r0" in live and "r1" not in live


def test_a_switch_stays_in_its_function():
    body = "cmp r0, #1\nbhi out\nlsl r0, r0, #2\nldr r1, poolS\nadd r0, r0, r1\nldr r0, [r0]\nmov pc, r0\none:\nmov r2, #1\nb out\ntwo:\nmov r2, r3\nout:\nmov r0, #0\nmov pc, lr"
    a = whole(fn("Top", "push {lr}\nbl F\nmov r1, #1\nmov r3, #0\npop {pc}") + fn("F", body) + "poolS:\n\t.word table\ntable:\n\t.word one\n\t.word two\n")
    f = a.p.funcs["F"]
    assert [f.fn.ins[i].text().split(":")[0] for s in f.steps if s.kind == "switch" for i in sorted(s.locals)] == ["mov r2, #1", "mov r2, r3"]
    assert "r3" in co.names_of(a._liveness(f, 0, True, a.live0)[0])


def test_a_leading_push_of_a_register_nobody_loads_is_no_read():
    asm = fn("Top", "push {lr}\nbl F\nmov r2, #0\nbl G\npop {pc}") + fn("F", LEAF)
    assert "r1" not in regs(analyse(asm + fn("G", "push {r1, lr}\nmov r1, #0\nadd sp, #4\npop {pc}")), "F")
    assert "r1" in regs(analyse(asm + fn("G", "push {r1, lr}\nldr r0, [sp, #0]\nadd sp, #4\npop {pc}")), "F")


def test_a_call_through_a_table_kills_what_all_its_functions_write():
    asm = fn("Top", "push {lr}\nbl F\nldr r1, poolT\nldr r0, [r1,r0]\nmov lr, pc\nbx r0\nstr r2, [r3]\npop {pc}") + \
        "poolT:\n\t.word off_T\noff_T:\n\t.word G+1\n\t.word H+1\n" + fn("F", LEAF)
    a = analyse(asm + fn("G", "mov r2, #0\nmov r3, #0\nbx lr") + fn("H", "mov r2, #1\nbx lr"))
    assert "r3" in regs(a, "F") and "r2" not in regs(a, "F")


# ── facts about the game ───────────────────────────────────────────────────────────────────────────────────

@functools.lru_cache(1)
def game() -> co.Analysis:
    return co.analysis()


def test_every_fact_names_something_in_the_game():
    p, words = game().p, game()._at
    for facts in (co.NAMED_TABLES, co.TABLE_PARAM, co.BALANCED, co.QUEUES, co.PAIRED, co.OPEN_FROM, co.OPERANDS, co.STUB_CALLS, co.CUTSCENE_BEHIND, co.SAVED_IN_PIECES):
        assert not [n for n in facts if n not in p.fns]
    assert not [n for _, more in co.OPERANDS.values() for n in more if n not in p.fns]
    assert not [n for _, _, more in co.STUB_CALLS.values() for n in more if n not in p.fns]
    assert not [t for ts in co.NAMED_TABLES.values() for t in ts if t.startswith("off_80") and t not in words]


def test_paired_tables_have_a_row_for_each_other():
    assert {root for _, (root, _) in game().rows} == set(co.PAIRED)
    for root, (first, _, second, _) in co.PAIRED.items():
        steps = game().p.funcs[root].steps
        assert steps[first].kind == "call" and steps[second].kind == "icall"


def test_a_script_calls_only_what_stands_behind_its_command_byte():
    a = game()
    assert a._commands("MapScriptCmd_call_native_function") == [(0x25, 1)]          # map_script.inc:509
    assert a._commands("CutsceneCmd_call_native_with_return_value") == [(0x4B, 1)]  # cutscene_script.inc:1299
    assert a._commands("npc_runNativeCallback_809ea74") == [(0x35, 1), (0x37, 5)]
    assert a._commands("run_eStruct200a6a0_Callback_8002484") == [(0x58, 5), (0x38, 5)]
    assert a._may_reach("MapScriptCmd_call_native_function", "camera_tickRaiseTimer_8072B54")
    assert not a._may_reach("MapScriptCmd_call_native_function", "object_spawnType4")         # a word of asm31.s


def test_dead_code_is_never_called_from_live_code():
    a = game()
    assert not [n for n, f in a.p.funcs.items() if n not in a.dead for s in f.steps if s.target in a.dead and s.target is not None]


def test_the_queue_arguments_the_difftest_leaves_out_are_the_unread_ones():
    """cport/host/difftest.c g_queued_calls: every function that can be queued, with what it reads of r0-r2."""
    text = open(Path(co.ROOT) / "cport/host/difftest.c").read()
    listed = {name: int(reads) for reads, name in re.findall(r"\{ 0x08\w+u, (\d) \},\s+/\* (\w+) \*/", text)}
    a = co.analysis()
    queued = {f for fs in a.queued.values() for f in fs}
    assert listed == {f: a.live0[f][0] & 7 for f in queued}
