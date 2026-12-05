# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the
user's decision, so every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`),
tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-65 in `history/yogg-saron.md`. **Pools 7, 8,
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
  dragger before anything else for 8 s after the release (r34); a spawn waking then is taunted short (3 s from 15-27
  yd) and nobody chains it (Q22). Pets skip a Corruptor over 50% beyond the station's 43.5 yd and hit Yogg (Q21 (a)).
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
   return taunt kill in 17% (Q22); stasis releases (r64) 4/7/6, killed 2/1/3; tank collapses before +150 s (110:
   p26, p28, p36, p46, p55).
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

**Open questions.** Q22 (r66): healed marks back first, or a taunt kept for the fresh spawn; recommended (b).

## Round 66 (2026-12-05, window 110 on build 925622771: r65, 60 valid pulls; window 109 on 8098ec469: r64, 60)

**Data.** `w110-yogg-saron.md`, `w109-yogg-saron.md`; all 120 traces through `--phase3`, `--burn`, `--phases`,
`--phase2`, `--sanity`, `--saves` on uld2 B; scratch per-bot damage to Yogg, taunt targets around fresh kills.

**Deaths** (110 / 109). Phase 1 46 / 29 (Shadow Nova 44 / 24); phase 2 21 / 21 (Death Ray 11); phase 3 before the
first tank death 96 / 86 (Guardian melee 87; ranged 44, melee 36, healers 16), after it 569 / 610 (B 304). First
deaths and per pull in the reports.

**Stop rules.** Not polished: clean 13/6/13 of 20, needs 16. Not stuck: no failure picked three rounds running.

**Verdict on r64: working in all.** `stasis releases` A/B/C 109 8/12/5, 110 4/7/6 (108: 12/10/7; wanted under
8/7/5); raiders those killed 0/0/1, 2/1/3 (1/8/5; wanted 0-1/under 4/under 3); Starfall and Thunderstorm among the
causes 1, 3 (11); `starfall spawn` notes present. r63's row: Brain Link ticks below a pull 109 2.1/1.0/3.4, 110
0.8/2.8/0.4 (pooled under 2.5), one Insane (109 uld12 C, drained). Back-out not met: kills 41, 49 (floor 40); median
crossing with pets on Yogg 109 142.2/150.3/144.5, 110 145.1/158.4/142.8 against 145.9/154.0/143.4 (B +4.4 under 5).

**Verdict on r65: fixed in A and B, C one pull.** 8 pulls opened phase 3 with a Corruptor over 50% out of reach
(68-84 yd), all `pets skip it`, `pet-s on it` 0-7 from proper pets (the 91-175 readings are treants, mirror images,
shadowfiends). A p16 uld22, p23 uld25, p44 uld1: 12% at +159.6, 144.1, 144.8, all killed. B p7 uld8, p29 uld20, p51
uld26: +158.4, 161.6, 169.4 (B's median 158.4), killed; p28 uld20 wiped short of 12%. C p36 uld9: the pets 99% on an
in-reach Corruptor a beacon healed (Q11 (b)), wiped. Proper pets 90-100% on Yogg to 12% in the six that crossed (109:
9 pulls under 60%, 5-61%; 110: 1, B p35 51%). 12% median +159.0 against +146.5 for the rest (109: 173.4 held; 108:
162); kills 6 of 8 against 43 of 52. **Back-out numerically met**: Corruptor spells killed 7 after phase 3 opened,
all in p28 (603_19_1796485855): 10 dead and 12 leftovers at 8:07, 6 Corruptors, the pets on an in-reach 91% one (the
old rule had them on a 58% one 80 yd out); neither rule clears those spells by +65 s, so r65 is kept.

**Top failure, not picked: the end** (569). Tanks die +33-44 s after 12%, saves fire as built (`--saves` uld2), and
B's late crossing is its roster's thinner pet and DoT damage, no idle bot: no bug to fix; Q9 (a) asks a new tactic
as a question, and none is ready that keeps Q13 (a)'s 12% line.

**Picked: fresh spawns killing during beacon returns** (a target order, so Q22). Of 168 phase 3 Guardian kills on
non-tanks before the first tank death, 116 came from Guardians 12 s old or younger, 55 of them 10-20 s after a beacon
cast. New `--phase3` line `spawns at returns`, both windows: 310 spawns woke −1 to +6 s from a tank's return taunt and
53 of them killed 56 raiders within 12 s (17%; A 22 of 108, B 10 of 112, C 21 of 90; healers 18, melee 21, ranged
17); the other 1733 spawns 57 (3.3%), 60 raiders. Draggers a Guardian killed within 12 s of their release, up to the
first tank death: 13 of 1148 (A 7, B 6, C 0). Window 110: of 66 fresh kills, 52 came after a tank's taunt on the
killer, 14 with none. At those killers' swings no bot tank had a taunt ready in 53 of 59 (other spawns 34 of 59);
each bot tank's last taunt in the 8 s before the kill was a return in 79 of 112 (6 of 120). Root cause:
`ControlPhaseThree`'s loose sort (`YoggSaronActions.cpp` ~1745) orders by `YoggSaronLooseGuardianTier`
(`YoggSaronBeacon.cpp` 716): tier 0 a released mark on its dragger for `ULDUAR_YOGG_SARON_BEACON_RETURN_MS` (8 s),
tier 1 the rest, chain taunts included. The spawn's first taunt (often Righteous Defense at +4.0 s, 15-27 yd) fades
in 3 s short of the tank while both tanks' taunts went to returns. uld16 A 603_95_1796487070: Uldkaj died at +155 s
to a spawn no tank taunted while Uldkaa (Righteous Defense, Hand of Reckoning) and Uldkam (Dark Command) took back
66-128 s old marks from melee draggers.

**Q22 (Q6 again, dropped in r34 until a window showed it).** When both tanks' taunts are wanted at once, which goes
first: a healed mark coming back off its dragger, or a fresh Guardian just out of stasis? Since r34 every return goes
first for 8 s after the release; before it, sorted by health, fresh spawns won and paladin and DK draggers waited
~8 s for a tank and died to their healed mark. Now spawns waking at a return kill in 17% against 3.3%, about one
raider a pull before the tanks fall, while draggers die after 1.1% of releases.
- (a) Leave it: returns first.
- (b) Return a healed mark only while the other tank keeps a taunt ready, or a paladin returns with Righteous Defense
  on the dragger and keeps Hand of Reckoning; the second return waits for a taunt (8 s at most).
- (c) A fresh Guardian on a raider ranks with the returns (tier 0), nearest first.
- **Recommended: (b).** One taunt stays free for the spawn, returns stay first when a taunt is spare, and only a
  second return waits, its dragger keeping Q16 (a)'s save.

**Built.** Reader `--phase3` `spawns at returns` (`return_taunt_times`, `spawns_at_returns`, `draggers_killed`;
tests), boss doc reader paragraph. No bot change.

**Next window.** On this build, r64's and r65's tables hold. Once Q22 (b) is built:

| | A | B | C |
|---|---|---|---|
| `spawns at returns` killers among those spawns (109-110: 20%, 9%, 23%) | under 8% | under 6% | under 8% |
| Draggers killed within 12 s of release (7, 6, 0 of 390, 396, 362) | under 2% | under 2% | under 2% |
| Phase 3 deaths before the first tank death, a pull (110: 1.65, 1.75, 1.4; 109: 2.05, 1.0, 1.25) | under 1.4 | under 1.4 | under 1.2 |

**Back out Q22 (b)** if draggers killed within 12 s of release pass 3% in a design or kills fall under 41.
