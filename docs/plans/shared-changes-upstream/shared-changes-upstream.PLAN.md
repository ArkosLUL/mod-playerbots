# Shared changes to send upstream

Changes to shared code (outside one raid's folder) that the raid strategy work needed, that live on
`Custom` and that no pull request carries. The user started sending them on 2026-12-27, together with
the bugfixes in our mod-individual-progression and issues for AzerothCore bugs. Every push, PR, issue
and text still waits for the user's go.

Checked 2026-12-27 against `upstream/test-staging` `dae520d16` and the heads of our eleven open PRs.
Hashes are `Custom` commits; many also hold boss code, so take only the named files.

## Keeping it

- A merge that changes shared code adds its row here in the same cycle. `merge-lane.sh` names the
  shared files a lane changed.
- A row that gets a PR moves to "Sent" with its number; once merged upstream it goes.
- `python -X utf8 docs/plans/shared-changes-upstream/unsent.py` lists, commit by commit, the shared
  lines on `Custom` that are neither upstream nor in one of our open PRs (read-only, about a minute).
  Lines under `src/Bot/Debug/` are RaidObs and pmon, which never go into a PR.

## First batch, prepared 2026-12-27

Each row has its text beside this file, `shared-changes-upstream.<name>.HANDOVER.md` for a PR (the
first line is the title) and `.ISSUE.md` for an issue, and its commit in `patches/<name>.patch`.
Nothing is pushed or posted. A sent row moves to "Sent", and its text and patch go.

To send one: apply the patch with `git am` on a branch from the base, push it to the user's fork, open
the PR with the text. mod-playerbots takes no more than three PRs from the user that are not drafts,
so open those as drafts. Each gets a `/self-review` first, its report posted as a comment and never
committed; the user ticks the AC guidelines box.

| Name | Base | State |
|---|---|---|
| `knockback-walls` | mod-playerbots `test-staging` `b9a62aff2` | From `f7be4cbe4` and `9ff3ba8c2`, changed: `Custom` halves a throw's speed, so in 94 of 134 Web Wraps the stun caught the bot in the air at two thirds of the way. The branch keeps the speed and shortens the flight, on `Custom` since 2026-12-27. **Test it on Maexxna before the PR**: [jobs](maexxna-throws.jobs.json), compare with window 245. The core caps the flight at 28 yd/s, so a bot over 56 yd from the wall is still stunned in the air. #3014 rewrites the same code but still loses the pull |
| `heal-absorb` | same | From `9e9e1aaa5`. **Send with #3064**: upstream's healers never pick a player at full health, so alone it changes nothing |
| `ac-chase-crash` | issue | Fixed here by `d1a1b5463`. Reachable on master by reading, not reproduced |
| `ac-death-plague` | issue | Found by reading, no retail source and never seen: weak |

The issues on the game form need the output of `.server debug` when they are filed. The crash log is
`env/dist/logs/crashes/gdb-2026-12-07-19-54-08.txt`.

## 1. Fixes that stand alone

Each needs nothing from our raid PRs. Suggested PRs, best first.

| PR | What it does | Why | Commits | Files |
|---|---|---|---|---|
| Rebirth out of form | A druid who does not tank leaves Moonkin or Cat Form to cast Rebirth, at any mana, and only when the cast can go out | Balance and cat druids never cast it in their form | `23246e0f5`, `d9817f98c` | `DruidActions.{h,cpp}` |
| Who gets a battle rez | No Rebirth on a player who still has a soulstone or Reincarnation to use | It wasted the raid's Rebirth | `ae7357f37` | `PartyMemberToResurrect.{h,cpp}`, `HealthTriggers.h`, `DruidActions.{h,cpp}`, `ValueContext.h` |
| Battle rez on bosses only | Setting `Playerbots.BattleRezBossOnly`: Rebirth and Reincarnation wait for a boss fight | Trash used them up. Ships as 1 here; upstream turned down a boss-only Heroism (see "Turned down"), so offer it as 0 | `bc424ab95` | `AttackersValue.{h,cpp}`, `GenericTriggers.cpp`, `HealthTriggers.cpp`, conf |
| Pet taunts | Pets and guardians do not taunt while the group has another tank | Growl, Torment, Suffering and the Spirit Wolves' Twin Howl pulled bosses off the tank | `76ffa8a9e`, `79210c53f`, resolved again in merge `111b14abc` | `PetsAction.{h,cpp}`, `Playerbots.cpp` |
| Area taunts | `EncounterHelpers::ReadyAreaShout` and `CastAreaShout` cast Challenging Shout and Roar past the general check | The check asks whether the bot itself can be taunted, and players are immune, so bots never cast either. The generic tank strategies still have the fault: fix them in this PR too | `21817d9dd` | `EncounterHelpers.{h,cpp}` |
| Intervene | A warrior tank with an attacker on him does not Intervene | He ran away from the boss | `06e61760f` | `WarriorActions.{h,cpp}` |
| Seed of Corruption | Never on a boss, on trash without the warlock's own Corruption first, and not where a Seed already is or flies to | Our own Seed removes Corruption there | `ae9c855fa`, `743f6af28` for `WarlockValues.cpp` | `WarlockActions.{h,cpp}`, `WarlockValues.{h,cpp}`, `WarlockAiObjectContext.cpp`. Overlaps #3007: send after it |
| Infernal | Warlock bots know Inferno and carry Infernal Stones | Without both the spell never works | `4c188fed2`, `8f1020377` | `PlayerbotFactory.cpp` |
| Shadowfiend | A healing priest holds it until half the mana is gone | It was cast near full mana | `e5fe0cc17` | `PriestTriggers.{h,cpp}` |
| One potion a fight | Casters with their own mana tools, and hunters, keep the fight's one potion for damage; a potion on cooldown is not tried again each tick | The mana potion always won | `9bcc43b72`, `4bd3e88e3` for hunters | `UseItemAction.{h,cpp}`, `PlayerbotAI.{h,cpp}`, `ItemUsageValue.cpp`, `GenericWarlockStrategy.cpp`. After #3176 |
| Spreading out | Bots spread round their own group when the master is not in it | Every bot got the same angle and the raid stood on one point | `61011f323` | `MovementActions.cpp` |
| Raid strategies after a login | The strategy comes from the map the bot stands on, and is no longer saved | A bot saved in Serpentshrine Cavern kept that strategy in The Eye | `1dc491215` | `PlayerbotAI.{h,cpp}`, `PlayerbotRepository.{h,cpp}` |
| Pause after a teleport | No 1 to 2 s pause after a near teleport in combat | There it is Blink, the Demonic Circle or a boss's teleport, and the pause got bots killed | `e131b1990` | `PlayerbotAI.cpp` |
| Passengers of ships in an instance | The skip for passengers of a moving ship (#3057) holds only outside instances, so a bot there gets its ship looked up again every second | A bot that rocket-jumped to the enemy gunship stayed a passenger of its own, and the enemy captain ignored it. That lookup finds no deck between two ships and can stop a jump there (28 of 1,501); our Gunship code brings those bots across, upstream has nothing for it | `eda197f8a`, not tested in game yet | `PlayerbotAI.cpp` |
| Threat to the tank | Hunters and rogues redirect threat to the tank on packs before they use area damage; Tricks on the main tank checks its 20 yd | It came only after threat was lost, and an out of range Tricks was tried every tick | `75c202e85`, `191fbef94` | `HunterAiObjectContext.cpp`, `GenericHunterStrategy.cpp`, `RogueAiObjectContext.cpp`, the rogue strategies, `RogueValues.cpp` |
| Ship passengers | A bot that jumps to another ship in an instance becomes that ship's passenger | Since upstream #3057 the check once a second skips every passenger of a moving ship, so at the Gunship Battle the enemy captain ignores bots who board | The Raid progression loop session builds and tests it on `Custom` with its Gunship round; send it after that | `PlayerbotAI.cpp` (`shipPassenger`) |

Trades (`df4f4e22c`) are fixed upstream by #3116.

**Open bug, fixed nowhere:** `PlayerbotAI::chatCommands` and `chatReplies` are plain lists that one
thread fills while another empties them (`HandleCommands`). It crashed the server once
(`env/dist/logs/crashes/gdb-2026-09-04-19-44-12.txt`).

## 2. Belongs to a PR that is open

Carry these over with the next sync of that PR, on the user's go.

| PR | What | Commits |
|---|---|---|
| #2985 helpers | Upstream's cooldown list and the wait for the tank: settled in [raid-pr-reexport](../raid-pr-reexport/raid-pr-reexport.PLAN.md) § Cooldown list | `9481747bb`, `262fc32ad` |
| #2985 helpers | Changes since the export to `RaidDefensive`, `RaidTankDefensive`, `RaidRedirectThreat`, `RaidResistAura`, `RaidBurstWindow`, `RaidAntiFear`, `RaidOpener`, `RaidHumanTankCall`, `RaidSplash`, `RaidCombatHelpers` | diff below |
| #2985 helpers | Aspect of the Wild: a drained holder still counts, and stays when no other hunter can take over; the boss is searched last in the resistance triggers | `3ebc13528`, `20c1cf9af`, `62922fb42`, the rest of `4bd3e88e3` |
| #2986 Ulduar | A bot on a seat that turns keeps its facing; a vehicle's gun aims in any direction; the check interval of "nearest vehicles" with a 200 yd variant; `GatherStrategyTargetExclusions` | `b8d8c2999`, `dd08197fe`, `5d442814e`, `743f6af28` |

`git diff origin/raid-shared-helpers Custom -- 'src/Ai/Raid/*.h' 'src/Ai/Raid/*.cpp'` shows the
helper changes, trace names included: those stay here. #2876 is up to date; its `UnitGate` and `Open()`
were left out on purpose and go with an Icecrown Citadel PR.

## 3. New shared raid helpers

They build on #2876 and #2985, so they come after those. Each could be a PR of its own; they are
documented in [docs/raids/README.md](../../raids/README.md).

| Helper | What it gives a strategy | Before it can go |
|---|---|---|
| `RaidPredictiveHealing` | Healers start a heal before a known hit lands on the tank, and do not cancel an early one | The user wants this PR. Remove the test setting (`51aca15d6`) and the every-second-raid switch (`a2aea4f09`). Its hooks in `PlayerbotAI.{h,cpp}`: `03f5a8817`, `5c132ed5d` |
| `RaidHealerEngine` | Healers stay in combat mode while a boss leaves them without a target | Hooks in `6cf7aa701`. The ToC and OS PRs name it as a candidate |
| `RaidRows`, `RaidFight`, `RaidGeometry` | Short rows for triggers, stands and actions, what a bot reads built once a tick, geometry with native tests | `74b46ed13`, `55e60d7c7`, `6bc47adb8`. Only with a raid that uses it (OS, the rebuilt Ulduar bosses) |
| `RaidPrePull*`, `RaidWaiting*` | A pull countdown and waiting places | Has its own plan, [raid-pre-pull](../raid-pre-pull/), and its PR waits for the user |
| `BurstWindowStrategy` | Cooldowns together in one window, held on trash | `9db489627`, `ec2b7b79e`, `e6b766901`. Upstream may not want the trash hold, see "Turned down" |
| Toravon's rows in `BossAuraActions` and `BossAuraTriggers` | Frost resistance for the Vault of Archavon | `a3432fcec`, goes with that raid's strategy |

## 4. For unattended test runs

Useful upstream only with a word on what drives them: a bot that is its own master and leads a raid
with no player online.

- `9c8bdbf1d`, `a664c7951`, `fabd101d8`: such a leader's bots log in, finish their teleports and stay
  online. `PlayerbotMgr.{h,cpp}`, `RandomPlayerbotMgr.cpp`, `PlayerbotOperations.h`, `Playerbots.cpp`.
- `103226251`: a caller can keep chosen items out of a bot's gear. `PlayerbotFactory.{h,cpp}`.

## 5. Speed

Not in #3182, and none of it needs a raid strategy.

- `2837e30af`: a few bot logins a tick instead of a whole batch in one, which stopped the server for
  over a second. `PlayerbotMgr.{h,cpp}`, `RandomPlayerbotMgr.cpp`.
- `9c2151c91`, `060289031`: a bot's talent tab is cached. `AiFactory.{h,cpp}`, `Playerbots.cpp`.
- `4427bbd26`: the check for a random bot's account no longer walks every account.
  `PlayerbotAIConfig.{h,cpp}`, `PlayerbotFactory.cpp`, `RandomPlayerbotFactory.cpp`.
- `c5678a24d`: faster server start. `RandomPlayerbotFactory.cpp`, `RandomPlayerbotMgr.cpp`,
  `PlayerbotAIConfig.cpp`.

## 6. Stays here

Hooks for one boss inside shared files. Upstream would want them in the boss's strategy:

- Val'kyr drops at the Lich King: `0592bd61c`, `a041edc27` (`GenericTriggers.cpp`,
  `PartyMemberToResurrect.cpp`).
- No Rebirth on, and no self-resurrection of, a raider at 0 sanity on Yogg-Saron: `6bf06f541`.
- Impale and Faction Champions rules in `GenericTriggers.cpp`: `cf6b40c0a`, `52b587fd7`.
- `PlayerbotAI.cpp`: Blood-Queen's Frenzied Bloodthirst is not dispelled (`3d943d563`), Valithria's
  dreamers cast in flight (`9cfff45d9`). Both go with an Icecrown Citadel PR.
- Settings of single bosses: `Playerbots.MalygosSpeedKill`, Putricide's.
- RaidObs, pmon and their trace names.

## 7. Turned down

- Heroism and Bloodlust on bosses only (`346926bc9`), #2987, closed by the maintainers on 2026-11-14:
  they want no fixed limit where `boost` can be switched off. Their own idea was a separate Bloodlust
  strategy that players can turn off.

## 8. Shared, but not from strategy work

Not listed one by one; `unsent.py` shows the commits. Class rotation changes (August and October
2026), smart loot, the BiS dataset and simulation weights, gems, enchants, tinkers and progression
limits, `destroygear`, bags, glyphs, hunter pets, rebuffing (`d9820a94b`), stat collection
(`9cbdbfd75`, `421df6d8c`).

## 9. AzerothCore fixes

In the server repo's `Custom`, by the user, not in AzerothCore. They go to
`azerothcore/azerothcore-wotlk`, each as an issue or PR of its own. Checked 2026-12-27 against master
`5b46939e2500`: the resistance fixes, Flame Leviathan's Freya adds and the crashes of the mail script
and `.server debug` are fixed there. Faerlina and the chase crash are in the first batch.

| Commit | What |
|---|---|
| `fb271727f` | Looking up a player no longer takes a lock |
| `76f0fd6c3`, `e98ba65bc` | GM commands for a group: reset cooldowns, clear Sated and Exhaustion |

Stay here: the Lich King buff changes (`445201df9`, `17cd37e61`), Algalon's longer timer
(`1c4861931`), loot limits, navprobe, client and Docker tooling. `ba90ddaca` only takes back our own
change `5ba79c3c4`.

## 10. mod-individual-progression

What our `Custom` has beyond the first batch: the Four Horsemen's movement (`79fdfcc`) is a feature,
and Sapphiron's and Kel'Thuzad's damage in the 40-player raid (`a7c7c33`, `8ddbd7c`, `cbb1a7a`) is
tuning. Neither is a bugfix, so both stay here.

Once the PRs under "Sent" are merged, the next upstream merge into `Custom` replaces our own versions:
`3825f44` (Yogg-Saron), `f83e098` and `481d8d2` (the files `wotlk_naxxramas_adds.sql` and
`wotlk_icecrown_trash.sql` go), `540126e` and `17703b1`.

## Sent

| PR | What | State |
|---|---|---|
| #3175 | Item use during Auto Shot and on the move | open |
| #3176 | Offensive potions | draft, on #3175 |
| #3177 | Hysteria on the best physical damage dealer | open |
| #3182 | Server load, six fixes | draft |
| #3007 | Ritual of Souls | open |
| #2988 | Holy Shield | merged |
| AzerothCore #29158 | Banish on Malygos' Power Sparks | merged |
| mod-individual-progression #1319 | Yogg-Saron's kill moves players on, not tested in game | open, 2026-12-27 |
| mod-individual-progression #1320 | Level and health of seven 10-player adds | open, 2026-12-27 |
| mod-individual-progression #1321 | Sapphiron's ice blocks and the Four Horsemen's marks on 10 and 25 | open, 2026-12-27 |
| AzerothCore issue #29435 | Widow's Embrace does nothing to Faerlina with 25 players; fixed here by `34e8843f2` | open, 2026-12-27 |
| AzerothCore issue #29436 | A Frost Sphere killed near the ground slides off its Permafrost. The user declined the fix on our server (2026-12-26) | open, 2026-12-27 |
| #3188 | A bot forgets its attack order when it dies, from `1e29f574e` | draft, 2026-12-27 |
| #3185 (Vezajin's) | Cached units kept by GUID, the same as our `2ecfc013c` and `cbb0e0175`. Asked there to add the four reads of a boss's spell target that can be freed memory: `GetInfernoTarget`, `GetAirBurstTarget`, `AssignCthunSpots`, `RaidOnyxiaSpreadOutAction::Execute`. If Vezajin says no, a small PR of ours: `m_targets.GetUnitTargetGUID()` instead of the pointer. `Custom`'s `Resolve()` calls `GetUnit` without a check that the bot has a map, which stops the server; #3185 has the check, so take its version with the merge | open, asked 2026-12-27 |
