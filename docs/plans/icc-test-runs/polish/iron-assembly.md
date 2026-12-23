# Polish log: Assembly of Iron (25-man, hard mode)

Trace slug `iron-assembly` (files `603_*_stormcaller-brundir_*`), raid `uld`, DC scenario `uld-assembly`, pools
`uld1`-`uld30` (design A/B/C by (n-1) mod 3), item level 226, 5 healers. A kill counts only with Steelbreaker dead
last. Reader `tools/botobs/bosses/iron_assembly.py` (`--help`; this round `--guide`, and `--window <report>` for a whole
window), tests in `tools/botobs/tests/test_iron_assembly.py`. Mechanics and decisions:
`docs/raids/ulduar/iron-assembly.md`. Rounds 1-9: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/iron-assembly.md`;
round 10: [history](history/iron-assembly.md).

## State

**Fight model.** Order Brundir, Molgeim, Steelbreaker; each death heals and buffs the rest, so only the focus's health
counts. Medians on `9c5770c57`: Brundir dead at 1:29, Molgeim's phase 89 s, Steelbreaker alone 96 s with every cooldown
held for him. Molgeim lays a Rune of Power (+50% damage within 5 yd, 37 s) at a member's feet every 32-40 s, and the last
one outlives him by 7-36 s; the first Rune of Death comes 35 s after Brundir's death, then every 30-40 s for 30 s, 15.4 yd
wide. Overwhelming Power kills its tank 35 s after it lands, 8 s into the last phase and every ~36 s on: the 1-2 deaths of
a clean kill.

**What kills raids.** Nothing on `9c5770c57`. Before it High Voltage in the last phase, once a tank fell to Fusion Punch or
the healers ran dry: both wipes of 30 on `9aed8c1b4`.

**Status on `9c5770c57`** (window 212, 50 valid pulls): 50 kills, all clean, A, B and C 10 of 10 on each pool's newest
pull, median 4:32. Done rule met. Round 11 is built on top and has not been in a window.

**Open failures, ranked.** Seen, not worked on: round 11 builds the user's four points only.

1. Fusion Punch on tanks with no button left at 2+ charges: 4 deaths in 50.
2. High Voltage in the last phase: 10 deaths in 50.
3. Runes that land on the exact stack point catch every caster at 0 yd; the late start of the walk out (0.2-2.2 s) is
   unexplained.
4. A Rune of Power cast on Brundir within 1.5 s of his death is lost (`603_724`, `603_746`).
5. Steelbreaker's spot moved off a Rune of Power that is not the last one has no floor check.

**Fixes in place** (all work): r1 healers' Shadowfiend at 50% mana (now shared, `e5fe0cc17`); r2 a swapped carrier keeps
its Meltdown point; r3 Rebirth for a dead tank and melee stepping out of a Meltdown; r4 the punch button in every phase,
judged in the cast's last 1.5 s; r5, r6 class defensives held above 25% health, under it while a member hits the tank;
r5 buffs put back on a risen tank; r7 a stopped tank walk sent again; r8 the spread ring kept off holes in the floor;
r9 the shared `PickDefensive` checks cost and cover time; r10 runes from 17 yd off a Rune of Death and Brundir's rune
used, Molgeim dragged to it.
r11: Steelbreaker fought on Molgeim's last rune, ranged off Brundir at the pull, no dots off the kill target, tanks hold
first. Holds on `f43c5bc90` (window 214).

**Window 214** (`f43c5bc90`, 60 pulls): 59 kills, all clean; A 20, B 20, C 19 of 20; median 4:09 and 4:14 in the two jobs
(4:32). Done rule met. The wipe is uld27, him at 1%, the rune refused.

- 1: met. Bears hold him in 0.6 s, B's second ten in 3.6 s, none over 9 s; tanks pulled back 4-6 s a pull (aim 1).
- 2: met. Ranged back and forth in 0 pulls (32), Molgeim's phase 78-83 s (89).
- 3: met. No dot off the kill target (138).
- 4: short. Rune taken in 17 of 60 (aim 22 of 50), else `death` 21, `late` 20. Taken, he lives ~68 s alone against ~92, his
  back to it 97%, ~15 dealers on it. No back-out met.
- Hunters stand on Molgeim's runes 59-74 s (4.2).
- Next, a question: time Molgeim's death to a fresh rune, or take one with under 15 s left.

**User answers in force.** Done rule: 8 of 10 clean per composition on one build. Yes: r2's tank Rebirth and melee step
out, r4's defensive hold and rebuff, r8's `PickDefensive`, r10's rune rules (2026-12-23), and decision 406's four points
(2026-12-23): tanks hold first; casters stand where they are clear, Molgeim held in their reach; no extra dots before
Steelbreaker is alone, splash stays; Steelbreaker on Molgeim's last rune, his back to it, hunters across it or off it,
healers to the ring one by one. That overrules "never in the spread phase". No: Innervate from balance and restoration
druids to priests; a stack heading that favours Steelbreaker's tank ("not critical", 2026-11-22). Ranged stay stacked in
Molgeim's phase.

**Open questions.** None. Round 10's (a spot clear of the Rune of Death for Molgeim's tank) was answered yes by 406.

## Round 11 (HEAD 2615b5376, window 212 on 9c5770c57, changed)

**Task.** Decision 406, one commit a point. The user's order waives the stop rules; nothing else is new.

**Read.** `w212-iron-assembly.md`, all 50 traces; `ThreatMgr`, `boss_assembly_of_iron.cpp`, `MovementActions.cpp`.

**Round 10's verdict: holds.** 50 of 50 (28 of 30); Molgeim's phase 89 s (94), 7 of 50 over 100 s (12 of 30); ~7 ranged in
fresh Brundir runes (0); 1 Rune of Death death (3 in 30). No back-out met. The hoped 9-10 s did not come: Steelbreaker
alone takes 96 s (92).

**Deaths** (50 pulls): own Meltdown 92, High Voltage 10, Fusion Punch 4, Molgeim's melee 3, Rune of Death 1, Static
Disruption 1.

**One figure of 406 is wrong.** "A Rune of Death within 18.5 yd in 5" is **28 of 50**. A snapshot writes its hazard list
only when that changes, and `w213/ia_all.py` read a missing list as empty. Many of them run out before the last rune does.
Replayed on the 50 pulls, the built rule takes the rune in 27, refuses it for a Rune of Death in 14 and for under 15 s left
in 9.

**Root causes and fixes** (`src/Ai/Raid/Uld/IronAssembly/`, no shared code):

1. `c2aa9941f`, **pick-up.** `IronAssemblyTankAssignmentAction` taunted and walked off in the same second, so his threat
   stayed under Brundir's and Molgeim's tanks', whose area spells hit Steelbreaker too. Now he walks once he holds
   (1.3x the next while his taunt lasts), `reach melee` is off on the walk, and a tank casts no area or chaining damage near
   a boss whose own tank doesn't hold it yet. A paladin or DK holds at 0.5-0.8 s and walks as before.
2. `11eb001fa`, **running.** The raid spot was the stack, shifted 25 yd off a Rune of Death, while `reach spell` pulled to
   a Molgeim whose tank stood elsewhere. New `Jobs/IronAssemblySettle.cpp`: casters hold where they are clear and in
   reach; Molgeim's tank holds him in the casters' reach, clear of Runes of Death and of refused Runes of Power. His spot at
   a rune the raid takes now turns away from Runes of Death (round 10's failure 1).
3. `c5c08279a`, **dots.** `Family::DebuffOnAttacker` held for non-tanks while two or more members live. No class exempt;
   heals and interrupts are not in the family.
4. `c47ae6792`, **last rune.** New `Jobs/IronAssemblyLastRune.cpp`, chosen from Molgeim at 10%. Ring, Meltdown point, step
   out and swap spot follow the held tank spot; refused, no line of it runs. Hunters also take the far edge at Molgeim's
   own runes.

Reader: `bc73b4bdc`, `280f7cc12` (`--guide`, `--window`, tested).

**Review.** The replays start casters on the stack, where the old build put them; the new code would have held them at
the pull spot, 12 yd from Brundir's. They now open on the stack (≤ 15 s), then stand. Also: a stand needs sight of its
target and counts Tendrils; Molgeim's tank keeps 25 yd off Brundir (normal mode); with Steelbreaker alone and a
damage dealer holding him, his tanks stay in reach; the crossing also starts when he stops 12-13 yd off the rune.
Healers' ring slots replayed on 39 pulls: one or more over 19 yd from him in all, so Static Disruption has a target.

**Taking one out.** Revert the review's commit for that point first. 1, 3 and 4 revert cleanly; 2 conflicts in one hunk of `IronAssemblyDefinition.cpp`: keep the `iron
assembly add dot hold` rule. Each of 1, 2 and 4 was reverted alone in a clone and compiled.

**Next window must show** (`--window`, 50 pulls; now → aim; back-out):

- 1: Steelbreaker held for good by a bear from 7.8 s → ≤ 4, over 9 s 14 of 34 → ≤ 3, DK 0.5 → ≤ 1; Brundir's tanks 0.5 /
  1.2, Molgeim's 0.7 / 0.8 / 6.1 (warrior) → none slower by over 1 s; tanks pulled back 8.7 s a pull → ≤ 1. Out if the bear
  stays over 6 s, another tank's median gets 1.5 s slower, or non-tanks die in the first 30 s in over 2 pulls. 1.3x → 1.1
  if a tank with the boss on him stands in reach for over 6 s.
- 2: ranged to and fro in 32 pulls, 16.4 s → ≤ 5 pulls, ≤ 2 s; healers 6.3 s → ≤ 1; Molgeim's phase 89 s → ≤ 85. Out over 3
  Rune of Death deaths, over 2 tank deaths with no healer within 40 yd, or a phase over 95 s.
- 3: dots 138 → 0. Out if Brundir's death slips from 1:29 past 1:33 with point 1 good.
- 4: rune taken 0 → ≥ 22 pulls, the rest `death` or `late`. When taken: Steelbreaker at it ≥ 70% of its time left, his back
  to it ≥ 80%, ≥ 8 dealers on it (0.8), hunters in range ≥ 90%, casts in the first 10 s 85 → ≥ 120, and he lives ≥ 5 s
  shorter alone than where it was refused (96). Static Disruption, Meltdown blast and Fusion Punch deaths 5 → ≤ 6. Out if
  they pass 8, a member dies to a hole or the carrier's blast on the ring, or taken pulls are not faster. 11 yd → 12 if
  under 60% of hunters shoot; → 10 if melee drop off the rune.
- Hunters on Molgeim's runes 4.2 s → ≥ 10, with 1.6 s of walks off a target too close → ≤ 3; over that, out for his runes.
- All: 50 kills, ≥ 8 of 10 clean per composition, median ≤ 4:32.

**Places for navprobe** (no fixed coordinate is new; each is floor-checked at run time by `GetMapWaterOrGroundLevel`).

- Last rune R, heading h from R to Steelbreaker, turned by 22.5° steps: pull R+1.5h, boss R+11h, tank R+20h (≤ 26 yd from
  the anchor), 22 yd ring round the tank spot, Meltdown point 30/34/38/42 yd across the anchor. R → pull / boss / tank /
  Meltdown: 603_214 (1578.0, 109.2) → (1578.0, 110.7) / (1578.1, 120.2) / (1578.1, 129.2) / (1609.5, 101.0); 603_217
  (1568.5, 96.5) → (1569.9, 97.0) / (1578.8, 100.1) / (1587.3, 103.1) / (1586.9, 151.0); 603_231 (1578.0, 123.2) → (1578.0,
  124.7) / (1578.3, 134.2) / (1578.5, 143.2) / (1598.2, 93.1); 603_245 (1583.3, 88.7) → (1582.6, 90.0) / (1577.7, 98.2) /
  (1573.1, 105.9) / (1607.6, 143.0); 603_276 (1576.4, 106.7) → (1577.9, 106.3) / (1587.0, 103.6) / (1595.7, 101.1) / (1575.4,
  148.6). Furthest Meltdown points, 38 yd out: (1615.7, 95.9), (1610.1, 90.7).
- Caster stand: 2 yd rings round the bot, 16 bearings, ≤ 40 yd from the anchor; replayed, a median 23 yd out, a quarter over
  30: (1580.1, 99.0), furthest (1626.7, 115.1), (1626.5, 114.9).
- Molgeim's tank, same sweep, a third over 30: (1573.4, 96.9), (1575.9, 95.7), furthest (1562.0, 91.0), (1551.7, 104.8),
  (1567.9, 87.3).
