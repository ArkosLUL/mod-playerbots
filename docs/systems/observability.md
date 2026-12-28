# Raid observability (RaidObs)

Per-pull NDJSON traces of where every raid member stood, what its engine decided, and what killed it. `mod-chronicle`
already writes a full combat log per instance to `logs/chronicle_logs/`; RaidObs records what that has no field for,
**position and bot intent**, and enough damage, heal and aura data that a pull file stands alone.

Code: [src/Bot/Obs/](../../src/Bot/Obs/), one `RaidObs*.cpp` per concern. `RaidObs.h` is the public contract,
`RaidObsSession.h` is private to the directory.

Readers in [tools/botobs/](../../tools/botobs/): `postmortem.py` for one pull, `batch.py` for the corpus, `suspects.py`,
`fightmodel.py`, `bosses/<boss>.py` per encounter, all on the `raidobs/` package. Their `--help` lists every view and
flag; this doc holds what it does not say. A boss reader consumes the probes its encounter publishes rather than
re-deriving them, and its test fixtures take each value's shape from the C++ helper that writes it.

Tests: `python -m unittest discover -s tools/botobs/tests`. There is deliberately no C++ unit test target: a module test
would link the entire server.

## Reading a trace

Traces land in `<LogsDir>/botobs/<map>_<instance>_<boss>_<epoch>.ndjson`; `.playerbots debug obs` lists what is open.
`grep '"e":"death"'` works, but from v15 a line can leave out what an earlier one said, so read fields through
`raidobs.trace.Trace`, which fills them in.

- **Which encounter a slug, probe key or node belongs to** is decided in `raidobs/encounter.py` alone. A fight files
  under whichever creature engaged, so a new boss with several of them needs its slugs in `BOSS_ALIASES`; without that
  the hard-mode check never applies. Never alias `the-lich-king`. A slug still equal to its map's name resolves to the
  boss-flagged unit that traded damage; any other slug stands.
- **`--coverage` folds nodes of other encounters into one "gate shut" line**, by the prefix each trigger name leads with
  (`ULD_PREFIXES`, `TOC_PREFIXES`, `ICC_PREFIXES`, …). A new encounter prefix needs a row, or its nodes read as NEVER on
  every other boss.
- **`--from` and `--band` take a `const Position` or `constexpr float` by name** from anywhere under `src/Ai/Raid/`; an
  ambiguous name is refused with the candidates. `--from entry:<N>` is a creature's spot at the pull and stays put while
  it walks, so a boss-relative formation needs its own reader.
- **`--where cast:<spell>` stands in for a creature's death**, which reaches no record.
- **`batch.py --split-at REF` answers "did the change help"**: median and range per side for every metric, *moved* only
  when the ranges are disjoint and the gap is a tenth of the larger side. With uneven sides anything occasional shows on
  the bigger one alone, and a phase only one pull reached moves its value with no range to overlap. Without `hdr.bin` it
  splits on the pull's time.
- **`--probes`** on the corpus names declared keys that never reached a trace of their own boss: silence across every
  pull means the recorder drops it. On one trace it ranks keys by churn (changes a minute, A-B-A flips). A key's boss
  comes from its prefix: `NOTE_PREFIXES`, else the slug spelled out, its initials or its first word. The declared set is
  parsed from `src/`; never keep a list by hand beside it.

### Reading traps

- **Churn is only legible inside the phase you care about**: `--probes --during mimiron.phase=1`.
- **A change-only key keeps a stale value across windows**, a dead bot's duty for one: write an explicit `none` when the
  window opens, or cut spans at death. Coverage reading NEVER doesn't prove a node dead either: a generic node may have
  taken the action first.
- **A note written before the session opens is lost** (the pre-roll keeps snapshots only): write it again after the
  open, from any bot's tick. Opening early with `MarkPull` fails on a long wait, since `IdleCloseSeconds` (30 s) closes
  it.
- **`snap` rows carry no combat state**: a drink or eat `act` OK row says the bot was out of combat.

## Is this trace evidence?

Every report opens with a validity banner. A pull recorded before a fix landed looks exactly like one where the fix did
nothing.

Two disqualifiers decide only once you say what is under test, because they would reject the whole sample: `--since REF`
makes the build decide, `--hardmode` hard mode. Always deciding: a human tank or healer, a raid dead at the open, no
combat engine.

- **`bin`**: the worldserver binary's mtime, epoch ms, UTC (0 off Linux), compared with HEAD's commit time or `--since`.
  A timestamp is not proof the code ran: confirm a node the change added appears, or a new multiplier's label in a
  `veto` row.
- **`cfg.hardmode`**: the four `Ulduar*HardMode` toggles (Vezax, Iron Assembly, XT-002, Mimiron). The other Ulduar
  bosses have none and never get `hardmode-off`. A kill with the toggle off is not a hard-mode kill.
- **humans**: read through `trace.humans`, not `roster[].h` alone, which misses anyone who zoned in later.
- **no combat engine**: no `covdef` row tagged `c`. An encounter that zeroes the target pickers without assigning a
  target of its own reads exactly like this. Traces before v12 can't answer.

`cfg` also carries `cheats`, `mapthreads`, `iccbuffs` and `predictive-healing`, and stays a fixed short list on purpose.
Two banner lines never disqualify: `iccbuffs` on an ICC pull, and `cheated`, the cheat kinds fired.

## Fight model: `fightmodel.py`

- **`refresh`** copies the server's DBCs and world DB tables to `%TEMP%/botobs/gamedata`. It needs Docker, so the
  orchestrator runs it; `static` reads only that cache.
- **`static <boss_*.cpp>`** parses the core script: timers, health checks, summons, boundary, unit states, every spell
  it names per difficulty with its children, and the creatures. A line it can't place is listed raw. Creature health is
  the template's, before the server's multipliers.
- **`measure [roots] --boss <slug>`** pools the newest traces: hostile hits, casts, adds, speeds, melee on the raid, and
  real health pools. Adds are hostile units that hit or targeted the raid, or first showed 1 s or more into the pull
  within 100 yd of the boss; a friendly boss's count only by the first test. Its limits are [the
  trace's](#what-a-trace-cannot-tell-you).

## Config

Knobs are documented in `conf/playerbots.conf.dist` under RAID OBSERVABILITY; read effective values with `docker exec
ac-worldserver env | grep ^AC_`. `SnapshotIntervalMs` is 250, the most that still tells a bouncing bot from a stationary
one. Only **raid** maps are traced unless `Obs.Maps` names a map id.

## Lifecycle

A session opens on the first of: boss state `IN_PROGRESS`, `RaidObs::MarkPull` from encounter code, or a boss-flagged
creature engaging a raid member. It closes on kill, wipe, reset, map destruction, or `IdleCloseSeconds` out of combat,
and deletes its file if nobody fought.

- **Boss state is observed, not requested**: `SetBossState` fires its hook before deciding, so the hook only queues the
  id and the next map update reads the state that stuck. `NOT_STARTED` closes only its own
  boss's trace: another boss can reset during a kill.
- **A script without boss state** (Vault of Archavon) closes as `kill` on a DBC encounter credit once
  `IsEncounterInProgress` has fallen, or as `reset` when that falls alone. The credit hook fires inside `Unit::Kill`, so
  it only queues. Both reads test for an alive non-GM player first, since an override may write
  ([raid-mechanics-lessons.md](../engine/raid-mechanics-lessons.md#reading-a-boss-script)). VoA's stays true around
  Wintergrasp, so a wipe that leaves anyone alive then closes on idle.
- **A trace can rename itself**: whatever names it first emits a second `pull`, `src` `rename`, with `was`. `hdr.boss`
  stays stale, so prefer the rename record. Only the map-name fallback is ever upgraded, except by a boss-state table.
  `NamePull(map, name)` names it outright, for fights whose first enemies are no bosses (Yogg-Saron);
  `EncounterGatedTrigger` calls it when a trigger fires while its encounter is live.
- **A boss-state table names a trace outright**: `RaidObs::NameBossStates(mapId, {{id, slug}, …})`, called while scripts
  load. A listed boss going `IN_PROGRESS` renames an open trace, or closes one `MarkPull` opened and starts its own.
- **`t=0` is the pull, and first damage is not**: `bossstate` can fire 20-30 s earlier. A `PreRollSeconds` ring of
  snapshots is flushed in at the open, with **negative** `t`.
- **`end.out` follows the roster, not the script**: more than half the raid dead files a `reset` or `idle` as `wipe`,
  latched during combat, since the idle close comes after everyone ran back.

## Schema

The `hdr` carries `SCHEMA_VERSION` 20 as `v`.

`t` is milliseconds from the `hdr`. A guid is a type tag in the high 32 bits over `ObjectGuid::GetCounter()`: player 0
(so the bare counter), creature 1, pet 2, vehicle 3, gameobject 4, dynamic object 5, else 7. `0` is no unit.

| `e` | Fields |
|---|---|
| `hdr` | `v`, `ts` epoch ms (a whole second in older builds, up to 1 s early), `map`, `inst`, `diff`, `boss`, `bin`, `cfg`, `roster[]` of `{g,n,c,s,r,h}`: `c` numeric class id (paladin 2), `s` (from v20) talent tab index of the spec, `r` role, `h` human |
| `pull` / `end` | `boss`,`src`: bossstate, mark, engage, rename (then `was`) / `out`: kill, wipe, reset, idle, mapgone, shutdown |
| `unit` | `g`,`en` entry,`n`,`lvl`,`mhp`,`b` is-boss,`own` owner guid when it has one, plus `c`,`s`,`r`,`h` for a player; once per guid |
| `mhp` | `g`,`mhp`: a roster player's health pool, from v19 at its first live snapshot and each change |
| `spell` | `sp`,`n`; once per spell id |
| `snap` | `u[]` rows `[guid,x,y,z,o,hp%,mana%,target,moving,moveGen,castingSpell,dealt,powerType,power%]`, `dealt` cumulative damage to non-raid targets, 0 off the roster and on pet rows; `powerType` the unit's own, so a vehicle's bar reads there; roster players, their pets and guardians, ridden vehicles and the swept creatures; `hz[]` swept dynamic objects `[spellId,x,y,z,radius,foe]`. From v15 a row equal to its guid's last full row is `[guid]` alone, and `hz` is absent while unchanged |
| `dmg` | `s`,`d`,`sp`,`a`,`ok` overkill,`sc` school,`ab`,`rs`,`hp` before the hit; roster players and the non-hostile vehicles they ride |
| `heal` | `s`,`d`,`sp`,`a` gross,`oh` overheal,`hp` after; Beacon of Light's copy is its own row from the paladin |
| `abs` | `d`,`s` shield caster,`sp`,`a` |
| `aura` | `d`,`s` caster,`sp`,`r` 1=removed,`st` stacks,`dur` ms left,`p` 1=positive; from v15 `r` 0, `st` 1 and `p` 1 are absent; from v16 no row for a positive refresh |
| `cast` | `s`,`sp`,`tgt`,`ct` cast time (from v15 both absent at 0),`tr` 1 when triggered: cast **start**, for a spell with a cast time ([not an instant](#what-a-trace-cannot-tell-you)); roster, its pets and watched creatures only, from v16 without most of the roster's untargeted procs |
| `act` | `g`,`a`,`rel`,`vd`: OK, FAILED, IMPOSSIBLE, USELESS, PREREQ, UNKNOWN |
| `veto` | `g`,`m` multiplier,`a` action it zeroed. Only the first multiplier to zero an action writes, again only when the verdict changes: counts are rows, not ticks, and miss a guard behind another zero |
| `covdef` | `d[]` rows `[id,node,strategy,engine,trigger?]`; `engine` c/n/d, `trigger` only when it differs from the node's name; chunked, so a `cov` may cite a chunk several records back |
| `cov` | `g`,`r[]` rows `[id,checks,fires,pushes,won,shared,throttled,minimal,dead]`, trailing zeros trimmed ([node coverage](#node-coverage)) |
| `move` | `g`,`k` generator (`point`, `jump`, `follow`),`x`,`y`,`z`,`tgt`,`ok`,`r` reason,`by` owning action,`pr` priority; on `wait` also `hpr`,`hms`: the walk or hold that beat it |
| `note` | `g`,`k` kind,`txt`: assignments, latches, phases, derived state |
| `cheat` | `g` bot whose code cheated,`tgt` unit it acted on (absent: the bot itself),`k` `<prefix>.<kind>`,`n` uses since this bot's last row for `k`: sum `n`, never count rows |
| `haz` | `sp`,`shape`,`x`,`y`,`z`,`ttl`, plus shape fields: hazards with no world object; timeline only, never tested against a death |
| `death` | `g`,`killer`,`x`,`y`,`z`,`dist{}`,`auras[]`,`rewind[]`,`blow[]`,`hplast[]`,`acts[]`,`lastmove{}`,`cause` |
| `truncated` | file hit `MaxFileMB`; the `end` record is still written past it |

`death.auras` rows are `[sp,stacks,dur,caster,appliedT,removedT,positive]`, `removedT` −1 while held, `appliedT` −1 when
applied before the session opened, and a `removedT` within 2 s of the death held to death. `death.rewind` rows are
`[t,source,sp,amount]`, `death.blow` is `[source,amount]`, `death.hplast` `[hp%,t]`, and `death.acts` rows
`[firstT,lastT,action,rel,verdict,repeats]`, a veto's verdict reading `VETO:<multiplier>`.

### What the records mean

- **`dmg.hp` is the health a hit landed on, `heal.hp` what the heal left behind.** So `dmg.hp` never reads 0 and `ok` is
  the only sign a hit was lethal.
- **`cause` explains a death with no `blow`**, where `Unit::Kill` was called directly: `reset` is the master's `wipe`
  command, `self` a script's kill naming the victim (Yogg's Insane), `script` one naming another killer. Falls, lava and
  `.die` are a `blow` from the victim with no `dmg` row. `--death N` numbers over the others and counts resets apart.
- **`blow` names no spell**: the hook that sees every death has none. Read the debuffs.
- **An aura that kills its owner as it comes off writes one death twice** in older traces; readers fold them within 50
  ms.
- **`p` (helps or hurts) and `foe` come from the spell and the caster's guid**, never from a caster type or a live unit:
  totems buff from a creature guid, and Biting Cold is applied to the player by the player.
- **`ok: 0` on a `move` is not automatically a refusal: read `r`.** `blocked` and `nopath` are. `dup` and `wait` are
  normal while a bot walks to a point its action re-offers every tick, and `there` means it stands on it. On a `wait`,
  `hpr` is what beat it and `hms` the hold's remaining time (0 against a walk;
  [pitfalls.md](../engine/pitfalls.md#movement-that-silently-no-ops)). `follow` has no priority and emits only when it
  starts on somebody new.
- **`act` and `veto` rows are changes, not ticks**: a pass equal to the last is a `repeats` count, a verdict is written
  when that action's own changed, and both re-emit every 10 s. A high `repeats` is the oscillation signal. A verdict is
  written when its pass ends: sort by `t`.
- **A zero-radius `snap.hz` row is a marker**, not an area (Hodir's icicles).
- **The sweep keeps the nearest 40 hostile units in its anchor's phase** (the first roster player in the normal one), so
  a marker far from the anchor may never make a row: a short-lived hazard the encounter scans for is written as a `haz`
  circle by that scan. A GM never anchors; its view is the `raid.pov` note.
- **Damage out is a running total** (`snap.u`'s `dealt`); a pet, totem or guardian credits its owner. Totems are not
  sampled.

### Changing the recorder

- **Bump `SCHEMA_VERSION` (`RaidObs.h`) and `SUPPORTED_SCHEMA` (`raidobs/trace.py`)** on any change to a field, a value
  or which rows get written; an additive one keeps the old version in `READABLE_SCHEMAS`. A new sentinel in an existing
  column is not additive. An omission adds its default to `Trace` (`CAST_DEFAULTS`, `AURA_DEFAULTS`) in the same change.
- **Name every id in the file**: call `EnsureUnit` / `EnsureSpell` / `EnsureCaster` from every field and emitter that
  writes one. Before a session exists, build the unit record at sample time (`EnsureUnitRecord`): a guardian is gone by
  the drain.
- **An unknown timestamp gets a sentinel, never arithmetic.**
- **`death.auras` comes from a tracked set** (`NoteAura`), since death strips auras before `OnUnitDeath`. It runs ahead
  of the `LogAuras` gate. `NoteAuraApplied` catches an aura that lands and kills in one tick: keep both guards
  identical.
- **No row per outgoing hit, no killing blow from the funnel hook**: tens of thousands of lines, or every hit twice.
- **v16 drops, on the user's call for size (12-13%)**: a positive aura's refresh, and untargeted procs in
  `DROPPED_UNTARGETED_PROCS` (`RaidObsCombat.cpp`), the catalogue `fixtures/untargeted-procs.json` less what a reader
  matches; `tests/test_untargeted_procs.py` holds them together. `batch.py --procs` lists uncatalogued ones: judge each.
  Open: no ICC or Onyxia proc is catalogued. A dropped proc finds nothing under `--where cast:`, and v16's silence on
  any other proc proves nothing.

**Audited and correct, do not re-audit**: an aura `dur` longer than the DBC base (talents, glyphs), implied-speed
outliers (Blink, repositioned bunnies, zoning in), `moving` disagreeing with displacement (a 250 ms boundary, or a
stall), deaths without `acts`/`lastmove` (human players).

## Node coverage

`cov` says what each strategy node did, per bot. `--coverage` buckets each node, worst first:

| Bucket | Test | Means |
|---|---|---|
| `DEAD` | `dead > 0` | the name resolved to no creator this bot's own context stack carries |
| `NEVER` | checked, nothing pushed or won | asked every pass, never true |
| `LOST` | `pushes > 0`, `won == 0` | fired and was queued, never ran |
| `THIN` | won, but fired on under 20% of the bots carrying it | role-shaped |
| `THROT` / `MIN` | only `throttled` / only `minimal` | its `checkInterval`, or minimal mode under relevance 100, never let it be asked |
| `ok` | `won > 0` | ran |

`checks` counts `Trigger::Check()` calls, `fires` those that returned an event, `pushes` queue entries, `shared` a push
on a `Trigger*` a sibling node fired this pass.

- **`won <= pushes` is not an invariant**: an action can win a pass later, having survived in the queue.
- All of a raid's nodes read as one strategy; the trigger-name prefix separates encounters.
- Counters sit in a vector parallel to `Engine::triggers`, never keyed by `TriggerNode*` (addresses are recycled), and
  are drained at `Engine::Init`, when a bot leaves the map, and at the close. `shutdown` and `mapgone` write none.
- Rejected: `act.src` (`Queue::Push` de-dupes by action, so it names the wrong trigger when two push one action),
  raid-summed rows (role-shaped failures vanish), a pass count (redundant).

## Silent failures

`suspects.py <traces>` lists what goes wrong over several pulls without a death; a window's job report ends with it.

- **Under the floor**: a drop of 5 yd or more, steeper than 45°, to under the raid's usual height there, for 1 s or
  until death (not on Malygos).
- **Two movers**: more than 6 turns between two movers, each sending the bot 5 yd or more from the other's goal within 4
  s.
- **Flickering notes**: more than 10 flips between at most three values, each within 0.6 s: a choice that needs a
  margin, or two writers on one key.

Nodes that never fire, stalls and idle bots stay out: over all bosses they listed only situational cases. Read them on
one pull with `--coverage`, `--stalls` and `--idle`.

## Adding a probe

Declare it in `RaidObs.h`, define it in the `RaidObs*.cpp` that owns its concern. Only the `note` stream needs per-raid
wiring; everything else covers every traced map.

| State | Probe |
|---|---|
| Stored assignment, membership, per-instance scalar | `RaidObs::ObsGuidMap<T>`, `ObsGuidSet`, `ObsValue<T>`, each constructed with its key (`{"thorim.slot"}`): it records itself |
| Derived fresh on every call | `RaidObs::NoteDerived(bot, key, RaidObs::DescribeDerived(value))` **inside the helper that derives it**, never at the call sites |
| A hazard with no world object | `NoteHazardCircle(map, spellId, pos, radius, ttlMs)`, or `NoteHazard(…)` for a `sweep` or `wedge`, with enough fields to rebuild the shape; no change-latch, so pace it per instance |
| Happens once, in no other stream | `RaidObs::Note(bot, kind, text)`, which emits every call |
| A pull no instance script reports (gauntlet, trash) | `MarkPull(map, source, name)` |

- **Containers emit only on change since the trace opened**; the first write restates the whole container. Iterator
  `erase` and non-const iteration emit nothing (prune loops); `erase(guid)` does, as value `0`, so a stored slot or
  index counts from 1.
- **Reset an `ObsValue` by assigning it a value**: copying over a struct that holds one changes it silently. One left at
  its constructor default never reaches a trace, so assign it every pass.
- Keep scan timestamps and cached lookups in bare types.
- **The key guid decides the session**; where it is not a player, the bot whose tick set it does.
- **`NoteDerived` is change-latched per bot**: write an explicit `none` at a window's end. Two helpers on one key split
  it by edge. A raid-icon pick is noted only by the bot that moves the icon, with the unit it came off in the value. A
  probe that reads world state skips a phased bot.
- **Probe the rule, not the coordinate**: a destination is already a `move` record, and one that drifts emits every tick
  (`hodir.shuttle` records which branch produced the leg). `DescribeDerived` rounds to the yard. A value naming a unit
  goes through `DescribeAssignment(guid)`; `GetCounter()` alone collides across types.
- **Do not probe what another stream says**: an attempt is already an OK or FAILED in `act`.
- **Prefix every key with the encounter that owns it**, and add a row to `NOTE_PREFIXES` if the slug doesn't derive it.
  Code that serves every encounter uses `raid.`.
- `declared_keys()` (`probes.py`) finds only literal keys where its `DECLARATIONS` match, so a wrapper or a key from a
  config (`RaidDefensiveScope`, `RaidOpenerConfig`, `RaidResistAuraConfig`) hides from `--probes`. Such a helper checks
  first that the current encounter takes part, or it notes a constant every pass in other raids.

Without notes: Black Temple, Hyjal, Tempest Keep, SSC, Sunwell and the older raids, plus `IccInstanceState`'s
`std::map`s.

## What a trace cannot tell you

- **A `cast` row is the cast start only for a spell with a cast time.** A Speed 0 instant's `dmg` rows land 0-6 ms
  before it, one with a Speed after it by the flight: match hits to the nearest cast on either side.
- **Snapshots ~240 ms apart miss a CC broken between two samples**: a landing count from them is a lower bound.
- **A creature's death reaches no record**: a count over `death` for one is structurally zero. Use the last health
  sampled, and what it cast on the way out.
- **Pet damage is not recorded.** For chains, check `SPELL_ATTR3_ONLY_ON_PLAYER`: with it the trace's chain is complete.
- **A traced container the pull never writes is absent** even while it holds a value.
- **A friendly unit is never sampled**: Sara's health in phase 1, Yogg-Saron's portals. The probe is the only record
  (`yogg.phase`, `yogg.wave`).
- **An aura on a creature is never recorded**: silence is not "never landed". A proc debuff still shows as a triggered
  `cast` with `tgt` the creature: count those and model the stacks (`bosses/hodir.py --singed`). The mod-chronicle log
  has creature auras, where a refresh reads as a repeat `SPELL_AURA_APPLIED`.
- **A `unit` row's `mhp` is the pool at first sight**, usually before raid buffs: ~7% low for a damage dealer, up to
  ~37% for a tank. Use `trace.maxhp_at(guid, t)` for a roster player (from v19).
- **A `cheat` row covers only a site that calls `NoteCheat`**, which is ICC alone. Elsewhere an empty stream is no clean
  pull; `cfg.cheats` says what was allowed, not what ran.

## Server stalls

**Snapshot gaps time the world**: they run ~220-320 ms, and a stall is a second or more with no record of any kind.
Where wall time is in doubt, match the combat log or `docker logs --timestamps` on a shared event.

Bot logins run under a 10 ms budget per world tick (`PlayerbotHolder::UpdatePendingLogins`). Their synchronous module
queries stay cheap only through local patches in mod-individual-progression and mod-weapon-visual.

**Attributing a stall**, read-only on a live server:

- sample `/proc/<pid>/task/<tid>/{stat,wchan,io}` every ~20-30 ms. The world thread is tid = pid, `wchan` `wait_woken`
  is a MySQL read, `io` `syscw` counts round trips;
- diff `performance_schema.events_statements_summary_by_digest` and `prepared_statements_instances` across a stall and a
  quiet window of the same length; `OWNER_THREAD_ID` tells a sync connection from an async worker.

## Timing a bot: `.playerbots pmon`

A `SEC_GAMEMASTER` command: `pmon toggle` to arm, `pmon reset` at the pull, `pmon` afterwards.
`Playerbots.PerfMonEnabled` is 0 by default.

It does not time `isUseful` or `isPossible`: both show only inside `PlayerbotAI::UpdateAIInternal I`. Multipliers are
timed per name (`Mult`), encounter ticks as `<trace name> tick`. A row pays for timing the rows nested in it, so **read
ratios between buckets, never times**, and never compare with a dump from before recording went lock-free.

## Constraints

- **Never beside a map update.** Per-session state is unlocked: every probe runs on the map thread that owns the
  instance, or on the world thread, which waits for all of them. The two exceptions, `Status()` and `Shutdown()`, read
  only what is fixed or atomic; a new field either reads must be atomic.
- **Gate hot paths on `RaidObs::Active()`, inside the probe, and pass the object, never the name**: `Action::getName()`
  returns a string by value, built before any gate can skip it. A gate in front of the call is fine only where building
  the argument is pure. `std::string(nullptr)` throws.
- **Filter on the map before touching the registry**: the damage, heal and aura hooks fire for the whole server.
- **Publish the bot for the whole engine pass** (`RaidObs::BotContext`), open the pass with `RaidObs::BeginTick`, and
  publish the action around every `ListenAndExecute` with `RaidObs::ActionScope`: `move.by` and every `ObsValue` depend
  on them.
- **This module no longer builds against upstream AzerothCore**: the `Send*Log` and `OnAuraApplicationClientUpdate`
  hooks are local core additions (`208764946`). Deliberate.
- **Upstream merges conflict in `Engine.cpp` and `MovementActions.cpp`.** Re-applying the probes beside `LogAction` and
  the `MotionMaster` calls is mechanical; `MoveToImpl` returning a `MoveOutcome` is not: it reads `MoveTo2`'s `bool`
  against the at-destination test and whether `last movement` was re-stamped.
