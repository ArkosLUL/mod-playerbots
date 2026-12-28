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

## Prepared, waiting for the user's go

Each row has its text beside this file, `shared-changes-upstream.<name>.HANDOVER.md` (the first line
is the title), and its commit in `patches/<name>.patch` on 2026-12-27.
Nothing is pushed or posted. A sent row moves to "Sent", and its text and patch go.

To send one: apply the patch with `git am` on a branch from the base, push it to the user's fork, open
the PR with the text. mod-playerbots takes no more than three PRs from the user that are not drafts,
so open those as drafts. Each gets a `/self-review` first, its report posted as a comment and never
committed; the user ticks the AC guidelines box.

| Name | Base | State |
|---|---|---|
| `heal-absorb` | mod-playerbots `test-staging` `b9a62aff2` | From `9e9e1aaa5`. **Send with #3064**: upstream's healers never pick a player at full health, so alone it changes nothing |

## 1. Fixes that stand alone

Each needs nothing from our raid PRs. Read again on 2026-12-27 against `upstream/test-staging`
`b9a62aff2`. **Read the upstream code before you offer a row**: half of this list had been fixed there or
never applied, and `git apply --3way --check` passes for commits that do not apply.

| PR | What it does | Why | Commits | Files |
|---|---|---|---|---|
| Battle rez on bosses only | Setting `Playerbots.BattleRezBossOnly`: Rebirth and Reincarnation wait for a boss fight | Trash used them up. Ships as 1 here; upstream turned down a boss-only Heroism (see "Turned down"), so offer it as 0 | `bc424ab95` | `AttackersValue.{h,cpp}`, `GenericTriggers.cpp`, `HealthTriggers.cpp`, conf |
| Seed of Corruption | Never on a boss, on trash without the warlock's own Corruption first, and not where a Seed already is or flies to | Our own Seed removes Corruption there | `ae9c855fa`, `743f6af28` for `WarlockValues.cpp` | `WarlockActions.{h,cpp}`, `WarlockValues.{h,cpp}`, `WarlockAiObjectContext.cpp`. Overlaps #3007: send after it |
| Passengers of ships in an instance | The skip for passengers of a moving ship (#3057) holds only outside instances, so a bot there gets its ship looked up again every second | A bot that rocket-jumped to the enemy gunship stayed a passenger of its own, and the enemy captain ignored it. That lookup finds no deck between two ships and can stop a jump there (28 of 1,501); our Gunship code brings those bots across, upstream has nothing for it | `eda197f8a`, played in window 249, 59 Gunship pulls: the captain fights the boarding tank for 75 to 78% of a freeze (never before), no bot fell between the ships | `PlayerbotAI.cpp` |
| Taunt on snare target | `IsTauntAction` also knows `CastTauntOnSnareTargetAction` | A protection warrior casts it at an enemy that chases a player who is no tank, so it slips past every raid rule that forbids taunting, such as Kalecgos' (one tank taunts). Found in #2876's self-review; `ClassifyAction` there names it beside `IsTauntAction` and can then drop it | none yet, `Custom` has the bug too | `EncounterHelpers.cpp` |
| Threat to the tank | New behaviour more than a fix, and does not apply. Hunters and rogues redirect threat to the tank on packs before they use area damage; Tricks on the main tank checks its 20 yd | It came only after threat was lost, and an out of range Tricks was tried every tick | `75c202e85`, `191fbef94` | `HunterAiObjectContext.cpp`, `GenericHunterStrategy.cpp`, `RogueAiObjectContext.cpp`, the rogue strategies, `RogueValues.cpp` |

Nothing to send:

- Fixed upstream: trades (`df4f4e22c`) by #3116; pet and guardian taunts (`76ffa8a9e`, `79210c53f`) by
  #3094; a raid strategy kept after a login on another map (`1dc491215`) in `PlayerbotHolder::OnBotLogin`.
- Intervene (`06e61760f`): upstream's warriors cast it only at one Karazhan boss.
- Shadowfiend (`e5fe0cc17`): upstream's healers cast it below 40% mana. Only its `boost` strategy ignores
  mana, and whether that fires on a boss at the pull is unchecked. It would need a fix of its own.

## 2. Belongs to a PR that is open

Carry these over with the next sync of that PR, on the user's go.

| PR | What | Commits |
|---|---|---|
| #2985 helpers | Upstream's cooldown list and the wait for the tank: settled in [raid-pr-reexport](../raid-pr-reexport/raid-pr-reexport.PLAN.md) § Cooldown list | `9481747bb`, `262fc32ad` |
| #2985 helpers | Changes since the export to `RaidDefensive`, `RaidTankDefensive`, `RaidRedirectThreat`, `RaidResistAura`, `RaidBurstWindow`, `RaidAntiFear`, `RaidOpener`, `RaidHumanTankCall`, `RaidSplash`, `RaidCombatHelpers` | diff below |
| #2985 helpers | Aspect of the Wild: a drained holder still counts, and stays when no other hunter can take over; the boss is searched last in the resistance triggers | `3ebc13528`, `20c1cf9af`, `62922fb42`, the rest of `4bd3e88e3` |
| #2985 helpers | `ReadyAreaShout` and `CastAreaShout`: Challenging Shout and Roar aimed at the bot itself, which `CanCastSpell` always refuses because players are immune to taunts. The generic tank strategies aim at the enemy and are fine | `21817d9dd` |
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
| `RaidHealerEngine` | Healers stay in combat mode while a boss leaves them without a target | Built 2026-12-28 as a shorter version on local branch `raid-healer-combat-mode`, text in [eoe-rebuild](../eoe-rebuild/eoe-rebuild.HEALER-PR.md) |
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
- `61011f323`: bots spread round their own group when the master is not in it. Every bot got the same
  angle and the raid stood on one point. `MovementActions.cpp`.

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
- `PlayerbotFactory.cpp`: warlock bots know Inferno and carry Infernal Stones (`4c188fed2`, `8f1020377`).
  Only our Lich King strategy casts it, so it goes with that PR.
- Settings of single bosses: `Playerbots.MalygosSpeedKill`, Putricide's.
- RaidObs, pmon and their trace names.

Kept here by the user's word, though it would stand alone: rogues renew a poison out of combat below 20
minutes (`ccbce5eb8`, `RogueTriggers.{h,cpp}`, `RogueActions.{h,cpp}`).

## 7. Turned down

- Heroism and Bloodlust on bosses only (`346926bc9`), #2987, closed by the maintainers on 2026-11-14:
  they want no fixed limit where `boost` can be switched off. Their own idea was a separate Bloodlust
  strategy that players can turn off.
- Two AzerothCore issues, left out by the user on 2026-12-27: the chase crash (fixed here by `d1a1b5463`,
  reachable on master by reading, not reproduced; log `env/dist/logs/crashes/gdb-2026-12-07-19-54-08.txt`)
  and Death Plague (found by reading, no retail source, never seen).

## 8. Shared, but not from strategy work

Not listed one by one; `unsent.py` shows the commits. Class rotation changes (August and October
2026), smart loot, the BiS dataset and simulation weights, gems, enchants, tinkers and progression
limits, `destroygear`, bags, glyphs, hunter pets, rebuffing (`d9820a94b`), stat collection
(`9cbdbfd75`, `421df6d8c`).

## 9. AzerothCore fixes

In the server repo's `Custom`, by the user, not in AzerothCore. They go to
`azerothcore/azerothcore-wotlk`, each as an issue or PR of its own. Checked 2026-12-27 against master
`5b46939e2500`: the resistance fixes, Flame Leviathan's Freya adds and the crashes of the mail script
and `.server debug` are fixed there. Faerlina is issue #29435, the chase crash is under "Turned down".

| Commit | What |
|---|---|
| `fb271727f` | Looking up a player no longer takes a lock |
| `d18ccc150` | Setting `LoadLocales`: a server with only English clients can skip the texts in other languages, about 300 MB. On by default |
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
| #3175 | Item use during Auto Shot and on the move. Tested old against new on a separate server 2026-12-27; on the move only a healing potion on command | open |
| #3176 | Offensive potions. Since 2026-12-27 also: a DPS bot with one drinks no mana potion on a boss, simpler than `Custom`'s class list (`9bcc43b72`, `4bd3e88e3`). Tested old against new on a separate server 2026-12-27, on dummies and Gruul, not on Illidan. The test found that a bot in combat with trash drank before the boss fight began; the fix (`25cd4b8f9`) was pushed the same day, and `Custom` has the same check | draft, on #3175 |
| #3177 | Hysteria on the best physical damage dealer. Tested old against new on a separate server 2026-12-27 | open |
| #3182 | Server load, six fixes. Tested old against new on a separate server 2026-12-27, without `pmon` and the remake at the player's level | draft |
| #3007 | Ritual of Souls | open |
| #2988 | Holy Shield | merged |
| AzerothCore #29158 | Banish on Malygos' Power Sparks | merged |
| mod-individual-progression #1319 | Yogg-Saron's kill moves players on, not tested in game | open, 2026-12-27 |
| mod-individual-progression #1320 | Level and health of seven 10-player adds | open, 2026-12-27 |
| mod-individual-progression #1321 | Sapphiron's ice blocks and the Four Horsemen's marks on 10 and 25 | open, 2026-12-27 |
| AzerothCore issue #29435 | Widow's Embrace does nothing to Faerlina with 25 players; fixed here by `34e8843f2` | open, 2026-12-27 |
| AzerothCore issue #29436 | A Frost Sphere killed near the ground slides off its Permafrost. The user declined the fix on our server (2026-12-26) | open, 2026-12-27 |
| #3188 | A bot forgets its attack order when it dies, from `1e29f574e`. Tested old against new on a separate server 2026-12-27 | draft, 2026-12-27 |
| #3189 | Rebirth out of form at any mana, never on a player who can get up alone, from `23246e0f5`, `d9817f98c`, `ae7357f37`. Tested old against new on a separate server 2026-12-27. Our raid PRs change `PartyMemberToResurrect` too | draft, 2026-12-27 |
| #3190 | The same character can't log in twice, the cause of the server crash of 2026-09-04. `Custom` has the same code since 2026-12-27: a real player's login also logs out a bot that is still loading, between maps, without its AI yet, or whose master is not the player who added it. Tested old against new on a separate server 2026-12-27: a random bot in a group; an alt of a linked account is not tested | draft, 2026-12-27 |
| #3191 | No pause after a bot's own near teleport in combat, from `e131b1990`. Tested old against new on a separate server 2026-12-27 | draft, 2026-12-27 |
| #3192 | Knockbacks with a negative speed, and throws at outer walls, the same code as on `Custom` (`f7be4cbe4`, `9ff3ba8c2`, `003feac5d`). #3014 rewrites it but still loses the pull | draft, 2026-12-27 |
| #3185 (Vezajin's) | Cached units kept by GUID, the same as our `2ecfc013c` and `cbb0e0175`. Asked there to add the four reads of a boss's spell target that can be freed memory: `GetInfernoTarget`, `GetAirBurstTarget`, `AssignCthunSpots`, `RaidOnyxiaSpreadOutAction::Execute`. Vezajin adds them there. `Custom`'s `Resolve()` calls `GetUnit` without a check that the bot has a map, which stops the server; #3185 has the check, so take its version with the merge | open, agreed 2026-12-27 |
