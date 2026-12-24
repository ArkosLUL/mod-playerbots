# Polish log: Assembly of Iron (25-man, hard mode)

Trace slug `iron-assembly` (files `603_*_stormcaller-brundir_*`), raid `uld`, DC scenario `uld-assembly`, pools
`uld1`-`uld30` (design A/B/C by (n-1) mod 3), item level 226, 5 healers. A kill counts only with Steelbreaker dead
last. Reader `tools/botobs/bosses/iron_assembly.py` (`--help`; `--guide` for one pull, `--window <report>` for a whole
window), tests in `tools/botobs/tests/test_iron_assembly.py`. Mechanics and decisions:
`docs/raids/ulduar/iron-assembly.md`. Rounds 1-9: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/iron-assembly.md`;
rounds 10 and 11: [history](history/iron-assembly.md).

## State

**Fight model.** Order Brundir, Molgeim, Steelbreaker; each death heals and buffs the rest, so only the focus's health
counts. Medians on `9c5770c57`: Brundir dead at 1:29, Molgeim's phase 89 s, Steelbreaker alone 96 s with every cooldown
held for him. Molgeim lays a Rune of Power (+50% damage within 5 yd, 37 s) at a member's feet every 32-40 s, and the last
one outlives him by 7-36 s; the first Rune of Death comes 35 s after Brundir's death, then every 30-40 s for 30 s, 15.4 yd
wide. Overwhelming Power kills its tank 35 s after it lands, 8 s into the last phase and every ~36 s on: the 1-2 deaths of
a clean kill.

**What kills raids.** Almost nothing: 1 wipe in the last 110 pulls. Before that High Voltage in the last phase, once a tank
fell to Fusion Punch or the healers ran dry: both wipes of 30 on `9aed8c1b4`.

**Status on `f43c5bc90`** (window 214, 60 pulls): 59 kills, all clean; A 20, B 20, C 19 of 20; median 4:09 and 4:14 in the
two jobs (4:32 on `9c5770c57`). Done rule met. The wipe is uld27, him at 1%, the rune refused. Round 12 is not in it.

**Open failures, ranked.** Seen, not worked on: rounds 11 and 12 build the user's points only.

1. The last rune refused for a Rune of Death on it: 21 of 60. Molgeim's death would have to be timed; not asked for.
2. Fusion Punch on tanks with no button left at 2+ charges: 4 deaths in 50.
3. High Voltage in the last phase: 10 deaths in 50.
4. Runes that land on the exact stack point catch every caster at 0 yd; the late start of the walk out (0.2-2.2 s) is
   unexplained.
5. A Rune of Power cast on Brundir within 1.5 s of his death is lost (`603_724`, `603_746`).
6. Steelbreaker's spot moved off a Rune of Power that is not the last one has no floor check.

**Fixes in place** (all work): r1 healers' Shadowfiend at 50% mana (now shared, `e5fe0cc17`); r2 a swapped carrier keeps
its Meltdown point; r3 Rebirth for a dead tank and melee stepping out of a Meltdown; r4 the punch button in every phase,
judged in the cast's last 1.5 s; r5, r6 class defensives held above 25% health, under it while a member hits the tank;
r5 buffs put back on a risen tank; r7 a stopped tank walk sent again; r8 the spread ring kept off holes in the floor;
r9 the shared `PickDefensive` checks cost and cover time; r10 runes from 17 yd off a Rune of Death and Brundir's rune
used, Molgeim dragged to it.
r12: the last rune taken from 10 s left on; not judged yet.
r11: Steelbreaker fought on Molgeim's last rune, ranged off Brundir at the pull, no dots off the kill target, tanks hold
first. Holds on `f43c5bc90`, point by point:

- 1: met. Bears hold him in 0.6 s, B's second ten in 3.6 s, none over 9 s; tanks pulled back 4-6 s a pull (aim 1).
- 2: met. Ranged back and forth in 0 pulls (32), Molgeim's phase 78-83 s (89).
- 3: met. No dot off the kill target (138).
- 4: short. Rune taken in 17 of 60 (aim 22 of 50), else `death` 21, `late` 20. Taken, he lives ~68 s alone against ~92, his
  back to it 97%, ~15 dealers on it. No back-out met.
- Hunters stand on Molgeim's runes 59-74 s (4.2).

**User answers in force.** Done rule: 8 of 10 clean per composition on one build. Yes: r2's tank Rebirth and melee step
out, r4's defensive hold and rebuff, r8's `PickDefensive`, r10's rune rules (2026-12-23), and decision 406's four points
(2026-12-23): tanks hold first; casters stand where they are clear, Molgeim held in their reach; no extra dots before
Steelbreaker is alone, splash stays; Steelbreaker on Molgeim's last rune, his back to it, hunters across it or off it,
healers to the ring one by one; 409 e (2026-12-24): the rune with 10 s left or more, back to 15 if that leaves
Steelbreaker alone longer than a refusal. 406 overrules "never in the spread phase". No: Innervate from balance and restoration
druids to priests; a stack heading that favours Steelbreaker's tank ("not critical", 2026-11-22). Ranged stay stacked in
Molgeim's phase.

**Open questions.** None. Round 10's (a spot clear of the Rune of Death for Molgeim's tank) was answered yes by 406.

## Round 12 (HEAD 3cb359172, judged on `f43c5bc90`, changed)

**Task.** Decision 409 e: take the last rune with 10 s left or more, not 15. Round 11's verdict: State, window 214.

**Read.** Both jobs' reports, the `ironassembly.lastrune` rows of all 60 pulls.

**How many it is about.** Taken 17, `death` 21, `late` 20. Of the 20, 12 had 11.2-14.0 s left when first refused; the
other 8 were a Rune of Death first and went `late` at 11.7-14.7 s. Six of the 12 got a Rune of Death on them before Molgeim
died, so expect ~6 more takes in 60 (17 → ~23), not 20.

**Does the walk still pay?** Yes, by little. The dealers are no cost: 13-17 of them stand on a taken rune before Molgeim is
dead. What is left once Steelbreaker is alone is 2-8 s of +50%. The four runes taken at 9.7-14.8 s left: 75.7, 89.6, 75.9
and 123.6 s alone, median 83, against 92.6 refused and ~68 with 20 s or more. Four pulls prove nothing; the next window has
to.

**The fix.** `ULDUAR_IRON_ASSEMBLY_LAST_RUNE_MIN_LEFT_S` 15 → 10. Nothing else reads it.

**Reader.** `--window` prints the takes with under 15 s left on their own: number, seconds left after Molgeim, his time
alone.

**Next window should show** (30 pulls): takes 9 or more (17 of 60), `late` under 5 (20 of 60), the short takes under 92 s
alone at the median; 29 kills, 8 of 10 clean each, median ≤ 4:14.

**Back out** to 15 if the short takes leave him alone for 92 s or more, or a tank dies on the walk to one.

**Places for navprobe:** none new; the tank spots come off the same rule as round 11's.
