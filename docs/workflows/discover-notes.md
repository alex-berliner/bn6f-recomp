# discover: notes

`./wf discover` runs one symbol-discovery batch (docs/PROCESS.md section 6, "Discovery batches").

## Run it

    ./wf discover --count 25            # pick, then pause at draft_entries
    ./wf discover --count 25 --exclude FILE --names sub_8143088,sub_81385BC --spare alex@10.67.1.167
    ./wf status                         # where each run is
    ./wf answer RUN_ID ANSWER.json      # answer a pause point
    ./wf retry RUN_ID                   # rerun the failed step (a stage restores its snapshot first)

Nothing touches master or bn6f's recomp-fixes before the last step (`land_branches`). Work happens in
worktrees `build-wf-worktrees/RUN_ID` (recomp, from master) and `RUN_ID-bn6f` (from recomp-fixes), on branches
`discover/RUN_ID`. An abandoned run: `git worktree remove --force` both, `git branch -D discover/RUN_ID` in both repos.

## Pause points

1. `draft_entries` expects `{"files": ["symbols/db/NAME.yaml", ...]}` (paths in the recomp worktree, one per pick,
   `name` the new name, `previous_names` empty, status probable at most). The request text names the worktree.
2. `judge_results` expects `{"symbols": [{"symbol": "sub_X", "verdict": "confirmed|probable|hypothesis|rename",
   "new_name": null}], "runtime_evidence_added": true}`. Each entry in the worktree needs a `runtime` evidence item
   whose `reproduce` is the exact `./wf intervene` command (shown in the request). Screenshots are PNGs under
   `build-wf-runs/RUN_ID/intervene/*/patched/shots/` (compare_N.png: baseline | patched | diff); never committed.

A refused answer (problems in the entries) ends the run at that step with the problems listed in the report; fix the
files and answer again.

## Timings (smoke run, 2 functions)

pick 9 s including bn6f worktree build; intervene 3 min (cached exec maps); symdb checks about 5 s; bn6f stage:
rename tool and rebuild; the suite is the long step (27 routes on the spare). Land is seconds.

## Spare box

tools/ is rsynced (no --delete) before the intervene and suite stages; exec maps are copied where missing.
`WF_SPARE=local` runs the same commands on this machine (tests).
