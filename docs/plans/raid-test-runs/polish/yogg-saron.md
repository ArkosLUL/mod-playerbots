# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the
user's decision, so every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`),
tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-67 in `history/yogg-saron.md`. **Pools 7, 8,
13, 14, 15, 26 were re-geared between windows 95 and 96: out of every comparison with windows up to 95**. Traces: pet
guids carry tag 2 (`guid >> 32`), guardians and totems 1; `dmg` rows are damage on the roster only, so who hit a
creature reads off the snapshot targets, the `cast` rows and the snapshot `dealt` column (cumulative, every
non-raid target); creature auras and threat are not recorded.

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
  8 s (Q22 (b)); 46-55% of releases wait, a median 4.3-5.4 s; the swap pass (`TakeFrom`) runs first and can spend the
  taunt a held return waits for. Non-tanks start a Guardian under 0.8 of its tank's threat and, since r68, a 20k
  landing short of the takeover (110% for melee or in its melee reach, else 130%): a taunt matches only the top
  threat, near nil on a fresh one, so the raid took Guardians just taunted from 30+ yd at the 3 s fade. Pets skip a
  Corruptor over 50% beyond the station's 43.5 yd and hit Yogg (Q21 (a)).
- **A death before phase 3** (118): none in 33 pulls, 23 killed; 46 deaths in the other 27, 22 killed.
- **The end** (118): 58 pulls reached 12%; by +150 s 39 of 43 killed, later 6 of 15; 2 never (B). Median crossing A
  145.8, B 150.0, C 137.3 s (110: 145.1, 158.4, 142.8). Before 12% Yogg falls 0.13%/s, after 0.22-0.26, so the burn
  takes 40-48 s; the first tank dies a median +25-36 s after 12%, 30 pulls lost none. B's gap is its roster: pets,
  DoTs and splash on Yogg 12-13k/s against A's 20-22 (no BM hunter, no cat).

**Compositions** (window 118: r67, 2 pulls a pool).

| Design | Clean (110) | Kills (110) | 12% by +150 s: killed | Later: killed | Never | Phase 3 deaths before the first tank death (110) |
|---|---|---|---|---|---|---|
| A | 14 of 20 (13) | 16 (19) | 13 of 14 | 3 of 6 | 0 | 36 (33) |
| B | 11 of 20 (6) | 12 (13) | 9 of 10 | 3 of 8 | 2 | 27 (35) |
| C | 13 of 20 (13) | 17 (17) | 17 of 19 | 0 of 1 | 0 | 23 (28) |

**Open failures, ranked (window 118, 653 deaths).**

1. The end: 521 deaths after the first tank death: a race lost after 12%, saves run as built. No bug found (r66).
   Early tank collapses (wipes): B uld2 +39 s, uld17 +66 s, C uld21 +102 s into phase 3.
2. Phase 3 before the first tank death: 86 (110: 96). Taunt takeovers a non-tank hit killed 23 (10, 9, 4; r68),
   the rest 8; fresh spawns no tank held ~25; draggers in a held return 13 (5, 3, 5 of 91, 101, 87 waits); draggers
   mid-drag ~8.
3. Shadow Nova in phase 1: 28 (110: 44).
4. Phase 2: Death Ray 8, Lunatic Gaze 3, Crush 3, Squeeze 2.

Leads (questions if picked): a swap taunt before a held return past its cap (11 of 95 past-cap waits, 1 death); a
tank dragging beacon 1 (a tank dead before +150 s in 8 of 81 such pulls, 1 of 39 others); a tank under Sara's Fervor
runs with its Guardians; a paladin's or DK's drag taunt as late as a hunter's shot; a handed-on mark taunted from the
pile; failed marks; a Crusher's cone on the melee stack at the first wave; a health-gated nova gap; Reprisal holds
resuming under 70%; pets' splash on a stasis Guardian.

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
  in all (118: stasis wakes 7, 8, 0, killed 1, 3, 0).
- r65 pets skip a Corruptor over 50% beyond the station's reach and hit Yogg (Q21 (a)): fixed in A and B, working in
  C: kept.
- r67 Q22 (b) held returns (`yogg.returnhold`): kept (no back-out: draggers killed within 12 s of release 1.5, 1.6,
  2.2%, kills 45); spawns at returns killing 14.5, 4.8, 8.6% (20, 9, 23%): working, fixed, working; draggers dead in a
  wait 5.5, 3.0, 5.7% (target under 2%).
- r68 threat gate landing margin (`YoggSaronThreatGate.h`): not pulled yet.

**Tried and rejected.**

- r60's Q19 (out in r62): saves for a tank in danger before 13% kept no tank; own buttons only would not help.
- r57, simulated: a longer portal spread lead; farthest cluster first in Icecrown. r61: a nova gap of 10 s in the
  handover (a quarter of its kills are DoTs inside it).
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

## Round 68 (2026-12-05, window 118 on build 4bb675a19: r67, 60 valid pulls)

**Data.** `w118-yogg-saron.md`; all 60 traces through `--phase3`, `--saves` on the early collapses (uld2 p60, uld17
p54, uld21 p58). Scratch: per-pull return figures, phase 3 deaths before the first tank death by cause, tank taunts
inside held waits by their `yogg.tankhold` note, Guardian flips tank → raider after a taunt, ranged `dealt` steps.

**Deaths** (653): Guardian melee 592, Shadow Nova 28, Drain Life 9, Death Ray 8, Lunatic Gaze 7, Crush 3, Squeeze 2,
other 4. Before phase 3 46; phase 3 before the first tank death 86 (A 36, B 27, C 23); after it 521. 15 wipes, all the
end race but three early tank collapses (B +39 s with every save ready, +66 s; C +102 s).

**Stop rules.** Not polished (clean 14/11/13 of 20, 16 needed). Not stuck: a new failure.

**Verdict on r67, Q22 (b)** (targets in brackets):

| | A | B | C |
|---|---|---|---|
| `spawns at returns` killers (109-110: 20, 9, 23%) | 10 of 69, 14.5% [8] | 3 of 63, 4.8% [6] | 5 of 58, 8.6% [8] |
| Draggers killed within 12 s of release [2%] | 3 of 199, 1.5% | 3 of 183, 1.6% | 4 of 180, 2.2% |
| Phase 3 deaths before the first tank death a pull | 1.80 [1.4] | 1.35 [1.4] | 1.15 [1.2] |
| `held returns` of releases / of return taunts; median wait | 46 / 65%; 4.3 s | 55 / 73%; 5.4 s | 48 / 68%; 4.4 s |
| at the 8 s cap; never taken | 11; 19 | 29; 9 | 16; 18 |
| Draggers dead before their return [2% of waits] | 5 of 91, 5.5% | 3 of 101, 3.0% | 5 of 87, 5.7% |

No back-out condition (worst 2.2% under 3%; kills 45, 41+): kept, nothing reverted. By its mechanic working in A,
fixed in B, working in C. Its cost runs over target: of the 13 waiting draggers dead, 10 died within 7 s of the
stamp; uld19 A p55 lost two DK draggers 9.1 and 10.9 s in while both tanks (6-10 Guardians, 28-42%)
traded swap taunts (`tankswap take` +4.8, +8.1 s). Tank taunts inside waits: loose 186, other returns 90, swaps 76,
chains 34; past the cap swaps 24 (9, 2, 13), the swap pass running before the loose loop: a lead, 1 death.

**Picked: taunt takeovers.** A Guardian that left a tank for a raider within 6 s of a tank's taunt on it killed 31
raiders within 4 s, 23 of them (A 10, B 9, C 4) after non-tanks had hit it since the taunt, most victims ranged. The
taunts came from a median 36, 30, 36 yd and the taunting tank cast nothing at it before the flip in 64 of 98, 48 of
112, 57 of 78 flips. uld29 B `603_79_…1796505392`: a Guardian born +35.3 s, Growl by Uleeab at 0.1 s, Taunt by Uleeaa
at 2.1 s (rooted 7.5 yd off him, his first hit 7.0 s); nine ranged open at 5.1-6.9 s (Lightning Bolt, Frostbolt,
Arcane Blast, Corruption, Explosive Shot); Uleeaq dies at 7.1 s. uld28 A `603_29_…1796504682`: Hand of Reckoning from
26.4 yd at 1.7 s, Uledaw's Wrath at 2.0, 3.1, 4.2 s, Fire Blast, Lightning Bolt; flip to Uledaw at 4.7 s, dead at 4.8;
Uledaa never hit it.

Root cause: `YoggSaronGuardianThreatAllows` (`YoggSaronTanks.cpp` ~491) let a non-tank start while its threat was
under 0.8 of the tank's. A taunt sets the taunter to the top threat (`MatchUnitThreatToHighestThreat`,
`ThreatManager.cpp:532`), near nil on a fresh Guardian, so every bot at 0 passed, and one landing (ranged `dealt` steps
on Guardians in 4 pulls: p50 2.9k, p90 15.4k, p99 43k) cleared `ReselectVictim`'s takeover (110% in the Guardian's
melee reach, 130% beyond; `ThreatManager.cpp:665-715`) as the 3 s taunt ended. The keep line (0.95) sits within one
landing of 130% for any tank under ~57k. A bug: the doc's rule is that nobody hits a Guardian a tank does not lead on.

**Fix.** `YoggSaronThreatGate.h` (pure; native test `yogg_threat_gate_test.cpp`): `Allows(own, tank, holding,
inMeleeReach)` keeps the 0.8 / 0.95 shares and adds own + `LANDING_MARGIN` (20k) under the takeover (1.1 × tank in the
Guardian's melee reach, else 1.3; the review made a melee bot count as in reach anywhere, since the picker sends it up
to 20 yd from the melee spot and its first swing lands under 1.1); the shares left `YoggSaronCommon.h`. Every caller
takes it: the ranged resolver, the cast multiplier, the phase 3 area multiplier, the melee picker. A zero-threat ranged
now starts once the tank holds 15.4k, melee 18.2k. Same at 10 and 25, normal and hard mode; a human tank's threat reads the same; pets unchanged.
Reader `--phase3` `taunt takeovers` (`taunt_takeovers`, tested); boss doc gate paragraph and reader text.

**Next window** (on r68's build).

| | A | B | C |
|---|---|---|---|
| `taunt takeovers` raiders killed after non-tank hits (118: 10, 9, 4) | under 4 | under 3 | under 2 |
| `taunt takeovers` hit by non-tanks (118: 65 of 98, 96 of 112, 58 of 78) | under half | under half | under half |
| Phase 3 deaths before the first tank death a pull (118: 1.80, 1.35, 1.15) | under 1.4 | under 1.1 | under 1.0 |
| Median 12% crossing (118: 145.8, 150.0, 137.3 s) | +5 s at most | +5 s at most | +5 s at most |
| Guardians at 90%+ health, median `power` share (118: 23, 23, 21%) | under 28% | under 28% | under 26% |

r67's rows carry on. **Back out r68** if kills fall under 41 or a design's median crossing comes 8 s later than 118's.
