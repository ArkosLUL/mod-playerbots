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

## Round 71 (the two Thorim points of plan decision 405)

**Read:** window reports `w213-thorim-25n-job3.md` and `-job8.md` (62 valid
pulls, `d7cf9fb65`), all 62 traces through the new `--doors`; 355 traces for the
floor and the sight lines on the ramp.

**Deaths** (62 pulls): Thorim's melee 478, Chain Lightning 98, Lightning Charge
68, Volley 31, Unbalancing Strike 30, Blizzard 19, Frostbolt 17. Five in the
gauntlet squad before phase 2.

**Verdict on R70:** held in all three designs (State).

**Fix, the Colossus** (`ef642c116`). Once he hits the bot leader, the leader
walks to 5 yd off his doors: forward past him, then backwards facing him.

- The corridor smash is off from his engage, so lanes and dodge are done with.
- His Smash cone points at the leader (cast in 27 of 64 pulls). Healers stop 15
  yd short of the leader, ~10 yd behind the giant, as before.
- The side doors summon nobody in this core. The ramp's guards idle behind shut
  doors, 28 yd or more from the spot.

**Fix, the Giant** (`41c3196d6`). He's pulled down as today. With the last ramp
add dead the leader backs him up ~48 yd, 11-12 s at 4.5 yd/s of the ~19 s he
still lives, to 10 yd off his doors.

- Casters on the ramp often lose sight of him over its crest, so ranged climb
  behind him, 14 yd short, to a spot 29 yd from the tank's, outside Stomp's 10
  yd. Melee follow by reach.
- The balcony walk opens only at his death, though the squad then stands on its
  side already.

**Under a real player's lead** (review) the gauntlet's bot tank walks both too:
the holds are keyed on it, the ranged's climb on any tank holding the Giant, and
healers trail that tank meanwhile. The Colossus stays put while a corridor pack
still fights (a player's early pull; 0 of 355 bot pulls). A raid of bots alone
plays as before the review.

To back out one giant, revert its review commit and then its own, tried without a
conflict: Colossus `50680f647`, `ef642c116`; Giant `4ea374c8d`, `41c3196d6`. Both
need `5012a58c0`, the backpedal, which does nothing by itself. Nothing has run on
a server yet.

**New coordinates** (for navprobe):

- Colossus's door spot (2227.7, −408.0, 412.1348): bots stood there in 60 pulls.
- Giant's door spot (2142.0, −425.5, 438.247): on the bots' line to the balcony.
- Ranged's spot (2168.0, −438.0, 438.1): bots stood there in 96 pulls.
- Walks: (2227.7, −389) to the Colossus's spot; (2187.79, −432.78, 426.39) to
  the Giant's; the ramp's foot (2207, −430) to the ranged's; the Giant's spot to
  (2141, −408), `BALCONY_1`.

**Next window must show** (`--doors --window`, p50 unless it says a pull):

| | Now | Aim | Back out |
|---|---|---|---|
| Colossus dead, yd from his doors | 27.8 | ≤ 12 | |
| Colossus alive, s | 19.7 | ≤ 20 | > 22 |
| No target in it, s a damage dealer | 0.0 | ≤ 1 | |
| His death to the Giant on the tank, s | 16.5 | ≤ 13.5 | > 15.5 |
| Colossus Smash hits a pull | 0.40 | no more | > 0.8 |
| Corridor Runic Smash hits a pull | 1.69 | no more | |
| Giant dead, yd from his doors | 53.7 | ≤ 22 | |
| Giant alive, s | 24.6 | ≤ 25 | > 27 |
| No target in it, s a damage dealer | 0.6 | ≤ 2 | > 4 |
| Last add dead to the tank at his doors, s | - | ≤ 14 | |
| His death to the tank at the jump, s | 27.0 | ≤ 21.5 | > 25 |
| Stomp hits on ranged and healers a pull | 3.89 | no more | > 6 |
| Colossus dead to the tank at the jump, s | 74.2 | ≤ 66 | |
| Tank's steps facing Colossus / Giant, % | 85 / 87 | ≥ 90 | |
| Gauntlet deaths before phase 2 a pull | 0.08 | no more | > 0.25 |
| Hard mode kept, % (61 of 62) | 98 | ≥ 95 | < 90 |
| Hard-mode kills, % (43 of 62, window report) | 69 | no fewer | < 55 |

A giant's own row takes out that giant's commit. The last three rows take out
the giant the deaths or the lost seconds came from, both if that can't be told.

**Retune first:** `ULDUAR_THORIM_RUNE_GIANT_TRAIL_RANGE` 32 down to 28 if ranged
stand without a target on the climb; the Giant's door spot up to 5 yd down the
ramp if melee lose him.

**Seen, not fixed here,** ranked:

1. Healers stand 7-10 yd from the Giant, inside Stomp (26k a pull): their trail
   stops 15 yd short of the tank, and he's between them.
2. A lane change on the walk to a pack costs up to ~3 s: the smash dodge goes to
   the waypoint the leader stands at, his walk to the next.
3. Healers may lose sight of the tank for ~2 s as he backs over the crest. Not
   seen yet, watch his health there.
4. Lightning Shock from a Charge Orb by the trigger hits a waiting bot for ~2.2k
   a tick. A shorter tank run makes that wait shorter.

## Round 72 (decision 409 a and b, on `3cb359172`, judged on `f43c5bc90`)

**Read:** `w214-thorim.md` (30 valid pulls) and all its traces, against the 62
of `d7cf9fb65`, by `--doors --window` and scripts of the tank's track, the
melee's distance and damage by distance, and the cooldowns cast. Round 71's
verdict: State.

**Why the giants live longer:**

1. **Cooldowns.** On `d7cf9fb65` the squad used 2.8 a pull on the giants, none on
   `f43c5bc90`: on the Colossus Bladestorm 0.9, Cold Blood 0.8 and Kill Command
   0.6, on the Giant only Kill Command 0.5. Starfall 0.7 went on the ramp's guards
   between them. So this is the Colossus's 4 s, hardly the Giant's 6.
2. **Ranged behind the climbing Giant** (review). After the last ramp add they
   stand with a target 66 dealer-seconds a pull (85), walk 17 (3) and are blind 20
   (2): he passes the crest, they are below it. The largest loss, and neither fix
   touches it; a shorter trail doesn't either (State, rejected).
3. **Melee off the Giant.** Up to 11 yd they deal 5-7k a second, past 13 yd 1.7k
   in the drag and 2.1k at the doors. The figure of 9 yd in the last verdict was
   too tight: at 9-11 yd they still hit in full. Lost: 7.2 melee-seconds a pull in
   the drag, 5.3 at the doors. Within 11 yd 68.7% of his life (84.4%).

**Fix a, the cooldowns.** `thorim giant cooldown trigger` / `action`
(`Jobs/ThorimCooldowns.cpp`) at `ACTION_MOVE - 1`, under every mover and safety
row: a living damage dealer of the gauntlet squad whose target is the Colossus or
the Giant, in combat and in reach, casts its class's one of the six through
`DoSpecificAction`. That passes every multiplier, so the row keeps the fight's own
blocks: phase 1 only, past the portcullis, no balcony wait, no Runic Barrier bail,
no Runic Smash dodge due. Note `thorim.burst`.

**Fix b, the Giant's door spot:** (2142.0, −425.5, 438.247) to **(2146.2, −428.0,
438.247)**, 4.9 yd down the ramp, 15 yd from the doors. In all 30 pulls the tank
walked over it. What hangs on it: the ranged's spot is 24 yd from it (29), so they
stand ~18 yd from the Giant, outside Stomp's 10; the camp there is taken at the
same point of the climb; the unreachable step's 12 yd move along; the walk to
`BALCONY_1` is 3 yd longer (20.7).

**Reader:** `--doors` has the melee's share within 11 yd of the Giant, the ranged's
standing with a target and the cooldowns on both giants, and counts the tank at the
doors within 19 yd (14).

**New coordinate** (for navprobe): (2146.2, −428.0, 438.247). Walks: (2187.79,
−432.78, 426.39) to it, and it to (2141, −408), `BALCONY_1`.

**Next window must show** (30 pulls, `--doors --window`, p50 unless it says a pull):

| | No drag | Drag, no cooldowns | Aim | The drag goes |
|---|---|---|---|---|
| Colossus dead to the tank at the jump, s | 74.2 | 70.9 | ≤ 66 | > 70, both |
| Colossus alive, s | 19.7 | 23.9 | ≤ 20 | > 22, his |
| Giant alive, s | 24.6 | 30.2 | ≤ 25 | > 27, his |
| Gauntlet deaths before phase 2 a pull | 0.08 | 0.17 | ≤ 0.1 | > 0.25, both |
| Hard mode kept, % | 98 | 100 | ≥ 95 | < 90, both |
| Melee within 11 yd of the Giant, % | 84.4 | 68.7 | ≥ 75 | |
| Ranged standing with a target on the Giant, % | 93.6 | 67.4 | ≥ 85 | |
| Cooldowns on both giants a pull | 2.8 | 0 | ≥ 3 | |
| Hard-mode kills of 30 | 21 | 20 | ≥ 24 | |

- The Giant's two aims may well be missed: his ranged lose as long on the climb as
  before. Then his drag goes and the Colossus's is judged by its own row.
- The drag out: revert R71's review commit, then its own. Giant `4ea374c8d`,
  `41c3196d6`, tried on this round: one conflict in `ThorimCommon.cpp`, drop both
  spot lines. Colossus `50680f647`, `ef642c116`: clean.
- The cooldown row out: hard kills under 17 of 30 with the clock at 70 s or
  better. Phase 2 starts 20-95 s after such a cast, so Empower Rune Weapon (5
  min), Feral Spirit and Cold Blood (3 min) are missing from its opening.

## Round 73 (predictive tank healing, on `d9b1a7f9f`)

**Read:** `w215-thorim.md` (30 pulls, `0a1cfda74`, the first with round 72),
`w214-thorim.md` (30, `f43c5bc90`), `w213-thorim-25n-job3.md` (30, `d7cf9fb65`),
all their traces. The baseline is `w214` and `w215`: the brief's 60 pulls are
these two, not `w213`.

**Verdict on R72** (`--doors --window`, p50, against its own table):

| | Was | Aim | `0a1cfda74` |
|---|---|---|---|
| Colossus dead to the tank at the jump, s | 70.9 | ≤ 66, out > 70 | 72.2 |
| Colossus alive, s | 23.9 | ≤ 20 | 19.4 |
| Giant alive, s | 30.2 | ≤ 25, out > 27 | 30.6 |
| Gauntlet deaths before phase 2 a pull | 0.17 | ≤ 0.1 | 0.03 |
| Hard mode kept, % | 100 | ≥ 95 | 97 |
| Melee within 11 yd of the Giant, % | 68.7 | ≥ 75 | 70.0 |
| Ranged standing with a target on him, % | 67.4 | ≥ 85 | 68.5 |
| Cooldowns on both giants a pull | 0 | ≥ 3 | 5.3 |
| Hard-mode kills of 30 | 20 | ≥ 24 | 22 |

The cooldowns gave the Colossus his 4 s back. The Giant's spot gave nothing, as
round 72's review expected. By its row his drag would go, the user keeps it.

**Failure.** A tank from 60% health or more to dead within 4 s, 70% of the raid
up: 33 of 60 pulls, 58 deaths, 53 to his melee, median 4 hits in 2.8 s for 74k,
p50 +187-190 s into phase 2. A 16 of 20 hard kills with 6 such pulls, B 12 with
16, C 14 with 11. A cast heal for the tank was under way at 33.3% of his 5,924
hits on one, and at the first hit of such a death in 13 of 58.

**Root cause.** A swing takes 15-17k at p50 and 25-28k at most at 10 stacks, one
every ~0.6 s of his timer with 38-47% landing. Healers cast once they see the
damage, 1.3-1.8 s late.

**Fix.** The Lich King's prediction moved to `RaidPredictiveHealing.{h,cpp}`
(its own commit, him on it unchanged; its reader half to `raidobs/healing.py`),
and Thorim on it: `Jobs/ThorimPredict.cpp`, two rows over the strike heal.

- Who: the paladin, then the shaman, by the replay below. Rule: `thorim.md`.
- Shared code Thorim added: a later swing counts by `laterShare` in heals ahead;
  a queued next-swing strike by its weapon percent.

Replayed on the hard pulls of the 60 (tank deaths outlived of A 23, B 60, C 38;
casts a minute per design):

| Who, which swings | A / B / C | Casts |
|---|---|---|
| Paladin and shaman, next only | 13 / 37 / 19 | 15 / 16 / 9 |
| **Both, later ones at 0.4** | **14 / 39 / 24** | 25 / 27 / 14 |
| Paladin alone | 12 / 28 / 0 | |
| Shaman alone | 12 / 31 / 24 | |
| Both and the druid | 17 / 39 / 19 | |
| Both, floor 30% | 15 / 34 / 22 | 18 / 20 / 11 |
| Both, floor 50% | 14 / 36 / 22 | |

The replay only has the added heals, no spike answers, and takes 17.6 / 17.1 /
9.4 casts a minute off the raid. That is the risk to watch.

**Next window must show** (30 pulls, `--ahead --window`):

| | `f43c5bc90` + `0a1cfda74` | Aim | Out |
|---|---|---|---|
| Pulls with such a death | 33 of 60 | ≤ 8 of 30 | |
| Cast heal under way at his hits, % | 33 | ≥ 60 | |
| Hard kills | 42 of 60 | ≥ 24 of 30 | |
| Healer mana at +120 / +160 s, % | 48 / 36 | no less | < 40 / < 28 |
| Raid deaths before the first tank death a minute | 0.89 | no more | > 1.2 |

- Each pull's mana counts only while no tank has died. Deaths go by the minute:
  tanks who live longer leave more time to die in (2.70 a pull before). The two
  windows apart read 48/35 and 47/37%, 1.10 and 0.69 a minute, so the out lines
  sit past that spread.
- **Retune before the way out:** mana low: the floor from 40 to 30 (replay:
  18-20 casts a minute, B 34). Raid deaths up in A and B: their shaman spikes only
  (`HEALERS_FOR_TWO_AHEAD` over 4), as his Chain Heals are the raid's.
- **Way out:** delete the two `Node` lines in `ThorimDefinition.cpp` and the
  `ThorimTickPrediction` call; the shared code stays for the others.
- Review: the two places were counted off bot healers only, so a player healer
  could take one away. A spike answer that fell back to another heal ignored the
  mana kept for a late hold's external.
- Look at: `broken` over 10% of the casts (a lit orb's cast break beats the heal
  ahead); a paladin's casts on the raid through his Beacon.

## Round 74 (decision 424: the shared heals ahead, Lightning Charge)

**Read:** `q-thorim-1.md` (30 pulls, `24171ceaa`, round 73's first, no server
freeze), all its traces, by `--ahead --window`; part 4 of `g-predict.PLAN.md`,
measured on the same pulls.

**Verdict on R73.** It helps, no back-out met, two aims missed:

| | Before | Aim, out | `24171ceaa` |
|---|---|---|---|
| Pulls with a tank dead within 4 s | 33 of 60 | ≤ 8 of 30 | 16 of 30 (A 3, B 7, C 6) |
| Cast heal under way at his hits, % | 33 | ≥ 60 | 43 |
| Hard kills | 42 of 60 | ≥ 24 of 30 | 21 (A 10, B 4, C 7) |
| Healer mana at +120 / +160 s, % | 48 / 36 | out < 40 / < 28 | 50 / 33 |
| Raid deaths before the first tank death a minute | 0.89 | out > 1.2 | 0.77 |

27 such deaths, a median 4 hits in 3.0 s for 77k; at the first hit of 11 a heal
was under way. The heals land, and the bursts are still bigger than one heal.

**Root causes** (the brief's, each replayed on the 30 pulls):

- *Two healers for one hit.* `PlanAhead` counted only gains landing before the
  hit, and a heal ahead lands 0.3 s after it: 11.9% of the landed ones came
  within 0.7 s of another healer's, 30% overheal on the second (14%).
- *A later cast taken for the heal ahead*, by spell id: 16 of 1,230, 6 of them
  let go though they were none.
- *Lightning Charge was not in the forecast*: a median 34% of a tank's health,
  the tank at 97% as it lands. Of its 77 big hits 35% met a cast heal, of all
  763 big hits 59%.
- Casts broken for a spike: 13, none on anybody under 25% or dead after it.

**Built.** Shared (`RaidPredictiveHealing`, items 1-4 of the brief): a hit whose
heal is on its way is answered, unless that heal leaves the tank under the floor
as the next hit comes; a healer's cast is followed, not its spell; a spike
breaks no heal on a dying member, else the healthiest target's first; Beacon of
Light copies count where they land. His own: `AddLightningCharge`
(`ThorimPredict.cpp`), the hit due as the lit orb's timer runs out, for each tank
in the 40° half cone. That cone named 137 of 141 tank hits a second before, 9 falsely.

**Replayed** (one healer a hit; nobody freed does anything else, so a floor):

| | Before | After |
|---|---|---|
| Heals ahead landed | 958 | 839 |
| Within 0.7 s of another's, % | 11.9 | 4.9 |
| Overheal, all / the second, % | 16 / 29 | 14 / 22 |
| Big hits with a direct heal under way, % | 57.7 | 57.3 |

What is left are tanks under the floor even with the first heal, which take two on
purpose. Lightning Charge: 77 of 83 big ones would leave the tank under 40% with
a swing beside them, and 26 of those without a heal had a healer free as the orb lit.

**Next window must show** (30 pulls, `--ahead --window`; the lines from "heals
ahead landed" down, each beside its value here):

| | `24171ceaa` | Aim | Out |
|---|---|---|---|
| Heals ahead within 0.7 s of another's, % | 11.9 | < 4 | |
| Big hits with a cast heal under way, % | 59 | no fewer | < 54 |
| Heals followed onto a later cast | 16 | 0 | |
| Broken for a spike on a target under 25% | 0 | 0 | |
| Lightning Charge's big hits with a cast heal under way, % | 35 | ≥ 50 | ≤ 35 |
| Pulls with a tank dead within 4 s | 16 | ≤ 8 | |

R73's mana and raid death lines keep judging the whole.

- **Then the comparison**: the same build with `Playerbots.RaidPredictiveHealing`
  off, 30 pulls, the same number of raids. The reader splits a window by it. No
  fewer such deaths or no more hard kills with it on: the heals go (R73's way out).
- **Way out:** big hits under 54%: one healer a hit (`363a6dacc`). Lightning
  Charge at 35% or less: delete `AddLightningCharge` and its call.
- **Pointing elsewhere:** big hits met as aimed and the bursts still there: 77k in
  3 s is more than the two heals ahead bring, so the holder's saves are next.

**Shared code:** the four items, the switch and the reader, all in the brief.
**Navprobe:** no new coordinate. **Questions:** none.

## Round 75 (why B wins 3 of 10 where A and C win)

**Read:** the window's 30 pulls on `eda8d51cc` by `--ahead`, `--doors`, the new
`--opening` and `--campcone`, each B pull's opening and deaths. 10 / 10 / 10
pulls, heals ahead on.

**Verdict on R74: kept.** No back-out met, most aims missed:

| | `24171ceaa` | Aim, out | `eda8d51cc` (A / B / C) |
|---|---|---|---|
| Heals ahead within 0.7 s of another's, % | 11.9 | < 4 | 6.2 (7.6 / 9.2 / 0) |
| Big hits with a cast heal under way, % | 59 | out < 54 | 55 (64 / 62 / 39) |
| Heals followed onto a later cast | 16 | 0 | 5 of 952, none let go |
| Broken for a spike on a target under 25% | 0 | 0 | 0 |
| Lightning Charge's big hits with a cast heal, % | 35 | ≥ 50, out ≤ 35 | 42 (60 / 56 / 29) |
| Pulls with a tank dead within 4 s | 16 | ≤ 8 | 12 (1 / 8 / 3) |

Healer mana 50 / 33% and 0.81 raid deaths a minute pass R73's lines. B meets more
of its big hits than C, so more healing isn't what B lacks. The comparison with the
setting off is still to be run.

**Root causes.** B's seven wipes are two kinds:

1. *A late opening* (219, 230, 236; also the kills 224, 239). Thorim stood over
   10 yd off the tank spot for 9.3 s a pull after +10 s in B, 1.0 in A and 1.2 in C.
   Heroism came at +25-32 s, he kept 4-5 points more health to +150 s, and the
   three wipes ended with him at 0.5, 5 and 2%. B's other five kept A's pace to
   +150 s (24.8% left, A 24.9), so this is B's damage gap.
   - `tank face` took back each step of the tow, 0.1-0.3 s after it: 48 orders
     from +10 to +33 s in 239, 17 in 224. B's warrior suffers most, as he taunts
     from melee range far out.
   - Melee took him back as the taunt ran out (a death knight held him from +13
     to +31 s in 219). The class redirects are off here, and 31 of 88 Tricks and
     Misdirections went to damage dealers.
   - In 230 he stood 8.1 yd from the spot, 0.1 past the wait's radius.
2. *A healer dead first, then the bear* (221, 222, 228, 234; the healer in 230 too):
   the bear was B's first tank to die in all four, at +147-203 s. None of B's three
   kills lost a healer before that. The five pulls' healers fell to Lightning Charge
   (2), Chain Lightning (2), Sif's Frostbolt, Volley and Frost Nova (1 each).

*The camp in the cone, every design*: 27 hits, 22 dead. 13 came after an `avoid
aoe`, `flee` or reach walk, 11 as Frost Nova's step ended under a lit orb and sent
the bot home across the cone (three at once in 230).

**Built**, all in Thorim's folder:

- Tanks: `tank face` blocked in phase 2, reach and charge blocked while he hits the
  bot off the spot.
- Rogues and hunters redirect to the holder, or the anchor tank (the main tank
  without one), from his landing to +40 s; the class Tricks held from the balcony
  release on.
- The ranged's opening ends with him within 10 yd of the spot (8).
- Under a lit orb: no `avoid aoe` or `flee` for the camp, no reach walk from inside
  the cone, no walk home across it (`thorim.conestay`), and a Frost Nova step
  crosses it only if it beats it. Bots stand and cast more, walk less.
- Review: a step still under way as its 6 s window ends is walked on, if it's the
  nearer way out of the cone. 230's three were 16-33° off the orb on their way out,
  still moving, when it turned them back through it; `conestay` holds only a bot
  that stands outside.

**Next window must show** (30 pulls, `--opening` and `--campcone`):

| | `eda8d51cc` (A / B / C) | Aim | Out |
|---|---|---|---|
| Off the tank spot after +10 s, s a pull | 3.9 (1.0 / 9.3 / 1.2) | ≤ 1.5 each | ≥ 3.9 |
| Home after +20 s, pulls | 5 (0 / 4 / 1) | ≤ 1 | |
| `tank face` walks | 181 | 0 | |
| His swings on a non-tank to +45 s | 55 (0 / 25 / 30) | ≤ 25 | ≥ 55 |
| Heroism after +20 s, pulls | 7 | ≤ 2 | |
| Lightning Charge hits / deaths in the camp | 27 / 22 (B 19 / 15) | ≤ 12 / 8 | deaths ≥ 22 |
| Class walks of the camp under a lit orb | 289, 138 of them reach walks from outside the cone, not blocked | ≤ 140 | |
| Hard kills | 21 (8 / 3 / 10) | B ≥ 6, all ≥ 24 | |

- **Way out:** off the spot or non-tank swings at the out line: the redirect node
  and `thorim tricks hold` go. Camp cone deaths at it, or Blizzard kills 5
  or more ranged and healers in 30 pulls (0 now): the two camp blocks and `conestay` go. Over 4
  chain deaths before +30 s (1 now): the radius back to 8.
- **Pointing elsewhere:** B's openings on time and still under 6 kills: the second
  kind is what's left, B's healers first, then the bear's holds.

**Looked at, not built:** the swap (after an avoided strike 2 of 14 longer holds
died, 19 of 133 swapped ones did); the holder's own saves (at the first tank deaths
only 234's bear had some unused; B's warrior had Enraged Regeneration in 219, 236
and 239, but it needs an enrage and heals 30% over 10 s against 88k in 3 s); the
chains at +117 s (7 lethal, 13 dead, no one cause); a chain wait that stops a bot
where it already bridges (228, two dead).

**Shared code:** none but the reader. **Navprobe:** no new coordinate.
**Questions:** none.

## Round 76 (B without a battle rez, the camp rooted on its way back)

**Read:** 60 pulls of round 75's code, 30 on `60f627b19` and 30 on `aeb1f818d`, by
`--opening`, `--campcone`, `--ahead` and the new `--novaroots` and `--rebirths`. The
analyst's figures were rerun. The brief's "B 3 of 10 on `60f627b19`" is `eda8d51cc`'s,
before round 75; `60f627b19` is the 9 of 10.

**How much of B's 9 against 4 is chance:** at B's 13 of 20, two sets of 10 differ by 5 or
more in 3% of cases (Fisher p 0.057). So it may be chance or the server (136 hitches of
0.5 s in the second set, none in the first), and either set alone misleads. B's gap is
real: 13 of 20 against 38 of 40 (p 0.004).

**Verdict on R75: kept.**

| | Aim, out | `60f627b19` | `aeb1f818d` |
|---|---|---|---|
| Off the tank spot after +10 s, s a pull | ≤ 1.5, ≥ 3.9 | 0.2 (B 0.6) | 0.8 (B 1.5) |
| Home after +20 s; `tank face` walks | ≤ 1; 0 | 0; 0 | 0; 0 |
| Swings on a non-tank to +45 s | ≤ 25, ≥ 55 | 11 | 20 |
| Heroism after +20 s, pulls | ≤ 2 | 2 | 4 |
| Camp cone hits / deaths | ≤ 12 / 8, deaths ≥ 22 | 11 / 8 | 28 / 23 |
| Class walks of the camp under a lit orb | ≤ 140 | 102 | 133 |
| Hard kills (B) | ≥ 24 (6) | 27 (9) | 23 (4) |

The second set's 23 camp deaths pass the out line, but the two sets together make 15.5 in
30, and one of the 39 hits followed a class walk. The blocks do their job; what's left
comes from the walk below. They stay.

**What came first in B's seven losses** (s into phase 2). None had a late opening.

| Pull | First | Left |
|---|---|---|
| `603_258` | healer to Frost Nova +117, two ranged by +121 | 1.2% |
| `603_251` | healer to Volley +79, the bear +103 | 20% |
| `603_249` | shaman and three melee to Volley and Blizzard +45, chain +118 (3) | 8.7% |
| `603_244` | hunter to his strike +7, chain +102 | 6.4% |
| `603_319` | Lightning Charge +46, chain +103 (3) | 8.2% |
| `603_323` | melee +18, chain +72, Lightning Charge +76 and +91 | 24% |
| `603_325` | chain +42 (2), chain +193 (5) | 1.1% |

Chain Lightning isn't B's own: before the first tank death it kills 1.00 / 1.15 / 1.10 a
pull. The scoreboard counts failed pulls only, and A has none.

**Root causes:**

1. *No battle rez.* B's one Rebirth besides the bear's is its Balance druid's, and
   `caster form` does nothing at 65% mana or less: 415 failed tries in 9 of 20 pulls, all
   at or under 65%, 8 of them without one cast. A's Balance druid fails too (37 tries), but
   A and C have a Restoration druid.
2. *The camp walks back into Frost Nova.* 97 camp bots were rooted, and 63 of them had
   stood clear of her. As the orb lights 0.7-1.8 s before the root, the step point falls
   in the cone, no other is found, and the shelter walk leads through her. 46 of the 63
   were on it or on the walk home from the opening, 15 on a Blizzard escape, 2 on no walk the trace names.
   The cone hit 19 and killed 11 (A 5, B 3, C 3). `eda8d51cc` had 25 of 52, 5 dead.
   Of 26 with a known orb, 23 could still leave the cone after the root at run speed,
   12 under Sif's slow.

**Built**, all in Thorim's folder:

- `ThorimFrostNovaWalkHeld`: a camp bot clear of her stands while its walk would have it
  within 15.5 yd as the root lands (read off her cast), with no cast started in the lit
  cone. It walks if that ends outside the cone and waiting wouldn't beat it. Bots stand
  up to ~2 s more.
- `thorim rebirth form`: a moonkin or cat, never a tank, drops the form and casts
  Rebirth in one action, with the corpse in reach and sight and the mana for it.
- Review: the healers' own rows (heals ahead, spike and strike heals) escaped the lit
  cone's cast hold and now follow it, and failed tries count the new row's too.

**Result** (window 243, 30 pulls on `b2819878e`): camp cone deaths 7, failed Rebirth tries 9, B's Rebirths 7: met. Rooted 46, back in
after standing clear 22, 2 of them dead: short, 2 under the out. B's damage dealers dead 77 s a pull, 7 hard kills: short. Both changes
stay. In B's 3 losses Chain Lightning took 10 of the first 18 dead, so its camp and ring crossings (item 2) are the next round.

**Again on window 245** (`177bcd0c2`: the same rules, Rebirth's form drop now shared; 30 pulls): hard kills A 9, B 6, C 9. Rooted
31, back in 20, 3 of them dead; camp cone deaths 11 (C 7); failed tries 0, B's Rebirths 7, its damage dealers dead 63 s
a pull. No figure at an out line, so both stay.

**Next window must show** (30 pulls):

| | R75, per 30 pulls | Aim | Out |
|---|---|---|---|
| Rooted camp bots / back in after standing clear | 48 / 32 | ≤ 28 / 10 | rooted ≥ 48 |
| Of those back in, dead in the cone | 5.5 | ≤ 1 | |
| Camp cone deaths after +40 s | 15.5 | ≤ 10 | ≥ 23 |
| B's Rebirths in 10 pulls | 1.5 | ≥ 7 | |
| Failed Rebirth tries | 226 (B 208) | ≤ 30 | ≥ 200 |
| B's damage dealers dead, s a pull | 127 | ≤ 60 | |
| B's hard kills in 10 | 6.5 | ≥ 8 | |

- **Way out:** rooted or camp deaths at the out line: the hold goes. Failed tries at it:
  the Rebirth row goes.
- **Pointing elsewhere:** both met and B under 8: Chain Lightning's camp and ring
  crossings are what's left (item 2). The rez alone would likely have turned one of the
  seven (`603_325`).

**Shared code:** none but the reader. **Navprobe:** no new coordinate.
**Question:** Rebirth's form drop for every boss: yes (452).
