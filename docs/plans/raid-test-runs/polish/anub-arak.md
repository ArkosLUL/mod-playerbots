# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--healers`, `--dps`, `--phases`, `--swarm`, `--p3open`, `--threat`, `--pull`;
its `--summary` is the banner and `--p3open`), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 4 healers at 25, 2 at 10). Since window 54 a window pulls
each pool `toc1`-`toc30` once (design by (n-1) mod 3, ten per design); a trace's
instance id is not its pool, map them through the report's pulls table. Names end
in a role slot: tanks `aa` (DC's main tank flag and its aggro start target:
paladin A and C, warrior B), `ab` (bear, B and C; A's holy paladin) or `am`
(blood DK, A), `az` (prot warrior A, prot paladin B, blood DK C). Heroic jobs by
class (r5): on him A `az` (warrior), B and C `ab` (bear); side tanks A `aa` +
`am`, B `aa` + `az`, C `aa` + `az`. Healers by guid: A `ab` holy paladin, disc,
resto shaman, resto druid; B `ac` holy paladin, disc, resto shaman, holy priest;
C `ac` disc, `ad` resto shaman, holy priest, resto druid. `aa` is every
roster's lowest guid. The user's raid (all bots but Deathsong, a DK DPS) killed
25H: kills CT `649_1_anub-arak_1794829976` and CU `649_2_anub-arak_1794938939`,
wipe CV `649_1_anub-arak_1795027085`; bear Ecoterrorist on him, side tanks
Bulwark (paladin) and Felesta (DK), A's healers. A re-pull (r2) matches a first
pull but for healer mana (82-98% mean).

**Fight model.** He submerges 80 s after the engage and after each emerge, for
62 s; phase 3 starts at 30%, which needs about 23% off him per phase 1 to come
with two submerges, and the raid must then kill him before the 10 min Berserk.
Heroic burrower waves (4, level 83, 753k each, 2 per side tank) come 5 s and
50 s into each phase 1, then every 45 s in phase 3 on the same timer, from the
west exits. A side tank holding two reaches 9 Expose Weakness stacks (+225%
physical); at 9 stacks a landed hit is 15-19k on a bear, 13-15k on a DK, 11-14k
on a warrior, 9-13k on a paladin. Off Permafrost, after 30 s, a burrower under
80% submerges back to full. Heroic Shadow Strike (8 s cast, 40k) needs an
interrupter per cast. Phase 3: Leeching Swarm takes 30% of current health about
once a second from everyone (7-13k a tick on a healed side tank), so tanks live
on heals plus a chained defensive. The push (latched about 30 s before the last
submerge) leaves the wave landing at 5:36 on its side tanks into phase 3; the
next lands 45 s after it, so the later phase 3 starts the less time that wave
gets (r8). Each phase 3 wave must die inside the 45 s: the kills' first one
lived 39-42 s (r10). Max health matches the kills' (r6).

**What kills raids.** Up to window 50: side tanks under burrowers in phase 1.
Since r5 the raid reaches phase 3 and dies there: a side tank dies (28 of 29
phase 3s in window 57), then the burrower cascade, the swarm on top. Since r9
the push's wave mostly dies in the opener; the side tanks now die under the
first phase 3 wave (13 of 23) or just after the next lands (8): that wave lives
49-69 s because its side's focus sits empty and the DPS fall to him (r10).
Avoidance and hit size match the user's tanks (r3); a burrower behind lands
0.6-0.7 hits a second against 0.28 in front (r4).

**Compositions on 42db19dba (window 57, 30 valid pulls, 30 wipes).**

| Design | Clean / kills | Outcome (his health at the wipe) |
|---|---|---|
| A | 0 / 0 of 10 | P3 in 10 (toc10, toc13, toc16 after three submerges); 4.3-29.4%, median 9.6 |
| B | 0 / 0 of 10 | P3 in 9 (toc2, toc29 after three submerges); toc14 P2c 41.7%; 6.4-28.5%, median 15.7 |
| C | 0 / 0 of 10 | P3 in 10 (toc30 after three submerges); 6.7-26.4%, median 16.0 |

Window 55 (r7): A 1 kill (toc1, 3 deaths), medians A 5.9, B 11.7, C 19.6%.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck (picked r7 strike walks, r8 the push's wave,
   r9 Q6 built; still present). r10's read under it: phase 3 waves outlive
   the 45 s timer because the focus sits empty, partly while held burrowers
   park 5.0-5.5 yd from their tank, past the 5 yd settle reach; Q7 asks a
   waiver.
   Also open: side tanks' 120 s+ defensives spent under 50% in P1c and still
   cooling.
2. Three submerges, 7 of 30 (5 in window 55).
3. P1c collapses: a side tank dead at the phase 3 edge with four alive, toc18,
   toc29 (5 in window 55): wave 5 of one side lives into wave 6 because that
   side's melee have no stand on a focus 2.2-3.2 yd from its patch centre and
   stay on him (r8). Not looked at deeper.
4. Main tank first in phase 3 (window 55: A's warrior toc7, toc13, toc28, B's
   bear toc5). Not re-read in window 57.
5. Opener: a DPS dead to his melee at 0:15-0:22 in toc1, toc16 (2) (4 pulls in
   window 55); he leaves the main tank at 0:11-0:13 for a melee bot. Not
   looked at.
6. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks`: 13 of 39
   in window 54, cast by the class node at relevance 91; likely a dip under 50%
   between logged rows, unproven.
7. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).

**Fixes in place.**

- r1: heroic side tank defensives with a 120 s+ cooldown kept at 50%+ health
  from the pull until `Swarm`. Verdict r2: works.
- r3: the hold walk backs up, facing its burrowers, while all are on
  Permafrost (`anub.backup`). Verdict r4: half works.
- r5: heroic tank jobs by class (Q2), the main tank taunts him off a bot side
  tank. Verdict r6: works.
- r6: heroic main tank keeps its 120 s+ class defensives at 50%+ until
  `Swarm`, and in `Swarm` holds them at 50%+ while one of its own runs; tanks
  with a job never snare-taunt. Verdict r7: works in A and B, partly in C.
- r7: the open Shadow Strike fallback skips side tanks and the pickup tank.
  Verdict r8: works in B; A and C unchanged.
- r9 (Q6): heroic phase 3 melee take their side's phase 1 leftover over the
  Berserk pace and him (`anub.dps` `left`). Verdict r10: works in B and C (the
  push's wave dead at the landing 12 of 29, was 6 of 28; first phase 3 side
  tank death B +51 to +68 s, C +33 to +53), no change in A; kept.

**Ideas rejected.**

- Holding a bear side tank in Dire Bear Form between waves (r2): it shifts back
  0.2-1.5 s after the next wave spawns; 1 burrower hit landed out of form.
- r1's "test side tanks take bigger hits": at equal stacks hit sizes match.
- r3: a gear gap for the roster: none found (r6 max health agrees).
- r3: backing up on the walk to the centre too: a burrower off Permafrost there
  needs frost first, and backing up is 1.56 times slower.
- r4: the rim crawl question: a facing walk lands like standing.
- r6: phase 3 healer throughput as the gap: the first 40 s match the kills.
- r6: blocking every tank button (Barkskin too) in the swarm chain: the kills'
  bear stacked Barkskin on Frenzied Regeneration and lived.
- r7: phase 3 DPS split as the gap: melee 50% on him and 34-46% on burrowers,
  ranged 65-68% on burrowers, in toc8 and in CT alike (whole phase 3; r10
  finds the first wave's life is where they differ).
- r8: the refactor as a regression: deaths, focus pick delays, burrower lives
  and DPS shares per phase match window 54.
- r8: capping a side tank's class taunt at two: the third is on a healer (36 of
  51), and the plan keeps burrowers off healers.
- r8: re-asking Q4 (tank heals in phase 3, 30.5-33.4k/s) and Q5 (healer strike
  walks, not seen in a death).
- r9: melee onto a leftover no focus would take: unsettled ones are still
  walking in to their tank, and one off Permafrost past its free time burrows
  back to full under 80%.
- r10: leaving phase 3 waves to the side tanks earlier than his last 10 s:
  BH's left wave killed both side tanks 8-12 s in, and his time to die read
  38 s or more (median 73) at wave 8's landing.

**User answers in force.** The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class). r1's defensive
keep from the pull (kept 2026-11-25). Q1: polish with 4 healers, no fifth.
Q2 (2026-11-25): built r5; one code path with or without a real player, a human
tank keeps the flag's job. Q3 (2026-11-25): no re-issued hold walk. Q4 and Q5
(2026-11-26): dropped as overtaken by the refactor. Q6 (2026-11-26): yes, built
r9.

**Open questions.** Q7 (r10, below): waive the stuck rule for one round to let
a burrower settle at its melee reach rather than 5 yd. Recommended yes.

## Round 10 (build 42db19dba, window 57, stuck)

**Data.** `window57-anub-arak.md` (30 valid pulls on r9's build, 30 wipes) and
`window55-anub-arak.md` (r7's build) as the baseline. `--p3open`, `--phases`,
`--burrowers` on all 60 and CT, CU, CV; `--swarm`, `--dps` toc19;
`--spheres` toc22. Scratch scans on the 60 and the three: `anub.dps` per phase
3 wave from its landing to its death or the next landing; each side's
`anub.focus0`/`anub.focus1` while its side tank held a wave burrower, the empty
samples by why no burrower qualified; held burrowers' yards to their tank;
burrower swings on side tanks by yards.

**Deaths.** 890 in 30 (window 55 940): burrower melee 616 (693), his melee
116, Penetrating Cold 61, Leeching Swarm 55 (37), Freezing Slash 17,
Mandibles 16, Impale 6, Shadow Strike 2. 29 wipes in phase 3, toc14 in P2c.
Phase 3 length median A 114 s (117), B 104 (94), C 112 (86). A side tank died
in 28 of 29 phase 3s (toc13 none), then the burrower cascade; the first phase 3
death was a side tank in 10 (17 of 30), a DPS or healer in 18.

**Stop rules.** Not polished (0 of 10 each). Stuck: phase 3 side tank deaths
were picked r7, r8, r9 and are still present. No strategy change; Q7.

**Previous fix (r9), against r8's `--p3open` read.**

- Melee opener seconds: `berserk` 2,022 to 0, `left` 2,472, `burrower` 2,364
  to 1,984, `boss` 1,231 to 803. As predicted.
- The push's wave dead at the next landing 12 of 29 (6 of 28; predicted about
  half).
- Side tank taunts onto a third with the other side tank alive 51 to 41 (off a
  healer 36 to 28), a death within 20 s after 45 to 27.
- First phase 3 side tank death, median from phase 3 / from the landing: A +81
  / +57 to +80 / +56 s, B +51 / +22 to +68 / +46, C +33 / +9 to +53 / +25.
- Costs: no Berserk wipe; two-submerge pulls' first phase 3 wave (wave 7) died
  in 12 of 23 (8 of 24) but 49-69 s after its landing (39-65); A's wipes higher
  on him, its one kill gone (one build: no regression call).
- Verdict: works in B and C, no change in A; kept.

**Failure: phase 3 waves outlive the 45 s timer (read under the stuck one).**

- Wave 7 lived 49-69 s where it died, CT, CU, CV 39-42 s; in 11 of 23 it
  outlived the pull. The first side tank death came under it in 13 of 23, 8 more
  0.5-30 s after wave 8 landed on what was left (`--burrowers` p3wave rows).
- Over wave 7's life melee spent a median 74% of their seconds on him (window
  55 67%, the kills 48-53%), ranged 47% (33%, 19-38%). toc22: melee `boss` 304
  bot-seconds against `burrower` 51, ranged 330 against 120.
- The side's focus latch sat empty: with its side tank holding a wave burrower,
  41-66% of phase 3 side-seconds by composition and half-window (window 55
  48-65%; phase 1 32-38%; the kills 49%, phase 1 40%). Over wave 7's life
  alone (review scan, any burrower held) a median 62% (20-89%), the kills
  29-48%: there they differ. toc22 wave 7 (up 6:20.9): `anub.focus0` empty
  6:15.8-6:35.5 and 6:36.0-7:00.4, `anub.focus1` 6:33.5-6:54.8; from 6:38.6
  all four sat 5.0-5.5 yd off their standing side tanks at 74-98%, both tanks
  at 6+ stacks from 6:41.4 and still gaining them; `anub.focus1` took #737
  at 6:54.8 as it came to 4.8 yd, `anub.focus0` #735 at 7:00.4 likewise.
- Cause, mostly: `HeldByTank` (AnubarakBurrowers.cpp:119-128) settles a
  burrower only within `ANUBARAK_FOCUS_SETTLE` 5 yd of its tank
  (AnubarakCommon.h:77). Of phase 3 held time 24-53% was empty with every held
  burrower past it (phase 1 20-27%, the kills 31%). From +10 s of their wave,
  held burrowers sat 5.0-5.5 yd from their tank 9-41% of phase 3 (A 25-34, B
  34-41, C 9-19; phase 1 3-9; the kills 12), the tank walking 5-24% of it; in 6
  pulls their swings on side tanks landed from 5.0-5.5 yd 14-25% in phase 3
  (phase 1 5-7%; the kills 14 and 7): in reach, hitting, not settled.
- With a 6 yd settle that part falls to 16-34% of held time; a burrower would
  then qualify for 8-18% (now 1-4%), and 3-20% (now 0-3%) would fail
  Permafrost instead (off it past the 25 s free time). Part of the gap, not all.
- Classification: bug (settled stands for no longer walking in from its exit;
  a burrower swinging at its tank has settled), inside the stuck failure.

**Change.** None to the strategy. Boss doc Known gaps: r9's result, the phase
3 wave life and settle read. No shared code.

**Q7 (stuck waiver).** The stuck rule bars more changes on phase 3 side tank
deaths. Under them sits a bug: a burrower becomes a DPS focus only once its
side tank stands within 5 yd of it, but burrowers swing from up to about 5.5 yd
and in phase 3 park at 5.0-5.5 yd from their tank for 9-41% of the time, so
that side's focus sits empty, the DPS fall to him, and the first phase
3 wave lives 49-69 s against a 45 s timer (the kills 39-42 s). The fix: count a
burrower settled once it is in melee reach of its tank (the core's melee range
between them) instead of a fixed 5 yd, the 4 s hold and the 6+ stack call
unchanged, every phase and difficulty, `AnubarakBurrowers.cpp` only, the same
with or without a real player. Waive the stuck rule for one round to build it?
Recommended yes: it is a bug, small and local; it would give a focus in about a
quarter of the empty time, the rest being burrowers further off or held off
Permafrost past their free time.

**Next window should show.** Same code, same failure. With Q7 built: phase 3
focus empty under 41-66% toward phase 1's 32-38%; wave 7 dead inside 45 s more
often than 0 of 23; melee and ranged on him over wave 7's life under 74% and
47%; the first phase 3 side tank death later in A.
