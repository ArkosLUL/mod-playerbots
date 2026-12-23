# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off at 25n, 30% at 25h (decision 205). Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`; `--guide` judges the guides' tactics and the user's by plan
decision number; `--aims` measures 402 and 403; `--window <report>` sums both
over a window), tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived in decision 177's form
(rounds go on while each fix holds for its own cause) for `winter adds`
(picked r21-r23, r33, r38), `308 plague` (`226 plague` r20, r22, r24, r26, r27;
r30, r35, r36) and `add tank` (192; r13-r15, r17, r19, r20, r24, r27-r32);
`enrage` (r18) stays waived; 323's per-difficulty back-out is waived too
(332). Round 38's build is untested: the newest results are `59a710cf1`'s
(round 37's build).

**Fight model** (builds `71cd04ca2` to `59a710cf1`):

- His intro ends at E (465.07, -2123.47), 2 yd from the middle line's first
  stop; at the engage he swings at his first victim (top threat) at once.
- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him. A player backs up at 4.5 yd/s whatever its speed buffs, runs at 7;
  the move code takes a re-issue to one spot in the other direction only once
  the last move is cleared.
- Phase one (386): one walk round the ring, three lines stepping together,
  stops as (θ, yd from C) in the doc's Layout, the stairs at 180. Ghouls spawn
  beside him at 10 s then every 30 s; Shamblings in a 15 yd disc 15 yd in front
  of him, summoned at about 0:16, 1:16, 2:16, 3:16, out 5 s later. Each is in
  zone combat from its spawn, passive 5 s, then attacks its top threat, else a
  random non-tank; heal threat sends an untaunted one to a healer.
- Ice shards 41 yd out at 43°, 137°, 223°, 317°, solid until the first winter
  opens them: a bot without sight of its target stands idle, healers can't see
  it.
- 25h draws a median 9 Shadow Traps before the first winter, at 3:05; 25n has
  none and gets there at 2:19.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel). 75-70% takes a median 24.5 s at 25n, 40 s at 25h. At 70% he
  walks to C and casts the winter 2.5 s later; its aura reaches 45 yd, the
  south edge 46 yd at 165-195°.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M, an Ice
  Sphere 26k and 78k.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h a
  stack), the first 5 s after landing. A removal jumps it with its stacks
  to the nearest unit in reach: a player 10 yd 3D, an add 10 yd from its
  combat reach in 2D, measured at the removal. Each removal gives him a
  Plague Siphon stack.
- A Shambling's swing on a non-tank is 30-78k; three up kill about three times
  as fast as two. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim
  from wherever it stands: a 104° cone (90° at 10n) to about 20 yd plus anyone
  within 2 yd of its centre. A stun cancels its 1 s Enrage cast.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, refused within the
  target's melee range.
- Shadow Traps (25h): at a random player every 15.5 s, arm after 5 s, live 60
  s (four down at once); then any unit within 3 yd, pets and totems too,
  throws everyone within 10 yd.
- Infest lands at about 0:07 then every 22.5 s in phase one; its ticks
  kill cloth in about 5 s unless healed past 90%.
- First winter: Pain and Suffering costs 1.1k a second (ranged cluster) to
  1.5k (melee by the spirits) at 25h, 0.45-0.86k at 25n. Ice Spheres walk to a
  random player from 10 yd round him; a Raging Spirit every 20 s; Soul Shriek
  (17 yd, ±52°, ±30° at 10n) points from the spirit at its victim.
- Phase two frame 0, C (503.63, -2124.66): holder (0°, 3), free tank (20°,
  4), stack centre (180°, 5).
- Defile 38 s after each Quake, then every 32.5 s; Val'kyr 20 s after the
  first Quake, then every 45 s. Soul Reaper 40 s after each Quake's cast
  start, then every 30.5 s, 7-12 s after a heroic Frostmourne return; its 5 s
  DoT ends with +100% melee haste on him for 5 s. Berserk at 15:00. A taker
  past 30 yd never taunts; Hand of Reckoning and Taunt can miss, with no
  fallback; Soul Shriek's silence (73800) blocks Hand of Reckoning.
- Every tank button but Frenzied Regeneration (1.5 s) and every taunt is
  off the global cooldown.
- The second winter: bots wait on the spurs at 46 yd. Its cast leaves the
  platform without collision for 1.5 s, and the floor rescue reaches 44 yd from
  C: whoever stands farther out falls to his death.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `59a710cf1`** (10 pulls each, all wipes, 0 clean; the median
of each pull's lowest point): 25n A 69%, B 40%, C 69%, 30 of 30 reaching the
first winter, 25 phase two, 10 the second winter, 8 phase three, best 39%; 25h
A, B, C 69%, 25 the first winter, 19 phase two, best 58%.

**Open failures**, ranked by pulls missed on `59a710cf1` (25n + 25h):

1. The Shamblings: `386 ghouls` 57 (29, 28), `386 two dead` 38 (29, 9), `add
   tank` 35 (19, 16), `386 front` 33 (17, 16), `308 plague` 18 (6, 12).
2. First winter: `233b burst` 36 (17, 19), `233c shriek` 34 (19, 15), `winter
   adds` 30 (19, 11; r38), Raging Spirit melee.
3. `enrage` 35 (24, 11), 25h `233a frenzy` 27 of 28.
4. The walk's end: `386 end` 19 (8, 11), `386 places` 10 (1, 9), `390 holder` 8
   (1, 7). r38.
5. The second winter, 25n: about 70 members fell through the floor in 8 of the
   10 pulls that got there, 18 or 19 at once in three.
6. Phase two: `valkyr split` 18 of 31, `valkyr drops` 12, `reaper cover` 10,
   `defile spread` 9, `valkyr drag` 8; 25n `232 spurs` 9 of 10, `side` 7 of 7,
   push 7 of 10, `edge walk` 6 of 10, `healer split` 13.

**Fixes in place:**

- r1-r11: no non-tank on-attacker DoTs or healer target pickers; the emerge
  taunt; a per-Shambling brake; Misdirection and Tricks on the holder, Infest
  shields, AoE taunts never with him in reach. Work.
- r12-r28 (146-233, 279, 289): Defile pre-spread, instant stuns, externals held
  for Soul Reaper, held cures, plague nitro, the stand walk re-aim. Work; the
  phase two heal hold partial.
- r30-r34 (307-324, 347-351): Shambling, plague and reaper duties, the engage
  seat, the leftover spirit beside him, melee opening out of his reach, no
  phase one channels. Work; loose adds partial.
- r35-r36 (371-373, 386): trap clearances on the 3 yd trigger, the ring walk,
  held facing, the plague's goals. Work; ghouls on the death knight partial.
- r37 (390): the holder backs up and its healers follow; no Distracting Shot.
  Works; its walk ended late (r38).
- r38 (402, 403): round 38's list. Untested.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first, and a
  taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs
  and DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10): more walk-back damage than melee chase
  saved, and him out of the ranged's 30 yd reach.
- Focus and the 72% hold (253, 277, 288, 310; r21-r32): a 25h Shambling took
  60-86 s against 60 s summons, his lowest stayed 71-73%; replaced by the
  plague (323). Every ranged bot on each one from 35% (403's replay): 70% 14 s
  later, 14 of 25 pulls past the fourth summon.
- The leftover spirit 16 yd north of the free tank (33, r7-r32): replaced by
  the spot beside him (324).
- A cure slack past jump reach (r27): the core's player reach is exactly 10
  yd 3D; the 9.7-10 yd misses it chased jumped to nobody.
- The heal hold in phase three (r28, reasoned): its stack walk is the side
  flip away from Vile Spirits.
- Shamblings faced outward from C (r12-r31) or into the nearest ice shard (321,
  r32-r35): a member stood in a held one's cone in 26% of 25h samples.
- Every stand 11 yd off traps (r12-r34): four live traps leave nowhere to
  stand; 371 keys on the 3 yd trigger instead.
- Trap squares (229, 308, 371; r23-r35) and turning the layout by his health
  (351): melee crossed traps, ghouls shared the pile; replaced by 386's walk.
- The free tank picking up every ghoul wave with a DPS death knight alive (372,
  r35): the plague sat on a ghoul for a third of each Shambling's life.
- A hunter's Distracting Shot on each new Shambling (386, r36): 47 of 96
  casters dead within 12 s (390).
- All sphere guards in the tank cluster (to r37): out of reach of the spheres
  that burst on the melee between the clusters.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), Infest shields
(47), five healers at 25 (61), the video guides (62), every difficulty unless
heroic only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218, the
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234);
279, 289, 304, 305, 307-309, 311, 312, 314, 315, 319, 323, 324, 332, 347, 349,
350, 371, 373. The ring walk of 386, its stops, steps, triangle, rim side,
circles at the end place and ghouls on a DPS death knight, judged by how fast
the plague kills the Shamblings. The holder faces him on every step, its
healers walk once it stands, no Distracting Shot (390). 402: a step's trap is
walked off towards the next place; no stand behind a shard; four ranged on
spheres, the rest on the leftover Shambling (lane may tune); no Hymn of Hope or
Divine Hymn round a phase one Infest; the stop at 71% (lane may tune) for
Infest, 10 s at most and never past the next summon. 403: ranged help on a
Shambling at 50% from 20 s before the third or while three are up (lane may
tune), no pet on him or a sphere in a winter. The 90% threat brake stays. Every
mechanic is polished until bots do it in every pull.

**Open questions:** round 38's.

## Round 38 (build `59a710cf1`'s results, decisions 402 and 403)

**Read:** `w209-the-lich-king-25h-job1.md` and `w209-the-lich-king-25n-job2.md`
(30 pulls each), all 60 traces, through `--window` and one-off counts of
freezes, hymns, spheres and Pain and Suffering; the 25h recording's trace.

**Stop rules:** waived, the set is the user's.

**Deaths**, 25h: his melee 162, Shambling melee 147, Raging Spirit melee 147,
Shockwave 135, Soul Shriek 132, Infest 82, Ice Burst 74; median wipe 4:35. 25n:
Raging Spirit melee 220, Shockwave 151, his melee 100, Shambling melee 99, Soul
Shriek 93, Infest 89, falls through the floor 77; median wipe 4:28.

**Verdict on r37 (390)**, 25h; 25n, the target in brackets:

- Works: main tank deaths within 4 s of a step 7; 1 (under 8), its back to him
  4%; 3% (20%), `390 taken` missed 1; 0 (under 5), the Shamblings no worse: 27
  and 22 dead before the winter; 8 and 1 (26, 20; 7, 3).
- Partial: phase one deaths 269; 8 (206; 29), the winter reached 25; 30 (28),
  hunters killed by a Shambling 7; 0 (0), quick turns 238; 135 (140).
- `--window` misses A / B / C: end 25h 2 / 5 / 4, 25n 1 / 5 / 2; places 25h 2 / 5
  / 2, 25n 1 / 0 / 0; holder 25h 2 / 3 / 2, 25n 0 / 1 / 0; two dead 25h 2 / 5 / 2,
  25n 9 / 10 / 10; 308 plague 6 / 1 / 5 and 4 / 1 / 1; add tank 6 / 7 / 3 and 6 /
  5 / 8.
- Its back-outs: `386 end` over 6 (11; 8) and `386 places` over 6 (9) fired; no
  throw hit a waiting healer; the plague was on the first 65%; 67% (60%).

**Picked, each its own commit, in order:**

1. Back-outs: steps from 85%, 5.5 s apart; the holder backs up only from 120°
   off its way.
2. Shards. Every frozen melee stood 1.6-3.9 yd from the 43° shard at r 38-41
   after he left outer stop 4: stop 4 moves 3 yd in, and stops, slides, seats,
   dodges, reach and boundary spots need sight (`lk.boundary` `sight`).
3. Traps: a step's trap is walked off towards the next place (`step`).
4. Infest: the stop at 71%, Infested healed first, hymns held, healers finish a
   cast that fits before the trap arms, slides as short as they can be. The
   slide used to take the spot farthest from the other places, not the nearest.
5. Ranged help, guarded by the next summon.
6. First winter: four guards, two by the gap in the tank cluster and two west;
   six seats in reach of the leftover, taken once the free tank holds it there.
   Melee and free tank take the Shambling before ghouls.
7. Pets passive in winters, sent only at held adds past 46 yd. All 33 Mirror
   Images went for him whatever their mage shot, so that spell is held for the
   whole winter, not only while he is the only target.
8. Reader: `--aims`.

One clock of the next summon (`LichKingClock`, its own commit) serves 4 and 5:
it goes only with both. The commit on pet orders goes with 7.

**Review:** the clock counts to the summon's cast, not the Shambling's appearing
1 s later, and his pace from 45 s in; 4 and 5 keep 4 s spare, 5 2 s once
helping. Living ranged replace dead sphere guards. The sight rule for spots ends
with phase one.

**25n check:** no traps, no freeze, one phase one Infest death: 1 and 4-7 act
there, 2 and 3 have nothing to do.

**Next window must show** (`--aims` on `59a710cf1` in brackets, 25h; 25n), and
each point's back-out:

| Point | Aim | Back out if |
|---|---|---|
| 1 | `386 end` and `386 places` missed in 6 or fewer (11, 9; 8, 1), `390 holder` 7 or fewer (7; 1) | main tank deaths within 4 s of a step 8 or more: backing up from 90° again |
| 2 | no pull frozen (3 of 30; 0) | `386 places` over 9: stop 4 at 34 yd again |
| 3 | walks over 60° off the way: ranged under 10% (716 of 2,303), healers 10% (263 of 1,202) | over 2 trap throws (2) |
| 4 | Infest deaths in the casts within 6 s of 70% 5 or fewer (26 in 11), all phase one 30 or fewer (63; 1), no stop over 10 s | 70% over 10 s later without help, or casts 2-6 kill over 10 (6; 1) |
| 5 | three up 5 s a pull or less (15; 5) | 70% over 15 s later (3:04.5; 2:19.3) or over 6 of 30 pulls past the fourth summon (4 of 25; 0): 10 s lead; ranged pulls off a tank over 6 (3; 1): off |
| 6 | ranged without a target under 35% (59%; 61%), 75% of leftovers dead in the winter (15 of 27; 44 of 72) | Ice Burst deaths over 74; 21: six guards |
| 7 | pets in the storm under 10% (55%; 45%) | a spirit or Shambling pulled off its tank by a pet in over 2 pulls: pets stay home |

**Navprobe**, for the orchestrator (floor with 5 yd to four sides; sight with
the shards placed):

| Spot | Polar | World X Y | Sight to |
|---|---|---|---|
| outer stop 4; its holder's walk end | (47, 31); (35.6, 34) | 524.8 -2102.0; 531.3 -2104.9 | middle stop 4 (509.8 -2107.7) |
| winter seats 1-3 | (254, 51), (254, 57), (247, 51) | 489.6 -2173.7, 487.9 -2179.5, 483.9 -2171.7 | the leftover (500.4 -2186.6) |
| winter seats 4-6 | (248, 57), (241, 51), (242, 57) | 482.2 -2177.5, 478.5 -2169.1, 476.8 -2175.0 | the same |
| west guards | (234, 51), (236, 57) | 473.5 -2165.8, 471.7 -2171.9 | C and the seats |
| east guards | (300, 51), (299, 57) | 529.5 -2168.6, 531.3 -2174.5 | C and (270, 51) |

Kept, but near a shard's shadow by my geometry: melee behind him at outer stop 1
(139, 33); middle 4 to its walk end; middle 9 (239, 32) to the free tank past
inner 9 and 10 (234, 42), (230, 50).

**Missed, not picked** (ranked): ghouls off their holder 57; Enrage 35; Soul
Shriek hits 34; the second 25n Shambling alive at the winter 29; Frenzy with no
button 27 of 28 at 25h; the Val'kyr split 18 of 31; the falls in the second
winter (question 2).

**Why they fall** (25n): the drop starts 3.5-6.3 s after he turns to
the second winter, as his cast swaps the platform (`DESTROYED`, then 1.5 s later
the whole floor), and nearly all stood at 45-46 yd. `FloorSnap`
(`LichKingTick.cpp:374`) puts back only bots within 44 yd of C.

**Questions:**

1. (Window 213: they killed 5 at 25h, so the ban stays by its own rule; 13 at
   25n, all in two casts.) The hymn ban also takes Divine Hymn out of phase one's raid cooldown turn.
   On `59a710cf1` it covered 60 of the 2nd-6th Infests at each size with no
   death; the 90 and 84 without it killed 6 and 1. If those casts kill over 10 at
   25h now, may a priest channel it again as such an Infest lands? (a) Yes; (b)
   keep the ban. Recommend (a), only on that result.
2. In the second winter the server takes the floor away for 1.5 s, and bots
   waiting at the edge fall to their death, up to 19 at once. A rescue that puts
   a fallen bot back on the floor exists (a cheat, `lk.floorsnap`) but stops 2 yd
   short of where they wait. Widen it to 50 yd from the centre for that cast?
   (a) Yes; (b) no, move the wait inside 44 yd, into the winter's first ticks.
   Recommend (a): the fall is a server fault, not a mechanic.
   **Answered: neither, the cheat goes** (plan decision 405). The falls are our
   fault: only bots ordered to the ring while the floor is away sink.

Shared code: none.

## Verdict on round 38 (window 213, `d7cf9fb65`)

30 wipes at each size, the lows as before. 25h; 25n, `59a710cf1` in brackets:

| Point | Result | Line |
|---|---|---|
| 1 | `386 end` 7; 9 (11; 8), `386 places` 12; 2 (9; 1), `390 holder` 3; 2 (7; 1), holder deaths within 4 s of a step 4; 2 (7; 1) | held |
| 2 | frozen 0 (3; 0) | `386 places` over 9 is met, but each of the 12 misses is the held Shamblings' share, not stop 4's: kept |
| 3 | off the way: ranged 1 of 2,391, healers 0 of 1,253 | trap throws 4 (2), over its 2, one member each: kept, the user's order; watch |
| 4 | Infest deaths in the last 6 s 1 (26), all phase one 35; 14 (63; 1), longest stop 10.2 s | casts 2-6 killed 5; 13 (6; 1): held at 25h, 25n's 13 fell in two casts |
| 5 | three up 4; 4 s (15; 5), 70% at 3:14.0; 2:19.2, past the fourth 5 of 24 | held |
| 6 | ranged without a target 23%; 17% (59; 61), leftovers dead 9 of 17; 48 of 61 | Ice Burst 60; 22 (74; 21): 25n one over its 21, kept |
| 7 | pets in the storm 12%; 22% (55; 45) | adds pulled off a tank in 1; 0 pulls: held |

Of the 25h raids 6 fell in phase one, 5 in the first winter and 19 in phase two; at 25n 1, 0 and 29, 11 of
them seeing the second winter. Phase two's Infests kill 2.1 each at 25h as before (182 in 85, was 127 in 62): the rise
in Infest deaths is longer phase twos.
