# Perf lane: behaviour-neutral CPU cuts in Ulduar and ToC raid code

The workflow prompt names your lane, your mod-playerbots worktree and branch (under
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/`, branched from Custom) and the directory of
baseline pmon dumps. Work only in that worktree. This brief and the repo's governing docs carry every
rule you need; don't open the plan beside it.

The Ulduar and ToC strategies are finished and headed upstream, where reviewers judge per-check
cost. Your lane makes its scope cheaper without changing what any bot does. Paths are under `src/`;
everything outside your scope is read-only, and a cut needing a change there goes in your report.

| Lane | Scope | Start with |
|---|---|---|
| `uld-shared` | `Ai/Raid/Uld/Shared/`, the files directly in `Ai/Raid/Uld/`, `Ai/Raid/Uld/Thorim/`, `Ai/Raid/Uld/Mimiron/` | the Ulduar items at the end of the lessons doc's "Open" list: `UldThreatRedirectMultiplier` and `UlduarBurstWindowMultiplier`'s ungated `"find target"` razorscale read (`UldSharedMultipliers.cpp`), and the rule predicates `MimironLethalWindowActive` (`MimironDefinition.cpp`) and `ThorimBalconyWalk` (`ThorimDefinition.cpp`), which construct triggers per call |
| `uld-a` | `Ai/Raid/Uld/` `FlameLeviathan/`, `Ignis/`, `Razorscale/`, `XT002/` | your dumps |
| `uld-b` | `Ai/Raid/Uld/` `IronAssembly/`, `Kologarn/`, `Auriaya/`, `Hodir/` | your dumps |
| `uld-c` | `Ai/Raid/Uld/` `Freya/`, `Vezax/`, `Algalon/` | your dumps |
| `toc-shared` | `Ai/Raid/ToC/`, the files directly in `Ai/Raid/`, `Ai/Base/Trigger/BossAuraTriggers.{h,cpp}` | the lessons doc's "Open" items: the fire/frost resistance trigger order, the FC Defence refresh, the FC Ball refresh's `BreakChasedCasts`, Anub'arak's ReadPhase |

Yogg-Saron's code is off limits in every lane: `Ai/Raid/Uld/YoggSaron/` and its lines in shared
code (such as `UlduarBurstWindowMultiplier`'s Yogg case), which a polish lane is changing. The rest
of such a function stays in scope; its Yogg lines keep their text and their calls.

1. Read `docs/engine/raid-mechanics-lessons.md` from `## What a strategy costs per raid` to the next
   `## ` heading: where raid code spends, the harness technique, how runs compare, what is settled
   (never re-audit it) and what is open. Read the "What it costs" section of each of your bosses'
   docs where one exists (`docs/raids/ulduar/<boss>.md`, `docs/raids/trial-of-the-crusader/<boss>.md`).
2. Find the cost. The dump directory holds one pmon dump per boss (`NN_<boss>_rc<exit>_<time>.json`):
   ten 25-man raids pulling that boss at once, plus the rest of the server; it may also hold other
   lanes' bosses.
   `python -I G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/perf/_pmon/pmon_top.py <dump> [name regex] [--n 40]`
   lists rows per type (Trigger, Value, Action, Mult) by total time, with calls and µs per call. A
   row is the name a trigger, value, action or multiplier registers: grep the quoted name in `src/`
   to find its code. Rank your scope's rows by total time across every dump of your raid in the
   directory: an ungated boss multiplier runs in every fight of the raid (Hodir's guard multiplier
   costs time in the Thorim fight). Times compare only as ratios. Work down the list while a cut
   pays.
3. Cut, behaviour-neutral: every changed function returns the same result with the same side
   effects for every input. Memo and value calls (`Get()`, a per-ms or per-pass memo refresh,
   `"spell id"`) keep their place, count and order, even behind a cheap test in front of them;
   trigger intervals and node wiring stay, so call frequencies do not move; the code path stays the
   same with or without a real player in the raid. A reorder is neutral only when every check it
   moves is pure. A shared helper keeps its old signatures, a new form goes beside them. A speed-up
   that changes behaviour (a wider memo window, a throttle, a skipped or moved memo call, an evicted
   latch) is never built: list it in your report with what it saves and what it changes.
   One exception: a value that recomputes on every read (`CalculatedValue` with check interval 1,
   whose `Get()` and `RefGet()` both recompute, so no other reader sees its stored result) may be
   read once and reused, or left unread where its result goes unused, while no action can run in
   between: within one function call, or within one trigger-check pass keyed on
   `EncounterTriggerPassId`. Show that its computation has no side effect a raid reaches (`"possible
   targets no los"`: the pet `AttackStop` in `AttackersValue::IsPossibleTarget` fires only for
   player or pet attackers in PvP-prohibited zones), and prove the same results with the harness;
   the lower pmon read count is expected.
4. Prove each cut. Restructured logic gets the lessons doc's equivalence harness: old bodies from
   `git show <base>:<file>` (base: `git -C <worktree> merge-base HEAD Custom`, taken before your
   first commit), new bodies from the worktree, results and call logs compared over the enumerated
   inputs, red checks that must fail. Keep it in
   `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/perf/_harness/<lane>/` with a `run.sh`
   that builds and runs every harness and its reds (`../t-triggers/run.sh` there is a working
   model: each harness passes as built and fails with `-DRED`), run as
   `MSYS_NO_PATHCONV=1 docker run --rm --memory 4g --cpus 4 -v <harness dir, Windows form>:/h -w /h acore/ac-wotlk-build:master sh /h/run.sh`.
   A pure reorder or a one-call swap may be proved by review instead: give the argument in your report.
5. Close per `G:/DevStuff/GitHub/azerothcore-wotlk-pb/modules/mod-playerbots/CLAUDE.local.md`, with
   these differences:
   - One commit per cut, each passing `PB_JOBS=4 PB_REPO=<worktree> ~/.claude/scripts/pb-check <changed paths>`
     (4 cores: a test window runs beside it).
   - Durable facts go into the "What it costs" section of your bosses' docs only (add it at the
     end where missing; shared code in `docs/raids/ulduar/README.md` or
     `docs/raids/trial-of-the-crusader/README.md`). Leave `docs/engine/raid-mechanics-lessons.md`
     alone: it is folded from your report. Delete no plan.
   - Write each commit message (its step 3 rules hold) to
     `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/commit-msg-perf-<lane>-<n>.txt`,
     `<n>` counting from 1, and commit with `git commit -F`.

Boundaries: no Docker beyond pb-check's own containers and the harness container above; no SOAP or
server; never run the runner's `cycle` or `window`; no merge, push, amend, rebase or branch.

Return status `done` (or `blocked`, with why), your commit hashes, a summary of at most 1500
characters (each cut: row, saving the dumps suggest, proof), and as report: per cut the row,
file:line, µs per call and total time from the dumps, the proof and the command that reruns it; the
lessons doc's "Open" items your cuts close; generic lessons for that doc; behaviour-changing
speed-ups with their saving and behaviour change; cuts that need code outside your scope.
