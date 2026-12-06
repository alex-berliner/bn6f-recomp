#!/usr/bin/env python3
"""tools/submenu_state_writes.py ROOTS [STOP] [CLOSURE_OUT]: every store to [r5,#2] / [r5,#3] (sSubmenu+2 / +3 when r5 =
sSubmenu) in the code reachable from the functions ROOTS (comma-separated names), following bl/b targets and the code words
of each function's literal pool and jump tables. Prints function, address, the store, and the stored value when a
mov rX,#imm sets the register earlier in the same function ("?" otherwise: read those). STOP: names not to enter;
CLOSURE_OUT: file to write the reached function names to. Used by docs/reviews/never-run-roots.md ("Comm screens3
sub-states 0x10+"), e.g.
  python3 tools/submenu_state_writes.py battle_initScene_8129248,dispatchBattleState_81292A8,menu_screens3Dispatch,sub_8129F04"""
import re, subprocess, sys, bisect
ELF = 'bn6f/bn6f.elf'
dis = subprocess.run(['arm-none-eabi-objdump', '-d', '-M', 'force-thumb', '--start-address=0x08000000',
                      '--stop-address=0x08150000', ELF], capture_output=True, text=True).stdout.split('\n')
syms = {}
for l in subprocess.run(['arm-none-eabi-nm', '-n', ELF], capture_output=True, text=True).stdout.split('\n'):
    p = l.split()
    if len(p) == 3 and p[1] in 'tT' and 0x08000000 <= int(p[0], 16) < 0x08150000:
        if not re.match(r'(loc|locret|off|byte|dword|word|jt|unk)_|.*JumpTable', p[2]):
            syms[int(p[0], 16)] = p[2]
starts = sorted(syms)
def fn_of(a):
    i = bisect.bisect_right(starts, a) - 1
    return starts[i] if i >= 0 else None
ins = {}      # addr -> text
for l in dis:
    m = re.match(r'\s*([0-9a-f]+):\t(\S+(?: \S+)?)\s+\t(.*)$', l)
    if m: ins[int(m.group(1), 16)] = (m.group(2), m.group(3))
by_fn = {}
for a in sorted(ins):
    by_fn.setdefault(fn_of(a), []).append(a)
def succ(f):
    out = set()
    for a in by_fn.get(f, []):
        raw, t = ins[a]
        m = re.match(r'(bl|b|b\w\w(?:\.n)?|b\.n|b\.w)\s+([0-9a-f]+)', t)
        if m and m.group(1).startswith('b'):
            tgt = int(m.group(2), 16); g = fn_of(tgt)
            if g is not None and g != f: out.add(g)
        m = re.match(r'\.word\s+0x([0-9a-f]+)', t)
        if m:
            w = int(m.group(1), 16)
            if 0x08000000 <= w < 0x08150000 and w & 1:
                g = fn_of(w & ~1)
                if g is not None and g != f and (w & ~1) == g: out.add(g)
            elif 0x08000000 <= w < 0x08150000:      # pointer to a jump table: follow its code words
                k = w
                while k in ins and ins[k][1].startswith('.word'):
                    v = int(ins[k][1].split('0x')[1], 16) if '0x' in ins[k][1] else 0
                    if not (0x08000000 <= v < 0x08150000 and v & 1): break
                    g = fn_of(v & ~1)
                    if g is not None and g != f: out.add(g)
                    k += 4
    return out
roots = [s for s, n in syms.items() if n in sys.argv[1].split(',')]
seen, todo = set(), list(roots)
stop = set(n for n in sys.argv[2].split(',') if n) if len(sys.argv) > 2 else set()
while todo:
    f = todo.pop()
    if f in seen or syms.get(f) in stop: continue
    seen.add(f); todo += list(succ(f))
for f in sorted(seen):
    last = {}
    for a in by_fn.get(f, []):
        t = ins[a][1]
        m = re.match(r'movs?\s+(r\d), #(\d+)', t)
        if m: last[m.group(1)] = int(m.group(2))
        m = re.match(r'(strb|strh|str)\s+(r\d), \[r5, #([23])\]', t)
        if m:
            print(f'{syms[f]}\t{a:#x}\t{m.group(1)} +{m.group(3)}\t{last.get(m.group(2), "?")}')
print(f"# {len(seen)} functions", file=sys.stderr)
if len(sys.argv) > 3: open(sys.argv[3], "w").write("\n".join(syms[f] for f in sorted(seen)))
