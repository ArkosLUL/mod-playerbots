# Ulduar and ToC perf pass

CPU cuts over the finished Ulduar and ToC strategies before they go upstream, where reviewers are
strict about per-check cost. Changes land on Custom; they reach the upstream PR stacks only through
the user's later re-export, so no PR branch is touched now. Lanes follow
[g-perf.PLAN.md](g-perf.PLAN.md).

**Resume here** (2026-12-06): every lane but Yogg-Saron's is merged (Custom `333caf668`). The
after-sweep for the 18 non-Yogg bosses records into `build-toc-wt/perf/_pmon/uldtoc-after/` on the
build of `333caf668`, between the loop's windows. In `build-toc-wt/perf/_pmon/`: `python -I
mkafter.py <jobs.json>` writes the jobs not yet dumped (ToC first, from the `job-<boss>.json` files
beside the "before" dumps), and `bash perf_after.sh <jobs.json> 333caf668 [norebuild]` rebuilds and
records them (`norebuild` when that build is already up; a `stop` file in the after dir ends it
after the job in flight). A dump counts only from the build of `333caf668` or a later one whose src
outside Yogg-Saron is unchanged. ToC's five are recorded (01-05); Ulduar's 13 are recording. Every
lane round's lead and review report is in `build-toc-wt/perf/_pmon/lane-reports/` (the close-out
folds their lessons). Compare with `python -I compare_dumps.py uldtoc-before uldtoc-after` there
(per boss: raid trigger, multiplier and action cost per bot pass, deflated by control rows; ToC's
table in `compare-toc.md`: 8.4 of 451 s net, 1.9%, the FC tick -11.8%; the control ran 25% faster
in dumps 14-16, so sub-µs multiplier rows, at the timer's floor, read as slower). Then put the
behaviour-changing ideas below to the user one by one and close out. The user called Yogg-Saron
done on 2026-12-06: its "before" dump goes into `uldtoc-before/` as `19_yogg-saron` (job
`job-yogg-saron.json` there) on the build of `2cc158057`, then lane `uld-c` r2 takes Yogg-Saron
(the brief's Yogg exclusion lifted for it), then its "after" dump.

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
| `uld-b` | iron-assembly, kologarn, auriaya, hodir | r1 and r2 merged `c27a6e1de`, reviews clean: Hodir's reads go through `UldTargetReadScope` (four actions hold it in a `std::optional` and `reset()` it before they act); Kologarn, Iron Assembly and Auriaya got docs only |
| `uld-c` | freya, vezax, algalon (yogg-saron after the user calls it done) | r1 merged `cf1727a58`, review clean (the Ground Tremor cut rests on one Freya per instance, broken only by a GM spawn); Yogg-Saron waits for the user's call |
| `toc-shared` | anub-arak, val-kyr-twins, faction-champions, lord-jaraxxus, northrend-beasts | r1 merged `333caf668`, review clean: one action index per engine for every definition's `CaresTable`, resistance triggers find the boss last, `IsRaidDpsBot` one AI lookup, Faction Champions member filters test cheap state first. Not reached: Anub'arak's ReadPhase, the ToC opener sweep (`toc opener swing` 19.48 s), the deeper FC Defence refresh (the dumps do not profile inside tick rows) |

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

Handed on from `uld-b` r2 and `toc-shared` r1:
- To the user at close-out, behaviour-changing, not built (each with its saving; none measured):
  `ItemOpen` (`RaidEncounter.cpp`) reads `PassBossStates` once for a gate's open and between-pulls
  tests (one `CurrentGatePass` less per closed gated item per check, part of the 0.4-1.3 µs gate
  rows; drops one per-pass memo refresh call); `IsRaidDpsBot` tests `IsHeal` before
  `IsTank(bySpec)` (a healer skips an AI lookup and `GetPlayerSpecTab`'s global mutex; moves the
  spec-tab cache fill); a per-ms `IsRaidDpsBot` memo per bot (stale on a strategy change inside
  the ms); one `IsRaidDpsBot` call per `toc opener swing` check (8.08 µs a check; drops spec-tab
  cache-fill calls).
- Neutral, outside the lanes' scopes: a per-entry memo of `FindAliveByEntry`'s result inside a
  scope and a pass (`UldTargets.cpp`; each lookup re-walks the shared guid list, ~30 `GetHodir`
  calls a Hodir pass, Kologarn's 13); `XT002ThreatBrakeMultiplier` calling `IsRaidDpsBot` once per
  action; `HodirTankDefensiveAction`'s three unscoped Hodir reads (36 runs a fight). Base code:
  `AiFactory::GetPlayerSpecTab`'s one global `specTabCacheMutex`, `GET_PLAYERBOT_AI`'s hash plus
  `dynamic_cast`, a range getter on `NearestUnitsValue` (XT-002, above).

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
