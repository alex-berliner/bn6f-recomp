# Conversion cost pilot (Claude as the model), 2026-12-07

Prompt = farm.SYSTEM + farm.TEMPLATE (conventions, contract, callee wrappers, asm, lifted C), built by pilot/prompt.py exactly as
wf models.first_prompt does. No earlier-attempt handover (the farm's repair-from-best-earlier-attempt start) was used; rejected
candidates were not read. "Lines" = lines of the lifted function body (from `Next NAME` to its closing brace).
Characters are the written prompt/reply text only; my reasoning is not counted (not measurable).

| function | band | lines | farm history | attempts | result | first failing check | prompt chars | reply chars |
|---|---|---|---|---|---|---|---|---|
| QueueWordAlignedGFXTransfer | <=10 | 7 | rejected at review | 1 | pass | - | 7936 | 1726 |
| get_battleObjectExtraVar1 | <=10 | 8 | untried | 1 | pass | - | 8285 | 344 |
| ai_setAIDataUnk18_8089CB0 | <=10 | 7 | untried | 1 | pass | - | 6527 | 357 |
| NPCCommand_remove_transform | 11-30 | 19 | rejected at review | 1 | pass | - | 7328 | 420 |
| sub_8045FC6 | 11-30 | 20 | rejected at review | 1 | pass (weak, see below) | - | 6955 | 509 |
| NPCCommand_set_color_shader | 11-30 | 23 | rejected at review | 1 | pass | - | 7788 | 551 |
| battleObject_clearAIDataUnknown_80E1662 | 11-30 | 18 | untried | 1 | FAIL (harness) | behaviour: captured calls, all 40 out of domain, nothing compared | 7184 | 688 |
| sub_80FDF60 | 31-60 | 33 | rejected at review | 1 | pass | - | 8103 | 584 |
| markBattleObjCurDone_803ABDC | 31-60 | 41 | rejected at review | 1 | pass (1 captured call) | - | 8337 | 752 |
| ply_goto | 31-60 | 46 | rejected at review | 2 | pass on attempt 2 | behaviour: guest memory differs on all 40 captured calls | 8130 + 10666 | 804 + 887 |

Pass counts: <=10 lines 3/3; 11-30 lines 3/4; 31-60 lines 3/3; total 9/10.
Totals over all 11 attempts: 87,239 characters in (repair prompt = first prompt + REPAIR text with report and code), 7,622 characters out.

Notes on the results
- No function in the 10-line band is "untried and large": all picks are small, so the pass rate is an upper bound for the 61+ band.
- battleObject_clearAIDataUnknown_80E1662: the lifted original itself writes to address 0x64 (the AI target pointer is 0 in every captured state; real hardware ignores the write, the host model aborts). Every captured call is out of domain, so the test reports FAIL "nothing was compared"; the random-input stage is never reached. The candidate cannot be fixed from the report; it needs a capture with a non-null target or a test that treats the zero-pointer case as in-domain.
- sub_8045FC6: the prompt shows only the 5-instruction prologue and a `b loc_8045FEE` into code shared with sprite_runAnimationScript (the callee body is not in the prompt). The helper that saves LR/r0-r3 and does GUEST_CALL(loc_8045FEE) passed (6 captured calls compared, all 300 random trials out of domain), but it is a register-form helper that a review would likely reject (rejected before, too).
- markBattleObjCurDone_803ABDC: only 1 captured snapshot; the flag outputs (c, v come from the sound engine) are checked only on that call and 71 in-domain random trials, so the pass is weakly supported.
- ply_goto repair: attempt 1 used the wrapper's returned r0, but sub_814E0B4 only preserves r0 (the wrapper takes no r0), so the high bytes had to be computed in the function. The failure report named the memory diff but not the cause; I found it by reading the callee's asm (outside the prompt).

## Harness problems
- cport/build-host/difftest is stale (2026-10-10): lacks get_battleObjectExtraVar1 and ai_setAIDataUnk18_8089CB0 ("captured calls: NAME: missing NAME"). Used cport/build-wf-host/difftest (2026-12-06) via a DIFFTEST override; no rebuild was needed.
- farm.test takes the snapshot folder build-snapshots (the farm's SNAPSHOTS), not a capture-* dir; the capture-* dirs under build-wf-runs hold only a few functions.
- No single call builds a prompt: farm.py has the texts, wf models.first_prompt assembles them but needs the pydantic wf package; I re-implemented it in 10 lines (prompt.py).
- The find_asm text for a function that is followed by data includes that data (get_battleObjectExtraVar1 prompt carries ~30 lines of unrelated `.byte` tables); entries that tail-jump into shared code (QueueWordAlignedGFXTransfer, sub_8045FC6) show only their own stub in asm and lifted C.
- A captured set with every call out of domain gives FAIL with no way to proceed (see above); random inputs are 50-100% out of domain for these tiny functions, so the random stage often compares little.
- find_lifted globs and rereads all lifted files on each call (slow when picking from thousands of functions); I scanned the files once instead.
- Harness setup effort: about a quarter of the session (picking the functions, reading farm.py/models.py, writing prompt.py/runtest.py, finding the stale binary); the conversions themselves were small (each reply 344 to 887 characters).

## Rerun one test
```
export DIFFTEST=$PWD/cport/build-wf-host/difftest   # from the repo root
cd docs/reviews/2026-12-07-claude-pilot
python3 prompt.py NAME                  # writes NAME/prompt.txt and NAME/system.txt, prints chars
python3 runtest.py NAME NAME/attempt1.c # farm.test(..., leftovers=True) on build-snapshots; prints PASS/FAIL and the report
```
Example: `DIFFTEST=../../../cport/build-wf-host/difftest python3 runtest.py ply_goto ply_goto/attempt2.c`
Files: pilot/NAME/{prompt.txt,attemptN.c,reportN.txt}; pick.py/pick2.py list candidates (their output, cands.txt, is not kept).
