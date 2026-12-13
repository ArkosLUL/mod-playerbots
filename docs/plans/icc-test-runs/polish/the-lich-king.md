# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`; `--guide` judges the video guide's tactics), tests in
`tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `852104884`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (160°, 24)
  8.4 yd from him. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then
  every 30 s; Shamblings spawn in front of him (median 1.2° off his facing,
  90th percentile 41°), 1-30 yd out (median 15.6), at about 0:16, then every
  60.4-61.1 s: up to about 34 yd from AT at 25n, 44-57 yd at 25h once traps
  move him. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank. A ghoul wave emerges about 5 s
  before each Shambling. The fourth spawns at 3:16-3:21.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. At 25h
  the raid never leaves phase one (median wipe 2:44, him at 84-91%); the first
  Shambling often still lives at the second spawn, and the raid falls apart
  from about 1:20 (second Shambling, the 1:15 and 1:38 Infests, tank deaths).
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre;
  a victim change mid-cast turns the cone. A stun cancels its 1 s Enrage
  cast; a completed cast first shows gone in the snapshots at 1,014 ms or
  later, and one stunned in its last 300 ms can too. Holy Wrath travels 20
  yd/s. At AT a Shambling stands within reach of the holder's Thunder Clap,
  Swipe and Shockwave and of a Challenging Shout aimed at it, which also takes
  him; r11 holds both. The free tank's death turns its Shambling onto the
  holder within 0.1 s.
- Shadow Traps (25h) land within 2-6 yd of AT or the free tank's reach spot
  in about one pull in four. Anyone within 10.5 yd dodges, forced and
  interrupting; on `852104884` walks kept only 3.5 yd off, so stands and
  set-behind led bots back in: 5,647 fresh dodges in 30 pulls (r15).
- Misdirection and Tricks of the Trade go only onto the holder while the
  caster's pick is him (r8).
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, at 25h
  for 14.0k a member, half a non-tank's 26-34k, its ticks then kill cloth in
  about 5 s. Group heals clear it: with four healers alive 1.3% of members
  hit died per phase two Infest at 25n on `f1cd37a61`, 25.5% once r10's split
  heals replaced them.
- `lk.line` leaks: pets, Death and Decay, Starfall and procs took him up to 2%
  while it held on `f094c7a60`; about 0.035% a second over long holds on
  `f12edcb70`, 0.15-0.2% while pushed.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank (r6); a killed one lives a median 36-40 s. Soul
  Shriek turns on the raid wherever a spirit tank walks through its spirit.
  After a phase two role flip the new holder's spirits leave it after a median
  1.7 s, 90th percentile 17.1 s (25n, `852104884`).
- Defile: 38 s after each Quake, then every 32.5 s; a Val'kyr wave (20 s
  after the first Quake, then every 45 s) within 5 s of it moves one of them
  5 s past the other. The first Defile lands while the first wave still
  carries. Heroic Harvest Souls cancels it; the return recasts it at once.
- Externals: before the first Soul Reaper (about 100 s after the first
  winter starts) healers spent Guardian Spirit 15 times in phase one, 15 in
  the first winter, 8 in phase two, Pain Suppression 4, 5 and 8 (25n,
  `852104884`); both have 3 min cooldowns.
- The second winter: the ring is down until its cast, so the winter stands
  hold at 42 yd, inside Remorseless Winter's 45 yd (108 deaths at 25n on
  `f1cd37a61`). Nitro Boosts can't fix it.
- Tank forms: his hits on a warrior holder without Defensive Stance run
  53-72k against 58.7k health, 41-45k with it.

**Compositions on `852104884`** (10 pulls each, all wipes, 0 clean; best and
median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 42%, median 68% | phase one only, 84%, 89% |
| B | phase two 10, best 65%, median 68% | phase one only, 87%, 89% |
| C | phase two 10, best 46%, median 67% | phase one only, 89%, 91% |

25n deaths: Infest 251, his melee 250, Soul Shriek 173, Raging Spirit melee
167, Shockwave 24, Shambling melee 21, Soul Reaper 19, Ice Burst 15; median
wipe 5:53. 25h: Shambling melee 255, his melee 212, Shockwave 196, Infest
177, ghoul melee 126; median 2:44.

**Open failures**, ranked by pulls missed on `852104884` (r15 targets 1, 2,
5, 6 and 7):

1. `add tank` 28 of 30 at 25h (the trap dodge loop, r15), 4 at 25n.
2. `ghouls` 18 of 30 at 25h, DPS lost to the same loop.
3. `enrage` 15 at 25h, 1 at 25n: mostly both hunters dead (r14's read).
4. `valkyr drag` 15 of 30, `valkyr split` 13 of 28, `valkyr drops` 9; not
   root-caused.
5. `defile spread` 12 of 24: shared and moving spread spots, chasers and edge
   casters skipped or clumped (r15).
6. `healer split` 7 at 25h (heal stands into traps, r15), 2 at 25n.
7. `reaper cover` 2 of 16 (r15, decision 174); `reaper swap` 2 of 15.
8. `holder adds` 4 and 3; `winter adds` 4 of 30; `edge casters` 1 of 12.
9. No guide line: 25n Infest 251, his melee 250, Soul Shriek 173 (r15,
   decision 159, for role flips), Raging Spirit melee 167.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
  Works.
- r2: the free tank's emerge taunt in the last 1.5 s; ghouls spared its taunt
  55.5-63 s after the last Shambling. Works at 25n and for 25h's first.
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling brake; every
  non-holder off him at 72% while one lives. Works at 25n.
- r4: a Shambling killable once held; melee out of its 2 yd boundary. Works.
- r5: winter healers first in the tank cluster; DPS brake on held spirits.
- r6: DPS take a spirit only once settled 3 s. Works.
- r7 (decision 33): phase two's leftover spirit 16 yd north of the free
  tank's spot; melee behind their spirit. Works in A and C, partial in B.
- r8: Misdirection and Tricks only on the holder. Works.
- r9 (decision 47): phase one shields before each Infest. Works.
- guide (decision 62): Enrage stuns and Tranquilize, reaper swap and
  external, a raid cooldown per Infest, a non-paladin holder, the Val'kyr
  split and 41% push, phase three 32 yd out, lust again in phase three. On
  `852104884`: infest cover, tanks and lust everywhere, reaper swap 13/15,
  reaper cover 14/16, valkyr split 15/28, valkyr drops 21/30.
- r10 (decisions 86-97, 114, 123): soulstones, nitro and valkyr drag
  (`f094c7a60`) work; edge casters 11/12.
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked pets moved off; raid healers yield to group
  heals. Holder adds and 25n add tank work.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage cast.
- r13: the free tank's reach, tank forms from the intro, the line wait. Works
  at 25n (add tank 26/30 on `852104884`).
- r14: a trap-fouled free tank stand re-latches within 27 yd of its reach
  Shambling; reader `enrage` and `holder adds` rules. Verdict on `852104884`
  (A/B/C; before, `5d8570dba`): partial. 25h first Shambling victims the free
  tank 53 of 75 (44 of 71), but add tank 0/10, 2/10, 0/10 (2/30; 3/30): the
  dodge loop (r15) keeps the free tank shuttling, e.g. icch27 1:16.8-1:20.
  Reader rules in effect.
- r15 (decisions 159, 173, 174): walks stay out of a trap's 10.5 yd and
  set-behind waits within 20 yd of one; Defile spread spots one each, dealt
  once per spread, chasers in reach spread too; edge casters 10° apart; Pain
  Suppression and Guardian Spirit held for Soul Reaper from phase two; a
  holder with a spirit on it waits at the leftover spot. See Round 15.
  Verdict pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the lattice's 30 yd reach.
- Holding `lk.line` before every due Shambling (r11, reasoned): it would stop
  the pushes that took him through 70% before the fourth one; r13 holds only
  a push its measured rate can't finish.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), druids Innervate healers (8), DPS kill each Shambling once
the add tank holds it, him above 70% while one lives (11), phase two's
leftover spirits held 12+ yd north of the spare tank's spot (33), Infest
shields in phase one (47), five healers at 25 (61), the video guides folded
in (62), every difficulty and size unless heroic only (30); r10's set: 86,
87, 88, 91, 92, 95, 96, 97, 114, 123; the Defile pre-spread (146); the new
holder's spirits at the leftover spot (159); chasers in reach prespread
(173); Pain Suppression and Guardian Spirit held for Soul Reaper from phase
two (174); kept as they are: 90 (no Anesthetic Poison), 93 (no Infernal), 94
(Vile Spirits extras wait), 119 (loose centre stack, 13 spots 6 yd apart).
Every mechanic is polished until bots do it in every pull, not some.

**Open questions** (recommendation after each):

1. The second winter (108 Remorseless Winter deaths at 25n on
   `f1cd37a61`): reached in no pull on `852104884`. Recommended: defer until
   phase two holds again.
2. Externals spent in the first winter: decision 174 holds them from phase
   two, but 15 Guardian Spirits and 5 Pain Suppressions went out in the first
   winter, and on a 3 min cooldown none is back for the first Soul Reaper
   about 100 s later. Recommended: hold both from the first winter too, phase
   one left free. Answered: plan decision 190, to build.

**Watch next** (the window after r15), per pull:

- 25h `--traps` fresh dodges: the stand (1,890) and set-behind (1,781) walks
  before them near 0, the total under 5,647; `healer split` up from 23/30,
  `add tank` from 2/30, `ghouls` from 12/30; `--plague` still delivers; median
  wipe 2:44 no shorter.
- 25n `defile spread` up from 12/24; `--defile` under 5 yd: spread 260 of
  516, valkyr 106 of 133, prespread 22 of 52 all down; Defile hits no higher.
- 25n `reaper cover` at least 14/16, Soul Reaper deaths (19) no higher.
- 25n `--tanks` flips: `p2 holder leftover` spans end when the spirits leave;
  `--shriek` phase two hits past the victim and Soul Shriek deaths (173) down.

## Round 15 (build `852104884`)

**Read:** `w150-the-lich-king-25n-job5.md` and `w150-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces, `--tanks`, `--traps`,
`--defile`, `--spirits`, and scratch reads (now reader lines where reusable):
first Shambling victims; the walk before each fresh trap dodge; members within
5 yd at each Defile landing by duty and spread targets over time; external
casts before the first Soul Reaper; spirits on a new phase two holder.

**Deaths by mechanic:** see State.

**Failures and causes:**

- Trap dodge loop (25h, under `add tank`, `ghouls`, `healer split`):
  `SegmentClearOfTraps` (`Jobs/LichKingTraps.cpp`) kept stand, sweep, plague
  and boundary walks only `TRAP_SEGMENT` 3.5 yd off a trap, while anyone within
  `TRAP_TRIGGER` 10.5 yd dodges, forced and interrupting, and the generic
  set-behind step has no trap check. Of 5,647 fresh dodges (`--traps`), the
  walk in the 1.5 s before was a stand 1,890, set behind 1,781, reach melee
  201, plague walk 62, none 1,713; by mover melee set behind 1,781, ranged
  stand 784, heal stand 594, free tank stand 272, holder stand 155. icch17's
  Ichran shuttles set behind and dodge 1:19-1:26; bots there dodged up to 51
  times, healers up to 33 in a pull.
- `add tank` 25h: see r14's verdict; the first victims not the free tank came
  at the 1:21 second Shambling (icch27, 12, 6, 4 a healer; icch5 ranged) with
  the free tank on `addtank reach` or `face`, icch27's shuttling stand and
  dodge 1:16.8-1:20.
- `defile spread` 25n 12 of 24 (landings failing: first 15 of 24, second 9 of
  11, later 20 of 32). Spread spots were `stackCentre + 4 × (node -
  stackCentre)` with `node = rank % nodes.size()` (`UpdateStack`,
  `Jobs/LichKingStack.cpp`): 23 bots on 19 nodes shared spots. Of 646 arrived
  spread walkers 345 still had a neighbour under 5 yd: 73 on the same spot,
  about 150 on spots 1-4 yd apart, 51 beside a bot with no walk. Spots came
  off the live stack frame each pass, so 446 of 1,180 targets jumped past 8
  yd when the drag frame turned (iccn22 Icnwad 6:55.4: (484.4, -2091.7) to
  (504.5, -2122.5)). Under 5 yd at landings: edge casters 58 of 72 (one shared
  spot, `EdgeDuty`), bucket DPS 47 of 60, tanks 71 of 100.
- `reaper cover` and decision 174: see the State's externals line.
- Decision 159's taunt lag (25n): 75 phase two flips, 0 spirits on the new
  holder in 51, 1 in 18, 2 in 6; off after a median 1.7 s, 90th percentile
  17.1 s, max 39.2 s, 3 never; in the long cases the holder walked 14-44 yd
  meanwhile (iccn17 4:27.8, 33.8 s).
- `valkyr drag`, `split`, `drops`, 25h `enrage`, 25n `add tank`, `holder
  adds`, `winter adds`: not re-read this round.

**Fix** (every difficulty and size; traps heroic only):

- Trap walks (`Jobs/LichKingTraps.cpp`, `LichKingDefinition.cpp`): a walk
  starting 10.5 yd or more from a trap keeps out of its 10.5 yd (3.5 yd
  from closer), for stands, sweeps, plague and boundary walks; block `icc lich
  king trap guard` drops set-behind and rear-flank steps in phase one within
  20 yd of a trap (`IsLkTrapNear`).
- Defile spread (`Jobs/LichKingDefile.cpp`, `State/LichKingTick.cpp`,
  `State/LichKingState.h`): `UpdateSpread` deals spots once per spread
  window (prespread or cast) off a 37-spot 8 yd lattice within 24 yd of the
  stack centre, 5 yd off the holder and free tank spots, melee nearest him
  then the rest by guid, one each. Decision 173: `Spreads` lets a chaser
  spread while its carrier is in reach, and a bucketed bot's spot is pulled
  into its carrier's reach (ranged 27 yd, melee its reach less 1) each pass.
- Edge casters (`Jobs/LichKingValkyrs.cpp`): bucket mates 10° apart.
- Decision 174 (`LichKingDefinition.cpp`, `Jobs/LichKingTanks.cpp`): block
  `icc lich king external hold` on `pain suppression`, `pain suppression on
  party` and `guardian spirit on party` from phase two; the `lk.external`
  duty casts by spell id.
- Decision 159 (`Jobs/LichKingStack.cpp`): in phase two a holder with a living
  spirit on it takes the leftover spot while another tank, bot or player, can
  act (`p2 holder leftover`), then (0, 3).
- Reader: `--traps` the walk before each fresh dodge, `--defile` crowds by
  duty, `--tanks` spirits on a new phase two holder; tests.

Shared code: none.

**Verdict on the previous fix:** r14 in Fixes in place.

**Next window should show:** see Watch next.
