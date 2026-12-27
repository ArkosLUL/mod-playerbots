# Raid rebuild: the done Ulduar and ToC bosses with less code

The user's ask (2026-12-25): "I am happy with how simplification turned out for OS so I want to do the same for done
bosses in Ulduar and ToC in an agent loop where you will be orchestrator".

Goal: each boss plays as it does now, costs no more server time, and has clearly less code. The model is the Obsidian
Sanctum rewrite (`494a75ef1`, `edda3c60f`): 6,083 lines of code became 4,173 (blank lines, licence
headers and includes not counted), and the new code killed Sartharion in 60 of 60 pulls at 25, as fast as the old.

## Status

The user gave the go for "What the go covers" on 2026-12-25. Workflow scripts and worktrees: `build-toc-wt/raid-rebuild-lane.js`,
`build-toc-wt/rr-<lane>`.

| Step | State |
|---|---|
| 1 Obsidian Sanctum | done: every limit met in window 225, its plan is closed |
| 2 to 4 shared parts, contract check, brief | merged (`c74c460fd`) |
| 6 timing before | done in `rebuild-before-2/`: 160 pulls on mod-playerbots `b41aa01fd`, core `cf27b0149`, mod-dungeon-clear `d660699`. The run in `rebuild-before/` is void, its pmon made every map thread wait for one lock |
| 10 timing after | done in `rebuild-timing-after/`, 160 pulls on mod-playerbots `aeb1f818d`, 2026-12-26. **Limit met:** the raid's share of bot time went from 25.2% to 23.6%, and its time per bot pass fell by 4.7% after correcting for the rows nobody rewrote. Per boss (`bucket_compare.py` in `build-toc-wt/perf/_pmon/`, corrected by untouched rows of the same cost a call): Hodir -54%, XT-002 -47%, Mimiron -32%, Kologarn -18%, Razorscale and Assembly of Iron -15%, Flame Leviathan -7%; Ignis, Vezax, Freya and Auriaya within 4%, like the three bosses nobody rewrote. The ToC fights come out dearer, Twin Val'kyr +11%, Jaraxxus +13%, Anub'arak +14%, Faction Champions +22%, each under 2 us of a bot pass. ToC has no untouched boss to check the correction against, and uncorrected each of them is cheaper than before. One row is dearer for sure: `xt002 avoid hazard` went from 0.5 to 3.6 us a pass with its action. 159 kills of 160 (158 before). Median kill at most 1.5% over the run before on 14 bosses; Faction Champions 5:44 against 5:34, see lane 8; Twin Val'kyr 3:53 against 3:42 was chance: 30 pulls of the same build in window 238 had a median of 196.4 s in combat, the old code 196.5 s |
| 11 old mistakes | merged (`28a7d8489`), 2026-12-26. 30 pulls each: window 240 Hodir, XT-002, Kologarn, Razorscale, Faction Champions and Anub'arak, window 241 Mimiron, Freya, Assembly of Iron and Flame Leviathan. Compare with windows 233 and 236 and the table under "Limits a boss must meet", by the report's "kill at" lines (`verdicts.sh`): its duration column can include time before the pull. **Good** in window 240 (build `f9419357b`): Hodir 30 kills of 30, 2:39 (2:45 before); Kologarn 30, 2:21 (2:20); Razorscale 30, 6:15 (6:14); Faction Champions 29 of 30, 5:10, see lane 8; Anub'arak 30 of 30, 7:40 (7:13). Anub'arak's later median is not lost damage (`anub_compare.py`): melee do 61.1k a second (59 to 62k before), he reaches 30% at 337 s (330 to 338 s before), and 25 to 27 of 30 raids won before, so raids that used to wipe now win late. **Good** in window 241 (build `7bb049ffc`), 30 kills of 30 each: Mimiron 8:17 (8:49 before, 8:24 in window 233), Freya 5:40 (5:32; 5:41 and 5:40 in windows 229 and 236), Assembly of Iron 4:15 (4:14), Flame Leviathan 4:20 (4:34). Deaths by mechanic (`deaths_by_mechanic.py`) match earlier windows on all ten bosses but XT-002 and one on Mimiron: Shock Blast killed in 8 of 30 pulls (3 of 30 in window 233), an old mistake that no fix touches, see "Old mistakes found". **XT-002 good after a correction:** 60 kills of 60 (windows 240 and 240b), about 7:21, as in window 236, but raiders died to Tympanic Tantrum in 39 of the 60 pulls (12 of 30 in window 236, 15 of 70 before). Cause: `b3193e230` and `2d10fdd3e` let a bot behind the scrap pile act without seeing him, so melee stayed there out of the healers' reach. Fixed by `502488110`, merged as `4c7902cf5`. Window 242 (build `3a9b15526`): 30 kills of 30, 7:10, Tantrum deaths in 4 pulls, 5 in 177 Tantrums against 37 in 183 in window 240 (`tantrum.py`), 0.6 deaths a pull of any cause |
| Lane 1, Hodir and XT-002 | merged (`65135a6dc`): 2,785 lines of code became 1,905 and 2,332 became 1,522. **Limits met** in window 227, 30 pulls each: Hodir 30 kills, 2:42; XT-002 29 kills, 7:07. All their rows still run as often as before. Open: server time (step 10) |
| Lanes 2, 4 and 5 | reviewed, "plays the same", and merged (`040d98edf`, `18b9dd23e`, `3f9715bde`): Auriaya 1,325 lines of code to 769, Razorscale 1,589 to 780, Ignis 1,004 to 575, Kologarn 739 to 388, Assembly of Iron 4,817 to 3,112, Mimiron 6,598 to 4,402. **Limits met** in window 228, 30 kills of 30 each: Razorscale 6:23, Assembly of Iron 4:18 (limit 4:20; 90 old pulls on the same item level had 4:13), Auriaya 3:07, Kologarn 2:20. Rows that ran less often were checked in the traces: Kologarn's "body uncovered" because the first tank reaches him sooner, Razorscale's "avoid whirlwind" because fewer Whirlwinds land near bots; three rows that ran in under 1 of 10 old pulls did not come up. **Limits met** in window 229: Ignis 30 kills of 30, 2:43; Mimiron 29 of 30, 8:54. Open: server time (step 10) |
| Lanes 3, 7 and 9 | reviewed, "plays the same", and merged (`defce4696`, `794a3dec5`, `ce2cc5527`): General Vezax 2,589 to 1,718, Flame Leviathan 4,019 to 2,982, Northrend Beasts 7,005 to 4,549, Freya 4,715 to 2,685. **Limits met** in window 229: Freya 30 kills of 30, 5:41 (limit 5:42; 30 old pulls of window 225 had 5:35), General Vezax 29 of 30, 5:10. All their rows still run as often as before. **Limits met** in window 230: Northrend Beasts 30 kills of 30, 7:31 (limit 7:37; their pulls in window 229 were void, the server froze 2.7 s); Flame Leviathan 60 of 60 over both windows, 4:33 (4:47 with 4.4% of the updates over 400 ms late, then 4:22 with 0.9%, so probably server lag; the Beasts' 7:31 came with 9.8% late). References: `build-toc-wt/perf/_pmon/rebuild-refs/`. Open: server time (step 10) |
| Lane 10, Anub'arak | reviewed, "plays the same", and merged (`4bea94eca`) with the user's yes of 2026-12-26: 15,338 lines of code became 13,148, 14% less, just under the 15% limit of "A lane may stop". **Passes** on window 232, 27 kills of 30, 7:27. The limit is 7:26, but 21 of the raids had no healthstones, which is the server build's fault, not the rewrite's (below). The 9 raids with stones: 9 kills, median 440 s; the old code on 37 kills of 2026-12-25: 441 s |
| Compile check of `Custom` with all merged bosses | done at `79cf53b7c`: the ten bosses merged after `f1275fc03` and every file that joins several bosses; Hodir and XT-002 are in the server build of `f1275fc03` |
| Lane 8, Faction Champions | reviewed, "plays the same", and merged (`e548a2feb`): 8,177 lines of code became 6,074. Window 232: 30 kills of 30, 5:48 (limit 5:44). Kill time: 1% slower than 30 old pulls of 2026-12-22 (chance), 6% slower than the 10 reference pulls (not chance, also after correcting for the champions' line-up, `fc_roster.py`). Every row runs, spells cast match the 30 old pulls one by one (`cast_diff.py`), the opener's code is the same. **Limit met** with `fc_settle.py` (same folder), which evens out line-up, healthstones and countdown: 99 new kills (windows 232, 238 and 240, timing run) against 40 old ones, new code 7.8 s slower a kill, +2.5% (95%: 1.0 to 14.4 s), limit 3%. Window 240 alone, with the purge fix: +1.6% (95%: -3.7 to 14.1 s). Not separable from the server, which now does at most about 29 update rounds a second and did 47 to 72 in the reference pulls (nobody checked the 30 old pulls of 2026-12-22) |
| Healthstones | most raids of window 232 had none, on every boss, rewritten or not (`stones.py`, `stone_effect.py` in `build-toc-wt/perf/_pmon/`). It costs kills and time, so split a boss's pulls by it before judging. Cause: raids of one boss that run side by side share one list of ritual helpers and take each other's places, so no soulwell appears. The session "Ritual of Souls PR" has it; its fix stays out of the timing run's build. In the timing runs compare kills and times only between raids with stones |
| Lane 6, Lord Jaraxxus, Twin Val'kyr, ToC shared code | reviewed, "plays the same", and merged (`9c4cd7ab6`): Lord Jaraxxus 1,954 lines of code to 1,145, Twin Val'kyr 3,364 to 2,391, `ToC/RaidWide` 1,434 to 1,186, `ToC/Shared` 502 to 562. **Limits met** in window 233, 30 kills of 30 each at 25 heroic: Lord Jaraxxus 4:39 (limit 4:45), Twin Val'kyr 3:48 (limit 3:49; no slower than all 39 old pulls). All their rows still do the same work (`boss_casts.py` in `build-toc-wt/perf/_pmon/`) |
| Raid countdown | `RaidWide/ToCPrePullHelpers.cpp` (merged as `f3310cbc2`, switched off by default) calls into every ToC boss, and no test pull runs it. The reviewers of lanes 6 and 8 read its path line by line: same results |

**The server is shared with the progression loop's session.** Agreed on 2026-12-25: it runs this plan's pulls inside its
windows (send it job rows and the commit) and says when a build and restart are done; until then nothing merges into
`Custom`. Compile checks beside a window use at most `PB_JOBS=4`, a lane's 3. The check script never runs more than two at a
time on the machine, so four lanes load it no more than two: they wait for a slot instead (exit 4 after 5 minutes).

## Settled

From the Obsidian Sanctum rewrite, kept here:

| Topic | Decision |
|---|---|
| Behaviours | Keep every one, also those no recorded pull needed. That comes before the line count |
| Old mistakes | Copied, listed in this plan, fixed after the boss's test pulls, one commit each, the user picks which. Only a crash or a read of freed memory is fixed at once |
| Code that needs a real player | Checked by reading only |
| Reference results | The recorded ones, no extra pulls of the old code |

Assumed, the user may veto:

- **Done** means the raid progression loop has no open round on the boss. Thorim, Algalon and Yogg-Saron have one, so they
  wait. Freya and Anub'arak wait for branch `rt/area-taunts` and its pulls in window 225.
- The row helpers move from `OS/Shared/OSRows.h` to the shared raid code: a second and third raid need them.
- The upstream draft PRs (Ulduar #2986, ToC #3064) are not part of this. A later re-export brings the new code to them.

## Lanes

One lane is one agent that rewrites, then one fresh reviewer that fixes what it finds. Small bosses share a lane, so that
no lane is much smaller than the Obsidian Sanctum was (8,797 lines, one agent). Lines are all lines of the boss folder.

| Lane | Bosses | Lines | Starts |
|---|---|---|---|
| 1, the trial | Hodir, XT-002 | 7,308 | first, alone until its review is done |
| 2 | Auriaya, Razorscale, Ignis, Kologarn | 7,082 | after lane 1's review |
| 3 | General Vezax, Flame Leviathan | 9,134 | then |
| 4 | Assembly of Iron | 6,624 | then |
| 5 | Mimiron | 8,953 | then |
| 6 | Lord Jaraxxus, Twin Val'kyr, ToC's `RaidWide` and `Shared` | 9,642 | `raid-pre-pull` merged (another session) |
| 7 | Northrend Beasts | 9,526 | then |
| 8 | Faction Champions | 11,129 | `raid-pre-pull` merged |
| 9 | Freya | 6,709 | `rt/area-taunts` merged and pulled |
| 10 | Anub'arak | 19,130 | `rt/area-taunts` merged and pulled |
| later | Thorim, Algalon, Yogg-Saron | 42,330 | the progression loop closes them |

**Four lanes at a time**, seven since 2026-12-25 evening (user). While `build-toc-wt/rr-hold` exists, no lane starts a
compile check: create it for a timing run, remove it after. The folder `build-toc-wt/rr-one-check` makes the lanes' checks
run one after another (`pb-syntax-check.sh`): seven at once froze the server at 2026-12-25 21:34.

Branch `raid-pre-pull` calls `GetBeastsTankRoster`, `GetAnubarakPrepullTanks`, `GetToCStagedArrival`,
`GetToCStagingBoss` and the Twin Val'kyr target and tank getters: lanes 6, 7 and 10 keep those names.

**A lane may stop.** It first maps the old code and estimates what can go. Under 15% of the code lines, it reports that and
changes nothing: several Ulduar bosses already have one-line triggers, so they may hold less to remove.

## Steps

1. **Obsidian Sanctum first.** Merge `rt/os-rebuild` (four old mistakes fixed, fewer small steps) and pull it: Sartharion 30
   at 25 and 30 at 10, each solo drake 10 at each size. Limits in its plan.
2. **Shared parts**, by the orchestrator, branch `rr/shared`: `OSRows`, `Stand`, `Point`, the per-tick view with `Once` and the
   nearest and lowest pickers move to `src/Ai/Raid/`, with nothing raid-specific in them. Obsidian Sanctum uses them from
   there, with no change in play.
3. **The contract check**, `tools/pblint/contract.py` ([row helpers](../../raids/README.md#row-helpers)).
4. **Lane brief and script**: [g-rebuild.PLAN.md](g-rebuild.PLAN.md), and `build-toc-wt/raid-rebuild-lane.js` on agent type
   `raid-lane`, with args `{lane, bosses: [{name, folder, doc}], wt, branch, scratch, note, reviewNote, review}`.
5. **References**: the newest results under "Test runs" in each boss doc. Item level and coverage come from that window's
   report and traces when the boss is judged.
6. **Timing before**: one window of 10 raids a boss with `pmon` on, right after window 225 and before any rewritten boss
   merges. Rows: `build-toc-wt/perf/_pmon/timing_rows.py`, results in `rebuild-before-2/` beside it. All bosses fight at once, at
   most 90 raids: compare the boss-prefixed rows' time per bot-second (seconds from the window report), not one
   boss's share of the total.
7. **Each lane**: worktree `build-toc-wt/rr-<lane>`, branch `rr/<lane>`; map, rewrite, contract check, `pb-check`, native tests,
   docs, commit; review; the orchestrator reads the result, checks again on current `Custom` and merges.
8. **Pulls**: 30 a boss at the difficulty of its reference, more where the reference has a second one. The other loop's
   session holds the server, so each window is agreed with it.
9. **Verdict** per boss against its limits. Missed: read the traces, fix the cause. No cause found after one round: ask the
   user about a revert, which is one commit.
10. **Timing after** the last lane, on the server's settings as they are. The user kept them on 2026-12-26, so they differ
    from the run before: `AC_MIN_WORLD_UPDATE_TIME` is 34 (was 10) and the `MALLOC_CONF` line is on. So compare only what
    `compare_dumps.py` prints: a row's cost per bot pass, corrected by the rows nobody rewrote. Never compare totals per
    second. At 34 ms more bots share a view of the fight, which makes rows on a shared view a little cheaper in the run after only, so
    a small gain there proves nothing.
    The progression loop runs it right after window 237, or after 238 if a lane still reads traces, with 90 raids at once
    and nothing beside it. Job rows: `build-toc-wt/perf/_pmon/rebuild-timing-after.json`. Nothing merges under `src/`
    until its dump is in `build-toc-wt/perf/_pmon/rebuild-timing-after/`.
    Three changes since the run before make rows cheaper, and that gain is not the rewrite's: `045405bef` (value lookups
    by name, about 4%; rows that mostly read values gain up to 15%, rows on the shared view of the fight least, so it
    favours the old form slightly), `984f04e1c` (aura and dispel checks, about 3.5% of the map threads' CPU) and core
    `fb271727f` (finding a player by GUID without the global lock, 3.5 to 5.4%, more with more raids at once).
11. **Old mistakes**: merge `rr/old-mistakes` once the timing dump is in, then 30 pulls of each changed boss: Hodir, XT-002,
    Kologarn, Razorscale, Assembly of Iron, Mimiron, Freya, Flame Leviathan, Faction Champions and Anub'arak. Then the
    lasting facts move to the docs and this plan goes.

## Limits a boss must meet

- Kills and clean kills: no roster design under 8 of 10, and no design more than one kill under its reference.
- Median kill time at most 3% over the reference, on the same item level. From window 229 on the server does at most about 29
  update rounds a second, the reference pulls had 47 to 72: rule that out before a slower kill counts against the rewrite.
- Every row that ran in the reference pulls still runs: `python -I build-toc-wt/perf/_pmon/coverage_compare.py <old report> <new report> <row prefix>` prints runs a minute, old against new. Ten old pulls are few for a row that moves bots: before a difference counts as a loss, compare with more old pulls (`list_traces.py` beside it lists them).
- The raid's share of bot time does not rise between the two timing windows.

The old code in the timing pulls, 10 a boss, on the rosters and item levels the new code meets
(`python -I build-toc-wt/perf/_pmon/pull_table.py <reports folder>`):

| Boss | Kills | Median | Boss | Kills | Median |
|---|---|---|---|---|---|
| Hodir | 10 | 2:46 | Assembly of Iron, hard | 10 | 4:13 |
| XT-002, hard | 9 | 7:09 | Mimiron, hard | 10 | 8:48 |
| Auriaya | 10 | 3:15 | Freya | 9 | 5:32 |
| Razorscale | 10 | 6:21 | Lord Jaraxxus | 10 | 4:37 |
| Ignis | 10 | 2:41 | Twin Val'kyr | 10 | 3:42 |
| Kologarn | 10 | 2:19 | Northrend Beasts | 10 | 7:24 |
| General Vezax, hard | 10 | 5:08 | Faction Champions | 10 | 5:34 |
| Flame Leviathan | 10 | 4:34 | Anub'arak | 10 | 7:13 |

The Ulduar and ToC rosters go back to item levels 14 and 15 before these pulls, as the progression loop already plans: they
stand higher now, which would hide a loss.

## What a lane never does

Change a coordinate, distance, time or threshold; change tactics; remove a behaviour because no trace shows it; touch
another boss or the shared raid code (it asks in its report); merge, push, amend, rebase, reset or stash; build or touch
Docker, but for navprobe's throwaway container.

## What the go covers

Everything above without asking again for each step: the merges into `Custom` of `rt/os-rebuild`, `rr/shared` and every lane
that passed its review and checks, and the server builds, restarts and test windows for their pulls. Not covered: a push,
a revert, a tactic change, and the three bosses under "later". Those come back as questions, one
message per test window.

## Old mistakes found

Copied into the new code. Nobody checked a recording for what they cost. On 2026-12-26 the user ordered all of them fixed,
one commit each: branch `rr/old-mistakes`, worktree `build-toc-wt/rr-mistakes`, 31 commits, three of them on findings of
the fresh reviewer, merged as `28a7d8489`. Two rows have no commit:

- `HeldRuneSpot`: the user wants the Assembly of Iron unchanged (decision 434), so ask before fixing it.
- `WormSpewHalfArc`: no mistake. Both worms spew the same cone in every difficulty (`spell_cone` and the DBC target type).

Three more came up later, two from the reviewer and one from window 241. The user ordered all three fixed on 2026-12-26
("Yes"), one commit each, merged as `38b8f5668`; 30 pulls of each boss in the first window of 2026-12-27:

- Faction Champions, `UpdatePurge` in `FactionChampionsDefenceDispels.cpp`: the next purger is chosen without asking
  whether he sees the champion. Fix: `IsWithinLOSInMap(champion)` in the filter.
- Flame Leviathan, `IsVentInterrupter` in `FlameLeviathanVents.cpp`: a real player who drives a siege engine is ranked too,
  so the bot drivers wait for him. Fix: rank only members with a bot AI. No test pull
  has a player, so it is checked by reading; the pulls only show that nothing else changed.
- Mimiron, `MimironMover::Flee` in `MimironActions.cpp`: the escape picks its side again on every update. At the edge of a
  mine's clearance one step left blocks the left way and one step right frees it, so the bot turns round about every 0.1 s and
  hardly moves. Shock Blast: 18 to 21 such escapes in 30 pulls of the old code, 19 in window 233, 17 in window 241, and
  nearly every Shock Blast death is one of them (hits: 3, 5, 2 and 10). The victims start to run as the cast begins, so
  `c3c27da43` (melee leave later) is not the cause. Fix: walk on to the chosen landing while the screens pass it.
  Rocket Strike shares the fix (`FleeOrBurn`).

**All three good** in window 244 (build `38b8f5668`), 30 kills of 30 each:

- Mimiron 8:14 (8:17 in window 241). Shock Blast escapes with 6 or more turns (`shock_flips.py`): 0 of 2358; Shock Blast
  deaths 4 in 3 pulls (12 in 8 pulls). Two kills took 10:15 with 10 and 8 deaths, begun by Heat Wave and Rapid Burst as
  phase 2 opened; earlier windows have such pulls too (9:33 to 9:50).
- Faction Champions 4:59, the fastest window of the new code; `fc_settle.py`: 1.9% faster than the old code in this window,
  +1.4% (95%: -2.5 to +10.8 s) over all 129 new kills.
- Flame Leviathan 3:28 (3:29 in window 243, the same round 10 without the fix), no death to Flame Vents.

**Two more on Mimiron, both in the old code too.** The user ordered both fixed on 2026-12-27, the circling in phase 4 too
("Yes but frost bomb is also in P4 so makes sense to make them consistent"): `9f45ff08f` and `3b6b40d27` on
`rr/old-mistakes`, to merge into `Custom` once window 246's build is done, then 30 pulls of Mimiron hard mode in window
247. Frost Bomb blasts hit 20 raiders in window 244 and killed 15 (8 hits in window 241, 14 in window 233). No victim ran a Shock Blast or Rocket Strike escape, so
`c1174aac1` is not the cause. Scripts in `build-toc-wt/perf/_pmon/`: `bomb_victims.py`, `bomb_flips.py`,
`bomb_returns.py`, `bot_legs.py`.

- 14 of the 20 never got 30 yd away (3 of 8 and 0 of 14 before), 13 of them in 4 pulls at phase 2's second bomb.
  `DodgeFrostBomb` picks its leg again every 0.17 s. With the straight ways out screened off (Rapid Burst, fire) it takes
  the one 90° to the side, measured from the bot's new place each time, so the bot circles the bomb at 20 to 22 yd until
  the blast. Fix: `keepsLeg` for the Frost Bomb escape.
- 3 of the 20 had been out and charged back in 1 to 3 s before the blast (4 of 8 and 8 of 14 before): a flames
  dodge took them past 38 yd from the bomb, where `mimiron frost bomb guard` (`NearFrostBomb`) ends, and Charge, Intercept
  or Feral Charge landed them inside. Fix: `mimiron frost bomb charge guard` holds a charge whose way ends in a live
  bomb's blast (`LegBombSafe` from the bot to its target).

Judge window 247 against windows 233, 241 and 244, 30 pulls each:

- `bomb_flips.py`: escapes with 6 or more turns about 0 (9 to 23 in phase 2, 17 to 25 in phase 4).
- `bomb_returns.py`: nobody who had been 30 yd away comes back by a charge.
- `bomb_cost.py`, a bomb: hits below 0.12 in phase 2. In phase 4 the escape leans toward the MK II's target to stay in
  the healers' reach, and a kept way no longer follows him: melee and tanks out of reach at most 0.49 (0.49, 0.14, 0.14),
  deaths in the 20 s from the cast at most 0.48 (0.48, 0.40, 0.28). If worse, tell the user and propose phase 2 only.

| Boss | Where | What | Fix |
|---|---|---|---|
| Hodir | `HodirIcicles.cpp`, `IcicleDodgeDue` | tests only the nearest icicle of each kind, so a spent one can hide a deadly one just behind it | take the nearest dangerous one |
| Hodir | `HodirBuffs.cpp`, `HoldsFrostResistance` | can choose a real player's paladin for the Frost Resistance Aura, and then no bot raises it | choose among bots |
| Hodir | `tools/botobs/bosses/hodir.py` | reads the note `hodir.centre`, which no code writes | remove it from the reader |
| XT-002 | `XT002Targets.cpp`, `PickOf` | can settle on an add out of reach while another one is in reach, and then skips that kind of add | choose among adds the bot may attack |
| Kologarn | `KologarnCommon.cpp`, `RidesStoneGrip` | tests the cast ids 62166/63981, which seem to leave no aura, so its rule never holds (DBC not checked) | test the ride or stun aura (64290/64292) |
| Kologarn | the eyebeam chase check | looks only at the nearest eye | check all eyes |
| Kologarn | off-tank checks | `IsAssistTankOfIndex(bot, 0)` counts dead tanks | ignore the dead |
| Razorscale | `RazorscaleHazards.cpp`, `LeaveWhirlwind` | steps away from the first Sentinel in reach, not the whirling one | pick the whirling one |
| Razorscale | `RazorscaleTanks.cpp`, `SwapMainTank` | returns true when no swap happens (10 s throttle, or every tank with Fuse Armor), so the tanks lose their turn | return whether a tank was picked |
| Razorscale | `RazorscaleActions.cpp` | marks targets with skull and moon raid icons | direct targeting |
| Assembly of Iron | `IronAssemblyStands.cpp`, `HeldRuneSpot` | with Steelbreaker alone, a ranged that turns down the last rune keeps the rune's stopping distance for its ring slot | use the slot's 3 yd |
| Assembly of Iron | `IronAssemblyState.cpp` | the heading of the stack's shift is cleared only once the stack is clear, not at the fight's end | clear it at the end |
| Mimiron | `MimironActions.cpp`, `MidCast` | counts Auto Shot and wands as a cast, so a hunter or wand user who carries the core while no melee damage dealer lives never uses it while shooting | `IsNonMeleeSpellCast(false, false, true)` |
| Mimiron | `MimironActions.cpp`, `MarkAcu` | marks the Aerial Command Unit with a skull, which outlives its target; the 25-man tanks may depend on it | direct target and `OwnTargeting` |
| Freya | `FreyaTanks.cpp`, `BringFreyaBack` | does not ask whether the main tank can walk, so a rooted one loses up to 3 s | ask |
| Freya | `FreyaRoots.cpp`, `BreakRoots` | stops a rooted hunter's Auto Shot even when it already aims at the root | stop it only for another target |
| Freya | `FreyaTargets.cpp`, `TrioAssignment` | counts damage dealers who are not on this map | count those on the map |
| Freya | `FreyaDodges.cpp`, `DragOffNatureBomb` | has no fallback when the floor lookup finds nothing | use the room's fixed floor height |
| Freya | spores and redirects | with two Ancient Conservators up they take the first one found, the target pick the most damaged | one shared pick |
| Flame Leviathan | `FlameLeviathanVents.cpp`, `MayShock` | a real player in a spare siege engine seat can outrank its driver, and then that engine does not interrupt the vents | also ask for the driver |
| Flame Leviathan | `FlameLeviathanTargets.cpp`, `WeaponTarget` | picks the nearest attacker and throws it away while the boss fights; costs only server time | look only when he does not fight |
| Northrend Beasts | `JormungarsCommon.cpp`, `WormSpewHalfArc` | uses Acidic Spew's cone for both worms (nobody compared the two cones) | use the spewing worm's own spell |
| Faction Champions | `FactionChampionsDefenceBattleRes.cpp`, `UpdateBattleRes` | tests line of sight only for the nearest druid, so with a pillar in his way no other druid resurrects | put line of sight in the filter |
| Faction Champions | `FactionChampionsDefenceDispels.cpp`, `UpdatePurge` | keeps one purger for the kill target even when nothing on it can be purged, and he does not help on the others | keep him only when he gets a duty |
| Faction Champions | the Ball and Defence state | not cleared at the end of a pull, so notes such as `fc.grip` and `fc.peel` stay in the trace | clear it in `OnFightEnd` |
| Anub'arak | `AnubarakPursuit.h`, `TeleportBuyS` | only its native test calls it | delete both |
| Anub'arak | class action `set behind` against the row `anubarak leave permafrost` | about 25 times a pull in phase 1 a melee bot walks onto the ice to stand behind its target and is sent off again | an Anub'arak rule that stops `set behind` when the place behind is on ice |
| Mimiron | `MimironBuffs.cpp` | picks the Fire Resistance paladin without asking whether he lives or is on the map | ask |
| XT-002 | `XT002Common.cpp`, `Look` | finds XT-002 through "nearest npcs", which needs line of sight. Behind the scrap pile at the melee drop corner, around (900, -42), a carrier most likely does not see him, so all his rows stop: the bot drops to its out-of-combat actions and stands in a Void Zone for up to 19 hits, about one such stay a pull | find him without line of sight |
| XT-002 | `XT002Carrier.cpp` | `parked` stays set after the debuff ends, so a carrier still in the lot may stop 5 yd from its cell instead of 2 | clear it when the bot carries nothing |
