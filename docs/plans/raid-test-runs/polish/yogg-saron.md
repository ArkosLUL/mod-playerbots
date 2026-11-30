# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the user's decision, so
every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`), tests `test_botobs.py` and
`tools/nativetest/yogg_*_test.cpp`; rounds 1-60 in `history/yogg-saron.md`. **Pools 7, 8, 13, 14, 15, 26 were re-geared
between windows 95 and 96: out of every comparison with windows up to 95**. Traces:
pet guids carry tag 2 (`guid >> 32`), guardians and totems 1; `dmg` rows are damage on the roster only, so who hit a
creature reads off the snapshot targets; creature auras are not recorded.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader; the
  code still holds 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto the stack (6.5 yd), melee stand in it
  and eat every nova (75-95% of a bar, median 15.6k, tail 25k), the back line holds 21.5 yd. Sara needs ~11 deaths
  inside 15 yd. A nova gap (6 s), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back
  space the novas. Rogues (Feint since r53) and the enhancement shaman die from full.
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee take the Guardians to the anchor (21.5 yd, bearing
  109°); clouds lose their auras at +4 s (r49).
- **Phase 2** (265-345 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness; three waves need 23.3% each. Window 101: 51 of 62 phase 3s in 3
  waves (40 killed), at a median 6:56, 11 in 4 (2 killed; 2 Corruptors, B 3, against 0.6). The door opens at +18 to
  +25 s (+0.7 s for each melee a ranged replaces, +0.11 s per second of Reprisal hold, +1.1 s per second of mean
  entry), the walk to the Brain takes 10.7 s, the team leaves with 4.4 s. A melee more in wave 3 is worth ~1.9% of the
  Brain. A trip costs a median 10-12 Sanity, p99 36-40.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one spawns
  every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a tank
  taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians to 30%
  (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58% on Yogg,
  25-30% on beacon-healed Guardians (the user's choice; since r60 only to 12%), 6-8% in gazes.
  Shadow Beacon (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at the heal
  resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s.
- **Raiders dead when phase 3 opens decide the pull** (window 101; 98 in brackets). Nobody dead: 37 of 44 killed (26 of
  40; A 15 of 17, B 9 of 12, C 13 of 15). Somebody dead: 5 of 18 (5 of 18). Three waves, nobody dead and no failed
  mark: 33 of 36. B had bodies in 9 of 21 phase 3s (23 of them), A 3 of 20 (6), C 6 of 21 (8): 17 died to phase 1 novas
  (B 14), 20 in phase 2 (Death Ray 7, most in a Constrictor's grab). Rebirths before phase 3: A 14, B 14, C 23 (A has
  three druids who cast it, C two, B one; the bear tank of B and C never does).
- Crossing 12% by +150 s still splits the rest: three-wave pulls 29 of 31 killed, later 11 of 18, never 0 of 2.
- Before 12% Yogg falls 0.13%/s, after 0.20%/s. A beacon's three healed Guardians take 2.5M of raid damage in their 20
  s for 0.9M off their health. From 12% to the first tank death (52 crossings) the melee spend 88% of a heal's 20 s on
  Guardians: Yogg falls 0.168%/s there, 0.245 outside, 0.124 in gazes; tanks hold weight 98, 84 and 90 in all.
- 35 of those 52 lose a tank after 12%, at a median +36 s and Yogg 4.7%, 25 of them within 30 s of a heal.

**Compositions** (window 101, build bbdbd8b0e, r57 to r59; kills over the first two pulls a pool. A meets the done rule.)

| Design | Kills | Without the six (98) | In 3 waves | Killed in 3, in 4 | Killed with nobody dead, with bodies | 12% by +150 s | Failed marks |
|---|---|---|---|---|---|---|---|
| A | 16 of 20 | 12 of 16 (9) | 15 of 20 | 14 of 15, 2 of 5 | 15 of 17, 1 of 3 | 14 of 15 | 2 pulls, 1 killed |
| B | 8 of 20 | 6 of 14 (5) | 15 of 21 | 10 of 15, 0 of 6 | 9 of 12, 1 of 9 | 5 of 5 | 2 pulls, 1 killed |
| C | 15 of 20 | 14 of 18 (12) | 21 of 21 | 16 of 21, - | 13 of 15, 3 of 6 | 11 of 12 | 4 pulls, 2 killed |

B with nobody dead in three waves: 9 of 11 (A 13 of 14, C 13 of 15), its 12% at +151 s (137, 138). Its 12 wipes: 8 with
bodies at phase 3 (6 with two or more), 6 in four waves (none crossed 12%), one the walk-in (r61).

**Open failures, ranked (window 101).**

1. Raiders dead when phase 3 opens (Q20).
2. Four waves: A 5, B 6, C 0 (r61).
3. Yogg's pace to 12% (B) and under it (r60, Q18); tanks dying before 13% with saves held (r60, Q19).
4. Failed marks: 9 of 599, 8 of them at beacon 4 (+190 to +197 s).
5. The end: first tank death at Yogg 5% (median), nothing left, after beacon 3's or 4's heal.

Leads (questions if picked): a paladin's or DK's drag taunt as late as a hunter's shot (bare draggers die on 40%+ marks: 19
of 34 at 70%+); a handed-on mark taunted from the pile; a hold lost after its taunt (13 in 180 pulls); a Crusher's cone on
the melee stack at the first wave (uld8 603_7, 8 dead); uld17 603_16 reset at 7:19 with 25 alive, cause unknown; a
health-gated nova gap (DoTs alone take 2%/s off a held Guardian); Reprisal
holds resuming under 70%.

**Shared code, not Yogg's.** Window 101 pulled before the paladins were done (44 of 63 bless after the pull, 18 of 60 in
98): B 35%, C 21%, A 10% of the melee fought phase 1 without Kings (7, 4, 16 in 98; off what novas took of their bars),
classes not reached when combat stopped the paladin. 5 of B's 6 four-wave pulls have three or more such melee, 6 of its
15 others. DC's readiness or the blessing code.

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
  reprisal hold while a healer comes.
- r44-r45 marks fullest first to the best-covered draggers, Wrath held for Divine Protection (Q12 (a)): kept.
- r49 no cloud is a hazard in the handover: fixed. r50 a bot tank leaves a held phase 1 Guardian: fixed in B and C,
  working in A. r51 Heroism at the 12% crossing (Q13 (a)): kept. r52 a bot tank drops a dragged mark: fixed. r53
  rogues Feint the nova: fixed in C, working in B, not in A. r54 a stager keeps walking through a gaze: fixed.
- r55 a hunter shoots a mark only where its heal misses the pile (`yogg.beaconshot`); the roar's presser keeps Concentration: fixed (4 of 184 silenced).
- r56 saves held until Yogg is under 13%, then chained (Q15 (a)); r58 a dragger before its heal excepted (Q16 (a)):
  kept, with Q19's exception (r60). Cover from 13% A 47, B 84, C 56%.
- r57 portal walk round Death Rays, farthest tentacle first, the Brain's finish by the
  team's pace: fixed (three waves). r58 exit lead 1.0×, poison hold: fixed (1109 exits, 0 charmed, 0 under 0.5 s, min
  0.6).
- r59 a dragger walks its lane once it has taunted, into reach when out of it; bots off on a well drag last; hunters
  drag from the drag spots, shoot at 5.5 s and at their shot's range; marks by `YoggSaronDragPairs`: fixed in A and B,
  working in C; kept.
- r60 melee leave a beacon-healed Guardian under 12%, gazes as before (Q18 (a)); a tank with 2+ Guardians at 70%+ and
  weight 45+ gets one save running before 13%, own button first (Q19 (a)): unread, one window each.
- r61 everyone walks in from 120 yd; casters don't `flee` in the rooms, ranged facing spots off the tentacle; the room
  healer heals a held mate before walking to its station; bench line 50 on the last trip: unread.

**Tried and rejected.**

- r57, simulated: a longer portal spread lead; farthest cluster first in Icecrown. r61: a nova gap of 10 s in the
  handover (a quarter of its kills are DoTs alone, inside the gap).
- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle; a low-mana healer last (r13); melee stepping out of the phase 1 nova; the tanks' area
  damage in the phase 1 hold (r20); hunters Misdirecting fresh Guardians (r27); piles by head count (r35); the heavier
  tank waiting out the lighter one's taunt (r37); a handover walk lead; Feint in the shared table (r53).

**User answers in force.** Direction (2026-11-30): phase 3 in 3 brain room cycles, so there are fewer tentacles there and
more damage on Yogg. Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths. Keepers:
Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians to 30% and keep DoTs on Yogg; a bot tank
taunts a fresh Guardian on a non-tank before a swap while the holder is over 35%; two piles 15 yd apart, fresh Guardians
to the lighter, the swap kept for a tank under 50% (Q7); the ranged take the heavier pile first, to 30%, lowest health
first (Q8 (a)). Q9 (a): the pile work is closed; aim at Yogg's pace to 12% by +150 s, bugs first, a question for a new
tactic. Q10 (a): phase 3 proper pets with no killable leftover attack Yogg. Q11 (b): pets keep killing a Corruptor
however healthy; never move them off it. Q12 (a): a hunter with Deterrence ready claims a mark before a bare paladin or
DK. r46's toggle and r47's form exit stay Yogg-only. Q13 (a): Heroism when Yogg crosses 12%; the 12% line stays. Phase 2: at most one
Crusher at phase 3; brain team melee first, exactly one healer; a finished bot waits at the stage unless a live tentacle
stands within 40 yd; the room healer heals a reprisal-held bot first; the swap deferral covers any Guardian on a raider;
a bot tank breaks Diminish Power once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1
positions from the measured orbits, one navprobed change a round, only when it ranks first. Q3: under 12% the ranged
leave the Guardians for Yogg. Healers hold the melee spot at a known cost. A feral druid drags last. Draggers are
pre-staged. Left alone by choice: Reincarnation onto the stack, late Guardians woken by the back line, the raid working
the next Guardian while a low one waits.

Q14 (no): Thorim stays caged, more than one keeper is not a hard-mode kill. Q15 (a): the tanks' long buttons and the
raid's saves wait until Yogg is under 13%, then chain; Q16 (a): a dragger gets a save before its heal (r59: kept). Q17
(a): exit lead 1.0× of the walk, floor 3 s. For one window each:
Q18 (a): melee stay on Yogg once he is under 12%, gazes as today, the rest of r3's rule untouched. Q19 (a): before 13% a
tank with 2+ Guardians at 70%+ and a pile weight of 45+ gets one save running, its own button first.

**Open questions.** Q20 (Round 61).

## Round 61 (2026-11-30, window 101 on build bbdbd8b0e: round 59, 63 valid pulls; round 60 merged and not pulled, not judged)

**Data.** Both window 101 reports, window 98's, all 123 traces through the reader; scratch over them: who was dead at each
wave and at phase 3, each wave's damage seconds, Reprisal holds, entries and Sanity, every nova and its gap, bars against
each bot's best.

**Deaths (63 pulls).** Guardian melee 665, Shadow Nova 66, Death Ray 19, Dark Volley 16 (one pull), Drain Life 14, Lunatic
Gaze 64164 10 and 64168 6, Sara's Blessing 8, Draining Poison 2, Deafening Roar 2, others 3 or fewer.

**Stop rules.** Not polished: A 16, B 8, C 15 of 20. Not stuck: r57 took the four waves on, these are other causes.

**Verdict on r59: fixed in A and B, working in C, kept.** Failed marks 9 of 599 (20 of 567; wanted under 10), in 2, 2 and 4
pulls (9, 6, 3; wanted under 5, 4, 3), 8 of the 9 at beacon 4. Marks whose dragger lived: 7 of 592 failed (20 of 549).
Hunters 5 of 106 shots (13 of 98; wanted under 5%), their shots reaching 3+ others 12 of 105 (27 of 119), `late` 8 (32),
first walk after the taunt another node's 0 of 555 (66 of 483). Missed: draggers killed before the first tank death 17 of
637 claims (11 of 592; DKs on 70%+ marks 7 of 12). Three-wave pulls without a failed mark: A 13 of 14, B 9 of 13, C 14 of 17.

**What decides: the dead at phase 3** (State), and behind them the four waves.

**The four-wave pulls** (A uld10 twice, uld25 twice, uld19; B uld5, 14, 17, 20, 23, 29; C none; 2 killed). The Brain stood at
30.2, 30.8, 31.6, 32.7, 32.8, 32.8, 33.0, 34.4, 36.1, 36.6 and 41.6 after wave 3. Six of the 11 had a door 5 s or more late
(4-10% of the Brain each), the other five few melee or a low pace (6.9-8.9% per 100 damage seconds against 9.5).

1. **Reprisal holds**: 5 of the 10 doors 4 s or more late had 34-99 s of them (10 s in a wave on time). The room healer
   spent 44% of the time a held mate stood in its reach walking to its station, which moves with every tentacle's death; the walk cut its
   Penance and failed 189 of 530 reprisal heals (uld5 603_5 w3: healer walking +6.6 to +12.8, again +13.9; a warrior held
   at 37% from +14.2 to the door at +30.8).
2. **A ranged trading steps with itself**: the facing walk put it beside its tentacle, `flee` walked it 5 yd off, every
   0.5 s for 9-18 s without a hit (uld19 603_20 w3: the priest's tentacle first hit at +21.7; uld10 603_57 w2; uld8 603_48).
3. **Melee missing from wave 3**: in 5.3-5.6 of nine in these pulls (6.5-7.8). 81 of the 152 left up stood at 50-59 Sanity;
   a trip now costs a median 10-12, 50 or more in 8 of 2810. Dead 22. r57 left the line for the well trips it adds in phase
   3: 9 s a melee, 0.1% of Yogg.
4. **Bots left at the door**: `YoggSaronInPhase1Approach` ended at 90 yd, bots walking back as Sara started (something before
   the pull, not recorded) stood at 103 yd until the handover: eight melee and a tank (uld5 603_53, the 3:28 wipe), six
   (uld25 603_59, four waves).

Kings missing on melee classes (State, shared) and the dead are the rest of B's.

**Built** (Yogg-only; 10 and 25; any Keepers; the same with a player, who only takes a portal or a tentacle).

- Door radius 120 yd. `flee` off below for all but hunters; ranged facing spots 3 yd (hunters 8) off the tentacle.
- The healer station waits while `YoggSaronReprisalHealTarget` answers, and the reprisal heal stops a walk to cast.
- Bench line 50 (60 before) once the Brain is at 60% or less; earlier waves keep 60, or who is sent sits out the last one.
- Reader, tests: `--cycles` `melee left up`, `--brain` `healer on foot` and `flee below`, `--room` `blessings cast after the
  pull`. Left as they are: the hold lines (40 and 70%), the stage wait, the handover's 6 s nova gap (Tried).

pb-check green.

**Next window** (it runs r60 too, which acts in phase 3 only; r61 only before it. Base: window 101's 62 phase 3s).

| | A | B | C |
|---|---|---|---|
| Pulls in four waves (5, 6, 0) | under 3 | under 4 | 0 |
| Melee in wave 3 (6.8, 5.5, 7.4) | 8.0 | 6.7 | 8.3 |
| Reprisal hold seconds a wave (10.9, 13.7, 11.8) | 8 | 10 | 9 |
| `healer on foot` (46, 38, 48%) | 15% | 15% | 15% |
| Pulls with 5+ `flee` trades (3, 2, 0) | 0 | 0 | 0 |
| Pulls with a role's last bot inside after 0:30, or never (`--room`; 1, 1, 0) | 0 | 0 | 0 |

Guards: raiders Insane before phase 3 (0 in 62), melee on a `low` well walk in phase 3 (5.0, 4.0, 6.1 a pull, +1.5 at most),
deaths below to Grim Reprisal or a skull's gaze (6; 4 in window 98), hunters' tentacles unhit. **Back out the bench line** if two raiders go Insane below or
the well walks rise by 2 or more; **the healer's part** if those deaths pass 10.

**Q20.** A pull is mostly won or lost by how many raiders are alive when phase 3 starts. In window 101, 37 of 44 pulls with
nobody dead at that moment were kills, 5 of 18 with somebody dead. Design B has dead raiders there in 9 of 21 pulls, A in 3
of 20, C in 6 of 21. Two changes to the plan would keep more of them:

- (a) **The bear tank battle rezzes.** In B and C one of the two tanks is a bear druid. It can battle rez, but our rule
  keeps a tank in its form, so its Rebirth is never used. In phase 2, when no Guardian or Crusher is on it, it would leave
  its form once, rez a dead raider and go back (about 5 s). A has three druids who rez, C two, B one.
- (b) **The melee stay away from the Guardians after Sara dies.** For 18 s after her death, Yogg is not there yet and a
  killed Guardian counts for nothing. The melee damage dealers still stand with the tanks' Guardians, and every dying
  Guardian's explosion hits them all: 29 melee died that way in window 101 (A 6, B 11, C 12), 17 in window 98. They would
  walk to the ranged group's spot, 25 yd from the tanks, until phase 2 starts. The tanks and the ranged finish the
  Guardians. The cost is 24 s without melee damage on them, and a Guardian that runs after a melee would explode there.
- (c) Both. (d) Neither.

Recommended: (c). Each gives a dead raider back or keeps one alive at little cost, and each has its own count to read.
