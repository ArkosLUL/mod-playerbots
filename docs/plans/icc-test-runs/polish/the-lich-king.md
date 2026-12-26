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
measures 402, 403, 410, 413, 414, 416, 423, 433 and rounds 48 and 49, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. The newest results are `360f5758b`'s (round 48); rounds 43 to
48 are settled.

**Fight model** (builds `71cd04ca2` to `360f5758b`):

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
  as fast as two. A stun cancels its 1 s Enrage cast.
- Infest's ticks kill cloth in about 5 s unless healed past 90%.
- Winters: Pain and Suffering is a strip 7 yd to each side of the line from him
  through a random target, every 1.25-2.25 s, hitting a median 5-6. Ice Spheres walk to a random player from
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts.
  A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Soul Reaper comes 7-12 s after a heroic Frostmourne return. A taker past 30 yd
  never taunts; Hand of Reckoning and Taunt can miss, with no fallback, and
  Soul Shriek's silence blocks the first.
- The floor: a walk's path takes the height of whatever lies below it, so a walk
  to a target with no floor under it leads down; a bot standing or on a walk laid
  before stays up. The ring falls at each Quake (floor to 46-50 yd left). The
  second winter's cast lands after 2.5 s and takes the whole floor for 1.5 s.
- The last Defile before 40% lands 0.1-13 s before the second winter, 20-30° off his bearing at 22-40 yd with
  the target running sideways, and lies there for all of the walk out.
- Vile Spirits come 20 s after the second Quake, then every 30 s, and land 15 s later; a Soul Reaper 40 s after it,
  then every 30.5 s, so one falls in nearly every landing.
- Phase three at 25n starts at a median 8:11 with 39% left: 10% before the Berserk needs 57k damage a second, 20 or more alive
  do 65k. Harvest Soul comes 14 s after the second Quake, then every 75 s: six ticks of 11.6k on 27k health, then up to 60 s
  inside. A lost one triples his swings for 15 s: 15.8 deaths a minute, else 2.0, 3.3 with one tank.
- A Vile Spirits wave costs the raid 175k damage, 73k of it the soaker's; killing one spirit takes 2.6M.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. She flies to the drop
  spot nearest the grab (1,527 of 1,531 flights; the ten are in the doc's Duties). At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later, immune or not. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the platform's rim wall (floor read at Z 818-838). Three grabs 1 s
  apart, each hanging 3-7 s, then about 3 yd/s slowed: an unfreed carry lasts 21 s at 25h. One has
  3.89M there (1.3 modifier) and 1.00M at 25n; 15 dealers on foot do 165-190k a second on the called one. The first grab comes
  86-93 s after his 70%, 23.8-26.7 s after the Quake cast.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `360f5758b`** (30 pulls at 25n, 10 a design; 0 clean):

| 25n | Sixth death, his health then | Best, median | Second winter; phase three |
|---|---|---|---|
| A | 8:02, 40% | 26, 37% | 9; 8 of 10 |
| B | 10:02, 32% | 10 (a kill, 13 alive), 28% | 10; 10 |
| C | 8:49, 38% | 20, 32% | 10; 10 |

A's first deaths are Val'kyr drops, 23 of the 32 falls. 25h: best 40%, median 53% (49% in round 47); it waits for the
answer on the Val'kyrs' health.

**Open failures**, ranked by what they cost (25n on `360f5758b`; `--guide` misses are `b41aa01fd`'s, 25h; 25n of 30):

1. Lost Harvests, 25n (r49): 27 of 44, and most of his 14.8 kills a pull follow one or a dead tank.
2. Val'kyrs at 25h: 0.74 freed a wave. Damage, not play (r48): her health modifier is the user's.
3. Vile Spirits, 25n: Spirit Burst 7.7 deaths a pull, 96 of 1032 bursts on three or more. Next: `raid-positions`.
4. Raging Spirits, 25n: 6.8 deaths a pull, most in broken raids; first swings 17 of 180.
5. Val'kyr drops in design A, 25n.
6. The second winter's way out, 25n (r49): 32 dead in two pulls.
7. Damage at 25h: 73k a second on him in phase two; `323 dps` 20; 13.
8. Infest at 25h, phase two: 1.24 deaths a minute.
9. Shamblings and ghouls: `386 ghouls` 30; 30, `386 two dead` 3; 21, `386 front` 9; 13.
10. Heals ahead: `413 ahead` 20; 25, `414 ahead` 5; 22.
11. `233a frenzy` 29 at 25h; `233c shriek` 11; 5; `valkyr drag` 0; 11, `edge casters` 3 of 24; 9 of 13, `push` 1 of 4; 8,
    `healer split` 2; 7.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r40 (to 409g): work. Partial: the phase two heal hold (r12-r28), loose adds (r30-r34), ghouls on the
  death knight (r35-r37), `405 valkyr` (r39).
- r41 (410, 412), three winter groups and Misdirection: works, the 25h spheres partial. r42 (413), heals ahead of
  the hits: works. r43 (414, 416), the same in phase two, one Val'kyr at a time: works. r44 (423), a stun kept for a
  Shockwave, cooldowns for the first wave: works. r45 (424), Shockwaves in the forecast: works.
- r46 (433), the spirits aside at the Quake, the raid straight in, taunts before the root ends: works.
- r47 (433), one camp for phase two's grabs, ranged and healers standing in a carry, only a Defile's target runs,
  siphoners after him, no ghoul taunts in a winter: works. Missed: one line at 25n (47%), first swings.
- r48 (433), the second winter on his side off the puddle, the free tank on the Vile Spirits, the spirits aside at
  the second Quake too: works. Missed: Spirit Burst deaths, bursts on three or more, first swings.
- r49 (433's 9), the Harvest Soul won inside, its victim kept through the drain, a strong save after a lost one, the
  second winter's side measured from the raid: no result yet.

**Ideas tried and rejected** (more in the boss doc's Duties):

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first.
- A threat brake alone against spirit flips (r5): spells in flight, procs and DoTs carry a braked DPS past it.
- Dragging him out at 70% (r10): the walk back cost more.
- A cure slack past jump reach (r27): the core's player reach is exactly 10 yd 3D.
- The heal hold in phase three (r28, reasoned): its stack walk is the side flip away from Vile Spirits.
- Trap squares (229, 308, 371; r23-r35): melee crossed traps (386).
- The free tank picking up every ghoul wave with a DPS death knight alive (372, r35): the plague sat on ghouls.
- Guards alone on the spheres (to r40): under one bot on each.
- Melee on one Val'kyr, ranged on the next (VG, to r42): 33 of 142 freed in the first
  wave at 25h (416).
- An external and a button on every Soul Reaper in phase two (174, 190, to r42): spent on
  hits that could not kill (414).
- The Quake hold at 38 yd in the first winter (to r45): the spirits came in through the raid (433).
- The stun kept between walks too (r44): 1 Enrage in 11 open at 25h.
- Only ranged stopping for a sphere on the walk in, melee and healers from 12 yd (r46): 53 bursts at 25h.
- An immune damage dealer 10 yd ahead for the Vile Spirits (to r47): 95 of 445 bursts on three or more (433).
- The second winter always north (to r47): 433.
- Spirits dealt to the tank holding fewest (to r47): it stood 20-38 yd off, the other 3-16.
- The second winter's side only kept as first picked (replayed, r49): its way out fouled in one more pull.
- Freeing the called Val'kyr faster by stopping area spells (measured, r48): their casters do no less to her.
- The camp at C behind him (to r46): 15; 13% of full waves flew on one line, 0.66; 2.29 freed (433).
- The spread 3 s before each Defile, ranged and healers walking after a carrier, siphoners first (to r46): 433.
- The free tank's spot clamped to 5 yd (replayed, r46): the cone on a camp member twice as often.
- The floor rescue (`lk.floorsnap`, to r38): it hid our own walks through the floor (405).

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), Infest shields
(47), five healers at 25 (61), the video guides (62), every difficulty unless
heroic only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218, the
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234);
279, 289, 304, 305, 307-309, 311, 312, 314, 315, 319, 323, 324, 332, 347, 349,
350, 371, 373. 386's ring walk, its ghouls on a DPS death knight. 390: the holder faces him on every
step, no Distracting Shot. 402: a trap is walked off towards the next place; four ranged on spheres, the rest on the
leftover (lane may tune); the stop at 71% (lane may tune) for Infest. 403: ranged help on a Shambling (lane may
tune), no pet on him or a sphere in a winter. 405: no cheats. 409g: a dropped bot dies as a player does. 410:
three tight winter groups, the spirit tanks in the gaps, the free tank on its Shambling first (radii and bearings
within 5 yd, the split and the guards lane may tune; groups further apart or a fourth asked first). 412: hunters
misdirect a fresh Shambling, then each spirit. 413, 414: predictive healing in phases one and two (floor, lead, return
health lane may tune), a leftover Shambling before any spirit; spheres from 28 yd at 25h (lane may tune). 416: every
damage dealer on one Val'kyr, a healer's first, damage cooldowns kept for the waves (when in one lane may tune).
423: one melee keeps a stun for a Shockwave while the raid runs past. 424: the shared prediction fixed. 433: the
study's picks 1 to 13 and 15 to 17, of which 1, 2, 3 and 10 are r46's, 4 to 7 r47's (5 replaces 86, 146
and 173, 7 replaces 416's follow for ranged and healers), 16 and 17 r48's, 9 r49's and 8, 11, 13 and 15 later rounds';
12 is left out for the brake;
the Val'kyrs keep their 1.3 health modifier until the user decides;
25h judged by how far it gets, 25n by kills. The 90% threat brake stays.
Every mechanic is polished until bots do it in every pull.

**Open questions:** the Val'kyrs' 1.3 health modifier and (150, 8) as the first camp (both with round 48); the test harness waiting
during his outro, a video of a healer inside the sword (round 49).

## Round 49 (phase three: the Harvest Soul, and 433's pick 9)

**Read:** the plan `plans/the-lich-king-r49-tactics.md`; the 30 pulls at 25N of `360f5758b`, whose figures these are. The plan's
scripts were run again and agree with it, but for the two points under Reader.

**Round 48, settled: all of it stays.**

| 25N | Before | Now | Verdict |
|---|---|---|---|
| second winter deaths, a puddle's | 8.1 a winter, 150 | 2.9, 29 | works; the 29 are change 4's |
| his strip's | 22 | 4 | aim 11, works |
| sixth death after it | 18 of 30 | 24 | aim 24, works |
| bursts on three or more | 95 of 445 | 96 of 1032 | aim none, **missed** |
| Spirit Burst deaths a pull | 7.3 | 7.7 | aim 3, **missed** |
| free tank dead in a wave; his tank in a covered Soul Reaper | 2 of 80; 1 of 9 | 11 of 126; 7 of 63 | under the back-outs |
| killed by a spirit there; Soul Shriek after the Quake | 29; 46 in 22 pulls | 45, 32 of them in three broken raids; 29 in 28 | aim 10; 10, **missed** |
| killed by a first swing | 10 | 17 of 180 | aim 5, **missed** |

25H: freed a wave 0.74 (0.64, aim 0.75), over the edge 15.7 (16.3, aim 15), just missed.

**Root causes:**

- *Lost Harvests.* 27 of 44 with 18 or more alive are lost, 12 in the drain and 15 of 32 inside. Harvested Soul then triples his
  swings for 15 s (a median 27k to 77k before mitigation): 15.8 deaths a minute, 2.0 otherwise. A tank dies within 20 s in 21 of
  the 27; with 15 or more alive 67 tank deaths followed 34 lost ones within 16 s, 32 of them with no save running.
- *Inside.* Soul Rip deals 180k to Terenas unless stopped. A damage dealer that stopped it came back in 11 of 13, else in 8 of 21.
  Arms warriors arrived in Battle Stance, where Pummel fails; nobody used a stun; a bot in the middle of a cast doesn't run its own
  tick, so it stopped late or never. All five healers that got in died: they healed Terenas to 80% and stood idle, so his damage
  stayed low and the warden outlived the 60 s.
- *The drain.* Six ticks of 11.6k on 27k health, and no code knew the victim. Survivors got 51k from four healers, the dead 13k
  from two.
- *Second winter.* 222 and 224 turned to 270° after the first pick, as the ways were measured from him, not the raid, and the pick
  was made anew each tick for a second: 32 dead in one puddle.

**Built:**

1. *Inside the sword* (`LichKingFrostmourne.cpp`, `lk.harvest`). Berserker Stance on arrival, for a warrior with Pummel. No kick
   ready: a stun, or Bash through bear form. The raid outside breaks the cast of a bot inside that has a stop as the Rip
   starts. Healers dispel first (shaman: Wind Shear, druid: Bash), heal themselves under 50%, bring Terenas to 98%, then hit the
   warden until he is under 80%. Reason to walk: a druid healer goes once to melee range of the warden, about 15 yd, for Bash.
2. *The drain* (`lk.drainheal`, `lk.drainsave`). Priests shield non-tanks 8 s ahead on normal too, by its 75 s timer. Two raid
   healers (one at 10) heal the victim alone, even at full health; a priest among them casts none of a Vile Spirits wave's shields
   meanwhile, as the second Harvest starts 9 s into one and priests cast 4.6 shields a drain there. Hand of Sacrifice, else Pain
   Suppression, on it when two or more outside cooldowns are ready.
3. *His tank after a lost one, and with Soul Reaper's haste* (pick 9; `lk.defensive` `strong N`). While he strikes harder his
   tank presses its strongest cut at once, and one outside cooldown follows when no cut of its own runs or is ready.
4. *Second winter's side.* Ways and bearing are measured from the raid's middle, and the first pick is left only for one with
   fewer fouls.

Heroic: only 3 and 4 act; it has no warden and singles nobody out. 10 normal is the same as 25.

**Reader.** His outro is a kill now (`pull_outcome`), and its deaths don't count: 233 reached 10% at 14:30 with 13 alive and was booked
as a wipe. Val'kyr drops: the window report's 32 falls were right, 23 of them in A; the reader missed passengers of a
Val'kyr killed past the edge. It counts drops now, 33 with one that lived, so older "over the edge" figures don't compare.
The plan's healers, 0 of 8 back, are 0 of 5: three priests died in the drain and entered as a Spirit of Redemption.
`--frostmourne` and `--aims` tell each Harvest, `--aims` the second winter's first 12 s.

**Next pulls must show** (30 at 25N, `--window`):

| Change | Before | Aim | Out |
|---|---|---|---|
| 1 back of those who entered, 18 or more alive | 17 of 32 | 3 in 4 | half or less over 20 |
| 2 dead in the drain, 18 or more alive | 12 of 44 | under 1 in 10 | 1 in 4 |
| 3 a tank dead within 20 s of a lost one | 21 of 27 | under half | 3 in 4 |
| 2, 3 his tank dead in a covered Soul Reaper (`--vile`) | 7 of 63 | - | over 1 in 5 |
| 4 dead in the second winter's first 12 s | 36 in 29 | under 5 | five by one puddle on the way |
| pulls at 10% | 1 of 30 | 3 to 8 (a guess) | |

**If it fails:** healers still at the 60 s limit: read `lk.harvest` `nuke` against `heal`; no source gives a healer's damage inside.
Demonology warlocks have no known stop. No save left for a Soul Reaper: the drain's cooldown goes first.

**Places:** none new. The druid's is beside the warden, map 631, z 1049.95.

**Questions:**

1. May the test harness wait during his outro? It calls a wipe once all are dead for 15 s
   (`mod-dungeon-clear/src/TestRun/DcTestRunVerdict.h:61`), his script raises them after about 2:40. Recommended: yes. Until then
   the reader calls the kill.
2. A video of a healer inside the sword on normal would settle the healers' damage there.

**For `raid-positions`:** standing looser under the Vile Spirits (the plan's 5): a burst hits up to 13 on the 4 yd stack, but
today's 6 yd layout reaches the soaker's place.

**Shared code:** none for the bots; `tools/raidtest/pulls.py` leaves out a death the boss reader names None.
