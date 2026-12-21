# Polish log: Professor Putricide (25N, 25H)

Trace slug `professor-putricide`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-putricide`: the lower spire, Festergut and Rotface set done,
Festergut and Rotface despawned (a pull of theirs sends him to watch), his state
set back to not started so he resets attackable; dropped in his lab at (4356.6,
3185, 389.4); DC engages him on the main tank once he is attackable; the ICC
zone buff is off, at 30% on 25H from `72e8bfe59` (decision 205). Comps: 25 2
tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/professor_putricide.py` (sections in its docstring,
`--wear` and `--bursts` are the `--summary`), tests in
`tools/botobs/tests/test_professor_putricide.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/professor-putricide.md`. Older rounds:
`history/professor-putricide.md`.

## State

### Fight model

- P1 (100-80%): an Unstable Experiment every 35-40 s, a Volatile Ooze and a
  Gas Cloud in turn; a puddle pair every 35 s from 10 s; the off-tank drives
  the abomination. P2 (80-35%) adds goo and gas bombs. The normal transition
  stuns raid and adds with Tear Gas; on heroic he walks to his table, stands
  passive while both oozes pick any player, and resumes 40-51 s after 80%,
  turning aggressive 0.5-6 s before his first swing as he walks back; a
  swing the tank avoids writes no `dmg` row.
  His `DamageTaken` reads his health before each hit, so he turns passive
  one hit after crossing 80% or 35%. P3: Mutated Plague every 10 s on his
  victim, tanks swapped by taunt (30 yd); no abomination; live adds stay.
  Berserk at 10 min.
- Pull: DC drops the raid 77 yd from his table and engages him on the main
  tank; pets attack at the engage (an Imp's Firebolt 63 ms in), so on
  `0da797d16` a warlock's Felguard was his first target in 50 of 60 pulls.
  His aggro range is 23 yd.
- Ooze: 9 yd/s, spawning at the east stalker (4388, 3213), a median 40 yd
  from him; erupts within 5 yd of its rooted victim a median 2.0 s after the
  adhesive lands, then channels the next adhesive 3 s. The eruption (25N
  165.75k, 25H 243.75k) is split over every unit within 10 yd of the ooze,
  pets included; it knocks them back. Blink and Demonic Circle move a
  rooted victim. Divine Sacrifice (2 min) covers one eruption a paladin.
- Bombs and goo: a Choking Gas Bomb lands within 6 yd of him, its gas 3 yd,
  one blast at about 10 s (armed from 8 s in the code) 10 yd round, 25N
  ~20k; Malleable Goo 5 yd at 6 yd/s, 25N ~19.5k, two in 25-man. Dodges
  skip ooze stackers: the stack point keeps them out of both (318).
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd between
  centres (its combat reach 6.6); unslowed catches come in 5-10 s whatever
  the route. Nitro Boosts or Regurgitated Ooze (20 s, -50%) save a chase.
  Caught at s stacks, Expunged Gas hits the raid for the per-stack amount
  (25N 1.5k) times s(s+1)/2. A cloud re-picks 1 s after a catch, a bloat
  run out or a kiter's death.
- 25H transition cloud (a1): wherever the raid waited (by his table 3 Gas
  Variable bots in 30 yd, on the disc 9) it kept 67-73% as he resumed; the
  80% transition's first 50 s killed 259 on `0da797d16` (273, 132 by his
  table).
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks); P3's reach 28 yd. Slime Puddle (25N: Mutated Slime) 5.4-7.2k a
  second. A puddle fouls spot 34 6-61 s after his first P3 swing.
- Eat budget: a pair eaten as it lands takes 6-8 of a 35 s cycle's 14 eats;
  energy leaves only by a 45 spit; over 96 the driver eats only the newest
  pair (320). Revitalize, a Rejuvenation proc, gives it 8 (48540).
- Gate (37%, heroic 84%): an add lives a median 24-28 s, dying 7-16 s
  before the next experiment; a hold leaks 1-2.4%. Both leads now read his
  own loss over the last 20 s the raid was on him (341, 360).
- Movement on `0da797d16`, P1-P2: casters and healers moved 30% (25N) and
  38% (25H) of their time, 135 and 172 yd a minute, mostly to slots of a
  spot moving about 4 times a minute; ranged off a stack stood past 30 yd
  of every live ooze in 43% and 38% of snapshots, hitting him then.
- Add health: ours 1.14-1.34x the videos', him 1.24-1.30x (boss doc).
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); an eat gives 4 energy for about 4.85k (25N) or 6.2k
  (25H) of Slime Puddle; a new one starts at 0 energy.
- Tanks: a player can't dodge, parry or block a swing from behind; P3 swings
  land 25-28k. The P3 holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana, moving about half the time under 80% raid
  health. Mutated Plague: 180 s, removal heals him per stack.

### Status on the newest build (`0da797d16`, round 35's code)

Clean kills of 10, closest wipe; `6bfeb8f2b` in brackets.

| Design | 25N | 25H |
|---|---|---|
| A | 7/10, 2.1% (7) | 1/10 (icch13), 0.1% (0) |
| B | 4/10, 0.5% (5) | 1/10 (icch17), 30% (1) |
| C | 9/10, 6.4% (8) | 0/10, 3.1% (0) |

25N 22 kills, median 8:37 (7:58 kills), 5 wipes past 9:30 (4), 2 at 33%
to Expunged Gas. 25H median 4:56 (4:49), 18 wiping at 62-86% (17).

### Open failures, ranked

Pulls missed by `--guide` on `0da797d16` (25N, 25H); the 361, 362 and 364
lines, added in round 36, fail every pull there (their baselines in
Round 36).

1. **342 at the meal's edge** 60 (30, 30): him within 6 yd of its edge at
   5-37% of eats (0-13%); 236 by his table 15 (6, 9).
2. **Tank first at the pull** 51 (24, 27): pets take him first.
3. **344 Rejuvenation** 41 (21, 20): 32-84% of ridden snapshots (none).
4. **No add at a transition** 32 (13, 19; 9, 24), 341 22 (25H).
5. **Gas cloud kited** 22 (3, 19), kiters healed 16 (25H): a1.
6. 345 circle 14 (7, 7), plague holders healed 11, Blink 9 (1, 8),
   Divine Sacrifice 7; 239 by his table and stack out 5, 242 slash 4, 237
   kited through 4; five lines 2, seven 1; 252, table side, pets and plague
   to the ranged 0.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-28 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history) |
| 29-33 | 303, 306, 316, the ooze stack point clear of gas, blasts and goo; 317 (replaced by 331), 318, 320; the stack's step-out and walk-in | hold (history) |
| 34 | 325: one saved puddle from 84%; 330: the 80% pre-stack on the disc; 331: the gate from 37% | 325, 331 hold; 330 replaced by 365 (Round 36) |
| 35 | 341-345 | each moved its line, none passes yet (Round 36) |
| 36 | 360, 361, 362 (c), 364, 365; the pet hold (Round 36) | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter; rings at 12 and 22 yd;
  stacking during the adhesive's cast (no victim until it ends).
- A smarter kite leg against an unslowed cloud: caught as fast (rounds 4,
  13, 19); Nitro Boosts within 15 yd plus on stack walks (10): 85 of 199
  kiters found it on cooldown.
- Releasing a far staying healer (8); Fury warriors and ferals as sharers:
  no taunt. Dotting the green ooze before the Variables; spitting past 45
  yd (13); a healer on the abomination (181). The boss as a kite hazard
  (10): kiters turned into the cloud.
- Healing every bloated kiter first (16): an unslowed one only lives to
  the catch. Vanish, Divine Shield or Ice Block on the ooze, color-only
  picks, the sunder split (animated).
- Gas Variable bots in reach of the 25H transition cloud (22, and 330's
  disc): it still outlives its re-pick; 365 drops the 80% stack.
- No spit from 82% to save energy for the transition cloud (280): the P1
  cloud caught 41 of 67 chases from 82% to 80% (round 24).
- Wider P3 reach rings (24); a slowed kite ranking an onward slowed leg
  first (25-26); a new spot reading uneaten puddles 15 s on (28).
- Melee hitting a cloud only when near or slowed (363, the user's no).
- Him tanked by the green stalker (362 (a)) or on the disc (362 (b)).

### The user's answers in force

- ICC zone buff off (decision 1), 30% on 25H (205); 25n and 25h first,
  then the 10n and 10h checks; two tanks and five healers at 25, two and
  two at 10 (decisions 7, 61). The loop runs without asking (12).
- Stackers stay on the ooze's target until it dies (38), stepping to the
  nearest clear spot up to 30 yd off while an armed blast or landing goo
  covers every point within 4 yd of the victim (318); two healers stay
  off the stack, at every size (215, 241).
- The video guide's tactics (62): the abomination ridden all of P1-P2.
- Each puddle pair eaten whole as it lands (252); on heroic from 84% the
  second of each pair saved, trimmed once (lane may tune), eaten in the
  80% transition for its spits (325).
- The animated guide (236-242): P1-P2 on spot 22 (236, kept by 362 (c));
  the heroic 35% transition stacked by his table before the pick, the
  cloud kited through the stack, melee on a new cloud 1.5 s (237); at 80%
  no waiting spot, everyone on their places (365, replacing 330); Unbound
  Plague passed from the 8th second in P1-P2, bouncing in the P3 pack
  (238); P3 by his table with Pain Suppression on sharers (239, 294);
  Blink away from the ooze (240); slash while eating, no heroic ooze spit
  in the hold (242), in P1 (296) nor in the 80% transition until he
  resumes (303), normal lust after Tear Gas (242). Lanes may tune 199 and
  the pass second, 6-10 (243); the 1.5 s stays (282).
- Casters and healers keep a place while their target stays in reach
  (30 yd, hunters 35, healers heal reach) and it stays clear of puddles,
  bomb gas and landing goo, on heroic 4.5 yd apart; else the shortest walk
  to one that holds; ranged walk into reach of a live ooze (361, 362 (c)).
- Before the pull casters and healers on opening places 26+ yd from his
  table, the rest and melee just outside 26 yd nearest their place, as
  Festergut; navprobe before merge (364).
- P1-P2 with a driver: him tanked at the eaten puddle's edge, stepping
  back as it grows, melee on his far side clear of it (342).
- Once a puddle fouls 34, a fouled spot moves to the clear one nearest it,
  never back; the holder faces him while dragging him (306).
- Raid covers in Putricide's own code (74); soulstones behind a setting
  (75), off (132); Mutated Plague holders healed first (76); pets on the
  stack (110). Decision 107's skips stay.
- Kite boosts only with the cloud within about 8 yd, lane may tune (343);
  a resto druid's Rejuvenation on the ridden abomination under about 92
  energy, lane may tune (344); warlocks' Demonic Circle placed before the
  pull, again on expiry or at his table in P3 (345).
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131); the stuck rule waived for the kites (165). Melee keep
  chasing clouds (363).
- A healer bot in reach heals a slowed cloud's kiter first while fewer
  than 2 direct heals are on it, never more than half the other living
  healers (199). The driver stays out of slime puddles but its meal; from
  96 energy it still eats a new pair whole (181, 320).
- The hold before each transition: 84% on heroic only (316), 37% at every
  difficulty (331), adds holding it 45 s at most (182, 281); on heroic the
  84% hold waits for the driver's 90 energy within that cap (303); damage
  stays on him down to 83% while no add lives (341); both leads off his
  own loss (341, 360).
- A bot channelling Ritual of Souls stops when it enters combat (305).
- No done call.

### Open questions

1. **Places before the ooze stay?** After an eruption the stackers now
   keep a place seeded where they stand instead of `pp.stay`'s hold until
   the ooze dies: the same spot while it holds, but a ranged bot walks
   once its ooze leaves 30 yd. Recommended: keep (361, 362 (c)).
2. **Heroic P3 keeps the slot pack?** 361 says places; the pack is 238's
   bounce. Recommended: keep the pack, places everywhere else.

## Round 36 (build `0da797d16`, round 35's code; user-ordered)

**Read:** `w201-professor-putricide-25n-job3.md` and `-25h-job4.md`
(`0da797d16`, 30 + 30 pulls); `--guide` over every trace; decisions
360-365.

**Deaths:** 25N 22 kills, 20 clean; wipes iccn25 and iccn14 at 33%
(Expunged Gas chains at 7:09-7:12), 5 past 9:30 (his melee 91 in 9
pulls, Mutated Slime 59, Mutated Plague 31). 25H 2 kills (icch13 A, 3
deaths; icch17 B, 1); Expunged Gas 232 (375), Eruption 220 (125), his
melee 130, Transformation 111, Mutated Plague 57; 18 wipes at 62-86%.

**Verdict on round 35** (its first window; `6bfeb8f2b` in brackets):
- 341: 25H dealers on him 10-49% of the open span (0-2%), line 3 of 25
  passes; `no add at a transition` 19 (24). Moved, not done; the back-out
  (341 passing, no-add over 15) did not fire.
- 342: him 0-6 yd off the meal's edge at 5-37% of eats (0-13%), a median
  7.5-14 yd (13-20); fails 60. No back-out fired (Slime Puddle 30, 25N
  Mutated Slime 59).
- 343: 25H 26 pass, 1 fail, 25N 7 pass: holds; cloud kited 25H 19 (27).
- 344: Rejuvenation 32-84% of ridden snapshots (no cast); fails 41.
- 345: 2-3 of 3 warlocks with a circle (none); fails 14; Blink 9 (8).
- Composition: 25N A 7, B 4 (5), C 9 (8) clean; 25H A 1, B 1, C 0.

**Built:** the user's 360, 361, 362 (c), 364, 365; nothing else but the
pet hold, which 364 needs.

1. **360.** `PushLeadMs` (`PutricideTargets.cpp:91`) reads
   `BossLossPerMs` at both transitions; the add kill rate
   (`TrackAddKills`, `addKillPerMs`) is gone.
2. **361, 362 (c).** `PlaceStand` (`PutricideStands.cpp:647`) gives every
   caster and healer off other duties a place outside heroic P3
   (`Places`, :537), seeded where it stands. `PlaceBroken` (:573) checks
   room, reach of `AimOf`'s aim (:543: ranged a live ooze's kill pick, else
   him, 30/35 yd, the hunter floor; healers his victim, else the waiter,
   else him, 34.5), puddles with growth, gas, armed blasts, landing goo,
   and on heroic 4.5 yd off `UpdateSpacers`' still bots and places
   (`PutricideStands.cpp:958`). Broken: `PickPlace` (:617), rings 1.5 yd
   to 50 yd, 24 bearings, stricter margins, the nearest ring first.
   `UpdateStand` (:997) runs places before `pp.stay`; the slot group runs
   only in heroic P3 (`AssignSlots` behind `PlagueBounces`). `pp.place`.
3. **364.** `TickPpOpening` (`PutricideTick.cpp`) with him idle in the
   lab: Festergut's readiness (alive, login grace, blessings, a ritual
   portal 10 s) then `UpdateOpeningPlaces` (`PutricideStands.cpp:1258`):
   hunters spot 22's back row, healers then casters its group slots, melee
   toward 22, each past `OpeningClearance` (aggro range + combat distance
   + 3, pets' reach and follow distance added), spaced 4.5 (melee 2.5) by
   `OpeningPoint`. Node `icc putricide opening` walks it; `opening hold`
   owns movement; Ritual of Souls held once ready. `pp.openlead`,
   `pp.openheld`.
4. **Pet hold.** `icc putricide pet hold` (Festergut's): passive, positive
   autocasts off, `pet acid spit` blocked, from the opening's readiness
   until a tank held him 2 s, or 5 s after the engage (`UpdatePetHold`,
   `pp.petsfree`, `pp.petbuffs`).
5. **365.** `PreStacking` and `TransitionStackAt`
   (`PutricideStack.cpp:102`, :111) stack only at 35%; the disc point is
   gone. A rooted victim still draws the stack and the slowed kite at 80%.

**Reader:** 236 judges his table share only; 237 stacked reads 35% only;
new lines 361 casters and healers still, 362 ranged in reach of oozes,
364 opening places, tank first at the pull; tests for each. Baselines on
`0da797d16` (25N, 25H): moving 30%, 38% and 135, 172 yd a minute (target
20%, 80); in reach off a stack 57%, 62% (85%); first damage 5.6 s, 5.6 s
(4.5), ranged and healers 57, 58 yd from spot 22 (20); tank first 6, 3
of 30.

**Retunes** (lane numbers, back-outs):
- Puddles 2 yd ahead when picking: raise to 4 if 25N Mutated Slime
  passes 80 (59) or 25H Slime Puddle 60 (30).
- Opening clearance 3 yd past his aggro range: raise to 5 if `tank first
  at the pull` names a player bot other than a tank in over 3 pulls.
- Place keep margin 0.75 yd, pick margin 1.75: raise both by 1 if 25N
  Choking Gas Explosion plus Malleable Goo deaths pass 40 (23).

**Next window should show:**
- 361 passing most pulls; 362 off-stack reach 85%+.
- 364 first damage 4.5 s or less, the raid within 20 yd of spot 22.
- Tank first at the pull in every pull.
- 25H 80% transition's first 50 s under 200 deaths (259); 237 stacked
  passing at 35%; 25N `no add at a transition` under 13.
- 25N clean 20+, 25H Ooze Eruption at most 220.

**Navprobe before merge:** the opening places, simulated for a 25-man
raid (z 389.40), 26-35 yd south of him: hunters (4356.64, 3224.78),
(4351.68, 3225.48); healers (4356.69, 3234.30), (4351.78, 3234.68),
(4346.77, 3236.07), (4354.19, 3229.89), (4361.52, 3234.85), (4359.18,
3229.90); casters (4365.88, 3236.17), (4342.49, 3238.21), (4348.55,
3231.67), (4370.03, 3238.28), (4364.77, 3231.71), (4343.80, 3232.44),
(4338.64, 3241.12), (4370.02, 3233.68), (4374.62, 3236.62); melee
(4358.81, 3232.92), (4356.93, 3231.31), (4354.01, 3232.89), (4360.96,
3231.69), (4351.88, 3231.62), (4357.00, 3228.31); back-row reach
(4343.26, 3230.74) to (4370.02, 3230.74). Places in the fight are derived
at run time within 42 yd of the centre.

**Shared code:** none. **Questions:** State 1-2.
