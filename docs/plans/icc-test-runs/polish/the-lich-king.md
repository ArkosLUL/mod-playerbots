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
decision number; `--ahead` lists 413's and 414's casts, spikes and saves; `--aims`
measures 402, 403, 410, 413, 414, 416 and 423, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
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
(332), and 405 and 409g have none: no floor cheat, a drop kills. The newest
results are `9bf26f496`'s (round 42's build, window 217); round 43's (`24171ceaa`, window
218) were spoiled by server freezes and are repeated, with rounds 44's and 45's.

**Fight model** (builds `71cd04ca2` to `9bf26f496`):

- At the engage he swings at his first victim (top threat) at once.
- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him; a median 41-47k at 25h, p90 56-63k, two in a row 1.7-1.9 s apart took
  13 of 19 main tanks there, before `lk.ahead`. Phase two: a median 38k and up to 65k
  at 25h, 1.86 s apart, 0.94 with Soul Reaper's haste, whose delayed hit is 44k, up to
  84k. A player backs up at 4.5 yd/s
  whatever its speed buffs, runs at 7; the move code takes a re-issue to one spot
  in the other direction only once the last move is cleared.
- Phase one (386): one walk round the ring, three lines stepping together (stops
  in the doc's Layout). Shamblings spawn in a 15 yd disc 15 yd in front of him,
  summoned at about 0:16, 1:16, 2:16, 3:16, out 5 s later; heal threat sends an
  untaunted one to a healer.
- Ice shards, shut until the first winter: a bot without sight of its target
  stands idle, healers can't see it.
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
  combat reach in 2D, measured at the removal.
- A Shambling's swing on a non-tank is 30-78k; three up kill about three times
  as fast as two. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim
  from wherever it stands: a 104° cone (90° at 10n) to about 20 yd plus anyone
  within 2 yd of its centre. A stun cancels its 1 s Enrage cast.
- Infest lands at about 0:07 then every 22.5 s in phase one; its ticks
  kill cloth in about 5 s unless healed past 90%.
- Winters: Pain and Suffering is a strip 7 yd to each side of the line from him
  through a random target, every 1.25-2.25 s, hitting a median 5-6. Ice Spheres walk to a random player from
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts
  (`d0bdaba21`). A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Soul Reaper comes 7-12 s after a heroic Frostmourne return. A taker past 30 yd
  never taunts; Hand of Reckoning and Taunt can miss, with no fallback; Soul
  Shriek's silence (73800) blocks Hand of Reckoning.
- The floor: a walk's path takes the height of whatever lies below it, so a walk
  to a target with no floor under it leads down; a bot standing or on a walk laid
  before stays up. The ring falls at each Quake (floor to 46-50 yd left). The
  second winter's cast lands after 2.5 s and takes the whole floor for 1.5 s;
  bots wait on the spurs at 46 yd. The script kills under Z 700.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later, immune or not. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the platform's rim wall (floor read at Z 818-838). Three grabs 1 s
  apart, each hanging 3-7 s, then about 3 yd/s slowed: a carry lasts 22.6 s at 25h, 19.5 at
  25n. One has 4.31M and 1.00M; 17 dealers do 190k a second at 25h. The first grab comes
  86-93 s after his 70%, 23.8-26.7 s after the Quake cast.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `9bf26f496`** (28 pulls at 25h, 30 at 25n, all wipes, 0 clean; the median
low): 25n A 44%, B 54%, C 39%, 30 of 30 reaching phase two, 12 the second winter, 8 phase
three, best 32%; 25h A 64%, B 65%, C 65%, 28 of 28 phase two, none the second winter, best
55%.

**Open failures**, ranked by pulls missed on `9bf26f496` (25h of 28 + 25n of 30):

1. Val'kyrs (r43): `valkyr drops` 56 (26, 30), 437 deaths (187, 250); `416 focus` 54, `416
   edge` 32 (20, 12), `405 valkyr` 30 (12, 18), `416 freed` 22 (15, 7), `valkyr drag` 14 (2,
   12).
2. Phase two's tanks and healing (r43): `414 ahead` 57, `414 tanks` 26 (14, 12), `reaper
   deaths` 14 of 55 (4, 10); his melee 519 deaths (237, 282), Infest 260 (165, 95).
3. Shamblings and ghouls: `386 ghouls` 58, `386 two dead` 32 (4, 28), `323 dps` 28 (19, 9),
   `308 plague` 22 (11, 11), `386 front` 15 (9, 6), `add tank` 9 (6, 3).
4. `413 ahead` 41 (14, 27), 75% being judged at 25h only; `413 mana` 3 at 25h, all B.
5. Raging Spirits: `233c shriek` 39 of 55 (22, 17), their melee 151 deaths (57, 94); `233b
   burst` 36 of 37 (23, 13).
6. 25h `233a frenzy` 28 of 28; `enrage` 9 (5, 4).
7. `defile spread` 17 of 57 (6, 11), `infest cover` 14 (5, 9), `227 p2 shield` 14 (8, 6),
   `healer split` 5 at 25n.
8. The walk's end: `386 end` 18 (10, 8), `386 places` 12 at 25h.
9. Late, 25n: `push` 6 of 12, `edge walk` 6 of 12, `side` 4 of 8, `232 spurs` 4 of 12.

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
- r35-r37 (371-373, 386, 390): the 3 yd trap trigger, the ring walk, held facing, the
  plague's goals, the holder backing up. Work; ghouls on the death knight partial.
- r38 (402, 403): steps from 85%, traps left towards the next place, the 71% stop for
  Infest, ranged help on a Shambling, pets home. Works.
- r39 (405): nobody walks in the second winter's gap, no floor cheat. Works; `405
  valkyr` partial.
- r40 (409g): a bot a Val'kyr drops with no floor under it falls to its death. Works.
- r41 (410, 412): three winter groups, the spirit tanks between them, the Shambling
  before the spirits, Misdirection on both. Works; the 25h spheres partial.
- r42 (413): heals ahead of the hits, saves one at a time. Works at both sizes, no
  tank of his lost in phase one.
- r43 (414, 416): the same in phase two, its leftover Shamblings first, one Val'kyr at a
  time. No result yet.
- r44 (423): one melee stun kept for a Shockwave into the raid, 2-3 min damage cooldowns of
  the first winter kept for the first wave. No result yet.
- r45 (424): one healer a hit, Shockwaves in the forecast, the discipline priest heals ahead
  last. No result yet.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first, and a
  taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs
  and DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10): more walk-back damage than melee chase saved.
- Focus and the 72% hold (253, 277, 288, 310; r21-r32): a 25h Shambling took
  60-86 s against 60 s summons (323).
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
- Trap squares (229, 308, 371; r23-r35): melee crossed traps (386).
- The free tank picking up every ghoul wave with a DPS death knight alive (372,
  r35): the plague sat on a ghoul for a third of each Shambling's life.
- A hunter's Distracting Shot on each new Shambling (386, r36): 47 of 96
  casters dead within 12 s (390).
- Two winter clusters 60° apart (to r40): built for a 104° cone that is a strip
  (410). Guards alone on the spheres: under one bot on each.
- Melee on one Val'kyr, ranged on the next (VG, to r42): 33 of 142 freed in the first
  wave at 25h (416).
- An external and a button on every Soul Reaper in phase two (174, 190, to r42): spent on
  hits that could not kill (414).
- The floor rescue (`lk.floorsnap`, to r38), widened, or the wait moved inside its
  44 yd: it hid our own walks through the floor (405).

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), Infest shields
(47), five healers at 25 (61), the video guides (62), every difficulty unless
heroic only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218, the
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234);
279, 289, 304, 305, 307-309, 311, 312, 314, 315, 319, 323, 324, 332, 347, 349,
350, 371, 373. 386's ring walk, its ghouls on a DPS death
knight, judged by how fast the plague kills the Shamblings. The holder faces him on every step, its
healers walk once it stands, no Distracting Shot (390). 402: a step's trap is
walked off towards the next place; no stand behind a shard; four ranged on
spheres, the rest on the leftover Shambling (lane may tune); no Hymn of Hope or
Divine Hymn round a phase one Infest; the stop at 71% (lane may tune) for
Infest, 10 s at most and never past the next summon. 403: ranged help on a
Shambling at 50% from 20 s before the third or while three are up (lane may
tune), no pet on him or a sphere in a winter. 405: no cheats, the floor is
handled as a real raid does. 409g: a dropped bot dies as a real player does,
nobody walks to or resurrects it. 410: three tight winter groups, the spirit
tanks in the gaps, the free tank on its Shambling first (radii and bearings
within 5 yd, the split and the guards lane may tune; groups further apart or a
fourth asked first). 412: hunters misdirect a fresh Shambling, then each spirit, in
both winters. 413: predictive healing whole, phase one, every size (floor, lead,
return health lane may tune). 414: the same in phase two, no save kept for a first swing;
a leftover Shambling before any spirit there; spheres from 28 yd at 25h (lane may tune).
416: every damage dealer on one Val'kyr until she lets go, a healer's first, damage
cooldowns kept for the waves (when in one lane may tune). 423: one melee keeps a stun for a
Shockwave while the raid runs past, no detour; the first winter's 2-3 min damage cooldowns
wait for the first wave. 424: the shared prediction fixed for an upstream PR, the
discipline priest heals ahead last; then 30 pulls at 25h each with it on and off. The 90%
threat brake stays.
Every mechanic is polished until bots do it in every pull.

**Open questions:** none. Round 43's two are answered (423).

## Round 45 (decision 424: the shared heals ahead, his priest, the Shockwave)

**Read:** `early/q-the-lich-king-3.md` (16 pulls at 25h) and `-1.md` (23 at 25n) of
`24171ceaa`, `--window`; `g-predict.PLAN.md` part 4, measured on the same pulls. Freezes
spoiled them, so they say what the heals do, never who dies.

**Stop rules:** waived, the scope is the decision's.

**Rounds 43 and 44: no verdict, still to judge** in the next window with this one:

| Line (r43, r44) | `9bf26f496` 25h; 25n | Aim |
|---|---|---|
| first waves freeing one, two | 13, 3 of 28; 30, 29 of 30 | 90%, half at 25h |
| first wave freed at 25n | 74 of 81 (with the window before 145 of 163) | 89% or more |
| over the edge a pull | 8.8; 5.4 | 5 or fewer at 25h |
| dealers on a Val'kyr on the same one | 68%; 70% | 90% |
| ranged, melee walking while one carries | 38, 39%; 41, 41% | 20%, no more |
| phase two pulls losing his tank with the raid up; the free one | 12, 5; 12, 0 | 5, 2; 5, 0 |
| cast heal under way at his hits there | 43%; 45% | 60% |
| killed by a leftover Shambling there | 24; 0 | 5; 0 |
| spheres burst | 40 of 224; 13 of 240 | 22 at 25h |
| Shockwaves into the raid on a move, stopped | 0 of 4; 1 of 6 | 3 in 4 |
| dead to them | 18; 10 | 4; 3 |
| Enrages left open | 5 of 301; 4 of 319 | no more |
| 2-3 min cooldowns in the first winter | 55; 59 | 3 or fewer |
| held ones cast on the first wave | none held | 75% |

Their back-outs (reasons in the history's rounds 43 and 44):

- *416:* under 89% of the first wave freed at 25n: the old split there. *Cooldowns in waves:*
  under 6 on a wave a pull at 25h: open from phase two's start.
- *Standing till 27 yd:* Infest deaths over 5.9 a pull at 25h, or `405 valkyr` missed in over
  12 and 18 pulls: follow from 20 yd. *Heal hold round a grab:* his tank dead inside
  those 11 s in 3 pulls: 2 s before.
- *414 a:* paladin mana at phase two's end under 20% on average, or Infest as above: heals
  ahead off there, saves and spikes stay.
- *28 yd:* leftover Shamblings into phase two in over 2 pulls of 28, or first winter spirit
  deaths over 34 at 25h: 23 yd.
- *423 a:* over 1 Enrage in 30 open, or the free tank dying to an enraged Shambling in 2
  pulls more (0; 1): the kept stun answers every Enrage while no walk is under way.
- *423 b:* spirit deaths over 34 at 25h once 28 yd is out: Feral Spirit is free. Under half
  the held ones cast on the wave: they join `lk.burst`.

**What was wrong** (25h; 25n):

- Two healers for one hit: 10.4; 9.3% of the landed heals ahead within 0.7 s of another's.
- A later cast taken for the heal ahead, by spell id: 33 of 1,591; 111 of 2,684, 3; 11 let go.
- Casts broken for a spike: 67 in 16 pulls, 6 of their targets dead within 4 s; 35 and none.
- Shockwave was not in the forecast: 30; 35% of its big hits on a tank met a cast heal,
  of all big hits 59; 53%.
- The discipline priest, second in the tank healers' rank, did 38; 33% of the heals ahead and
  19.7; 19.2 shields a minute (25.8; 21.6 on `0a1cfda74`, before there were any).

**Built.** Shared: one healer a hit, the cast followed and not its spell, no spike breaking a
dying member's heal (here `IsDying`, low if Infested), Beacon of Light copies only where they
land. His own:

- *Shockwave* (`AddShockwaves`, `LichKingPredict.cpp`): every one being cast, for its victim
  and any tank in its cone. One a stun will stop (r44) counts until its cast ends. 85 of 184
  hit nobody at 25h, so about half of what it adds never lands.
- *The priest* (`AssignAhead`, `LichKingHealers.cpp`): `lk.healsahead` names as many healers
  as heal the tanks, discipline priests last. `lk.healer`, the stones and the taker's heals
  are as before, so he still heals and shields the tanks and answers spikes.

**Replayed** (the freed healers do nothing in it): pairs 10.4 to 4.2; 9.3 to 3.7%, the ones
left tanks under the floor even with the first heal; heals ahead landed 988 to 814; 1,826 to
1,533; big hits with a direct heal 59.1 to 57.0; 53.3 to 52.3%. The rule against breaking a dying
member's heal spares every one of the dead.

**Next window must show** (30 pulls a size, `--window`, the lines after `--aims`):

| Line | `24171ceaa` 25h; 25n | Aim | Out |
|---|---|---|---|
| heals ahead within 0.7 s of another's | 10.4; 9.3% | under 4% | |
| big hits with a cast heal under way | 59; 53% | no fewer | under 55; 49% |
| heals followed onto a later cast | 33; 111 | none | |
| broken for a spike on a target under 25% | 4; 1 | none | |
| Shockwave's big hits with a cast heal under way | 30; 35% | 50% | 30; 35% or less |
| shields a minute alive | 19.8; 19.2 | 24 at 25h | under 21 |

- **Then the comparison** at 25h: the same build with `Playerbots.RaidPredictiveHealing` off,
  30 pulls, the same number of raids; the reader splits a window by it. Off, the saves see the
  whole shortfall and go sooner, so read `413 saves` and his tank's deaths together.
- **Way out:** big hits under the line: one healer a hit (`363a6dacc`). Shockwave no better:
  delete `AddShockwaves` and its call. Shields under 21 a minute: the heals ahead were not what
  held the priest up, so he goes back to his rank (`3730c93bf`). The same if Infest deaths rise at
  25h while his shields do too: the druid or shaman named instead is missed on the raid.
- **Pointing elsewhere:** a Shockwave met by a heal and the tank dead: the hit with a
  Shambling's swing beside it is the size of the tank, a save's job.

**Navprobe:** no new coordinate. **Missed, not coded:** State's open failures. **Questions:**
none. **Shared code:** `RaidPredictiveHealing`, `healing.py`, the switch.
