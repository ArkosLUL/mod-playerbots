# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`); rounds 1-34 in `history/yogg-saron.md`. Window 35 is the first
on the professions rosters, so trends across it compare unlike rosters. From window 53 the pools are `uld1`-`uld30`,
ten copies of each design (pool n is A, B or C by (n−1) mod 3); windows up to 52 had two per design. Window 55 is the
first build after the boss folder refactor (`2676bc65a`): no metric moved against window 54. A report's deaths by
mechanic count every pull, voided ones too: read verdicts off the valid pulls (window 55d: a server stall voided
its first 30). Window 56 ran 60 raids with no freeze, all 30 pulls valid.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). The 21.5 yd station sits in
  reach of orbits 1-3. Bot tanks pull Guardians onto the stack (6.5 yd), one focus per instance, melee stand in it and
  eat every nova, the back line holds the station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any
  death), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back (r23) space the novas. What
  kills: one nova from full on a 21-24k bar at a 10% resist roll (enhancement shaman, rogues), two low Guardians side
  by side, a third nova 6-9 s after two others before the healers top the melee up, the handover walk. Melee lost
  here shrink every brain team, the platform and the phase 3 drag pool.
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Phase 3 opens mid-stun
  with 1-5 tentacles, in most a Crusher at 2-100%, which the ranged kill first. DKs cast their first Army here. A
  phase 2 of 434-439 s (one extra wave) came before 4 of window 56's 7 collapses by +80 s.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  (41-65 yd from the melee spot) and leaves stasis at +4 s onto a fixed melee (the roster's first), then heal threat
  sends it to a healer at the melee spot, one swing at 100% killing one at +5-10 s unless a tank taunts it first.
  Ranged stop at 30% (the user's floor) and burn Yogg under 12% (r25). Shadow Beacon every 45 s marks 3 Guardians,
  dragged to lanes; a mark runs ~12 yd/s, swings from ~10 yd and hits a dragger for 15-40k, and a dragger it kills
  before the heal sends it back into the pile, where the heal resets 5-11 Guardians. Up to r34 one pile sat on one
  tank, which held a median 5.3 Guardians in the 30 s before the first tank death against the other's 2.5 (window
  56: means to the first tank death 3.3 against 1.4), and fell from 75-95% to dead in 2-3 s, under the 50% swap line
  for about a second; a swap moves the taker's taunts' worth (Righteous Defense up to 3 and a taunt, every other class
  one). From r35 each tank holds its own pile (Q7). A kill needs 12% by ~+145-190 s; from 12% Yogg falls
  0.13-0.19%/s, so the tanks must last ~65 s more.

**Compositions on 6d49b57ea (window 56, ten pulls each, r34).** None meets the done rule (clean A 3, B 1, C 1).

| Design | Kills | Clean | 12% crossed (+s) | First tank death (+s) | Never under 12% |
|---|---|---|---|---|---|
| A | uld4 2, uld10 5, uld13 3 | 3 | 123-184 | 164-216, uld22 74; 3 kills untouched | uld22 |
| B | uld20 3 | 1 | 122-186 (uld2, 14, 20) | 59-171, median 149 | uld5, 8, 11, 17, 23, 26, 29 |
| C | uld6 1 | 1 | 140-181 (uld3, 6, 12, 15, 30) | 61-212, median 183; uld6 untouched | uld9, 18, 21, 24, 27 |

Kills over the last four builds (30 pulls each): 7, 10, 9, 5; clean 3, 6, 4, 5.

**Composition differences.**

1. **B and C lose the phase 3 race; A wins it.** A's tanks (prot paladin + blood DK) last to +164-216 s; B's (prot
   warrior + bear) first tank dies at a median +149 s, C's (prot paladin + bear) +183 s. In window 55d the bear held
   0.8-2.2 Guardians on average against the other tank's 1.7-3.6.
2. **B's and C's healers run dry by +180 s** (window 55d): the four healers' mana summed 0-138 (B) and 0-105 (C)
   against A's 74-229; C has no holy paladin.
3. **B's Yogg falls slowest** (window 55d): bigger leftover Crushers (median 44% at phase 3, A 22%) hold the ranged
   20-60 s, and the brain team took a median 36-38 s to reach the station in uld14 / uld20 (A 16 s).
4. **Collapses by +80 s** (window 56: uld9, 11, 17, 22, 23, 26, 27, no design pattern): uld11, 22, 26, 27 after a
   434-439 s phase 2; uld9 and uld23 after 8 deaths before phase 3; uld17 under leftover Crushers at 44% and 97%
   (Diminish Power on 27% of the raid's phase 3), its pile swapped six times in 40 s.
5. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (6d49b57ea, 30 valid pulls).**

1. Phase 3 attrition collapse: 635 Guardian melee deaths (21.2 a pull; windows 54-55d: 23.8, 18.9, 20.8), most
   after the first tank death, which follows the pile's holder dying. Picked r35 (two piles, Q7).
2. Raiders killed in phase 3 before the first tank death: 99 (A 27, B 28, C 44; window 55d 80), 25 of them by a fresh
   Guardian.
3. Before phase 3: 87 deaths; novas 45, Death Ray 15.
4. Draggers killed before the heal: 28 of 288 drag taunts (window 55d 18 of 319); hunters 2 of 29 shots.
5. The collapses by +80 s (difference 4).

Leads, not picked: healer mana by +180 s (difference 2); leftover Crusher health and slow brain-team returns
(difference 3); a mark nobody taunted reaching the pile; an uncut Drain Life holding a mark beside the pile; a late
re-claim (≤3 s left) pulling a freed mark to a bot at the pile; a phase 2 leftover Corruptor at 100% healed by every
beacon; the warrior's Challenging Shout and the bear's Challenging Roar never cast (their 6 s taunt adds no threat,
1161 / 5209 are aura 11 only); the other tank's chain taunt missing fades with its taunt ready. The shared fight
state reads as missing after 2 s with no tick (`YOGG_SARON_STATE_STALE_MS`), which only a stall reaches; stalls void
the pull. Older leads: history, rounds 17-20.

**Fixes in place.**

- Fixed or working: r1 bot-led raid walks in; r2 Brain melee spot; r3 Crusher area hold (r15, r20 add more); r4
  phase 3 class taunt hold; r5 ranged DoTs on Yogg, r8 Flame Shock (user); r6 nova ladder counts down; r7 Guardians
  by centre, pulled onto the stack; r8 spent portal clicks; r9 exit cast hold; r10 one healer per brain team; r11
  body detour held on a portal spot.
- r12 stage wait, join within 40 yd (user): fixed; reprisal heal first (user): fires. r13 sight regroup, casts cut
  under a Death Ray: fixed. r14 exit lead 1.2× (user): kept.
- r16 a bot tank breaks Diminish Power (user (b)): kept. r22 the break once that Crusher's stack is carried below
  (Q2): kept.
- r17 chain taunt at stasis end: fixed. Burst on phase 3 adds (shared `BurstCooldowns`): fixed on its own check.
- r18 swap deferral for a Guardian on a raider (user): kept. Phase 3 melee held at the spot: fixed.
- r19 back-line dodges stay outside the band: fixed. r20 AoE hold by `HitsNeighbours`: fixed for non-tanks.
- r21 tanks keep their area threat under the phase 1 and leftover hold: fixed.
- r22 reader on the measured orbits (Q1 step 1): reader. r23 a free low Guardian takes the phase 1 focus back: kept.
- r24 a warrior tank keeps Vigilance on the other tank in phase 3: kept.
- r25 phase 3 ranged drop the Guardians for Yogg under 12% (Q3): kept.
- r26 at most living tanks − 1 bot tanks drag a beacon mark: fixed.
- r28 no dragger whose pet or summon an unmarked Guardian is hitting: fixed.
- r29 a bot tank faces its pile: kept. r30 a drag taunt's `missed` verdict waits past a hidden Drain Life: kept.
- r31 bots hold Army of the Dead in phase 3: fixed, kept.
- r32 a shedding swap holder at 70%+ taunts a Guardian on a raider: fixed, kept.
- r33 a hunter dragger presses Deterrence and stands facing its mark: working, kept.
- r34 Deterrence at the mark's melee reach + 10 yd; a hunter with it cooling drags after those with it: working,
  kept (hunters killed before the heal 4 of 27 → 2 of 29; pressed shots struck before the press 2 of 16 → 0 of 23).
- r35 two piles 15 yd apart, a loose Guardian left to the tank holding fewer (never one staged for a drag),
  tanks hit only their own or loose Guardians, else Yogg, a tank's drag return ends at its pile (Q7): pending.
  Pile spots not navprobed (orchestrator).

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- Round 9's join of any live tentacle: joiners ended 53-85 yd out; narrowed in r12. A low-mana healer sent last
  (r13): withdrawn in r15.
- Melee stepping out of the phase 1 nova (findings doc): late on 44 of 74, woke Guardians.
- Holding the tanks' area damage in the phase 1 hold (r20): Guardians turned off a tank twice as often; backed out
  in r21.
- Hunters Misdirecting fresh Guardians onto a tank (r27, Q4): backed out in r28, 4 raiders killed by them.

**User answers in force.** Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians
to 30% and keep DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap
while the holder is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the tank holding fewer,
the swap kept for a tank under 50%, positions derived from the code's or asked, navprobed by the orchestrator (Q7,
2026-11-26). Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly one healer; a
finished bot waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals a
reprisal-held bot first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot
tank breaks a Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1
positions from the measured orbits, one navprobed position change per round, the melee core first, picked only when
it ranks first. Phase 3 burn (Q3, built in r25): under 12% the ranged leave the Guardians for Yogg. Healers hold the
phase 3 melee spot at a known cost. A feral druid drags last. Left alone by choice: the shaman's Reincarnation onto
the stack, late Guardians woken by the back line, the raid working the next Guardian while a low one waits out its
gap. Q5 and Q6 dropped as overtaken by the refactor: ask again only if a window shows them anew.

**Open questions.** None.

## Round 35 (2026-11-26, window 56 on build 6d49b57ea: round 34, 60 raids, no freeze)

**Data.** Report `window56-yogg-saron.md` (30 pulls, all valid). On all 30 traces: `--phase3`, `--burn`, `--phases`;
a scratch read of each pull's first tank death. The reader's `--phase3` now prints `pile split` (each tank's
median distance to its pile spot, mean Guardians on each to the first tank death, first takes by the lighter tank,
tied, heavier) and `struck before the press` on `draggers killed before the heal`, both tested.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death, first tank death +s):

- A: uld1 wipe 7.15%, 33 (5 / 3, +195); uld4 kill 2 (0 / 2, none); uld7 wipe 6.35%, 31 (4 / 3, +201); uld10 kill 5
  (3 / 2, none); uld13 kill 3 (1 / 2, none); uld16 wipe 5.45%, 30 (4 / 1, +216); uld19 wipe 6.32%, 31 (4 / 0, +206);
  uld22 wipe 25.88%, 29 (4 / 4, +74, phase 2 439 s); uld25 wipe 6.50%, 31 (4 / 7, +212); uld28 wipe 11.96%, 30
  (1 / 3, +164).
- B: uld2 wipe 11.39%, 29 (2 / 3, +157); uld5 wipe 16.74%, 28 (1 / 3, +143); uld8 wipe 14.44%, 29 (2 / 3, +157);
  uld11 wipe 26.92%, 29 (6 / 7, +59, phase 2 436 s); uld14 wipe 10.02%, 28 (1 / 2, +171); uld17 wipe 21.68%, 29
  (3 / 0, +73); uld20 kill 3 (0 / 0, +155); uld23 wipe 25.89%, 29 (8 / 4, +63); uld26 wipe 25.85%, 29 (5 / 3, +62,
  phase 2 434 s); uld29 wipe 12.38%, 28 (2 / 3, +163).
- C: uld3 wipe 3.80%, 30 (2 / 3, +212); uld6 kill 1 (0 / 1, none); uld9 wipe 25.51%, 30 (8 / 2, +61); uld12 wipe
  3.14%, 30 (2 / 3, +205); uld15 wipe 10.50%, 30 (0 / 3, +166); uld18 wipe 13.18%, 30 (3 / 4, +183); uld21 wipe
  14.69%, 30 (5 / 8, +154); uld24 wipe 12.33%, 26 (0 / 10, +189); uld27 wipe 26.06%, 30 (5 / 5, +79, phase 2 438 s);
  uld30 wipe 3.88%, 30 (2 / 5, +208).

By mechanic: Guardian melee 635, Shadow Nova 45, Death Ray 15, Lunatic Gaze 15, Drain Life 11, Grim Reprisal 8.

**Verdict on r34 (Deterrence at the mark's reach + 10 yd, cooling hunters drag later): working, kept.** Hunters
killed before the heal 2 of 29 shots (A 0 of 6, B 1 of 13, C 1 of 10) against window 55d's 4 of 27; Deterrence
pressed on 23 of 29 (16 of 27); no pressed shot struck before its press, 0 of 23 (2 of 16); shots made with
Deterrence cooling 7 of 29 (9 of 27). The two deaths (uld5, uld15) come from pulls with one cooling shot each; the
five shots struck before any press all went unpressed. Draggers of other classes killed before the heal rose to 26
of 259 (window 55d 14 of 292), outside r34's scope (Seen, not picked).

**Stop rules.** Not polished: clean A 3, B 1, C 1 of 10. Not stuck: r33 and r34 picked the hunter drag, r35 the
pile on the user's answer.

**Picked: the phase 3 collapse, built as the user's answer to Q7 (yes, 2026-11-26).** On one pile in window 56 the
heavier tank held a median mean of 3.3 Guardians to the first tank death against the other's 1.4, and of 442 first
takes by a tank 151 went to the tank holding fewer, 81 tied, 210 to the one holding more (`pile split`).

**The change** (Yogg-Saron files only, no shared code):

- `ULDUAR_YOGG_SARON_PHASE_3_PILE_SPOTS` (`YoggSaronCommon.cpp`): north (1998.17, −15.41, 325.11) and south
  (1998.10, −30.39, 324.97), each 7.5 yd from the melee spot (1998.54, −22.90) on the line to a portal spot the code
  already uses, 9 (1998.07, −13.36) and 8 (1997.69, −37.46); 14.98 yd apart, 20.6 and 18.5 yd from Yogg's middle,
  in his melee reach; z interpolated. Nearest lanes: north pile 13.2 yd from the north stage and 28.0 yd from the
  north-east drag spot (melee spot: 20, 33.7), south pile 12.5 yd from the south stage. **Not navprobed: the
  orchestrator must navprobe both before the window.**
- `YoggSaronPileSpot` (`YoggSaronTanks.cpp`): a tank's place among the group's tanks in group order (dead ones
  counted), mod 2; `yogg.pilespot`. `YoggSaronPhaseThreeSpot`, the 30 yd positioning leash, the control's 5 yd leash
  and its near-the-spot set use it.
- `YoggSaronLighterPile`: in the loose loop (not chain, swap-defer or shed taunts), a tank skips a loose Guardian
  while another tank holds fewer (a tie to the lower guid) and is at 50%+, on the platform, not dragging, returning
  or shedding, not stunned, charmed or silenced, with its taunt (`YoggSaronTauntSpellId`, now shared from
  `YoggSaronBeacon.cpp`) or Righteous Defense off cooldown; the deferral ends once the Guardian is within 15 yd of
  its victim (`…_PILE_SHARE_LAST_YD`): a human holding fewer has the job, and if no taunt comes the other tank
  still has ~1.4 s of the Guardian's run to take it.
- `YoggSaronPileHolds`: the hold target, the current-target check and the trigger's near-the-spot set skip
  Guardians on another tank; a tank whose target sits on the other tank and that holds none attacks Yogg in place
  (`yogg.tankhold` `yogg`), and the trigger fires on that target so the tank never walks into the other pile.

Same at 10 and 25, normal and hard mode; a human tank takes its slot in group order. Doc: `yogg-saron.md` "The
tanks in phase 3".

**Review fixes.** A tank dragger's `return` walked to the melee spot while its leash walked it to its pile, each
tick undoing the other (tanks returned 22 marks in window 56): `ReturnHealed` now walks to
`YoggSaronPhaseThreeSpot` (`YoggSaronActions.cpp`). `YoggSaronLighterPile` waited on a tank staged for a drag,
which holds none and never taunts while its stage node outranks the control (8 of 107 stage picks held a tank):
it now skips one (`YoggSaronTanks.cpp`).

**Next window must show:** `pile split` spots each tank within ~3 yd of its own (north and south); the means to the
first tank death closer than 3.3 / 1.4; first takes by the lighter tank over 60% (151 of 442); the first tank death
later (B median +149, C +183); fewer Guardian melee deaths than 21.2 a pull. Guards: fresh Guardians on a raider
before a tank held them no more than 278 of 452, raiders killed by a fresh Guardian no more than 25, and
`yogg.tankhold` `yogg` rare. If tanks stand off their spots or fall at the spot, check the navprobe first.

**Seen, not picked.** Non-hunter draggers killed before the heal 26 of 259 (window 55d 14 of 292). The collapses by
+80 s after a 434-439 s phase 2 (uld11, 22, 26, 27). Healer mana by +180 s and B's slow Yogg (State, differences
2-3).
