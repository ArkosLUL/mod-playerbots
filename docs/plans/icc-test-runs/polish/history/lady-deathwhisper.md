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

## Round 2 (`fbd076c73`)

**Read.** `w128-lady-deathwhisper-25n-job3.md`, `w128-lady-deathwhisper-25h-job4.md`;
all 30 25H traces with `--phases --adds` and scratch scripts (now `--shades`);
snapshot, `ldw.dodge`, move and cast rows around blasts in `631_100`, `631_96`,
`631_110`.

**Deaths.** 25N: 30 kills, 0-6 deaths; fanatic melee 10 (5 pulls), Consecration
6, Vengeful Blast 5; iccn10 (A) 6 deaths, 4 to a never-held fanatic at
1:15-1:21. 25H: 30 wipes, 28-33 deaths; a pull: fanatic melee 10.1 (15.9 on
`e01f91cf8`), Vengeful Blast 4.4, Shadow Cleave 3.4. Phase 2 came at 6-41 s in
16 pulls (3 on `e01f91cf8`). Before the first tank death: fanatic melee 104,
Vengeful Blast 100, Frostbolt Volley 40, Shadow Cleave 40, her melee 25.

**Picked.** Vengeful Blast. Fanatic melee ties it before the first tank death,
but splits into never held (Q1, Q2) and lost (R1's cap in place), so the blast is
the worst failure a fix reaches now.

In 58 of 96 blasts the victim was in a cast-time spell it began after its shade
appeared, 0.8-2.2 s before the blast, the shade 10-17 yd away: Chain Heal 14,
Steady Shot, Lightning Bolt, Arcane Blast, Incinerate, Holy Light, Cyclone, Hex,
Fear. A bot mid-cast runs no triggers (`PlayerbotAI::UpdateAIInternal` yields
while its spell prepares), so the dodge, which would cut the cast
(`IccDeathwhisperDodgeAction::Dodge`), never runs. `631_100` 1:41.95: Ichhas,
13.3 yd from its shade after a dodge leg, starts Chaos Bolt; the shade crosses
12 yd at 1:42.17 and closes at 5.1 yd/s; the next dodge comes at 1:43.15, the
blast at 1:43.24 hits 11 and kills 7.

The other 37: the victim was free and dodging. Each leg ends 16 yd from where
the shade stood and it closes to 12 again; `631_96` 1:49.66, Ichdad backed into
the south wall at y 2150 and the fallback spot walked it past the shade.
`631_96` 1:34.03: a blast-clear leg for another shade's victim kept walking
after Ichdaq's own shade stepped into its path.

**Fix (bug: the victim is meant to outrun its shade).**
`IccLadyDeathwhisperShadeCastMultiplier` (`Family::Spell`, live): a bot a live
shade has as victim gets 0 on a cast-time spell, channels and autorepeat aside
(they don't pin), whose `CalcCastTime` is at least the time the shade needs to
reach the 12 yd dodge trigger at its live run speed (`LdwShadeLeadMs`,
`DeathwhisperHazards.cpp`). The Dominate Mind duty skips and releases a chased
caster (`LdwUpdateCcDuties`). One code path at 10/25 and N/H; a player's casts
are untouched. Reader `--shades` (in `--summary`), tested. Shared code: none.

**Next window should show.** 25H `--shades`: "victim mid-cast" near 0 (58 of 96
now), hold vetoes in every phase 2 pull, blasts well under 6 a phase 2 pull and
Vengeful Blast deaths well under 131; free blasts about 37. 25N stays at least 8
clean per composition, median kill near 1:56, Vengeful Blast deaths at most 5.

**Plan decisions 13 and 14 (Q1, Q2 yes, added after the pick).** Both in the
same change set, every difficulty, with or without a player:

- Door stand (`LdwDoorStand`, `DeathwhisperTanks.cpp`; node `icc lady
  deathwhisper door`, rule `lady deathwhisper door hold`): in phase 1 a bot tank
  whose `TankPick` falls through to her (no loose or held add of its side) walks
  to its side's stand 24 yd in front of the middle door: low (-598.0, 2179.0)
  for the main tank, high (-598.0, 2243.26) for the other, navprobed, since a
  spawn point sees only its own door. While it waits, only the stand, the
  dodges and a battle res move it, and its walk (`LdwDoorWalk`) waits while the
  straight path enters a hazard's dodge trigger, or it undoes the dodge (review
  fix). Needs two bot tanks; phase 2 keeps the old picks.
- Entrance add (`TrackEntranceAdds`): an add whose summon home is the entrance
  spawn (-524.25, 2211.92) belongs to the bot tank nearest it when first seen,
  her tank excluded in phase 2 (`ldw.entrance`); in phase 1 `TankPick` gives it
  to that tank, not the y side. The scan widens from 100 to 120 yd: the spawn is
  111 yd from her, so it was seen about 1.3 s late.
- Misdirection duty (`LdwUpdateMisdirect`, `ldw.md`): for an entrance add no
  tank has held yet, the bot hunter nearest it with Misdirection ready and no
  shade on it targets it (`ldw.target` `entrance`), stops an Auto Shot on
  anything else, casts Misdirection on its tank, then Steady Shots it while the
  proc runs (`IccLadyDeathwhisperRedirectAction::Execute`). 5 s uncast passes
  the duty on. Phase 1 blocks the generic `misdirection on main tank`: on
  `fbd076c73` it fired 4.4 s after the entrance add spawned (`631_100`, Ichhaj
  onto Ichhaa), spending the cooldown on whatever add the hunter shot.
- Reader `--adds`: each wave's tank distances to the nearer door stand, and per
  entrance add its tank, duty, first Misdirection cast and first tank hold;
  tested. Shared code: none (the redirect base class is overridden, not
  changed). Risk: a barrier break while both tanks wait opens phase 2 with them
  about 49 yd from her.

**Next window should show (13, 14).** 25H `--adds`: every wave after the first
spawns with each tank within 3 yd of its stand, unless it still holds adds; the
first tank hold median under 3 s (0-17 s a wave now) and "never held" near 0; each
entrance line shows a duty and a Misdirection by that hunter on its tank within
about 1 s, then held by that tank; non-tank deaths to never-held adds well under
84 (30 pulls, before the first tank death). Her melee at the phase 2 open must
not rise (78 deaths). 25N stays at least 8 clean per composition.

**Previous fix verdict (R1 fanatic cap).** Partial, kept. Up to the first tank
death (78 min of pull against about 103 on `e01f91cf8`): losses to the unit
hitting the add 92 (A 27, B 39, C 26) against 225, a minute 2.2 to 1.2; fanatic
losses 176 against 238, 2.3 to 2.2 a minute; non-tank deaths to lost adds 77 (A
25, B 25, C 27) against 94, 0.9 to 1.0 a minute. `ldw.addcap` holds on 16 bots
in `631_102`. The tank on another target is now most losses. 25N A 9 of 10 on
one build is no regression.
