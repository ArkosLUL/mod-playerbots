# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the
user's decision, so every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`),
tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-68 in `history/yogg-saron.md`. **Pools 7, 8,
13, 14, 15, 26 were re-geared after window 95: never compare them across it**. Traces: pet
guids tag 2 (`guid >> 32`), guardians and totems 1; `dmg` rows only hit the roster, so who hit a creature reads off
snapshot targets, `cast` rows and the cumulative snapshot `dealt` column; no creature auras or threat.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader; the
  code still holds 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto the stack (6.5 yd), melee stand in it
  and eat every nova (75-95% of a bar, median 15.6k, tail 25k), the back line holds 21.5 yd. Sara needs ~11 deaths
  inside 15 yd. A nova gap (6 s), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back
  space the novas. Rogues (Feint since r53) and the enhancement shaman die from full.
- **Handover** (Sara's death to the ring, 18 s). The tanks take the Guardians (2.1 alive) to the anchor (21.5 yd,
  bearing 109°) and finish them with the ranged; the melee wait at the ranged spot (r62).
- **Phase 2** (265-356 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness; three waves need 23.3% each. The door opens at +18 to +25 s, the
  walk to the Brain takes 10.7 s, the team leaves with 4.4 s. A trip costs a median 10-12 Sanity, p99 36-40. A Brain
  Link pair that goes below together keeps its link (only a 10 yd vertical gap breaks it): 2 Sanity a second each
  past 20 yd.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one spawns
  every 10 s 38-48 yd from Yogg (the ranged spot is 39 yd out), rooted 4 s unless hit, then goes to the roster's first
  melee, or on heal threat to a healer at the melee spot, unless a tank taunts it first; a hit inside the 4 s wakes it
  onto the hitter (r64). A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Melee put ~58% on
  Yogg, 25-30% on beacon-healed Guardians (only to 12%), 6-8% in gazes. Shadow Beacon (+45, ~91, ~137, ~183; heals
  ~11 s later) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at the
  heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s. The tanks take a healed mark back off its
  dragger first (r34; Q22 (b) since r67): about half the releases wait, a median 4.5-5.1 s; the swap pass (`TakeFrom`)
  runs first and can spend the taunt a held return waits for. Non-tanks start a Guardian under 0.8 of its tank's
  threat and a 20k landing short of the takeover (110% for melee or in its melee reach, else 130%; r68), since a taunt
  matches only the top threat. The resolver owns a tank's target only with a holdable Guardian within 70 yd; until
  then its stock picker can take a leftover Crusher (r69).
- **The end** (119): 56 pulls reached 12%; by +150 s 37 of 42 killed, later 4 of 14; 4 never (B 3, C 1). Median
  crossing A 140.0, B 156.9, C 141.6 s. Before 12% Yogg falls 0.13%/s, after 0.22-0.26, so the burn takes 40-48 s.
  B's gap is its roster: pets, DoTs and splash on Yogg 12-13k/s against A's 20-22 (no BM hunter, no cat). A Crusher
  left from phase 2 costs the race (boss doc): 38 of 63 such pulls killed, 48 of 56 without.

**Compositions** (window 119: r68, 2 pulls a pool).

| Design | Clean (118) | Kills (118) | 12% by +150 s: killed | Later: killed | Never | Phase 3 deaths before the first tank death (118) |
|---|---|---|---|---|---|---|
| A | 15 of 20 (14) | 18 (16) | 18 of 19 | 0 of 1 | 0 | 16 (36) |
| B | 5 of 20 (11) | 10 (12) | 7 of 7 | 3 of 10 | 3 | 16 (27) |
| C | 9 of 20 (13) | 13 (17) | 12 of 16 | 1 of 3 | 1 | 17 (23) |

**Open failures, ranked (window 119, 868 deaths).**

1. The end: 738 deaths from the first tank death on: a race lost after 12% or a late crossing. No bug found (r66,
   r69); the leftover Crusher's cost is the three-wave plan's. Early tank collapses: B uld2 +6 s (charged a leftover
   Crusher: r69), uld5 +46 s (a Crusher spawned 2 s before phase 3), uld5 +106 s, uld14 +121 s, uld29 +128 s; C uld6
   +62 s.
2. Before phase 3: 81 in 31 pulls, 20 killed; none in 29, 21 killed (118: 46 in 27). Shadow Nova 52 in 26 pulls (118:
   28); uld20's second pull wiped in phase 1 (30 deaths: nova 11, Dark Volley 15).
3. Phase 3 before the first tank death: 49 (118: 86).
4. The rest: Death Ray 6, Psychosis 2, Squeeze 2, Lunatic Gaze 64168 2.

Leads (questions if picked): failed marks (119: 9; 3 of 9 such pulls killed, 38 of 51 others; both A wipes had a
beacon-3 mark on a tank at the heal); swap taunts before a held return past its cap; a tank dragging beacon 1; a
tank under Sara's Fervor running with its Guardians; paladin and DK drag taunts as late as a hunter's shot;
handed-on marks taunted from the pile; a Crusher's cone on the melee stack at wave 1; a health-gated nova gap;
Reprisal holds resuming under 70%; pet splash on stasis Guardians.

**Fixes in place.**

- Fixed, working or kept: r1 bot-led walk in; r2 Brain melee spot; r3, r15, r20 Crusher area hold; r4 phase 3 class
  taunt hold; r5, r8 ranged DoTs on Yogg; r6 nova ladder; r7 Guardians by centre; r8 spent portal clicks; r9 exit cast
  hold; r10 one healer per brain team; r11 portal-spot detour hold; r12 stage wait, 40 yd join, reprisal heal first;
  r13 sight regroup, Death Ray cast cut; r16, r22 Diminish Power break (Q2); r17 chain taunt, burst on adds; r18 swap
  deferral, phase 3 melee spot; r19 back-line dodges; r20-r21 non-tank AoE hold, tanks keep theirs; r23 free low
  Guardian; r24 Vigilance; r25 ranged burn under 12% (Q3); r26 tanks − 1 drag; r28 no dragger whose pet a Guardian
  hits; r29 tank faces its pile; r30 `missed` waits past a hidden Drain Life; r31 Army held; r32 a shedding holder
  taunts off a raider; r33-r34 hunter Deterrence, cooling hunters last; r35-r36, r38 piles; r37 tank form.
- Fixed: r40 no walk toward a Death Ray; r41-r42 pets skip a leftover a lane heal resets, else hit Yogg (Q10 (a)); r43
  nova Hand of Sacrifice only while its caster survives; r46 in-combat pet autocast; r47 form exit for Rebirth; r48
  reprisal hold while a healer comes; r49 no cloud hazard in the handover; r52 a bot tank keeps a dragged mark; r54 a
  stager stops in a gaze; r55 a hunter shoots a mark only where its heal misses the pile, the roar's presser keeps
  Concentration; r57 portal walk round Death Rays, farthest tentacle first, the Brain's finish by the team's pace; r58
  exit lead 1.0×, poison hold; r62 Q20 (a) and (b); r63 a Brain Linked bot below takes its partner's tentacle.
- Kept by the user's choice: r44-r45 marks fullest first, Wrath held for Divine Protection (Q12 (a)); r51 Heroism at
  12% (Q13 (a)); r56 saves under 13%, chained (Q15 (a)); r58 a dragger's save before its heal (Q16 (a)); r60 melee
  leave a beacon-healed Guardian under 12% (Q18 (a)).
- Partial: r50 a bot tank leaves a held phase 1 Guardian (fixed in B and C, working in A); r53 rogues Feint the nova
  (fixed in C, working in B, not in A); r59 drag lanes and hunter drags (fixed in A and B, working in C); r61 room
  healer, flee and facing fixed, the walk in from 120 yd not; bench line 50 on the last trip kept.
- Working in all: r64 non-tank areas held off a Guardian the threat gate refuses, Starfall off in phase 3
  (`yogg.p3reach`; 119 stasis wakes 9, 4, 5, killed 0, 0, 1). Fixed in A and B, working in C: r65 pets skip a far
  Corruptor over 50% (Q21 (a)).
- r67 Q22 (b) held returns (`yogg.returnhold`), kept: 119 spawns at returns killing 8.2, 3.6, 1.7%; draggers killed
  within 12 s of release 0.55, 0, **3.3%** (C past the 3% back-out line once, 118 2.2%: a second window goes to the
  user, Q22 (b) being theirs); dead in a wait 1.1, 3.6, 6.5% (target 2%).
- r68 threat gate landing margin (`YoggSaronThreatGate.h`): fixed in A and C, working in B (takeover kills 1, 3, 0);
  cost: Guardians at 90%+ power share up 4-7 points. Kept.
- r69 no charge onto a live Crusher whose stun does not hold: not pulled yet.

**Tried and rejected.**

- r60's Q19 (out in r62): saves for a tank in danger before 13% kept no tank; own buttons only would not help.
- r57, simulated: a longer portal spread lead; farthest cluster first in Icecrown. r61: a nova gap of 10 s in the
  handover (a quarter of its kills are DoTs inside it).
- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle; a low-mana healer last (r13); melee stepping out of the phase 1 nova; the tanks' area
  damage in the phase 1 hold (r20); hunters Misdirecting fresh Guardians (r27); piles by head count (r35); the heavier
  tank waiting out the lighter one's taunt (r37); a handover walk lead; Feint in the shared table (r53).
- r69, not asked: a tank or pets holding a leftover Crusher (Crush ~20k every 0.6-1.8 s), a fourth wave (worse).

**User answers in force.** Direction (2026-11-30): 3 brain room cycles, for fewer tentacles in phase 3 and more
damage on Yogg. Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths.
Phase 3: no leave-alone for healed Guardians; ranged take Guardians to 30% and keep DoTs on Yogg;
a bot tank taunts a fresh Guardian on a non-tank before a swap while the holder is over 35%; two piles 15 yd apart,
fresh Guardians to the lighter, the swap kept for a tank under 50% (Q7); the ranged take the heavier pile first, to
30%, lowest health first (Q8 (a)). Q9 (a): the pile work is closed; aim at Yogg's pace to 12% by +150 s, bugs first,
a question for a new tactic. Q10 (a): phase 3 proper pets with no killable leftover attack Yogg. Q11 (b), narrowed by
Q21 (a) (2026-12-05): pets kill a leftover Corruptor first, except one over 50% beyond the station's reach (43.5 yd
from the ranged spot), which they skip for Yogg. Q12 (a): a hunter with Deterrence ready claims a mark
before a bare paladin or DK. r46's toggle and r47's form exit stay Yogg-only. Q13 (a): Heroism when Yogg crosses 12%;
the 12% line stays. Phase 2: at most one Crusher at phase 3; brain team melee first, exactly one healer; a finished
bot waits at the stage unless a live tentacle stands within 40 yd; the room healer heals a reprisal-held bot first;
the swap deferral covers any Guardian on a raider; a bot tank breaks Diminish Power once bots carrying its stack are
below (Q2). Cloud geometry (Q1): re-derive phase 1 positions from the measured orbits, one navprobed change a round,
only when it ranks first. Q3: under 12% the ranged leave the Guardians for Yogg. Healers hold the melee spot at a
known cost. A feral druid drags last. Draggers are pre-staged. Left alone by choice: Reincarnation onto the stack,
late Guardians woken by the back line, the raid working the next Guardian while a low one waits.

Q14 (no): Thorim stays caged, more than one keeper is not a hard-mode kill. Q15 (a): the tanks' long buttons and the
raid's saves wait until Yogg is under 13%, then chain; Q16 (a): a dragger gets a save before its heal (r59: kept).
Q17 (a): exit lead 1.0× of the walk, floor 3 s. Q18 (a): melee stay on Yogg once he is under 12%, gazes as today, the
rest of r3's rule untouched (kept). Q20 (c), both (2026-11-30): (a) in phase 2 the bear tank leaves its form once to
battle rez when no Guardian or Crusher is on it; (b) the melee stand at the ranged spot from Sara's death until phase
2 starts, target rules unchanged, the tanks and ranged finish the Guardians. Q22 (b) (2026-12-05): a healed mark goes
back only while the other tank keeps a taunt ready, or by a paladin's Righteous Defense on the dragger keeping Hand of
Reckoning; a second return waits for a taunt, 8 s at most, its dragger keeping Q16 (a)'s save.

**Open questions.** None.

## Round 69 (2026-12-06, window 119 on build fcca13af9: r68, 60 valid pulls)

**Data.** `w119-yogg-saron.md`; all 60 traces through `--phase3` and `--saves --burn`, uld2 p13 through `--crush`.
Scratch over windows 118-119 (120 pulls): leftover tentacles at phase 3 against kills, ranged time on tentacles in
phase 3's first 60 s, Yogg's fall rate by window, each leftover Crusher's age, tanks' `tank assist` and charges onto
Crushers, failed marks.

**Deaths** (868): Guardian melee 764, Shadow Nova 52, Dark Volley 15, Lunatic Gaze 11, Drain Life 9, Death Ray 6,
Crush 2, Psychosis 2, Squeeze 2, Deafening Roar 2, other 3. Before phase 3 81 (A 22, B 45, C 14), 30 of them in uld20
p22's phase 1 wipe; phase 3 before the first tank death 49 (16, 16, 17); from it on 738. 19 wipes: the end race but
that one; six early tank collapses (State).

**Stop rules.** Not polished (clean 15/5/9 of 20, 16 needed). Not stuck: a new failure.

**Verdict on r68** (targets in brackets):

| | A | B | C |
|---|---|---|---|
| `taunt takeovers` raiders killed after non-tank hits (118: 10, 9, 4) | 1 [under 4] | 3 [under 3] | 0 [under 2] |
| `taunt takeovers` hit by non-tanks (118: 65 of 98, 96 of 112, 58 of 78) | 10 of 60 | 22 of 49 | 12 of 57 |
| Phase 3 deaths before the first tank death a pull | 0.80 [1.4] | 0.84 [1.1] | 0.85 [1.0] |
| Median 12% crossing (118: 145.8, 150.0, 137.3 s) | 140.0 | 156.9 [155.0] | 141.6 [142.3] |
| Guardians at 90%+ health, median `power` share (118: 23, 23, 21%) | 27 [28] | 28 [28] | 27.5 [26] |

No back-out (kills 41, B's crossing +6.9 s, under 8): kept. Fixed in A and C, working in B (one kill and 1.9 s over).
Its cost, Guardians left fuller, is 4-7 points over 118, at or past target in B and C. r67 rows: in State; C's 3.3%
is over r67's back-out line on this one build.

**Picked: the end race; in it a tank charging a leftover Crusher.**

The end is first again (738 deaths). The leftover tentacles phase 3 opens with were checked for a bug first. Pulls with
a Crusher left over killed 38 of 63, without 48 of 56 (B 8 of 21, 14 of 18). Where the ranged spent 10 s or more of
phase 3's first 60 s on tentacles, kills were A 10 of 13, B 4 of 17, C 10 of 17, against 24 of 27, 18 of 22, 20 of 23.
Yogg fell 0.118%/s at +10-40 s with a Crusher alive 30 s or more, 0.160 without (−26%; Diminish Power is 20%). The
Crushers left at 20%+ were mostly 28-54 s old at phase 3, one 2 s (uld5 p23, 98.9%). No bug: resolver, pet rules and
the Diminish Power break act as the doc says; it is the price of three waves (the user's direction). Not a question:
four waves measured worse, and nothing can hold a Crusher.

The bug, uld2 B p13 `603_3_…1796543142`: phase 3 opened at 432.788 with a Crusher at 54.9%, 42 yd from the ranged
spot. No holdable Guardian was within 70 yd, so `YoggSaronTankTargetOwned` was false and Uldyaa's stock `tank
assist` took the Crusher at 433.753; `charge` OK at 435.869, Crush at 436.281, 436.903, 438.741 (health 90, 69, 27%
at the hits), dead at +6.0 s with Shield Wall, Last Stand and four externals ready; the Crusher died at +22.6 s. Over
120 pulls `tank assist` took a Crusher at phase 3's start in 7 pulls; B's warrior tank charged it in 3 (w118 uld11
+1.1 s, three Crushes to 41%; uld14 +3.2 s; this one); the four that did not charge took no Crush.

Root cause: `YoggSaronMovementGuardMultiplier::GetValue` (`YoggSaronMultipliers.cpp:283`) zeroes only a
`ReachTargetAction` (`CrusherReachIsWrong`, :241). Charge, Intercept and Feral Charge are `CastReachTargetSpellAction`
(Family::Charge), which the displacement guard blocked only in phase 1 and onto the Brain (`YoggSaronDefinition.cpp`
159-162). A bug: the doc bars melee from a live Crusher whose stun does not hold.

**Fix.** `YoggSaronDefinition.cpp`: one more `yogg-saron displacement guard multiplier` block of Family::Charge and
`killing spree` while the current target is a live Crusher whose stun does not hold (`YoggSaronCrusherIsTarget`,
already the pet spell hold's predicate). The tank's target is unchanged: with `reach melee` vetoed it does not walk in
either. Same at 10 and 25, normal and hard mode, with or without a player. Reader `--phase3`: a `charges onto it` line
under each leftover (`charges_onto`, tested). Boss doc: the displacement bullet and the leftover Crusher's cost.
Shared code: none.

**Next window** (on r69's build).

| | A | B | C |
|---|---|---|---|
| `charges onto it` that ran | 0 | 0 | 0 |
| Tanks dead before +20 s into phase 3 (119: 0, 1, 0) | 0 | 0 | 0 |
| r68: takeover kills after non-tank hits (119: 1, 3, 0) | under 4 | under 3 | under 2 |
| r67: draggers killed within 12 s of release (119: 0.55, 0, 3.3%) | under 3% | under 3% | under 3% |

r67's and r68's other rows carry on. No back-out line: r69 only stops moves the doc already bars.
