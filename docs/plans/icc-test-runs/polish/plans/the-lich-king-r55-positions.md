# The Lich King, round 55: each group steps for itself (phase one and the way into the first winter)

Built on ruling 447. Figures are measured unless marked. "C" is the platform centre, "r" yards from it, bearings in degrees.
**Outer**: him, his tank, melee. **Middle**: ranged and healers. **Inner**: the free tank and its Shamblings.

## 1. Answer

- Only the group whose place a Shadow Trap fouls picks a new place, by the shortest walk; the first winter starts at the
  edge nearest him. Worth building.
- 25H, a raider a pull: 10.1 to 7.2 walks, 149 to 84 yards; he walks 136 to 45. Each
  ranged and healer walks about 10 s less and casts 6 s more (guess, from yards and the page's casting shares).
- 25N: 8.6 walks and 136 yards become the engage walk alone.
- **Half the walks is out of reach at 25H**: about 7 of 11 traps a pull fall on the middle and must move it.
- Cost: in 4 of 30 pulls raiders stand in a held Shambling's front longer than today.

## 2. The layout

| Group | Place | Who walks, when | How far (25H, a pull) | Why |
|---|---|---|---|---|
| Outer | starts on today's first stop (139, r 33) | when a trap lies within 10.5 yd of its place | 4.8 walks, 52 yd (today 9.0, 142) | trap throws 10 yd |
| Middle | (175, r 38), engage walk to (150, r 27) as now | same | 8.6 walks, 101 yd (10.7, 153) | same |
| Inner | (147, r 16) | same, and rule 5 | 5.3 walks, 35 yd (8.3, 99) | same |

**Picking the new place**

1. Candidates: up to 18 yd round the group's own drawn stop or its next two (2 yd rings, 16 bearings). The drawing (386)
   stays the guide; today's slide is 14 yd (402).
2. Each is 10.5 yd off every live trap, on live floor there and 4 yd further out, 7.5 yd off an ice shard, in sight of the other
   places; the straight way stays 5 yd off every other live trap. Outer keeps r 30 or more, middle 20, inner 8, or the winter
   catches them.
3. Limits between places:

| Pair | At most | At least | From |
|---|---|---|---|
| Middle to outer | 30 | 10 | ranged reach him at 36.5 (30 + his 5 + 1.5), seats lie up to 4.2 out |
| Middle to inner | 28 | 11 | ranged reach a Shambling at 35; a carrier must start within 38 |
| Outer to inner | 25 | 17 | melee carriers; closer puts melee in the Shamblings' front |

   Healers reach a tank at 41.5, so the ranged limits bind first (sourced: `PlayerbotAIConfig.cpp:117`, facts sheet). The plague
   jumps at 13.5 and first ticks at 5 s.
4. Take the fewest raider yards: heads x (7 + yards), plus 25 for each raider the held Shamblings' front (68 degrees either side,
   22 yd) would sweep, by the share of their turn, read from where they and the free tank really stand. If none fits, the other
   groups may move too; then upper limits + 4; then today's slide.
5. **Inner follows its Shamblings.** On each step its place is laid at their middle (12 yd at most); between steps too, from 1.5 s
   after the last, when two or more raiders stand in their front and their middle is over 2.5 yd off the place, 7 yd off traps, at
   r 6 or more, 8 to 36 yd from middle and 13 to 33 from outer. Else the free tank's 5 yd leash (433) keeps it from turning them.

Unchanged: the dodge; his tank backs up facing him (390); healers wait on a step of his.

**The way out**

- **Side:** the allowed one nearest his bearing as he nears 70%. The first winter's list is the second's plus 105, 120, 240, 255;
  each needs live floor over its arc. No side from 130 to 230. Groups at the side and 25.5 either way, r 54 (410).
- **Middle:** each third sets off when its run to r 45 plus 2 s outlasts the time to 70%, his walk to C (12 yd/s) and the 2.5 s cast.
  Median 1.1 s before 70% at 25H (0 to 5.8), 4.0 s at 25N, and no turning back. At r 54 it still reaches him.
- **Melee and his tank:** at 70%.
- **Free tank with a leftover:** goes ahead with one healer, by one waypoint chosen so the fewest raiders are swept, into the cleaner
  of the two gaps (12.75 either way, pile r 57). Sets off its way's length / 7 + 3 s before 70%: median 14 s at 25H, 11 s at 25N.
- **First Quake:** walk aside to side + or - 80, r 38, as the second does; the fixed (180, r 38) would cross the raid.

**Source:** heroic kills: parts of the raid move by themselves, and it stands at its winter place by 70%
(`docs/plans/lich-king-video-study/facts/kills-phase1.md:84-88`, `:269`; `ours-early.md:237`, `:261`).

**Navprobe:** none; every pick asks the live floor. So must the free tank's r 61 to 62 spots at sides 105 and 120: only r 54 and 57
were probed there.

## 3. Replay

All 30 pulls each of windows 236 (25H) and 238 (25N), every design. Scripts `final.py`, `refit.py`, `out.py`, `pace.py` in the
round's scratch folder. A recorded trap lands at the same offset from its target's group's place. 25H, means a pull:

| | Today | Drawn stops only, each group alone | **Plan** |
|---|---|---|---|
| Walks / yards a raider | 10.1 / 149 | 8.1 / 141 | **7.2 / 84** (47-127) |
| His yards | 136 | 128 | **45** |
| A healer has a tank out of reach, s | 0.2 | 0.2 | 0 |
| A ranged has him out of reach, s | 0 | 4.3 | 0.3 |
| Plague carriers late, of 158 | 14 | 2 | 10 |
| Raider-seconds in a held front | 1.7 | 16.6 | 5.9 |
| Ways over a live trap, 30 pulls | 7 | 5 | 1 |
| Traps that move one group only | 57 of 328 | 158 of 322 | 143 of 312 |

25N, today to plan: 8.6 walks / 136 yd to 0.6 / 11; his 131 to 0; late plagues 2 of 116 both.

Way out: nobody inside as Remorseless Winter lands in 60 pulls; 1 s spare instead of 2 left some in four. The free
tank's walk sweeps 5.0 raider-seconds at 25H (0 to 36), 0.5 at 25N; straight across 21 and 57. Today's forecast of 70% is at most
1.5 s late at 25H (2.1 at 25N) with 6 s left, 4.5 s with 17 s left. This part ran without rule 5's "between steps".

**How close:** middle 153 yd against 147 (ranged) and 170 (healers) recorded. His 136 against 175 is 22% low: read it as a ratio.

**Where the plan is worse:** without rule 5, 10 to 12 raiders stood in a front for some 13 s in pulls 309 and 316; with it four
pulls (307, 310, 319, 321) stay over 15 raider-seconds, worst 56. Pull 329 walks the middle 163 yd against 145. In 321 the ranged
together lose 77 s of reach to him.

**What it cannot show:** trap hits (7 recorded), kills and damage. Time in fronts comes out far too low (today
1.7 replayed, 15.4 recorded): trust its direction only. Two of eight phase one deaths were Shockwaves, so this is the real risk.

## 4. What to change in the code

Under `src/Ai/Raid/ICC/LichKing/`:

| Where | Change |
|---|---|
| `Jobs/LichKingRound.cpp:344` UpdateRound, `:113` TakeRow, `:123` TakeNewTrap | a stop, step time, trap and "from" place for each group |
| `:46-54` ROWS, WALK_*, `:107` DueRow | delete, with the walk on health |
| `:135` SeesPlaces, `:144` SlidePlace, `:180` UpdatePlaces | rules 1 to 5; UpdatePlaces keeps `away` |
| `:228`, `:238`, `:288` healers' wait | key on the outer group's step |
| `:212`, `:218`, `:426`, `:467`, `:477`; `Jobs/LichKingStands.cpp:600`; `LichKingDefinition.cpp:110`; its action and trigger | delete the end-place circle; the Val'kyr circle and its spell ids stay |
| `Jobs/LichKingTraps.cpp:58` | any group's step trap |
| `Jobs/LichKingControl.cpp:332` | latest step of any group |
| `State/LichKingState.h:326-338` | fields for each group |
| `Jobs/LichKingStands.cpp:109`, `:117`, `:765`, `:800`; `State/LichKingTick.cpp:280` | first winter picks its side; slots exist before 70% once someone is due |
| `Jobs/LichKingStands.cpp:538` StandFor | phase one branch for those due out |
| `Jobs/LichKingSpirits.cpp:32`, `:55`, `:72`, `:334`, `:393` | gaps from the side, cleaner gap, way ahead, walk aside |
| `tools/botobs/bosses/the_lich_king.py:605`, `:4050`, `:4070`, `:4154` | one step note a group; end check against the winter side |

Nothing gates on difficulty: 25N has no traps, so nobody steps.

## 5. How the test decides

30 pulls at 25H against window 236.

| Figure | Now | Aim | Goes out at |
|---|---|---|---|
| Walks a raider, phase one (page's count) | about 8 | 6 or fewer | 7.5 or more |
| Yards of a ranged's stand walks | 147 | 95 or fewer | 125 or more |
| Damage on him a second, phase one | window 236 | +2% | below window 236 |
| Phase one deaths; Shockwaves among them | 8; 2 | 8; 2 | 13; 5 |
| Plagues that ended on no add | 9 of 167 | 9 | 16 |
| Remorseless Winter hits | 11 | 5 | 12 |
| Pulls with a leftover Shambling | 17 | 17 | 23 |

If only the last two fail, take out the way out and keep the steps.

## 6. For the user

- No ruling is broken. The drawn stops held strictly would cost 57 yards a raider a pull (141 against 84) and 4.3 s of a
  ranged's reach to him; the plan slides round them.
- No idea lacks a source.
