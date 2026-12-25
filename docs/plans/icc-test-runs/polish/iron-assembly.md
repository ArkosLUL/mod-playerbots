# Polish log: Assembly of Iron (25-man, hard mode)

Trace slug `iron-assembly` (files `603_*_stormcaller-brundir_*`), raid `uld`, DC scenario `uld-assembly`, pools
`uld1`-`uld30` (design A/B/C by (n-1) mod 3), item level 226, 5 healers. A kill counts only with Steelbreaker dead
last. Reader `tools/botobs/bosses/iron_assembly.py` (`--help`; `--guide` for one pull, `--window <report>` for a whole
window), tests in `tools/botobs/tests/test_iron_assembly.py`. Mechanics and decisions:
`docs/raids/ulduar/iron-assembly.md`. Rounds 1-9: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/iron-assembly.md`;
rounds 10 to 12: [history](history/iron-assembly.md).

## State

**Fight model.** Order Brundir, Molgeim, Steelbreaker; each death heals and buffs the rest, so only the focus's health
counts. Medians on `9c5770c57`: Brundir dead at 1:29, Molgeim's phase 89 s, Steelbreaker alone 96 s with every cooldown
held for him. Molgeim lays a Rune of Power (+50% damage within 5 yd, 37 s) at a member's feet every 32-40 s, and the last
one outlives him by 7-36 s; the first Rune of Death comes 35 s after Brundir's death, then every 30-40 s for 30 s, 15.4 yd
wide. Overwhelming Power kills its tank 35 s after it lands, 8 s into the last phase and every ~36 s on: the 1-2 deaths of
a clean kill.

**What kills raids.** Almost nothing: 1 wipe in the last 140 pulls. Before that High Voltage in the last phase, once a tank
fell to Fusion Punch or the healers ran dry: both wipes of 30 on `9aed8c1b4`.

**Status on `0a1cfda74`** (30 pulls, round 12 in it): 30 kills, all clean, median 4:14. `f43c5bc90` (window 214, 60
pulls): 59 kills, all clean; the wipe is uld27, him at 1%, the rune refused. Done rule met. Round 13 is not judged. All of
it at item level 226 and 25.

**Open failures, ranked.** Seen, not worked on.

1. The last rune refused for a Rune of Death on it: 21 of 60. Molgeim's death would have to be timed; not asked for.
2. Fusion Punch on a tank at full health with no button left: 4 deaths in 90 at item level 226, 31 at 213 and 89 at 196
   by round 13's replay. No heal saves those, only damage reduction from others (round 13).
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
r12: the last rune taken from 10 s left on. Holds on `0a1cfda74`: taken in 12 of 30 (aim 9), `late` 7 (aim under 5); the
three takes under 15 s left him 88 s alone (92 refused, the back-out line). Three takes prove little; kept.
r13: heals top his tank up before a punch that would kill it; not judged.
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
Steelbreaker alone longer than a refusal; 415 and 421 (2026-12-25): heals ahead for raids in lower gear, no rule on our
gear's numbers. 406 overrules "never in the spread phase". No: Innervate from balance and restoration
druids to priests; a stack heading that favours Steelbreaker's tank ("not critical", 2026-11-22). Ranged stay stacked in
Molgeim's phase.

**Open questions.** Shall others cut the punch for a tank with no button left, with Pain Suppression or Hand of Sacrifice?
Round 13 has the numbers.

## Round 13 (lower gear, HEAD `bc34a77db`, changed)

**Task.** `g-predict.PLAN.md` part 3: heals ahead of Fusion Punch and of the damage it leaves, for a raid in lower gear.
Round 12's verdict: State.

**Read.** 90 pulls at 25 (60 of `f43c5bc90`, 30 of `0a1cfda74`), 1,257 punches. No 10-man trace.

**Lower gear, how scaled.** The same bots in both gears, 60 pulls each: item level 213 against 226 is x0.87 for a tank's
buffed health, x0.95 for heals, x1.03 for melee through its armor. 196 is carried on from there: x0.75, x0.88, x1.06.
Fusion Punch is nature and keeps its size. Each pull is replayed as a whole, the button rule judged anew on the smaller
pool and its cooldowns kept.

| Tanks dead in 90 pulls | 226 | 213 | 196 |
|---|---|---|---|
| as played | 9 | 39 | 112 |
| **heals before the punch (built)** | 8 | 33 | 98 |
| + its ticks | 8 | 33 | 97 |
| + ticks and his swings | 8 | 32 | 98 |
| + a heal timed to land after it, 1 healer | 8 | 31 | 96 |
| the same, 2 healers | 8 | 31 | 96 |
| dead from full health, no heal can help | 8 | 31 | 89 |
| cast heals spent: built / after it, 1 healer | 93 / 532 | 204 / 909 | 384 / 1285 |

The pulls themselves had 4 such deaths at 226, all from full health; the replay is harsher. Pulls with one: 33 → 28 at 213,
69 → 62 at 196. The ticks hardly count, since the punch is dispelled in a median 0.07 s.

**The fix.** `Jobs/IronAssemblyPredict.cpp` feeds the shared prediction one hit while he casts it, at the top of its roll
and the least resist, through the tank's auras and Anti-Magic Shell; spike answers only, nobody heals ahead. Not when
Overwhelming Power takes that tank first. Row `iron assembly spike heal` at `ACTION_RAID + 1.5`, notes
`ironassembly.spike`. Shared code is untouched.

**Two things heals do not solve.**

- **Dead from full health.** 26 of the 31 at 213 had no button left. 40% off the punch (Pain Suppression) covers 27 of
  them, 30% (Hand of Sacrifice) 26. Of the 95 that still die at once at 196 it covers 89 and 84. Not built: a tactic for
  the user to pick.
- **A hook the shared part misses.** It counts Power Word: Shield as a heal capped at full health, so it never shields a
  full tank. Counted as an absorb it covers 14 of the 31 at 213, 6 of them with a priest who shields in reach and no
  Weakened Soul; 44 and 16 of the 95 at 196.

**Reader.** `--ahead` and `--ahead --window <report>`: tanks a punch killed, from full health or only because they were hurt,
health left, healer mana and deaths, with the old figures beside them. Tests in `HealsAhead`. `--window` alone still gives
round 11's figures.

**The next window should show** (30 pulls, item level 213): at most 1 tank dead to a punch only because it was hurt (~2
without the fix, 0 with it by the replay), and ~10 dead from full health, which is not this change's failure; health left
with others up 47% at the median, 34% in the lowest tenth. ~50 punches answered; none answered means the row never fires.

**Back out if**, at 226: kills under 28 of 30 (89 of 90), healer mana under 58% at +90 s or 47% at +165 s (66 and 55%), raid
deaths before the first tank death over 0.2 a pull (0.04), Steelbreaker alone with healer mana under 33% after 60 s (41%) or
over 0.6 deaths a pull besides tanks and Meltdowns (0.30).

**Places for navprobe:** none.
