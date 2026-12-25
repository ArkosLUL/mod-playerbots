# Polish history: Assembly of Iron

Older rounds of [the polish log](../iron-assembly.md), oldest first. Rounds 1-9:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/iron-assembly.md`.

## Round 10 (HEAD 6239f6846, no new window, changed)

**Task.** Proposal 12: the raid uses the Rune of Power Brundir leaves, Molgeim 6-7 yd from it, and takes runes from 17 yd
off a Rune of Death, standing on the far side. The brief's stop rules and its "fix every missed mechanic" are off.

**Read.** The study's sections 2 and 5, the window's 30 traces on `9aed8c1b4`, `boss_assembly_of_iron.cpp`.

**The study's figures, checked.**

- Brundir's rune: 32-37 s left in **10** pulls, not 9 (`603_737` was laid as he died), 32-34 yd from the stack. All ten
  phases ran 100 s or longer; no ranged and 0-0.4 melee stood in it. In the other 20 it had 0-8 s left.
- Phases over 100 s: 12, not 10 (three at 100.0-100.4).
- Runes 17-21 yd off a Rune of Death: 29 for 420 s, not 28; ranged 0.1 of ~8 in them, melee 7.1 of ~7.5.
- Also refused for the 25 yd alone: 8 of Molgeim's own runes, 25-31 yd out.
- With his tank in place he already rests 5.5-7.5 yd from the rune (tail to 9.0): 6-7 yd needs no new number, only a way
  to bring him to a rune he isn't at.

**Change** (`src/Ai/Raid/Uld/IronAssembly/`, no shared code):

- `Jobs/IronAssemblyStands.cpp`, `TryGetIronAssemblySoakRune`: the 25 yd limit only while Brundir lives; ≥ 17 yd from
  every Rune of Death, the stand pushed straight away from it to 21; the newest rune that passes, not the nearest. Two
  tests the study doesn't have: the stand ≤ 36 yd from the healers' stack, and a walk only if the rune outlives it three
  times over, so an 8 s rune draws nobody 33 yd. Both ranged and Molgeim's tank read this one answer.
- `Jobs/IronAssemblyTanks.cpp`, `TryGetIronAssemblyRunePullSpot`: over 10 yd from it, he is dragged through the rune (tank
  4 yd past it, until he is within 3), then fought from the usual spot.
- Melee take a rune spot from 18.5 yd off a Rune of Death (21), or they would lose the 17-21 yd ones they have today once
  he steps off the centre. Runes of Death are swept out to 60 yd (40).
- Reader `--runes` with tests; note `ironassembly.rune`, one verdict per caster.

**Review fixes.**

- No pull unless the spot Molgeim is fought from afterwards is on the floor and 18.5 yd from every Rune of Death.
  Replayed as first built, `603_740` at 2:42 pulls him onto a rune 19 yd from a Rune of Death, where his tank then
  holds, so he keeps +50% for up to 29 s; with that spot off the floor, the tank runs between the rune and his
  designed spot.
- Casters refuse a rune (`boss`) with the focus over 28 yd from the stand (Brundir excepted, as before), unless it is
  Molgeim with a bot tank that can pull him. With a player holding him, his tank dead or a player's skull on
  Steelbreaker, they went to Brundir's rune, mostly out of range (Molgeim 29-39 yd).

**Floor.** No new fixed coordinate. A rune's centre is where a council member stood; a stand moved off it, the pull
spot and Molgeim's shifted spot ask `GetMapWaterOrGroundLevel`, as the spread ring does, and off the floor the rune,
the pull or the shift is dropped. Replayed on the 30 pulls, stands reach 36 yd from the anchor and tank spots 26; holes
start at 34. To navprobe if wanted, for `603_740`: stand (1610.6, 125.2), pull (1614.4, 126.6), tank (1601.9, 121.4);
furthest stands (1568.4, 90.8), (1562.5, 97.2), (1560.9, 101.5), tank spots (1571.9, 99.6), (1563.6, 110.6).

**Replay of the rule on the 30 pulls** (positions as traced, so an estimate): a usable rune for 43 s of a 96 s phase, 25 s
under the old rule. The rest: a Rune of Death under 17 yd 36 s, healers out of reach 12, no rune 3, not worth the walk 2.
All ten fresh Brundir runes are taken. With Brundir alive nothing changes.

**Baseline** (`--runes`, 30 pulls, old notes have no verdicts): phase median 94 s, mean 97; in a rune ranged but hunters
24 s, melee 43; Molgeim in one 24 s, within 8.5 yd 30, further off 39; dealer-seconds a pull in a rune within 15.4 yd of a
Rune of Death 25, up to 18.5 yd 83; 3 deaths to it (uld2 2, uld12 1).

**Retunes, each with its back-out.**

- 17 yd (was 21): back to 21 with more than 3 Rune of Death deaths in 30 pulls, or over 35 dealer-seconds inside it.
- 36 yd to the healers: up to 38 if `healers` still costs over 10 s a caster and no dealer dies at a rune; down to 33 if
  one dies there with no healer within 40 yd.
- 3 times the walk: 2 if `late` shows on runes with over 15 s left; 4 if casters reach runes with under 5 s left.
- Pull from 10 yd, until 3: if Molgeim is within 8.5 yd of the rune for under 20 of Brundir's rune's 30+ s, or his tank
  dies on the walk, take the pull out and keep the rest.

**The next window must show** (`--runes` per pull):

- No Molgeim phase over 100 s (12 of 30), median about 85 s (94); median kill 9-10 s under 4:31.
- Fresh Brundir runes: ranged 6+ and melee 5+ of ~7.5 in them, Molgeim 5-8.5 yd off within ~8 s.
- `take` about 40 s a caster; ranged but hunters over 35 s in a rune (24).
- Rune of Death deaths ≤ 3, kills ≥ 28 and clean ≥ 8 of 10 per composition.
- All of it out if kills drop under 8 of 10 in any composition with first deaths in Molgeim's phase.

**Question for after the window.** Should Molgeim's tank pick a spot clear of the Rune of Death too (failure 1), so he
never keeps the +50%? With that spot covered he had the buff 91% of the time, else 13%. Recommended: yes, if his melee
still kills a tank. Not built: it moves the tank over 5 yd, outside proposal 12.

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
