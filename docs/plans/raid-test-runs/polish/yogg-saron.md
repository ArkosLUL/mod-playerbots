# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-39
in `history/yogg-saron.md`. Pools `uld1`-`uld30`, ten copies of each design (pool n is A, B or C by (n−1) mod 3). A
report's deaths by mechanic count every pull, voided ones too: read verdicts off the valid pulls. Windows 56, 57,
59 and 61 ran with no freeze, all 30 pulls valid. Traces are RaidObs schema v17 from window 61.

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
  legs every 1.6 s) killed 12-14 a window, most on a walk that took the bot in (r40). Phase 3 opens mid-stun with
  1-5 tentacles, in most a Crusher at 2-100%, which the ranged kill first. A fifth wave (window 61 B uld11, 20, 26:
  platform stock 2.0-4.2M at wave 1, 7.4-10.6M at wave 5) opens phase 3 with 5-11 tentacles and loses the pull.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee spot,
  one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9). Ranged take Guardians to 30% (the user's floor), heaviest pile first, lowest health within
  it (r38), and burn Yogg under 12% (r25). Shadow Beacon every 45 s marks 3 Guardians, dragged to lanes; a dragger
  killed before the heal sends its mark into the pile. Each tank holds its own pile 15 yd apart (r35), a loose
  Guardian going to the lighter pile by weight (r36). Tanks die in a 2-3 s burst, mostly 0.5-17 s after a beacon
  heal. The first Lunatic Gaze lands at +7 s for 4 s; the brain team's melee surface 74 yd from the melee spot at
  +3.2 s and reach it a median +16.3 s, standing ~4 s on the way (the gaze, in the walks read).
- **The clock decides the pull** (r39): all 14 kills of windows 59 and 61 crossed 12% by +150.3 s, none of the 36
  crossing later or never killed. Yogg's pace goes with melee damage, and **the melee alive at phase 3 decide it**
  (r40, window 61): full melee 20 pulls, 12 crossed by +150 s and all 5 kills; one melee short 6, none in time (152,
  157, 168 s, three never); two or more short 4, never.
- **The piles cannot be evened** (r37, r38): the paladin or warrior's second taunt keeps the heavier pile
  (3.4 Guardians against 1.8), and kills had less even piles. Closed by Q9 (a).

**Compositions on 26ff1522a (window 61, ten pulls each, r37 + r38).** None meets the done rule (clean A 2, B 0, C 1).

| Design | Kills | Clean | 12% crossed by +150 s | First tank death (+s) | Never under 12% |
|---|---|---|---|---|---|
| A | uld7 2, uld25 2 | 2 | 5 of 10 (133-172) | 144-208, median 176; uld25 untouched | uld19 |
| B | none | 0 | 2 of 10 (147-182) | 62-201, median 146 | uld5, 8, 11, 20, 26 |
| C | uld9 4, uld15 20, uld21 11 | 1 | 5 of 10 (133-183) | 89-202, median 159; uld9 untouched | uld27, 30 |

Kills over the last four builds (30 pulls each): 5, 6, 9, 5; clean 5, 2, 5, 3.

**Composition differences.**

1. **The paladin or warrior holds the heavier pile** in 29 of 30 and dies first in A 7 of 9, B 7 of 10, C 6 of 9.
2. **B's and C's healers run dry by +180 s** (window 55d); a B priest starts phase 3 at 2-36% mana in 5 of 10.
3. **B's Yogg is slowest**: 12% by +150 s in 4 of 20 over windows 59 and 61 (A 9, C 11). B lost the most melee
   before phase 3 (window 61: 11 of the 17, in uld5, 11, 14, 20, 26).
4. **Collapses by +80 s**: window 57 three, window 59 none, window 61 two (uld11, uld26, both fifth-wave pulls).
5. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (26ff1522a, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. Melee lost before phase 3: 17 melee dead at phase 3 in 10 pulls (Shadow Nova 7, the brain room 6: a Laughing
   Skull's gaze after Grim Reprisal 5, Grim Reprisal 1; Death Ray, Crush, Squeeze, Draining Poison 1 each).
2. Death Rays: 14 deaths (12 bursts), 28 of 38 hits on a walk into the ray. Fixed in r40, unread.
3. B's fifth portal wave (window 61 uld11, 20, 26): the platform's tentacle stock outgrows its damage from wave 1.
4. The brain team's return: 0.8 s lost to the exit walk's booking (r40), ~4 s standing in the first gaze.
5. Phase 3 collapse after the first tank death (Guardian melee 24.4 a pull), lost on the clock.

Leads, not picked: nova deaths with the button ready (4 of 30) or pressed under 1 s before (3); the brain room's
reprisal-then-skull deaths (a rogue's poisons on the Influence Tentacle, then the walk to regroup facing a skull,
uld19); a warrior's Charge at Yogg's front on surfacing, then the walk round; healer mana by +180 s; a blood DK's
Death Grip, never cast; a phase 2 leftover Corruptor healed by every beacon. Older leads: history, rounds 17-20, 37.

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
- r40 no walk toward a Death Ray (portal walk, body detour, reach; `yogg.ray*`), the ray cast cut covers
  channels, a walk booked on the other level dropped after a teleport (`yogg.levelwalk`): unread.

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
kept for a tank under 50% (Q7); the ranged take the heavier pile's Guardians first, to 30%, lowest health first (Q8
(a)). Q9 (a) (2026-11-28): the pile work is closed, both piles, the weight routing and r38's order stay as they
are; the next rounds aim at Yogg's pace to 12% by +150 s, bugs first (melee lost before phase 3, B's phase 2
tentacle build-up, Death Rays on phase 2 walks, the brain team's return), a question when one needs a new tactic.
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

## Round 40 (2026-11-28, no new window: window 61 on build 26ff1522a is still the newest)

**Data.** Report `window61-yogg-saron.md` (30 pulls, all valid). On all 30: `--novas`, `--crush` (with this round's
Death Ray causes); `--phase3` and `--brain` on uld7 and uld19. Scratch over all 30: the melee alive at phase 3
against the 12% crossing, who was dead at phase 3 and why, each nova death's own button, each Death Ray hit's walk
in, the walk guard replayed on every phase 2 walk, the brain team melee's return split.

Deaths per pull as in round 39 (history). By mechanic: Guardian melee 732, Shadow Nova 30, Death Ray 14, Lunatic
Gaze 15 (64164 10, the skulls' 64168 5), Drain Life 12, Crush 5.

**Verdict on round 39.** No change was made; r38's verdict stands on the same build.

**Stop rules.** Not polished: clean A 2, B 0, C 1. Nothing picked three times: the pile work is closed (Q9 (a)).

**Melee at phase 3 decide the pace.** Full melee: 20 pulls, 12 crossed 12% by +150 s, all 5 kills among them. One
melee short: 6 pulls (crossings 152.7, 157.3, 168.3 s, three never). Two or more: uld5, 11, 19, 26, never. The 17
melee dead at phase 3 (B 11): Shadow Nova 7 (uld5 2, 11 2, 26 2, 30), the brain room 6 (skull gaze after Grim
Reprisal 5: uld11, 14, 16, 19 2; Grim Reprisal uld20), Death Ray uld18, Crush uld27, Squeeze and Draining Poison
uld26.

**Nova deaths are supply, not timing.** Of 30, the victim's own button was cooling in 18 (used 7-88 s before), cast
under 1 s before in 3, ready and unused in 4 (shamans 3, a rogue), never cast all pull in 5 (dps warriors 2, which
have no row, a ret paladin, a rogue, a ranged). The 10% gate gave 0.3-0.8 s on most lethal ones. No bug to fix
here this round.

**Picked: Death Rays on phase 2 walks (Q9 (a) item 3), the top killer that is a plain bug.** 38 bursts, 12
deaths. Causes (this round's `--crush`): walked in by the portal walk 18 (3 died), the body detour 5 (1), reach
spell 4 (2), reach melee 1; grabbed by a Constrictor 5 (4); channelling 1 (1); dodge too late 2 (1); casting 1;
standing 1.

- **Walking in.** uld19 Uldnax, 3:16-3:21: the dodge took it off at 3:18.7, then `move to enter portal` re-walked
  to its spot (1998.1, −37.2) with ray12 0.5 yd from it; 19,400 at 3:21.3, dead. uld8 Uldcap 7:51.1: `reach
  spell`, a ray 13.6 yd off, walked it to an end two rays converged on; both hit at 7:53.58, dead. No walk tests a
  ray (`YoggSaronMoveToEnterPortalAction::Execute`, `YoggSaronBodyDetourAction::Execute`, the generic reach), and
  the dodge fires only inside 9 yd (`YoggSaronPhase2SpacingTrigger`).
- **Channels.** uld18 Uldmap channelled Mind Sear 3:39.7-3:42.3 while the dodge issued a walk every 0.25 s from
  3:40.45; `YoggSaronCutCastsInDeathRays` read only `CURRENT_GENERIC_SPELL` while preparing.

**Fix.**

- `YoggSaronWalkMeetsDeathRay` (`YoggSaronCommon.cpp`): a straight walk passing a live ray closer than 9 yd, or than
  the bot stands now if less, meets it. The portal walk and the body detour hold the tick standing while theirs
  does, stopping an in-flight walk that meets one (`YoggSaronHoldWalkForDeathRay`); the movement guard zeroes reach
  melee, reach spell and heal reach whose walk to range does. Notes `yogg.rayportal`, `yogg.raydetour`,
  `yogg.raymelee`, `yogg.rayspell`, `yogg.rayheal` (`held` / `clear`).
- The cast cut also cuts a channel with over 0.5 s left.
- Replayed on window 61, the guard refuses 28 of the 31 walks that took a bot in, and 26% of the portal walk's
  issued moves, 19% of the detour's, 2% of reach's (hold spells a median 0.8 s for the portal walk).

**Second, small: the brain team's first step.** Melee surface at +3.2 s and first move 0.8 s later: uld7 Uldbax's
station walk read `wait` (432 → 106 ms left) on the exit walk's forced booking from below. The tick now drops a
running booking on the other level in phases 2 and 3 (`YoggSaronDropWalkBookedOnOtherLevel`, `yogg.levelwalk`).

**Shared code touched.** None: Yogg files and the reader only.

**Next window.** `--crush`'s `by cause`: walked in by portal walk, detour and reach from 28 of 38 hits to a few;
channelling 0; Death Ray deaths from 14 toward the grabbed 4; `walks held for a ray` nonzero. Brain team melee's
first step after surfacing under 0.3 s, `yogg.levelwalk` in phase 3's first 30 s. Guards: portal entries late
after the open (`--portals`) not up, the brain team's door-to-Brain time not up, melee alive at phase 3 not down.
