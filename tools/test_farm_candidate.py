"""farm.py's candidate library runs its own functions: the test program exports the installed ones (-rdynamic), and a
typed function of the candidate that is not static has the same name as the installed one. The settings of cpu.h's memory
macros (g_flat_*) are the program's: how a store through a null pointer is answered is set there, for both runs."""
import subprocess
import sys
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent / "convert")]
import farm  # noqa: E402

HOST = """#include <dlfcn.h>
int typed_body(void) { return 1; }
int main(int n, char **a) {
    void *lib = dlopen(a[1], RTLD_NOW | RTLD_LOCAL);
    int (*f)(void) = lib ? (int (*)(void))dlsym(lib, "cand_adapter") : 0;
    return f ? f() : 9;
}
"""


def test_candidate_calls_its_own_body(tmp_path):
    (tmp_path / "host.c").write_text(HOST)
    (tmp_path / "cand.c").write_text("int typed_body(void) { return 2; }\nint cand_adapter(void) { return typed_body(); }\n")
    subprocess.run(["gcc", "-m32", "-rdynamic", "-o", tmp_path / "host", tmp_path / "host.c", "-ldl"], check=True)
    subprocess.run(["gcc", *farm.CFLAGS, "-o", tmp_path / "cand.so", tmp_path / "cand.c"], check=True)
    assert subprocess.run([tmp_path / "host", tmp_path / "cand.so"]).returncode == 2


SHARED = """#include <dlfcn.h>
__attribute__((weak)) volatile unsigned g_flat_low_stores;
int main(int n, char **a) {
    void *lib = dlopen(a[1], RTLD_NOW | RTLD_LOCAL);
    int (*f)(void) = lib ? (int (*)(void))dlsym(lib, "cand_adapter") : 0;
    g_flat_low_stores = 3;
    return f ? f() : 9;
}
"""


def test_candidate_shares_the_memory_settings(tmp_path):
    (tmp_path / "host.c").write_text(SHARED)
    (tmp_path / "cand.c").write_text("__attribute__((weak)) volatile unsigned g_flat_low_stores;\n"
                                     "int cand_adapter(void) { return (int)g_flat_low_stores; }\n")
    subprocess.run(["gcc", "-m32", "-rdynamic", "-o", tmp_path / "host", tmp_path / "host.c", "-ldl"], check=True)
    subprocess.run(["gcc", *farm.CFLAGS, "-o", tmp_path / "cand.so", tmp_path / "cand.c"], check=True)
    assert subprocess.run([tmp_path / "host", tmp_path / "cand.so"]).returncode == 3
