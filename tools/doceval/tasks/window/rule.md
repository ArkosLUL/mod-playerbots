# Shared state in a raid fight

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

## State does not cross objects

Every bot has its own `AiObjectContext`, and within it the trigger, the action and the multiplier each
hold **their own helper instance**. Anything they must agree on has to be shared explicitly — a
file-static `std::unordered_map<ObjectGuid, State>` defined in exactly one `.cpp`, declared in the
header. A trigger built on the stack to reuse its test (inside another trigger or an `isUseful`) is
a fresh instance every call, so any state it keeps in members reads empty there.

For a per-instance clock (shared across bots), use the `PhaseStateFor` pattern: static mutex plus
`unordered_map<instanceId, State>` with a staleness re-anchor. A timestamp each bot back-dates off a
cast bar jitters by a few ms between bots, so compare it signed: an earlier one wraps `getMSTimeDiff`
to ~4.29e9 and reads as a new event (Yogg-Saron's Roar double press).

**A handout standing in for looting has to consume its source.** `StoreNewItem` off a corpse that
nothing marks spent hands out a fresh item every time the last is used: Mimiron's core carrier minted
32 Magnetic Cores off two corpses in 24 s. Take the item off the corpse's own `loot` (`is_looted`,
`unlootedCount`, `NotifyItemRemoved`) and claim the corpse per instance for when loot was never filled
(`TakeMimironCore`).

`GenericBossHelper<BossAiType>` is **unusable** when the boss AI class is file-local to its `.cpp`
(Anub'rekhan, Gothik, Heigan) or when the script is `TaskScheduler`-driven with no `events` member.
Fall back to the plain-`AiObject` + timer-model pattern (`GluthBossHelper`, `HeiganBossHelper`).

**An AI value set by one encounter is still set in the next one.** `disperse distance` is written by
Mimiron (`MimironPhase1PositioningAction`), the only encounter that writes it, and was once never
cleared — so three Mimiron pulls before a Thorim pull left `combat formation move` armed on every
bot: ranged travel **277 yd/min against 27** in a clean pull, and arena add damage up from 3,077/s to
5,105-6,310/s. That is why `MimironResetEncounterStateTrigger/Action` exists. **The proof technique
generalises**: the first `combat formation move` fired 39-686 ms into the pull, and a value armed
before the pull began cannot have been set by that pull. Any encounter that writes a shared value
owes the next one a reset.

`rti` and `rti cc` outlive the session too: `AiObjectContext::Save` persists them to the bot's DB
store. Group target icons don't: `Group::SetTargetIcon` keeps them in memory only, so a restart
clears them and a migration resets `rti`, never icons. It also strips every other icon from that
target, so a CC icon placed on a skulled unit erases the skull. An encounter that writes one restores
it, through an ungated node where the encounter gate can close before cleanup.

**A shared staleness flag cleared by the first actor starves every other actor.** When each bot
resets itself on one instance-wide flag, **the first bot to reset closes it for the other 24**, who
carry their latched state into the next pull, accumulating over attempts (Thorim's slots, ring
state and waypoint steps once did). Reset per-instance state once, in `e.OnFightEnd`; per-bot work
takes a guid set of who is done, never one flag. How a traced container shows carried-in state is in
[../systems/observability.md](../systems/observability.md#adding-a-probe).

**A latch cleared only in its action's closing branch never clears** when the trigger stops firing
first: the action never sees the window close. Reset it on an idle gap, or where the close is
observed.

- **`"find target"` walks only the bot's own threat list** (`FindTargetValue`, via
  `GetThreatenedByMeList()`) and requires an **exact-length, case-insensitive match** against
  `creature_template.name`. A melee bot parked on Thane never resolves Zeliek, and every Auriaya
  trigger lost the boss the same way to a Sanctum Sentry. A pacified or CC'd bot has attacked
  nothing, so it fails for exactly the bot a rescue node exists to serve. **Still open** in most raid
  and dungeon strategies, which resolve bosses this way: check any boss whose script skips
  `DoZoneInCombat` first
  ([VX-001](../raids/ulduar/mimiron.md#raid-nodes-resolve-bosses-by-entry-not-by-threat)). For multi-boss encounters,
  non-attacking objects, or anything not yet on threat, use `GetFirstAliveUnitByEntry` — **which
  upstream has marked `// DO NOT USE, WILL BE REMOVED`** (`src/Util/EncounterHelpers.h`). It is still
  the right answer; Ulduar already calls its own copy, `GetUldUnitByEntry`
  (`Raid/Uld/Shared/UldTargets.h`), and other raids take the same route when it goes. Every
  recommendation of it in `raids/` inherits this caveat. It also stops at `SightDistance` (100 yd): a
  far bot gets null, and shared encounter state reset on "no boss" is wiped for the whole raid — Flame
  Leviathan's posted engines flapped `fl.pursued` 26 times in one pull. A boss the instance script
  tracks resolves at any range through `InstanceScript::GetCreature`.

- **A phased bot's grid search empties a memo shared across bots.** `RaidOpener` rebuilds its boss
  list from whichever bot reads it: a Twilight-shifted bot found no Sartharion, dropped him, and the
  next platform read took him for a fresh pull and held the raid's damage 2 s more, 467 flips in one
  pull. Keep a bot that cannot see the boss out of such a read (`OsOpenerHoldMultiplier`).
