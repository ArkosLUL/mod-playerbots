# Raid strategies — shared conventions

Per-raid encounter knowledge lives in the files below; this one holds what applies across all of
them. Engine mechanics are in [../engine/action-selection.md](../engine/action-selection.md); the trap
catalogue every boss strategy keeps rediscovering is [../engine/pitfalls.md](../engine/pitfalls.md);
vehicles, movement stability, reach and per-raid cost are in
[../engine/raid-mechanics-lessons.md](../engine/raid-mechanics-lessons.md).

## Raid docs

| Doc | Raid |
|---|---|
| [eye-of-eternity.md](eye-of-eternity.md) | Eye of Eternity — Malygos |
| [naxxramas.md](naxxramas.md) | Naxxramas |
| [obsidian-sanctum/](obsidian-sanctum/README.md) | Obsidian Sanctum, Sartharion and the drakes alone |
| [onyxias-lair.md](onyxias-lair.md) | Onyxia's Lair |
| [ruby-sanctum/](ruby-sanctum/README.md) | Ruby Sanctum |
| [sunwell.md](sunwell.md) | Sunwell Plateau |
| [tempest-keep.md](tempest-keep.md) | Tempest Keep — The Eye |
| [vault-of-archavon.md](vault-of-archavon.md) | Vault of Archavon |
| [ulduar/](ulduar/README.md) | Ulduar, a file per boss |
| [trial-of-the-crusader/](trial-of-the-crusader/README.md) | Trial of the Crusader, a file per boss |
| [icecrown-citadel/](icecrown-citadel/README.md) | Icecrown Citadel, a file per boss |

## File layout and wiring

A raid is a folder under `src/Ai/Raid/<Raid>/` mirroring `src/Ai/Raid/Gruul/`, the reference
implementation: `<X>Strategy`, `<X>Triggers` + `<X>TriggerContext.h`, `<X>Actions` +
`<X>ActionContext.h`, `<X>Multipliers`, `<X>Helpers`, and `<X>ValueContext.h` for cached lookups.
Ulduar, ToC, ICC, OS and RS give each boss a folder ([shape](#boss-folder-shape)), put what no encounter
owns in `Shared/` and the raid-wide stems in `RaidWide/`, and keep thin umbrella headers
(`UldActions.h`) at the raid root that include the parts, so contexts and registration maps need no
edits. There is
no `CMakeLists.txt`: the core globs `src/**` and puts every source subdirectory on the include path,
so a new directory needs no build file and includes stay flat (`#include "EoEData.h"`).

Four registration sites: `RaidStrategyContext.h` (key → strategy), `BuildSharedTriggerContexts.cpp`,
`BuildSharedActionContexts.cpp`, and the map → key entry in `InstanceStrategyByMap()`
(`PlayerbotAI.cpp`). Its nodes run out of combat too
([registration](../engine/action-selection.md#registration)). A value context adds a fifth,
`BuildSharedValueContexts.cpp`; pblint does not check value names.

Naming: strategy keys are bare lowercase (`"blacktemple"`); triggers and actions are lowercase,
space-separated and boss-prefixed; multipliers are `{BossName}{Purpose}Multiplier`.

**Encounter definitions** (`Raid/RaidEncounter.{h,cpp}`) replace that wiring for Ulduar, ToC, ICC,
EoE, OS, RS, Onyxia and Naxx. One file per boss, `<Boss>Definition.cpp` in its boss folder or
`<Raid>Definition_<Boss>.cpp` in `<Raid>/Definition/`, declares:

- **rows**: trigger class, action class, priority, `EncounterRow::Mover`. Each name is typed once, as
  the class's `Name` constant; a class built under several names (`BossNatureAspectHoldMultiplier`)
  takes them from the row. Back-to-back rows on one trigger share its node, and a row on an action a
  shared context registers (`Node<T>("rear flank", …)`) registers only its trigger;
- its [encounter rules](#encounter-rules) and hand-written multipliers;
- a **tick**, run by `Strategy::OnTick` once per engine tick, inside the `RaidObs::BotContext` and
  before the triggers, while the gate is open. Housekeeping (trace notes, latch writes), and in a
  [split boss folder](#boss-folder-shape) every shared-state write, goes there, never into a
  predicate a cheaper check may skip, and tests cheap instance state before any sweep. Not `neglect
  threat`: `ThreatMultiplier` clears it on every read, once per action, so a multiplier seeing every
  action (`AnyAction`) sets it;
- an **`OnFightEnd`** reset of per-instance state, run once per instance by the first bot tick that
  sees the gate stop being live (wipe or kill);
- its encounter id and the trace name `RaidObs::NamePull` files the pull under.

The raid lists its definitions once (`<Raid>Definitions.h`); its contexts and strategy build from
the list. All of it sits behind the boss's **encounter gate**: `BossStateGate` is open only while the
boss is `IN_PROGRESS` (and outside an instance), so trash and the time between pulls run none of it.
"Live" means `IN_PROGRESS`. Items declared inside `e.BetweenPulls(where, define)` also run while the
boss isn't `DONE` and no other encounter is `IN_PROGRESS`, if `where(bot)` holds: pre-pull staging, a
resistance aura raised once the boss is in range, trash its code handles, undoing what a fight left
on a bot. `where` runs on every check of those items, so it is a position against a constant, the
bot's own state or a lookup by guid, never a search, and its radius covers every spot the items send
bots to before the pull. The gated trigger (`EncounterGatedTrigger`) copies the inner trigger's name and check interval,
hands out `EncounterTriggerPassId`, and calls `RaidObs::NamePull` when it fires while live.

`e.Multiplier<M>` acts while the gate is open, `e.LiveMultiplier<M>` only while live. A boss whose
state moves after its pull, or never reaches `IN_PROGRESS`, takes its own gate that also opens on its
fight: Festergut and Rotface go `IN_PROGRESS` about 7 s in, when Putricide reaches his balcony point,
and Algalon 14 s after his engage (1.5 s on a re-pull), so theirs also open on the boss in combat;
Flame Leviathan only ever sets `SPECIAL`, so his opens on that. An encounter with no boss state takes
`UnitGate<entries...>`: open while one is alive on the bot's map, live while it fights the bot or a
member of its group.

Gate on the fight, not the unit: a drake Sartharion calls in never starts its own encounter, so OS
mechanics sit in his definition, while a drake pulled alone starts one and closes his gate. A node
that also serves another encounter is built once per encounter under that encounter's prefix (OS's
realm kill order and portal exit), or stays in the strategy, outside every gate, after the
definition's nodes; check equal-priority order.
Multipliers not tied to one encounter (`UldThreatRedirectMultiplier`, `UlduarBurstWindowMultiplier`,
Naxx's redirect and burst multipliers) stay raid-wide and ungated.

`Engine::addStrategy` / `removeStrategy` rebuild every node and multiplier, so swapping per-boss
strategies at runtime is not an option; that is why one raid strategy registers every boss behind
gates.

**ToC** has one definition per stem behind its own gate, `ToCGate`, which reads the
`GetData(TOC_DATA_INSTANCE_PROGRESS)` stage
([trial-of-the-crusader/](trial-of-the-crusader/README.md#code-layout) says why not `BossStateGate`).

Nothing enforces that the registration sites agree, so run `tools/pblint/pblint.py` over what a
commit touches: it cross-checks all four, and every trigger and action name besides, definition rows
included. It only proves the name resolves — `postmortem.py --coverage` says whether the node then
did anything.

### Moving a boss onto a definition

Give its classes `Name` constants, write its definition, list it, and call its `AddTriggerNodes` /
`AddMultipliers` at its old spot in the strategy, which keeps node and veto order; then delete its
creators and the hand gating the definition replaces.

- A multiplier becomes rules only where they are exactly equivalent; otherwise it stays hand-written,
  keeps its name and declares its families. `Multiplier<M>(families, args...)` passes constructor
  arguments (the nature aspect hold). A guard whose boss helper keeps state across ticks, or that
  sets `neglect threat`, is never equivalent (Naxx: all but Grobbulus).
- A branchy multiplier splits into several rules under its one name, in its old order; check that no
  early `return 1` in the original shields an action a later rule would zero (Hodir's Flash Freeze).
- A role no `Role` bit expresses goes in the predicate. `Role::NonTank` and `Role::Dps` (`IsDps`, the
  bot's dps strategy) exist for Auriaya and Freya.
- Housekeeping found in a read moves to the tick behind the same per-instance throttle, with any
  lookup after the throttle check (Flame Leviathan, Mimiron, Algalon, Yogg-Saron, Thorim).
- An old multiplier's cache becomes a per-bot, per-tick `thread_local` cache in the predicate
  (Razorscale, `GetMalygosAggro`), or in the boss's `Util` when hand-written guards share it
  (`SartharionSnapshotFor`).
- An old name list matches `getName()`, not the registered name: `taunt on snare target` is named
  `taunt`, so every list caught it and the Taunt family missed it until it was added.
- A class named otherwise than its registration takes the registered name, unless its base reads the
  name (`HasAuraTrigger`'s aura, `MoveInsideAction`): then `Name` only registers.
- To hoist a helper while another session edits one of its call sites, alias the old name in the
  header (`inline constexpr auto& OldName = NewName;`) so the dirty file needs no change.

Not migrated, by choice: Naxx's per-node helper copies, the threat redirect trio, and the Four
Horsemen lookup ([naxxramas.md](naxxramas.md#four-horsemen)).

## Boss folder shape

The shape gives shared state one writer, the tick, so no answer depends on which bot's query ran
first, and keeps any file from growing into a brain of several thousand lines.

A boss folder holds per definition stem (a stem without one keeps its class files and a `Common`;
its state and tick join a definition stem's; a stem with no shared state, Kologarn, has no State,
StateWrite or Tick files and no `e.Tick`, a memo going in its `Common`):

| File | Holds |
|---|---|
| `<Stem>Definition.cpp` | rows, rules, `e.Tick` and a wrapper that only calls ticks |
| `<Stem>{Actions,Triggers,Multipliers}.{h,cpp}` | thin classes; row classes stay in the `.h`, which the botobs naming tests parse |
| `<Stem>State.{h,cpp}` | state structs, the store, a `const` read accessor, named setters |
| `<Stem>StateWrite.h` | the `extern` store and mutable access, for `State.cpp` and `Tick*.cpp` only |
| `<Stem>Tick*.cpp` | one tick per definition; definitions sharing a gate get one `e.Tick` calling each stem's tick in the order they read each other |
| `<Stem><Job>.{h,cpp}` | one per job (kite, tanks, healing, …): its decisions, including those actions and triggers make today |
| `<Stem>Common.{h,cpp}` | lookups and geometry several jobs share |
| `<Folder>.h` | the folder's face, once outside code calls in: the only header that code includes, besides class and planner headers; it re-exports what that code calls into the namespace it used (`using IccMarrowgar::Name;`, for ToC inside `TrialOfTheCrusaderHelpers`), so a split edits nothing outside |
| `<Stem><Planner>.h` | a pure std-only planner with a `tools/nativetest` test |

An extra definition stem's files sit in `<Folder>/<Stem>/` (the longest stem the name starts with);
the main stem's, and a stem's without a definition (`SindragosaAdds`, `LichKingLate`), in the
folder. Each level keeps the face and its `*Definition.cpp` and groups the rest: `*State`,
`*StateWrite` and `*Tick` in `State/`, `*Actions`, `*Triggers` and `*Multipliers` in `Classes/`,
everything else in `Jobs/`.

`Shared/` and `RaidWide/` files keep the raid prefix (`ToCStagingDefinition.cpp`). Includes are bare
names, never a path (`State/` is in every boss folder), so a file name is unique in the module
ignoring case (a case-only clash breaks Windows and macOS), a header's against the core's and other
modules' too. An external-linkage name sits in a
namespace naming the folder (`IccMarrowgar`) or carries the folder's or a stem's name
(`IccMarrowgarDefinition`; `ToCGormokDefinition` in `NorthrendBeasts/`): several bosses define
`Refresh` or `StateFor`. A folder's stems share its namespace, so a helper two stems copied lives
once, in a `Common` both include. No file's dynamic initializer reads another file's namespace-scope
object built at run time (`CHAMPION_ENTRY_SET`): the order across files is unspecified.

| Write | Lives in |
|---|---|
| Shared election: stored, read by other bots (duties, phase reads, plans) | the tick, behind exactly its consumers' role, phase and heroic guards (one already there keeps its own), keeping its per-instance per-ms memo |
| Bot-private latch: only its own bot writes it, one keyed on query arguments included | its job query or the tick (the tick once other bots read it); a query's in the bot's slot: `Mine(self)` in `State.cpp` creates it, `MineOf(self)` reads it; the tick's may be a per-guid map; one traced in an `ObsGuidMap` or `ObsGuidSet` stays there, written by the tick or a `State.cpp` setter |
| First-asked clock: shared, started when a guard first asks | the tick, behind that guard |
| Memo of a pure function of state and world | a `thread_local` keyed by (instance, ms) plus whatever else the answer depends on (bot, group, unit), outside the store |
| Latch or memo in an action's or multiplier's member that only it reads | stays a member |
| Action claim (`Claim…`/`Release…`/`Note…`), an action's write to its bot's slot included | a named setter in `State.cpp`; one invalidating an election reruns it, none calls the refresh or checks freshness |
| Script event | a named `On…` setter |
| RaidObs note | where its value is computed; a value stored only for the trace, the tick |
| Group or world state (main tank flag, raid icons, pet orders) | an election a query hid: the tick; an action's own effect: the action |
| Gate memo | exempt |
| Raid-level writer (ToC `FactionChampionsTakePullRequest`, `UpdateToCStagingPark`) | the strategy's `OnTick`, ungated, after the definition loop |

A tick never changes strategies: `Engine::addStrategy` re-inits the map `OnTick` loops over, so a
wipe reset's `ChangeStrategy` stays an action. The read accessor `Find`s, never `For`s, and returns
null unless the encounter is live, as the lazy writer it replaces checked, and the state fresh: a
stamp a few refresh periods old reads as missing (Jaraxxus: 1 s on a 200 ms scan). A state with no
refresh scan (script events and latches, Vezax) checks only live; a reader outside the live window
(Gunship's cannon seating before the pull) gets a freshness-only accessor and checks live itself. A
reader outside the folder, the dead engine's included (it never ticks), works on stale or missing
state. A job keeps the code that writes its slice as a function taking `State&` (`ScanColdflame`,
`UpdateStand`): only the tick holds a mutable state to call it with.

pblint enforces the shape: `boss-namespace` (also a function defined twice in a folder's namespace:
pb-check never links), `boss-shape` (no `mutable`, no `const_cast`) and `boss-layout` (each file
where the layout puts it, no include with a path) in a boss folder,
`state-write` everywhere, `include-guard` and `file-name` uniqueness, and `file-size` in the raids
`SHAPE_RAIDS` lists: over 1,500 lines warns, a file over 3,000 that grew against `--base` (default
`HEAD`; `merge-lane.sh` passes the merge-base) fails. Setter call sites are reviewed by hand.

## Priority conventions

| Band | Use |
|---|---|
| `ACTION_RAID` (60) | role assignments, target selection, positioning |
| `ACTION_RAID + N` | stagger within a boss — flat priorities leave ordering to vector insertion order |
| `ACTION_EMERGENCY + 6` (96) with `MOVEMENT_FORCED` | emergency hazard dodge (ZA precedent) |

Class dispel nodes sit **below** `ACTION_RAID` (mage 40, druid 57), so any raid positioning node
outranks them. A boss whose mechanic is a dispel race needs its own dispel action above 60 — Heigan's
sits at `ACTION_RAID + 5`.

## Threat redirect — the rubric

Quoted verbatim because three separate encounters re-derived it:

> The generic node already redirects to the main tank at the pull. A dedicated action only earns its
> keep when **the target is not the main tank**, or **the moment that matters is not the pull**.

And its corollary, which matters more:

> A veto only earns its keep where the main tank is *reliably* wrong. Vetoing an encounter that is
> merely *imperfect* for the MT turns hunters and rogues into dead weight.

Three timing flavours cover everything seen so far, all from the Black Temple pattern: **pull** (boss
above 95% health), **phase transition** (timer- or state-based), and **multi-tank assignment** (index
the living hunters/rogues and map each to a tank).

`RaidRedirectThreatAction` (`Raid/RaidRedirectThreat.{h,cpp}`) is the **only redirect base covering
hunters *and* rogues** — every BT/SSC/TK/SWP/Hyjal/ZA action is hunter-only. A rogue casts Tricks of
the Trade and stops there (it redirects everything for 6s); a hunter casts Misdirection then dumps
`steady shot` to spend the three charges. Subclasses implement only `GetRedirectTank()` and
`GetThreatDumpTarget()`; Naxx, OS, VoA and Hodir do.

Vetoes must `dynamic_cast` to the **concrete** actions (`CastMisdirectionOnMainTankAction`,
`CastTricksOfTheTradeOnMainTankAction`), never the shared `BuffOnMainTankAction` base, which also
carries Beacon, Earth Shield, Thorns and Lifebloom
([../engine/action-selection.md](../engine/action-selection.md#multiplier-semantics)). Any new
boss-scoped redirect action needs its matching veto entry removed or narrowed, or the two fight each
other.

Both presume threat sticks: **a mob that wipes its own threat table has no redirect and no
taunt answer** ([../engine/raid-mechanics-lessons.md](../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)).
Look for `DoResetThreatList` / `SelectTargetFromPlayerList` in the script first — Freya's Detonating
Lashers re-roll every 10s, so ten of them face one 30s cooldown and the answer is geometry (a range
leash), not threat. The same test bounds a taunt: allowlist the adds the encounter **owns**, never
the whole target ladder — taunting a rung borrowed for damage off another tank means owning its
positioning too.

**A taunt swap skips a mob carrying a taunt aura** (`SPELL_AURA_MOD_TAUNT`): one just landed, and
`GetVictim()` catches up only on the mob's next update, so an election reading the victim then
spends a second tank's taunt.

## Encounter rules

Eight encounters independently arrived at **movement suppression** (zero the generic movers while a
positioning action is active, so they cannot drag the bot back), and bosses that own target selection
at **targeting suppression**. A definition declares both as rules: each is a `Multiplier` (traces
credit a veto by its name), and its checks run action, gate, role, then the boss's predicate, a pure
`bool(PlayerbotAI*)`.

| Kind | Blocks | Passes |
|---|---|---|
| `OwnMovement` | every `MovementAction` | the boss's `Mover` rows (or a named subset) and its `keep` families, default `Attack` + `Reach` |
| `OwnTargeting` | named picker families, default `DpsAssist` + `TankAssist` | everything else |
| `Block` | named families and/or action names | everything else |
| `Exclusive` | every `MovementAction`, attacks included | only what it names |

Families come from `ClassifyAction`, the only `dynamic_cast` site, cached per `Action*`;
`RaidEncounterRules.h` lists them, std-only so `tools/nativetest/raid_encounter_rules_test.cpp` covers
the kinds without the server. `Taunt` holds every class taunt action plus `taunt on snare target`,
whatever the role; rarer actions (`killing spree`, `sprint`, a lone `death grip`) and the boss's own
go by name. Two gaps in `OwnMovement`'s defaults: `ReachHeal` is blocked, so add it to `keep` where a
healer must walk to its target (Vezax), and the spell movers (`Charge`, `Blink`, `Disengage`) are
not `MovementAction`s, so they need a `Block`. A hand-written multiplier declares the families it
looks at and sees only those, while the gate is open; `AnyAction` covers one that can zero an item, a
plain `Action` or a threat type (XT-002's, burst lists, AoE holds). A predicate keeps no state, so a
guard caching its boss across ticks (Naxx's helpers) stays hand-written.

### Movement: the only mover left

**The failure mode this creates**: once `CombatFormationMoveAction` is disabled, the boss-specific
action is the *only* thing that can position those bots. If it silently fails — an off-navmesh
`MoveTo`, a `MoveInside` that never returns false — they stand still for the whole fight. Void Reaver
is the case study.

### Targeting: the whole fight

A boss that owns target selection must zero `DpsAssist` and `TankAssist` **for the whole fight**, not
only inside the phase that motivated it.

**The failure mode**: a `choose target` action conventionally returns `false` once the bot already
holds its pick, which `DoNextAction` treats as FAILED (see
[../engine/action-selection.md](../engine/action-selection.md)) — so every settled tick keeps
draining the queue down to `dps assist` at relevance 50. `GeneralFindTargetSmartStrategy`
(`Value/DpsTargetValue.cpp`) ranks by attack range then remaining lifetime with **no current-target
preference**, so a fresh low-health add always outranks a boss. The bot takes the add, the boss
action yanks it back next tick, and it flips forever without landing a cast — in-game it reads as
bots jiggling on the spot. Noth is the case study.

**Whole fight** also rules out the subtler gate: zeroing only while the encounter's own target lookup
returns non-null. That reopens the hole exactly where the encounter node has nothing to say — on
Freya's lasher waves generic assist took over and the off-tank towed ten detonating adds into the
raid stack. Suppressing unconditionally is safe only if the ladder ends in a **terminal fallback**
(the boss), so no role is left nodeless — Freya's main tank had none and held her only because it
pulled her. Without one, an unconditional rule strands the bot with no target source, so gate the
rule on exactly `resolver != nullptr` and list the windows `dps assist` takes as known gaps (ToC,
[trial-of-the-crusader/README.md](trial-of-the-crusader/README.md#targeting-is-direct-no-raid-icons)).

**Healers are the exception: a ladder may give them nothing.** A targetless healer drops to the
non-combat engine (no mana cooldowns, potions, shields or Beacon) and only `dps assist` brings it
back. `raid healer engine` (`RaidHealerEngine.h`, its own strategy context without siblings, or the
raid's strategy would remove it, [pitfalls.md](../engine/pitfalls.md#names-fail-silently-at-runtime)),
added on every raid map by `ApplyInstanceStrategies`, keeps a bot healer on the combat engine in combat while the instance has
an encounter in progress, outside vehicles, and blocks `drop target` on a null target. Strategies that
leave healers targetless, so removing it strands them: Malygos P1, Lady Vashj P2-P3, the Lich King's
Remorseless Winters, Valithria after each portal, Sindragosa's P3 tomb hides, Yogg-Saron P3. Trash
and dungeons are not covered.

## Boss helpers

`GenericBossHelper<BossAiType>` works only when the boss AI class is visible and exposes `events`.
It is **unusable** for Anub'rekhan, Gothik and Heigan (AI class file-local to its `.cpp`) and for any
`TaskScheduler`-driven script. Fall back to the plain-`AiObject` + timer-model shape used by
`GluthBossHelper` and `HeiganBossHelper`.

For a clock every bot in the instance must agree on, keep it in a
[`RaidInstanceState`](#per-instance-state), re-anchored on phase edges with a staleness guard as
`HeiganBossHelper::PhaseStateFor` does. Trigger, action and multiplier each hold **separate** helper
instances ([../engine/pitfalls.md](../engine/pitfalls.md#state-does-not-cross-objects)).

Resolve bosses with `AI_VALUE2(Unit*, "find target", "<lowercase name>")` **only** when the bot is
reliably on that creature's threat list; otherwise use `GetFirstAliveUnitByEntry`
(`src/Util/EncounterHelpers.h`), deprecated upstream
([../engine/pitfalls.md](../engine/pitfalls.md#things-the-bot-cannot-see)). `SetInCombatWithZone()`
in a script's `JustEngagedWith` is what makes `"find target"` work from the pull on some bosses.

## Heroic and 10/25

There is no separate heroic strategy anywhere — difficulty is an instance property and one code path
serves both. What actually differs per mode:

- **Spell ids**, and the mapping is not uniform
  ([../engine/pitfalls.md](../engine/pitfalls.md#detection-that-never-fires)). On Kel'Thuzad only
  Frost Bolt has variants. Use `NaxxSpellIds::HasAnyAura(unit, {…})` rather than a raw id.
- **Add counts and target counts** — ask the map, not the player (same section).
- **Some mechanics exist only in 25-man** (Noth's Blink/Cripple).

Ulduar hard modes are the exception to all of this: they are a **raid choice, not the 10/25 flag**,
so the "heroic comes free" reasoning does not apply. See [ulduar/README.md](ulduar/README.md).

## Anti-fear (`RaidAntiFear.h`)

One shared component in `src/Ai/Raid/`, so no encounter hand-copies its own. Upstream's Hyjal and
Tempest Keep rewrites don't use it: Archimonde keeps upstream's own Tremor Totem code, and Solarian
and Kael'thas get no anti-fear.
`RaidAntiFearTrigger` / `RaidAntiFearAction` / `RaidAntiFearTotemGuardMultiplier` are abstract;
concrete subclasses supply only `FearWindowActive()`.

Behaviour: a **priest** casts Fear Ward (6346) on the group main tank, or the main healer if the tank
already has it; a **shaman** drops Tremor Totem, gated on it not already being out. Consumers are
Onyxia from her phase 3 descent on (Bellowing Roar 18431), Auriaya (Terrifying Screech 64386, fixed
35s cycle so the totem stays up all fight), Yogg-Saron P2/P3 (Malady of the Mind 63830/63881,
Deafening Roar 64189), the Blood-Queen (Incite Terror 73070, from 8 s before each air phase walk
until takeoff), and Spinestalker (Bellowing Roar 36922, from 8 s before the next roar can come until
he casts). A subclass overriding `IsActive`, `Execute` or `isUseful` gives a raid-local change without
touching the shared files: the Blood-Queen's priests that know Mass Dispel ward themselves, then Mass
Dispel the feared (`icc bql mass dispel`).

**Two defects this design exists to avoid:**

1. **`ChangeStrategy("+tremor")` does not work.** `NoEarthTotemTrigger` picks the earth totem by
   first match in `{strength of earth, stoneskin, tremor, earthbind}`, and every shaman spec ships
   with one of the first two — so Tremor never wins. Both strategies also register a node on the same
   `"no earth totem"` trigger at priority 55, so the slot thrashes, and the strategy is never removed
   afterwards, leaking past the instance.
2. **The earth totem slot is exclusive.** Anything that drops Tremor must also suppress the competing
   earth-totem casts for as long as the fear window is open, or the shaman's own strategy re-drops
   Stoneskin on the next GCD. Hence the guard multiplier — the same shape as
   `IllidanStormrageUseEarthbindTotemMultiplier`.

Cast directly and suppress the competition; no `ChangeStrategy`, no persistent state, self-reverting
when the window closes.

**Hunter Aspect of the Wild follows the same shape**: per-boss `BossNatureResistanceTrigger` /
`BossNatureResistanceAction` plus `BossNatureAspectHoldMultiplier` nodes (AQ40's Viscidus and
Princess Huhuran, Kologarn, Freya, Thorim, Emalon, Archavon). The gate is `FindBossByName` + alive +
hostile, so hunters take the aspect when the boss comes into range, not at engage. **Never set
`rnature`:** it is a sibling of `bdps`, so it evicts the combat Dragonhawk node, and
`HunterAspectOfTheViperTrigger` bails out whenever it is set, so the hunter cannot use Aspect of the
Viper and runs dry in every later raid — 59.7% of a 514 s fight and 70.3% of a 363 s one under 5%
mana. Why a stray `ChangeStrategy` outlives the session, and how to migrate the stored rows, is in
[../engine/action-selection.md](../engine/action-selection.md#strategy-assignment). Not yet seen on a
live AQ40 pull.

AQ40's old resistance action also had a priest `+rshadow` branch that never fired: every priest
already gets `rshadow` in the non-combat engine (`AiFactory::AddDefaultNonCombatStrategies`) and the
branch guarded on not having it. Had it fired, it would have loaded a non-combat strategy into the
combat engine for good.

**The paladin resistance auras still have the old defect:** `BossFireResistanceAction`,
`BossFrostResistanceAction` and `BossShadowResistanceAction` add `+rfire`/`+rfrost`/`+rshadow` and never
remove them, evicting the sibling blessing strategy for good. Live at Razorscale, Ignis, Freya,
Mimiron, Sara, Yogg-Saron, Koralon and Toravon; the fix is a per-boss hold multiplier for the paladin
aura slot.

**Explicitly not counterable — do not target:** Insane (63120/64464, AoE charm), Psychosis, Lunatic
Gaze and Induce Madness (sanity drains), and Chains of Kel'Thuzad (28410, mind control — no *fear*
counter applies, but a druid does Cyclone the charmed raider, see [naxxramas.md](naxxramas.md)).
Phase 1 WotLK content — Naxxramas, Obsidian Sanctum, Eye of Eternity, Vault of Archavon — has
**zero** fear mechanics; all 15 Naxx boss spell enums were checked, and Gluth's vanilla Terrifying
Roar (29685) does not exist in this build.

`SPELL_FEAR_WARD = 6346` is defined here, but still duplicated in `KaraHelpers.h` and SSC's
`Util/SSCHelpers.h` — deliberately left alone to keep the change contained.

## Calls to human tanks

A human tank has no trigger to fire, so where a boss times a bot tank's defensive the encounter tells a
human instead: `CallHumanTankDefensive` (`RaidHumanTankCall.h`), on Thorim phase 2, Yogg-Saron phases 1
and 3 and Algalon. Calls key on who the boss or Guardians are hitting, never on role: `IsTank` reads a
human Death Knight as a tank only in Blood. The button comes from `ReadyTankDefensiveSpell`, the same
table bots use; Thorim's late-hold call names what a bot taker would open on. No call while one of his
buttons runs, or within 6 s of the last. Open gap: a button about to fade, Last Stand included, still
blocks the call, since `RunningTankDefensive` gets no time floor.

Each call is two whispers from a group bot, to him only:

- an addon message `PBCALL` `DEF<tab>spellId<tab>hitInMs<tab>reason`, shown as a DBM special warning (plus
  a bar when `hitInMs` ≥ 1 s) by the `tools/addons/PlayerbotCalls` add-on, copied into the client's
  `Interface\AddOns`. Stock DBM can't do this: its warnings fire only from its own boss mods, and the only
  remote input, a shared timer bar, needs raid assist and reaches the whole raid;
- a `CHAT_MSG_RAID_BOSS_WHISPER` fallback (center screen, warning sound), which the add-on hides.

Traps: `Player::Whisper` ignores its boss-whisper flag, so the packet is built by hand. The client runs
the fallback through `format()`, so a bare `%` breaks it. DBM's "Hide raid boss emote frame during boss
fights" hides the fallback. The call carries any spell id, so it can ask a human tank for a taunt too.

## Defensive windows and threat brakes

- **Tank window for a cast:** `Spell::GetCastTimeRemaining` on the boss's current spell, aimed at the
  cast's own unit target (a taunt swap mid-cast moves `GetVictim()`), plus a check that no
  interrupter is ready. Hold the class buttons with a `Block` over `HeldTankDefensiveNames` and keep
  a low-health valve in the encounter node.
- **`NextTankDefensive` / `NextMagicDefensive` / `NextPhysicalDefensive`** skip a row the bot can't
  pay for now (runes, runic power, rage, energy, mana: `CanCastSpell` checks none), so the next row
  goes. So do `ReadyTankDefensive` / `ReadyTankDefensiveSpell`, whose `withinMs` looks ahead on the
  cooldown, Forbearance and runes (one off cooldown by then counts) and skips every other cost, which
  a tank's own casts swing tick to tick. A row covers only if it outlasts the hit (`needMs`), and
  a row that adds health (cut 0: Last Stand, Survival Instincts, Vampiric Blood, Frenzied
  Regeneration) only 3 s past it: Last Stand's fade takes its health back, down to 1 hp. One that
  doesn't cover isn't cast and, running, blocks nothing. `needMs` must count down: against a fixed
  one a running row stops covering once less is left, and the next goes on top.
- **Raid cover for a long periodic hit:** `GetRaidCover` takes consecutive windows of three ticks,
  offered at most twice the cover lead ahead; the deal clears when no hit is offered, and a window 6 s
  later is a new hit (`SAME_HIT_MS` is 2 s). It doesn't filter by school: it deals Anti-Magic Zone to
  a physical hit, so the caller drops that cover or the shared deal skips it for `SPELL_SCHOOL_NORMAL`.
  A first tick that lands with the aura (`SPELL_ATTR5_EXTRA_INITIAL_PERIOD`) is never covered. For
  a one-off hit, stamp it on a self-aura the caster gains when the cast completes: `now - (max -
  remaining)` stays stable across reads, so they stay one hit (Decimate's 3 s self-stun).
- **`ExpectedDamage` counts `SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN` only**, not AoE avoidance (aura
  229), so a caller whose players carry such an aura cuts the hit itself (Festergut's Inoculated).
- **`GetRaidCover`'s deal** happens on the first read where the hit would leave `RAID_COVER_MIN_UNDER`
  members under the floor: one bot per cooldown and one cooldown per bot, among bots that know it, have
  it ready and can pay; latched for the hit, cast only inside its window. A cooldown nobody could take
  then is dealt on a later read, every 250 ms until the hit lands, to a bot holding none. Aura Mastery
  only for a fire, frost or shadow hit, from a paladin holding its own resistance aura of that school:
  a hit of several schools resists on the lowest (`Unit::GetResistance`), so none for it (Blood-Queen's
  shadow and arcane Whirl). Divine Sacrifice only with
  Divine Guardian at 50% health or more, Anti-Magic Zone only with `RAID_COVER_MIN_UNDER` members
  inside it.
- **`GetRaidPersonalDefensive`'s ladder**: `NextMagicDefensive`'s row for what is left of the hit (for
  a physical one `NextPhysicalDefensive`'s, then Evasion, Deterrence or Pain Suppression); on a lethal
  hit with no row, Dispersion, the class immunity, then a healthstone at 70% or under. A non-tank paladin
  on a `measured` hit takes Divine Shield first, a mage on a `focus` hit Ice Block, GCD or a running cast
  notwithstanding. Nothing while one runs or while the bot channels a raid cover. Size the hit window to
  what a healer wouldn't cover.
- **`GetRaidPersonalDefensive` and `GetRaidCover` write their scope notes on every call**, the cover
  even when passed no hit, so guard them with the encounter's own fight and hit checks, or every bot
  notes `none` on other fights too.
- **A threat brake** reads the threat list (not the `threat` value, which wraps past 255%) against the
  top tank, with hysteresis (hold at 90%, free at 80%), latches in the encounter tick as an
  `ObsGuidSet`, and holds only attacks aimed at the boss and area spells near it. It is blind at a
  threat wipe: a tank at 0 gives no reference.
- **A chain plague that spreads by proximity** (Rotting Frost Giant): pair the carriers and walk each
  pair to a spot found by `FindNearestPositionClearOfHazards`, with a circle per other player and
  per other pair's spot. Accept only spots in sight of the boss, budget the walk under the plague's
  lead time, fall back to the in-place pair, and check both members are bots.

## Predictive tank healing (`RaidPredictiveHealing.h`)

For a tank that dies between two heals; one ground down gains less, and only a low `floorPct` keeps it up
without topping it. A cast shorter than any heal gains nothing
([Malygos' breath](eye-of-eternity.md#settled--do-not-re-audit)).
Off until a boss runs it: the Lich King's phases one and two (`LichKingPredict.cpp`),
Sindragosa on the ground and in her last phase (`SindragosaPredict.cpp`), Thorim's phase 2
(`ThorimPredict.cpp`), Algalon (`AlgalonPredict.cpp`), Yogg-Saron's phase 3 (`YoggSaronPredict.cpp`),
Anub'arak's phase 3 (`AnubarakPredict.cpp`), Sartharion (`SartharionPredict.cpp`), Putricide's phase 3
(`PutricidePredict.cpp`), the Assembly of Iron's Fusion Punch, spikes only (`IronAssemblyPredict.cpp`).

What the shared part does, every 50 ms:

- **Forecast** per tank: the next swing of each attacker on it, and of its off hand if it holds a weapon
  there, off that hand's timer (a cast under way delays it to the cast's end, one that resets the timers by a
  full swing more), at its maximum after armor and auras, counted as landing; a queued next-swing strike at
  its weapon percent; the tank's absorbs, each against its own damage schools until it runs out,
  Anti-Magic Shell and Zone for their percent of a hit; every cast heal under way, a player's included, and
  its Beacon of Light copy where one lands (`BeaconCopies`: Light's Beacon on the healed member, the tank in
  reach and sight).
- **Heals ahead**: a healer named for them starts its cast heal to land 0.3 s after the next hit, at full
  health too, whenever the hits before a later heal could land would leave the tank under `floorPct`
  (40). Healers in order, each counting the ones before it, a tank whose hit no heal follows yet first.
  One healer a hit: a hit whose heal is on its way is answered, unless that heal leaves the tank under the
  floor as the next hit comes. A plan not cast 0.5 s after it was due answers nothing. The cast is let go
  0.2 s before landing with target and tank at 90% or more and no hit due sooner.
  `PlayerbotAI::MarkHealAhead` spares that one cast the full-health interrupt.
- **Spikes**: a tank a hit within 2.5 s would kill gets the instants, then the fastest heals, of every
  healer in reach until it lives, each healer once, with its spell that leaves the tank the most at that hit.
  Power Word: Shield is the absorb it puts up: once, never under Weakened Soul or with one on its way, against
  the schools it takes. If those fall short, healers drop casts on others, the healthiest target's first,
  never a resurrection or a heal on a dying member (`dying`, without one anybody at critical health).

`Playerbots.RaidPredictiveHealing = 0` (trace header `predictive-healing`) stops the heals ahead and the
spike answers on every boss. The forecast runs on for the saves, which then count no answer and fire more.

To turn it on:

1. A `PredictiveHealing::Prediction prediction{"<boss>.ahead", "<boss>.spike"};` in the boss's per-instance
   state, the two note keys its own; `Stop` it in the reset.
2. In the tick `BeginRun`, and only when it returns true the rest: `Stop` outside the phase, else fill a
   `Fight` and `Run` it.
3. Two rows, spike above ahead, over the class heals and under the walks. The boss's query keeps its own
   gates (live, able to act, not moving for a heal ahead, own duties first) and copies `DueSpike` or
   `DueAhead` out of the state; the action casts with `CastSpike` or `CastAhead`, returning true on
   `hold` (a heal ahead due within 0.4 s), then calls a setter in `State.cpp` around `NoteSpikeCast` or
   `NoteAheadCast`.

| `Fight` | The boss says |
|---|---|
| `members`, `tanks` | who is healed and heals; the tanks to keep, the first winning a tie. One he isn't on has no hits, so counts from his turn to it |
| `attackers` | the units whose swings count, each with `laterShare`: what every swing after the next counts for in a heal ahead (never in a spike). 0 when no second swing fits into a heal's cast, else the share of his swings that land |
| `casts` | hits that are no swing, read by the boss: tank, caster, ms to landing, size, schools. `AddCast` adds a direct hit sized at its top roll or weapon percent through the tank's auras, armor or resistance, and returns the size. A live cast: `AddBreath` in `SindragosaPredict.cpp`, `AddShockwaves` in `LichKingPredict.cpp`. An instant due off an aura's timer: `AddLightningCharge` in `ThorimPredict.cpp`. A delayed hit sits on the tank as an aura, amount and time left: `AddReaperTick` in `LichKingPredict.cpp` |
| `healers` | the healer bots in order, `ahead` or spikes only |
| `floorPct` | the health hits may leave: above it a heal ahead waits |
| `busy`, `instantsOnly`, `spellHeld` | a healer with another job, a walk whose row stands above the spike's included: it takes every tick, so his instant would be counted and never cast; one that may not stand still (clear its `ahead` too); a spell whose mana it keeps. `CastSpike` takes the last two again |
| `beaconFeed` | whom a paladin with its Beacon on the tank heals instead, if the tank gets a copy; else the lowest other tank it copies from, else the tank |
| `dying`, `tankHealDue` | members worth one healer's heal ahead each, when no cast heal is on them and no tank is about to die, and whose heal no spike breaks; a healer that stays on its tank even so |
| `afterSpikes` | run before the heals ahead are planned: `killMs`, `killSize` and `shortBy` name the deaths no heal stops, for the boss's own saves |

Its reader part is `tools/botobs/raidobs/healing.py`. A boss reader fills a `Judge` (the span the heals run
in, the hits and deaths they are for, what each figure was and its aim) for its `--ahead` section
(`show_judged`) and `--ahead --window <window reports or traces>` (`judged_window`): tanks dead within 4 s from
60% or more with the raid up, kills, and to the first tank death the share of those hits with a cast heal under
way, healer mana and raid deaths. Take them off the old pulls first: the heals are judged by them. Both also
print what the heals cost (`quality_lines`): overheal on the tank each was for, those within 0.7 s of another
healer's, those let go with the tank hurt or followed past their own cast, casts broken for a spike with their
targets' health and deaths, and big hits met by a cast heal, the spells in `calls` apart. A window that holds
the switch both on and off prints each half.

## Per-instance state

Cross-bot state an encounter latches per instance (slots, clocks, held choices) lives in a
`static RaidInstanceState<State>` in the boss `.cpp` (a boss folder's `State.cpp`, `extern` in its
`StateWrite.h`; `src/Ai/Raid/RaidInstanceState.h`), never in a
hand-rolled mutex + `unordered_map`. `For(id)` creates the entry, `Find(id)` never does, `Reset(id)`
erases it. A has-state check, such as a reset trigger's gate, must use `Find`: `For` re-creates the
entry a reset just erased.

- **Locking:** only the lookup is locked, the reference is used unlocked. Safe because one worker
  updates an instance map at a time (`MapInstanced::Update` schedules each instance once per tick and
  `MapMgr::Update` waits for the pool) and bot code runs inside that update or on the world thread,
  never alongside it. Never keep the reference past the tick.
- **Eviction:** `RaidInstanceStateMapScript` drops the instance from every store on `OnDestroyMap`.
  It is the only lifetime cleanup: Ulduar's reset nodes are gated off once the boss is DONE, and a
  saved lockout entered again after its map unloaded comes back with the same instance id. Mid-fight
  resets (wipe, boss out of combat) stay in the boss code.
- **Testing:** `tools/nativetest/run.sh` builds `tools/nativetest/*_test.cpp` in the build image under
  ThreadSanitizer, without the core, so the header must stay std-only.

Not migrated, on purpose: Naxx (upstream still edits `NaxxBossHelper.h`). **Known gap:** BT, SSC,
SWP, Hyjal, Mag, Kara, TK and ZA share unlocked `extern` maps across instances, a data race once two
raids run at once. Move them here when touched.

## Raid cheats are on by default

Stock config is `Playerbots.BotCheats = "food,taxi,raid"`. A number of mechanics are "handled" only
because the raid cheat papers over them — which makes them (a) not real play and (b) a silent wipe on
any server that turns the cheat off. Treat every cheat-dependent mechanic as an open gap, not as
working behaviour.

## Recording new work

Durable encounter knowledge goes into the matching `<raid>.md` here, or into `<raid>/<boss>.md`
where the raid has outgrown one file — Ulduar, ToC, ICC and OS have, one doc per boss folder
`src/Ai/Raid/<Raid>/<Folder>/`. An in-flight plan lives in
[../plans/](../plans/) only while the work is unfinished; when it ships, fold its durable content
into the raid file and delete the plan.

A boss the [raid test runs](../systems/raid-test-runs.md) have covered keeps a `## Test runs` section
after its known gaps: the scenario, the user's done call and any exception, the baseline result with
its build commit, and what still wipes it.
