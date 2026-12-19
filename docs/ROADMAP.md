# From assembly to idiomatic C: the staged plan

This is the one map of how a function goes from the original assembly to the north star's idiomatic C. Each
stage has an entry test, the tool that does the work, and an exit test. A change to a stage or to the order needs
the user's approval and a line in "Changes" at the end. The process details stay in `docs/PROCESS.md` §4; the
direction is `docs/reviews/2026-12-07-project-assessment.md`.

Written 2026-12-18 because the target kept moving: new rules (struct access, no magic numbers, no `G()` casts,
shared constants, typed data) were added one at a time, and no document showed how they fit together.

## The four levels

`tools/north_star.py` gives every lifted function one level. The C half of the north star is the mean level
divided by 3 (`north_star.pct()`): a level 2 function counts 2/3, an idiomatic one counts 1.

| Level | Name | What it means | Test |
|---|---|---|---|
| 0 | lifted only | Machine-translated C that runs the guest instructions | No readable part in `cport/src/game` |
| 1 | register form | Readable C that still works on the guest registers R0..R12 | Readable, and its `tools/abi/lint.py` kind is not `adapter` |
| 2 | typed | A typed C function plus a thin `Next NAME(void)` adapter that moves registers in and out | lint kind `adapter`, `idiomatic()` false |
| 3 | idiomatic | Level 2, and the part reads like hand-written C: struct fields, typed pointers, named constants, direct calls, no guest registers outside the adapter | `north_star.idiomatic(NAME)` |

`idiomatic()` is two checks in a row:

1. `rewritten()`: the typed functions of the part pass every body criterion (no LD/ST, no bare offsets, no
   magic numbers, no `G()` casts, no register names). A function marked `register form: why` is skipped here.
2. The part's contracts: no call through a `call_` wrapper whose callee has no typed interface
   (`untyped_callees()`), no guest-register use outside the adapter, including in a `register form:` helper
   (`guest_state()`), and no redundant cast (`cast_clean()`).

The loop's idiomatic step checks only 1. A part can pass that step and still sit at level 2.

Numbers now: `python3 tools/north_star.py` (2026-12-18 22:40: lifted only 4,773, register form 202, typed 8,158,
idiomatic 558; at 16:50 idiomatic was 539).

## The stages

Stages 2 and 4 run with no model. Stages 1 and 3 use a model: Codex first while its quota has room, then Haiku,
then Sonnet, one repair round each (the loop's `--codex` ladder). Every batch ends with the full route suite on the spare box before its commit.

### Stage 0. Lift (done)

Every function exists as lifted C. Level 0. Nothing left to do here.

### Stage 1. Typed conversion (model)

- **Entry:** a level 0 or level 1 function that a route executes, with captured calls.
- **Work:** `tools/claude_convert.py` writes a typed function and an adapter (`--new` for level 0, `--retype` for level 1).
- **Exit:** `farm.py`'s test passes (compile, register contract, captured and random calls), then level 2.
- **Callees:** calls to callees that are not typed yet go through generated `call_X` wrappers. Those wrappers
  set and read guest registers. That is expected at this stage.

### Stage 2. Mechanical typing (no model, every batch)

Each pass rewrites what it can prove, with no model:

| Pass | Turns this | Into this |
|---|---|---|
| `tools/struct_pass.py` (`--structs`) | `LD16(obj + oBattleObject_HP)` | `obj->HP` |
| `tools/data_types.py` (header) | `LD32(A_off_X + i * 4)`, scalar and record reads | `off_X[i]`, `byte_X`, `rec.unk_04` |
| `tools/struct_sig.py` (`--struct-sig`) | `u32 obj_addr` + `G(T, obj_addr)` | `T *obj`, every caller updated |
| `tools/dedup_constants.py` (`--constants`) | a part-local copy of a shared constant | the shared name |
| `tools/unwrap.py` (`--unwrap`) | `call_X` over a callee whose adapter is thin | a direct call of the typed function |

**Exit:** none of its own. It shrinks what stages 3 and 4 have to do.

### Stage 3. Body rewrite (model)

- **Entry:** a level 2 part whose remaining blockers are **inside its own typed body**: LD/ST with a struct to
  use, bare offsets, magic numbers, register-named values, casts.
- **Not for:** a part whose only blockers are callee contracts (stage 4). A model cannot fix those from the
  caller's side; it can only mark helpers `register form:`. The loop already skips them:
  `claude_convert.idiomatic_candidates()` takes only parts with `north_star.part_failures()` (body criteria).
- **Work:** `claude_convert.py --idiomatic`, with the places to fix listed in the prompt.
- **Exit:** `rewritten()` is true.

### Stage 4. Contracts, callee first (4a and 4b running, 4c partly built, 4d and 4e not built)

A part reaches level 3 only when every callee has a C-shaped interface. The work goes bottom-up: fix the callee,
then its callers change mechanically. Order: the callees that unblock the most callers first
(`north_star.unlock_counts()`).

What blocks the 2,408 parts where `rewritten()` is true and `idiomatic()` is false (2026-12-18 22:40; at 16:50
it was 2,314: stage 2 keeps finishing bodies, so this group grows until stage 4 catches up):

| Parts | Blocker |
|---|---|
| 2,328 | An untyped callee and guest-register use (usually the same `call_` wrapper) |
| 30 | Guest-register use only (a `register form:` helper, R10) |
| 27 | An untyped callee only |
| 23 | A cast only |

Of the parts blocked by callees, 637 call through a code address (a jump table), and 1,416 are blocked by one
callee alone. There are 1,081 distinct blocking callees, and 908 of them already have a typed part.

The kinds of contract work:

- **4a. Thin adapter (built: `unwrap.py`, every batch).** The callee's adapter is only `R0 = typed(R0, R1)`. The
  caller's wrapper becomes a direct call. Before 4b, `unwrap.py stats` found 0 such wrappers left.
- **4b. Over-wide wrapper results (built 2026-12-18: `unwrap.py` result narrowing).** A generated wrapper returns every register the callee might
  leave: `{ r0, r1, r2, r3, r6, r7, z, n, c, v }` for `object_exitAttackState`, whose typed function returns
  nothing. Narrow each wrapper to the outputs its callers read, checked against `farm.py`'s captures; then
  `unwrap.py` can take it. No model. Now: the struct keeps only the fields the part reads, each a C value, and a
  register the entry's original leaves unchanged no longer blocks (docs/PROCESS.md, "Unchanged registers").
  First run, batch 272 (c285700c2): 124 of 125 parts installed, 200 wrappers gone, 18 parts reached level 3,
  suite 123 of 123 on the first run; the gate took out 1 (a callee that reaches a handler through
  `GUEST_CALL_ADDR`, which unwrap's guest-register check does not see yet). 580 parts were left for later
  batches at 125 a batch (`python3 tools/unwrap.py stats`).
- **4c. Extra register outputs (partly built 2026-12-18: `tools/contract_outputs.py`).** The callee's adapter leaves a second output, for example
  `sub_800FE28` sets `R1 = table` (109 callers are blocked by it). If no caller reads it, drop it. If some do,
  the typed function returns a struct and those callers use the field. Mostly mechanical. contract_outputs.py
  finds what callers read from the assembly; it agrees with the lifted contracts or is more careful, so dropping
  outputs (`unwrap.py --real-outputs`) is off until farm.py's test can leave those registers free.
- **4d. Jump tables (not built).** A dispatcher loads a handler from a table and calls it with registers. Every
  handler in the table needs a typed function first (stage 1 for each; a model for the lifted-only ones). The
  rest is mechanical, per table:
  - **Find:** `tools/data_types.py` declares 918 jump tables (`cport/include/bn6f_data.h`, each checked to hold
    only code addresses); pair each with the dispatchers that index it.
  - **Form, picked by a rule** (sizes: `grep -o "jump table, [0-9]* entries" cport/include/bn6f_data.h`; on
    2026-12-18: 204 tables of 1 to 2 entries, 652 of 3 to 8, 53 of 9 to 32, 9 of 33 or more):
    - 8 entries or fewer (856 tables): a `switch` on the index. Each case calls its handler with that handler's
      own signature, so handlers need not agree.
    - More, and the handlers agree on their inputs: one `typedef` with the union of the inputs (a handler ignores
      a parameter it does not use) and a `const` array of function pointers; the dispatcher calls `table[i](...)`.
    - More, and they do not: a context struct passed by pointer (the object, the vars, the arguments), or
      generated per-entry shims with one signature that call each handler with its own arguments.
  - **Outputs:** the dispatcher returns only what its callers read (`tools/contract_outputs.py`); in a switch each
    case takes what its handler returns, and a handler that returns nothing gives a fixed default.
  - **Checks:** the case order or array order is generated from the ROM words and compared with them; the ROM
    table stays for lifted code (4e retires the adapters later); the route suite checks each batch.
  - **Hard cases:** a table is all or nothing (one untested handler blocks it); tables that point to tables
    (`off_80ED758` holds `off_80ED75C`); byte-offset indexes; tables shared by several dispatchers.
  - **Start:** a pilot on tables whose handlers are all typed and all run by a route (mechanical end to end).
- **4e. Retire adapters (not built; added 2026-12-18, user).** A typed function keeps its `Next NAME(void)`
  adapter (registers in, typed call, registers out) while anything still reaches it through the guest registers:
  lifted code, a `GUEST_CALL` in a register-form wrapper, a jump-table entry, an address taken in data. For each
  adapter, count those register callers and list them. When the count is 0, delete the adapter mechanically, with
  the route suite as the check. The per-adapter list shows which callers to convert next to retire it. No model.
  Until then the north star does not count an adapter against its part, so this step is what removes the
  register layer from the finished port.
- **Exit:** `untyped_callees()` and `guest_state()` are empty, so `idiomatic()` is true. Level 3. The port is
  free of register contracts for a function once 4e has retired its adapter.

### Stage 5. Permanent exceptions

Some code cannot be plain C on any interface: BIOS calls (SWI), reads of the caller's stack, entries into the
middle of a function. These keep a `register form: why` comment for good and stay at level 2. They are listed
and counted; no model call is spent on them.

## Which stage a part goes to

| The part's state | Next stage |
|---|---|
| Level 0 or 1, executed by a route | 1 |
| Level 2, body blockers present (`rewritten()` false) | 2, then 3 for what is left |
| Level 2, `rewritten()` true, callee blockers only | 4, on the callee, not the part |
| Level 2, blocked by a stage 5 exception | none |

## Changes

- 2026-12-18: written. Not yet in the loop (each needs the user's approval):
  - Stage 3 entry rule: skip parts whose exported signature forces a `G()` cast (other files pass a `u32`).
    Parts with callee blockers only are skipped already (see stage 3).
  - Sonnet only for near misses.
  - Stages 4b, 4c and 4d to be built.
- 2026-12-18: 4b built and 4c's analysis built (`unwrap.py`, `tools/contract_outputs.py`). Blocked wrapper rows
  3,078 to 1,996 on a snapshot; 710 parts would change, 18 of them become idiomatic. Check:
  `python3 tools/unwrap.py stats`.
- 2026-12-18 19:45: the loop restarted to load the new `unwrap.py` (the loop process imports it once, at start;
  batch 271 still found 0 parts). Batch 272 was the first run with it (see 4b).
- Open: unwrap's guest-register check should follow `GUEST_CALL_ADDR` handlers (the gate catches these now);
  4c's drop of unread outputs needs farm.py's test to leave them free; 4d not started.
- Next, in order: the stage 3 exported-signature skip (approved with "do recommendation", 2026-12-18, not built
  yet); let `--unwrap` finish the 580 parts (about 5 batches); then 4d on the jump tables that block the most
  parts (637 parts call through a code address), which needs approval.
- 2026-12-18 22:55: stage 4e (retire adapters) added to the plan (user). Not built.
- 2026-12-18 23:10: stage 4d's form rule added (user): a switch for 8 entries or fewer, else a superset typedef,
  a context struct or shims.
