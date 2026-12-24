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

**Fight model** (builds `71cd04ca2` to `f43c5bc90`):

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
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later, immune or not. He turns to a dropped bot in under a second (r40 resets
  its threat).
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `f43c5bc90`** (10 pulls each, all wipes, 0 clean; the median
wipe health): 25n A 69%, B 52%, C 52%, 29 of 30 reaching phase two, 14 the second
winter, 13 phase three, best 38%; 25h A 69%, B 68%, C 66%, 26 the first winter
and phase two, none the second winter, best 48%.

**Open failures**, ranked by pulls missed on `f43c5bc90` (25n + 25h):

1. The Shamblings: `386 ghouls` 58 (29, 29), `386 front` 34 (21, 13), `add
   tank` 28 (20, 8), `386 two dead` 28 (27, 1), `323 dps` 25 (8, 17), `308
   plague` 18 (6, 12).
2. `233b burst` 43 of 45 (18, 25), `winter adds` 19 (15, 4), Raging Spirit melee
   (345 deaths, 255 at 25n); phase two's `233c shriek` 42 (23, 19).
3. Val'kyrs: 262 members dropped past the edge (122, 140) in 43 pulls; `405
   valkyr` 21 of 47, `valkyr split` 20 of 47 (7, 13), `valkyr drag` 10 (9, 1),
   `edge casters` 14 of 20 at 25n.
4. 25h `233a frenzy` 28 of 30, `enrage` 15 (7, 8).
5. Phase two's tanks and healing: `reaper cover` 19 of 42 (11, 8), `defile
   spread` 12 of 44, `227 p2 shield` 10 (5, 5); 25h's Infests kill 205, his melee
   272.
6. The walk's end: `386 end` 12 (9, 3), `386 places` 9 (1, 8).
7. Late, 25n: `side` 8 of 13, `edge walk` 5 of 14, `232 spurs` 3 of 14; `lust` 9,
   `healer split` 6 of 30.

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
  `405 deaths` 0 and 0 (5; 62), `405 dips` 1 pull (one bot on a stack walk, 25h),
  `405 gap` 1 of 14 pulls at 25n, `386 traps` and `steps` clean. `405 valkyr`
  missed in 10 of 21 and 11 of 26 pulls. Top deaths: his melee 272, Infest 205,
  Shockwave 93 at 25h; Raging Spirit 255, his melee 198, Soul Shriek 193 at 25n.
- r40 (409g): a bot a Val'kyr drops with no floor under it falls to its death. No
  result yet.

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
handled as a real raid does. 409g: a dropped bot dies as a real player does,
nobody walks to or resurrects it. The 90% threat brake stays. Every mechanic is
polished until bots do it in every pull. The user's detailed feedback on this
fight is due, for a build of its own.

**Open questions:** none.

## Round 40 (build `f43c5bc90`'s results, decision 409g)

**Read:** `w214-the-lich-king-25h-job3.md` and `w214-the-lich-king-25n-job4.md`
(30 pulls each), all 60 traces, and in the core `Player::HandleFall`,
`EnvironmentalDamage`, `MotionMaster::MoveFall` and `boss_the_lich_king.cpp`.

**Stop rules:** waived, the scope is the user's: 409g and nothing else.

**Verdict on r39:** in State, "Fixes in place".

**How a real player's drop ends:** by the script, not by fall damage. Every 5 s it
kills any player under Z 700 (`Unit::Kill`, which asks for no immunity). A client
falls from Z 846 to 700 in about 4.0 s, so the player dies 4-9 s after the drop,
Divine Shield or not. Only when he no longer runs his script (a wipe) does the fall
go on to the flat Z 0 the map reads there, about 15.6 s, where `HandleFall` deals
its damage and immunities count. That kill works on bots: 48 sunk ones on older
builds died with `cause: script`.

**Why bots lived** (`f43c5bc90`, 25h; 25n): nothing on the server moves a bot down.

1. 140; 122 living members let go past the edge, in 21; 22 pulls. 46; 20 of them
   died within 16 s, none to the fall: Infest 22; 10, his melee 22; 5, a Raging
   Spirit 1; 4, Soul Reaper 1; 1. The rest walked back in 4-9 s.
2. He turns to a dropped bot 0.0-0.7 s after the drop and his path to it leads
   straight down: under the floor to Z 798-835 in 9; 4 pulls. That is 13 of 60;
   the "10 of 60" of round 39 was `d7cf9fb65`'s.

**Built:**

1. *The fall* (`Jobs/LichKingFall`). Any bot's tick, every 200 ms, notes who a
   Val'kyr carries, and once she lets go whether floor reads under it (`lk.drop`:
   `carried`, then `floor` or `fall`). On `fall` it stops casting, attacking and
   walking, loses its threat and drops at real gravity (`MoveFall`). The script
   does the killing; a fall that reaches the ground lands through `HandleFall`.
   The ring that fell at a Quake counts as no floor, and so does a release by the
   second winter's despawn.
2. *Nothing else until it dies*: a multiplier zeroes its every action, its ticks
   end early, and no duty, external, cure or election counts it.
3. *The body*: no resurrect target for anyone, and no Soulstone or Reincarnation
   of its own, until it lives again after the wipe.
4. *Reader*: the mechanic "dropped past the edge by a Val'kyr" in the window
   report; `409 drops`, `409 floor`, `409 his dips` in `--guide`; `--valkyrs`
   lists each member let go. Infest, Soul Shriek, spirit, reaper taker and `232
   spurs` counts leave these deaths out.

Real players are never touched: only bots are noted as carried.

**Next window must show**, `f43c5bc90` in brackets (25h; 25n). No back-out: the
user ordered it, a miss means a cause is left.

| Line | Aim |
|---|---|
| `409 drops` | every one dead, 0 acted, 0 back up (missed in 20 of 21; 21 of 22 pulls) |
| `409 his dips` | 0 with a dropped bot as his victim (9 of 26; 4 of 29) |
| `409 floor` | 0 dropped over floor dead under it (not measured before) |
| `405 deaths` | 0 beside the drops (0; 0) |

Deaths in phase two will rise: 94 and 102 dropped members lived on before. So
compare pulls by phase reached, not by deaths. `valkyr drops` (11; 3) will fail in
every pull with a drop, as it should.

**What would point to another cause:**

- `409 drops` with members alive and no `lk.drop` in the trace: the 200 ms scan
  missed the ride.
- `lk.drop` `floor` for one let go 50 yd or more out in phase two, or `fall` for
  one inside 46: the collision read of the broken ring is wrong at that spot. It
  is the one part no trace could prove before the pulls.
- Deaths later than 9 s after `fall`: the script wasn't running, or the drop
  stopped on the way.
- `409 his dips` over 0: his victim kept despite the threat reset.

**Navprobe:** nothing, no new coordinates.

**Missed, not coded:** State's open failures. No new cause found.

**Question:** none.

**Shared code:** `GenericTriggers.cpp` (`SelfResurrectTrigger`) and
`PartyMemberToResurrect.cpp` ask `IsLkFallBody`, beside the ToC and Yogg-Saron
checks and false on every other map. `tools/raidtest/pulls.py`: a new reader
hook, `death_mechanics(trace)`; every other reader keeps its report.
