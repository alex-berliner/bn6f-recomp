# BN6 Falzar Recomp

<!-- progress: written by tools/progress_map.py --readme -->
![87.5% of 13,600 functions are idiomatic C](docs/progress.svg)

**Idiomatic C** reads like hand-written code. **Typed C** still passes some values the way the assembly did.
**Register form** works on CPU registers, and **lifted only** is the automatic translation. Wireless-adapter code and
the data labels are not in the picture. The 1,303 functions that nothing calls count as idiomatic once their interface
is typed. The overall number averages C code and documented symbols
(`python3 tools/north_star.py`).
<!-- /progress -->

**Mega Man Battle Network 6: Cybeast Falzar** (GBA, USA) rebuilt as C, then as readable C.

1. **Lift.** Every function of the original ARM/Thumb code, taken from the byte-matching
   [bn6f disassembly](https://github.com/dism-exe/bn6f), is translated into exact C and
   compiled back into a GBA ROM that plays the same game.
2. **Rewrite.** The lifted functions are replaced one by one with readable, typed C. Each
   replacement is tested against the original and kept only if it behaves identically.
   Language models write them; automatic checks decide what is kept.
3. **Record.** Everything learned along the way goes back into the disassembly (names,
   comments) and into a symbol database with the evidence behind each finding.

The goals: a version of the game that is readable C rather than assembly, that stays
faithful to the original frame by frame, could eventually run faster than it, and whose
method could be reused for other GBA games with a disassembly.

**Status:** the C ROM passes all 123 recorded and scripted routes, which compare its memory with the
original's. The recordings run about 74% of the 13,691 functions. Almost all functions now have readable C; the
work left is to turn typed C into idiomatic C, as the picture above shows. Numbers: `python3 tools/project_stats.py`.

## Build the ROM

No ROM or BIOS is needed: the disassembly assembles the original game from source, and
the build checks it against the original's SHA-1 before lifting it.

**Linux or WSL:** install git, make, a C compiler, python3, libpng
(dev headers), bison, flex, texinfo and `arm-none-eabi-gcc` (Debian/Ubuntu:
`sudo apt install build-essential python3 libpng-dev bison flex texinfo gcc-arm-none-eabi`), then

```sh
git clone https://github.com/alex-berliner/bn6f-recomp && cd bn6f-recomp
./build.sh             # -> cport/build/bn6f_lifted.gba
./build.sh supercard   # also a copy for SuperCard-style flash carts, in roms/out/
```

**Windows:** run `build.bat`. It runs `build.sh` under WSL (install it with `wsl --install`),
or under another bash (MSYS2, Git Bash) that has the tools above.

The first build also compiles the binutils fork the disassembly needs (a few minutes).

## What's where

| Path | What |
|---|---|
| `bn6f/` | the disassembly (submodule; a fork with this project's names and comments) |
| `tools/lifter/` | the ARM/Thumb-to-C lifter |
| `cport/` | the port: generated lifted C, readable functions in `src/game/`, the test harness in `host/` |
| `tools/wf/` | the workflows that capture test inputs, verify, record and discover symbols ([list](docs/workflows/README.md)) |
| `tools/convert/` | `farm.py`, the acceptance test that decides every conversion (used by `tools/claude_convert.py`), and `capture.sh`; the rest of the October model farm is in the tag `archive-2026-12` |
| `tools/abi/` | calling-convention tools ([target convention](docs/C_CALLING_CONVENTION.md)) |
| `symbols/db/` | one record per discovered symbol: meaning, evidence, how to reproduce it |
| `tools/verify/` | the checks: lockstep, suite, oracle, coverage, the `check_*` static sweeps, route tools (split_route, battle_index) |
| `tools/traces/` | data only: recorded gameplay routes, keyed to the game's own frame counter, scenarios, coverage profiles |
| `docs/` | [process and decisions](docs/PROCESS.md), [workflows](docs/workflows/), [plans and reviews](docs/reviews/) |

## How changes are checked

Every readable function is compared with its lifted original on real recorded game
states and random inputs (`cport/host` difftest). The whole port is then replayed beside
the original on every recorded route, comparing palette, VRAM and OAM at each checkpoint
(lockstep), and a CPU oracle compares functions directly. The test tools need your own
GBA BIOS dump at `roms/gba_bios.bin` (git ignores `roms/`) and the `mgba_run` harness,
built with `make -C tools` (needs `libmgba-dev`). Their paths are in `tools/paths.env`.

## Legal

This repository contains no ROM, BIOS or game assets beyond what the bn6f disassembly
already publishes. Mega Man Battle Network is a trademark of Capcom; this is an
unofficial fan project.
