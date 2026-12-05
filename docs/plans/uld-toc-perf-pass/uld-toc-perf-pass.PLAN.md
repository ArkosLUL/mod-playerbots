# Ulduar and ToC perf pass

CPU cuts over the finished Ulduar and ToC strategies before they go upstream, where reviewers are
strict about per-check cost. Changes land on Custom; they reach the upstream PR stacks only through
the user's later re-export, so no PR branch is touched now. Lanes follow
[g-perf.PLAN.md](g-perf.PLAN.md).

## Decisions (the user, 2026-12-05)

| # | Decision |
|---|---|
| Scope | Every Ulduar boss (Yogg-Saron only once the user calls its polish done), ToC's recorded leftovers, and the shared raid code both PRs carry. OS, ICC and EoE are out |
| Neutrality | Behaviour-neutral changes only; restructured logic is proved with the equivalence harness. Behaviour-changing speed-ups are listed for the user one by one and built only on their yes |
| Measuring | pmon during unattended test windows (the user's OK to toggle pmon on the live server), 10 raids at once, one dump per boss window, before and after |
| Beside the loop | Runs beside the raid test polish loop; no perf lane touches Yogg-Saron code until the user calls Yogg done |
| Lanes | Five code lanes, each with one fresh reviewer; the first Ulduar lane starts with the recorded costs |

## Lanes

Workflow `build-toc-wt/raid-polish-lane.js`, `kind: 'perf'`, args `lane`, `wt`
(`build-toc-wt/rt-perf-<lane>`), `branch` (`rt/perf-<lane>-r<N>`), `dumps` (dump directory), `tag`.
Scopes are the table in [g-perf.PLAN.md](g-perf.PLAN.md); each lane launches once its baseline
chunk's dumps exist.

| Lane | Baseline chunk (bosses) | Status |
|---|---|---|
| `uld-shared` | thorim, mimiron, plus every other Ulduar dump once recorded | not started |
| `uld-a` | flame-leviathan, ignis-the-furnace-master, razorscale, xt-002 | not started |
| `uld-b` | iron-assembly, kologarn, auriaya, hodir | not started |
| `uld-c` | freya, vezax, algalon (yogg-saron after the user calls it done) | not started |
| `toc-shared` | anub-arak, val-kyr-twins, faction-champions, lord-jaraxxus, northrend-beasts | not started |

## Measuring

- Recorder, in the background after the loop's pre-flight, on the build already up:
  `python -I G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/perf/_pmon/pmon_window.py <jobs.json> <out dir> <head sha> --max-raids 10`.
  Per job it resets pmon, runs a `raidtest window --skip-rebuild` with that job alone, and copies
  the dump to `<out>/NN_<boss>_rc<exit>_<time>.json`; a `stop` file in `<out>` ends it after the
  job in flight. It reads SOAP credentials itself; never print them.
- Jobs: one per boss, pools `uld1`-`uld10` or `toc1`-`toc10`, `pulls` 1, `cap` 1, default
  difficulty (25n hard mode for Ulduar, 25h for ToC). Before dumps in
  `build-toc-wt/perf/_pmon/uldtoc-before/`, after dumps in `uldtoc-after/`, same jobs file.
- Top rows of a dump: `python -I build-toc-wt/perf/_pmon/pmon_top.py <dump> [regex] [--n 40]`.
- Compare per [Measuring a cost](../../engine/raid-mechanics-lessons.md#measuring-a-cost).
  `build-toc-wt/perf/_pmon/run3/compare.py` is ToC-only (fixed fight list); generalize it to read
  rows per dump before the after-sweep.

## Close-out

After every lane is merged: the after-sweep on the merged build, the comparison, then the measured
result and the lessons into `docs/engine/raid-mechanics-lessons.md` (closed "Open" items removed),
this directory deleted, and the `raid-perf-pass` memory updated.
