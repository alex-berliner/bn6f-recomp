import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "abi"))
import prototypes as pt


def test_kinds():
    files = {"a.c": "u32 f(Foo *obj, u32 a) {\n}\nIWRAM_CODE void g(void *p) {\n}\n",
             "b.c": "u32 f(Foo *o);\nvoid f(const Foo *o, u32);\nu32 f(u32 o, u32 a);\nvoid g(void *p);\nu32 f(Foo *o,\n      u32 b);\n"}
    assert [(k, m.split(" ")[0]) for k, m in pt.differ(files)] == [("count", "b.c:1:"), ("result", "b.c:2:"), ("type", "b.c:3:")]
