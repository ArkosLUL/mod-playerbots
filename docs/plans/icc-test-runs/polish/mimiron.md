# Polish log: Mimiron (hard mode, Firefighter)

Trace slug `mimiron`, raid `uld`, DC scenario `uld-mimiron`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226, 25-man. Reader `tools/botobs/bosses/mimiron.py` (`--help`; for this round `--sacrifice`), tests in
`tools/botobs/tests/test_mimiron.py`. Mechanics and decisions: `docs/raids/ulduar/mimiron.md`. Rounds 1-43: `git show
0d6a8c262^:docs/plans/raid-test-runs/polish/mimiron.md` and `…/polish/history/mimiron.md` (Q numbers below are its).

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
- Handover 24 s in a wall pocket. P3, the Aerial Command Unit, 120 s, paced by Magnetic Core landings ~54 s apart.
- Handover 32 s, fire bots culled. P4, all three parts at half health, 122 s, a mana race under Hand Pulse. It ends only
  if all three start Self Repair inside the first one's 15 s cast. First beams off at 44.5 s.

**Status on `9aed8c1b4`** (60 pulls): 52 kills, median 8:47. Done by the kills rule on every design.

| Design | Kills | Clean (5 deaths or fewer) | Wipes |
|---|---|---|---|
| A | 18 of 20 | 15 | uld25 twice, both in P4 |
| B | 17 of 20 | 15 | uld2, uld20 (9 already dead in the P2 storm) and uld26, all in P4 |
| C | 17 of 20 | 12 | uld6 in the P2 storm (24 dead there) and in P4, uld24 in P4 |

**Open failures, ranked** (deaths in those 60 pulls, 417 in all).

1. P4 Hand Pulse 168: 132 in the 8 wipes, 36 in 52 kills; 100 after two healers were out. Stuck watch.
2. The P2 storm, 95 dead 50-80 s in: Rapid Burst 54, Heat Wave 27, Flames 12. Stuck until this round's user pick.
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
  `docs/plans/mimiron-video-study/` in one round, once the rewrite `rr/mimiron` is merged and tested. **Never 2:** the P4
  tank keeps his 20 yd run from Shock Blast and his new spots away from fire, and the raid follows the boss.

**Open questions.** None: round 44's, on the main tank's cast in P4, went out with it.

**Stuck watch.** P2 storm: no further code there without a user pick. Hand Pulse (r15, r21, r33): one more pick calls
stuck, as does a third Self Repair pick, a fifth on Water Spray or a fourth on P4 mines.

## Round 44 (base 9c5770c57)

**Data.** `w198-mimiron.md`, `w199-mimiron.md` and their 60 traces (`603_*_mimiron_17977*.ndjson`), all read by script,
1197 and 1213 also singly. Only proposal 11 was built.

**Verdict on r43: held.** Per `--mines`, 90 pulls before it against these 60: ranged standing hits clear of the band 40 → 2,
melee P4 77 → 22 and P1 111 → 6, P4 standing mine kills 13 → 2, P4 mine deaths 46 → 23 (0.51 → 0.38 a pull).

**The study's figures, checked.**

- Hold: 95 of 119 P2 deaths fall 50-80 s in (1.6 a pull); Divine Sacrifice in P2 in 22 of 60 pulls, 25 casts at 50-84 s,
  9 pulls within 17 s of the beams; Hand Pulse 0.69 a kill; no caster died within 15 s.
- **Wrong: "nothing is given up" in P4.** 34 of 59 pulls that reached P4 spent one before its first beams ended. The job
  now keeps it for the slots. Deaths in that stretch: 15 in those 34 pulls, 5 in the other 25, so the early casts did
  not prevent much, but it is the cost to watch.
- The transfer didn't endanger the caster: it moved at most 3.2k a cast, nothing in 83 of 95. After 8 casts he fell under
  30% (`603_1197` 69 → 13, `603_1213` 58 → 8), to direct Hand Pulse, Heat Wave and Rapid Burst hits, the transfer long
  off. The class path cancels it 100-550 ms later, once after 10 s; `FinishRaidCover` does within 1 ms in all 97
  Blood-Queen casts checked, also when Divine Guardian's rows follow only 60-400 ms later.
- A phase 1 class cast was still on cooldown as P2's beams ended in 7 of 305 pulls (`603_172`, `603_200` of these 60).
  Of 52 handover casts after P2 and P3, one, in H3, was still on cooldown for P4's.

**Why not +6 s.** Raid damage in P2 per 6 s, from the beams' end: 323k from −0.5 s, 133k from +6, 339k from +12. P2
deaths peak at +12 to +18 s (43), and raid health goes 98 → 75 → 81 → 66% at 0, +6, +12, +18. A cast at −0.5 reaches 90%
of the raid, at +12 about half: the bomb escape has spread it.

**The fix** (Mimiron files only; `Jobs/MimironRaidCover.cpp`, node `mimiron raid cover trigger` at `ACTION_EMERGENCY + 8`,
over critical heals). Rules in the raid doc, § Phase 2 is a healing race.

| Slot, from the beams' end | Phase 2 | Phase 4 |
|---|---|---|
| 1 | −0.7 s, closes +3.4 | +0.5 s, closes +6.5 |
| 2 | +11.7 s, closes +16.2 | +6.5 s, closes +13 |

A slot closes unused if nobody can cast. With one paladin the first slot takes his cast; if he is under 50% health then,
the second is still open to him. The class node is held from the pull on, all but the rest of P2 and P4 after the last
slot. That gives up its rare phase 1 cast (13 in 305 pulls); a handover cast would find it on cooldown anyway. The
low-health hold stays for Divine Hymn and Power Infusion, and for Divine Sacrifice after P2's last slot.

**Next window should show** (`--sacrifice`; baseline is class casts only):

| Measure | Baseline | Wanted | Back out |
|---|---|---|---|
| Pulls with a job cast 43-49 s into P2 | 0 | 8 of 10 | |
| Dead 50-80 s into P2, a pull | 1.6 | under 0.8 | |
| Caster dead within 15 s | 0 in 95 | 0 | any two in 60 pulls: raise the 50% floor to 70 |
| Damage transfer off the caster | 0.1-0.6 s, once 10 s | 0.0 s on every job cast | |
| Second P2 cast: bots with Divine Guardian | none | half the living | under a third: back to +6 s |
| Hand Pulse deaths in P4, a kill | 0.69 | not above 0.7 | above 0.7: P4 slots off |
| Dead in P4 before its first beams end | 20 in 59 | not above 20 | above 30 in 60: P4 hold off, slots stay |

**Question for the user.** On design A the holy paladin takes P4's first cast, and 6 s later his spell is on cooldown, so
the main tank, who holds the MK II, takes the second. "Never by the tank holding a boss when another paladin has it" is
read as "has it ready". Is that right, or should A use one cast in P4? *Recommended:* keep two. Until now A's main tank
cast it in P4 in 15 of 20 pulls without dying within 15 s, and now the damage transfer comes off at once.

**Shared code:** none changed; `RaidDefensive.cpp` is only called.

## Round 45 (window 213 on `d7cf9fb65`, 30 valid pulls)

**Verdict on round 44.** 26 kills of 30 (52 of 60 before), A 9, B 8, C 9 of 10, clean 22, report median 9:07 (9:04), 203
deaths (417 in 60). `--sacrifice`:

| Measure | Now | Before | Line |
|---|---|---|---|
| P2 job cast, after the phase starts | 44.1 s, 30 of 30 pulls | none | 8 of 10: met |
| Dead 50-80 s into P2, a pull | 0.8 | 1.8 (window 199) | under 0.8: at it |
| Caster dead within 15 s | 0 in 77 job casts | 0 | held |
| Second P2 cast: bots covered | 56% (10 casts, A) | none | over a third: held |
| Hand Pulse deaths in P4, a kill | 1.31 | 0.59-0.69 | over 0.7: **back out the P4 slots** |
| Dead in P4 before its first beams end | 15 in 30 | 20 in 59 | 30 in 60: at it |

Three kills carry 24 of the 34 (7, 8 and 9 dead). In `603_139` 7 were dead before the first beams ended, with the spell
kept for the slots; in `603_140` and `603_149` they fell within 15 s of the beams, under Divine Guardian. A pull, Hand
Pulse killed 2.8 as before.

**Done by it:** P4's slots, its caster rule for the tanks holding parts and its hold are out (`MimironRaidCover.cpp`); the
class node casts freely in P4, as before round 44. P2 is unchanged.

**Next window should show:** P2 as now, Hand Pulse back at 0.7 a kill or fewer.
