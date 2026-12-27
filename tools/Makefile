# The test harness binaries (git-ignored, paths from tools/paths.env):
#   make -C tools            both
#   make -C tools mgba_run   build-tools/mgba_run: headless mGBA that replays a route on a ROM and
#                            prints digests, snapshots and profiles (every check runs it)
#   make -C tools record     build-tools/record: plays the original game in a window and records a
#                            route (tools/record.sh)
# Needs libmgba's development files, and SDL2's for record
# (Debian/Ubuntu: sudo apt install libmgba-dev libsdl2-dev).
ROOT := $(abspath $(CURDIR)/..)
include paths.env

CFLAGS ?= -O2
# libmgba's headers lay out struct mCore by its build flags (USE_DEBUGGERS adds 7 function
# pointers before savedataRestore), and they do not include the flags.h the library was built
# with. Without it every field after that block is read at the wrong offset: core->savedataRestore
# called the library's cliDebuggerSystem, and the "success" it returned was the low byte of a
# pointer, which varied with the ROM's path (docs/PROCESS.md, "The handoff save").
MGBA_CFLAGS := -include mgba/flags.h

.PHONY: all mgba_run mgba_check mgba_call record call_effects
all: mgba_run record
mgba_run: $(MGBA_RUN)
mgba_check: $(dir $(MGBA_RUN))mgba_check
mgba_call: $(dir $(MGBA_RUN))mgba_call
record: $(RECORD)
call_effects: $(dir $(MGBA_RUN))call_effects

$(MGBA_RUN): mgba_run.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(MGBA_CFLAGS) -o $@ $< -lmgba

# mgba_run with tools/read_check.h in it (tools/verify/check_reads.py). mgba_run itself stays the same file: its SHA-1 is
# part of the key of the stored replays (tools/verify/lockstep.sh).
$(dir $(MGBA_RUN))mgba_check: mgba_run.c read_check.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(MGBA_CFLAGS) -DREAD_CHECK -o $@ $< -lmgba

# mgba_run that leaves IME as the call's state has it (tools/synth_calls.py)
$(dir $(MGBA_RUN))mgba_call: mgba_run.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(MGBA_CFLAGS) -DCALL_KEEP_IME -o $@ $< -lmgba

# what recorded calls of the original did, for tools/func_claims.py
$(dir $(MGBA_RUN))call_effects: call_effects.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(MGBA_CFLAGS) -o $@ $< -lmgba -lz

$(RECORD): record.c paths.env
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(MGBA_CFLAGS) -DGAME_FRAME_ADDR=$(GAME_FRAME_ADDR)u -o $@ $< -lmgba $$(sdl2-config --cflags --libs)
