# Raid test runs: unattended pulls on mod-dungeon-clear

Raid strategies are tested with nobody online. mod-dungeon-clear (DC) spawns,
gears, groups, teleports and resets roster raids; the fork's raid strategies
run the whole fight; RaidObs traces ([observability.md](observability.md)) are
the record; `tools/raidtest/` schedules the pulls and judges them. The polish
loop on top of it took Ulduar, Trial of the Crusader (ToC) and Obsidian
Sanctum (OS) to done. Each boss's done call and baseline sit in its doc's
`## Test runs` section.

## Rules the user set

- **One code path.** A strategy runs the same code with or without a real
  player in the raid, so the tests exercise what real raids run; a player only
  changes who does a job that player is doing. Reviewers flag a bot-only
  branch.
- **DC does logistics only** (spawn, gear, group, teleport, reset) and stays
  held through every pull (`d47634c`: its pre-boss muster let its
  multipliers veto strategy actions inside the fight); an aggro start sets
  the boss on the main tank. DC is off outside a `.dc test` run.
- **Gear is set once** at pool creation; re-gear only on demand.
- **Pools** are all Alliance, on dedicated `dcroster*` accounts, never used
  for normal play.
- **Test-run bots follow no master. Leave it:** the user's manual raids cover
  what a following raid does.
- **A 12 s server freeze is unacceptable**, and more raids will run at once.
- **Agents never touch Docker** (build, restart, navprobe, SOAP, live run):
  the orchestrator does all of it, and every lane brief says so. A loop starts
  on the user's go; while it runs, the orchestrator rebuilds (capped) and
  restarts the worldserver, which disconnects anyone online.
- **Ulduar hard mode** follows the server's `Ulduar*HardMode` toggles
  ([which work](../raids/ulduar/README.md)); a kill counts as hard mode only
  when the boss reader shows it triggered.
- **Outside a loop**, a `cycle` or a sweep (3 pulls of every automated boss
  of a raid) runs only when the user asks. A failed build, a crash or a
  driver that never logs in stops a cycle or window with a report; nothing
  retries around it.
- DC patches are written generic so they could go upstream; publishing them
  needs the user's go.

## DC: mod-dungeon-clear

The clone is `modules/mod-dungeon-clear` (`jrad7/mod-dungeon-clear`) on the
local branch `Custom`, about 60 commits ahead of upstream.
Rebase them on an upstream pull, never drop them. DC's README section
"Automated test runs" documents the commands
(`.dc test start|plan|status|stop`,
`roster create|gear|list|respec|professions`, `roster=`, `diff=`) and the
roster template lines; DC's `CLAUDE.md` governs work there (worktrees are
allowed on our branch). A DC lane works in `build-toc-wt/rt-dc-<lane>` on
`rt/dc-<lane>` from `Custom`, one lane at a time; the capped
rebuild after its merge is its compile check. Merge DC branches by hand
(`git merge-tree`, then `git merge --no-ff -F`) after reading the added
comment lines: `merge-lane.sh` refuses DC's own comment style.

`.dc test …` is `Console::Yes`, so SOAP drives it. The headless driver
`Dcdriver` (account `dcdriver`) logs in with no socket as its own master with
GM security: master of every bot, not in the group. Fork code it needs:

- `PlayerbotHolder::FindMasterByAccount` finds a self-mastered master, so
  roster bots log in under the driver's PlayerbotMgr.
- `PlayerbotsMgr::UpdateHeadlessMasterSessions` runs in the world `OnUpdate`:
  a master's PlayerbotMgr is otherwise serviced only from `OnSessionUpdate`,
  which a headless master never gets, and its bots never drained their
  teleport acks.
- `GetRaidLeaderOnInstance` skips the off-map driver and returns the group
  leader, slot 0, which DC fills with the main tank.
- `GetFollowAngle` spreads over the bot's own group and skips the master only
  when it is in it: with the driver outside the group every bot got angle 0
  and every `MoveNear`/`MoveInside` stack point stacked the raid.
- `DisabledWithoutRealPlayer`'s logout spares bots whose master is a
  self-mastered bot. Roster bots count as alt bots, so the `AltMaintenance*`
  flags apply.

### Local patches

| Purpose | Commits | Why |
|---|---|---|
| Compat | `ea7f427`, `3d76d2d` | a local `RollUniqueCheck` (the one DC unit our core failed); the SpellHistory port |
| Driver | `d7605fe`, `1d44289`, `0714513` | an account read-back race latched a refusal; `UnbindFromMap` on an unloaded bind segfaulted; the spawn timeout names each missing slot |
| Raids | `bcece6a`, `b4aa733` | `TestRunsOnly`, `diff=`, `MaxPlayers` per difficulty, heroic raid rows, Ulduar and ToC rows; no heroic offered for a raid without one |
| Re-pull | `a67164f`, `09cef94`, `e9f488e` | re-pull in the same instance until the kill; pet cooldowns cleared; only a boss-state `DONE` success re-pulls |
| Clean slate | `132fcb8`, `3eee56e` | an XT-002 pull 106 s after Vezax kept Profound Darkness at 37 stacks on 22 raiders (first bomb 68k, not 14.5k); a positive aura keeps its remaining time over a logout, so a Starfall from the last run came back live and pulled Mimiron |
| Refresh | `c074c2b`, `00fa99a`, `8d68654`, `698f4bb` | `maintenance` on 25 bots in one tick froze the server ~6.5 s per run start; pets refreshed too |
| Start | `9d5e1b2`, `0498f87`, `7c55fb5`, `1709ee3`, `5443dbc`, `330a81b` | `preDone` sets NOT_STARTED first (`TO_BE_DECIDED` → `DONE` reads as loading, so ToC never ran its next stage); `EngageAfterGossip`; object starts retried; a blessing wait; the record says when the boss engaged before the start step; pre-steps wait for the first full map update; `enterAt` |
| Logins | `7c36d1e` | a 25-man run's logins all at once made every run in a burst wait for the whole burst |
| Rosters | `2e80368`, `ea39b4f`, `4c6866f`, `d25d9ec`, `bdb43d8`, `3083130`, `0b2488a`, `71de602`, `eb37ec9` | pools; levelled, tiered, guildless; no member left naked on a gear restore; parties of five in listed order; DK talents (Ebon Hold gives partial points); professions (`InitTradeSkills` skips non-random bots); forms off before the role is read; respec; a save guard |
| Gear rules | `f112ff1`, `1fb23d5`, `31100a0`, `6653fe6` | template `exclude` and `reputation` lines; one Ashen Verdict ring |
| Comps | `4d3978b`, `4d71175`, `962eb10`, `518a87e`, `d8859c6`, `e97abe2` | warlocks soulstone the tanks (bots default to `ss self`); fallback main tanks; per-boss healer and DPS counts |
| Rows | `88b1e68`, `a0a97bc`, `8ef511f`, `7495350`, `f731ac1`, `3380889`, `2f98dd3`, `ab1bab7`, `5c68bd4`, `ba08cea`, `45779a3`, `b0288de`, `7ebbc3d`, `b157c02`, `cca2a3b`, `3db2fad` | the Ulduar, ToC, OS, EoE, ICC, Ruby Sanctum and Naxxramas scenarios and their features |
| Disk | `48971ac` | the main thread wrote run records and live status itself, so a slow disk could freeze every raid; a background thread writes both |
| Trash | `2b846f6`, `65be7ab`, `2ce3824`, `e8c3b0c`, `66174c7`, `022a1e1`, `9609f86` | trash despawned before a pull and drops put on the navprobed floor |

Not merged: `rt/dc-ac` (boss kept passive until each start) would hide the
ritual-walk bug the tests must catch; `rt/dc-ar`'s no-progress fix was
declined by the user as a one-off.

### Scenario rows

Rows live in `src/TestRun/DcTestDungeonRegistry.cpp`, one per boss (`uld-*`,
`totc-*`, `os-*`, `eoe-malygos`, `icc-*`, `rs-*`, `naxx-*`) and one per kind of
Ruby Sanctum trash pack (`rs-trash-*`). A row names a drop point (navprobe it,
or on navmesh-less map 616 take the entrance's landing point; it is also the
wipe revive point), its `focusEntries`, comps per size, heroic's own where it
differs (tanks, healers, only the classes the strategy needs, optional
`mainTank` with fallbacks), a start step and pre-steps:

- **Start:** aggro (`EngageWithTarget` on the main tank, or on a separate
  engage entry), gossip on an NPC (`clickerAchievements` gives the clicker an
  achievement the gossip wants, e.g. 3916/3917 for heroic Beasts), an object
  use, or a teleport. `EngageAfterGossip` engages a focus once it turns
  attackable; `firstPullAfterS` delays the first pull.
- **Pre-steps:** `preDone`, `preState`, `preData` write instance state;
  `preDespawn` removes trash; `useObjects` uses a GameObject once per run,
  with a lent key; an "attackable focus" check waits for readiness;
  `enterAt` lands the raid elsewhere and moves it to the drop after them.
- **Success** is `BossStateEquals(id, DONE)` or a trash row's
  `FocusSpawnsDead`; only these re-pull.
- **Trash rows** name their pack's spawn ids in `focusSpawns` instead of
  `focusEntries`: `preDespawn` spares those, a wipe respawns the dead ones,
  and no roster anchor is needed. The strategy opens the trace
  (`RaidObs::MarkPull`), all packs under the slug `rs-trash`. It ends `idle`
  or `mapgone` even on a kill, so the reader's `pull_outcome` must judge it.
- A spell-credited or summoned boss needs a roster anchor
  (`Data/Events/*Events.cpp`, e.g. `RegisterUlduarRoster`): DC's roster holds
  only kill-credit bosses with a static spawn, and `ValidateScenario` refuses
  the rest.
- **Naxxramas:** `diff=10h` starts the level 60 raid for 40 players, which
  shares the map. The runner refuses it, DC does not.

### Wipe reset and re-pull

A run stays in one instance and re-pulls after a wipe until a kill, which
ends the run (the next pull gets a fresh instance), or the pool's cap. Once
the wipe has resolved, DC revives everyone at the drop point without
Resurrection Sickness, restores health, mana and pets, clears every cooldown
(Sated and Exhaustion and pet cooldowns too) and debuffs, runs full
`maintenance`, and waits until the boss is back at spawn, out of combat, with
the encounter not in progress. No `rebuff`: bots buff after resurrection.

The pre-pull refresh runs one member per tick, spaced 3x its cost
realm-wide, within `RefreshShare` of the world thread. It waits up to 60 s
for the paladins' blessings. Logins go oldest run first, at most
`LoginWindow` members at a time; the spawn clock (60 s + 3 s per slot: 90 s
at 10-man, 135 s at 25-man) starts when a run's logins are issued, and a
member whose login lands after its run gave up is logged out.

### Settings and config

DC settings, shipped defaults (`conf/mod_dungeon_clear.conf.dist`):
`TestRunsOnly` 0, `TestRun.StallGraceS` 120, `NoProgressS` 600 (progress
counts the boss's health moving), `OverallTimeoutS` 7200 (raid rows 21600),
`PauseGraceS` 60, `LoginWindow` 50, `RefreshShare` 50 (% of the world
thread), `DriverCharacter` `Dcdriver`, `RosterDir`. There is no DC conf file:
the container entrypoint installs the `.dist`, and settings come from
`AC_DUNGEON_CLEAR_*` env vars.

The runs depend on:

- `Playerbot.env`: `+dungeon clear` out of the non-combat strategies
  (`+worldbuff` stays); `AC_DUNGEON_CLEAR_TEST_RUNS_ONLY=1`; DC's result
  files (`DC_TESTRUNS_FILE`, `DC_TESTPLANS_FILE`, `DC_LAB_TRACE_DIR`,
  `AC_DUNGEON_CLEAR_TEST_RUN_ROSTER_DIR`) under host `env/dist/logs/dc`, but
  `DC_TESTRUN_LIVE_FILE` in the container's `/tmp`: nothing here reads it, and
  written every 2 s to a slow Windows folder it would hold up the run records;
  RaidObs retention 60 days, `AC_PLAYERBOTS_OBS_MAX_DIR_MB` 204800;
  `AccountInstancesPerHour` 100.
- `ServerPerformance.env`: `AC_MAP_UPDATE_THREADS` 24,
  `AC_CHARACTER_DATABASE_WORKER_THREADS` 4 (1 gave ~2.5 logins/s),
  `AC_PLAYER_SAVE_INTERVAL` 900000.
- `docker-compose.override.yml` (gitignored): `cpu_shares` worldserver 8192,
  database 4096; `chronicle_logs` on the named volume
  `azerothcore-wotlk-pb_chronicle-logs`.
- SOAP (`Soap.env`, port 7878) with the GM account `RAIDTEST`, whose login
  sits in the gitignored `tools/raidtest/.env`; agents never read it.
- Windows reserves TCP 8043-8142 (Hyper-V/WinNAT): 8085, 3724 and 7878 carry
  persistent `netsh ... excludedportrange` exclusions.

## Roster pools

30 pools per raid, 27 members each: `uld` (ilvl 226, tier 14), `toc` (245,
15), `naxx` (200, tier 13, a raid's first Naxxramas), `eoe` and `os` (213,
tier 13, Naxxramas gear), `iccn` (~256, ICC 25
normal) and `icch` (~265, 25 heroic), tier 16, `rsn` (270) and `rsh` (283),
Ruby Sanctum normal and heroic, tier 17. Pool n is design A, B or C by
(n-1) mod 3. Pool 31 records [POV videos](#pov-recordings). Templates and
records are `env/dist/logs/dc/dc_roster_<pool>.{conf,json}`.
mod-individual-progression stomps bot-account level-80 characters to tier 13
at login, so DC sets each pool's tier.

| | A | B | C |
|---|---|---|---|
| Tanks | prot paladin, blood DK, *prot warrior* | prot warrior, bear druid, *prot paladin* | prot paladin, bear druid, *blood DK* |
| Healers | holy paladin, disc priest, resto shaman, resto druid, *holy priest* | holy paladin, disc priest, resto shaman, holy priest, *resto druid* | disc priest, resto shaman, holy priest, resto druid, *holy paladin* |
| DPS (19) | ret; affli, demo, destro; shadow; arcane, fire; balance, cat; ele, enh; surv, bm; as, combat; arms, fury; frost DK, unholy DK | ret, ret; affli, demo, destro; shadow; arcane, frost mage; balance; ele, enh; mm, surv; as, combat; arms, fury; frost DK, unholy DK | ret, ret; affli, demo, destro; shadow; arcane, fire; cat; ele, enh; bm, mm; as, combat; arms, fury; frost DK, unholy DK |

*Italic* members replace a DPS only when a comp asks. Each design covers
every raid-wide buff and debuff:

- Every normal pull carries 3 paladins, a feral druid (Improved Leader of the
  Pack: check the premade `bear pve`/`cat pve` specs take it), a disc priest
  and a resto shaman (Mana Tide); a missing Blessing of Sanctuary is fine.
- A Draenei in each party: Heroic Presence counts toward hit caps.
- The first 6 DPS give a 10-man its interrupts.
- DPS death knights are created before a DK tank: creation order (GUID) is
  duty order, so the tank never draws Freya's Army of the Dead duty.
- Comps: 4 healers at 25 (5 in ICC, Ruby Sanctum and Naxxramas) and 2 at 10
  by default, at most 5 and 3; a third 10-man tank only on Anub'arak and
  Gluth. The same members are picked every run.
- Every member has all eleven primary professions at 450 with their perks
  and enchants.

**Hunter pets.** DC's pre-pull refresh (`SetPoolHunterPet`) gives a pool
run's Survival and Marksmanship hunters a wolf on the stock Ferocity premade
(the manual raids' wolf build), Beast Mastery a Tundra Crawler worm on
Nightwarrior's Tenacity link `21003100312120101112`: 22 points, as
mod-spell-tweaks makes Beast Mastery give 6 pet points (with fewer, the
refresh relearns it before every pull). It deletes any other pet and
relearns differing worm talents; it skips a hunter in a vehicle, and a
right-family pet until it is summoned.

**Gear.** The fork's sim-weighted gearing
(`.dc test roster gear <pool> <ilvl>`) at the raid's ilvl; previous-tier
BiS cannot beat hard modes or heroics. `maintenance` re-inits talents,
glyphs, gems and enchants but never regears. Gearing needs
`AC_PLAYERBOTS_RANDOM_GEAR_SCORE_RATIO=1` (`configurationOverrides/Playerbot.env`):
below 1 each slot takes a random item scoring at least that share of the
best (upstream #3142, default 0.5), and a pool geared at 0.5 came out ~20
ilvl low. ICC rules: no pool wears ICC
heroic or Ruby Sanctum gear, a member wears at most one Ashen Verdict ring,
and the normal pools wear ToC heroic and older only (template `exclude` and `reputation` lines); the quill 49686
and the wand 50204 have no source and sit in
`AC_PLAYERBOTS_UNOBTAINABLE_ITEMS`. Both ICC raids miss their 264 and 270
targets under these rules and keep the best average the gear gives. Ruby
Sanctum: `rsn` wears what `icch` may, `rsh` everything but heroic Ruby Sanctum
loot, at 10-man too.
`gear_audit.py` flags members whose role and defensive item count disagree
(it found tank gear on damage-dealer death knights); `gear_group_audit.py`
flags members whose stats stray from their class, spec and raid median.

**New pools.** Copy a template with a free name prefix, then over SOAP, one
at a time: `.dc test roster create <pool>`, `respec`, `professions`, and
`list` to confirm 27 members, the tier, the ilvl and full DK talents.
Prefixes are letters only; one ending in the first suffix letter (Ulda + aa)
breaks the core's three-equal-letters rule, and Uldi and Toch clash with
random-bot names.

## The runner: `tools/raidtest/`

`raidtest.py` runs `cycle` (baseline, rebuild, pulls, report), `window` (a
jobs file on one build) and `report` (from files on disk only). Its module
docstrings document the CLI, the jobs format (`window.py`) and the
scheduling.

- **Valid pull:** the trace has no warning (`batch.py --strict`), its binary
  was built after the job's head, its difficulty is the one under test, no DC
  veto fell inside the fight, no freeze over `FREEZE_MS` (2 s), DC's record
  shows the pre-pull refresh ran ("boss engaged before the start step" voids
  it), and the instance stayed open: a trace ending `mapgone`, or DC
  disabling the run for "Left the dungeon" with the pull open (DC closes
  that pull with the verdict, `disabled`), voids all but a kill. The outcome
  is the trace's end record unless the boss reader's `pull_outcome(trace)`
  overrides it (Freya's kill chest outlives a reset end record). A job
  counts only its own scenario's runs.
- **Boss health:** the lowest health in the fight of the boss-flagged units
  named after the encounter (several: their mean), unless the boss reader's
  `pull_progress(trace)` reads it: Valithria's peak, Deathwhisper's mana while
  her barrier holds, the council's shared pool.
- **Death mechanic:** the last blow, unless the boss reader's
  `death_mechanics(trace)` names the death by `(guid, t)`: a member a Val'kyr
  drops off the Lich King's platform. One named None isn't counted: his script
  kills everyone once he is beaten.
- **Pools and pulls:** a job without `pools` takes `POOLS_PER_DESIGN` (10)
  free pools of each design; raising `POOLS_PER_RAID` lets jobs of one raid
  run side by side. `pulls` counts valid pulls per pool since the head; `cap`
  (default 2) bounds a pool's pulls in the window, so extra pulls on one build
  need both raised. A pool failing before a pull backs off 60 s, then 120 s,
  then is skipped (`RETRIES` 2): read the `skipped pools` column before
  calling a job done.
- **Instance reset:** raid instances close at `Instance.ResetTimeHour` UTC
  (the container's `AC_INSTANCE_RESET_TIME_HOUR`, else worldserver.conf's
  4), which the window reads. Each raid map resets weekly (ICC 25 runs
  across the hour closed on a Saturday, not a Monday), on a day the window
  doesn't read, so it holds every day: a run asking for n pulls
  starts no later than n × `RESET_PULL_S` (22 min) before the hour and none
  until a minute after, its pool going to a later job whose run fits. 22 min
  tops DC's longest run start to pull end (1309 s, Yogg-Saron; ICC 1046 s);
  a run's later pull took at most 792 s more.
- **Report:** a digest per job, written to `<dir>/<label>-<boss>.md` as the
  job ends, two at a time (`REPORTS_AT_ONCE`): the
  [scoreboard](#the-scoreboard), pulls with pool, design and boss health,
  the done rule per design, a design's closest and median pull
  when it has no kill, deaths by mechanic, first deaths, the trend over
  `TREND_BUILDS` (4), the boss reader's `--summary` of each design's pulls
  with the fewest and the most deaths, and the
  [silent failures](observability.md#silent-failures) over all counted
  pulls. The window's own table gives each job's score in one line.
  Recurring analysis becomes a section of the boss reader
  (`tools/botobs/bosses/<boss>.py`), never a scratch script; its `SUMMARY`
  lists only sections that say what killed the raid and when. Parsed traces
  are cached under `%TEMP%/raidtest/facts` for 14 days, by the code that
  reads them: after a change to `pulls.py`, `raidobs/` or a reader with hooks,
  each boss's next report reads its newest 6 builds again.
- **Defaults:** `uld`, `os`, `eoe`, `iccn`, `rsn`, `naxx` pull 25n (Ulduar
  hard mode from the toggles), `toc`, `icch`, `rsh` 25h. The 10-man check pulls
  the same difficulty at 10.

### The done rule

A boss is done when, on one build, every pool has a valid pull and at least
8 of each design's 10 pulls are clean: a kill with at most 5 deaths, for
Ulduar with hard mode triggered. Then the 10-man check, one pull per pool,
by the same rule; a failure goes back into polish. Exceptions the user
granted:

- Anub'arak, Algalon, Yogg-Saron (without a Keeper too): 8 of 10 kills, no
  death limit.
- Mimiron, Thorim: 8 of 10 hard-mode kills, no death limit (Thorim's hard
  mode read by `thorim.py --summary`).
- Hodir: the Rare Cache is required at 25 and waived at 10.
- A boss stuck short of the rule may be called "good enough" by the user.

**Stable** is the second bar: 10 more pulls a design on the same build, and
each design needs 16 of all 20. It is asked once every design holds 8 of 10
and no faster kill is left to win (faster code would need new pulls anyway),
or when one design alone is at 7. A design further short gets a fix, not more
pulls: pulling until it passes rewards luck.

The report's done rule applies the kill exceptions (`KILLS_ARE_ENOUGH` in
`score.py`). Its hard-mode column shows only the server toggle: read hard
mode from the boss reader.

### The scoreboard

`score.py` opens each report with it, from the newest build's counted
pulls, designs never pooled:

- the weakest design (fewest pulls meeting the done rule, then slowest
  kills) and its main problem: too slow for the Berserk (wipes
  whose sixth death came before it do not count), or the mechanic behind most of its failed pulls' first six deaths;
- what the two bars ask for next, and the [next step](#the-next-step);
- per design: clears, median kill time, time left before the Berserk, gap
  to the target kill time, largest loss of damage;
- the race, for a design short of the rule: the boss's health at the sixth
  death, and when it would have died at the pace since the pull and at that
  of the last minute before that death;
- [walking](#walks): per role, healers too, the time spent walking, the
  share not needed and the casting time that cost, and the rules costing
  most.

**Lost damage** (`tools/botobs/raidobs/damage.py`): the time a damage
dealer was dead, walking, without a target, idle (3 s standing without
damage or a cast) or in a raid that had stopped hitting, times its own rate
while standing and hitting, less what it dealt then. It is an upper limit:
mechanics force part of it. Traces credit a ridden vehicle's damage to
nobody, so riding time is left out, and Flame Leviathan and Gunship have no
figures.

**`targets.json`**, seconds from the pull per boss and difficulty:
`berserk_s` from the core script, absent where the timer starts later
(Thorim, Algalon) or does nothing (Valithria); `kill_s` a real raid's kill
in similar gear, scaled to our boss health, the slowest where a study found
several.

**What a failed check cost:** `checks.py <report.md>` ranks the reader's
`--guide` checks the counted pulls failed, costliest first. It reads 7-22 s
a pull, one at a time while raids run, so run it in the background after the
window. A cost is measured where the reader has `check_costs(trace)`,
damage lost per check (`sindragosa.py` has one); other checks only compare
clear rate and kill time between the pulls that failed and held them, a lead
and not a cost. Never call an unmeasured check harmless.

### The next step

`score.py` names it from the newest builds, with its reason, and what else is
worth doing after it. The orchestrator does the first one:

| Step | When | Who |
|---|---|---|
| `pull` | under 10 valid pulls in a design; or the [stable](#the-done-rule) bar is due | the runner |
| `fix` | a design short; before its 10 pulls too, once its clears, or all designs' together, would come up in under 1 of 100 tests of a true 8 of 10 | a lane: analyst, builder, reviewer |
| `positions` | walks nobody needed cost a role 5% of its time | a lane: `raid-positions` plans, then builder, reviewer |
| `tactics` | short, and the failed pulls' kill would come after the Berserk at the better of their two paces, or two builds in a row gained neither 5 points of clears nor 3% of boss health; or every design at 8 of 10 but over the target kill time | a lane: `raid-strategist` plans, then builder, reviewer |
| `done` | stable, and the slowest design meets the target; without a target, two builds in a row saved under 3% | nobody until the next upstream merge |

It cannot see a cause. When the reason does not explain the failed pulls, ask
`raidobs-analyst` before starting a lane.

A `fix` with `positions` after it gets both at once, or the walks wait
forever: a second lane with `step: "positions"`, `only: "plan"` and
`plan: "<file in the scratchpad>"` writes the layout while the fix is built,
and the next round builds it.

### The board

`board.py` lists every boss's next step, one row per boss, difficulty and
scenario, kept in `G:/DevStuff/GitHub/.wave-loop/board/`. Each report a window
writes updates its row, and the window's output ends with the list. Choose
from it, never from memory or a plan's list: lanes from the top of "A lane
can start", the next window's jobs from "New code" and "More pulls".

- Pulls that compare something else stay off it: a boss on another raid's
  rosters (a gear test) by itself, a changed setting only when its job says
  `"trial": true`.
- `board.py note <boss> <diff> "<text>"` names the lane that runs or why the
  row waits, until a newer build is judged. A row waiting over a day without
  one is called out: do it or note it.
- `board.py close <boss> <diff> "<decision>"` takes a row off, only on the
  user's word; `open` brings it back.

### Walks

A walking bot neither casts nor heals, so every walk needs a reason: a new
or changed strategy stands still by default. `raidobs/walks.py` judges each
walk, one movement rule's run of steps, by standing still where it began:

- `hit`: within 8 s a danger area would have hit the bot, but not at the
  walk's end; or an enemy chasing it would have caught it; or an area cast on
  it would have hit more of the others;
- `reach`: what it then had to hit, or most of what it healed, would have
  been out of reach within 3 s;
- `job`: the rule is in the reader's `WALK_JOBS`, `{rule: job}`. Each bot is
  judged alone, so a walk that protects the others, such as spreading before
  a Defile, belongs there;
- `early`: hit or out of reach only later; `not`: neither. Both count as not
  needed.

`tools/raidtest/walks.py <trace or report> ...` tables every rule of one
boss with its reasons; `--rule "<rule>"` lists that rule's walks in one trace
with their places. Before trusting a boss's figures:

- **Danger areas:** the report lists the ones it knows; a dodge of anything
  else reads as not needed. `tools/botobs/learn_grounds.py --boss <slug>`
  learns them from pulls of every build on disk into `raidobs/grounds.json`:
  who was hit, who was not and where they stood give each enemy ability's
  centre, shape, reach and timing, used at every raid size and difficulty.
  Run it for a new boss, or once his pulls reach a phase they had not;
  `--test` learns on half the pulls and prints how many victims in the other
  half stood on the areas. `--jobs` above 1 only while no raid is fighting.
- **What it cannot learn** goes into the reader's `walk_areas(trace)`, from
  the boss's facts sheet: an ability no recorded bot was hit by (the Lich
  King's Shadow Trap, drawn at the reach that sets it off, not its blast),
  ground without a unit (the platform edge that falls), an ability that does
  no damage or hits most of the raid at once. An `Area` that reaches only some
  bots (one realm's) names them in `hits`. Hand-check a sample with
  `--rule`.
- **Targets are taken as given:** running to a badly chosen one counts as
  needed.
- **A needed walk can still be too long or avoidable:** a stacked camp needs
  every walk out of a trap thrown at one of its members.
- Tanks are not judged: where one stands moves the boss.

### An agent's first page

`pack.py <report> ... > <scratch>/pack.md` writes the one page an agent on a
boss starts from: scoreboard, every walking rule, each doc section and each
function of his code with its line numbers. Pass it in the prompt instead of
"read the raid doc": whole source files and docs are most of what fills a
lane's context. `--boss <slug>` prints the map without pulls.

**The agents** (`~/.claude/agents/`) load no `CLAUDE.md` or rules, so their own
file holds every rule they need; a new rule for lanes goes there too.
`raid-positions` works out where each role stands, `raid-strategist` finds
tactics in guides, kill videos, the core script and our pulls; both replay
their plan on recorded pulls and write no code. `raid-builder` builds a round,
`raid-reviewer` reads it cold.

### Scripts

All under `tools/raidtest/`, run by the orchestrator only.

- `window.sh <jobs.json> <head> <out> <label> [prebuilt]` takes the server
  lock (`G:/DevStuff/GitHub/.wave-loop/locks/server` plus an owner file),
  rebuilds and restarts (with `prebuilt`, only restarts onto `build.sh`'s
  build, refusing if a tree moved since, this repo's `docs/` and `tools/`
  aside), and runs the window with `--max-raids ${RT_MAX_RAIDS:-120}` and
  `--stop-file <out>/<label>.stop` (touch it to start no new run; running
  ones finish). A failed build keeps the lock. Every window takes a new
  label. The `ac-mem-compact` container's hourly memory cleanup freezes a
  loaded server for seconds, so the window stops it, cleans up while the
  server is down, and starts it again unless the next window already runs.
- `build.sh <out> <label>` builds ahead while a window runs and writes the
  three trees' commits to `<out>/build-<label>.head`, this repo's being the
  last one outside `docs/`, `tools/` and Markdown. Commit only those until it
  returns.
- `buildcap.py` runs with every window and cycle and holds all compile work
  beside the raids to 8 cores together, 4 per container; a `build.sh` build
  counts as 4 and uses 4 jobs instead of 12 if raids run when it starts. It
  finds containers by image (`BUILD_IMAGES`: ours and the Go ones), so run
  your own builds from one of those.
- `merge-lane.sh <branch> "<subject>" [repo]` merges `--no-ff` as
  `Merge <branch>: <subject>` (pass only the subject). It refuses during a
  rebuild or a build, and on no commits, a conflict, `src/` comment lines the
  lane added (`RT_ALLOW_COMMENTS` lets listed ones through) or pblint errors.
- `watch-reports.sh <report dir> <window log> [count]` prints a line per
  report under Monitor; exit 0 at count or the window's end, 1 on a
  traceback or refusal.
- `freezewatch.py --out <dir>` runs in the background across restarts: a SOAP
  ping each second, thread states, the call stack of a world thread that
  computes 2.5 s without a wait (`world.log`; `worldstack.pl` reads it
  without stopping the server), Windows' memory, paging and the VM's wait for
  a CPU core (`windows.log`), and on a ping 2.5 s late two `freezestacks.sh`
  samples, the database's running queries, the log and the programs with the
  most memory. `freeze_survey.py <botobs dir> <since> <until>` finds
  whole-server freezes in past traces.

  The world thread's state in `threads.log` tells two freezes apart from
  slow code: `D p9_client_rpc` waits for a file in a Windows folder; `R`
  with CPU ticks that stand still, then jump by the lost time, got no core
  from Windows.
- `compose.stack-build.yml` adds the authserver, db-import and client-data
  images to a whole-stack rebuild (after a core sync), from the core root:
  `docker compose -f docker-compose.yml -f docker-compose.override.yml -f .agents/plans/worldserver-build/compose.build.yml -f modules/mod-playerbots/tools/raidtest/compose.stack-build.yml build --progress plain ac-worldserver ac-authserver ac-db-import ac-client-data-init`,
  then `up -d --force-recreate` with the same files.

**Stale build.** A pull counts only if its binary was built after the head's
commit time, and a rebuild that changed no source keeps the old build time:
pass the head from `build-<label>.head`, never a newer docs commit.

### Load

- RaidObs snapshot gap at the 250 ms cadence: p95 ~307-325 ms while raids
  fight (1 to 120 raids), ~390-430 ms while runs start. Lower
  `--max-raids` for the next window when it climbs well above that, pulls are
  voided for freezes, or DC spawns time out.
- At 60 raids: world tick median 34-39 ms, p95 144-207 ms, gap p99 341 ms,
  max 0.9 s. 120 raids ran at once with no freeze (p99 476 ms, max 2 s), the
  worldserver's 14 GB leaving the host ~5 GB free, but from 90 bots play
  worse: on the same code Putricide 25N fell from 20 kills of 30 at 60 to 13
  at 90, Deathwhisper 25H from 27 to 23 at 120. Before `RefreshShare`, the
  refresh capped throughput at ~6 pulls a minute.
- `build.sh` with 12 jobs beside 30 raids: p95 449-775 ms, logins up to 88 s
  against the 90 s 10-man spawn limit. Builds on 12 cores beside 120 25-man
  raids: p95 1.1 s, and one freeze voided 36 pulls.
- Traces run ~21 MB per 25-man pull, ~10 GB an hour at 60 raids.

## The loop

One orchestrator session owns the server; lanes do the code.

- **Before round 1** of a new strategy, a guide fold-in or a raid's loop: the
  orchestrator runs `fightmodel.py static` on each boss script and `measure`
  on its newest traces ([observability.md](observability.md#fight-model-fightmodelpy)),
  adds a gap list against the boss doc and polish log (each contradiction
  settled from the source), and commits each as
  `docs/plans/<work>/facts/<slug>.md`, so lanes read files, not the DB. Then
  the tactic table: every position, tank and swap, kill and target order,
  interrupt, dispel, soak, cooldown and Heroism plan and class job, as guide /
  strategy / constraining server fact. A row with a real choice becomes a
  question with options and a recommendation; agreed rows become assumptions
  the user may veto. A raid gets one `research` lane per boss to draft its
  table; a single boss stays in the orchestrator. One interview covers them
  all, up to 4 multiple-choice questions a batch, the recommendation first;
  a question setting a number also asks whether lanes may tune it. Answers
  go to the plan's decisions, a tunable number marked `(lane may tune)`,
  before any polish lane starts.
- **Two boss groups take turns**, balanced by fight length: one group's
  window runs on build *n* while the other group's lanes code. Each lane
  starts as its boss's report lands (`watch-reports.sh`). Once a group's
  lanes have merged, `build.sh` builds ahead, the stop file ends new starts,
  and `window.sh ... prebuilt` restarts when the window exits. Never restart
  with runs in flight.
- **Job order:** polish jobs first, the boss whose lanes run longer first;
  then filler so the server never waits for merges: pending 10-man checks,
  done bosses that lack a pull on every pool, extra pulls; longest runs
  first, so a window ends on short fights. The first window after an
  upstream merge runs every done boss; a shared-code change alone never does.
- **A boss's round** runs through the Workflow tool with
  `build-toc-wt/raid-progression-lane.js` (outside the repo; its head lists
  the args), in `build-toc-wt/rt-polish-<slug>` on `rt/polish-<slug>-r<n>`,
  branched from Custom each round. `step` and `why` are the scoreboard's,
  `page` is `pack.py`'s. The reviewer never sees the analyst's or the
  builder's report; `analysis: "<questions>"` adds to the analyst's, `"off"`
  skips it.
- **A plan is not built** when it found no clear gain, names places without a
  floor check or meets a ruling: the lane returns it. Run navprobe on the
  places, put a ruling's cost to the user, then start again with
  `step: "build"` and `plan: "<path>"`, or drop it. `only: "plan"` always
  stops there. Tactics the user picked start as a plan file too.
- **Other lanes** (`dc`, `strategy`, `research`, `runner`) use
  `build-toc-wt/raid-polish-lane.js` with `agentType: "raid-lane"`: a lead and
  a fresh reviewer, plus an analyst with `analysis: "<questions>"`. Each lane
  writes its commit messages under its own file names in the shared
  scratchpad.
- **A polish log changed on both sides** conflicts at the file's end: merge
  Custom into the lane branch and keep both.
- **Reviews on the user's platform credits:** launch with
  `review: "platform"` (a boss's round: `review: "off"`, and `kind: "polish"`
  in the queued args), then, while `build-toc-wt/_reviews/heartbeat` is
  under 30 s old and `outOfCredits` is false, write the lane's args to
  `_reviews/queue/<tag>.json` and wait for `_reviews/done/<tag>.json`;
  otherwise rerun with `review: "only"` (a boss's round: `only: "review"`).
  `build-toc-wt/raid-review-runner.mjs` is started by the user in their own
  terminal, never from a session (the credits exclude `claude -p` runs an IDE
  extension started); its key file is never read. A review cost a median
  $3.37 (p90 $5.14).
- **Polish log** per boss: a `## State` section (at most 12 KB, rewritten
  each round: fight model, each design's status, open failures ranked, fixes
  with verdicts, rejected ideas, the user's answers, open questions), then
  the newest round (~6 KB). Older rounds go to `history/<slug>.md`: grep it,
  never read it whole.
- **Fix authority:** a lane fixes bugs (bots not doing what the strategy
  intends) and retunes a decided tactic's numbers: a stand moved up to 5 yd
  (navprobed by the orchestrator before the merge), a timing lead or wait, a
  distance, a health, stack or energy threshold. A number the user set is
  tunable only when its decision says `(lane may tune)`. Anything else goes
  to the user as a question with a recommendation: a new tactic, a different
  tank, kill or target order, a role or job assignment, a stand moved over
  5 yd, a change to the raid cooldown or Heroism plan. Exception: a plan by
  `raid-strategist` or `raid-positions` that breaks no ruling is built and
  tested first, and the user decides on its result whether it stays.
- **Reports** go to the user in chat, one message per window (results,
  merges, retunes, questions); a boss and difficulty without a kill gives
  its closest pull's boss health. Questions as one numbered batch per full
  cycle, never per lane. Durable conclusions go into the boss docs.
- **Judging:** by the mechanic a fix targets (did those deaths stop), per
  design, never by kill rate. A regression needs the trend over several
  builds: a one-window drop after an upstream merge vanished on 60 pulls. Run
  the round's reader over the window before it too: a limit drawn from one
  window can rest on luck.
- **Back-outs:** a fix or retune ships with its back-out condition in
  numbers ("back out at 3% draggers killed in a design or kills under 41");
  the next round backs it out when the window meets it. A user's "yes for
  one window" is backed out the same way when it misses its measures.
- **Stuck:** a lane that picks the same failure three rounds running and
  still sees it stops and reports; the window report then suggests a
  [POV recording](#pov-recordings) of that boss.
- **Shared code:** a lane changes only its boss's files and names any shared
  change; every boss using it gets pulled again as filler.

## POV recordings

`tools/raidtest/pov.py record` films a DC run from one role's view, or from
above the arena, and cuts each pull into a video subtitled from its trace.
Only the user starts one, and an agent studies one only on request. ICC is
filmed in heroic (`--raid icch`) unless the user asks for normal.

```
pov.py record --boss lord-marrowgar --scenario icc-marrowgar --raid icch \
  --camera <char> --views tank|heal|ranged|melee|overhead|bot:<Name>[,...] \
  [--diff 25h] [--pulls 1] [--at <anchor>|x,y,z] [--height N]
```

- **Pool** `<raid>31` (`--pool`), one per raid, made per
  "New pools" before its first recording: `POOLS_PER_RAID` stops at 30, so no
  window takes it.
- **Camera:** a talentless mage on a GM account of its own, which carries
  `NOKICK` (`.account flag add <account> NOKICK`) so the client's AFK logout
  is refused (`PreventAFKLogout` is 0 here). Windows stays unlocked;
  preflight refuses otherwise.
- **In parallel:** one `record` per camera, each on its own pool; a second one
  in the same raid takes `--pool <raid>30`, which a window may hold.
- **Client** (`wowclient.py`) runs in the background, so the user can play
  meanwhile, retail WoW included. `pov.py camera-setup --camera <char>` asks
  once for the account password and keeps it DPAPI-encrypted in
  `%LOCALAPPDATA%\raid-pov\camera-<account>.dpapi`. With the camera offline,
  `record` sets `accountName` and `lastCharacterIndex` in `Config.wtf`, starts
  the client and logs in by `PostMessage` to its window, never `SendInput`,
  which types into whatever window is in front. The authserver's `last_login`,
  then the character's `online`, tell when each step landed; it gives up after
  three fresh starts, and closes the client it started at the end. An open
  camera client (the only 3.3.5 window no other camera claims in
  `clients/<camera>.pid` there) is used and left open.
  - All clients share one `Config.wtf`, read at start and rewritten at exit,
    so starts and exits take turns (`config_turn`).
  - `record` turns `MultiBot` and `CleanBot` off for the camera:
    mod-multibot-bridge walks every online bot on each of their messages, and
    one database query per bot there froze 120 raids for 3.5 minutes, 1-6 s at
    a time.
  - A minimized window renders nothing, so the recorder restores it without
    activating it. It is resized to the video's 2560×1440 physical pixels, the
    user's own restored afterwards: of a window covering the whole monitor,
    `gfxcapture` gets only the first frame.
  - The client takes the foreground while the user is away; as long as the
    recorder runs it, the foreground goes straight back to the window that
    had it, else to the next one below, never to another camera's, whose
    recorder would hand it back. Windows can keep refusing that to the
    long-running recorder, so a freshly started `wowclient.py <from> <to>`
    retries it.
- **Placing it:** each view is its own run, one after another. The recorder
  retries `.dc test watch <run> camera=<char> seat=<role>|overhead` over
  SOAP until the run is in the instance, each time after a `.revive`: the
  camera's body can die where it stands, and a dead one gets "Watching" but
  no camera. A role seat whose bot dies holds 3 s, moves to the next living
  bot of that role, and returns once the first lives. A followed camera takes
  its bot's phase, overhead sees all. The Gunship teleports the camera's body
  aboard, which ends an overhead for good, so the recorder repeats the command
  every 5 s: DC ignores it while the view is up. Overhead
  hovers `--height` (default 40 yd) above the boss nearest the tank, or
  `--at`; `OVERHEAD` in `pov.py` holds a boss's checked centre and height.
- **Choosing an overhead spot:** fit it to where living bots stood in past
  traces: the frame spans about 1.8 × 1.0 the camera's depth (height plus the
  saved view's distance), its short side along the centre's facing. Then
  photograph it during the fight and lay those positions over the still.
  navprobe `los` can't replace the still: it is blocked by ceilings, which
  don't show from above, and misses some of what does hide the raid (lamps,
  beams, spikes, the floor of a room above).
  - A ceiling between the camera's body and its eye pulls the eye down.
  - To try several spots in one raid, seat the camera on a bot in between: DC
    refuses an overhead while one is up.
- **Aiming a followed camera:** the client points it where the unit it rides
  faces, so it rides an invisible unit DC glides on the bot's head, turning at
  up to 90°/s toward the run's nearest focus boss, else the bot's facing.
  - The client drops a turn when a glide follows in the same frame, so DC
    sends each turn alone and the next glide 50 ms later.
  - Each run of the bot still leaves the camera off that facing for good. Only
    re-applying the saved view clears it, so `RaidPov` does on every frame:
    every 0.8 s loses the boss while the bot runs.
- **`RaidPov` addon** (`tools/addons/RaidPov/`) on the camera: `/pov on`
  once, then frame each view and `/pov save follow` or `/pov save overhead`;
  saved views survive a client restart. On DC's camera whisper it restores
  that view, hides the interface, keeps 30 fps in the background, shows
  friendly nameplates and turns off those of totems, pets and summons,
  restoring every CVar it set once the view ends. The small engine names
  under pets and summons ("Spirit Wolf <X's Pet>") still show: none of the
  client's `UnitName*` CVars hid them. The client lacks `C_NamePlate`, and the
  camera never got a plate for a friendly bot, so the addon can't mark bots:
  the overhead marks below do. A camera change needs no raid to test: have the
  addon turn the camera with `MoveViewRightStart` at login, and film it.
  `camera{Distance,Pitch,Yaw}<B-E>` exist only once that view was saved.
- **Capture:** ffmpeg `gfxcapture` of the WoW window, even with another
  window over it, 1440p30 NVENC to `raw.mkv` plus 720p live HLS in
  `_live/<camera>/`. A picture still for 10 s or more is listed as a problem
  in `index.json` and on the web page.
  Frames carry host wall-clock time (`setpts` on `RTCTIME` from a t0 the
  script picks): a start read off ffmpeg's progress output was ~0.5 s late,
  the encoder holding frames back. Stop ffmpeg with `q` on stdin; a killed
  one leaves an MKV no player opens.
- **Output** in `D:\OBSRecordings\raid-pov\<boss>-<diff>-<date>-<view>\`,
  per pull from 10 s before the pull to 5 s after its end, with a chapter per
  phase change and death: `pullN.mp4` with text and overhead marks burnt in,
  the one to watch, as VLC on the iPad draws no ASS subtitles; `pullN.mkv`
  with the text switchable over a clean picture; `pullN.ass`; `index.md` with
  each death's video time. The raw capture is deleted only once every pull
  cut cleanly. `pov.py subs <folder>` rewrites subtitles, chapters and the
  MP4 from the MKV after a `subtitles.py` or `overhead.py` change.
- **Retention** (`retention.py`), applied after every `record`, or by hand
  with `pov.py prune [--dry-run]`:
  - a boss keeps 5 recordings: the newest of each difficulty and view first,
    then each second newest, then the rest by age;
  - an MKV goes after 3 days if its pull has an MP4;
  - above 100 GB the oldest go, never the newest two of a boss, difficulty
    and view.

  `pov.py keep <folder> [--off]` exempts a recording from all three, and it
  takes none of the 5 places. A folder without `index.json` and anything
  outside `raid-pov` is never touched.
- **Matching the trace:** traces match the run through `pools.rows_for_run`,
  trace time maps through the container clock offset (`date` in one open
  `docker exec` shell, bracketed by host time; an exec per reading is ~70 ms
  off). A trace start cut to the second (`hdr.ts`, [RaidObs](observability.md))
  is completed from the file's closing time; `index.json` keeps it as
  `start_ms`.
- **Subtitles** (`tools/botobs/raidobs/subtitles.py`): top, boss health and
  phase, boss casts with a cast time, deaths with their cause, camera
  switches (`raid.pov`); bottom, the followed bot's casts with a cast time
  and its spells on raid members, with targets, its moves with `move.by`,
  its health. Never the action stream. A damage dealer's instants on enemies
  never show: the trace has no row for them.
- **Overhead marks** (`raidobs/overhead.py`), in the overhead view's MP4
  only, as subtitles hold no pictures: on each bot its spec's icon from the
  trace's `s` (feral: bear when tanking, else cat), bordered in its class
  colour, grey once dead; before v20 a plain square in that colour. Icons of
  a tight group overlap, tanks on top: moved apart, they'd no longer show
  where the bots stand.
  - `specicons.py` reads the icons from the client's `locale-enus.mpq` and
    caches them in `%LOCALAPPDATA%\raid-pov\icons\`; Blizzard's art never goes
    into the repo. ffmpeg moves one `overlay` per bot by the `sendcmd`
    schedule in `pullN.marks.txt`.
  - Positions are projected through DC's camera: `--at`, else the main
    boss's spawn (world DB `creature`), raised by the height and facing that
    orientation; saved view 4's distance, pitch and yaw from the camera
    account's `config-cache.wtf`; a 1408 px focal length, measured on
    Marrowgar's floor.
  - In some rooms (Sindragosa, Putricide, the Blood Princes) the client holds
    the eye 0-3 yd above the camera's body, not the saved distance, though
    navprobe `los` finds nothing above it. So `eyefit.py` measures the eye
    once per recording: the distance and sideways shift that put bots
    standing still on what differs from the frames' median. The saved view
    stays unless another scores 5% better, and, with a note, when too few
    stand still or the host's Python lacks numpy or cv2 (the icons need
    Pillow).
  - Characters run a median 100 ms ahead of the trace (-40 to 220 by
    recording), so the marks do too (`MARK_LEAD_MS`).
  - DC centres on the boss nearest the tank: where that isn't the main
    boss's spawn (a council), set `OVERHEAD` or `--at`.
  - `index.json` keeps the camera as `overhead`; `pov.py subs --camera
    <char>` works it out for an index without one.
- **iPad:** `povserve.py` (port 8770, read-only, that folder only, Range
  answers for seeking) serves the pages of `povpage.py`, with VLC links
  (`vlc-x-callback://`), the only way to play a pull that has just an MKV:
  - `/`: the bosses by raid (the scenario's prefix, `RAIDS` in `povpage.py`),
    plus each camera's live stream (`/?live=<camera>`);
  - `/?boss=<slug>`: its recordings, newest first, with a chart of deaths;
  - `/?watch=<folder>&pull=<n>`: the MP4, each death a link to 5 s before it.

  It runs in the `raid-pov` container, a Linux one, so it can import nothing
  from the recorder. Start it, or load changed code, with `docker compose -f
  tools/raidtest/compose.povserve.yml up -d --force-recreate`.
  The user's firewall rule opens 8770 to `LocalSubnet`; VLC's
  stream-or-download question gets "Always stream".

  Away from home, the user's phone opens `http://10.66.66.1:8770/` through
  WireGuard: the PC's `raidpov` tunnel, UDP 51820 forwarded to it by the
  router, the home line's static IP in the phone's config.
  - Never forward 8770 on the router: the pages have no password.
  - Another device needs its own peer in the tunnel and its address in the
    firewall rule for 8770, which admits only the phone's `10.66.66.2`.
  - Not Tailscale: on mobile data the phone gets only IPv6 and the home line
    has only IPv4, so Tailscale relays the video, at about 6 Mbit/s against
    the 7-18 it needs. The WireGuard app reaches IPv4 through the carrier's
    NAT64.
- **Lock:** a recording holds `locks/recording-<camera>` and
  `locks/recording-<pool>` beside the server lock and refuses to start during
  a rebuild or restart; `window.sh` waits for all of them before rebuilding
  or restarting.

## Traps

- **The driver must be in GM mode inside an instance**, not just hold GM
  security: otherwise zone combat and ToC's combat stalker pull it in, and in
  ToC it counts as a living player, so the empty-instance cleanup never runs.
- **Revive only after the wipe has resolved** (ToC: Beasts `FAIL` and Barrett
  back with his gossip; XT-002: out of combat with his evade done). Earlier
  hands the still-fighting boss fresh targets.
- **Pre-steps wait for the instance's first full map update**
  (`DcMapUpdateWatch`): it runs every static creature's first update,
  however far from the players, and that update's `JustRespawned` →
  `Reset()` sets a boss NOT_STARTED over `preDone`. A dungeon gets a full
  update only every fourth map tick, so without the wait setup lands first
  and ICC's guards throw the raid out with Light's Hammer. By then the
  members have entered, so `OnPlayerEnter` saw the instance untouched. A
  pre-step changing state a script read in its `Reset()` needs that creature
  reset afterwards (`EnterEvadeMode` calls `Reset()` even out of combat).
- **A standing creature's `MoveInLineOfSight` fires only for a unit moving
  within 60 yd of it** (`ExecuteDelayedUnitAINotifyEvent`), whatever its
  sight range, and an intro it starts before its own first update dies in
  that update's `Reset()`. An intro trigger's row drops within 60 yd and
  enters elsewhere (`enterAt`): Blood Prince Council's intro Blood-Queen.
- **A `preDone` boss that evades later reverts to NOT_STARTED** in its
  `Reset()`. Despawn it instead: `preDespawn` never calls `Reset()`; it
  reaches every DB spawn of the entry but no summon, and is no death, so
  death-driven counters never move.
- **The live world DB is not the repo's base data.** `.npc add` saves only
  the current difficulty in `spawnMask`, hand-placed spawns have guid
  8000000 and up, and the live `creature` table keys the entry as `id` (the
  repo's SQL as `id1`). Mimiron's 10-man spawn was missing until stock guid
  137630 was restored. A boss missing at one size: compare
  `acore_world.creature` with `data/sql/base/db_world/creature.sql`; a spawn
  change loads at the next worldserver start.
- **DC's stall limits miss slow stalls**: a Shadron pull sat paused 23 min,
  a Thorim pull 44 min. Read run times in the window table.
- **A spawn failure leaves the pool's members online.**
- **`DungeonClear.log` truncates on restart.** The run record and traces
  survive.
- **Trend breaks:** a roster change, professions, a core sync or a re-gear
  makes builds before it incomparable. Ulduar pools uld7, 8, 13, 14, 15 and
  26 wore tank gear on damage-dealer death knights until their re-gear on
  2026-11-30 (between windows 95 and 96); ToC pools toc5, 10, 14 and 18 were
  re-geared then too.
- **Compare kill times by the report's "kill at" lines**: its duration column
  also counts time before the pull, which differs between windows. Since
  window 229 (2026-12-26, `AC_MIN_WORLD_UPDATE_TIME` 34) the server does at
  most ~29 update rounds a second, 47-72 before: rule that out before a slower
  kill than an older build's counts against the code.
- **`.server debug` over SOAP segfaulted the worldserver** before core
  `ea83cc94b`.
- **Heavy I/O under `env/dist/logs` stalls map threads:** it is a Windows
  folder mounted over 9p, and RaidObs writes there from map threads.
  mod-chronicle reading its backlog back over the mount caused 2-12 s
  whole-server freezes until `chronicle_logs` moved to the named volume. The
  hook `~/.claude/hooks/raidobs-guard.py` warns on a command that reads traces
  in bulk while `locks/server` is held; it never blocks, and misses a scratch
  script that opens the traces itself.

## Open gaps

- **Two whole-server freezes are unexplained:** 12.8 s on 2026-11-28 and
  15.6 s on 2026-11-29, each ~4 s after a window's first six ToC raids
  started. None followed through 2026-12-06; `freezewatch.py` captures the
  next one.
