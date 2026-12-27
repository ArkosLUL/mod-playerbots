# Lessons a boss strategy will otherwise re-derive

Engine-level knowledge that cost a debugging session on one encounter and applies to all of them. Encounter facts live
in [../raids/](../raids/), the silent-failure catalogue in [pitfalls.md](pitfalls.md), the selection loop in
[action-selection.md](action-selection.md).

## Vehicles and flight

- **A vehicle has exactly one owner of its position.** Two actions steering one `MotionMaster` undo each other every
  tick: delete one, never lower its priority.
- **A vehicle summoned as its rider's minion is dismissed when the rider leaves** (`Unit::_ExitVehicle`), its missiles
  in flight with it: the rider stays until its last shot lands (Putricide's abomination, whose table it frees).
- **A vehicle rider never counts as flying** (`Player::CanFly`), so `MoveTo`, `ReachCombatTo` or
  `CheckCollisionAndGetValidCoords` on the bot clamp a drake's destination to the ground: a dive and a climb, on repeat.
  Keep generic movement off such a bot and steer the vehicle base.
- **Anything airborne needs `MovePoint(..., generatePath = false)`**: the mmap is 2d. Pass it on a map without tiles
  too.
- **A straight spline is a chord**: sliding `Δ` around a ring of radius `R` passes within `R·cos(Δ/2)` of the centre.
  Break the trip into hops sized against the hazard (45 yd ring, 30 yd hazard: 60° hops).
- **Re-issuing `MovePoint` with the same destination restarts the spline**: gate on the goal having moved, or the mover
  having stopped. A finished one leaves an idle generator, so `!= POINT_MOTION_TYPE` reads as "arrived", but never says
  whose move is running.
- **`MotionMaster::MoveForwards` has no answer for a mid-air point**: it clears the current move and returns silently.
- **A passenger's turn lasts until its vehicle next moves** unless it goes into the seat offset
  (`m_movementInfo.transport.pos`). `SetOrientation` doesn't write that; `ServerFacade::SetFacingTo` does on an
  `ALLOW_TURNING` seat the bot doesn't control. `Unit::SetFacingTo` on a passenger or gun turret takes its angle **as**
  the offset: subtract the hull's orientation, or use `SetFacingToObject`.
- **A moving vehicle can neither cast nor hold a facing** (`CanCastVehicleSpell`, `CastVehicleSpell`): a rider left on
  `MoveFollow` fires nothing.
- **A vehicle's ground-aimed shot flies at 30 yd/s along an arc**, whatever the DBC says: 1.3 s to 40 yd, 3.2 s to 80,
  6.8 s to 110. Lead a moving target through the `(x, y, z)` overload.
- **`PlayerbotAI::CastVehicleSpell` returns `true` even when `CheckCast` failed** (no power, no combo points, GCD), so a
  cooldown stamped on it records casts that never happened. Confirm with a receipt: energy spent, the aura landed
  (instants apply on the same tick), the channel stopped. `CanCastVehicleSpell` reports `BAD_TARGETS` for a self-cast:
  compare `SpellInfo::CalcPowerCost` with live power instead, after `PowerType >= MAX_POWERS` (cast `MAX_POWERS`, since
  `POWER_HEALTH` is -2).
- **Only a controlled creature gets a server-side cooldown** (`Spell::SendSpellCooldown`: pet, charmed, driven vehicle).
  For one its own AI runs, stamp the spell's own recovery time, and only on `SPELL_CAST_OK`.
- **On a vehicle a bot drives, `AttackAction` refuses to attack**: use the vehicle creature's
  `AI()->AttackStart(target)` (the Mutated Abomination).
- **Vehicle power is creature regen**: +20 per 2 s against a cap of 100. Cost per GCD against that decides whether the
  bar climbs.
- **A `MotionTransport` keeps DB passengers in `GetStaticPassengers` and summons in `GetPassengers`**: iterate both. A
  gunship boarder stays its own ship's passenger while it stands on yours.
- **A bot's fly aura sets no flight flags**, and `MovementAction::UpdateMovementState` strips them under a grounded
  human master. Such a flight sets them itself and calls `MovePoint` directly. While they are set
  `PlayerbotAI::CastSpell` refuses everything but under the auras `CanCastWhileFlying` lists.
- **A bot takes no fall damage by itself.** A fall the strategy causes uses `MoveFall` plus `HandleFall`
  (`CheckMountStateAction::CompleteDismount`); clear `MOVEMENTFLAG_FALLING` after it. A long one holds every action and
  resets threat, or its attacker follows it down (`LichKingFall.cpp`).
- **Do not borrow `GroupFlyingTrigger`** (Oculus): it needs the master mounted, so one human on foot freezes the flight.

## Movement that oscillates

Bots jiggling on the spot has many causes. Which of two orders is accepted is in
[pitfalls.md](pitfalls.md#movement-that-silently-no-ops).

- **Two nodes re-deriving their destination every tick.** Every `MoveTo` calls `mm->Clear()`, so a high-priority node
  cancels a lower one's walk even when its own answer moved the bot a yard. Latch the destination and, while the walk is
  in flight and still valid, **return true without calling `MoveTo`**. Give the latch a ceiling, or a rooted bot holds
  the tick forever.
- **A destination that chases a moving boss** flips to his far side while he walks. Latch the spot for the pull. If it
  must track him, clamp, don't chase: keep its bearing, slide along `[boss, spot]`, and make the clamped point equal the
  unclamped one at the clamp distance.
- **A drag re-planned while the boss walks** overshoots and reverses him. Plan one leg on a boss that has stood still.
  Walk it backwards (`MoveTo` `backwards = true`) to meet him face-on, so lead maths uses `MOVE_RUN_BACK`
  ([Anub'arak](../raids/trial-of-the-crusader/anubarak.md)).
- **A spot anchored on a moving unit** passes any deadband every tick: judge drift only once the anchor's `isMoving()`
  has been false for 500 ms. "Victim in melee range" misses the walk.
- **A boss that drifts breaks fixed polar spot sets.** Navprobe an absolute floor grid once and pick a live node per bot
  ([Sindragosa](../raids/icecrown-citadel/sindragosa.md)).
- **A stand that yields must stop the bot** (`StopMoving` and clear the `last movement` booking), or the spline carries
  it into the hazard.
- **A boss-relative stand holds only while he is within a few yards of where it latched**, or he drags stale stands
  along ([Lord Marrowgar](../raids/icecrown-citadel/lord-marrowgar.md)).
- **A hazard sweep that restarts from a fixed base** turns the formation back as soon as a hazard behind it expires.
  Latch the heading and sweep forward only.
- **A detour fanned afresh every tick** flips sides around an obstacle dead ahead. Rank the side last taken first, the
  other only from a clearly tighter turn; lapse it after a few seconds without a detour or when the goal moves ([Flame
  Leviathan](../raids/ulduar/flame-leviathan.md)).
- **An escape that picks its bearing anew each tick** turns on the spot at a hazard's edge, or circles the hazard when
  only 90° to the side is open, since the bearing is measured from the bot's new place. Keep the landing while its
  screens still pass it ([Mimiron](../raids/ulduar/mimiron.md#the-bearing-fan)).
- **A guard measured from the bot's own place misses a charge from farther out**: block a gap-closer by where it ends.
- **A generic mover fighting a boss action**: suppress it ([raids/README.md](../raids/README.md)), but `AttackAction` is
  a `MovementAction`, so exempt the boss's own attack and vehicle actions.
- **A dodge that steps further than the hold's arrival tolerance** is walked back onto the hazard. Keep the step
  smaller, or let the hold reject a destination the hazard covers.
- **A hold that lets go on arrival** gives the next tick to `reach`, `set behind` and `follow`. Latch the spot, split by
  edge (park within 1 yd, walk back past 2.5), and block those movers while it holds. An escape that ignores reach is
  released on arrival instead, or the block strands the bot ([Northrend
  Beasts](../raids/trial-of-the-crusader/northrend-beasts.md)).
- **One hazard owned by a planner and the forced dodge**: give each hazard one owner per bot state (Rotface's kiter).
- **A walk toward a cooldown-gated action** loops when the action isn't ready on arrival: walk only for one that is
  ready and in reach from the end point.
- **A flickering input to a latched layout** (Icehowl's victim in and out of melee range) needs time hysteresis, not a
  distance deadband.
- **A latch written inside a predicate that several callers evaluate per tick** freezes the bot, because the callers
  disagree (Thorim's ring: 71 s in a Blizzard). Keep the predicate a pure read and split the latch by edge: the action
  clears it, the trigger sets it where it declines, with a write that can't flip a second read that tick. Then check
  that the latch fires at all. An escape that overrides the deadband belongs outside the tolerance choice too.

Geometry:

- **A spot checked only at its endpoint lets the walk cross the hazard**: test the path, and a growing hazard at its
  size when the walk ends.
- **Required clearance is `hazardRadius + tolerance`** of the park. A loose tolerance is a feature: it stops a stacked
  formation piling onto one coordinate.
- **A lattice spread can leave no dodge**: no point is farther than spacing/√3 from its nearest member. Spread on rings,
  or give the dodge a fallback ladder ([Rotface](../raids/icecrown-citadel/rotface.md)).
- **A lattice spaced at the hazard radius plus two park tolerances**, tank spots on it, is a valid spread in every phase
  ([Blood Prince Council](../raids/icecrown-citadel/blood-prince-council.md)). Set thresholds below its real neighbour
  distance (13.499 is `< 13.5`).
- **A hazard dropper's newest hazards foul its next waypoint**: its check skips the ones it summoned
  (`TempSummon::GetSummonerGUID`).

## Range and reach

- **Core distance helpers are surface to surface**: `IsWithinCombatRange` is `dist3d < d + reachSum`, `GetMeleeRange =
  max(reachSum + 4/3, NOMINAL_MELEE_RANGE)`, ~22.8 yd against a 20-reach boss. Pick deliberately:
  `IsWithinDist3d(Position const*, float)` adds no reach, `GetExactDist2d` ignores altitude, a point-cast spell's range
  adds the caster's size only, and `Unit::IsWithinMeleeRange(obj, dist)` takes `dist` as extra slack, in 3D.
- **Combat reach can change mid-fight** (a transform's display, a `MOD_SCALE` aura): read `GetCombatReach()` at runtime.
  A chasing creature stops at both reaches plus `CONTACT_DISTANCE`, not at melee range.
- **A creature's cannot-reach flag outlives a victim change**: while `Creature::GetCannotReachTarget` stands it evades
  every hit and taunt and regenerates, even with the new victim in reach. Only a dispatched chase move, a root or stun,
  or a cast with a cast time clears it: its victim must step out of the stop distance (Thorim, 39 s).
  A kill minutes late whose boss health jumps up by a third every 2 s is this. The user wants no fix in the core.
- **A range literal in a boss script is not the distance it says**: `GetDistance2d(WorldObject const*)` subtracts both
  reaches, so Mimiron's Napalm "> 15" is raw > 24.2 yd. An empty pool can fall through to something quite different.
  Ours too: `reach spell` fires through `IsWithinCombatRange`, so a formation clamped to raw `spellDistance` gives away
  both reaches.
- **An area spell's radius** adds the target's reach only when a player-controlled caster hits a non-player: a
  creature's AoE on players is centre to centre. A cone and a unit's own area aura always add the target's reach (a
  friendly aura its owner's as well), a persistent area aura the target's size (a 9 yd Inferno reaches a siege engine at
  16.7).
- **`Spell::CheckRange` adds `GetMeleeRange` to a ranged spell's minimum**: a 20-reach boss gives hunters a ~28 yd one.
  Only hunters have a minimum: don't move the whole ranged group for them.
- **`EnemyTooCloseForSpellTrigger` stays active near a large boss** and every class wires it to an escape at 34-50. A
  positioning action in that band loses unless it suppresses `FleeAction`, `RunAwayAction`, `CastBlinkBackAction` and
  `CastDisengageAction`; the last two are not `MovementAction`s.
- **A healer stand must keep every heal target in heal range (38.5), or yield**: else `reach party member to heal`
  fights it. Test reach from the stand, not the bot.
- **A target that walks needs a sticky margin on the reach test, and a cap on the sticky pick**, or a mob that retargets
  drags the bot across the room. The cap is per role: a melee leash on ranged puts their focus out of reach.
- **Selection units must match margin units**: no pick by `GetHealth()` with a margin in percent.
- **Measure a formation from where the boss stands, against his reach**, not from the tank's slot (Algalon's healers
  stood 7 yd from an 11.8 yd swing).
- **A chasing add is pure pursuit** (`MoveChase`): simulate it from the kiter's planned path, not as a lane to the
  kiter's future spot. A slow the kiter walks out of in a step doesn't decide the race.
- **Commit to an escape by simulating it**, never by distance or the chaser's speed now: one that steps up its speed
  looks slow at first. Run on only while turning a fixed delay later still makes it, and let no timer of its own hold
  the commit back. Size the horizon by the chaser's travel, not seconds: judge up to the predicted catch ([the kite
  planner](../raids/trial-of-the-crusader/anubarak.md#the-kite-planner)).
- **An immune kiter walks the chaser straight into its trigger's centre**; a stand past it circles round.
- **Replay a timing rule against the traces before shipping it.** One that commits once waiting longer would fail spends
  a one-shot resource as early as the geometry allows. Seed a closed-loop replay only with state from before its start:
  Forbearance from later in the real pull blocked casts the replay had not made yet.
- **A boss that opens on a random player** (`SelectTargetFromPlayerList` as an intro ends) is answered by staging: the
  pickup tank waits inside his reach and taunts on the first selectable tick, everyone else outside it until he is held
  ([Algalon](../raids/ulduar/algalon.md#he-is-held-at-the-edge)).

## Crowd control and threat on adds

What lands on a raid add is not what PvP experience predicts.

- **CC breaks on damage two ways**: any hit removes an aura with `AURA_INTERRUPT_FLAG_TAKE_DAMAGE` (Polymorph, Freezing
  Trap); Fear, Frost Nova and Roots break past a damage cap of 2,652, DoT ticks included. Cyclone does neither. Read
  both flags, not the reputation.
- **Cyclone makes its target immune to every spell, another Cyclone included**, and `CanCastSpell` refuses the immune
  target, so a recast starts at the fade. Elect and place the next caster during the immunity on its own terms (known,
  ready, cost, form, range, sight) and give it an instant (Hammer of Justice, Repentance, Blind).
- **A caster holds one of each single-target CC** (`SPELL_ATTR5_LIMIT_N`: Cyclone, Polymorph, Fear, Banish, Hex, Roots):
  deal one target per caster per spell.
- **`PlayerbotAI::RemoveShapeshift` ends only druid forms and Ghost Wolf**: Tree of Life needs `RemoveAura`,
  Metamorphosis can't be cancelled.
- **A stunned creature takes no heal assist threat.** A rooted one keeps its threat victim: the retail "hits the closest
  player" doesn't hold here.
- **Diminishing returns skip creatures** except in a `DRTYPE_ALL` group (stun, cyclone, charge) or with
  `CREATURE_FLAG_EXTRA_ALL_DIMINISH`: root, fear and disorient land at full duration every time, without the 10 s cap.
  `Unit::GetDiminishing` returns the level the next hit lands at.
- **Taunt immunity is a `creature_immunities` row** (`CreatureImmunitiesId`, aura 11 or effect 114): check it before a
  plan relies on a taunt. A script's `ApplySpellImmune(0, …, false)` never clears it, so Lady Deathwhisper's heroic one
  holds all fight.
- **Taunt diminishes only on a creature flagged for it** (`flags_extra` 0x80000: Onyxia, the Twin Val'kyr, Hodir,
  Thorim): 100/65/42/27%, then immune until 15 s after the last one fades. Swaps 20 s or more apart stay full, but
  generic, pet and guardian taunts spend it in between: block `Family::Taunt` and own the swap
  ([Saurfang](../raids/icecrown-citadel/deathbringer-saurfang.md)).
- **A taunt lends the boss for 3 s, then real threat decides.** It only matches the highest threat, and an empty table
  at a phase change gives nothing to match
  ([Thorim](../raids/ulduar/thorim.md#somebody-has-to-hold-the-boss-and-a-taunt-will-not-do-it)). A taunter that never
  damages an add loses it to the healers healing it: grab with a damaging hit
  ([council](../raids/icecrown-citadel/blood-prince-council.md)).
- **A taunt moves the boss, not the bot's own target**: set the target with the taunt, and retarget a holder that got
  the boss by threat, or reach walks it back to its add.
- **A ranged pull as a taunt's fallback turns the tank** toward the add, boss included: gate it on the taunt's own
  cooldown (`IccCastClassTaunt`).
- **Death Grip splits its effects**: a creature immune to taunt and attack-me still takes the pull, with no DR. Where
  the taunt lands it shares the taunt DR, and at immune DR the whole spell misses.
- **A creature drops a victim it can't hurt** (`ThreatReference::ShouldBeSuppressed`): immune to its melee school,
  confused or under a breakable stun, unless that one is taunting. So Hand of Protection moves melee attackers off a
  focused bot at once. Ending the immunity restores nothing until the holder's next `AddThreat`: a cancelled bubble can
  still lose the boss.
- **Divine Shield 642 purges as it applies**, so cast and cancel on the next line is a stack reset (Gastric Bloat).
  Besides Forbearance, Avenging Wrath's marker (61987) bars it and Divine Protection for 30 s.
- **Hunter pet Growl is threat only, not a taunt**: useless against a script that seeds player threat (Faction
  Champions).
- **A bot's pet and guardian taunts are off in a grouped instance**, or when its group has another main tank
  (`PlayerbotAI::GetMainTankGuid`), and on otherwise; a real player's stay as set. `toggle pet spell` does it for pets
  and `ApplyGuardianAutocast` for guardians as they spawn, since a Spirit Wolf howls 79 ms after Feral Spirit. A taunt
  is any autocastable spell with `SPELL_AURA_MOD_TAUNT`, `SPELL_EFFECT_ATTACK_ME` or positive `SPELL_EFFECT_THREAT`;
  `disabledPetSpells` stay off everywhere. A multiplier can't veto pet autocast. Out of reach: the Greater Earth
  Elemental's Angered Earth 36213 is scripted (no bot strategy drops that totem).
- **Pulling a pet off a target never sticks**: PetAI takes it back through `OwnerAttacked`, `KilledUnit` and
  `AttackedBy`, unless it is passive; a passive one still attacks while `IsCommandAttack`. And `AttackStart` never moves
  it off a live victim to a unit its owner hasn't selected: `AttackStop` first (`EncounterHelpers::CommandPetAttack`,
  [Yogg-Saron](../raids/ulduar/yogg-saron.md#crush-is-a-5-cone-that-tracks-its-victim)).
- **A kiter's pet must not get the kited unit**, which `RaidDirectAttackAction::AttackDirect` sends it onto: give the
  pet its own pick.
- **An add that calls `DoResetThreatList` on a timer can be neither tanked, taunted nor redirected** (Freya's Detonating
  Lasher): read its `UpdateAI` first. Geometry plus a snare is the only handling.
- **The swap tank not holding the boss must not damage him**, white swings included (no action carries those). And where
  the other tank is human, the bot holding him has to call the swap
  ([Algalon](../raids/ulduar/algalon.md#tanks-the-swap-pair)).
- **A pacing gate with a bypass recreates the stacking it prevents**: override it only for what is worse than the hit it
  delays.
- **Reserve a cooldown against the next event by its own cooldown, not a window**: hold whenever casting now leaves it
  cooling down at the event, a button that shares its lockout (Forbearance) included.
- **The Aoe threat type is no splash marker.** Test the spell with `SpellSplashes` (`RaidSplash.h`) and add its named
  list: Blade Flurry, Cleave, Bladestorm, Chain Lightning, Seed of Corruption, Mind Sear and others fail the spell test
  too. Hold self auras outright, and a pet's autocast (Felguard) with `Pet::ToggleAutocast`
  ([Algalon](../raids/ulduar/algalon.md#stars-under-big-bang-else-paced)).
- **A draining add's lifetime is its health over its measured loss**, splash included. Plan each death against the
  others, and don't bother letting go of one a few percent from dead: its DoTs finish it.
- **A slot leash fights `reach spell`**, which walks half the gap before the slot node walks back: give the mover its
  own spot in range.
- **A redirect's fallback target can be what pulls aggro** ([Tricks](pitfalls.md#detection-that-never-fires)).
- **A cast with `PreventionType` 0 takes no kick**, only a stun (Summon Undead 69516, Frozen Orb 71274): check it before
  electing a kicker.
- **A charmed player is a valid direct-attack target** in every raid.
- **Mocking Blow is a taunt** (`Family::Taunt`), so a taunt guard covers every role. No strategy wires it, on purpose: a
  damage dealer that taunts a raid add dies.
- **Read `speed_run` before designing any relocation**: an add faster than a player (Freya's lasher, 8.0 yd/s against
  7.0) can be neither kited nor ferried. Stack the raid and let it come.

## Coordinating a raid with no shared state

No bot sees another bot's decision. What makes them agree:

- **Derive, don't communicate**: a roster sorted by guid is the same on every bot. "Energy descending, guid ascending"
  even rotates by itself, since acting costs energy.
- **Latch per instance, not per bot**, in a `RaidInstanceState<T>` ([README](../raids/README.md#per-instance-state)).
  **Never a `thread_local` latch**: any map thread can update the instance, and each gets its own empty one (one note
  per bot per thread). A time-bounded cache of world state may be one.
- **Read the world, not your bookkeeping**: the aura an action left behind survives a failed cast and counts real
  players.
- **One helper, two readers**: trigger and action call the same function.
- **Anchor the derivation on the boss, not the bot.** Where fresh candidates keep spawning, whoever acts on one latches
  its guid.
- **A fallback that elects a lower-ranked bot needs hysteresis** against the higher one going free for a tick.
- **A greedy spread counts the bots not yet placed** at their current positions, or the stack looks cheap to the first
  bot asked.
- **A bot sharing a held slot must not mark it used** against its holder.

## What a strategy costs per raid

Cheap per bot, ruinous per raid, and invisible in single-bot testing. A ToC 25-man bot pass runs ~127 trigger nodes and
~118 multipliers.

- **A multiplier runs on every popped action that passed `isUseful()`**, dozens per bot per tick: test the action first
  ([action-selection.md](action-selection.md#multiplier-semantics)); encounter rules do. Read the resolver's memoized
  pick, since re-deriving it can hide a sight raycast. Its own boss lookup or sweep is cached per tick.
- **A rule predicate runs for every action it is asked about.** Don't build trigger objects in one (grep for a `Trigger`
  on the stack, in helpers too): read the helpers they wrap. A hazard list it reads needs a per-bot, per-ms memo.
- **Ask a definition once per action, not once per rule**: `CaresTable` (`RaidEncounter.cpp`) does, and was ~90% of the
  ToC pass's gain.
- **Cache per action only where the check it replaces costs more than the lookup** (0.03-0.15 µs more than a few failing
  `dynamic_cast`s or a short name copy). It pays for a `"spell id"` read or name-set lookups. Hold only facts fixed at
  construction (type, `getName`, `getThreatType`), inside one multiplier, never the spell: `PullAction` reassigns it.
  Tools: `RaidActionCache<Facts>`, `RaidSpellIdRef` (`RaidCombatHelpers.h`), the `RaidSplashCache&` overloads.
- **A memo call is a side effect**: the first call in a ms fixes what later callers see, and `"spell id"` caches 20 s. A
  behaviour-neutral speed-up never adds, removes or moves one, even behind a cheap test. One exception (the user's): a
  value that recomputes on every read (`CalculatedValue` with interval 1) may be read once and reused, or left unread,
  while no action can run in between: inside one function call, or one trigger pass keyed on `EncounterTriggerPassId`.
- **Sharing such a read** (`Uld/Shared/UldTargets.{h,cpp}`): `GetUldUnitByEntry` keys on (bot, trigger pass);
  `UldTargetReadScope` covers code outside a pass that reads before anything acts, casts or moves, never `Execute`. A
  list kept for a bot's world tick (`RaidTickViews`) holds guids. Only a per-entry memo removes repeated walks. Count
  the reads per path first: a path that reads once gains nothing.
- **A memo that also fills an out-parameter** must replay it on every path. Copy a memo's list before looping it where
  the loop can trigger a refresh (`boost::container::small_vector`).
- **Do not stack cache windows**: cache the expensive leaves, read the cheap composite live.
- **Role lookups are not free**: `IsMainTank` walks the group, `IsTank`/`IsDps`/`IsRanged`/`IsHeal` look up the AI, and
  `bySpec` locks one global mutex (`AiFactory::GetPlayerSpecTab`). Test plain state first (class, alive, cast, control,
  range), then roles, last an interval-1 value; precompute them for a 25-man loop or a sort. `specTabCache` entries are
  invalidated, never erased, and nothing is cached before `IsInWorld()`: copy that shape.
- **A value with the default `checkInterval` recomputes on every `Get()`**, so each `"nearest npcs"`, `"find target"` or
  by-entry read is a fresh sweep. Collapse them in one per-bot scan stamped with `WorldTick()` (`RazorscaleScan`), not
  `getMSTime()`, which can turn over inside a tick.
- **World state holds still only through the trigger checks**: an action that returns `false` can still have changed it.
  An exact cache keys on `EncounterTriggerPassId`, non-zero only inside `EncounterGatedTrigger::Check`.
- **Twenty-five bots re-answer the same instance-wide question every tick**: one instance-keyed creature cache, of
  guids, not pointers, with a wide fill radius, since any bot may refresh it.
- **A cached `Unit*` dangles** (it crashed the worldserver), except in a `UnitCalculatedValue` with a `checkInterval`,
  which re-resolves it by guid.
- **`InstanceScript::GetCreature(type)` is a map find** and replaces `FindNearestCreature` only for an entry with one
  creature per instance, after the sweep's own tests (alive, distance, phase). Its "no" can always spare the sweep once
  that uniqueness is proved. Ids: `UldEncounterGate.h`.
- **A sweep visits container cells, not positions** (66.67 yd; a creature's cell lags its position), so a position bound
  is not exact. The proof that lets a remembered guid spare a boolean sweep is in ToC's gate hint, for 200 yd only.
- **Several entries take one sweep**: `GetCreatureListWithEntryInGrid(list, entries, range)`, or one
  `Cell::VisitObjects` for several searchers (`UldSharedMultipliers.cpp`).
- **`"nearest npcs"` casts a line-of-sight ray at every non-player unit**, uncached. For a few entries test the entry
  inside the searcher and ray only the matches (`GetYoggSaronGuardiansInSight`). Such a searcher reads `SightDistance`
  live where the value keeps the range it was built with; XT-002's was reverted for that.
- **Check a guid's entry before `GetUnit`** in a walk over a value list: right for creatures and vehicles whose entry
  never changes; a `Pet` guid carries its pet number.
- **Target exclusions run for every target value on every boss** (`Strategy::AppendTargetExclusionsFor`): return first
  unless a candidate has the entry. Don't re-read `"attackers"` there.
- **An open gate is not a live fight**: `BetweenPulls` items, `UnitGate` and `ToCGate` open before the pull, so put the
  live test before any sweep. A raid without encounter definitions has no gate at all.
- **"Am I the first able provider" costs askers × candidates**: reject first on what stays false for long (cooldown, a
  reserve), then health, then range, sight and `CanCastSpell`.
- **A progress latch keyed on a point that moves with the bot grows without bound** and never reaches its give-up. Open:
  `YoggSaronBodyDetourAction`.
- **`Trigger`'s third argument throttles**: 200 means 200 ms, 2-99 mean **seconds**. One that starts a multi-tick
  reaction can run at 200-300 ms; positioning and vehicle steering stay per tick. A wrapper trigger must copy the inner
  interval.
- **`Engine::ProcessTriggers` checks an inactive trigger once per node** referencing it.

### Measuring a cost

**Timing** is `.playerbots pmon` ([observability.md](../systems/observability.md#timing-a-bot-playerbots-pmon)): read
ratios, never absolute times. The first node in trigger order that reads a memo pays its refresh. A row includes the
value reads nested in it. `"possible targets"` calls per `UpdateAIInternal` find a sweep-heavy fight fastest (~1 quiet,
9 at Mimiron after the second pass, 46 before). A bare `trigger` row is a trigger left with the default name.

**Comparing two runs** (one dump per fight, `pmon reset` at each pull):

- Take cost per call per fight, weighted by the before run's call counts.
- Divide by a control: the time-weighted median after/before ratio per fight over rows the change can't reach (≥ 2000
  calls in both). Its p10-p90 is the noise band; a row is slower only past p90 with ≥ 10 ms of baseline.
- Faction Champions draws random champions: compare per check only. Work moved into a definition's tick shows in its
  `<trace name> tick` row.
- A behaviour-neutral change keeps each trigger at one check per pass and each multiplier's reach within ±1.5 pp.

**Proving a refactor behaviour-neutral**: an equivalence harness is the only validated technique. Cut the old bodies
from `git show HEAD:<file>` and the new ones from the working tree into two namespaces over counting stubs, enumerate
the input space, and compare the result **and** the call log per call.

- Add reds: text mutations that match exactly once, change the verdict, and must produce mismatches, one per drop point
  of a shared read. A red that passes hints the branches can merge.
- A shared read is proved by its read log; where one walk replaces several lookups, red-check which hit wins both ways.
- For every dynamic type a guard can see, build `Combo<mask>` classes that inherit `Action` virtually. Where a guard
  rests on an invariant, run worlds that break it and require mismatches there.
- A filter that skips a value read must match all the value matches, over every encoding edge case.
- To list the calls that resolve to a new overload: in a scratch copy mark it `[[deprecated]]` and append `#error` to
  each TU.

**A pure move** needs no harness: one generator reads every source from the base ref, anchors each segment on a regex
and fails on a miss, and an independent check compares node order, creator maps, multiplier order and a multiset of code
lines. Don't split it across agents.

**Settled, do not re-audit:**

- The two passes took ToC from 22.7% to 18.0% of `UpdateAIInternal`, then raid time per bot pass down another 22.1%
  (Mimiron -60%, Hodir -49%). No gain: Anub'arak's ReadPhase refresh, the entry-set sweep in Faction Champions and
  Jaraxxus.
- No `checkInterval` or framework memo on `"possible targets no los"` or `"nearest npcs"`: stale across ticks for every
  other reader.
- No `isPossible` before the multipliers: vetoes are logged.
- `GetCreatureListWithEntryInGrid` is no substitute for a LOS sweep: grid container only, and 2D with both sizes where
  `AnyUnitInObjectRangeCheck` is 3D.
- No copy of `Cell::CalculateCellArea` + `VisitCircle` to skip cells: it breaks silently when AC changes cell visiting.
- The per-action caches that made cheap ToC guards slower (+0.40 s a 25-man clear) stay: the user's call.
- Do **not** split `UlduarBurstWindowMultiplier::EvaluateWindow`: its per-boss switch runs the early-out once per action
  and resolves nine bosses out of one sweep.
- Asked, the user kept the code as is: `ItemOpen` reading `PassBossStates` once, `IsRaidDpsBot` testing `IsHeal` first,
  a per-ms `IsRaidDpsBot` memo, one `IsRaidDpsBot` call per `toc opener swing` check.

**Open:**

- `Engine::LogAction` formats every engine event for a bot with a real master, debug logging on or off; value lookups
  hash twice; the action queue compares by name copies.
- Costliest ToC rows a check: `anub-arak tick` ~73 µs, Faction Champions' `personal defensive` ~64 µs, `toc opener
  swing`. Jaraxxus' opener rows rose after `ReadOpener`'s one-sweep change, unexplained.
- The council's `DirectHit` builds its `"spell id"` lookup per action: `RaidSpellIdRef` would pay.
- Raids other than Ulduar and ToC have had no measured pass.
- Neutral, unbuilt: a per-entry memo of `FindAliveByEntry` (`UldTargets.cpp`), a range getter on `NearestUnitsValue`,
  `GetPlayerSpecTab`'s mutex, `GET_PLAYERBOT_AI`'s hash plus `dynamic_cast`. A `RaidInstanceState` lock cache is a crash
  risk with no TSan on Docker Desktop to prove it.
- Behaviour changes, each needing its own go: wider per-ms memos, one refresh per world tick, the ToC gate by guid slot
  alone, arena-centred ~95 yd sweeps, lazy Faction Champions `Update*`, Icehowl's guid slot (`TOC_DATA_ICEHOWL`) in his
  refresh.

## Combo points, finishers and stacking auras

Vehicle spellbooks are built on these, and so are several boss auras.

- **A `Unit` holds combo points for one target at a time**: a rotation that re-picks "most injured" never reaches a
  finisher. Self-casting makes banking possible.
- **`SPELL_ATTR1_FINISHING_MOVE_*` spends the whole pool**, so all finishers of a spellbook compete for one bank.
- **Combo points scale duration, not amount**, unless `EffectPointsPerCombo` is non-zero: `min + (max − min)·cp/5`.
- **A stacking aura shares one refreshing duration**, so applications per minute is what to maximise. Every application
  recomputes the duration from the combo points held then: a long one can't be bought once and kept.
- **Periodic auras from different casters stack as separate copies**: a boss that re-targets can give one player two.
- **A defensive finisher wants the smallest bank that spans the window, late**: latch when the warning was first seen
  and cast at `windowEnd − duration(cp)`.

## Reading a boss script

**Start from `fightmodel.py static`** ([observability.md](../systems/observability.md#fight-model-fightmodelpy)):
timers, health checks, spells per difficulty with children, corrections and cones, creatures. The server's DBCs are the
truth (`spell_dbc` rows replace whole rows); the client's Spell.dbc differs in 40 player spells. Detection failures are
in [pitfalls.md](pitfalls.md#detection-that-never-fires).

Spells:

- **A `spell_cone` row covers its exact id only**, not its difficulty twins, which fall back to the target type:
  `UNIT_CONE_ENEMY_24/54/104` in degrees, any other 60°. The angle is the full arc centred on the facing.
  `spell_custom_attr` 0x4 (CONE_LINE) reads no angle: a strip forward, caster's plus target's reach to each side.
- **Read a spell's full effect list, not its damage**: Ground Tremor also silences for 10 s
  (`SPELL_EFFECT_INTERRUPT_CAST`). `EffectRadiusIndex` 28 is 50000 yd, raid-wide; no index is radius 0, which from a
  creature hits nobody away from it.
- **`SPELL_EFFECT_FORCE_CAST` can make the original caster cast the child** (Blood Nova): check the switch in
  `SpellEffects.cpp` before sizing its radius.
- **`SpellInfoCorrections.cpp` can rewrite a DBC value or retarget an effect** (Fire Bomb 66320: 5 yd in the DBC, 2 in
  play), and an aura handler can scale a trigger spell's radius every tick (Slime Pool 66881, Grobbulus' Poison).
- **A `spell_proc` row can narrow its DBC `ProcTypeMask`**: `SpellTypeMask` 1 procs on damaging hits only.
- **"Immunity stops X" fails against `SPELL_ATTR0_NO_IMMUNITIES`** (0x20000000): Impaled ignores Hand of Protection.
- **Freedoms clear only `MECHANIC_SNARE` and `MECHANIC_ROOT`** (Sticky Ooze has neither): key the duty on
  `HasAuraWithMechanic`, not `IsMovementImpaired`. Anti-Magic Shell keeps magic slows from landing.
- **Leech multipliers, `speed_walk` and cast times differ by difficulty too** (Rune of Blood 10x and 20x): read every
  id, or the live unit.
- **A spell's Speed delays even a triggered instant**, so an aura sent with a telegraphed cast can land before the hit.
- **A `TARGET_DEST_TARGET_ENEMY` area spell picks its victims at the cast's end**: the cast bar is the whole dodge
  window.
- **A chain spell jumps by `IsWithinDist`**, both reaches added (10 + 1.5 + 1.5 = 13 yd centre to centre), and can grow
  per jump (`EffectChainAmplitude`).
- **A channel cast through `DoCastSelf` names the caster as its target**: read a cone's axis from the stalker it faces.
- **Some damage pushes back no cast**: DoTs and `SPELL_ATTR3_TREAT_AS_PERIODIC` or
  `SPELL_ATTR7_DONT_CAUSE_SPELL_PUSHBACK`.
- **A kick in a channel's first update does nothing** ([Drain
  Life](../raids/ulduar/yogg-saron.md#phase-3-cooldowns-and-casts)).

Auras and summons:

- **`AuraEffect::GetPeriodicTimer()` is the ms left to an aura's next tick**: an exact clock for what it drives. The
  spell it casts takes the aura caster's damage modifiers.
- **A re-applied non-stacking aura recalculates its amounts**, so a ramp in a periodic dummy restarts on every refresh.
- **An aura with duration -1 on a channelled spell lasts until the channel ends**: read the effect it applies
  (`UNIT_STATE_STUNNED`), not its presence.
- **Read which unit a link aura sits on before keying an exclusion on it**: Blood Mirror's 70821 is on the boss's
  victim, cast by the linked player. `SPELL_AURA_SHARE_DAMAGE_PCT` copies each hit in that hit's own school: only school
  immunity stops it, never armour, absorbs or resists.
- **A summon lives as long as its summon spell's duration**; a script's `DespawnOrUnsummon(30s)` doesn't extend it. A
  `TEMPSUMMON_TIMED_DESPAWN` marker's age is `duration - TempSummon::GetTimer()`, which gives an exact landing time.
- **A creature's totem shares entries with players' totems**: tell it apart by its owner's entry.

Movement and hits:

- **A line laid by a stepping head is predictable, its patches come too late** (Coldflame): extrapolate the head's
  position and orientation ([Lord Marrowgar](../raids/icecrown-citadel/lord-marrowgar.md)).
- **A charge's landing point is readable before he lands**: `boss->movespline->FinalDestination()` while not
  `Finalized()`.
- **A charge on the farthest players right after a telegraphed cast** hits whoever still walks: keep every stand
  reachable within the cast.
- **A boss boundary evades him** (`CheckInRoom`, every 2.5 s): check drags and stands against the script's
  `SetBoundary`.
- **A random-target selector can be a positioning rule**: Malleable Goo refuses anyone within 7 yd plus both reaches, so
  a raid inside that is never hit. `NonTankTargetSelector` excludes only the current threat victim: an off-tank can take
  the spell.
- **A creature's swing is readable live**: `UNIT_FIELD_MINDAMAGE`/`MAXDAMAGE`, `GetAttackTime`,
  `Unit::CalcArmorReducedDamage` and `GetTotalAuraMultiplierByMiscMask(MOD_DAMAGE_PERCENT_TAKEN, …)`.
- **A script's own periodic damage can skip every mitigation** (`spell_valkyr_touch_aura`).

Script state:

- **A triggered instant publishes nothing**, not even its target. Where the boss AI stores victims in its own guid
  slots, read those: they fill at the warning.
- **Mirror core enum values, do not include them**, and re-check after a core merge; pblint's `core-id` compares them.
  Core #28117 moved Anub'arak's guid slot and the stale mirror read an empty guid.
- **A phase heuristic must separate the pull intro from a mid-fight transition** (full health does, where transitions
  are health-gated), and latch the phases already reached: a boss can be passive for a second later on.
- **Flags beat `GetData`**: `UNIT_FLAG_PACIFIED | UNIT_FLAG_DISABLE_MOVE` says he is a fixed point now.
- **A hazard the script reschedules on a phase edge** can't fire before its earliest timer: arm the dodge from that
  minus a lead.
- **`EventMap::ExecuteEvent` erases the event**, so one without `Repeat` runs once, and it pops one per call: an
  `UpdateAI` that returns early while casting banks events through a long cast, then fires them one per tick
  ([VX-001](../raids/ulduar/mimiron.md#phase-2-is-a-healing-race-and-heat-wave-is-why)).
- **A boss that re-seeds threat on a timer never satisfies `TankHasHeldBoss`**: exempt it in `NoTankCanHoldBoss`
  ([consumables-and-burst.md](../systems/consumables-and-burst.md)).
- **A script may keep no boss state** (`GetEncounterCount()` 0: VoA): read its progress `GetData` and
  `IsEncounterInProgress`. Such an override can write, so never call it with nobody alive.
- **`OnAfterUpdateEncounterState` fires on every `Map::UpdateEncounterState` call**, inside `Unit::Kill` or
  `Spell::cast`: match credit type and entry, and defer heavy work to the map update.
