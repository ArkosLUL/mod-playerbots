# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-43
in `history/yogg-saron.md`. A report's deaths by mechanic count every pull, voided ones too: read verdicts off the
valid pulls. Windows 56-65 ran with no freeze, all 30 pulls valid. Traces are RaidObs schema v17; pet guids carry
tag 2 (`guid >> 32`), temporary guardians and totems 1. Snapshot rows carry no damage column for pets. Since core
36aa5ea3b (window 64) a phase 1 Guardian casts its Shadow Nova on the killing hit and dies 100 ms later.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas. What kills (window 65, 41 nova deaths): the
  enhancement shaman's 23.5k bar against a 23.4-23.9k unresisted nova (15, Reincarnation brings him back), Fervor
  holders, a second nova inside 6.5 s; retribution paladins 4 (window 64: 6).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Death Rays killed 12-14
  a window until r40, 1-8 since. Brain room melee die to a Laughing Skull's gaze (window 65: 9, rogues 5), Grim
  Reprisal, Brain Link, or a Corruptor's Curse of Doom carried in (12 s fuse, no decurser below). Phase 3 opens
  mid-stun with 0-3 leftovers: a Crusher at 5-73% and a Corruptor that spawned 7:40-8:00 at 90-100% in most. A
  fifth wave or a short platform (window 64 uld17: 7 leftovers) loses the pull.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee spot,
  one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9): a full one hits a non-tank for 30-75k. Ranged take Guardians to 30% (the user's floor),
  heaviest pile first, lowest health within it (r38), and burn Yogg under 12% (r25); melee put ~60% on Yogg before
  it. Shadow Beacon every 45 s (+45, ~90, ~137, ~183) marks 3 Guardians, dragged to lanes, paladins and DKs
  first; a dragger dead before the heal returns its mark to the pile, which the heal resets. Each tank holds its
  own pile 15 yd apart (r35), a loose Guardian going to the lighter pile by weight (r36). Tanks die in a 2-3 s
  burst, mostly 0.5-17 s after a beacon heal. Yogg has 57.2M.
- **The clock decides the pull** (r39, r41): every kill of windows 59-65 crossed 12% by +150.3 s; the burn from 12%
  takes 55-68 s and the tanks die 150-205 s into phase 3, mostly on the third or fourth beacon. Yogg's pace goes
  with melee damage on him: windows 64-65 crossed in time 15 and 14 times and lost 6 and 9 of those. Yogg falls
  8.5-10.4% from +10 to +70 s in kills, 5.9-8% in the slow pulls.

**Compositions on 3309198bf (window 65, ten pulls each, r43).** None meets the done rule (kills A 3, B 0, C 2).

| Design | Kills (deaths) | 12% by +150.3 s | Never under 12% | Tanks dead by +80 s |
|---|---|---|---|---|
| A | uld28 1, uld10 3, uld13 6 | 7 of 10 (126-150) | uld1 (10 dead before phase 3), uld7 | uld1 |
| B | none | 2 of 10 (132-136) | uld2, 14, 17, 20, 23, 26 | uld17, uld20 |
| C | uld9 2, uld15 23 | 5 of 10 (126-144) | uld3, 12, 18, 27 | uld12 |

Kills over the last four builds (30 pulls each): 5, 5, 9, 5; clean 3, 3, 5, 3.

**Composition differences.**

1. **The paladin or warrior holds the heavier pile** in 29 of 30 and dies first in A 7 of 9, B 7 of 10, C 6 of 9
   (window 61).
2. **B's and C's healers run dry by +180 s** (window 55d); a B priest starts phase 3 at 2-36% mana in 5 of 10.
3. **B's Yogg is slowest**: 12% by +150 s in 13 of 50 over windows 59-65 (A 27, C 25).
4. **Collapses by +80 s**: windows 57, 59, 61, 63, 64, 65: 3, 0, 2, 1, 1, 4.
5. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (3309198bf, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. Phase 3 raiders dead before the first tank death: 67 (window 64: 79). Fresh Guardians 33 (healers 13); beacon
   draggers 24, paladins 13 and DKs 10, on marks at 40%+ (round 44's pick); other 10.
2. Melee lost before phase 3: phase 1 novas (26 deaths besides the enhancement shaman's 15), the brain room 18
   (skull gaze 9, Grim Reprisal 6, Curse of Doom 3), Death Ray 7.
3. The burn after 12%: 9 of 14 in-time crossings (126-150 s) wiped, tanks dead 152-205 s into phase 3.
4. Phase 3 leftovers: a Corruptor drew 35-54% of the pets to 12% in uld6, 22, 24 (Q11 (b): faster, if it
   matters); a Crusher at 72-73% holding the ranged ~40 s (window 64 uld3, 9, 28).
5. B's phase 2 tentacle build-up (fifth waves, window 61; window 64 uld17).
6. The brain team's return: ~4 s standing in the first gaze.

Leads, not picked: a retribution paladin's phase 3 Hand of Sacrifice on a tank under its pile (window 65: 5 of 21
casters dead, most in the collapse) or 0-15 s before its own claim, which r44's guard misses (5 casts, 2 casters
dead: uld11 Uldfaw, uld23 Uldran); Fervor holders parked at the handover anchor while a Guardian under 50% lives
within 17 yd (window 64 uld3, 15, 25); a blood DK's Death Grip, never cast. Older: history, rounds 17-20, 37.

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
- r44 marks, fullest first, to the best-covered claiming draggers, covered paladins and DKs first; a dragger's
  Avenging Wrath held while Divine Protection is ready; no beacon Hand of Sacrifice from a busy paladin
  (`yogg.dragcover`): unread.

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
not their owner's Guardian. Q11 (b) (2026-11-28): phase 3 pets keep killing a Corruptor however healthy, since its
curses cost dispel GCDs; never move them off it, kill it faster instead if it matters. Phase 2 goal: start phase 3
with at most one Crusher. Brain team melee first, exactly one healer; a finished bot waits at the stage unless a
live tentacle stands within 40 yd of it; the room healer heals a reprisal-held bot first; exit lead 1.2×; the swap
deferral covers any Guardian on a raider. Diminish Power: a bot tank breaks a Crusher's channel once bots carrying
its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1 positions from the measured orbits, one navprobed
position change per round, the melee core first, picked only when it ranks first. Phase 3 burn (Q3): under 12% the
ranged leave the Guardians for Yogg. Healers hold the phase 3 melee spot at a known cost. A feral druid drags last.
Draggers are pre-staged. Left alone by choice: the shaman's Reincarnation onto the stack, late Guardians woken by
the back line, the raid working the next Guardian while a low one waits out its gap. Q5 and Q6 dropped as overtaken
by the refactor: ask again only if a window shows them anew.

**Open questions.** Q12 (round 44): a covered hunter before a bare paladin or DK in the claim order.

## Round 44 (2026-11-28, window 65 on build 3309198bf: round 43, no freeze)

**Data.** Report `window65-yogg-saron.md` (30 valid pulls). All 30 traces read with `--phases`, `--novas`,
`--tentacles`, `--phase3`, `--burn`, `--brain`, window 64's 30 the same way for the verdict; postmortems on uld5, 11,
19, 22, 26, 30. Scratch over windows 63-65 (90 traces): deaths before phase 3 and in phase 3 before the first tank
death by role, class and killer age; each drag's mark health at the taunt, the dragger's Divine Protection,
Icebound Fortitude or Deterrence by cast history and Avenging Wrath's marker; phase 3 Hand of Sacrifice by caster
state.

**Deaths.** Guardian melee 727 (the wipes), phase 1 Shadow Nova 41 in 17 pulls, skull gaze 9, Death Ray 8, Curse of
Doom 7, Grim Reprisal 6, Lunatic Gaze 5, Crush 3, script kill 3, Drain Life 3, Hand of Sacrifice 2. Per pull: the
report. Phase 3 before the first tank death: 67, fresh Guardians 33, drags 24, other 10.

**Verdict on r43: fixed, A, B and C alike.** Phase 1 Hand of Sacrifice by melee casters 40 → 5, casters dead inside
their hand 6 → 1 (uld17 Uldlaw); `yogg.sachold` in all 30 pulls on 1-3 bots; holy 17 and protection 15 casts (15 /
15); retribution paladins dead to novas 6 → 4; nova deaths besides the enhancement shaman 24 → 26 (guard held). The
kill drop (9 → 5) is not r43's: it reads only Guardians of Yogg-Saron (33136), none in phase 3; crossings by
+150.3 s 14 (15); the losses came after crossing, 9 of 14 (6 of 15). Beacon draggers killed before the heal 25 of
298 taunts (window 64: 13 of 318); paladin and DK drag deaths by one scratch, windows 63-65: 19, 10, 25, so window
64 was the low one.

**Stop rules.** Not polished: kills A 3, B 0, C 2. Not stuck: rounds 41-43 picked pets and phase 1 Hand of
Sacrifice; drags are a first pick.

**Picked: beacon draggers killed before the heal** (24 deaths, paladins 13, DKs 10). The mark's health at the
taunt decides: paladin and DK draggers died in 16 of 52 drags at 70%+, 13 of 99 at 40-70%, 3 of 364 under 40%
(windows 64-65). A death sends the mark back to the pile: uld30 (C), the window's earliest crossing (+126.4 s),
Ulefao (paladin) took a 63% mark at 8:34.4 ten seconds after his Avenging Wrath, had no Divine Protection and died
8:43.1; on the third beacon (9:21.5, 66%) one 29.9k swing killed him from 95% at 9:25.2 under Divine Protection, the
9:31.7 heal reached 11 pile Guardians, both tanks dead +8.8 / +12.7 s, wipe at 6.29%.

**Root cause.** Three gaps, one failure. `YoggSaronBeaconDragGuardian` (`YoggSaronBeacon.cpp:317-321` before this
round) handed the marks to the order by GUID, so mark power and the dragger's button never met: uld25 10:27.8
Uldtan (paladin, DP cooling) on 71% died +2.0 s while a DK with Icebound Fortitude ready took a mark at 0%; uld26
9:58.8 Uleban (DP cooling) on 73% died +8.9 s beside DKs with IBF on 35% and 61%; uld5 11:19.4 Uldvan on 64% died
+5.1 s, a DK with IBF on 16%. Bare draggers on 40%+ marks: 27 in window 65 (10 dead), 18 in window 64 (6). Second,
nothing held a retribution paladin's Avenging Wrath, whose 30 s marker locks Divine Protection: on 40%+ marks a
paladin with DP free died 5 of 66 times, cooling or locked 17 of 44, the marker locking 13 (windows 63-65), some
pressed at the taunt (uld23 Uldraw 1.0 s after it, uld11 Uldfaw 3.3 s before). Third, the beacon external let a
dragging paladin give Hand of Sacrifice: uld11 (B) Uldfan, dragging, → Uldfaw 10:36.8, both dead 10:43.0, the
10:43.4 heal reached 11, tanks +7.9 / +11.3 s; window 65 had 19 such casts by dragging or returning paladins
(window 64: 14). Uldfaw's own to Uldfan (10:33.9) came before he took the mark Uldfam's missed taunt freed
(10:36.6), so the guard below misses such casts: 5 in window 65 0-15 s before the caster's claim, 2 casters dead.

**Fix.** `YoggSaronDraggerCover`: tank; covered (a physical button ready or running by `ReadyTankDefensive` /
`RunningTankDefensive`, which count the Avenging Wrath lock, or a hunter's Deterrence ready or up); bare.
`YoggSaronBeaconDraggerOrder` puts covered paladins and DKs before bare ones, tiers unchanged; the claim takes the
first draggers as before, ranks them by cover (stable) and gives them the marks highest health first, noting
`yogg.dragcover` `<cover> <mark health>`. `yogg-saron dragger wrath hold` (`Role::NonTank`): a paladin that may drag
keeps Avenging Wrath in phase 3 without Thorim while Divine Protection is ready within 30 s. The beacon external
skips a paladin caster that is dragging, returning or under a healed Guardian. Same at 10 man (one mark: a covered
backup claims first) and 25, normal and hard mode; humans never drag and their buttons read the same. Reader:
`--phase3` `yogg.dragcover` (killed before the heal / claims by cover and mark band), test
`drag_cover_deaths`. Re-mapping alone would have moved 12 of window 65's 27 bare draggers on 40%+ marks to
covered ones (window 64: 8 of 18).

**Next window.** `yogg.dragcover`: bare claims on 40%+ marks about half of 18-27, their deaths down from 6-10;
draggers killed before the heal under 13-25 taunts; no paladin dragger dead with its Avenging Wrath marker up; no
beacon Hand of Sacrifice from a dragging or returning paladin (19). Guards: 12% by +150.3 s at least 14; covered
claims on 40%+ marks dying no more often than 11 of 56.

**Q12. A covered hunter before a bare paladin or DK?** Claims go tanks, paladins and DKs, then hunters, so a
paladin or DK with no button ready drags while a hunter with Deterrence ready stands by. Bare draggers on 40%+
marks died before the heal in 16 of 45 drags (windows 64-65), hunters 0 of 16 at 40-70% and, with Deterrence
ready, 0 of 7 at 70%+; each dead dragger returns its mark to the pile for the heal, and a dragging paladin or DK
is melee off Yogg ~20 s per beacon. (a) Yes (recommended): a hunter whose Deterrence is ready claims before a
bare paladin or DK; the cost is one hunter's ranged damage on the Guardians for ~15 s per beacon. (b) Keep the
class order.
