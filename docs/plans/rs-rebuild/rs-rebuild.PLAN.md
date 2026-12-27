# Ruby Sanctum rebuild

In flight. Rebuilds the Ruby Sanctum strategy (`src/Ai/Raid/RS/`, map 724, strategy key `rs`) to this
fork's conventions on 10N/25N/10H/25H, the way Icecrown Citadel was: boss folders behind encounter
gates, direct targeting, real play instead of cheats, RaidObs traces, tactics from guides and videos.
One orchestrator session runs parallel lanes. The last lane deletes this directory once its durable
content lives in `docs/raids/ruby-sanctum/`.

## Status

The orchestrator alone edits this table.

| Wave | Lane | State | Result |
|---|---|---|---|
| 1 | `g-guides`: guide pages and transcripts of spoken guides, per boss | done | `rs-rebuild.SOURCES.md`: 7 sources on trash, 14-15 per miniboss, about 30 on Halion; its last section lists the disagreements. Left for closeout: the `video` row in `docs/systems/guide-sources.md` still says ICC only |
| 1 | `v-gather`: finds, downloads and indexes kill and guide videos | done | `rs-rebuild.VIDEOS.md`: 15 videos, 7 of them Halion 25H kills, two 25H wipes. Not found: Zarithrian 25H from the tank holding him, trash on 25H, Halion 10N |
| 1b | `v-minibosses`, `v-halion-physical`, `v-halion-twilight`: analyse the footage into `facts/video-*.md` | done | `facts/video-halion-physical.md`: Halion never moved, raid in one ball crossing under him at each meteor, his tank also holds the Inferno (Misdirection), a second tank the Embers, 14-17 outside in phase three; both wipes started with old Embers alive at the next meteor. `facts/video-minibosses.md`: nobody on 25 leaves with the Brand, no tank swap at Zarithrian (a paladin clears four stacks), his adds held aside and left alive, tank north (+x) of him; trash mostly skipped. `facts/video-halion-twilight.md`: raid flank right or left (both kill), Heroism in phase three (7 of 7 kills, against the guides), one or no healer outside in phase two, nobody swaps realms for corporeality |
| 1 | `f-minibosses`: server facts and audit, Baltharus, Saviana, Zarithrian, trash | done | `facts/baltharus-the-warborn.md`, `saviana-ragefire.md`, `general-zarithrian.md`, `trash.md`; probed in `facts/probes-minibosses.md`. The running server has boss health x1.3 on both modes (`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`). Zarithrian's platform ends about 10 yd south (-x) of (3010, 531); his doors, once shut, block all sight outside; Baltharus's assist spot can't see the tank spot |
| 1 | `f-halion`: server facts and audit, Halion | done | `facts/halion.md`; probed in `facts/probes-halion.md`: flat, direct paths and clear sight everywhere out to 50 yd, game objects not placed. Open until a pull: tank damage without the free Pain Suppression, killing the 25H adds without Empowered Blood |
| 1 | `r1-foundation`: boss folders, gates, naming contract, RaidObs, raid doc | merged | `166b22a86`; never linked or pulled yet, needs a CMake re-run and a worldserver rebuild. Old bugs left for the boss lanes: both Halion add actions always return false; Saviana's beacon slots are never released; a raid icon on a Baltharus tank stops it holding its spot; the assist tank turns a boss the main tank holds; (the phase two portal does not outlive a wipe: its `smart_scripts` row removes it) |
| 2 | tactic tables (the two `f-` lanes, once `g-guides` is in), then one interview with the user | done: decisions 3-10 | `tactics/<slug>.md`. Compass: +x is north, +y is west |
| 3 | `b-minibosses`: rebuild to the answers, cheats out | merged | `321f47478`; never pulled. Every function its code calls is defined, so it should link. Choices, gaps and closeout items in `b-minibosses.PLAN.md`. Left out of the settled tables, told to the user, who hasn't objected: Earth Shield on Baltharus's tanks and a named Misdirection or Tricks at his pull; Saviana's marked tank using an immunity; a tank cooldown at every Zarithrian swap (now on a late swap, an unwarded Roar or low health); Death Grip and roots on straying trash; one fixed kicker per Invoker (now elected per cast) |
| 3 | `b-halion`: rebuild to the answers, cheats out | merged | `24171ceaa`; never pulled. `Shared/RSCheats.*` is gone: no encounter cheats. The review fixed beams called up to 2 s late, adds and fires forgotten in a lag spike, a druid tank leaving bear form, externals skipped while the helper was mid-cast, and cooldowns counted twice by the reader. pb-check passed on the merged code, native tests included, and every function it calls is defined. Choices, gaps and closeout items in `b-halion.PLAN.md` |
| 3 | `b-halion-r2`: decision 15 | merged | `e1422c816`; not in any server build yet, never pulled. The review fixed druids staying slowed on portal walks, a stunned druid losing his form, two tanks taunting one gripped Ember, and Hysteria spent on a leaver. pb-check, the native tests and the link check passed |
| 4 | `t-tests`: test rows for bosses and trash, heroic comps, gear source, runner | merged | here `aa213e39a`, DC `452e44e`; steps and commands in `rs-tests.PLAN.md`, templates for all 60 pools in `build-toc-wt/_rs-pool-templates/` (outside git). All DC files pass a syntax check, and the scenario row tests pass outside the core (70 of 70) |
| 4 | server rebuild, roster pools, test pulls, polish rounds | in the polish loop (decision 16) | the ICC loop's rebuild of 2026-12-24 23:30 linked `321f47478` and `24171ceaa`, so the live server runs them; no Ruby Sanctum pull yet. Next: a rebuild that takes in `b-halion-r2`, step 3 in `rs-tests.PLAN.md` |
| 5 | closeout | pending | |

## What is there now

Upstream's strategy (#2460, optimised in #2519): about 5,500 lines in flat files, `Action/RSActions_HAL.cpp`
the largest. Known before the audit:

- `RSScripts.cpp` changes the fight from the server side, outside any cheat setting: a permanent Pain
  Suppression on bot tanks, Empowered Blood while adds live, Magic Barrier through both breaths, Soul
  Consumption and the phase three tank rescue, Fiery Combustion and Soul Consumption taken off human
  players, Halion rooted, the Twilight Halion teleported home.
- The actions add Magic Barrier, Nitro Boosts and Pain Suppression as auras, take their own debuffs
  off, fixate bosses with a million threat, and steer through raid icons and `rti`.
- No encounter gate, no definitions, no RaidObs probe, no raid doc, no trace of map 724 on disk.

## Decisions

Carried over from the ICC rebuild and its test loop; the user may veto any. Their answers for Ruby
Sanctum are added below the table with a number.

| Topic | Decision |
|---|---|
| Mechanics against guides | The core script decides mechanics, the guides decide tactics. On a conflict the script wins and the boss doc says why. |
| Tactic choices | Settled with the user in one interview after the research, before any boss lane codes. Lanes never ask. |
| Cheats | Each is replaced by the guides' answer. One survives only when bots can't carry that answer out at all, behind `BotCheatMask::raid`, recorded in the trace, on the user's word. |
| Difficulties | One code path for 10N/25N/10H/25H. A gate on difficulty only where the mechanic exists only there. |
| Humans | One code path with or without a real player. A player only changes who does the job that player is doing; a player's skull wins over every resolver. |
| Targeting | Direct: a resolver plus an attack action. Bots neither set raid icons nor read `rti`. |
| Upstream | During an upstream merge Ruby Sanctum keeps ours; the merge report lists upstream's changes. |

The user's answers:

1. **Git** (2026-12-24): for this effort, lanes branch as `rs/<lane>` with a worktree under `build-toc-wt/`
   and commit there. After a fresh reviewer has gone over a lane, the orchestrator merges it into Custom
   with `--no-ff` without asking, then removes its worktree and branch. Never push, amend, rebase or force.
2. **Videos** (2026-12-24): agents may gather Ruby Sanctum videos for this research, and researchers then
   analyse them. Only `v-gather` downloads; the analysts work from its files.

From the tactic interview (2026-12-24):

3. **Test gear.** Ruby Sanctum gets its own pools. Normal runs wear the gear of the ICC heroic pools; heroic runs wear
   gear up to and including normal Ruby Sanctum loot. This was the answer to how heroic beats the 8 min berserk, so
   heroic starts without the ICC zone buff and with Halion's health unchanged (user kept that reading). If clean
   heroic pulls run out of time, go back to the user with the numbers.
4. **Halion's raid.** 25H: three tanks. 10H: three healers. Normal: two tanks, two healers on 10. Five healers on 25.
5. **Zarithrian, place and adds.** Fought in the middle of the platform; the free tank brings each wave onto him and
   everyone kills it there.
6. **Zarithrian, Cleave Armor.** The tanks swap at 2 stacks.
7. **Baltharus, Enervating Brand.** Loose groups; a marked ranged player or healer runs 12 yd out. Chosen over the
   recommended standing spread, and over sending marked melee out too: marked melee and tanks stay.
8. **Saviana, air phase.** The raid stacks in one group and the marked players run out. Chosen over the recommended
   spread.
9. **Commander packs.** The second tank drags the Commander out before his first shout, the pack dies first, he dies last.
10. **Assumptions kept**, among them: Heroism at Baltharus's pull, none on Saviana or Zarithrian, then in Halion's
    phase three, one per realm (at his pull since 464); a bot shut out at Zarithrian walks in through the closed walls. The rest stand in
    `tactics/*.md`.
11. **Heroic gear cap:** everything except heroic Ruby Sanctum loot, Icecrown heroic items included.
12. **One heroic pool for both sizes:** 10H raids may wear 25-man normal loot.
13. **Trash packs are test-pulled too,** unlike Icecrown's.
14. **Test code** (mod-dungeon-clear and the runner here): built now, each repo on a lane branch, reviewed by a second
    agent, merged into that repo's Custom without asking. No push. Pools, server rebuild and pulls wait for the user's go.
15. **Halion, three of the lane's omissions go in:** Death Grip on stray Embers, druids shifting out of Consumption's
    snare, and damage cooldowns and potions held just before 75% and 50%.
16. **Ruby Sanctum joins the polish loop** (2026-12-25), the user's answer when asked for the rebuild, the six rosters
    and the first pulls: "Just make this raid join the polish loop". The loop's session ([icc-test-runs](../icc-test-runs/icc-test-runs.PLAN.md))
    owns windows, builds and rounds; the logs are its `polish/<slug>.md` for the four bosses and `rs-trash`.

## Naming contract

C++ emits and the Python readers accept exactly these.

| Encounter | Boss id (`ruby_sanctum.h`) | Trace slug | Trigger prefix | Note prefix | Folder |
|---|---|---|---|---|---|
| Baltharus the Warborn | 0 | `baltharus-the-warborn` | `rs baltharus` | `bal` | `Baltharus/` |
| General Zarithrian | 1 | `general-zarithrian` | `rs zarithrian` | `zar` | `Zarithrian/` |
| Saviana Ragefire | 2 | `saviana-ragefire` | `rs saviana` | `sav` | `Saviana/` |
| Halion | 6 | `halion` | `rs halion` | `hal` | `Halion/` |
| Trash | none | `rs-trash`, pack letter in `rs.pack` | `rs trash` | `rs` | `Trash/` |

## Conventions

`docs/raids/README.md` (layout, boss folder shape, encounter rules, priority bands) and the 43
conventions in `docs/plans/icc-rebuild/icc-rebuild.PLAN.md` § Conventions, reading RS for ICC. Obsidian
Sanctum (`src/Ai/Raid/OS/`) is the closest worked example: a small raid with a dragon, a twilight realm
and portals, on the current folder shape.

## Lane rules

- **Paths.** Core `G:/DevStuff/GitHub/azerothcore-wotlk-pb`; its Ruby Sanctum scripts
  `src/server/scripts/Northrend/ChamberOfAspects/RubySanctum/`. Module `modules/mod-playerbots` below it.
  Guide cache `build-toc-wt/_guides-rs/` below it, outside git, never committed.
- **Research lanes** write only the files their prompt names, in the main tree or the guide cache, and
  run no git write: the orchestrator commits.
- **Code lanes** work only in `build-toc-wt/rs-<lane>` on `rs/<lane>`, branched from Custom, and commit
  there. The orchestrator merges.
- **Never:** Docker in any form (navprobe included: list the points and sight lines to probe, the
  orchestrator runs them), SOAP, a build, a push, merge, amend, rebase, stash or reset, or an edit to a
  file another session has open (`git status` shows several).
- **Web.** Guide pages only through `tools/guides/guide_text.py fetch`, never wowhead.com or
  noobtoboss by any route. Only `v-gather` downloads videos (decision 2); any other lane names the clip
  and the seconds wanted in its report. Send no name, project or address of the user's to any site.
- **Evidence.** Every fact names its `file:line`, DBC row, page or video time. An absence is claimed
  only from a search read whole. What could not be checked is marked so.
- **Commands.** Run every check that applies. Split a slow one into parts that don't depend on each
  other and run them at the same time in one call, at most 4 jobs beside a running raid window; write a
  measuring script to finish in about a minute unless a reliable answer needs longer. Before deleting
  anything you did not create, look at what it holds and leave it if in doubt.
- **Text.** Guide text is paraphrased, never pasted. Comments follow the no-nonsense-comments rule.
