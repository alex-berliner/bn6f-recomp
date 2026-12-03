"""When bn6f.elf stops matching the bn6f sources beside it: the DWARF in the ELF and the lines of the
.s files have to agree, or the lifter reads a comment where an instruction should be and the port's
bn6f_syms.h comes out short (the queue's 'A_byte_203CA74 undeclared')."""
import os
from pathlib import Path

from wf.tools import build

SOURCE = 1_600_000_000.0   # when a .s file was last written
BUILT = 1_700_000_000.0    # when bn6f.elf and bn6f.gba were last linked


def needs_rebuild(tree: Path) -> bool:
    return build._bn6f_needs_rebuild(tree)  # pyright: ignore[reportPrivateUsage]


def touched(path: Path, when: float) -> Path:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\tthumb_func_start\n")
    os.utime(path, (when, when))
    return path


def bn6f(tmp_path: Path, *sources: str, rom: float = BUILT) -> Path:
    """A bn6f directory whose sources are older than its ELF and ROM (SOURCES empty: nothing to assemble)."""
    for source in sources:
        touched(tmp_path / source, SOURCE)
    for name in ("bn6f.elf", "bn6f.gba"):
        path = tmp_path / name
        path.write_bytes(b"")
        os.utime(path, (rom, rom))
    return tmp_path


def test_nothing_to_do_when_the_elf_is_newer_than_the_sources(tmp_path: Path) -> None:
    tree = bn6f(tmp_path, "rom.s", "asm/asm00_1.s", "include/macros.inc")
    assert needs_rebuild(tree) is False


def test_no_elf_at_all(tmp_path: Path) -> None:
    (tmp_path / "asm").mkdir()
    (tmp_path / "asm/asm00_1.s").write_text("\tthumb_func_start\n")
    assert needs_rebuild(tmp_path) is True


def test_a_source_newer_than_the_elf_is_what_symdoc_leaves(tmp_path: Path) -> None:
    """tools/symdoc.py --commit --no-build writes `// symdb:` lines into the .s files and commits them
    without rebuilding, so every line number after them moves while the DWARF stays where it was."""
    tree = bn6f(tmp_path, "rom.s", "asm/asm00_1.s")
    assert needs_rebuild(tree) is False
    touched(tree / "asm/asm00_1.s", BUILT + 1)
    assert needs_rebuild(tree) is True


def test_an_include_newer_than_the_elf_counts_too(tmp_path: Path) -> None:
    tree = bn6f(tmp_path, "rom.s")
    touched(tree / "include/macros.inc", BUILT + 1)
    assert needs_rebuild(tree) is True


def test_a_stale_rom_counts_even_with_a_fresh_elf(tmp_path: Path) -> None:
    """The port ROM build links bn6f.gba, so a ROM older than the sources is a rebuild waiting to happen."""
    assert needs_rebuild(bn6f(tmp_path, "rom.s", rom=SOURCE - 1)) is True


def test_nothing_under_git_tools_build_or_temp_is_a_source(tmp_path: Path) -> None:
    tree = bn6f(tmp_path, "rom.s")
    for skipped in (".git/objects.s", "tools/gbagfx/gbagfx.s", "build/rom.s", "temp/rom.s"):
        touched(tree / skipped, BUILT + 1)
    assert needs_rebuild(tree) is False