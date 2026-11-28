# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-44
in `history/yogg-saron.md`. A report's deaths by mechanic count every pull, voided ones too: read verdicts off the
valid pulls. Traces are RaidObs schema v17; pet guids carry tag 2 (`guid >> 32`), temporary guardians and totems
1. Snapshot rows carry no damage column for pets. Since core 36aa5ea3b (window 64) a phase 1 Guardian casts its
Shadow Nova on the killing hit and dies 100 ms later.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas. What kills (window 66: 52 nova deaths in 20
  of 30 pulls, window 65: 41): the enhancement shaman's 23.5k bar against a 23.4-23.9k unresisted nova
  (Reincarnation brings him back, so he dies twice), Fervor holders, a second nova inside 6.5 s.
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Brain room melee die
  to a Laughing Skull's gaze, Grim Reprisal, Brain Link, or a Corruptor's Curse of Doom carried in (12 s fuse, no
  decurser below). Phase 3 opens mid-stun with 0-3 leftovers: a Crusher at 5-73% and a Corruptor that spawned
  7:40-8:00 at 90-100% in most. A fifth wave or a short platform loses the pull (window 66 uld24: six waves, no
  phase 3).
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee spot,
  one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9): a full one hits a non-tank for 30-75k. Ranged take Guardians to 30% (the user's floor),
  heaviest pile first, lowest health within it (r38), and burn Yogg under 12% (r25); melee put ~60% on Yogg before
  it. Shadow Beacon every 45 s (+45, ~90, ~137, ~183) marks 3 Guardians, dragged to lanes; claims go tanks, covered
  paladins and DKs, ready hunters (r45), bare paladins and DKs; a dragger dead before the heal returns its mark to
  the pile, which the heal resets. Each tank holds its own pile 15 yd apart (r35), a loose Guardian going to the
  lighter pile by weight (r36). Tanks die in a 2-3 s burst, mostly 0.5-17 s after a beacon heal. Yogg has 57.2M.
- **The clock decides the pull** (r39, r41): every kill of windows 59-66 crossed 12% by +159.2 s, all but two by
  +150.3 s; the burn from 12% takes 55-68 s and the tanks die 150-205 s into phase 3, mostly on the third or fourth
  beacon.

**Compositions on 8b01793b7 (window 66, ten counted pulls each, r44).** None meets the done rule (kills A 3, B 2, C 3).

| Design | Kills (deaths) | 12% by +150.3 s | Never under 12% | Tanks dead by +80 s |
|---|---|---|---|---|
| A | uld25 5, uld16 7, uld1 15 | 4 of 10 (122-146) | none | none |
| B | uld17 1, uld14 2 | 3 of 10 (140-147) | uld8, 11, 23, 29 | uld11, uld23 (uld26 soulstoned) |
| C | uld15 2, uld18 5, uld21 12 | 6 of 10 (140-148) | uld24 (no phase 3), uld27 | none |

Kills over the last four builds (30 pulls each): 8, 5, 9, 5; clean 5, 3, 5, 3.

**Composition differences.**

1. **The paladin or warrior holds the heavier pile** in 29 of 30 and dies first in A 7 of 9, B 7 of 10, C 6 of 9
   (window 61).
2. **B's and C's healers run dry by +180 s** (window 55d); a B priest starts phase 3 at 2-36% mana in 5 of 10.
3. **B's Yogg is slowest**: 12% by +150 s in 16 of 60 over windows 59-66 (A 31, C 31).
4. **Collapses by +80 s**: windows 57, 59, 61, 63, 64, 65, 66: 3, 0, 2, 1, 1, 4, 2.
5. **A's bare draggers die most**: on 40%+ marks 5 of 8 (B 0 of 3, C 1 of 4, window 66); A has three paladin or
   DK backups, B and C four.
6. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (8b01793b7, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. The burn after 12%: 7 of 13 in-time crossings (122-148 s) wiped, tanks dead 151-197 s into phase 3; five at
   1.7-3.3% (uld3, 4, 5, 9, 13, tanks dead 39-62 s after 12%). Lead: what kills the tanks on the fourth beacon.
2. Phase 3 raiders dead before the first tank death: fresh Guardians 20 (window 65: 33), beacon draggers 17 of 317
   taunts (25 of 298).
3. Melee lost before phase 3: phase 1 novas 52 in 20 pulls, the brain room and Death Rays under 10.
4. Phase 2 tentacle build-up: uld24 (C) six waves and no phase 3; B never under 12% in 4.
5. Phase 3 leftovers: a Corruptor holding the pets (Q11 (b): faster, if it matters); a Crusher at 72-73% holding the
   ranged ~40 s (window 64).
6. The brain team's return: ~4 s standing in the first gaze.

Leads, not picked: Fervor holders parked at the handover anchor while a Guardian under 50% lives within 17 yd
(window 64 uld3, 15, 25); a blood DK's Death Grip, never cast. Older: history, rounds 17-20, 37.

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
- r35 two piles 15 yd apart (Q7), r36 weighed by Empowered stacks, r38 ranged on the heavier pile first (Q8
  (a)): still uneven; kept (Q9 (a)).
- r37 a bot tank keeps its tank form all fight (bears 0 s out of form): fixed.
- r40 no walk toward a Death Ray (`yogg.ray*`), the ray cast cut covers channels, a walk booked on the other level
  dropped (`yogg.levelwalk`): fixed (Death Ray deaths 14 → 1-8).
- r41 proper pets skip a leftover a staged lane's heal resets, over 40% (`yogg.petguard` `spent`): fixed.
- r42 without Thorim a proper pet with no killable leftover hits Yogg (Q10 (a)): fixed (pets on Guardians to 12%
  17.5% → 0-2%).
- r43 a paladin casts Hand of Sacrifice for a nova only while its own coming nova plus 30% of the victim's leaves
  it alive (`YoggSaronSacrificeAffordable`, `yogg.sachold`): fixed (melee casts 40 → 5, casters dead inside 6 → 1).
- r44 marks, fullest first, to the best-covered claiming draggers; a dragger's Avenging Wrath held while Divine
  Protection is ready; no beacon Hand of Sacrifice from a busy paladin (`yogg.dragcover`): working (bare claims on
  40%+ marks 27 → 15, their deaths 10 → 6; draggers dead before the heal 25 → 17).
- r45 ready hunters claim before bare paladins and DKs (Q12 (a)); a dragging, returning or held paladin keeps its
  class `hand of sacrifice on party` (`yogg-saron dragger sacrifice hold`): unread.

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

## Round 45 (2026-11-28, window 66 on build 8b01793b7: round 44, 12 pulls voided by a freeze)

**Data.** Report `window66-yogg-saron.md` (42 pulls; the first 12 voided by a 12.8 s freeze 22 s in and
re-pulled, 30 counted). All 30 counted traces read with `--phase3` and `--burn`, then again with the new
`--phase3` lines. Scratch over the 30: deaths by mechanic on counted pulls only; paladin draggers' Avenging Wrath
before their deaths; phase 3 Hand of Sacrifice by caster drag state and the action that cast it; bare paladin and
DK claims on 40%+ marks against each hunter's Deterrence casts.

**Deaths (counted pulls).** Guardian melee 645 (the wipes), phase 1 Shadow Nova 52 in 20 pulls, Draining Poison 9
(uld23, uld24), Squeeze 8 (uld24 6), script kill 7, Lunatic Gaze 8, Curse of Doom 3, Psychosis 3, Drain Life 3,
Death Ray 2, Deafening Roar 2, Sara's Blessing 2, Grim Reprisal 1, Divine Sacrifice 1. Per pull: the report. Phase 3
before the first tank death: fresh Guardians 20, draggers before the heal 17.

**Verdict on r44: working, A, B and C alike; the guards hold.** Bare claims on 40%+ marks 27 → 15 (A 8, B 3, C 4),
dead before the heal 10 → 6 (A 5, B 0, C 1); covered claims on 40%+ 4 of 58 dead (guard: 11 of 56); draggers
killed before the heal 25 of 298 → 17 of 317 taunts (A 7 of 122, B 3 of 97, C 7 of 98). Paladin draggers dead
before the heal 5, none with Avenging Wrath cast in the 30 s before. Beacon externals by a dragging paladin 0 (19
dragging or returning in window 65); 6 came within 8 s of the caster's release, which the code's returning test
(the Guardian still on it) allows. Its class `hand of sacrifice on party` (relevance 93) still fired 3 times
(below). 12% by +150.3 s 13 (14); kills 5 → 8.

**Stop rules.** Not polished: kills A 3, B 2, C 3. Not stuck: drags picked in r44 and now r45 (the user's Q12).

**Picked: the user's Q12 (a), built.** The new `--phase3` `hunters passed` line: at 68 of 78 bare paladin and DK
claims a bot hunter stood alive, unclaimed, unheld, shot ready, Deterrence uncast for 90 s (A 29 of 37, B 18 of 20,
C 21 of 21), 10 of them on 40%+ marks (A 4, B 2, C 4). uld7 (A) 11:25.6: DK Uldbah on a 77% mark died +6.1 s,
paladin Uldban on 61% +7.9 s, both bare, with Uldbau's Deterrence ready; the pull wiped at 4.24%. uld22 (A)
10:29.5: DK Uldqah on 65% died +3.2 s, Uldqaj's Deterrence ready. Hunter claims this window: 27, covered 0 of 23
dead, cooling 1 of 4. Root cause: `YoggSaronBeaconDraggerOrder` (`YoggSaronBeacon.cpp:211-214` before this round)
appended bare paladins and DKs before every hunter.

**Second, small and independent: a busy paladin's class Hand of Sacrifice.** r44 held only the beacon external;
`hand of sacrifice on party` from the paladin class strategy has no such guard: uld20 (B) Uldoan, dragging, cast it
on Uldoas 11:36.7 on arrival at his lane and died 11:38.2 before the heal; uld6 (C) Uldwao 10:33.8 mid-walk; uld29
(B) Uleeaw 0.5 s after his release, dead within 12 s.

**Fix.** The order is now tanks, covered paladins and DKs, hunters with Deterrence ready, bare paladins and DKs,
cooling hunters, bears; the claim still ranks the first draggers by cover (a ready hunter is covered) and gives
marks highest health first, so a ready hunter takes the mark a bare paladin or DK would have. Staging uses the same
order, Deterrence ready by the beacon. `YoggSaronPaladinSacrificeHeld` (paladin dragging, returning or under a
healed Guardian) feeds both the beacon external's skip and `yogg-saron dragger sacrifice hold` (`Role::NonTank`,
`hand of sacrifice on party`). Same at 10 man (one mark, the tank slot first) and 25, normal and hard mode; humans
never drag. Reader: `--phase3` `hunters passed`, `hunter claims` (`hunters_passed`, test
`test_hunters_passed_lists_free_ready_hunters_at_each_bare_paladin_or_dk_claim`).

**Next window.** `hunters passed`: a free ready hunter at few of the bare claims (68 of 78), bare paladin and DK
claims well under 78, bare 40%+ deaths under 6; `hunter claims` up from 27 with at most 2 dead; no `hand of
sacrifice on party` by a dragging or returning paladin (3). Guards: draggers killed before the heal at most 17 of
~317; 12% by +150.3 s at least 13.
