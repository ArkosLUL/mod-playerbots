# Raid PR re-export: bring the draft stack up to Custom and open the Obsidian Sanctum draft

## Context

The raid stack on upstream `mod-playerbots/mod-playerbots` (base `test-staging`, head branches on
`origin` = the user's fork) is all drafts; every local branch equals `origin` and last merged
upstream at `889e9dd6e`:

| PR | Branch | Head | Worktree (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/…`) |
|---|---|---|---|
| #2876 framework | `raid-encounter-framework` | `2b39e938f` | `build-uldpr-wt/raid-encounter-framework` |
| #2877 EoE | `eoe-malygos-rework` (on framework) | `b984c3968` | `build-uldpr-wt/eoe-malygos-rework` |
| #2985 helpers | `raid-shared-helpers` (on framework) | `8fa7a9c68` | `build-uldpr-wt/raid-shared-helpers` |
| #2986 Ulduar | `ulduar-rework` (on helpers) | `f0d4fe5d1` | `build-uldpr-wt/ulduar-rework` |
| #3064 ToC | `trial-of-the-crusader` (on helpers) | `43803f774` | `build-tocpr-wt/trial-of-the-crusader` |
| new OS | `obsidian-sanctum-rework` (on helpers) | — | `build-uldpr-wt/obsidian-sanctum-rework` |

`upstream/test-staging` is at `6d12c7b89`, 14 commits ahead; GitHub reports #2877, #2985, #2986 and
#3064 conflicting. Custom already merged `6d12c7b89` (its `EncounterHelpers` and SpellHistory
call sites show the resolved forms). Since the last syncs Custom moved Ulduar, ToC and OS to the
per-boss folder layout (`docs/raids/README.md`), removed code comments (`c163ec11a`), reworked the
encounter gate (`ba5d5a178`: `EncounterGate{open, live, betweenPulls}`, a boss's rules open only
while it is `IN_PROGRESS`, between-pull items opt in), shares one cares action index per engine
(`21bc17c84`), and took the test-loop fixes and the Ulduar/ToC perf cuts.

The adaptation lists of the earlier exports still apply where this plan doesn't override them:
`docs/plans/ulduar-upstream-pr/ulduar-upstream-pr.PLAN.md` ("What Ulduar needs that upstream lacks"
with the "PR-branch-only adaptations" paragraph after its table; Decisions and the Status rows
`p3-ulduar` to `p5-sync (6)`) and `docs/plans/toc-upstream-pr/toc-upstream-pr.PLAN.md` (Decisions,
the Wave 3 adaptation list, "PR text notes").

## Decisions (user, 2026-12-06)

- **Full re-export** of Ulduar and ToC from Custom, not a delta sync. **Export base: Custom
  `727851556`** for every lane (read it with `git show`/`git archive`, never a checkout in the main
  tree).
- **#2876 takes Custom's gate API**: `EncounterGate{open, live, betweenPulls}`, `BossStateGate*`,
  `LiveMultiplier`, between-pull items, the shared cares action index, per-pass boss states. The
  exports then keep Custom's shape: no `LiveMultiplier` → `Multiplier` rename, no plain gate
  pointers. ICC-only pieces (`UnitGate`, `UnitGateDetail`) stay out.
- **New draft OS PR**, branch `obsidian-sanctum-rework` from `raid-shared-helpers`, replacing
  upstream's `src/Ai/Raid/OS/` (10 files, 753 lines) with Custom's (76 files, ~7.5k lines), shaped
  like the ToC PR: commit 1 removes the old OS, then a raid-wide base, then the encounters.
- **brighton-chi's review on #2985** (2026-11-26): `EncounterHelpers::IsTauntAction` vs
  `Family::Taunt` stay as Custom has them; the cooldown lists follow "Cooldown list" below. The gate
  hole he names (every unkilled boss's rules running through trash) is closed by the #2876 port. A
  reply is drafted for the user's go at publishing.
- **No perf numbers in any PR text**; per-check cost is argued from the code.
- **A capped full build** of the stack runs before any push.
- Everything stays draft. Every push, PR open, PR text edit and comment waits for the user's go on
  that step and its wording.
- Standing: PR branches take upstream by merge, never rebase; RaidObs is never in a PR; Custom is
  the source of truth, so a bug Custom shares is fixed on Custom first, then carried over.

## Cooldown list (user, 2026-12-23)

Raid code uses upstream's `EncounterHelpers::IsDpsCooldownAction` and no list of its own. Custom is
switched ([consumables-and-burst.md](../../systems/consumables-and-burst.md#the-per-boss-list)); the
PRs still carry `BurstCooldowns`. Carry it over on the user's go, after a test round on Custom:

- **#2985**: delete `BurstCooldowns.{h,cpp}`; `BurstHoldState` and `TankHasHeldBoss` move to
  `EncounterHelpers`; `IsDpsCooldownAction` takes Hysteria above its `IsDps` check and loses the race
  check on racials. Offensive potions, tinkers and the trash hold stay on Custom. The PR text must say
  that upstream's raids then hold Hysteria too. It also takes the tank wait (user: a shared helper, as
  5% of a WotLK boss is too long for upstream's 95% rule): `TankHoldReleasesBurst`, `GetBurstTarget`,
  `NoTankCanHoldBoss`, `IsBossCreature`, the `boss tank hold` value and `RaidTankHoldMultiplier`
  ([The tank wait](../../systems/consumables-and-burst.md#the-tank-wait)).
- **#2986**: Custom's change to the four users (Ulduar's shared window, XT-002, Iron Assembly,
  Vezax), plus the Vezax state and the leftover includes.
- **#2877, #2986, #3064, #3109** merge the new #2985 and push `RaidTankHoldMultiplier` first in their
  strategy's `InitMultipliers`. Without it cooldowns go at the pull there: the trash hold isn't upstream.
- The drafted reply to brighton-chi (`raid-pr-reexport.comments.md`) still asks which cooldown list
  to keep: reword it before posting.

## Stages

Ran as inline Workflow `wf_691bcacf-8a6` (stages 1–4); one brief per lane beside this plan. A stage starts only when the one before landed cleanly.

| Stage | Lanes |
|---|---|
| 1 | `x1-framework` |
| 2 | `x2-eoe`, `x3-helpers` |
| 3 | `review-base`: one fresh reviewer over the stage 1–2 changes |
| 4 | `x4-ulduar`, `x5-toc`, `x6-os`, each followed by its own fresh `review-parity` |
| 5 | this session: cppcheck, capped build, publishing (below) |

## Every lane

- **Authority**: commits on the lane's PR branch, merges of `upstream/test-staging` or a stack
  parent into it, creating `obsidian-sanctum-rework` and its worktree (`x6-os`), and a fix the
  brief sends to Custom first (staged by explicit path, other sessions edit Custom). Never push,
  rebase, amend, `reset --hard`, force, stash or clean; never open or edit a PR; never start, stop,
  restart or exec into a Docker container (pb-check's throwaway containers are fine); never build
  the server. Never ask the user: settle questions from this plan and log them in the brief.
- PR branches have no `docs/`: keep the lane's working copy of its brief (Task list, Decisions for
  review, Blocked) at `<worktree>/.agents/plans/raid-pr-reexport/<lane>.PLAN.md`, which upstream's
  `.gitignore` ignores.
- **Checks**, from the worktree, on every branch the lane changed:
  `PB_REPO=<worktree> ~/.claude/scripts/pb-check <every changed and new file>` (on `INCOMPLETE`
  rerun with `PB_MAX_FANOUT=all`); `git grep -n "RaidObs\|ObsValue\|ObsGuid" HEAD -- src` empty;
  `git ls-files src | xargs -n1 basename | tr A-Z a-z | sort | uniq -d` lists no file the lane
  added (upstream CI builds on Windows and macOS).
- **Commits**: subject `type(Scope/Subscope): Summary`, at most 72 characters, worded per the
  `use-conversational-language` skill, no AI attribution. Message written first to a fresh file
  under `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/_msg-reexport/`, then
  `git commit -F`.
- **Upstream rules**: `git show upstream/test-staging:AGENTS.md` and `.agents/docs/*` (O(1)
  trigger `IsActive`, guarded shared state, no raw `Unit*` across ticks, no cheats, naming).

## Export adaptations (`x4`–`x6`)

1. `git rm -r -q src/Ai/Raid/<Raid>` on the branch, then
   `git -C <main tree> archive 727851556 src/Ai/Raid/<Raid> | tar -x -C <worktree>`.
2. Strip RaidObs (API in `src/Bot/Obs/RaidObs*.h` on Custom): includes, `RaidObs::` calls,
   `if (RaidObs::Active())` blocks, trace-only functions, fields, labels and out-params;
   `ObsValue<T>` → `T`, `ObsGuidMap` → `std::unordered_map`, `ObsGuidSet` → `GuidUnorderedSet`,
   fixing `.Raw()`/`.Set()`; then delete locals left set-but-unused. Logic that only looks like a
   trace call stays (`Track*`, ToC's `kitePatchesSpent`). Trace names and keys go wherever the
   stack's signatures drop them (`EncounterDefinition`, `RaidOpenerConfig`, `RaidResistAuraConfig`,
   `RaidDefensiveScope`, `Next*Defensive`/`CallHumanTankDefensive`).
3. Every string-called action, trigger or strategy name must have an upstream creator
   (`git grep 'creators\["<name>"\]' HEAD -- src`); Block lists drop the rest ("aura mastery",
   "hand of sacrifice on party", "tricks of the trade", ...). Custom-only generic behaviour
   (`RaidHealerEngine` and the like) stays out and goes into prTextNotes. No mod-spell-tweaks spell
   (Trap Launcher 425777–425782).
4. GPLv2 header on every file (copy it from any existing file under `src/Ai/Raid/` on the branch).
5. Wiring from Custom for this raid only: `src/Ai/Raid/RaidStrategyContext.h`,
   `src/Bot/Engine/BuildShared{Action,Trigger,Value}Contexts.cpp`, `src/Bot/PlayerbotAI.cpp`,
   `src/Script/Playerbots.cpp` (`AddSC_`), and config options with their `conf/playerbots.conf.dist` block
   where the raid has them. Nothing else in those files.
6. No docs, `tools/` or native tests. Comments as Custom has them (hazard lines only).
7. Commits: the old raid tree removed together with the raid-wide base (root files, shared folder,
   wiring), then one commit per encounter folder. Only the tip has to build.
8. A shared helper the raid calls that `raid-shared-helpers` lacks goes there as its own commit
   (ported like `x3-helpers` does), then merges into the lane's branch. The three export lanes run
   at once: hold `mkdir G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/_helpers.lock` while
   working in the helpers worktree, and `rmdir` it after the commit.
9. Report as `prTextNotes`: the new layout in a few lines (from `docs/raids/README.md`), file and
   line counts, every adaptation and dropped Custom-only dependency, and the behaviour changes since
   the branch's last push (from Custom's log for the raid, grouped by boss, one line each).

## Status

| Stage | Lane | State | Commits / heads | Decisions for review | Gaps |
|---|---|---|---|---|---|
| 1 | x1-framework | committed | `raid-encounter-framework` `e8b76b09d` (upstream merge `afa58d6d0`; `053cf73db` gate port; `e8b76b09d` Custom's `21bc17c84` cares index unchanged) | `Open()`, `UnitGate*`, trace name and the PerfMonitor tick label out; `NoteFightEnd` kept (wipe reset, not trace); two 3-line comments kept (gate struct, `CaresTable`) | — |
| 2 | x2-eoe | committed | `eoe-malygos-rework` `dc5637868` (upstream merge with the two SpellHistory calls, framework merge + `MalygosGate{…, &BossStateGateLive, nullptr}`, `f2e8c3fed` raid size from the instance, comment cut) | 25-man reads inlined as `GetMap()->Is25ManRaid()` so EoE needs no #2985; switch to `IsRaid25Man` once both land | clang-format not run (advisory upstream) |
| 2 | x3-helpers | committed | `raid-shared-helpers` `59ac7f2f8` (upstream merge, 8 cooldown calls to SpellHistory; framework merge; 8 ports: tank defensive pay/fade, `ReadyTankDefensiveCount`/`HeldTankDefensiveNames`, `GetRaidLeaderOnInstance`, single-lookup `IsRaidDpsBot`, `JumpTo` speeds, Hysteria on the burst list, `ResurrectBringsBackInsane`; `GetRaidMapDifficulty` removed) | `ResurrectBringsBackInsane` lives in `PartyMemberToResurrect` as on Custom, its generic callers stay out; Custom-only generic left out (follow-angle fix, `TinkerUtils`, Custom's Tricks action, …) | new helpers have no caller on #2985 itself |
| 3 | review-base | clean | — | merges recomputed with `merge-tree`, parity file by file, 665/671/678 TUs pass | commit bodies wrap at up to 100 columns (upstream asks 72; needs a rewrite, squash drops them); merge subjects 76–77 chars |
| 4 | x4-ulduar | committed + parity fixed | `ulduar-rework` `0e9680a64`: helpers merge `765b443cf`, base `0e525fbd0`, one commit per boss to `ec49dc860`, 8 review commits to `18e57ade0` (trace residue, Mimiron scan names, "Deadly Poison Main Hand" out); orchestrator: wrap `cf83eff14` (Custom `6a0f7a9f4`), cppcheck `invalidContainerReference` reshape `0e9680a64` (Custom `374f3ecb7`) | Rebirth picks use upstream "party member to resurrect" (lose Custom's pending Soulstone/Reincarnation skip); `VezaxTricksOnTankMultiplier` dropped; Custom-only Block names out | — |
| 4 | x5-toc | committed + parity fixed | `trial-of-the-crusader` `70af2f5de`: helpers merge `a68c054d3`, base `59ea1f9d6`, one commit per encounter to `8f7a485f0`, 5 trace-residue commits, wrap `70af2f5de`; Custom `1581741c0` (burrower call translated, fork ids 30006–30014) and `023f3fe9a` (wrap) | branch text ids 1949–1957; Ritual of Souls staging guard out (comes with #3007); burrower-call translations are the agent's own | recheck ids 1949–1957 at merge time; written-only FC fields as on Custom |
| 4 | x6-os | committed + parity fixed | new `obsidian-sanctum-rework` `7cb4eaff7` on helpers `59ac7f2f8`: `b4988ba1f` old OS out + base, `a7acbf9c5` drakes, `da5d44f3b` Sartharion, wrap `7cb4eaff7`; Custom `82ca81a0a` (wrap) | `GuardianSpiritCall` labels → `bool GuardianSpiritDue`; "beacon of light on tank" out; 76 files, 7,218 lines | uncached searches in five trigger families behind the gate (name in the PR text) |

## Publishing (this session, each step on the user's go)

1. cppcheck 2.13 (`cppcheck --force --inline-suppr --suppressions-list=./.suppress.cppcheck src/`
   in a throwaway `ubuntu:24.04` `docker run --rm`) on all six branches; empty report required.
   **Done 2026-12-06**: empty on `e8b76b09d`, `dc5637868`, `59ac7f2f8`, `0e9680a64`, `70af2f5de`,
   `7cb4eaff7`. Upstream's `test-staging` (module `6d12c7b89`, core `eaa3abf06`) had not moved.
2. Capped full build (approved): `ulduar-rework`, `trial-of-the-crusader` and
   `obsidian-sanctum-rework` merged together into module and core `test-staging` in a throwaway
   container (`-j 8`, 8 CPUs; an uncapped build once crashed Docker and the live server), CI flags,
   g++ and clang, 0 errors and 0 warnings, `worldserver` links.
   **Done 2026-12-06** on the stack merged at Ulduar `86b113b3a`, ToC `ae2286911`, OS `9ccd20c1d`
   (module `test-staging` `6d12c7b89`, core `eaa3abf06`): g++ 13.3 and clang 18, `ubuntu:24.04`,
   8 CPUs, `-j 8`, 0 errors, 0 warnings, `worldserver` links. The first run failed to link:
   `PlayerbotAI::CastVehicleSpell(spellId, x, y, z)` is declared upstream but was only defined on
   Custom (Flame Leviathan's throw), now `d5508dba9` on helpers, merged into all three raid branches;
   and g++ warned `-Warray-bounds` in Thorim's ring search, guarded on Custom `f5c423e08` and the
   branch `b2731d8e4`. cppcheck 2.13 empty again on all six new heads.
3. Push the five branches (fast-forwards) and `obsidian-sanctum-rework`; open the OS draft to
   `test-staging`, title via the `pr-title` skill.
   **Done 2026-12-06**: pushed `e8b76b09d`, `dc5637868`, `d5508dba9`, `86b113b3a`, `ae2286911` and
   the new `9ccd20c1d`; the OS draft is **#3109**.
4. Texts via `handover` + `use-conversational-language`, shown before posting: every body updated
   from its `*.HANDOVER.md` (the Ulduar and ToC layout paragraphs rewritten, #2876 the gate
   change), a new OS body, the reply to brighton-chi. The user writes disclaimers and edits
   per-boss notes. Never call 10-man untested where the fights play the same.
   **Done 2026-12-06** for the six bodies, posted as the user edited them (`#OS` → #3109); the OS
   body went out without its disclaimer line, still a placeholder. The brighton-chi reply waits
   for the user; the optional update comments on #2986 and #3064 are not posted.

## PR text notes

Drafts beside this plan: `raid-pr-reexport.<pr>.HANDOVER.md` (posted 2026-12-06 as the user edited
them; title on line 1), `raid-pr-reexport.os.HANDOVER.md` (#3109, upstream's current template),
`raid-pr-reexport.comments.md` (brighton-chi reply, still awaiting the user; optional update
comments on #2986 and #3064, not posted). Checks to state:
pb-check strict compile and codestyle on every branch, cppcheck 2.13, the capped build (Publishing
1–2); not built on Windows or macOS, drafts get no CI.

**#2876 framework**
- A boss's rules (wrapped triggers, rule multipliers, hand-written multipliers, its tick) open only
  while it is `IN_PROGRESS` (`BossStateGateOpen` = `RaidEncounterRules::FightLive`). Before, they
  stayed open from instance entry until the boss died, so trash and the time between pulls paid
  for every unkilled boss: the hole brighton-chi named on #2985.
- Between-pull items opt in: `EncounterBuilder::BetweenPulls(where, define)` wraps rows, rules,
  multipliers and tick that must run between pulls (staging); they run while
  `BossStateGateBetweenPulls` holds (boss not done, no other boss in progress) and their `where`
  is true. `where` runs on every check, so it is limited to a position against a constant, the
  bot's own state or a lookup by guid.
- `EncounterBuilder::OnFightEnd(reset)` runs once per instance when the fight stops being in
  progress (wipe or kill). `EncounterGate` is a struct `{open, live, betweenPulls}`, `BossStateGate`
  the default; `betweenPulls` may be null. `EncounterDefinition::Live()` reads the live gate.
- `LiveMultiplier<M>` sees actions only while the gate is live (stays out of the pre-pull);
  `Multiplier<M>` follows the open gate plus `where` between pulls.
- One `Action*`-to-index map per bot shared by all its definitions, each definition keeping a
  vector of cares bits: one hash lookup per action per bot, then a vector index per definition,
  last-action shortcut on both. Boss states are read once per bot per trigger pass
  (`PassBossStates`), shared by every gate in that pass.

**#2877 EoE**
- Malygos' rules run only while his fight is in progress (plus a bot still on a Skytalon after the
  kill); his gate has no between-pull window. Comes from #2876.
- The 25-man checks (drake form-up circle, healers on drake duty) read the instance, not the
  group: a group left on 25 Heroic no longer plays Malygos as 10-man. Inlined
  `GetMap()->Is25ManRaid()`, switchable to #2985's `IsRaid25Man` once both land.
- Chains of Ice and Death Grip cooldown reads use SpellHistory (#3095); comments cut to one hazard
  line. Neither changes behaviour.

**#2985 helpers**
- Upstream merge with SpellHistory (#3095); the branch's cooldown calls converted.
- Add: `GetRaidLeaderOnInstance` (master on the same instance, else the group leader there, else
  null); tank defensive picks skip a button the bot cannot pay for (runes, rage, mana) and count a
  running one only when it lasts past the hit (health buttons 3 s past); `ReadyTankDefensiveCount`,
  `HeldTankDefensiveNames`; `MovementAction::JumpTo` optional `speedXY`/`speedZ` (default run
  speed, existing jumps unchanged); Hysteria on the burst cooldown list;
  `ResurrectBringsBackInsane` in `PartyMemberToResurrect` (Yogg-Saron Sanity 63050; nothing here
  calls it, only Ulduar's Yogg battle res; the res picker itself is unchanged).
- Change: `IsRaidDpsBot` looks up the bot's AI once. Drop: `GetRaidMapDifficulty` (ICC only);
  `IsRaid25Man` stays.
- Still 36 files, about 3,550 lines over the framework. "Nothing calls the new pieces yet" still
  holds except the PaladinHelper HoP fix.
- Reply to brighton-chi: the gate hole is closed on #2876; ask which version of each overlapping
  helper he wants kept (`EncounterHelpers::IsTauntAction` vs `Family::Taunt`; the cooldown lists are
  settled, see "Cooldown list").

**#2986 Ulduar**
- Layout: one folder per boss under `src/Ai/Raid/Uld/` (FlameLeviathan, Ignis, Razorscale, XT002,
  IronAssembly, Kologarn, Auriaya, Hodir, Thorim, Freya, Mimiron, Vezax, YoggSaron, Algalon), each
  with `<Boss>Definition.cpp` (rows, rules, tick), `Classes/` (thin actions, triggers,
  multipliers), `State/` (state, const read accessor, named setters, the tick as the only writer)
  and `Jobs/` (one file per job; Kologarn has no State). `Shared/` holds hard-mode detection,
  targets, bot scripts, the gate, shared actions and multipliers; thin umbrella headers at the
  root, so contexts and registration are unchanged. 466 files, ~80k lines (old export: 140 files,
  54k). Commits: old tree out with root and Shared, one per boss, then review fixes.
- Adaptations: RaidObs stripped; trace keys out of `EncounterDefinition`, `RaidResistAuraConfig`,
  `RaidDefensiveScope`, `Next*Defensive`, `CallHumanTankDefensive` (each keeps Custom's
  `physicalOnly`); upstream `AppendTargetExclusions(set, type)`, Yogg's early-out on
  `BossStateGateLive`; Freya's lasher trap hold checks only `CastExplosiveTrapAction`; "offensive
  potion" and "use tinker" out of Vezax's opener and Iron Assembly's burst; GPLv2 headers. Wiring
  and the four `Playerbots.Ulduar*HardMode` options unchanged.
- Custom-only behaviour not carried: the battle-res target value (Algalon and Yogg Rebirth use
  "party member to resurrect", so a dead player with a pending Soulstone or Reincarnation may get
  the Rebirth); Custom's Tricks action (`VezaxTricksOnTankMultiplier` dropped). Out of Block lists:
  "aura mastery" (still cast by spell name), "hand of sacrifice on party", "beacon of light on
  tank", "sacred shield on tank", "power word: shield on main tank", "renew on main tank",
  "intervene", "trap launcher: explosive trap", "pet acid spit", "Deadly Poison Main Hand".
- Not cheat-free, name the calls: Mimiron's Magnetic Core via core `StoreNewItem`
  (`Mimiron/Jobs/MimironCore.cpp`); floor-fall `NearTeleportTo` rescues in Auriaya, Kologarn,
  Thorim (to the leader) and Yogg-Saron (boss room, illusion rooms); Algalon's tick removes a bot
  mage's Ice Block like clicking it off.
- Since the last push (`653e2c09e..727851556`), raid-wide: one writer of each boss's shared state,
  its tick.
  - Flame Leviathan: riders cover every turret and the stun from any seat, a ranged gunner on every
    demolisher, kites and chopper rides steer round fire, bots board without a raid leader.
  - Ignis: the main tank keeps hitting him while dragging him to his spot. Razorscale: ranged stay
    out of Devouring Flame. Kologarn: the Eyebeam runner stays on the walkway.
  - XT-002: a healer goes to a far hurt bomb carrier first, carriers park in the bomb's last
    seconds, XT stays on the tank spot and is walked back after a bomb drag, bombs and sparks kept
    out of the melee, hunters shoot the Heart from outside its reach.
  - Assembly of Iron: dead Meltdown tanks battle-rezzed and walk back, ranged spread round the
    floor holes, tank defensives saved and given back after Steelbreaker.
  - Auriaya: the off-tank opens on the Sentries, which die one at a time on him; no DPS hold on
    Sentries without an off-tank.
  - Hodir: Storm Power shared from one pulse, Nitro Boosts to a Storm Cloud, Biting Cold shed by
    hopping, ranged on a usable fire, defensive saved for Frozen Blows, state reset after a wipe.
  - Thorim: gauntlet squad together behind a bot or player leader, Colossus before the Giant, no
    stall; phase 2 melee keep ring slots and step out of Blizzard, Lightning Charge, Frost Nova;
    tanks save cooldowns, healer saves and a second paladin's Hand for the late swaps.
  - Freya: add tank kept alive with healer cover, Snaplashers kited, low lashers and Eonar's Gift
    first, bots clear of Nature Bombs and lasher blasts, Army of the Dead by the ranged.
  - Mimiron: fire kept in a wall pocket between phases, clean ground before phase 2, every Rocket
    Strike, Water Spray, Frost Bomb, Bomb Bot and mine dodged within heal reach, off-tank on Bomb
    Bots, two fire bots live into phase 4 in hard mode, the three parts die together.
  - Vezax: hard mode saves DPS cooldowns for the Saronite Animus, keeps the vapors and stays in
    Animus reach; Shadow Crash and Mark dodges stay in reach; the kick goes to a bot that can cast
    it; main tank holds his spot.
  - Yogg-Saron: Guardians stay on the tanks, fresh ones get a saved taunt, hunters misdirect them;
    brain team with a healer clears faster, sheds Diminish Power, leaves in time; phase 3 draggers
    live until the heal, the pile splits across both tanks, a save before 13%, ranged switch under
    12% with Heroism; pets, bear-tank Rebirth and Crusher handling fixed.
  - Algalon: stars die on Big Bang's timing with a second finisher, raid topped up first, two
    holes kept free each Big Bang, hiders in on time, constellations kept off holes and healers,
    paladins hold after Berserk with Divine Shield.

**#3064 ToC**
- Layout: one folder per encounter under `src/Ai/Raid/ToC/` (NorthrendBeasts, Jaraxxus,
  FactionChampions, TwinValkyr, Anubarak), `Shared/`, `RaidWide/` (Staging, Opener, ResistAura),
  thin root headers `ToCRaid*` (no case clash with the dungeon's `TOC*`). One
  `<Stem>Definition.cpp` per stem, `Classes/`, `State/`, `Jobs/`; extra stems (Gormok, Jormungars,
  Icehowl; FC Ball and Defence) get subfolders. Only the tick writes shared state. 300 files,
  46,805 lines (old: 119 files, 40,660). Outside ToC only the wiring for map 649 and the texts SQL.
  Commits: raid-wide base, one per encounter, review fixes.
- Adaptations: RaidObs stripped; trace keys out of `EncounterDefinition`, `TOC_OPENER`,
  `TOC_RESIST_AURA`, `TOC_DEFENSIVE_SCOPE`, `NextTankDefensive`; `ResolveAlive` keeps
  `boost::container::small_vector`; `LiveMultiplier` and the gate struct as on Custom. Block names
  out: "aura mastery", "hand of sacrifice on party", "tricks of the trade", the staging Ritual of
  Souls guard (comes with #3007); the Tricks redirect checks in FC, Jormungars and Twins gone.
- Custom-only generic code ToC leans on, left out: `RaidHealerEngine`, PlayerbotAI's heal-absorb
  interrupt and near-teleport idle, Aura Mastery / Hand of Sacrifice / Tricks actions, the self-res
  guard in `SelfResurrectTrigger` (no ToC hook reaches a dead bot's engine).
- New texts: `toc_anubarak_burrower_hold` (1949) and `toc_compass_*` (1950–1957), eight locales,
  translations written by the agent (offer a native check). Custom uses fork ids 30006–30014.
- Fight code follows AzerothCore's recent ToC script fixes (Beasts and Icehowl timers, essences as
  click NPCs, Anub'arak spheres and chamber areatrigger, spike chase #28582), all on core
  `test-staging`.
- Since the last push (`83683770f..727851556` plus `1581741c0`):
  - Northrend Beasts: Spew dodged at full reach, out of Icehowl's crash pools, nobody pulls a worm
    off its tank, toxin runners leave at once and walk round the pool, dead bots no longer count
    for the worm brake, ranged stop for far snobolds and while dazed, breath spots on the core's
    timing.
  - Jaraxxus: no behaviour change (tick-only state writes).
  - Faction Champions: melee champions read at real reach, early kites of slowed Taurens, disarms
    and Dismantle, escape AoEs kept off held champions, Bladestorm dodged, CC and Chains of Ice kept
    up, cat druid Cyclone and Roots without a Balance druid, Repentance dispelled, no Magma or Fire
    Elemental Totem, kite hops in healer reach, hunters snare a champion chasing a kiter, state
    reset between pulls.
  - Twin Val'kyr: stack by a portal, safer pulls and orbs, Vortex walks measured as bots walk,
    essences clicked as the core expects, warrior and druid tanks taunt from the pull, Pacts
    swapped without Bloodlust, door stands only while a twin lives.
  - Anub'arak: heroic side tanks picked by how they take burrowers, back to the patch rim facing
    adds, cooldowns saved for the late wave and phase 3, Holy Wrath on cooldown, late waves sent
    under while he is submerged, no pile-ups or healed-up burrowers, Shadow Strike stopped in its
    last 2 s, phase 3 mana and damage saved, kiters keep the spike off the side patches, druid main
    tank stays in bear form, heroic scarabs to the melee, a human side tank healed like a bot and
    told where to hold his burrowers.

**New OS draft** (title via `pr-title`)
- Replaces upstream's OS (10 files, 753 lines) with 76 files, 7,218 lines. Strategy key `wotlk-os`
  unchanged, so no wiring change, no config, SQL, chat text or `AddSC_`.
- Layout: `Sartharion/` (definition, `Classes/`, `Jobs/` one per job, `State/` with one
  `RaidInstanceState` per instance written only by his tick), `Drakes/` (three solo definitions
  sharing classes, jobs and state), `Shared/` (ids, portal and duty-bot helpers, `OSSeams` burst
  windows and opener bosses), `RaidWide/` (always-open opener definition); last multiplier "os
  burst window".
- Play: hard mode is the drakes alive at Sartharion's pull (0–3); targets the 3-drake kill, handles
  0–2 without special cases. One code path for 10 and 25 (map 615 has no heroic); play changes with
  the roster. Two tanks required; with one, off-tank duties stay off with one log line per pull,
  no damage dealer takes them.
- Sartharion: main tank holds him in the south corner faced away; ranged and healers hold two
  corridors, dodge tsunamis along Y only, stay inside a Range Marker (Pyrobuffet); melee on his
  north flank, never behind (Tail Lash). Off-tank picks up each drake on its measured spot, newest
  first. Hunters Tranquilize enraged Lava Blazes by index. A realm squad elected at the pull kills
  the acolytes; burst and lust wait for the one-way window after Shadron lands or dies and Gift is
  off; main-tank buttons timed to Gift and Torment; with no drake left, melee stay on him and ranged
  take the Lava Blazes.
- Drakes alone: tank holds the drake where he picks it up; DPS take a player's skull, then the
  disciple, Tenebron's whelps, the drake; realm squad for Shadron and Vesperon only; Shadron's burst
  held under Gift; fissures dodged; tank bots press a button under 40%, a human tank gets a call.
  Raid-wide: DPS hold until a tank has held the boss 2 s, at most 5 s from the pull.
- No cheats: MoveTo, CastSpell, portals via `CMSG_GAMEOBJ_USE` after a range check. Bots read the
  drakes' spline destinations (landing time) and Sartharion's threat (threat brake): say so as the
  ToC text does.
- Name the triggers with an uncached search, each behind the gate and a role or Twilight Shift
  check: sartharion tranquilize, redirect threat, portal enter, realm exit, `<drake>` portal enter,
  `<drake>` realm exit; argue cost from the code as the Ulduar text did.
- Test runs (unattended bot pulls on Custom): each drake 10/10/10 clean at 25 and 10; Sartharion
  3-drake at 25 20/18/20 of 20, then 15/15; at 10 short of the bar (best 23 of 30, stop at 16 of
  30). Still wiping at 10: early deaths (whelps, Lava Strike, Lava Blaze, a breath), the main tank
  to a breath, a paladin main tank under Gift and Torment at 3:11–3:21, off-tank first, realm deaths
  on the first trip; a realm squad that never shifts stalls a Shadron pull.
- Adaptations: RaidObs stripped (`ObsValue<bool>` → `bool`, `ObsGuidSet` → `GuidUnorderedSet`),
  trace names out of every stack signature, "beacon of light on tank" out of the beacon hold,
  `GuardianSpiritCall` labels → `bool`. Custom-only code the runs had and the PR lacks:
  `BurstWindowStrategy`, `RaidHealerEngine` (candidates for separate PRs). No tests or docs.
