# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 3 tanks, 5 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand, `--platform` who
stays on her platform and what took them off, `--kicks` the Frostbolt and
Deathchill Bolt kicks and class interrupts wasted on nothing kickable, `--kite`
the Deformed kite and its kills, `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier; 25H 6.4M mana against 33.5M health);
phase 2 starts on the first hit at least her remaining mana, wipes all threat,
and on heroic she can't be taunted. Berserk at 10:00 (core `EVENT_BERSERK`).
Phase 1 waves of 7 at 25, the same every wave: the low door
fanatic-adherent-fanatic, the high door adherent-fanatic-adherent, 1 at the
entrance at x -524 on the stairs behind the raid; from 5 s, every 60 s (N) or
45 s (H). Heroic phase 2 adds 3 from one door every 45 s, alternating. 25H Cult
Fanatic damage modifier 80.5 (25N 56.3), Deformed 241.5: a swing kills cloth in
one or two hits. Dark Transformation is a 2.5 s cast nobody can kick; the
fanatic swings as the Deformed the moment it ends. The Deformed runs 4 yd/s
against a tank's 7-8, but lands swings up to 8.2 yd off while both move. A
kiting tank builds no threat on it, so a bot with threat on it (a melee that
hit the fanatic before the cast, anyone hitting the Deformed) passes the tank
and draws it; one Necrotic Strike killed a melee from full. Reanimated adds
carry twice the 25N health at 25H (Cult Fanatic 543,855 against 271,928).
Every fanatic kind casts Shadow Cleave on its victim, first at 14-16 s, then
every 9.5-11 s: a 104 degree cone (60 on 10N), 8 yd plus the target's 1.5 yd
reach, and anyone within 2 yd of the fanatic. Adherents melee their victim and
cast Deathchill Bolt on it (2 s, every 9-13 s, kickable); Shroud of the Occult
reflects spells, so only a physical kick lands on a shrouded one (a Reanimated
one only takes no magic damage, 71234, so any kick lands). Kickable: her
Frostbolt (InterruptFlags 15), Deathchill Bolt and Blast (47); her Shadow Bolt
is not (0). Adds open on a random player and go to healers on heal threat.
Phase 2: every 12 s 3 shades (25H) each chase the player nearest its spawn bar
her victim, rooted 2 s, then 5.1-5.3 yd/s for 5 s; it blasts only on its own
victim, its first swing (71494 procs on its melee hit), 20 yd round the victim
for ~23k (25H; 25N hits the victim only). A bot mid-cast runs no triggers, so
it can't dodge until another bot's tick breaks the cast. Her combat reach is 6
(model 30893): Auto Shot needs 13.8 yd from her, and the generic flee moves a
caster targeting her inside 9.5 yd. Movement: reach melee and the stand walks
share `MOVEMENT_COMBAT`, so a reach move waits out the last walk's delay
(`IsWaitingForLastMove`).

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 drains to a break at a median 2:50 (2:38-3:50 on
`852104884`; 7:05 under `f12edcb70`'s hold fire). 25H needs about 5 min of
phase 1: the break came in 16 of 30 on `b377e9b0b`, 13 on `6e62e1cd2`, 20 on
`f1cd37a61`, none on `f094c7a60`, 1 on `f6aff54e5` and `f12edcb70`, 3 on
`5d8570dba`, 6 on `852104884` (4:35-4:52).

What kills 25H on `852104884`: 30 wipes at 2:47-9:08 (median 32 deaths), 24
with the barrier up, the first tank death at 0:28-5:04 (median 2:18): fanatic
melee 474 (15.8 a pull; 16.9 on `5d8570dba`, 10.3-12.2 before `f094c7a60`),
Shadow Cleave 137, adherent melee 105, Necrotic Strike 64, her melee 32, Shadow
Bolt 28, Deathchill Bolt 21.

**Status on `852104884`.** 25N: A 10/10, B 10/10, C 10/10 clean, 30 kills at
4:07-5:20: done rule met, `--guide` failing in 18 of 30. 25H: A 0/10, B 0/10,
C 0/10. Stuck on the Deformed kite: no change until question 2 is answered.

**Open failures, ranked** (`--guide` FAIL pulls on `852104884`, 25H then 25N,
30 each, per A/B/C):

1. Reanimated adds die fast: 25H 29 (10/10/9), 25N 0. R13's decision 152
   `risen` picks gained nothing.
2. Deathchill Blast kicked: 25H 21 (7/6/8). Before the first tank death 9 of
   74 landed, in 8 pulls, none with an `ldw.kick` holder; 36 more after it.
3. Deformed Fanatic kited: 25H 20 (7/5/8), 25N 2 (1/0/1). Picked in R11, R12
   and R13: stuck (question 2).
4. No dominated player dies: 25N 12 (2/5/5), 25H 7 (4/2/1). Splash from many
   sources, a boss doc known gap.
5. 25N: takeover cooldowns 7 (0/6/1), two tanks share her 5 (2/2/1), center 3
   (1/1/1, each a median 8 yd), Vampiric Might 2, Deathchill Bolts 2 (0/0/2),
   Frost Resistance Aura 1 (at 90%).
6. 25H, in the 6 pulls reaching phase 2: wave cleared before the push 6 (7-14
   adds up), center, lust and the next door's add tank 3 each, pickup, tank
   share and Frostbolt rotation 2; Deathchill Bolts 4 (2/0/2), Vampiric Might,
   shades and takeover cooldowns 1.
7. 25H phase 1 collapse: fanatic melee 15.8 a pull against 10.3-12.2 before
   `f094c7a60`; the reanimated adds and the Deformed are its traced parts.
8. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Pass in every pull they apply to: 25N phase 2 pickup, push, lust, shades,
Frostbolt rotation, reanimated adds, Deathchill Blast; area damage held for
Mind, Aura Mastery, Nitro, Frost Trap, corners and platform at both sizes; 25H
Frost Resistance Aura.

**Fixes in place** (verdicts on `852104884`, FAIL A/B/C).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold, R11 shade cast break (`ldw.castbreak`): works; shades
  25N 0, 25H 1.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: the 25H phase 2 add tank only.
- R3 tank pick (`TankPick` `threat` tier), R4 pickup tank (`ldw.pickup`):
  works.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only.
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 137.
- R6 melee fanatics first under the barrier (42), healer stand (`ldw.heal`,
  41): works.
- R7 Deathchill Bolt kick duty (`ldw.kick`): works where a holder is in reach
  with its kick ready; bolts 25H 2/0/2, 25N 0/0/2.
- R8 entrance add to the tank holding the fewest adds (56): works.
- R9 corners (64), R10 platform, R11 spare front stand (143): works, 0 FAIL.
- R9 Frost Trap (64): works, 0 FAIL.
- R9 Deformed kite (65), R11 from the cast, R12 reach plus 6, hop 12, charges
  blocked, R13 melee leave one a tank holds: works on the tank (no charge
  while kiting, 2 tanks killed by it at 25H) and at 25N; FAIL 25H 20 (7/5/8),
  25N 2 (1/0/1); stuck.
- R9 shade escape, Nitro gating (66, 114), Aura Mastery, Divine Sacrifice
  (99): pass.
- R9 takeover cooldowns (67): 25N 0/6/1, 25H 1.
- R9 spot interrupters, Frostbolt rotation (100): rotation 25N 0, 25H 0/2/0.
- R11 stand walk release (`ldw.release`): works.
- R12 hold reverted: works; 25N clean 10/10/10 on two builds, break a median
  2:50.
- R12 `attack enemy player` block: works as a block; dominated deaths in 25N
  12 pulls, 25H 7, every blow the raid's area damage, pets or procs bar one
  Revenge.
- R13 class interrupt hold (`LdwKickWasted`): works; wasted kicks 25H 615 on
  her and 260 on adds to 0 and 22, 25N 1930 and 221 to 0 and 4; bolts 25H 12
  to 4; Blast 17 to 21, no gain; Curse of Torpor landed 25H 519 to 623,
  decursed in a median 0.5 s.
- R13 generic Polymorph block: works, 1430 casts on adds to 0.
- R13 decision 152 `risen`: 213 picks in 26 25H pulls; reanimated FAIL 30 to
  29.
- R13 Vampiric Might reader rule: works; 25N 2, 25H 1.

**Tried and rejected.**

- Decision 29 at normal (R3, run on `98994c87b`): 25N gained nothing (the
  early break still ended 26 of 30 phase 1s) and lost 4 phase 1 tank deaths
  against 0, 30 deaths against 16; heroic only, per the decision.
- Nitro Boosts on every shade dodge (R2 to `f1cd37a61`): 25H 266 a window,
  25N 214, none left for a pickup; gated by decision 114 in Round 9.
- The R9 platform (`f094c7a60`): one ring for every class 3.3 yd behind her,
  an 8 yd return band with the generic movers free, the walk floor-checked
  from the bot: flee, reach spell and torch-post clips kept bots off it.
- Decision 148's fallback, 25N platform ranged holding fire on her with no add
  in reach (R11, `f12edcb70`): the break moved from 2:59 to 7:05, 6 of 30
  pulls met her berserk, the Frost Trap starved; dropped by decision 170.

**User answers in force.** Three tanks, five healers at 25, two and two at 10
(decision 61). The video guide is the tactics source (decision 62). The loop
runs without asking; plan questions go to the user once per window (decision
12). Every mechanic the bots skip or botch in any pull is polished until they
do it in every pull it applies to, passed bosses too; polished needs the done
rule and every `--guide` line passing (decision 131). Phase 1: the raid on her
platform, each side's tank bringing its adds to the platform corners, a Frost
Trap between them (decision 64, replacing 13), the spare tank bringing its
adds to the Frost Trap spot (143); the Deformed Fanatic kited while casters
kill it (65); the takeover tank fires its damage cooldowns (67). Shades:
outrun, after the check that one blasts only on its victim (66); Divine
Sacrifice in turn for their blasts, Aura Mastery with Frost Resistance Aura in
turn for Frostbolt Volley (99); her tank dragging her off a shade deferred
(101). One fixed interrupter per adherent spawn spot, three players taking
turns on her Frostbolt, each with a backup (100); on heroic a melee spot
interrupter leaves its idle spot adherent for a Reanimated Adherent (152).
Nitro Boosts only where the run decides a death (114). Curse of Torpor kicks
and a death knight range tank skipped (98). Hunters Misdirect the entrance add
as it spawns (decision 14) onto the tank holding the fewest adds (56). Phase 1
ranged stay on her while melee kill the adds, heroic only (decision 29, with
the Deformed and Reanimated picks). 25N platform ranged with no add in reach
hit her (148), never holding fire (170). A change runs at every difficulty
unless its mechanic is heroic only or a window shows normal loses by it
(decision 30). Healers within 40 yd of the tanks (41). Melee kill a Reanimated
Adherent, then fanatics, before adherents in phase 1 (42). mod-dungeon-scale
keeps the mana percent on a rescale (43, module commit `1092464`). A tank
holding a Cult or Deformed Fanatic presses its weakest defensive from 60%, the
others from 35% (57, not built yet). No stuck waiver. Done call: 25N met on
`e01f91cf8`, `fbd076c73` (A 9, B 10, C 10), `0f8518b8e`, `98994c87b` (A 10, B
9, C 10), `6e1e78f04`, `42a171ef9`, `b377e9b0b`, `6e62e1cd2`, `f1cd37a61` (30
of 30 where not given), `f094c7a60` (A 9, B 10, C 10), `f6aff54e5` (A 8 of 9,
B 10, C 10), `5d8570dba` and `852104884` (A 10, B 10, C 10 each), missed on
`f12edcb70` (A 10, B 6, C 8); no change may cost 25N.

**Open questions.**

1. (r11) Should 25N ranged on her platform keep hitting her when no add is in
   their reach? Answered: plan decision 170, yes, the hold-fire fallback is
   dropped.
2. (r14) Waive the stuck rule for the Deformed Fanatic kite, in decision 177's
   form: rounds go on while each round's fix holds for its own cause, and stop
   once one fails? Why it matters: the stuck rule stops every round on this
   boss, and at 25H the Deformed killed 13 before the first tank death and 47
   after. Rounds 11-13 each fixed a separate cause: R11 kited from the cast's
   start (no gain), R12 kept the kite out of its reach with no charges (charges
   while kiting 25H 20 to 0, 25N 13 to 0), R13 made melee leave one a tank
   holds (25N FAIL 7 to 2, its kills 13 to 4; 25H unchanged at 20, 14 to 13).
   What still kills is plain in the traces (Round 14): melee that hit the
   fanatic stand in its reach as it transforms, it turns from the kiting tank
   onto one of them, and since no tank holds it then, every melee picks it.
   Recommendation: grant it, and build the drafted fix (melee never pick a
   Deformed and walk out of its reach from the cast, a tank taunts one off a
   non-tank), which follows decision 65. Answered: plan decision 179, to
   build.

## Round 14 (on `852104884`)

**Read.** `w150-lady-deathwhisper-25n-job13.md`,
`w150-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--kite`,
`--kicks` and `--barrier` over all 60; scratch scripts for each Deformed kill
before the first tank death (the killed bot's pick, target and distance, the
Deformed's victims from its cast, kite spans), one melee's ticks to its death,
Deathchill Blasts split at the first tank death with kick holders, Curse of
Torpor auras, Polymorph casts on adds, `risen` picks, first tank deaths.

**Deaths.** 25N: 30 kills at 4:07-5:20, median 1 death: fanatic melee 12 (9
pulls), Consecration 5, Windfury 2, the rest 1 each. 25H: 30 wipes at
2:47-9:08 (median 32 deaths), 24 with the barrier up: fanatic melee 474,
Shadow Cleave 137, adherent melee 105, Necrotic Strike 64, her melee 32, Shadow
Bolt 28, Deathchill Bolt 21, Frostbolt Volley 12.

**Stop rules.** 25N meets the done rule (10/10/10), `--guide` fails in 18 of
30 pulls. The Deformed kite was picked in rounds 11, 12 and 13 and still fails
25H 20, 25N 2: **stuck**, no change (question 2).

**Verdict on R13** (FAIL A/B/C):

- Melee leave a Deformed a tank holds: works at 25N, kite FAIL 7 (3/3/1) to 2
  (1/0/1), Deformed kills before the first tank death 13 in 7 pulls to 4 in 2;
  no gain at 25H, 20 (9/4/7) to 20 (7/5/8), 14 in 9 pulls to 13 in 9 (melee 9
  in 5 pulls, tanks 2, casters 2), 78 after the first tank death to 47.
- Class interrupt hold: works; wasted kicks 25H 615 on her and 260 on adds to
  0 and 22, 25N 1930 and 221 to 0 and 4; Bolts 25H 12 (3/2/7) to 4 (2/0/2),
  25N 3 to 2 (0/0/2); Blast 25H 17 (7/4/6) to 21 (7/6/8), no gain: 13 of the
  21 fail only after the first tank death. Curse of Torpor landed 25H 519 to
  623, 25N 37 to 46, decursed in a median 0.5 and 0.7 s.
- Polymorph block: works, 1430 casts on adds to 0.
- Decision 152 `risen`: 213 picks in 26 25H pulls; reanimated FAIL 30 to 29
  (10/10/9), 0-4 of a pull's 1-9 dead within 20 s, adherents a median 11-39 s
  (15-53).
- Vampiric Might reader rule: 25N 2 (1/0/1), 25H 1.

**Deformed kills before the first tank death**, by cause:

- Turned from its kiting tank onto a melee in reach: icch9 (C) `631_354`, cast
  0:28.9 on Ichjaa, kited from 0:29.1; at 0:29.96 on Ichjaw, a melee 4.1 yd
  off still targeting it, capped (`ldw.addcap` 1, 0:27.4-0:29.2) and landing
  no hit from 0:26; one Necrotic Strike killed it from full at 0:31.45, then
  Ichjaj at 0:31.54. The same in icch11 (B) Ichlai, then Ichlan, and iccn7 (A)
  Icnhan, which it was on at the cast's start.
- Loose at its cast: icch10 (A) `631_352` cast 1:43.3 on the melee Ichkal;
  killed Ichkat 1:45.5, took its tank Ichkaa 1:45.9 (kited from 1:47.3), then
  turned onto Ichkal, dead 1:49.2. iccn3 (C) `631_427` cast 1:12.6 on the
  melees Icndas and Icndaj, never kited; killed Icndas, and Icndaj twice
  (rezzed). icch24 (C) cast 0:55.7 25 yd from its tank, kited 0:57.2-1:03.2,
  then killed Ichzaw and Ichzao.
- Once it is on a melee, no tank holds it, so `DpsPick`
  (`DeathwhisperTargets.cpp:146`) gives every melee the Deformed at melee
  barrier tier 1: 8 of the 9 melee it killed at 25H, and 3 of the 4 at 25N,
  were targeting it; Ichkal and Icnhan, on another add, still stood in its
  reach, so R13's leave needs the drafted walk out.
- Casters pulling it off the kiting tank: icch14 (B) Ichoaq, icch25 (A)
  Icibas, both picking `deformed` while Ichoaa and Icibaz kited (the known gap:
  casters pass the 90% cap).
- Tanks: icch3 (C) Ichdaa, on it from the cast with no `ldw.kite` span, its
  pick another `loose` add; icch15 (C) Ichpaa after 26 s of kiting. icch1 (A)
  Ichbah died 9.8 yd off while it stayed on Ichbaa.

**Drafted, not built** (for the waiver): melee never pick a Deformed or a
transforming fanatic (drop `HeldByTank` at `DeathwhisperTargets.cpp:146`); a
non-tank within its reach plus 6 yd walks out from the cast's start; `TankPick`
takes a Deformed on a non-tank as `loose` from any side, ahead of other loose
adds (the barrier's side filter, `DeathwhisperTargets.cpp:271`, leaves it to
its side's tank alone).

**Other failures**, not picked (stuck): reanimated adds 25H 29; Blast 25H 21
(above, no kick holder on the 9 early ones); dominated deaths 25N 12, 25H 7,
splash; 25N takeover cooldowns 7 (0/6/1), tank share 5, center 3; 25H phase 2
(6 pulls): the push in all 6 with 7-14 adds up.

**Fixes:** none (stuck).

**Next window:** none from this round; `852104884` stands until question 2 is
answered.
