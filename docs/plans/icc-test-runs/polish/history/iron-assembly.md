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
