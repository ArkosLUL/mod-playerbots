# Polish log: Mimiron (hard mode, Firefighter)

Trace slug `mimiron`, raid `uld`, DC scenario `uld-mimiron`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226, 25-man. Reader `tools/botobs/bosses/mimiron.py` (`--help`; for this round `--pace`), tests in
`tools/botobs/tests/test_mimiron.py`. Mechanics and decisions: `docs/raids/ulduar/mimiron.md`. Rounds 1-43: `git show
0d6a8c262^:docs/plans/raid-test-runs/polish/mimiron.md` and `…/polish/history/mimiron.md` (Q numbers below are its).
Rounds 44-45: [history](history/mimiron.md).

## State

**What counts.** The tank presses the Big Red Button as the pull's start. A kill counts only in real hard mode: Summon
Flames (Initial) 64563 at ~7.1 s, Flames 64566 from the opening, VX-001's Emergency Mode 64582 at phase 2. Berserk
64238 comes at 10:00.

**Rosters.** Tanks: A a paladin and a blood DK, B and C with a bear off-tank. Healers: A holy paladin, disc, resto
shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid.
Divine Guardian: A main tank and holy paladin, B holy paladin, C main tank.

**Fight model** (medians of the 52 kills on `9aed8c1b4`).

- P1, MK II, 81 s: the raid waits in the north pocket for the first fire, then fights in the west.
- Handover 48 s, a hold band ~40 yd out and a walk-in.
- P2, VX-001, 84 s: Spinning Up at 30 s, beams off at 44.3 s, then everything overdue at once: Heat Wave at +0.3 and
  +12.7 s, Rapid Burst, Rocket Strike, the second Frost Bomb. This storm is what kills raids.
- Handover 24 s in a wall pocket. P3, the Aerial Command Unit, 114 s on `360f5758b`, paced by Magnetic Core landings at
  ~46 and ~99 s.
- Handover 32 s, fire bots culled. P4, all three parts at half health, 122 s, a mana race under Hand Pulse. It ends only
  if all three start Self Repair inside the first one's 15 s cast. First beams off at 44.5 s.

**Status on `38b8f5668`** (window 244, 30 pulls): 30 kills, 26 clean (A 10, B 9, C 7), median 8:14 (A 8:00, B 8:14, C 8:26).
60 of 60 on `7bb049ffc` (windows 241 and 241b), 8:15 to 8:22. Shock Blast is no longer among the top deaths.

**Status on `360f5758b`** (the rewrite, 30 pulls): 29 kills, median 8:54, 21 clean (5 deaths or fewer), 122 deaths. Done
by the kills rule on every design, and the rewrite passed its test. Round 46 is built and not yet fought.

| Design | `360f5758b`, 24 pulls that count | `f43c5bc90` | `9aed8c1b4` |
|---|---|---|---|
| A | 7 of 7 | 10 of 10 | 18 of 20 |
| B | 8 of 9 | 10 of 10 | 17 of 20 |
| C | 8 of 8 | 9 of 10 | 17 of 20 |

**Open failures, ranked** (deaths in the 60 pulls of `9aed8c1b4`, 417 in all).

1. P4 Hand Pulse 168: 132 in the 8 wipes, 36 in 52 kills; 100 after two healers were out. Stuck watch.
2. The P2 storm, 95 dead 50-80 s in: Rapid Burst 54, Heat Wave 27, Flames 12. Halved by r44's timed Divine Sacrifice.
3. Plasma Ball 32, Flames 27, mines 24, Water Spray 15, Bomb Bots 9.
4. Plasma Blast 6: a tank at 0:30 (`603_176`), 0:53 and 1:16 (`603_191`), 1:17 (`603_197`); a melee in `603_1214` and
   `603_1222`. Not looked into.

**Fixes in place** (round: what; all held unless said).

| Rounds | Fix |
|---|---|
| r1-r14 | Sight-free hazard read; hold band and walk-in; core fetch at any unit health; spray escapes; melee back in after Shock Blast; Bomb Bot step-outs; short barrage arcs over P4 mines; fire bot cull before P4; ACU off-tank |
| r16-r26 | P2 settle off fire, turns 90° at most; P4 healers on the 18 yd row; mine step at 3 yd; off-tank takes P3 Bomb Bots; bear form; spray ladder 8 and 12 yd; siren screen |
| r27-r35 | P2 melee in two clumps, bomb escapes each in its own band. Held on their own measures, storm deaths did not fall |
| r28-r34 | Priests hold Hymn of Hope and the second Shadowfiend for P4; rocket dodge on the marker; P4 bomb escapes lean toward the MK II's tank, 18 yd clear of him |
| r36 | P2 healers across the 18 yd row: reach held, deaths did not move clearly |
| r38 | At 10-man the main tank holds the Junk Bot pile |
| r39, r40 | Handovers in a wall pocket; the opening in the north pocket |
| r41, r42 | P4 parts held level to 2%, a grounded ACU included |
| r43 | Mine step outside the barrage band, melee off a mine underfoot. Verdict in Round 44 |
| r44 | Divine Sacrifice by the clock. P2: held, storm deaths halved. P4: out in r45 |
| r45 | P4's Divine Sacrifice free again. Holds on `f43c5bc90` (window 214): 29 kills of 30 (26), 27 clean, A 10, B 10, C 7 of 10 (needs 8), median 9:06; Hand Pulse 1.1 dead a pull (2.8; aim 0.7) |
| r46 | Phase 3 opens on the flying unit, melee leave Shock Blast later, spray lanes rest 3 s. Not yet fought |

**Tried and rejected.**

- A 15% fire bot sweep: it fell inside landings, and dead fire bots only let the fire build.
- Fire bots kept into P4: spray deaths and silences for ~0.3M of healable fire.
- An uncapped fewest-fire settle in P2: 131-140° turns walked the ranged across VX-001 into the storm.
- A 20 yd healer row in P4: a tenth of heal reach for a quarter of the Shock Blast flights.
- Bomb Bot steps along the chase, a victim-centred blast disc, the siren screen on spray escapes.
- A room-radius bound on detours: the floor is no circle.
- P4 bomb leans for melee only or past 45°: 32 and 28 bots out of heal reach, against 13 for every role.
- P2 leans unsnapped, toward VX-001 or the nearest healer; re-issuing a spray escape over its own step.
- The second P2 Divine Sacrifice at +6 s, the study's figure: it covers the quiet gap (Round 44).
- Divine Sacrifice by the clock in P4: Hand Pulse deaths a kill 1.3, over its 0.7 (Round 45).

**User answers in force.**

- Done rule (2026-11-28): 8 of 10 hard-mode kills per design on one build, whatever the deaths, 10-man alike. Done call:
  25-man on `121c4cc83` (clean 8/9/8), 10-man on `5291dd8a0` (8/10/8).
- Handovers: hold band ~40 yd out (Q1), wall pocket (2026-12-01), opening in the north pocket (Q20), fire bots before
  the pocket in H3 (Q21).
- Fire bots stay through P3, culled in H3 (Q4) and early in P4 (Q13), no 15% sweep (Q3).
- P2: fewest-fire arc within 90° (Q6, Q9), two clumps 90° apart (Q14), escapes 30-90° off VX-001's back (Q16), healers
  on the front row (Q18). P4: healers on the 18 yd row (Q7, Q8), the off-tank on the ACU (Q5), cores never saved or
  spent on purpose (Q22). P3: the off-tank takes every Bomb Bot (Q10).
- Priests keep Hymn of Hope and the second Shadowfiend for P4 (Q15). At 10: a warlock (Q12), the main tank on the Junk
  Bots (Q19).
- Speedrun study, proposal 11 (2026-12-23): Divine Sacrifice after the first barrage of P2 and P4, even at full raid
  health, and the paladin must live through it. P4's half met its back-out (Round 45). 21 (P4 targets) is for a later round.
- Video study (2026-12-25, plan decision 438): 1 (with 20, ranged stay on the flying unit in P3), 3 and 4 of
  `docs/plans/mimiron-video-study/` in one round: round 46. **Never 2:** the P4
  tank keeps his 20 yd run from Shock Blast and his new spots away from fire, and the raid follows the boss.

**Open questions.** None.

**Stuck watch.** P2 storm: no further code there without a user pick. Hand Pulse (r15, r21, r33): one more pick calls
stuck, as does a third Self Repair pick, a fifth on Water Spray or a fourth on P4 mines.

## Round 46 (video study, proposals 1, 3 and 4; [the plan](plans/mimiron-r46-build.md))

**Read:** all 30 traces of window 229 (`360f5758b`) with the new `--pace`, `boss_mimiron.cpp`, the study.

**Verdict on round 45: held.** Phase 4's Divine Sacrifice stays free (State). **The rewrite passed its test**: 29 of 30,
design A 7 of 7, B 8 of 9, C 8 of 8 over the 24 pulls that count per design, median 8:54 (9:06), 122 deaths.

**The study's figures, taken again on the rewrite.** It measured window 214, before it.

| | Study | Now |
|---|---|---|
| Phase 3, median of the kills | 119 s | 114 s (mean 115, max 154) |
| Kills with a third landing | 10 | 2 |
| First landing | unit at 88% | unit at 87%, 46 s in |
| Fire bot sidesteps in phase 3 | 1,440 yd | 1,224 yd median (raid walks 5,327 there) |
| Water Spray hits a pull | 1.3 | 1.57, 1.37 of them in phase 3 |
| Melee out of reach a Shock Blast, phase 4 | 6 s | 6.5 s mean, 5.5 median, 1 hit in 30 pulls |

- **Its line for 4 is already crossed** (over 1.3 a pull), so 4 is judged against 1.57. So is its "third landing in at
  most 5 kills" for 1: that proves nothing now.
- **2.7 s to leave a Shock Blast holds in phase 4 only.** In phase 1 the alcove and mines make the way out 3.4 s at 98%.
  Replayed with a clear way, a flat 2.7 s is late 5 times in 139 there and 0 in 391 in phase 4; run time plus 1.2 s is
  late once in each, and averages the same 2.7 s. Built that way.
- **The beam's spell cannot be read safely**: 63292, 63294 and 63295 are auras no trace logs. Every Assault Bot in the
  12 pulls read stood exactly on one of three pads, the first about 10 s into the phase, so the trigger's pad tells.

**Built**, one commit each, so each comes out alone (1 and 2 each have a part in the review's commit on top):

1. `eab98dfeb`, phase 3's opening. **a** Ranged DPS on the flying unit until its first landing, Bomb Bots first, back to
   the adds if the first Assault Bot lives 40 s (not for the second, up at 40.0-41.2 s in every pull). **b** Melee walk
   in to the centre with the raid, then to the pad with the Assault Bot's beam when no Assault or Junk Bot is alive.
   **c** The core goes once that beam is up, or at 40% (25). **d** From its use melee leave their target and walk under
   the unit. The walks: the pad and the landing are where they fight next; until now they walked there after the bot was
   up or the unit was down.
2. `c3c27da43`, Shock Blast. Melee stop at 17 yd and start with their run plus 1.2 s left, at once if anything is in the
   way. A melee's cast is cut when he must go, in normal mode too. The tank runs 20 yd at once, as before. While melee
   wait their phase 4 slot does not move them: it would have sent out the 203 of 630 who stood over 5 yd from it as a
   cast began.
3. `2158540f2`, Water Spray. A fire bot's lanes do not count for 3 s after its spray; its siren still does.

At 10 man ranged stay on the Assault Bots while the main tank holds Junk Bots, as the boss doc says.

**Must show** (`--pace`, 30 pulls):

| | Works if | Now | Back out if |
|---|---|---|---|
| 1 | phase 3 median 105 s or less, unit at 80% or less at its first landing | 114 s, 87% | over 106 s, or more than 9 dead in phase 3 in 30 pulls. If only the first Assault Bot dies late: 1a alone |
| 2 | melee out of reach 5 s or less a blast in phase 4 | 6.5 s | more than 8 Shock Blast hits: the later start (`ShockWaits`), keep 17 yd |
| 3 | sidesteps 920 yd or less in phase 3 | 1,224 yd | Water Spray over 1.57 hits a pull |

A shorter phase 3 lowers the sidestep yards by itself: compare them a second too (10.7 yd now).

**Places** (map 603), for a floor check: the pads (2715.5, 2569.34, 364.314), (2765.33, 2534.48, 364.314), (2765.11,
2604.1, 364.314); melee walk in to the room centre (2744.65, 2569.46, 364.32), in use by the main tank.

**Shared code:** one line in `Uld/Shared/UldBotScripts.cpp` registers the spray listener.
