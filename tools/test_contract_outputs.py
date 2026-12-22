"""Tests of tools/contract_outputs.py: python3 -m pytest tools/test_contract_outputs.py -q

Each test gives the analysis a small assembly file and reads what the callers of a function read after it
returns. A function with no call site (Top) is an entry the analysis cannot see the callers of: they read
everything, so whatever Top itself does not overwrite stays live through it."""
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
