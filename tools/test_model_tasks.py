"""tools/model_tasks.py: the refusals it adds to the idiomatic check, and the texts it compares."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import pytest
import model_tasks as mt  # noqa: E402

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
    note = mt.needs_note("callee")
    assert "- caller (calls remove_reserve): r3" in note and "must return what r3 holds at the end" in note


def test_a_caller_that_writes_the_register_itself_needs_nothing(two_parts, monkeypatch) -> None:
    two_parts("")
    mt.carry_tree().adapters["caller"].out["R3"] = "result.index"
    assert mt.needs_note("callee") == ""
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
