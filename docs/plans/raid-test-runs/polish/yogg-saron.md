# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the
user's decision, so every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`),
tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-66 in `history/yogg-saron.md`. **Pools 7, 8,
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
  bearing 109°) and finish them with the ranged; the melee wait at the ranged spot (r62).
- **Phase 2** (265-356 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness; three waves need 23.3% each. The door opens at +18 to +25 s, the
  walk to the Brain takes 10.7 s, the team leaves with 4.4 s. A trip costs a median 10-12 Sanity, p99 36-40. A Brain
  Link pair that goes below together keeps its link (only a 10 yd vertical gap breaks it): 2 Sanity a second each
  past 20 yd.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one spawns
  every 10 s 38-48 yd from Yogg (the ranged spot is 39 yd out), rooted 4 s unless hit, then goes to the roster's first
  melee, or on heal threat to a healer at the melee spot, unless a tank taunts it first; a hit inside the 4 s wakes it
  onto the hitter (r64). A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58% on
  Yogg, 25-30% on beacon-healed Guardians (only to 12%), 6-8% in gazes. Shadow Beacon (+45, ~91, ~137, ~183; heals
  ~11 s later) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at the
  heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s. The tanks take a healed mark back off its
  dragger first (r34), since r67 only while the other tank keeps its class taunt for a fresh spawn, else after up to
  8 s (Q22 (b)): a spawn waking at a return was taunted short (3 s from 15-27 yd) and nobody chained it. The other
  tank's taunt was cooling at 63-83% of returns (109-110), so most will wait. Pets skip a Corruptor over 50% beyond
  the station's 43.5 yd and hit Yogg (Q21 (a)).
- **A death before phase 3** (110): none in 30 pulls, 28 killed; 67 deaths in the other 30, 21 killed.
- **The end** (110): 57 pulls reached 12%; by +150 s 33 of 36 killed, later 16 of 21; 3 never (B 2, C 1). Median
  crossing A 145.1, B 158.4, C 142.8 s (109: 143.6, 159.3, 146.2). Before 12% Yogg falls 0.13%/s, after 0.22-0.26, so
  the burn takes 40-48 s; the first tank dies a median +33-44 s after 12% (+194.8, 197.2, 174.4 into phase 3), 26
  pulls lost none. B's gap is its roster: Yogg's loss +10 s to 12% A 75, B 68-69, C 74-75k/s, melee on him alike
  (54 against 50 and 56-60) but pets, DoTs and splash 12-13k/s against A's 20-22 (no BM hunter, no cat). No idle
  bot. Slow pools: uld2, uld11, uld26, uld29 (170-181 s).

**Compositions** (window 110: r65, 2 pulls a pool).

| Design | Clean (109) | Kills (109) | 12% by +150 s: killed | Later: killed | Never | Phase 3 deaths before the first tank death (109) |
|---|---|---|---|---|---|---|
| A | 13 of 20 (14) | 19 (17) | 12 of 13 | 7 of 7 | 0 | 33 (41) |
| B | 6 of 20 (10) | 13 (11) | 6 of 7 | 7 of 11 | 2 | 35 (20) |
| C | 13 of 20 (11) | 17 (13) | 15 of 16 | 2 of 3 | 1 | 28 (25) |

**Open failures, ranked (window 110, 732 deaths).**

1. The end: 569 deaths after the first tank death, Guardian melee 552: a race lost after 12%, saves run as built.
   B crosses late (7 of 18 by +150 s) for its roster (above). No bug found (r66).
2. Fresh Guardians on non-tanks before the first tank death (96, Guardian melee 87; 109: 86): spawns waking with a
   return taunt kill in 17% (Q22 (b) built r67); stasis releases (r64) 4/7/6, killed 2/1/3; tank collapses before
   +150 s (110: p26, p28, p36, p46, p55).
3. Shadow Nova in phase 1: 44 (109: 24); 1.0, 0.7, 0.4, 0.8 a pull over four builds, no trend.
4. Phase 2: 21 (Death Ray 11). Brain Link ticks below (r63): under 2.5 a pull pooled.

Leads (questions if picked): a tank dragging beacon 1 (81 of 120 pulls; a tank dead before +150 s in 8 of 81 against
1 of 39, kills and clean alike); a tank under Sara's Fervor runs with its Guardians; a paladin's or DK's drag taunt as
late as a hunter's shot; a handed-on mark taunted from the pile; failed marks; a Crusher's cone on the melee stack at
the first wave; a health-gated nova gap; Reprisal holds resuming under 70%; pets' splash on a stasis Guardian.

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
  exit lead 1.0×, poison hold; r62 Q20 (a) and (b); r63 a Brain Linked bot below takes its partner's tentacle.
- Kept by the user's choice: r44-r45 marks fullest first, Wrath held for Divine Protection (Q12 (a)); r51 Heroism at
  12% (Q13 (a)); r56 saves under 13%, chained (Q15 (a)); r58 a dragger's save before its heal (Q16 (a)); r60 melee
  leave a beacon-healed Guardian under 12% (Q18 (a)).
- Partial: r50 a bot tank leaves a held phase 1 Guardian (fixed in B and C, working in A); r53 rogues Feint the nova
  (fixed in C, working in B, not in A); r59 drag lanes and hunter drags (fixed in A and B, working in C); r61 room
  healer, flee and facing fixed, the walk in from 120 yd not; bench line 50 on the last trip kept.
- r64 non-tank areas held off a Guardian the threat gate refuses, Starfall off in phase 3 (`yogg.p3reach`): working
  in all (stasis wakes 108 29 → 25, 17; killed 14 → 1, 6; Starfall and Thunderstorm 11 → 1, 3).
- r65 pets skip a Corruptor over 50% beyond the station's reach and hit Yogg (Q21 (a)): fixed in A and B, C one pull
  (pets held by an in-reach healed one, Q11 (b)). Corruptor spells killed 7 after phase 3, all in one B wipe whose
  pets were on an in-reach one: kept.
- r67 Q22 (b) held returns (`yogg.returnhold`): not pulled yet.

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
2 starts, target rules unchanged, the tanks and ranged finish the Guardians. Q22 (b) (2026-12-05): a healed mark goes
back only while the other tank keeps a taunt ready, or by a paladin's Righteous Defense on the dragger keeping Hand of
Reckoning; a second return waits for a taunt, 8 s at most, its dragger keeping Q16 (a)'s save.

**Open questions.** None.

## Round 67 (2026-12-05, builds the user's Q22 answer; no pulls since window 110, r66 changed only the reader)

**Data.** No new pulls; `w110-yogg-saron.md`. Windows 109-110's 120 traces through a scratch replay of each
release-matched return taunt and each beacon wave's first release against the tanks' class taunt casts (Taunt, Hand of
Reckoning, Dark Command, Growl and Righteous Defense all cool 8 s in the DBC).

**Stop rules.** Not polished (window 110: clean 13/6/13 of 20). Not stuck: a user answer. **Verdicts:** none due;
r64 and r65 stand as judged in r66.

**Q22 (b) built.**

- `ReturnMark` (`YoggSaronActions.cpp`), from `ControlPhaseThree`'s loose loop for a tier 0 mark off a tank, asks
  `YoggSaronReturnWait::WayOf` (new pure header, native test `yogg_return_wait_test.cpp`): `Any` while another tank in
  the room, not staged or dragging, has its class taunt ready (`YoggSaronOtherTankTauntReady`;
  `YoggSaronClassTauntReady` split out of `YoggSaronTankTauntReady`) or once the wait is over; `Defense` for a paladin
  whose Hand of Reckoning is ready; else `Hold`. A paladin tries Righteous Defense on the dragger first either way,
  keeping Hand of Reckoning. `Hold` (and a failed `Defense`) stamps `BeaconReturn::heldMs` once
  (`HoldYoggSaronBeaconReturn`, `yogg.returnhold` `wait` on the dragger).
- The wait is 8 s from that stamp, then any taunt returns it; the return stays tier 0 (`Open`) 8 s from the release
  or 16 s from the stamp, so it is still first after the wait. A spent taunt is back within the cap unless its tank
  died, is controlled, or spent it again on a spawn meanwhile.
- The waiting dragger keeps Q16 (a)'s save: `YoggSaronPullsMark` counts a bot with a held return whose mark is still
  on it, so `YoggSaronDraggerSaveOpen` passes class saves and the drag node. `YoggSaronBeaconReturning` (bear form,
  Hand of Sacrifice and roar holds, the return walk) covers the wait too.
- Unchanged: tiers 1 and 2, the swap deferral and shed passes (they skip tier 0), the lighter-pile hand-off, human
  draggers (no return entry, tier 1 as before). `ULDUAR_YOGG_SARON_BEACON_RETURN_MS` became `RETURN_MS` in the header.
- Reader: `return_wait` / `return_end`; `return_taunt_times`, `drag_spans` (swap sheds) and `drag_stage` (`--saves`
  `dragger after its heal`) run a held return to 16 s past its wait; new `--phase3` `held returns` (`held_returns`):
  waits, median and max to the first tank taunt off the dragger, those at the 8 s cap, never taken, draggers dead
  first. Tests; boss doc paragraph, probe table and reader text.

**What the replay expects (r65 code, up to the first tank death).** The other tank's class taunt was cooling at 170 of
273 return taunts in A, 271 of 325 in B, 163 of 269 in C (paladin returns by Righteous Defense with Hand of Reckoning
ready A 11, C 11; with Righteous Defense first, 28 and 26 more pass). At a wave's first release both tanks had theirs
ready in 32, 35, 34 of 139, 138, 126 waves, one in 81, 66, 68, none in 26, 37, 24; the cooling tank's last taunt was
mostly off a raider (59, 67, 48) or a tank (38, 36, 30). So most returns wait, not only a second one: a median ~5 s
until the other's taunt is back, longer when a tank spends its free one on a spawn, capped at 8 s. B (warrior and
bear, no paladin) waits most.

**Next window** (on r67's build).

| | A | B | C |
|---|---|---|---|
| `spawns at returns` killers among those spawns (109-110: 20%, 9%, 23%) | under 8% | under 6% | under 8% |
| Draggers killed within 12 s of release (109-110: 7, 6, 0 of 390, 396, 362) | under 2% | under 2% | under 2% |
| Phase 3 deaths before the first tank death, a pull (110: 1.65, 1.75, 1.4; 109: 2.05, 1.0, 1.25) | under 1.4 | under 1.4 | under 1.2 |
| `held returns`, share of return taunts (replay 62%, 83%, 61%), median wait | read | read | read |
| `held returns` draggers dead before their return | under 2% of waits | under 2% | under 2% |

**Back out Q22 (b)** if draggers killed within 12 s of release pass 3% in a design or kills fall under 41 (109: 41,
110: 49).
