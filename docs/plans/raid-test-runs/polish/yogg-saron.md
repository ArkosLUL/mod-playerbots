# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the
user's decision, so every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`),
tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-64 in `history/yogg-saron.md`. **Pools 7, 8,
13, 14, 15, 26 were re-geared between windows 95 and 96: out of every comparison with windows up to 95**. Traces: pet
guids carry tag 2 (`guid >> 32`), guardians and totems 1; `dmg` rows are damage on the roster only, so who hit a
creature reads off the snapshot targets and the `cast` rows; creature auras are not recorded.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader; the
  code still holds 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto the stack (6.5 yd), melee stand in it
  and eat every nova (75-95% of a bar, median 15.6k, tail 25k), the back line holds 21.5 yd. Sara needs ~11 deaths
  inside 15 yd. A nova gap (6 s), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back
  space the novas. Rogues (Feint since r53) and the enhancement shaman die from full.
- **Handover** (Sara's death to the ring, 18 s). The tanks take the Guardians (2.1 alive) to the anchor (21.5 yd,
  bearing 109°) and finish them with the ranged; the melee wait at the ranged spot (r62). Novas there kill 0-2 melee a
  design a window, Sara's own nova 2-4 out of reach; 1.1-1.9 Guardians reach the ring; clouds lose auras at +4 s.
- **Phase 2** (265-356 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness; three waves need 23.3% each. Four waves in 108: A 3, B 2, C 1 of
  20 (107: 4, 5, 2). The door opens at +18 to +25 s (+0.7 s for each melee a ranged replaces, +0.11 s per second of
  Reprisal hold, +1.1 s per second of mean entry), the walk to the Brain takes 10.7 s, the team leaves with 4.4 s. A
  melee more in wave 3 is worth ~1.9% of the Brain. A trip costs a median 10-12 Sanity, p99 36-40. A Brain Link pair
  that goes below together keeps its link (only a 10 yd vertical gap breaks it): 2 Sanity a second each past 20 yd.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one spawns
  every 10 s 38-48 yd from Yogg (the ranged spot is 39 yd out), rooted 4 s unless hit, then goes to the roster's first
  melee, or on heal threat to a healer at the melee spot, unless a tank taunts it first; a hit inside the 4 s wakes it
  onto the hitter (r64). A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58% on
  Yogg, 25-30% on beacon-healed Guardians (only to 12%), 6-8% in gazes. Shadow Beacon (+45, ~91, ~137, ~183; heals
  ~11 s later) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at the
  heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s. Pets skip a Corruptor over 50% beyond
  the station's 43.5 yd and hit Yogg (Q21 (a), r65). In 108 one 69-81 yd out held them 53-99% of their time to 12% in
  11 pulls: 12% at +162 s against +147 for the other 47, 6 killed against 39.
- **Raiders dead at phase 3**: nobody, 42 of 52 killed; somebody, 3 of 8 (107: 33 of 51, 0 of 9).
- **The end** (108): 58 pulls reached 12%; by +150 s 26 of 31 killed, later 19 of 27; the 2 others were four-wave B
  wipes. Crossings at +152-166 s land just past the third heal (~+148 s), so the burn takes two. Median crossing with
  pets on Yogg: A 145.9, B 154.0, C 143.4 s. Eleven pulls had the pets under 60% on Yogg to 12% (6 killed).
- Before 12% Yogg falls 0.13%/s, after 0.22-0.25 (0.27 in a heal's 20 s, 0.14 in gazes), so the burn takes 40-48 s.
  The first tank dies a median +35.2 s after 12% (A 35.1, B 29.5, C 36.9; 24 pulls lost none).

**Compositions** (window 108: r63, 2 pulls a pool).

| Design | Clean | Kills (107) | In 3 waves | Killed in 3, in 4 | Killed with nobody dead, with bodies (bodies) | 12% by +150 s, later: killed |
|---|---|---|---|---|---|---|
| A | 14 of 20 | 17 (11) | 17 | 15 of 17, 2 of 3 | 17 of 19, 0 of 1 (2) | 12 of 13, 5 of 7 |
| B | 10 of 20 | 13 (12) | 18 | 13 of 18, 0 of 2 | 13 of 16, 0 of 4 (10) | 6 of 6, 7 of 12 (2 never) |
| C | 10 of 20 | 15 (10) | 19 | 14 of 19, 1 of 1 | 12 of 17, 3 of 3 (3) | 8 of 12, 7 of 8 |

**Open failures, ranked (window 108).**

1. The end: 13 of 15 wipes died after 12% (lowest 1.7-5%). Pets under 60% on Yogg in 5 (r65); 5 crossed by +150 s and
   lost the tanks at +22-39 s (Q18 stays); B's pace (12 of 18 crossings late).
2. Fresh Guardians on non-tanks: stasis releases (r64, 29 woken, 14 killed); the first phase 3 Guardian on the
   surfacing first melee at +4 s (5 pulls; 107: 9); taunts running out short (14 died); healers at a mark + 15-20 s
   after a Growl fades.
3. Brain Link ticks below in A (3.7 a pull): ranged pairs on one target 21-28 yd apart at cast range, a follower
   before its leader has a target, a healer partner walking off, melee on opposite sides of the Brain.
4. Raiders dead when phase 3 opens: B 4 pulls (10 bodies), none killed. Four waves: 6 (both never-12% wipes).

Leads (questions if picked): a tank under Sara's Fervor runs with its Guardians; a paladin's or DK's drag taunt as
late as a hunter's shot; a handed-on mark taunted from the pile; failed marks (103: 12 of 603); a Crusher's cone on
the melee stack at the first wave; a health-gated nova gap; Reprisal holds resuming under 70%; a ranged bot inside the
room only at 0:46-0:49; pets' splash on a stasis Guardian (a Felguard's Cleave 6 in 108).

**Shared code, not Yogg's.** Window 101 pulled before the paladins had blessed (44 of 63 after the pull).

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
  exit lead 1.0×, poison hold; r62 Q20 (a) and (b).
- Kept by the user's choice: r44-r45 marks fullest first, Wrath held for Divine Protection (Q12 (a)); r51 Heroism at
  12% (Q13 (a)); r56 saves under 13%, chained (Q15 (a)); r58 a dragger's save before its heal (Q16 (a)); r60 melee
  leave a beacon-healed Guardian under 12% (Q18 (a)).
- Partial: r50 a bot tank leaves a held phase 1 Guardian (fixed in B and C, working in A); r53 rogues Feint the nova
  (fixed in C, working in B, not in A); r59 drag lanes and hunter drags (fixed in A and B, working in C); r61 room
  healer, flee and facing fixed, the walk in from 120 yd not; bench line 50 on the last trip kept (0 Insane in 108).
- r63 a Brain Linked bot below takes its partner's tentacle (share `linked`): fixed in B and C, working in A.
- r64 non-tank areas held off a Guardian the threat gate refuses, Starfall off in phase 3 (`yogg.p3reach`): unread.
- r65 pets skip a Corruptor over 50% beyond the station's reach and hit Yogg (Q21 (a)): unread.

**Tried and rejected.**

- r60's Q19 (out in r62): saves for a tank in danger before 13% kept no tank; own buttons only would not help.
- r57, simulated: a longer portal spread lead; farthest cluster first in Icecrown. r61: a nova gap of 10 s in the
  handover (a quarter of its kills are DoTs alone, inside the gap).
- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle; a low-mana healer last (r13); melee stepping out of the phase 1 nova; the tanks' area
  damage in the phase 1 hold (r20); hunters Misdirecting fresh Guardians (r27); piles by head count (r35); the heavier
  tank waiting out the lighter one's taunt (r37); a handover walk lead; Feint in the shared table (r53).

**User answers in force.** Direction (2026-11-30): phase 3 in 3 brain room cycles, so there are fewer tentacles there
and more damage on Yogg. Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths.
Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians to 30% and keep DoTs on Yogg;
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
2 starts, target rules unchanged, the tanks and ranged finish the Guardians.

**Open questions.** None.

## Round 65 (2026-12-05, builds the user's Q21 answer; r64 merged, window 109 runs it, not judged)

**Data.** `w108-yogg-saron.md` (r63, judged in r64); its 60 traces through `--phase3` with the widened
`phase 2 leftovers`.

**Stop rules.** Not checked: the newest report is window 108's, already judged in r64. **Verdict on r64: unread.**

**Picked: Q21 (a)** (user, 2026-12-05): pets skip a leftover Corruptor over 50% outside the ranged station's reach
(43.5 yd from the ranged spot) and hit Yogg; one in reach or under 50% they still kill first.

**Window 108 by that rule.** 17 pulls opened phase 3 with such a Corruptor. 11 change: the pets spent 53-99% of their
time to 12% on it, 69-81 yd out, and it died at +99 to +160 s; 12% came at a median +162 s (A 176, B 158, C 160)
against +147 for the other 47 (A 146, B 153.5, C 143), 6 of 11 killed against 39 of 47. They are A uld13 603_16, uld1
603_4 1796473644 (wipe); B uld8 603_9, uld5 603_8 1796474319 (wipe), uld29 603_30 1796473685 (wipe), uld20 603_21
1796473674 (wipe); C uld3 603_3, uld21 603_23 1796474351, uld3 603_159 (wipe), uld9 603_169, uld24 603_177. The other
6 do not: r41's lane rule already sent the pets off (uld13 603_158, uld26 603_170, uld19 603_173: Yogg 98-100%), the
pets never took it (uld12 603_14 1796474357: Yogg 98%), or in-reach Corruptors held them and 12% never came (uld5
603_8 1796473645, uld20 603_21 1796474408). Still killed by the answer: full ones in reach (uld4 603_5 100% at 25 yd,
dead +51.5 s; uld2 603_165 99.5% at 24 yd, +47.1 s) and far ones under 50% (uld4 603_156 48.5% at 76 yd, pets 35%,
+57.6 s; uld18 603_20 46.4%; uld21 1796474351's second, 36.3%).

**Reader miss found and fixed.** `phase 2 leftovers` needed a sample before phase 3 opened, so uld20 1796473674's far
full Corruptor (first sampled +0.1 s, pets 99% on it) was missing: the lead in State.

**Built** (Yogg-only; 10 and 25; normal and hard mode; any Keepers but Thorim; a player's pets are never commanded).

- `PetLeftoverSpent` (`YoggSaronPhase3.cpp`): a leftover the ranged station does not reach (15 + `SpellDistance`)
  and holding nobody is spent when it is a Corruptor over `ULDUAR_YOGG_SARON_PET_FAR_CORRUPTOR_PCT` (50), beside
  r41's lane rule (over 40%, a staged heal reaches it). So `YoggSaronPhase3PetLeftover` skips it, the guard sends a
  pet on it to Yogg (`yogg.petguard` `yogg`; with a swinging Crusher at his back, the owner's target or follow,
  `spent`), and `YoggSaronPetFallbackTarget` skips it. Pushed under 50% by anyone else, it is a pet target again.
  Owners never take it (phase 3 ranged only in station reach, melee none). With Thorim nothing changes: the spent
  rule and the Yogg send are both off there.
- Reader `--phase3` `phase 2 leftovers`: keeps a tentacle first sampled after phase 3 opens, and prints each one's
  distance from the ranged spot and `out of reach over 50%: pets skip it`. Tests `phase3_leftovers_…`,
  `pet_skips_far_…`.
- Boss doc: the spent rule's two cases.

pb-check green.

**Next window** (r64 and r65 together; r64's table in history stands).

| | A | B | C |
|---|---|---|---|
| Pulls with `pets skip it` in `phase 2 leftovers` (108: 2, 4, 5 changed) | read | read | read |
| `pet-s on it` in those, both columns | under 15 | under 15 | under 15 |
| Proper pets on Yogg to 12% in those (108: 1-47%) | 90%+ | 90%+ | 90%+ |
| 12% in those, median, pooled (108: +162 s; the rest +147) | within 5 s of the rest | | |
| Kills in those, pooled (108: 6 of 11; the rest 39 of 47) | near the rest's share | | |

**Back out r65** if the Corruptor's spells (Curse of Doom 64157, Black Plague 64153, Draining Poison 64152, Apathy
64156; one every 2 s on a random raider within 200 yd) kill 3 or more raiders after phase 3 opens across the window.
