# Polish log: Faction Champions (25H)

Trace slug `faction-champions`, raid `toc`, scenario `totc-champions`, pools
`toc1`-`toc30` (design A/B/C by (n-1) mod 3). DC engages the first kill-order
healer on the main tank and types no `pull`, so no grip chain runs; a trace
files under the first champion engaged. Reader
`tools/botobs/bosses/faction_champions.py` (`--dots` is this round's section),
tests in `tools/botobs/tests/test_faction_champions.py`. Mechanics and the whole
plan: `docs/raids/trial-of-the-crusader/faction-champions.md`. Rounds 1-16:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/faction-champions.md`.

## State

**Fight model.** Ten champions a pull, drawn per instance: three healers and
seven DPS, 4.19M health each at 25H (3.35M the cloth ones). Kill order: healers,
then Hunter, Mage, Warlock, Shadow Priest, Balance, then Rogue, DK, Warrior,
Ret, Enhancement; one latch per instance. Each bot DK holds one melee champion
in Chains of Ice all pull (order Ret, Enhancement, Rogue, DK, Warrior); an iced
champion gets no breakable CC. Healers and casters off the latch are held by
Polymorph, Fear, Cyclone and Hex. Every bot but tanks kites a melee champion
that has it as victim. What kills raids: a melee champion loose among healers
and ranged in the first 2 min, then the casters finish it.

**Compositions** (25H, `9aed8c1b4`, 30 pulls): 30 kills. A (three DKs) 10 of 10
clean, B (two DKs, no cat) 10, C (two DKs, no Balance druid) 9; medians 5:09,
5:13, 5:24, all 5:15; median 1 death, 11 pulls without one. Not clean: toc30 (C,
a kill with 7 dead at 6:25).

**Done call.** Passed the done rule and closed on `75bd5a0f4` (10/9/10).
Reopened 2026-12-22 for decision 395 only: the stop rules don't apply.

**Status on `38b8f5668`** (window 244, 30 pulls): 30 kills, all clean, median 4:59 (A 4:58, B 4:58, C 5:07), 5:12 in window 240.

**Open failures, ranked** (30 deaths on `9aed8c1b4`).

1. Melee from Gorgrim (DK) 7 and Narrhok (Warrior) 4, Overpower 3: the melee
   champions no DK ices with two DKs in the raid.
2. Shoot 3, Stormstrike, Arcane Barrage and Mortal Strike 2 each, then singles.
3. The lineup that wiped before (Rogue, Warrior, Enhancement, DK): 8 of 8 kills
   with 0-2 deaths, 4 of them on B and C, so few draws.

**Fixes in place.**

- R1-R15: strike-reach kiting, melee gates on live reach, no damage or control
  on what our CC holds, Disarm on iced Tauren and on the Hunter, the cat's
  Cyclone, Bladestorm walk and cast break: hold (verdicts in the old log).
- R16: a kite hop not heading toward a chaser goes first, the fight state resets
  between pulls, the CC dispel counts the champion's Repentance: holds (below).
- R17: DoTs on the iced melee champions: work as built, the gain unproven
  (window 210, below).

**Tried and rejected.** Another ice order for two-DK rosters (Q2), ranged
stepping off a Tauren that isn't on them (Q6), a warrior's Disarm on the
Enhancement (stops nothing).

**User answers in force.** An iced champion gets no peel, CC or danger, but a
Disarm or Dismantle on an iced Tauren whose victim is no tank (Q1); the ice
order stays (Q2); Disarm or Dismantle on the Hunter (Q3); with no ranged druid
the cat takes Cyclone and Roots (Q4); with no rogue and no prot warrior alive a
DPS warrior swaps stance to Disarm the Hunter (Q5); ranged don't step off a
Tauren that isn't on them, for now (Q6); a kite hop stays in heal reach (Q7, not
yet). Decision 395: Affliction and Demonology warlocks, Shadow Priest and
Balance druid keep DoTs on the melee champions an ice duty names, besides the
kill target; more chasing of the priest and the druid is accepted. Moving ranged
on before the kill target dies (the study's proposal 2) is not agreed.

**Open questions.** None.

## Round 17 (2026-12-22, decision 395)

**Data.** The 30 pulls of 2026-12-20 on `9aed8c1b4` and their window report, the
study `docs/plans/toc-speedrun-study/facts/faction-champions.md`, the class
strategies and pickers.

**Verdict on R16.** Holds. Hops toward a chaser 320 of 5,173 (6%) against 883 of
6,062 (15%); 64% of those hit within 2 s, 31% of the rest. The last hop before a
death was a closing one in 8 of 30 deaths. Repentance 66008: 47 of 59 drew a
dispel, held 0.24 s on average.

**Baseline** (`--dots` on the 30 pulls):

| | value |
|---|---|
| champion health lost off the kill target, median | 8.3% (6.4-10.4) |
| ice-named champions beside the kill target | A 2.2-2.5, B and C 1.6-1.8 |
| one of them in reach (33 yd) | Affliction 57%, Demonology 62%, Shadow 58%, Balance 71% |
| these DoTs on any champion but the kill target | 0 casts |
| under control off the latch | casters 57.7%, healers 61.2% |
| time chased by a melee champion | Affliction 45%, Demonology 24%, Shadow 17%, Balance 1%, other ranged 18% |
| breakable control on a champion with one of these DoTs | 1 in 30 pulls |

**Do the class nodes fire?** Yes, and the veto zeroed them (Corruption 1,808
rows, Vampiric Touch 767, Shadow Word: Pain 766, Unstable Affliction and Curse
of Agony 573 each, Moonfire 371, Insect Swarm 370). Lifting the veto alone would
have failed twice. The pickers take the attacker with the most health, mostly a
controlled caster, so the zeroed node blocks the iced one: hence the exclusion.
And the ranks are off: a warlock's `… on attacker` nodes (18.5-19.5) outrank its
own kill target DoTs (17-18), the druid's (5.1-5.2) sit under its nukes and only
fired while moving.

**Is there a control a DoT breaks after a duty moves?** Hardly: 3 casts in 30
pulls on a champion named in the last 18 s but no longer. CC and the peel's
Repentance, Blind and Freezing Arrow already skip a champion with a group DoT.
Roots and Frost Nova didn't, and now do off the kill target, for these specs'
DoTs (review).

**Built.**

- `Jobs/FactionChampionsDots.{h,cpp}`: who may be dotted, and the exclusions.
- `ToCRaidStrategy.{h,cpp}` (raid-shared) answers `DebuffTarget` from it; it
  does nothing off this fight or for another spec. The pickers and every class
  file are untouched.
- `FactionChampionsCcGuardMultiplier` lets the seven DoTs through on the same
  champions. A new row, `faction champions iced swarm`, casts Insect Swarm
  standing.
- `FactionChampionsDefencePeel.cpp`: no root or Frost Nova off the kill target
  on a champion with a DoT of these specs.

**Fixed in review.** The 30 pulls put 29 breakable CCs, 39 roots and 3 Novas on
a champion an ice duty named (CC and the peel skip it only while its Chains are
on).

- A Hex (6 of the 29; pacify and silence, so not in `fc.ccaura`), a root, or one
  still being cast by a bot or a player didn't stop a DoT. They do now.
- CC and the peel couldn't see a Vampiric Touch or Unstable Affliction being
  cast, since a cast puts the bot's selection back. They now read the cast.
- The root rule counted any group DoT. Chains of Ice always leaves Frost Fever,
  so it would have refused 45 of 447 roots, 1 for a DoT of these specs.
- Demonology's gate left out its Curse of Agony, which comes with its Doom
  strategy, so Corruption on iced champions went before it.

**Numbers a lane may tune.**

| What | Now | Move it when |
|---|---|---|
| `ICED_SWARM` | 17.9, under the kill target's Insect Swarm at 18 | `--dots` shows the kill target's swarm slipping: lower |
| mana stop | `LowMana`, 15% | the Shadow Priest is dry for longer than now (lowest 12-14% in a third of the pulls): 25% |
| kill target too short-lived for the warlock gate | 8 s | iced champions go without DoTs late in each kill: raise |
| Immolate | kill target only (a cast, short DoT) | Demonology still wands 14 times a pull: let it through |

**Next window (25H, 30 pulls) should show.**

- Champion health lost off the kill target 14% or more, from 8.3%.
- Median kill 5:03 or less, from 5:15. 30 pulls separate about 8 s. Expected
  13-21 s; the study's 14-25 s used a longer time in reach.
- `--dots`: 0 casts off the rule, breakable control on a dotted champion near 0,
  each spec's DoTs up on the named champions for most of its time in reach.

**Back out** (revert the round) on any of: median deaths above 1, a wipe on the
Rogue, Warrior, Enhancement, DK lineup, casters under control below 52.7% or
healers below 56.2%. Watch, without backing out: the priest's (17%) and the
druid's (1%) time chased, the priest's mana.

**Window 210** (`9840f4b4f`, 30 kills of 30, clean 10/10/10). No back-out
fires, the aims are missed.

| | before | now |
|---|---|---|
| median kill | 5:15 | 5:09, aim 5:03 |
| health lost off the kill target | 8% | 13%, aim 14% |
| all champions' health lost a second | 126.9k | 130.2k (standard error of the difference 1.9k) |
| the kill target's | 116.5k | 112.3k |
| deaths, pulls without one | 30, 11 | 38, 13 |
| casters, healers under control | 57.7%, 61.2% | 58.3%, 59.3% |
| Affliction's DoT casts on the kill target a pull | 39 | 31 |

0 of 6,910 DoT casts off the rule, 3 breakable CCs on a dotted champion. The
Rogue, Warrior, Enhancement, DK lineup: 9 of 9 kills, 0-3 deaths. Time chased is
unchanged. So most of what the spread adds is lost on the kill target; which
spec loses it is unread.

**Met on the way, not built.** The study's Corruption (2.2k/s) and Insect Swarm
(1.8k/s) read high against this round's fit (about 1k and 1.5k), its total per
extra target (9-10k/s) agrees. The boss doc's 25H health was stale and is fixed.
