# Razorscale

## Harpoons are GameObject state, not auras

`SPELL_CHAIN_1..4` (49679, 49682, 49683, 49684) **no longer exist anywhere in the core**. Harpoons
fire `SPELL_HARPOON_SHOT_1..4` cast by `NPC_RAZORSCALE_CONTROLLER` out of
`go_razorscale_harpoon::OnGossipHello`. Each Harpoon Fire State (33282) owns one turret (two in
10-man, four in 25-man): every take-off breaks them all, the engineers wait out the 22 s fire aura
62696, then rebuild each as a **new GameObject with a new guid**, and at permanent ground (50%) they
are removed. `OnGossipHello` sets `GO_FLAG_NOT_SELECTABLE` only once the harpoon actually fires, so
readiness is that flag plus `GO_STATE_READY` (`IsHarpoonReady`), and the scan re-reads the guids every
tick. Hits count up with no time window: the 2nd (10-man) / 4th (25-man) grounds her however far apart.
`IsHarpoonFired()` and `HarpoonData::chainSpellId` were removed for testing an aura that could never
be present.

The tank debuff also moved: **Fuse Armor is 64821**, not 64771 (64774 is still the 5-stack `Fused
Armor`). 64771 is gone from the core, so the tank-swap check never fired. Threshold stays at 2 stacks.

Airborne, the raid kills the Dark Rune adds while the harpoon crews (`IsRazorscaleHarpoonCrew`: ranged
dps, never healers) fire the harpoons; the last hit grounds her, and the ground phase, knockdowns included, is the only
damage window. **The main tank is picked by max health, not spec**: `AssignRolesBasedOnHealth` flags
the living spec tank with the most, skipping anyone at `FUSEARMOR_THRESHOLD`, and runs while nobody
holds the flag and again once the main tank reaches the threshold. A pick is throttled to one per
`_roleSwapCooldown` (10 s) per bot, held in `RazorscaleInstanceState` (set by `NoteRazorscaleRoleSwap`,
read only while she is in progress), so a re-derivation cannot flip it mid-phase. Harpoons need no
such throttle: the spent flag lands in the same call that fires.

With nobody flagged, the pick runs in the tick (`TickRazorscale`, via `UpdateBossAI()`) for every
bot on her threat list while she lives; the Fuse Armor swap stays an action. `IsGroundPhaseFor`
reads the phase off a boss already in hand for code that must not run `UpdateBossAI()`. The harpoon
pick replays `FindNearestGameObject`'s range check per entry over one grid visit in its own
searcher's order (same phase filter, same cells), so it picks what that call would.

## Devouring Flame is 5 yd, and the skull has one owner

The patch is NPC 34188 carrying 64709, a 2 s periodic trigger of 64704 (64733 in 25-man), **whose
damage radius index is 8 = 5.0 yd**. Bots clear `DEVOURING_FLAME_CLEAR_RADIUS` (7 yd) so a step
actually leaves the patch instead of stopping on its edge, and `DevouringFlameBlocks()` rejects any
destination covered by another one — she drops these every 6–12 s and they stack up. It searches the
grid round the bot out to the destination plus a patch's reach, since `"nearest hostile npcs"` ranks by
distance to the bot. Airborne, the main tank's clear is scaled by `DEVOURING_FLAME_AIRBORNE_TANK_SCALE`
(2.3) so he holds the Dark Rune adds away from the patches; grounded he clears only his own footprint.
The dodge sits at `ACTION_RAID + 4`, above the Sentinel and whirlwind spacing moves, which step 8 yd on
a bearing blind to the fire.

Clearing is only half of it. **The hold lives in a rule, not the action** —
`razorscale avoid devouring flames` is useful only while a patch is live
(`return !Scan().flame.IsEmpty();`), and standing clear is the `razorscale` `Block` rule's job: it
zeroes the generic movers and `avoid aoe` while the spot a melee bot would walk back to is on fire
(`avoid aoe` sits at `ACTION_EMERGENCY`, over every row, and picks its bearing blind to the other
patches). Ranged skip that second half: they never have to close, and holding them would fight the
grounded stack-up. The answer is memoised for the bot's tick, since every generic mover in the queue
asks. `StepClearOfFlames` tries 9 bearings, straight away then ±π/8 out to ±π/2, against patches
collected once round the bot (`CollectDevouringFlames`), not a sweep per candidate; with none clear it
steps straight away anyway, since any step out beats standing in it. The step is measured from where the
bot stands, not from the patch (`MoveAway` and `MoveTo` both step by a distance), so a bot on the
centre needs the whole radius. Both release the moment the tank
drags her clear, so nobody stands out the patch's full life. A permanent veto here is the freeze bug.

**The ranged stack walks to a slot, never onto a patch.** A ranged bot outside the stack circle
(12 yd round the arena centre; at her first landing 18 yd round a point 20 yd off it on Y, so everyone
stands behind her) walks to its own slot on it,
bearing from its place in the group (`GetRazorscaleRangedStackSpot`). Window 5 put all 14 ranged
and healers on one spot, and a patch there killed 9 of them 14 times. The slot turns along the circle,
up to a quarter turn each way, off any patch the
dodge would move the bot out of, at the spot or on the walk; if none is clear the bot stays put. The
dodge fires on `GetDistance2d`, which subtracts both combat reaches: ~10 yd from a patch's centre,
not 7. So the spot clears `DEVOURING_FLAME_CLEAR_RADIUS` + both reaches +
`DEVOURING_FLAME_STAND_MARGIN`; short of that the dodge steps the bot off and the stack walk takes it
straight back, every tick.

**The per-tick lookups go through one scan.** `RazorscaleScan` is the
[per-bot `getMSTime()`-stamped scan](../../engine/raid-mechanics-lessons.md#what-a-strategy-costs-per-raid),
held as a `ManualSetValue<RazorscaleScan*>` in `RaidUlduarValueContext` (`UldValueContext.h`) and
registered in `AiObjectContext::BuildSharedValueContexts`: a value because that is the one per-bot store
triggers, actions and multipliers can all reach. Without it the harpoons alone cost **12 GameObject
sweeps of 200 yd (37 cells) per bot per tick**, and `"nearest hostile npcs"` is a 100 yd sweep plus a LOS
ray per NPC on every read. Its `Boss()` is `"find target"`, null until she has the bot on her threat
list.

**The patch is safe to gate on the encounter.** 63236 is a trigger-missile (effect 32) into 63308,
which summons NPC 34188 for **22 s**; she is the summoner, so every patch sits in `BossAI::summons`
and both `_JustDied` and `EnterEvadeMode` `DespawnAll()` in the same call that sets the state. No
patch can outlive the encounter flag.

`razorscale kill target action` is the **only** thing that sets the skull, driven by one bot
(`IsMechanicTrackerBot`) so the raid does not fight over the icon: the boss whenever she is on the
floor, otherwise Sentinel (whirlwinds the raid) → Watcher (ranged caster) → Guardian. Of two Sentinels
it marks the lower-health one, since list order is per bot and unstable and the skull would flip as
the marking bot moves; the other tiers take the first found. `DpsTargetValue` prefers the RTI target,
so a skull left on an add is the whole raid left on an add. Moon stays on the boss while she is
airborne — it is excluded from every DPS target scan — and is cleared on landing. The main tank bot
sets the Moon, or, under a human main tank, a bot assist tank of index 0-2 (`RAZORSCALE_ASSIST_TANK_SLOTS`).

While she flies, a bot more than `RAZORSCALE_ARENA_LEASH_MARGIN` (25 yd) past the arena edge (30 yd
round (587.54, -175.04)) walks back to 10 yd inside it before anything else.

**Flame Breath** is a grounded-only frontal cone (`FLAME_BREATH_CONE` π/2, out to 40 yd). The main
tank and assist tank 0 hold the boss and eat it; anyone else in it sidesteps the shortest way out at
its current range.

**Flame Buffet** (64016, 64023 in 25-man) comes only at permanent ground, 10 s in and every 8 s after:
each cast gives every raider a stack of +1000 (+1500 in 25-man) Fire damage taken for 60 s, so the stacks
only grow, 7 a minute in. Firebolt, Flame Breath and Devouring Flame are all Fire, so each lands harder
the longer the phase runs. No bot code reacts to it.

No generic strategy commands pets ([action-selection](../../engine/action-selection.md#multiplier-semantics)),
so they keep whatever they last hit: `razorscale pet control action` puts them on the adds
while she flies and on her when she lands, and always reports failure so the tick falls through.

## Test runs

Scenario `uld-razorscale` ([raid test runs](../../systems/raid-test-runs.md)):
a gossip start from the Expedition Commander, the raid dropped at the camp
beside him (585.67, −100.0, 391.6), nothing hostile on the ground within
140 yd. A wipe despawns her and the whole expedition, harpoons included, for
20 s; his gossip coming back is the reset.

**Done** on round 1's stack slots (`3a3e4866c`): kills with 0 deaths on all
three roster designs at 25 (window 7) and at 10 (window 8), then 10 of 10
clean per design under the 8-of-10 rule (windows 54, 67b). Baseline after the
upstream merge (window 106, `891b80df7`): 15 of 15 clean, median 0 deaths,
median kill 6:26 (9:10 on the builds before it).

**Open:**

- The slot pick ignores Flame Breath's cone: 2-5 of the 14 slots fall in it at
  a knockdown, where `razorscale flame breath action` fights the stack walk. No
  death came of it.
- The first-landing stack (`IsRazorscaleAtFirstLanding`, (588, −166)) never
  held in window 5's pulls, so that branch is untested.
- Untested against Flame Buffet: every pull above predates it.

## What a trace answers

`tools/botobs/bosses/razorscale.py <trace>`, no probes: `--phases` air and ground stretches with her
health; `--stack` per ground phase, where the stack walk sent ranged and healers (spots, and walks
ending within 10 yd of a live patch); `--fire` Devouring Flame damage by role, air and ground;
`--deaths` deaths by mechanic and phase.

## What it costs

`GetRazorscaleScan` refreshes the boss, `"nearest hostile npcs"` and `"possible targets no los"` at
most once per ms per bot, so the first reader of a pass, `razorscale avoid devouring flames`, carries
the hostile sweep (~29 µs) in its row. It is the same per-bot object on every call (a
`ManualSetValue` nothing sets), so a helper holds one reference rather than looking the value up per
use. The Devouring Flame and sentinel walks in
`RazorscaleHazards.cpp` test the guid's entry before `GetUnit`, safe for the reasons in
[XT-002](xt002.md#what-it-costs), which hold for these entries too.
