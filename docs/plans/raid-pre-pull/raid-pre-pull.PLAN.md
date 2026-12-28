# Raid pre-pull: a shared countdown and pre-pull steps for raid bots

## Context

Real raids prepare in the last ten seconds before a boss fight: Army of the Dead, a first potion, buffs on the tank, long
casts that land as the tank arrives. Our bots do none of it, because they only have "not fighting" and "fighting"
(`docs/classes/warlock.md:166` lists it as out of scope for that reason). In the Trial of the Crusader (ToC) study the first
5 s of our fights deal 19-45k damage a second against 107k on video.

This adds one shared component that any raid strategy can switch on per boss. The raid leader starts it from the
unmodified 3.3.5a client. The user plans to propose it upstream, so it must not depend on an addon.

## Status

**On by default since 2026-12-27**, on the user's word ("Turn it on, I am happy how it works"), given with Halion's second study.
"Switched off" below is how each part was merged. A test that compares needs `Playerbots.RaidPrePullAlternate = 1` now.

2026-12-26: steps 0 to 5 are in `Custom` (`f3310cbc2`, mod-dungeon-clear `58b4115`), switched off.

Step 8 is in `Custom` (`990f8963d`, `740519929`), switched off: the shared part (`RaidWaitingPlaces.*`,
`RaidWaitingGeometry.h` with its native test), Festergut, General Vezax and Patchwerk (`NaxxWaitingBosses.cpp`, places approved
by the user on 2026-12-26). A fresh reviewer read all but Patchwerk, findings fixed. Further work goes on in branch
`raid-waiting-places` (worktree `build-toc-wt/raid-waiting-places`).

Its test pulls are in mod-dungeon-clear `Custom` (`afaec99`): the raid gathers before its count, `icc-festergut` and `uld-vezax`
count down, and the new row `naxx-patchwerk-west` lands the raid at the west end and waits up to 300 s for Patchwerk.
`naxx-patchwerk` lands it in the pocket east of him and stays without a count.

The waiting places ran in window 245 on 2026-12-27, build `177bcd0c2`, 15 pulls with and 15 without the countdown each (traces
`631_*`, `603_*`, `533_*` from epoch 1798369600 on). Every pull was a kill:

| Boss | Deaths per pull | Mean kill time | Raid damage a second, first 15 s |
|---|---|---|---|
| Festergut, 25 heroic | 0.0 / 0.0 | 226.5 ± 0.8 / 229.0 ± 1.0 s | 277k / 227k |
| General Vezax, 25 | 0.1 / 0.7 | 313.0 ± 4.6 / 314.8 ± 3.8 s | 82k / 74k |
| Patchwerk west, 25 normal | 0.0 / 0.7 | 128.7 ± 0.7 / 153.3 ± 1.2 s | not comparable |

- Every bot stood in its place when the fight began, no count was forced, and no early cast was cancelled. The raid was ready
  after 0 s at Festergut and 4 s at Vezax (once 23 s, for bots below 80% mana). At Patchwerk the count waited 47 to 52 s for
  him to stop. The boss was on a tank within 0.8 s of every start.
- Festergut and Vezax started 0.0 to 0.3 s after zero in all 30 pulls.
- **At Patchwerk 8 of 15 fights began 6.4 to 9.4 s before zero.** Army of the Dead ghouls rise up to 15 yd from the death knight
  (42651, radius 15), and he notices them at 23 yd. In each of the 8 a ghoul rose 15 to 21 yd from him, in two of them from a
  melee death knight 31 yd off. Festergut and Vezax have Army switched off. Fixed in `6db2c80fd`: no Army closer than the
  clearance plus 15 yd (41 yd at Patchwerk), except where the boss can not be attacked yet (Jaraxxus).
- Patchwerk's kill times do not compare: without the countdown the run sets him on the tank from wherever he walks.

Grobbulus (`3fb1b957d`), the Army fix (`6db2c80fd`) and the death knights' places (`38547b1f2`) are in `Custom` since 2026-12-27
(`ec10ecb94`), his counted test row in mod-dungeon-clear `Custom` (`5a469e8`), all switched off.

They ran in window 248 on 2026-12-27, build `a42696d50`, 25 normal, 15 pulls with and 15 without the countdown each (traces
`533_*` from epoch 1798376400 on), all 60 kills. Nothing is left to fix:

| Boss | Deaths per pull | Mean kill time from the first hit | Raid damage a second, first 15 s |
|---|---|---|---|
| Patchwerk west | 0.0 / 0.7 | 127.1 ± 0.7 / 127.4 ± 1.1 s | not comparable |
| Grobbulus | 0.1 / 0.0 | 100.4 ± 1.2 / 102.7 ± 0.7 s | 132k / 89k |

- All 30 counted fights began 0.0 to 0.4 s after zero, on a tank within 0.5 s. All 60 damage dealing death knights cast Army
  from 41.5 yd or more, no tank death knight did.
- All 750 bots stood in their places, no count was forced, no early cast was cancelled.
- The count waited 45 to 58 s for Patchwerk to stop and 213 to 241 s for Grobbulus, so a raid gathered at a bad moment waits
  his whole round.

Halion (`128775a9f`) is in `Custom` since 2026-12-27 (`970aebdec`), his counted test row in mod-dungeon-clear `Custom`
(`ed0f6a8`), both switched off. The user wants normal and heroic, so window 250 plays 60 pulls at 25 heroic
and 30 at 25 normal, the countdown on in every second raid. **Compare its two halves only:** round 10 of his strategy
(`1a067e078`) is in the same build. How his pull went without the countdown, 30 pulls at 25 heroic in window 246 (traces
`724_*` from epoch 1798372000 on): he runs 20 yd to the raid and is home again after 8 s, the raid has dealt a median 0.7M by
10 s and about 270k a second from 12 s on, 8 kills at a median 7:56.

Window 250 played 15 pulls with and 15 without at each size (traces `724_*` from epoch 1798381500 on, build `1a067e078`), the
other 30 at 25 heroic play in window 251 on the same Halion code. Each cell is with / without the countdown:

| | 25 normal | 25 heroic |
|---|---|---|
| Kills | 14/15, 15/15 | 3/15, 5/15 |
| Mean kill time from the first hit | 265.8 ± 1.3 / 271.5 ± 2.2 s | 457 ± 8 / 463 ± 4 s |
| 75% reached at | 65.7 ± 0.5 / 66.3 ± 0.5 s | 113.9 ± 1.5 / 119.8 ± 2.5 s |
| Raid damage by 10 s | 1.08M / 0.66M | 1.09M / 0.66M |
| Main tank at his place after | 3.6 / 10.2 s | 4.0 / 9.8 s |

- All 30 counted fights began 0.0 to 0.3 s after zero, all 750 bots stood in place, all damage dealing death knights cast Army
  from 42.5 yd, and the raid still drank its usual potion in the fight.
- The normal wipe is not the start's doing: 8 died to one Cleave at 2:51, as phase three began.
- **In 3 of 30 he still ran 18 yd off** (`724_52`, `724_56`, `724_90`). The tank walks on for 0.6 to 0.7 s after the taunt, so
  Halion is over 5 yd off home when he halts, and `SteerHome` starts a lead while he still runs. In the good pulls the tank
  halts at 0.4 s. Fix: he stands still from the taunt until Halion has rested.
- **In 3 of 15 with a death knight tank that tank took him** at 2.7, 4.3 and 7.0 s, with Icy Touch right after the opener hold
  ended at 2.3 s (`724_32`, `724_52`, `724_66`). The only two deaths in the first 40 s are in two of these. Fix: the other
  tanks wait longer than the damage dealers.
- Both fixes and the melee's 3 s wait lie in Halion's own strategy and are handed to the progression loop's next Halion round.

Window 251 played the other 30 at 25 heroic (traces from epoch 1798383000 on), 17 with and 13 without. **Both windows
together, 25 heroic: no harm, no gain in kills.** 5 of 32 against 6 of 28 killed; 75% reached at 114.2 ± 1.2 against
120.6 ± 1.6 s, 50% at 231.7 ± 1.2 against 235.8 ± 2.1 s; the wipes end with 32 ± 5% against 29 ± 5% of his health left. The start
gives about 6 s, what decides the fight comes later. Neither fault came back in window 251: he never went over 5 yd from home
in 17 pulls (3 of 47 in all), and no death knight tank took him in 13 (3 of 28 in all).

Lord Marrowgar and Blood-Queen (`a8a09a189`) are in `Custom` since 2026-12-27 (`b57adc3b1`), their counted test rows in
mod-dungeon-clear `Custom` (`70fdf89`). The user approved 120 test pulls, 30 each at 25 normal and 25 heroic, half with the
countdown, played in window 256: Blood-Queen works, Marrowgar did harm, both were changed ("Window 256" under
[Verification](#verification)).

Hodir, Ignis, Loatheb and Rotface (`68a830122`) and the two changes from window 256 are in `Custom` since 2026-12-27
(`dd2ba5297`), their counted test rows `uld-hodir`, `uld-ignis`, `naxx-loatheb` and `icc-rotface` in mod-dungeon-clear `Custom`
(`899fd87`), live from the build of window 258 on. The user approved 210 test pulls, half with the countdown: 30 each at Hodir,
Ignis and Loatheb (25 normal), Rotface (25 normal and 25 heroic), Marrowgar and Blood-Queen (25 heroic). They play in window 259.

Round 1 (step 6) ran in window 238 on build `aeb1f818d`, 25 heroic, countdown on in every second raid. Each cell is with /
without the countdown:

| Boss | Kills | Deaths per pull | Median kill time | Raid damage a second, first 15 s |
|---|---|---|---|---|
| Beasts | 16/16, 14/14 | 1.1 / 0.8 | 391 / 392 s | 169k / 155k |
| Jaraxxus | 15/15, 15/15 | 0.5 / 0.8 | 204 / 204 s | 216k / 201k |
| Champions | 15/15, 15/15 | 1.3 / 2.5 | 297 / 320 s | 148k / 105k |
| Twins | 15/15, 15/15 | 0.0 / 0.2 | 198 / 192 s | 152k / 144k |
| Anub'arak | 13/15, 12/15 | 5.9 / 7.6 | 432 / 446 s | 144k / 131k |

- No fight started before zero. The Champions hit a damage dealer first in 11 of 15 pulls (5 of 15 without), 8 of them the
  death knight who gripped, as designed.
- All ten early casts at the Twins were cancelled, since the bosses engage up to 1 s after zero. Fixed in `9793e7a6c`.
- One Anub'arak pull with the countdown (`649_266_anub-arak_1798306546.ndjson`) wiped at 119 s, because nobody attacked side
  1's first burrowers for 77 s. The countdown is not needed for it: the same failure is in two older pulls (`649_109`,
  `649_104`). A Frost Sphere that a death knight grips and that dies near the ground can fly off its ice patch, and the bots
  hold the burrowers at the sphere. Likely core bug: `npc_frost_sphere` (`boss_anubarak_trial.cpp:487`) calls `MoveIdle()`,
  which does not stop a wander path already under way. `me->StopMoving()` there should fix it; the user declined that fix on 2026-12-26.

The fixed cast timing with hunters' Steady Shot (`9793e7a6c`) and the bots' own buffs (`2b09631d4`) ran in window 243 on build
`b2819878e`, 25 heroic, 15 pulls with and 15 without the countdown at each boss (traces `649_*` from epoch 1798321842 on):

| Boss | Kills | Deaths per pull | Median kill time | Raid damage a second, first 15 s |
|---|---|---|---|---|
| Twins | 15/15, 15/15 | 0.6 / 0.1 | 207 / 196 s | 163k / 137k |
| Anub'arak | 13/15, 14/15 | 5.6 / 4.1 | 468 / 442 s | 136k / 128k |

- All of it works: no fight started before zero (0.0 to 0.2 s after it at Anub'arak, 0.3 to 1.4 s at the Twins), none of the 146
  early casts at Anub'arak was cancelled and 1 of 11 at the Twins, and every own buff went off in its time.
- **The Twins died 9.7 s slower with the countdown** over both rounds (30 pulls each way, standard error 3.6). About a third is
  luck: each colour switch of the raid costs 6 to 9 s, the boss script draws the order of the specials that force them
  (`urand`, `boss_twin_valkyr.cpp:428`), and the countdown pulls drew 46 switches by 135 s, the others 33. Corrected for them
  6.3 s are left, standard error 3.5 (round 1 +1.3, round 2 +9.7), too little to tell from chance. The loss sits in the last 15M
  of 50M damage, in every class.
- No step was found to cause the rest. With the countdown Army and Mirror Image are missing from the Heroism burst, but death
  knights win about as much in the first 30 s as they lose there, and pulls with Heroism already used at 45 s show the same gap.
  Second potions, big cooldowns, Heroism's time and the raids' classes are alike. About 130 pulls in all would settle 6 s.

## Decided by the user

| Question | Answer |
|---|---|
| Trigger | Raid warning `/rw pull 10`; `/rw pull 0` cancels; no addon |
| Going to the waiting places | On the leader's ready check, not on their own. Each boss says how its fight starts, since bosses walk (Grobbulus, Freya), leave no room (Gluth) or start by a button (Mimiron) |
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
| Own buffs (`Step::OwnBuff`), user 2026-12-26: Bloodrage; Commanding Shout (tank); Enrage (bear, over by zero, since it lowers armour); Ghoul Frenzy; Horn of Winter; Life Tap (with its glyph); Holy Shield, Divine Plea (tank); Hunter's Mark (`SPELL_ATTR1_NO_THREAT`, so it leaves an idle boss alone) | their class | simulator lists; Enrage and Hunter's Mark are ours | 10 to 4; 8 to 3; 10 to 8.5; 8 to 3; 1.5 to 0.2; 5 to 1; 3 to 1.6; 1.5 to 0; 2 to 0.3 s |
| Stance or form of damage dealers: Battle or Berserker Stance, Cat Form, Moonkin Form, Shadowform | their class | always in it | from 10 s on; without it every one of them spent its first action after zero on it (30 Hodir pulls, 15 Loatheb pulls) |
| Long cast (Soul Fire, Shadow Bolt, Pyroblast, Arcane Blast or Frostbolt, Wrath, Lightning Bolt, Vampiric Touch, Steady Shot) | casters and hunters | cast time before zero | launches 1 s after zero |
| Taunt, other tanks run in | tanks | zero | zero |

- A potion drunk out of combat starts its cooldown at once, so a second one is possible in the fight
  (`Player::UpdatePotionCooldown`). Drunk in combat it is the only one.
- Army ghouls (24207) taunt every enemy near them except world bosses (aura 43264, script `spell_dk_aotd_taunt`). They
  can't pull the boss, but they take adds off a tank for up to 40 s.

Left out: Recklessness, Death Wish and Berserk (they run out in the 2 s damage wait, look again after round 2), rogue stealth
openers, traps and Death and Decay (someone has to go near the boss), an elemental shaman's second cast (the first would hit
before zero), and repeated Life Taps, Gift of the Wild or presence swaps for procs.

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
- **Who counts as ready:** every bot must be alive, in the boss room, at 80% health or more, and at 80% mana or more if it
  uses mana. Real players are not checked. Otherwise nothing starts, and the caller gets one whisper with names and reasons, plus the `force` form.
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
- **Nobody but a tank may start the fight.** Long casts launch 1 s after zero (round 1: Anub'arak enters combat 0 to 0.3 s
  after it, the twins 0.4 to 1 s), and the shared clock interrupts each one 0.2 s before its launch if the boss is not in
  combat by then. A cast shorter than 1.3 s starts 0.3 s before zero, so it launches earlier. The check runs from the clock
  on any bot's tick, since a casting bot may not tick.
- While a clock runs: no mount, ritual or caster form for tanks. In its last 10 s no food or drink, and bots that sit
  and eat stand up.
- A cancelled or expired count also stops tanks who already run in.
- The clock ends when the boss enters combat (early too), 3 s after zero, on cancel, or when the main tank bot dies.

### Waiting places

The count refuses a bot that is "not in place", and only ToC says where that place is. At any other boss the bots stand
where they followed the leader, so the tank can't time his run, casters miss the early cast, and the potion runs while the
raid walks to its spots.

**The signal is the leader's ready check** (user, 2026-12-26), never nearness: bots that go on their own leave a leader who
still explains the fight or clears trash, and XT-002's walk before the pull was removed for that.

- `MSG_RAID_READY_CHECK` from the leader or an assistant reaches every bot (`ReadyCheckAction.cpp`). In a raid instance with a
  boss waiting it also opens the gathering. Which boss: the leader's selected enemy, else the one in whose area the leader
  stands. None, or a living enemy within 25 yd of him or of the casters' places: the ready check does what it does today. A
  bot that eats or drinks reads the check up to 20 s late, so each bot remembers which check it has answered.
- A bot rebuffs first if `Playerbots.ForceRebuffOnReadyCheck` (off by default) is on, walks to its place, and answers ready
  once it stands there. `SendReadyConfirm` always answers yes today: a bot that can't get there has to answer no before the
  client closes the check (its duration is unchecked).
- The place is held until the boss is in combat, `/rw pull 0` without a running count (during one it only stops the count),
  or the leader leaves the boss's area. Then bots follow again.
- While held, the rules of ToC's staging apply (`ToCStagingDefinition.cpp`): no follow, no assist targeting, no caster form
  for tanks, no rituals; a parked bot may eat and drink.
- `RaidPrePullGather(leader)` is public like `RaidPrePullStart`: test raids have no client, so mod-dungeon-clear calls it
  before its count.
- **Bosses that already place bots keep their own trigger and spots**: ToC (from the gossip), Festergut, Blood Princes,
  Putricide, Saurfang, Lich King, Sindragosa, Gunship, Algalon, Thaddius, Mimiron hard mode. The shared code only asks them
  whether a bot is in place.

**Each boss strategy names how its fight starts:**

| Kind | Bosses | Where bots wait | Zero |
|---|---|---|---|
| Stands still, room to wait | Hodir, Vezax, Ignis, Iron Assembly, Kologarn, Marrowgar, Rotface, Blood-Queen, Sartharion, Onyxia, Saviana, Baltharus, Anub'Rekhan, Faerlina, Maexxna, Loatheb, Heigan (wanders 4 yd), Four Horsemen (one tank each), Halion (own places) | the shared rule | leader's count |
| Walks a route | Grobbulus, Freya, Patchwerk, Auriaya, XT-002, Razuvious, Noth | round the spot where the raid fights him, clear of his whole route | leader's count, while he is in reach |
| No safe floor | Gluth | up on the ledge | leader's count; only the tank jumps |
| A button or speech starts it | Malygos, Mimiron, Saurfang, Lich King, ToC's Beasts and Jaraxxus | the strategy's own places | known time after the start, no count |
| Nothing to pull at the start | Kel'Thuzad (unattackable for 228 s), Gothik (his waves come first), Thorim (arena first), Razorscale (in the air), Valithria, Flame Leviathan, Gunship | the strategy's own, if any | none, steps off |
| Not sorted yet | Yogg-Saron, Deathwhisper, Malygos, Sapphiron, Zarithrian, Algalon, Sindragosa, Blood Princes, Putricide, Festergut, Thaddius | | read the script first |

The first row comes from spawn data alone (no route, no script start seen). No room in it is measured: one without floor
outside the clearance moves to "no safe floor".

**Shared rule**, for a boss that stands still:

1. The strategy hands over the bot's opening spot. Outside the clearance the bot waits there, else at the nearest clear point
   on its way there.
2. A strategy without spots gets default places: tanks in front just outside the clearance, casters at casting range, healers
   within 40 yd of the tank, melee behind the tanks.
3. Clearance is `Creature::GetAggroRange(bot)` + the boss's `m_CombatDistance` + 3 yd, wider for a bot with a pet, and the walk
   keeps it too. Festergut has all of it, move it from there: `OpeningClearance`, `OpeningPathClearance`, `PathClear`
   (`FestergutStands.cpp`). The geometry goes in a header without game types, with a native test.
4. Every place is checked for floor and line of sight at runtime, every fixed one with `navprobe` before it is built.

**Bosses on a route** (`waypoint_data`, 2026-12-26). The clearance is measured against every leg of the route.

| Boss | Stops | Rest of the route |
|---|---|---|
| Grobbulus | 60 s at (3250, -3309) in his room, 60 s at (3174, -3307) up the ramp | 114 yd across |
| Freya | 60 s at (2343, -47), 60 s at (2349, -41), 75 s at (2360, -40); 13 s at three far points | 180 yd |
| Patchwerk | 32 s at (3294, -3233), 38 s at (3103, -3146) | 213 yd |
| XT-002 | 30 s at (884, -13), 11 s at (873, 39) and (876, -77) | 123 yd |
| Auriaya | none | 192 yd |
| Razuvious, Noth | none | 37 yd: his whole route may count as one place |

- The leader counts during a stop. The count works out where the boss will be at zero, from the time left at the stop or his
  speed along the route, and is refused with a whisper if the tank can't reach him there.
- The tank's leaving time follows the boss's current place on each tick, as it does today.

Patchwerk's places, all west of his 38 s stop at (3103, -3146) and facing it: tanks 27 yd from the stop, 4 yd
apart, the main tank at (3075.75, -3145.54); melee 4 yd behind them; ranged and healers on an arc 36.5 yd off, in two rows
of nine. `navprobe` finds floor, sight to the stop and a normal path for all 25; the nearest is 27 yd from his route (he
notices at 23). It knows no slime, so the shared code refuses a place in liquid at runtime. East of his other stop there is
only a 45 yd pocket, and the raid comes in from the west: the trash is there, his exit door at the east end. The count has to
end 2 s before he leaves the stop, `force` included. The stop's start is only known if he was seen walking up while the places
were open, so a raid that gathers while he stands there waits for his next round (about 3.5 min).

At both Patchwerk and Grobbulus the damage dealing death knights wait 43 yd from the stop instead, behind the ranged, so that
Army's ghouls rise out of his sight (user call, 2026-12-27; `navprobe`: floor, sight and a normal path for three places each).
The shared code does this for every row that has Army on (`StepsBackForArmy`). Tank death knights stay in front and skip Army.

**Grobbulus**, places approved by the user on 2026-12-27. All east of his 60 s stop in the room at (3249.86, -3309.42),
facing it (bearing 0 from the stop), which is where the fight starts anyway: his first stop with our tank is (3246, -3310), and
ranged and healers fight round C (3281, -3310), on average 9 yd from their waiting places. Tanks 29 yd from the stop, the main
tank at (3279.04, -3309.42); melee 4 yd behind them; ranged and healers from 37 yd off. `navprobe`: floor, sight to the stop and
a normal path for all 25. One round takes him about 4 min.

- His route goes 2.2 yd past the stop to the east before he turns back, so the shared rule moves the front rows out by that
  much (`CoverRouteAhead`): at 27 yd from the stop they would stand 25 yd from the route, and the code would refuse them.
- Pulling him pulls every Stitched Giant (16025) within 300 yd (`PullChamberAdds`, `boss_grobbulus.cpp`), and none of the six
  stands within 25 yd of the places. So his row has its own rule (`roomReady`): the ready check does nothing while a giant
  lives. The test row despawns them, so test pulls never exercise it.
- Test pulls: `naxx-grobbulus` lands the raid 65 yd from the stop and counts with a 300 s wait.

**Halion** (`RSWaitingBosses.cpp`), places approved by the user on 2026-12-27 for every size and difficulty. He stands at
(3156, 533.8) facing south (bearing 180) and notices at 23 yd; the ring of fire, 48.5 yd out, shuts 5 s into the fight.

- Main tank 27 yd off at bearing 220, 18 yd from his place in the fight. His reach is 18 yd, so Halion should stay home and the
  first lead (`SteerHome`) falls away. Bearing 180 is too far from the healers for the tank care steps.
- All others at bearing 292, where the ball stands: healers and ranged in rows of nine from 27 yd, melee and the other tanks in
  the row behind. The shared rule would put casters 48.5 yd off, in the ring; melee reach him from 19.5 yd, so they can wait
  behind. Death knights 43 yd off for Army.
- Steps: all but totems, since the raid walks 12 to 19 yd at the pull. Army already falls in the first 30 s today. No step casts
  Heroism, which stays in phase three.
- He sleeps until his intro is over and for 30 s after a wipe (`REACT_PASSIVE`), so `roomReady` asks for `REACT_AGGRESSIVE`.
- `navprobe`: floor and sight to him for all 26 places. Test row `rs-halion`, 60 s wait.
- Not touched: `WaitsForTheFirstLead` (`HalionWalks.cpp`) keeps melee still until a tank has held him for 3 s, probably too long
  once he stays home.

**Lord Marrowgar** (`MarrowgarOpening.cpp`). Without the countdown (10 pulls at 25 heroic) he runs 26 yd to the raid, stands on
his spot after 11 s and the tank on its own after 12 s. The shared rule does not fit: his reach is 20 yd, so it puts casters
50 yd off, and the tank fights behind him.

- Main tank 27 yd off at bearing 120 (0 is the entrance), 23 yd from its fight spot. It taunts from 23 yd, and he stands while his
  victim is within 22.25 yd, so he should stay home. Other tanks 4 yd beside it.
- Baits on their fight spots, bearings 70 and 290, 31 yd out: `ReadLmRoster` picks them for the wait and the fight alike.
- All others in rows of nine round bearing 45 from 27 yd, healers first (28 to 37 yd from the tank), then melee, then ranged.
  Death knights 43 yd off for Army.
- Steps: all but totems, since the raid runs 25 yd to its places under him.

**Blood-Queen Lana'thel** (`BloodQueenOpening.cpp`). Without the countdown (10 pulls at 25 heroic) she runs 27 yd out and is back
after 7 s; casters reach their nodes after 12 s. She stands at (4624.9, 2768.3), 6 yd from the tank spot, facing the entrance.

- Everybody on the entrance side (bearing 180): tanks 27 yd off, then rows of nine from 30 yd, melee first, healers (35 to 39 yd
  from the tank spot), ranged. Death knights 43 yd off. She should come 8 yd out and end on her ramp spot after about 4 s.
- Bearing 180 for the tank although others are 5 yd shorter: from the side she ends up to 8 yd off her usual spot, and the melee
  groups are laid round it.
- Steps off: totems; Misdirection and Tricks, because the first vampire's hunter needs its Misdirection at 9 s; Mirror Image,
  because it takes the mage out of the threat order that picks the first vampire. Army is on: death knights use it at 10 to 20 s
  today.
- Look at in the first pulls: does Blood Mirror still link the other tank, and is the first vampire still the planned one.

`navprobe`: floor and sight to the boss for all 50 places of both. Test rows `icc-marrowgar` and `icc-blood-queen`, 60 s wait.

**Hodir, Ignis, Loatheb, Rotface**, figures from 12 pulls each without the countdown at 25 (Rotface heroic). Tanks wait 27 yd
off, melee behind them, unless a line says otherwise. `navprobe`: floor and sight to the boss for all 101 places.

- **Hodir** (`HodirOpening.cpp`): he runs 47 yd to the raid, is back at his spot in the middle after 11 s, melee are on him after
  14 s. Bots wait on the south side, his tank 14 yd from its fight spot. Casters wait in two groups west and east of the
  middle, 5.5 yd apart, 29.5 and 34.5 yd from him: inside their 35 yd from the start, and 16 to 33 yd from where he ends up,
  so nobody has to walk. Healers take the seats next to the middle. All steps on, death knights 43 yd off for Army.
- **Ignis**: the shared rule, bearing south. He needs 30 s for the 101 yd to the middle of the room, because damage dealers pull
  him off the tank in about a third of the pulls. He never aggroes on sight. The raid waits on the way he is led, all in reach at zero.
  Steps off: totems, since the raid follows him.
- **Loatheb** (`LoathebOpening.cpp`): he runs 20 yd to the raid and is back after 7 s. Everybody waits north. Casters stand on the
  27 yd ring beside the tanks, in the order of their places: group C, then the two corners (5 to 9 yd to walk instead of
  27), then ranged of A and B. The groups come from `UpdateSeats`, so they are the fight's. Steps off: Army, whose ghouls
  would take the first spore (his strategy blocks it too), and totems.
- **Rotface** (`RotfaceOpening.cpp`): he runs 23 yd to the raid and is home after 9 s. Healers and ranged wait evenly round him on
  the 27 yd ring, healers spread among them, 5.5 yd straight out from the places his strategy picks. Tanks and melee wait at the
  door. Steps off: Army (his strategy bans it) and totems.
- Look at in the first pulls: does Ignis stay on the tank, does Hodir's first mage block break sooner, and do Rotface's bots
  keep the place they waited at.

**Freya gains nothing from a countdown** (70 pulls at 25, 2026-12-27). Attuned to Nature heals her back: she is at 98 to 100%
until 4:00 and at 44% at 5:00, whatever the raid does before. A potion or a long cast at the pull is wasted, and each Army is
kept for a lasher wave. Where she is pulled does not matter either: at her stop (2343, -47) 9 kills at a median 343 s, on the
walk 60 kills at 334 s, both without trouble.

**What the start costs now** (25-man, newest traces without the countdown, 2026-12-27), as a guide for the next boss. Seconds
lost in the first 20 s against the raid's rate from 20 to 60 s; Halion lost 7.5 s this way and got 5.7 s back at 25 normal.

| Boss | Lost | Fight | Raid off him at the engage |
|---|---|---|---|
| Hodir | 16 s | 158 s, his cache breaks at 180 s | 83 yd, he runs 45 yd to the raid |
| Blood-Queen, 25 heroic | 10 s | 279 s, Berserk at 330 s | 49 yd |
| Marrowgar, 25 heroic | 7 s | 167 s | 43 yd |
| Loatheb | 6 s | 172 s | 37 yd |
| Ignis | 4 s | 160 s | 14 yd |
| Rotface | 3 s | 238 s | 41 yd |
| Kologarn, Blood Princes, Sindragosa, Valithria | none | | |

The first six are in the row "stands still". **Blood-Queen comes first**, Marrowgar beside her. Hodir's figure is too
high: his raid only reaches its full rate once the helpers' buffs are up and the first fire burns, at 19 to 22 s. Auriaya loses
about 19 s, but she walks a route. Mimiron, Algalon, Yogg-Saron and Malygos show a loss only because nothing can be hit at
their start.

**Gluth.** With no victim he attacks a living player below z 300 within 50 yd of him, the first in the map's player list, not
the nearest (`SelectPlayerInRoom`, `boss_gluth.cpp`). So 23 yd is no guide: nobody but the tank may land before the tank has
him. The raid waits above z 300, the tank jumps to land at zero, the rest jump once Gluth's victim is the tank. The jump exists
(`JumpTo`, used in `ThaddiusStands.cpp`). The ledge places are unmeasured. The test row `naxx-gluth` teleports the raid to the
door on his floor and has to start on the ledge instead.

**Mimiron, hard mode.** The raid already waits in the north wall pocket until the first fire seeds land, about 7 s after the
button, so they burn away from the camp (user call, [mimiron.md](../../raids/ulduar/mimiron.md)). That stays. Zero is the MK
II waking, about 13.4 s after the button (7.7 s without hard mode), so the steps are timed from the button like ToC's
script-started bosses.

**The user decides the places** of every boss outside the first row, boss by boss: who waits where, how far off, what the tank
does at zero.

### Changes to existing code

- `UseOffensivePotion::isUseful` (`UseItemAction.cpp:605`) requires combat: also allow it while the potion step is due.
- `PlayerbotFactory::InitPotions` (`:4521`): stock tanks with Indestructible Potion (40093), under the same
  `OffensivePotions` setting.
- Two settings in `PlayerbotAIConfig`: `Playerbots.RaidPrePull` (1 since the user accepted the results), and the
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
1. Schedule header, native test, clock, command with readiness check, countdown display, settings.
2. Step table and its guards, potion changes.
3. Tank run and taunt, cast interrupt.
4. ToC config: Jaraxxus and Anub'arak first, then Twins, Champions, Beasts. RaidObs notes `prepull.clock`, `prepull.step`,
   `prepull.pull` per bot.
5. One fresh reviewer, then ask for the merge into `Custom`, switched off.
6. Round 1, test pulls with the 2 s damage wait unchanged. Fix what does harm.
7. Round 2, countdown pulls free the damage dealers once the taunt has landed. Keep it if the boss stays on the tank.
8. Waiting places, once round 1 shows that the count does no harm in ToC; round 2 need not be done. Shared rule, ready check
   and native test first, tried on Festergut (moves its own code), one boss that stands still and one on a route. Test pulls,
   then the other bosses in small groups. The user sees the places first for every boss outside the "stands still" row.
9. General mode, see "The general countdown and eleven more bosses" below. Built 2026-12-27, not run in game.
10. Docs: new `docs/systems/raid-pre-pull.md`; update the ToC README and boss docs, `docs/raids/README.md`,
   `consumables-and-burst.md`, `warlock.md:166`. Delete the plan.

Each step ends with `pb-check` (`PB_REPO` set to the worktree) over the changed paths and a commit on the branch.

### The general countdown and eleven more bosses

Built on 2026-12-27 on the user's word ("Let's do 2 and 3"), a fresh reviewer read it, findings fixed.

**General countdown.** In every raid but the Trial of the Crusader the leader selects a boss without a row and does a ready check
within 60 yd of him. `SelectedBoss` in `RaidWaitingPlaces.cpp` builds a row for him: default places toward the leader, the main
tank pulls, every step but totems (fire totems start fights early). It takes only a boss who is idle, hostile, attackable, not
passive and standing still. Every other ready check works as before.

- Enemies standing within 25 yd of him count as his company (`.company`): the bots keep the clearance from each of them. An enemy
  who walks there refuses the ready check, he may be a patrol.
- `.noCountdown` rows refuse a boss: his strategy already sets up the start (Saurfang, Putricide, Blood Princes, Sindragosa, Lich
  King, Thorim, Mimiron, Algalon, Zarithrian, Thaddius with Stalagg and Feugen, Razuvious, Twin Emperors, C'Thun), or he has no
  safe place (Gluth attacks everyone within 50 yd on his floor) or is fought from vehicles (Flame Leviathan).

**Rows with default places:** Kologarn, Onyxia, Saviana, Baltharus, Anub'Rekhan, Faerlina, Heigan (he wanders 4 yd, so the
clearance grows by that around his home). **With places of their own:**

| Boss | Places |
|---|---|
| Iron Assembly | default places, but the tank who holds Steelbreaker in the fight pulls (`.puller`) |
| Sartharion | main tank on the line to the corner he drags him to, everyone else in rows at 300 degrees, out of the boss's way |
| Maexxna | healers and ranged on their fight places |
| Four Horsemen | the two baiters, the first healer and the stack on their fight places, without sight to the boss (`.openingInSight`) |

Floor and sight to the boss were checked with `navprobe` for the default places of all eleven. In today's pulls without a
countdown all but Kologarn first run 14 to 50 yd to the raid, which costs 5 to 10 s.

Test rows in mod-dungeon-clear `feat/pull-places`: the ten of these bosses that have one (Onyxia has none), and for the general
countdown Sapphiron, Tenebron, Shadron and Vesperon.

### Malygos

Ordered by the user on 2026-12-27. Built in `EoE/Util/EoEPrePull.*`, not run in game. **No countdown**, as for the script-started
bosses in ToC: the click on the Focusing Iris puts the raid in combat, and he can not be attacked until he has landed.

- **Zero is his landing**, 1.9 to 19 s after the click. If he is aiming his beam at a portal, he finishes that first, until the
  portal vanishes 13 s after it appeared. Then he flies to 35 yd from the centre and drops: 1.9 s plus 69 ms a yard, within
  0.4 s in the 22 recorded pulls where he was in the air at the click. The recordings do not show when the portal appeared, so
  that part is unproven. `prepull.clock`
  has the error of the estimate (`engaged +x`).
- **Steps on:** stance and form, own buffs, totems (only within 10 yd of the shaman's place), care of the main tank, redirects,
  Mirror Image (not in the speed kill, which keeps it for the release), and the main tank's taunt as he lands. Until now the raid
  stood idle until he had landed, even the druid tank changed form only then, and in 25 of 66 samples of the second
  after his first hit he was on somebody who is no tank (16 pulls).
- **Steps off:** Army (his own rule keeps it for the Nexus Lords), long casts (he can not be attacked), potion (in combat it
  would be the only one of the fight). A potion before the click would leave at most 12 s of its 15 s, and nothing when he
  is still aiming his beam.
- `/rw pull 10` before the click answers that he needs no count, with the Focusing Iris named.

Test row: `eoe-malygos` as it is.

**Before the upstream PR:** only this new text has a row with translations in `data/sql/playerbots/updates/`. The other countdown
texts (`raid_prepull_*`, `toc_prepull_*`) have none, and `pblint` does not see them behind their `Text()` helper.

### Window 262

Hodir, 25 normal, 30 pulls with the countdown and the fixed totems (traces `603_*` from epoch 1798404960 on, build
`e0a6bebbe`): 30 kills, every fight began 0.0 to 0.3 s after zero (3.6 to 4.0 s before it in window 259), always on a tank.
Mean kill time 152.2 ± 1.7 s, against 157.0 s without the countdown in window 259. Nothing is left to fix.

### Window 263

2026-12-27, build `f293774de`, 25 normal, 15 pulls with the countdown each, traces from epoch 1798407651 on. Compared with the
newest older pulls without it: 20 a boss, but only 3 for the two Ruby Sanctum bosses. Kill time in seconds, deaths a pull:

| Boss | Kill time with / without | Deaths with / without |
|---|---|---|
| Anub'Rekhan | 80.8 / 102.3 (medians 80.3 / 85.8) | 0 / 0 |
| Faerlina | 87.4 / 89.3 | 0 / 0 |
| Maexxna | 81.3 / 89.9 | 0 / 0 |
| Heigan | 127.5 / 125.5 | 0.20 / 0 |
| Four Horsemen | 148.8 / 148.0 | 0 / 0 |
| Sapphiron | 167.6 / 167.8 | 0 / 0.15 |
| Sartharion | 246.5 / 238.9 | 1.00 / 0 |
| Tenebron | 16.4 / 17.9 | 0 / 0 |
| Shadron | 20.8 / 32.9 | 0 / 0 |
| Vesperon | 18.1 / 19.7 | 0 / 0 |
| Baltharus | 73.2 / 72.7 | 1.33 / 1.00 |
| Saviana | 93.0 / 95.2 | 0 / 0.67 |
| Kologarn | 137.4 / 141.7 | 0.27 / 0.10 |
| Iron Assembly | 251.5 / 249.5 | 1.67 / 1.55 |
| Malygos | 364.4 / 383.7 | 0.07 in 14 kills / 0.40 |

All kills but one Malygos pull. Every fight began within 0.4 s of zero except at the Iron Assembly. Three faults, fixed on
`raid-waiting-places`, not run in game yet:

- **Heigan and Sartharion, the tank never hits the boss.** He taunts from 22 yd and walks to his fight spot at the boss's own
  speed, so the boss trails him out of reach (3 s at Heigan, 10 to 13 s at Sartharion) and the taunt ends with no threat behind
  it. Heigan turned on an early caster in 4 of 5 pulls with a warrior tank and killed 3 of them; paladins have more ranged
  threat. Sartharion killed a warlock in pull 153, two melee in 167 and ten bots in 160, where another tank held him in between.
  Fix: `RaidWaitingBoss::tankWalkHeld` names the tank's walk that waits until the clock ends 3 s after the engage, and the
  prepull run brings him into melee reach meanwhile. Set for these two only. Sartharion's drag still has no hits after that.
- **Iron Assembly, Brundir starts it.** Every 10 s he walks to one of six points 10 yd around Steelbreaker
  (`boss_assembly_of_iron.cpp`), but the places only knew where he was when they opened. 4 of 15 fights began 3.4 to 8.5 s
  early, 5 more up to 0.3 s. Fix: `companyStops` lists the six points for the places, and `NoticedAhead` lets the tank leave
  later when a companion stands nearer to him than the boss.
- **Malygos works.** He landed within 0.4 s of zero in every pull, also in the seven where he first hung at a portal for 2 to
  13 s, and aims at a tank for 97% of the first 8 s on the ground (84% without). The wipe (instance 317) came in Phase 3: the drakes were lost between 236
  and 300 s and he was at 32% at the enrage. Why the drakes died is not looked into.

### Window 264

2026-12-28, build `a3b22a94c`, 25 normal, 75 pulls with the countdown, traces from epoch 1798456968 on, all kills. The other
columns are window 263's pulls. Kill time in seconds from the first hit, deaths a pull:

| Boss | Pulls | Kill time: 264 / 263 / without | Deaths: 264 / 263 / without |
|---|---|---|---|
| Heigan | 30 | 121.2 ± 1.6 / 127.5 ± 2.7 / 125.5 ± 1.6 | 0.03 / 0.20 / 0 |
| Sartharion | 30 | 237.9 ± 1.7 / 246.5 ± 7.1 / 238.9 ± 1.4 | 0.27 / 1.00 / 0 |
| Iron Assembly | 15 | 253.6 ± 4.4 / 251.5 ± 3.0 / 249.5 ± 3.7 | 1.87 / 1.67 / 1.55 |

- **Iron Assembly is fixed:** all 15 fights began 0.0 to 0.2 s after zero, on a tank.
- **Heigan is fixed but for one pull:** he took a mage at 3.7 s in 1 of 10 pulls with a warrior tank (`533_90`, one death), 0 of 20
  with a paladin.
- **Sartharion still leaves the tank, later than before.** Two causes, both missed by the check that stopped at 9 s:
  - The warrior now has threat for the first 3 s, then none until the dragon is back in reach at about 12 s. The damage dealers
    are free from 3.3 s on (20,000 threat) and pass him in between: in 7 of 10 pulls he went for one at 8 to 13 s, which killed a
    rogue in 94 and 116. The 90% brake came too late, since poison, swings and spells in flight go on. In 104 a warlock's early
    cast took him at 3.1 s.
  - The death knight off-tank runs in with the countdown and casts Icy Touch and Plague Strike at him in 7 of 20 pulls (never
    without it). In 92 and 113, as in 167 and 160 of window 263, he passed the paladin, and the 6 s breath hit the melee.
- **Fix, on `raid-waiting-places`, not run in game:** `DragHolds` (`SartharionTargets.cpp`) uses the pull hold until the drag is
  done, at most 20 s: off-tanks leave him alone, and a damage dealer stops at 50% of the tank's threat while the tank is out of
  his reach.
- Look at in the next pulls: aims at damage dealers up to 20 s, off-tank spells on him before `sartharion.dragdone`, and the raid's
  damage by 10 and 30 s (0.53M and 2.22M now).

### Window 266

2026-12-28, build `cc967baf5` (merge `c864ec60e`), Sartharion 25 normal, 30 pulls with the countdown, traces from epoch
1798463412 on, all kills. Rosters with a paladin and with a warrior as main tank behave differently:

| Main tank | Pulls | Kill time: 266 / 264 / without | On a damage dealer at 1.5 to 20 s: 266 / 264 / without |
|---|---|---|---|
| Paladin | 20 | 235.5 ± 1.2 / 234.1 ± 1.5 / 239.6 ± 1.6 (14 pulls) | 0 / 0 of 20 / 3 of 14 |
| Warrior | 10 | 246.8 ± 4.3 / 245.4 ± 2.8 / 237.2 ± 2.8 (6 pulls) | 3 / 6 / 0 |

- **The off-tanks leave him alone now:** no spell on him before the drag is done, no turn to another tank.
- **The warrior still loses him.** In 89 and 99 he went for the frost mage at 6.7 s, and the breath killed 4 and 5 ranged. The
  mage's Deep Freeze (71757, about 35k to 45k at once) took him from under 50% to over 130% in one hit. In 77 a warlock had him
  for 0.3 s at 14.0 s, nobody died. Only the warrior's rosters have a frost mage.
- **The warrior has too little threat:** about 30k during the walk, a paladin 40k to 100k (from the damage at which the 50% hold
  starts). In his 3 s next to the dragon he casts Heroic Throw, then Demoralizing Shout and Thunder Clap, never Shield Slam. His
  raids then sit on the brake: 1.83M damage by 30 s, 2.27M without the countdown.
- **Fix, in `Custom` (`5011a0c7c`), run in window 273:** while the drag is open (`PullDragOpen`) the main tank casts neither
  Demoralizing Shout nor Thunder Clap, so Shield Slam comes first, and frost mages keep Deep Freeze.
- Look at in the next pulls: Shield Slam in the first 3 s, the warrior raids' damage by 30 s and their kill time. Heigan's one
  lost mage in window 264 has the same cause (Thunder Clap first, Shield Slam at 3.8 s), not changed there.

### Window 273

2026-12-28, build `bdce08680` (merge `5011a0c7c`), Sartharion 25 normal, 30 pulls with the countdown and a warrior main tank (os2,
5, 8, 11, 14, 17, 20, 23, 26, 29), traces from epoch 1798482322 on, all kills. Warrior main tanks only, also in the older columns:

| | 273 | 266 | 264 | without |
|---|---|---|---|---|
| Pulls | 30 | 10 | 10 | 6 |
| Kill time, s | 239.6 ± 1.1 | 246.8 ± 4.3 | 245.4 ± 2.8 | 237.2 ± 2.8 |
| Deaths in the first 25 s | 0 | 9 | 3 | 0 |
| Pulls where his breath hit another than the tank by 25 s | 0 | 2 | 0 | 0 |
| Pulls with him on a damage dealer at 1.5 to 20 s | 5 | 3 | 6 | 0 |
| Raid damage by 30 s | 1.94M | 1.83M | 1.97M | 2.27M |

- **The harm is gone.** Nobody died early, and the kill time is the same as without the countdown within the error. The three
  deaths of the round (30, 70 and 77 s) are melee hits of Tenebron and Shadron.
- **Deep Freeze waits:** first cast at 15.5 s or later in all 30, the drag is done at 15.4 s.
- **He still turns to a dealer in 5 of 30:** four for 0.2 to 0.5 s at a time (warlocks at 3.0 and 9.5 to 11.8 s, a mage at
  14.4 s), one for 1.7 s at 14.8 s (warlock, 65). No breath came in those moments.
- **Shield Slam did not come first as expected:** by 3.2 s in 2 of 30. The warrior now casts Heroic Throw and Devastate there,
  before it was Heroic Throw and Demoralizing Shout.
- **Open, not a failure: the first Tail Lash (about 11 s) hits 18 to 20 bots since window 264, 5 without the countdown**, with
  either tank class: about 2,500 damage and a 2 s stun. He is still on the way to the corner then, since the tank stands 3 s
  first (window 263, without that wait: 3 hits, but he left the tank). No deaths from it in 90 pulls.

### Saurfang, the Lich King, Mimiron

Ordered by the user on 2026-12-29. Built on `raid-waiting-places` (`b9e71c51d`, `9faa78638), checks passed, a fresh
reviewer's findings fixed, not merged, not run in game. No countdown: the raid's own row (`.scriptZeroMs`, `.scriptJob` in `RaidWaitingBoss`) gives the
moment the script starts the fight, and the steps run toward it as at Malygos. `prepull.clock` has the error of the estimate.

| Boss | Zero | Steps off |
|---|---|---|
| Saurfang | event NPC at his first step + 15.6 s (Horde 66.2 s), the clock his Army already used | Army (his own rule casts it), totems of a shaman not yet on his place |
| Lich King | he stands up for Tirion + 55.2 s (`LkState::introMs`) | Army (held in phase one, it keeps Shamblings off the free tank), totems (own rule) |
| Mimiron | fight begins + 8.1 s, with the button 13.3 s | Army, totems, potion (the raid is in combat already, it would be the only one) |

- A script's clock starts at most 30 s before zero, so the long speeches still leave time for food and healthstones.
- **Long casts** are off at all three: nobody can be attacked before zero.
- **Mimiron's main tank runs to the MK II before it wakes** (`.waitsAtBoss`) and taunts at zero. With the button he leaves the
  pocket only after the first fire seeds, so the user call on the pocket stays.
- Today, newest 30 recordings each: the MK II first goes for somebody who is no tank in 27 of 30 (awake at 13.2 to 13.3 s, on a
  tank at a median 19.4 s), the Lich King in 2 of 30, Saurfang in none. Raid damage by 15 s: Saurfang 3.8M, Lich King 3.1M.
- Look at in test pulls: the clock's error, the MK II's first victims, the main tank and the first seeds, a second potion later
  in the fight at Saurfang and the Lich King, damage by 15 s, kill time.
- Next: the user's word on the merge and the test pulls. `Custom` has moved on in all three folders, so
  run `pb-check` on the merged tree.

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
- **Waiting places:** nobody but the tank draws the boss before zero, every bot stands in place before the count, and the raid
  walks less in the first 10 s than on the same boss without them.
- **Harm, which fails a step:** the boss hits a damage dealer first more often, a fight starts before zero, or fewer raids
  kill the boss.

**Window 256** (2026-12-27, build `7c35375cf`, traces `631_*` from epoch 1798393696 on): 120 pulls of Lord Marrowgar and
Blood-Queen, 25-man, all kills. All 60 counted fights began 0.0 to 0.3 s after zero, every bot stood in its place, no count was
forced. Each cell is with / without the countdown:

| | Pulls | Kill time from the first hit | Deaths per pull | Raid damage by 10 s |
|---|---|---|---|---|
| Blood-Queen, normal | 13 / 17 | 310.5 ± 1.1 / 311.5 ± 1.4 s | 0.00 / 0.12 | 0.78M / 0.33M |
| Blood-Queen, heroic | 17 / 13 | 278.0 ± 1.1 / 279.1 ± 1.4 s | 0.24 / 0.08 | 1.06M / 0.45M |
| Marrowgar, normal | 14 / 16 | 156.7 ± 1.5 / 157.7 ± 1.4 s | 0.79 / 0.00 | 0.99M / 0.80M |
| Marrowgar, heroic | 16 / 14 | 155.3 ± 2.1 / 157.2 ± 1.5 s | 1.69 / 0.79 | 1.43M / 1.12M |

- **Marrowgar: the countdown did harm.** 31 players died in the first 25 s of 30 counted pulls, 1 in the 30 others, nearly all to
  Bone Slice (70814) from 10 s on. The tank walked on after the taunt. He follows a victim that moves until it stands still
  (`ChaseMovementGenerator`), so he went a median 18 yd off his spot, and the tank led him back through the inner group as Bone
  Slice began. In the one pull where he stopped after 1.2 yd (`631_288`) the tank was on its spot after 2.5 s. Fix `d78ef29fb`,
  not run in game: the main tank stands still after a counted taunt until he stands, for at most 3 s.
- **Blood-Queen works:** she comes 13 yd instead of 27 yd, the tank is on its spot after 3.5 s instead of 7 to 8 s, the first
  Blood Mirror link was on the mirror tank in 30 of 30 and the first bite on the planned vampire in 27 of 30 (25 of 30 without).
- **But she turned from the tank as the 3 s taunt ended** in 7 of 30 counted pulls, in 0 of the 30 others: 3 times for one moment
  to a warlock, 4 times at 3.7 to 4.0 s to a hunter, for up to 2.8 s, which killed two in `631_124`. The tank had no threat of its
  own yet (a paladin's first threat cast came after 3.7 s). Fix `c785cddd3`, not run in game, in the shared part and so at every
  counted boss: the tank casts Avenger's Shield, Heroic Throw, Faerie Fire or Icy Touch at him within 2.5 s of the engage.
- Look at in the next pulls: how far Marrowgar walks, who dies in his first 25 s, and whether she still leaves the tank at 3 to 4 s.

**Window 259** (2026-12-27, build `0e72df4a2`, traces from epoch 1798399560 to 1798402200): 210 pulls at 25, all kills, every bot
in its place. 105 counted, every second raid. Each cell is with / without the countdown:

| | Kill time from the first hit | 75% reached at | Deaths per pull | Raid damage by 10 s | Tank on its spot after |
|---|---|---|---|---|---|
| Marrowgar, heroic | 150.0 ± 1.6 / 159.8 ± 2.6 s | 31.4 / 38.1 s | 0.27 / 0.20 | 1.53M / 1.01M | 3.8 / 11.7 s |
| Blood-Queen, heroic | 277.3 ± 0.9 / 278.8 ± 0.9 s | 76.2 / 80.9 s | 0.07 / 0.06 | 1.10M / 0.45M | 3.7 / 7.1 s |
| Ignis | 152.8 ± 0.7 / 159.4 ± 0.9 s | 35.0 / 39.0 s | 0.00 / 0.00 | 1.17M / 0.91M | 12.4 / 22.5 s |
| Loatheb | 171.0 ± 0.8 / 173.2 ± 1.6 s | 51.1 / 53.0 s | 0.07 / 0.13 | 0.81M / 0.56M | 3.4 / 5.6 s |
| Rotface, normal | 229.6 ± 1.9 / 235.9 ± 1.9 s | 51.2 / 54.6 s | 0.88 / 0.64 | 1.53M / 0.92M | 2.7 / 5.2 s |
| Rotface, heroic | 214.8 ± 2.0 / 215.5 ± 1.4 s | 47.9 / 49.9 s | 0.80 / 0.53 | 2.01M / 1.22M | 2.9 / 9.2 s |
| Hodir | 149.5 ± 2.3 / 157.0 ± 2.4 s | 44.0 / 47.2 s | 0.40 / 0.60 | 0.78M / 0.46M | 1.3 / 10.3 s |

- **Both changes from window 256 work.** Marrowgar goes 2.5 yd in all 15 counted pulls (18 yd before), and nobody died in the
  first 25 s. Blood-Queen left the tank in 1 of 14 counted pulls, for one snapshot at 3.0 s (7 of 30 before). Every counted tank
  cast its threat spell, 0.0 to 1.1 s after zero at every boss but Hodir.
- **Ignis stays on the tank** in all 15 (without the countdown others took him in 8 of 15), and **Rotface** too (12 of 29).
- Rotface's extra deaths are not the start's: none in the first 25 s, the same causes in both halves (Little and Big Ooze from
  31 s on), and the difference is within chance.
- **Hodir began 3.6 to 4.0 s before zero in all 15 counted pulls.** He attacks whoever damages an ice block (32938) while he waits
  (`npc_ulduar_flash_freeze::DamageTaken`), and in 12 of 15 his first victim was the enhancement shaman's fire totem, placed 2 s
  earlier; in the other 3 the tank had already taunted. So the raid lost its potions and early casts. Fix: totems off at Hodir,
  not run in game. Army and Mirror Image stay: ghouls and images are `REACT_DEFENSIVE`.
- One of 15 Loatheb pulls began 0.6 s early, on the tank.
- Look at in the next Hodir pulls: does he wait for zero now.

## Risks

- Threat: early casts and pets hit before the tank has a lead. The taunt holds the boss 3 s, and round 1 keeps the wait.
- After a wipe Army (10 min) is often not ready. The step is skipped, nobody waits.
- Traces open at the engage, so notes from before it may be missing. Check this in step 4 and restate them at the engage, as
  the `toc.stage` note does.

## Needs the user's word when it comes up

- The waiting places of every boss outside the "stands still" row, before they are built.
- A branch and worktree in mod-dungeon-clear for the start option.
- Merge into `Custom`, server rebuild and restart, each test window: the raid test loop uses the same server.
- The upstream PR. The shared core and the general mode need `RaidInstanceState` from #2876 carried along, and a tick that
  upstream has, since `Strategy::OnTick` is not there. The potion step waits for #3175 and #3176, the ToC part for #3064.
