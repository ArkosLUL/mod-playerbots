# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the
user's decision, so every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`),
tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-69 in `history/yogg-saron.md`. **Pools 7, 8,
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
  dragger first (r34), taunt left for a fresh spawn or not. Non-tanks start a Guardian under 0.8 of its tank's threat
  and keep it under 0.95; a taunt matches only the top threat, so even a zero-threat bot opens on one just taunted. The
  resolver owns a tank's target only with a holdable Guardian within 70 yd; until then its stock picker can take a
  leftover Crusher (r69).
- **The end** (120): 55 pulls reached 12%; by +150 s 31 of 35 killed, later 5 of 20; 5 never (A 2, B 2, C 1). Median
  crossing A 148.0, B 146.4, C 132.0 s (119: 140.0, 156.9, 141.6). Before 12% Yogg falls 0.13%/s, after 0.22-0.26
  (119), so the burn takes 40-48 s.
  B's gap is its roster: pets, DoTs and splash on Yogg 12-13k/s against A's 20-22 (no BM hunter, no cat). A Crusher
  left from phase 2 costs the race (boss doc): 38 of 63 such pulls killed, 48 of 56 without.

**Compositions** (window 120: r69 on r67 and r68, 2 pulls a pool; r67 and r68 out since r70).

| Design | Clean (119) | Kills (119) | 12% by +150 s: killed | Later: killed | Never | Phase 3 deaths before the first tank death (119) |
|---|---|---|---|---|---|---|
| A | 7 of 20 (15) | 13 (18) | 10 of 10 | 3 of 8 | 2 | 36 (16) |
| B | 7 of 20 (5) | 9 (10) | 8 of 10 | 1 of 8 | 2 | 11 (16) |
| C | 6 of 20 (9) | 14 (13) | 13 of 15 | 1 of 4 | 1 | 23 (17) |

**Open failures, ranked (window 120, 1046 deaths).**

1. The end: 872 deaths from the first tank death on: a race lost after 12% or a late crossing. No bug found (r66,
   r69); the leftover Crusher's cost is the three-wave plan's. Early tank collapses: A uld1 +73 s, uld25 +84 s (both
   wipes); B uld14 +84 s; C uld9 +67 s.
2. Before phase 3: 104 in 34 pulls, 19 killed; none in 26, 17 killed (119: 81 in 31). Shadow Nova 58 in 27 pulls;
   uld3 C's first pull wiped in phase 1 (30 deaths: Dark Volley 24, nova 5).
3. Phase 3 before the first tank death: 70 (119: 49); raiders killed by a fresh Guardian 9, 2, 6 (119: 4, 2, 2).
4. The rest: Drain Life 10, Death Ray 6, Lunatic Gaze 8, Curse of Doom 4, Sara's Blessing 3, Deafening Roar 3.

Leads (questions if picked): failed marks (119: 9; 3 of 9 such pulls killed, 38 of 51 others; both A wipes had a
beacon-3 mark on a tank at the heal); a tank dragging beacon 1; a tank under Sara's Fervor running with its
Guardians; paladin and DK drag taunts as late as a hunter's shot; handed-on marks taunted from the pile; a Crusher's
cone on the melee stack at wave 1; a health-gated nova gap; Reprisal holds resuming under 70%; pet splash on stasis
Guardians; a fresh spawn finding both taunts spent on returns (r67's target, its fix out).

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
  (`yogg.p3reach`; 120 stasis wakes 5, 10, 4, killed 2, 2, 0). Fixed in A and B, working in C: r65 pets skip a far
  Corruptor over 50% (Q21 (a)).
- r69 no charge onto a live Crusher whose stun does not hold: fixed (120: no charge onto 40 leftover Crushers in 36
  pulls, 118-119: 3 in 120 pulls; no tank dead before +20 s into phase 3).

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
- Backed out in r70 by their own lines (kills 45, 41, 36 over windows 118-120; 109-110: 41, 49): r67's Q22 (b) held
  returns (spawns at returns killing 17% → 6%, but 5% of waiting draggers died, draggers killed within 12 s of release
  over 3% in C, then A); r68's landing margin and its melee follow-up (takeover kills 23 → 4, 5; fuller Guardians).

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
2 starts, target rules unchanged, the tanks and ranged finish the Guardians. Q22 (b) (2026-12-05), held returns:
out since r70 by its own back-out line.

**Open questions.** None.

## Round 70 (2026-12-06, window 120 on build e49b314ce: r69 on r67 and r68, 60 valid pulls; a back-out)

**Data.** `w120-yogg-saron.md`, `w119-yogg-saron.md`. All 60 window 120 traces through `--phase3` (scratch: the y68
aggregate of `spawns at returns`, `held returns`, phase 3 deaths before the first tank death and crossings; `taunt
takeovers`; `charges onto it` by leftover kind).

**Deaths** (1046): Guardian melee 919, Shadow Nova 58, Dark Volley 24, Drain Life 10, Lunatic Gaze 8, Death Ray 6,
Curse of Doom 4, Sara's Blessing 3, Deafening Roar 3, Psychosis 2, Draining Poison 2, other 7. Before phase 3 104 (A
39 in 15 pulls, B 15 in 7, C 50 in 12; uld3 C p19 wiped in phase 1, Dark Volley 24); phase 3 before the first tank
death 70 (36, 11, 23); from it on 872. 24 wipes, all in phase 3 but uld3 p19; first tank deaths as early as A +73,
+84 s, B +84, C +67.

**Stop rules.** Not polished (clean 7/7/6 of 20, 16 needed). Not stuck: no failure picked; this round backs out r67
and r68 by their own lines.

**Verdict on r69:** fixed in B, nothing to fix in A and C; kept. No charge onto any of 18, 12, 10 leftover Crushers
(14, 12, 10 pulls; 118-119: 3 in 120 pulls, all B's warrior tank); no tank dead before +20 s into phase 3 (119: 0, 1,
0). `charges onto it` also prints under the other leftovers: 15 ran onto them in B and C, which the doc allows.

**Verdict on r67 and r68** (window 120; 119 in brackets; targets in square brackets):

| | A | B | C |
|---|---|---|---|
| Draggers killed within 12 s of release [under 3%] | 6 of 189, **3.17%** (0.55) | 3 of 179, 1.68% (0) | 4 of 169, 2.37% (**3.3**) |
| `spawns at returns` killers (109-110: 20, 9, 23%) | 6.8% (8.2) | 0 (3.6) | 3.9% (1.7) |
| `held returns` draggers dead first [2%] | 9.4% (1.1) | 5.3% (3.6) | 5.9% (6.5) |
| `taunt takeovers` raiders killed after non-tank hits (118: 10, 9, 4) | 3 (1) | 0 (3) | 2 (0) |
| `taunt takeovers` hit by non-tanks | 21 of 73 (10 of 60) | 28 of 59 (22 of 49) | 12 of 43 (12 of 57) |
| Phase 3 deaths before the first tank death a pull | 1.80 (0.80) | 0.55 (0.84) | 1.21 (0.85) |
| Raiders killed by a fresh Guardian (118: 12, 6, 7) | 9 (4) | 2 (2) | 6 (2) |
| Median 12% crossing, s (118: 145.8, 150.0, 137.3) | 148.0 (140.0) | 146.4 (156.9) | 132.0 (141.6) |
| Kills | 13 (18) | 9 (10) | 14 (13) |

Kills 36 (119: 41, 118: 45; before r67 109: 41, 110: 49). Both back-out lines are met: r67's (A 3.17% after C's 3.3%
in 119, and kills under 41) and r68's (kills under 41). Each moved its own rows the right way, but its cost ran over
target (dead in a wait 5-9% against 2%; Guardians left fuller) while kills fell three windows running; these windows
cannot split that fall between the two, so both go, as their lines say.

**Built (the back-out; Yogg-only, no shared code).**

- r67 out (ea7a9280d; 9788d38ef was docs only): `ReturnMark`, `YoggSaronReturnWait.h`, `YoggSaronOtherTankTauntReady`
  and the `YoggSaronClassTauntReady` split, `HoldYoggSaronBeaconReturn` with `BeaconReturn::heldMs`,
  `YoggSaronReturnWaitOver`, the held term in `YoggSaronPullsMark`; `ULDUAR_YOGG_SARON_BEACON_RETURN_MS` (8 s) back in
  `YoggSaronCommon.h`; `yogg_return_wait_test.cpp` gone. A tier 0 mark goes back by the loose loop's own taunt, then
  defense, under the same `yogg.tankhold` `return taunt` / `return defense` notes.
- r68 out (2baf72536): `YoggSaronThreatGate.h` and `yogg_threat_gate_test.cpp`; `YoggSaronGuardianThreatAllows` is
  again own threat under 0.8 (start) / 0.95 (keep) of the tank's.
- cd8b968e8 out too: its one change passes `IsMelee(bot) ||` into the gate's `inMeleeReach`, which only picks r68's
  takeover line (110% or 130%) for the landing margin; r66's shares have no takeover term, so alone it acts on nothing.
- Kept: r69 (f9122d80e, a `YoggSaronDefinition.cpp` block neither reverted round touched) with ff6920c34, and every
  reader and test addition of r67-r69 (`held returns`, `return_wait` / `return_end`, `taunt takeovers`,
  `charges_onto`), so window 121 reads the same rows; `held returns` reads 0 now that nothing writes
  `yogg.returnhold`. The reverts met no later code: no later commit touched their lines and nothing else calls the
  removed symbols, so the Yogg-Saron source is r66's (`4bb675a19^1`) plus r69's block. In the boss doc, r69's
  displacement bullet and Crusher cost stand and the reader text keeps r67-r69's wording.
- The toc-shared perf merge's resistance trigger order (Sara's and Yogg's shadow resistance) stays: its harness and
  review found the results unchanged.
- Boss doc: the threat paragraph and the return tier back to r66's text; the landing margin and the held return
  recorded as tried and backed out with their figures; the dragger save without the wait; `returnhold` off the probe
  table, the reader text noting only windows 118-120 wrote it.

pb-check green.

**Next window** (on this build: r69 over r66's code).

| | A | B | C |
|---|---|---|---|
| `held returns` waits (120: 85, 94, 85) | 0 | 0 | 0 |
| Draggers killed within 12 s of release (109-110: 1.8, 1.5, 0%) | under 3% | under 3% | under 3% |
| `spawns at returns` killers (109-110: 20, 9, 23%; 120: 6.8, 0, 3.9%) | read | read | read |
| `taunt takeovers` raiders killed after non-tank hits (118: 10, 9, 4; 120: 3, 0, 2) | read | read | read |
| Median 12% crossing, s (118: 145.8, 150.0, 137.3; 120: 148.0, 146.4, 132.0) | read | read | read |
| r69: `charges onto it` on a leftover Crusher that ran | 0 | 0 | 0 |

Kills 41 or more in all (109-110: 41, 49) put the fall on r67 and r68. Under 41 without them, the fall is not
theirs: look at r69 and the perf merges built with r68 and r69 (Ulduar shared, a, b and c; toc-shared's resistance
trigger order) before retrying either round alone.

