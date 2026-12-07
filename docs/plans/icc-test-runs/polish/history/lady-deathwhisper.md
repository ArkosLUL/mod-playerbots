# Polish history: Lady Deathwhisper

Older rounds of [the polish log](../lady-deathwhisper.md), oldest first.

## Round 1 (`e01f91cf8`)

**Read.** `w126-lady-deathwhisper-25n-job3.md`, `w126-lady-deathwhisper-25h-job4.md`;
all 60 traces with scratch scripts (now `--adds`), `postmortem.py --threat 37890`,
`--bot`, `--probes ldw.target` on `631_87`, `631_95`, `631_98`.

**Deaths.** 25N: 30 kills, 0-5 deaths, top Consecration 5 (Dominate Mind) and
fanatic melee 5 (4 pulls, median 0:18). 25H: 30 wipes; fanatic melee
15.9 a pull, Shadow Cleave 5.3, Necrotic Strike 1.5. First deaths 0:13-0:18
(wave 1, entrance or door fanatic on a ranged) or 0:58-1:03 (wave 2).

**Picked.** Fanatic melee. Two causes, split by `--adds` over all 30 25H pulls
before the first tank death: 112 non-tank deaths to adds never held, 94 to adds
a tank held and lost.

- Lost: of 488 tank-to-non-tank switches, the tank was on another target in
  364 (`TankPick` takes the nearest loose add first, `DeathwhisperTargets.cpp`
  `TankPick`, so a taunt is a 3 s loan, then real threat decides), and the new
  victim had the add targeted in 225. `DpsPick` ranks by kill order and health
  only; the generic `ThreatMultiplier` never runs (`AiFactory.cpp` 516 and 585
  only remove `threat`). Example `631_95` wave 2: Ichnaa taunts fan58 at 54.1,
  switches to adh56 at 55.0; `631_87` fan68124 goes Ichlaa to Ichlay (melee) at
  105.1 and back.
- Never held: `631_98` wave 1, tanks at x -585..-592 when the wave lands; the
  entrance fanatic walks in behind the raid, on its y-side tank's list but that
  tank is at the y 2262 door, and kills Ichzal 0:15.6 and Ichzav 0:17.7. `631_95`
  wave 2: tanks on her at x -636..-638; the entrance fanatic kills healer Ichnae
  at 0:58.7. A fix needs tank positions or a new assignment: Q1, Q2.

**Fix (bug: tanks are meant to hold their adds).** A damage dealer skips a Cult or
Deformed Fanatic a tank holds once its threat on it reaches 90% of that tank's,
and takes it back under 80% (`LdwCappedOnAdd`, `DeathwhisperBrake.cpp`; skip in
`DpsPick`), so its pick falls through the tiers, to her at worst, which also
drains the barrier. Area damage holds while such a fanatic within 12 yd of the
bot or its target is at 90% (`IccLadyDeathwhisperBrakeMultiplier`). Adherents
are left out: their melee is 36.7 and they lead the physical kill order. Probe
`ldw.addcap`; reader `--adds` (in `--summary`) and `--brake`. Shared code: none.
Review: from 90% damage aimed at a capped fanatic holds too, so a player's
skull can't bypass the cap; `--brake` ends a hold at the bot's death.

**Next window should show.** 25H `--adds`: fanatic losses well under 238/30 a
pull and few "to the unit hitting it"; non-tank deaths to lost adds under 94;
`--brake` shows `ldw.addcap` holds; barrier drain per wave up. 25N stays 10/10/10
clean. Watch add kill time: a pile-up sooner than 3:26 would count against it.

**Previous fix verdict.** None (round 1).
