# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-42
in `history/yogg-saron.md`. Pools `uld1`-`uld30`, ten copies of each design (pool n is A, B or C by (n−1) mod 3). A
report's deaths by mechanic count every pull, voided ones too: read verdicts off the valid pulls. Windows 56-64 ran
with no freeze, all 30 pulls valid. Traces are RaidObs schema v17; pet guids carry tag 2 (`guid >> 32`), temporary
guardians and totems 1. Snapshot rows carry no damage column for pets. Since core 36aa5ea3b (window 64) a phase 1
Guardian casts its Shadow Nova on the killing hit and dies 100 ms later.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas. What kills (window 64, 44 nova deaths): the
  enhancement shaman's 23.5k bar against a 23.4-23.9k unresisted nova (20, Reincarnation brings him back), Fervor
  holders (9: 6 with 0.4-1.6 s warning, mostly their button spent on the opening novas, 3 parked at the handover
  anchor), a second nova inside 6.5 s (8), a retribution paladin's own Hand of Sacrifice (r43's target).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Death Rays killed 12-14
  a window until r40, 1-3 since. Brain room melee die to a Laughing Skull's gaze after Grim Reprisal, Brain Link, or
  a Corruptor's Curse of Doom carried in (12 s fuse, no decurser below). Phase 3 opens mid-stun with 0-3 leftovers:
  a Crusher at 5-73% and a Corruptor that spawned 7:40-8:00 at 90-100% in most. A fifth wave or a short platform
  (uld17: 7 leftovers) loses the pull.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee spot,
  one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9). Ranged take Guardians to 30% (the user's floor), heaviest pile first, lowest health within
  it (r38), and burn Yogg under 12% (r25); melee put ~60% on Yogg before it. Shadow Beacon every 45 s marks 3
  Guardians, dragged to lanes. Each tank holds its own pile 15 yd apart (r35), a loose Guardian going to the
  lighter pile by weight (r36). Tanks die in a 2-3 s burst, mostly 0.5-17 s after a beacon heal. Yogg has 57.2M.
- **The clock decides the pull** (r39, r41): every kill of windows 59-64 crossed 12% by +150.3 s (window 64: by
  +142.2); the burn from 12% takes 55-66 s and the tanks die 150-200 s into phase 3, so a crossing near 150 wipes
  at 1.6-12%. Yogg's pace goes with melee damage, and **the melee alive at phase 3 decide it**: window 64's 19
  full-melee pulls crossed in time 14 times for all 9 kills, the 10 short ones once (uld19, 148 s, wiped at 1.6%).
  Yogg falls 8.5-10.4% from +10 to +70 s in kills, 5.9-8% in the slow pulls.

**Compositions on 75bd5a0f4 (window 64, ten pulls each, r42).** None meets the done rule (kills A 3, B 3, C 3).

| Design | Kills (deaths) | 12% by +150.3 s | Never under 12% | Melee short at phase 3 |
|---|---|---|---|---|
| A | uld13 3, uld16 3, uld7 12 | 7 of 10 (124-149) | uld28; uld1 phase 1 wipe | uld19, uld28 |
| B | uld20 0, uld23 1, uld29 17 | 4 of 10 (133-149) | uld14, 17, 26 | uld2, 5, 14, 17 (4), 26 |
| C | uld21 3, uld30 9, uld15 13 | 4 of 10 (123-149) | uld3 | uld3, 18, 24 |

Kills over the last four builds (30 pulls each): 9, 5, 5, 9; clean 5, 3, 3, 5.

**Composition differences.**

1. **The paladin or warrior holds the heavier pile** in 29 of 30 and dies first in A 7 of 9, B 7 of 10, C 6 of 9
   (window 61).
2. **B's and C's healers run dry by +180 s** (window 55d); a B priest starts phase 3 at 2-36% mana in 5 of 10.
3. **B's Yogg is slowest**: 12% by +150 s in 11 of 40 over windows 59-64 (A 20, C 20); B lost melee in 5 pulls of
   window 64.
4. **Collapses by +80 s**: windows 57, 59, 61, 63, 64: 3, 0, 2, 1, 1 (uld17: 4 melee dead, 7 leftovers).
5. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (75bd5a0f4, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. Melee lost before phase 3: 13 in 10 pulls, none killed (phase 1 nova 7: retribution paladins 5, of those 2 by
   their own Hand of Sacrifice, fixed in r43; the brain room 5: Curse of Doom carried in 3, skull gaze 1, Brain Link
   1; Squeeze 1).
2. Phase 3 leftovers: pets on a wave 4 Corruptor at 90-100% for 40-83% of their time to 12% in 7 pulls (Q11); a
   Crusher at 72-73% holding the ranged ~40 s (uld3, 9, 28).
3. The burn after 12%: 6 wipes crossed in time (124-149 s) and lost both tanks 2-60 s later.
4. B's phase 2 tentacle build-up (fifth waves, window 61; uld17).
5. The brain team's return: ~4 s standing in the first gaze.

Leads, not picked: Fervor holders parked at the handover anchor by `guardian positioning` while a Guardian under
50% lives within 17 yd (uld3, 15, 25: 7-8 s of warning, all three dead); window 64 uld1 (A, 33 min before the
rest): a tank and 6 melee never got into the room alive, 25 Guardians, a phase 1 wipe at 3:28; hunters killed by
fresh phase 3 Guardians at the station (6 in window 64); a blood DK's Death Grip, never cast. Older leads:
history, rounds 17-20, 37.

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
- r37 a bot tank keeps its tank form all fight: fixed (bears 0 s out of form).
- r40 no walk toward a Death Ray (`yogg.ray*`), the ray cast cut covers channels, a walk booked on the other level
  dropped (`yogg.levelwalk`): fixed (Death Ray deaths 14 → 1-3).
- r41 proper pets skip a leftover a staged lane's heal resets, over 40% (`yogg.petguard` `spent`): fixed (lane
  Corruptors at 98-100% all phase drew 0-1% of the pets in uld7, 11, 16).
- r42 without Thorim a proper pet with no killable leftover hits Yogg (Q10 (a)): fixed (pets on Guardians to 12%
  17.5% → 0-2%, on Yogg 16-99%, the rest on off-lane Corruptors).
- r43 a paladin casts Hand of Sacrifice for a nova only while its own coming nova plus 30% of the victim's leaves
  it alive (`YoggSaronSacrificeAffordable`, `yogg.sachold`): unread.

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
not their owner's Guardian. Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly
one healer; a finished bot waits at the stage unless a live tentacle stands within 40 yd of it; the room healer
heals a reprisal-held bot first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power:
a bot tank breaks a Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive
phase 1 positions from the measured orbits, one navprobed position change per round, the melee core first, picked
only when it ranks first. Phase 3 burn (Q3): under 12% the ranged leave the Guardians for Yogg. Healers hold the
phase 3 melee spot at a known cost. A feral druid drags last. Left alone by choice: the shaman's Reincarnation onto
the stack, late Guardians woken by the back line, the raid working the next Guardian while a low one waits out its
gap. Q5 and Q6 dropped as overtaken by the refactor: ask again only if a window shows them anew.

**Open questions.** Q11 (round 43): pets and a full Corruptor in phase 3.

## Round 43 (2026-11-28, window 64 on build 75bd5a0f4: round 42 on core 36aa5ea3b, DC keeper key 815, no freeze)

**Data.** Report `window64-yogg-saron.md` (29 pulls in its table; uld1 is `603_13_yogg-saron_1795877569`, a phase
1 wipe, also counted). All 30 traces read with `--phase3`, `--burn`, `--tentacles`, `--novas`, `--fervor`;
`--brain` on uld3, 14, 17, 19, 24. Scratch over all 30: the roster dead at phase 3 with each death's rewind,
phase 1 nova deaths by kind, Hand of Sacrifice casts by caster role with the transfer and the caster's death
(now `--novas`), Curse of Doom applications, Yogg's health at fixed phase 3 offsets.

**Deaths.** Guardian melee 622 (the wipes), phase 1 Shadow Nova 41 in 19 pulls, Lunatic Gaze 7, Drain Life 5, Curse
of Doom 3, Hand of Sacrifice 3, Roar 2, skull gaze 2, Sara's Blessing 2, Squeeze 2, Death Ray 1, Brain Link 1. Per
pull: the report.

**Verdicts.** r42 fixed: proper pets to 12% on Guardians 17.5% → 0-2%; on Yogg 89-99% in 9 pulls, 16-86%
elsewhere, the rest on a Corruptor no lane resets (uld2 83%, uld27 68%, uld9 67%, uld18 64%, uld4 61%, uld30
52%). r41 fixed: Corruptors in a lane at 98-100% all phase drew 0-1% (uld7, 11, 16). 12% in time 15 of 29 (window
63: 12 of 30), kills 9 (5).

**Stop rules.** Not polished: kills A 3, B 3, C 3. Not stuck: rounds 40-42 picked Death Rays and the pets;
melee lost before phase 3 is a first pick.

**Picked: melee lost before phase 3** (13 in 10 pulls; 0 of those 10 killed, 1 crossed in time). Of the 13, phase 1
novas took 7, 5 of them retribution paladins (2 of ~9 melee per roster). Five of the nine retribution paladin
deaths in phase 1 (uld1's wipe aside) took their own Hand of Sacrifice's transfer: uld2 Uldyan 1:39.9 (nova
22.3k + 8.3k transfer, cast 0.7 s before on Uldyaw, who took 27.7k and lived), uld5 Uldvan 2:14.5 (12.6k moved
over two novas, stayed dead), uld7 Uldban 1:10.2 (the transfer was the killing blow), uld3 Uldzaw, uld25 Uldtan.
Over the window retribution paladins cast it 40 times in phase 1 and 6 died inside the hand (uld17 Uldlan too, a
Fervor holder, nothing moved); protection 15 and holy 15 casts, no caster lost.

**Root cause.** `YoggSaronNovaExternalTrigger` (`YoggSaronTriggers.cpp:932`) lets any paladin cast the nova
external, and `PickExternal` (`YoggSaronActions.cpp:1974`) never weighed the caster's own hit. A retribution
paladin stands in the same stack and eats the same nova: 25.7-28.6k planned against its 30.8k bar, plus 30% of the
victim's 25.7-28.6k. A holy paladin at the 21.5 yd station takes only the transfer.

**Fix.** `YoggSaronSacrificeAffordable` (`YoggSaronNova.cpp:406`): Hand of Sacrifice only while the caster's health
beats its own planned nova (`YoggSaronNovaDamageFrom` over the Guardians under 10% in the room, Fervor doubled,
two at most) plus `ULDUAR_YOGG_SARON_SACRIFICE_TRANSFER_PCT` (30) of the victim's; held, it notes `yogg.sachold`
with the victim and the claim stays free for another healer. No Guardian under 10% (phase 3's beacon external)
plans 0 and nothing changes. Same at 10 and 25, normal and hard mode, with or without a player. Reader: `--novas`
`Hand of Sacrifice in phase 1` (casts by caster role, transfer, casters dead inside their hand) and the
`yogg.sachold` count; test `sacrifice_outcomes`.

**Next window.** `--novas`: Hand of Sacrifice by `melee` casters near 0, `yogg.sachold` rows on the retribution
paladins, casters dead inside their hand 0; retribution paladins dead at phase 3 down from 5; holy and protection
casts no fewer than 15 / 15 unless held. Guard: phase 1 nova deaths other than the enhancement shaman's not up
from 24.

**Q11. Pets and a full Corruptor in phase 3.** r42 moved the pets off Guardians, but a Corruptor that spawns
7:40-8:00 and opens phase 3 at 90-100% off the lanes is a killable leftover, so the pets put 40-83% of their time
to 12% on it in 7 pulls: about six pets at ~1k/s each take 90-155 s to kill its 807k, nearly the whole run to 12%
(uld2: 154 s, 985 pet-s). Should phase 3 pets skip a Corruptor over 50% and hit Yogg? (a) Yes (recommended): about
6k/s more on Yogg, a tenth of his pace in those pulls (uld2 188 → ~171 s, uld27 156 → ~147, uld4 149 → ~142); its
curses are dispelled (990 applications, 9 landed all window) and uld7 and uld16 killed with one at 100% all phase.
(b) Keep killing it, as now.
