# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; also `--room`, `--pets`, `--rez`,
`--brain` `before the healer`), tests `tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test
`tools/nativetest/yogg_pile_test.cpp`; rounds 1-47 in `history/yogg-saron.md`. A report's deaths by mechanic count
voided pulls too. Traces are RaidObs schema v17; pet guids carry tag 2 (`guid >> 32`), guardians and totems 1; a
pet's `cast` rows are the only sign it attacks. Since core 36aa5ea3b a phase 1 Guardian novas on the killing hit.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas. Nova deaths (window 68: 47 in 22 pulls, 35
  rogues and enhancement shamans, 28 from full to a 23-24k nova on a smaller bar, 3 to a Fervor-doubled 28-38k;
  window 69: 39 in 18). The battle rez hold ends at the handover's clearing while Guardians still nova: 4 of 22
  Rebirths before phase 3 died again 2.9-11.4 s later (window 69).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Brain room melee die
  to a Laughing Skull's gaze, Grim Reprisal, Brain Link, or a Corruptor's Curse of Doom carried in (12 s fuse, no
  decurser below). The healer often comes in after the melee (window 69: over 5 s late in 32 of 118 visits, up to
  24 s or never), and until r48 the reprisal hold needed a healer in the room: 38 damage dealers fell under 40%
  first, 7 died. Brain per wave 1-3 ~20%, so four waves end it; a fifth loses the pull (windows 67-68 one each,
  window 69 five, all wiped; the three 3-wave pulls killed). Phase 3 opens mid-stun with 0-8 leftovers (Crusher
  5-96%, Corruptors 8-100%); with 3-7 the ranged spend 28-98% on tentacles and the tanks die early.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian (571.5k) dies; one spawns every 10 s 38-48 yd from
  Yogg and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee
  spot, one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9): a full one hits a non-tank for 30-75k. Ranged take Guardians to 30% (the user's floor),
  heaviest pile first, lowest health within it (r38), and burn Yogg under 12% (r25); melee put ~60% on Yogg before
  it. Shadow Beacon every 45 s (+45, ~90, ~137, ~183) marks 3 Guardians, dragged to lanes (claims: tanks, covered
  paladins and DKs, ready hunters, bare paladins and DKs); a dragger dead before the heal returns its mark to the
  pile, which the heal resets. Two piles 15 yd apart, a loose Guardian to the lighter by weight. Tanks die in a 2-3 s
  burst, mostly 0.5-17 s after a beacon heal. Yogg has 57.2M.
- **The clock decides the pull** (r39, r41): every kill of windows 59-69 crossed 12% by +159.2 s, all but two by
  +150.3 s; the burn from 12% takes 54-75 s and the tanks die 120-220 s into phase 3, mostly on the third or fourth
  beacon. Tank time is bought by holding Guardians down: ~67k/s of new and healed Guardian health to keep at 30%.
  Window 69: 9 of 18 crossings wiped; the third beacon lands 1.5-16 s after the crossing, its heal reaching up to 11
  other Guardians in wipes (uld1, 11, 6), 0-1 in kills (uld22, 18).
- **Melee at phase 3 set the clock** (r40; window 69: nobody dead when it opened, 17 of 18 crossed 12% by +150.3 s;
  one or more, 1 of 11). The 21 dead: brain room 9 (Laughing Skull 6, Grim Reprisal 2, Brain Link 1), novas 7,
  Death Ray 3, Corruptor 2.

**Compositions on e682fdec3 (window 69, ten counted pulls each, r47).** None meets the done rule (kills A 5, B 0,
C 4).

| Design | Kills (deaths) | 12% by +150.3 s | Never under 12% | Five waves |
|---|---|---|---|---|
| A | 5 (1-25; clean uld4, 22) | 7 of 10 (126-147), 5 killed; uld19 168 | uld7, 16 | uld16, 19 |
| B | none | 3 of 10 (135-146), all wiped; uld23 171 | uld5, 8, 14, 20, 26; uld29 phase 1 | uld20, 26 |
| C | 4 (1-2; clean uld9, 18, 21, 30) | 8 of 10 (120-143), 4 killed; uld15 161 | uld27 | uld27 |

Kills over the last four builds (30 pulls each): 8, 10, 12, 9; clean 5, 4, 7, 6.

**What B loses.** Yogg's fall +10 to +120 s (`--phase3` Yogg hp) A 75.6, B 64.9, C 78.0k/s; B dead at phase 3 12
in 9 pulls (A 5, C 4), with one battle rez (balance druid; the bear never gets `rebirth`) to A's three, C's two.
Window 68: B's melee ~10% less damage per bot (unexplained), Guardians at 90%+ A 19.5%, B 28%, C 23%.

**Open failures, ranked (e682fdec3, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. Melee lost before phase 3 (21 dead at phase 3): brain room 9 (r48 on the 7 low before their healer), novas 7,
   Death Ray 3.
2. The burn after 12%: 9 of 18 crossings wiped (pile work closed by Q9 (a): a question if picked).
3. Five-wave phase 2: 5 of 29 pulls, all wiped.
4. Phase 1 novas 39 in 18 pulls, plus 4 Rebirths lost to a nova at the handover.
5. Healers late below: 32 of 118 visits over 5 s (r48 covers the hold, not the walk). 6. B's pace, leftovers.

Leads (questions if picked): the battle rez hold ending at the clearing (Phase 1); the healer's walk down (uld16
wave 2: `yogg.rayportal` held 9 s, then the open's replan gave it the far slot 7; uld26 wave 4: `holding` from 7:11,
no `clicking` until a Death Ray moved it at 7:50); phase 3 moonkin Rebirth fails past r47 (uld10, uld28, late,
maybe out of reach); uld29's phase 1 wipe, tanks and melee idle out of combat at (1877, −24) outside the room (first
in 90 pulls); B's bear never battle rezzes (shared druid strategy, r37's form hold); a pile weight counting the tank;
ranged on a Corruptor in station reach (Q11 (b)); Fervor holders at the handover anchor; a blood DK's Death Grip.

**Fixes in place.**

- Fixed, working or kept (details in history): r1 bot-led walk in; r2 Brain melee spot; r3, r15, r20 Crusher area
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
- r40 no walk toward a Death Ray, ray cast cut covers channels, other-level walks dropped: fixed (14 → 1-8).
- r41 pets skip a leftover a lane heal resets (`yogg.petguard` `spent`); r42 pets with no killable leftover hit Yogg
  (Q10 (a)): fixed.
- r43 nova Hand of Sacrifice only while the caster survives it (`yogg.sachold`): fixed (casters dead 6 → 1).
- r44 marks fullest first to the best-covered draggers, Wrath held while Divine Protection is ready
  (`yogg.dragcover`); r45 ready hunters claim before bare paladins and DKs (Q12 (a)): working, kept.
- r46 a pet summoned in combat gets its autocast (`yogg.petautocast`, `--pets`): fixed (idle 44 of 93 → 2 of 96).
- r47 a moonkin or cat leaves its form for Rebirth in one action (`yogg.rebirthform`, `--rez`): fixed (fails under
  the floor before phase 3 0, B's Rebirths there 4 → 8), kept; B's melee at phase 3 unchanged.
- r48 the reprisal hold also stands while a healer is on its way down (`YoggSaronHealerOnTheWayDown`,
  `yogg.reprisalwait`, `--brain` `before the healer`): unread.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle (joiners 53-85 yd out); a low-mana healer sent last (r13); melee stepping out of
  the phase 1 nova (late on 44 of 74, woke Guardians); the tanks' area damage in the phase 1 hold (r20, Guardians
  off a tank twice as often); hunters Misdirecting fresh Guardians (r27, 4 raiders killed); piles by head count
  (r35); the heavier tank waiting out the lighter one's taunt until the ring (r37 draft: 9 of 214 takes moved).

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

## Round 48 (2026-11-29, window 69 on build e682fdec3: round 47, 30 valid pulls, no freeze)

**Data.** Report `window69-yogg-saron-25n-job3.md` (a second job on this build was not in). All 30 traces read with
`--rez`, `--burn`, `--phase3`, `--tentacles`, `--brain`, `--portals`, `--novas`, `--phases`; `--room` over windows
67-69 (90 pulls). Scratch: Yogg's fall off the `--phase3` Yogg hp line; waves per pull in windows 67-69; each
Rebirth target's next death; the dead at phase 3 with their last death; illusion room deaths against the healer's
`yogg.room` entry (now `--brain` `before the healer`).

**Deaths (counted pulls).** Guardian melee 612 (the wipes), Shadow Nova 39 in 18 pulls, Dark Volley 14 (uld29's
phase 1 wipe 12), Lunatic Gaze 64164 8, Death Ray 7, Lunatic Gaze 64168 6, Sara's Blessing 4, Guardian of
Yogg-Saron melee 3, Deafening Roar 2, Grim Reprisal 2, Draining Poison 2, 4 more.

**Verdict on r47: fixed, kept.** `--rez`: no non-tank druid's Rebirth failed before phase 3 (window 68: 12 druids,
1-76 fails each); `yogg.rebirthform` 1-2 rows per druid, all from the handover on. B's Rebirths before phase 3 4 in
10 pulls → 8 in 9, but B's dead at phase 3 12 in 9 pulls (window 68 13 in 10): one Rebirth against 2-5 deaths. B's
Yogg fall 60.6 → 64.9k/s (another method). Cost to A: none found; A's kills 8 → 5 come with A's 12% by +150.3 s
10 → 7 (two misses five-wave pulls, uld16, 19) and two burn wipes after crossing (uld1, 25); no A druid died in or
after a form exit. Over four builds A's kills read 3, 8, 8, 5: no trend yet. Two moonkins still failed late in
phase 3 (uld10 9 fails, uld28 39), outside what r47 covers (a lead).

**Stop rules.** Not polished: kills A 5, B 0, C 4. Not stuck: r43 and r47 took melee lost before phase 3 through the
nova external and Rebirth; the brain room's deaths are a first pick.

**What lost the 21 wipes.** Crossed 12% by +150.3 s and lost the burn 9 (A uld1, 25; B uld11, 17, 2; C uld12, 24, 3,
6); five-wave phase 2 5 (A uld16, 19; B uld20, 26; C uld27); slow without a fifth wave 6 (A uld7; B uld5, 8, 14, 23;
C uld15); phase 1 1 (B uld29: both tanks and all 9 melee stayed out of combat at (1877, −24) outside the room).
Every pull with nobody dead at phase 3 but uld15 crossed in time, one of the 11 with a corpse did.

**Picked: damage dealers dying below before their healer comes in, a bug.** 9 of the 21 dead at phase 3 died in an
illusion room, 7 of them having fallen under 40% with no healer in that room yet (A uld16 Uldkax, Uldkar, Uldkat,
uld19 Uldnaf; B uld8 Uldcay, uld23 Uldrar, uld26 Ulebar); window 69's reprisal deaths 8 (windows 67, 68: 4, 6).
`--brain` `before the healer` over the 30: 118 visits, 32 with the healer in over 5 s after the first bot (or
never), 38 damage dealers under 40% before it, 7 died. uld16 wave 2 (Icecrown, open 4:43.5): the healer Uldkac
had stopped for a Death Ray on its walk (`yogg.rayportal` held 4:34.3) and the open's replan gave it slot 7 on the
far side, 90 yd off; it came in at 4:59.9. Uldkax fought on from 39% at 4:52.9 (Execute, Mortal Strike) under a
skull gaze tick every second and Grim Reprisal 1.6-4.3k a hit, with no `yogg.reprisal` row, and died at 4:57.6;
Uldkar 4:58.6, Uldkat 5:00.5. uld23 Uldrar: no heal from 4:39.8, under 40% at 4:47.7, held only at 4:50.2 as its
healer came in, died at 4:53.9 on the 48 yd regroup walk.

**Root cause.** `YoggSaronTickReprisal` (`YoggSaronIllusions.cpp:480-500`) holds a damage dealer under 40% only
while `YoggSaronRoomHealer` finds a living healer in its own room. Before the healer is in, the melee keep hitting:
Grim Reprisal returns 60% of each hit and a skull in arc gazes for 1.0-1.5k a second, 40% to dead in 4-8 s.

**Fix.** The hold also stands while a healer is on its way down: `YoggSaronHealerOnTheWayDown`
(`YoggSaronPortals.cpp`), a living healer of the group with this wave's portal slot, or the bot's master (who takes
a portal of its own), still on the platform with an open portal within 100 yd. The held bot stops hitting, so the
reflect stops; standing without a target, the skull turn faces it off the skulls; the regroup still waits for a
healer in the room. When the portals despawn (25 s) without one, the hold drops as before. Probe
`yogg.reprisalwait` (`coming` / `none`, in an illusion room); reader `--brain` `before the healer` (visits with
the healer over 5 s late, damage dealers under 40% before it, died, bots held for a coming healer), test
`test_before_the_healer_counts_damage_dealers_low_before_any_healer_came`. Yogg-only, same at 10 and 25 and normal
or hard mode; a human master healer counts as on its way like a bot healer with a slot.

**Next window.** `--brain` `before the healer`: of the damage dealers under 40% before their healer (38 here),
deaths down from 7, and `yogg.reprisalwait` `coming` on bots in the late visits; reprisal deaths down from 8; dead
at phase 3 down from 21 (brain room 9). Guards: Brain per wave 1-3 not under ~19.8%, room clears not longer
(medians Chamber 26.1, Icecrown 22.8, Stormwind 25.1 s).
