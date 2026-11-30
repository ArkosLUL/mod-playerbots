# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:512-525`): drop
at (1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written
as instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the rest per `--help`, r56's `--saves`
among them), tests `tools/botobs/tests/test_botobs.py` (`YoggPhases`), native tests
`tools/nativetest/yogg_{pile,save_turn}_test.cpp`; rounds 1-55 in `history/yogg-saron.md`. A report's
deaths by mechanic count voided pulls too. Traces are RaidObs schema v17; pet guids carry tag 2 (`guid >> 32`),
guardians and totems 1; a pet's `cast` rows are the only sign it attacks; `dmg` rows are damage on the roster only, so
who hit a creature reads off the bots' snapshot targets (column 7); creature auras are not recorded (a beacon heal reads
off its `cast`).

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
- **The clock decides the pull** (r39-r55). Kills crossed 12% by +132-187 s, most by +157; after 12% Yogg falls
  ~0.20%/s, before it 0.11-0.14%/s. A tank dies to 2-4 hits of 10-25k inside 2.5 s, from a 50-100% bar, with 2+
  Guardians at 70%+ on it; failed beacon drags put them there (13 of window 90's 21 wipes had a mark's heal reach
  3+ others before the first tank death).

**Compositions on r54 (window 90, fea718ac9; 59 valid pulls, both reports).** None meets the done rule.

| Design | Kills | 12% by +150.3 s | Crossed late | Never under 12% |
|---|---|---|---|---|
| A | 10 of 20 | 10, 8 killed | 6, 2 killed | 4 |
| B | 5 of 19 | 5, 4 killed | 7, 1 killed | 7 |
| C | 3 of 20 | 6, 1 killed | 10, 2 killed | 4 |

Wipes by Yogg's lowest: 4 at 2% or less, 13 at 5% or less (C 7, A 5, B 1), 26 under 12%, 15 above. Window 88 (r53):
A 14, B 7, C 8 of 20. Kills per 10 over twelve builds: A 4-8, B 0-3.5, C 1-4.5.

**Open failures, ranked (windows 88 and 90).**

1. Failed beacon drags: 39 of 825 marks before a tank death reached 3+ others, 23 after a hunter's shot from under 18
   yd of the pile (r55). Left: 3 s taunts the pile tank takes back (uld26 10:44), an uncut Drain Life.
2. Tanks with no cooldown left at the end (r56, Q15): under 13% a tank with 2+ Guardians at 70%+ on it had a save
   running 28% of that time (window 90).
3. Never-crossing pulls, 15 of 59 in window 90: phase 2 leftovers, a fifth portal wave.
4. Shadow Nova (67 deaths in window 90).

Leads (questions if picked): a health-gated nova gap (novas 7 s apart killing a melee each late in phase 1); mark
kicks too slow for the hunter's run; a chain floor keeping the next Guardian above ~45%; B's bear never battle
rezzes; ranged on a Corruptor in station reach (Q11 (b)).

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
  mark`): fixed.
- r53 a rogue Feints the phase 1 nova (`YoggSaronNovaFeintFor`, `yogg.novadef` `feint`): fixed in C, working in
  B, not in A (5 rogue nova deaths in 60 pulls, was 5).
- r54 a stager short of its spot keeps walking through a gaze (`YoggSaronBeaconStageWalking`, `yogg.gaze`
  `stage`): fixed (off their spot with a gaze 19 of 183, were 132 of 320).
- r55 a hunter shoots a mark only where its heal misses the pile (`yogg.beaconshot`), a missed class taunt hands on
  after 0.3 s, the roar's presser keeps Concentration: unread (window 91).
- r56 the bot tanks' long buttons and the raid's saves held until Yogg is under 13%, then one at a time on a tank with
  2+ Guardians at 70%+ (`YoggSaronTankSaves`, `YoggSaronSaveTurn`, `yogg.saveturn`; Q15 (a), one window): unread.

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
gap. Q5, Q6 dropped: ask again only if a window shows them anew.

Q14 (2026-11-29, no to (a)): Thorim stays caged, Freya stays the only keeper: more than one keeper is not a
hard-mode kill (the user). The done rule is unchanged; the Guardian wall is to be solved inside Freya only.

Q15 (a) (2026-11-30, yes, for one window; built in r56, wording in round 55): hold the tanks' long buttons and the
raid's saves until Yogg is under 13%, then chain them. After its window: keep or drop it.

**Open questions.** None. Draggers get no save before 13% under Q15's wording: watch draggers killed before the heal.

## Round 56 (2026-11-30, window 90 on build fea718ac9: round 54, 59 valid pulls; builds Q15 (a))

**Data.** Both window 90 reports (`window90-yogg-saron-25n-job2.md`, `-job8.md`), all 59 traces with the new `--saves`,
`--burn` and `--phase3`; scratch over the same traces for the externals' targets, Hand of Sacrifice's cost and healer
mana. Round 55 runs in window 91 and was not judged.

**Verdict on r54: fixed**, as round 55 read it: in the 29 pulls it had not read stagers were over 5 yd off their spot
in 11 of 152 stagings with a gaze (26 of 146 without).

**Deaths (job 8, 30 pulls).** Guardian melee 626, Shadow Nova 41, Drain Life 11, Lunatic Gaze 64164 9, Death Ray 9,
Sara's Blessing 4, Curse of Doom 4, Deafening Roar 3, others 2 each or fewer.

**Stop rules.** Not polished (kills A 10 of 20, B 5 of 19, C 3 of 20 on one build). Not stuck: Q15 is a new tactic.

**Baseline for the chain (59 pulls).**

| | Before 13% | From 13% |
|---|---|---|
| Own buttons | 158: tank 64, after a heal 36, dragging 40, under 25% 17 | 62: 16, 27, 2, 16 |
| Raid saves on a tank | 69: after a heal 57, under 25% 9, else 3 | 31: 21, 4, 6 |
| Raid saves on a dragger / other non-tank | 54 / 29 | 18 / 12 |

(`after a heal` is any beacon heal in the 20 s before, failed drag or not; `--saves` cannot see Guardian auras.) From
13% the tanks spent 2020 tank-seconds with 2+ Guardians at 70%+ on them and had a button or save running for 557 (28%:
wipes 22%, kills 33%). At the first tank death under 13% (27 pulls) no own button was ready in 25, 19 had nothing
running, and Hand of Sacrifice was ready on a living paladin in 12. Nine wipes lost their first tank at 3.3-4.9%
of Yogg.

**Built (Yogg-only; 10 and 25, without Thorim, as the beacon work).** `Jobs/YoggSaronTankSaves` with the pure
`Jobs/YoggSaronSaveTurn` (native test):

- Hold: `yogg-saron tank button hold` (the six) and `yogg-saron raid save hold` (the three, every role). Lifted for a
  tank's own on a pile a failed drag healed (2+ Guardians with another's heal, the old rule's press) and under 25%
  with a Guardian in reach, where it gets an own button and a save whether or not class rules act. A save goes to a
  failed-drag pile under 50%, as before. From 13% class rules press a tank's button only while none runs; the raid's
  stay with the chain.
- Chain from 13%: 2+ Guardians at 70%+ within 8 yd, one running at a time, own first at 0.5 s left, the raid's at 1.5 s
  left, a ready own button unpressed for 2 s no longer blocks the raid's.
- The shape is Thorim's, not its code: his election serves one holder in named windows, this one several tanks at once
  on a running condition, so sharing would have rewritten his file while his own lane edits it. His bugs avoided:
  range by `IsWithinCombatRange`, election over every ready caster each 250 ms (free ones before mid-cast), a caster
  that has not cast in 2 s passed over for 3 s, power in the readiness check and `yogg-saron save mana hold` (19 of 67
  healing priests under 10% mana at +180 s).
- Hand of Sacrifice only from a paladin at 60%+, not staged, dragging, returning or under a healed Guardian: 70 of 74
  casts on tanks in window 90 were from 80%+ and ran a median 8.9 s; 9 casters died inside 14 s.
- A player: a human tank is called for his own button (`yogg.humancall`) and gets the raid's 2 s later if he stays
  bare; humans are never elected. The raid's election is the same code either way.
- Two things follow from the answer's wording, taken literally: draggers get no save any more (`yogg-saron beacon
  external` is off without Thorim) and a dragging bot tank keeps its long button for the end. 28 of the 213 saves had
  gone to a dragger before its heal (24 lived 12 s), about half a save per pull.

Reader: `--saves` (`save_cover`, `save_reason`, `ready_saves`, tests), not in `SUMMARY`. pb-check green.

Review: a human tank's swap-line call (3+ Guardians under 50%) skips a button the hold keeps for a bot tank
(`YoggSaronHoldsTankButton` on the human), so a player gets the same rule.

**Next window** (`--saves`). A tank's cover from 13% well over 28% (aim 70%+); long buttons before 13% under 40 in 60
pulls (was 158) and saves under 40 (was 152), each `tank under 25%` or `after a heal`; `yogg.saveturn` `nobody` only
once the three saves are spent; wipes with Yogg at 5% or less under 13 of 59, C above all (7). Guards: first tank deaths
before 13% no more than 21 of 59 pulls; draggers killed before the heal no higher than 39 of 633 (6%; if it is, propose the
pre-heal dragger as an exception); a paladin tank's threat with Avenging Wrath held longer. Window 91 runs r55 alone, so
the hunters' change can be told apart.

**Seen, not picked.** Bears press Frenzied Regeneration at `medium health`, so any one Guardian spent it (31 of its 37
presses before 13% on no heal). `ReadyTankDefensive` keeps Avenging Wrath held while Divine Protection is ready, now
most of the phase.
