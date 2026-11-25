# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--healers`, `--dps`, `--phases`, `--swarm`, `--threat`, `--pull`; its
`--summary` is the banner only), tests in `tools/botobs/tests/test_anub_arak.py`.
Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 4 healers at 25, 2 at 10). A window runs one DC run of two pulls per pool:
the first waits out the Lich King scene, the second re-pulls in the same
instance after DC's revive and refresh (`OnPlayerEnter` replayed). Pools
`toc1`-`toc30`, design by (n-1) mod 3. Names: pool letters x=toc1, y=toc2,
z=toc3, u=toc4, v=toc5, w=toc6; tanks `aa` (DC's main tank flag and its aggro
start target: paladin A and C, warrior B), `ab` (bear, B and C) or `am` (blood
DK, A), `az` (prot warrior A, prot paladin B, blood DK C). Heroic jobs by class
(r5): on him A `az` (warrior), B and C `ab` (bear); side tanks A `aa` + `am`, B
`aa` + `az`, C `aa` + `az`. Healers: A holy paladin, disc, resto shaman, resto
druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman,
holy priest, resto druid. The user's raid (all bots but Deathsong, a DK DPS)
killed 25H: kills CT `649_1_anub-arak_1794829976` and CU
`649_2_anub-arak_1794938939`, wipe CV `649_1_anub-arak_1795027085`; bear
Ecoterrorist on him, side tanks Bulwark (paladin) and Felesta (DK), A's healers.

**Re-pull state (r2).** Same as a first pull in cooldowns, raid buffs, Well Fed,
health and positions at the engage; only healer mana differs (82-98% mean).

**Fight model.** He submerges 80 s after the engage and after each emerge, for
62 s; phase 3 starts at 30%, which needs about 23% off him per phase 1 to come
with two submerges, and the raid must then kill him before the 10 min Berserk.
Heroic burrower waves (4, level 83, 753k each, 2 per side tank) come 5 s and
50 s into each phase 1, then every 45 s in phase 3, from the west exits. A side
tank holding two reaches 9 Expose Weakness stacks (+225% physical); at 9 stacks
a landed hit is 15-19k on a bear, 13-15k on a DK, 11-14k on a warrior, 9-13k on
a paladin. Off Permafrost, after 30 s, a burrower under 80% submerges back to
full. Phase 3: Leeching Swarm takes 30% of current health about once a second
from everyone (5-7.5k a tick on a 51-55k bear at 50-70%), so tanks live on
heals plus a chained defensive, and its first wave comes 45 s after phase 1's
last (window 52: 19-45 s in). Max health
matches the kills' (r6: bear 51-55k against Ecoterrorist's 55-56k, side tanks
43-48k against 46-49k, healers 19-26k against 21-26k).

**What kills raids.** Up to window 50: a side tank goes from 80-100% to dead in
under 6 s under burrowers, its burrowers go to healers and ranged, the raid
follows. Since r5 (window 52) the raid reaches phase 3 intact and dies there:
the main tank first (C 3 of 3, A 2), 31-72 s in, after its defensive chain ran
dry, or the side tanks to wave 7 (B 2), and the swarm cascade follows. Avoidance
and hit size match the user's tanks (r3); facing: a burrower behind lands
0.6-0.7 hits a second against 0.28 in front (r4).

**Compositions on f306fd18b (window 52, 11 valid pulls, all wipes).**

| Design | Pools | Outcome (phase 3 start, his lowest) |
|---|---|---|
| A | toc1, toc4 | toc1 P3 5:47 19.9%; re-pull collapsed in P1b at 53.0%; toc4 P3 7:18 18.2%, 6:02 22.1% |
| B | toc2, toc5 | toc2 P3 5:57 16.4%, 5:52 17.1%; toc5 P3 6:03 28.2%; re-pull collapsed at 75.5% |
| C | toc3, toc6 | toc3 P3 5:46 11.0% (re-pull invalid); toc6 P3 5:34 4.1%, 5:49 12.2% |

**Open failures, ranked.**

1. Phase 3 collapse: all 9 phase 3s wiped at 4.1-28.2%. First death the main
   tank in 5 (C's bear 3, A's warrior 2) with its long defensives spent in
   phase 1 or stacked at phase 3's start; picked r6. Side tanks to wave 7 in B
   (+8-26 s after it spawned; CT's wave 7 died at +38.7 s with both alive).
2. Side tank death before phase 3: 2 first pulls (toc1 DK 5:45, toc5 paladin
   5:53, both P1c) and toc1's re-pull (paladin 3:30, P1b).
3. Re-pull opener (toc5): he stood 15.5 yd off the bear and swung at nobody
   0.45-12.0 s (first pull: 12.7 yd, a swing at 2.5 s), the bear's `reach melee`
   having stopped there; a warlock pulled him at 14.8 s. B's first pulls swing
   first at 5.1 s. Unexplained, core chase.
4. Anub'arak melee 42, Penetrating Cold 15, Mandibles 8 (toc4: 5 at a phase 3
   12.5 s after an emerge), Freezing Slash 6, Shadow Strike 6, Leeching Swarm 5,
   Impale 2: mostly inside collapses.
5. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).

**Fixes in place.**

- r1: heroic side tank defensives with a 120 s+ cooldown kept at 50%+ health
  from the pull until `Swarm`. Verdict r2: works.
- r3: the hold walk backs up, facing its burrowers, while all are on
  Permafrost (`anub.backup`). Verdict r4: half works.
- r5: heroic tank jobs by class (Q2), the main tank taunts him off a bot side
  tank. Verdict r6: works (first death median 6:31, was 1:58-4:47; 9 of 11
  reach phase 3 with 0-1 deaths; him on the main tank within 1 s).
- r6: heroic main tank keeps its 120 s+ class defensives at 50%+ until
  `Swarm`, and in `Swarm` holds them at 50%+ while one of its own runs; tanks
  with a job never snare-taunt. Verdict: due next window.

**Ideas rejected.**

- Holding a bear side tank in Dire Bear Form between waves (r2): it shifts back
  0.2-1.5 s after the next wave spawns; 1 burrower hit landed out of form.
- r1's "test side tanks take bigger hits": at equal stacks hit sizes match.
- r3: a gear gap for the roster: none found (r6 max health agrees).
- r3: backing up on the walk to the centre too: a burrower off Permafrost there
  needs frost first, and backing up is 1.56 times slower.
- r4: the rim crawl question: a facing walk lands like standing.
- r6: phase 3 healer throughput as the gap: the first 40 s match the kills
  (holy paladin 364k Holy Light + 279k Beacon against 284-306k + 211-223k; tank
  heals 0.83-1.12M in 30 s against 1.02-1.27M).
- r6: blocking every tank button (Barkskin too) in the swarm chain: the kills'
  bear stacked Barkskin on Frenzied Regeneration and lived.

**User answers in force.** The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class). r1's defensive
keep from the pull (kept 2026-11-25). Q1: polish with 4 healers, no fifth.
Q2 (2026-11-25): built r5; one code path with or without a real player, a human
tank keeps the flag's job. Q3 (2026-11-25): no re-issued hold walk.

**Open questions.** Q4 (r6): C's phase 3 healer duties, below.

## Round 6 (build f306fd18b, window 52)

**Data.** `window52-anub-arak.md`: 12 pulls on toc1-toc6, 11 valid (toc3's
re-pull engaged before DC's start step). Read `--phases`, `--tanks`,
`--swarm`, `--healers`, `--threat`, `--pull`, `--burrowers` on all of them and
on CT and CU, plus scratch scans of taunts, snare-taunt casts, phase 3 tank
heals by healer, healer movement and max health from swarm ticks.

**Deaths.** 380 in 12 pulls: burrower melee 296, Anub'arak melee 42,
Penetrating Cold 15, Mandibles 8, Freezing Slash 6, Shadow Strike 6, Leeching
Swarm 5, Impale 2. First deaths: C toc3 bear 6:31 (P3 +45 s), toc6 bear 6:47
(+72 s), 6:20 (+31 s); A toc4 warrior 7:57 (+39 s, after 5 Mandibles deaths),
6:38 (+36 s, after a healer), toc1 DK side 5:45 (P1c); B toc2 paladin side 6:35
(+38 s), warrior side 6:28 (+36 s), toc5 paladin side 5:53 (P1c).

**Stop rules.** Not polished (no kill). Not stuck: phase 3 is a new failure.

**Previous fix (r5).** Works on its mechanic, per composition: C 3 of 3 pulls
reach phase 3 with no death (window 50: first side tank death median 1:58); A 3
of 4 with at most one (toc1's re-pull collapsed in P1b; median was 2:23); B 3
of 4 (toc5's re-pull lost its warrior side tank to him at 0:19, below; median
was 4:47). Burrower melee 296 of 380, now inside phase 3 cascades. The main tank
had him by 0.7 s (toc5 Growl 0.59 s).

**Failure and cause: the main tank dies first in phase 3 with its long
defensives gone.**

- The chain (`AnubarakLeechingSwarmOnTankTrigger`, `ToCTriggers_Anubarak.cpp:173`)
  casts one `NextTankDefensive` at a time in `Swarm`, but the class nodes cast
  the same buttons anytime: bear `medium health` → Frenzied Regeneration
  (`BearDruidStrategy.cpp:121`), `low health` → Survival Instincts
  (`FeralDruidStrategy.cpp:87`), warrior `low health` → Shield Wall
  (`TankWarriorStrategy.cpp:235`).
- `--tanks` (new main tank line): bears spent them before phase 3 at 50%+
  (toc3 Survival Instincts 0:02 51%, Frenzied Regeneration 3:30 96%; toc2 0:18
  63%, 3:34 100%; toc5 3:30 100%; toc6 FR 5:16 56%, SI 5:31 53%), A's warrior
  Shield Wall 2:38 at 100%. CT and CU's bear: 0 of 0, Barkskin only.
- So phase 3 had gaps: toc3 SI 5:48-6:08 and Barkskin, FR cooling until 6:30,
  bear dead 6:31.7 (171k taken in 12 s, 137k healed); toc6 …1847 SI and Barkskin
  out by 6:09, dead 6:20.1 (72% to 0 in 6 s: swarm 5-7.5k a tick, Freezing Slash
  8.7k, a 19k swing at 29%); toc4 …1923 Last Stand 6:02.7, class Shield Wall
  6:08.0 on top, both gone by 6:23, dead 6:39.0.
- Classification: bug. The strategy means the main tank to chain its buttons
  through phase 3 (boss doc, Phase 3); class nodes spend or stack them, as r1
  found for side tanks.

**Change.**

- `ToCDefinition_Anubarak.cpp`: `anubarak main tank defensive keep` blocks the
  pickup tank's class `last stand`, `shield wall`, `divine protection`,
  `frenzied regeneration`, `survival instincts`, `icebound fortitude` in heroic
  from the pull to `Swarm` at 50%+ health; `anubarak swarm tank defensive
  chain` blocks the same in `Swarm` at 50%+ while one of its tank buttons runs
  (`RunningTankDefensive`), every difficulty. The chain's own casts go by spell
  id and are untouched. Barkskin, Vampiric Blood and Anti-Magic Shell stay free.
- Second, small: `anubarak tank snare taunt guard` blocks `taunt on snare
  target` and `heroic throw on snare target` for a side tank or the pickup
  tank. toc5's re-pull: a warlock took him at 14.78 s, the warrior side tank
  Tocvaa (burrowers on it) cast Taunt through `taunt on snare target` at
  14.80 s and died at 19.39 s to 43.5k and 55.7k swings; toc4 …1327's warrior
  main tank snare-taunted a burrower.
- Reader `--tanks`: the main tank's long defensives outside phase 3 at 50%+,
  its phase 3 casts with another of its own up, the three rules' vetoes; tests.
- Boss doc: Phase 3, the RAID+6 row, the taunt guard, What a trace answers.
- No shared code. A human main tank is untouched (blocks only reach bots).

**Re-pull problems.**

- toc5's re-pull collapse (2:00, him at 75.5%): failure 3 (the standoff, a
  warlock's pull) and the snare taunt above.
- toc3's re-pull: DC logistics, not the strategy. DC's run log has pull 1's
  wipe at …786.8 and pull 2's engage at …789.8; the raid was revived at the drop
  point (745, 135) 1.1 s before the engage, and at the first sample hunter
  Toczak and his wolf (revived at 30%) targeted him, the wolf casting Dash and
  Rabid at the engage. The trace keeps only snapshots before the engage, so the
  opener is not provable; no node of ours runs before `AnubarakEngaged`. For
  the orchestrator: DC revived before his reset finished.

**Next window should show** (toc1-toc30, ten pulls per design). `--tanks`: the
main tank's long defensives outside phase 3 at 50%+ 0 of N on every pull with
`anubarak main tank defensive keep` vetoes, and no long one cast on another
above 50% in phase 3; Survival Instincts and Frenzied Regeneration (bears) or
Last Stand and Shield Wall (A's warrior) cast in phase 3 one after the other.
Main tank first deaths in phase 3 under 5 of 9 and later than +31-72 s (C) and
+36-39 s (A). No Taunt from a side tank on him. Watch B's side tanks on wave 7
and whether phase 3 lasts long enough for a kill.

**Q4 (plan change, not built): C's healer duties in phase 3.** The duty rule
(boss doc, Duty) gives priests and druids `cold` and paladins and shamans
`tank`, moving one only when all sit on one side, so C (disc, holy priest,
resto druid, resto shaman) has one tank healer for three tanks; A, B and the
kills have two. In toc6 …1847's last 8 s before the bear died only the shaman
cast big heals on it. Choice: keep the class split, or balance to two `tank`
healers at 25 (the druid over, Nourish and HoTs on tanks). Recommendation:
balance to two `tank` healers whenever the class split leaves one; it matches
the kills' layout and costs the carriers one of three `cold` healers.
