# Raid pre-pull: a shared countdown and pre-pull steps for raid bots

## Context

Real raids prepare in the last ten seconds before a boss fight: Army of the Dead, a first potion, buffs on the tank, long
casts that land as the tank arrives. Our bots do none of it, because they only have "not fighting" and "fighting"
(`docs/classes/warlock.md:166` lists it as out of scope for that reason). In the Trial of the Crusader (ToC) study the first
5 s of our fights deal 19-45k damage a second against 107k on video.

This adds one shared component that any raid strategy can switch on per boss. The raid leader starts it from the
unmodified 3.3.5a client. The user plans to propose it upstream, so it must not depend on an addon.

## Decided by the user

| Question | Answer |
|---|---|
| Trigger | Raid warning `/rw pull 10`; `/rw pull 0` cancels; no addon |
| Who pulls | The bot main tank taunts the boss at zero, and the other tanks run in with it |
| Bot not ready | The countdown is refused and the leader gets the list. `/rw pull 10 force` starts it anyway |
| Skipping steps | No extra words. Every step that is ready is used; only the boss strategy switches one off |
| Bosses a script starts | Bots time their steps themselves from the known start, without a countdown |
| When a step stays | It works as real players do it and does no harm. Kill time is reported but does not decide |
| Damage dealers' 2 s wait (`RaidOpener`) | Unchanged at first. Its own later round drops it for countdown pulls |
| First raid | ToC. Its strategies may be adjusted for this |
| Upstream | After ToC works, a general mode for raids without their own settings. That and the shared core are the PR |
| Where | Own branch and worktree under `build-toc-wt`. Ask before merging into `Custom`, switched off |

## What real players do (basis for the steps)

Sources: the pre-pull lists of the local WotLK simulator (`G:\DevStuff\GitHub\wowsimwotlk`, `ui/*/apls/*.apl.json`,
`prepullActions`), and transcripts in `build-toc-wt/_guides*/text/video` (YEP speedrun, Algalon tank guide, Saurfang guides).

| Step | Who | Real timing before zero | Our start window |
|---|---|---|---|
| Army of the Dead | every death knight | 10 to 8 s (tank 6 s) | 10 to 6 s |
| Totems | shamans | 6 to 3 s | 6 to 2 s |
| Tank care: Prayer of Mending, Power Word: Shield, Earth Shield, Beacon of Light, Sacred Shield, Rejuvenation, Lifebloom | healers, one tank | 3 to 1.5 s | 5 to 1 s |
| Mirror Image | mages | 2 s | 3 to 1 s |
| Misdirection, Tricks of the Trade on the main tank | hunters, rogues | just before the pull | 3 to 0.5 s |
| Potion (damage dealers their usual one, tanks Indestructible Potion) | all but healers | 1 s | 1.5 to 0.2 s |
| Long cast (Soul Fire, Shadow Bolt, Pyroblast or Frostbolt, Wrath, Lightning Bolt, Vampiric Touch) | casters | cast time before zero | launches 0.5 s after zero |
| Taunt, other tanks run in | tanks | zero | zero |

- A potion drunk out of combat starts its cooldown at once, so a second one is possible in the fight
  (`Player::UpdatePotionCooldown`). Drunk in combat it is the only one.
- Army ghouls (24207) taunt every enemy near them except world bosses (aura 43264, script `spell_dk_aotd_taunt`). They
  can't pull the boss, but they take adds off a tank for up to 40 s.

Left out of version one: rogue stealth openers, warrior stance and Bloodrage openers, hunter traps, Berserk for cats, Holy
Shield and Divine Plea. They are class rotation work with small gains.

## Design

### Shared core, new files in `src/Ai/Raid/`

- **`RaidPrePullSchedule.h`**: standard library only, so `tools/nativetest` can test it. Parses the command, holds the step
  windows above, decides which step is due, which numbers to announce, and when a tank has to leave to arrive at zero.
- **`RaidPrePull.{h,cpp}`**: the clock, one per instance in `RaidInstanceState<>`: zero time, source (leader or script),
  caller, steps done per bot. `RaidPrePullStart(leader, seconds, force)` and `RaidPrePullCancel(leader)` are public, so test
  runs can call them.
- **`RaidPrePullSteps.cpp`**: the step table. One trigger and one action, `raid prepull step`, run the first due step for
  this bot. It casts through `DoSpecificAction` / `CastSpell`, so the burst hold (`BurstWindowStrategy`) and the opener hold
  do not block it. Precedent: `toc raise resistance aura`.
- **Per-raid config**, a plain struct like `RaidOpenerConfig` (`RaidOpener.h:35`), so raids without encounter definitions
  can use it too. One function returns for this bot: the arrival id, a script zero time or none, the unit this bot takes at
  zero or none, whether it runs in, and the steps switched off.

### Leader's command

- Hook: the group overload of `OnPlayerCanUseChat` in `src/Script/Playerbots.cpp:342`, once per message, **before** the loop
  over members. Otherwise `ParseChatCommand` reads `pull 10` as `pull` and every tank bot attacks at once, as it does today.
- Forms: `pull N`, `pull N force`, `pull 0`. `N` is 3 to 30. Accepted in raid warning, raid and party chat, from a leader or
  assistant only. `pull` without a number keeps its meaning.
- **Ready check:** every bot must be alive, in the boss room, at 80% health or more, and at 80% mana or more if it uses mana. Real players are not
  checked. Otherwise nothing starts, and the caller gets one whisper with names and reasons, plus the `force` form.
- A step whose window has already passed (`pull 5` and Army) is skipped.
- In a raid without a config (until the general mode exists), or while a script clock runs, the caller gets a whisper saying
  why there is no countdown, and nobody pulls.
- Display: server-built `CHAT_MSG_RAID_WARNING` packets to the players in the instance, sent as the main tank bot, or another
  bot if a human tanks, at N, 10, 5, 4, 3, 2, 1 and "Pull now". Same building call as `RaidHumanTankCall.cpp` `SendTo`.

### At zero

- The bot main tank leaves early enough to cross the boss's aggro range (23 yd) at zero, taunts at zero from up to 28 yd and
  walks on into melee. The other tanks leave with it, stay behind it until zero, then target the boss without taunting.
- A missed taunt still starts the fight. A boss immune to taunts gets the class pull spell from its `PullStrategy`.
- Before zero, warrior tanks take Defensive Stance and druid tanks bear form (`TwinTankFormSpell`, move it to
  `src/Util/EncounterHelpers`, next to `ClassTauntReady`).
- With a human main tank nobody pulls for them. The other tank bots run up to 25.5 yd and go in once the boss is in combat.
- **Nobody but a tank may start the fight.** Long casts launch 0.5 s after zero, and the shared clock interrupts them if the
  boss is not in combat by then. The check runs from the clock on any bot's tick, since a casting bot may not tick.
- While a clock runs: no mount, ritual or caster form for tanks. In its last 10 s no food or drink, and bots that sit
  and eat stand up.
- A cancelled or expired count also stops tanks who already run in.
- The clock ends when the boss enters combat (early too), 3 s after zero, on cancel, or when the main tank bot dies.

### Changes to existing code

- `UseOffensivePotion::isUseful` (`UseItemAction.cpp:605`) requires combat: also allow it while the potion step is due.
- `PlayerbotFactory::InitPotions` (`:4521`): stock tanks with Indestructible Potion (40093), under the same
  `OffensivePotions` setting.
- Two settings in `PlayerbotAIConfig`: `Playerbots.RaidPrePull` (off until the user accepts the results, then 1), and the
  test-only `Playerbots.RaidPrePullAlternate`, on in every second instance (pattern of `a2aea4f09`), removed before upstream.

## Trial of the Crusader

New `RaidWide/ToCPrePullDefinition.cpp` and `ToCPrePullHelpers.{h,cpp}`, wired like `ToCOpenerDefinition.cpp`. Steps run only
for a bot that is staged (`GetToCStagingBoss` is not `None`), so heroic overlaps leave fighting bots alone.

| Arrival | Zero | At zero | Steps on | Notes |
|---|---|---|---|---|
| Gormok | 11.35 s after he spawns | main tank taunts, swap tank already 9 yd off | Army, totems, tank care, Mirror Image, redirect | Army is unused in this fight today. No potion: a stalker (36549) keeps the raid in combat from his spawn |
| Worms | 14.8 s after Dreadscale spawns | each worm's tank taunts its own | totems, tank care, redirect | |
| Icehowl | 11.3 s after he spawns | main tank taunts | totems, tank care, redirect | burst stays kept for his daze |
| Jaraxxus, first pull | 29.8 s after he spawns | main tank taunts, add tanks 8 yd to his sides | all but the long cast | no Army from death knight tanks, at Gormok neither: the boss first takes the nearest unit, which could be a ghoul |
| Jaraxxus, retry | leader's count, leader clicks Barrett at zero | same | same | |
| Faction Champions | leader's count | the existing Death Grip chain on the leader's selected champion (`FactionChampionsTakePullCount`); without a ready grip the main tank leaves at zero, since he passes other champions; none selected counts as not ready | potion, tank care | no Army |
| Twin Val'kyr | leader's count | each tank taunts its own twin, through `PullCalled` (`TwinValkyrTanks.cpp:52`) | all but totems, since the raid moves at the pull | long cast only for casters in range, see below |
| Anub'arak | leader's count | main tank taunts and brings him to the pickup spot, side tanks run to their side points | potion, tank care, redirect, long cast | Army stays banned: ghouls taunt burrowers, and the user declined it |

- Bosses that a script starts cannot be attacked before zero, so no long cast is possible there.
- **No waiting place moves.** A 30 yd spell reaches about 40.5 yd to a twin and 41.5 yd to Anub'arak, centre to centre, since
  their combat reach is 9 and 10. Heroic Anub'arak's casters wait 34-40 yd off, in range. The twins' casters wait 38 yd off or
  more, so only the front ones are. Normal Anub'arak's are mostly out of range. Whoever is out of range skips the early cast.

## Build order

0. Save this plan as `docs/plans/raid-pre-pull/raid-pre-pull.PLAN.md`. Create branch `raid-pre-pull` from `Custom` in
   `build-toc-wt/raid-pre-pull`.
1. Schedule header, native test, clock, command with ready check, countdown display, settings.
2. Step table and its guards, potion changes.
3. Tank run and taunt, cast interrupt.
4. ToC config: Jaraxxus and Anub'arak first, then Twins, Champions, Beasts. RaidObs notes `prepull.clock`, `prepull.step`,
   `prepull.pull` per bot.
5. One fresh reviewer, then ask for the merge into `Custom`, switched off.
6. Round 1, test pulls with the 2 s damage wait unchanged. Fix what does harm.
7. Round 2, countdown pulls free the damage dealers once the taunt has landed. Keep it if the boss stays on the tank.
8. General mode: in a raid without a config the main tank takes the leader's selected enemy, with the normal step times.
   Bosses whose strategy has its own Army rule keep it (Saurfang, Freya, Yogg-Saron, Vezax, Malygos, Sartharion, Lich King,
   Blood Princes, Blood-Queen, Rotface, Halion).
9. Docs: new `docs/systems/raid-pre-pull.md`; update the ToC README and boss docs, `docs/raids/README.md`,
   `consumables-and-burst.md`, `warlock.md:166`. Delete the plan.

Each step ends with `pb-check` (`PB_REPO` set to the worktree) over the changed paths and a commit on the branch.

## Verification

- **Native test** `tools/nativetest/raid_prepull_schedule_test.cpp`: parsing (`pull`, `pull 10`, `pull 10 force`, `pull 0`,
  `pull abc`), step windows, announcements, cancel, timer wrap.
- **In game, by the user:** `/rw pull 10` on Anub'arak shows the count and the tank taunts at zero; `/rw pull 0` stops it; with
  a dead bot it is refused and `force` starts it; a non-assistant is ignored; plain `pull` still works; a human main tank keeps
  the pull.
- **Test pulls:** mod-dungeon-clear sets the boss on the tank itself at the Champions, Twins and Anub'arak, which would skip
  all of this. Add a start option there that calls `RaidPrePullStart` and engages by itself only if nothing fights 5 s after
  zero.
- **Comparison:** one window, on in every second ToC raid. Per boss: first victim, damage in the first 15 s, deaths in the
  first 30 s, kill rate, kill time.
- **Harm, which fails a step:** the boss hits a damage dealer first more often, a fight starts before zero, or fewer raids
  kill the boss.

## Risks

- Threat: early casts and pets hit before the tank has a lead. The taunt holds the boss 3 s, and round 1 keeps the wait.
- After a wipe Army (10 min) is often not ready. The step is skipped, nobody waits.
- Traces open at the engage, so notes from before it may be missing. Check this in step 4 and restate them at the engage, as
  the `toc.stage` note does.

## Needs the user's word when it comes up

- A branch and worktree in mod-dungeon-clear for the start option.
- Merge into `Custom`, server rebuild and restart, each test window: the raid test loop uses the same server.
- The upstream PR. The shared core and the general mode need `RaidInstanceState` from #2876 carried along, and a tick that
  upstream has, since `Strategy::OnTick` is not there. The potion step waits for #3175 and #3176, the ToC part for #3064.
