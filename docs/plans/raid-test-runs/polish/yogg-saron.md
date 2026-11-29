# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:512-525`): drop
at (1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written
as instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; also `--room`, `--pets`, `--rez`,
`--brain` `before the healer`, `--phases` `front line stepped back to the middle` and `the nova after Sara's`,
`--threat` `held low Guardians ... as a bot tank's target`, `--burn` `lust`, `--phase3` beacons `a bot tank on a
dragged mark`, `--novas` `rogues in phase 1`), tests `tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test
`tools/nativetest/yogg_pile_test.cpp`; rounds 1-52 in `history/yogg-saron.md`. A report's deaths by mechanic count
voided pulls too. Traces are RaidObs schema v17; pet guids carry tag 2 (`guid >> 32`), guardians and totems 1; a
pet's `cast` rows are the only sign it attacks; `dmg` rows are damage on the roster only, so who hit a creature reads
off the bots' snapshot targets (column 7); creature auras are not recorded (a beacon heal reads off its `cast`).

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas; since r50 a bot tank leaves a held Guardian.
  A nova takes 75-95% of a melee bar (median landed ~15.6k, tail 22.7-25k); pools under one nova die from full:
  rogues (19.5-24.7k bars, hits 23.1-23.8k: 22 deaths in windows 80-81, r53), the enhancement shaman 21.4-23.7k
  (and its Reincarnation onto the stack).
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee take the Guardians to the anchor (21.5 yd, bearing
  109°); clouds lose their auras at +4 s (r49).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness. Brain per wave 1-3 ~20%, so four waves end it; a fifth loses
  the pull. Melee lost in phase 1 shrink the brain team and the platform's stunned damage, so tentacles pile up:
  windows 80-81's 16 never-crossing pulls lost a median 3 bots before phase 3 (kills 0-1) and opened it on 0.64
  Crusher and 1.51 Corruptor of health (kills 0.24, 0.77); their roster was gone +103-200 s into phase 3.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one
  spawns every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a
  tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58%
  on Yogg, 25-30% on beacon-healed Guardians (the user's choice), 6-8% in gazes. Heroism at the 12% crossing (r51).
  Shadow Beacon every 45 s (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes; a mark left within 20 yd of
  the pile at the heal resets it. Most healers are at 1-50% mana by +180 s, B's lowest (no resto druid).
- **The clock decides the pull** (r39-r53). The fourth beacon is a wall: over windows 80-81's 24 crossing wipes the
  first tank died +154-212 s into phase 3 whether Yogg crossed 12% at +137 or +188 s. After 12% he falls ~0.20%/s, so
  kills crossed by +131-174 s, and before it the fall decides: A 0.126%/s, B 0.103, C 0.122 (+10 to +130 s). Before
  12% melee (72-83k/s) put 64-65% on Yogg and 33-34% on Guardians under a heal; ranged (88-101k/s) ~1% on Yogg,
  51-56% on Guardians, 32-35% on healed ones, 11-16% on tentacles; healed Guardians the melee hit went from a median
  5-16% to 41-46% over the heal.

**Compositions on r52 (window 80, 314ce38e2, and window 81, 67df0b13c; 60 pulls).** None meets the done rule (kills
A 12, B 2, C 6 of 20; clean A 8, B 0, C 5).

| Design | Kills | 12% by +150.3 s | Crossed late | Never under 12% |
|---|---|---|---|---|
| A | 12 | 10, 8 killed | 8, 4 killed | 2 (uld16, 19) |
| B | 2 | 2, 1 killed | 9, 1 killed | 9 (uld5 ×2, 11 ×2, 23 ×2, 17, 20, 26) |
| C | 6 | 8, 5 killed | 7, 1 killed | 5 (uld3, 6, 9, 18, 27) |

Kills per 10 pulls over ten builds: A 4-8, B 0-2, C 1-4.5.

**Open failures, ranked (windows 80-81).**

1. Phase 3's end, the fourth-beacon wall (above): 24 crossing wipes, B and C too slow on Yogg before 12% (Q14).
2. Early collapse after phase 1 losses: 16 never-crossing pulls (B 9, C 5, A 2); Shadow Nova 67 deaths
   (`--novas` lists 73: enhancement shamans 31 with Reincarnation repeats, rogues 22, paladins and warriors 6 each).
3. Never-crossing pulls stuck at 12.5-17.4% (B uld5, 11, 20; C uld3, 6). 4. B's ranged 82k/s over phase 3, A's 100k/s.

Leads (questions if picked): a health-gated nova gap (novas 7 s apart killing a melee each late in phase 1, uld18
w80 2:04-2:25); hunter shots from inside the pile on a late claim; mark kicks too slow for the hunter's run; a
chain floor keeping the next Guardian above ~45%; B's bear never battle rezzes (shared druid code); a pile weight
counting the tank; ranged on a Corruptor in station reach (Q11 (b)).

**Shared code, not Yogg's.** Kings missing on rogues, warriors or DKs in some pulls (first deaths: A rogues 4 of 8,
B 6 of 16; A warriors with no blessing 4 of 10), paladins still blessing in combat at +25 s. The class rogue `low
health` Feint never fired in 60 pulls (an instant nova outruns it).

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
- r53 a rogue Feints the phase 1 nova (`YoggSaronNovaFeintFor`, `yogg.novadef` `feint`): unread.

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

## Round 53 (2026-11-29, windows 80 and 81 on builds 314ce38e2 and 67df0b13c: round 52, 60 valid pulls)

**Data.** Reports `window80-yogg-saron.md` and `window81-yogg-saron.md` (30 pulls each, one per pool). All 60 read
with `--phase3`, `--burn`, `--rez` and `--novas`. Scratch: phase 3 damage before 12% by target kind (Guardians under
a heal or not) and the healed Guardians' health over each heal; leftovers against outcome; rogue nova hits against a
10 s Feint; DBC rows for Feint 48659, Cloak 31224 and Shadow Nova 62714 / 65209.

**Deaths (60 pulls).** Guardian melee 1272, Shadow Nova 67, Lunatic Gaze 64164 15, Death Ray 10, Drain Life 8, Sara's
Blessing 7, Deafening Roar 6, Squeeze 5, Lunatic Gaze 64168 4, Draining Poison 2, Brain Link 2, Curse of Doom,
Crush, a script kill and Consecration 1 each.

**Verdict on r52: fixed.** `a bot tank on a dragged mark` 16 of 604 marks (w80 7 of 283, w81 9 of 321; was 23 of
609), pulled back by it 1 (w80 uld23; was 5). `yogg.tankhold` `leave mark` 93 rows and `leave mark idle` 2, in 49
of 60 pulls. Guards: the crossing wipes' first tank death after 12% median +25.7 s (was +28); handbacks to a tank
+0.1 s, a hunter's +1.6-2.3 s. Kills 20 of 60 (A 12, B 2, C 6) against window 78's 25 (13, 3, 9): inside the
ten-build band, so no regression call.

**Stop rules.** Not polished (table in State). Not stuck: the wall is a question, and the rogue nova is a new pick.

**Picked: phase 3's end, a plan change (Q14).** Crossing wipes lose their first tank at +154-212 s into phase 3
whatever the crossing (+137 to +188 s), so Yogg must cross by ~+150 s, which needs ≥0.13%/s before 12%. B falls
0.103, C 0.122, A 0.126. The damage goes where the user's rules send it (State: ranged to the 30% floor and the
heaviest pile, melee on healed Guardians); no bot is off its intent there, so no bug fix closes B's 25%.

**Q14 for the user.** Freya-only Yogg has stayed at A 4-8, B 0-2, C 1-4.5 kills per 10 for ten builds, and the
phase 3 wall above is why: nothing kills an Immortal Guardian without Thorim, so the pile grows until the fourth
Shadow Beacon kills the tanks around +154-212 s, and only A makes Yogg fast enough. Which plan?

- (a) **Free Thorim as well** (DC `uld-yogg` keeper mask Freya + Thorim). Titanic Storm kills each Guardian that
  reaches Weakened every 2 s against one spawn per 10 s, so the pile stops growing and the wall goes; Thorim also
  adds 20% health and 10% damage. The strategy's Thorim paths key on his own bit (`YoggThorimKeeperActive`: the
  10% rule, no drags), so they run as written. Cost: a lighter hard mode (two Keepers instead of one) and a
  mod-dungeon-clear change.
- (b) **Keep Freya only and lower Yogg's done rule**, e.g. 5 of 10 per composition, or close Yogg at this plateau.
- (c) **Keep Freya only and keep the melee on Yogg through beacon heals** (the r3 leave-alone, declined then). About
  25k/s more on Yogg, B's fall to ~0.14%/s; the healed Guardians would end each heal ~30 points higher on the tanks.
- Recommended: (a). It is the only one that removes the wall rather than racing it; (c) trades tank deaths for
  Yogg damage with no evidence which wins, and (b) stops polishing B and C.

**Picked second, independent and small: rogues never Feint the nova.** 22 rogue phase 1 nova deaths (A 5, B 9,
C 8) in 1214 rogue nova hits, none under Feint; no rogue cast Feint in 60 pulls (`yogg.novadef` picked Cloak 119
times). Each death was one nova on a 19.5-24.7k bar (hits 23.1-23.8k, 30.9-47.9k under Fervor or a chain), and half
the hit leaves all 20 overkill-counted ones standing; a Feint every 10 s at the first ready nova covers 792 of 1214
hits and 17 of 20 lethal ones. Cause: `NextMagicDefensive`'s table (`RaidTankDefensive.cpp:59-74`) gives a rogue
only Cloak (90 s), and the class `low health` Feint comes after an instant nova. Feint 48659 is aura 229, −50% on
every school for 6 s, 10 s cooldown, 20 energy, at an enemy in melee range; `Spell.cpp:8761` applies
`CalculateAOEDamageReduction` to the nova's area effect.

**Fix.** `YoggSaronNovaFeintFor` (`YoggSaronNova.cpp`): a rogue bot with a nova due, Feint known, ready, paid for and
lasting the need, at its victim or a low Guardian in melee range, never over a running Cloak. `yogg-saron nova
defensive` casts it while half the hit leaves the bot standing, else the table's button (Cloak), else Feint anyway,
and stands down while a Feint already covers that case; the external gate counts a ready or running Feint as the
rogue's own 50%. Yogg-only; phase 1 Guardians only, so the same at 10 and 25 and any Keeper count; a human rogue
is untouched. Reader: `--novas` `rogues in phase 1` and Feint in `ladder rows a bot cast` (`feint_hits`, test
`test_feint_hits_counts_hits_and_deaths_inside_a_feint_span_only`). Docs: the boss doc's ladder (Feint) and burn
(the wall) paragraphs, and its trace notes.

**Next window.** `--novas` `rogues in phase 1`: deaths near 0 (was 22 in 60 pulls), most hits under Feint,
`yogg.novadef` `feint` rows. Guards: Cloak picks no higher than 119, nova deaths under 67, deaths before phase 3
down; never-crossing pulls fewer than B 9, C 5 of 20 if the rogues were what started those collapses.

**Seen, not picked.** Enhancement shamans 31 of the 73 listed nova deaths, Reincarnation repeats included (left
alone by choice). B's ranged deal 82k/s over phase 3 against A's 100k/s. Melee damage before 12% on Guardians not
under a heal: 2%.
