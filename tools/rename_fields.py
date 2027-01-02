#!/usr/bin/env python3
"""Rename struct fields everywhere, keeping the ROM byte-identical.

  tools/rename_fields.py apply LIST.tsv [--no-build] [--dry]     LIST: struct, old field, new field (tab separated)
  tools/rename_fields.py check LIST.tsv                          what stands in the way of each rename (no write)

For each field:
  - bn6f: its line in the struct's macro (include/structs), and every PREFIX_Old symbol of the sources, where PREFIX is a
    name the struct is laid out under (oStruct, the RAM instances, an object's _SpriteData). bn6f is built again and the
    ROM must be identical, else everything is put back;
  - the port: oStruct_Old names by their text; `->Old` and `.Old` where the compiler says so: the header is generated
    again with the new names, every file is compiled for the GBA and the -m32 host, and each "'Struct' has no member named
    'Old'" is one use, at the line and column the compiler gives. So a name several structs share is told apart by type;
  - symbols/db: the entry moves to oStruct_New.yaml with the old name in previous_names; mentions in other entries follow.
The commit of bn6f, the stamps (tools/symdb.py stamp --changed --tool-edit) and the lifted C (tools/build_lifted.sh)
are left to the caller. A struct entry of a field whose bare name was the entry's name is moved too.
"""
from __future__ import annotations

import argparse
import datetime
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/abi")]
import cformat                # noqa: E402
import header_sync as hs     # noqa: E402
import name_data as nd       # noqa: E402

BN6F = ROOT / "bn6f"
DB = ROOT / "symbols/db"
IDENT = re.compile(r"^[A-Za-z][A-Za-z0-9]*(?:_[A-Za-z0-9]+)*$")
GONE = re.compile(r"^(?P<file>[^:\n]+):(?P<line>\d+):(?P<col>\d+): error: .(?:const )?(?:struct )?(?P<type>\w+). (?:\{aka .[^}]*.\} )?has no member named .(?P<old>\w+).", re.M)
LEVELS = ["hypothesis", "probable", "confirmed"]
SHARED = {"T4BattleObject": "BattleObject"}      # types laid out by one macro


def read_list(p: Path) -> list[tuple[str, str, str]]:
    return [tuple(x.split("\t")[:3]) for x in p.read_text().splitlines() if x.strip() and not x.startswith("#")]      # type: ignore[misc]


def prefixes(struct: str) -> set[str]:
    """Every name bn6f lays the struct out under."""
    import field_flow as ff
    out = {f"o{struct}"} | {n for _, _, s, n in ff.instances() if s == struct}
    if struct == "BattleObject":
        out |= {"oT1BattleObject", "oT3BattleObject", "oT4BattleObject"}
    if struct == "ObjectSprite":
        for h, _ in ff.inside()["ObjectSprite"]:
            out |= {f"{p}_SpriteData" for p in prefixes(h)}
    return out


def macro_of(struct: str) -> tuple[Path, int, int]:
    """The file and the span of the macro body that declares the struct's fields."""
    for p in sorted((BN6F / "include/structs").glob("*.inc")):
        t = p.read_text(errors="replace")
        m = re.search(r"def_struct_offsets\s+(\w+),\s*o" + struct + r"\b", t) or re.search(r"^\s*(\w+_struct)\s+o" + struct + r"\s*,\s*offset_struct_entry", t, re.M)
        if m and (b := re.search(r"^\s*\.macro\s+" + m[1] + r"\b.*?^\s*\.endm", t, re.M | re.S)):
            return p, b.start(), b.end()
    raise SystemExit(f"no macro for {struct}")


def problems(rows: list[tuple[str, str, str]]) -> dict[tuple[str, str, str], str]:
    by: dict[str, set[str]] = {}
    for f in nd.parse_structs(placeholders=True):
        by.setdefault(f["struct"], set()).add(f["field"])
    header = hs.HEADER.read_text()
    words = set(re.findall(r"^#\s*define\s+(\w+)", header + "".join((ROOT / "cport/include" / h).read_text() for h in ("bn6f_equates.h", "game.h", "runtime.h", "cpu.h")
                                                                    if (ROOT / "cport/include" / h).exists()), re.M))
    out, taken = {}, set()
    for r in rows:
        s, old, new = r
        body = re.search(r"(?ms)^struct " + s + r" \{(.*?)^\}", header)
        members = set(re.findall(r"(\w+)(?:\[\w+\])?;", body[1])) if body else set()
        p, a, b = macro_of(s)
        here = len(re.findall(r"^\s*[A-Za-z]\w*\s+" + old + r"\b", p.read_text(errors="replace")[a:b], re.M))
        why = ("not a field name" if not IDENT.match(new) or len(new) > 40 else f"{s} has no {old}" if old not in by.get(s, set()) else
               f"{s} already has {new}" if new in by[s] | members or (s, new) in taken else f"{new} is a macro" if new in words else
               f"declared {here} times in the macro" if here != 1 else "")
        if why:
            out[r] = why
        else:
            taken.add((s, new))
    return out


def edit(paths, rx: re.Pattern, sub, undo: dict[Path, str]) -> int:
    n = 0
    for p in paths:
        t = p.read_text(errors="surrogateescape")
        u, k = rx.subn(sub, t)
        if k:
            undo.setdefault(p, t)
            p.write_text(u, errors="surrogateescape")
            n += k
    return n


def compile_all(game: Path) -> str:
    env = dict(os.environ, PATH=f"{Path.home()}/arm13/usr/bin:" + os.environ.get("PATH", ""), LC_ALL="C")
    files = sorted(game.rglob("*.c"))

    def one(job) -> str:
        base, f, host = job
        extra = [f"-I{ROOT}/cport/include"] + ([f"-I{ROOT}/cport/host"] if host else [])
        return subprocess.run(base + extra + ["-fmax-errors=0", "-fno-diagnostics-show-caret", str(f)], capture_output=True, text=True, timeout=600, env=env, cwd=ROOT / "cport").stderr
    with ThreadPoolExecutor(6) as ex:
        return "\n".join(ex.map(one, [(b, f, h) for f in files for b, h in ((hs.GBA, False), (hs.HOST, True))]))


def fix_members(new_name: dict[tuple[str, str], str], undo: dict[Path, str]) -> tuple[int, str]:
    """`->Old` to `->New` at the places the compiler names, until it names none. Returns (uses changed, errors that stay)."""
    total = 0
    for _ in range(12):
        log = compile_all(ROOT / "cport/src/game")
        spots = {(m["file"], int(m["line"]), int(m["col"]), SHARED.get(m["type"], m["type"]), m["old"]) for m in GONE.finditer(log)}
        todo = [s for s in spots if (s[3], s[4]) in new_name]
        if not todo:
            left = "\n".join(x for x in log.splitlines() if " error: " in x)
            return total, left
        by: dict[Path, list] = {}
        for f, line, col, s, old in todo:
            by.setdefault((ROOT / "cport" / f).resolve(), []).append((line, col, old, new_name[s, old]))
        for p, xs in by.items():
            t = p.read_text(errors="surrogateescape")
            undo.setdefault(p, t)
            lines = t.split("\n")
            for line, col, old, new in sorted(xs, reverse=True):
                x = lines[line - 1].encode("utf-8", "surrogateescape")
                hits = [m.start() for m in re.finditer(rb"\b" + old.encode() + rb"\b", x)]
                near = [h for h in hits if h >= col - 3] or hits
                if near:
                    h = near[0]
                    lines[line - 1] = (x[:h] + new.encode() + x[h + len(old):]).decode("utf-8", "surrogateescape")
                    total += 1
            p.write_text("\n".join(lines), errors="surrogateescape")
    return total, "still changing after 12 rounds"


def assembly() -> dict[str, str]:
    """What the GBA compiler makes of every C file of the port, with the flags of cport/Makefile and without link-time optimization
    (whose objects hold no machine code yet)."""
    env = dict(os.environ, PATH=f"{Path.home()}/arm13/usr/bin:" + os.environ.get("PATH", ""), LC_ALL="C")
    files = [p for d in ("game", "gba", "runtime") for p in sorted((ROOT / "cport/src" / d).rglob("*.c"))]
    flags = ["-mcpu=arm7tdmi", "-mthumb", "-mthumb-interwork", "-ffreestanding", "-fno-strict-aliasing", "-fomit-frame-pointer", "-DTARGET_GBA", "-Os", "-w", "-g0", "-fno-lto"]

    def one(f: Path) -> tuple[str, str]:
        r = subprocess.run(["arm-none-eabi-gcc", *flags, "-I", "include", "-S", "-o", "-", str(f.relative_to(ROOT / "cport"))], capture_output=True, text=True, timeout=600, env=env, cwd=ROOT / "cport")
        return f.name, r.stdout if r.returncode == 0 else "fails: " + r.stderr[-300:]
    with ThreadPoolExecutor(6) as ex:
        return dict(ex.map(one, files))


def move_entry(s: str, old: str, new: str) -> None:
    """symbols/db: the field's entry under its new name."""
    import yaml
    src = [p for p in (DB / f"o{s}_{old}.yaml", DB / f"{old}.yaml") if p.exists() and re.search(r"^kind: struct-field", p.read_text(), re.M)]
    read = {p: yaml.safe_load(p.read_text()) for p in src}
    src = [p for p in src if p.name.startswith(f"o{s}_") or read[p].get("struct", s) == s]      # a bare name may be another struct's entry
    if not src:
        return
    e = read[src[0]]
    for p in src[1:]:       # a field with two entries keeps one, with the evidence of both
        e["evidence"] = (e.get("evidence") or []) + [x for x in read[p].get("evidence") or [] if x not in (e.get("evidence") or [])]
        if LEVELS.index(read[p]["status"]) > LEVELS.index(e["status"]):
            e["status"] = read[p]["status"]
    name = f"o{s}_{new}"
    prev = [x for x in (e.get("previous_names") or []) if x != name]
    was = f"o{s}_{old}"
    e = {"name": name, **{k: v for k, v in e.items() if k not in ("name", "previous_names")}}
    e["previous_names"] = prev + ([was] if was not in prev else [])
    word = re.compile(r"(?<![A-Za-z0-9])" + old + r"(?![A-Za-z0-9_])")
    for ev in e.get("evidence") or []:        # the commands of the evidence name the field as it is called now
        for k in ("detail", "reproduce", "result"):
            if isinstance(ev.get(k), str):
                ev[k] = word.sub(new, ev[k])
    e.setdefault("changes", []).append({"date": datetime.date.today().isoformat(), "what": f"rename {was} -> {name}", "where": "bn6f recomp-fixes; recomp cport/src/game",
                                        "tool": "tools/rename_fields.py"})
    for p in src:
        p.unlink()
    (DB / f"{name}.yaml").write_text(yaml.safe_dump(e, sort_keys=False, width=100, allow_unicode=True))


def apply(rows: list[tuple[str, str, str]], build: bool = True) -> int:
    bad = problems(rows)
    for r, why in bad.items():
        print("skipped", *r, "-", why)
    rows = [r for r in rows if r not in bad]
    undo: dict[Path, str] = {}
    names = {f"{p}_{old}": f"{p}_{new}" for s, old, new in rows for p in prefixes(s)}
    rx = re.compile(r"(?<![A-Za-z0-9_])(" + "|".join(map(re.escape, sorted(names, key=len, reverse=True))) + r")(?![A-Za-z0-9_])")
    asm = [p for p in BN6F.rglob("*") if p.suffix in (".s", ".inc", ".h", ".c", ".ld") and not {"tools", "build", "temp", ".git"} & set(p.relative_to(BN6F).parts)]
    was = assembly() if build else {}
    try:
        n_asm = edit(asm, rx, lambda m: names[m[1]], undo)
        for s, old, new in rows:
            p, a, b = macro_of(s)
            t = p.read_text(errors="surrogateescape")
            undo.setdefault(p, t)
            body = re.sub(r"(^\s*[A-Za-z]\w*\s+)" + old + r"\b", r"\g<1>" + new, t[a:b], count=1, flags=re.M)
            p.write_text(t[:a] + body + t[b:], errors="surrogateescape")
        if build:
            tc = ROOT / "toolchain/bin/arm-none-eabi-"
            r = subprocess.run(["make", "-C", str(BN6F)] + [f"{k}={tc}{v}" for k, v in (("AS", "as"), ("LD", "ld"), ("OBJCOPY", "objcopy"), ("OBJDUMP", "objdump"))],
                               capture_output=True, text=True, timeout=900)
            if r.returncode or "bn6f.gba: OK" not in r.stdout:
                raise RuntimeError("bn6f does not build to the same ROM:\n" + (r.stdout + r.stderr)[-1500:])
        c = [p for d in ("game", "gba", "runtime") for p in (ROOT / "cport/src" / d).rglob("*") if p.suffix in (".c", ".h")]
        c += [ROOT / "cport/include" / h for h in ("bn6f_syms.h", "typed_calls.h", "game.h") if (ROOT / "cport/include" / h).exists()]
        n_c = edit(c, rx, lambda m: names[m[1]], undo)
        for p in (hs.HEADER, hs.LINKER):
            undo.setdefault(p, p.read_text())
        before = hs.HEADER.read_text()
        renamed = {old: new for _, old, new in rows}
        # which pointer fields are typed must not change here: only names do
        typed = {renamed.get(x, x) for x in hs.typed_fields(before)}
        hs.generate(hs.HEADER, hs.LINKER, None, typed, {renamed.get(x, x) for x in hs.known_pointee_fields(before)} - typed)
        n_m, left = fix_members({(s, old): new for s, old, new in rows}, undo)
        if left:
            raise RuntimeError("the port does not compile:\n" + left[:3000])
        for p in filter(cformat.is_game, undo):         # another name length, other line breaks
            cformat.write(p, p.read_text(errors="surrogateescape"))
        differ = [n for n, s in (assembly() if build else {}).items() if s != rx.sub(lambda m: names[m[1]], was[n])]
        bad_c = [n for n, s in was.items() if s.startswith("fails: ")]
        if differ or bad_c:
            raise RuntimeError(f"the compiled code changes in {differ}; does not compile before the renames: {[(n, was[n]) for n in bad_c][:3]}")
    except Exception as x:      # noqa: BLE001
        for p, t in undo.items():
            p.write_text(t, errors="surrogateescape")
        print(f"undone: {x}")
        return 1
    edit(sorted(DB.glob("*.yaml")), re.compile(r"(?<!- )" + rx.pattern), lambda m: names[m[1]], {})     # first: the entries moved below record the old name
    for r in rows:
        move_entry(*r)
    print(f"renamed {len(rows)} fields: {n_asm} places in bn6f, {n_c} oStruct_Name places and {n_m} member uses in the port, {len(bad)} skipped"
          + (f"; the compiled code of all {len(was)} C files is the same" if build else ""))
    return 0


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=("apply", "check"))
    ap.add_argument("list", type=Path)
    ap.add_argument("--no-build", action="store_true")
    a = ap.parse_args()
    rows = read_list(a.list)
    if a.cmd == "check":
        for r, why in problems(rows).items():
            print(*r, "-", why)
        return
    sys.exit(apply(rows, not a.no_build))


if __name__ == "__main__":
    main()
