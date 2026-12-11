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

**Fight model** (builds `71cd04ca2` to `f1cd37a61`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at about 0:16, then every
  60.4-61.1 s, a median 20.1 yd from AT (160°, 24) since r10 (22.9 from the
  old (90°, 22)). Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank. A ghoul wave emerges about
  5 s before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. At 25h
  the raid never leaves phase one (wipes 1:55-3:43 on `f1cd37a61`); a median
  4 of 12 ghouls die by the wipe, ghouls being held out of area damage.
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre;
  a victim change mid-cast turns the cone. On `f1cd37a61` at 25h 137 of the
  138 members it hit past its victim died. A stun cancels its 1 s Enrage
  cast.
- Misdirection and Tricks of the Trade go only onto the holder while the
  caster's pick is him (r8).
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, at 25h
  for 14.0k a member, half a non-tank's 26-34k, its ticks then kill cloth in
  about 5 s. r9's shields and the guide round's raid cooldowns cut its deaths
  from 354 to 144 at 25h and 134 to 95 at 25n.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank (r6); a killed one lives a median 36-40 s, so the
  third and often the second outlive the winter. Soul Shriek turns on the raid
  wherever a spirit tank walks through its spirit.
- The second winter: the ring is down until its cast, so the winter stands
  hold at 42 yd, inside Remorseless Winter's 45 yd; 108 of its deaths at 25n
  on `f1cd37a61`, mostly there. Nitro Boosts can't fix it.
- Nitro Boosts (5 s, +150%, 3 min): before r10 a median 26 a pull at 25n,
  mostly winter stands; first-winter users took 0.05 ticks, walkers 2.54
  (18.4k), deaths alike (3 against 1).
- Phase two at 25n before r10: him a median 19.5 yd from the nearest
  Val'kyr, 5.5 yd from C at 40% (2.8-9.8), members a median 1.9 yd from their
  nearest at a Defile landing.

**Compositions on `f1cd37a61`** (10 pulls each, all wipes, 0 clean):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, 40% 4, three 2 | phase one only |
| B | phase two 10, 40% 4, three 3 | phase one only |
| C | phase two 10, 40% 6, three 3 | phase one only |

25n deaths: Raging Spirit melee 259, Soul Shriek 203, his melee 146,
Remorseless Winter 108, Infest 95, Pain and Suffering 42, Ice Burst 28,
Defile 19 (median 31.5 a pull). 25h: his melee 256, Shambling melee 206,
ghoul melee 182, Shockwave 161, Infest 144.

**Open failures**, ranked by deaths over the 60 pulls on `f1cd37a61`:

1. His melee: 256 at 25h, 146 at 25n.
2. Raging Spirit melee 259 and Soul Shriek 203 at 25n.
3. The adds at 25h: Shambling melee 206, ghoul melee 182, Shockwave 161
   (r10's ghouls and add tank target the last two).
4. Infest: 144 at 25h, 95 at 25n.
5. The second winter at 25n: Remorseless Winter 108.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
  Verdict: works in all six comps.
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s,
  and spares ghouls its taunt 55.5-63 s after the last Shambling appeared.
  Verdict: works at 25n and for 25h's first Shambling.
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling threat
  brake; every non-holder off him at 72% while a Shambling lives. Verdict:
  works at 25n; at 25h kills stay rare.
- r4: a Shambling is killable only once held at its tank; melee step out of
  its 2 yd boundary. Verdict: works.
- r5: winter healers first in the tank cluster; DPS brake on held Raging
  Spirits. Verdict: works in A and C, partial in B.
- r6: DPS take a Raging Spirit only once settled at a tank for 3 s.
  Verdict: works in all three.
- r7 (decision 33): phase two's leftover spirit held 16 yd north of the free
  tank's spot; melee behind their spirit. Verdict: works in A and C, partial
  in B.
- r8: Misdirection and Tricks only on the holder. Verdict: works.
- r9 (decision 47): phase one Power Word: Shield blanket before each Infest.
  Verdict on `f1cd37a61`: works (Infest deaths above).
- guide (decision 62): Enrage stuns and Tranquilize, reaper swap and
  external, a raid cooldown per Infest, a non-paladin holder, the Val'kyr
  split and 41% push, phase three 32 yd out, lust again in phase three.
  Verdict on `f1cd37a61` (A/B/C): enrage 25n 10/10, 10/10, 8/10, 25h 5/10,
  5/10, 2/10; reaper swap 5/5, 3/5, 8/8; reaper cover 4/5, 4/5, 7/8; infest
  cover 29/30 and 30/30; lust 25n 8/10, 7/10, 8/10 (misses in phase three),
  25h 30/30; tanks 60/60; valkyr split 6/10, 7/9, 4/10; valkyr drops 8/10,
  8/10, 9/10; push 3/4, 1/4, 5/6; side 1/2, 0/3, 0/3. Works for Infest,
  tanks and the reaper; partial for the Enrage at 25h, the split, the push
  and the side.
- r10 (decisions 86, 87, 88, 91, 92, 95, 96, 97, 114, 123): see Round 10.
  Verdict: pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the lattice's 30 yd reach.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), druids Innervate healers (8), DPS kill each Shambling once
the add tank holds it, him above 70% while one lives (11), phase two's
leftover spirits held 12+ yd north of the spare tank's spot (33), Infest
shields in phase one (47), five healers at 25 (61), the video guides folded
in (62), every difficulty and size unless heroic only (30); r10's set: 86,
87, 88, 91, 92, 95, 96, 97, 114, 123; kept as they are: 90 (no Anesthetic
Poison), 93 (no Infernal), 94 (Vile Spirits extras wait), 119 (loose centre
stack, 13 spots 6 yd apart).

**Open questions** (recommendation after each):

1. Take the second winter (108 Remorseless Winter deaths at 25n) as the next
   failure once r10's window is read? Recommended: yes, tracing when the ring
   turns standable against the winter's landing, since bots hold at 42 yd
   until then.

**Watch next** (the window after r10), `--guide` per pull:

- `healer split` 50% each (new probe `lk.healer`; tank first deaths at 25h
  below 15 of 30); `soulstones` none off the tanks and healers.
- `ghouls` half gone (25h was a median 4 of 12); `add tank` 0 deaths past
  the victim (25h was 137 of 138); `--stands` `addtank face` on each held
  Shambling.
- `valkyr drag` 10 yd or less (was 19.5); `edge casters` every wave (was 0);
  `edge walk` 25 yd or more (was 5.5); `defile spread` 5 yd or more (was
  1.9); `sacrifice` one or more once phase three comes; `nitro` other 0 (25n
  18, 25h 17 before) and fewer uses a pull than 26 at 25n.
- Cost: his melee and spirit deaths in phase two while the set drags (the
  free tank and leftover spirits move with it); Defile deaths with the stack
  spread; the guide lines that passed must not drop.

## Round 10 (build `f1cd37a61`)

**Read:** `w144-the-lich-king-25n-job17.md` and
`w144-the-lich-king-25h-job18.md` (head `f1cd37a61`, 30 pulls each), `--guide` on all 60 traces, the new
guide lines (below) run back over them, and scratch reads of the traces:
Nitro Boosts by walk and phase, Remorseless Winter ticks per walker, the
Shambling spawn spots against candidate add tank spots, and his walk at 70%.

**Deaths by mechanic:** 25n Raging Spirit melee 259, Soul Shriek 203, his
melee 146, Remorseless Winter 108, Infest 95; 25h his melee 256, Shambling
melee 206, ghoul melee 182, Shockwave 161, Infest 144.

**Failure:** the user fixed the change set to the guide decisions above, so
no failure was picked from the ranking. Evidence per decision:

- 91 ghouls: ghoul melee killed 182 at 25h, in all 30 pulls; the splash hold
  kept area damage off them (a median 4 of 12 dead by the wipe).
- 92 add tank: Shockwave killed 161 at 25h, 137 of 138 members hit past the
  victim; AT at (90°, 22) sat a median 22.9 yd (90th percentile 37.1) from
  the spawns, its cone pointing across the floor.
- 96 healers: a tank was the first death in 15 of 30 25h pulls; healing had
  no split.
- 114 Nitro: a median 26 boosts a pull at 25n, mostly winter stands where
  they changed nothing (deaths 3 among users, 1 among walkers); 18 uses at
  25n and 17 at 25h fit no hazard at all.
- 86, 87, 88, 123 phase two: members stood a median 1.9 yd apart at Defile
  landings, him 19.5 yd from the nearest Val'kyr, 5.5 yd from C at 40%; no
  Circle or Disengage ever cast.
- 95, 97: no Divine Sacrifice on Vile Spirits (phase three reached in 8
  pulls), stones only from the default warlock strategies.

**Fix** (every difficulty and size; the heroic siphon untouched):

- 91: splash holds only Shamblings not yet at their tank or ones the bot is
  braked on; ghouls are cleaved (`Jobs/LichKingPlague.cpp`).
- 92: AT moved to (160°, 24); a free tank holding a Shambling within 8 yd of
  it stands 2.5 yd past it from C (`addtank face`), so the cone points out.
  The old pile point stays as the lattice's cut, keeping 13 nodes
  (`Jobs/LichKingStands.cpp`, `LichKingCommon.h`).
- 96: `lk.healer` assigns two tank healers (paladin, discipline priest,
  druid, shaman, holy priest first), one free from five, the rest raid; a
  split heal node at ACTION_RAID + 1.5 heals the lowest tank under the
  almost-full threshold or the lowest other member under medium
  (`Jobs/LichKingHealers.cpp`).
- 97: warlocks by guid stone the main tank and the first two healers, from
  30 yd, between pulls too; their own `soulstone` held on the Frozen Throne.
- 95: one paladin bot a wave with Divine Sacrifice ready and 50% health,
  Divine Guardian first, casts it once a woken Vile Spirit is within 12 yd of
  the stack (`Jobs/LichKingVile.cpp`, `lk.vile` `sacrifice`).
- 86: at each Defile cast the other bots, not tanks, edge casters, chasers,
  soaker or trapper, walk to their node offset × 4 from the stack centre, 14
  yd off the landing (`Jobs/LichKingDefile.cpp`, `spread`).
- 87: while a Val'kyr carries, the phase two set turns to the first carrier
  and drags him up to 32 yd toward it (`p2 drag`); the leftover spirit spot
  turns 90° either way when fouled (`Jobs/LichKingStack.cpp`).
- 88: warlock and hunter DPS on a carrier stand 36 yd out on its bearing
  (`edge`); a warlock lays Demonic Circle: Summon at its node; within 3 s of
  the wave's end one 12 yd off Teleports, a hunter Disengages
  (`Jobs/LichKingValkyrs.cpp`, edge cast node).
- 123: from 43% to 40% with no carrier he goes 34 yd north (`p2 edge`); DPS in
  reach hit him on both walks back to C (`walkback`,
  `Jobs/LichKingTargets.cpp`). The 70% check in the core
  (`boss_the_lich_king.cpp:774-791`: passive, MovePoint to C, attackable, 2.5
  s cast on arrival, he runs at about 12 yd/s): dragging him from (179°,
  19.5) to the intro stop at 38.6 yd adds about 1.6 s of walk but costs about
  2.6 s of melee chase and leaves the lattice's reach, so no 70% drag.
- 114: Nitro only on a walk past 8 yd that is late without it: plague under
  its time left plus 0.5 s, Quake over its cast's time left, Defile over its
  2 s cast, winter stands where the time outside 45 yd after the landing
  costs 75% of health (`Jobs/LichKingWalks.cpp`, `Classes/LichKingActions.cpp`).
- Reader: ten `--guide` lines with tests (`healer split`, `soulstones`,
  `ghouls`, `add tank`, `valkyr drag`, `edge casters`, `edge walk`, `defile
  spread`, `sacrifice`, `nitro`); `edge` joins the Val'kyr bucket rules.
- Review: the edge walk waited only for no carrier, so it began in a new
  wave's 2.5 s before its grab and beside heroic siphoners; it now starts
  once no Val'kyr lives and holds until one carries. The Vile Spirits
  sacrifice drops Divine Sacrifice once Divine Guardian is up, as every
  other cover does.

**Skipped by composition:** no warlock, no stones or Circle; no hunter, no
Disengage; no paladin with Divine Sacrifice ready, no Vile sacrifice; under
four healers one tank healer, under five no free one.

**New coordinates** (z 840.857, gameobject floor, navprobe can't read it):
AT (481.08, -2116.45), the free tank, with the Shamblings it holds about 2.5
yd inward near (483.43, -2117.31); edge anchor (537.63, -2124.66), him, with
the holder at r 37 and the stack at r 29 on that bearing; the drag anchor up to 32 yd from C
on the first carrier's bearing; edge casters 36 yd from C on their carrier's
bearing; Defile spread spots up to 16 yd from the stack centre.

Shared code: none.

**Verdict on the previous fix:** see the guide row in Fixes in place.

**Next window should show:** see Watch next.
