# Razorscale

## Harpoons are GameObject state, not auras

`SPELL_CHAIN_1..4` (49679, 49682, 49683, 49684) **no longer exist anywhere in the core**. Harpoons
fire `SPELL_HARPOON_SHOT_1..4` cast by `NPC_RAZORSCALE_CONTROLLER` out of
`go_razorscale_harpoon::OnGossipHello`. Each Harpoon Fire State (33282) owns one turret (two in
10-man, four in 25-man): every take-off breaks them all, the engineers wait out the 22 s fire aura
62696, then rebuild each as a **new GameObject with a new guid**, and at permanent ground (50%) they
are removed. `OnGossipHello` sets `GO_FLAG_NOT_SELECTABLE` only once the harpoon actually fires, so
readiness is that flag plus `GO_STATE_READY` (`IsReady`), and the guns are looked up anew every
tick. Hits count up with no time window: the 2nd (10-man) / 4th (25-man) grounds her however far apart.
`IsHarpoonFired()` and `HarpoonData::chainSpellId` were removed for testing an aura that could never
be present.

The tank debuff also moved: **Fuse Armor is 64821**, not 64771 (64774 is still the 5-stack `Fused
Armor`). 64771 is gone from the core, so the tank-swap check never fired. Threshold stays at 2 stacks.

Airborne, the raid kills the Dark Rune adds while the harpoon crews (`IsHarpoonCrew`: ranged
dps, never healers) fire the harpoons; the last hit grounds her, and the ground phase, knockdowns included, is the only
damage window. **The main tank is picked by max health, not spec**: `PickMainTank` flags
the living spec tank with the most, skipping anyone at `FUSEARMOR_THRESHOLD`, and runs while nobody
holds the flag and again once the main tank reaches the threshold. A pick is throttled to one per
`MAIN_TANK_PICK_COOLDOWN` (10 s) per bot, held in `RazorscaleState` (set by `NoteMainTankPick`,
read only while she is in progress), so a re-derivation cannot flip it mid-phase. Harpoons need no
such throttle: the spent flag lands in the same call that fires.

With nobody flagged, the pick runs in the tick (`TickRazorscale`) for every
bot on her threat list while she lives; the Fuse Armor swap stays an action. `IsGroundPhaseFor`
reads the phase off a boss already in hand. The harpoon
pick replays `FindNearestGameObject`'s range check per entry over one grid visit in its own
searcher's order (same phase filter, same cells), so it picks what that call would.

## Devouring Flame is 5 yd

The patch is NPC 34188 carrying 64709, a 2 s periodic trigger of 64704 (64733 in 25-man), **whose
damage radius index is 8 = 5.0 yd**. Bots clear `DEVOURING_FLAME_CLEAR_RADIUS` (7 yd) so a step
actually leaves the patch instead of stopping on its edge, and `OnFire` rejects any
destination covered by another one — she drops these every 6–12 s and they stack up. It searches the
grid round the bot out to the destination plus a patch's reach, since `"nearest hostile npcs"` ranks by
distance to the bot. Airborne, the main tank's clear is scaled by `DEVOURING_FLAME_AIRBORNE_TANK_SCALE`
(2.3) so he holds the Dark Rune adds away from the patches; grounded he clears only his own footprint.
The dodge sits at `ACTION_RAID + 4`, above the Sentinel and whirlwind spacing moves, which step 8 yd on
a bearing blind to the fire.

Clearing is only half of it. **The hold lives in a rule, not the action** —
`razorscale avoid devouring flames` is useful only while a patch is live
(`FlameToLeave`), and standing clear is the `razorscale` `Block` rule's job: it
zeroes the generic movers and `avoid aoe` while the spot a melee bot would walk back to is on fire
(`avoid aoe` sits at `ACTION_EMERGENCY`, over every row, and picks its bearing blind to the other
patches). Ranged skip that second half: they never have to close, and holding them would fight the
grounded stack-up. The answer is memoised for the bot's tick, since every generic mover in the queue
asks. `LeaveFlame` tries 9 bearings, straight away then ±π/8 out to ±π/2, against patches
collected once round the bot (`FlamesAround`), not a sweep per candidate; with none clear it
steps straight away anyway, since any step out beats standing in it. The step is measured from where the
bot stands, not from the patch (`MoveAway` and `MoveTo` both step by a distance), so a bot on the
centre needs the whole radius. Both release the moment the tank
drags her clear, so nobody stands out the patch's full life. A permanent veto here is the freeze bug.

**Ranged and healers hold still while she is chained.** Every landing is at
(585.401, −173.543, 391.642), her breath there north. From her descent until she takes off
or stays down, a bot 14.5-25 yd from there and outside the breath cone holds;
any other walks once to the nearest of 17 stands 20 yd out, every 15° from 60°
off her facing round behind her (`StandOffHer`). Inside 13.5 yd (her
reach is 10) the generic `flee` moves a caster off again: that and the false
cone below kept ranged on the 12 yd ring walking 80% of a landing, at half a
standing caster's damage. On permanent ground the stands follow her live spot
and facing while she is within 5 yd of the landing point; once the main tank has
drawn her off, as in most pulls, ranged walk to the stack ring, 12 yd round the
arena centre, each to a slot from its place in the group
(`StackSlot`): on one shared spot a patch once killed 9 of 14.

**No stand or slot, nor the walk to it, touches a patch the dodge would move the
bot out of.** A slot turns up to a quarter turn along the ring for that; with
none clear the bot stays put. The dodge fires on `GetDistance2d`, which
subtracts both combat reaches: ~10 yd from a patch's centre, not 7. So the spot
clears `DEVOURING_FLAME_CLEAR_RADIUS` + both reaches +
`DEVOURING_FLAME_STAND_MARGIN`; short of that the dodge steps the bot off and
the walk takes it straight back, every tick.

**The per-tick lookups go through one scan.** `RazorscaleScan` is the
[per-bot scan](../../engine/raid-mechanics-lessons.md#what-a-strategy-costs-per-raid), stamped with
`WorldTick()` so that her pointer cannot go null between two reads of one bot's tick, held as a
`ManualSetValue<RazorscaleScan*>` in `RaidUlduarValueContext` (`UldValueContext.h`) and registered in
`AiObjectContext::BuildSharedValueContexts`: a value because that is the one per-bot store triggers,
actions and multipliers can all reach. Without it the harpoons alone cost **12 GameObject
sweeps of 200 yd (37 cells) per bot per tick**, and `"nearest hostile npcs"` is a 100 yd sweep plus a LOS
ray per NPC on every read. Its `RazorscaleView` holds her, the patches and Sentinels, the add to kill,
the nearest ready gun and whether the movers are held, each filled on first use. `boss` is
`"find target"`, null until she has the bot on her threat list and once she is dead.

**The patch is safe to gate on the encounter.** 63236 is a trigger-missile (effect 32) into 63308,
which summons NPC 34188 for **22 s**; she is the summoner, so every patch sits in `BossAI::summons`
and both `_JustDied` and `EnterEvadeMode` `DespawnAll()` in the same call that sets the state. No
patch can outlive the encounter flag.

## Targeting is direct, no icons

`razorscale kill target action` puts every bot but the tanks on `TargetToKill`, and `razorscale
targeting` stands the generic pickers down while there is one: the boss whenever she is on the floor,
otherwise Sentinel (whirlwinds the raid) → Watcher (ranged caster) → Guardian. Each bot works it out for
itself, so the pick may not hang on list order, which is per bot: of two Sentinels the lower-health one,
else the lowest guid. A tank takes it only while it hits someone who is no tank, and otherwise keeps the
generic tank pick. That one, and a bot who cannot see its target, must never choose her in the air, so
`AppendRazorscaleTargetExclusions` takes her out of both generic picks while she flies.

While she flies and no add is up, a bot more than `RAZORSCALE_ARENA_LEASH_MARGIN` (25 yd) past the arena
edge (30 yd round (587.54, -175.04)) walks straight back to 10 yd inside it before anything else. The
main tank bot, or under a human main tank a bot assist tank of index 0-2 (`RAZORSCALE_ASSIST_TANK_SLOTS`),
does so from anywhere further out, to be there when the adds come, but waits while a Devouring Flame's
clear radius lies across his way: the flame dodge would send him straight out again.

**Flame Breath** is a grounded-only frontal cone, 75° in `spell_cone` and dodged
as 90° (`FLAME_BREATH_CONE_DEG`) out to 40 yd. The main tank and assist tank 0 hold
the boss and eat it; anyone else in it sidesteps the shortest way out at its
current range. **Chained, she faces east and turns north only to breathe**, 30.8
s after Stun Self (62794): hits at 33.3 s, Wing Buffet at 34, take-off at 38. So
the dodge ignores a chained boss's facing unless she is casting, which leaves
the 2.5 s cast to step out.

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

**Done** at 8 of 10 clean per roster design, met since `3a3e4866c`, with
0-death kills at both raid sizes. Baseline on `9aed8c1b4` (25-man, item level
226, 30 pulls): 30 kills, all clean, median 6:31, 11 deaths (8 ranged or
healers to adds, 2 to Devouring Flame, 1 melee to her), a third landing in 3
pulls. Ranged walked 80% of the first landing at 4.1K damage a second each,
77% of the second's chained part at 3.7K. With the stands, on `9c5770c57`: 30
clean kills, 16 s faster, the slowest 6:45 (9:42), 2 deaths, no third landing,
ranged walking 17% of the first landing at 6.9K.

With melee ignoring a chained boss's facing like ranged, on `f43c5bc90`: 49 of
49 clean, under 1 breath step a pull (18) in the 30.8 s she casts nothing, no
breath hit on a chained melee.

**Open:** melee go 52 s a pull without a hit while she is chained (62), about
half of it for flames, most of the rest closing in again.

## What a trace answers

`tools/botobs/bosses/razorscale.py <trace>`, no probes: `--landings` per
landing, its chained and free part, the share ranged walked and their damage a
second, then ranged and healer deaths by source; `--melee` per Stun Self until
her breath, melee time without a hit and breath steps, then her breath hits on
melee, chained and free; `--phases` air and ground stretches with her health;
`--stack` per ground phase, where the stack walk sent ranged and healers (spots,
and walks ending within 10 yd of a live patch); `--fire` Devouring Flame damage
by role, air and ground; `--deaths` deaths by mechanic and phase. `--summary` is
the landings and the deaths.

## What it costs

`ViewOf` refreshes the boss, `"nearest hostile npcs"` and `"possible targets no los"` at
most once per world tick per bot, so the first reader of a pass, `razorscale avoid devouring flames`, carries
the hostile sweep (~29 µs) in its row. It is the same per-bot object on every call (a
`ManualSetValue` nothing sets). `ReadHostiles` tests the guid's entry before `GetUnit`, safe for the reasons in
[XT-002](xt002.md#what-it-costs), which hold for these entries too.
