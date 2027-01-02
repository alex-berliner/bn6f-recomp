#!/usr/bin/env python3
"""Direct calls over the whole tree: every register-style call that can be a typed C call becomes one. No model.

  tools/direct_calls.py run [-j N] [--from-tree]
                                          the whole pass on cport/src/game of this checkout, which must be HEAD's text;
                                          --from-tree starts from the text as it is (build/direct-calls/head keeps it)
  tools/direct_calls.py farm [NAME...]    the function test on the parts that differ from HEAD (HEAD's text for the ones that fail)
  tools/direct_calls.py changed           the parts that differ from HEAD

run: hand-written interfaces first (tools/direct_call_interfaces.py), then rounds of tools/unwrap.py (wrappers and
helpers of callees with a typed function) and tools/dispatch_direct.py (calls through a jump table) until nothing changes.
A part that becomes a direct call can make its own callers convertible, so a round follows a round. After each round the
host difftest is built and tools/abi/preserves.py reads the whole tree: in a part that leaves a register changed, the calls
to blame keep the register form (unwrap.leaving_calls(), refused.json), or, without one to blame, the part is held back; the
round is done again. The parts held back get a careful pass (UNWRAP_STRICT=1). Then the function test:
a part that fails and whose HEAD text passes is held back, and a call whose typed function does not give back a register its
original does keeps the register form (not_given_back()); the pass starts again from HEAD without them. Last, the results nobody reads go (tools/dead_results.py), tested the
same way.
Work files are in build/direct-calls. Parts that must stay as they are for a reason no test shows (a route) are in
tools/direct_calls.tsv (part TAB reason)."""
from __future__ import annotations

import argparse
import bisect
import concurrent.futures as cf
import hashlib
import json
import os
import pickle
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools/convert", "tools/verify", "tools/abi", "tools"):
    if str(ROOT / sub) not in sys.path:
        sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402
GAME = ROOT / "cport" / "src" / "game"
TYPES = ROOT / "cport" / "include" / "typed_calls.h"
WORK = ROOT / "build" / "direct-calls"
HOLD = ROOT / "tools" / "direct_calls.tsv"
REFUSED = ROOT / "build-claude-convert" / "_unwrap" / "refused.json"     # unwrap.refused(): part -> calls left alone
DIFFTEST = ROOT / "cport" / "build-wf-host" / "difftest"
JOBS = 6
FROM_TREE = "DIRECT_CALLS_FROM_TREE"      # set (for the child processes too): the text the run started from stands for HEAD


def say(*x) -> None:
    print(time.strftime("%H:%M:%S"), *x, flush=True)


def git(*a: str) -> str:
    return subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True, errors="replace").stdout


def texts(ref: str = "") -> dict[str, str]:
    """Part -> its text, in the tree or at REF."""
    import layout
    if ref == "HEAD" and os.environ.get(FROM_TREE):
        return texts_in(WORK / "head" / "game")
    out = {}
    for f in sorted(GAME.rglob("*.c")):
        t = cformat.flat(git("show", f"{ref}:cport/src/game/{cformat.game_name(f)}")) if ref else cformat.read(f)
        if layout.PART.search(t):
            out.update({p.owner: p.text for p in layout.parts_of(f.name, t)[1]})
    return out


def texts_in(folder: Path) -> dict[str, str]:
    import layout
    out = {}
    for f in folder.rglob("*.c"):
        t = cformat.read(f)
        if layout.PART.search(t):
            out.update({p.owner: p.text for p in layout.parts_of(f.name, t)[1]})
    return out


def changed() -> list[str]:
    new, old = texts(), texts("HEAD")
    return [n for n in new if new[n] != old.get(n)]


def save(name: str) -> None:
    d = WORK / name
    shutil.rmtree(d, ignore_errors=True)
    shutil.copytree(GAME, d / "game")
    shutil.copy(TYPES, d / "typed_calls.h")


def load(name: str) -> None:
    """Put a saved tree back; only files that differ are written (the difftest build goes by time)."""
    d = WORK / name
    for f in [*(p for p in (d / "game").rglob("*") if p.is_file()), d / "typed_calls.h"]:
        to = TYPES if f.name == "typed_calls.h" else GAME / f.relative_to(d / "game")
        if not to.exists() or to.read_bytes() != f.read_bytes():
            to.write_bytes(f.read_bytes())


def names(file: Path) -> set[str]:
    return {l.split("\t")[0].strip() for l in file.read_text().splitlines() if l.strip() and l[0] != "#"} if file.exists() else set()


def add(file: Path, more) -> None:
    file.write_text("".join(f"{n}\n" for n in sorted(names(file) | set(more))))


class NoBuild(SystemExit):
    """The tree does not compile or link."""


def build() -> None:
    log = WORK / "build.log"
    with log.open("w") as f:
        r = subprocess.run(["make", "-k", f"-j{JOBS}", "BUILD=../build-wf-host"], cwd=ROOT / "cport" / "host", stdout=f, stderr=f)
    if r.returncode:
        err = [l for l in log.read_text(errors="replace").splitlines() if re.search(r"error:|undefined reference|multiple definition", l)]
        raise NoBuild("does not build:\n" + "\n".join(dict.fromkeys(err[:25])))


def broken(done: set[str]) -> set[str]:
    """The parts in DONE that hold a line of build.log's errors, or a function an error of another part names."""
    log, bad, named = (WORK / "build.log").read_text(errors="replace"), set(), set()
    for f, l, msg in re.findall(r"([\w./]+\.c):(\d+):\d+: error: (.*)", log):
        t = (GAME / cformat.game_name(f)).read_text(errors="replace").split("\n")
        i = next((i for i in range(min(int(l), len(t)) - 1, -1, -1) if t[i].startswith("/* ── ")), -1)
        who = t[i].split()[2] if i >= 0 else ""
        if who in done:
            bad.add(who)
        else:
            named |= set(re.findall(r"[‘'](\w+)[’']", msg))
    named |= set(re.findall(r"undefined reference to [`‘'](\w+)", log)) | set(re.findall(r"multiple definition of [`‘'](\w+)", log))
    if not bad and named:
        new = texts()
        bad = {n for n in done if named & set(re.findall(r"\w+", new.get(n, "")))}
    return bad


def one_round() -> tuple[list[str], dict[str, dict[str, str]]]:
    """One round in its own process (the readers cache by file name): (the parts changed, part -> callee -> typed function)."""
    out = WORK / "round.json"
    out.unlink(missing_ok=True)
    subprocess.run([sys.executable, __file__, "_round", str(out)], cwd=ROOT, check=True)
    r = json.loads(out.read_text())
    return r["done"], r["direct"]


def refuse(bad: set[str], direct: dict[str, dict[str, str]]) -> set[str]:
    """The rule of unwrap.apply_checked(): of the parts BAD, only the direct calls that leave a saved register changed keep
    the register form (refused.json). -> the parts where no such call is to blame: they are held back whole."""
    f = WORK / "leaving.json"
    f.write_text(json.dumps({n: direct[n] for n in bad if n in direct}))
    subprocess.run([sys.executable, __file__, "_leaving", str(f)], cwd=ROOT, check=True)
    calls, old = json.loads(f.read_text()), json.loads(REFUSED.read_text()) if REFUSED.exists() else {}
    fresh = {n: cs for n, cs in calls.items() if set(cs) - set(old.get(n, []))}
    for n, cs in fresh.items():
        old[n] = sorted({*old.get(n, []), *cs})
    REFUSED.parent.mkdir(parents=True, exist_ok=True)
    REFUSED.write_text(json.dumps(old, indent=1, sort_keys=True) + "\n")
    return bad - set(fresh)


def not_given_back(game: Path, only: set[str]) -> dict[str, dict[str, list[str]]]:
    """Part (of ONLY) -> callee -> registers of r4-r11 the callee's original gives back, its typed function called directly
    does not, and the part's own exit may show to a caller that reads it. preserves.py's report is about the part's original alone: a jump-table
    dispatcher may change r5, as some of its handlers do, so it lets a handler through that has to give r5 back
    (battleObject_dispatchWaitOrDestroyPhase_80BF9B0, sub_812BFF4: the function test found those two)."""
    import farm as convert
    import leftovers
    import preserves as pv
    import unwrap
    an = pv.Analyzer(pv.Source(sorted(map(str, game.rglob("*.c")))),
                     pv.Originals(convert.leftover_contracts(), leftovers.DEFAULT_GRAPH))
    an.orig.use_sim = True
    typed: dict[str, list[str]] = {}
    for entry, c in unwrap.callees(game).items():
        typed.setdefault(c.new_name or c.typed, []).append(entry)
    saved, out = {f"r{i}" for i in range(4, 12)}, {}
    free = unwrap.clobbers()        # what no caller reads after the entry (contract_outputs.py), as the function test compares
    for _, ps in unwrap.parts_by_file(game).values():
        for p in ps:
            if p.owner not in only:
                continue
            code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", p.text, flags=re.S)
            own = {p.owner, *re.findall(r"^Next (\w+)\(void\)", code, re.M)}
            shown = {r for n in own for r in (an.changed(n) or {}) if r not in free.get(n, ())} & saved
            for t in set(re.findall(r"\b(\w+)\(", code)) & set(typed) if shown else ():
                if set(typed[t]) & own:
                    continue
                lost = shown & set(an.changed(t) or {})
                for e in typed[t]:
                    o = an.orig.of(e)
                    if o is not None and lost - set(o.free):
                        out.setdefault(p.owner, {})[e] = sorted(lost - set(o.free))
    return out


def _lost(file: str) -> None:
    import direct_call_interfaces
    only = set(changed()) - set(direct_call_interfaces.EDITS)       # (those are read by hand)
    was, now = not_given_back(WORK / "head" / "game", only), not_given_back(GAME, only)
    new = {n: {e: r for e, r in cs.items() if e not in was.get(n, {})} for n, cs in now.items()}
    Path(file).write_text(json.dumps({n: cs for n, cs in new.items() if cs}, indent=1))


def lost() -> set[str]:
    """not_given_back() against HEAD: such a call keeps the register form. -> the parts where it cannot (a jump table's
    handler, a hand-written interface, a call refused before): held back whole."""
    f = WORK / "lost.json"
    subprocess.run([sys.executable, __file__, "_lost", str(f)], cwd=ROOT, check=True)
    calls, old = json.loads(f.read_text()), json.loads(REFUSED.read_text()) if REFUSED.exists() else {}
    head = texts("HEAD")
    whole = {n for n, cs in calls.items() if any(e in old.get(n, []) or f"GUEST_CALL({e})" not in head[n] for e in cs)}
    for n in set(calls) - whole:
        old[n] = sorted({*old.get(n, []), *calls[n]})
    REFUSED.parent.mkdir(parents=True, exist_ok=True)
    REFUSED.write_text(json.dumps(old, indent=1, sort_keys=True) + "\n")
    say(f"registers not given back: {len(calls)} parts, {len(calls) - len(whole)} keep those calls in the register form, "
        f"{len(whole)} held back")
    add(WORK / "fails.txt", whole)
    return set(calls)


def _leaving(file: str) -> None:
    import unwrap
    direct = json.loads(Path(file).read_text())
    Path(file).write_text(json.dumps(unwrap.leaving_calls(set(direct), direct, GAME) if direct else {}))


def _round(out: str) -> None:
    import unwrap
    skip = names(WORK / "skip.txt")
    # a round done again without some parts starts from the same files: its plans are the same
    h = hashlib.sha1(os.environ.get("UNWRAP_STRICT", "").encode())
    for f in [*sorted(GAME.rglob("*.c")), TYPES, *(ROOT / "tools" / x for x in ("unwrap.py", "adapters.py", "contract_outputs.py")), REFUSED]:
        h.update(f.read_bytes() if f.exists() else b"")
    cache = WORK / "plans" / h.hexdigest()
    if cache.exists():
        ready = pickle.loads(cache.read_bytes())
    else:
        ready = unwrap.plans(GAME)
        cache.parent.mkdir(exist_ok=True)
        cache.write_bytes(pickle.dumps(ready))
    done = [p.part for p in ready if p.part not in skip]
    cs = unwrap.callees(GAME)
    r = unwrap.apply(done, GAME, WORK / "store", ready) if done else {}
    d = list(r)
    direct = {n: {c: cs[c].new_name or cs[c].typed for c in rec["callees"] if c in cs} for n, rec in r.items()}
    if os.environ.get("UNWRAP_STRICT") != "1" and (ROOT / "tools" / "dispatch_direct.py").exists():
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "dispatch_direct.py"), "apply", "--skip", str(WORK / "skip.txt")],
                           cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            raise SystemExit(r.stderr[-3000:])
        d += json.loads(r.stdout.splitlines()[-1])
    Path(out).write_text(json.dumps({"done": d, "direct": direct}))


def preserves(*names: str) -> list[dict]:
    """tools/abi/preserves.py's violations and stale reads, of the whole tree or of NAMES."""
    a = [x for n in names for x in ("--function", n)]
    r = subprocess.run([sys.executable, "tools/abi/preserves.py", "--quiet", *a, "cport/src/game"], cwd=ROOT, capture_output=True, text=True)
    rep = json.loads(r.stdout)
    return rep["violations"] + rep["stale"]


def with_old(which: set[str], new: dict[str, str]) -> None:
    """Write the round's files NEW with the parts in WHICH as they were before the round."""
    old = texts_in(WORK / "before" / "game")
    for f, t in new.items():
        for n in which:
            m = re.search(rf"^/\* ── {re.escape(n)} ── \*/\n.*?(?=^/\* ── \w+ ── \*/|\Z)", t, re.M | re.S)
            if m:
                t = t[:m.start()] + old[n].strip("\n") + "\n\n" + t[m.end():]
        if cformat.read(GAME / f) != t:
            cformat.write(GAME / f, t)


def search(name: str, reg: str, done: list[str]) -> set[str]:
    """The part of DONE whose old text takes away the violation (NAME, REG), which its report does not trace to one:
    the change reaches NAME through a jump table. Halving, about 10 runs of preserves.py on NAME alone."""
    new = {cformat.game_name(f): cformat.read(f) for f in GAME.rglob("*.c")}

    def gone(which: list[str]) -> bool:
        with_old(set(which), new)
        return not any(v["function"] == name and v.get("reg") == reg for v in preserves(name))
    try:
        if not gone(done):
            raise SystemExit(f"preserves.py: {name} {reg} stays with every part of the round put back")
        while len(done) > 1:
            half = done[:len(done) // 2]
            if gone(half):
                done = half
            elif gone(done[len(done) // 2:]):
                done = done[len(done) // 2:]
            else:
                break                   # it takes parts of both halves: hold back what is left
    finally:
        with_old(set(), new)
    say(f"{name} {reg}: {len(done)} parts, {done[:3]}")
    return set(done)


def blamed(done: set[str]) -> set[str]:
    """The parts in DONE that tools/abi/preserves.py's violations go back to."""
    heads: dict[str, list[tuple[int, str]]] = {}

    def owner(f: str, line: int) -> str:
        f = cformat.game_name(f)
        if f not in heads:
            t = (GAME / f).read_text(errors="replace")
            heads[f] = [(t.count("\n", 0, m.start()) + 1, m[1]) for m in re.finditer(r"^/\* ── (\w+) ── \*/", t, re.M)]
        i = bisect.bisect_right([x for x, _ in heads[f]], line) - 1
        return heads[f][i][1] if i >= 0 else ""
    bad, lost = set(), []
    for v in preserves():
        who = {v["function"], owner(v["file"], int(v["line"]))}
        for o in v.get("origins", []):
            who |= {owner(f, int(l)) for f, l in re.findall(r"([\w/]+\.c)\D{1,4}(\d+)", json.dumps(o))}
        hit = {v["function"]} if v["function"] in done else who & done
        if not hit:
            lost.append((v["function"], v.get("reg"), sorted(who)))
        bad |= hit
    if lost and not bad:                # (with others to hold back first, this one is often gone in the next try)
        name, reg, _ = lost[0]
        bad = search(name, reg, sorted(done))
    return bad


def rounds(keep: Path, limit: int = 12) -> None:
    for i in range(limit):
        save("before")
        while True:
            load("before")
            shutil.copy(keep, WORK / "skip.txt")
            done, direct = one_round()
            if not done:
                return
            try:
                build()
            except NoBuild:
                bad = broken(set(done))
                if not bad:
                    raise
                say(f"round {i + 1}: {len(done)} parts change, {len(bad)} do not compile and are held back: {sorted(bad)[:8]}")
                add(keep, bad)
                continue
            bad = blamed(set(done))
            whole = refuse(bad, direct) if bad else set()
            say(f"round {i + 1}: {len(done)} parts change, {len(bad)} leave a register changed: "
                f"{len(bad) - len(whole)} keep those calls in the register form, {len(whole)} held back")
            if not bad:
                break
            add(keep, whole)


def only_one_file(rep: str) -> bool:
    """The behaviour passes and the report's one complaint is a register left changed. farm.py reads the part's file alone, so
    `R5 = f(R5)` counts though f gives R5 back; blamed() and lost() have read the whole tree."""
    return ("leaves a register or flag changed" in rep and " ok " in rep
            and not re.search(r"\bFAIL\b|error:|register differs|reads a register the original has set", rep))


def check_part(a):
    import struct_pass
    import struct_sig
    n, t = a
    try:
        ok, rep = struct_pass.check_part(n, struct_sig.body_of(t))
        ok = ok or only_one_file(rep)
        return n, ok, "" if ok else rep[-1500:]
    except Exception as e:
        return n, False, "EXC " + repr(e)[:400]


def farm(which: list[str], old: dict[str, str] | None = None) -> dict:
    """Part -> report, for the parts of WHICH whose text fails the function test while the one of OLD (HEAD) passes."""
    os.environ.setdefault("CLAUDE_CONVERT_DIFFTEST", str(DIFFTEST))
    new, old = texts(), old or texts("HEAD")
    with cf.ProcessPoolExecutor(JOBS) as ex:
        r = {n: (ok, rep) for n, ok, rep in ex.map(check_part, [(n, new[n]) for n in which], chunksize=2)}
        bad = [n for n in r if not r[n][0]]
        o = {n: ok for n, ok, _ in ex.map(check_part, [(n, old[n]) for n in bad if n in old])}
    now = {n: r[n][1] for n in bad if o.get(n)}
    (WORK / "farm.json").write_text(json.dumps({"tested": len(r), "fail": len(bad), "only_now": now,
                                                "both": {n: r[n][1] for n in bad if n not in now}}, indent=1))
    say(f"function test: {len(r)} parts, {len(bad)} fail, {len(now)} of them pass with HEAD's text")
    return now


def dead(resume: bool = False) -> None:
    """After the direct calls: the results nobody reads go (tools/dead_results.py). A part that fails the function test only
    now, or leaves a register changed, keeps its text."""
    if not resume:
        save("direct")
    load("direct")
    skip = WORK / "dead-fails.txt"
    skip.touch()
    add(skip, names(HOLD))      # what a handler or another caller of those reads, no test of the part itself shows
    before = texts()
    while True:
        load("direct")
        if subprocess.run([sys.executable, "tools/dead_results.py", "apply", "--skip", str(skip)], cwd=ROOT).returncode:
            raise SystemExit("tools/dead_results.py failed")
        new = texts()
        done = {n for n in new if new[n] != before.get(n)}
        try:
            build()
        except NoBuild:
            now = broken(done)
            if not now:
                raise
            say(f"results nobody reads: {len(now)} parts do not compile and are put back: {sorted(now)[:8]}")
            add(skip, now)
            continue
        shutil.rmtree(WORK / "before", ignore_errors=True)
        shutil.copytree(WORK / "direct", WORK / "before")
        now = blamed(done) | set(farm(sorted(done), before))
        say(f"results nobody reads: {len(done)} parts change, {len(now)} put back")
        if not now:
            return
        if now <= names(skip):
            raise SystemExit(f"these fail though held back: {sorted(now)}")
        add(skip, now)


def run() -> None:
    if not os.environ.get(FROM_TREE) and git("status", "--porcelain", "--", "cport/src/game", "cport/include/typed_calls.h").strip():
        raise SystemExit("cport/src/game or typed_calls.h differs from HEAD")
    WORK.mkdir(parents=True, exist_ok=True)
    save("head")
    fails, wide, strict = WORK / "fails.txt", WORK / "held.txt", WORK / "held-strict.txt"
    for f in (fails, wide, strict):
        f.touch()
    while True:
        load("head")
        shutil.rmtree(WORK / "store", ignore_errors=True)
        if subprocess.run([sys.executable, "tools/direct_call_interfaces.py", "apply"], cwd=ROOT).returncode:
            raise SystemExit("the hand-written interfaces do not apply")
        add(wide, names(fails) | names(HOLD))
        rounds(wide)
        say(f"wide pass settled, {len(names(wide))} held back; careful pass")
        os.environ["UNWRAP_STRICT"] = "1"
        add(strict, names(fails) | names(HOLD))
        rounds(strict)
        del os.environ["UNWRAP_STRICT"]
        build()
        before, was = names(fails), REFUSED.read_text() if REFUSED.exists() else ""
        again = lost()
        if again and names(fails) == before and REFUSED.read_text() == was:
            raise SystemExit(f"these do not give registers back though held back: {sorted(again)}")
        now = farm(changed())
        if not now and not again:
            break
        if now and set(now) <= before:
            raise SystemExit(f"these fail though held back: {sorted(now)}")
        add(fails, now)
    dead()
    finish()


def finish() -> None:
    save("result")
    # the callers of the changed parts too: the function test above runs the changed parts only
    r = subprocess.run([sys.executable, "tools/retest.py", "--all", "-j", str(JOBS)], cwd=ROOT, capture_output=True, text=True)
    (WORK / "retest.log").write_text(r.stdout + r.stderr)
    say("retest --all: " + (r.stdout.splitlines() or ["no output"])[-1])
    if r.returncode:
        raise SystemExit(f"functions differ from the original with the direct calls in place: {WORK / 'retest.log'}")
    say(f"settled: {len(changed())} parts changed, {sites()} GUEST_CALL(X) sites")


def sites() -> int:
    return sum(len(re.findall(r"\bGUEST_CALL\(\w+\)", f.read_text(errors="replace"))) for f in GAME.rglob("*.c"))


def main() -> None:
    global JOBS
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-j", type=int, default=JOBS)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("run").add_argument("--from-tree", action="store_true")
    sub.add_parser("dead", help="only the last step of a run of --from-tree that stopped there")
    sub.add_parser("changed")
    sub.add_parser("farm").add_argument("names", nargs="*")
    sub.add_parser("_round").add_argument("out")
    sub.add_parser("_leaving").add_argument("file")
    sub.add_parser("_lost").add_argument("file")
    a = ap.parse_args()
    JOBS = a.j
    os.environ.setdefault("UNWRAP_JOBS", str(JOBS))
    if a.cmd == "run":
        if a.from_tree:
            os.environ[FROM_TREE] = "1"
        run()
    elif a.cmd == "dead":
        os.environ[FROM_TREE] = "1"
        dead(resume=True)
        finish()
    elif a.cmd == "_round":
        _round(a.out)
    elif a.cmd == "_leaving":
        _leaving(a.file)
    elif a.cmd == "_lost":
        _lost(a.file)
    elif a.cmd == "changed":
        print("\n".join(changed()))
    else:
        for n, rep in farm(a.names or changed()).items():
            print("==", n, rep[-600:])


if __name__ == "__main__":
    main()
