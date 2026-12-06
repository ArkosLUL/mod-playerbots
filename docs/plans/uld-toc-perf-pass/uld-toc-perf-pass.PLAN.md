# Ulduar and ToC perf pass

CPU cuts over the finished Ulduar and ToC strategies before they go upstream, where reviewers are
strict about per-check cost. Changes land on Custom; they reach the upstream PR stacks only through
the user's later re-export, so no PR branch is touched now. Lanes follow
[g-perf.PLAN.md](g-perf.PLAN.md).

**Resume here** (paused 2026-12-06 01:10, the user's PC off): all 18 "before" dumps are in
`build-toc-wt/perf/_pmon/uldtoc-before/` (01-13 Ulduar without Yogg-Saron, 14-18 ToC), pmon off.
Next, in order: `uld-b` r2; `toc-shared` r1 (dumps 14-18 plus the items
handed to it below); Yogg-Saron's dump and lane once the user calls Yogg done; then the after-sweep.
The baseline jobs are the `job-<boss>.json` files beside the dumps (one job each; concatenate them
for one recorder run).

## Decisions (the user, 2026-12-05)

| # | Decision |
|---|---|
| Scope | Every Ulduar boss (Yogg-Saron only once the user calls its polish done), ToC's recorded leftovers, and the shared raid code both PRs carry. OS, ICC and EoE are out |
| Neutrality | Behaviour-neutral changes only; restructured logic is proved with the equivalence harness. Behaviour-changing speed-ups are listed for the user one by one and built only on their yes |
| Measuring | pmon during unattended test windows (the user's OK to toggle pmon on the live server), 10 raids at once, one dump per boss window, before and after |
| Beside the loop | Runs beside the raid test polish loop; no perf lane touches Yogg-Saron code until the user calls Yogg done |
| Lanes | Five code lanes, each with one fresh reviewer; the first Ulduar lane starts with the recorded costs |
| Shared reads | A value that recomputes on every read may be read once and reused while no action can run in between, when the harness proves the same results (yes to the window 118 question); the brief's step 3 states the rule |

## Lanes

Workflow `build-toc-wt/raid-polish-lane.js`, `kind: 'perf'`, args `lane`, `wt`
(`build-toc-wt/rt-perf-<lane>`), `branch` (`rt/perf-<lane>-r<N>`), `dumps` (dump directory), `tag`.
Scopes are the table in [g-perf.PLAN.md](g-perf.PLAN.md); each lane launches once its baseline
chunk's dumps exist.

| Lane | Baseline chunk (bosses) | Status |
|---|---|---|
| `uld-shared` | thorim, mimiron, plus every other Ulduar dump once recorded | r1 and r2 (shared reads: `UldTargetReadScope`, per-pass `GetUldUnitByEntry`) merged `c7b7c37fd`, reviews clean |
| `uld-a` | flame-leviathan, ignis-the-furnace-master, razorscale, xt-002 | r1 and r2 merged `c844f2771` (r1's guid-entry cuts rest on a creature's guid entry matching its live entry, broken only by `.npc set entry`). r2's reviewer reverted the XT-002 entry-only searcher in `GetXT002`/`GetXT002ExposedHeart`: it read `SightDistance` live where `"nearest npcs"` keeps its build-time range; it needs a range getter on `NearestUnitsValue` (Base, no lane's scope), worth most of XT's 70.8 s of `"nearest npcs"` |
| `uld-b` | iron-assembly, kologarn, auriaya, hodir | r1 done, review clean (`rt/perf-uld-b-r1`, tip `cbec2be83`): Hodir's own `HodirReadScope` shares `GetHodir`'s read; Kologarn, Iron Assembly and Auriaya got docs only. **Not merged**: r2, branched from r1, swaps `HodirReadScope` for `UldTargetReadScope` (merged after r1 branched) so Custom carries one mechanism, then merges (Kologarn's 13 reads a pass are all in trigger checks, which the per-pass read already shares) |
| `uld-c` | freya, vezax, algalon (yogg-saron after the user calls it done) | r1 merged `cf1727a58`, review clean (the Ground Tremor cut rests on one Freya per instance, broken only by a GM spawn); Yogg-Saron waits for the user's call |
| `toc-shared` | anub-arak, val-kyr-twins, faction-champions, lord-jaraxxus, northrend-beasts | not started |

Baseline dumps 01-06 (Thorim, Mimiron, FL, Ignis, Razorscale, XT-002) ran on the build of
`0209cdfb1`, 07-13 (Iron Assembly to Algalon) and ToC's on `4bb675a19`, whose changes touch only
Yogg-Saron and Sartharion; no "before" dump carries a perf cut. A lane comment line under `src/`
merges only when named in `RT_ALLOW_COMMENTS` (`merge-lane.sh`), after its review held it a valid
hazard line.

Handed on from `uld-shared` r1:
- To the user, answered yes (built by `uld-shared` r2): one `"possible targets no los"` read
  shared by back-to-back `GetUldUnitByEntry` calls (per function, or per `EncounterTriggerPassId`). The value recomputes on every `Get()`
  and `RefGet()` (`CheckInterval` 1, `Value.h`), so no reader sees stored state; its only side
  effect, a pet `AttackStop` in `AttackersValue::IsPossibleTarget`, fires only for player or pet
  attackers in PvP-prohibited zones. The pmon read count drops. Mimiron: ~47 reads a bot pass,
  367 s, 18.7% of `updateAiTotalTime`. The same class: `UldThreatRedirectMultiplier`'s seven
  lookups in one walk, `"find target" razorscale` read only in her fight.
- To `toc-shared`: the `CaresTable` hash lookup each definition's first multiplier pays in every
  fight (`RaidEncounter.cpp`; ~15 s over 14 Ulduar definitions in the Mimiron dump), and
  `mimiron fire resistance trigger` (2.2 µs a call) under the resistance trigger item.
- To `toc-shared`, from `uld-a` r1: gated or `BetweenPulls` rows cost their gate in every fight of
  the raid (`xt002 burst window` ~0.43 µs a call, `flame leviathan vehicle near` 0.4-1.3 µs), and
  `IsRaidDpsBot`, which `XT002ThreatBrakeMultiplier` calls for every action (0.81 µs, 2.54 s in XT).
- To `uld-c`: `docs/raids/ulduar/algalon.md` "What it costs", last paragraph, still describes the
  burst window's three grid searches and per-action name copy.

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
