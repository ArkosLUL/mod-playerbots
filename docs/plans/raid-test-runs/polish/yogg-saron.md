# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-41
in `history/yogg-saron.md`. Pools `uld1`-`uld30`, ten copies of each design (pool n is A, B or C by (n−1) mod 3). A
report's deaths by mechanic count every pull, voided ones too: read verdicts off the valid pulls. Windows 56, 57,
59, 61 and 63 ran with no freeze, all 30 pulls valid. Traces are RaidObs schema v17 from window 61; a trace's
pet guids carry tag 2 (`guid >> 32`), temporary guardians and totems 1.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas. What kills: one nova from full on a 21-24k
  bar at a 10% resist roll (enhancement shaman, rogues), mostly with the bot's own button cooling (18 of 30 nova
  deaths, window 61), a third nova 6-9 s after two others, the handover walk.
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Death Rays (3 yd, 9 yd
  legs every 1.6 s) killed 12-14 a window until r40, 3 since. Brain room melee die to a Laughing Skull's gaze at
  5-7% after Grim Reprisal, on the regroup walk (3 in window 63), or to Brain Link. Phase 3 opens mid-stun with
  1-4 leftovers (window 63: 1 in 4 pulls, 2 in 11, 3 in 14, 4 in 1), in most a Crusher, which the ranged kill
  first; one at 50-95% holds them at a standby spot 35-52 s (uld2, 3, 4, 5: 171, 155, never, never). A fifth wave
  (window 61 B uld11, 20, 26) opens phase 3 with 5-11 tentacles and loses the pull.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee spot,
  one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9). Ranged take Guardians to 30% (the user's floor), heaviest pile first, lowest health within
  it (r38), and burn Yogg under 12% (r25); melee put ~65% on Yogg before it, ~21% on beacon-healed Guardians.
  Shadow Beacon every 45 s marks 3 Guardians, dragged to lanes; a dragger killed before the heal sends its mark
  into the pile. A lane heal also resets a leftover Corruptor by it (r41). Each tank holds its own pile 15 yd
  apart (r35), a loose Guardian going to the lighter pile by weight (r36). Tanks die in a 2-3 s burst, mostly
  0.5-17 s after a beacon heal. The first Lunatic Gaze lands at +7 s for 4 s.
- **The clock decides the pull, both ends** (r39, r41): all 19 kills of windows 59-63 crossed 12% by +150.3 s,
  but window 63's 12 in-time crossings gave 5 kills: the burn from 12% takes 55-75 s, and the 7 in-time wipes lost
  their first tank 16-66 s after crossing (Yogg at 2-8% at the end). Yogg's pace goes with melee damage, and
  **the melee alive at phase 3 decide it** (r40, r41): full melee 21 pulls in window 63, 11 in time, all 5 kills;
  one short 8, one in time (uld18, 144 s), three never.
- **The piles cannot be evened** (r37, r38): the paladin or warrior's second taunt keeps the heavier pile
  (3.4 Guardians against 1.8), and kills had less even piles. Closed by Q9 (a).

**Compositions on e976e0bd8 (window 63, ten pulls each, r40).** None meets the done rule (clean A 1, B 0, C 2).

| Design | Kills | Clean | 12% crossed by +150.3 s | First tank death (+s) | Never under 12% |
|---|---|---|---|---|---|
| A | uld28 0, uld1 12, uld7 13 | 1 | 4 of 10 (137-150) | 115-214, median 194; uld28 untouched | uld4, 16, 25 |
| B | none | 0 | 3 of 10 (132-146) | 73-217, median 171 | uld5 |
| C | uld15 0, uld6 5 | 2 | 5 of 10 (123-146) | 128-210, median 170; uld15 untouched | uld27 |

Kills over the last four builds (30 pulls each): 6, 9, 5, 5; clean 2, 5, 3, 3.

**Composition differences.**

1. **The paladin or warrior holds the heavier pile** in 29 of 30 and dies first in A 7 of 9, B 7 of 10, C 6 of 9
   (window 61).
2. **B's and C's healers run dry by +180 s** (window 55d); a B priest starts phase 3 at 2-36% mana in 5 of 10.
3. **B's Yogg is slowest**: 12% by +150 s in 7 of 30 over windows 59-63 (A 13, C 16). Window 63's B lost one
   pull's melee (uld5 2, uld11 1), so B's pace is slow with full melee too; its proper pets sat on Corruptors
   80-99% of phase 3 to 12% in 5 of 10 (window 63; r41's target).
4. **Collapses by +80 s**: windows 57, 59, 61, 63: 3, 0, 2 (uld11, uld26, fifth-wave pulls), 1 (uld5: a tank
   dead at +73 s, a 95% Crusher at phase 3).
5. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (e976e0bd8, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. Melee lost before phase 3: 10 melee dead at phase 3 in 9 pulls (Shadow Nova 4; the brain room 4: skull gaze
   after Grim Reprisal on the regroup walk 3, Brain Link 1; Death Ray 1; Consecration 1).
2. Phase 3 leftovers: proper pets 40-80% of phase 3 on a Corruptor a lane heal resets (7 pulls; fixed in r41,
   unread); a Crusher at 50-95% holding the ranged 35-52 s (4 pulls, none in time). Proper pets to 12%:
   Yogg 27%, Guardians 18% (r42, unread).
3. The burn after 12%: 7 wipes crossed in time and lost a tank 16-66 s later (Guardian melee 25.1 a pull).
4. B's phase 2 tentacle build-up (fifth waves, window 61).
5. The brain team's return: ~4 s standing in the first gaze.

Leads, not picked: the reprisal regroup walk facing a skull at 5-7% (uld4, uld30 died walking it, window 63);
Brain Link 26k of 40k on a brain room melee (uld18); nova deaths with the button ready (4 of 30) or pressed under
1 s before (3); a Corruptor by the ranged spot ranked under every Guardian, at 100% all phase (window 61 uld27,
3.4 yd); a warrior's Charge at Yogg's front on surfacing; healer mana by +180 s; a blood DK's Death Grip, never
cast. Older leads: history, rounds 17-20, 37.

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
- r35 two piles 15 yd apart (Q7), r36 piles weighed by Empowered stacks, r38 ranged on the heavier pile first
  (Q8 (a)): the piles did not even; kept as the user's answers (Q9 (a)).
- r37 a bot tank keeps its tank form all fight: fixed (bears 0 s out of form).
- r40 no walk toward a Death Ray (`yogg.ray*`), the ray cast cut covers channels, a walk booked on the other level
  dropped (`yogg.levelwalk`): fixed (Death Ray deaths 14 → 3, guarded walk-ins 28 → 2).
- r41 proper pets skip a leftover a staged lane's heal resets (10-man: north only) out of the ranged
  station's reach, over 40% (`YoggSaronPetLeftoverSpent`, `yogg.petguard` `spent`): unread.
- r42 without Thorim a proper pet with no killable leftover hits Yogg unless a swinging Crusher stands within
  25 yd of his back point (`YoggSaronPhase3PetYogg`, `yogg.petguard` `yogg`; Q10 (a)): unread.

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

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per composition on one build, whatever the deaths (window 63: kills A 3, B 0, C 2). Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians
to 30% and keep DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap
while the holder is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the lighter pile, the swap
kept for a tank under 50% (Q7); the ranged take the heavier pile's Guardians first, to 30%, lowest health first (Q8
(a)). Q9 (a) (2026-11-28): the pile work is closed, both piles, the weight routing and r38's order stay as they
are; the next rounds aim at Yogg's pace to 12% by +150 s, bugs first (melee lost before phase 3, B's phase 2
tentacle build-up, Death Rays on phase 2 walks, the brain team's return), a question when one needs a new tactic.
Q10 (a) (2026-11-28): in phase 3 proper pets with no killable leftover attack Yogg, not their owner's Guardian.
Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly one healer; a finished bot
waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals a reprisal-held bot
first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot tank breaks a
Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1 positions
from the measured orbits, one navprobed position change per round, the melee core first, picked only when it ranks
first. Phase 3 burn (Q3): under 12% the ranged leave the Guardians for Yogg. Healers hold the phase 3 melee spot at
a known cost. A feral druid drags last. Left alone by choice: the shaman's Reincarnation onto the stack, late
Guardians woken by the back line, the raid working the next Guardian while a low one waits out its gap. Q5 and Q6
dropped as overtaken by the refactor: ask again only if a window shows them anew.

**Open questions.** None.

## Round 42 (2026-11-28, no new window: window 63 on build e976e0bd8 is still the newest)

**Data.** Report `window63-yogg-saron.md` (30 pulls, all valid, r40 code); r41 merged since, never pulled.
Scratch over all 30: proper pets' phase 3 targets up to Yogg's 12% (now `--phase3` `proper pets to 12%`),
the leftover Crushers' distance from Yogg's back point at phase 3. Deaths by mechanic as round 41.

**Verdict on round 41: unread** (no pulls on it).

**Stop rules.** Not polished: clean A 1, B 0, C 2. Not stuck: this round builds the user's Q10 answer.

**Picked: Q10 (a), proper pets with no killable leftover attack Yogg.** Window 63's proper pets (trace pet
guids, tag 2) to 12%: Corruptor 52.4%, Yogg 27.1%, Guardian 17.5%, none 3.0% of pet-seconds. Yogg share per
pull 0% (uld2, 11, 13, 20, 22, 27: all on a lane Corruptor) to 92% (uld21); Guardians up to 58% (uld9), 38-39%
in uld6, 12, 18. PetAI keeps a live victim and no Guardian dies without Thorim, so a pet stays on whatever it
latched onto; r41 alone would hand the spent pets to their owner's Guardian.

**Fix.** `YoggSaronPhase3PetYogg` (`YoggSaronPhase3.cpp`): a proper pet, its owner off the brain level, phase 3,
no Thorim, Yogg alive, valid and without Shadow Barrier, and no swinging Crusher within 25 yd of Yogg's back
point (orientation + π at both combat reaches, where `PetAI::StartChase`'s π ± 45° angle sends a melee pet) or,
for a pet already in his melee range, of the pet. The pet guard (`YoggSaronActions.cpp`) unhushed: leftover
first, then Yogg, then the r41 spent handling; hushed by a Crusher: `elsewhere` is the leftover, then Yogg,
then the old chain. Its trigger also fires while such a pet's victim is not Yogg. `yogg.petguard` `yogg` ranks
after `leftover`, before `held`. With Thorim nothing changes: Guardians can die there and Q10 asked about the
fight without him. Window 63's leftover Crushers stood 23-68 yd from the back point, 2 of 26 within 25 yd
(uld14, uld19), both dead by +19 s. Reader: `--phase3` `proper pets to 12%` (pet-seconds by target and
`yogg.petguard` counts), tests `pet_target_kind`, `pet_seconds`.

**Next window.** `proper pets to 12%`: Yogg from 27% toward 90%+, Guardians near 0, Corruptor only on lane
leftovers under 40% before the first heal (r41); `yogg.petguard` `yogg` rows in every pull with a proper pet;
12% crossed earlier than window 63's full-melee median (~146 s without a lane leftover, ~160 s with). Guards:
Crush cones aimed at pets (`--crush`) not up, beacon draggers' pets hit (`--phase3` `on their pets at the
mark`) not up, lane leftovers under 40% still killed before the first heal.

**Review fix.** `AttackStart` with `IsCommandAttack` set never moves a non-passive pet off a live victim to a
unit its owner hasn't selected (`PetAI::CanAttack`), so the Yogg send failed for every pet on a Guardian or
Corruptor under a ranged owner, and so did the older leftover send (window 63: 62 pet-s on the owner's
Guardian while its `yogg.petguard` read `leftover` and a Corruptor lived). Both sends
now go through `CommandPetAttack`, which stops the pet first; `leftover` and `yogg` note only a pet that
took the target.
