# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--healers`, `--dps`, `--p1budget`, `--phases`, `--swarm`, `--p3open`,
`--p3waves`, `--threat`, `--pull`; its `--summary` is the banner, `--p3open`
and `--p3waves`), tests in `tools/botobs/tests/test_anub_arak.py`. Older
rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 4 healers at 25, 2 at 10). A window pulls each pool
`toc1`-`toc30` once (design by (n-1) mod 3, ten per design); a trace's instance
id is not its pool, map them through the report's pulls table. Names end in a
role slot: tanks `aa` (DC's main tank flag and its aggro start target: paladin
A and C, warrior B), `ab` (bear, B and C; A's holy paladin) or `am` (blood DK,
A), `az` (prot warrior A, prot paladin B, blood DK C). Heroic jobs by class
(r5): on him A `az` (warrior), B and C `ab` (bear); side tanks A `aa` + `am`, B
`aa` + `az`, C `aa` + `az`. Healers by guid: A `ab` holy paladin, disc, resto
shaman, resto druid; B `ac` holy paladin, disc, resto shaman, holy priest; C
`ac` disc, `ad` resto shaman, holy priest, resto druid (one class `tank`
healer). `aa` is every roster's lowest guid. The pools are all Alliance. The
user's raid (all bots but Deathsong, a human DK DPS; Horde) killed 25H on the
old core: kills CT `649_1_anub-arak_1794829976` and CU
`649_2_anub-arak_1794938939`, wipe CV `649_1_anub-arak_1795027085`; bear
Ecoterrorist on him, side tanks Bulwark (paladin) and Felesta (DK).

**Fight model (core `36aa5ea3b` since window 64).** He submerges 80 s after the
engage and 74.5 s after each emerge, for 66.3 s; phase 3 at 30%, Berserk at 10
min. Heroic burrower waves (4, level 83, 753k each, 2 per side tank) come 11 s
and 56 s into the first phase 1, 5 s and 50 s into later ones, then every 45 s
in phase 3 on the same timer (6:22, 7:07, 7:52 off a 4:47 P1c), so the late
wave (2, 4, 6) lands 24-24.5 s before the submerge. A phase 1 takes no
scarabs; a submerge 1.1-3.6M of them. A burrower off Permafrost under 80%
submerges from 1.6 s after its spawn or emerge. Shadow Strike (8 s cast, 40k,
an interrupter per cast) is one burrower at a time, 30 s after the pull and
every 30.5 s. Penetrating Cold runs through phase 2. A bot-only raid sends his
chamber areatrigger 5475 itself. A burrower chases to 5.0 yd and swings from up
to 5.83 (2.66 more while both run) (r11); a side tank holding two reaches 9
Expose Weakness stacks, a landed hit then 15-19k on a bear, 13-15k on a DK,
11-14k on a warrior, 9-13k on a paladin; avoidance and hit size match the
user's tanks (r3), and a burrower behind lands 0.6-0.7 hits a second against
0.28 in front (r4). Phase 3: Leeching Swarm takes 30% of current health about
once a second (7-13k a tick on a healed side tank), so tanks live on heals plus
a chained defensive; each phase 3 wave must die inside its 45 s (the kills'
first lived 39-42 s, r10), and the later phase 3 starts, the less time its
first wave gets (r8). The push's latch estimate matches the real time to 30%
(r14); on the old core a P1c start over 55% never latched, 52-55% went either
way (r12). Old core figures below are marked so.

**Phase 1 budget (r14-r16).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`); 1M is 2.83% of him.
Window 65 (r15's code): he loses 27.2-27.6% in P1 and 22.1-23.2% in P1b,
medians per design (window 64 25.6-26.4 / 21.6-23.2, window 63 24.2-27.4 /
19.1-22.5). The late wave took a median 0.97M while he was up in P1
(0.49-1.68) and 0.98M in P1b (0.58-1.47; old core 1.6M), the focus on it 7-17 s
a phase 1; its last burrower died a median 30 s into the 66 s submerge, and
some lived into the next phase 1 in 3 of 30 P1b and 11 of 29 P1c. A submerge's
raid damage was 2.7-6.6M, scarabs 0.6-3.8M of it; heroic's gathered melee take
only scarabs within 10 yd (window 64: melee without a target 28-30%). r16 leaves
the late wave to the submerge (Q10). Old core: the raid's damage 12.8-13.0M a
P1b against CT, CU, CV's 14.8-15.0M (Deathsong 1.1-1.3M, Horde racials);
burrowers and scarabs matched.

**What kills raids.** Phase 3 (r5 on): a tank dies under a wave, then the
burrower cascade, the swarm on top; on the old core the first tank death was
under the second phase 3 wave in 34 of 52, a side tank's, and not for his
health there: side tanks alive at its landing died under it A 18 of 36, B 28
of 30, C 29 of 30, CT's and CU's none (r13). Window 65: 27 of 30 reach phase
3; three submerges 3 (window 64 6, window 63 19). In the 24 two-submerge pulls
that reached it the three kills started phase 3 at 5:34-5:50, the 21 wipes at a
median 5:48 (window 64 5:40-5:46 / 5:51). 10 of 30 lost a side tank before
phase 3 (`--tanks`), and toc2, toc8 (B) and toc6 (C) wiped before it.

**Compositions on 3309198bf (window 65, r15's code, 30 valid pulls, kills A 3,
B 0, C 0).**

| Design | Clean / kills | Outcome (his health at the wipe) |
|---|---|---|
| A | 2 / 3 of 10 (toc7 2 deaths, toc25 3, toc19 6) | three submerges toc16 7.9%; P3 wipes 2.7-26.9%, median 8.6 (toc28 26.9, side tank dead 2:50) |
| B | 0 / 0 | P1c wipes toc2 36.0%, toc8 39.8% (side tanks dead in P2b); toc26 28.8% (P1c collapse from 4:58); three submerges toc17 18.8%; P3 5.5-19.8%, median 8.7 |
| C | 0 / 0 | P2b wipe toc6 54.7% (DK side tank dead 1:20); three submerges toc24 28.5%; P3 4.3-20.7%, median 11.6 |

Window 64 (r14's code on the new core): A 1/2, B 1/1, C 0/0 clean/kills; window
63 (old core) 0 kills; window 62 A 3/5.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck and left by Q9 (picked r7 strike walks, r8
   the push's wave, r9 Q6, r11 Q7, r13 Q8). First phase 3 wave dead inside
   45 s, two-submerge pulls: window 65 A 5 of 9, B 3 of 6, C 2 of 8 (window 64
   5 of 8, 2 of 8, 0 of 5). Also open: side tanks' 120 s+ defensives spent
   under 50% in P1c and still cooling.
2. Phase 1 damage (Q9, picked r14; Q10 built r16, verdict due): three
   submerges 3 of 30, an earlier phase 3 start in the rest.
3. Side tanks lost before phase 3: window 65 10 of 30 pulls, 4 of them first
   under a late wave (toc6 1:20, toc18 1:10 and 3:37, toc15 3:39, toc8 3:45 in
   P2b), toc2's to the spike; toc18 (C) in windows 62-65. r16 keeps the late
   wave on them longer: watch it.
4. Opener: DPS dead to his melee in the first 35 s (window 64 toc10 three at
   0:27-0:34, his tanks 17 s to reach him; toc19 two at 0:17-0:20; window 63
   six; window 65 none). Not looked at.
5. Main tank first in phase 3 (old core 11 of 28; C's bear 6 of 10); C's one
   class `tank` healer healed 11.7k/s against CT, CU, CV's 13.4k (r12).
6. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on
   a tank 18 to 35, picks the reader flags `before its tank` 186 to 432 (r12);
   0.3M more of wave 4 taken before the submerge (r14).
7. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks` (13 of 39,
   window 54), likely a dip under 50% between rows, unproven.
8. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).
9. Reader: `BURROWER_PERMAFROST_REACH` 6.389 assumes a burrower reach of 0.389,
   not 3 (`--p3waves` `unfrosted` likely undercounts). Unfixed (r11).

**Fixes in place.**

- r1: heroic side tank 120 s+ defensives kept at 50%+ from the pull until
  `Swarm`. Verdict r2: works.
- r3: the hold walk backs up facing its burrowers while all are on Permafrost
  (`anub.backup`). Verdict r4: half works.
- r5: heroic tank jobs by class (Q2), the main tank taunts him off a bot side
  tank. Verdict r6: works.
- r6: heroic main tank keeps its 120 s+ defensives at 50%+ until `Swarm`, and in
  `Swarm` while one of its own runs; tanks with a job never snare-taunt.
  Verdict r7: works in A and B, partly in C.
- r7: the open Shadow Strike fallback skips side tanks and the pickup tank.
  Verdict r8: works in B; A and C unchanged.
- r9 (Q6): heroic phase 3 melee take their side's phase 1 leftover over the
  Berserk pace and him (`anub.dps` `left`). Verdict r10: works in B and C; kept.
- r11 (Q7): a burrower is held, for the 4 s settle and the 6+ stack call, while
  in the core's melee range of its tank. Verdict r12: works (first phase 3 wave
  dead inside 45 s 12 of 15, was 0 of 23); since mixed (failure 1).
- r15: the druid main tank stays in bear form all fight but for its own battle
  res (`anubarak main tank bear hold`, was a submerge's last 10 s) and shifts
  back over the hold walk (`anubarak main tank bear form`, RAID+6.8). Verdict
  r16: works (no tank out of form at an emerge in 30 of 30, was 32 of 42 B and
  C emerges; no bear death to his hits early in a P1b or P1c).
- r16 (Q10): each phase 1's late wave (first seen with the submerge 35 s off or
  less) is left to its side tanks while both are usable (`anub.lateleft`) and
  dies in the submerge. Verdict due window 66.

**Ideas rejected.**

- r2: a bear side tank held in Dire Bear Form between waves: it shifts back
  0.2-1.5 s after the next wave spawns, 1 burrower hit out of form.
- r1/r3/r6: bigger hits on the test side tanks, a roster gear gap: hit sizes
  and max health match the kills'.
- r3: backing up on the walk to the centre (off-frost burrowers there need
  frost first, backing up is 1.56 times slower); r4: the rim crawl (a facing
  walk lands like standing).
- r6: phase 3 healer throughput (first 40 s match the kills); blocking every
  tank button in the swarm chain (the kills' bear stacked Barkskin on Frenzied
  Regeneration and lived).
- r7: phase 3 DPS split (matches CT's over the whole phase; r10: the first
  wave's life is where they differ). r8: the refactor as a regression (deaths,
  pick delays, burrower lives and DPS shares match window 54).
- r8: capping a side tank's class taunt at two (the third is on a healer);
  re-asking Q4 and Q5.
- r9: melee onto a leftover no focus takes (unsettled ones still walk in, an
  off-frost one under 80% burrows back to full).
- r10: leaving phase 3 waves to the side tanks before his last 10 s (BH's left
  wave killed both side tanks 8-12 s in).
- r12: the bear main tank's phase 3 defensive order (CT and CU's bear spent the
  same and lived); spent tank patches under the second phase 3 wave (every
  side kept a latched patch).
- r13: the 4 s settle hold as the second wave's gap (first pick 4.0-4.2 s, as
  under the first); defensives saved for it (the kills' were spent too).
- r14: the push's 0.75 margin (estimates matched the real time to 30%); phase 1
  throughput as a strategy bug (adds' budgets match the kills', idle 1-4%).

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills
per composition on one build, whatever the deaths. The boss doc's user calls
(east tank pair in heroic, DPS split by side, the push, keep killing phase 3
waves, battle res as is, focus once the side tank carries 6+ stacks, heroic tank
jobs by class, Heroism waits for phase 3). r1's defensive keep from the pull.
Q1: polish with 4 healers. Q2: built r5; one code path with or without a real
player, a human tank keeps the flag's job. Q3: no re-issued hold walk. Q4, Q5:
dropped. Q6: built r9. Q7: built r11. Q8: answered r13, its waiver ended. Q9
(2026-11-28): leave phase 3 and work phase 1's damage on him; a new failure
needs no stuck waiver. Q10 (2026-11-28): yes, leave each phase 1's late wave
to its side tanks and kill it in the submerge; built r16.

**Open questions.** None.

## Round 16 (build 3309198bf, window 65, changed)

**Data.** `window65-anub-arak.md` (30 valid pulls, r15's code). `--phases`,
`--tanks`, `--p1budget` (with its new late wave lines) and `--p3waves` on all
30. No scratch scans.

**Deaths.** 876 in 30: burrower melee 586, his melee 136, Penetrating Cold 79,
Leeching Swarm 29, Freezing Slash 14, Shadow Strike 13, Impale 11, Mandibles 7,
scarab 1. Kills toc7, toc25, toc19 (A, 2, 3 and 6 deaths). Wipes before phase
3: toc2, toc8 (B, in P1c after both side tanks died in P2b, toc2's first to the
spike), toc6 (C, in P2b, the DK side tank dead at 1:20). Three submerges toc16,
toc17, toc24; the rest wiped in phase 3.

**Stop rules.** Not polished (kills A 3, B 0, C 0 of 10, the rule wants 8).
Not stuck: phase 1 damage was picked in r14 (question only) and now.

**Previous fix (r15, the bear keeps bear form).** Works: `--tanks`' emerge list
is empty in all 30 (window 64: B and C out of form at 32 of 42 emerges, 5
bears dead to his hits), no tank form or stance lost while he was up, no B wipe
in P1b (window 64 2). B and C main tanks died before phase 3 only inside
collapses (toc6 1:26, toc2 5:21, toc8 5:34).

**Failure: phase 1 damage, the late wave (Q10, answered yes 2026-11-28).**

- `--p1budget`: the late wave (w2, w4, w6, landing 0:56, 3:16.5, 5:37.5, 24 s
  before each submerge) took a median 0.97M while he was up in P1 (0.49-1.68)
  and 0.98M in P1b (0.58-1.47). The new lines: the focus held it 7-17 s a
  phase 1, its last burrower died a median 30 s into the submerge (wave 2
  18.5-65.2 s), and some lived into the next phase 1 in 3 of 30 P1b and 11 of
  29 P1c. In P1c the push already leaves wave 6 (its focus 0-3.5 s in 19 of 25).
- His loss: P1 27.2-27.6%, P1b 22.1-23.2%, medians per design; at 2.83% per M
  the wave costs him about 2.7% in each. The three-submerge P1c ended at 32.6%
  (toc17), 34.6% (toc24) and 35.1% (toc16).
- Code: `GetAnubarakDpsTarget` (`AnubarakTargets.cpp:240`) takes its side's
  focus (`SideFocus`, `AnubarakBurrowers.cpp:321`) as soon as a settled
  burrower on Permafrost qualifies, he up or down; nothing reads the wave.

**Fix.** `TrackWaves` (`AnubarakTick.cpp:590`) marks a burrower late when first
seen while he is up, not in `Swarm`, with `SurfacedLeftMs` 35 s or less
(`BurrowerExit::late`). New `TrackLateWave` (`:613`), once per instance per ms
after the side tanks and waves refresh: while he is up and both side tanks are
usable (`UsableSideTank`: alive, unmarked, not holding him), the living late
burrowers first seen in this phase 1 sit in `lateLeft` (`ObsGuidSet`
`anub.lateleft`), else it empties. `LeftToSideTank` reads it beside the phase 3
leave, so neither side's focus takes one and no DPS bot picks it while he is
up; the burrower guard already zeroes any DPS action on a burrower other than
its pick. The submerge, a side tank lost, marked or holding him, or the next
phase 1 ends the leave, and the focus takes it as before; a burrower once out
stays out (review: a battle res or a new side tank brings none back, since
`SideFocus` keeps a latch it already holds). Every difficulty and
size; a human side tank counts as usable like a bot, and a player's skull still
wins. Reader: `--p1budget` prints per late wave the longest `anub.lateleft`
hold and the focus time while its phase 1 lasted, then each burrower's death by
phase (`late_wave_rows`); tests. Boss doc: DPS row 4, the late wave paragraph,
Known gaps, the key table, `--p1budget`. No shared code.

**Next window should show.** Per late wave `left` about 23-24 s and `focus`
0.0 s (more only where a side tank died); w2* and w4* taken while he is up down
from about 1.0M to the side tanks' own damage; his P1 loss near 30% and P1b
near 25-26%; three submerges 0-1; phase 3 starting about 15-20 s earlier
(two-submerge median 5:48). Costs to watch: the late wave's last death (now a
median +30 s into the submerge), burrowers living into the next phase 1 (3 of
30 P1b, 11 of 29 P1c), and side tanks first dead under a late wave before
phase 3 (4 pulls: toc6, toc8, toc15, toc18). If those rise, the next lever is
ending the leave when a side tank holding it drops low (a plan change: ask).
