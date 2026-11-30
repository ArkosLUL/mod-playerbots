# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out, doors close 15 s after the pull. Keeper mask Freya only by the user's decision, so every kill counts as the hard mode
chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`), tests `test_botobs.py` and
`tools/nativetest/yogg_*_test.cpp`; rounds 1-58 in `history/yogg-saron.md`. **Pools 7, 8, 13, 14, 15, 26 were re-geared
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
  25-30% on beacon-healed Guardians (the user's choice), 6-8% in gazes. Shadow Beacon every 45 s (+45, ~91, ~137,
  ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at the heal
  resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s.
- **Failed marks and the clock decide the pull** (window 98, the 47 three-wave pulls). A mark whose heal reaches 3+
  other Guardians under 90% before the first tank death (20 of 567 marks): 3 of 13 pulls killed, 25 of 34 without.
  Crossing 12% by +150 s: 24 of 29, later 4 of 16, never 0 of 2. Both right 21 of 23; crossed in time with a failed
  mark 3 of 6; late without one 4 of 10. Nothing else splits kills from wipes: tentacles at phase 3 the same, Yogg at
  +60 s 22.4% against 22.8, raiders killed by a fresh Guardian 0.3 against 0.5.
- Before 12% Yogg falls 0.13%/s, after 0.20%/s. A beacon's three healed Guardians take 2.5M of raid damage in their 20
  s for 0.9M off their health; after 12% melee put 1.9M of their 2.7M in those 20 s there (Q18).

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
2. Yogg's pace to 12% (B) and under it: Q18.
3. Tanks dying before 13% with saves held, B's warrior above all: Q19.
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
  kept, but for Q19. Draggers killed before the first tank death 11 of 592 claims (54 of 1220), 3 of the 29 saved;
  cover from 13% A 47, B 84, C 56%.
- r57 portal walk round Death Rays, farthest tentacle first (the user's yes, 2026-11-30), the Brain's finish by the
  team's pace: fixed (three waves). r58 exit lead 1.0×, poison hold: fixed (1109 exits, 0 charmed, 0 under 0.5 s, min
  0.6).
- r59 a dragger walks its lane as soon as it has taunted and walks into reach when out of it; bots off on a well drag
  last; hunters drag from the drag spots, shoot at 5.5 s and at their shot's range; marks by `YoggSaronDragPairs`:
  unread.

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
(a): exit lead 1.0× of the walk, floor 3 s (the 5 s one went with 2× on 2026-10-07).

**Open questions.**

- **Q18: should the melee stay on Yogg once he is under 12%?** The ranged then leave the Guardians for him (Q3); melee
  still leave him for each Guardian a beacon has just healed. In a heal's 20 s they deal 1.9M there and 0.3M to Yogg,
  most of it healed back: 2-4% of Yogg a pull until the first tank death, and 8 of the 21 wipes past 12% ended with
  less left. The cost: 10-17% more on the tanks in those seconds. (a) Melee stay on Yogg under 12%, gazes as today.
  (b) Before 12% too, a healed Guardian left alone for its 20 s heal (1.6M a beacon saved, 12% up to 40 s sooner, but
  20 tank deaths before 12% against 11 by the replayed weights; your r3 no). (c) Keep it. Recommended: (a), for one
  window.
- **Q19: should a tank in danger before 13% get one of the saves held for the end?** They wait until Yogg is under
  13%, unless a tank is under 25% or a failed drag healed its pile, but a tank dies from full in 2.5 s. 9 of 58 pulls
  lost their first tank before 13%, 6 with saves ready, 5 of those B's warrior (4 wiped). (a) Before 13% a tank with
  2+ Guardians at 70%+ and a pile weight of 45+ gets one save running, its own button first: 2.4 times a pull. (b)
  Keep it. (c) Drop the hold. Recommended: (a), for one window: B has cover to spare at the end (84%), A (47%) and C
  (56%) are watched.

## Round 59 (2026-11-30, window 98 on build b59b5c059: rounds 57 and 58 together, 60 valid pulls)

**Data.** Both window 98 reports, the 60 traces with `--cycles`, `--brain`, `--phase3`, `--burn`, `--saves`; scratch
over windows 91, 93 and 98 (180 pulls): every mark's holder, walk and Drain Life to its heal, the walk booked after
each drag taunt, hunter shots, dragger deaths, pile weight against tank deaths, what hit the healed Guardians.

**Deaths (60 pulls).** Guardian melee 949, Shadow Nova 57, Squeeze 11, Drain Life 10, Crush 9 (8 in one pull), Lunatic
Gaze 64164 8, Death Ray 7, Curse of Doom 4, Draining Poison 4, Brain Link 5, others 3 or fewer each.

**Stop rules.** Not polished (A 11, B 6, C 14 of 20). Not stuck: failed drags were picked before for other causes.

**Verdict on r57: fixed in A and C, working in B.** Entries mean A 0.9, B 1.0, C 0.8 s (2.9), last 4.5, 4.5, 4.3 s
(10); doors Stormwind 20.3, 21.9, 19.1, Chamber 22.8, 24.5, 21.6, Icecrown 19.6, 19.6, 18.1; three waves in 16, 12 and
19 of 20 (the rest four; B one five, one reset). Guards: 7 Death Ray deaths in 60 pulls (23 in 120), none charmed.

**Verdict on r58.** Exit lead 1.0×: fixed, kept: left 4.4 s, surfacing 1.4 (p10 1.0-1.1), 1109 exits, 0 charmed, 0
under 0.5 s; the closest 0.6 (uld1, whose four-wave pull has most of the 24 under 1 s). Dragger saves: 11, 9 and 9 of
them, 3 of those 29 raiders killed; draggers killed to the heal 5.0, 5.9, 5.9%, before the first tank death 11 of 592
claims (54 of 1220 before). Cover from 13% A 47 (floor 45), B 84 (75), C 56 (60): C misses by 4 points, its 9 dragger
saves being worth at most 8, but C lost no tank before 13% and kills 14 of 20, so they stay. Wipes at 5% or less 13 of 60,
as before. **Q16: kept**; what is left of it is Q19.

**The clock on three-wave pulls**: State. It still holds (24 of 29 against 4 of 18), and a failed mark splits what it
leaves.

**Picked: marks left in the pile, four bugs and one tuning.** 20 of 567 marks before the first tank death healed 3+
other Guardians under 90% (w91 26 of 544, w93 27 of 582); 18 pulls, 3 killed. A lost 6 of its 6 three-wave wipes to
one.

1. **The dragger walked back to the melee spot after its taunt** (`YoggSaronBeaconDragAction`): the mark's victim
   changes a tick later, or at a Drain Life's end, and until then the action cast again, failed, and fell through to
   the phase 3 positioning, a booked 3 s walk. 200 of 1512 taunts, 135 into a Drain Life. uld24 603_21 b3: Dark
   Command +144.1, positioning +144.3, lane walk refused (`wait`) to +147.1, 11 yd short at the heal, 6 healed.
2. **Nobody out of reach walks in, and bots on a well trip were staged.** uld26 603_25 b3: the paladin's 4.7 s well
   walk held its stage walk, it claimed 48 yd from the mark and traded steps between the well and `reach melee` for 9
   s, 10 healed.
3. **Hunter spots 26 yd from the piles**, set for one pile at the melee spot (r35 split it): 27 of 56 arrived north
   and south marks reached the pile's edge, 7 of them 3+; paladins and DKs on the drag spots 14 and 3 of 790.
4. **A hunter at its shot's range waited for the last moment.** With its lane beyond it, the shot stood held to 3.9 s
   left (`late`) though it could get no better: 25 of 58 such shots failed. uld10 603_10, uld13 603_17, uld7 603_155.
5. **Pairing** (tuning): the covered ranked alike, a covered DK had a 70%+ mark in 57 of 73 cases where a covered
   paladin or hunter had a lower one (killed 23 of 76, 1 of 19, 0 of 17), and hunters got the far pile's mark (35+ yd:
   17 of 51 failed).

**Built** (Yogg-only; 10 and 25; no Thorim, as all beacon work; only bots claim marks, so a player changes nothing).

- The taunt sent, the dragger walks its lane at once; out of reach it walks to the lane's stage spot (`reach`); lane
  and stage walks take over booked ones; a bot over 30 yd from the melee spot and not staged comes last.
- Hunters drag from the drag spots (355 casts from the melee spot at units there show the sight), shoot at 5.5 s left
  (the taunt still covers the heal), at their shot's range at once (`lane`), and walk on as soon as it flew.
- `YoggSaronDragPairs` (pure, native test): fullest mark first to the best cover, hunter before paladin before DK, a
  hunter only where its shot reaches from its lane. The first hunter of three stagers takes north-east.

Replayed: arrived hunters' shots with 3+ healed 31 of 158 to 9; expected dragger deaths 45 to 26. Not reached: claims
handed on in the last 4 s (dead dragger, missed taunt), marks whose dragger died with nobody left (15 in 180 pulls).
Reader: `--phase3` `failed marks`, `first walk after a drag taunt`, tests. pb-check green (59 TUs).

**Next window** (all 60 pulls of 98 are the base; `--phase3`).

| | A | B | C |
|---|---|---|---|
| Pulls with a failed mark (9, 6, 3 of 20) | under 5 | under 4 | under 3 |
| Three-wave pulls killed without one (9 of 9, 5 of 9, 11 of 16) | as now | as now | as now |

`failed marks` under 10 in 60 pulls; `first walk after a drag taunt` `another node's` near 0 (66 of 484);
`yogg.beaconshot` `late` only on handed-on claims; hunters failing under 5% (13 of 98); draggers killed before the
first tank death under 11. Guards: hunters killed before the heal (1 of 99), no dragger walking off a mark that stays
in the pile for a whole Drain Life, stagers' distance at the mark.
