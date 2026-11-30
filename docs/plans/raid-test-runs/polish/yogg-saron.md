# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out, doors close 15 s after the pull. Keeper mask Freya only by the user's decision, so every kill counts as the hard mode
chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`), tests `test_botobs.py` and
`tools/nativetest/yogg_*_test.cpp`; rounds 1-59 in `history/yogg-saron.md`. **Pools 7, 8, 13, 14, 15, 26 were re-geared
between windows 95 and 96: out of every comparison with windows up to 95** (48 pulls a window: A 16, B 14, C 18). Traces:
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
  illusion room, then the Brain until Induce Madness; three waves need 23.3% each. Since r57 and r58 the portal
  entries average 0.9 s (2.9), doors open at +18 to +25 s, the team leaves with 4.4 s: 47 of 60 pulls reached phase 3
  in 3 waves (window 98; 10 of 120 before), at a median 6:58. A 4th wave opens phase 3 with 1.0 Crushers and 1.3
  Corruptors against 0.7 and 0.7 (3 of 11 killed, against 28 of 47).
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one spawns
  every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a tank
  taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians to 30%
  (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58% on Yogg,
  25-30% on beacon-healed Guardians (the user's choice; since r60 only to 12%), 6-8% in gazes. Shadow Beacon every 45 s (+45, ~91, ~137,
  ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at the heal
  resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s.
- **Failed marks and the clock decide the pull** (window 98, the 47 three-wave pulls). A mark whose heal reaches 3+
  other Guardians under 90% before the first tank death (20 of 567 marks): 3 of 13 pulls killed, 25 of 34 without.
  Crossing 12% by +150 s: 24 of 29, later 4 of 16, never 0 of 2. Both right 21 of 23; crossed in time with a failed
  mark 3 of 6; late without one 4 of 10. Nothing else splits kills from wipes: tentacles at phase 3 the same, Yogg at
  +60 s 22.4% against 22.8, raiders killed by a fresh Guardian 0.3 against 0.5.
- Before 12% Yogg falls 0.13%/s, after 0.20%/s. A beacon's three healed Guardians take 2.5M of raid damage in their 20
  s for 0.9M off their health. From 12% to the first tank death (52 crossings) the melee spend 88% of a heal's 20 s on
  Guardians: Yogg falls 0.168%/s there, 0.245 outside, 0.124 in gazes; tanks hold weight 98, 84 and 90 in all.
- 35 of those 52 lose a tank after 12%, at a median +36 s and Yogg 4.7%: 19 under 20 s after a heal, 6 at 20-30 s, 10 later.

**Compositions** (window 98, build b59b5c059, r57 and r58, two pulls a pool; none meets the done rule).

| Design | Kills | Without the six (91, 93) | In 3 waves | Three-wave pulls killed | 12% by +150 s | Pulls with a failed mark |
|---|---|---|---|---|---|---|
| A | 11 of 20 | 9 of 16 (6, 9) | 16 of 20 | 10 of 16 | 13, 9 killed | 9, 1 killed |
| B | 6 of 20 | 5 of 14 (6, 7) | 12, 1 reset | 5 of 12 | 3, 3 killed | 6, 0 killed |
| C | 14 of 20 | 12 of 18 (11, 8) | 19 of 20 | 13 of 19 | 16, 14 killed | 3, 2 killed |

A's three-wave pulls: 9 of 9 killed with no failed mark, 1 of 7 with one. B crosses 12% at a median +158 s (A 145, C
146), its bots hitting Yogg as hard as A's (melee 46k/s and 45; C's 10 melee 53), pets not measured. Five of B's 18
phase 3s lost the prot warrior at +59 to +123 s with saves in hand (Q19).

**Open failures, ranked (window 98).**

1. Failed marks: 20 of 567, in 18 pulls, 3 killed (r59). Hunters 13 of 98, draggers killed, late takeovers.
2. Yogg's pace to 12% (B) and under it (r60, Q18).
3. Tanks dying before 13% with saves held, B's warrior above all (r60, Q19).
4. The end: first tank death at Yogg 5% (median), nothing left, after beacon 3's or 4's heal.
5. Shadow Nova (57 deaths in 60 pulls).

Leads (questions if picked): a paladin's or DK's drag taunt as late as a hunter's shot (bare draggers die on 40%+ marks: 19
of 34 at 70%+); a handed-on mark taunted from the pile; a hold lost after its taunt (13 in 180 pulls); the Brain hold's
5.5 s exit; rogues' 3 s poisons in combat; half the melee leave phase 3 for a Sanity Well (9 s a melee); a Crusher's cone on
the melee stack at the first wave (uld8 603_7, 8 dead); uld17 603_16 reset at 7:19 with 25 alive, cause unknown; a
health-gated nova gap; mark kicks too slow for the hunter's run; B's bear never battle rezzes.

**Shared code, not Yogg's.** Kings missing on rogues, warriors or DKs in some pulls, paladins still blessing in combat
at +25 s.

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
- r55 a hunter shoots a mark only where its heal misses the pile (`yogg.beaconshot`): the waiting shot at its range
  (`late`) failed 25 of 58 and is dropped (r59); the roar's presser keeps Concentration: fixed (4 of 184 silenced).
- r56 saves held until Yogg is under 13%, then chained (Q15 (a)); r58 a dragger before its heal excepted (Q16 (a)):
  kept, with Q19's exception (r60). Draggers killed before the first tank death 11 of 592 claims (54 of 1220), 3 of the 29 saved;
  cover from 13% A 47, B 84, C 56%.
- r57 portal walk round Death Rays, farthest tentacle first (the user's yes, 2026-11-30), the Brain's finish by the
  team's pace: fixed (three waves). r58 exit lead 1.0×, poison hold: fixed (1109 exits, 0 charmed, 0 under 0.5 s, min
  0.6).
- r59 a dragger walks its lane once it has taunted, into reach when out of it; bots off on a well drag last; hunters
  drag from the drag spots, shoot at 5.5 s and at their shot's range; marks by `YoggSaronDragPairs`: unread.
- r60 melee leave a beacon-healed Guardian under 12%, gazes as before (Q18 (a)); a tank with 2+ Guardians at 70%+ and
  weight 45+ gets one save running before 13%, own button first (Q19 (a)): unread, one window each.

**Tried and rejected.**

- r57, simulated: a longer portal spread lead; farthest cluster first in Icecrown; the bench line 60 to 50 Sanity.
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
the next Guardian while a low one waits. Q5, Q6 dropped unless a window shows them anew.

Q14 (no): Thorim stays caged, more than one keeper is not a hard-mode kill. Q15 (a): the tanks' long buttons and the
raid's saves wait until Yogg is under 13%, then chain; Q16 (a): a dragger gets a save before its heal (r59: kept). Q17
(a): exit lead 1.0× of the walk, floor 3 s (the 5 s one went with 2× on 2026-10-07). Both 2026-11-30, for one window:
Q18 (a): melee stay on Yogg once he is under 12%, gazes as today, the rest of r3's rule untouched. Q19 (a): before 13% a
tank with 2+ Guardians at 70%+ and a pile weight of 45+ gets one save running, its own button first.

**Open questions.** None.

## Round 60 (2026-11-30, builds the user's answers to Q18 and Q19; round 59 is merged and not pulled, so not judged)

**Data.** No new pulls. Both window 98 reports and its 60 traces (build b59b5c059: 58 phase 3s, 52 crossings of 12%),
read through this round's reader sections; scratch replays of Q19's presses on their piles.

**Stop rules.** Not polished (A 11, B 6, C 14 of 20), not stuck. **Verdict on r59: none yet.** Its table and guards are in
the history file's round 59 and are read on the same window: pulls with a failed mark A 9, B 6, C 3 of 20 → under 5, 4, 3;
under 10 failed marks in 60 pulls; hunters failing under 5%.

**Built** (Yogg-only; 10 and 25; any Keepers but Thorim, as the rules they change; a player in the raid changes nothing).

- **Q18 (a)** (`IsAllowedTarget`): for phase 3 melee dps a beacon-healed Guardian counts only while Yogg is over 12% or
  gazes. Tanks never pick by this rule; the warrior's Mortal Strike on a healed Guardian (one global, the user's) stays.
  `yogg.meleeburn` `yogg` / `free`.
- **Q19 (a)** (`YoggSaronSaveTurn` need `danger`, native test): before 13%, 2+ Guardians at 70%+ within 8 yd and
  `YoggSaronPileWeight` 450+ (it counts tenths) run 13%'s chain: one at a time, own first, then the raid's. Class rules
  stay held; a human tank is called for his own button and gets the raid's saves; with both, `danger` outranks a failed
  drag's `healed`, so the save no longer waits for 50%. The chain's hands are quick enough: from its turn, own presses a
  median 0.02 s, raid saves 0.2 s (window 98).
- Reader, tests: `--burnmelee` (Q18); `--saves` `before it`, `cooling at it`, reason `tank in danger`, and on each death
  line `spent in danger` and the time since a heal (Q19).

**What the base says they are worth**, less than the questions did:

- Q18: the melee's dealt column counts cleave, so the 1.9M a pull aimed at healed Guardians is not 3.4% of Yogg. He falls
  0.168%/s in a heal's 20 s and 0.245 outside: +0.077 over 14.1 s a pull is **1.1% of Yogg by the first tank death**.
  Wipes past 12% ended at 2% or less in B 3 and C 1 (A's nearest 2.8).
- Q19, replayed: 2.0 saves a pull, a danger second covered 26% → 86%. The first tank lost before 13% had one running in
  **B 4 of 5, A 0 of 4** (it ran out, or no danger showed), C loses none. The end pays: the replayed chain's cover from 13% drops A
  16, B 9, C 18 points.

**How the two stay apart.** Q19 acts only over 13%, Q18 only under 12%, so each has figures the other cannot move: before
13% everything is Q19's (or r59's); in `--burnmelee` the `heal` row's targets, Yogg's %/s and the weight on the tanks
are Q18's, as no save changes them. They meet only in the tank deaths from 12% to the end, split by the death line of
`--saves`: `spent in danger` with `running none` is Q19's, any other within 30 s of a heal is Q18's, the rest neither's.
r59 is kept out by reading both in pulls without a failed mark as well. The ten base phase 3s with no replayed press (A 5,
B 1, C 4; 9 killed) are easy pulls, no control.

**Next window** (base: all 60 pulls of window 98; `--burnmelee`, `--saves`).

| | A | B | C |
|---|---|---|---|
| Q18: melee on Guardians in the `heal` row (89, 89, 87%) | under 10% | under 10% | under 10% |
| Yogg's fall there (0.178, 0.165, 0.161%/s) | 0.25 | 0.23 | 0.24 |
| Weight on the tanks there (98, 107, 94; +17% at most) | under 115 | under 125 | under 110 |
| Pulls losing a tank from 12% to the end (11 of 17, 13 of 15, 11 of 20) | as now | as now | as now |
| Yogg at that first death (4.7, 4.5, 5.6%) | 3.7 | 3.5 | 4.5 |
| Q19: danger seconds with a save running (24, 32, 28%) | 70% | 90% | 85% |
| Saves spent in danger a phase 3 (none) | 2.0 | 2.2 | 2.0 |
| First tank lost before 13% (4 of 20, 5 of 18, 0 of 20) | 3-4 | 1-2 | 0 |
| Cooling at 13% (0.9, 1.3, 1.7) | 2.7 | 3.1 | 3.7 |
| Cover from 13% (47, 84, 56%) | 31+ | 75+ | 38+ |

Kills from r60 alone: Q18 one or two in B, one in C; Q19 two or three in B, none in A or C. A hangs on r59.

**Back out Q18** if the `heal` row gains under half (under 0.21%/s over all three designs), or if its tank deaths eat it:
Yogg at the first tank death from 12% (Q19's deaths left out) is not lower than 4.7% at the median while the crossings
losing a tank there rise above 35 of 52, or the first death comes before +30 s (+36). Its gain in Yogg's health is the
`heal` row's %/s over 0.168 times its seconds, per pull.

**Back out Q19** if B still loses its first tank before 13% in 3 or more of 18, or over 3 saves a phase 3 go in danger, or
the deaths it causes (from 12%, `spent in danger`, `running none`) outnumber the first tanks it keeps (9 of 58 lost before
13% now), or the cover from 13% ends under A 25, B 70, C 32%. If B gains and A or C pay, the step in between is a
question: the tank's own buttons only (replayed: danger covered A 49, B 84, C 68%; the end pays 7, 5, 12 points; B's
gain is mostly its warrior's Shield Wall and Last Stand).

**Not touched.** r59; before 12% melee still take healed Guardians. No bug besides showed in what these two rules read.
