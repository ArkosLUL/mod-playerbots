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
(332), and 405 has none: the floor cheat stays out. The newest results are
`f43c5bc90`'s (round 39's build, window 214).

**Fight model** (builds `71cd04ca2` to `d7cf9fb65`):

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
- The floor: a walk's path takes the height of whatever lies below it, so a walk
  to a target with no floor under it leads down; a bot standing or on a walk laid
  before stays up. The ring falls at each Quake (floor to 46-50 yd left). The
  second winter's cast lands after 2.5 s and takes the whole floor for 1.5 s;
  bots wait on the spurs at 46 yd. The script kills under Z 700.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. A bot she
  drops past the edge stands in the air and walks back; he sinks up to 20 yd
  while that bot is his victim.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `d7cf9fb65`** (10 pulls each, all wipes, 0 clean; the median
of each pull's lowest point): 25n A 69%, B 40%, C 69%, 29 of 30 reaching the
first winter and phase two, 11 the second winter, 6 phase three, best 39%; 25h
A, B, C 69-70%, 24 the first winter, 19 phase two, best 58%.

**Open failures**, ranked by pulls missed on `d7cf9fb65` (25n + 25h):

1. The Shamblings: `386 ghouls` 58 (29, 29), `386 front` 38 (19, 19), `add
   tank` 36 (19, 17), `386 two dead` 30 (26, 4), `323 dps` 26 (8, 18), `308
   plague` 20 (8, 12).
2. `233b burst` 44 (24, 20), `winter adds` 22 (15, 7), Raging Spirit melee (279
   deaths); phase two's `233c shriek` 38 (22, 16).
3. 25h `233a frenzy` 28 of 29, `enrage` 14 (6, 8).
4. The floor: `405 dips` 28 (19, 9), `405 deaths` 14 (11, 3), `405 gap` 11 of 11
   at 25n. r39.
5. Phase two: `valkyr split` 21 of 41, `reaper cover` 17 of 32, `valkyr drag` 16
   (11, 5), `valkyr drops` 15 (8, 7), `405 valkyr` 15 of 40, `227 p2 shield` 13
   (5, 8), `defile spread` 9 of 33. Its Infests kill 2.1 each at 25h.
6. The walk's end: `386 end` 16 (9, 7), `386 places` 14 (2, 12), `infest cover`
   10 (8, 2).
7. Late, 25n: `232 spurs` 9 of 11, `edge walk` 8 of 11, `side` 5 of 6, `push` 5
   of 11, `edge casters` 6 of 18.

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
- r38 (402, 403): steps from 85%, the holder backs up from 120° off, stop 4
  clear of the shard, traps left towards the next place, the 71% stop for
  Infest, ranged help on a Shambling, six winter seats, pets home. Held; 25n's
  phase one Infests kill more without hymns (13, was 1, in two casts).
- r39 (405): nobody walks in the second winter's gap, every walk ends on the
  floor once the ring is down, no floor cheat. On `f43c5bc90` (window 214): 0 of
  30 at both; 25h best 48% (58), five at 60% or less (one), 25n 14 pulls to 40% (11).
  `405 deaths` 0 and 0 (5; 62), `405 dips` 1 pull (a leap or walk at 25h, unread),
  `405 gap` 1 of 14 pulls at 25n, `386 traps` and `steps` clean. `405 valkyr`
  missed in 10 of 21 and 11 of 26 pulls. Top deaths: his melee 272, Infest 205,
  Shockwave 93 at 25h; Raging Spirit 255, his melee 198, Soul Shriek 193 at 25n.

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
- The floor rescue (`lk.floorsnap`, to r38), widened, or the wait moved inside its
  44 yd: it hid our own walks through the floor (405).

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
tune), no pet on him or a sphere in a winter. 405: no cheats, the floor is
handled as a real raid does. The 90% threat brake stays. Every mechanic is
polished until bots do it in every pull. The user's detailed feedback on this
fight is due, for a build of its own.

**Open questions:** round 39's.

## Round 39 (build `d7cf9fb65`'s results, decision 405)

**Read:** `w213-the-lich-king-25h-job1.md` and `w213-the-lich-king-25n-job2.md`
(30 pulls each), all 60 traces, and every Lich King trace on disk (2,419) for
Frostmourne.

**Stop rules:** waived, the scope is the user's: the floor cheat goes and its
causes are fixed, nothing else.

**Verdict on r38:** held, point by point in the last section of
`history/the-lich-king.md`.

**Deaths**, 25h: his melee 167, Shambling melee 145, Infest 132, Shockwave 130,
Soul Shriek 114, Raging Spirit melee 111. 25n: Raging Spirit melee 168, his melee
162, Shockwave 154, Soul Shriek 145, Infest 69, Shambling melee 57, killed by the
script under the floor 54.

**Why they sink** (25h; 25n, with the cheat on):

1. *Second winter's gap* (25n, 11 pulls): `RingStandable` called every state but
   `DAMAGED` a whole ring, so `DESTROYED` sent all to their ring places at once:
   `icc lich king stand`, 230 bots; 205 sank and 55 died (218 and 174 by
   decision 405's narrower count). 163 bots still waiting for
   theirs: none sank.
2. *Phase two*: 681; 1,644 dips. 493; 1,093 follow `reach melee`, 168; 472
   `reach spell`: the target, a Val'kyr or a bot she dropped, was past 44 yd in
   2,219 of the 2,225 with a known target, under the floor in the other 6. The
   rest: resurrect walks to a body on the fallen ring, plague walks to a spot
   chosen before the Quake, the stack. 42 fell 15 yd or more, most came back; 5; 7
   died there without her help.
3. *Disengage off the edge*: 38 of the 98 our edge casters did at 25n leapt
   outward. `SetFacingTo` turns a bot on its next update, so the leap took the
   old facing.
4. *Frostmourne*: no sink and no rescue in any trace. Five 25n pulls had one
   member inside, 2-40 s, height steady at 1051, no walk given; no heroic pull
   got there. Nothing to fix; walks there stay unproven.

**Built**, each its own commit, in order:

1. The gap. `DESTROYED` counts as no ring; while it lasts one movement hold
   (`floor gap`) refuses every new walk of any strategy, and `floor gap spells`
   Charge, Blink, Disengage, Killing Spree and the two Intercepts. A walk under
   way goes on. The core turns the state and the collision back in one call.
2. The broken ring. `floor guard` holds reach walks, tank facing, set-behind and
   charges to a unit past 44 yd or under the floor, and a Blink or Disengage
   landing there. A chaser of a carrier past the edge walks toward her to 43 yd
   out at most (`lk.valkyr` `ledge`): ranged shoot her all the way, melee until
   about 51 yd, then he is their target. A plague spot is chosen anew once its
   floor is gone. The edge Disengage turns first, then leaps.
3. Reader: `405 deaths`, `405 dips`, `405 gap`, `405 valkyr` in `--guide`.
4. `lk.floorsnap` and `IccRaidCheat` removed, both floors.

**Next window must show**, `d7cf9fb65` in brackets (25h; 25n), the Val'kyr's own
drops left out. No back-out: a miss means a cause is left.

| Line | Aim |
|---|---|
| `405 gap` | 0 walks, 0 sunk (none got there; 230 and 205 of 230 members) |
| `405 dips` | 0 (667; 1,848) |
| `405 deaths` | 0 (5; 62) |
| `405 valkyr` | 10% or less (9.7%; 11.8%), and with her past the ring under 24%; 34% |
| `valkyr drops` | no more than 7; 8 pulls |
| `232 spurs` | no more than 9 of 11: all stand 1.5 s longer on the spurs, 1 yd past the aura |

**What would point to a third cause:**

- `405 gap` with members sunk without a walk: a walk under way is laid anew when a
  bot's speed changes or a stun ends (`PointMovementGenerator`), seen in no trace.
- `405 dips` naming a walk of ours (`stand`, `stack`, `defile`) or, in phase two,
  `reach` with a target inside 44 yd: the walk ended on the floor and still sank.
- `405 dips` naming `Charge`, `Disengage` or `Blink`: a leap past the guard.
- `frostmourne` in either line: that floor fails as well.

**Navprobe:** nothing, no new coordinates. The ledge is computed live on the
standing floor, 43 yd out at most.

**Missed, not coded** (ranked, for the fight's own build): State's open failures
1-3 and 5-7, then

- a bot a Val'kyr drops stands in the air and walks back (question 1);
- he sinks up to 20 yd under the floor for 2-12 s in 10 of 60 pulls (5; 5), each
  time with such a bot as his victim, so melee can't reach him.

**Question:**

1. A Val'kyr that reaches the edge drops her player to his death. A dropped bot
   only hangs in the air and walks back, since a fall is made by a real player's
   game client and bots have none. Should a dropped bot die too? (a) Yes: every
   drop costs a member, as in a real raid, and he no longer sinks after a bot
   standing in the air; (b) no, leave it. Recommend (a): coming back is a free
   pass like the cheat was.

Shared code: `IccRaidCheat` left `Shared/ICCSharedHelpers`; no other caller.

**Review:** causes 1-3 borne out on the 60 traces. Fixed:

- A chaser whose way to its `ledge` spot a puddle closed stood idle with reach
  held; it now goes back to him. One dropped past the edge walks in before it
  shoots.
- `floor guard intervene`: Intervene could run at a dropped bot past the edge.
- The plague spot's floor check runs only on the broken ring: it could move spots
  in phase one and the first winter too.

Left: 155 of the 230 bots in the gap were still walking as the floor went, 142
of them inside 45 yd, so a walk under way must now hold 1.5 s. The traces show
only its first 0.3 s; `405 gap` settles it.
