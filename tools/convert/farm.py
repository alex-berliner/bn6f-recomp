#!/usr/bin/env python3
"""The conversion test's pieces: the prompt texts, finding a function's assembly and
lifted C, its register contract, and the acceptance test of a candidate.
tools/claude_convert.py uses them; this file has no command line of its own. (The outside-model
drivers around it are archived: `git checkout archive-2026-12 -- tools/convert tools/wf`.)

A candidate is compiled into a shared library and checked by
cport/build-host/difftest (candidate mode) against the lifted function, which
the lockstep tests tie to the original:
  - on the original's own calls captured by `./wf capture` (DIR/FUNC),
  - on random inputs.
"""
import atexit
import functools
import glob, json, os, re, subprocess, sys, tempfile, threading

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import gamepaths  # noqa: E402  # tools/gamepaths.py: the game profile (tools/paths.env)

HOST = os.path.join(ROOT, "cport")
DIFFTEST = os.path.join(HOST, "build-host", "difftest")
# -Bsymbolic: the test program exports the installed functions (-rdynamic), and without it a typed function of the candidate
# that is not static would be the installed one of that name: the test would run the old body behind the new adapter.
# candidate.dynlist: but the g_flat_* settings of cpu.h are the program's. With its own copies a candidate crashed on a store
# through a null or wild pointer in a captured call, which the game makes and the lifted original's run drops (2026-12-22).
CFLAGS = ["-m32", "-O1", "-fPIC", "-shared",
          f"-Wl,-Bsymbolic,--dynamic-list={os.path.join(ROOT, 'tools', 'convert', 'candidate.dynlist')}",
          "-DTARGET_FLAT", "-DDIFFTEST", f"-I{HOST}/include", f"-I{HOST}/host",
          "-fno-strict-aliasing", "-Werror=implicit-function-declaration", "-Werror=return-type",  # no -w: it silenced these too
          "-Werror=int-conversion", "-Werror=incompatible-pointer-types"]

# The typed prompt. Its version goes into every logged round with its hash;
# the one before it (typed-1) is in the archive tag: tools/convert/bench/prompt_typed1.py.
#   typed-2 (2026-10-10, docs/reviews/2026-10-10-benchmark.md): the callees' typed wrappers are generated
#     (the prompt lists them, the test adds them to the code); helpers are only for calls through an address
#     and BIOS calls, and the tool notes them; every check runs and the report lists every problem; a repair
#     (and the next model) starts from the best attempt so far, with a one-line history; the rules say how
#     names, signed loads, ST* and file-scope initializers work.
#     2026-10-12, same version: a wrapper returns only what its callee returns to this function (the
#     callee's contract outputs that the original reads after the call), as the commit gate's leftover lint
#     (tools/abi/leftovers.py --deep) allows; the test runs that lint too (69 typed candidates had been taken
#     out at install for wrappers that copied back everything the callee can leave).
PROMPT_VERSION = "typed-2"
FILL_CALLS = os.environ.get("FARM_FILL", "1") == "1"      # the test's filled-in calls (_difftest); FARM_FILL=0: without them

SYSTEM = (
    "You convert functions of the Game Boy Advance game Mega Man Battle Network 6 from machine-"
    "translated C into clear, idiomatic, readable C for a source port. Your version is compiled and "
    "tested automatically against the original on real game states, so it must behave exactly the same: "
    "same memory writes, same results in the same registers. Write it the way a careful human porter "
    "would: meaningful names, structured control flow, short comments that say what the code does in "
    "game terms.")

CONVENTIONS = r"""
## Conventions of the readable port (cport/include/game.h, cpu.h, docs/C_CALLING_CONVENTION.md)
- The game code is ordinary typed C. Guest registers (the u32 lvalues R0..R12, SP, LR) and flags
  appear in only three places, and an automatic check rejects them anywhere else:
  1. the entry point `Next NAME(void)`, which must be a THIN ADAPTER: read the arguments from
     registers, make ONE call of a typed function defined in your code, write its results to the
     output registers (and flags, if "outputs" lists them), `RETURN_TO_CALLER();`. No if/for/while/
     switch/?:, no memory access, no GUEST_CALL in it, at most 8 statements.
  2. the generated wrappers of the game functions it calls, listed with the function below:
     `call_NAME(...)` sets NAME's argument registers from its parameters, runs NAME and returns
     what it returns to this function: nothing, R0 as a u32, or a struct of those registers and
     flags (.r0, .r1, ..., .z and .n for the N/Z flags, .c, .v). The tool adds them to your code:
     call them, do not define them, and do not write your own helpers for these functions.
  3. a small helper for a call no wrapper covers: through a code address (`mov lr, pc; bx rN`, a
     jump table) with `GUEST_CALL_ADDR(address);`, or a BIOS call (`svc N`) with `swi_call(N);`.
     It sets R0.. from its parameters, makes that one call and returns R0 or a flag (ZERO_FLAG(),
     CARRY_FLAG(), ...); the tool marks such a helper as register form. GUEST_CALL takes only a
     function name; nothing else exists (no GUEST_CALL_INDIRECT, _PTR or _DISPATCH, no tail-call macro).
  Any other register use needs a `/* register form: <why> */` note that really rules C out (e.g.
  a stack buffer whose guest address is passed to a callee: `SP -= N; ... SP += N;`).
- The typed function takes the arguments as parameters with real types and names and returns the
  result (a struct or pointer out-parameter if there are several). An output register the original
  leaves unchanged on some path is passed in and returned unchanged on that path.
- Arguments arrive in the registers listed under "inputs"; results go in those under "outputs".
  Registers listed under "clobbers" are free; every other register must end exactly as the
  original leaves it (a typed function never touches them, so this is automatic). The same goes
  for an output the original only leaves behind from a callee (e.g. r2/r3 after a fill): the
  wrapper's call already left it there, so do not pass registers through structs or return
  values; the adapter writes only results the typed function computes.
- Guest memory (GBA addresses as u32): LD8/LD16/LD32(addr); signed loads (the original's ldrsb/
  ldrsh) LDS8/LDS16(addr); stores ST8/ST16/ST32(addr, value), which are statements, not
  expressions. Types: u8 u16 u32 s8 s16 s32 bool.
- Names: every label of the disassembly is a macro A_LABEL holding its address (A_eScreenFade,
  A_off_8006040; the bare label is not defined), struct field offsets are oStruct_Field
  (oBattleObject_Alliance, oToolkit_BattleStatePtr), and assembler constants keep their names. Use
  them where the assembly does. They are plain integers: there are no struct types or game
  variables to declare. File-scope initializers must be constants (numbers and these macros); read
  memory inside a function.
- Condition flags: if "outputs" lists nz, c or v, callers branch on them right after the call.
  The adapter sets them from the typed function's result, as the original's last flag-setting
  instruction does: `SET_FLAGS_NZ(x)` (MOV/AND/TST/... with result x), `SET_FLAGS_CMP(a, b)` (CMP
  a, b or SUBS a - b), `SET_FLAGS_ADD(a, b)` (ADDS/CMN). If that differs per path, return what the
  adapter needs (e.g. the compared value) so it can set them without branching.
  If c and v come from a compare on one path and stay as they were at entry (or as a callee left them) on
  another, that is no reason for a register form: treat them as values. The adapter passes `CARRY_FLAG()` and
  `OVERFLOW_FLAG()` in as bools, each path of the typed function fills `carry` and `overflow` of its result
  struct (the values passed in, a wrapper's .c and .v, or for a - b on u32: `a >= b` and
  `(((a ^ b) & (a ^ (a - b))) >> 31) != 0`), and the adapter ends with
  `SET_FLAGS_NZ(r.value); cpu.c = r.carry; cpu.v = r.overflow;`.
- The original's push/pop of saved registers need not be reproduced.
- Write readable C: named local variables, if/else and loops instead of goto, no copies of the
  machine-translated style (no nz/c/v locals, no SUBS()/COND_ macros, no L_xxxxxxxx labels, no
  SAVE/LOAD/CALL_DIRECT), cpu.c and cpu.v only in the adapter as shown above, never elsewhere.

## Example (another function of the game, already converted)
```c
/* Queue one OAM entry unless the pool is full or the gate flag is set.
 * Returns 0xFF if it was queued, else attr01 unchanged (the original leaves r0 alone). */
static u32 queue_oam_entry(u32 attr01, u32 attr2, u32 layer, s32 position) {
    if ((s32)LD32(SPRITE_COUNT) >= POOL_SLOTS)
        return attr01;
    if (!call_TestEventFlag(0x1234).z)        /* TestEventFlag: Z clear when the flag is set */
        return attr01;
    link_entry(attr01, attr2, layer, position);
    return 0xFF;
}

/* sub_30068E8(r0 = attr01, r1 = attr2, r2 = layer, r3 = list position) -> r0 */
Next sub_30068E8(void) {
    R0 = queue_oam_entry(R0, R1, R2, (s32)R3);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
```
"""

TEMPLATE = """{conventions}
## Function to convert: {name} (at {addr:#010x})
Register contract (from the lifter's analysis of every caller):
{contract}

{callees}Original assembly (bn6f disassembly):
```
{asm}
```

Machine-translated C currently used (exact, but unreadable):
```c
{lifted}
```

Reply with one ```c code block containing the typed function(s), any helpers for calls through an
address or BIOS calls, and the thin adapter `Next {name}(void)` (plus enums or #defines it needs).
No #include lines, nothing outside the block.
"""

# {callees}: the section CALLEES fills (empty when the function calls no other); {whose}: whose code it is;
# {history}: HISTORY or nothing
CALLEES = """Functions it calls, as generated typed wrappers (the tool adds them; r10 stays as on entry):
```c
{declarations}
```

"""

REPAIR = """The best attempt so far, {whose}, failed the automatic checks. Every problem they found:
```
{failure}
```
That code was:
```c
{code}
```
{history}Fix every problem listed (compile errors, differences from the original's behaviour, register use
the conventions do not allow) and reply with the corrected complete code in one ```c block. Remember: same
memory writes, same output registers, flags as listed in "outputs", untouched registers unchanged."""

HISTORY = "Earlier attempts, best first: {attempts}.\n"


def find_asm(name):
    for path in glob.glob(os.path.join(ROOT, "bn6f", "asm", "*.s")):
        text = open(path).read()
        m = re.search(rf"^{re.escape(name)}::?\s*(?://.*)?$", text, re.M)   # labels may carry `// () -> u32?`
        if not m:
            continue
        end = re.search(rf"^\s*(?:thumb|arm)_func_end {re.escape(name)}\b.*$", text[m.start():], re.M)
        body = text[m.start(): m.start() + (end.end() if end else 3000)]
        return body.strip()
    return None


@functools.lru_cache(maxsize=256)
def _lifted_index(path, _mtime):
    """NAME -> (text, address) of every unit in one lifted file (read again only when a lift rewrote it)."""
    text, out = open(path).read(), {}
    for m in re.finditer(r"^/\* (\w+): ([0-9A-F]{8})-", text, re.M):
        end = text.find("#undef LOAD", m.start())
        out.setdefault(m[1], (text[m.start(): end + len("#undef LOAD")], int(m[2], 16)))
    return out


def find_lifted(name):
    for path in glob.glob(os.path.join(HOST, "src", "lifted", "*.c")):
        found = _lifted_index(path, os.stat(path).st_mtime_ns).get(name)
        if found:
            return found
    return None, None


def contract_of(lifted):
    fields = {}
    for key in ("inputs", "outputs", "clobbers", "preserved"):
        m = re.search(rf"\*\s+{key}[^:]*:\s*([^\n*]*)", lifted)
        fields[key] = (m.group(1).split() if m else [])
        fields[key] = [x for x in fields[key] if x != "-"]
    head = re.search(r"/\* (\w+): [0-9A-F]{8}-", lifted)
    if head and not os.environ.get("FARM_LIFTED_OUTPUTS"):     # the outputs no caller reads are free (2026-12-22)
        import contract_outputs
        free = contract_outputs.unread(head[1], set(fields["outputs"]), set(fields["preserved"]))
        fields["outputs"] = [x for x in fields["outputs"] if x not in free]
        fields["clobbers"] += sorted(free)
    return fields


def compare_args(contract):
    regs = [f"r{i}" for i in range(13) if f"r{i}" not in contract["clobbers"]]
    flags = [f for f in ("nz", "c", "v") if f in contract["outputs"]]
    return regs, flags


def extract_code(reply):
    """The reply's C: every ```c / ```cpp / ``` block, in order (models sometimes split helpers
    and the entry point), each once; #include lines dropped."""
    blocks = re.findall(r"```(?:c|C|cpp|c\+\+|h)?[ \t]*\n(.*?)```", reply, re.S)
    blocks = [b for i, b in enumerate(blocks) if b.strip() and not any(b in other for j, other in enumerate(blocks) if j != i and len(other) > len(b))]
    unique = list(dict.fromkeys(blocks))
    if not unique:
        return None
    code = "\n".join(unique)
    return "\n".join(l for l in code.splitlines() if not l.strip().startswith("#include"))


LIFTED_STYLE = re.compile(r"\b(nz|SUBS|ADDS|COND_\w+|CALL_DIRECT|CALL_LEAF|SAVE|LOAD)\b|L_[0-9A-F]{8}")

# review rules a machine can check (docs/PROCESS.md §2): rejected here so the model fixes them itself
REVIEW_RULES = (
    (re.compile(r"^[ \t]*(#)\s*ifndef\s+\w+\s*\n\s*#\s*define", re.M),
     "struct offsets and constants come from enums taken from bn6f include/structs, not #ifndef fallbacks"),
    (re.compile(r"(\()\s*s16\s*\)\s*LD16\b"),
     "use LDS16 for the original's ldrsh ((s16)LD16 differs at a misaligned address)"),
)


def blank_comments(code):
    """Comments replaced by spaces, newlines kept, so line numbers still match the candidate."""
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), code, flags=re.S)


def input_key(name):
    """What the function was made from: a hash of its original bytes in bn6f.gba (the
    lifted header's address range), or of its assembly when they are not in ROM.
    Renames and lifter changes leave it alone; a change to the original code does not."""
    import hashlib
    lifted, start = find_lifted(name)
    if lifted is not None:
        m = re.match(r"/\* \w+: ([0-9A-F]{8})-([0-9A-F]{8})", lifted)
        lo, hi = (int(m.group(1), 16), int(m.group(2), 16)) if m else (0, 0)
        if 0x08000000 <= lo < hi <= 0x0A000000 and hi - lo < 0x10000:
            with open(gamepaths.ORIG_ROM, "rb") as rom:
                rom.seek(lo - 0x08000000)
                return "rom:" + hashlib.sha1(rom.read(hi - lo)).hexdigest()[:16]
    asm = find_asm(name)
    return "asm:" + hashlib.sha1(asm.encode()).hexdigest()[:16] if asm else None


def review_rule_problems(code):
    """[(line, rule)] for each place the code breaks a review rule."""
    # the line of the rule's token itself (group 1), not of whitespace a match may start in
    return [(code.count("\n", 0, m.start(1)) + 1, rule) for pattern, rule in REVIEW_RULES for m in pattern.finditer(code)]


def register_problems(name, code, workdir, legacy=False):
    """tools/abi/lint.py on the candidate: guest registers only in thin adapters and noted helpers.
    LEGACY: typed-1's advice (hand-written call helpers) at the end of the report."""
    path = os.path.join(workdir, f"{name}.c")
    with open(path, "w") as f:
        f.write(code)
    done = subprocess.run([sys.executable, os.path.join(ROOT, "tools/abi/lint.py"), "--quiet", path],
                          capture_output=True, text=True)
    functions = json.loads(done.stdout)["files"].get(f"{name}.c", [])
    bad = [f for f in functions if f["violation"]]
    if not bad:
        return ""
    lines = ["guest registers used where the conventions do not allow them:"]
    for f in bad:
        kind = "a register body, not a thin adapter" if f["kind"] == "next" else f"a {f['kind']} function"
        where = "; ".join(f"{cat} on lines {', '.join(map(str, sorted(set(ns))))}" for cat, ns in sorted(f["lines"].items()))
        lines.append(f"- {f['name']} (line {f['line']}, {kind}): {where}")
    if legacy:
        lines.append("Move the logic into a typed function; keep `Next` a thin adapter (no branches, memory access or "
                     "GUEST_CALL); put each outside call in a helper with the `register form: calls NAME ...` note.")
    else:
        lines.append("Move the logic into a typed function; keep `Next` a thin adapter (no branches, memory access or "
                     "GUEST_CALL); call game functions through their generated call_NAME wrappers (a call through an "
                     "address or a BIOS call: a one-call helper, which the tool marks); any other register use needs "
                     "a `/* register form: <why> */` note that rules C out.")
    return "\n".join(lines)


# ── the callees' generated wrappers (review 3 Area 4.2: tools write the boilerplate) ─────────────────

_units_cache = {}


def _units():
    """Every lifted function's header (tools/funcindex.py): its range and register contract, for the
    lifted output under HOST (pool.py points HOST at another tree)."""
    if HOST not in _units_cache:
        import funcindex
        _units_cache[HOST] = funcindex.lifted_units(os.path.join(HOST, "src", "lifted"))
    return _units_cache[HOST]


_callees_cache = {}


def callees(name, lifted=None):
    """The game functions NAME's lifted body calls or branches to directly (`bl X`, a tail `b X`), in
    order: every other lifted function its code names, not labels inside it or other entries of it."""
    import funcindex
    if (HOST, name) in _callees_cache:
        return _callees_cache[(HOST, name)]
    if lifted is None:
        lifted, _ = find_lifted(name)
    units = _units()
    own = units.get(name)
    found = []
    for target in funcindex.BRANCH.findall(lifted or ""):
        unit = units.get(target)
        if unit is None or target == name or target in found:
            continue
        if own is not None and own.lo <= unit.lo < own.hi:     # another entry of the same code
            continue
        found.append(target)
    _callees_cache[(HOST, name)] = found
    return found


def callee_wrappers(name, lifted=None):
    """{callee: gen.ContractWrapper}: a typed wrapper of each function NAME calls, from the callee's
    lifted register contract (tools/abi/gen.py contract_wrapper, the generator of the typed calls). It
    returns only what the callee returns to NAME (returned_to): reading anything else after the call is
    a leftover read, which the commit gate refuses."""
    sys.path.insert(0, os.path.join(ROOT, "tools", "abi"))
    import gen
    units = _units()
    wrappers = {}
    for callee in callees(name, lifted):
        outputs = list(units[callee].contract.outputs)
        wrappers[callee] = gen.contract_wrapper(callee, list(units[callee].contract.inputs),
                                                returned_to(name, callee, outputs),
                                                f"generated wrapper: {callee} has no typed C interface yet",
                                                as_struct=[r for r in outputs if re.fullmatch(r"r\d+|nz|c|v", r)]
                                                not in ([], ["r0"]))
    return wrappers


_contracts_cache = {}


def leftover_contracts():
    """tools/abi/leftovers.py's contracts: the lifted headers, and per call site what the original reads
    after each call (build-abi/graph.json); read once per process (the graph is large)."""
    if HOST not in _contracts_cache:
        sys.path.insert(0, os.path.join(ROOT, "tools", "abi"))
        import leftovers
        _contracts_cache[HOST] = leftovers.load_contracts(
            lifted_dir=os.path.join(HOST, "src", "lifted"), lifted_h=os.path.join(HOST, "include", "lifted.h"))
    return _contracts_cache[HOST]


def returned_to(name, callee, outputs):
    """What CALLEE returns to NAME, of its contract's OUTPUTS: those the original NAME reads after its calls
    to CALLEE (the leftover lint's rule: tools/abi/leftovers.py classify), in OUTPUTS' order; all of OUTPUTS
    where the call sites' liveness is not known."""
    contracts = leftover_contracts()
    caller, unit = contracts.of(name), contracts.of(callee)
    if caller is None or unit is None or not contracts.have_graph:
        return outputs
    live = contracts.site_live.get((caller.start, unit.start))
    return outputs if live is None else [reg for reg in outputs if reg in live and reg in unit.outputs]


def callees_section(name, lifted=None):
    """The prompt's list of the wrappers (CALLEES), or nothing when NAME calls no other function."""
    wrappers = callee_wrappers(name, lifted)
    if not wrappers:
        return ""
    return CALLEES.format(declarations="\n".join(w.declaration for w in wrappers.values()))


def _defines(code, function):
    return re.search(rf"^[^\n;(]*\b{re.escape(function)}\s*\([^;{{]*\)\s*\{{", blank_comments(code), re.M) is not None


def wrappers_used(name, code):
    """The definitions of the generated wrappers CODE calls and does not define itself, in one text."""
    bare = blank_comments(code)
    return "".join(w.definition + "\n" for callee, w in callee_wrappers(name).items()
                   if re.search(rf"\bcall_{re.escape(callee)}\s*\(", bare) and not _defines(code, f"call_{callee}"))


# ── register-form notes the tool writes or accepts ──────────────────────────────────────────────────

# a note in other words: "Register-form helper:", "register form -", "REGISTER FORM:" (the lint wants
# `register form:`); a separator is required, so a comment that only mentions register form stays as it is
_NEAR_NOTE = re.compile(r"\bregister[ \t_-]*form(?:[ \t_-]+helper)?[ \t]*(?::|-+|–|—)[ \t]*", re.I)
_ONE_CALL = re.compile(r"\b(GUEST_CALL_ADDR|GUEST_CALL|swi_call)\s*\(\s*([^;]*?)\s*\)\s*;")
_STRUCTURE = re.compile(r"\b(?:if|for|while|switch|goto|do)\b")
_MEMORY = re.compile(r"\b(?:LD|LDS|ST)(?:8|16|32)\s*\(")


def _abi_lint():
    sys.path.insert(0, os.path.join(ROOT, "tools", "abi"))
    import lint
    return lint


_next_cache = {}


def _next_names(lint):
    """The game's `Next` functions (lifted.h), whose direct C call is the lint's next_call."""
    if lint.LIFTED_H not in _next_cache:
        text = open(lint.LIFTED_H).read() if os.path.exists(lint.LIFTED_H) else ""
        _next_cache[lint.LIFTED_H] = set(lint.NEXT_PROTO_RE.findall(text))
    return _next_cache[lint.LIFTED_H]


def note_register_forms(code):
    """CODE with the register-form notes the tool can write itself, on the lines they belong to (line
    numbers stay): a note in other words is put in the lint's words, and a call helper the conventions
    allow (a typed function that only sets R0.. from its values, makes one GUEST_CALL, GUEST_CALL_ADDR
    or swi_call, and returns R0 or a flag: no branches, loops or memory access) gets the note after its
    `{`. Any other register use stays unexplained, for the register check to report."""
    def normal(match):
        text = match.group(0)
        return _NEAR_NOTE.sub(lambda m: "register form: " if m.group(0).lower().strip() != "register form:" else m.group(0), text)
    code = re.sub(r"/\*.*?\*/|//[^\n]*", normal, code, flags=re.S)
    lint = _abi_lint()
    functions = lint.scan_file("candidate.c", code)
    lint.mark_calls(functions, _next_names(lint) | {f.name for f in functions if f.kind == "next"})
    notes = []
    for f in functions:
        if not f.violates() or f.kind != "typed" or set(f.hits) - {"regs", "guest_call", "flags"}:
            continue
        calls = _ONE_CALL.findall(f.text)
        if (len(calls) != 1 or _STRUCTURE.search(f.text) or _MEMORY.search(f.text) or "SET_FLAGS" in f.text
                or f.text.count(";") > 14):
            continue
        kind, target = calls[0]
        why = {"GUEST_CALL": f"calls {target}, which has no typed C interface yet",
               "GUEST_CALL_ADDR": "calls through a guest code address",
               "swi_call": f"a BIOS call (svc {target})"}[kind]
        notes.append((f.body[0] + 1, f" /* register form: {why} (noted by the tool) */"))
    for at, note in sorted(notes, reverse=True):
        code = code[:at] + note + code[at:]
    return code


def without_generated_wrappers(name, code):
    """CODE as the model wrote it: without the generated wrappers finished() put before it (a kept candidate
    shown to a model again, e.g. after a review: the tool adds today's wrappers itself)."""
    code = code.replace("/* generated wrappers of the game functions it calls (tools/abi/gen.py) */\n", "")
    for callee in callees(name):
        c = re.escape(callee)
        code = re.sub(rf"^typedef struct \{{[^}}]*\}} call_{c}_result;\n", "", code, flags=re.M)
        code = re.sub(rf"^/\* register form: generated wrapper: {c} has no typed C interface yet \*/\n"
                      rf"static inline [^\n]*\bcall_{c}\([^)]*\) \{{\n(?:    [^\n]*\n)*?\}}\n\n?", "", code, flags=re.M)
    return code


def finished(name, code):
    """The candidate as it is kept and installed: self-contained, with the generated wrappers it calls
    and the tool's register-form notes."""
    code = note_register_forms(code)
    used = wrappers_used(name, code)
    return (f"/* generated wrappers of the game functions it calls (tools/abi/gen.py) */\n{used}" if used else "") + code


# ── the acceptance test ─────────────────────────────────────────────────────────────────────────────

# the report's sections, as test() writes them (worst first) and section() finds them again
SECTIONS = (
    ("entry", re.compile(r"^the code must define", re.M)),
    ("compile", re.compile(r"^compile errors:", re.M)),
    ("behaviour", re.compile(r"^(?:captured calls|filled-in calls[^:\n]*|random inputs):|^difftest timed out", re.M)),
    ("registers", re.compile(r"^guest registers used where", re.M)),
    ("leftovers", re.compile(r"^leftover reads:", re.M)),
    ("preserves", re.compile(r"^(?:leaves a register or flag changed|reads a register the original has set)", re.M)),
    ("unsafe", re.compile(r"^reads a value nothing has put there:", re.M)),
    ("style", re.compile(r"^the code still uses machine-translated style", re.M)),
    ("review", re.compile(r"^line \d+: (?:struct offsets and constants|use LDS16)", re.M)),
)
# the order typed-1's test stopped at (the first failing check was its whole report)
FIRST_FAILURE_ORDER = ("entry", "style", "review", "registers", "compile", "behaviour", "leftovers", "preserves", "unsafe")


def report_sections(report):
    """{kind: text} of a test report: one section per check that has something to say."""
    starts = sorted((m.start(), kind) for kind, pattern in SECTIONS for m in [pattern.search(report)] if m)
    out = {}
    for i, (at, kind) in enumerate(starts):
        end = starts[i + 1][0] if i + 1 < len(starts) else len(report)
        out[kind] = report[at:end].strip()
    return out


def behaviour_ok(text):
    """Whether a behaviour section says both comparisons passed."""
    lines = text.splitlines()
    captured = next((l for l in lines if l.startswith("captured calls:")), "")
    rand = next((l for l in lines if l.startswith("random inputs:")), "")
    filled = next((l for l in lines if l.startswith("filled-in calls")), " ok ")      # not every function has some
    return " ok " in f" {captured} " and " ok " in f" {filled} " and " ok " in f" {rand} " and "out of domain: nothing was compared" not in text


def first_failure(report):
    """The check typed-1's test would have stopped at (its order: FIRST_FAILURE_ORDER), and its text."""
    sections = report_sections(report)
    for kind in FIRST_FAILURE_ORDER:
        if kind in sections and not (kind == "behaviour" and behaviour_ok(sections[kind])):
            return kind, sections[kind]
    return None, report


_CALLS = re.compile(r"\((\d+) snapshots, (\d+) runs, (\d+) failures, (\d+) out-of-domain\)")


def compared(line):
    """How many calls the difftest's result LINE compared (runs that were not out of domain); 0 for a line that gives no counts.
    `ok` with 0 is no result: no call, or none the original takes."""
    m = _CALLS.search(line)
    return int(m[2]) - int(m[4]) if m else 0


def _calls(text):
    """(runs compared, failures) over the captured and the filled-in calls of a behaviour section."""
    rows = _CALLS.findall(text)
    return sum(int(r[1]) - int(r[3]) for r in rows), sum(int(r[2]) for r in rows)


_TRIALS = re.compile(r"\((\d+) trials, (\d+) failures, (\d+) out-of-domain\)")


def rank(passed, report):
    """How close a tested candidate came, smaller is better (review 3 Area 2, step 4, with every check run):
    passed > behaves the same but breaks a form rule > differs only on random inputs > differs on fewer
    captured calls > compares nothing > does not compile > no entry point; then fewer form problems."""
    if passed:
        return (0, 0.0, 0)
    sections = report_sections(report)
    form = sum(1 for kind in ("registers", "leftovers", "preserves", "unsafe") for line in sections.get(kind, "").splitlines()
               if line.startswith("- ")) \
        + ("style" in sections) + len(re.findall(r"^line \d+: ", sections.get("review", ""), re.M))
    if "entry" in sections:
        return (6, 1.0, form)
    if "compile" in sections:
        return (5, 1.0, form + sections["compile"].count("\nline "))
    text = sections.get("behaviour", "")
    if behaviour_ok(text):
        return (1, 0.0, form)
    (runs, failed), trials = _calls(text), _TRIALS.search(text)
    if failed and runs:
        return (3, failed / runs, form)
    if runs and trials and int(trials[2]):
        return (2, int(trials[2]) / max(1, int(trials[1])), form)
    return (4, 1.0, form)


def verdict(passed, report):
    """The test's outcome in a few words, for a history line."""
    if passed:
        return "passes"
    sections = report_sections(report)
    form = [what for kind, what in (("registers", "the register check"), ("leftovers", "the leftover check"),
                                    ("preserves", "the preserves check"), ("unsafe", "the check for unset values"),
                                    ("style", "lifted style"), ("review", "a review rule")) if kind in sections]
    place, share, _ = rank(passed, report)
    text = sections.get("behaviour", "")
    (runs, failed), trials = _calls(text), _TRIALS.search(text)
    words = {6: "no entry point", 5: f"does not compile ({sections.get('compile', '').count(chr(10) + 'line ') or 1} errors)",
             1: "behaves the same", 4: "compares nothing" if "out of domain" in text else "the difftest failed",
             3: f"differs on {failed} of {runs} captured calls",
             2: f"differs on {trials[2]} of {trials[1]} random inputs" if trials else ""}[place]
    return words + (f"; fails {' and '.join(form)}" if form else "")


def _compile(name, code, workdir, wrappers):
    """(compiled, report): the candidate as a shared library for the difftest, its entry point renamed;
    WRAPPERS: with the generated wrappers it calls (their own lines are named apart in errors)."""
    src = os.path.join(workdir, "cand.c")
    so = os.path.join(workdir, "cand.so")
    # every entry point: a shared body has one adapter per entry (claude_convert.py extra_entries)
    renamed = re.sub(r"^Next\s+(\w+)\s*\(\s*void\s*\)(?=\s*\{)", r"Next cand_\1(void)", code, flags=re.M)
    used = wrappers_used(name, code) if wrappers else ""
    with open(src, "w") as f:   # errors give the candidate's own lines
        f.write('#include "game.h"\n#include "runtime.h"\n'
                + (f'#line 1 "generated wrappers"\n{used}' if used else "")
                + f'#line 1 "{src}"\n' + renamed + "\n")
    cc = subprocess.run(["gcc", *CFLAGS, "-o", so, src], capture_output=True, text=True)
    if not cc.returncode:
        return True, ""
    lines = code.splitlines()
    errs = []
    stderr = cc.stderr.splitlines()
    for i, l in enumerate(stderr):
        where = None          # (the candidate's line, the error)
        m = re.match(re.escape(src) + r":(\d+):\d+: (?:fatal )?error: (.*)", l)
        if m:
            where = int(m.group(1)), m.group(2)
        elif wrappers and re.match(r"\S+\.h:\d+:\d+: (?:fatal )?error: ", l):
            # typed-2: an error inside a header's macro; gcc names the candidate's line in a note after it
            for later in stderr[i + 1:i + 8]:
                note = re.match(re.escape(src) + r":(\d+):\d+: note: (in expansion of macro .*)", later)
                if note:
                    where = int(note.group(1)), f"{l.split(' error: ', 1)[1]} ({note.group(2)})"
                    break
        if where and len(errs) < 8:
            n, message = where
            error = f"line {n}: error: {message}" + (f"\n    {lines[n - 1].strip()}" if 0 < n <= len(lines) else "")
            if not (wrappers and error in errs):     # typed-2: the same error on the same line once
                errs.append(error)
        elif "error" in l and src not in l and len(errs) < 8 and not (wrappers and l in errs):
            errs.append(l)
    return False, "compile errors:\n" + "\n".join(errs)


TOOLKIT_PIN = "r10=0x020093B0"      # A_eToolkit


def pinned_cfg(name, workdir):
    """Path of a difftest.cfg for NAME in WORKDIR: the project's, with r10 pinned to A_eToolkit on NAME's line
    (added when it has none). A function that reads the toolkit as A_eToolkit, and not from a parameter taken
    from r10, is only equal to its original when the original's r10 is that too."""
    src = os.environ.get("DIFFTEST_CFG") or os.path.join(HOST, "host", "difftest.cfg")
    lines = open(src).read().splitlines()
    for i, line in enumerate(lines):
        f = line.split()
        if f and f[0] == name and not line.startswith("#"):
            if not any(x.startswith("r10=") for x in f[1:]):
                head, sep, tail = line.partition(" compare=")
                lines[i] = f"{head} {TOOLKIT_PIN}{sep}{tail}"
            break
    else:
        lines.append(f"{name} {TOOLKIT_PIN}")
    path = os.path.join(workdir, "difftest.cfg")
    open(path, "w").write("\n".join(lines) + "\n")
    return path


@functools.lru_cache(maxsize=1)
def handler_inputs():
    """The file of what each function reads from its caller (DIFFTEST_HANDLERS: entry, register mask, flags N/Z 1, C 2,
    V 4), from the lifted contracts; lr and the toolkit in r10 are not compared."""
    path = os.path.join(tempfile.gettempdir(), f"bn6f-handler-inputs-{os.getpid()}.txt")
    with open(path, "w") as f:
        for u in _units().values():
            reads = set(u.contract.inputs)
            mask = sum(1 << n for n in range(13) if n != 10 and f"r{n}" in reads)
            f.write(f"{u.lo:x} {mask:x} {('nz' in reads) + 2 * ('c' in reads) + 4 * ('v' in reads):x}\n")
    atexit.register(lambda: os.path.exists(path) and os.remove(path))
    return path


def _difftest(name, snaps, contract, workdir, code=""):
    """(ok, report): the compiled candidate against the lifted original, on the captured calls, then
    (when they pass) on random inputs. CODE that names A_eToolkit runs with r10 pinned to it (pinned_cfg)."""
    so = os.path.join(workdir, "cand.so")
    regs, flags = compare_args(contract)
    base = [DIFFTEST, "-L", so, "-R", ",".join(regs)] + (["-F", ",".join(flags)] if flags else [])
    env = dict(os.environ, BN6F_ROM=gamepaths.ORIG_ROM, DIFFTEST_HANDLERS=handler_inputs())
    if re.search(r"\b(?:A_)?eToolkit\b", code):
        env["DIFFTEST_CFG"] = pinned_cfg(name, workdir)
    reports = []
    ok = True
    if not os.path.isdir(snaps):
        raise FileNotFoundError(f"no snapshot folder {snaps}")
    runs = [["-S", os.path.join(snaps, name)], ["-n", "300"]]
    if FILL_CALLS:      # the branches and field values the captured calls never vary (tools/synth_calls.py fill)
        import synth_calls
        if more := synth_calls.filled(name):
            runs.insert(1, ["-S", str(more)])
    for k, extra in enumerate(runs):
        r = subprocess.run(base + extra + [name], capture_output=True, text=True, cwd=HOST, env=env, timeout=900)
        line = (r.stdout.strip().splitlines() or [""])[-1]
        diag = "\n".join(r.stderr.strip().splitlines()[:12])
        kind = "random inputs" if extra[0] == "-n" else "filled-in calls (the captured ones with other values, to reach " \
            "every branch; registers the original does not read hold 0xA5......)" if k else "captured calls"
        reports.append(f"{kind}: {line}\n{diag}".strip())
        if r.returncode != 0 or " ok " not in f" {line} ":
            ok = False
            break
        if not k and not compared(line):
            ok = False
            reports.append("every captured call was out of domain: nothing was compared")
            break
    return ok, "\n".join(reports)


def leftover_problems(name, code):
    """tools/abi/leftovers.py --deep, the commit gate's lint, on the candidate as it would be installed (the
    tool's notes and the generated wrappers it calls, in NAME's part): the reads of a register or flag that
    a callee leaves but does not return to NAME. The report's line numbers are the candidate's."""
    sys.path.insert(0, os.path.join(ROOT, "tools", "abi"))
    import leftovers
    import tempfile
    noted = note_register_forms(code)
    used = wrappers_used(name, noted)
    head = f"/* ── {name} ── */\n" + used
    with tempfile.NamedTemporaryFile("w", suffix=".c", dir=None, delete=False) as f:
        f.write(head + noted)
    try:
        sites = [s for s in leftovers.scan([f.name], leftover_contracts(), deep=True)
                 if not s.noted and s.kind != "zflag"]
    finally:
        os.unlink(f.name)
    if not sites:
        return ""
    offset = head.count("\n")
    lines = noted.splitlines()
    why = {"contract": "never returns it", "site": "does not return it to this function: the original never "
           "reads it after this call", "passed": "does not return it, and it is passed on into the next call"}
    out = ["leftover reads: after a call the code reads a register or flag the callee leaves but does not return "
           "(tools/abi/leftovers.py --deep, the commit gate's check):"]
    for s in sites:
        line = s.line - offset
        where = (f"line {line}: {lines[line - 1].strip()}" if 0 < line <= len(lines)
                 else f"in the generated wrapper call_{s.callee}")
        out.append(f"- {where}\n    reads {s.reg} after {s.callee}, which {why.get(s.kind, s.kind)}")
    out.append("Read only what each call returns (its wrapper's result); where the original really relies on a "
               "callee leaving a register, say so: /* register form: relies on F leaving rN */.")
    return "\n".join(out)


_preserves_state = {}
_preserves_lock = threading.Lock()


def preserves_problems(name, code):
    """tools/abi/preserves.py on the candidate, as the commit gate runs it: a readable function may leave
    changed only what the original may leave changed, so r4-r7 (a push/pop pair in the original), any
    register it never writes, and the v flag must come back as they went in. The candidate is checked as it
    would be installed (the tool's notes and the generated wrappers it calls); the report's line numbers are
    the candidate's. The same run finds stale reads (tools/abi/stale_regs.py): a register read as the caller left
    it where the original had set it. Callees are read from their lifted headers (the gate also knows readable callees, so it
    can only report less). An analysis that fails to run reports nothing."""
    sys.path.insert(0, os.path.join(ROOT, "tools", "abi"))
    import leftovers
    import preserves
    import tempfile
    noted = note_register_forms(code)
    used = wrappers_used(name, noted)
    head = f"/* ── {name} ── */\n" + used
    with tempfile.NamedTemporaryFile("w", suffix=".c", dir=None, delete=False) as f:
        f.write(head + noted)
    try:
        with _preserves_lock:   # the Originals are shared (scan switches their mode), the parse is not
            if "orig" not in _preserves_state:
                contracts = leftover_contracts()
                _preserves_state["orig"] = preserves.Originals(contracts, leftovers.DEFAULT_GRAPH)
            an = preserves.Analyzer(preserves.Source([f.name]), _preserves_state["orig"])
            violations, stale = preserves.scan_both(an, {name})
            found = [v for v in violations if v.function == name]
    except Exception:
        return ""
    finally:
        os.unlink(f.name)
    if not found and not stale:
        return ""
    offset = head.count("\n")
    lines = noted.splitlines()

    def at(number):
        line = number - offset
        return f"line {line}: {lines[line - 1].strip()}" if 0 < line <= len(lines) else f"in a generated wrapper (line {number})"
    reads = ["reads a register the original has set itself and this code has not (tools/abi/stale_regs.py, the commit "
             "gate's check; the captured calls can pass by luck):",
             *(f"- {r.reg} at {at(r.line)}: {preserves.stale_regs.message(r)}" for r in stale)] if stale else []
    if not found:
        return "\n".join(reads)
    out = ["leaves a register or flag changed that the original returns unchanged (tools/abi/preserves.py, the "
           "commit gate's check):"]
    for v in found:
        out.append(f"- {v.reg} may be left changed ({v.why}); changed at {at(v.line)}")
    out.append("Restore it before returning, as the original does: save it in a local at entry and write it back "
               "on every return path, or keep the code from writing the register or flag at all (the typed "
               "function's locals do not touch guest registers).")
    if any(v.reg in ("nz", "c", "v") for v in found):
        out.append("SET_FLAGS_CMP and SET_FLAGS_ADD write N, Z, C and V together. When the original leaves one of them as "
                   "it was (a shift, `mov` and the logic instructions never write V), set only the ones it writes, in the "
                   "adapter: `SET_FLAGS_NZ(result); cpu.c = carry;`.")
    return "\n".join(out + reads)


IWRAM_TEXT = range(0x03005B00, 0x03005B00 + 0x1ED4)    # tools/lifter/emit.py: the routines the original copies to IWRAM
_iwram_labels = {}


def iwram_tables():
    """Labels of the data between those routines (bn6f_syms.h's A_NAME in IWRAM_TEXT that is no function): the port never
    copies them, so C reads them in the ROM image, IWRAM_ROM(A_NAME)."""
    if not _iwram_labels:
        functions = set(_units())
        with open(os.path.join(ROOT, "cport", "include", "bn6f_syms.h")) as f:
            for m in re.finditer(r"^#define A_(\w+) (0x[0-9A-Fa-f]+)u?\b", f.read(), re.M):
                if int(m[2], 16) in IWRAM_TEXT and m[1] not in functions:
                    _iwram_labels["A_" + m[1]] = int(m[2], 16)
    return _iwram_labels


_port_iwram = set()


def port_iwram():
    """The symbols (A_NAME) in the IWRAM the port uses itself (cport/gba.ld): its own code, the interrupt entry and the C
    stack, where the original has the mixer and the routines it copies there."""
    if not _port_iwram:
        with open(os.path.join(ROOT, "cport", "include", "bn6f_syms.h")) as f:
            _port_iwram.update(m[1] for m in re.finditer(r"^#define (A_\w+) (0x[0-9A-Fa-f]+)u?\b", f.read(), re.M)
                               if 0x03005700 <= int(m[2], 16) < 0x030079D0)
    return _port_iwram


BELOW_SP = re.compile(r"\b(?:SP|\w*sp|stack(?:_?ptr|_top)?)\s*-\s*\w+")
BELOW_SP_REVIEWED = {"object_getNextPanelCoordsTowardDiagonalPlayer_80DCA38": "only reads a word its original reads uninitialized"}


def uses_memory_below_sp(name, bare):
    """The places where NAME's C (without comments) uses memory below SP and lowers SP nowhere."""
    if name in BELOW_SP_REVIEWED or re.search(r"\bSP\s*(?:-=|=[^=])", bare):
        return []
    return list(BELOW_SP.finditer(bare))


def unsafe_reads(name, code):
    """What the behaviour test cannot see, because it needs an interrupt or the right caller, on conversions:
    - memory below SP used without lowering SP: an interrupt handler pushes there (shellSortByKey: its scratch entry was
      overwritten now and then, 4 routes of the suite);
    - r0-r3 taken from the result of a callee that only saves and restores them: what comes back is whatever the caller had
      left there (custMenu_matchChipComboPattern, batch 417). tools/abi/stale_regs.py has r4-r11;
    - a table among the IWRAM routines read at its IWRAM address: the test's memory comes from the original, which has
      the table there; the port has its stack there (t1_dispatchJumpTable passed and broke all 123 routes);
    - the copy of a routine to IWRAM: it overwrites the port's own code there (m4aSoundInit, every route)."""
    out = []
    bare = blank_comments(code)
    for m in re.finditer(r"\bA_\w+", bare):
        if m[0] in iwram_tables() and not re.search(r"\bIWRAM_ROM\s*\(\s*$", bare[:m.start()]):
            out.append(f"- line {bare.count(chr(10), 0, m.start()) + 1}: {m[0]} is a table between the routines the original copies "
                       f"to IWRAM. The port does not copy them: read it as `IWRAM_ROM({m[0]})`, as the lifted C does")
    for m in re.finditer(r"\b(A_\w+)(?!\w)(?!\s*[+|]\s*1\b)", bare):         # a call to a routine there has its Thumb bit set
        if m[1] in port_iwram() and m[1] not in iwram_tables():
            out.append(f"- line {bare.count(chr(10), 0, m.start()) + 1}: {m[1]} lies in 0x03005700-0x030079D0, where the original "
                       "has the routines it copies to IWRAM. The port runs them from C and has its own code and its stack there: "
                       "leave the copy out, or read the data in the ROM image (`IWRAM_ROM(...)`)")
    tables = {v: k for k, v in iwram_tables().items()}
    for m in re.finditer(r"\b0x0?300[0-9A-Fa-f]{4}(?=[uU]?\b)", bare):      # the same table by its number
        if int(m[0], 16) in tables and not re.search(r"\bIWRAM_ROM\s*\(\s*$", bare[:m.start()]):
            out.append(f"- line {bare.count(chr(10), 0, m.start()) + 1}: {m[0]} is {tables[int(m[0], 16)]}, a table between the routines "
                       f"the original copies to IWRAM. The port does not copy them: read it as `IWRAM_ROM({tables[int(m[0], 16)]})`")
    for m in uses_memory_below_sp(name, bare)[:3]:
        out.append(f"- line {bare.count(chr(10), 0, m.start()) + 1}: `{m[0]}` is below the stack pointer, where an interrupt "
                   "writes at any time. In the adapter lower SP over the call (`SP -= n; ...; SP += n;`), or drop the "
                   "scratch word: a push of lr or of a saved register need not be reproduced")
    wrappers = callee_wrappers(name)
    for w in wrappers.values():
        lifted = find_lifted(w.name)[0]
        kept = set(contract_of(lifted).get("preserved", ())) if lifted else set()
        sets = set(re.findall(r"\bR(\d+) =", w.definition))
        fields = re.search(r"typedef struct \{([^}]*)\} (\w+);", w.definition)
        if not fields:
            continue
        for r in "123":
            if f"r{r}" not in kept or r in sets or not re.search(rf"\br{r}\b", fields[1]):
                continue
            used = re.search(rf"\bcall_{w.name}\([^;{{}}]*\)\.r{r}\b", bare) or any(
                re.search(rf"\b{v[1]}\.r{r}\b", bare) for v in re.finditer(rf"\b{fields[2]}\s+(\w+)\b", bare))
            if used:
                out.append(f"- `call_{w.name}(...).r{r}`: {w.name} saves r{r} and restores it, so this is what your own code "
                           f"left in the register, not a result. Use the value the assembly has in r{r} at that call")
    return "\n".join(["reads a value nothing has put there:", *out]) if out else ""


def test(name, code, snaps, contract, workdir, check_registers=True, legacy=False, leftovers=False):
    """(ok, report): the acceptance test of a candidate. Every check runs and the report lists every
    problem, worst first (review 3 Area 3 step 3): the entry point, compile errors, behaviour (the
    difftest on the captured calls, then on random inputs: whenever the code compiles), the register
    check (CHECK_REGISTERS=False skips it: register-form prompts and candidates written before it), lifted
    style, the review rules. The code is checked with the tool's register-form notes (note_register_forms)
    and compiled with the generated wrappers it calls (callee_wrappers).
    LEFTOVERS: also the commit gate's leftover lint (leftover_problems; the farm asks for it, so what it
    accepts can be installed; the benchmark's frozen arms do not).
    LEGACY: typed-1's test, for the benchmark's frozen arms: neither of those, and only the first failing
    check in its order (FIRST_FAILURE_ORDER) is run and reported (with LEFTOVERS: the leftover lint last,
    once the rest passes)."""
    sections = {}
    has_entry = re.search(rf"\bNext\s+{re.escape(name)}\s*\(\s*void\s*\)", code) is not None
    if not has_entry:
        sections["entry"] = f"the code must define `Next {name}(void)`"
        if legacy:
            return False, sections["entry"]
    if not legacy:
        code = note_register_forms(code)   # on the same lines: the reports' line numbers stay the candidate's
    # comments may mention the flags ("sets nz"); only code counts
    bare = blank_comments(code)
    lines = code.splitlines()
    style = {m.group(0) for m in LIFTED_STYLE.finditer(bare)}
    if style:
        sections["style"] = "the code still uses machine-translated style: " + ", ".join(sorted(style))[:200]
    rules = review_rule_problems(bare)
    if rules:
        sections["review"] = "\n".join(f"line {line}: {rule}\n    {lines[line - 1].strip() if line <= len(lines) else ''}"
                                       for line, rule in rules)
    registers = register_problems(name, code, workdir, legacy) if check_registers else ""
    if registers:
        sections["registers"] = registers
    if leftovers and not legacy and has_entry:
        reads = leftover_problems(name, code)
        if reads:
            sections["leftovers"] = reads
        kept = preserves_problems(name, code)
        if kept:
            sections["preserves"] = kept
        unsafe = unsafe_reads(name, code)
        if unsafe:
            sections["unsafe"] = unsafe
    if legacy:
        for kind in ("style", "review", "registers"):
            if kind in sections:
                return False, sections[kind]
    compiled, errors = _compile(name, code, workdir, wrappers=not legacy)
    if not compiled:
        sections["compile"] = errors
        if legacy:
            return False, errors
    behaves = False
    if compiled and has_entry:
        behaves, sections["behaviour"] = _difftest(name, snaps, contract, workdir, code)
        if legacy:
            reads = leftover_problems(name, code) if leftovers and behaves else ""
            return (False, reads) if reads else (behaves, sections["behaviour"])
    ok = behaves and not (set(sections) - {"behaviour"})
    order = [kind for kind, _ in SECTIONS]
    return ok, "\n\n".join(sections[kind] for kind in order if kind in sections)
