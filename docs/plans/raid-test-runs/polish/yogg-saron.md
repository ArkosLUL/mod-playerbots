# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`; pets by
summon time `--pets`; battle rezzes and the dead at phase 3 `--rez`), tests in `tools/botobs/tests/test_botobs.py`
(`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-46 in `history/yogg-saron.md`. A
report's deaths by mechanic count every pull, voided ones too: read verdicts off the valid pulls. Traces are RaidObs
schema v17; pet guids carry tag 2 (`guid >> 32`), temporary guardians and totems 1. Snapshot rows carry no damage
column for pets: a pet's own casts (`cast` rows) are the only sign it attacks. Since core 36aa5ea3b (window 64) a
phase 1 Guardian casts its Shadow Nova on the killing hit and dies 100 ms later.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas. What kills (window 68: 47 nova deaths in 22
  of 30 pulls): 17 rogues and 18 enhancement shamans; 28 of the 47 from full, mostly to a 23.0-24.1k nova (its 10%
  minimum resist) on a smaller bar, three to a Fervor-doubled 28-38k (Reincarnation brings the shaman back, so he
  dies twice); the rest at 35-98%, most 6-10 s after the nova before.
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Brain room melee die
  to a Laughing Skull's gaze, Grim Reprisal, Brain Link, or a Corruptor's Curse of Doom carried in (12 s fuse, no
  decurser below). Phase 3 opens mid-stun with 0-7 leftovers: a Crusher at 5-96% and Corruptors at 8-100%. With 3-7
  leftovers the ranged spend 28-98% of their damage on tentacles and the tanks die by +73 s (window 68 B uld2, uld5,
  uld26, C uld24); a fifth wave (uld26, phase 3 at 9:39) loses the pull.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian (571.5k) dies; one spawns every 10 s 38-48 yd from
  Yogg and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee
  spot, one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9): a full one hits a non-tank for 30-75k. Ranged take Guardians to 30% (the user's floor),
  heaviest pile first, lowest health within it (r38), and burn Yogg under 12% (r25); melee put ~60% on Yogg before
  it. Shadow Beacon every 45 s (+45, ~90, ~137, ~183) marks 3 Guardians, dragged to lanes; claims go tanks, covered
  paladins and DKs, ready hunters (r45), bare paladins and DKs; a dragger dead before the heal returns its mark to
  the pile, which the heal resets. Each tank holds its own pile 15 yd apart (r35), a loose Guardian going to the
  lighter pile by weight (r36). Tanks die in a 2-3 s burst, mostly 0.5-17 s after a beacon heal. Yogg has 57.2M.
- **The clock decides the pull** (r39, r41): every kill of windows 59-68 crossed 12% by +159.2 s, all but two by
  +150.3 s; the burn from 12% takes 54-75 s and the tanks die 120-220 s into phase 3, mostly on the third or fourth
  beacon. Tank time is bought by holding Guardians down: ~67k/s of new and healed Guardian health to keep at 30%.

**Compositions on 1c6935688 (window 68, ten counted pulls each, r46).** A meets the done rule (kills A 8, B 0, C 4).

| Design | Kills (deaths) | 12% by +150.3 s | Never under 12% | Tanks dead by +80 s |
|---|---|---|---|---|
| A | 8 (2-10; clean uld1, 7, 19, 22) | 10 of 10 (129-150), 8 killed | none | none |
| B | none | 1 of 10 (uld29 139, wiped); 5 at 160-181 | uld2, 5, 23, 26 | uld2, 5, 26 |
| C | 4 (1-7; clean uld6, 15, 30) | 6 of 10 (131-138), 4 killed | uld24 | uld24 |

Kills over the last four builds (30 pulls each): 5, 8, 10, 12; clean 3, 5, 4, 7.

**What B loses that A and C don't (window 68).**

1. **Yogg's pace**: Yogg's fall from +10 to +120 s A 77.9, B 60.6, C 79.4k/s (window 67's first 110 s: 79.6 / 63.6
   / 70.9). Bot melee to the first tank death A 89.3, B 66.5, C 95.3k/s.
2. **Fewer melee at phase 3**: alive when it opened A 90 of 90, B 77 of 90, C 94 of 100. Before phase 3 B lost 24
   bots against 9 rez casts (Rebirth 4, Reincarnation 5); A 17 against 19, C 24 against 17. B's only non-tank
   druid is its balance one, which failed every Rebirth at or under 65% mana in 8 of 10 pulls (r47).
3. **Per bot, ~10% less melee damage** in the first 110 s, on pulls with both tanks alive at +110 s (rogues 6.4 /
   7.0 against A 8.3 / 9.4, C 7.1 / 8.0k/s; the first ret 7.4 against 10.7 and 9.6). Unexplained.
4. **Leftovers**: three of B's ten pulls lost both tanks by +73 s under 3-7 phase 2 leftovers (A none, C one).
5. **Fuller Guardians**: samples at 90%+ median A 19.5%, B 28%, C 23%.

**Open failures, ranked (1c6935688, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. B's pace and tank clock (items 1-5): 12% by +150.3 s in 1 of 10.
2. Phase 1 novas 47 in 22 pulls, 35 on rogues and enhancement shamans, 28 from full.
3. B melee lost before phase 3: 13 of 90 dead at phase 3, no Rebirth landed in 6 of 10 (r47).
4. Phase 2 leftovers losing both tanks by +73 s: B uld2, uld5, uld26, C uld24.
5. Phase 3 raiders dead before the first tank death: fresh Guardians 22 (window 67: 11; A 5, B 8, C 9), draggers
   before the heal 11 of 298 taunts.
6. Brain room and platform: Grim Reprisal 5, Death Ray 3, Squeeze 3, Brain Link 2, Lunatic Gaze 64168 in the room.

Leads (questions if picked): B's bear tank never battle rezzes (the shared druid strategy gives bear specs no
`rebirth`, and r37's tank form hold); a pile weight that counts the tank reopens the pile work Q9 (a) closed; ranged
killing a Corruptor in their station's reach (Q11 (b)'s "faster"); Fervor holders parked at the handover anchor
(window 64); a blood DK's Death Grip; history rounds 17-20, 37.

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
- r35 two piles 15 yd apart (Q7), r36 weighed by Empowered stacks, r38 ranged on the heavier pile first (Q8
  (a)): still uneven; kept (Q9 (a)).
- r40 no walk toward a Death Ray, ray cast cut covers channels, other-level walks dropped: fixed (14 → 1-8).
- r41 proper pets skip a leftover a staged lane's heal resets, over 40% (`yogg.petguard` `spent`); r42 without
  Thorim a proper pet with no killable leftover hits Yogg (Q10 (a)): fixed.
- r43 nova Hand of Sacrifice only while the caster survives it (`yogg.sachold`): fixed (casters dead inside 6 → 1).
- r44 marks fullest first to the best-covered draggers, dragger Wrath held while Divine Protection is ready, no
  beacon Hand of Sacrifice from a busy paladin (`yogg.dragcover`): working.
- r45 ready hunters claim before bare paladins and DKs (Q12 (a)); a busy paladin's class `hand of sacrifice on
  party` held: working as built, kept.
- r46 a pet summoned in combat gets its autocast (`yogg-saron pet autocast`, shared `toggle pet spell`,
  `yogg.petautocast`, `--pets`): fixed (pets summoned in the fight idle 44 of 93 → 2 of 96).
- r47 a moonkin or cat leaves its form and casts Rebirth in one action (`yogg-saron rebirth form`,
  `yogg.rebirthform`, `--rez`): unread.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle (joiners 53-85 yd out; narrowed r12); a low-mana healer sent last (r13, out r15);
  melee stepping out of the phase 1 nova (late on 44 of 74, woke Guardians); the tanks' area damage in the phase 1
  hold (r20: Guardians off a tank twice as often, out r21); hunters Misdirecting fresh Guardians (r27, Q4: 4
  raiders killed, out r28); piles by head count (r35, weight in r36); the heavier tank waiting out the lighter
  one's taunt until the ring (r37 draft: 9 of 214 takes moved).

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

## Round 47 (2026-11-29, window 68 on build 1c6935688: round 46, 30 valid pulls, no freeze)

**Data.** Report `window68-yogg-saron.md`. All 30 traces read with `--pets`, `--burn`, `--phase3`, `--novas`.
Scratch over the 30: Yogg's fall and damage split per composition; per-spec bot damage in phase 3's first 110 s;
phase 1 nova deaths off each death record's `hplast` and `rewind`; bots dead at phase 3 and their causes; every
`rebirth` act verdict with the caster's mana and Moonkin Form aura rows. The last became `--rez`.

**Deaths (counted pulls).** Guardian melee 527 (the wipes), phase 1 Shadow Nova 47 in 22 pulls, Drain Life 9,
Lunatic Gaze 64164 7, Grim Reprisal 5, Squeeze 3, Death Ray 3, Deafening Roar 3, Hand of Sacrifice 2, Brain Link 2,
Sara's Blessing 1, Crush 1, 5 more. Per pull: the report. Phase 3 before the first tank death: fresh Guardians 22,
draggers before the heal 11 of 298 taunts.

**Verdict on r46: fixed, A, B and C alike.** `--pets`: pets summoned in the fight idle 2 of 96 (window 67: 44 of
93), medians 12.8-27.1 a minute; `yogg.petautocast` flipped to `on` 0.1-2 s after each summon. The two idle ones
were summoned at uld23 8:29 and uld26 9:39. B's Yogg fall from +10 to +120 s did not rise (60.6k/s against window
67's 63.6 over the first 110 s), and its 12% by +150.3 s fell 4 → 1, three of the misses being leftover wipes;
draggers killed before the heal 21 of 322 → 11 of 298. Kept.

**Stop rules.** Not polished: kills A 8, B 0, C 4. Not stuck: r44-r45 drags, r46 pets, r47 battle rez.

**Picked: B's melee lost before phase 3, a bug.** B started phase 3 with 77 of 90 melee (A 90 of 90, C 94 of 100);
before it B rezzed 4 times by Rebirth in 10 pulls, A 15, C 11. B's druids are its bear tank, which the shared
strategy never gives `rebirth`, and its balance druid. That druid's `rebirth` went `PREREQ` then `FAILED` 2-76
times a pull in 8 of 10 B pulls (A's balance druid in 4 of 10), and every fail but 3 of 320 came at or under 65%
mana, every moonkin success over it. uld2 Uldyas: in Moonkin Form from 1:30.5 to 10:22, `rebirth` held by the
battle rez hold at 2:16.1, then `PREREQ` / `FAILED` 42 times from 2:25.2 with `caster form` `USELESS`, casting
Moonfire and Starfire meanwhile, while Uldyak and Uldyay (2:15.5 novas) stayed dead through phase 3. uld23
Uldras, over 65%: `caster form` `OK` 2:23.0, back into Moonkin 2:27.0, out again and Rebirth 2:28.7.

**Root cause.** `CastRebirthAction::getPrerequisites` is `caster form` (`DruidActions.cpp:205`), whose `isUseful`
wants mana over `Playerbots.MediumHealth`, 65 with no override (`DruidShapeshiftActions.cpp:40-45`); Rebirth then
fails in Moonkin Form (`CanCastSpell` passes `SPELL_FAILED_NOT_SHAPESHIFT`, `PlayerbotAI.cpp:3617`). A moonkin is
under 65% by the handover in most pulls. Resto druids, out of form, rezzed at any mana; cats stay over 65.

**Fix.** `yogg-saron rebirth form` (`YoggSaronRebirthFormTrigger`, `ACTION_MOVE − 0.5`, over `rebirth`'s 29) for a
non-tank druid in Moonkin or Cat Form with a `party member to battle resurrect` in spell reach, Rebirth castable
and its mana in hand, not under `yogg-saron battle rez hold` nor a staged or dragging bear
(`YoggSaronFormBlockedRebirth`, `YoggSaronNova.cpp`): it leaves the form and casts Rebirth in one action, as the
beacon bear node does, so no re-shift slips in between. Review: as a plain `Action` it applies the exit cast hold
itself (`YoggSaronExitHoldsCast`, shared with the multiplier) and wants line of sight. Yogg-only; the shared
prerequisite keeps its floor for every other boss. Same at 10 and 25, normal and hard mode; a human's corpse is a
target like any, and a human druid is never driven. Probe `yogg.rebirthform` (the form left); reader `--rez`
(`fails_under_floor`, test `test_fails_under_floor_reads_the_last_mana_before_each_fail`).

**Next window.** `--rez`: no non-tank druid's Rebirth `FAILED` at or under 65% mana while a corpse is in reach
(window 68: 12 druids, 1-76 fails each); `yogg.rebirthform` rows from the handover on, none before; B's Rebirths
before phase 3 up from 4 in 10 pulls and its melee alive at phase 3 up from 77 of 90; B's Yogg fall from +10 to
+120 s up from 60.6k/s. Guards: no bot tank leaving its form; fresh Guardian kills no worse than 22.
