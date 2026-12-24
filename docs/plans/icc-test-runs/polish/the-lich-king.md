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
decision number; `--aims` measures 402, 403 and 410; `--window <report>` sums
both over a window), tests in `tools/botobs/tests/test_the_lich_king.py`.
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
results are `0a1cfda74`'s (round 40's build, window 215).

**Fight model** (builds `71cd04ca2` to `0a1cfda74`):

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
- Winters: Pain and Suffering is a strip 7 yd to each side of the line from him
  through a random target (`spell_custom_attr` CONE_LINE; `spell_cone` unread),
  every 1.25-2.25 s, hitting a median 5. Ice Spheres walk to a random player from
  10 yd round him. A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Phase two frame 0, C (503.63, -2124.66): holder (0°, 3), free tank (20°,
  4), stack centre (180°, 5).
- Defile 38 s after each Quake, then every 32.5 s; Val'kyr 20 s after the
  first Quake, then every 45 s. Soul Reaper 40 s after each Quake's cast
  start, then every 30.5 s, 7-12 s after a heroic Frostmourne return; its 5 s
  DoT ends with +100% melee haste on him for 5 s. A taker
  past 30 yd never taunts; Hand of Reckoning and Taunt can miss, with no
  fallback; Soul Shriek's silence (73800) blocks Hand of Reckoning.
- The floor: a walk's path takes the height of whatever lies below it, so a walk
  to a target with no floor under it leads down; a bot standing or on a walk laid
  before stays up. The ring falls at each Quake (floor to 46-50 yd left). The
  second winter's cast lands after 2.5 s and takes the whole floor for 1.5 s;
  bots wait on the spurs at 46 yd. The script kills under Z 700.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later, immune or not. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the platform's rim wall (floor read at Z 818-838).
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `0a1cfda74`** (10 pulls each, all wipes, 0 clean; the median
wipe health): 25n A 66%, B 56%, C 57%, 30 of 30 reaching phase two, 8 the second
winter and phase three, best 38%; 25h A, B and C 69%, 26 the first winter, 23
phase two, none the second winter, best 61%.

**Open failures**, ranked by pulls missed on `0a1cfda74` (25n + 25h):

1. Phase one's Shamblings and ghouls: `386 ghouls` 59 (30, 29), `386 two dead` 33
   (27, 6), `386 front` 28 (16, 12), `add tank` 27 (16, 11), `323 dps` 26 (6, 20),
   `308 plague` 21 (11, 10).
2. The winters (r41): `233b burst` 42 of 44 (17, 25), `winter adds` 18 of 56
   (10, 8), Raging Spirit melee 282 deaths (150, 132). Phase two's
   `233c shriek` 37 of 51 (19, 18), and leftover Shamblings there, 72 deaths at
   25n (question 1).
3. Val'kyrs: `valkyr drops` 40 of 53 (26, 14), 251 deaths (180, 71); `405 valkyr`
   21 of 45, `valkyr split` 19 of 46 (13, 6), `valkyr drag` 17 of 51 (13, 4),
   `edge casters` 15 of 27.
4. 25h `233a frenzy` 28 of 29, `enrage` 9 (5, 4).
5. Phase two's tanks and healing: his melee 412 deaths (231, 181), Infest 162 (64,
   98); `reaper cover` 22 of 36 (16, 6), `227 p2 shield` 16 of 50 (5, 11), `defile
   spread` 12 of 44, `healer split` 10 at 25n.
6. The walk's end: `386 places` 16 at 25h, `386 end` 10 (6, 4).
7. Late, 25n: `side` 7 of 8, `edge walk` 4 of 8, `push` 3 of 8.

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
  Infest, ranged help on a Shambling, pets home. Held; 25n's phase one Infests
  kill more without hymns (13, was 1, in two casts). Its winter seats: r41.
- r39 (405): nobody walks in the second winter's gap, every walk ends on the
  floor once the ring is down, no floor cheat. Held on `0a1cfda74`: `405 deaths`
  0 and 0, `405 gap` 0 of 8, `405 dips` 1 of 53 (a drop's); `405 valkyr` partial.
- r40 (409g): a bot a Val'kyr drops with no floor under it falls to its death.
  Works but for the rim wall, fixed in r41.
- r41 (410): three winter groups, the spirit tanks between them, the Shambling
  before the spirits. No result yet.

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
- Two winter clusters 60° apart (to r40) with their guards in one (to r37), then
  six seats and guards between them (402): built for a 104° cone that is a strip;
  replaced by 410's groups. Guards alone on the spheres: under one bot on each.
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
nobody walks to or resurrects it. 410: three tight winter groups, the spirit
tanks in the gaps, the free tank on its Shambling first (radii and bearings
within 5 yd, the split and the guards lane may tune; groups further apart or a
fourth asked first). The 90% threat brake stays. Every mechanic is polished until
bots do it in every pull.

**Open questions:** 1, in Round 41.

## Round 41 (build `0a1cfda74`'s results, decision 410)

**Read:** `w215-the-lich-king-25h-job3.md` and `w215-the-lich-king-25n-job4.md`
(30 pulls each), all 60 traces and window 214's 60, `boss_the_lich_king.cpp`,
`Spell.cpp` (`SelectImplicitConeTargets`) and `HasInLine`.

**Stop rules:** waived, the scope is the user's: 410 whole.

**Verdict on r40 (409g):** the fall works. Of 261 falls every one let go from 54
yd out dropped into the void and died a median 4-8 s later. One flaw: 12 let go
49.5-53.7 yd out came down on the platform's steep rim wall at Z 818-838, counted
as landed, and 9 of them (25n) walked back up and fought; those gave his dips too.

| Line | `f43c5bc90` (25h; 25n) | `0a1cfda74`, Spirit of Redemption left out |
|---|---|---|
| `409 drops` missed | 20 of 21; 21 of 22 | 1 of 14; 10 of 26, all on the rim |
| `409 his dips` | 9 of 26; 4 of 29 | 1 of 23; 2 of 30, all on the rim |
| `409 floor` | not measured | 0 of 2; 0 of 21 |

A holy priest's Spirit of Redemption after such a death read as "back up": the
reader now leaves it out.

**Built:**

1. *Groups* (`LichKingStands`): 410's bearings at r 54, each a 0.8 yd spiral, so
   14 bots fit in 3 yd. Healers and ranged split evenly, melee in the middle, a
   guard a group and a fourth in the middle. On the spurs the same at r 46.
2. *Gaps* (`LichKingSpirits`): each spirit tank in one gap a winter, its pile at r
   57. It leads the pile in from beyond, then stands on its outer side: at the old
   spots piles faced a median 57-65° off outward, the tank 5 yd to one side.
3. *The Shambling first*: target, taunt and walk (`gap fetch`) of the free tank,
   or of the last bot tank with it dead; a spirit goes to the tank with less to
   hold. Nobody else, pets and area damage included, hits one not yet held 3 s.
4. *Spheres:* any ranged shoots one within 18 yd of its target first. Guards alone
   don't do it: those killed at 25h died a median 14 yd off, 26-27% burst with all
   four alive, first shot 8 s in, under one bot on each.
5. *The rim* (`LichKingFall`): a fall that touches ground above Z 801 slides 2 yd
   outward and goes on.
6. *Reader and sheet*: 410's figures per winter in `--winters` and summed in
   `--aims`; `fightmodel.py static` prints a CONE_LINE spell as a strip.

7. *Hunters* (412, `LichKingRedirects`, added after the review): one hunter's
   Misdirection on each fresh Shambling, then each spirit, rooted ones too.

Gone: the clusters, seats and spirit spots, the 28 yd spirit walk.

**Fixed in review**, none of it met by a bot raid with both tanks up:

- A lone tank holding a Shambling never walked into taunt reach of a spirit at the
  third group (39 yd off, 27 needed), so nobody took it: it goes now, Shambling along,
  its cone near the middle group for some 3 s. Back out: Shockwave deaths in the
  middle group during a `gap reach`.
- With a human tank: the bot tank taunted the Shambling off it, led and reached for
  its spirits, and melee stood idle in the middle group beside what it held.
- Two loose Shamblings within 10 yd got one taunt, no Challenging Shout or Roar.

**Checked:** a spirit is taunted from the gap for the two groups beside it (15 yd),
for the third after a walk of up to 14 yd inside its 3 s root. On its way it can't
shriek: the first comes 12-15 s after it appears. A Shambling can Shockwave on its
way in: from I10 (230, 50) to the 227.75 gap its cone points at the tank past it,
outward; one fetched among the groups is the open risk.

**Next window must show** (deaths in the first winter; 30 pulls a size):

| Line | `f43c5bc90` 25h; 25n | `0a1cfda74` 25h; 25n | Aim 25h; 25n |
|---|---|---|---|
| to Shamblings | 22; 120 | 57; 58 | 5; 20 or fewer |
| to Raging Spirits | 89; 100 | 96; 64 | 44; 50 or fewer |
| to Ice Burst | 33; 7 | 79; 8 | 33; 7 or fewer |
| spheres burst | 60 of 208; 27 of 238 | 65 of 205; 26 of 240 | fewer |
| members a strip hit, median | 5; 5 | 5; 5 | 7 or fewer |
| to the strip | 14; 1 | 29; 1 | 14 or fewer at 25h |
| second winter 25n: spirits, Ice Burst | 66, 8 in 14 | 32, 2 in 8 | no more a pull |

And `409 drops` and `409 his dips` 0 with a dropped member, `412 redirects` 60% or
more (0 of 5 in two pulls of `0a1cfda74`).

**Back out:**

- Strip median over 7, or over 14 strip deaths at 25h: groups further apart or a
  fourth one, asked first.
- *4* (18 yd): leftover Shamblings alive into phase two up from 4 of 22 at 25h
  with Ice Burst deaths not down: guards only again.
- *7*: spheres bursting on a group up while `lk.target` shows hunters on `redirect`:
  Shamblings only, spirits left to the taunt.
- *5*: a dropped member read under the platform and alive 16 s later: end the
  slide at the first ground.

**What would point to another cause:** Shambling deaths with `lk.target` on it and
`gap fetch` noted: the taunt was down or resisted, not the order. Spirit deaths on
a member whose tank held a Shambling: two loads on one tank, so split by hand.

**Navprobe** (display 9257, ring down): group seats at r 46 on -25.5, 0 and 25.5
±3.5°, the tanks on ±12.75. Display 9276: a tank up to 6.5 yd to either side of
its gap's bearing at r 50-62.

**Missed, not coded:** State's open failures 1 and 3-7.

**Question:**

1. In phase two leftover Shamblings killed 72 at 25n on `0a1cfda74` (30 on
   `f43c5bc90`): the free tank goes to its spirit and ignores them. Should it keep
   410's order there too, the Shambling first, held on the leftover spot beside
   him? (a) Yes; (b) no, let r41 kill them in the winter and look again.
   Recommend (a): the same loss, the same cure.

**Shared code:** none in C++. `tools/botobs/gamedata/gamedata.py` and `sheet.py`
(the strip), with a test; every other cone prints as before.
