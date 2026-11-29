# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; also `--room`, `--pets`, `--rez`,
`--brain` `before the healer`, `--phases` `front line stepped back to the middle` and `the nova after Sara's`,
`--threat` `held low Guardians ... as a bot tank's target`, `--burn` `lust`), tests
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-50
in `history/yogg-saron.md`. A report's deaths by mechanic count voided pulls too. Traces are RaidObs schema v17;
pet guids carry tag 2 (`guid >> 32`), guardians and totems 1; a pet's `cast` rows are the only sign it attacks;
`dmg` rows are damage on the roster only, so who hit a creature reads off the bots' snapshot targets (column 7).
Since core 36aa5ea3b a phase 1 Guardian novas on the killing hit.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd) and sit inside 2.8 yd of the middle 87-100% of the time, one focus per instance, melee stand in
  it and eat every nova, the back line holds the 21.5 yd station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s
  after any death), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back (r23) space the
  novas. A nova takes 75-95% of a melee bar; mid-phase the melee are back at 100% by the next one 6-9 s later. A
  second Guardian at 9-13% when the first dies dies inside the gap (4-6 melee each), one at 17%+ outlives it. A held
  Guardian (gap or lower neighbour) loses ~4%/s as a bot tank's target, ~3 as nobody's (Swipe, Consecration);
  since r50 the tank leaves it.
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee walk to the anchor (21.5 yd, bearing 109°, on orbit
  2, 25 yd from the station) dragging the Guardians. Clouds lose their auras at +4 s and despawn at +9 s, a summon
  needs 10 s, so no touch can wake one (r49). Since r49 the nova after Sara's kills ~5 a window (was 20).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Brain room melee die
  to a Laughing Skull's gaze, Grim Reprisal, Brain Link, or a Corruptor's Curse of Doom carried in (12 s fuse). Brain
  per wave 1-3 ~20%, so four waves end it; a fifth loses the pull (window 75: A uld1, B uld5). Melee lost in phase
  1 shrink the brain team and the platform's stunned damage, so tentacles pile up (5-6 lost: 5-8 at phase 3,
  4.9-5.4M; else 1-4, ≤2.4M).
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one
  spawns every 10 s 38-48 yd from Yogg and leaves stasis at +4 s onto the roster's first melee, then heal threat sends
  it to a healer at the melee spot, one swing at 100% killing one unless a tank taunts it first. A Guardian swings at
  1 + 1.8 per Empowered stack (health / 10, cap 9): a full one hits a non-tank for 30-75k. Ranged take Guardians to
  30% (the user's floor), heaviest pile first, lowest health within it (r38), and burn Yogg under 12% (r25); melee
  put 55-73% on Yogg. Heroism at the 12% crossing since r51 (was +4-31 s in); one covers the raid (Exhaustion), a
  second shaman's late cast reaches 3-4 bots. Shadow Beacon every 45 s (+45, ~91, ~137, ~183) marks 3 Guardians,
  dragged to lanes; a dragger dead before the heal returns its mark to the pile, which the heal resets. Two piles 15
  yd apart, a loose Guardian to the lighter by weight. Tanks die in a 2-3 s burst in the 20 s after a beacon heal.
- **The clock decides the pull** (r39, r41, r50, r51): every kill crosses 12% by +150.3 s (window 75: +117.6-149.4,
  median 131.9), but crossing is not enough: 20 of 39 in-time crossings wiped (tanks dead after the third or fourth
  beacon), 12 of 31 crossing wipes ended at 1.9-3.4%. Yogg falls ~0.13%/s before 12%, after it kills median 0.17
  (0.14-0.20), wipes 0.15 (0.01-0.18); ranged put 83% into Guardians over 30% before it.
- **Melee at phase 3 set the clock** (r40): window 75, dead at phase 3 A 3, B 12, C 4 over 20 pulls each.

**Compositions on c05038f7a (window 75, twenty counted pulls each, r50).** None meets the done rule (kills A 8, B 4,
C 7 of 20; clean A 4, B 1, C 5).

| Design | Kills | 12% by +150.3 s | Crossed late | Never under 12% |
|---|---|---|---|---|
| A | 8 | 16, 8 killed; 5 wipes at 1.9-3.3% | 1 | 3 (uld1 five waves; uld7, 16 at 12.1-12.9%) |
| B | 4 | 9, 4 killed; 3 wipes at 2.8-3.4% | 7 | 4 (uld5 five waves; uld2, 14 ×2 at 16.6-21.3%) |
| C | 7 | 14, 7 killed; 3 wipes at 2.6-2.9% | 3 | 3 (uld3 a phase 2 wipe, uld3 12.5%, uld6 15.2%) |

Kills over the last four builds (30-60 pulls each): 10 of 33, 20 of 60, 7 of 30, 19 of 60; clean 7, 13, 6, 10. Per 10
pulls over seven builds: A 4-8 kills, B 0-2, C 1-4.

**Open failures, ranked (c05038f7a, 60 valid pulls).**

1. The burn: 31 crossing wipes, 20 in time, 12 within 3.4% (Q13 (a) in r51).
2. Phase 1 nova deaths, ~40 a window (45, 35); multi-kill novas 7 in 60 pulls (16 deaths, max 3).
3. Phase 3 wipes before 12% after a normal phase 2 (B uld2, 14 ×2, C uld6 at 15-21%; A uld7, 16, C uld3 at
   12.1-12.9%), and five-wave phase 2s (A uld1, B uld5); C uld3 wiped in phase 2 (Draining Poison, Squeeze).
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
- r49 no cloud is a hazard in the handover (`YoggSaronCloudsCanWake`): fixed.
- r50 a bot tank leaves a Guardian the gap or chain holds for a killable or healthier one in reach
  (`YoggSaronPhase1TankHeldTarget`, `yogg.p1leave`): fixed in B and C (held as a tank's target 119 → 44, 132 → 50
  s a window; multi-kill nova deaths 19 → 8, max 3); working in A (81 → 62 s).
- r51 Heroism at the 12% crossing (`YoggSaronPhase3UnderBurnLine`, Q13 (a)): unread.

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

## Round 51 (2026-11-29, window 75 on build c05038f7a: round 50, 60 valid pulls)

**Data.** Reports `window75-yogg-saron-25n-job3.md` (30 pulls) and `window75-yogg-saron-25n-job5.md` (30 more on
the same build, on disk though the prompt named job3 only). All 60 traces read with `--phases`, `--threat`,
`--novas`, `--burn`, `--phase3`, `--rez`; scratch: a per-pull table of those lines, burn medians by outcome.

**Deaths (counted pulls, job3 + job5).** Guardian melee 656 + 616, Shadow Nova 45 + 35, Drain Life 7 + 7,
Draining Poison 10 + 0, Squeeze 7 + 3, Death Ray 5 + 3, Lunatic Gaze 64164 3 + 5, Sara's Blessing 2 + 3, Curse of
Doom 4 + 0, Brain Link 3 + 0 (C uld3's phase 2 wipe holds the poison, curse and link deaths), script kills 2 + 2.

**Verdict on r50: fixed in B and C, working in A.** Held low Guardians as a bot tank's target per ten pulls (job3 /
job5): A 81 → 73 / 51 s, B 119 → 49 / 38, C 132 → 52 / 48; as nobody's target up (A 151 / 113, B 196 / 210, C 165 /
168 s, ~3%/s from area damage), as the leave intends. `yogg.p1leave` in 59 of 60 (not A uld16 job5). Pairs under
the gap A 2 → 4 / 4, B 7 → 0 / 2, C 3 → 2 / 3. Multi-kill phase 1 novas: window 73's four killed 19 (B 9, C 10);
here seven in 60 pulls killed 16, max 3 (A 2, B 1, C 4). Dead at phase 3 A 3 → 1 / 2, B 10 → 8 / 4, C 9 → 0 / 4.
Guards: `turning off a tank` A 0.0-2.3, B 0.8-5.5, C 0.4-4.3 a minute (was 0.4-1.7, 1.2-3.9, 0.4-4.5); phase 1
medians 143.8, 143.2, 145.6 s (C uld3 161-166); back-line Guardian deaths 6 in 60 (B 3, C 3). Nova deaths overall
flat (39 → 45, 35): the multi-kill share fell, single deaths did not.

**Stop rules.** Not polished: kills A 8, B 4, C 7 of 20 (clean 4, 1, 5). Not stuck: the pick is the user's Q13 (a).

**Where the 60 went.** Kills 19, crossing 12% at +117.6-149.4 s (median 131.9). Crossed in time and wiped 20: 11
ended within 3.4% (A uld7, 22 ×2, 25 ×2; B uld11, 20, 26; C uld9, 18, 27); first tank death after 12% median +31.3
s (kills +58.5 where one died). Crossed late 11 (A 1, B 7, C 3). Never 10: five-wave phase 2s A uld1, B uld5; C
uld3 a phase 2 wipe; A uld7, 16, C uld3 stalled at 12.1-12.9%; B uld2, 14 ×2, C uld6 wiped at 15-21%. Yogg's fall
after 12%: kills median 0.17%/s (0.14-0.20), crossing wipes 0.15 (0.01-0.18); before it 0.12-0.13.

**Picked: Q13 (a), the user's answer.** Every phase 3 (59) had Heroism at +4.5-31.0 s (median 16.9; A 16.9, B
17.3, C 16.8), on the whole raid (uld30: 25), gone by ~+57 s, ~80 s before the median crossing (+138 s): no burn
had it. `YoggSaronPhase3LustReady` (`YoggSaronPhase3.cpp:366`) opened on 80% of the living raid placed at its
station or in reach, or 30 s into phase 3.

**Change.** `YoggSaronPhase3LustReady` opens only with Yogg alive under `ULDUAR_YOGG_SARON_PHASE_3_BURN_PCT`,
read by the new `YoggSaronPhase3UnderBurnLine`, which `YoggSaronPhase3Burn` uses too (`yogg.lustready` `burn`);
the position gate, its 30 s fallback and both constants are gone. `YoggSaronPhase3LustWanted` is unchanged (a
shaman, not Sated or Exhausted, nobody under Heroism or Bloodlust), so `phase3StartMs` (the Roar clock) is still
stamped at phase 3's start, and the burst multiplier still holds stock lust all fight. Yogg-only, the same at 10
and 25, normal or hard mode; a human shaman's own Heroism blocks the bots' as before. A pull that never crosses
now gets none. Reader: `--burn` `lust` (the burn's cast from 2 s before the first sample under 12%, its offset and
reach against the living), `--phase3` `lust` (every cast, its reach, the crossing); the 80% position helper and
its test dropped; tests `test_burn_lust_is_the_first_cast_from_just_before_the_crossing`,
`test_lust_reach_counts_roster_auras_from_the_cast_within_a_second`. Docs: boss doc's lust bullet, the Ulduar
README burst row.

**Next window.** `--burn` `lust` at about +0 s from 12% on nearly all living in every crossing pull, none before it
(`--phase3`). Yogg's fall after 12% above the kills' 0.17%/s median; in-time crossing wipes within 3.4% fewer than
11 in 60 pulls; first tank death after 12% later than +31 s median; kills up from A 8, B 4, C 7 of 20. Guards:
crossings by +150.3 s no rarer than 39 of 60 (median crossing +138 s), no more phase 3 deaths before 12%. If the
crossings fall by more than the near misses gain, report it with the numbers rather than tuning the line (the
user kept 12%).

**Seen, not picked.** Four never-crossed pulls stalled at 12.1-12.9% (A uld1, 7, 16, C uld3); with Heroism held
they now get none, the cost the user accepted. Held Guardians the tank left lose ~3%/s as nobody's target, so A's
pairs under the gap held at 4 a window, none killing two.

**Review.** Borne out in all 59 phase 3s: the first Heroism at +4.5-31.0 s on 16-25 bots (`yogg.lustready`
`position` / `timeout`), any later one on 1-9. The boss doc's bullet had the healers hasted through the fourth
beacon (~+183 s), past 40 s from a +118-150 s crossing; it now names the crossing wipes' median first tank death
(+31 s). The reader's new docstring and `YoggSaronPhase3.cpp`'s unused `Timer.h` went.
