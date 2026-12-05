# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the user's decision, so
every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`), tests `test_botobs.py` and
`tools/nativetest/yogg_*_test.cpp`; rounds 1-61 in `history/yogg-saron.md`. **Pools 7, 8, 13, 14, 15, 26 were re-geared
between windows 95 and 96: out of every comparison with windows up to 95**. Traces:
pet guids carry tag 2 (`guid >> 32`), guardians and totems 1; `dmg` rows are damage on the roster only, so who hit a
creature reads off the snapshot targets; creature auras are not recorded.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader; the
  code still holds 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto the stack (6.5 yd), melee stand in it
  and eat every nova (75-95% of a bar, median 15.6k, tail 25k), the back line holds 21.5 yd. Sara needs ~11 deaths
  inside 15 yd. A nova gap (6 s), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back
  space the novas. Rogues (Feint since r53) and the enhancement shaman die from full.
- **Handover** (Sara's death to the ring, 18 s). The tanks take the Guardians (2.1 alive) to the anchor (21.5 yd, bearing
  109°), the melee the ranged spot (r62); two die in it (+4 to +8 s, +13 to +18 s), 0.4-0.7 after. The ranged deal 65%
  of it, melee 30. Clouds lose their auras at +4 s (r49).
- **Phase 2** (265-345 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness; three waves need 23.3% each. Window 103: 55 of 63 phase 3s in 3
  waves (36 killed), 8 in 4 (5 killed); window 101: 51 of 62 (40), 11 (2). The door opens at +18 to +25 s (+0.7 s for
  each melee a ranged replaces, +0.11 s per second of Reprisal hold, +1.1 s per second of mean entry), the walk to the
  Brain takes 10.7 s, the team leaves with 4.4 s. A melee more in wave 3 is worth ~1.9% of the Brain. A trip costs a
  median 10-12 Sanity, p99 36-40.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one spawns
  every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a tank
  taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians to 30%
  (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58% on Yogg,
  25-30% on beacon-healed Guardians (the user's choice; since r60 only to 12%), 6-8% in gazes.
  Shadow Beacon (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at the heal
  resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s.
- **Raiders dead when phase 3 opens decide the pull**: killed with nobody dead 37 of 44 (101), 39 of 54 (103), with
  somebody 5 of 18, 2 of 9. Pulls with bodies: B 9 and 6 of 21 (23, 7 bodies), A 3 and 1, C 6 and 2. Melee killed by a
  nova in the handover 29 and 24 (A 6, 9; B 11, 7; C 12, 8), 37 of them rezzed before phase 3. A bear tank had a body
  in reach with nothing on it in B 14 and 10, C 10 and 6 pulls.
- **The end** (103): three waves, nobody dead and no failed mark: 34 of 42 killed (101: 33 of 36); A 15 of 15, B 7 of
  10, C 12 of 17. 12% by +150 s: 30 of 39 three-wave pulls (29 of 31), later 6 of 15 (11 of 18).
- Before 12% Yogg falls 0.13%/s, after 0.25 (0.27 in a heal's 20 s since r60, 0.14 in gazes). The tanks hold weight 98
  in a heal, 84 outside. 31 of 61 crossings lose a tank from 12%, at +31 s and Yogg 5.7% (25 of 53, +47 s, 3.2% in 101).

**Compositions** (window 103, build a0cdbd3fe, r60; kills over the first two pulls a pool; 101 in brackets). A meets the
done rule.

| Design | Kills | Without the six | In 3 waves | Killed in 3, in 4 | Killed with nobody dead, with bodies | 12% by +150 s | Failed marks |
|---|---|---|---|---|---|---|---|
| A | 16 of 20 (16) | 12 of 16 (12) | 18 of 21 | 15 of 18, 2 of 3 | 17 of 20, 0 of 1 | 14 of 17 | 3 pulls, 0 killed |
| B | 10 of 20 (8) | 9 of 14 (6) | 18 of 21 | 9 of 18, 1 of 3 | 9 of 15, 1 of 6 | 5 of 7 | 6 pulls, 2 killed |
| C | 13 of 20 (15) | 11 of 18 (14) | 19 of 21 | 12 of 19, 2 of 2 | 13 of 19, 1 of 2 | 12 of 16 | 1 pull, 0 killed |

22 wipes: B with bodies 5, late to 12% 4, failed marks 3 of its other 6; A failed marks 3 of 4; C nobody dead 6 of 7.

**Open failures, ranked (window 103).**

1. The end: tanks lost from 12%, C's six (Q18 stays, Q19 out since r62); B's pace to 12% (+161 s).
2. Raiders dead when phase 3 opens (r62, Q20).
3. Failed marks: 12 of 603, in 10 pulls, 2 killed; 5 by hunters, 3 of those 41-52 yd off their lane.
4. Four waves: A 3, B 3, C 2 (r61).

Leads (questions if picked): a tank under Sara's Fervor runs with its Guardians (54 in 125 pulls, none died); a paladin's
or DK's drag taunt as late as a hunter's shot (bare draggers die on 40%+ marks: 19 of 34 at 70%+); a handed-on mark
taunted from the pile; a hold lost after its taunt (13 in 180 pulls); a Crusher's cone on the melee stack at the first
wave (uld8 603_7, 8 dead); uld17 603_16 reset at 7:19 with 25 alive, cause unknown; a health-gated nova gap (DoTs alone
take 2%/s off a held Guardian); Reprisal holds resuming under 70%.

**Shared code, not Yogg's.** Window 101 pulled before the paladins were done (44 of 63 bless after the pull): B 35%, C
21%, A 10% of the melee fought phase 1 without Kings. DC's readiness or the blessing code.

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
  kept. Cover from 13% A 47, B 84, C 56% (A 47, B 76, C 68 with Q19).
- r57 portal walk round Death Rays, farthest tentacle first, the Brain's finish by the
  team's pace: fixed (three waves). r58 exit lead 1.0×, poison hold: fixed (1109 exits, 0 charmed, 0 under 0.5 s, min
  0.6).
- r59 a dragger walks its lane once it has taunted, into reach when out of it; bots off on a well drag last; hunters
  drag from the drag spots, shoot at 5.5 s and at their shot's range; marks by `YoggSaronDragPairs`: fixed in A and B,
  working in C; kept.
- r60 melee leave a beacon-healed Guardian under 12%, gazes as before (Q18 (a)): kept (heal row 0.27%/s). Its save before
  13% for a tank in danger (Q19 (a)): out in r62 (Tried).
- r61 everyone walks in from 120 yd; casters don't `flee` in the rooms, ranged facing spots off the tentacle; the room
  healer heals a held mate before walking to its station; bench line 50 on the last trip: unread (its table and
  back-outs: the history's round 61).
- r62 Q20 (c): melee at the ranged spot in the handover, a bear tank's one Rebirth in phase 2; a Fervor tank's handover
  run ends off the ranged spot: unread.

**Tried and rejected.**

- r60's Q19, one window: saves for a tank in danger before 13% kept no tank (round 62); own buttons only would not help.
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
(a): exit lead 1.0× of the walk, floor 3 s. Q18 (a): melee stay on Yogg once he is under 12%, gazes as today, the rest
of r3's rule untouched (read: kept). Q20 (c), both (2026-11-30): (a) in phase 2 the bear tank leaves its form once to
battle rez when no Guardian or Crusher is on it; (b) the melee stand at the ranged spot from Sara's death until phase 2
starts, target rules unchanged, the tanks and ranged finish the Guardians.

**Open questions.** None.

## Round 62 (2026-11-30, window 103 on build a0cdbd3fe: round 60, 63 valid pulls; round 61 merged and not pulled, not judged)

**Data.** Both window 103 reports, window 101's and 98's, all 186 traces through `--saves`, `--burnmelee`, `--burn`,
`--phase3`, `--cycles`, `--rez`; scratch over 101 and 103: every Guardian from Sara's death on, its victim and where it
died, the roster's damage in that window, each body to phase 3 against the bear's free seconds, Fervor on tanks.

**Deaths (63 pulls).** Guardian melee 792, Shadow Nova 64, Sara's Blessing 5, Death Ray 5, Lunatic Gaze 64164 5, 64168 3,
Drain Life 2, Brain Link 2, Squeeze 2, others 1.

**Stop rules.** Not polished: A 16, B 10, C 13 of 20. Not stuck.

**Verdict on Q18: stays** (no back-out met). Read in pulls without a failed mark too: 0.271%/s, first deaths +32.6 s.

| | A | B | C | back-out |
|---|---|---|---|---|
| Melee on Guardians in a heal (89, 89, 87%) | 1 | 1 | 1 | |
| Yogg's fall there (0.178, 0.165, 0.161%/s) | 0.268 | 0.261 | 0.271 | under 0.21: no |
| Weight on the tanks there (98, 107, 94) | 99 | 96 | 97 | |
| Crossings losing a tank (11 of 17, 13 of 15, 11 of 20) | 7 of 21 | 14 of 19 | 10 of 21 | over 35 of 52: no, 31 of 61 |
| First death without Q19's: after 12% (33, 36, 42 s) | 40 (3) | 33 (7) | 29 (3) | before +30 s: no, 32.6 |
| Yogg then (4.7, 4.5, 5.6%) | 3.0 | 4.9 | 5.7 | 4.9, over 4.7, so it only counts with one of the two above |

Worth 1.3% of Yogg a pull (1.1 expected). It stands 2.6 s from its line: if the first tank still dies before +30 s with Q19
out, it is a question. Window 101, without it, reads +47 s and 3.2%.

**Verdict on Q19: out** (two of its four back-outs met).

| | A | B | C | back-out |
|---|---|---|---|---|
| First tank lost before 13% (98: 4 of 20, 5 of 18, 0 of 20; 101: 1, 9, 1) | 0 of 21 | 4 of 21 | 2 of 21 | B 3 of 18: met |
| Saves in danger a phase 3 | 1.0 | 2.5 | 1.7 | over 3: no |
| First deaths from 12% bare with one spent | 4 | 7 | 7 | 18 against 4-5 first tanks kept: met |
| Danger seconds under a save (24, 32, 28%) | 65 | 78 | 79 | |
| Cover from 13% (47, 84, 56%) | 47 | 76 | 68 | under 25, 70, 32: no |

B's fewer losses before 13% are its fewer bodies (7, 23 in 101): with nobody dead 2 of 15 against 2 of 12, all designs 4 of
54 against 7 of 84. Pulls with 3+ danger presses: 5 of 17 killed, with none 17 of 19. Own buttons only would not help: 14
of the 18 had one spent. C paid: 12 of 17 clean pulls killed against 12 of 13. No question.

**Built** (Yogg-only; 10 and 25; any Keepers; the same with a player, who only counts as a raider to rez or a tank to
leave to the tanks' rules).

- Q19's code out (r58's and r59's rules as before).
- **Q20 (b)**: from Sara's death to 6 s past the ring a melee's walk goes to the ranged spot (25.0 yd from the tanks, 21.5
  from the stack, the walk 3 s, the first nova at +3.6 s or later); it drops a booked walk. Chased (a Guardian on it
  within 20 yd): to the tanks' anchor until a tank has it (taunts reach 30 yd). On the band it dodges a low loose
  Guardian like the back line. Back: released as before 6 s past the ring; the chord to the anchor clears the ring.
- **Q20 (a)**: `YoggSaronTankRebirthCorpse`, `ACTION_RAID + 0.5`. Free: no Guardian or Crusher has it as victim, none
  within 11 yd; it can pay Rebirth and the form. First a tank, then a healer, melee, ranged; nearest. Two bears: one out
  of form at a time, the second goes on to the next body. A feral in the raid keeps r47's rule; a rez on the way is
  skipped by both. 2 s cast, then Dire Bear Form at `ACTION_RAID + 4.5`; a cut cast again after 15 s, three tries a
  pull (review: they had counted per instance).
- **Bug**: all 4 of 239 handover novas within 17 yd of the ranged spot went off behind a tank running with Sara's Fervor
  (uld20 603_20, uld29 603_31, uld4 603_1: 23 back-line hits); its run in the window now ends 25 yd off the spot, and
  (review) so does a chased melee's, which r62 sends to the anchor.
- Reader, tests: `--phases` `novas on the melee`, `Guardians on a melee`, tanks and melee against their own spots;
  `--rez` `bear tank`. `yogg.handover` `away` / `lead`, `yogg.tankrez`.

pb-check green.

**Next window** (r61 and r62 together; r61's own figures are in its table. Base: 101 and 103, 21 pulls each).

| | A | B | C |
|---|---|---|---|
| Pulls with bodies at phase 3 (3 and 1, 9 and 6, 6 and 2) | 2 | 4 | 2 |
| Bodies (6 and 1, 23 and 7, 8 and 2) | 2 | 7 | 3 |
| (b) Melee killed by novas to the ring, the reader's `to the ring` (base 6 and 9, 11 and 7, 12 and 8 counts Sara's own nova too, about 7 and 5 a window, out of reach) | 1 | 1 | 1 |
| (b) Melee at the ring from the ranged spot, median | under 3 yd | under 3 yd | under 3 yd |
| (b) Guardians alive at the ring (0.6 and 0.2, 0.4 and 0.2, 0.9 each) | 1.0 | 0.9 | 1.4 |
| (a) Pulls with a bear Rebirth (none; a chance in -, 14 and 10, 10 and 6, handover dead among them) | - | 4 | 2 |
| (a) Out of form per Rebirth | - | 3 s | 3 s |
| Kills | 16 | 12 | 14 |

Simulated on 101 and 103 with both, bodies left: B 12 and 2, C 4 and 1, A 5 and 1, without the Rebirths the handover's dead
no longer cost (A 10, B 12, C 15).

**Back out (b)** if 13 or more melee die to novas from Sara's death to the ring (24, 29), the back line loses 4 or more in
that window (0, 2), a bot tank dies in it or within 15 s of the ring twice (0), or leftovers after the ring kill 5 melee (0).
**Back out (a)** if a bear dies within 10 s of leaving its form twice, is out of it a median over 5 s, or a Rebirth comes
in under half the pulls whose `--rez` line reads 10 s or more. Guards: `--forms` time out of form in phases 1 and 3 (0),
Dark Volley hits in the window (0), the first wave's entries, first tank deaths from 12% (Q18).
