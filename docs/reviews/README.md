# Reviews and reports

Dated reviews are history: they record what was decided and measured at the time, and are not
updated afterwards. The current direction is the newest assessment. Dates are the last commit
(`git log -1 --format=%cs -- FILE`).

## Current

| File | Date | What |
|---|---|---|
| [2026-12-conversion-log.md](2026-12-conversion-log.md) | 12-08 | One row per Claude conversion batch (plan steps 1 and 3): functions, passed, installed, tokens, quota, suite tag; updated as batches land |
| [2026-12-07-project-assessment.md](2026-12-07-project-assessment.md) | 12-07 | Progress, viability, methods, structure; the 10-step plan the user adopted |
| [2026-12-07-second-opinion.md](2026-12-07-second-opinion.md) | 12-07 | Independent review for the assessment, unedited |
| [2026-12-07-claude-pilot/](2026-12-07-claude-pilot/README.md) | 12-07 | Claude conversion cost pilot: 9 of 10 passed, about 12k tokens per function |
| [2026-12-07-inventory.tsv](2026-12-07-inventory.tsv) | 12-07 | Every top-level entry, tool and doc marked used, stale or dead |

## Static sweeps (bug classes, with the tool that finds each)

| File | Date | What |
|---|---|---|
| [call-args-sweep.md](call-args-sweep.md) | 11-01 | The C passes a callee a register value the asm does not have there |
| [live-reg-sweep.md](live-reg-sweep.md) | 11-01 | The asm keeps a value in a register for a callee; the C keeps it in a local |
| [return-flags-sweep.md](return-flags-sweep.md) | 11-01 | Callers branch on flags the callee returns; the C does not set them |
| [signedness-sweep.md](signedness-sweep.md) | 11-01 | Signedness and width of comparisons, loads, stores and shifts |
| [shift-carry-sweep.md](shift-carry-sweep.md) | 10-30 | Shifts into carry followed by a carry branch |
| [secondary-entries.md](secondary-entries.md) | 10-30 | Code labels inside functions that other code reaches |

## Coverage and test inputs

| File | Date | What |
|---|---|---|
| [never-run-roots.md](never-run-roots.md) | 12-06 | What keeps the never-run target functions from running |
| [chip-inputs.md](chip-inputs.md) | 12-05 | Which battle chips read buttons, for scenario inputs |
| [uncovered-oracle.md](uncovered-oracle.md) | 11-01 | Difftest and CPU oracle on paths no route runs (3 bugs) |
| [beastsp-blips.md](beastsp-blips.md) | 11-01 | The beastsp route's 11 one-checkpoint blips |
| [2026-10-12-branch-coverage-pilot.md](2026-10-12-branch-coverage-pilot.md) | 10-12 | Inputs for blocks no check runs |
| [2026-10-11-mutation-survey.md](2026-10-11-mutation-survey.md) | 10-11 | How many injected bugs the checks catch (about 3 in 4) |

## Repository

| File | Date | What |
|---|---|---|
| [consolidation-inventory.md](consolidation-inventory.md) | 12-03 | Branches and worktrees before the move to master |

## Outside-model era (history, 10-10 to 10-21)

| File | Date | What |
|---|---|---|
| [2026-10-21-symbol-campaign.md](2026-10-21-symbol-campaign.md) | 10-21 | Symbol naming and farm integration campaign |
| [2026-10-21-minimax-name-audit.md](2026-10-21-minimax-name-audit.md) (+ .tsv) | 10-21 | Audit of self-approved names (82.6% doubtful) |
| [2026-10-12-knowledge-first.md](2026-10-12-knowledge-first.md) | 10-12 | Knowledge first, then whole subsystems |
| [2026-10-12-subsystem-pilot.md](2026-10-12-subsystem-pilot.md) | 10-13 | The knowledge layer and the first subsystem pilot |
| [2026-10-10-benchmark.md](2026-10-10-benchmark.md) | 10-11 | Prompt benchmark per size band on MiniMax-M3 |
| [2026-10-10-briefing.md](2026-10-10-briefing.md) | 10-10 | Briefing for the 10-10 review agents |
| [2026-10-10-1-non-llm-cleanup.md](2026-10-10-1-non-llm-cleanup.md) | 10-10 | Non-LLM cleanup ideas (debate) |
| [2026-10-10-2-repo-cleanup.md](2026-10-10-2-repo-cleanup.md) | 10-10 | Repo cleanup and streamlining (debate) |
| [2026-10-10-3-model-pipeline.md](2026-10-10-3-model-pipeline.md) | 10-10 | What models do and cost (debate) |
| [2026-10-10-4-joint-plan.md](2026-10-10-4-joint-plan.md) | 10-10 | Joint plan from the three debates |
