# How a bot picks an ability

Everything a bot does each tick comes out of one relevance-ordered queue. Read this before touching
any strategy, trigger, action or multiplier.

## Primitives

Under `src/Bot/Engine/`:

| Primitive | File | Role |
|---|---|---|
| `Strategy` | `Strategy/Strategy.h` | Overrides `getName()`, `InitTriggers()`, `InitMultipliers()`, `getDefaultActions()`. |
| `Trigger` | `Trigger/Trigger.h` | Condition, `IsActive()`. Wrapped by `TriggerNode`: trigger name → list of `NextAction(name, relevance)`. |
| `Action` | `Action/Action.h` | `Execute(Event)`, `isUseful()`, `isPossible()`. Raid actions subclass `AttackAction` or `MovementAction`. |
| `Multiplier` | `Multiplier.h` | `GetValue(Action*)` scales relevance; `0.0f` suppresses. |
| `Value<T>` | `Value/Value.h` | Cached state calculators, read via `AI_VALUE` / `AI_VALUE2`. |

Hierarchy — **`AttackAction : MovementAction`**, not siblings (`Ai/Base/Actions/AttackAction.h`):

- `MovementAction : Action` → `AttackAction` (→ `DpsAssistAction`, `TankAssistAction`),
  `FollowAction`, `FleeAction`, `RunAwayAction`, `ReachTargetAction`, `EnterVehicleAction`,
  `LeaveVehicleAction`, `CombatFormationMoveAction` (→ `SetBehindTargetAction`), `AvoidAoeAction`
- `CastSpellAction : Action` → `CastReachTargetSpellAction`, `CastDisengageAction`,
  `CastBlinkBackAction`
- `SetFacingTargetAction` and `DropTargetAction` are plain `Action`s, so facing survives a movement
  lockout

Only `AttackAction` exposes `Attack`, only `MovementAction` exposes `MoveTo`/`FleePosition`; picking
the wrong base silently limits the action. They are `protected`, so a movement step several actions
share must be a member of an intermediate base class, not a free helper.

**A blanket `MovementAction` veto therefore also kills targeting and vehicle boarding** — EoE's disk
riders boarded and then sat still for a phase. Name the boss's own actions as exemptions.

## The selection loop

`Engine::DoNextAction`:

1. Push every fired trigger's `NextAction`s.
2. `Engine::PushDefaultActions` pushes every active strategy's `getDefaultActions()` **ungated by any
   trigger**, with `forceRelevance = 0.0f` so the listed value is kept verbatim.
3. Pop in descending relevance; **break on the first action returning `true`**.
4. Ties break by insertion order, which reads as nondeterministic in-game. That holds across two
   definitions live at once (a gauntlet's leftover adds and its boss): give the subordinate one
   strictly lower priorities.

Two rules follow from 3; breaking either silently disables every node below:

- **An action that only writes state returns `false`.** Bookkeeping that returns `true` at
  `ACTION_RAID` costs the bot every cast, heal and formation move it owns
  (`MimironResetEncounterStateAction`, `MimironPhase1PositioningAction`).
- **A latch trigger tests the constant its action writes, never a literal.** An `IsActive` shaped
  `AI_VALUE(...) != X` re-arms until the write matches, so drift between the two leaves it
  permanently active. Mimiron's phase 1 disperse latch shipped the action on `5.5` against the
  trigger on `6.0` and ran a whole Firefighter phase 1 with no ranged damage and no healing.

**`isUseful()` false drops the node's `/*A*/` alternatives; `isPossible()` false (IMPOSSIBLE) or
`Execute` false (FAILED) pushes them.** So a test whose fallback must run belongs in `isPossible`
([mage](../classes/mage.md)'s gem chain), and one in `isUseful` silences the fallback too
([hunter](../classes/hunter.md)'s Lock and Load). A zeroed
multiplier breaks the multiplier loop, fails `isPossible() && relevance > 0`, and lands on
IMPOSSIBLE: fallback chains survive a veto. Never build an A→B→A cycle in `getAlternatives`. In the act stream a vetoed action is
therefore indistinguishable from one whose spell is unknown, out of range or on cooldown; the trace's
`veto` rows name the multiplier that did it, so read those before concluding an ability is broken.

**`Queue::Push` de-dupes baskets by action *name*** (`src/Script/WorldThr/Queue.cpp`: it walks
`actions` and calls `updateExistingBasket` on a name match). So one action name listed at four
different relevances is **one basket**, not four independent entries — which means retargeting or
fixing that action once repairs every band it appears in.

**A basket outlives its tick.** What the loop leaves queued pops on a later tick, up to
`Playerbots.ExpireActionTime` (5000 ms) after it was pushed, when its condition may be over: a duty
action re-checks it in `isUseful` (Faction Champions).

Relevance constants (`src/Bot/Engine/Strategy/Strategy.h`):

`ACTION_DEFAULT 5` · `ACTION_NORMAL` / `ACTION_LIGHT_HEAL 10` · `ACTION_HIGH` / `ACTION_MEDIUM_HEAL 20`
· `ACTION_MOVE` / `ACTION_CRITICAL_HEAL 30` · `ACTION_INTERRUPT 40` · `ACTION_DISPEL 50` ·
`ACTION_RAID 60` · `ACTION_EMERGENCY 90`.

Half-step values (`19.5`, `39.5`) are collision breakers, not design statements.

## Registration

Objects are created by name through `NamedObjectContext<T>` (`src/Bot/Engine/NamedObjectContext.h`).
`SharedNamedObjectContextList::Add` flattens every context's `creators` into one static map per class,
**last writer wins**. The class context is added last, so registering a name there is a per-class
override (Ritual of Souls uses this); a raid context re-registering a generic name (`reach melee`)
replaces it for every bot in every fight. There is no per-instance override, and `MovementAction`'s
destination members are non-virtual, so encounter movement is its own node
([Mimiron](../raids/ulduar/mimiron.md#two-dodges-fought-over-the-fire)).

**Names are resolved at runtime and fail silently** — see
[pitfalls.md](pitfalls.md#names-fail-silently-at-runtime).

**A node's prerequisites come from whichever action-node factory `Engine::Init` merges last**:
strategies merge in name order, and within one a factory added later (a subclass's after its base's)
wins. `BalanceDruidStrategy`'s `cyclone on cc` and `entangling roots on cc` need `moonkin form`, the
generic druid nodes `caster form`: read the spec's own factory, and the trace's PREREQ rows, before
building on a generic node's prerequisite.

Per-raid wiring is four edits: `src/Ai/Raid/RaidStrategyContext.h` (key → strategy),
`src/Bot/Engine/BuildSharedTriggerContexts.cpp`, `BuildSharedActionContexts.cpp`, and the map →
key entry in `InstanceStrategyByMap()` (`PlayerbotAI.cpp`), from which `GetInstanceStrategies()`
derives its list. `ApplyInstanceStrategies` strips every instance strategy, then adds the one
matching the current map to both the combat and non-combat engines, so its nodes run out of combat
too; the dead engine gets none. It runs on login (the `PlayerbotAI` constructor,
`PlayerbotRepository::Load`), every teleport (`HandleTeleportAck`) and every strategy reset
(`ResetStrategies`, `SelectiveResetStrategies`).

Naming: strategy keys are bare lowercase (`"blacktemple"`); triggers and actions are lowercase,
space-separated, boss-prefixed; multiplier classes are `{BossName}{Purpose}Multiplier`.

The module has **no `CMakeLists.txt`** — AzerothCore globs `modules/*/src` recursively and adds every
subdirectory to the include path, so new files need only a cmake re-configure. Splitting a large
file is free if you keep an umbrella header (`UldActions.h`) that includes the parts: contexts and
registration maps then need no edits.

A context splits the same way: the root `NamedObjectContext` copies each part's `creators`, as
`SharedNamedObjectContextList::Add` does, so the registration sites still name only the root. Log a
key two parts both register when copying; pblint cannot see that collision.

- pblint assigns a `creators["..."]` key to the last one-line `class X : public NamedObjectContext<…>`
  above it in the same file, so a part keeps its constructor inline on that declaration in its header.
- Headers collide case-insensitively on Windows and macOS (raid `ToC*.h` vs dungeon `TOC*.h`): name a
  new one so no other header matches ignoring case, or include it by path.
- An anonymous namespace doesn't shield a type name: a `struct BotState` there makes every use
  ambiguous against `PlayerbotAI.h`'s `enum BotState` and fails to compile. Prefix per-encounter
  state types with the stem (`SgBotState`).

## Trigger semantics

- `BuffTrigger::IsActive` fires when the named aura is **missing**. With no such self-aura
  (`"bloodthirst"`, `"whirlwind"`) it is permanently active — read it as "always try this".
- `DebuffTrigger::IsActive` fires when the debuff is missing from the current target. It cannot drive
  a stack ramp or pace a cooldown, because it goes quiet the moment the aura lands.
- `beforeDuration` (ms, default 0) is the refresh window on both. **0 is a real choice, not an
  oversight**: priest DoTs must expire before re-applying, rogue sets 2000 on Slice and Dice / Hunger
  for Blood / Rupture on purpose. Do not "make them consistent". **Set it on trigger and action
  alike**: `BuffTrigger::IsActive` and `CastAuraSpellAction`/`CastBuffSpellAction::isUseful` both go
  through `BuffBelowRefreshTarget`, so the action vetoes an early refresh its trigger proposes
  ([paladin](../classes/paladin.md)'s Holy Shield).
- **A recast restarts a non-stacking DoT's tick timer** (`Spell::DoSpellHitOnUnit`, `StackAmount < 2`),
  so a refresh window throws away the elapsed part of the current tick. Ticks stop at
  `AuraEffect::GetTotalTicks()` (max duration / interval, floored); once `GetTickNumber()` reaches it,
  the rest of the aura is dead time and a recast is free.
- `DebuffTrigger`'s `needLifeTime` is a **time-to-die** test —
  `target->GetHealth() / AI_VALUE(float, "estimated group dps")` — not a DoT-remaining test.
  Overriding `IsActive()` to call `BuffTrigger::IsActive()` throws that guard away.
- `BoostTrigger::IsActive` needs the buff missing **and** either a Player target or `balance <= 50`.
  `BalancePercentValue` is the living group's average level × min(members, 10) over the attackers'
  levels, elites ×3 and world bosses (rank 3) ×20, capped at 200: a lone level-83 boss against a
  level-80 raid is 800 / 1660 ≈ 48, so it fires on a raid boss from the pull, and on trash only
  against seven or more level-80 elites. To place such a cast in a burst window instead, re-key to `SpellNoCooldownTrigger` and let
  `BurstWindowStrategy` place it.

## Multiplier semantics

Multipliers multiply, so independent gates AND together for free — the shared burst gate and a
per-boss lust gate compose with no coordination. Returning `0.0f` is the standard veto idiom, and it
is **final**: no later multiplier can hand the action back, so a rule phrased as "allow X here" only
works if nothing else already vetoed X. Encounter rules combine the same way, so two `OwnMovement`
rules with different `keep` families on disjoint predicates keep `Reach` for one duty and hold it for
another ([the Lich King](../raids/icecrown-citadel/the-lich-king.md)). Traces credit the veto to the first rule or multiplier that
zeroed it, in declaration order, so wiring order decides attribution.

`dynamic_cast` is the identification mechanism, and **must be narrow**: cast to the concrete action
(`CastMisdirectionOnMainTankAction`), never a shared base like `BuffOnMainTankAction` — that base
also carries Beacon of Light, Sacred Shield, Earth Shield, Thorns, Lifebloom, Renew, Power Word:
Shield, Fear Ward and Tricks of the Trade, a bug the Naxx work had to undo. A guard that zeroes
targeting while the target is wrong must exempt the encounter's own picker, or it vetoes the one
node that would fix the target
([Thorim](../raids/ulduar/thorim.md#the-arena-adds-and-what-to-kill-first)).
Unlike creator-name strings, a `dynamic_cast` mistake fails at **compile** time.

At scale, match on `getName()` instead: `CastSpellAction`'s constructor passes the spell name to
`Action(botAI, spell)`, so the name is a reliable identifier and does not require including 25 class
headers. Racials and trinkets follow the same convention (`"berserking"`, `"blood fury"`,
`"use trinket"`). A rule matches `getName()` too, so it lists the name a class reports, which pblint
resolves against the literal its constructor passes the base plus any suffix the base's `getName()` adds
(`tree form` reports `tree of life`, the paladin's `beacon of light on main tank` `beacon of light`,
`CastSnareSpellAction` appends ` on snare target`). A creators[] key also passes pblint, even when its class
reports another name: a rule listing `concussive shot` matches nothing. A name several classes report
(`cleanse disease`, `cleanse poison` and `cleanse magic` all report `cleanse`) vetoes them all: for
one, a narrow `dynamic_cast` multiplier on the concrete class (Rotface's `icc rotface self cure`).

**A multiplier sees the action's declared target, not its pick.** `Action::GetTarget()` reads the
value `GetTargetName()` names, by default `"self target"` (`CastSpellAction` overrides it to
`"current target"`). An action that picks its target in `Execute` therefore shows the bot itself and
passes any guard keyed on the target, which is how Anub'arak's guards let their own picks through.

**Test the action before resolving anything.** `Multiplier::GetValue` runs on every popped action that
passed `isUseful()`, so a multiplier that looks up a boss first pays that lookup for every rotation
spell that falls through — one Ulduar chain pass reached roughly 150 line-of-sight raycasts before
anything returned a verdict, and every verdict was 1.0. `MovementAction` and `CastSpellAction` are
**disjoint** families, so where everything a multiplier suppresses is one or the other, one
`dynamic_cast` each way up front replaces the whole chain for the common case. Encounter rules
enforce this order (see [../raids/README.md](../raids/README.md#encounter-rules)); a hand-written
multiplier still has to.

**Multipliers only apply on the queue path.** `PlayerbotAI::DoSpecificAction` goes through
`Engine::ExecuteAction`, which runs `isUseful()` and `isPossible()` and then executes — no multiplier
chain. So a guard can only ever silence nodes that arrive through the queue, typically the class
ones; anything an encounter fires directly is immune to it by construction. Build the encounter's own
suppression into the action, not into a multiplier that will never see it.

**A bot with no target runs the non-combat engine, in combat too.** Only `AttackAction::Attack`
(which calls `ChangeEngine(BOT_STATE_COMBAT)`) or a pull enters the combat engine; `invalid target` is
true for a null target, and `drop target` (99) always switches to non-combat. There the bot buffs and
heals and never fights, without the combat-only mana cooldowns and potions. So **a veto that covers
targeting must be paired with a node that assigns one**: `DpsAssistAction` and `TankAssistAction` are
how a bot gets a target at all, and zeroing them with nothing behind them strands every bot — Vezax
did this for two pulls that ended at 99% boss health. The trace tell is a `covdef` with no `c`
engine. A rule wider than its assigning node strands the bot the same way in the gap, so key an
`OwnTargeting` predicate on `resolver != nullptr`. A fight that owns targeting and hands a healer none
strands it the same way (Yogg-Saron's phase 3 healers ran dry); in raid boss fights
`raid healer engine` covers that ([../raids/README.md](../raids/README.md#targeting-the-whole-fight)).

**A multiplier that leaves a bot one boss action needs that action's trigger in exactly the same
state**, or the bot runs nothing and stands still: the Blood Prince Council's plain Ball of Flame
victim did, its trigger also wanting Taldaram empowered. Derive both from one helper.

**A direct-attack action is the pet's only sender**: no generic strategy wires `pet attack`. Command
the pet before the "already on the pick" early return, and let the trigger also fire while the pet is
off the pick.

## Casting

- `PlayerbotAI::CanCastSpell` builds its probe with `TRIGGERED_IGNORE_POWER_AND_REAGENT_COST` and
  whitelists `SPELL_FAILED_OUT_OF_RANGE` and `SPELL_FAILED_NOT_SHAPESHIFT`, so `isPossible()` never
  checks mana, rage, runes or form, and `CastSpell` never shifts form.
  **Resource and pacing gating must live in a trigger, not in the action**, and a readiness election
  or duty pick (who interrupts this cast, who Cyclones) tests the cost itself, and the form with
  `SpellInfo::CheckShapeshift(bot->GetShapeshiftForm())`, or a bear-only Growl, a stance-locked
  Taunt or Hamstring, or a cat or Tree of Life druid's Cyclone wins the pick and fails every tick. A
  known pet spell (Spell Lock) answers true before any cooldown or range check, and `CastSpell` casts it as the bot, so test the bot's own
  cooldown and range. `CanCastSpell` does refuse during the GCD (`Spell::CheckCast`, strict), so a
  pick made on it flips every GCD: test `GetSpellHistory()->HasCooldown` instead.
- `CastSpell(spell, unit)` on a `TARGET_FLAG_DEST_LOCATION` spell sets the destination to the unit's
  position, so a bot casts a ground-target spell (Mass Dispel) by picking a player.
- `CastSpell` selects and faces the target before it fails, and restores the old selection only on
  success, so a taunt or other cooldown cast not gated on `CanCastSpell` plus the DBC range re-faces
  the bot every tick and leaves it holding an aim it cannot reach
  ([Yogg-Saron](../raids/ulduar/yogg-saron.md#threat-the-redirects-are-fine-the-taunt-budget-does-not-stretch)).
- `PlayerbotAI::HasSpell` reads the spell map, where a passive talent never lands
  (`Player::_addTalentAurasAndSpells` only casts its aura): test those with `HasTalent`
  ([warrior](../classes/warrior.md)'s Improved Slam).
- There is no cast-while-moving model and no spell queue: any cast-time spell is refused outright
  while moving (see [pitfalls.md](pitfalls.md#a-moving-bot-cannot-cast)), and casts are never clipped
  — the AI yields while `SPELL_STATE_PREPARING`. Deliberate clipping needs an explicit
  `cancel channel` node.
- `CastTimeStrategy` multiplies relevance by 0.1 when the cast would outlast the target, but
  multipliers run **after** the pop (`Engine::DoNextAction`): the popped action still executes at any
  relevance above 0, so this reorders nothing and there is **no execute-swap to an instant**. Only
  `0.0f` changes what is cast.
- `HasAura(..., maxStack = false, maxAuraAmount = -1)` is a **presence** check, not a stack check.
- `CastBuffSpellAction` resolves the highest known rank by parsing the `Rank N` subtext, so spell ids
  never need hardcoding.
- `GroupBuffSpellAction` checks and casts the group variant (Prayer of Fortitude, Gift of the Wild,
  Arcane Brilliance, ...) when the target already wears it: since core PR #27419 an equal-amount,
  shorter aura from the same `EXCLUSIVE_HIGHEST` group is refused (`SPELL_FAILED_AURA_BOUNCED`).
  Checking the single spell made every refresh impossible, so `rebuff` found no buff work and ended
  at once.
- A paladin aura's class action (`CastBuffSpellAction`, `isOwner` false) checks the aura by name, so
  it refuses while another paladin's aura of that name is on the bot, even without the bot's own: an
  elected holder keeps its current aura instead of stacking a stripped duplicate.
- `PlayerbotAIBase::YieldThread` *raises* `nextAICheckDelay` to the react delay whenever it is lower,
  so `SetNextCheckDelay(0)` written inside an action is overwritten before the tick ends. To let an
  off-GCD ability share a tick, return `false` from `Execute` — `DoNextAction` only breaks on `true`.
  Two consequences: the debug log reads `A:<name> - FAILED` for a cast that went out, and the node's
  alternatives get pushed.

## Healing

- The four party health bands are **nested, not exclusive** — all pass `minValue = 0`
  (`PartyMemberLowHealthTrigger` and its subclasses, `src/Ai/Base/Trigger/HealthTriggers.h`). A target
  at 20% fires critical, low, medium *and* almost-full at once; only relevance separates them.
- A creature with `CREATURE_TYPE_FLAG_TREAT_AS_RAID_UNIT` (Valithria) passes `Unit::IsInRaidWith`,
  so raid-targeted helpful spells (Beacon of Light, `TARGET_UNIT_TARGET_RAID`) can be cast on it.
- Config defaults (`PlayerbotAIConfig::Initialize`): critical 25, low 45, medium 65, almostFull 85,
  lowMana 15, mediumMana 40, highMana 65, saveManaThreshold 60, healDistance 38.5. Note `"high mana"`
  tests mana **< 65%** despite the name; `"target critical health"` is 20%, not 25%.
- `HealerAutoSaveManaMultiplier::GetValue` (`src/Ai/Base/Strategy/ConserveManaStrategy.cpp`): above
  60% bot mana always returns 1. Below, it vetoes a `CastHealingSpellAction` when target HP ≥ 65 and
  (`lossAmount < estAmount` or efficiency ≤ MEDIUM), and when target HP ≥ 45 and (same, or efficiency
  ≤ LOW), where `lossAmount = 100 - targetHealthPct`. Tanks get `estAmount / 1.5`. Efficiency ranks
  (`HealingManaEfficiency`, `PlayerbotAIConfig.h`): VERY_LOW 1, LOW 2, MEDIUM 4, HIGH 8, VERY_HIGH
  16, SUPERIOR 32.

  **This metadata is a functional gate, not documentation.** A wrong `estAmount` or efficiency takes
  a spec's main heal offline exactly under mana pressure — it did so for paladin Holy Light,
  priest Flash Heal and shaman Healing Wave.
- **`PartyMemberToHeal::Calculate` returns a single unit** — `argmin(healthPct + distance/10)` across
  the whole raid. Every action bound to it competes for that one target, so anything that lowers
  damage taken without raising health % (a shield, an absorb) leaves the same unit winning the scan
  until the effect expires.
- **A heal absorb keeps its target reading full health.** `PlayerbotAI::UpdateAI` cancels a
  preparing single-target heal on a full-health target and refunds the GCD, except on a target
  carrying `SPELL_AURA_SCHOOL_HEAL_ABSORB`; without that exception every cast-time heal on it recasts
  each tick and nothing lands.
- A group scan's range is `HealDistance` 38.5, not `SpellDistance`: `botAI->GetRange("heal")` returns
  it unless a `range heal` command stored a per-bot value. Null-check `bot->GetGroup()` and LOS-test
  while you are in there.
- `AoeInGroupTrigger::IsActive` (`HealthTriggers.cpp`) needs ≥ 3 healable members: threshold 3 (≤5),
  `min(half,4)` (≤10), `min(half,6)` (≤25), `min(half,8)` above, against the `"aoe heal"` count
  (`AoeHealValue`: hurt members inside `HealDistance` and in LOS). The two move every healer's group
  heal (Chain Heal, Circle of Healing, Prayer of Healing, Wild Growth, Tranquility) and must change
  together ([shaman](../classes/shaman.md)). The threshold and the
  counting value must measure the **same population** — `CountHealableGroupMembers` counts alive
  members inside `HealDistance`, `GetNearGroupMemberCount` uses `SightDistance` and counts the dead.
  Mixing them makes the threshold unreachable in a spread 25-man.
- `PartyMemberValue` derives from `UnitCalculatedValue`, not `Qualified`, so per-spell target
  filtering must be a **second registered value name** (`"party member to protect no tank"`), not a
  qualifier.
- A derived `InitTriggers` **cannot remove a base-class node**. The only mechanism is relocation:
  strip it from the base and re-add it verbatim in each sibling that wants it.

## Strategy assignment

`AiFactory::AddDefaultCombatStrategies` (`src/Bot/Factory/AiFactory.cpp`) builds each bot's combat
strategy set. The always-on list is `racials`, `chat`, `default`, `cast time`, `potions`, `duel`,
`boost`, `burst` — skipped for battlegrounds. Spec sets follow per class; healers add `save mana` and
`healer dps`.

A dead bot runs only `dead`, `stay`, `chat`, `default` and `follow` (`AddDefaultDeadStrategies`), so
Reincarnation and a Soulstone (`self resurrect`) fire where no encounter rule reaches: a Mimiron
shaman stood up in the Water Spray lane that had just killed him and died again. Death strips
every aura not passive or death-persistent (`Unit::RemoveAllAurasOnDeath`), so a resurrected bot
comes back without its raid buffs
([Yogg-Saron](../raids/ulduar/yogg-saron.md#melee-mitigate-in-phase-1-and-leave-after-it)).
The class buff triggers (blessings, Fortitude, Mark of the Wild) sit in the
non-combat strategies, so a bot battle-rezzed mid-fight stays unbuffed until
it ends; Iron Assembly rebuffs a risen tank itself.

Every strategy is switchable per bot with `strategy -<name>`. Strategies from a sibling context (e.g.
warlock curses) evict each other, even within one `addStrategiesNoInit` list: the last one wins.

**Instance strategies are location-derived and must never be restored from persisted per-bot data.**
`PlayerbotRepository::Load` runs after `ResetStrategies()` and `ClearStrategies` wipes the
map-derived strategy, so a saved string re-applied verbatim resurrects the previous instance's
strategy — bots last saved in Serpentshrine arrived in The Eye still carrying `ssc` and fired no Void
Reaver triggers. `Save` filters those out; **everything else in the string is permanent.** It writes
the combat, non-combat and dead lists to `playerbots_db_store` on logout and `Load` replays them, so
`ChangeStrategy` on a class strategy outlives the fight, the session and the binary, and the sibling it
evicted never returns from the factory defaults. One AQ40 visit left a hunter carrying `rnature`
instead of `bdps` across a rebuild and a restart. Suppress with a multiplier instead; only a DB update
or `reset botAI` undoes one. **Run a SQL migration of those rows with the worldserver down**: a bot
online when the row changes writes its in-memory list back over it on logout. Rows outlive a deleted
character, and a restart can hand its guid to a new character, which then loads them.
