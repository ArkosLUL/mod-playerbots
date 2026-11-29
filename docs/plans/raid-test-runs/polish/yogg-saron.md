# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:512-525`): drop
at (1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written
as instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; also `--room`, `--pets`, `--rez`,
`--brain` `before the healer`, `--phases` `front line stepped back to the middle` and `the nova after Sara's`,
`--threat` `held low Guardians ... as a bot tank's target`, `--burn` `lust`, `--phase3` beacons `a bot tank on a
dragged mark` and `stagers over 5 yd off their spot`, `--novas` `rogues in phase 1`), tests
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-53 in
`history/yogg-saron.md`. A report's deaths by mechanic count voided pulls too. Traces are RaidObs schema v17; pet
guids carry tag 2 (`guid >> 32`), guardians and totems 1; a pet's `cast` rows are the only sign it attacks; `dmg` rows
are damage on the roster only, so who hit a creature reads off the bots' snapshot targets (column 7); creature auras
are not recorded (a beacon heal reads off its `cast`).

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas; since r50 a bot tank leaves a held Guardian.
  A nova takes 75-95% of a melee bar (median landed ~15.6k, tail 22.7-25k); pools under one nova die from full:
  rogues (Feint since r53), the enhancement shaman 21.4-23.7k (and its Reincarnation onto the stack).
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee take the Guardians to the anchor (21.5 yd, bearing
  109°); clouds lose their auras at +4 s (r49).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness. Brain per wave 1-3 ~20%, so four waves end it; a fifth loses
  the pull. Melee lost in phase 1 shrink the brain team and the platform's stunned damage, so tentacles pile up and
  never-crossing pulls open phase 3 on leftovers.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one
  spawns every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a
  tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58%
  on Yogg, 25-30% on beacon-healed Guardians (the user's choice), 6-8% in gazes. Heroism at the 12% crossing (r51).
  Shadow Beacon every 45 s (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark
  left within 20 yd of the pile at the heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s.
- **The clock decides the pull** (r39-r54). Kills crossed 12% by +134-180 s, most by +157; after 12% Yogg falls
  ~0.20%/s, before it 0.11-0.14%/s. Crossing wipes lose the first tank at +157-214 s, mostly in the 20 s after the
  third or fourth beacon heal; in window 88 11 of 31 wipes had a heal reach 5+ other Guardians first.

**Compositions on r53 (window 88, d4ef8aa94; 60 pulls, two per pool).** None meets the done rule (kills A 14, B 7,
C 8 of 20; clean A 12, B 6, C 7).

| Design | Kills | 12% by +150.3 s | Crossed late | Never under 12% |
|---|---|---|---|---|
| A | 14 | 13, 12 killed | 5, 2 killed | 2 (uld4, uld10) |
| B | 7 | 5, 5 killed | 10, 2 killed | 5 (uld2 ×2, uld5, uld17, uld23) |
| C | 8 | 8, 6 killed | 8, 2 killed | 3 (uld6, 9, 12), uld30 a phase 1 wipe |

Kills per 10 pulls over eleven builds: A 4-8, B 0-3.5, C 1-4.5.

**Open failures, ranked (window 88).**

1. Phase 3's end: 20 crossing wipes, Guardian melee 958. Failed drags in it: 19 of 200 beacon heals reached 5+
   other Guardians, 9 after a gaze in the staging left a stager off its spot (r54). Left: marks on their spots that
   still failed (6), hunter marks held in the pile by an uncut Drain Life (uld5 10:49, uld19 10:45), stagers late
   with no gaze (42 of 277), the pile tank retaking a mark after a 3 s taunt from near the pile (uld12 10:28).
2. Shadow Nova 68 (enhancement shamans 29 with Reincarnation repeats, rogues 12, paladins 11, warriors 10, DKs 9).
3. Never-crossing pulls 10 (A 2, B 5, C 3): phase 2 leftovers or a fifth portal wave.

Leads (questions if picked): a health-gated nova gap (novas 7 s apart killing a melee each late in phase 1, uld18
w80 2:04-2:25); hunter shots from inside the pile on a late claim; mark kicks too slow for the hunter's run; a
chain floor keeping the next Guardian above ~45%; B's bear never battle rezzes (shared druid code); a pile weight
counting the tank; ranged on a Corruptor in station reach (Q11 (b)); a dragger keeping threat on its walk to the
lane.

**Shared code, not Yogg's.** Kings missing on rogues, warriors or DKs in some pulls (first deaths: A rogues 4 of 8,
B 6 of 16; A warriors with no blessing 4 of 10), paladins still blessing in combat at +25 s.

**Fixes in place.**

- Fixed, working or kept: r1 bot-led walk in; r2 Brain melee spot; r3, r15, r20 Crusher area hold; r4 phase 3 class
  taunt hold; r5, r8 ranged DoTs on Yogg, Flame Shock; r6 nova ladder; r7 Guardians by centre onto the stack; r8
  spent portal clicks; r9 exit cast hold; r10 one healer per brain team; r11 portal-spot detour hold; r12 stage wait,
  40 yd join, reprisal heal first; r13 sight regroup, Death Ray cast cut; r14 exit lead 1.2×; r16, r22 a bot tank
  breaks Diminish Power once its stack is below (Q2); r17 chain taunt at stasis end, burst on phase 3 adds; r18 swap
  deferral, phase 3 melee held at the spot; r19 back-line dodges outside the band; r20-r21 non-tank AoE hold by
  `HitsNeighbours`, tanks keep area threat; r22 reader on measured orbits; r23 a free low Guardian takes the phase 1
  focus back; r24 warrior Vigilance on the other tank; r25 ranged burn under 12% (Q3); r26 at most living tanks − 1
  bot tanks drag; r28 no dragger whose pet a Guardian hits; r29 tank faces its pile; r30 `missed` waits past a hidden
  Drain Life; r31 Army held in phase 3; r32 a 70%+ shedding holder taunts a Guardian off a raider; r33-r34 hunter
  Deterrence at reach + 10 yd, cooling hunters last; r37 tanks keep tank form.
- r35 piles 15 yd apart (Q7), r36 weighed by Empowered stacks, r38 ranged on the heavier pile (Q8 (a)): kept (Q9).
- Fixed: r40 no walk toward a Death Ray, channels cut, other-level walks dropped; r41-r42 pets skip a leftover a
  lane heal resets, else hit Yogg (Q10 (a)); r43 nova Hand of Sacrifice only while the caster survives it
  (`yogg.sachold`); r46 in-combat pet autocast (`yogg.petautocast`); r47 a moonkin or cat leaves its form for
  Rebirth (`yogg.rebirthform`); r48 the reprisal hold while a healer is on its way down (`yogg.reprisalwait`).
- r44-r45 marks fullest first to the best-covered draggers, Wrath held while Divine Protection is ready, ready
  hunters before bare paladins and DKs (Q12 (a)): kept.
- r49 no cloud is a hazard in the handover (`YoggSaronCloudsCanWake`): fixed.
- r50 a bot tank leaves a phase 1 Guardian the gap or chain holds (`yogg.p1leave`): fixed in B and C, working in A.
- r51 Heroism at the 12% crossing (Q13 (a)): working; kept by the user.
- r52 a bot tank drops a dragged mark it still targets (`YoggSaronTankLeavesDraggedMark`, `yogg.tankhold` `leave
  mark`): fixed (pulled back by a bot tank 5 → 1 in ~600 marks, `leave mark` in 49 of 60 pulls).
- r53 a rogue Feints the phase 1 nova (`YoggSaronNovaFeintFor`, `yogg.novadef` `feint`): fixed in C (rogue nova
  deaths 1 in 60 pulls, were 8), working in B (6, was 9), not in A (5, was 5); 59% of the hits under Feint.
- r54 a stager short of its spot keeps walking through a gaze (`YoggSaronBeaconStageWalking`, `yogg.gaze`
  `stage`): unread.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle (joiners 53-85 yd out); a low-mana healer sent last (r13); melee stepping out of
  the phase 1 nova (late on 44 of 74, woke Guardians); the tanks' area damage in the phase 1 hold (r20, Guardians
  off a tank twice as often); hunters Misdirecting fresh Guardians (r27, 4 raiders killed); piles by head count
  (r35); the heavier tank waiting out the lighter one's taunt until the ring (r37 draft: 9 of 214 takes moved); a
  handover walk lead holding the middle (bots still in the ring when it lit, boss doc). Feint in the shared
  defensive table (r53): it cuts area damage only, and that table's callers plan single-target hits too.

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

Q14 (2026-11-29, no to (a)): Thorim stays caged, Freya stays the only keeper: more than one keeper is not a
hard-mode kill (the user). The done rule is unchanged; the Guardian wall is to be solved inside Freya only.

**Open questions.** None.

## Round 54 (2026-11-30, window 88 on build d4ef8aa94: round 53, 60 valid pulls)

**Data.** Reports `window88-yogg-saron-25n-job2.md` and `window88-yogg-saron-25n-job6.md` (30 pulls each, one per
pool). All 60 read with `--novas`, `--burn` and `--phase3`, job2's with `--phases`, uld4 with `--rez`. Scratch:
healer mana through phase 3 (job2); beacon drag sequences (taunts, the mark's victim and position) on uld12 and
uld28; each stager's walk start against the gazes and its gap at the mark, joined per beacon with how many other
Guardians its heals reached; nova deaths by class.

**Deaths (60 pulls).** Guardian melee 958, Shadow Nova 68 (State), Dark Volley 14 (job6 uld30, a phase 1 wipe at
3:14), Lunatic Gaze 64164 11, Drain Life 9, Sara's Blessing 9, Death Ray 7, Crush 5, Guardian of Yogg-Saron melee 5,
Squeeze 3, Lunatic Gaze 64168 2, Brain Link 2, Curse of Doom, Hand of Sacrifice, Deafening Roar, Draining Poison,
Consecration and a script kill 1 each.

**Verdict on r53: fixed in C, working in B, not in A.** `--novas` `rogues in phase 1`: 798 of 1343 rogue nova hits
under Feint, 12 deaths (A 5, B 6, C 1), 3 of them under Feint; windows 80-81 had 22 in 60 (A 5, B 9, C 8).
`yogg.novadef` `feint` 3-7 a pull, Cloak 1-4. Guards: all nova deaths 68 against 67 in 60; never-crossing pulls B 5,
C 3 of 20 (were 9 and 5); kills 29 of 60 (A 14, B 7, C 8) against 20 (12, 2, 6), no regression call either way.

**Stop rules.** Not polished (kills A 14, B 7, C 8 of 20). Not stuck: phase 3's end was picked in r52 (a bug, fixed)
and r53 (Q14, answered); this round picks a different bug inside it, which the Q14 answer leaves to solve.

**Picked: failed beacon drags, a bug.** 19 of 200 beacon heals reached 5+ other Guardians, taking the pile from
0-20% to 30-50% in 6 s; 11 of 31 wipes had one first (job2 uld5's, 8 Guardians, killed a tank +10.3 s; uld28's, 11,
one +18.7 s, wipe at Yogg 11.5%). 9 of the 19 followed a Lunatic Gaze in the 5 s staging lead that left a stager
over 5 yd off its spot (job2 uld5 10:39, uld12 10:28, uld23 11:15, uld28 10:40, uld27 9:50 and 11:21, uld25 11:12;
job6 uld13 10:37, uld24 10:40), 6 had every stager on its spot, 4 a stager off with no gaze.

Root cause: `YoggSaronLunaticGazeAction`'s `away` branch (`YoggSaronActions.cpp:1404-1409`) turns every bot not
dragging, moving or not, and claims the tick; `Unit::SetFacingTo` lays its own spline, which ends a walk
([pitfalls](../../../engine/pitfalls.md#arc-and-geometry-defaults)). Only draggers were exempt (`:1381`). uld26
(603_55) Uleban: stage walk south at 10:36.93 (~8 yd/s), gaze `away` 10:37.99, stood at (1995.7, −31.9) from
10:38.18 to 10:42.0, 10.8 yd short when the mark landed at 10:42.2. With a gaze up the walk began a median 2.1 s
(job2) and 1.6 s (job6) after the pick, 75 of 129 over 1.5 s, against 0.1 s without (0 of 417). `--phase3`: stagers
over 5 yd off at the mark 132 of 320 with a gaze in the staging, 42 of 277 without. Beacons with a stager off: 105,
13 of them reaching 5+ others (12%); with none off: 95, 6 (6%). A late stager loses the mark two ways:

- It taunts from inside the pile and a 70-80% mark one-shots it: uld28 (603_56) Uledal 10:41.10, 32.8k from full,
  20.4 yd off north; Uledan 10:45.94, 34.9k at the melee spot; the two bot tanks then took the loose mark, six
  taunts in all, and its heal landed 4.0 yd from the melee spot.
- Its walk from near the pile outlasts the 3 s taunt and the pile tank's threat takes the mark back: uld12
  (603_39) Uldgai 22.7 yd off, mark 2432 back on the bear at 10:31.39 and 10:34.44, the heal 15.5 yd from the melee
  spot on 6 others.

**Fix.** `YoggSaronBeaconStageWalking` (`YoggSaronBeacon.cpp`): a bot with a stage spot, over the 3 yd arrival radius
from it. The gaze action leaves its tick free like a dragger's (`yogg.gaze` `stage`, turned away only while
standing). Cost: a north or south stage walk faces Yogg, up to three 64164 ticks (5.7k and 4 Sanity each).
Yogg-only; stagers exist only without Thorim (`RAID_MODE(1, 3)`, so 10 and 25 alike), and only bots are picked, so
a player in the raid changes nothing. Reader: `--phase3` `stagers over 5 yd off their spot at the mark`
(`stage_gaze_split`, test `test_stage_gaze_split_counts_a_gaze_overlapping_the_staging_window_only`). Boss doc:
the gaze branch list (`stage`) and the staging bullet.

**Next window.** `stagers over 5 yd off ... with a gaze` near the without share (was 132 of 320 against 42 of 277);
`yogg.gaze` `stage` rows; heals reaching 5+ other Guardians under 19 per ~200 beacons, the 9 gaze cases gone. The
6 on-spot failures stay (another cause). Guards: Lunatic Gaze 64164 deaths no higher than 11 per 60, no stager
Insane, `draggers killed before the heal` no higher.

**Seen, not picked.** Hunter marks held in the pile by an uncut Drain Life (job2 uld5 10:49, Uldvaj's mark at 13.2
yd, 8 others; uld19 10:45, 3.1 s uncut, 7). Stagers late with no gaze (42 of 277, some 20-54 yd off). Drain Life
full channels with a ready kicker: 14 in job2 uld26, 0-3 elsewhere. Healer mana at +180 s a mean 5-52% per pull
(job2), no clean split between kills and wipes. Rogue deaths under Feint: 3 (a 50% cut still short).
