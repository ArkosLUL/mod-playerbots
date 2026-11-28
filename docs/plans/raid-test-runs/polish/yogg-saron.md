# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-38
in `history/yogg-saron.md`. From window 53 the pools are `uld1`-`uld30`, ten copies of each design (pool n is A,
B or C by (n−1) mod 3). A report's deaths by mechanic count every pull, voided ones too: read verdicts off the
valid pulls. Windows 56, 57, 59 and 61 ran with no freeze, all 30 pulls valid. Traces are RaidObs schema v16 from
window 59, v17 from window 61 (postmortem `--idle` not comparable with older traces).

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
  fifth wave (window 61 B uld11, 20, 26: platform stock 2.0-4.2M at wave 1, 7.4-10.6M at wave 5) opens phase 3 with
  5-11 tentacles and loses the pull.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  (41-65 yd from the melee spot) and leaves stasis at +4 s onto a fixed melee (the roster's first), then heal threat
  sends it to a healer at the melee spot, one swing at 100% killing one at +5-10 s unless a tank taunts it first.
  Guardians run ~12 yd/s. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9): ×17.2 full, ×6.4 at
  30%. Ranged take Guardians to 30% (the user's floor), heaviest pile first, lowest health within it (r38), and burn
  Yogg under 12% (r25). Shadow Beacon every 45 s marks 3 Guardians, dragged to lanes; a mark swings from ~10 yd and
  hits a dragger for 15-40k, and a dragger it kills before the heal sends it back into the pile, where the heal resets
  5-16 Guardians. Each tank holds its own pile 15 yd apart (r35, Q7), a loose Guardian going to the lighter pile by
  Empowered weight (r36). Tanks die in a 2-3 s burst, mostly 0.5-17 s after a beacon heal.
- **The clock decides the pull** (r39, windows 59 and 61): all 14 kills crossed 12% by +150.3 s, none of the 36
  pulls crossing later or never killed, and the 10 that crossed in time but wiped lost the first tank at +132-195 s.
  Yogg falls 0.09-0.14%/s to 12%, 0.13-0.18%/s after; his pace goes with melee damage (phase 3 median 95k/s in the
  13 pulls crossing by +140 s, 69k/s in the 27 after +165 s or never).
- **The piles cannot be evened.** Not by taunts (r37): the tank with a second taunt (A/C prot paladin's Righteous
  Defense, B prot warrior's Vigilance resets) takes what comes loose while the other's single 8 s taunt (blood DK
  Dark Command, bear Growl, ~1 per 11 s) cools. Not by damage (r38): the gap is head count, 3.4 Guardians against
  1.8, and even at the floor 3.4 × 6.4 outweigh the lighter pile's mean 18.2. Nor does evenness decide the pull:
  kills had less even piles (median weight ratio 1.80 / 1.56 against wipes' 1.38 / 1.47, windows 61 / 59).

**Compositions on 26ff1522a (window 61, ten pulls each, r37 + r38).** None meets the done rule (clean A 2, B 0, C 1).

| Design | Kills | Clean | 12% crossed by +150 s | First tank death (+s) | Never under 12% |
|---|---|---|---|---|---|
| A | uld7 2, uld25 2 | 2 | 5 of 10 (133-172) | 144-208, median 176; uld25 untouched | uld19 |
| B | none | 0 | 2 of 10 (147-182) | 62-201, median 146 | uld5, 8, 11, 20, 26 |
| C | uld9 4, uld15 20, uld21 11 | 1 | 5 of 10 (133-183) | 89-202, median 159; uld9 untouched | uld27, 30 |

Kills over the last four builds (30 pulls each): 5, 6, 9, 5; clean 5, 2, 5, 3.

**Composition differences.**

1. **The paladin or warrior holds the heavier pile** in 29 of 30 (30 of 30 in window 59) and dies first in A 7 of
   9, B 7 of 10, C 6 of 9.
2. **B's and C's healers run dry by +180 s** (window 55d: A 74-229 summed, B 0-138, C 0-105); a B priest starts
   phase 3 at 2-36% mana in 5 of 10 (window 61).
3. **B's Yogg is slowest**: 12% by +150 s in 4 of 20 over windows 59 and 61 (A 9, C 11); window 55d's B leftover
   Crushers (median 44% at phase 3, A 22%) held the ranged 20-60 s.
4. **Collapses by +80 s**: window 57 three, window 59 none, window 61 two (uld11, uld26, both fifth-wave pulls).
5. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (26ff1522a, 30 valid pulls).**

1. Phase 3 collapse: 732 Guardian melee deaths (24.4 a pull; windows 56-59: 21.2, 22.1, 21.9), after the first tank
   death; lost on the clock (above). Picked r35-r38 on pile balance, closed by r39's evidence: Q9.
2. Phase 3 deaths before the first tank death: 74 (71); raiders killed by a fresh Guardian 20 (21, same reader).
3. Before phase 3: 62 deaths (58); Shadow Nova 30, Death Ray 14 (7 of 8 hits read came on a bot walking `yogg-saron
   phase 2 spacing action`).
4. B's fifth portal wave (window 61 uld11, 20, 26; window 59 none): the platform's tentacle stock outgrows its damage
   from wave 1.

Leads, not picked: healer mana by +180 s (difference 2); the brain team reaching the station a median 13-21 s into
phase 3; a blood DK's Death Grip, never cast by the control (`CastYoggSaronTaunt`: Dark Command only); a mark
nobody taunted reaching the pile; an uncut Drain Life holding a mark beside the pile; a late re-claim (≤3 s left)
pulling a freed mark to the pile; a phase 2 leftover Corruptor healed by every beacon. Older leads: history, rounds
17-20 and 37.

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
- r19 back-line dodges stay outside the band: fixed. r20 AoE hold by `HitsNeighbours`: fixed for non-tanks. r21
  tanks keep their area threat under the phase 1 and leftover hold: fixed.
- r22 reader on the measured orbits (Q1 step 1). r23 a free low Guardian takes the phase 1 focus back: kept.
- r24 a warrior tank keeps Vigilance on the other tank: kept. r25 ranged burn Yogg under 12% (Q3): kept.
- r26 at most living tanks − 1 bot tanks drag a mark: fixed. r28 no dragger whose pet an unmarked Guardian hits:
  fixed. r29 a bot tank faces its pile: kept. r30 a drag's `missed` waits past a hidden Drain Life: kept.
- r31 Army of the Dead held in phase 3: kept. r32 a shedding holder at 70%+ taunts a Guardian on a raider: kept.
- r33-r34 a hunter dragger's Deterrence at the mark's reach + 10 yd, cooling hunters drag last: working, kept.
- r35 two piles 15 yd apart (Q7): working in part, kept (spots held; raiders killed by a fresh Guardian 25, 7, 17).
- r36 piles weighed by Empowered stacks (`YoggSaronPileWeight`): not working, kept as the right measure.
- r37 a bot tank keeps its tank form all fight (`yogg-saron tank form hold`): fixed (bears 0 s out of form).
- r38 phase 3 ranged without Thorim pick the heaviest pile's Guardian first (Q8 (a), `YoggSaronPile::HitsFirst`,
  `yogg.p3pile`): not working (heavier share 65.9% → 72.5%, weight ratio 1.49 → 1.50), kept as the user's answer.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- Round 9's join of any live tentacle: joiners ended 53-85 yd out; narrowed in r12. A low-mana healer sent last
  (r13): withdrawn in r15.
- Melee stepping out of the phase 1 nova (findings doc): late on 44 of 74, woke Guardians.
- Holding the tanks' area damage in the phase 1 hold (r20): Guardians turned off a tank twice as often; backed out
  in r21.
- Hunters Misdirecting fresh Guardians onto a tank (r27, Q4): backed out in r28, 4 raiders killed by them.
- Sharing the piles by head count (r35): replaced by weight in r36.
- The heavier tank waiting out the lighter one's taunt cooldown until the 15 yd ring (r37 draft): at ~12 yd/s it
  would have moved 9 of 214 takes off a raider; dropped.

**User answers in force.** Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians
to 30% and keep DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap
while the holder is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the lighter pile, the swap
kept for a tank under 50%, positions derived from the code's or asked, navprobed by the orchestrator (Q7,
2026-11-26); if the split underperforms, fix how it is done rather than drop it, and ask only with evidence that it
cannot work. Q8 (a) (2026-11-28): the ranged take the heavier pile's Guardians (by Empowered weight) first, still to
30% lowest health first; the routing and the two-pile split stay. Phase 2 goal: start phase 3 with at most one
Crusher. Brain team melee first, exactly one healer; a finished bot waits at the stage unless a live tentacle stands
within 40 yd of it; the room healer heals a reprisal-held bot first; exit lead 1.2×; the swap deferral covers any
Guardian on a raider. Diminish Power: a bot tank breaks a Crusher's channel once bots carrying its stack are below
(Q2). Cloud geometry (Q1): re-derive phase 1 positions from the measured orbits, one navprobed position change per
round, the melee core first, picked only when it ranks first. Phase 3 burn (Q3, built in r25): under 12% the ranged
leave the Guardians for Yogg. Healers hold the phase 3 melee spot at a known cost. A feral druid drags last. Left
alone by choice: the shaman's Reincarnation onto the stack, late Guardians woken by the back line, the raid working
the next Guardian while a low one waits out its gap. Q5 and Q6 dropped as overtaken by the refactor: ask again only
if a window shows them anew.

**Open questions.** Q9 (r39, below): after Q7's evidence, stop evening the piles and turn phase 3 work to Yogg's
pace to 12%? Recommended (a).

## Round 39 (2026-11-28, window 61 on build 26ff1522a: rounds 37 and 38, no freeze)

**Data.** Report `window61-yogg-saron.md` (30 pulls, all valid). On all 30: `--forms`, `--phase3`, `--burn`, the
last two also on window 59's 30 as a same-reader baseline; `--tentacles --brain` on uld2, 11, 20, 26; `--crush` on
uld1, 3, 18, 29. Scratch (both windows): bear Growls and deaths to the first tank death, pile balance and the 12%
crossing against the outcome.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death, first tank death +s):

- A: uld1 wipe 3.96%, 32 (2 / 4, +195); uld4 wipe 9.91%, 32 (1 / 6, +173); uld7 kill 2 (0 / 0, +170); uld10 wipe
  8.26%, 32 (1 / 4, +168); uld13 wipe 6.88%, 32 (4 / 1, +176); uld16 wipe 4.56%, 31 (3 / 0, +208); uld19 wipe
  17.62%, 33 (5 / 4, +144); uld22 wipe 3.46%, 32 (0 / 2, +189); uld25 kill 2 (0 / 2, none); uld28 wipe 5.67%, 32
  (3 / 3, +182).
- B: uld2 wipe 8.31%, 30 (0 / 1, +200); uld5 wipe 12.26%, 30 (3 / 0, +188); uld8 wipe 22.58%, 31 (3 / 4, +108);
  uld11 wipe 27.87%, 30 (4 / 10, +65); uld14 wipe 3.86%, 31 (3 / 2, +201); uld17 wipe 8.67%, 31 (1 / 1, +132); uld20
  wipe 19.12%, 30 (1 / 1, +108); uld23 wipe 7.27%, 30 (0 / 2, +192); uld26 wipe 26.76%, 30 (6 / 3, +62); uld29 wipe
  7.18%, 31 (1 / 1, +160).
- C: uld3 wipe 9.51%, 32 (4 / 4, +200); uld6 wipe 7.10%, 32 (1 / 2, +158); uld9 kill 4 (1 / 3, none); uld12 wipe
  6.39%, 32 (0 / 2, +201); uld15 kill 20 (0 / 2, +198); uld18 wipe 11.39%, 32 (3 / 1, +147); uld21 kill 11 (3 / 2,
  +202); uld24 wipe 3.56%, 32 (0 / 3, +154); uld27 wipe 20.81%, 32 (5 / 0, +89); uld30 wipe 12.22%, 32 (4 / 4,
  +159).

By mechanic: Guardian melee 732, Shadow Nova 30, Death Ray 14, Drain Life 12, Lunatic Gaze 15, Crush 5.

**Verdict on r37 (bot tanks held in their tank form): fixed, kept.** `--forms`: every bot bear 0 s out of Dire Bear
Form in all 20 B and C pulls (window 59: 127 windows, 22-80 s a pull), 2-9 hold vetoes a pull; warriors and
paladins 0 s. Bear Growls to the first tank death B 129, C 154 (165, 158), one per ~11 s both times (B's first
tank deaths came earlier).

**Verdict on r38 (phase 3 ranged hit the heavier pile first, Q8 (a)): not working, kept as the user's answer.** The
order acts: `yogg.p3pile` `heavier` picks in all 27 pulls with the line (5-54 each); ranged damage into Guardians to
the first tank death on the heavier pile 72.5% pooled (65.9%, same reader), per pull 57-88%. The piles did not move:
the paladin or warrior heavier by mean weight in 29 of 30 (30), median ratio 1.50 (1.49); first tank death A +176
(+190), B +146 (+180), C +159 (+157); Guardian melee 24.4 a pull (21.9; one build, no regression call). Guards:
ranged into Guardians 11.5M a pull (13.1M), 12.8M over the 27 with any (the fifth-wave pulls had none); phase 3
deaths before the first tank death 74 (71); raiders killed by a fresh Guardian 20 (21); A crossed 12% at +133-172 s
(130-182), uld19 never.

**Why damage cannot even the piles.** The gap is head count: to the first tank death the heavier pile held 3.4
Guardians against 1.8 (window 59 3.5 / 2.0), at 8.65 weight each against 9.96 (7.96 / 9.45): already lower, still
over the floor as spawns and returned marks outrun the ranged, and even at the floor (6.4) 3.4 weigh 21.8 against
the lighter pile's mean 18.2. Without Thorim none dies, so only taunts move the count (r37: at their supply).

**Stop rules.** Not polished: clean A 2, B 0, C 1. The phase 3 collapse was picked r35-r38 and stays; Q7 waives the
stuck rule for the split until there is evidence it cannot work. This round brings that evidence and asks Q9.

**Picked: open failure 1, what decides the phase 3 collapse.** Not evenness: kills had less even piles (median
weight ratio 1.80 against 1.38 for wipes; window 59 1.56 / 1.47), and the ratio does not track the first tank death
(rank correlation +0.20; window 59 −0.04). The clock does: all 14 kills of windows 59 and 61 crossed 12% by +150.3 s;
none of the 36 crossing later or never killed; the 10 wipes that crossed in time lost the first tank at +132-195 s.
Yogg's pace goes with melee damage (phase 3 median 95k/s, 83-117, in the 13 pulls crossing by +140 s; 69k/s, 12-90,
in the 27 after +165 s or never; over the whole phase, so a collapse lowers it too). B crosses in time least (4 of 20;
A 9, C 11). B's worst: uld11, 26 and 20 needed a fifth portal wave (window 59 none), the platform's tentacle stock
climbing from 4.2 / 2.6 / 2.0M at wave 1 to 10.6 / 9.1 / 7.4M at wave 5, and opened phase 3 with 11, 8 and 5
tentacles; the ranged spent phase 3 91, 94 and 87% on tentacles, the first tank died at +65, +62 and +108 s.

A plan question: Q7 asks for this evidence before the split's goal changes.

**Q9. The two piles cannot be evened, and evening them does not win: what should phase 3 work target?** Taunts
(r37) and ranged damage (r38) both failed, because the paladin or warrior's second taunt keeps putting more
Guardians on its pile and none can die without Thorim. Kills came with less even piles, while every kill of the last
60 pulls had Yogg under 12% by +150 s into phase 3 and no later pull killed. The choice sets what the next rounds
change.

- (a) Close the pile work: keep both piles, the weight routing and r38's order as they are, and point the next
  rounds at Yogg's pace to 12%: bugs first (melee lost before phase 3, B's phase 2 tentacle build-up, Death Rays on
  phase 2 spacing walks, the brain team's 13-21 s return), a question when one needs a new tactic.
- (b) Keep evening by taunts: the lighter tank spends a ready taunt with nothing loose on the other pile's heaviest
  Guardian, and a blood DK adds Death Grip (A only). Neither gives B's or C's bear a second taunt.
- (c) Back to one pile (Q7's fallback): one pile had kills 10, 9, 5 and clean 6, 4, 5 (windows 55, 55d, 56), two
  piles 6, 9, 5 and 2, 5, 3 (57, 59, 61), no clear difference.

Recommended: (a), since it works on the one condition every kill met.

**Seen, not picked.** Death Ray 14: of 8 hits listed in uld1, 3, 18, 29, 7 came on a bot walking `yogg-saron phase 2
spacing action`, 4 of them deaths, the eighth a grabbed bot. B's priest at 2-36% mana at phase 3 in 5 of 10. The
brain team reaches the station a median 13-21 s into phase 3.

**Next window.** No change: a window on this build adds samples to the r38 verdict and the 12% gate; the next round
starts from Q9's answer.
