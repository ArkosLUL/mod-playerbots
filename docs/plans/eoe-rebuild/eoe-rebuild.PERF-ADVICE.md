# Performance advice from brighton-chi, held against the Malygos port

Written 2026-12-28. The document has three parts: the rules I took from his comments, the places in
the Malygos port that break one, and what I read to get there.

## Short version

- The port already follows his most important rules. Triggers and rules stop at the boss state, one
  bot does the raid-wide creature search, and the audited files never use the "find target", "nearest
  npcs", "possible targets" or "aoe count" values.
- The hole he named in the framework on PR 2985 is closed: triggers no longer run through trash.
- Fix three places first, because they run in every normal pull: the spec check in `IsRaidDpsBot`
  (finding 1), the burst multiplier that writes a timer (finding 2), and the pull countdown strategy
  that runs in every raid with no early exit (finding 3).
- I measured nothing. Every "how often" comes from reading the code. Every time in µs or ns is his
  number or another author's, and says so.

## How to read this

- PR links go to `mod-playerbots/mod-playerbots`.
- "Upstream" paths are in this repo at `upstream/test-staging`, commit `781fec99c`.
- "Core" paths are under `G:/DevStuff/GitHub/azerothcore-wotlk-pb/src/server/game/`.
- Paths in the part "What the port breaks" are under
  `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/malygos-port/`, commit `5340e4148`.
- "Bot tick" means one AI update of one bot. In one bot tick the engine runs every strategy's
  `OnTick`, then all triggers, then takes actions from the queue. For each action it calls
  `isUseful()`, then every multiplier, then `isPossible()`, then `Execute()`.
- Check results: **Confirmed** means I read the code and it works the way he says. It does not mean
  that I measured the cost. **Partly right** and **Not checked** say what is missing.

---

# Part 1: the rules, most important first

## 1. Ask "is this boss being fought?" before anything else

A raid strategy runs for every bot on all the trash too. If the first check is the boss state, all
of that work stops after one lookup.

> There's at least one big hole. The default gate, BossStateGateOpen, keeps every boss that hasn't been killed yet running its triggers through all the trash

- Links: [2985](https://github.com/mod-playerbots/mod-playerbots/pull/2985#issuecomment-7201385984)
  (about your framework),
  [3079](https://github.com/mod-playerbots/mod-playerbots/pull/3079#discussion_r4983760421),
  [2981](https://github.com/mod-playerbots/mod-playerbots/pull/2981#discussion_r4365721262),
  [2996](https://github.com/mod-playerbots/mod-playerbots/pull/2996#discussion_r5040431539),
  and the descriptions of [2751](https://github.com/mod-playerbots/mod-playerbots/pull/2751),
  [3111](https://github.com/mod-playerbots/mod-playerbots/pull/3111) and
  [3180](https://github.com/mod-playerbots/mod-playerbots/pull/3180).
- **Confirmed.** `IsBossInProgress` (upstream `src/Util/EncounterHelpers.cpp:55-89`) ends in one read
  of the boss state (core `Instances/InstanceScript.h:252`).

## 2. Do not use the "find target" value

It finds a boss by name. Each call builds a text key and compares the name of every unit on the
threat list. Use `FindThreatTarget`, an entry check on the threat list, or the boss state.

> It isn't cached, and every call builds and hashes a string key, does a `dynamic_cast`, then converts each unit name on the bot's threat list to a lowercased wide string.

- Links: descriptions of [3023](https://github.com/mod-playerbots/mod-playerbots/pull/3023) and
  [2943](https://github.com/mod-playerbots/mod-playerbots/pull/2943),
  [3040](https://github.com/mod-playerbots/mod-playerbots/pull/3040#discussion_r4488534326),
  [2831](https://github.com/mod-playerbots/mod-playerbots/pull/2831#discussion_r4088321543).
- His numbers: about 44 lookups per bot tick on Hydross at about 1 µs each. An entry check costs
  about 1 ns per unit.
- **Confirmed** (how it works, not the numbers): upstream `src/Ai/Base/Value/TargetValue.cpp:182-207`,
  `src/Bot/Engine/AiObjectContext.h:45-62`, `src/Util/ThreatHelpers.cpp:33-46`.
- His older reviews recommend `FindTargetValue`, for example
  [2570](https://github.com/mod-playerbots/mod-playerbots/pull/2570#discussion_r3567143326) in July
  2026. PR 3023, opened in November 2026, replaces that advice.

## 3. Avoid grid searches, and never use "nearest npcs" or "nearest hostile npcs"

A grid search visits every object in range. The two "nearest" values collect every unit first,
players too, and filter afterwards. If you need a search, search by creature entry, and share one
list per instance.

> I would not use nearest hostile npcs. It's very performance heavy--it does nearest npcs and does the hostility check afterwards.

- Links: [2627](https://github.com/mod-playerbots/mod-playerbots/pull/2627#discussion_r3705364069),
  [2392](https://github.com/mod-playerbots/mod-playerbots/pull/2392#discussion_r3246044974),
  [2392, later comment](https://github.com/mod-playerbots/mod-playerbots/pull/2392#issuecomment-4524430169),
  [2776](https://github.com/mod-playerbots/mod-playerbots/pull/2776#discussion_r4008147102),
  [2979](https://github.com/mod-playerbots/mod-playerbots/pull/2979#discussion_r4365962757)
  ("possible targets"),
  [3119](https://github.com/mod-playerbots/mod-playerbots/pull/3119#discussion_r4891481780)
  ("possible targets no los"), and for shared lists the descriptions of
  [3133](https://github.com/mod-playerbots/mod-playerbots/pull/3133),
  [3138](https://github.com/mod-playerbots/mod-playerbots/pull/3138) and
  [3143](https://github.com/mod-playerbots/mod-playerbots/pull/3143).
- **Confirmed** (how it works): upstream `src/Ai/Base/Value/NearestNpcsValue.cpp:14-39`,
  `NearestUnitsValue.h:19-23` (searches again on every read), `NearestUnitsValue.cpp:10-23` (one line
  of sight check per unit), `AttackersValue.h:21` (kept for 1 s). The shared list is
  `src/Util/EncounterHelpers.cpp:314-394`. I did not measure which search is the slowest.
- **He took the opposite advice back.** In February 2026 he changed code from "find target" to
  "nearest hostile npcs"
  ([2069](https://github.com/mod-playerbots/mod-playerbots/pull/2069#issuecomment-3848955648)). Since
  May 2026 he calls that search the most expensive one in the module. In the same May comment he
  suggests "possible targets no los", and in December he calls that one expensive too.

## 4. In a multiplier, check the action first, then the fight

A multiplier sees every action that a bot considers. Most actions are not the ones it wants to block,
so asking about the action first ends nearly every call.

> It's better for performance to check the actions first--then no need to get into all the encounter checks if the bot isn't even attempting the action that you're trying to block.

- Links: [2627](https://github.com/mod-playerbots/mod-playerbots/pull/2627#discussion_r3705626428),
  [2604](https://github.com/mod-playerbots/mod-playerbots/pull/2604#discussion_r3750371239),
  [3079](https://github.com/mod-playerbots/mod-playerbots/pull/3079#discussion_r4983760421).
- **Confirmed:** upstream `src/Bot/Engine/Engine.cpp:192-214` runs all multipliers for each action.

## 5. Spec checks are expensive, and so are role checks on real players

`GetPlayerSpecTab` goes through the whole talent map of a player. A role check on a bot only reads
the bot's strategies. The same role check on a real player, or with `bySpec = true`, does the spec
check.

> One thing I know for sure is a spec check is terrible.

- Links: [2604](https://github.com/mod-playerbots/mod-playerbots/pull/2604#discussion_r3753992618),
  [2427](https://github.com/mod-playerbots/mod-playerbots/pull/2427#issuecomment-4584006259)
  ("It's noticeable in pmon.").
- **Confirmed:** upstream `src/Bot/Factory/AiFactory.cpp:68-140`, and
  `src/Bot/PlayerbotAI.cpp:2055, 2424`.

## 6. Do not walk the group when a cheap check can answer

`IsMainTank` and the assist tank functions go through the whole group. Ask `IsTank` first, so that
only tanks pay for it. Never call them for each member inside another walk through the group.

> So instead of directly checking group role iterations like IsAssistTankOfIndex(), first check IsTank() so only tanks run that loop.

- Links: [1943](https://github.com/mod-playerbots/mod-playerbots/pull/1943#issuecomment-3939338878),
  [2776](https://github.com/mod-playerbots/mod-playerbots/pull/2776#discussion_r4005925116)
  ("IsMainTank actually does two loops"),
  [2392](https://github.com/mod-playerbots/mod-playerbots/pull/2392#discussion_r3246084865)
  (three passes made into one), description of
  [2501](https://github.com/mod-playerbots/mod-playerbots/pull/2501).
- **Confirmed:** upstream `src/Bot/PlayerbotAI.cpp:2551-2581` (two loops) and `2661-2732` (the assist
  tank functions already ask `IsTank` first today).
- **Another developer doubted the size of the gain.** nl-saw called it probably negligible in
  [2501](https://github.com/mod-playerbots/mod-playerbots/pull/2501#issuecomment-4791437114).

## 7. Let one bot do the raid-wide work, and let the others read the result

If the answer is the same for all bots, 25 bots should not compute it 25 times.

> Now, only one bot walks the raid and does it only once per second, and everybody else's check is a state lookup and a GUID compare.

- Links: description of [3004](https://github.com/mod-playerbots/mod-playerbots/pull/3004),
  [3004](https://github.com/mod-playerbots/mod-playerbots/pull/3004#discussion_r4385997282) (why the
  mechanic tracker check is cheap).
- **Confirmed:** upstream `src/Util/EncounterHelpers.cpp:1407-1426` and `314-325`.

## 8. Do not repeat an expensive check in the trigger, `isUseful` and `Execute`

One decision then costs two or three searches.

> `isUseful()` runs the same searches that `Execute()` then repeats.

- Links: [3079](https://github.com/mod-playerbots/mod-playerbots/pull/3079#discussion_r4983804648),
  [2736](https://github.com/mod-playerbots/mod-playerbots/pull/2736#discussion_r3952350558) (a cheap
  distance check may be repeated),
  [2570](https://github.com/mod-playerbots/mod-playerbots/pull/2570#discussion_r3567177707).
- **Confirmed:** upstream `src/Bot/Engine/Engine.cpp:166-230`. The upstream review doc asks for the
  same: `.agents/docs/code-review.md:32-33`.

## 9. Order checks by cost, and by how many bots they stop

> I think the general cost runs: combat state/class (both are like nothing), role (not including ones requiring group iteration), action, find target, and roles requiring group iteration. A constant aura is probably good to go early too.

- Links: [2604](https://github.com/mod-playerbots/mod-playerbots/pull/2604#discussion_r3753992618),
  [2570](https://github.com/mod-playerbots/mod-playerbots/pull/2570#discussion_r3567177707),
  [2573](https://github.com/mod-playerbots/mod-playerbots/pull/2573#discussion_r3704791361),
  [2979](https://github.com/mod-playerbots/mod-playerbots/pull/2979#discussion_r4365975386),
  [2517](https://github.com/mod-playerbots/mod-playerbots/pull/2517#discussion_r3487346930).
- **Confirmed** for roles: a role check on a bot is one bit test (upstream
  `src/Bot/PlayerbotAI.cpp:2010-2019`, `src/Bot/Engine/Engine.h:88`).
- **Open disagreement** about role or action first in a multiplier. In
  [2979](https://github.com/mod-playerbots/mod-playerbots/pull/2979#discussion_r4365983547) he wanted
  the role first. The author Vezajin kept the action first because it rejects almost every call, and
  brighton-chi did not answer.

## 10. A multiplier must only read, never write

The engine stops at the first multiplier that returns 0, so the ones after it do not run at all. A
timer that a multiplier starts then starts late or never.

> Multipliers run an unknown number of times per tick, and not at all once an earlier one returns 0, so they shouldn't write state.

- Links: [3020](https://github.com/mod-playerbots/mod-playerbots/pull/3020#discussion_r4815136439), and
  [3020 again](https://github.com/mod-playerbots/mod-playerbots/pull/3020#discussion_r5021894413) when
  the same mistake came back.
- **Confirmed:** upstream `src/Bot/Engine/Engine.cpp:195-214`. This rule is about wrong behaviour as
  much as about speed.

## 11. Look things up by id, not by name

A lookup by spell or value name builds a text key and searches with it. An id is one number compare.
For a value with a qualifier, keep the pointer to the value.

> Looking up by ID is cheaper than matching by name so we try to use ID when we can, particularly for unranked spells.

- Links: [3082](https://github.com/mod-playerbots/mod-playerbots/pull/3082#discussion_r4843483975),
  [2529](https://github.com/mod-playerbots/mod-playerbots/pull/2529#discussion_r3507586574),
  [3166](https://github.com/mod-playerbots/mod-playerbots/pull/3166#discussion_r5028694742) (his
  numbers: 550 to 700 ns with a number as qualifier, about 20 ns with the kept pointer),
  [3020](https://github.com/mod-playerbots/mod-playerbots/pull/3020#discussion_r5022052592) (copying
  the name of every action only to compare it), description of
  [2435](https://github.com/mod-playerbots/mod-playerbots/pull/2435).
- **Confirmed:** upstream `src/Bot/PlayerbotAI.cpp:3274-3410`,
  `src/Bot/Engine/AiObjectContext.h:51-62`. The "spell id" value keeps its answer for 20 s
  (`src/Ai/Base/Value/SpellIdValue.cpp:24`), but finding that value still costs the text key.

## 12. A failed search needs a pause, and an expensive search needs a limit

A search that finds nothing is the longest one, because it tries every spot. Without a pause the bot
repeats it in the next tick. Do the cheap checks before the path, collision or line of sight check.

> When no spot passes, this returns without setting _lastStep, so a bot pinned by walls or clouds runs the whole search again on the next tick

- Links: [3119](https://github.com/mod-playerbots/mod-playerbots/pull/3119#discussion_r4891443265),
  [3067](https://github.com/mod-playerbots/mod-playerbots/pull/3067#issuecomment-7092537603) (up to 144
  walk checks per tick without a limit, fixed there),
  [3067](https://github.com/mod-playerbots/mod-playerbots/pull/3067#discussion_r4644498991),
  [3090](https://github.com/mod-playerbots/mod-playerbots/pull/3090#issuecomment-7451403677),
  description of [3106](https://github.com/mod-playerbots/mod-playerbots/pull/3106).
- **Confirmed** for line of sight (core `Entities/Object/Object.cpp:1410-1434`). **Not checked:** the
  cost of a path.

## 13. Check slow things rarely, but do not slow down reactions in a fight

Long buffs, bookkeeping and notices can wait a second. A trigger that reacts in combat should stop at
the boss state instead. Write intervals in milliseconds: 1 means "every tick", 2 to 99 means seconds,
100 and more means milliseconds.

> I wouldn't throttle this one. Instead, you could reduce the overall performance impact quite a bit by checking `IsBossInProgress` first.

- Links: [3079](https://github.com/mod-playerbots/mod-playerbots/pull/3079#discussion_r4983823539),
  [2979](https://github.com/mod-playerbots/mod-playerbots/pull/2979#discussion_r4365969159),
  descriptions of [2751](https://github.com/mod-playerbots/mod-playerbots/pull/2751) and
  [2771](https://github.com/mod-playerbots/mod-playerbots/pull/2771).
- **Confirmed:** upstream `src/Bot/Engine/Trigger/Trigger.cpp:12-17, 35-51`,
  `src/Bot/Engine/Value/Value.h:62-91`.

## 14. Some values and calls hide a high cost

- "aoe count":
  > `aoe count` is recalculated on every read and compares every pair of possible targets

  [3078](https://github.com/mod-playerbots/mod-playerbots/pull/3078#discussion_r4980196532).
  **Confirmed:** upstream `src/Ai/Base/Value/AoeValues.cpp:12-48`, `AoeValues.h:28`.
- `HasAuraWithMechanic` goes through all auras of the target. `HasAuraState` is one flag:
  [3082](https://github.com/mod-playerbots/mod-playerbots/pull/3082#discussion_r4686444266).
  **Confirmed:** core `Entities/Unit/Unit.cpp:6031-6046, 7632`.
- The cast time multiplier:
  > Cast time is particularly bad. Beats the vast majority of actions and triggers.

  [2737](https://github.com/mod-playerbots/mod-playerbots/pull/2737#issuecomment-5500779852).
  **Confirmed** (what it does, not the size): `src/Ai/Base/Strategy/CastTimeStrategy.cpp:11-52` reads
  the action's target and the current target before it asks whether the action is a spell. Then it
  looks up the spell id by name, calculates the cast time and reads the group's damage.

## 15. A cache is not always faster

If the work is one walk through the raid with a distance check, a cached value costs about as much as
the work itself, and the answer is older.

> From my benchmarking, reading a cached value costs about the same, and throttling hurts the raid.

- Links: [3015](https://github.com/mod-playerbots/mod-playerbots/pull/3015#discussion_r4505023137),
  description of [3023](https://github.com/mod-playerbots/mod-playerbots/pull/3023) (a cached `Unit*`
  can point to a deleted creature, so cache the GUID).
- **Partly right.** The named value lookup does have its own cost (upstream
  `src/Bot/Engine/AiObjectContext.h:45-62`). I did not repeat his benchmark. The upstream doc
  `.agents/docs/cpp-playerbots.md:57-64` recommends cached values more freely than he does.

## 16. Register a trigger only where it can act

> Only rogues can use this, so I think the trigger and `pick lock target` should go in the rogue context and `GenericRogueNonCombatStrategy`. Then other classes don't have to check it every tick.

- Links: [3163](https://github.com/mod-playerbots/mod-playerbots/pull/3163#discussion_r5028410550),
  [3078](https://github.com/mod-playerbots/mod-playerbots/pull/3078#pullrequestreview-6413583786),
  description of [3178](https://github.com/mod-playerbots/mod-playerbots/pull/3178) (copies of one
  trigger, measured at 1.92 µs per check).
- **Confirmed:** upstream `src/Bot/Engine/Engine.cpp:479-494` checks every trigger of the active
  engine.

## 17. Hold a lock only for the lookup, not during a search

Raids on different maps can run on different threads. If one raid holds the shared lock during a
search, the other raids wait.

> This holds the BWL lock through the grid search, and that lock is shared by every BWL instance

- Links: [3020](https://github.com/mod-playerbots/mod-playerbots/pull/3020#discussion_r5022010452),
  description of [2943](https://github.com/mod-playerbots/mod-playerbots/pull/2943). He adds himself
  that this is unlikely to happen in practice.
- **Not checked** in the upstream raid files. Your own store follows the rule, see part 2.

## 18. A cheap refusal in `isUseful` saves all multipliers

> Maybe this check would be better in an `isUseful` override to run before multipliers.

- Link: [2996](https://github.com/mod-playerbots/mod-playerbots/pull/2996#discussion_r5040422958).
- **Confirmed:** upstream `src/Bot/Engine/Engine.cpp:192-195`.
- **He changed his view.** Earlier he saw no use for `isUseful` in raid actions:
  [2736](https://github.com/mod-playerbots/mod-playerbots/pull/2736#discussion_r3952350558),
  [2980](https://github.com/mod-playerbots/mod-playerbots/pull/2980#discussion_r4366016206).

## 19. Script hooks that see the whole server must stop at the spell id or creature entry

A spell hook runs for every spell cast on the server, not only for the raid.

> it's just a direct integer comparison and there's nothing to retrieve.

- Links: [2518](https://github.com/mod-playerbots/mod-playerbots/pull/2518#discussion_r3521766517),
  descriptions of [3111](https://github.com/mod-playerbots/mod-playerbots/pull/3111) and
  [3180](https://github.com/mod-playerbots/mod-playerbots/pull/3180).
- **Confirmed:** the core calls each registered script for every cast (core
  `Scripting/ScriptDefines/AllSpellScript.cpp:87-89`), and his Sunwell scripts return on the id first
  (upstream `src/Ai/Raid/SWP/Util/SWPScripts.cpp:244-258, 381-391`). The Malygos port has no such
  hook in the audited files.

## 20. Small savings

- Leave out checks that cannot fail:
  > You don't need IsInCombat when using FindTargetValue.

  [2594](https://github.com/mod-playerbots/mod-playerbots/pull/2594#discussion_r3704561728),
  [2627](https://github.com/mod-playerbots/mod-playerbots/pull/2627#discussion_r3705293830),
  [3079](https://github.com/mod-playerbots/mod-playerbots/pull/3079#discussion_r4983877856).
  **Partly right:** upstream `src/Util/ThreatHelpers.cpp:42` only guarantees that the unit is in the
  world.
- Distance checks are cheap. `GetExactDist2d` saves a little when the object sizes are known:
  [2857](https://github.com/mod-playerbots/mod-playerbots/pull/2857#discussion_r4130038910),
  [3020](https://github.com/mod-playerbots/mod-playerbots/pull/3020#discussion_r4815236206).
  **Confirmed:** core `Entities/Object/Object.cpp:1302-1330`, `Entities/Object/Position.h:161-184`.
- **Taken back:** in [1852](https://github.com/mod-playerbots/mod-playerbots/pull/1852#discussion_r2574640956)
  he wanted a constant in place of `GetMapId()`. Later he wrote
  "It costs practically nothing anyway"
  ([2229](https://github.com/mod-playerbots/mod-playerbots/pull/2229#discussion_r2970690155)).

## What he accepts as a good result

He measures with `pmon` and compares a strategy with the whole AI time of the raid's bots:

| Strategy | Cost he measured | Share of bot AI time |
| --- | --- | --- |
| Sunwell, during a M'uru kill | 11.5 µs per bot tick | about 6% |
| Sunwell, during a Kil'jaeden kill | 6.0 µs per bot tick | about 4% |
| Sunwell, outside boss fights | 1.7 µs per bot tick | about 2.5% |
| Black Temple, during a Supremus pull | not given | 6.5% |

Sources: descriptions of [3111](https://github.com/mod-playerbots/mod-playerbots/pull/3111) and
[3200](https://github.com/mod-playerbots/mod-playerbots/pull/3200). Your framework: "Performance looks
about the same as the TBC approach too"
([2985](https://github.com/mod-playerbots/mod-playerbots/pull/2985#issuecomment-7201385984)). So he has
no general speed objection to it.

---

# Part 2: what the port breaks

Each finding names the place, how often it runs, and the fix. The findings are sorted by weight inside
each group. The weight is my judgement from reading, not a measurement.

## Group A: runs in a normal pull, speed kill off

### 1. `IsRaidDpsBot` does a spec check for every bot that is not a tank (rule 5)

- **Where:** `src/Ai/Raid/RaidCombatHelpers.cpp:42`, `PlayerbotAI::IsTank(bot, true)`. That call goes
  straight to `GetPlayerSpecTab` (`src/Bot/PlayerbotAI.cpp:2435`).
- **How often:**
  - `EoEEncounter_Malygos.cpp:651` (threat brake): every bot, every tick of Phase 1. This is the main
    cost. The boss, tank and health checks come after it.
  - `EoEEncounter_Malygos.cpp:317` (normal Phase 1 place): once per bot tick for most damage dealers
    and healers.
  - `EoEEncounter_SpeedKill.cpp:549` (burst): every bot tick after the release, speed kill only.
  - `EoESpeedKillSparks.cpp:559` (`RaidOnSpot`): every raid bot in each plan, up to 20 times a second
    while the hold waits for its release, speed kill only.
- **Fix:** ask the class first. Only death knights, paladins, warriors and druids can be tanks by
  spec, so all other classes skip the spec check. For those four, keep the answer in the raid state
  for 1 to 2 s, like the drake healer list. Do not keep it for the whole fight, because the check also
  reads Frost Presence and bear form. At line 651, move `IsRaidDpsBot` to the end of the conditions.

### 2. The tank hold multiplier writes its timer (rules 10, 1, 6, 11)

- **Where:** `src/Ai/Raid/RaidBurstWindow.cpp:39-40` calls `TankHoldReleasesBurst`
  (`src/Util/EncounterHelpers.cpp:1283-1295`). That calls `TankHasHeldBoss` (`1214-1245`), which starts
  and resets the "tank has held the boss since" timer.
- **What goes wrong:** the timer starts only when a burst action reaches this multiplier. If an earlier
  multiplier returns 0, the timer does not start. This is the mistake he named twice on PR 3020.
- **Also:** `src/Ai/Raid/EoE/EoEStrategy.cpp:20` adds the multiplier without the boss gate. Line 1287
  asks `IsMainTank(bot)` before the cheap `!buffsOthers`, so every damage dealer walks the group for
  each burst action. The hold and the current target are looked up by name each time.
- **How often:** each burst action that a bot considers. The action check in front of it is cached, so
  other actions cost little.
- **Fix:** update the timer once per tick in `OnTick`, or once per raid, and let the multiplier only
  read it. Test `!buffsOthers && IsTank(bot) && IsMainTank(bot)` in that order. A tank flagged by the
  raid leader who runs no tank strategy would then no longer count as main tank here, so check that you
  want that.

### 3. The pull countdown strategy runs in every raid, in and out of combat (rules 1, 16)

- **Where:** `src/Bot/PlayerbotAI.cpp:1885-1889` adds "raid prepull" to both engines on every raid
  map. Its three triggers and two multipliers have no boss gate:
  `src/Ai/Raid/RaidPrePullSteps.cpp:312, 392, 479, 441, 501`.
- **How often:** all three triggers on every bot tick of every raid, also when no countdown runs. By my
  count that is about six locked state lookups per bot tick for nothing. `TickRaidWaiting`
  (`RaidWaitingPlaces.cpp:683-688`) and `HeldRecord` (`516-521`) ask `IsInCombat` only after the
  lookup.
- **Fix:** keep one flag per instance, "a countdown or a waiting place is open", and test it first in
  all five. Register the waiting walk trigger only in the non-combat engine. Ask `IsInCombat` first.

### 4. `GetMalygos` falls back to a 250 yd grid search (rule 3)

- **Where:** `EoEEncounter_Malygos.cpp:374-375`.
- **How often:** only while the instance script knows no Malygos. That should be after the kill, once
  his body is gone. I concluded this from the code and did not see it happen. Then every call searches.
  The pull countdown calls it from `EoEPrePull.cpp:47` in nearly every bot tick, in and out of combat.
- **Fix:** delete the two lines. The instance script registers Malygos when he spawns (core scripts
  `Northrend/Nexus/EyeOfEternity/instance_eye_of_eternity.cpp:24-45`), so the search cannot find a
  boss that the script does not know.

### 5. Death knights pick their spark up to four times per tick, by spell name (rules 8, 11)

- **Where:** `EoEEncounter_Malygos.cpp:247-274` (`SparkToGrip`, `SparkToSnare`), called from `308`,
  `621` and `626-634`.
- **How often:** `SparkToGrip` once per tick for each death knight in Phase 1 for his place. While a
  spark lives, the check in `isUseful` and the action add more calls.
- **Fix:** use `SPELL_DEATH_GRIP` and `SPELL_CHAINS_OF_ICE`, which `EoEData.h:33-34` already has. Keep
  both picks in `MalygosView`, as `SparkToKill` does at line 278.

### 6. "Same millisecond" is not "same tick" (rules 7, 15)

- **Where:** `RaidPrePull.cpp:311-317`, `RaidWaitingPlaces.cpp:327-332`, `RaidOpener.cpp:73-78`,
  `RaidResistAura.cpp:311-315`.
- **What goes wrong:** each remembers its result while `getMSTime()` stays the same. `getMSTime()`
  reads the real clock (core `src/common/Utilities/Timer.h:103-108`), so it moves on while the server
  goes through the bots. The raid-wide work then runs again for many bots of the same server tick.
- **How often:** every bot tick. In EoE only the first one matters, and its work is small while Malygos
  lives. In `RaidOpener` the repeated work is a 200 yd grid search, but EoE does not use that file.
- **Fix:** compare with `WorldTick()` (`RaidFight.cpp:58`), or keep the result for 50 to 300 ms.

### 7. Drake spells are checked twice per cast (rule 8)

- **Where:** `EoEEncounter_Drakes.cpp:301-302`: `CanCastVehicleSpell`, then `CastVehicleSpell`, which
  checks again (`src/Bot/PlayerbotAI.cpp:4236-4250, 4346`).
- **How often:** every cast attempt of every damage drake in Phase 3, up to once per bot tick.
- **Fix:** test energy and cooldown with `Affords`, then cast once, as `HealFlight` does at line 287.

### 8. The Tricks of the Trade rule casts the type before it asks for the phase (rule 9)

- **Where:** `EoEEncounter_Malygos.cpp:689-694`.
- **How often:** each spell action of each rogue, in the whole fight.
- **Fix:** ask for the phase before the `dynamic_cast`. Better: make the rule match by action name, so
  the framework answers once per action.

### 9. Every drake computes the same raid-wide place (rule 7)

- **Where:** `EoEEncounter_Drakes.cpp:55-94`, called at `328-332`.
- **How often:** each bot every 300 ms in Phase 3. It is plain distance math, so it is cheap.
- **Fix:** compute it once every 300 ms per raid, in `DrakeInstanceState`.

### 10. Small repeats (rules 8, 11)

- `EoEEncounter_Adds.cpp:198-243`: `IsSafelySheltered` and `OpenBubbles` run in the trigger and again
  in the action. Keep them in `MalygosView`.
- `EoEEncounter_Drakes.cpp:380-392`: `IsSurgeTarget` runs up to three times per bot tick. Same fix.
- `RaidRows.cpp:39-43`: `CurrentTargetOf` finds "current target" by name on each call, also in checks
  that run per action (`EoEDefinition_Malygos.cpp:85-113`, `EoEEncounter_Malygos.cpp:440-444`). Keep
  the pointer to the value once per bot.

## Group B: runs only with `Playerbots.MalygosSpeedKill = 1` (default 0)

### 11. `OwesDuty` calculates the cast time before it knows whether the bot has an order (rules 9, 14)

- **Where:** `EoEEncounter_SpeedKill.cpp:367`.
- **How often:** from the multiplier `KeepsForDuty` (`867-879`), for each spell action of each bot in
  Phase 1. Only a few bots have an order.
- **Fix:** calculate `busyMs` only when `ordered` is true. Nothing after line 368 uses it.

### 12. `PressBurst` tries each cooldown by name every second (rules 11, 12)

- **Where:** `EoEEncounter_SpeedKill.cpp:823-848`, with the `std::map<std::string, uint32>` at
  `EoEEncounter_Malygos.h:102`.
- **How often:** every tick of each damage dealer after the release. Each cooldown is tried again every
  second, also when it has minutes left.
- **Also:** `LustToCast` (`534-545`) reads two auras before it asks `SpeedKillReleased`, and tries both
  spells by name in the trigger and again in the action. This is for shamans only.
- **Fix:** use an array with one slot per row of the cooldown table. Skip a spell that is unknown or on
  cooldown. In `LustToCast`, ask `SpeedKillReleased` right after the class.

### 13. `AllowPetStuns` sets the pet's autocast again every tick (rule 13)

- **Where:** `EoEEncounter_SpeedKill.cpp:470-481` and `455-467`, called at `622`.
- **How often:** every tick of each bot with a pet, also between pulls.
- **Fix:** do it when `allow` changes, and once a second for a new pet.

### 14. The roster check walks the group inside a group walk (rules 6, 13)

- **Where:** `EoEEncounter_SpeedKill.cpp:82-86` (`IsSpeedKillKnight` calls `IsMainTank`), inside the
  walks at `101-112` (`UpdateRoster`) and `412-423` (`MissingOnRoster`).
- **How often:** `UpdateRoster` every 500 ms per raid. `MissingOnRoster` every tick of one bot between
  pulls, for a notice that waits for a stable answer anyway.
- **Fix:** read the main tank's GUID once before the walk and compare with it. Run the notice check
  once a second.

### 15. `HoldsCooldown` looks up the spell by name for each held cooldown (rule 11)

- **Where:** `EoEEncounter_SpeedKill.cpp:864`, which calls `CooldownMs` (`323-344`).
- **How often:** each held cooldown action per tick, in the first part of the opening only.
- **Fix:** keep the cooldown length in `ActionFacts`, or use `RaidSpellIdRef` there.

### 16. A refused duty cast is tried again after 50 ms (rule 12)

- **Where:** `EoESpeedKillSparks.cpp:1237-1254` (`CastDuty`), called from the pulse at `1315-1347`.
- **How often:** up to 20 times a second for each bot whose order is due, until the cast works. The
  planner also runs every 50 ms per raid (`EoEData.h:118`).
- **Fix:** wait about 200 ms after a refused cast. The 50 ms rhythm itself looks deliberate, so I would
  keep it and measure it. Timed events are not part of the trigger and multiplier lines in `pmon`.

### 17. `CountPools` builds its creature list again (rule 8)

- **Where:** `EoESpeedKillSparks.cpp:1371` uses `FindCreatures`, not the kept list of `CreaturesOf`.
- **How often:** each ranged damage dealer per tick in Phase 2 (`EoEEncounter_SpeedKill.cpp:777`), and
  two to three times per plan. The lists are small.
- **Fix:** use `CreaturesOf`, which keeps the list for the bot's current tick.

## Group C: shared files that matter less for Malygos

### 18. The countdown steps check the spec every tick (rules 5, 8, 12)

- **Where:** `RaidPrePullSteps.cpp:102` and `130`, before the class switch. `ReadLongCast` (`168-186`)
  adds a line of sight check and a cast time, and runs again at `309`, `329` and `362`.
- **How often:** each damage dealer per tick during a countdown. For Malygos only the stance and form
  part counts, in the last 10 s, because his script starts the count and `ReadLongCast` returns at once.
- **Fix:** read the spec once at the start of the count into `RaidPrePullBot`. Test the time window
  before the line of sight.

### 19. `RaidOpener` does a spec check and a grid search per action (rules 3, 5, 7)

- **Where:** `RaidOpener.cpp:149` (`IsRaidDpsBot`), `85-88` (200 yd search), `257-277` (multiplier).
- **How often:** up to several times per action, and also after every boss is released. The EoE
  strategy does not use this file.
- **Fix:** findings 1 and 6 solve most of it. Stop the search once all known bosses are released.

### 20. Other shared places, not used by EoE in this branch

- `RaidAntiFear.cpp:84-112`: the trigger, `isUseful` and `Execute` run the same cast checks. Line 50
  asks `IsHeal(member)` for real players too, which is a spec check (rules 8, 5). Keep the target from
  the trigger.
- `RaidFight.cpp:60-78`: `RaidCreatureList` searches once per server tick. 200 to 300 ms is enough for
  most lists (rule 3).
- `RaidResistAura.cpp:394`: `HasAura("aspect of the wild")` by name (rule 11). Use the ranked spell
  check from line 396.
- `RaidCombatHelpers.cpp:81-114`: tries 18 heals by name for every class (rule 11). Use one short list
  per class.
- `RaidRedirectThreat.cpp:38-61`: walks the group to find the victim it already has (rule 6). Ask
  whether the victim is a player in the same group.
- `RaidEncounter.cpp:151-152`: the main tank role asks `IsMainTank` without `IsTank` first (rule 6).
  The caution from finding 2 about flagged main tanks applies here too.
- `src/Util/EncounterHelpers.cpp:760-862`: `FindNearestPositionClearOfHazards` makes 16 collision
  checks per ring, with no limit and no pause after a failed search (rule 12). The cheap hazard test
  does come first, which is right. Nothing in this branch calls it, so give it a limit before it goes
  upstream.

## What already follows the rules by design

| Rule | How the port does it | Where |
| --- | --- | --- |
| 1 | Triggers open only while the boss is in progress, or while the bot sits on a drake. The gap he named on PR 2985 is closed. | `RaidEncounterRules.h:210-216`, `RaidEncounter.cpp:348-351`, `EoEDefinition_Malygos.cpp:129-132` |
| 1 | The boss states are read once per bot and trigger pass. | `RaidEncounter.cpp:120-134` |
| 1 | Between pulls only the tick runs. It stops at the setting, then at 60 yd. | `EoEDefinition_Malygos.cpp:138`, `EoEEncounter_SpeedKill.cpp:608-613` |
| 3, 7 | One creature search per raid every 300 ms, by entry, around a fixed centre. | `EoEEncounter_Malygos.cpp:70-76, 457-471` |
| 4, 9 | Rules ask for the action, then the boss state, the role, and the predicate last. Each action is classified once and remembered. | `RaidEncounterRules.h:189-196`, `RaidEncounter.cpp:197-244, 288-336` |
| 7 | One bot plans the sparks. The drake healer list is read every 2 s per raid, the main tank once per server tick per raid. | `EoEEncounter_SpeedKill.cpp:556-569`, `EoEEncounter_Drakes.cpp:171-192`, `EoEEncounter_Malygos.cpp:84-91` |
| 8 | Each bot keeps one view per server tick and fills its fields on first use. | `EoEEncounter_Malygos.cpp:343-350`, `RaidFight.h:62-100` |
| 10 | The threat brake is written in the tick. Its multiplier only reads. | `EoEEncounter_Malygos.cpp:646-687` |
| 11 | Tank cooldowns go by class, then by spell id. `RaidSpellIdRef` keeps the pointer to the value. | `RaidTankDefensive.cpp:119-151`, `RaidCombatHelpers.cpp:78` |
| 12 | Waiting places: after a failed look the bot waits 1 s, then 2 s, then 4 s, and tries at most 4 paths. | `RaidWaitingPlaces.cpp:56-57, 482-490, 695-707` |
| 13 | Triggers have intervals in ms (200, 300, 500), and the gate wrapper keeps them. | `EoEDefinition_Malygos.cpp:148-160`, `RaidEncounter.cpp:372-382` |
| 16 | Rows with the same trigger share one node, so the engine checks it once. | `RaidEncounter.cpp:579-592` |
| 17 | The raid state store locks only the lookup. | `RaidInstanceState.h:73-86, 102-104` |
| 18 | Rows with an action that may refuse do it in `isUseful`. | `EoEDefinition_Malygos.cpp:23-40` |

Rules 2, 3 and 14: a search through all audited files found no "find target", "nearest ...", "possible
targets" or "aoe count" value.

On PR 2985 he also asks to join helpers that exist twice. The port still uses both pairs:
`IsTauntAction` beside the family `Taunt`, and `IsDpsCooldownAction` beside the table `BurstCooldowns`
(`EoEEncounter_SpeedKill.cpp:355, 835, 898`). That is about clean code, not speed.

---

# Part 3: what I read, and what I could not read

**Downloaded:** all 1,863 pull requests of the repo (open, closed and merged) with their reviews, 4,358
inline review comments and 11,101 conversation comments. GitHub stops one listing after 10,000 items,
so I fetched the rest from the other end until the two parts overlapped.

**Texts by brighton-chi:**

| Kind | Count | How I read them |
| --- | --- | --- |
| Inline review comments | 663, in 113 PRs | all read |
| Review texts | 32 (of 401 reviews in 123 PRs, the rest have no text) | all read |
| Conversation comments | 489, on 237 PRs | all searched with a wide word list; the matching paragraphs of 96 comments read; the other 393 searched with a second list, whose 18 hits held no speed rule |
| PR descriptions | 182 | the lines matching the word list read |

So for conversation comments and descriptions I do not claim that I read every line. A speed remark that
uses none of my search words could be missing. I checked the set of PRs against GitHub's own search for
his comments, reviews and PRs. The only difference was one PR (2503) that GitHub lists as reviewed by
him but for which it returns no review of his.

**Not read:** 155 comments of his on issues, the Discord links, pictures, deleted comments, and earlier
versions of edited comments.

**About the source:** since November 2026 many of his long comments are self-review logs that Claude
wrote and he posted. The "dismissed" decisions in them are his.

**Your code:** I read all files in `src/Ai/Raid/EoE/`, all files directly in `src/Ai/Raid/`, and
`src/Ai/Base/Value/BossTankHoldValue.h`. Of `src/Util/EncounterHelpers.cpp` and `.h` I read everything
your branch changes against upstream and the upstream functions that your code calls, not the whole
file. I changed nothing. I checked the line numbers of all findings again after your commit `5340e4148`.
