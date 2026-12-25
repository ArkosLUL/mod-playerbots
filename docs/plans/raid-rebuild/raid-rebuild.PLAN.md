# Raid rebuild: the done Ulduar and ToC bosses with less code

The user's ask (2026-12-25): "I am happy with how simplification turned out for OS so I want to do the same for done
bosses in Ulduar and ToC in an agent loop where you will be orchestrator".

Goal: each boss plays as it does now, costs no more server time, and has clearly less code. The model is the Obsidian
Sanctum rewrite ([os-rebuild](../os-rebuild/os-rebuild.PLAN.md)): 6,083 lines of code became 4,173 (blank lines, licence
headers and includes not counted), and the new code killed Sartharion in 60 of 60 pulls at 25, as fast as the old.

## Status

Planned. Nothing has started: waiting for the user's go on "What the go covers".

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
| 1, the trial | Hodir, XT-002 | 7,308 | first, alone |
| 2 | Auriaya, Razorscale, Ignis, Kologarn | 7,082 | after lane 1's pulls |
| 3 | General Vezax, Flame Leviathan | 9,134 | then |
| 4 | Assembly of Iron | 6,624 | then |
| 5 | Mimiron | 8,953 | then |
| 6 | Lord Jaraxxus, Twin Val'kyr, ToC's `RaidWide` and `Shared` | 9,642 | then |
| 7 | Northrend Beasts | 9,526 | then |
| 8 | Faction Champions | 11,129 | then |
| 9 | Freya | 6,709 | `rt/area-taunts` merged and pulled |
| 10 | Anub'arak | 19,130 | `rt/area-taunts` merged and pulled |
| later | Thorim, Algalon, Yogg-Saron | 42,330 | the progression loop closes them |

**At most two lanes at a time**, one while the progression loop runs two of its own beside a test window: compile checks
of more lanes could freeze the server during pulls.

**A lane may stop.** It first maps the old code and estimates what can go. Under 15% of the code lines, it reports that and
changes nothing: several Ulduar bosses already have one-line triggers, so they may hold less to remove.

## Steps

1. **Obsidian Sanctum first.** Merge `rt/os-rebuild` (four old mistakes fixed, fewer small steps) and pull it: Sartharion 30
   at 25 and 30 at 10, each solo drake 10 at each size. Limits in its plan.
2. **Shared parts**, by the orchestrator, branch `rr/shared`: `OSRows`, `Stand`, `Point`, the per-tick view with `Once` and the
   nearest and lowest pickers move to `src/Ai/Raid/`, with nothing raid-specific in them. Obsidian Sanctum uses them from
   there, with no change in play.
3. **The contract check** becomes a tool in the repo (from the Obsidian Sanctum's script): it compares two git revisions of a
   boss folder and lists every difference in row, trigger, action and rule names, priorities, rule order, note keys and
   numbers. It must read the older form of a row (`e.Node<Trigger, Action>`) and the new one.
4. **Lane brief and script**: `g-rebuild.PLAN.md` in this folder, `build-toc-wt/raid-rebuild-lane.js` on agent type `raid-lane`.
   The brief holds the pattern (one job function drives trigger and action, one view of the fight per bot and tick, the
   tick as the only writer of state, tables instead of copies) and the traps found in the Obsidian Sanctum.
5. **References**: before a lane starts, the orchestrator records per boss and difficulty the kills, clean kills per roster
   design, median kill time, build and item level of its newest full window.
6. **Timing before**: one window of 10 raids a boss with `pmon` on, before lane 1 merges.
7. **Each lane**: worktree `build-toc-wt/rr-<lane>`, branch `rr/<lane>`; map, rewrite, contract check, `pb-check`, native tests,
   docs, commit; review; the orchestrator reads the result, checks again on current `Custom` and merges.
8. **Pulls**: 30 a boss at the difficulty of its reference, more where the reference has a second one. The other loop's
   session holds the server, so each window is agreed with it.
9. **Verdict** per boss against its limits. Missed: read the traces, fix the cause. No cause found after one round: ask the
   user about a revert, which is one commit.
10. **Timing after** the last lane, then the lasting facts move to the docs and this plan goes.

## Limits a boss must meet

- Kills and clean kills: no roster design under 8 of 10, and no design more than one kill under its reference.
- Median kill time at most 3% over the reference, on the same item level.
- Every row that ran in the reference pulls still runs (`postmortem.py --coverage`).
- The raid's share of bot time does not rise between the two timing windows.

The Ulduar and ToC rosters go back to item levels 14 and 15 before these pulls, as the progression loop already plans: they
stand higher now, which would hide a loss.

## What a lane never does

Change a coordinate, distance, time or threshold; change tactics; remove a behaviour because no trace shows it; touch
another boss or the shared raid code (it asks in its report); merge, push, amend, rebase, reset or stash; build or touch
Docker, but for navprobe's throwaway container.

## What the go covers

Everything above without asking again for each step: the merges into `Custom` of `rt/os-rebuild`, `rr/shared` and every lane
that passed its review and checks, and the server builds, restarts and test windows for their pulls. Not covered: a push,
a revert, a tactic change, fixing an old mistake, and the three bosses under "later". Those come back as questions, one
message per test window.

## Old mistakes found

None yet.
