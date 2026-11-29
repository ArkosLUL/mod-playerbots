# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; also `--room`, `--pets`, `--rez`,
`--brain` `before the healer`, `--phases` `front line stepped back to the middle` and `the nova after Sara's`,
`--threat` `held low Guardians ... as a bot tank's target`), tests `tools/botobs/tests/test_botobs.py` (`YoggPhases`),
native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-49 in `history/yogg-saron.md`. A report's deaths by
mechanic count voided pulls too. Traces are RaidObs schema v17; pet guids carry tag 2 (`guid >> 32`), guardians and
totems 1; a pet's `cast` rows are the only sign it attacks; `dmg` rows are damage on the roster only, so who hit a
creature reads off the bots' snapshot targets (column 7). Since core 36aa5ea3b a phase 1 Guardian novas on the
killing hit.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd) and sit inside 2.8 yd of the middle 87-100% of the time, one focus per instance, melee stand in
  it and eat every nova, the back line holds the 21.5 yd station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s
  after any death), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back (r23) space the
  novas. A nova takes 75-95% of a melee bar; mid-phase the melee are back at 100% by the next one 6-9 s later. A
  second Guardian at 9-13% when the first dies dies inside the gap (4-6 melee each), one at 17%+ outlives it. A held
  Guardian (gap or lower neighbour) lost 3.9%/s as a bot tank's target, 2.7 as nobody's (C 3.3: Swipe and
  Consecration); r50 moves the tank off it.
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee walk to the anchor (21.5 yd, bearing 109°, on orbit
  2, 25 yd from the station) dragging the Guardians. Clouds lose their auras at +4 s and despawn at +9 s, a summon
  needs 10 s, so no touch can wake one (r49). Since r49 the nova after Sara's killed 5 (A 0, B 3, C 2; window 71: 20),
  healing on melee between medians A 14.5, B 15.8, C 15.1k/s.
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Brain room melee die
  to a Laughing Skull's gaze, Grim Reprisal, Brain Link, or a Corruptor's Curse of Doom carried in (12 s fuse). Brain
  per wave 1-3 ~20%, so four waves end it; a fifth loses the pull (window 73: A uld1). Melee lost in phase 1 shrink
  the brain team and the platform's stunned damage, so tentacles pile up: B uld8, 11 and C uld30 lost 5-6 in phase
  1 and opened phase 3 with 5-8 tentacles (4.9-5.4M), the rest 1-4 (≤2.4M).
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one
  spawns every 10 s 38-48 yd from Yogg and leaves stasis at +4 s onto the roster's first melee, then heal threat sends
  it to a healer at the melee spot, one swing at 100% killing one unless a tank taunts it first. A Guardian swings at
  1 + 1.8 per Empowered stack (health / 10, cap 9): a full one hits a non-tank for 30-75k. Ranged take Guardians to
  30% (the user's floor), heaviest pile first, lowest health within it (r38), and burn Yogg under 12% (r25); melee
  put 55-73% on Yogg. Heroism +4-30 s in; one covers the raid (Exhaustion), a second shaman's late cast reaches 3-4
  bots. Shadow Beacon every 45 s (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes; a dragger dead
  before the heal returns its mark to the pile, which the heal resets. Two piles 15 yd apart, a loose Guardian to
  the lighter by weight. Tanks die in a 2-3 s burst in the 20 s after a beacon heal.
- **The clock decides the pull** (r39, r41, r50): every kill crosses 12% by +150.3 s (window 73: +124.4-145.8), but
  crossing is not enough: 10 of 17 in-time crossings wiped (tanks dead after the third or fourth beacon), 8 of 15
  crossing wipes ended at 1.8-3.4%, and five of seven kills had Yogg dead before the fourth beacon's heal. Yogg falls
  ~0.13%/s before 12%, 0.14-0.19 after (kills 0.17-0.19); ranged put 83% into Guardians over 30% before it.
- **Melee at phase 3 set the clock** (r40): window 73, dead at phase 3 A 3, B 10, C 9; five of the eight pulls that
  never crossed 12% lost 5-6 before phase 3.

**Compositions on 253ef11e8 (window 73, ten counted pulls each, r49).** None meets the done rule (kills A 5, B 1,
C 1).

| Design | Kills (clean) | 12% by +150.3 s | Crossed late | Never under 12% |
|---|---|---|---|---|
| A | 5 (uld7, 10, 19, 22; uld28 17 deaths) | 8, 5 killed; uld4 1.78%, 13, 25 3.43% wiped | uld16 | uld1 (five waves) |
| B | 1 (uld14) | 3, 1 killed; uld5 1.93%, 29 wiped | uld2, 17, 23, 26 | uld8, 11, 20 |
| C | 1 (uld15) | 6, 1 killed; uld6, 12, 18 1.8-2.9%, 24, 27 wiped | none | uld3, 9, 21, 30 |

Kills over the last four builds (30-60 pulls each): 12 of 30, 10 of 33, 20 of 60, 7 of 30; clean 7, 7, 13, 6. A has
held 5-8 kills, B 0-1, C 1-4 for six builds.

**Open failures, ranked (253ef11e8, 30 valid pulls).**

1. The burn: 15 crossing wipes, 10 in time, 8 within 3.4% (Q13).
2. Phase 1 multi-kill novas: 19 of the 31 nova deaths `--novas` lists, in four novas, all in B or C pulls that
   never crossed (r50 on the three pairs; pairs under the gap B 7, C 3, A 2 both off the stack: the bear's Swipe).
3. Pulls that never cross from phase 2: A uld1 five waves; C uld3 none dead before phase 3, ranged 100% on
   Guardians, Yogg 13.0% at the wipe.
4. Healers late below (r48 holds the melee meanwhile). 5. B's tanks in the burn.

Leads (questions if picked): uld8's nova 7.5 s after the last on unrefilled bars (a health-gated gap); a chain
floor keeping the next Guardian above ~45% while a lower one waits (touches the user's "next Guardian" choice);
healers' nova dodges of the dragged handover pile; the battle rez hold ending at the clearing; tanks never entering
the room in phase 1 (Dark Volley wipes); phase 3 moonkin Rebirth fails; B's bear never battle rezzes (shared druid
code); a pile weight counting the tank; ranged on a Corruptor in station reach (Q11 (b)); Fervor holders at the
anchor; a blood DK's Death Grip.

**Fixes in place.**

- Fixed, working or kept: r1 bot-led walk in; r2 Brain melee spot; r3, r15, r20 Crusher area
  hold; r4 phase 3 class taunt hold; r5, r8 ranged DoTs on Yogg, Flame Shock; r6 nova ladder; r7 Guardians by
  centre onto the stack; r8 spent portal clicks; r9 exit cast hold; r10 one healer per brain team; r11 portal-spot
  detour hold; r12 stage wait, 40 yd join, reprisal heal first; r13 sight regroup, Death Ray cast cut; r14 exit
  lead 1.2×; r16, r22 a bot tank breaks Diminish Power once its stack is below (Q2); r17 chain taunt at stasis end,
  burst on phase 3 adds; r18 swap deferral, phase 3 melee held at the spot; r19 back-line dodges outside the band;
  r20-r21 non-tank AoE hold by `HitsNeighbours`, tanks keep area threat; r22 reader on measured orbits; r23 a free
  low Guardian takes the phase 1 focus back; r24 warrior Vigilance on the other tank; r25 ranged burn under 12%
  (Q3); r26 at most living tanks − 1 bot tanks drag; r28 no dragger whose pet a Guardian hits; r29 tank faces its
  pile; r30 `missed` waits past a hidden Drain Life; r31 Army held in phase 3; r32 a 70%+ shedding holder taunts a
  Guardian off a raider; r33-r34 hunter Deterrence at reach + 10 yd, cooling hunters last; r37 tanks keep tank form.
- r35 piles 15 yd apart (Q7), r36 weighed by Empowered stacks, r38 ranged on the heavier pile (Q8 (a)): kept (Q9).
- Fixed: r40 no walk toward a Death Ray, channels cut, other-level walks dropped; r41-r42 pets skip a leftover a
  lane heal resets, else hit Yogg (Q10 (a)); r43 nova Hand of Sacrifice only while the caster survives it
  (`yogg.sachold`); r46 in-combat pet autocast (`yogg.petautocast`); r47 a moonkin or cat leaves its form for
  Rebirth (`yogg.rebirthform`); r48 the reprisal hold while a healer is on its way down (`yogg.reprisalwait`).
- r44-r45 marks fullest first to the best-covered draggers, Wrath held while Divine Protection is ready, ready
  hunters before bare paladins and DKs (Q12 (a)): kept.
- r49 no cloud is a hazard in the handover (`YoggSaronCloudsCanWake`): fixed (front line stepped back 14 of 29 → 0
  of 30, nova-after-Sara deaths 20 → 5).
- r50 a bot tank leaves a Guardian the gap or chain holds for a killable or healthier one in reach
  (`YoggSaronPhase1TankHeldTarget`, `yogg.p1leave`): unread.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle (joiners 53-85 yd out); a low-mana healer sent last (r13); melee stepping out of
  the phase 1 nova (late on 44 of 74, woke Guardians); the tanks' area damage in the phase 1 hold (r20, Guardians
  off a tank twice as often); hunters Misdirecting fresh Guardians (r27, 4 raiders killed); piles by head count
  (r35); the heavier tank waiting out the lighter one's taunt until the ring (r37 draft: 9 of 214 takes moved); a
  handover walk lead holding the middle (bots still in the ring when it lit, boss doc).

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per composition on one build, whatever
the deaths. Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians to 30% and keep
DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap while the holder
is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the lighter pile, the swap kept for a tank
under 50% (Q7); the ranged take the heavier pile's Guardians first, to 30%, lowest health first (Q8 (a)). Q9 (a)
(2026-11-28): the pile work is closed; the next rounds aim at Yogg's pace to 12% by +150 s, bugs first (melee lost
before phase 3, B's phase 2 tentacle build-up, Death Rays on phase 2 walks, the brain team's return), a question
when one needs a new tactic. Q10 (a) (2026-11-28): in phase 3 proper pets with no killable leftover attack Yogg,
not their owner's Guardian. Q11 (b) (2026-11-28, kept): phase 3 pets keep killing a Corruptor however healthy,
since its curses cost dispel GCDs; never move them off it, kill it faster instead if it matters. Q12 (a)
(2026-11-28): a hunter with Deterrence ready claims a beacon mark before a paladin or DK with no defensive ready.
Pet autocasts (2026-11-29): r46's toggle for pets summoned in the fight stays Yogg-only (kept as is).
Rebirth form (2026-11-29): r47's form exit for Rebirth stays Yogg-only; the shared caster form mana line is kept.
Q13 (a) (2026-11-29): Heroism is held for the burn, cast when Yogg crosses 12% instead of early in phase 3; the
12% line stays.
Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly one healer; a finished bot
waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals a reprisal-held bot
first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot tank breaks a
Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1 positions from
the measured orbits, one navprobed position change per round, the melee core first, picked only when it ranks
first. Phase 3 burn (Q3): under 12% the ranged leave the Guardians for Yogg. Healers hold the phase 3 melee spot at a
known cost. A feral druid drags last. Draggers are pre-staged. Left alone by choice: the shaman's Reincarnation onto
the stack, late Guardians woken by the back line, the raid working the next Guardian while a low one waits out its
gap. Q5 and Q6 dropped as overtaken by the refactor: ask again only if a window shows them anew.

**Open questions.** None.

## Round 50 (2026-11-29, window 73 on build 253ef11e8: round 49, 30 valid pulls, no freeze)

**Data.** Report `window73-yogg-saron.md`. All 30 traces read with `--phases`, `--rez`, `--burn`, `--tentacles`,
`--novas`, `--brain`, `--phase3`, `--threat`; scratch: a per-pull table, nova deaths by class, Guardian health and
bot targets per snapshot across each multi-kill pair, tank distance from the middle, burst and Heroism casts in phase
3, Heroism auras per cast (the held-Guardian split is now `--threat`).

**Deaths (counted pulls).** Guardian melee 678 (the wipes), Shadow Nova 39 in 16 pulls (`--novas` lists 31 in phase
1: A 10, B 10, C 11), Drain Life 14, Death Ray 8, Deafening Roar 6, Lunatic Gaze 64164 5, 64168 2, Sara's Blessing
2, Brain Link 2, Squeeze 2, Draining Poison 1, Crush 1.

**Verdict on r49: fixed.** `front line stepped back to the middle` tanks 0, melee 0 in all 30 (window 71: 14 of
29), no `cloud` among the healers' handover dodges; deaths at the nova after Sara's 5 (B uld11, 20, 26 one each, C
uld9 2; was A 2, B 10, C 8); healing on melee between, medians A 14.5, B 15.8, C 15.1k/s (15.4, 11.7, 13.9); dead at
phase 3 A 3, B 10, C 9 (1, 19, 5). Guard: `Guardians from a cloud marked inside the window` 0 in all 30.

**Stop rules.** Not polished: kills A 5, B 1, C 1. Not stuck: the pick is new; the burn goes to Q13.

**Where the 30 went.** Kills 7, crossed 12% at +124.4-145.8 s. Crossed in time and wiped 10: tanks dead in the 20 s
after the third beacon (A uld13, B uld29, C uld24, 27) or the fourth (A uld4 +5.9 / +7.2 s, B uld5 +4.9 / +6.7, C
uld12 +2.0). Crossed late 5 (A uld16 +183.4, B uld2 +166.0, uld17 +159.4, uld23 +154.6, uld26 +180.3). Never 8: A
uld1 (five waves), B uld8, 11, 20, C uld3, 9, 21, 30; B uld8, 11 and C uld9, 21, 30 lost 5-6 before phase 3.

**Picked: a bot tank grinds a Guardian the gap or chain holds, a bug.** Four novas killed 19 melee (B uld8 1:54.7
five, uld11 1:53.2 four, C uld21 2:08.6 four, uld30 2:06.7 six), all in pulls that never crossed. Three were the
second of a pair, at 9.0-13.3% when the first died. Bot targets per snapshot: uld11 G1665 had only the tank Uldfaa
on it from 1:47.7 (15.4%, chained to G1663 at 12.8%, dead at 1:49.2) to its death at 1:53.2; uld21 G1686 only
Uldpaa from 2:02.7 (18.9%) to 2:08.6; uld30 G1679 only Ulefaa from 2:03.0 (17.3%) to 2:05.5, the raid's focus
gone. Each is its roster's first tank. `--threat` over the 30: held Guardians as a bot tank's target 351 s at
3.9%/s (A 81 s, B 119, C 132; 4.2, 4.2, 3.5%/s), as nobody's 211 s at 2.7%/s (B 141 s 2.5, C 64 s 3.3).

**Root cause.** `YoggSaronGuardianControlTrigger::IsActive` (`YoggSaronTriggers.cpp:862`) runs the phase 1 control
node only while `YoggSaronPhase1TauntTarget` has a Guardian to fetch, so `ControlPhaseOne`'s stack attack (lowest
killable in reach, else the healthiest; `YoggSaronActions.cpp:1860`) never moves a tank off a Guardian that turns
held while all stand on the stack, and `tank assist` keeps an explicit main tank on its current target
(`FindTankTargetSmartStrategy::IsBetter`, `TankTargetValue.cpp`; `TankAssistTrigger`, `GenericTriggers.cpp:566`).

**Fix.** `YoggSaronPhase1TankHeldTarget` (`YoggSaronSara.cpp`): the bot tank's target is a Guardian waiting out
the gap or on a lower neighbour and `YoggSaronPhase1StackTarget` offers a killable or healthier one in reach
(review: never a lower held one); only inside the 2.8 yd circle or in the handover, so `ControlPhaseOne` adds no
walk. The trigger fires on it too and the action notes `yogg.p1leave` (the left one's health). Area attacks
unchanged (r21). Yogg-only, the same at 10 and 25 and normal or hard mode; a human tank's target is his own
(`IsDesignatedBotTank`). Reader: `--threat` `held low Guardians (gap or lower neighbour) as a bot tank's target`,
tests `test_held_rows_take_a_gap_or_a_lower_neighbour_on_the_stack`, `test_held_leak_splits_the_loss_by_a_tank_on_it`.

**Next window.** Held as a bot tank's target down from A 81, B 119, C 132 s, `yogg.p1leave` rows in every pull;
pairs under the gap fewer than B 7, C 3, A 2, pair nova deaths under 15 (uld11 4, uld21 4, uld30 6, uld20 1), phase
1 nova deaths under A 10, B 10, C 11. Guards: `turning off a tank` no higher than here (A 0.4-1.7, B 1.2-3.9, C
0.4-4.5 a minute), phase 1 still 130-145 s. Back out if Guardians walk off the stack to the back line.

**Review.** Borne out in uld11 and uld21 (the tank's own hits); in uld30 Ulefaa left G1679 at 2:05.7 and its
last 9% fell in 1.5 s to a Death and Decay and a Bladestorm cast at 2:00 on the 39% focus, so that pair may recur.
Only the designated tank runs the node: the first tank was on 312 of the 328 s a bot tank held.

**Q13. Phase 3: what should change so Yogg dies before the fourth Shadow Beacon?** Crossing 12% by +150 s no longer
decides the pull: 10 of 17 in-time crossings wiped, the tanks dying in the 20 s after the third or fourth beacon heal
(~+137 / ~+183 s), and 8 of 15 crossing wipes ended with Yogg at 1.8-3.4%, about 10-20 s short; five of seven kills
had him dead before the fourth beacon's heal. r50 can turn some phase 1 losses into crossings, not these near misses.

- (a) Hold Heroism for the burn: cast it when Yogg crosses 12% instead of +4-30 s into phase 3. Its 40 s then land
  with every ranged on Yogg (before 12% they put 83% into Guardians, 96% into tentacles in the first 20 s) and the
  healers hasted through the fourth beacon. Rough gain ~1.3% of Yogg (~8 s) plus the tank heals; cost: slower
  tentacle and Guardian work in the opening 40 s. Yogg-only (`YoggSaronPhase3LustTrigger`).
- (b) Start the burn earlier: raise the 12% line (e.g. to 18%), the ranged on Yogg ~45 s sooner. More damage on
  him, but Guardians at 90%+ already rise from ~16% to 19-43% of samples after the switch, so the tanks risk the
  third beacon instead.
- (c) Both.

Recommended: (a): it moves the haste to where the damage and the tank deaths are without leaving the Guardians.

**Seen, not picked.** uld8's five-melee nova came 7.5 s after the previous one on bars not yet refilled (B, no HoT
healer). Fervor-doubled novas killed 5 (A uld13, 16, 22, C uld9). Burst cooldowns: ~25 of ~105 a pull in phase 3's
first 30 s, 21-33 after 12%. A second Heroism near the end reached 3-4 bots.
