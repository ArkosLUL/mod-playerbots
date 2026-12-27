# Pitfalls

Failure modes this codebase has already hit. Most produce **no error**: the bot quietly does nothing. Check this list
before debugging "the trigger doesn't fire".

Vehicles, oscillating movement, reach maths, coordination and per-raid cost are in
[raid-mechanics-lessons.md](raid-mechanics-lessons.md), traps in reading a trace in
[observability.md](../systems/observability.md).

## A solved table outlives the traces it was solved from

- **Coordinates fitted offline are fitted to that day's pulls.** Before shipping, parse the table back out of the source
  and check every row against every trace on disk. A measured limit is pass/fail, never a solver preference it can trade
  away: three of Thorim's shelters ended up 2 yd inside Sif's Blizzard.
- **A tuned constant carries its trace's layout as a premise.** Hodir's `ULDUAR_HODIR_BUFF_WALK` 15 let 53.7% of ranged
  samples reach a stand, and 6.6% once the boss was parked elsewhere: "never walk". When a change moves what a constant
  measures against, re-derive it in the same cycle, and print the availability beside the share it lets through.
- **A navprobe-clean point can still be wrong**: on the mesh is one constraint of several. After a failed hazard check
  re-solve the whole set; nudging one point moves the violation to its neighbour.

## Names fail silently at runtime

Everything is wired by string. A wrong trigger name is skipped, a wrong action logs `A:<name> - UNKNOWN`, and a spell
name that is not the whole 3.3.5 DBC name resolves to id 0. `tools/pblint/pblint.py` catches these; it misses:

- **A node whose condition is never true**, or whose name only a context outside this bot's own stack registers:
  `postmortem.py --coverage` says what each node did on a real pull.
- **A spell granted by `SPELL_AURA_OVERRIDE_SPELLS` (293)**: never in the spellbook, so `"spell id"` gives 0. Cast it by
  id with `checkHasSpell` false (the Blood-Queen's player Vampiric Bite 70946).
- **A strategy no `addStrategies*` call names** never runs (`dps aoe`): only a warning, behind `--warnings`.
- **A strategy that removes its siblings.** In a context built with `supportsSiblings` true (`RaidStrategyContext`,
  `DungeonStrategyContext`, movement, assist, quest, the class factories) `Engine::addStrategy` drops every other
  strategy of that context. pblint sees it inside one `addStrategies` call, not across two. A strategy meant to stack
  goes in a context without siblings (`RaidHealerEngineStrategyContext`).
- **A constructor parameter spelled `ai`**: `ctor-name` and `trigger-interval` match only `AI` and `botAI`.

## A moving bot cannot cast

`CanCastSpell` and `CastSpell` refuse any spell with a cast time while `bot->isMoving()`, and nothing stops the bot for
it, so action priority alone decides between moving and casting. "Healers stop healing" is usually this: a positioning
action that re-aims every tick with a tight arrival (Sapphiron's shelter, 0.35 yd) and returns true.

Fix it with **reach, then hold with hysteresis**: a generous arrival, latch "arrived", `StopMoving()`, and no further
move until the bot drifts well out. Return true only while moving. Don't lower the priority or widen the multiplier's
whitelist: the mechanic must still outrank heals while the bot is exposed.

## A seated bot's first cast hands the tick to the alternative

`CastSpell` stands a seated bot up and returns false, so the node's alternative runs in the same tick. Gate a fallback
on its own precondition (`demon armor` replaced `fel armor` on every pull until `CastDemonArmorAction::isUseful` refused
while Fel Armor is known).

## A bot mid-cast cannot be moved at all

`PointMovementGenerator` launches no spline while `Unit::IsMovementPreventedByCasting()`: true for any
`UNIT_STATE_CASTING` but a channel with `IsActionAllowedChannel`. `MoveTo` still returns `true` and stamps
`LastMovement`, so `IsDuplicateMove` then refuses the retry for `Playerbots.MaxWaitForMove` (5 s). Judge a dodge by
measured displacement, never by accepted moves.

- **A dodge that must not be missed interrupts before it moves**, gated on `IsMovementPreventedByCasting()`:
  `bot->InterruptNonMeleeSpells(true)` ends the cast inside the call. `botAI->RequestSpellInterrupt()` only sets a flag
  for a later update, so this tick's move stays pinned; it is for scripts. Decide it per mechanic: clipping casts for a
  survivable hazard costs more than the hazard.
- **It runs no triggers either**, so a mechanic that punishes an ongoing cast (Mistress' Kiss) needs another bot's tick
  and `RequestSpellInterrupt`. A channel runs triggers but fails `CanCastSpell`, so a caster mid-cast or mid-channel
  never kicks.
- **`CanCastSpell` tests the target's immunity with no caster**: a friend in Divine Shield reads immune to friendly
  spells. Cast without it. It also always refuses a bot's own Challenging Shout or Roar: use
  `EncounterHelpers::CastAreaShout`.
- **`EncounterHelpers::UseNitroBoosts` refuses a bot mid-cast**: a kite stops the cast first.

## An ability lock makes a portal or spell click a silent no-op

`GameObject::Use` on a goober and `Unit::HandleSpellClick` make the user cast untriggered. Bladestorm and Killing Spree
carry `SPELL_AURA_ALLOW_ONLY_ABILITY`, under which `Spell::CheckCast` fails every such cast. Cancel the aura first
(`YoggSaronCancelAbilityLock`).

## The core drops a handler call a client would never send

- **`HandleGameObjectUseOpcode` ignores a locked GO** unless the bot holds its key item, and any GO with
  `GO_FLAG_IN_USE`. For a lock with an instant opening spell call `GameObject::Use` (Razorscale's harpoons); cast one
  with a cast time (Thorim's lever). Unlocked GOs take the packet.
- **`HandleAcceptTradeOpcode` needs the window open and the partner's offer version**
  (`trader->GetTradeData()->GetServerStateIndex()`), else it un-accepts: `TradeStatusAction::AcceptTrade` sends it. Only
  the non-initiator's `HandleBeginTradeOpcode` opens the window, and the initiator's item, gold and accept calls before
  that are dropped, so a bot opens it for bot traders too and `TradeAction` places its offer on
  `TRADE_STATUS_OPEN_WINDOW` (`PlacePendingItems`).
- **`HandleResurrectResponseOpcode` deletes the request** when accepted during the corpse-reclaim delay. `accept
  resurrect` holds until it is over, retried by `resurrect request pending`.

## Movement that silently no-ops

### Paths and floors

- **`MoveTo` does not validate the destination.** With `exact_waypoint = false` an off-mesh point gets a partial path,
  or none and then a **beeline**, and `MoveTo` returns `true` either way; only `normal_only = true` refuses the beeline.
  With `exact_waypoint = true` it skips the probe and lays a straight-line spline, through floors too. So a missing
  `nopath` proves nothing and `ok` only says a command was issued: a forced walk that matters wants a progress latch
  (`YoggSaronWalkMakingProgress`).
- **Ring geometry (`center + r·cos θ`) makes off-mesh points.** Use `FleePosition` where 5 yd is enough, else the boss
  floor's Z, not `bot->GetPositionZ()` (under a raised floor that drops the bot through it), and with `normal_only`
  shrink the radius until the path succeeds.
- **On a map with no `.mmtile` files** every routed move beelines, or is refused with `normal_only`. Its path type is
  `0x11` (`NORMAL | NOT_USING_PATH`), as for anything flying or swimming, so test path types with a mask, never `==`. A
  map with neither vmaps nor `.map` surface (Eye of Eternity) answers height 0.0.
- **A gameobject floor or a transport deck has no navmesh** (ToC's arena GO 195527, the Lich King's platform, the
  gunships). A routed move goes to whatever mesh lies around or below it: pass `exact_waypoint = true` with the floor's
  own Z and judge the walk by distance moved. That needs the bot to be the ship's passenger: in the air between two
  ships the core puts the end of any `MoveTo` on the ground below, exact or not, and only `JumpTo` keeps its Z. On a deck `FindNearestPositionClearOfHazards` refuses every candidate, so
  a dodge sweeps its own points in transport-local coordinates (`Transport::CalculatePassengerOffset`, [Gunship
  Battle](../raids/icecrown-citadel/icecrown-gunship-battle.md)).
- **A floor check clips a point back to a gameobject's edge.** `EncounterHelpers::ValidateFloorPoint` raycasts from the
  bot through the **dynamic** tree too, so a point behind a solid object comes back at its near edge with no verdict
  (Hodir's Toasty Fire, GO 194300). Nothing collides a walking bot with a gameobject: on or past a prop use
  `ValidateStaticFloorPoint`. That one returns true on `PATHFIND_INCOMPLETE` with the raycast's last point, possibly the
  bot's own feet, so a flee needs a minimum-progress check ([Mimiron](../raids/ulduar/mimiron.md#the-bearing-fan)). From
  inside a solid object every ray can hit it ([Freya's Nature
  Bomb](../raids/ulduar/freya.md#spreading-hazards-natures-fury-sunbeam-nature-bomb)).
- **A floor check passes an off-mesh point for a player.** `PathGenerator` treats a player as able to fly, so with no
  poly within 3 yd across and 50 yd up or down, `Map::CheckCollisionAndGetValidCoords` settles Z on whatever ground lies
  below, or on terrain above an underground room, and returns true. `FindNearestPositionClearOfHazards` accepts it too.
  Compare the settled Z with the floor's; for the sweep, in an accept callback ([Vezax](../raids/ulduar/vezax.md)).
- **`NAV_MAGMA` is in the player path filter**: a point on lava is reachable. Don't discard a hand-measured one for it
  (Obsidian Sanctum's pull-drag corner).
- **Bots do not path like players.** `CreateFilter`'s `MOD_PLAYERBOTS` branch gives them no `NAV_GROUND_STEEP` and a 20x
  cost on water, so a shallow stream over a sloped bed can wall off bots alone. `navprobe` uses the human filter; `--nav
  0x09` comes close, without the cost. To settle it, run `.mmap path` with the bot selected.
- **This fork names mmap files with a 3-digit map id** (`MMapMgr.h`), not upstream's `%04i`. The generator writes a tile
  name as (map, tileY, tileX) while `MMapMgr.cpp` parses (map, x, y).

### Probing offline: `navprobe`

It answers floor and sight per map and point, without a pull; its source, README and usage are in the **core fork**,
`src/tools/navprobe`. Prebuilt in `acore/ac-wotlk-build:master`; if that build lacks a flag the source has, rebuild the
`ac-navprobe` service, capped like a worldserver build. From Git Bash with `MSYS_NO_PATHCONV=1`:

`docker run --rm -v azerothcore-wotlk-pb_ac-client-data:/d:ro --entrypoint /azerothcore/env/dist/bin/navprobe
acore/ac-wotlk-build:master --map 649 --data /d ring X Y Z RADIUS 16`

- **Read the settled Z** (`UpdateAllowedPositionZ`, `settledZ`), never the "N/N on mesh" line: a point can be near a
  poly and still settle off the floor.
- **Floor is not sight**: check both, `ring ... --los-from X Y Z` or `los`. Batch rays through stdin, since loading the
  vmap tree dominates, and keep stderr apart: its tally shifts the verdicts under `2>&1`. For a whole room loop `point`
  in one container.
- **`los` lifts both ends by 2.03 yd itself**: a z with the eye height in it counts it twice. For real heights use `--collision 0`
  and put them into z: players are 1.2 yd (gnome) to 2.6 (tauren) tall, and a ledge hides the short ones.
- **A gameobject counts only where placed** (`--gameobject`): display id and `size` from `gameobject_template` (a
  destructible's other states from `DestructibleModelData.dbc`), the rest from its `gameobject` row. Leave out objects
  with no collision in game (destroyed, an open door). On a map without vmaps every ray reads clear (`coverage` says
  so).
- **Judge a stand by its neighbourhood and every point it serves**: sight flips within a yard of an edge and a bot parks
  within 0.75 yd, so probe a 3x3 grid at 1 yd, and the tank spots as well as the boss.
- **A transport's heading at a stop** can be derived: spline from `TaxiPathNode.dbc`, orientation atan2(next -
  previous) + pi, cannon and door sides from the creature rows on the transport's `mapID`.

### Whether an order is accepted

- **A walk refuses only a lower priority, and only while the bot moves; a hold refuses anything not strictly above it**
  (`MovementAction::CanOverrideMovement`). At equal priority the newest move wins. `ACTION_*` relevance decides which
  action runs, not whether its `MoveTo` is accepted, so a dodge below the walk in flight is dropped silently.
  - Emergency dodges want `MOVEMENT_FORCED`. Two of those in one encounter overwrite each other, and the one that fires
    more often wins: Mimiron's fire dodge cancelled Shock Blast escapes under way. Stand the frequent one down, in its
    trigger or a multiplier, while a lethal one is live.
  - The booking outlives the action that made it. Drop it on a role change, and let a walk that must land within a
    second drop one it didn't make.
  - A refusal hides behind `MoveTo`'s `bool`: a dodge that logs why it gave up must count what `TryMoveTo` returns, or a
    refused bot reads as "no clear bearing".
  - A re-planned dodge replaces its own legs the same way: latch the goal
    ([oscillation](raid-mechanics-lessons.md#movement-that-oscillates)).
  - An encounter rule's `Exclusive` holds movement only; holding a cast or an item needs a multiplier.
- **A registered POINT generator does not mean the unit moves.** Under `UNIT_STATE_NOT_MOVE` (root, stun) no spline
  launches and `MoveTo` still reports success: `postmortem.py --stalls`.
- **`IsDuplicateMove` is no anti-oscillation guard**: it needs the request within 0.01 yd of the last, so a caller
  passing `bot->GetPositionZ()` on a slope never matches. A small re-aim is swallowed elsewhere: while the new point
  lies within 10% of its distance of the cached path's end, a routed `MoveTo` keeps the old path and its end.
- **A walk stopped short is never re-issued**: an exact repeat is refused for `MaxWaitForMove` whether or not the bot
  moves. Items ([some](../systems/consumables-and-burst.md)), Disengage and Killing Spree stop walks. Clear `last
  movement` once the bot has stood still a beat (`ReleaseStalledWalk`, 500 ms), and stamp the issue only when `MoveTo`
  accepts it. On a bot still moving, `Duplicate` means it is already on its way.
- **`Unit::SetSpeed(type, rate)` sets the rate outright**: a per-tick "reset to 1.0" cancels Sprint and Nitro Boosts.
- **`UpdatePosition` on a moving creature doesn't stop its spline**: it walks on from the old point.

### Dodges and spreads

- **`FleePosition` moves at most `Playerbots.FleeDistance`** (5 yd), so a bot centred on a 10 yd blast eats it while the
  action returns `true`. It reads one hazard, offers melee only angles across or at the target, blacklists the reverse
  of a recent flee for 5 s, and refuses within 1 s of any other flee. For anything wider than 5 yd or arriving in
  numbers use `EncounterHelpers::FindNearestPositionClearOfHazards`.
- **`MoveAway(target, distance)` steps `distance` from the bot**, not out to `distance` from the target.
- **A dodge must clear more than its trigger radius.** `FindNearestPositionClearOfHazards` returns the first clear spot,
  so a bot on the rim steps 2 yd and the next spawn re-fires the node forever. Size the clearance a few yards past the
  trigger, with the tight value as fallback. Within a ring it takes the first bearing from angle 0 unless `preferNear`
  ranks them.
- **It tests the destination only.** Pass an accept callback that tests the segment (`SegmentCrossesCircle`) and a
  ladder of attempts whose last ones allow a crossing: crossing a line beats standing in one (Marrowgar's Coldflame).
  Stand walks have the same blind spot.
- **It returns (0, 0) when nothing inside `maxRadius` is clear, and with an empty hazard list**: test for it.
- **A sweep that moves for the sake of moving needs a travel floor.** At a wall the pulled-back probe is the bot's own
  spot and wins the ring (Hodir's Biting Cold): pass an `accept` that rejects spots under the travel needed.
- **A warning band is a permanent dodge once the field carries enough marks.** Padding buys reaction time per mark and
  costs coverage per volley. A hull that owes the raid a firing position dodges on the strict circle and steps where it
  can still fire. That holds against short-lived marks only, not a patch that burns 30 s (Mimiron's Inferno).
- **A gather is a damage amplifier when the AoE is wider than the camp, and the spread that fixes it can cost more.**
  Compare the two radii before writing a gather. Victims per blast is a step function of spacing: a spread is sized past
  the AoE radius or buys nothing. Freya's 16 yd slots against Detonate halved melee damage and wiped earlier than any
  camp; Detonate was 5-16% of the damage taken. Weigh the AoE against everything else that kills.

### Reaching a target

- **`ReachTargetAction` (`reach melee`, `reach spell`) is the only generic way a bot closes on a target**; a cast out of
  range fails without asking for movement. Zeroing it holds a formation, but strands everyone whose slot is out of
  reach. Exempt at least the heal and resurrect reaches (the Reach family holds those too: block `reach melee` and
  `reach spell` by name). A veto by `dynamic_cast<CastReachTargetSpellAction*>` misses `ReachMeleeAction`. And the node
  that replaces the chase must really move the bot ([yogg-saron.md](../raids/ulduar/yogg-saron.md#movement-guards)).
- **`ReachCombatTo`** paths to the boss's origin and fails on any path type outside `NORMAL|INCOMPLETE|SHORTCUT`: on a
  large model that origin can be off-mesh, and the bot just stands there. It measures against a point up to 3 yd ahead
  of the boss while its trigger measures the boss, so with a moving boss the trigger can fire and the action decline
  forever. A leg of 6 yd or more stops half way, on top of whatever stands there.
- **`MoveNear` onto a `WorldObject` caps the distance at the follow range** (1.5 yd): a wider spread wants the
  coordinate overload. `MoveNear` or `MoveInside` with distance 0 stacks everyone on one point.
- **`MoveTo(object, distance)` stops `distance` past both objects' sizes**, and the server's use test
  (`HandleGameObjectUseOpcode`) is a sphere of `GetInteractionDistance()` plus both sizes, while
  `GameObject::IsAtInteractDistance` tests the display's box. A bot that stops short or gates on the box stands between
  them for good (Sartharion's portals): walk onto the object (`distance` 0) and gate the use on the server's test.

### Gates, claims and holds

- **An open encounter gate is not a scope, and a multiplier pushed straight into `InitMultipliers` has none**: it runs
  against every action of every bot on the map. Neither a config read (`IsMimironHardModeActive`) nor a live-boss guid
  lookup (`InstanceScript::GetCreature` answers from anywhere on the map) limits it to the fight. Gate on the boss being
  **in combat**, and pair a guid lookup with a room screen (`IsNearMimironRoom`).
- **A pass-through gate is never live**: an always-live placeholder lets any firing trigger rename the trace.
- **A claim "this one is mine to kill" needs a liveness test, or it shields the target.** Gate it on the holder still
  having a shot, not on it holding aggro (Flame Leviathan's `HeldByAnotherPost` and its guns' dead band).
- **A conjunctive gate can be dead code for a dozen pulls** (Freya's "3+ lashers within 8 yd and none above 20%" held
  once in six): compare its firing count with the chances it had.
- **A position band under an `Exclusive` rule can leave a bot with no mover** (the gunship's "in flight" band covered a
  bot on an edge). Classify by a midpoint; keep strict bounds for destinations.
- **Two duty holds on one bot leave it doing nothing**: two `OwnMovement` rules pass only the movers in both lists.
  Settle one precedence inside the duty predicates (the Blood-Queen: bite, Swarming Shadows, Pact), or let one duty keep
  the other's stand.

## Things the bot cannot see

- **`"find target"` walks only the bot's own threat list** and needs the exact `creature_template.name`, so it fails for
  a bot that has attacked nothing, a CC'd one, or one parked on another boss. Use it only where the script runs
  `DoZoneInCombat` ([VX-001](../raids/ulduar/mimiron.md#raid-nodes-resolve-bosses-by-entry-not-by-threat)). A boss the
  instance script tracks resolves at any range through `InstanceScript::GetCreature`; otherwise read by entry with a
  raid-owned helper such as `GetUldUnitByEntry` (`Raid/Uld/Shared/UldTargets.h`). It stops at `SightDistance` (100 yd):
  never reset shared state on "no boss" from it.
- **It reads `"possible targets"`, which drops `UNIT_FLAG_NOT_SELECTABLE` units** (`AttackersValue::IsPossibleTarget`):
  a submerged or phased-out boss is gone from it and from `"attackers"`. Resolve it by guid slot or grid search, and
  non-selectable stalkers through `"nearest npcs"`. The inverse: Freya's root creatures are selectable, so a bot kills
  its own root.
- **A phased bot still resolves a creature by guid**: `Map::GetCreature` skips the phase test. A grid search in another
  phase runs from a creature that shares it (Valithria's combat trigger).
- **A phased bot's grid search empties a memo shared across bots** (`RaidOpener`): keep a bot that cannot see the boss
  out of it (`OpenerHoldMultiplier` in `OSRaidWideDefinition.cpp`).
- **`AvoidAoeAction` sees only three things**: a dynobject aura, a damaging trap GameObject, or a non-selectable trigger
  NPC whose periodic-trigger aura casts school damage. Anything else (Anub'rekhan's Impale, the Horsemen's Void Zone)
  needs pre-emptive spread. It moves by `FleePosition`, so an encounter with its own mover for that hazard vetoes it.
  Two defects, left alone because it runs everywhere: `AvoidUnitWithDamageAura` returns false after it moved the bot, so
  it takes the movement and hands the tick on; and its rate limiter is dead (`lastMoveTimer` is set only when the bot
  announces the dodge).
- **A `NullCreatureAI` unit stays out of combat, so out of `"attackers"`, until something hits it.** `dps assist` swaps
  a bot off it unless the encounter vetoes that, and on a critter `drop target` clears an `Attack()` 0.2 s later unless
  blocked (Anub'arak's spheres, ICC's Kinetic Bombs). Such a unit is the one safe out-of-combat `Attack()` pick.
- **Out of line of sight is an invalid target**: `drop target` then sends the bot to the non-combat engine, where
  `follow` walks it to its master. Test a fixed slot's sight of its focus, not only its floor.
- **A targetless gap drops the bot to the non-combat engine too**
  ([action-selection.md](action-selection.md#multiplier-semantics)): where a boss submerges, zero `follow` for the whole
  engagement.
- **`AttackersValue` is threat-based**: distance never removes a target, so an untouchable boss 138 yd away stays one.
- **No mage counterspells its own current target**: `... on enemy healer` (`EnemyHealerTargetValue`) skips it.
- **No mage Polymorphs the `rti cc` mark in a raid**: `HasCcTargetTrigger` reads it only outside raids.
- **`DisperseDistanceValue` defaults to -1**, so `CombatFormationMoveAction` is inert unless a strategy sets it. Set, it
  moves the bot and still **returns false**, so it never shows as a verdict
  ([Mimiron](../raids/ulduar/mimiron.md#disperse-distance)).
- **`CommandPetAttack(botAI, …)` reaches one guardian** (`GetGuardianPet()`, never a shaman's wolves) and dereferences
  `GetCharmInfo()` unchecked. For all of them walk `m_Controlled`, or use the `CommandPetAttack(Creature*, …)` overload
  and `CallBackPets`; one without `CharmInfo` (Army of the Dead, Mirror Image) takes a `MotionMaster` order.
- **A drunk potion bars every other potion until combat ends, with no cooldown to see**: test
  `Player::GetLastPotionId()` before picking one.

## Detection that never fires

- **An instant or triggered cast never shows as `UNIT_STATE_CASTING`** (Noth's Blink), and an instance script can do the
  damage with no cast at all (Heigan's floor). Read a cast with a cast time, the resulting aura, or a timer model
  anchored on a phase edge.
- **Positional phase checks false-positive at the pull** (Heigan spawns on his platform). Prefer a state:
  `REACT_PASSIVE`, `UNIT_FLAG_NOT_SELECTABLE`, `UNIT_FLAG_DISABLE_MOVE`.
- **`isMoving()` is a sample**: "he stood still" needs a position drift test as well.
- **Gravity and fly flags are a phase signal only under `CREATURE_FLAG_EXTRA_NO_MOVE_FLAGS_UPDATE` (0x200)** (the
  Blood-Queen); otherwise the core rewrites them from height.
- **`GetData` is a completion flag as often as a live signal** (Vezax's is set after the Animus dies). Prefer a boss's
  empower aura: it also says which thing is active.
- **`Creature::GetEntry` is the normal entry on every difficulty**, so a `difficulty_entry_*` id never matches. The
  template, `unit_flags` included, is the difficulty row's: a flag set on the base entry alone is missing on the others.
- **`UNITHOOK_ON_UNIT_ENTER_COMBAT` fires once per engage, with the first target only**: a hook that wants a player
  misses a pull a pet opens.
- **A call site is not proof of its effect.** `SetInCombatWithZone()` never puts a friendly creature in combat
  (`CombatManager::CanBeginCombat`), so a gate on `sara->IsInCombat()` opened 24 s late. Follow the call to the guard
  that can make it a no-op.
- **An area aura never lands on its source**: read it on a target.
- **A paladin aura can be on with no effects** (a local patch in `Aura::UpdateTargetMap` strips the weaker copy), so
  `PlayerbotAI::HasAura(name, …)`, which walks effects, misses it. Use `unit->HasAura(spellId, casterGuid)`.
- **A boss cast's slot is not always `CURRENT_GENERIC_SPELL`**: channels and self-channelled spells sit in
  `CURRENT_CHANNELED_SPELL`. Use `FindCurrentSpellBySpellId`
  ([Hodir](../raids/ulduar/hodir.md#the-flash-freeze-window-is-the-nine-second-cast-and-the-shelter-exists-for-five)).
- **`Unit::IsImmunedToDamage(mask)` wants one aura covering the whole mask**: Ice Block is two, so test each school.
- **Scheduled events outlive their cause** (Freya's empower events run on after the Elder dies): key a reaction off the
  hazard's world object.
- **A spell listener sees every cast on the server**: test the caster entry or a constant id before any lookup. A
  trigger-missile child has its caster as unit target, so a filter on a player target never sees it (Malleable Goo).
- **`OnCreatureUpdate` runs for corpses too**, so "boss not in combat" also holds after a kill.
- **`TricksOfTheTradeTargetValue` picks the hardest-hitting melee at the pull, still open.** Its opener branch keys on
  `"combat start time"`, set only under `wait for attack`, so 0 in raids: the tank gets Tricks only within 20 yd and
  while it holds no threat or the rogue has over half of it. Encounters suppress the node or veto it off a non-tank
  (Vezax, Sindragosa).
- **No bot has a threat brake**: `ThreatStrategy` is never added. An encounter that needs one writes its own multiplier
  on `GetThreatMgr().GetThreat()`; `ThreatValue` is a `uint8` percentage that wraps past 255%.

### Spell ids and difficulty

Ids differ by difficulty and not uniformly, some spells having no rows at all, so a clean lookup on one twin proves
nothing about the other. Match every id (`NaxxSpellIds::HasAnyAura(unit, {…})`) or remap with
`sSpellMgr->GetSpellIdForDifficulty`, boss casts included: on the 10-man id `FindCurrentSpellBySpellId` never matches.

- **Two sources**: the core overlays the world DB's `spelldifficulty_dbc` on the client's `SpellDifficulty.dbc`, so
  either alone can read a remap as "none". `pblint.py --spell-difficulty --warnings` reads both, once per row and raid
  directory. It counts only remaps in the first argument of a `GetSpellIdForDifficulty` call, so remap where the
  constant is named; `// pblint: spell-difficulty-ok` exempts a line.
- **Ask the map for the difficulty, not the player** (`Player::GetRaidDifficulty` is the group's setting, unchanged in a
  raid with no heroic mode): `IsRaid25Man` / `GetRaidMapDifficulty` in `src/Util/RaidDifficulty.h`, for raid sizes too.
  pblint's `raid-difficulty` checks raid and dungeon code.
- **Any member id resolves its row**, not only the 10-man base. An empty heroic column falls back to the normal id of
  the same size, which is not a missed remap.
- **Spell hooks see the remapped id**: a listener on the base id misses a heroic cast.

## Before the pull, and out of combat

- **`Unit::Attack()` strips the attacker's own `SPELL_AURA_MOD_UNATTACKABLE` auras**, with whatever else the spell
  gives, and a stunned bot still runs its engine: block every attack order while a bot carries one (Sindragosa's ice
  block).
- **`AttackStop()` drops the victim and the swing, nothing else**: interrupt `CURRENT_AUTOREPEAT_SPELL` for Auto Shot or
  a wand, and clear `context->GetValue<Unit*>("current target")`, which the rotation and `ReachTargetAction` go by. A
  multiplier that blocks re-acquiring can't undo a target the bot already has.
- **Eating and drinking blind the bot** for up to 20 s, dodges included: veto `drink` and `eat` wherever a hazard
  outlives combat (Mimiron's `mimiron drink guard`). The action is `eat`; `food` is the strategy.
- **A same-map `Player::TeleportTo` calls `CombatStop()`**: rescue with `NearTeleportTo` (it returns `void`). Off a
  transport pass `removeTransport = true`; both also exit the bot's vehicle unless told not to.
- **A position-keyed unstuck is a hidden cheat wherever legit movement trips it.** Check every place the script
  teleports players first (the Lich King's Frostmourne), and test only below the floor: a Z band fires on every jump and
  knockback.
- **A direct `Attack()` has no out-of-combat guard** and reaches 100 yd: every branch of its resolver needs an in-combat
  unit, or the raid pulls itself ([kologarn.md](../raids/ulduar/kologarn.md)). A scripted mock fight passes that test:
  gate on the boss's combat ([thorim.md](../raids/ulduar/thorim.md#the-arena-adds-and-what-to-kill-first)).
- **A creature's aggro radius is its detection range plus 1 yd per level it is above the player**: most raid bosses pull
  at 23 yd.
- **`SelectNearestTarget` isn't the nearest**: among everyone within the tank's distance plus both reaches it takes grid
  order. A forced `StartAttack` opens on the tank only when nobody else stands that close (Gormok).
- **A gate on `boss->IsInCombat()` leaves the strategy inert through the approach and the pull itself**: generic
  behaviour picks targets first and the boss's rules inherit them.
- **`IsInCombat()` isn't "fighting something"**: a ref to a non-selectable hostile lasts until it despawns, and a heal
  or buff copies the target's refs to the caster. Count refs to a live unit the bot could attack
  (`CombatManager::GetPvECombatRefs`).
- **A rider's combat state is not the encounter's**: a passenger that drives away drops combat, and `follow` takes the
  wheel. Read the boss's combat first, the rider's as fallback.
- **A boss found by a wide grid search is found long before the pull**: per-instance state stamped on first sight starts
  its clock at zone-in. Re-anchor on the boss's combat edge.
- **A druid tank loses bear form out of combat**, or in combat with no target: druid non-combat nodes carry `caster
  form` as a prerequisite, `CheckMountStateAction` drops the form even where the mount cannot succeed, and `bear form`
  is combat-only. Suppress `CastCasterFormAction` for **tanks only**; a cat needs caster form for Rebirth.

## Upstream merges

- **PR #2592 inverted a name**: `IsRealPlayer` meant "is a selfbot" and now means "is a plain player with no bot AI".
  The old member is now the free `IsSelfBot(player)`, `HasRealPlayerMaster()` is `HasGameClientMaster()`, and
  `HasActivePlayerMaster()` is `IsRealPlayer(master)`.
- **The raid registration sites are pure lists** (`RaidStrategyContext.h`, `BuildSharedActionContexts.cpp`,
  `BuildSharedTriggerContexts.cpp`, `InstanceStrategyByMap()`, the `AddSC_*` calls in `AddPlayerbotsScripts()`): a merge
  that drops a side unregisters raid code and compiles. A kept call whose definition was renamed fails only at the
  worldserver link, past pb-check.
- **`rerere` must not be trusted** on a merge that spans a refactor.
- **Fork-only `ai_playerbot_texts` rows take ids from 30001 up**: upstream numbers upward from its last id, and a
  duplicate key stops the worldserver. Texts load by name, so moving an id is safe.
- **A core merge's SQL half does not apply itself**: the worldserver image sets `AC_UPDATES_ENABLE_DATABASES=0`. Rebuild
  and run `ac-db-import` from the merged checkout, restart, and check `acore_world.updates` holds the newest file. Until
  then a script moved to a new `ScriptName` silently keeps its old AI.
- **PR #2854 renamed every key `AiPlayerbot.X` to `Playerbots.X` with no fallback** (env `AC_PLAYERBOTS_*`): an old one
  is ignored without an error. The part after the prefix kept its spelling, so don't recase a key with its member.
- **PR #2836 renamed class strategies** (`tank` to `prot`, paladin `dps`/`heal` to `ret`/`holy`, priest `heal`/`dps` to
  `disc`/`shadow`). `+`, `-` and `~` accept the old names; `HasStrategy` doesn't.
- **Both sides appending a parameter to one signature compiles wrong, not broken** (`StatsCollector`): check every
  caller, not just the conflicted ones.
- **`IsSummonedBy` cannot set a summon's despawn type**: the core re-applies the duration's type after it returns. Core
  `f4763cc9e` needs `4d4ae4f95`, which defers it a tick; without it Flame Leviathan loses his ward adds.
- **A table copied from a core boss script goes stale silently** (Onyxia's `BREATH_LANES`): when a core merge touches a
  `boss_*.cpp`, grep the fork for its ids and coordinates.

### Local divergences a merge must re-apply

Taking upstream's side on any of these compiles.

- **`GenericRogueStrategy` is parented to `MeleeCombatStrategy`**, the only source of `"enemy out of melee"` → `reach
  melee`. Under upstream's `CombatStrategy` every rogue stands still whenever Sprint is on cooldown. Never reported
  upstream ([rogue.md](../classes/rogue.md)).
- **`tricks of the trade` is at `ACTION_HIGH + 6.5f`**, not upstream's 26.0, to break a tie with `use best main hand
  poison`.
- **`fear ward on main tank` is at `ACTION_HIGH + 0.7f`**, not upstream's 23.0: below the whole Discipline ladder.
- **CI builds with `-Werror`** on clang 18, g++ 13, Ubuntu 26.04's g++, Apple clang and MSVC `-WX`. `pb-check` runs the
  first two; the others stay unchecked here.
- **`GatherStrategyTargetExclusions` keeps the fork's `candidates` argument** and every caller passes the list it will
  filter: with upstream's empty list Yogg-Saron's Guardian exclusion disappears.
- **Set pieces count via `SetReplacedItem`**, and a bonus with no plain stats falls back to `ItemSet.BonusWeight`, not
  upstream's flat 10% a piece ([itemization.md](../systems/itemization.md#set-bonuses)).
- **`AttackersValue::IsPossibleTarget` has upstream's `IsInCombatWith(bot)` gate**, so helpers on `"possible targets"`
  find a mob slightly before the pull: `nullptr` is no test for "not engaged yet".
- **`shipPassenger` in `PlayerbotAI::UpdateAI` holds only on maps that are not `Instanceable()`.** Without it a bot
  that rocket-jumps to the other gunship stays a passenger of the one it left, and the enemy captain ignores it.
  With it, the ship check stops a jumping bot in the air over the other hull unless
  `LastMovement.lastTransportEntry` names the ship it is on
  ([icecrown-gunship-battle.md](../raids/icecrown-citadel/icecrown-gunship-battle.md)).

## State does not cross objects

State shared between bots goes in a `RaidInstanceState` ([raids/README.md](../raids/README.md#per-instance-state)).

- **A trigger built on the stack to reuse its test is a fresh instance every call**: state it keeps in members reads
  empty there.
- **Bots back-date one event off a cast bar a few ms apart**: compare such timestamps signed, or an earlier one wraps
  `getMSTimeDiff` and reads as a new event.
- **A handout standing in for looting has to consume its source**, or `StoreNewItem` off a corpse gives a fresh item
  each time: take it off the corpse's own `loot` and claim the corpse per instance (`TakeMimironCore`).
- **An AI value set by one encounter is still set in the next one.** An encounter that writes a shared value (`disperse
  distance`) owes a reset (`MimironResetEncounterStateAction`). Proof of a leak: it acts within the first second of a
  pull. `rti` and `rti cc` are even saved to the DB: restore `skull` or `moon` through an ungated node, since the gate
  can close first.
- **A latch cleared only in its action's closing branch never clears** when the trigger stops firing first: reset it on
  an idle gap, or where the close is observed.

A boss's timers cannot be read off an AI class that is file-local to its `.cpp`, nor off a `TaskScheduler` script: model
them ([raids/README.md](../raids/README.md#boss-helpers)).

## A targeting mark never clears inside a pull

`prioritized targets`, written by `AttackMyTargetAction` and `AttackRtiTargetAction`, is cleared by
`PlayerbotAI::Reset`, `follow`, a reviving summon and death, **never by leaving combat**. While set it beats every smart
strategy (`FindTargetStrategy::IsHighPriority`), as the skull does, which `DpsTargetValue::Calculate` returns first.

- **An encounter with an untargetable phase must clear it itself** (`ThorimClearStaleMarks`), or the bot is held on a
  dead or wrong target.
- **It outlives the pull**: tanks run `tank assist` out of combat too, so one still carrying the order walks onto the
  idle boss and pulls it. A Soulstone skips the reviving summon, hence the clear in the just-died block of
  `PlayerbotAI::DoNextAction`.
- **A skull is not proof of a player, and alone it does nothing**: `mark rti` (off by default) lets bots place it, and
  no generic strategy runs `attack rti target`.

## Role and index traps

- `IsAssist{Tank,Heal,RangedDps}OfIndex` keeps dead players in the count unless `ignoreDeadPlayers` is `true`, which
  promotes the next one.
- `GetMeleeIndex()` counts tanks too, and `IsRanged()` includes healers: a ranged position wants `IsRangedDps`.
- **`IsMechanicTrackerBot` elects the first alive bot of any role**: a marker behind a role test goes silent.
- **An explicit main tank sticks to its `current target`** (`FindTankTargetSmartStrategy::IsBetter`): one that picked up
  an add while the boss was untargetable never goes back by itself.
- `PartyMemberToProtect` keys on `attacker->GetVictim()`, so Pain Suppression, the Hands and Intervene never answer
  raid-wide or ground damage.
- **`PartyMemberToDispel` returns one target**, the first member with any aura of the type, DoTs included: split the
  duty by index. `"<type> <spell>"`, which the action asks, skips members out of range and plain `"<type>"` doesn't, so
  a multiplier vetting a cure reads `action->GetTarget()`. Auras with under 700 ms left (`DispelAuraDuration`) are
  skipped.
- **A dispel takes a random aura, weighted by stacks**, and class dispel nodes ignore backlash (Unstable Affliction).
- **A school lockout is a cooldown on every silence-type spell of that school**: an election tests the chosen rank's
  cooldown, or a kicked bot holds the duty through it.
- **Hex-style auras set `UNIT_FLAG_SILENCED` without `UNIT_STATE_LOST_CONTROL`**: a "can act" test needs both. The
  spell's `PreventionType` says which flag stops it.
- **A raid positioning node outranks class dispels (40, 57) and `reach melee` (~21).** A reactive "too close to the
  boss" rule must exclude melee in its trigger, or it and `reach melee` trade the bot all fight with nothing logged; on
  Hodir that cost 45% of the raid's damage.
- **`IsTank` reads the strategy and can flicker**: a tank that once reads false takes a melee slot and stops holding the
  boss where he belongs. Resolve roles with `PlayerbotAI::IsTank(bot) || PlayerbotAI::IsTank(bot, /*bySpec*/ true)`.
  `bySpec` takes any druid with Thick Hide, cats included: a duty no cat may take tests the strategy alone.
- **Boarding roots every passenger**, so `UNIT_STATE_NOT_MOVE` on a rider means "seated": test `UNIT_STATE_STUNNED` on
  the rider and `UNIT_STATE_NOT_MOVE` on the hull. Some seats also make the rider non-selectable, so boss AoE skips a
  crewed bot and a dismounted one takes all of it: on a vehicle fight losing the hull is the death.

## Arc and geometry defaults

- **A combat reach moves with core DB updates and form changes** (`creature_model_info` times scale): read
  `GetCombatReach()` live, or name the display a constant comes from.
- **A chase doesn't settle at contact plus both reaches**: a worm following a dragging tank kept 3-12 yd, not the 14 its
  reaches give. Measure the gap in the trace.
- `IsBotInFrontalCone` and `HasInArc` take the **full** arc, not the half-angle. `isInFront() || isInBack()` with their
  defaults is always true.
- **A spell's shape is its implicit target type, not what the boss appears to do**: `TARGET_UNIT_CONE_ENEMY_*` is a cone
  off the caster, `TARGET_DEST_TARGET_ENEMY` (53) a blast on the victim (Flame Leviathan's Battering Ram).
- **A cone's width comes from `spell_cone` only for the ids that table names**
  ([more](raid-mechanics-lessons.md#reading-a-boss-script)): call `GetSpellCone` on the remapped id. A targeted cone's
  bisector runs through its target, so space bearings by half the width plus stand error.
- **A cone hits a player within 2 yd of the caster's centre at any bearing**, and `reach melee` keeps nobody out: on a
  target that moves it parks bots 0.3-2 yd off its centre ([VX-001](../raids/ulduar/mimiron.md#the-dodge)).
- **A cone with SpellVisual 3879 points backwards** (`SPELL_ATTR0_CU_CONE_BACK`); with a negative `spell_cone` angle
  only that arc in front is safe ([Spinestalker](../raids/icecrown-citadel/sindragosa.md#rimefang-and-spinestalker)).
- **A cone's facing is a runtime fact**: a static read of Yogg-Saron's Crusher called it frozen, the trace showed it
  tracking its victim. Measure `snap.u`'s orientation.
- **A walking unit faces its path** unless the spline fixes the facing, so `GetOrientation()` is its heading: lead it
  along that.
- **Facing has three margins**: `set facing` turns a bot outside ±45°, `AttackAction` and `CastSpell` outside ±60°, and
  `CastSpell` only for a spell with `SPELL_FACING_FLAG_INFRONT`, so heals and taunts work facing away.
  `CastVehicleSpell` uses ±60° too: turn a vehicle yourself for a narrower cone.
- **Never turn a moving bot**: the spline overrides `SetFacingTo`, whose own spline ends the walk. To walk one way and
  face another, issue the `MovePoint`, stop, `SetOrientation`, and launch the same path again with
  `SetOrientationFixed(true)` and a `SetFacing` for the end. A relaunched rest of an older walk goes back to its start
  on a speed change ([Yogg-Saron's skulls](../raids/ulduar/yogg-saron.md#the-brain-room)).
- **An aura's removal conditions are not all in the DBC**: a negative `spell_effect` at `type 1` in `spell_linked_spell`
  strips it on hit, and what casts the remover can be an `EffectTriggerSpell` two levels down (Hodir's Fury's stun,
  62306 → 62307 → 65045). Check both before calling anything undispellable.

Distance helpers and range literals: [raid-mechanics-lessons.md](raid-mechanics-lessons.md#range-and-reach).

## Configuration

- **Raid cheats are on by default** (`Playerbots.BotCheats = "food,taxi,raid"`): a mechanic only a cheat makes
  survivable is an open gap ([raids/README.md](../raids/README.md#raid-cheats-are-on-by-default)). One that strips an
  aura breaks every node keyed on that aura.
- `ErrorDelay` is divided as integers (`100 / 1000` = 0 s), so errors flush every tick. Still unfixed.
- **Boss health is not `creature_template`.** `mod-dungeon-scale` scales every raid boss and its summons
  (`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_BOSS_HEALTH`), and the result moves with raid size. Take any count built on a
  health pool (adds to kill, casts to survive) from the trace's `unit` row (`mhp`).
- **It rescales mid-fight**, whenever the player count or the average creature level changes. Upstream, a creature with
  `MOD_INCREASE_HEALTH_PERCENT` then loses that multiplier in one frame, a drop with no damage row; the local module
  clone restores it.

## A missing table or column kills the worldserver, not just the query

`MySQLConnection` aborts the process on a query naming one that doesn't exist. Code that reads a table it doesn't own
checks `information_schema.COLUMNS` for every name first and skips the query, as `BisDatasetMgr` does.

## A new character inherits a deleted one's bot rows

Deleting a character leaves its `playerbots_db_store` and `playerbots_random_bots` rows, and the guid is reused after a
restart: the new one loads the dead bot's strategies and `specNo`. After creating an alt bot, delete both tables' rows
for its guid before it first logs in.
