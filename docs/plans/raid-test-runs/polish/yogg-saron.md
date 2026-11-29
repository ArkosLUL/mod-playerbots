# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`; pets by
summon time `--pets`), tests in `tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test
`tools/nativetest/yogg_pile_test.cpp`; rounds 1-45 in `history/yogg-saron.md`. A report's deaths by mechanic count
every pull, voided ones too: read verdicts off the valid pulls. Traces are RaidObs schema v17; pet guids carry tag 2
(`guid >> 32`), temporary guardians and totems 1. Snapshot rows carry no damage column for pets: a pet's own casts
(`cast` rows) are the only sign it attacks. Since core 36aa5ea3b (window 64) a phase 1 Guardian casts its Shadow Nova
on the killing hit and dies 100 ms later.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas. What kills (window 67: 52 nova deaths in 22
  of 30 pulls): the enhancement shaman's 23.5k bar against a 23.4-23.9k unresisted nova (Reincarnation brings him
  back, so he dies twice), Fervor holders, a second nova inside 6.5-8 s (window 67 uld27: both warriors at 12 s of
  warning, nothing pressed).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Brain room melee die
  to a Laughing Skull's gaze, Grim Reprisal, Brain Link, or a Corruptor's Curse of Doom carried in (12 s fuse, no
  decurser below). Phase 3 opens mid-stun with 0-3 leftovers: a Crusher at 5-73% and a Corruptor that spawned
  7:40-8:00 at 90-100% in most. A fifth wave or a short platform loses the pull (window 67 uld20: phase 3 at 9:39
  with 15 leftovers). Warlock and hunter pets lost in phase 2 come back in combat (below).
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian (571.5k) dies; one spawns every 10 s 38-48 yd from
  Yogg and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee
  spot, one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9): a full one hits a non-tank for 30-75k. Ranged take Guardians to 30% (the user's floor),
  heaviest pile first, lowest health within it (r38), and burn Yogg under 12% (r25); melee put ~60% on Yogg before
  it. Shadow Beacon every 45 s (+45, ~90, ~137, ~183) marks 3 Guardians, dragged to lanes; claims go tanks, covered
  paladins and DKs, ready hunters (r45), bare paladins and DKs; a dragger dead before the heal returns its mark to
  the pile, which the heal resets. Each tank holds its own pile 15 yd apart (r35), a loose Guardian going to the
  lighter pile by weight (r36). Tanks die in a 2-3 s burst, mostly 0.5-17 s after a beacon heal. Yogg has 57.2M.
- **The clock decides the pull** (r39, r41): every kill of windows 59-67 crossed 12% by +159.2 s, all but two by
  +150.3 s; the burn from 12% takes 54-75 s and the tanks die 120-220 s into phase 3, mostly on the third or fourth
  beacon. Tank time is bought by holding Guardians down: ~67k/s of new and healed Guardian health to keep at 30%.

**Compositions on e2c25d67a (window 67, ten counted pulls each, r45).** A meets the done rule (kills A 8, B 1, C 1).

| Design | Kills (deaths) | 12% by +150.3 s | Never under 12% | Tanks dead by +80 s |
|---|---|---|---|---|
| A | 8 (2-31; clean uld16, 28, 25) | 8 of 10 (120-147), all killed | uld4 | none |
| B | uld11 19 | 4 of 10 (144-146), 1 killed | uld2, uld20 | uld20 |
| C | uld30 3 | 5 of 10 (125-148), 1 killed | uld9, uld21, uld27 | none |

Kills over the last four builds (30 pulls each): 9, 5, 8, 10; clean 5, 3, 5, 4.

**What B and C lose that A doesn't (window 67).**

1. **The burn after an in-time 12%**: A 8 of 8 killed, B 1 of 4 (three wiped at 2.3-2.5%, Yogg 0.13-0.17%/s after
   12%), C 1 of 5 (tanks dead +24-46 s after 12%). First tank death: A ~+185 s (none in 3 pulls), B and C ~+165.
2. **Who falls first**: C's bear in 7 of 9 wipes, holding the lighter pile by weight; B's warrior in 9 of 10, on the
   heavier pile; A's paladin and DK within 2 s of each other at +168-199 s.
3. **Fuller Guardians**: samples at 90%+ A median 19%, B 30%, C 31% (after 12% A 11-19%, B and C 33-46%); damage
   into Guardians over 30% ~98 / 90 / 85k/s. C has 9 ranged (no balance druid), A and B 10.
4. **Yogg's pace** (first 110 s of phase 3): fall 79.6 / 63.6 / 70.9k/s; bot melee on Yogg 54 / 54 / 53, the rest
   (pets, DoT ticks) 21.7 / 9.0 / 16.3.
5. **Idle pets** (r46): a pet summoned in combat casts nothing. Felhunter resummoned B 10 of 10, A 5, C 5; imp B 7,
   A 1, C 0; revived hunter pets 0-4 attacks a minute.
6. **No tank taunt ready** at swings on non-tanks: A 0-1 a pull (the DK always has one), B and C median 5-6.
7. **Pets on a Corruptor a beacon heal resets, beside the ranged station**: B uld2, uld8, C uld15, uld21 (73-94% of
   pet time to 12%; A at most 36%).
8. **Deaths before phase 3**: A 3 in 2 pulls, B 5 in 5 (uld20 aside), C 7 in 6. Phase 1 novas follow no design.

**Open failures, ranked (e2c25d67a, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. B and C's burn and tank clock (items 1-3): a tactic; leads below.
2. Yogg's pace in B: idle pets (r46).
3. Phase 3 raiders dead before the first tank death: fresh Guardians 11, draggers 21 of 322 taunts.
4. Melee lost before phase 3: phase 1 novas 52 in 22 pulls, brain room gaze 4, Squeeze 4, Death Rays 5.
5. Phase 2 tentacle build-up (B uld20); phase 3 leftovers (item 7); the brain team's return (~4 s in the gaze).

Leads (questions if picked): a pile weight that counts the tank (item 2; the second tank lives 3-12 s longer in C)
reopens the pile work Q9 (a) closed; ranged killing a Corruptor in their station's reach (Q11 (b)'s "faster").
Others: Fervor holders parked at the handover anchor (window 64); a blood DK's Death Grip; history rounds 17-20, 37.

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
  party` held: working as built (a free ready hunter at bare claims 68 of 78 → 0 of 44; hunter claims 27 → 62, 5
  dead), bare 40%+ deaths 6 → 12 with no hunter free at any; kept.
- r46 a pet summoned in combat gets its autocast (`yogg-saron pet autocast`, shared `toggle pet spell`,
  `yogg.petautocast`, `--pets`): unread.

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

## Round 46 (2026-11-29, window 67 on build e2c25d67a: round 45, 30 valid pulls, no freeze)

**Data.** Report `window67-yogg-saron.md`. All 30 traces read with `--phase3`, `--burn`, `--novas`, `--brain`, and
`--facing` on six; postmortems on uld6's bear. Scratch over the 30: the burn table per composition; damage by role
and target band; per-class bot damage; Yogg's fall in the first 110 s against bot damage aimed at him; bots dead
at phase 3; tank defensive casts; pet targets, distances and cast rates, then each pet's first snapshot against its
casts and its owner's `toggle pet spell` act rows; a Corruptor's health beside the ranged station (uld2).

**Deaths (counted pulls).** Guardian melee 677 (the wipes), phase 1 Shadow Nova 52 in 22 pulls, Drain Life 9, Death
Ray 5, Lunatic Gaze 64164 5 and 64168 4, Squeeze 4, Draining Poison 3, Sara's Blessing 3, Deafening Roar 2, Grim
Reprisal 1, Brain Link 1, 3 more. Per pull: the report. Phase 3 before the first tank death: fresh Guardians 11,
draggers before the heal 21 of 322 taunts.

**Verdict on r45: working as built, A, B and C alike; the bare deaths it targeted did not drop.** At bare paladin and
DK claims a free hunter with Deterrence ready stood 0 times (68 of 78); bare claims 78 → 44 (A 12, B 17, C 15);
hunter claims 27 → 62, 5 dead before the heal. Bare claims on 40%+ marks 15 → 19, dead 6 → 12 (A 5 of 8, B 5 of 6,
C 2 of 5), none with a hunter free. Covered 40%+ 59 claims, 10 dead (4 of 58). Draggers killed before the heal 17 of
317 → 21 of 322 (guard broken by 4). 12% by +150.3 s 13 → 17; kills 8 → 10 (A 3 → 8). Kept.

**Stop rules.** Not polished: kills A 8, B 1, C 1 (A alone meets the done rule). Not stuck: r44-r45 drags, r46 pets.

**What B and C lose that A doesn't.** State, items 1-8. In short: with equal bot melee on Yogg (54k/s in all three)
B's Yogg falls 16k/s slower in the first 110 s, nearly all of it in non-bot damage (A 21.7, B 9.0, C 16.3k/s); in B
and C a third of the Guardian samples sit at 90%+ (A a fifth), the first tank falls ~20 s sooner (C's bear on the
lighter pile, B's warrior on the heavier), and in-time crossings convert 1 of 4 and 1 of 5 against A's 8 of 8.

**Picked: idle pets, a bug behind B's pace.** A warlock or hunter pet summoned during the fight casts no attack of
its own until its owner drops out of combat: of 24 imps and felhunters summoned in phase 3 none cast Firebolt or
Shadow Bite to 12% (pre-pull ones 24-38 a minute, 32 of 32 casting), nor 4 felhunters summoned in phase 2 at
6:57-7:03; B uld8's, summoned 5:41, cast only after its owner's out-of-combat toggle at 7:18. Revived hunter pets
made 0-4 attacks a minute (pre-pull 12-37). A uld19 Uldnak's felhunter (guid 8589934609): summoned 8:23.17, chasing Yogg at 11.6 yd to
10:04 with its only cast Exhaustion; the imp beside it followed its owner 40.9 yd out with Yogg as target. B uld14:
both summoned at 8:05.99 and 8:06.72, the felhunter chasing Yogg at 20.6 yd for 2 minutes, 0 casts. By design B
loses most: felhunter resummoned 10 of 10, imp 7 of 10 (A 5 and 1, C 5 and 0).

**Root cause.** A pet summoned in combat comes without autocast, and `toggle pet spell`
(`TogglePetSpellAutoCastAction`, `PetsAction.cpp:359`) runs for warlocks and hunters only from their non-combat
strategies (`GenericWarlockNonCombatStrategy.cpp:82`, `GenericHunterNonCombatStrategy.cpp:30`); frost mages and unholy
DKs run it in combat (`FrostMageStrategy.cpp:45`, `UnholyDKStrategy.cpp:94`), and ghouls raised mid-fight cast
12-15 a minute (B uld14 6:47, C uld6 7:01). Owners' act rows: uld19 Uldnak's last `toggle pet spell` OK at 7:29,
right after its 7:28.7 summon, none after the 8:23 one; uld14 Ulegal and Ulegap the same at 7:12, none after 8:06.

**Fix.** `yogg-saron pet autocast` (`YoggSaronPetAutocastTrigger`, `ACTION_RAID + 2`) runs the shared `toggle pet
spell` while the encounter is live and the bot's pet has an autocastable spell that deals damage and is no taunt
off (`YoggSaronPetAutocastOff`, `YoggSaronPhase3.cpp:201`), retrying a pet every 10 s; every such spell is one the
shared action turns on, so the node goes quiet once it ran. Shared code untouched; the root cause stays in the
warlock and hunter non-combat strategies for every other boss. Same at 10 and 25, normal and hard mode; a human's
pet is never touched. Probe `yogg.petautocast` (the spell off, `on`, or `none` with no live pet); reader `--pets`
(each pet's casts on enemies, and on Yogg, to 12% by summon time, `summon_split`, test
`test_summon_split_counts_idle_pets_by_summon_time`).

**Next window.** `--pets`: pets summoned in the fight idle 0 (window 67 by `--pets`: warlock pets 33 of 34, hunter
pets 11 of 25, ghouls and water elementals 0 of 34, pre-pull 0 of 97), at 20+ a minute for imps and felhunters;
`yogg.petautocast` back to `on` within ~1 s of each summon.
B's Yogg fall in the first 110 s up from 63.6k/s, 12% by +150.3 s up from 4 of 10. Guards: draggers killed before the
heal at most 21 of ~322; no pet on a swinging Crusher's reach more often than window 67 (`yogg.petguard` `pulled`).
