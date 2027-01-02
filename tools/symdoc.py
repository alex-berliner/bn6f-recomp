#!/usr/bin/env python3
"""Write the symbol database's findings into the disassembly as comments.

  tools/symdoc.py [--commit] [--no-build]

For every symbols/db entry, a comment block goes right above the symbol's
definition in bn6f (before its thumb_func_start/arm_func_start/thumb_local_start
line for functions, above its label otherwise):

    // symdb: <summary>
    // symdb: <interface, wrapped>
    // symdb: <status>; evidence and how to reproduce it: recomp symbols/db/NAME.yaml

Names in these texts that were renamed since are written as they are now (until 2027-01-02 the old ones came back).
Existing `// symdb:` lines there are replaced, so running it again updates
the comments. bn6f is rebuilt (the ROM must stay identical; comments do not
change it); with --commit the change is committed in bn6f and recorded in
each entry's changes. --no-build skips the rebuild, for a caller that builds
bn6f right after (the record workflow renames next: one build checks both).
"""
import datetime, glob, os, re, subprocess, sys, textwrap
import yaml

import gamepaths  # tools/gamepaths.py: the game profile (tools/paths.env)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BN6F = gamepaths.BN6F_DIR
TAG = "// symdb: "
YAML_LOADER = getattr(yaml, "CSafeLoader", yaml.SafeLoader)   # same data as safe_load, ~10x faster


LABEL = re.compile(r"^\s*([^\s:]+)::?(\s|$)")


class Sources:
    """Every .s file of bn6f read once: its lines, and where each label is first defined.

    The old definition() scanned every file for every entry (entries x files x lines). The first file in
    sorted order that defines a label wins, and the first line in it, as before."""

    def __init__(self):
        self.lines = {}     # path -> list of lines
        self.where = {}     # label -> [path, line index]
        for p in sorted(glob.glob(os.path.join(BN6F, "**", "*.s"), recursive=True)):
            if "/tools/" in p:
                continue
            with open(p, encoding="utf-8", errors="surrogateescape") as f:
                ls = f.readlines()
            self.lines[p] = ls
            for i, line in enumerate(ls):
                m = LABEL.match(line)
                if m and m.group(1) not in self.where:
                    self.where[m.group(1)] = [p, i]
        self.by_file = {}   # path -> labels first defined in it (their line indexes move after an edit)
        for name, (p, _) in self.where.items():
            self.by_file.setdefault(p, []).append(name)

    def definition(self, name):
        """(file, line index) of NAME's label definition in bn6f sources."""
        w = self.where.get(name)
        return (w[0], w[1]) if w else (None, None)

    def replace(self, path, top, at, new):
        """lines[top:at] = new, and the label indexes after it move with the lines."""
        self.lines[path][top:at] = new
        delta = len(new) - (at - top)
        if delta:
            for n in self.by_file[path]:
                w = self.where[n]
                if w[1] >= at:
                    w[1] += delta


def summary_line(e):
    """The summary on one line (a YAML block scalar ends in a newline; a stray one used to leave a blank line
    inside the block, which the next run did not see as part of it, so it added the block again)."""
    return " ".join(str(e["summary"]).split())


def renamed(entries):
    """Previous name -> current name, for previous names that no symbol has any more."""
    now = {e["name"] for e in entries}
    return {old: e["name"] for e in entries for old in e.get("previous_names") or [] if old not in now}


def block(e, current):
    """The comment lines of an entry. Its text may be older than a rename: names of other symbols are written as they are now."""
    def text(s):
        return re.sub(r"\w+", lambda m: current.get(m[0], m[0]), s)
    lines = [text(re.sub(rf"^Proposed name: {re.escape(e['name'])}\. ", "", summary_line(e)))]
    if e.get("interface"):
        lines += textwrap.wrap(text(str(e["interface"])), 96)
    lines.append(f"{e['status']}; evidence and how to reproduce it: recomp symbols/db/{e['name']}.yaml")
    return [TAG + l + "\n" for l in lines]


def main():
    if set(sys.argv[1:]) - {"--commit", "--no-build"}:
        sys.exit(__doc__)
    entries = [yaml.load(open(p), Loader=YAML_LOADER) for p in sorted(glob.glob(os.path.join(ROOT, "symbols", "db", "*.yaml")))]
    current = renamed(entries)
    changed = []
    src = Sources()
    dirty = set()
    for e in entries:
        path, i = src.definition(e["name"])
        if path is None:
            print(f"{e['name']}: no definition label found in bn6f; skipped")
            continue
        lines = src.lines[path]
        at = i
        while at > 0 and re.match(r"^\s*(thumb_func_start|arm_func_start|thumb_local_start|arm_local_start|\.align|\.balign)\b",
                                  lines[at - 1]):
            at -= 1
        top = at
        while top > 0 and lines[top - 1].startswith(TAG):
            top -= 1
        # copies of this summary that the old blank-line bug left above the block, each followed by blank lines
        old = (TAG + summary_line(e)).rstrip()
        while True:
            above = top
            while above > 0 and not lines[above - 1].strip():
                above -= 1
            if above == top or above == 0 or " ".join(lines[above - 1].split()) != old:
                break
            top = above - 1
        new = block(e, current)
        if lines[top:at] != new:
            src.replace(path, top, at, new)
            dirty.add(path)
            changed.append(e["name"])
    for path in sorted(dirty):
        with open(path, "w", encoding="utf-8", errors="surrogateescape") as f:
            f.writelines(src.lines[path])
    print(f"{len(changed)} comment blocks written")
    if not changed:
        return
    if "--no-build" in sys.argv:
        print("bn6f not rebuilt (--no-build)")
    else:
        tc = os.path.join(ROOT, "toolchain", "bin")
        r = subprocess.run(["make", f"-j{os.cpu_count()}"] + [f"{v}={tc}/arm-none-eabi-{t}" for v, t in
                           (("AS", "as"), ("LD", "ld"), ("OBJCOPY", "objcopy"), ("OBJDUMP", "objdump"))],
                           cwd=BN6F, capture_output=True, text=True)
        if r.returncode:
            sys.exit("bn6f build failed or the ROM changed:\n" + (r.stdout + r.stderr)[-2000:])
        print("bn6f rebuilt, ROM identical")
    if "--commit" in sys.argv:
        subprocess.run(["git", "add", "-A"], cwd=BN6F, check=True)
        subprocess.run(["git", "commit", "-q", "-m", "Document symbols from the recomp symbol database (symdb comments)\n\n"
                        + "Generated by the recomp repo's tools/symdoc.py from symbols/db; ROM unchanged.\n"
                        + "\n".join(f"  {n}" for n in changed)], cwd=BN6F, check=True)
        commit = subprocess.run(["git", "log", "-1", "--format=%h"], cwd=BN6F, capture_output=True, text=True).stdout.strip()
        today = datetime.date.today().isoformat()
        for e in entries:
            if e["name"] in changed:
                p = os.path.join(ROOT, "symbols", "db", f"{e['name']}.yaml")
                e.setdefault("changes", []).append({"date": today, "what": "doc comment (symdb block) at the definition",
                                                    "where": f"bn6f {commit}", "tool": "tools/symdoc.py"})
                with open(p, "w") as f:
                    yaml.safe_dump(e, f, sort_keys=False, allow_unicode=True, width=110)
        print(f"bn6f commit {commit}; entries updated")


if __name__ == "__main__":
    main()
