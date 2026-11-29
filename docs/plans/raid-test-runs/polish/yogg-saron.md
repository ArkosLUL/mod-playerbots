# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; also `--room`, `--pets`, `--rez`,
`--brain` `before the healer`, `--phases` `front line stepped back to the middle` and `the nova after Sara's`,
`--threat` `held low Guardians ... as a bot tank's target`, `--burn` `lust`, `--phase3` beacons `a bot tank on a
dragged mark`), tests `tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test
`tools/nativetest/yogg_pile_test.cpp`; rounds 1-51 in `history/yogg-saron.md`. A report's deaths by mechanic count
voided pulls too. Traces are RaidObs schema v17; pet guids carry tag 2 (`guid >> 32`), guardians and totems 1; a
pet's `cast` rows are the only sign it attacks; `dmg` rows are damage on the roster only, so who hit a creature reads
off the bots' snapshot targets (column 7); creature auras are not recorded (a beacon heal reads off its `cast`).

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas; since r50 a bot tank leaves a held Guardian.
  A nova takes 75-95% of a melee bar (median landed ~15.6k, tail 22.7-25k); pools under one nova die from full: A's
  rogues without Kings 21.6-21.9k, the enhancement shaman 21.4-23.7k (and its Reincarnation onto the stack).
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee take the Guardians to the anchor (21.5 yd, bearing
  109°); clouds lose their auras at +4 s (r49).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness. Brain per wave 1-3 ~20%, so four waves end it; a fifth loses
  the pull. Melee lost in phase 1 shrink the brain team and the platform's stunned damage, so tentacles pile up:
  4-9 phase 1 deaths left 5.4-8.2M of tentacles and a phase 3 that died at 27-28% (uld5, 10, 20).
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one
  spawns every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a
  tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58%
  on Yogg, 25-30% on beacon-healed Guardians (the user's choice), 6-8% in gazes. Heroism at the 12% crossing (r51).
  Shadow Beacon every 45 s (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes; a mark left within 20 yd of
  the pile at the heal resets it (both tanks up, window 78 job 1: 22 of 255 marks, 103 Guardians: dragger died 5
  marks, Drain Life pinned it in the hunter's ≤5 s run 6, a bot tank pulled it back 3, other 8). Most healers are at
  1-50% mana by +180 s, B's lowest (no resto druid; its second priest starts phase 3 at 4-64% in 6 of 10).
- **The clock decides the pull** (r39-r51). Window 78 (lust at 12%, 60 pulls): crossings median +151.4 s; by +150.3
  s 24, 16 killed; later 26, 9 killed (to +167.8 s); after 12% Yogg falls 0.20%/s in kills; tanks die in a 2-3 s
  pair a median +28 s after the crossing, as the burn lets Guardians drain back. Window 75 (early lust): median
  +138 s, every kill by +150.3 s, in time 39 of 60 killed 19, after 12% 0.17.

**Compositions on 1bab554cb (window 78, 60 counted pulls, r51).** None meets the done rule (kills A 13, B 3, C 9 of
20; clean A 10, B 2, C 8).

| Design | Kills | 12% by +150.3 s | Crossed late | Never under 12% |
|---|---|---|---|---|
| A | 13 | 8, 7 killed | 9, 6 killed | 3 (uld19 phase 2 wipe; uld10 28%; uld1 13.8%) |
| B | 3 | 2, 1 killed | 13, 2 killed (wipes at 2.3-11.9%) | 5 (uld5 ×2 28-30%, two five-wave; uld20 27%; uld8, 11 14-19%) |
| C | 9 | 14, 8 killed (wipes at 2.6-7.2%) | 4, 1 killed | 2 (uld18 15.4%, uld12 13.4%) |

Kills over the last four builds: 25 of 60, 9 of 30, 19 of 60, 7 of 30; clean 20, 7, 10, 6. Per 10 pulls over
eight builds: A 4-8 kills, B 0-2, C 1-4.5.

**Open failures, ranked (1bab554cb, 60 valid pulls; detail from job 1).**

1. Phase 3's end: 25 crossing wipes (B 11 of them, late), tanks dead a median +28 s after 12%; pile-reaching
   beacon heals (above), healer mana by +180 s.
2. Phase 1 nova deaths, 88 in 36 pulls; job 1's multi-kill novas 7 (21 deaths, max 5: uld19's at the back line);
   4-9 losses end the pull (uld5, 10, 19, 20).
3. Stalls at 13-19% after a pile heal (uld1, 12, 18; uld8, 11). 4. B's slow first minute (median 6.2% of Yogg in
   60 s, A and C 7.4), a bot down at phase 3 in 5 of 8.

Leads (questions if picked): a health-gated nova gap (uld10's four-kill nova 8.4 s after the last on unrefilled
bars); hunter shots from inside the pile on a late claim, then Deterrence pins the mark there (uld24 7:51); mark
kicks too slow for the hunter's run (uld22 3.3 s, uld12 uncut); a chain floor keeping the next Guardian above ~45%;
B's bear never battle rezzes (shared druid code); a pile weight counting the tank; ranged on a Corruptor in station
reach (Q11 (b)).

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
- r51 Heroism at the 12% crossing (Q13 (a)): working (−0.2 to +1.6 s, every living bot): the burn quickened (0.17
  → 0.20%/s), late crossings now kill (9 of 26), kills 19 → 25 of 60 (A, C up, B flat), the crossing slipped (+138
  → +151 s median).
- r52 a bot tank drops a dragged mark it still targets (`YoggSaronTankLeavesDraggedMark`, `yogg.tankhold` `leave
  mark`): unread.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle (joiners 53-85 yd out); a low-mana healer sent last (r13); melee stepping out of
  the phase 1 nova (late on 44 of 74, woke Guardians); the tanks' area damage in the phase 1 hold (r20, Guardians
  off a tank twice as often); hunters Misdirecting fresh Guardians (r27, 4 raiders killed); piles by head count
  (r35); the heavier tank waiting out the lighter one's taunt until the ring (r37 draft: 9 of 214 takes moved); a
  handover walk lead holding the middle (bots still in the ring when it lit, boss doc).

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

**Open questions.** None.

## Round 52 (2026-11-29, window 78 on build 1bab554cb: round 51, 60 valid pulls)

**Data.** Report `window78-yogg-saron-25n-job1.md` (30 pulls) and a second job on the same build (30 more, on disk,
report regenerated with `--pulls 2`). All 60 read with `--burn` and `--phase3`; job 1 also with `--phases`,
`--novas`, `--threat`, `--rez`, `--tentacles`, `--fervor` (uld10), `--portals` (uld11). Scratch: a burn and lust
table; nova deaths with pools and blessings at death; each mark's holder, Drain Life and tank targets from the mark
to its heal; hunter shots against the lane spots; melee damage by Guardian state.

**Deaths (60 counted pulls).** Guardian melee 1030, Shadow Nova 88, Lunatic Gaze 64164 15, Death Ray 13, Draining
Poison 10, Deafening Roar 9, Drain Life 8, Curse of Doom 7, script kills 7, Sara's Blessing 6, Squeeze 6, Lunatic
Gaze 64168 5 (job 1's uld19 phase 2 wipe holds most poison, curse and reprisal deaths).

**Verdict on r51 (Q13): working.** `--burn` `lust` in all 50 crossings: Heroism −0.2 to +1.6 s from 12%, on every
living bot; `--phase3` shows none before it (one late second cast, uld21 job 1, 4 bots). After 12% Yogg fell
0.16-0.22%/s in kills (median 0.20, was 0.17). Late crossings now kill: 9 of 26 after +150.3 s (to +167.8 s; was 0
of 11), in-time ones 16 of 24 (was 19 of 39). Near-miss wipes (within 3.4%) 8 of 60 (was 12), first tank death after
12% in crossing wipes median +28 s (was +31). Kills 25 of 60 (A 13, B 3, C 9 of 20) against 19 (A 8, B 4, C 7), A
and C up, B flat. The guard missed: crossings by +150.3 s 24 of 60 (was 39), median +151.4 s (was +138), since the
early cast's 40 s no longer speed the first minute; 50 of 60 still crossed (50). Job 1's three phase 3s at 27-28%
(uld5, 10, 20) followed 4-9 phase 1 deaths, not the missing Heroism.

**Stop rules.** Not polished: kills A 13, B 3, C 9 of 20 (clean 10, 2, 8). Not stuck: this round's pick is new.

**Where job 1's 30 went.** Kills 11. Crossing wipes 12: in time C uld21, 24, 6 and B uld17; late A uld22, B uld11, 14,
29, 23, 26, C uld15, 27. Never 7: uld19 phase 2 wipe (9 nova deaths, the 1:00.5 one at the back line killing 5 after
an 11% Guardian left Uldnam for a hunter and the ranged killed it 14 yd out); uld5, 10, 20 at 27-28%; uld1, 12, 18
stalled at 13-15% after heals reaching 9, 8 and 6 pile Guardians.

**Picked: phase 3's end, the bug inside it: bot tanks pull dragged marks back.** With both tanks up 22 of 255 marks
healed 2+ other Guardians (103 in all). By cause: dragger died 5 marks (23), Drain Life during the hunter's run 6
(22), a bot tank pulled it back 3 (8), other 8 (21). The pull-back is the one where bots do against the strategy's
intent; a bot tank targeted 16 of 288 dragged marks, pulling 4 back, 3 of them bears (job 2: 7 of 321, 1).

uld17 (B) beacon 3 (mark 10:42.6, heal 10:53.0): mark …614 sat on the bear Uldlab when marked; Uldlam's Dark Command
took it at +0.1 s and dragged it 34-36 yd out, but Uldlab kept it as target: Faerie Fire (Feral) +0.6, Maul +1.6,
Feral Charge +4.6, Maul +6.5 and +8.1; back on the bear at +7.3 (`missed`), Uldlaj's shot at +9.5 too late; the heal
reached 3 others, both tanks dead +46 s after the crossing, wipe at 3.77%. uld12 (C) beacon 2: Uldgab on …669
after Uldgam's Dark Command (Faerie Fire +1.2, Maul +2.0, Mangle +4.0, Maul +4.3, +6.0), `missed` +4.0, shot +5.2,
4 others reached. uld6 9:50 (Uldwab, Maul) 3 others; uld7 9:10 (a prot paladin's Holy
Vengeance) 1.

Cause: in phase 3 the target resolver skips tanks (`YoggSaronSetDpsPriorityTrigger`, `YoggSaronTriggers.cpp:309`),
so a bot tank's target is guardian control's alone. `ControlPhaseThree` never picks a claimed mark
(`IsYoggSaronHoldableGuardian` excludes `beaconDrags`), but it retargets only at its last step, after taunts and the
leash, and its no-pile branch returns false; the trigger never fires on the mark. So the Guardian the tank held when
it was marked stays its target, and the class rotation (Maul, Mangle, Faerie Fire, Feral Charge) keeps hitting it.

**Fix.** `YoggSaronTankLeavesDraggedMark` (`YoggSaronTanks.cpp`): a tank not dragging whose target is a claimed
Guardian. Guardian control's trigger fires on it, and `ControlPhaseThree` first runs `LeaveDraggedMark`: its nearest
own holdable Guardian, else Yogg in melee reach, else no target (`yogg.tankhold` `leave mark` / `leave mark idle`).
Claims exist only without Thorim; the same at 10 and 25, normal or hard mode; a human tank is untouched and never
claims. Reader: `--phase3` beacons `a bot tank on a dragged mark: N of M marks, pulled back by it K`
(`tank_on_drag`, test `test_tank_on_drag_counts_fresh_living_tank_targets_while_a_dragger_holds_and_the_pull_back`).
Docs: the boss doc's claims bullet, and its lust bullet with Q13's numbers.

**Next window.** `a bot tank on a dragged mark` near 0 per ~300 marks, pulled back 0 (was 23 of 609, 5), with `leave
mark` rows where it fired. Guards: `back on a tank` handback times, `fresh on a raider` and the median first tank
death after 12% (+28 s) no worse.

**Seen, not picked.** Kings missing on rogues, warriors and DKs in some pulls (State, shared code). Enhancement
shamans were 19 of the 48 nova deaths. Hunter shots from inside the pile on a late claim (uld24 7:51.2, from 10 yd,
Deterrence then held the mark 4.6 yd off the hunter at the pile). Melee damage outside gazes on Guardians that were
not beacon-healed: 1-2%.
