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

**Phase 1 budget (r14, r15).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`). Window 64: raid a
median 13.41M in P1, 12.14M in P1b; he loses 25.6-26.4% in P1 and 21.6-23.2%
in P1b, medians per design (window 63: 24.2-27.4 / 19.1-22.5); 1M is 2.83% of
him. The
late wave takes 1.17M while he is up in P1 (0.60-1.70), 1.04M in P1b
(0.53-1.66; old core 1.6M); the submerge takes 1.80M / 1.97M more of it, with
the raid dealing 4.59M / 4.22M there, melee without a target 28-30% of it, and
some of it lives into the next phase 1 in 9 of 30 P1b (up to 1.40M) and 3 of
28 P1c. Old core: the raid's damage 12.8-13.0M a P1b against CT, CU, CV's
14.8-15.0M (Deathsong 1.1-1.3M, Horde racials); burrowers and scarabs matched.

**What kills raids.** Phase 3 (r5 on): a tank dies under a wave, then the
burrower cascade, the swarm on top; on the old core the first tank death was
under the second phase 3 wave in 34 of 52, a side tank's, and not for his
health there: side tanks alive at its landing died under it A 18 of 36, B 28
of 30, C 29 of 30, CT's and CU's none (r13). Window 64: 21
of 30 pulls die in phase 3; three submerges 6 of 30 (window 63 19), P1c ending
at 31.9-36.2%. In the 21 two-submerge pulls the three kills started phase 3 at
5:40-5:46, the 18 wipes at a median 5:51. B and C's bear main tank came up in
caster form at 32 of 42 emerges and died to his hits 5 times, wiping B in P1b
twice (r15, fixed).

**Compositions on 75bd5a0f4 (window 64, r14's code on the new core, 30 valid
pulls, kills A 2, B 1, C 0).**

| Design | Clean / kills | Outcome (his health at the wipe) |
|---|---|---|
| A | 1 / 2 of 10 (toc4 3 deaths, toc1 26) | three submerges 2; P3 wipes 0.6-12.7%, median 8.0; opener deaths toc10, toc19 |
| B | 1 / 1 (toc11 5) | P1b wipes toc14 56.8%, toc26 64.5% (bear dead in caster form); P3 0.9-18.3%, median 12.2 |
| C | 0 / 0 | three submerges 4; toc18 P1c 39.4% (DK side tank dead 1:19, 2:43, 3:47); P3 5.5-25.6%, median 15.3 |

Window 63 (old core, r11's code): 0 kills, three submerges 19; window 62 A 3/5
clean/kills; window 61 A 1/2, C 0/1.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck and left by Q9 (picked r7 strike walks, r8
   the push's wave, r9 Q6, r11 Q7, r13 Q8). Window 64 first phase 3 wave dead
   inside 45 s, two-submerge pulls: A 5 of 8, B 2 of 8, C 0 of 5. Also open:
   side tanks' 120 s+ defensives spent under 50% in P1c and still cooling.
2. Bear main tank out of form at the emerge (r15, fixed, verdict due).
3. Phase 1 damage (Q9, picked r14): three submerges 6 of 30; an earlier phase 3
   start in the rest. Not a bug (r14). Q10.
4. P1 collapses: toc18 (C) in windows 62, 63 and 64, its DK side tank dead to
   burrowers from 1:19.
5. Opener: DPS dead to his melee in the first 35 s (window 64 toc10 three at
   0:27-0:34, his tanks 17 s to reach him; toc19 two at 0:17-0:20; window 63
   six). Not looked at.
6. Main tank first in phase 3 (old core 11 of 28; C's bear 6 of 10); C's one
   class `tank` healer healed 11.7k/s against CT, CU, CV's 13.4k (r12).
7. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on
   a tank 18 to 35, picks the reader flags `before its tank` 186 to 432 (r12);
   0.3M more of wave 4 taken before the submerge (r14).
8. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks` (13 of 39,
   window 54), likely a dip under 50% between rows, unproven.
9. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).
10. Reader: `BURROWER_PERMAFROST_REACH` 6.389 assumes a burrower reach of 0.389,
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
  due window 65.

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
needs no stuck waiver. Q10 (2026-11-28): yes, held for a window on the new
core.

**Open questions.** Q10 re-asked with window 64's figures (r15): leave each
phase 1's late wave to its side tanks until he submerges? Recommended yes,
built next round.

## Round 15 (build 75bd5a0f4, window 64, changed)

**Data.** `window64-anub-arak.md` (27 rows) and the report regenerated with
`--head 75bd5a0f4` (all 30: toc4-6 ran first, as `649_5_…1795877655`,
`649_4_…1795877655`, `649_6_…1795877656`); window 63's traces for the old core.
`--phases`, `--p1budget`, `--p3waves` on all 30; `--tanks`, `--dps`, `--pull`,
`--threat` on samples. Scratch scans: each bear tank's form at each emerge and
his hits until it came back, the bear's mana in the submerges, what each caster
form shift ran for, DPS target shares in the submerges.

**Deaths.** 906 in 30: burrower melee 584, his melee 148, Penetrating Cold 70,
Leeching Swarm 34, Shadow Strike 25, Impale 16, Freezing Slash 15, Mandibles
14. Kills toc1, toc4 (A), toc11 (B). Wipes in P1b toc14, toc26 (B), in P1c
toc18 (C), the rest in phase 3; three submerges in 6.

**Stop rules.** Not polished (kills A 2, B 1, C 0 of 10). Not stuck: the
failure picked is new.

**Previous fix.** r14 changed no strategy code. On the new core three submerges
fell to 6 of 30 (19) and phase 1's loss rose (State); r11, first phase 3 wave
dead inside 45 s: A 5 of 8, B 2 of 8, C 0 of 5.

**Failure: the bear main tank comes up in caster form.**

- toc26 (B) Tcrcab: `caster form` at 1:28.4, 8.5 s into the submerge (rel 13,
  out of combat: `add all loot`, `clean quest log` rows), then about 20
  `rejuvenation on party`; mana 69% at 1:40, 14% at 2:14, 6.7% at 2:26.0. He
  emerged at 2:26.4; `anubarak main tank hold boss` walked it to him (pickup
  `attack`, `drag`), `mana potion` at 2:26.9; one 49.2k melee hit at 2:30.55
  killed it, the raid dead by 3:01. toc14 (B) Tocjab the same: caster 1:23.5,
  mana 0.8% at 2:14, 47.0k at 2:29.8.
- B and C's 20 pulls (`--tanks`' new emerge list): out of form at 32 of 42
  emerges, back after a median 3.2 s (0.4-15.9) in 27, never in 5; his hits
  landed at 16 (mostly one of 33-57k); dead to them toc6 P1c +4.4 s, toc14 P1b
  +3.5, toc24 P1c +8.9, toc26 P1b +4.1, toc30 P1c +15.8 (5 hits, 125k; mana
  0.9% at the emerge, its acts the hold walk, Nature's Grasp, Barkskin,
  Healthstone). 56 caster form shifts: Rejuvenation on party 42, Mark of the
  Wild 4, a revive 2. Window 63 (old core): 37 of 49, back after a median 3.2 s
  (1.6-5.8), his hits at 8, 3 dead.
- Root cause: `AnubarakMainTankKeepsBear` (`AnubarakKite.cpp:1092`) blocked
  `caster form` only in a submerge's last 10 s, after the bear had gone caster
  and spent its mana; nothing shifts it back: the non-combat engine has no form
  node, and once he is up the hold walk (RAID+1) outranks the class `dire bear
  form` (28). A bug: the hold meant it to meet the emerge in form.

**Fix.** `AnubarakMainTankKeepsBear` holds from the pull to the end for the
druid main tank bot, except while the Anub'arak battle res picks it (never the
pickup while he is up); the block is renamed `anubarak main tank bear hold`.
New node `anubarak main tank bear form` (RAID+6.8, under the battle res, over
the hold walk): alive, unmarked, out of Bear and Dire Bear Form, it casts Dire
Bear Form, else Bear Form. Every difficulty, the same with a human anywhere.
Reader: `--tanks` lists each emerge with a living tank out of the form it held
before, when and by which act row it came back, his hits meanwhile; test. Boss
doc: node row, the bear bullet, Known gaps (new-core budget), What a trace
answers. No shared code.

**Next window should show.** `--tanks`' emerge list empty in B and C, or back
within 1-2 s by `anubarak main tank bear form`; no bear death to his melee in
a P1b or P1c's first 20 s; no P1b collapse in B.

**Q10, re-asked.** In every phase 1 the wave landing 24-24.5 s before he
submerges (waves 2, 4, 6) is killed while he is up. Should the DPS leave it to
its side tanks until he submerges (still killed if its side loses its side
tank) and kill it in the submerge? Window 64: it soaks a median 1.17M of the
raid's damage in P1 and 1.04M in P1b (old core 1.6M); each million is 2.83% of
him, so up to about 3.3% and 2.9% more off him by P1c. That would have taken 5
of the 6 three-submerge pulls (P1c ended at 31.9-36.2%) into phase 3 in P1c,
and starts phase 3 about 15-20 s earlier in the rest: the three kills started
it at 5:40-5:46, the 18 two-submerge wipes at a median 5:51, so the second
phase 3 wave (7:07) lands on him lower. The cost: the submerge already takes
1.3-2.4M of that wave plus 1.1-3.6M of scarabs (the raid deals 2.9-5.7M there,
melee without a target 28-30% of it), and some of the wave lives into the next
phase 1 in 9 of 30 P1b. Leaving the whole wave (3.0M) adds about 1.0-1.2M to
the submerge, so more of it may land beside the next phase 1's first wave, 5 s
after the emerge, and the side tanks hold two untouched burrowers at 9 Expose
Weakness stacks about 24 s longer. Recommended yes, built next round so window
65 reads the bear fix alone.
