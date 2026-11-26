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
gets (r8). Max health matches the kills' (r6).

**What kills raids.** Up to window 50: side tanks under burrowers in phase 1.
Since r5 the raid reaches phase 3 and dies there: a side tank first in most
(25 of 29 wipes in window 55), under 2-4 burrowers, then the swarm cascade.
Since r8's read: the next phase 3 wave lands +16-33 s on 0-6 phase 1
leftovers, the side tank holding two taunts a third off a healer and dies within
20 s (45 of 51 such taunts). Avoidance and hit size match the user's tanks (r3);
a burrower behind lands 0.6-0.7 hits a second against 0.28 in front (r4).

**Compositions on 2676bc65a (window 55, 30 valid pulls).**

| Design | Clean / kills | Outcome (his lowest in wipes) |
|---|---|---|
| A | 1 / 1 of 10 | toc1 kill 3 deaths; P3 in 10 (toc4, toc10 after three submerges); 3.3-24.9% |
| B | 0 / 0 of 10 | P3 in 10 (toc2, toc5, toc14 after three submerges; toc29 lost both side tanks in P1c); 5.5-26.4% |
| C | 0 / 0 of 10 | P3 in 10 (toc18, toc21, toc24, toc27 lost the DK side tank in P1c); 2.8-26.5% |

**Open failures, ranked.**

1. Phase 3 side tank deaths (above). First phase 3 side tank death: A +44-108
   s, B +16-90 (warrior `aa` first in 6), C +25-56. Picked r7 (strike walks),
   r8 (the push's wave under the next one; Q6) and r9 (Q6 built): still there
   next window means the stuck rule. Still open beside it: side tanks' 120 s+
   defensives spent under 50% in P1c and still cooling; melee on him 906
   bot-seconds of the window 55 openers with a leftover alive on their side but
   none a focus would take (r9, `left` doesn't change it).
2. P1c collapses, 5 of 30 (4 in window 54): wave 5 of one side lives into wave
   6 because that side's melee have no stand on a focus 2.2-3.2 yd from its
   patch centre and stay on him (toc24 side 1 melee 0 s on burrowers 4:51-5:34;
   toc18 side 1, toc29 side 0 the same). Not looked at deeper.
3. Three submerges, 5 of 30 (P1b 17.7-19.9% off him).
4. Main tank first in phase 3: A's warrior toc7 +126, toc13 +93, toc28 +79; B's
   bear toc5 +48 (three submerges).
5. Opener: a DPS dead to his melee at 0:15-0:18 in toc12, toc21, toc22 (2),
   toc29; he leaves the main tank at 0:11-0:13 for a melee bot, re-taunted
   (toc12 Growl 0:11.1, back on the rogue at 0:13.1). Not looked at.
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
  Verdict r8: works in B (open job tank walks 72 of 78 to 1, B's first phase 3
  side tank death median +36 to +51 s); A and C unchanged.
- r9 (Q6): heroic phase 3 melee take their side's phase 1 leftover over the
  Berserk pace and him (`anub.dps` `left`). Verdict: next window.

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
  ranged 65-68% on burrowers, in toc8 and in CT alike.
- r8: the refactor as a regression: deaths, focus pick delays, burrower lives
  and DPS shares per phase match window 54.
- r8: the push's wave killed slower than in the kills: its last died +24-51 s
  against +31-57; melee spent about half the opener on him there too.
- r8: capping a side tank's class taunt at two: the third is on a healer (36 of
  51), and the plan keeps burrowers off healers.
- r8: re-asking Q4: C's tanks got about 32k/s of heals in phase 3's first 30 s
  (A 30.5k, B 33.4k; `cold` healers cover them).
- r8: re-asking Q5: healers walked for 34 phase 3 strikes in 30 pulls (median
  9 yd; window 54 26), not seen in a death.
- r9: melee onto a leftover no focus would take: unsettled ones are still
  walking in to their tank, and one off Permafrost past its free time burrows
  back to full under 80%.

**User answers in force.** The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class). r1's defensive
keep from the pull (kept 2026-11-25). Q1: polish with 4 healers, no fifth.
Q2 (2026-11-25): built r5; one code path with or without a real player, a human
tank keeps the flag's job. Q3 (2026-11-25): no re-issued hold walk. Q4 and Q5
(2026-11-26): dropped as overtaken by the refactor. Q6 (2026-11-26): yes, built
r9.

**Open questions.** None.

## Round 9 (build 2676bc65a, window 55, no new pulls, Q6 built)

**Data.** No new pulls: Anub'arak was not in window 56, so the newest is still
`window55-anub-arak.md` (30 valid pulls, r7 code), read in r8. New this round:
scratch scans on all 30 window 55 traces of melee `anub.dps` in the phase 3
opener (its start to the next wave's landing or its leftovers' last death, as
`--p3open` cuts it) against their side's `anub.focus0`/`anub.focus1` and the
leftovers' `anub.bside`, and of each leftover's distance from its side tank
with that side unfocused.

**Deaths.** As r8: 940 in 30, burrower melee 693, his melee 121, Penetrating
Cold 56, Leeching Swarm 37, Freezing Slash 19; every wipe ended in phase 3, a
side tank first in 25 of 29.

**Stop rules.** Not polished (A 1, B 0, C 0 of 10). Not stuck: the phase 3 side
tank deaths were picked in r7 and r8, r8 with no strategy change; r9 builds the
user's answer to Q6 for them.

**Previous fix (r8).** Reader only (`--p3open`), no window since: no verdict.
r7's verdict stands (r8).

**Failure: the push's wave in phase 3's opener (r8, Q6 yes).**

- Melee bot-seconds in the 30 openers: on a focus left from phase 1 2,319
  (`burrower`); on him with their side's focus a leftover 1,995 (`berserk`);
  on him with no focus on their side and a leftover alive there 906, with none
  left 209 (`boss`); capped on the focus 145; on him with a leftover focus out
  of stand 70. Ranged were on burrowers nearly all of theirs (toc8 198 of 202,
  toc3 233 of 239).
- Cause: `GetAnubarakDpsTarget` (AnubarakTargets.cpp:271-273 before the
  change) sent heroic phase 3 melee to him on `SwarmBerserkBehind` whichever
  burrower their focus was: with a leftover as their focus the pace took 46%
  of their seconds (1,995 of 4,314). A plan change, answered by Q6.
- The 906 seconds with no focus: of the samples with a leftover on its own
  side tank, 45% stood within 5 yd of it, 14% at 5-6 yd, 41% further (walking
  in); focusing them is a different rule (r9 rejected idea).

**Change.** `AnubarakTargets.cpp` `GetAnubarakDpsTarget`, heroic phase 3 melee
only: when the pace would send the bot to him, its focus if it is a leftover
(`state.swarmBurrowers`), else `SwarmLeftover`, else him (`berserk`); with no
usable focus (none, no stand, capped), `SwarmLeftover` before him.
`SwarmLeftover`: its side's leftovers (any side outside the split) that
`IsFocusableBurrower` takes, `MeleeReachesBurrower` and not threat-capped,
lowest health, guid breaking a tie; `anub.dps` `left`. `IsFocusableBurrower`
moved out of `AnubarakBurrowers.cpp`'s anonymous namespace. Ranged, phases 1
and 2 and normal mode unchanged; 10H runs the same code; a human only changes
picks through the skull row, as before. Boss doc: the melee stand paragraph,
Known gaps, `dps` probe row. No shared code. pb-check passed.

**Next window should show.** `--p3open`: melee `left` seconds where `berserk`
was (1,995 in window 55) and `berserk` near 0 while leftovers live; the push's
wave dead before the next landing in about half the pulls (5 of 24 in window
55); fewer side tank taunts onto a third (51); the first phase 3 side tank
death later. Cost to watch: about 0.8M (2%) more on him at the landing; a
phase 3 wipe on his Berserk would be new.
