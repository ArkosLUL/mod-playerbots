# Distances and arcs

## Arc and geometry defaults

**A combat reach moves with core DB updates.** It is `creature_model_info`'s `CombatReach` for the
current display (a pet's 1.5) times scale, so a form change moves it too. `2026_11_06_01` re-sniffed
it: Gormok 6.5→10.5, the worms 6.5→12 mobile / 5 stationary, Icehowl 12→14, Anub'arak 10→15, the
Faction Champions left on the 1.5 default →2.25 (Tauren Warrior and Enhancement 6.075, Gnome Mage
2.5875), and every constant derived from the old values silently went wrong. Read `GetCombatReach()`
live where the unit is at hand; otherwise name the display a constant comes from.

**A chase doesn't settle at contact plus both reaches.** From outside melee range the core paths to
that distance; inside it, any victim move sends the chaser at the victim's near point (its own reach,
less half its run speed while it walks) until a 400 ms recheck finds the victim still
(`TargetedMovementGenerator.cpp`). So a worm following a dragging tank settled 3-12 yd off it (median
7-8), not the 14 its reaches give, and constants built on 14 refused every cure spot round the tank
(25H 2026-11-16, three deaths). Measure the gap in the trace.

`WorldObject::isInFront` / `isInBack` default to `arc = M_PI` (`Object.h`) — front half plus back half
is the entire circle, so a check like `boss->isInFront(bot) || boss->isInBack(bot)` is **always
true**. On Sapphiron this made a priority-61 repositioning action permanently active and starved the
melee rotation for the whole ground phase.

`IsBotInFrontalCone` forwards to `HasInArc`, which takes the **full** arc, not the half-angle — an
`M_PI / 2` argument leaves everyone between 45° and 60° off-centre inside a cone they believe they
cleared.

**A cone's width comes from `spell_cone` only for the ids that table names.** A remapped difficulty
id without a row falls back to its implicit target type (`TARGET_UNIT_CONE_ENEMY_24`), so call
`GetSpellCone` on the remapped id. A targeted cone's bisector runs through its target, so a
neighbour is hit only within half the width of the target's bearing at any distance: space bearings
by half-width plus stand error, not full width or radius.

**A cone with SpellVisual 3879 points backwards.** `Spell::SelectImplicitConeTargets` flags it
`SPELL_ATTR0_CU_CONE_BACK`, so the `spell_cone` or `TARGET_UNIT_CONE_ENEMY_24` angle measures from the
caster's tail: a negative `spell_cone` angle leaves only that arc in front safe
([Spinestalker's Tail Sweep](../raids/icecrown-citadel/sindragosa.md#rimefang-and-spinestalker)).

**A cone hits anything inside the caster's boundary at any bearing.** `WorldObjectSpellConeTargetCheck`
passes a target within `Unit::IsWithinBoundaryRadius` — max(target's boundary radius,
`MIN_MELEE_REACH` 2.0), centre to centre — before it tests the arc
([VX-001's Laser Barrage](../raids/ulduar/mimiron.md#the-dodge)). Reach melee keeps nobody out: on a
target that moves it parks bots 0.3-2 yd off its centre and, in range, never moves them again
([the Lich King's Shamblings](../raids/icecrown-citadel/the-lich-king.md#duties)).

**Facing has three margins.** `set facing` turns a bot only outside ±45°
(`IsFacingValue`, `HasInArc(M_PI_2)`); `AttackAction` and `PlayerbotAI::CastSpell` outside ±60°
(`CAST_ANGLE_IN_FRONT`, a 120° full arc), and `CastSpell` only for a spell with
`SPELL_FACING_FLAG_INFRONT`. Heals and taunts carry `FacingCasterFlags` 0, so a healer or a taunting
tank acts facing away ([Lunatic Gaze](../raids/ulduar/yogg-saron.md#64163-lunatic-gaze-is-an-aura-not-a-channel)).
`CastVehicleSpell` uses the same 120°, so it never turns a vehicle for a narrower cone: turn it
yourself ([Flame Leviathan](../raids/ulduar/flame-leviathan.md#boss-mechanics)). Never turn a moving
bot: a moving spline overrides `SetFacingTo`, and `Unit::SetFacingTo` lays a spline of its own that
ends a point walk. **To walk one way and face another**, issue the `MovePoint`, stop, `SetOrientation`, and
launch the spline's own path again with `SetOrientationFixed(true)` and a `SetFacing` for the end: it keeps
run speed. On a speed change `PointMovementGenerator::DoUpdate` cuts its stored path at the running spline's
index, so a relaunched rest of an older walk sends the bot back to its start
([Yogg-Saron's skulls](../raids/ulduar/yogg-saron.md#the-brain-room)).

**An aura's removal conditions are not all in the DBC.** `spell_linked_spell` can strip one on hit: a
negative `spell_effect` at `type 1` (`SPELL_LINK_HIT`) becomes `RemoveAurasDueToSpell` in
`Spell::DoAllEffectOnTarget`. Flame Leviathan's Hodir's Fury stun reads as permanent from `Mechanic`,
`DispelType` and `AuraInterruptFlags` — all zero — and is in fact removed by "Flames" (65044/65045),
which a demolisher throws every time it uses Hurl Boulder. Searching for what *casts* the remover
also finds nothing: it is an `EffectTriggerSpell` two levels below the spellbook entry
(`62306 → 62307 → 65045`). Follow the trigger chain and check the link table before calling anything
undispellable.

**A spell's shape is its implicit target type, not what the boss appears to be doing.**
`TARGET_UNIT_CONE_ENEMY_*` is a cone off the caster; `TARGET_DEST_TARGET_ENEMY` (53) centres the blast
on the **victim**, wherever that is, and the caster's facing is irrelevant. Flame Leviathan's Battering
Ram is the second and was modelled as the first: the resulting "stay out of his front" test saw a
third of the real hits while over half of what it did fire on dragged a vehicle off station for
nothing.

**And a cone's facing is a runtime fact, not a call-chain conclusion.** A static walk of Yogg-Saron's
Crusher Tentacle read its orientation as frozen at spawn — `SetCombatMovement(false)` routes through
`MoveIdle`, and the proc casts carry `TRIGGERED_IGNORE_SET_FACING` — so a dodge built on it would have
aimed at a fixed compass direction. The trace showed ten distinct orientations in 28 s, every Crush
victim within 0.7° of the recorded facing and every survivor inside the radius at 5.1° or more.
Orientation is `snap.u` column 4 ([../systems/observability.md](../systems/observability.md)); measure
it there.

**A walking unit faces its path.** While a spline runs, `MoveSpline::ComputePosition` turns the unit
along its tangent unless the spline fixes the facing, so `GetOrientation()` is the heading: lead a
walking creature along it at its speed, with no need to know its route (Yogg-Saron's clouds).

Distance helpers and reach — what each one adds, and how to read a range literal in a boss script —
are in [raid-mechanics-lessons.md](raid-mechanics-lessons.md#range-and-reach).

- Core distance helpers are surface-to-surface on combat reach: `GetObjectSize()` returns
  `UNIT_FIELD_COMBATREACH`, `IsWithinCombatRange` is `dist3d < d + reachSum`, and
  `GetMeleeRange = max(casterReach + targetReach + 4/3, NOMINAL_MELEE_RANGE)` — against a 20-reach
  boss, ~22.8 yd. Hard-coded stand distances that ignore reach break on large models.

- **Combat reach can change mid-fight**: a transform aura's display does it (Putricide's 30993 raises
  his from 7.8 to 9), and so does a `MOD_SCALE` aura (Festergut's Inhaled Blight, +20% a stack, 8 to
  12.8). Read `GetCombatReach()` at runtime, not `creature_model_info`. A chasing creature stops at
  both combat reaches plus `CONTACT_DISTANCE`, not at melee range, so derive a drag or stand-off
  distance from those live.

- **A range literal in a boss script is not the distance it says.** `GetDistance2d(WorldObject
  const*)` subtracts both reaches too: Mimiron's Napalm picks among players at
  `GetDistance2d(mkII) > 15.0f`, which the MK II's CombatReach of 7.7 makes raw > ~24.2 yd. Convert
  before believing one — it decides who a mechanic may pick, and an empty pool can fall through to
  something quite different (Napalm's fallback is a threat-list pick with no distance floor). Our own
  code needs the same conversion: `reach spell` fires through `IsWithinCombatRange`
  (`OutOfRangeTrigger::IsActive`), so a formation clamped to raw `spellDistance - margin` gives away
  both reaches, 9.2 yd against the MK II, which parked Mimiron's camp on Napalm's floor. An area
  spell's radius goes the other way: `WorldObjectSpellAreaTargetCheck` adds the target's reach only
  when a player-controlled caster hits a target that isn't, so a creature's AoE, or a player's on
  another player (Death Plague's spread), is centre to centre and spacing just over its radius
  isolates. A persistent area aura is the exception: `DynObjAura::FillTargetMap` adds the
  target's size whoever cast it, plus the dynobject's own 0.39 for an ally or `TARGET_DEST_DYNOBJ_NONE`
  effect, so a 9 yd Inferno reaches a siege engine (7.7) at 16.7 yd
  ([Flame Leviathan](../raids/ulduar/flame-leviathan.md#hard-mode)). A unit's own area aura
  (`UnitAura::FillTargetMap`, in 3D) adds the target's reach too, and for a party, raid or friend
  aura its owner's as well.

- **`Unit::IsWithinMeleeRange(obj, dist)`: `dist` is extra slack**, not an absolute
  (`maxdist = dist + GetMeleeRange(obj)`). It is 3D with the 5 yd `NOMINAL_MELEE_RANGE` floor, so a
  hovering unit of reach 0 is in melee reach only within 5 yd, its height included (Kinetic Bombs).
