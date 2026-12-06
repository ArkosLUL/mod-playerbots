# Kologarn

**No raid target icons.** Skull means "everyone DPS this" and Moon is the CC channel, so a per-role
split built on them leaks into the generic engine. Targets are picked in code per role, the SWP
Eredar Twins model — which *requires* the `kologarn disable automatic targeting` rule, because
`DpsTargetValue::Calculate` falls back to a smart-target strategy when no icon is set and is
therefore **never null**: `NotDpsTargetActiveTrigger` stays true and `dps assist` retakes the target
on alternating ticks. It zeroes the `DpsAssist`, `TankAssist` and `DebuffOnAttacker` families — the
last is what stops DoTs landing on whatever the bot drifted onto.

| Role | Target |
|---|---|
| Body tank (`kologarn->GetVictim()`) | the body, held in melee |
| Off-tank (the other of MT / AT0) | rubble while any live; else the right arm, but only inside 30 yd taunt range of the body |
| Melee DPS | right arm while it lives, else the body |
| Ranged DPS (`IsRangedDps`, excludes healers) | rubble while any live, else as melee |

Rubble duty is **derived, never stored** — the off-tank is whoever is not holding the body — so it
follows the taunt swap on its own. Its pickup takes the nearest rubble not already on it, sweeping the
loose ones before re-taunting what it holds, else the nearest of any. Triggers and actions both pick
through `GetKologarnDpsTarget`, or they disagree and the bot retargets every tick.

**Nothing engages before the boss does.** Every Kologarn trigger resolves him through
`GetUldUnitByEntry`, a pure `Playerbots.SightDistance` proximity scan — 100 yd, no line of
sight — that answers "is he nearby", never "is he engaged", and `AttackAction::Attack()` has no
out-of-combat guard, so ungated the raid pulled itself from up to 100 yd out. `KologarnEncounterActive`
is `kologarn && kologarn->IsInCombat()`, the VoA `EmalonEncounterActive` shape, and gates the triggers
and the targeting multiplier alike. Only the body counts: arms and rubble are its summons, and
`boss_kologarn` never calls `SetInCombatWithZone`, so it flips exactly when someone engages him. The
targeting rule waits for it too: before the pull the per-role pickers are inert, so silencing the
generic ones would leave trash within 100 yd unfightable. Resolving by entry rather than through
[`find target`](../../engine/pitfalls.md#things-the-bot-cannot-see) is deliberate: a tank parked on the
body never has the arms on its threat list, so the per-role focus split collapses without it.

## Facts that contradict the retail guides

| | |
|---|---|
| Arm respawn | **50s**, not 60 |
| Crunch Armor | **63355** (−20%, 4 stacks, 45s). **64002 (−25%) is never applied here**, so the old cheat checking it was dead code; the swap still counts it only to survive a core change |
| Stone Grip | 62166 / 63981, **1 target**, caster's victim stripped → **the body tank is exempt**. Victims ride the right arm and are instakilled on expiry unless the arm releases them |
| Focused Eyebeam | 3 most distant players via `NonTankTargetSelector`, then **exactly one** at random → one runner, never the tank. Eye lives **10s**, chases at **5.5 yd/s** against a player's 7.0; beam is a **3 yd** AoE |
| Rubble | 8.0 yd/s — **faster than players, so held, not kited**. SmartAI: Rumble 63818 (10) / **Stone Nova 63978 (25, 10 yd, ~5550 + knockback)** |
| Shockwave (63783) | **200 yd**, nothing narrows it |
| Petrifying Breath | fires only when the body's victim is out of melee **and** `SelectNearbyTarget` finds nobody close — any body in melee suppresses it |

That tank exemption from both Grip and Eyebeam is what stops "body tanked at all times" and "run from
the eyebeam" ever conflicting.

Boss at `(1797.15, -24.40, 448.74)`, `o≈π`: **entrance is -X**, arms split along **Y**. The walkway
runs from the Shattered Walkway Door (x 1740.84) to the broken span at x 1782, past which
`boss_kologarn_pit_kill_bunny` instakills inside x 1782–1832 / y -56…8 / z 400–439. West of x 1750
the floor narrows to the door corridor (bots walk y -33…-15), and its south edge runs diagonally from
(1750, -34) to (1760, -48); past the door, stairs drop ~20 yd into
the antechamber, whose trash joins only when a bot walks down. A `MoveTo` to an off-floor point
still paths: out the door, down to the floor below it.

## Mechanics

**Tank swap** at 2 Crunch Armor stacks, incoming tank holding **strictly fewer** — not an absolute
cap, which deadlocks both tanks at 2 and stops swapping for good, since 45s duration against a 14s
Smash timer never lets stacks clear. Equal stacks correctly means hold.

**Rubble** are held **laterally**, toward the dead arm's side, ~18 yd off the raid — never backward:
-X is the eyebeam escape lane. Ranged AoE falls out of the role table plus the engine's `"aoe count"`
thresholds, so no AoE action exists.

**Focused Eyebeam** is a real run, not a teleport, re-stepped each tick: -X toward the entrance, then
along the walkway, then back toward the boss; X never reaches the broken span, so even that last resort
stays out of the pit. Turning that corner matters — the eye outlives the ~5s
of -X runway. Bystanders `FleePosition` off the nearest eye within `ULDUAR_KOLOGARN_EYEBEAM_REACT_RADIUS`
(8 yd); the chased bot runs whatever the range. The eye `MoveChase`s its summoner, so its victim is the
spell target; it can still be closing from past 8 yd, so that lookup sweeps the room. None of it needs
the raid cheat. Each step is cut
where a navmesh ray from the bot leaves the floor (`Map::CheckCollisionAndGetValidCoords`); a failed
or < 3 yd step is skipped. Clamped to the box alone, the box's off-floor corners sent 7 of 21 runs
into the antechamber, every first wave among them, and its trash wiped the raid.

**Petrifying Breath** gets its own `ACTION_EMERGENCY + 1` guard, above the dodges, sending the nearest
tank, then nearest melee, into melee range whenever the body is uncovered. The swap handover is already covered by the
swap action's `Attack`; the case that wipes is the MT dying while the off-tank sits 18 yd out.

**Stone Grip** victims are stunned passengers, so an `Exclusive` rule zeroes their movement — orders
only fight the ride. Freeing them needs no code: DPS already focus the arm.

Healers need nothing boss-specific: `PartyMemberToHeal` does not filter vehicle passengers, so
gripped victims are already picked up. Do **not** reach for `"focus heal targets"` — it is an
*exclusive* filter and would starve the rest of the raid.

Nature resistance is wanted, since Shockwave and Petrifying Breath are both Nature. Only the first
alive hunter raises it, and Aspect of the Wild 49071 is `APPLY_AREA_AURA_RAID` +
`MOD_RESISTANCE_EXCLUSIVE`, so a second adds nothing. Limit: 30 yd radius. The resistance node, its
aspect hold and the fall-from-floor teleport also run between pulls within 159 yd of the walkway box's centre
(`NearKologarn`).

## Not implemented, deliberately

- **Left arm** — dies to incidental cleave. Focusing it doubles rubble spawns and risks a
  both-arms-down Stone Shout window when the two 50s respawn timers drift into phase.
- **Shockwave** — 200 yd hits the platform wherever anyone stands: a healing check, not a dodge.
- **Raid formation** — no mechanic needs it, and fixed offsets on a narrow walkway over an instakill
  pit is where bots fall in.
- **Fall-from-floor teleport kept** — a pathing workaround, not a mechanic: a bot under the walkway
  is in the kill box and dies within a second, so there is no walk-back to attempt.

## Test runs

Scenario `uld-kologarn` ([raid test runs](../../systems/raid-test-runs.md)):
an aggro start, the raid dropped on the walkway at (1758, −24, 448.8), 39 yd
short of him, since he aggroes only inside 30 yd. The antechamber trash
(Hardened Iron Golem, Rune Etched Sentry, Chamber Overseer and its
Displacement Device, Iron Mender, Lightning Charged Iron Dwarf) is despawned:
a raid reaching him has cleared it, and before the eyebeam fix it joined every
pull. The pick needs a hunter (Aspect of the Wild). The first eye wave finds
the raid still stacked at the drop: 8-16 beam hits on bystanders, no death.

**Done** on round 1 (no hard mode, so a kill counts as is): 7 kills with 0
deaths at 25 (window 5) and three with 0 at 10 (window 7), then 10 of 10 clean
per roster design under the 8-of-10 rule. Baseline after the upstream merge
(window 106, `891b80df7`): 15 of 15 clean, median 0 deaths, median kill 2:19.

## What a trace answers

`tools/botobs/bosses/kologarn.py <trace>`, no probes: `--eyebeam` whom each wave chased and whether
the run left the walkway; `--trash` each antechamber pack and the bot it first targeted; `--deaths`
deaths by mechanic, split at the trash joining.

## What it costs

**Target-list sweeps are the fight's cost**: about 13
`"possible targets no los"` reads a bot pass unshared, under one in a fight
that sweeps little, nearly 5% of bot update time (the value recomputes on every
read). All but the rubble actions' sit in trigger checks: nearly every check
opens with `KologarnEncounterActive` and most ask for Kologarn again
(`IsKologarnBodyTankDue` three times), each a `GetUldUnitByEntry`, which share
one read a pass ([shared](README.md#what-it-costs)), while
`GetKologarnNearestRubble` and `GetKologarnLooseRubble` walk the list
themselves.
