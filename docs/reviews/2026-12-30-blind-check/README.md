# Blind check of installed functions, 2026-12-30

Question (problem 6 of `../2026-12-30-audit.md`): how often is an installed idiomatic function wrong although it passes every test?
An Opus agent read the assembly of random functions first and wrote down what it does, then compared the C line by line, at commit
50b4346fe. Sample: `sample.py` (seed 20261230, 10,231 functions), `list.tsv`; notes per function: `notes.md`.

| | Functions | Wrong behavior | False name or comment | Awkward | Fine |
|---|---|---|---|---|---|
| run by a route or scenario | 25 | 0 | 5 | 10 | 10 |
| run by none | 25 | 0 | 4 | 11 | 10 |

No wrong behavior in 50 (95% interval 0 to 7.1%). It does not show that the rate is zero. Limits: the function names were visible in the
assembly, and of the callees mainly the order of the arguments was checked, not their bodies. The other 50 of the list are kept for
a second reading when conversion ends.

To repair, with candidates found by text search (not verified one by one):

1. `AIAttackVars.HitElement` and `AttackElement` are the attack step and its init flag: byte 0 indexes the dispatcher's jump table.
   175 parts use the name. Rename the field once, after the stored rewrites are installed (they are matched by text).
2. Comments that claim a result the adapter does not set: 466 parts.
3. Constants that are defined and never used: 459 parts.
4. Comments that describe an interface from before a later pass ("u32 address", "passes a number"): 38 parts.
5. The nine false names and comments of the sample itself: `notes.md`.

2 to 4 go into the style rules of plan step 13.

Done 2026-12-31: 1 to 5, by `tools/style_rules.py` and by hand (step 13 of `../2026-12-07-project-assessment.md` has the counts and what is left).
