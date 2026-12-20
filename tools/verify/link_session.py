#!/usr/bin/env python3
"""Two-GBA link sessions: the original game on two machines joined by a Game Link cable (mgba_run --link).

A session is a row of tools/traces/links.tsv (name, frames, the two machines' saves) and two input traces,
tools/traces/link/NAME.a.trace and NAME.b.trace, with optional approved memory writes in NAME.a.poke / NAME.b.poke. Machine a is the cable's parent (SIO id 0), b the child; both
boot from their save (tools/traces/SAVE) and the traces drive them from the title screen through the PET's
Comm menu to the linked part (a NetBattle, a trade, a library compare) and back. The run is one thread and
deterministic, and either machine can be the one mgba_run profiles or captures (the other runs as its peer):
mgba_run --link-id 1 with the traces and saves swapped runs the same session.

  tools/verify/link_session.py run NAME [--rom ROM] [--shots DIR] [--every N]
      replay the session; with --shots, screenshots of both machines (frame_N.ppm, frame_N.peer.ppm) every
      N hardware frames (default 60). Prints the final digests of both and the number of SIO transfers.
  tools/verify/link_session.py map NAME... [--spare]
      execution maps of both machines, build/intervene/exec-maps/NAME.a.json and NAME.b.json (the format wf
      intervene writes, one segment), copied to build/intervene/exec-maps-spare; --spare also copies them to
      the spare box's build/intervene/exec-maps (where `coverage.py --spare` fetches maps from).
      tools/verify/coverage.py load_maps reads them with the routes' maps, so the conversion tools
      (claude_convert.py candidates) see the functions a session runs as executed.
  tools/verify/link_session.py capture NAME... [--max N] [--all] [--only FILE] [--out DIR]
      entry and exit states of the first N calls (default 8) of every function the session's maps enter
      that has no captured calls yet (--all: every function the maps enter; --only: of those, the names
      listed in FILE), on both machines, into build-snapshots/FUNC/snap_NAME.SIDE_K.bin (+ .exit.bin; --out:
      DIR/FUNC instead), as tools/convert/capture.sh does for routes.
  tools/verify/link_session.py check NAME [ROM]
      replay the session on ROM (default cport/build/bn6f_lifted.gba) and on the original, and compare the
      visible state (palette, VRAM, OAM) of machine a at every 20th game frame, as tools/verify/lockstep.sh
      does for a route. Exit status 1 on a mismatch.

The sessions are not in tools/traces/routes.tsv: the route suite replays one machine, and a session needs two.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
import gamepaths  # noqa: E402  (tools/paths.env)

TRACES = os.path.join(ROOT, "tools", "traces")
LINKS_TSV = os.path.join(TRACES, "links.tsv")
MAPS = os.path.join(ROOT, "build", "intervene", "exec-maps")
MAPS_SPARE = os.path.join(ROOT, "build", "intervene", "exec-maps-spare")
SNAPSHOTS = os.path.join(ROOT, "build-snapshots")
SPARE = "alex@10.67.1.167"
TIMEOUT = 3600


def path(key: str) -> str:
    """A tools/paths.env value (MGBA_RUN may be overridden from the environment)."""
    return os.environ.get(key) or str(getattr(gamepaths, key)) if key == "MGBA_RUN" else str(getattr(gamepaths, key))


def sessions() -> dict[str, dict]:
    """links.tsv rows: {name: {frames, save_a, save_b}}."""
    out = {}
    for line in open(LINKS_TSV):
        if not line.strip() or line.startswith("#") or line.startswith("name\t"):
            continue
        name, frames, save_a, save_b = line.rstrip("\n").split("\t")[:4]
        out[name] = {"frames": int(frames), "save_a": save_a, "save_b": save_b}
    return out


def sides(name: str) -> list[str]:
    return [f"{name}.a", f"{name}.b"]


def command(name: str, side: str, rom: str, extra: list[str]) -> list[str]:
    """mgba_run arguments that replay session NAME with machine SIDE ('a' or 'b') as the main core."""
    s = sessions()[name]
    other = "b" if side == "a" else "a"
    trace = lambda x: os.path.join(TRACES, "link", f"{name}.{x}.trace")
    save = lambda x: os.path.join(TRACES, s[f"save_{x}"])
    return [path("MGBA_RUN"), rom, "--quiet", "--bios", path("GBA_BIOS"), "--game-frame-addr", path("GAME_FRAME_ADDR"),
            "--save", save(side), "--input", trace(side), "--frames", str(s["frames"] * 3),
            "--link-id", "0" if side == "a" else "1", "--link-save", save(other), "--link-input", trace(other)] + \
        pokes(name, side, "--link-main-poke") + pokes(name, other, "--link-peer-poke") + extra


def pokes(name: str, side: str, flag: str) -> list[str]:
    """FLAG G SPEC for each line "G SPEC" of tools/traces/link/NAME.SIDE.poke (memory writes at game frame G, applied
    at the start of that machine's frame; SPEC is ADDR=VALUE/SIZE or ADDR|=VALUE/SIZE, comma separated). A session
    has a .poke only for a write the user approved; its header says why."""
    path = os.path.join(TRACES, "link", f"{name}.{side}.poke")
    if not os.path.exists(path):
        return []
    out = []
    for line in open(path):
        if line.strip() and not line.startswith("#"):
            g, spec = line.split(maxsplit=1)
            out += [flag, g, spec.strip()]
    return out


def run(cmd: list[str], cwd: str | None = None) -> str:
    done = subprocess.run(cmd, capture_output=True, text=True, timeout=TIMEOUT, cwd=cwd)
    if done.returncode:
        sys.exit(f"link_session: mgba_run failed ({done.returncode}): {done.stderr[-400:]}")
    return done.stdout


def rom_hash() -> str:
    import hashlib
    return hashlib.sha1(open(path("ORIG_ROM"), "rb").read()).hexdigest()[:16]


def profile(name: str, side: str) -> list[int]:
    """Every PC machine SIDE executes in the session (mgba_run --profile-game writes profile.txt in its cwd)."""
    frames = sessions()[name]["frames"]
    with tempfile.TemporaryDirectory() as here:
        run(command(name, side, path("ORIG_ROM"), ["--profile-game", "0", str(frames)]), cwd=here)
        with open(os.path.join(here, "profile.txt")) as lines:
            return [int(l.split()[0], 16) for l in lines if l.strip() and not l.startswith("#")]


def cmd_run(a: argparse.Namespace) -> None:
    extra = ["--final-digest", "--until-game-frame", str(sessions()[a.name]["frames"])]
    if a.shots:
        os.makedirs(a.shots, exist_ok=True)
        extra += ["--shots", os.path.abspath(a.shots), "--every", str(a.every)]
    out = run(command(a.name, "a", a.rom or path("ORIG_ROM"), extra))
    print("\n".join(l for l in out.splitlines() if l.startswith(("final", "link:"))))


def cmd_map(a: argparse.Namespace) -> None:
    from concurrent.futures import ThreadPoolExecutor
    jobs = [(n, x) for n in a.names for x in ("a", "b")]
    with ThreadPoolExecutor(max_workers=len(jobs)) as pool:
        pcs = list(pool.map(lambda j: profile(*j), jobs))
    os.makedirs(MAPS, exist_ok=True)
    os.makedirs(MAPS_SPARE, exist_ok=True)
    written = []
    for (name, side), found in zip(jobs, pcs):
        frames = sessions()[name]["frames"]
        data = {"rom": rom_hash(), "route": f"{name}.{side}", "stride": frames, "length": frames,
                "segments": [0, frames], "covered": 1, "first": {str(pc): 0 for pc in sorted(set(found))}}
        out = os.path.join(MAPS, f"{name}.{side}.json")
        with open(out + ".tmp", "w") as fh:
            json.dump(data, fh)
        os.replace(out + ".tmp", out)
        shutil.copy(out, os.path.join(MAPS_SPARE, os.path.basename(out)))
        written.append(out)
        print(f"{name}.{side}: {len(data['first'])} addresses -> {os.path.relpath(out, ROOT)}")
    if a.spare:
        subprocess.run(["rsync", "-a", *written, f"{SPARE}:recomp/build/intervene/exec-maps/"], check=True, timeout=600)
        print(f"copied {len(written)} maps to {SPARE}:recomp/build/intervene/exec-maps/")


def cmd_capture(a: argparse.Namespace) -> None:
    import coverage
    import funcindex
    ranges = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    find = funcindex.unit_finder(ranges)
    out_dir = a.out or SNAPSHOTS
    have = set(os.listdir(out_dir)) if os.path.isdir(out_dir) else set()
    only = set(open(a.only).read().split()) if a.only else None
    maps = coverage.load_link_maps(MAPS_SPARE)
    for name in a.names:
        for side in ("a", "b"):
            key = f"{name}.{side}"
            if key not in maps:
                sys.exit(f"link_session: no map for {key}: run `link_session.py map {name}` first")
            units = sorted({find(pc) for pc in maps[key]} - {None})
            want = [u for u in units if (a.all or u not in have) and (only is None or u in only)]
            want = [u for u in want if 0x08000000 <= ranges[u][0] < 0x0A000000]   # ROM functions only, as capture.sh
            if not want:
                print(f"{key}: nothing to capture")
                continue
            with tempfile.TemporaryDirectory() as raw:
                funcs = os.path.join(raw, "funcs.txt")
                with open(funcs, "w") as fh:
                    fh.write("".join(f"{ranges[u][0]:x}\n" for u in want))
                os.makedirs(os.path.join(raw, "snaps"))
                frames = sessions()[name]["frames"]
                run(command(name, side, path("ORIG_ROM"), ["--profile-game", "0", str(frames),
                                                             "--snap-funcs", funcs, os.path.join(raw, "snaps"), str(a.max)]), cwd=raw)
                by_addr = {f"{ranges[u][0] & ~1:08x}": u for u in want}
                calls = {}
                for f in sorted(os.listdir(os.path.join(raw, "snaps"))):
                    if not f.startswith("snap_") or f.endswith(".exit.bin") or not f.endswith(".bin"):
                        continue
                    ident = f[len("snap_"):-len(".bin")]
                    addr, n = ident.rsplit("_", 1)
                    unit = by_addr.get(addr)
                    exit_bin = os.path.join(raw, "snaps", f"snap_{ident}.exit.bin")
                    if unit is None or not os.path.exists(exit_bin):    # only calls that returned, as capture.sh
                        continue
                    dest = os.path.join(out_dir, unit)
                    os.makedirs(dest, exist_ok=True)
                    shutil.move(os.path.join(raw, "snaps", f), os.path.join(dest, f"snap_{key}_{n}.bin"))
                    shutil.move(exit_bin, os.path.join(dest, f"snap_{key}_{n}.exit.bin"))
                    calls[unit] = calls.get(unit, 0) + 1
            print(f"{key}: {len(calls)} of {len(want)} functions captured ({sum(calls.values())} calls)")


def digests(rom: str, name: str) -> dict[int, tuple[str, str, str]]:
    frames = sessions()[name]["frames"]
    out = run(command(name, "a", rom, ["--digest-point", "end", "--digest-every", "20", "--until-game-frame", str(frames)]))
    got = {}
    for line in out.splitlines():
        f = line.split()
        if f and f[0] == "digest":
            got[int(f[1].split("=")[1])] = tuple(f[4:7])   # pal, vram, oam
    return got


def cmd_check(a: argparse.Namespace) -> None:
    rom = a.rom or os.path.join(ROOT, "cport", "build", "bn6f_lifted.gba")
    orig, test = digests(path("ORIG_ROM"), a.name), digests(rom, a.name)
    common = sorted(set(orig) & set(test))
    bad = [g for g in common if orig[g] != test[g]]
    print(f"{a.name}: {len(common)} checkpoints, {len(bad)} with a different visible state"
          + (f", first at game frame {bad[0]}" if bad else ""))
    sys.exit(1 if bad or not common else 0)


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("name")
    r.add_argument("--rom")
    r.add_argument("--shots")
    r.add_argument("--every", type=int, default=60)
    m = sub.add_parser("map")
    m.add_argument("names", nargs="+")
    m.add_argument("--spare", action="store_true")
    c = sub.add_parser("capture")
    c.add_argument("names", nargs="+")
    c.add_argument("--max", type=int, default=8)
    c.add_argument("--all", action="store_true")
    c.add_argument("--only")
    c.add_argument("--out")
    k = sub.add_parser("check")
    k.add_argument("name")
    k.add_argument("rom", nargs="?")
    a = p.parse_args()
    {"run": cmd_run, "map": cmd_map, "capture": cmd_capture, "check": cmd_check}[a.cmd](a)


if __name__ == "__main__":
    main()
