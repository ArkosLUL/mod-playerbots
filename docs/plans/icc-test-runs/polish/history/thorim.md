# Polish history: Thorim

Older rounds of [the polish log](../thorim.md), oldest first. Rounds 1-69:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/thorim.md` and
`history/thorim.md` beside it.

## Round 70 (proposals 5 and 6 of `ulduar-speedrun-study.PLAN.md`)

**Read:** the 63 traces of `9aed8c1b4` (the reader's `--gauntlet` and
`--corridor`, per-leader timelines), window reports `w197-thorim.md` (4 valid
pulls of 37, the server froze) and `w198-thorim.md` (26 pulls, all valid), the
study's `facts/thorim.md`. Its figures repeat: gate to pack 1 13.1 s, pack 1
dead to pack 2 6.0, pack 2 dead to the Colossus 10.4, the tank 8.7 s late to the
arena.

**Deaths** (`w198`): Thorim's melee 169, Chain Lightning 36, Lightning Charge
23, Unbalancing Strike 11, Frostbolt 8, Blizzard 7, Volley 6, Frost Nova 4.

**Verdict on R69:** held (State).

**Proposal 5, what was measured.**

- The tank reached the jump 26.9 s after the Giant's death in every design, the
  rogue or cat the trigger at 17.5. The first bot now waits for the tank.
- From a bot's arrival to phase 2 it's 3.1 s p50 and 5.4 s at most, so the wait
  ends 6 s before Touch of Dominion does.
- 2 bots were stunned by a Paralytic Field in 61 pulls: a walk turning 6 yd
  before `BALCONY_2` passes 13.6-14.5 yd from the bunny, and the field reaches
  13.6. Corners 2 and 4 now turn within 2 yd, which leaves 15.5 yd or more.
- Speed doesn't change the path: each leg is one pathed walk to a waypoint, the
  next is ordered inside that waypoint's tolerance.
- Sprint and Dash were on cooldown when the Giant died (last used 169 s and 24
  s before, p50). `thorim gauntlet sprint hold` saves them for the run.

**Proposal 6, what was measured.**

- The squad was at the gate as it opened, then trailed 16-25 yd: it only walked
  once the leader was 25 yd ahead.
- The tank stood where a pack met him. With him at y −290 or deeper when pack 1
  died, pack 2 took its first hit after 4.7 s, else after 7.7 s; pack life was
  the same, 15.4 and 15.5 s.
- `603_405` had two packs up for 9.4 s. In `603_306` a guard on a ranged bot was
  still alive as the leader walked on.
- The gather before the Colossus cost 1.2-2.1 s.

**Fix.** Followers walk once 5 yd behind the leader (corridor only). A tank with
every engaged guard on him walks on to the pack's own spot. An idle pack may be
opened by the leader, or by a ranged damage dealer no nearer to it than he is.
The leader stands while any corridor mob near him is in combat. The gather
before the Colossus is gone.

**Review.** A timed release nobody used before Sif left is taken back: it stayed
open for good, so the next bot there would have started phase 2 without the tank.
`thorim balcony wait` also blocks reaches (`reach spell` turned a healer or
ranged bot back in the hallway in 21 of 54 pulls) and the harmful area spells the
core flags positive. A damage dealer drops an idle pack once the leader is behind
him or fighting. Watch in the next window that no gauntlet healer stands out of
heal range during the wait.

**New coordinates** (for navprobe): left (2235.4, −338.0, 412.1348) and right
(2221.6, −338.0, 412.1348), the second pack's spot, a new pair before the pull
line, 9 yd past the old sixth. Bots stood within a yard or two of both in the
traces. None moved.

**The next window should show** (`--pace`, p50): gate to pack 1 ≤ 10.5 s, pack 1
dead to pack 2 ≤ 4.5, pack 2 dead to the Colossus ≤ 7.5; Giant dead to the tank
at the jump ~18-21 s (26.9); the tank in the arena within ~2 s of phase 2 unless
the timer released it; nobody in a Paralytic Field; hard mode kept in 90%. The
first gap may stop near 11.5 s: a lane change on that walk still costs ~3 s
(below).

**Back out:**

- Proposal 5 if hard mode is kept in fewer than 76%, or if a squad member is
  caught in a Paralytic Field on the run.
- Proposal 6 if phase 1 deaths pass 0.3 a pull (0.11 now), or if two packs are
  up in more than 1 pull in 30.
- Retune first: `ULDUAR_THORIM_DOMINION_LEAD_MS` 6000 up to 8000 if a timed
  release starts phase 2 past 150 s; `ULDUAR_THORIM_CORRIDOR_FOLLOW_DISTANCE` 5
  up to 10 if followers take pack aggro.

**Seen, not fixed here:**

- The leader's walk and his Runic Smash dodge pull against each other: the dodge
  goes to the waypoint he stands at, the walk to the next, so they alternate and
  a lane change costs up to ~3 s. It's most of what is left between 13.1 and 9 s
  to pack 1 (9.0-9.3 without a lane change, 12.1-12.6 with one).
- Lightning Shock from a Charge Orb beside the trigger hits a waiting bot for
  ~2.2k a tick, 46 ticks in 63 pulls. A longer wait takes more of them.

**Question for the user:** may the bear tank of B and C run the hallway in Cat
Form with Dash? It would save ~5 s more, but he could land beside Thorim out of
bear form. Recommended: not now, look at the boots first.

**Verdict** (window 213 on `d7cf9fb65`, 62 pulls; 63 of windows 197 and 198 in
brackets): hard mode kept in 61 (48), hard-mode kills 43 (33): A 19 of 22 (18 of
22), B 9 of 20 (8 of 20), C 15 of 20 (7 of 21). `--pace` p50: gate to pack 1 10.8
s, pack 1 to 2 5.5, to the Colossus 8.6, each short of its mark by 0.3-1.1 s;
the first bot at the trigger 6 s sooner, the tank at the jump still 27.0 s (mark
18-21), so the bot waits 16 s for it; the tank in the arena 2.8 s after phase 2
(8.7). No stun on the run, no two packs up, 0.09 deaths a pull before phase 2.
**Both proposals hold, no back-out met.**

**Why the tank still needs 27 s:** it runs the whole way at 7.0 yd/s. The 30
rosters' gauntlet tanks (20 bears, 10 DKs) wear a stamina boot enchant (1075, two
2793), none Nitro Boosts (3606), though every one has Engineering 450. With them
the run should take about 19.5 s (5 s at +150%), the mark this round set. A roster
gear change, so the user's call: **no** (plan decision 405). He drags the Runic
Colossus back to his doors instead. The Cat Form question stays unasked.
