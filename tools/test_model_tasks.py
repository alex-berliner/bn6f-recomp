"""tools/model_tasks.py: the refusals it adds to the idiomatic check, and the texts it compares."""
import ast
import re
import sys
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parent))
import pytest
import model_tasks as mt  # noqa: E402
import joint_test  # noqa: E402
import run_guard  # noqa: E402

OLD = """static u32 read_it(u32 address) {
    return LD32(address);
}

Next f(void) {
    R0 = read_it(R5);
    RETURN_TO_CALLER();
}
"""


def part(body: str, head: str = "") -> str:
    return head + f"static u32 read_it(u32 address) {{\n{body}\n}}\n\nNext f(void) {{\n    R0 = read_it(R5);\n    RETURN_TO_CALLER();\n}}\n"


def test_number_to_pointer_is_refused():
    assert mt.tricks(part("    u32 *p = (u32 *)address;\n    return *p;"), OLD)
    assert mt.tricks(part("    return *(u32 *)(uintptr_t)address;"), OLD)


def test_void_local_and_macro_are_refused():
    assert mt.tricks(part("    void *p = eToolkit.CutsceneStatePtr;\n    return 0;"), OLD)
    assert mt.tricks(part("    return READ(address);", "#define READ(a) LD32(a)\n"), OLD)


def test_comment_about_the_test_is_refused():
    assert mt.tricks(part("    return 0;", "/* one random-input trial fails here */\n"), OLD)


def test_plain_struct_code_passes():
    code = "typedef struct { u8 pad_00[4]; u32 Count; } Work;\n\nstatic u32 read_it(Work *work) {\n    return work->Count;\n}\n\n" \
           "Next f(void) {\n    R0 = read_it(G(Work, R5));\n    RETURN_TO_CALLER();\n}\n"
    assert mt.tricks(code, OLD) == []


def test_local_layouts():
    code = "typedef struct {\n    u8 pad_00[4];\n    u16 Count;\n    u8 *Next;\n} Work;\n\nNext f(void) {\n    run(G(Work, R5));\n}\n"
    assert mt.local_layouts(code, OLD)["Work"] == {"Count": (4, 2), "Next": (8, 4)}


def test_digest_ignores_static_and_spaces():
    assert mt.digest("static u32 f(u32 a) {\n  return a;\n}") == mt.digest("u32 f(u32 a) { return a; }")
    assert mt.digest("u32 f(u32 a) { return a; }") != mt.digest("u32 f(u32 a) { return a + 1; }")


def test_digest_ignores_the_layout(tmp_path):
    old = "u32 f(u32 a) {\n  if (a)\n    return g(a,\n             1);\n  return a;\n}"
    new = "u32 f(u32 a) {\n    if (a) {\n        return g(a, 1);\n    }\n    return a;\n}\n"
    assert mt.digest(old) == mt.digest(new)
    (tmp_path / "old_part.c").write_text(old)
    # recorded before cport/src/game had one layout: brought up to date from the stored text
    assert mt.digest_of(mt.spaced_digest(old), tmp_path / "old_part.c") == mt.digest(new)
    assert mt.digest_of("another", tmp_path / "old_part.c") == "another"


def test_a_bios_call_may_not_be_written_out() -> None:
    old = "static u32 divide(u32 a, u32 b) { R0 = a; R1 = b; swi_call(6); return R0; }\n"
    assert any("BIOS" in x for x in mt.tricks("static u32 divide(u32 a, u32 b) { return a / b; }\n", old))
    assert not any("BIOS" in x for x in mt.tricks(old, old))
    # bios.h's C function is the same call without the guest registers
    assert not any("BIOS" in x for x in mt.tricks("static u32 divide(u32 a, u32 b) { return bios_divide(a, b).quotient; }\n", old))
    assert any("BIOS" in x for x in mt.tricks("static u32 divide(u32 a, u32 b) { return my_bios(a / b); }\n", old))


def test_the_caller_waits_when_another_result_changes_the_signature() -> None:
    callee = "void step(BattleObject *object) {\n    object->Timer = 0;\n}\n"
    caller = "void step(u32 object);\n\nstatic void run(u32 object) {\n    step(object);\n}\n"
    assert list(mt.clashes({"a": callee, "b": caller}, {})) == ["b"]
    assert not mt.clashes({"a": callee, "b": caller.replace("step(u32 object);", "step(BattleObject *object);")}, {})
    assert list(mt.clashes({"a": "static " + callee, "b": caller}, {})) == ["a"]
    assert list(mt.clashes({"a": callee.replace("step", "tick"), "b": caller}, {"a": callee})) == ["a"]
    assert list(mt.unlike_file({"b": caller}, {"b": callee})) == ["b"]
    assert not mt.unlike_file({"b": caller.replace("step(u32 object);", "step(BattleObject *object);")}, {"b": callee})


def test_a_union_may_not_rename_a_result() -> None:
    proto = "StepResult step(u32 x);\n"
    view = "typedef union {\n    StepResult raw;\n    struct {\n        u32 value;\n    } named;\n} StepView;\n"
    layout = "typedef union {\n    u16 packed;\n    struct {\n        u8 id;\n        u8 amount;\n    };\n} Entry;\n"
    assert any("only renames" in x for x in mt.tricks(proto + view, proto))
    assert not any("only renames" in x for x in mt.tricks(proto + layout, proto))


def test_a_violation_that_head_has_is_not_new() -> None:
    both = {"violations": [{"function": "drawBox", "reg": "r4"}, {"function": "spawn", "reg": "r5"}], "stale": []}
    assert mt.new_violations(both, [("drawBox", "r4")]) == [{"function": "spawn", "reg": "r5"}]
    assert not mt.new_violations(both, [("drawBox", "r4"), ("spawn", "r5")])


def test_a_copied_rom_table_needs_a_bounded_index() -> None:
    table = "static const u8 delay_by_tier[] = { 60, 50, 40, 30 };\n"
    passed_on = table + "u32 delay(u32 object) {\n    return read_ai_tier_byte(delay_by_tier, object);\n}\n"
    assert any("copy of a ROM table" in x for x in mt.tricks(passed_on, ""))
    assert any("copy of a ROM table" in x for x in mt.tricks(table + "u32 delay(u32 tier) {\n    return delay_by_tier[tier];\n}\n", ""))
    assert not mt.loose_tables(table + "u32 delay(u32 tier) {\n    return delay_by_tier[tier & 3];\n}\n")
    assert not mt.loose_tables(table + "u32 sum(void) {\n    u32 all = 0;\n    for (u32 i = 0; i < TIERS; i++)\n        all += delay_by_tier[i];\n    return all;\n}\n")
    assert not any("copy of a ROM table" in x for x in mt.tricks(passed_on, passed_on))


def test_a_part_refused_at_a_landing_is_not_offered_again(tmp_path: Path, monkeypatch) -> None:
    monkeypatch.setattr(mt, "STORE", tmp_path)
    assert mt.refused_parts() == set()
    (tmp_path / "refused.tsv").write_text("spawn_hit\ttools/retest.py: differs in the finished program\ndraw_box\ta route fails\n")
    assert mt.refused_parts() == {"spawn_hit", "draw_box"}


def test_claude_stops_at_its_weekly_line(monkeypatch) -> None:
    text = "claude: usage: session 41% (Dec 27, 6pm (America/New_York)), week 78% (Dec 29, 2am (America/New_York))\n"
    monkeypatch.setattr(mt.subprocess, "run", lambda *a, **k: mt.subprocess.CompletedProcess(a, 0, stdout=text))
    monkeypatch.setattr(mt.backends, "period_budget", lambda reset, days: 77.0)
    assert mt.session("sonnet") == 100.0
    monkeypatch.setattr(mt.backends, "period_budget", lambda reset, days: 79.0)
    assert mt.session("sonnet") == 41.0


def test_claude_stops_at_a_weekly_line_that_ends_next_year(monkeypatch) -> None:
    text = "claude: usage: session 39% (Dec 29, 7am (America/New_York)), week {}\n"
    monkeypatch.setattr(mt.backends, "period_budget", lambda reset, days: 4.0)
    for week, expected in (("5% (Jan 5, 2027, 2am (America/New_York))", 100.0), ("3% (Jan 5, 2027, 2am (America/New_York))", 39.0), ("0% ()", 39.0)):
        monkeypatch.setattr(mt.subprocess, "run", lambda *a, w=week, **k: mt.subprocess.CompletedProcess(a, 0, stdout=text.format(w)))
        assert mt.session("sonnet") == expected
    monkeypatch.setattr(mt.subprocess, "run", lambda *a, **k: mt.subprocess.CompletedProcess(a, 0, stdout=text.format("5% (next Tuesday)")))
    with pytest.raises(SystemExit):
        mt.session("sonnet")


def test_a_codex_week_that_has_not_begun_may_begin(monkeypatch) -> None:
    text = "codex: 5-hour {}%, weekly {}% (resets 2027-01-03 20:07; plan plus)\n"
    monkeypatch.setattr(mt.backends, "period_budget", lambda reset, days: 0.0)
    for week, expected in ((0, 3.0), (1, 100.0)):
        out = text.format(3, week)
        monkeypatch.setattr(mt.subprocess, "run", lambda *a, **k: mt.subprocess.CompletedProcess(a, 0, stdout=out))
        assert mt.session("codex:gpt-6.3-astra:low") == expected


def test_a_choice_between_the_same_two_values_is_a_trick() -> None:
    old = "static void step(AIData *ai) {\n    run(ai);\n}\n"
    assert any("both sides" in t for t in mt.tricks("static void step(void) {\n    run(ready ? NULL : NULL);\n}\n", old))
    assert not any("both sides" in t for t in mt.tricks("static void step(AIData *ai) {\n    run(ready ? ai : NULL);\n}\n", old))


def test_names_of_registers_are_refused() -> None:
    new = "u32 step(u32 carried_value, u32 timer) {\n    return carried_value + timer;\n}\nNext Step(void) {\n    u32 saved_r4 = R4;\n}\n"
    assert mt.register_names(new, "") == ["carried_value"]
    assert mt.register_names(new, "u32 step(u32 carried_value);") == []
    field = "void step(AIAttackVars *vars) {\n    vars->ScratchWords[0] = vars->scratch_value;\n}\n"
    assert mt.register_names(field, "") == ["scratch_value"]          # a field of the shared structs is a real name
    adapter = "/* step(r0 = x); r7 is kept */\nNext step(void) {\n    u32 saved_r7 = R7;\n    run(R0);\n    R7 = saved_r7;\n    RETURN_TO_CALLER();\n}\n"
    assert mt.register_names(adapter, "") == [] and mt.register_names(adapter + new, "") == ["carried_value"]


CALLEE = """/* ── callee ── */
typedef struct {
    u32 released;
    u32 checkedIndex;
} ReleaseOutcome;

static ReleaseOutcome release_panel(u32 x) {
    return (ReleaseOutcome){x, x + 1};
}

u32 remove_reserve(u32 x) {
    return release_panel(x).released;
}

Next callee(void) {
    ReleaseOutcome outcome = release_panel(R0);
    R0 = outcome.released;
    R3 = outcome.checkedIndex;
    RETURN_TO_CALLER();
}
"""
CALLER = """/* ── caller ── */
void leave_panel(u32 x) {
    remove_reserve(x);%s
}

Next caller(void) {
    leave_panel(R0);
    RETURN_TO_CALLER();
}
"""


@pytest.fixture
def two_parts(monkeypatch):
    """A tree of CALLEE and CALLER, and contracts in which both have r3 as an output. Returns a function that sets the end of CALLER's body."""
    import adapters
    import carry_up
    import contract_outputs
    import farm
    tree = object.__new__(carry_up.Tree)
    tree.text, tree.home, tree.defined, tree.owner, tree.adapters, tree.changed, tree.called_now, tree.callees = {}, {}, {}, {}, {}, set(), {}, {}

    def put(name: str, text: str) -> None:
        tree.index(name, text)
        entry = tree.defined[name][name]
        tree.adapters[name] = adapters.read(name, text[entry.open:entry.end])

    put("callee", CALLEE)
    monkeypatch.setattr(mt, "carry_tree", lambda: tree)
    monkeypatch.setattr(contract_outputs, "may_change", lambda name: {"r0", "r2", "r3"} if name == "callee" else set())
    monkeypatch.setattr(farm, "find_lifted", lambda name: ("lifted", None))
    monkeypatch.setattr(farm, "contract_of", lambda lifted: {"outputs": ["r3", "r5"], "preserved": ["r5"]})
    return lambda end: put("caller", CALLER % end)


def test_the_prompt_lists_the_callers_and_their_registers(two_parts) -> None:
    two_parts("")
    assert mt.caller_needs("callee") == {"caller": ["r3"]}


def test_a_caller_that_writes_the_register_itself_needs_nothing(two_parts, monkeypatch) -> None:
    two_parts("")
    mt.carry_tree().adapters["caller"].out["R3"] = "result.index"
    assert mt.caller_needs("callee") == {}
    mt.carry_tree().adapters["caller"].out["R3"] = "left_r3"            # a pointer: some path may leave the call's value
    assert mt.caller_needs("callee") == {"caller": ["r3"]}


def test_a_register_the_stored_rewrite_does_not_write_is_reported(two_parts, monkeypatch, tmp_path: Path) -> None:
    import unwrap
    two_parts("")
    monkeypatch.setattr(unwrap, "header_names", lambda: {"u32"})
    monkeypatch.setattr(mt, "STORE", tmp_path)
    monkeypatch.setattr(mt.farm, "finished", lambda name, code: code)
    monkeypatch.setattr(type(mt.carry_tree()), "with_part", lambda self, name, code: self)
    (tmp_path / "callee").mkdir()
    (tmp_path / "callee/code.c").write_text(CALLEE)
    assert mt.uncarried("callee", ["r3"]) == []
    assert mt.uncarried("callee", ["r2"]) == ["remove_reserve r2: the adapter does not write it"]


def test_a_name_without_an_old_part_stops_a_take_out_before_anything_changes(monkeypatch, tmp_path: Path) -> None:
    import carry_up
    monkeypatch.setattr(mt, "STORE", tmp_path)
    monkeypatch.setattr(carry_up, "undo", lambda gone: pytest.fail("it changed the callers"))
    with pytest.raises(SystemExit, match="never installed"):
        mt.take_out({"callee": "a test"})


# ── the guards around a run ─────────────────────────────────────────────────────────────────────────────────

def rows(*groups: tuple[int, int, int]) -> list[run_guard.Row]:
    """(parts, passes among them, tokens each): one row per part, the passes first."""
    return [run_guard.Row(f"f{i}", i < good, cost, "" if i < good else "not idiomatic") for n, good, cost in groups for i in range(n)]


def test_run_stops_when_the_first_parts_do_not_pay():
    assert run_guard.stop_reason(rows((19, 0, 9000))) == ""                 # too early to say
    assert "none of 20 passed" in run_guard.stop_reason(rows((20, 0, 9000)))
    assert "limit 80k" in run_guard.stop_reason(rows((20, 2, 9000)))        # 90k tokens per pass
    assert run_guard.stop_reason(rows((20, 3, 9000))) == ""
    assert run_guard.stop_reason(rows((20, 2, 9000)), run_guard.Limits(tokens=100_000)) == ""


def test_later_a_run_stops_after_two_bad_checks_in_a_row():
    good, bad = (20, 15, 10_000), (20, 0, 10_000)
    assert run_guard.stop_reason(rows(good, bad)) == ""                     # 15 of the last 40
    assert run_guard.stop_reason(rows(good, bad, bad)) == ""                # one bad check
    assert "2 bad checks" in run_guard.stop_reason(rows(good, bad, bad, bad))
    assert run_guard.stop_reason(rows(good, bad, bad, good)) == ""
    assert "none of 40" in run_guard.stop_reason(rows(good, bad, bad), run_guard.Limits(strikes=1))


def test_parts_without_a_model_call_do_not_count():
    assert run_guard.stop_reason(rows((60, 0, 0))) == ""                    # --model check
    assert run_guard.stop_reason(rows((60, 0, 0), (20, 0, 5000)))


def test_report_of_a_log_new_and_old():
    log = ("10:00 window 1%: passed 0 of 0, 0.0k tokens per pass\nab (exec-soft): round 1, 1000 tokens\n"
           "cd (syn-hard): FAIL not idiomatic, 3000 tokens\nef (syn-hard): PASS round 2 [callers], 2000 tokens\n"
           "gh (syn-hard): FAIL breaks a caller [callers], 6000 tokens; passes alone, breaks x on r2\nstopped: the week is over\n")
    got = run_guard.rows_of_log(log)
    assert [(r.name, r.passed, r.tokens, r.failure, r.callers) for r in got] == [
        ("ab", True, 1000, "", None), ("cd", False, 3000, "not idiomatic", None), ("ef", True, 2000, "", True), ("gh", False, 6000, "breaks a caller", True)]
    text = "\n".join(run_guard.report(got, run_guard.stopped_in(log)))
    assert "PASSED: 2 of 4 passed (50%), 6.0k tokens per pass" in text
    assert "with direct typed callers: 1 of 2 passed" in text and "1 not idiomatic" in text and "STOPPED: the week is over" in text


def result(ok: bool, joint: dict | None = None) -> dict:
    return {"name": "f", "passed": ok, "tokens": 5000, "attempts": [{"passed": ok, "failure": None if ok else mt.BREAKS}]} | ({"joint": joint, "has_callers": True} if joint else {})


BROKEN = {"caller": "x", "text": "x on r2", "calls": 3, "report": "r2: lifted 1 hand 0", "carried": False, "why": "the adapter does not write it"}


def test_the_line_of_a_part_says_pass_or_fail_and_reads_back():
    for r, want in ((result(True), True), (result(False, {"callers": {"x": "1"}, "breaks": [BROKEN]}), False)):
        line = run_guard.line_of(r, "exec-soft")
        assert (" PASS " in line, " FAIL " in line) == (want, not want)
        assert run_guard.rows_of_log(line) == [run_guard.row_of(r)]
    assert "passes alone, breaks x on r2" in line


# ── the joint test ──────────────────────────────────────────────────────────────────────────────────────────

def test_failures_of_a_loaded_library():
    assert joint_test.failures("f  ok    (8 snapshots, 8 runs, 0 failures, 0 out-of-domain)", 0) == 0
    assert joint_test.failures("f  FAIL  (8 snapshots, 8 runs, 3 failures, 0 out-of-domain)", 1) == 3
    assert joint_test.failures("", -11) == joint_test.failures("(8 runs, 0 failures)", -11) == joint_test.retest.CRASH


def test_only_what_the_candidate_makes_worse_is_a_break():
    said = "  x snap 0: register differs\n    r3: lifted 0x30 hand 0x1\n    r2: lifted 0x1 hand 0x2"
    new = {"x": {"captured": (4, said), "filled": (0, "")}, "y": {"captured": (2, said)}}
    (b,) = joint_test.compare(new, {"y": {"captured": (2, said)}})
    assert (b.caller, b.registers, b.calls, b.text()) == ("x", ("r2", "r3"), 4, "x on r2, r3")


def test_the_repair_round_gets_the_break_and_not_what_settle_carries():
    assert "x on r2: the adapter does not write it" in mt.broken_callers({"breaks": [BROKEN]})
    assert mt.broken_callers({"breaks": [BROKEN | {"carried": True}]}) == ""


def test_install_takes_only_results_tested_with_their_callers(tmp_path, monkeypatch):
    (tmp_path / "f").mkdir()
    (tmp_path / "f/code.c").write_text("u32 f(void) {\n    return 0;\n}\n")
    monkeypatch.setattr(mt, "STORE", tmp_path)
    monkeypatch.setattr(mt, "carry_tree", lambda: None)
    monkeypatch.setattr(joint_test, "reached", lambda tree, name: ["x"])
    monkeypatch.setattr(mt, "caller_texts", lambda names: {n: "now" for n in names})
    good = {"code": mt.digest((tmp_path / "f/code.c").read_text()), "callers": {"x": "now"}, "breaks": [], "untested": ""}
    assert mt.not_joint(result(True, good)) == ""
    assert "not tested" in mt.not_joint(result(True))
    assert "not tested" in mt.not_joint(result(True, good | {"callers": {"x": "before"}}))
    assert "not tested" in mt.not_joint(result(True, good | {"code": "other"}))
    assert "cannot be tested" in mt.not_joint(result(True, good | {"untested": "x: error"}))
    assert mt.not_joint(result(True, good | {"breaks": [BROKEN]})).startswith("breaks x on r2")
    assert mt.not_joint(result(True, good | {"breaks": [BROKEN | {"carried": True}]})) == ""


# ── before a run ────────────────────────────────────────────────────────────────────────────────────────────

def test_old_program(tmp_path, monkeypatch):
    source, program = tmp_path / "cport/src/game/a.c", tmp_path / "difftest"
    source.parent.mkdir(parents=True)
    source.write_text("")
    monkeypatch.setattr(mt, "ROOT", tmp_path)
    monkeypatch.setattr(mt.farm, "DIFFTEST", str(program))
    assert "not built" in mt.old_program()
    program.write_text("")
    mt.os.utime(source, (1000, 1000))
    mt.os.utime(program, (2000, 2000))
    assert mt.old_program() == ""
    mt.os.utime(source, (3000, 3000))
    assert "cport/src/game/a.c" in mt.old_program()


def test_a_run_is_refused_with_the_command_that_repairs_it(monkeypatch):
    callee = SimpleNamespace(static=False, types=(), new_name="", typed="get_it")
    monkeypatch.setattr(mt, "old_program", lambda: "")
    monkeypatch.setattr(mt, "interfaces", lambda: {"GetIt": callee})
    monkeypatch.setattr(mt, "direct_callees", lambda n: ["GetIt"])
    monkeypatch.setattr(mt, "program_symbols", lambda: {"get_it"})
    assert mt.refusal(["f"]) == ""
    callee.static = True
    assert "1 of 1 parts" in mt.refusal(["f"]) and "model_tasks.py exports" in mt.refusal(["f"])
    callee.static = False
    monkeypatch.setattr(mt, "program_symbols", set)
    assert "GetIt" in mt.refusal(["f"])
    monkeypatch.setattr(mt, "old_program", lambda: "a.c is newer")
    assert "model_tasks.py program" in mt.refusal(["f"])


# ── what a model cannot finish ──────────────────────────────────────────────────────────────────────────────

CAST = "guest address cast G(T, x) (a struct pointer is a real C pointer)"


@pytest.fixture
def headers(monkeypatch):
    monkeypatch.setattr(mt, "pointer_members", lambda: {"AIDataPtr"})
    monkeypatch.setattr(mt, "object_types", lambda: {"unk_20251A0": "u32", "byte_2019A00": "Rec_byte_2019A00"})
    monkeypatch.setattr(mt, "interfaces", lambda: {"Find": SimpleNamespace(prototype="u32 find_it(u32 a)", typed="find_it", new_name="")})
    monkeypatch.setattr(mt, "shared_result_types", dict)


def causes(line: str, params: str = "BattleObject *object") -> list[str]:
    code = f"static void run_it({params}) {{\n    {line}\n}}\n\nNext f(void) {{\n    run_it(G(BattleObject, R5));\n    RETURN_TO_CALLER();\n}}\n"
    return mt.report_causes("f", code, f"- run_it: {CAST}: `{line}` (line 2)", {"run_it"})


def test_causes_outside_the_part(headers):
    assert causes("use(G(Work, object->ExtraWord60));") == ["field BattleObject.ExtraWord60"]
    assert causes("use(G(Work, unk_20251A0[i]));") == ["symbol unk_20251A0"]
    assert causes("use(G(Work, find_it(3)));") == ["callee find_it"]
    assert causes("use(G(Work, address));", "u32 address") == ["callers of f (run_it takes a number)"]


def test_causes_that_the_tree_repaired_or_the_part_can_repair(headers):
    assert causes("use(G(Work, object->AIDataPtr));") == []                 # a pointer in the header now
    assert causes("use(G(Work, byte_2019A00[i]));") == []
    assert causes("use(G(Work, object->ExtraWord60 + own_sum(2)), G(Work, own_sum(2)));") == []      # one of two casts is its own


def test_a_callee_that_returns_an_address_as_a_number(monkeypatch):
    types = {"get_record": ("u32", {}), "get_typed": ("Work *", {}), "scan": ("ScanResult", {"result": "u32", "slot": "Work *"})}
    monkeypatch.setattr(mt, "result_types", lambda: types)

    def held(body):
        return mt.returned_addresses("f", f"static void f_it(u32 a) {{\n    {body}\n}}\n")
    assert held("Work *w = G(Work, call_get_record());") == ["get_record"]
    assert held("u32 w = call_get_record_f();\n    ST16(w + 8, LD8(a));") == ["get_record"]           # loaded through, never cast
    assert held("call_scan_result found = call_scan(a);\n    use(G(Work, found.result));") == ["scan"]
    assert held("call_scan_result found = call_scan(a);\n    use(G(Work, found.slot));") == []          # a pointer already
    assert held("u32 w = (u32)call_get_typed();\n    LD8(w);") == []                                   # the part's own cast
    assert held("call_get_record_result w = call_get_record();\n    LD8(w.r5);") == []                     # a register, not the result
    wrapper = "static Work *call_get_record(void) {\n    GUEST_CALL(get_record);\n    return G(Work, R0);\n}\n"
    assert mt.returned_addresses("f", wrapper) == ["get_record"]
    assert held("Work *w = G(Work, call_get_record(a).r5);") == []                                       # the same, read in place
    same = ("static inline u32 call_get_record_f(u32 id, Head *r5) {\n    get_record(id, (Head *)(r5));\n"
            "    return (u32)(uintptr_t)((Head *)(r5));\n}\n")
    use = "static void f_it(u32 a) {\n    u32 w = call_get_record_f(1, a);\n    use(G(Work, w));\n}\n"
    assert mt.returned_addresses("f", same + use) == []                                                 # the caller's own pointer
    assert mt.returned_addresses("f", same.replace("return (u32)(uintptr_t)((Head *)(r5));", "return get_record(id, r5);") + use) == ["get_record"]
    assert held("u32 n = call_get_record();\n    ST8(a, n);") == []                                    # stored, not an address


def test_a_register_name_from_a_type_outside(headers):
    code = "static u32 f_it(u32 a) {\n    SpawnResult made = spawn(a);\n    return made.r5;\n}\n"
    report = "- f_it: register-named value: `return made.r5;` (line 3)"
    assert mt.report_causes("f", code, report, set()) == ["type SpawnResult"]
    assert mt.report_causes("f", "typedef struct {\n    u32 r5;\n} SpawnResult;\n\n" + code, report, set()) == []
    assert mt.report_causes("f", code, report + "\n- f_it: magic number (name it): `7` (line 3)", set()) == []


def test_every_open_part_has_a_reason_or_is_offered(monkeypatch, capsys):
    """`held` adds up: open parts = offered + held, none without a reason."""
    parts = {"offered": "", "dead": "dead code", "stuck": ""}
    monkeypatch.setattr(mt, "warm", lambda: None)
    monkeypatch.setattr(mt, "prepare", lambda names: None)
    monkeypatch.setattr(mt, "in_batch", set)
    monkeypatch.setattr(mt.ns, "typed_parts", lambda: dict.fromkeys(parts, []))
    monkeypatch.setattr(mt.ns, "idiomatic_without_casts", lambda n: False)
    monkeypatch.setattr(mt.ns, "untyped_callees", lambda n: [])
    monkeypatch.setattr(mt.ns, "guest_state", lambda n: [])
    monkeypatch.setattr(mt.ns, "part_failures", lambda n: ["goto"])
    monkeypatch.setattr(mt, "untestable", parts.get)
    monkeypatch.setattr(mt, "outside", lambda n: ("a field holds a number", ["field A.b"]) if n == "stuck" else ("", []))
    monkeypatch.setattr(mt, "record", lambda n: None)
    monkeypatch.setattr(mt, "refused_parts", set)
    monkeypatch.setattr(mt, "TASKS", {"own": (lambda: ["offered", "stuck"], None)})
    mt.cmd_held(SimpleNamespace(task="", top=10))
    out = capsys.readouterr().out
    assert "3 open typed parts = 1 offered + 2 held; 0 without a reason, 0 offered that are not open" in out
    assert "     1      1 field A.b" in out


def test_missing_maps_are_one_line(tmp_path, monkeypatch, capsys):
    import coverage
    (tmp_path / "routes.tsv").write_text("name\tx\n" + "".join(f"route{i}\tx\n" for i in range(50)))
    monkeypatch.setattr(coverage, "ROUTES_TSV", str(tmp_path / "routes.tsv"))
    assert coverage.load_maps(str(tmp_path)) == {}
    assert len(capsys.readouterr().err.splitlines()) == 1


def test_only_a_proven_place_counts_as_unreachable() -> None:
    places = mt.unreachable_places()
    assert "jump 0x8012efc" in places and "next 0x8012efc" not in places
    assert all(re.fullmatch(r"(?:(?:jump|next) )?0x[0-9a-f]+", x) for x in places)


def test_no_tool_defines_a_name_twice() -> None:
    """A second top-level function of the same name replaces the first without a word."""
    twice = []
    for path in sorted(Path(__file__).parent.rglob("*.py")):
        if any(part.startswith(".") for part in path.parts):
            continue
        names = Counter(n.name for n in ast.parse(path.read_text()).body if isinstance(n, (ast.FunctionDef, ast.ClassDef)))
        twice += [f"{path.name}: {name}" for name, count in names.items() if count > 1]
    assert not twice, twice


def test_a_callee_that_reads_a_register_is_callable_while_the_caller_keeps_it(monkeypatch) -> None:
    monkeypatch.setattr(mt, "callable_callee", lambda c: c == "plain")
    monkeypatch.setattr(mt, "own_registers", lambda c: frozenset({"R5"}) if c == "reads_r5" else None)
    monkeypatch.setattr(mt, "kept_at", lambda name, callee: frozenset({"R4", "R5"}) if name == "keeps" else frozenset())
    monkeypatch.setattr(mt, "interfaces", dict)
    monkeypatch.setattr(mt, "has_callers", lambda name: False)
    assert mt.callable_from("writes", "plain")
    assert mt.callable_from("keeps", "reads_r5")
    assert not mt.callable_from("writes", "reads_r5")
    assert not mt.callable_from("keeps", "unknown")
    monkeypatch.setattr(mt, "has_callers", lambda name: True)       # its typed callers rely on it reading nothing
    assert not mt.callable_from("keeps", "reads_r5")


def test_registers_kept_at_a_call_follow_the_original() -> None:
    assert "R5" in mt.kept_at("battle_dispatchStepFadeSet64_803A0A4", "battle_stepFrame")
    assert "R0" not in mt.kept_at("battle_dispatchStepFadeSet64_803A0A4", "battle_stepFrame")
    assert "R5" not in mt.kept_at("battle_drawBattleBottomBar", "rfu_drawConnectedPlayerEntries")


def test_tables_with_gaps(monkeypatch, tmp_path: Path) -> None:
    """A table whose first entry is 0 is a jump table too; its empty entry is no handler (dword_804991C: menu states from 1 on)."""
    import dispatch_tables
    units = dispatch_tables.lifted_units()
    monkeypatch.setattr(dispatch_tables, "lifted_units", lambda: units)
    (tmp_path / "menu.c").write_text("handler = LD32(A_dword_804991C + 4 * state);")
    monkeypatch.setattr(mt.cc, "GAME", tmp_path)
    t = mt.tables_with_gaps(set())["dword_804991C"]
    assert t.words[0] == 0 and t.handlers[0] == mt.EMPTY and "submenu_tryExit" in mt.entries(t)
    assert None not in t.handlers and mt.EMPTY not in mt.entries(t)


def test_null_where_the_adapter_passes_a_register_is_refused() -> None:
    part = """static void attack(BattleObject *self, AIAttackVars *vars) {
    self->Timer = vars->StepTimer;
}

void run_attack(BattleObject *self%s) {
    attack(self, %s);
}

Next battle_attack(void) {
    attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}
"""
    made_up, right = part % ("", "NULL"), part % (", AIAttackVars *vars", "vars")
    assert [t for t in mt.tricks(made_up, right) if "run_attack passes NULL as argument 2 of attack" in t]
    assert not mt.null_for_a_register(right)
