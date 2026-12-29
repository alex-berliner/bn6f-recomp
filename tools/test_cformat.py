"""tools/cformat.py: the one layout of cport/src/game, the reading layout of the tools, and gate.py's format check."""
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cformat  # noqa: E402
import gate  # noqa: E402

UGLY = """/* ── fa ── */
typedef struct { u32 r0; u32 r1; } fa_result;
static inline u32 call_thing_with_a_long_name_8012345(u32 first_argument, u32 second_argument, u32 third_argument, u32 fourth) {
    if (first_argument) return second_argument;
    return third_argument + fourth; }
/* ── fb ── */
#define TWO(a) \\
    ((a) + \\
     (a))
Next fb(void) { R0 = TWO(R0); RETURN_TO_CALLER(); }
"""


def test_pretty_wraps_puts_braces_and_is_stable():
    new = cformat.pretty(UGLY)
    assert "    if (first_argument) {\n        return second_argument;\n    }\n" in new
    assert max(map(len, new.splitlines())) <= 120
    assert "}\n\n/* ── fb ── */\n" in new
    assert cformat.pretty(new) == new


def test_reading_layout_has_heads_on_one_line_and_formats_back():
    new = cformat.pretty(UGLY)
    flat = cformat.flat(new)
    assert ("\nstatic inline u32 call_thing_with_a_long_name_8012345(u32 first_argument, u32 second_argument, u32 third_argument, "
            "u32 fourth) {\n") in flat
    assert cformat.pretty(flat) == new
    assert cformat.reading(UGLY) == flat.rstrip("\n")


@pytest.mark.parametrize("wrapped, joined", [
    ("static ALongResultType\nf(u32 a,\n  u32 b) {\n    g();\n}\n", "static ALongResultType f(u32 a, u32 b) {\n    g();\n}\n"),
    ("    x =\n        f(\n            a, b)\n            ->c;\n", "    x = f(a, b)->c;\n"),
    ("    return a ? b\n             : c;\n", "    return a ? b : c;\n"),
    ("    return (Pair){\n        R0,\n        R1};\n", "    return (Pair){R0, R1};\n"),
    ("enum {\n    A = 1,\n    B = 2\n};\n", "enum {\n    A = 1,\n    B = 2\n};\n"),
    ("    f(a, /* one */\n      b);\n", "    f(a, /* one */\n      b);\n"),
    ("#define TWO(a) \\\n    ((a) + \\\n     (a))\n", "#define TWO(a) ((a) + (a))\n"),
    ("    case 1:\n        f();\n", "    case 1:\n        f();\n"),
])
def test_flat(wrapped, joined):
    assert cformat.flat(wrapped) == joined


def test_flat_can_keep_the_line_numbers():
    text = "void f(u32 a,\n       u32 b) {\n    g(a,\n      b);\n    h();\n}\n"
    kept = cformat.flat(text, keep_lines=True)
    assert kept.count("\n") == text.count("\n")
    assert kept.splitlines()[0] == "void f(u32 a, u32 b) {" and kept.splitlines()[4] == "    h();"


def test_write_formats_and_leaves_an_unchanged_file_alone(tmp_path):
    f = tmp_path / "a.c"
    cformat.write(f, UGLY)
    was = f.stat().st_mtime_ns
    assert f.read_text() == cformat.pretty(UGLY)
    cformat.write(f, cformat.read(f))
    assert f.stat().st_mtime_ns == was


def test_check_and_apply(tmp_path, capsys):
    f = tmp_path / "a.c"
    f.write_text(UGLY)
    assert cformat.main(["check", str(f)]) == 1 and str(f) in capsys.readouterr().out
    assert cformat.main(["apply", str(f)]) == 0
    assert cformat.main(["check", str(f)]) == 0


def test_another_version_is_refused(monkeypatch):
    monkeypatch.setattr(cformat, "VERSION", "1.2.3")
    cformat.program.cache_clear()
    try:
        with pytest.raises(cformat.FormatError, match="clang-format==21"):
            cformat.program()
    finally:
        cformat.program.cache_clear()


def test_the_gate_checks_the_staged_text_of_the_changed_files(monkeypatch):
    index = {"cport/src/game/a.c": UGLY, "cport/src/game/b.c": cformat.pretty(UGLY), "cport/src/game/gone.c": ""}
    monkeypatch.setattr(gate, "git", lambda *a, **k: "\0".join(index) if a[0] == "ls-files" else index[a[1][1:]])
    assert not gate.check_format(True, ["cport/src/game/b.c", "cport/src/game/gone.c", "tools/x.py"]).failures
    bad = gate.check_format(True, ["cport/src/game/a.c", "cport/src/game/b.c"]).failures
    assert len(bad) == 1 and "a.c" in bad[0] and "b.c" not in bad[0]
    assert gate.check_format(True, [gate.FORMAT_STYLE]).failures        # a new style: every file
