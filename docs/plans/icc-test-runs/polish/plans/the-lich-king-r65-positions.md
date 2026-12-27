# The Lich King, round 65: warlocks, hunters and mages apart from the pile in phase two

Proposal 3 of the [Val'kyr study](../../../lich-king-valkyr-study/lich-king-valkyr-study.PLAN.md), decision 463. Places are bearing and yards from
the platform's middle. "The seven" are the warlock, hunter and mage dealers. 25H and 25N are 25 heroic and normal. Figures are `measured` on
window 261 or `replayed` from it, unless marked.

## 1. Answer

- **The pile stays better. Do not build the move.** Rounds 60 to 62 already took what the study hoped to win.
- 25H, study's place: +1.4k a second on 111k from the seven (-2.1 to +4.0 over the pulls), of it +0.9k on him. 25N: -0.4k.
- The seven walk more, not less: 21 s a pull together at 25H (today 222 s), 14 s at 25N. They hang on a Val'kyr 28 s less.
- Cost: 3 to 11 more dead to Infest in 30 pulls at 25H (guess, section 3). The study backs out at 5.
- **Found on the way:** almost no warlock has its circle down for the first Val'kyr wave (2 of 180), so all 27 grabbed in it had to be shot free. A
  small fix that can ride with another round.

| The study expected | Now |
|---|---|
| back after 8 s instead of 23 | those left alone are dropped after 10.4 to 11.0 s and cast again 3.2 s later |
| hunters 8.3k a second in his melee reach, 11.5k outside | on their seats 12.6k and 14.8k, near him 15% of the calm |
| the circle always in reach | the pile's circle was out of reach for 5 of 72 warlocks |

## 2. The layout

**Phase two stays as it is:** pile on the camp, hunters on its far side, circle at (281, 30), or (125, 30) with the camp at (150, 12).

| Who walks | Place | When | How far | Why |
|---|---|---|---|---|
| warlock dealers, the one change | (281, 30), x 509.35 y -2154.11 z 840.86 | on the way in from the first winter, before the pile | median 64 yd there, 27 on to the pile | circle down before the first grab |

**Places that need navprobe:** none. This one was checked on a 3 by 3 yd grid (`sourced`, `the-lich-king-r60-build.md`, "Places").

### The move, if you want it all the same

| Point | Rule |
|---|---|
| Place | all seven at (238, 30), x 487.73 y -2150.10, seats 1 yd apart, 2 yd at most (a Defile's target runs, so a wider spread wins nothing) |
| A puddle on it | (281, 30), else slide up to 20 yd |
| Reach to him (ranged casts end at 36 yd) | 25, 31, 33 yd in the calm by camp; 16 at the end of a drag to 267, 30 at 295, 41 at 320, 52 at 125 |
| Him or the called Val'kyr out of reach | step in to 34 yd from him, or toward her as today, then back. Without it the gain is gone (-0.1k) |
| Healers | from the pile, 22 to 32 yd off. 4.3 of 4.5 in reach as an Infest lands, fewer than three for 6% of hits (today 2%) |
| Defile on one of them | runs toward the middle, off the pile. Within 13 yd: 1.1 others instead of 11.5, still 5.6 of the seven |
| A leftover spirit or Shambling | no new rule: 11 cone hits in 50 casts, today 12 |
| Circle | (241, 32), x 488.12 y -2152.65. Reaches drops at 241 (36 yd) and 267 (39, the limit), not 295 (52) or 125 (84) |
| Way in, way out | winter, circle, 3 yd to the seat. From 43% to the edge at 345 with everybody, 52 yd |
| 10-man | no pulls to replay; fewer of these classes, so less to win (guess) |

## 3. Replay

**Pulls:** 26 at 25H (four with under two minutes of phase two left out), 30 at 25N, build `2aad9b056`, all rosters. **Script:** `sim.py` with
`sim2.py`, `a7.py`, `a13.py`, `a15.py`, `a16.py` in the scratch folder `window263/the-lich-king-r65`.

**How:** each of the seven walks through phase two at 7 yd/s by today's rules or the draft's. The same grabs, Defile targets and called Val'kyrs fall
on them, he stands where he stood. A puddle from a Defile on one of the seven moves with its target. Damage is each class's measured rate standing,
walking or carried. Nobody shoots a siphoner.

**Today, pulls against replay,** the seven together a pull:

| | 25H | 25N |
|---|---|---|
| walking | 222 / 243 s | 158 / 152 s |
| yards | 1,510 / 1,682 | 1,068 / 1,050 |
| carried | 91 / 87 s | 54 / 51 s |

**Drafts against today replayed,** k a second for the seven together, median (10th to 90th percentile), walking as a mean:

| Draft | 25H, all | on him | on the Val'kyrs | walking a pull | 25N, all |
|---|---|---|---|---|---|
| study: all at (238, 30) | +1.4 (-2.1 to +4.0) | +0.9 | +1.7 | +21 s | -0.4 (-1.9 to +1.6) |
| all at (281, 30), today's circle | +0.9 (-5.3 to +4.5) | 0.0 | +1.4 | +24 s | -0.4 (-2.8 to +1.5) |
| all nearer, (240, 22) | +0.7 (-2.4 to +3.6) | +0.2 | +1.0 | +26 s | -0.4 (-1.9 to +1.2) |
| warlocks only, (238, 30) | +0.9 (-0.6 to +2.4) | +0.7 | +0.6 | -9 s | -0.4 (-1.1 to +0.2) |
| warlocks only, (281, 30) | +0.8 (-2.0 to +2.4) | +0.5 | +0.5 | -6 s | -0.3 (-1.6 to +0.5) |
| warlocks and mages, (238, 30) | +0.7 (-1.3 to +2.8) | +0.4 | +1.0 | +4 s | -0.8 (-2.6 to -0.1) |
| hunters only, (238, 30) | +0.1 (-1.4 to +2.1) | +0.4 | 0.0 | +16 s | +0.4 (-0.1 to +1.6) |
| pile, circle before wave one | 0.0 (-0.2 to +0.6) | -0.1 | 0.0 | +7 s | -0.2 (-0.6 to 0.0) |

- **No draft is a clear gain.** With no puddle anywhere the study's place would give +3.8k, the pile +0.7k.
- **By roster,** study's place, 25H: A +1.8, B -0.1, C +1.0.
- **Other assumptions change little:** walking in a carry, the study's hunter rates, no stuns on their Val'kyrs: +0.6 to +1.9k.
- **The rest of the raid gains nothing:** the pile moves 4.7 times a pull instead of 5.8, a median of 0.0k a second for its other dealers.

**Infest, 25H** (43 of the 107 dead with 12 or more alive were of the seven)

- Members 14 to 30 yd from the raid's middle: 10 of 548 died, 9.3 at the pile's rate in the same Infests. It stayed on them 0.3 s longer.
- They got four fifths of the pile's Wild Growth, Circle of Healing and Chain Heal: group heals do reach out there.
- The move puts 94% of the seven's hits out there, 12% today, about 2,300 more in 30 pulls. At 0.12 to 0.48 extra dead in 100 that is 3 to 11; the
  error runs from none to over 20.

**Where the study's place does worse:** 8 of 26 pulls, by up to 6.5k. One puddle moves all seven, and a third of the Defiles is cast on one of them. In
the worst pulls they also walk 60 to 80 s more after the called Val'kyr. A warlock called out there flies 38 yd, not 57, so it is rarely freed in time (guess).

**Not shown:** deaths that follow from other deaths, single heals running short for seven in one spot, more siphoners after round 64, real players.

## 4. What to change in the code

Under `src/Ai/Raid/ICC/LichKing/Jobs/`. The Quake walk already heads for (281, 30) (`WalkInSpot`, `LichKingStack.cpp:448`). As phase two starts the stack
walk takes over, and `CircleDue` (`LichKingReturns.cpp:285`) refuses: it wants time to walk there, lay it and walk back before the Val'kyrs are due,
about 15.5 s with 13 to 14 left. It also stops 5 s before they are due (`ValkyrGrabDue`, line 288).

- While the warlock has no circle and the first wave hasn't grabbed: ask only for the walk there plus 1 s, and skip `ValkyrGrabDue`.
- Keep the other stops: a Defile on it, somebody carried, a puddle on the spot, the edge.
- `EdgeDuty` (`LichKingValkyrs.cpp:584`) returns before it casts the circle while there is a called Val'kyr. Check the lay still goes out then.
- One path for all sizes and difficulties.

From each warlock's real start, its stops included, the circle is down after a median 12.2 s (25H) and 11.9 s (25N), for 94 and 97% before the Val'kyrs
appear at 14.4 s. No spirit or Shambling came within 20 yd of the spot.

The move itself would start at `StandsFar` (`LichKingStack.cpp:279`), `StackSpotOf` (`:393`) and `CIRCLE_SPOTS` (`LichKingReturns.cpp:55`).

## 5. How the test decides

| Figure, 30 pulls | Now | Aim | Out |
|---|---|---|---|
| warlocks grabbed in wave one, called for want of a circle | 14 of 14 (25H), 11 of 13 (25N) | 2 or fewer | over 5 |
| deaths into phase two, 25H (reader's line) | 0.8 a pull | 0.8 | over 1.2 |

It spares the raid 1.94M damage on every second pull at 25H. That is too little to see in his health, so it needs no night of its own.

## 6. For the user

- **Proposal 3 is your pick (463), and this plan advises against it.** Drop it, or test it all the same? Recommended: drop it.
- **Ideas without a source:** none.
