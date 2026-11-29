# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; also `--room`, `--pets`, `--rez`,
`--brain` `before the healer`, `--phases` `front line stepped back to the middle` and `the nova after Sara's`), tests
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-48 in
`history/yogg-saron.md`. A report's deaths by mechanic count voided pulls too. Traces are RaidObs schema v17; pet
guids carry tag 2 (`guid >> 32`), guardians and totems 1; a pet's `cast` rows are the only sign it attacks. Since core
36aa5ea3b a phase 1 Guardian novas on the killing hit.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas. A nova takes 75-95% of a melee bar; mid-phase
  the melee are back at 100% by the next one 6-9 s later.
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee walk to the anchor (21.5 yd, bearing 109°, on orbit
  2, 25 yd from the station) dragging the Guardians. Clouds lose their auras at +4 s and despawn at +9 s, a summon
  needs 10 s, so no touch can wake one (r49). The kill after Sara's 4.4-11.9 s later finds melee still at 34-75%
  when the healers walked in between: window 71, 20 melee dead at it (A 2, B 10, C 8). HoTs keep landing while
  healers walk: healing on melee in that window, medians A 15.4 (a resto druid), B 11.7 (none), C 13.9k/s.
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Brain room melee die
  to a Laughing Skull's gaze, Grim Reprisal, Brain Link, or a Corruptor's Curse of Doom carried in (12 s fuse). Brain
  per wave 1-3 ~20%, so four waves end it; a fifth loses the pull (window 71: B uld2, 17). Melee lost in phase 1
  shrink the brain team and the platform's stunned damage (B uld2, 11, 20: 39-50 against mostly 64-75k/s), so
  tentacles pile up: phase 3 opened with 4-12 alive (2.5-15.1M) in B uld2, 5, 8, 11, 17, 20 and C uld15, 1-3
  (≤2.8M) elsewhere; with 3-7 the ranged spend 28-98% on tentacles and the tanks die early.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian (571.5k) dies; one spawns every 10 s 38-48 yd from
  Yogg and leaves stasis at +4 s onto the roster's first melee, then heal threat sends it to a healer at the melee
  spot, one swing at 100% killing one unless a tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack
  (health / 10, cap 9): a full one hits a non-tank for 30-75k. Ranged take Guardians to 30% (the user's floor),
  heaviest pile first, lowest health within it (r38), and burn Yogg under 12% (r25); melee put ~60% on Yogg before
  it. Shadow Beacon every 45 s (+45, ~90, ~137, ~183) marks 3 Guardians, dragged to lanes (claims: tanks, covered
  paladins and DKs, ready hunters, bare paladins and DKs); a dragger dead before the heal returns its mark to the
  pile, which the heal resets. Two piles 15 yd apart, a loose Guardian to the lighter by weight. Tanks die in a 2-3 s
  burst, mostly 0.5-17 s after a beacon heal. Yogg has 57.2M.
- **The clock decides the pull** (r39, r41): every kill since window 59 crossed 12% by +159.2 s, nearly all by
  +150.3 s; the burn from 12% takes 54-75 s and the tanks die 120-220 s into phase 3, mostly on the third or fourth
  beacon. Tank time is bought by holding Guardians down: ~67k/s of new and healed Guardian health to keep at 30%.
- **Melee at phase 3 set the clock** (r40): window 71, dead at phase 3 A 1, B 19 (6 pulls), C 5; every pull that
  never crossed 12% had 2-6 dead at phase 3 or a fifth wave.

**Compositions on 4011bd6f2 (window 71, ten counted pulls each, r48).** None meets the done rule (kills A 6, B 0,
C 3).

| Design | Kills (clean) | 12% by +150.3 s | Never under 12% | Five waves |
|---|---|---|---|---|
| A | 6 (uld7, 16, 22, 19, 25; uld28 21 deaths) | 9 of 10, 6 killed; uld10 161.5 | none | none |
| B | none | 3 of 10 (141.5-144.3), all wiped; uld14 167.3 | uld2, 5, 8, 11, 17, 20 | uld2, 17 |
| C | 3 (uld12, 18; uld9 11 deaths) | 5 of 10, 2 killed; uld3 153.7, uld9 154.9 | uld15, 24; uld21 phase 1 | none |

Kills over the last four builds (30-33 pulls each): 10, 12, 10, 9; clean 4, 7, 7, 7.

**What B loses** (window 71). Upstream of phase 3: novas killed B 23 in phase 1 (A 7, C 18), 10 of them at the kill
after Sara's, with the least healing there (no resto druid, Handover above); four of B's six non-crossings follow
from it. In the burn: B's four crossings all wiped, first tank death +19-30 s after 12% (the warrior first in three;
A +17-56 or alive, C +21-62), Yogg's fall after 12% 0.13-0.17%/s against 0.15-0.20 in kills.

**Open failures, ranked (4011bd6f2, 30 valid pulls; Q9 (a) aims them at Yogg's pace).**

1. Melee lost before phase 3 (25 dead at phase 3): phase 1 novas 48, 20 of them at the nova after Sara's (r49 on
   the front line's cloud steps), Death Ray 7, Curse of Doom 3.
2. The burn after 12%: 12 of 21 crossings wiped (pile work closed by Q9 (a): a question if picked).
3. Tentacle build-up after a phase 1 loss; five-wave phase 2 (B uld2, 17).
4. Healers late below (r48 holds the melee meanwhile). 5. B's tanks in the burn.

Leads (questions if picked): healers' nova dodges of the dragged handover pile (Round 49); a health-gated nova gap
for the kill after Sara's; the battle rez hold ending at the clearing; tanks never entering the room in phase 1 (C
uld21, window 69 B uld29: Dark Volley wipe); phase 3 moonkin Rebirth fails past r47; B's bear never battle rezzes
(shared druid strategy); a pile weight counting the tank; ranged on a Corruptor in station reach (Q11 (b)); Fervor
holders at the handover anchor; a blood DK's Death Grip.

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
- r47 a moonkin or cat leaves its form for Rebirth in one action (`yogg.rebirthform`, `--rez`): fixed, kept.
- r48 the reprisal hold also stands while a healer is on its way down (`YoggSaronHealerOnTheWayDown`,
  `yogg.reprisalwait`): fixed (damage dealers under 40% before their healer died 7 → 3, Grim Reprisal and skull gaze
  deaths 8 → 4).
- r49 no cloud is a hazard in the handover (`YoggSaronCloudsCanWake`): unread.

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

## Round 49 (2026-11-29, window 71 on build 4011bd6f2: round 48, 30 valid pulls, no freeze)

**Data.** Report `window71-yogg-saron-25n-job2.md` (a second job on this build was not in). All 30 traces read with
`--brain`, `--rez`, `--burn`, `--phase3`, `--tentacles`, `--phases`, `--novas`; scratch: deaths before phase 3 by
phase, class and mechanic; melee bars at each late phase 1 nova; the nova after Sara's against healing on melee by
healer class, healer casts, moves and `yogg.p1dodge` between; front-line spacing moves into the middle; each cloud's
last sample; uld5 and uld24 second by second (now `--phases` `front line stepped back to the middle`, `the nova after
Sara's`).

**Deaths (counted pulls).** Guardian melee 591 (the wipes), Shadow Nova 48 in 19 pulls (phase 1: A 7, B 23, C 18),
Dark Volley 19 (uld21's phase 1 wipe), Lunatic Gaze 64164 10, Death Ray 7, Draining Poison 4, Sara's Blessing 3,
Curse of Doom 3, Drain Life 3, Guardian of Yogg-Saron melee 2, Lunatic Gaze 64168 2, Grim Reprisal 2.

**Verdict on r48: fixed.** `--brain` `before the healer`: damage dealers under 40% before their healer 27 (window
69: 38), 3 died (7: A uld10, B uld2 two); `yogg.reprisalwait` `coming` on 18 bots in 6 pulls; Grim Reprisal 2 (2),
skull gaze 64168 2 (6). Guards (Brain per wave, room clears) not re-read.

**Stop rules.** Not polished: kills A 6, B 0, C 3. Not stuck: the handover's nova is a first pick (seen, not picked
in r30).

**What differs in B.** B's six non-crossings (A none, C two) carried 4-12 leftovers into phase 3; uld2, 11 and 20
had lost 2-5 melee to phase 1 novas, and B's dead at phase 3 were 19 in 6 pulls (A 1, C 5). B's phase 1 nova deaths
23 (A 7, C 18), 10 at the nova after Sara's. Its melee met that nova at 34-72% (uld20, uld5): healing on melee
between the two, median B 11.7k/s, A 15.4 (its resto druid alone 7.1), C 13.9; B is the one roster with no HoT
healer, and the healers walk in that window.

**Picked: the front line stepping back to the middle in the handover, a bug.** uld5: Sara's nova 2:07.48 left the
melee at 32-77%; the tanks reached the anchor 2:10.6. The healer Uldvad dodged the dragged 19% Guardian at 2:10.159,
walked 19 yd north to (1955.8, −6.9) and back by 2:16.1 between two clouds closing on the station from the south (16
→ 9 yd), casting nothing but Guardian Spirit. An orbit 2 cloud reached the anchor (13 → 5 yd); the tank Uldvaa's
`yogg.p1dodge` `cloud` at 2:12.883 sent it to (1979.6, −23.6), `yogg.knockback` `inside` 2:14.56, the melee along,
back at the anchor by 2:18.6. The 3% Guardian died at 2:15.84 on melee at 60-72%: three dead. Over 29 pulls the front
line stepped back in 14 (both tanks in 10); those held 18 of the 20 deaths at the nova after Sara's, the other 15
pulls 2; healer `yogg.p1dodge` rows in the handover median 7.5 against 4.

**Root cause.** `boss_yoggsaron.cpp:855-866`: 4 s after Sara's death `ACTION_UNSUMMON_CLOUDS` strips the clouds'
auras, at 9 s they despawn (last cloud sample 8.8-9.1 s in, all pulls), and 63031 summons 10 s after the touch, so
no cloud touched in the handover can wake a Guardian. The phase still reads 1, so `YoggSaronPhase1SpacingTrigger`
(`YoggSaronTriggers.cpp:221`) still cites a cloud within 9.5 yd, the spacing action steers every dodge around clouds
and sends a melee or tank's step to the middle core (`YoggSaronActions.cpp:244-289`), and the walk guard holds walks
that cross one.

**Fix.** `YoggSaronCloudsCanWake` (`YoggSaronSara.cpp`), false while `YoggSaronHandoverState(botAI).active`: the
spacing trigger cites no cloud, its action collects none (hazard, lead or route), the walk guard's cloud-crossing hold
is off. Nova and Fervor dodges are unchanged. Yogg-only, the same at 10 and 25 and normal or hard mode; a player's
own moves are his. Reader: `--phases` `front line stepped back to the middle` (tanks and melee with a spacing move
into 6.5 yd of the middle, beside the healers' `yogg.p1dodge` reasons) and `the nova after Sara's` (melee bars, dead,
healing on melee between), tests `test_handover_nova_pair_takes_the_kill_that_ended_sara_and_the_next`,
`test_stepped_to_keeps_bots_whose_move_ends_near_the_spot`.

**Next window.** `front line stepped back to the middle` tanks 0, melee 0 in every pull (14 of 29 here) and no
`cloud` among the healers' handover dodges; at `the nova after Sara's`, deaths down from 20 (A 2, B 10, C 8) and
healing on melee up from medians A 15.4, B 11.7, C 13.9k/s; dead at phase 3 down from B 19 (A 1, C 5), B's
leftovers at phase 3 under 4. Guard: `Guardians from a cloud marked inside the window` stays 0.

**Seen, not picked.** C uld21 wiped in phase 1 to Dark Volley with both tanks and Uldpaj never inside the room
(`--room`), as B uld29 did in window 69. Healers still dodge the dragged pile's low Guardians by nova, most with it
within 15 yd of where they stood: the anchor's 25 yd is from the station spot, not the healers' near edge, and a
Guardian trails 2-6 yd short of its tank.
