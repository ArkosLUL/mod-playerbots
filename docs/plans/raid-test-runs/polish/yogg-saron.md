# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-35
in `history/yogg-saron.md`. Window 35 is the first on the professions rosters, so trends across it compare unlike
rosters. From window 53 the pools are `uld1`-`uld30`, ten copies of each design (pool n is A, B or C by (n−1) mod
3). A report's deaths by mechanic count every pull, voided ones too: read verdicts off the valid pulls. Windows 56
and 57 ran with no freeze, all 30 pulls valid.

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
  long phase 2 (434-546 s) came before 4 of window 56's 7 collapses and both of window 57's phase 2 wipes.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  (41-65 yd from the melee spot) and leaves stasis at +4 s onto a fixed melee (the roster's first), then heal threat
  sends it to a healer at the melee spot, one swing at 100% killing one at +5-10 s unless a tank taunts it first.
  A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9): ×17.2 full, ×6.4 at 30%. Ranged stop at
  30% (the user's floor) and burn Yogg under 12% (r25). Shadow Beacon every 45 s marks 3 Guardians, dragged to lanes;
  a mark runs ~12 yd/s, swings from ~10 yd and hits a dragger for 15-40k, and a dragger it kills before the heal
  sends it back into the pile, where the heal resets 5-16 Guardians. Each tank holds its own pile 15 yd apart (r35,
  Q7). Tanks swing between 30% and 100% every few seconds and die in a 2-3 s burst; in window 57 every first tank
  death (27 of 27) came 0.5-17 s after a beacon heal, mostly beacon 4 (~+190 s), when fresh Guardians and the three
  returned marks, all at full power, landed on one pile. A kill needs 12% by ~+145-190 s; from 12% Yogg falls
  0.13-0.19%/s, so the tanks must last ~65 s more.

**Compositions on 42db19dba (window 57, ten pulls each, r35).** None meets the done rule (clean A 1, B 0, C 1).

| Design | Kills | Clean | 12% crossed (+s) | First tank death (+s) | Never under 12% |
|---|---|---|---|---|---|
| A | uld1 7, uld7 8, uld25 4 | 1 | all 10, 135-178; 7 wipes at 2.2-7.3% | 164-205, median 197; uld25 untouched | none |
| B | uld20 21 | 0 | 149-180 (uld11, 14, 17, 20, 23) | 38-208, median 165 | uld2, 5, 8, 29; uld26 phase 2 wipe |
| C | uld9 2, uld15 10 | 1 | 135-163 (uld3, 6, 9, 12, 15, 18, 30) | 78-207, median 187 | uld21, 24; uld27 phase 2 wipe |

Kills over the last four builds (30 pulls each): 10, 9, 5, 6; clean 6, 4, 5, 2.

**Composition differences.**

1. **B and C lose the phase 3 race; A comes closest.** A's tanks (prot paladin + blood DK) last to a median +197 s;
   B's (prot warrior + bear) +165 s (window 56: +149), C's (prot paladin + bear) +187 s.
2. **B's and C's healers run dry by +180 s** (window 55d): the four healers' mana summed 0-138 (B) and 0-105 (C)
   against A's 74-229; C has no holy paladin.
3. **B's Yogg falls slowest** (window 55d): bigger leftover Crushers (median 44% at phase 3, A 22%) hold the ranged
   20-60 s, and the brain team took a median 36-38 s to reach the station in uld14 / uld20 (A 16 s).
4. **Collapses by +80 s**: window 56 seven, window 57 three (uld2 +62, uld24 +78, uld29 +38), each right after
   beacon 1 or 2. Window 57's phase 2 wipes (uld26 B after 444 s, uld27 C after 546 s): late brain waves took the
   Brain −3.0% and −0.9%, 5-6 reprisal deaths below.
5. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (42db19dba, 30 valid pulls).**

1. Phase 3 attrition collapse: 662 Guardian melee deaths (22.1 a pull, 23.6 per pull reaching phase 3; windows 54-56:
   18.9, 20.8, 21.2), after the first tank death, which follows a beacon heal and finds the dead tank holding the
   heavier pile by Empowered weight in 21 of 27, by head count in 13. Picked r35 (two piles), r36 (weighed piles).
2. Beacon heals reaching a pile: at 9 of the 27 first-death beacons the heal reached 7-16 other Guardians (marks
   0.2-5 yd from them: uld4, 6, 12, 13, 14, 16, 21, 23, 24); draggers killed before the heal 22 of 325 (window 56 28
   of 288).
3. Before phase 3: 45 deaths (window 56 87); novas 32, Death Ray 14.
4. Phase 2 wipes after a long phase 2 (difference 4).
5. Raiders killed in phase 3 before the first tank death: 43 (window 56 99), 7 by a fresh Guardian (25).

Leads, not picked: healer mana by +180 s (difference 2); leftover Crusher health and slow brain-team returns
(difference 3); a heavier tank taking a loose Guardian because the lighter one's taunt is cooling (73 of 105 such
takes on the count rule); the south tank (the lower guid, tie winner) carrying the heavier mean weight in 26 of 28
pulls; a mark nobody taunted reaching the pile; an uncut Drain Life holding a mark beside the pile; a late re-claim
(≤3 s left) pulling a freed mark to a bot at the pile; a phase 2 leftover Corruptor at 100% healed by every beacon;
the warrior's Challenging Shout and the bear's Challenging Roar never cast (their 6 s taunt adds no threat, 1161 /
5209 are aura 11 only). The shared fight state reads as missing after 2 s with no tick (`YOGG_SARON_STATE_STALE_MS`),
which only a stall reaches. Older leads: history, rounds 17-20.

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
  kept.
- r35 two piles 15 yd apart (Q7): working in part, kept. Tanks at their spots (median 2.9 yd), raiders killed by a
  fresh Guardian 25 → 7, phase 3 deaths before the first tank death 99 → 43, B's first tank death +149 → +165; A and
  C unchanged, Guardian melee deaths not fewer.
- r36 piles weighed by Empowered stacks, for the loose share and the swap (`YoggSaronPileWeight`): pending.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- Round 9's join of any live tentacle: joiners ended 53-85 yd out; narrowed in r12. A low-mana healer sent last
  (r13): withdrawn in r15.
- Melee stepping out of the phase 1 nova (findings doc): late on 44 of 74, woke Guardians.
- Holding the tanks' area damage in the phase 1 hold (r20): Guardians turned off a tank twice as often; backed out
  in r21.
- Hunters Misdirecting fresh Guardians onto a tank (r27, Q4): backed out in r28, 4 raiders killed by them.
- Sharing the piles by head count (r35): the count stayed even at the first tank death (5.3 against 5.0 Guardians
  not Weakened) while the dead tank's weight did not; replaced by weight in r36.

**User answers in force.** Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians
to 30% and keep DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap
while the holder is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the lighter pile, the swap
kept for a tank under 50%, positions derived from the code's or asked, navprobed by the orchestrator (Q7,
2026-11-26); if the split underperforms, fix how it is done rather than drop it, and ask only with evidence that it
cannot work. Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly one healer; a
finished bot waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals a
reprisal-held bot first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot
tank breaks a Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1
positions from the measured orbits, one navprobed position change per round, the melee core first, picked only when
it ranks first. Phase 3 burn (Q3, built in r25): under 12% the ranged leave the Guardians for Yogg. Healers hold the
phase 3 melee spot at a known cost. A feral druid drags last. Left alone by choice: the shaman's Reincarnation onto
the stack, late Guardians woken by the back line, the raid working the next Guardian while a low one waits out its
gap. Q5 and Q6 dropped as overtaken by the refactor: ask again only if a window shows them anew.

**Open questions.** None.

## Round 36 (2026-11-26, window 57 on build 42db19dba: round 35, no freeze)

**Data.** Reports `window57-yogg-saron.md` (30 pulls, all valid) and `window56-yogg-saron.md`. On all 60 traces:
`--phase3`; on window 57's 28 phase 3s `--burn`, the new `pile split`, scratch reads of each first tank death (piles
in its last 20 s, Guardians at 70%+ on the dead tank by origin, each first take's taker and the other tank's taunt,
health and drag state); `--phases` and `--brain` on uld26 and uld27.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death, first tank death +s):

- A: uld1 kill 7 (0 / 2, +194); uld4 wipe 7.33%, 29 (1 / 0, +183); uld7 kill 8 (1 / 0, +202); uld10 wipe 6.16%, 31
  (4 / 1, +201); uld13 wipe 2.18%, 30 (0 / 3, +197); uld16 wipe 6.06%, 32 (0 / 1, +174); uld19 wipe 7.13%, 33 (4 / 3,
  +164); uld22 wipe 2.70%, 32 (5 / 6, +200); uld25 kill 4 (1 / 3, none); uld28 wipe 4.32%, 31 (2 / 2, +205).
- B: uld2 wipe 19.12%, 27 (2 / 0, +62); uld5 wipe 16.23%, 29 (3 / 4, +148); uld8 wipe 15.27%, 28 (0 / 1, +153);
  uld11 wipe 3.81%, 29 (1 / 1, +165); uld14 wipe 5.18%, 31 (1 / 3, +193); uld17 wipe 2.54%, 31 (1 / 0, +181); uld20
  kill 21 (1 / 1, +208); uld23 wipe 5.48%, 31 (3 / 0, +207); uld26 phase 2 wipe after 444 s, 29; uld29 wipe 19.37%,
  31 (2 / 0, +38).
- C: uld3 wipe 5.60%, 30 (1 / 3, +201); uld6 wipe 4.20%, 30 (2 / 2, +187); uld9 kill 2 (1 / 0, +201); uld12 wipe
  5.18%, 31 (1 / 1, +184); uld15 kill 10 (2 / 1, +207); uld18 wipe 10.06%, 32 (2 / 2, +163); uld21 wipe 14.70%, 32
  (3 / 2, +128); uld24 wipe 15.82%, 30 (1 / 1, +78); uld27 phase 2 wipe after 546 s, 32; uld30 wipe 1.54%, 32 (0 / 0,
  +194).

By mechanic: Guardian melee 662, Shadow Nova 32, Death Ray 14, script kills 13 (brain room), Drain Life 10, Draining
Poison 10, Lunatic Gaze (skull) 9.

**Verdict on r35 (two piles): working in part, kept.** Against its checks: spots within ~3 yd, median 2.9 (28 of 56
within 3, 53 within 6; uld29's warrior 28.4 off, dead at +38). Means 3.3 / 2.1 (3.3 / 1.4). First takes by the
lighter tank 218 of 457, 48% (34%), short of 60%. First tank death: A median +197 (+201), B +165 (+149), C +187
(+183); collapses by +80 s 3 (7). Guardian melee deaths 22.1 a pull (21.2): not fewer. Guards held: fresh on a
raider 287 of 464 (278 of 452), raiders killed by a fresh Guardian 7 (25), `yogg.tankhold` `yogg` 48 in 28 pulls.
Kills 6 (5), clean 2 (5), but A's 7 wipes ended at 2.2-7.3% and 20 of 28 phase 3s crossed 12%.

**Stop rules.** Not polished: clean A 1, B 0, C 1. Not stuck: r35 and r36 pick the phase 3 collapse through the
split the user chose, each a different mechanism.

**Picked: the phase 3 collapse, why the split underperforms.** The split balances head count, but damage follows the
Guardians' Empowered stacks: in the 10 s before each first tank death the two tanks held 5.3 and 5.0 Guardians not
Weakened on average, the dead tank more in 13 of 27, while it held the heavier pile by weight in 21 of 27 (median
1.32×; uld18 88 vs 18, uld10 85 vs 51, uld20 87 vs 53). Every first tank death came 0.5-17 s after a beacon heal; of
the 84 Guardians at 70%+ on the dead tank 1 s before it died, 40 were fresh (taken within 25 s), 22 returned marks,
15 held, 5 healed in place, 2 swapped. The share sent them to the tank holding fewer: uld19's north tank, lighter by
count, took two returned marks at −10 and −6 s and died holding 98, 97, 90, 65 and 46% while the south held ten,
five of them under 15%. Weighed, the count rule's first takes
went 281 lighter, 35 tied, 141 heavier (457). Heavier takes on the count rule (105): the lighter tank's taunt cooling
73, dragging or off its spot 19, eligible 13 (Seen, not picked).

**The change** (Yogg-Saron files only, no shared code):

- `YoggSaronPile::Weight` (`YoggSaronPile.h`, native test): 10 + 18 per Empowered stack, clamped 0-9, in tenths of an
  unstacked swing (integers, so ties are exact).
- `YoggSaronPileWeight` (`YoggSaronTanks.cpp`): the sum over holdable Guardians on the tank, stacks from 65294
  (`SPELL_EMPOWERED`, `YoggSaronCommon.h`).
- `YoggSaronLighterPile` compares weights (tie to the lower guid). `YoggSaronTankSwapHolder` keeps the 3+ Guardian
  floor but takes the holder whose weight beats the taker's (and the heaviest of several) instead of its count.
- Reader: `pile split` now prints the first tank death, mean Guardians and mean weight on each tank to it, the weight
  in its last 10 s, and first takes by weight, then by count (`guardian_weight`, `pile_weight`, `lighter_split`,
  tested). Doc: `yogg-saron.md` "The tanks in phase 3".

Same at 10 and 25, normal and hard mode; a human tank's pile is weighed the same, its slot unchanged.

**Next window must show:** `first takes` by weight lighter over 70% (61%) and heavier under 100 (141); `weight in
its last 10 s` the dead tank heavier in fewer than 21 of 27, its ratio nearer 1 (median 1.32); the first tank death
later (A +197, B +165, C +187) and more of the wipes under 8% turned into kills; Guardian melee deaths under 22.1 a
pull. Guards: raiders killed by a fresh Guardian about 7, fresh on a raider about 62%, swaps not more frequent.

**Seen, not picked.** A heavier tank takes a loose Guardian mostly because the lighter one's taunt is cooling (73 of
105). Beacon heals reaching a pile at 9 of 27 first-death beacons. Phase 2 wipes after a 444-546 s phase 2 (uld26,
uld27). Healer mana by +180 s and B's slow Yogg (State, differences 2-3).
