# Anub'arak

Raid-wide facts and the code layout: [README.md](README.md). Mechanics: `boss_anubarak_trial.cpp`;
tactics: Warcraft Tavern `anubarak-master-strategy-guide-toc-25/`.

## The room and the pull

- **Floor**: open ground about 60 yd round (745, 135), z 142.1-142.6, navprobe-clean at 20, 35 and
  50 yd from it, and at 30-45 yd with the bot filter (`--nav 0x09`). A bot floor check
  (`ValidateFloorPoint`) refuses a point it moves over 1.5 yd. The corridor runs west to the
  **Web Door** (GO 195485, 661.6, 144.7, 83 yd from the centre), which closes at the engage: anyone
  west of it is locked out.
- **Landing**: the Lich King's floor break (stage 8 → 9) knocks every player up (68193) and drops
  the raid under the arena, where the mesh is a flat 137.3 over terrain at 125-135, likely water.
  navprobe models no liquid and paths from there to the door come back `INCOMPLETE`, yet in the
  2026-10-16 25N kill every bot stood in the pit at the pull. Anyone who never landed is still up
  near z 395.
- **Pre-pull**: he waits at (785.9, 133.4). The floor break submerges him (65981), unselectable and
  immune to all, until a player sends areatrigger 5475 (`SmartTrigger`, Do Action 3): he emerges,
  speaks and turns attackable 7 s later; `detection_range` 20. 5475 is a box on map 649, x
  661.7-826.7, y 57.1-207.1, z 135-165: the chamber east of the Web Door, every staging stand and the
  DC drop inside, the pit under the arena outside. Only a client sends `CMSG_AREATRIGGER`, the core
  never scans for it, so a bot-only raid would leave him down: `anubarak chamber trigger due` sends it
  for a bot inside the box. A respawn after a wipe skips the intro and stands attackable. His engage
  sets `IsEncounterInProgress()`, and his combat marks the pull. Eleven Skittering Scarabs (35763)
  wander the chamber, submerging and emerging, from a player within 60 yd; the engage despawns them
  for the lockout. No sweep reads them.

## Timeline

Engage: Berserk at 10 min. Freezing Slash on the victim at 21-28 s, then every 21-28 s (3 s stun).
Penetrating Cold at 17-30 s, then every 18-26 s (18-21 while submerged: it runs through phase 2).
Burrowers at 11 s, then every 45 s; heroic Shadow Strike at 30 s, then every 30.5 s ([Adds](#adds)).
**Submerge 80 s after the engage, 74.5 s after each emerge** (a 2 s cast, unselectable from its
start); the guide's 105 s is wrong here. After an emerge: burrowers at 5 s, Freezing Slash at 6-18 s,
Shadow Strike at 35 s.

**Phase 2**, 66.3 s unselectable, stunned. 3.2 s in he clears his debuffs, summons the spike at him
and puts Summon Scarab (66339, 50 s) on all four burrows, each rolling 24% on its 4 s ticks: about 12
scarabs, the last by 54 s, before the emerge. At 64.7 s he **teleports to the spike** (66170) and
despawns it; 1.6 s later he is selectable again, stunned 1 s.

**Phase 3**: the first surfaced `UpdateAI` below 30% health casts Leeching Swarm once (1.5 s) and
stops submerging. Burrowers stop in normal only; heroic keeps them coming on phase 1's 45 s timer
(5:37.5, 6:22.5, 7:07.5 …), so each wave has until the next lands to die. On the test pools
([Test runs](#test-runs)) phase 3 began a median 5:47 / 5:44 / 5:41 (A / B / C; a third submerge
falls at 6:02) and its waves landed +38, +83, +128 and +173 s in, him at 29, 19.7, 13.7 and 7.6%;
22% fell at +47 s, kills came at +133.

**He never resets threat.** Nothing in the script touches his threat list, so he surfaces wherever the
spike was and walks to his top threat, normally the main tank. The random pick on emerge people
remember is the spike's, which re-rolls its own threat. Taunts on him diminish: `flags_extra`
0x80000 ([lessons](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)).

**How he follows a tank** (`ChaseMovementGenerator`): combat reach 15 (core DB update
`2026_11_06_01`, 10 before), run 1.3 (9.1 yd/s against a player's 7). He starts once his victim is 3D
farther than both reaches plus `CONTACT_DISTANCE`, 17.0 yd from a player, and heads for a point about
2 yd past a moving victim, so a long walk lands him on the tank. Once the tank stops he stops at his
next 400 ms recheck, wherever he is: a tank stopping just past 17 yd moves him 0-3.6 yd. In the
2026-10-16 kill, at reach 10, he started at 11.6-12.2 yd and stopped 0.2-0.4 s after the tank.

## Spells

| Spell | Ids 10N/25N/10H/25H | Facts |
|---|---|---|
| Freezing Slash | 66012 | instant, physical and frost, a hit plus a 3 s stun on his victim; 0.8-7.2k on the 2026-10-16 25N tanks |
| Penetrating Cold | 66013/67700/68509/68510 | 2/5/2/5 random players within 100 yd, 18 s, 3500 (normal) / 6000 (heroic) frost every 3 s; no splash, so no spread |
| Leeching Swarm | 66118/67630/68646/68647 | enemy area aura: 10/10/20/30% of current health a second, minimum 250, heals him by what lands; about 20% resisted under Aspect of the Wild |
| Permafrost | 66193/67855/67856/67857 | 6 yd, 15 min, slows 30/30/80/80% |
| Impale (spike) | 65919/67858/67859/67860 | 6 yd cone off the spike, physical, 14.1-15.9k normal, 17.7-19.8k heroic |
| Shadow Strike | 66134 | heroic burrower, 8 s cast halved per other burrower within 12 yd, interruptible (`SpellInfoCorrections`), 40000 shadow |
| Submerge | 65981 | no row; stun, transform, untrackable |
| Pursued by Anub'arak | 67574 | no row; on the spike's target |
| Frost Sphere | 67539 | no row; on a flying sphere |

**Leeching Swarm** is an enemy area aura (effect 129) and `UnitAura::FillTargetMap` never applies one
to its owner: the players carry it, he never does.

## Frost Spheres and Permafrost

Six slots (AnubLocs 4-9, `ANUBARAK_SPHERE_HOMES` 0-5: (779.8, 150.7), (736.0, 113.4), (712.6,
161.0), (701.4, 126.5), (747.9, 155.1), (769.6, 121.1), z 158.0-158.4) summoned at the engage, each
drifting within 20 yd. A flying sphere carries 67539. Damage that would kill it sets
`UNIT_FLAG_NOT_SELECTABLE`, removes every aura and drops it with `MoveFall` (about 1.3 s from z 158);
landed, it casts Permafrost and the Permafrost model (66185, a transform to 24648's display 16946). A
dynobject aura skips its caster (`Unit::_IsValidAttackTarget` refuses self), so **no sphere ever
carries Permafrost**: a flying one has 67539 and is selectable (`IsFrostSphereFlying`), a falling one
is unselectable with neither 67539 nor 66185 (`IsFrostSphereFalling`), a patch has 66185 and no
67539 (`IsPermafrostPatch`). Spike Fail keeps the model until its despawn.

- **Normal respawns, heroic never.** Every 4 s, from a random slot on, the first slot whose sphere
  is still alive without 67539 (falling or a patch) gets a new flying sphere; the old one stays. A slot whose patch the
  spike uses before that tick reaches it stays empty for the pull, so normal runs down too, only
  slower. Heroic has six for the whole pull.
- **Permafrost hits everything hostile to faction 1925**: players, burrowers, scarabs. He is immune
  (`ApplySpellImmune`); the spike is not selectable, so the AoE searcher skips it. `AvoidAoeAction`
  never flees it: `area debuff` only reads periodic and dummy auras.
- Spheres run `NullCreatureAI` and stay out of combat, so out of `attackers`, until something hits
  one: only AoE or an explicit attack pops a sphere.
- **An untouched sphere is no valid target.** Spheres are critters (creature type 8), and
  `AttackersValue::IsPossibleTarget` refuses a critter out of combat, so `invalid target` → `drop
  target` clears one 0.2 s after `Attack()` and drops the bot to the non-combat engine. In the
  2026-10-16 kill sphere duty landed no shot; every patch came from Starfall (53190/53195) or from
  spells on spheres Starfall had already put in combat. Once in combat a sphere is anyone's target:
  mages' generic `polymorph` (relevance 30) sheeped spheres six times.

## Pursuing Spike (34660)

Named "Anub'arak", rank 3 and `CREATURE_TYPE_FLAG_BOSS_MOB` (so `isWorldBoss()`),
`UNIT_FLAG_NOT_SELECTABLE`, zeroes all damage. It resets its own threat and marks a random player
(67574). A reader keys the boss on entry 34564, never on name or boss flag.

- **Start**: each pursuit, first or after a fail, casts its target search (67470) and 65920 with the
  spike standing still, then marks 1.6 s later. A target lost mid-pursuit is re-marked at once.
- **Speed** 3.5 yd/s, 6.1 from 7 s, 11.4 from 14 s after the search, so 5.4 and 12.4 s after the mark
  (`speed_run` 0.5 with +75%, then +225%). A player at 7 yd/s gains about 25 yd by the third step,
  then loses it in 6. The steps are auras: 65920 and 65922 last 7 s and the next goes out as each
  ends, 65923 stays, so the time to the next step is the running aura's duration. A fail strips them
  all, not its trail (65921).
- **Pure pursuit**: it heads straight at its target's position each moment. Replayed from the
  kiter's real path over six 25H pulls (2026-10-26), its position 6 s on is within 0.3 yd median,
  0.9 p90, its closest pass by a patch 0.4 p90; a straight lane to where the kiter will be is 6.5 /
  19.7 and 10.4. A kiter faster than it (Nitro, about 17.5 yd/s) running an arc has it cut the chord.
- **Each tick** (1.5 / 0.8 / 0.4 s by speed stage) it tests for an alive sphere within 8 yd, 3D plus
  both sizes (spike 1.5, patch 2.0: display 16946's combat reach 2 at the sphere's scale 1, falling
  sphere 1.0): **11.5 yd round a patch, 10.5 round a falling sphere**. One found: Spike Fail (66181)
  strips the sphere's auras but the model and despawns it 1.5 s later, the mark comes off, and it stands
  where it failed through a 4 s idle and the 1.6 s start, then marks a new random player at base speed
  (before core `b4cbbfb59` its chase spline carried it on 8.6-16.9 yd through the idle). None: it casts Impale. So a patch is single-use, a falling sphere counts too, the test
  precedes Impale on the same tick, and any patch the spike merely passes is spent.
- **Submerging next to a patch spends it.** The spike is summoned on him and stands 3.2 s (1.6 s, then
  the start); it first tests 1.5 s after the search, still on his spot, and next 1.4 s after the mark,
  about 5 yd on, so a patch within 16.75 yd of where he submerges goes before the chase. The guide
  drags him away from the centre 15 s before the submerge.
- **Safe stand**: with the patch on the line between the spike and its target, the fail fires 11.5
  yd out, before Impale's 6 + 1.5 yd can reach the target, whatever the target's distance from the
  patch. That is the guide's "sit outside the frost patch". Walking into the patch instead costs the
  80% heroic slow.
- A target that dies, goes fully immune (Divine Shield 642, Ice Block 45438), feigns death or
  stealths (Vanish) is replaced from the spike's spot at the current speed (`SelectNewTarget(true)`
  keeps the speed auras). Hand of Protection keeps the mark, a still target included (core
  `102c26d97`, 2026-10-05).
- **Immunities**: Impale is physical (school 1), so Hand of Protection (1022/5599/10278, 30 yd)
  voids it. Forbearance (25771) bars a second one within 2 min. Feign Death (5384) drops on movement:
  cast mid run it lands and goes in the same ms.
- **Hand of Freedom** (1044, snare and root immunity) strips Permafrost's slow (mechanic 11) and
  keeps it off 6 s; in the traces every one on a carrier removed it the same ms. A paladin's Hands on
  one target replace each other (`SPELL_SPECIFIC_HAND`, per caster).
- **Cadence**: while patches lasted, the 2026-10-16 25N kites started 5.4-5.6 s apart, so one
  phase 2 asks about ten patches.

## Adds

- **Nerubian Burrower** (34607): 1/2/2/4 a wave from the four burrow points (AnubLocs 0-3). Each comes up
  stunned 1 s (Emerge 65982), attacks its nearest player and zones in. Combat reach 3 (display 29325's
  `creature_model_info`): it chases to 5.0 yd of a player and swings from up to 5.83, 2.66 more while both run.
  **From 1.6 s after spawn or emerge, checked every 1.6 s, one below 80% health without Permafrost casts
  Submerge (67322, 2 s), broken by moving or a stun, never a kick ([Submerge duty](#shadow-strike-and-submerge)), then, unselectable, Submerge Burrower (68394, 2 s), which full heals it; 31 s
  later it comes back where it went down**, in every difficulty, not only heroic, on its top threat: held 10 s
  or more before, its tank (33 of 37, windows 95-97), less, a non-tank (8 of 12). It carries Permafrost to about
  9.4 yd of a centre (6 + its 3 + 0.4): 152 casts that went under in window 97's phase 3s began a median 13.6 yd
  off one, 10% under 9.8. **Spider Frenzy doubles a burrower's attack speed once per other burrower within 12
  yd**: one's landed hits on a tank came a median 2.42, 1.27, 0.65 and 0.32 s apart with 0, 1, 2 and 3 near
  (window 66, 30 25H pulls; window 65 alike), so three on one tank swing 3 times as often as a held pair, four 8
  times, and a pair within 12 yd of the other side's 2 to 4 times. Expose Weakness stacks +25% physical damage
  taken on its victim (9 stacks, 10 s). Immune to fear, root, polymorph and the like (`CreatureImmunitiesId`
  -207), not to interrupt or stun; it lists silence, yet Silencing Shot ended all 87 Shadow Strikes it hit in
  windows 87 to 90. Heroic Shadow Strike: he forces it (66379) on every selectable burrower past its first 8 s
  (Recently Awakened 66311), on his timer ([Timeline](#timeline)); each one not casting casts it on one random
  unit (66135 has no target condition) and on hit teleports behind the target and attacks it. Spider Frenzy
  halves the 8 s cast per other burrower within 12 yd, so a held pair casts in 4 s: 316 of window 70's 370 casts
  before phase 3 took 4 s, 42 took 8 s, phase 3's clusters down to 0.25 s.
- **Swarm Scarab** (34605): adds 20000 threat on a random player, so neither threat nor redirect
  holds one. Acid-Drenched Mandibles (25H 67863) stacks a nature DoT, 1,800 a stack every 3 s, 60 s,
  refreshed by each hit, up to 40, no dispel; the scarab's melee itself does nothing; his death or a
  wipe clears it (Reset Cleanup 66508). Determination on a quarter of them, once, at 1-50 s: full
  heal, +100% speed, immune to most crowd control.
  Phase 2's are 600 s summons (66340), living a median 12-17 s, 3-4 a submerge 20-60 s past the
  emerge in the 2026-10-26 late wipes, where the main tank, their pickup, came up with 7-13 stacks
  and died to them plus his melee (58-123k Mandibles in his last 20 s) in every one.

## How the bots play it

What each node does is read off `AnubarakDefinition.cpp` (trigger, relevance, action) and the job it calls in
`Jobs/`. This section holds what the code can't show: why, what was decided, what was tried and dropped. A figure
in the code that looks arbitrary was measured; replay or pull before changing it.

Pure functions with native tests, so change them there first: the kite planner and its pursuit model
(`AnubarakKitePlanner.h`, `AnubarakPursuit.h`), the sends (`AnubarakSendPlanner.h`), `PairSpots`, `RelayPosts`,
`DragPreSteps`, `DragDetours`, `SideHoldDirs`, `NearHoldsOf`, `BackUpKeepsFront`, `EscortPosts`, `BoostLeadS`.

### Reads and gates

- **Every node waits for the pull** (`AnubarakEngaged`), but the chamber trigger and the warlock's circle: the
  stage gate opens at the floor break and he can turn attackable before anyone engages, so a stage-gated node has
  the main tank pull on sight.
- **Resolve him through guid slot 11 and the spike by a grid search**, never through
  `possible targets`: they drop `UNIT_FLAG_NOT_SELECTABLE`, and both carry it in phase 2. Through them the submerged
  phase never read true.
- Spheres, spike, burrowers and scarabs come from one sweep the tick takes per instance per ms, from him, so a bot
  that never landed can't blank it; a sweep over 1 s old reads as none. `StateOf` can go null that way between two
  calls in one function, so test the pointer you use. NPC entries are the base entry on every difficulty.
- `IsTank` can read false for a tick, so side tanks and jobs are **latched per pull**: a re-read index swaps sides.
- Every taunt first checks `CanCastSpell` and range: `CastSpell` selects and faces the target before failing, so a
  taunt on cooldown would do that every tick.
- The mark blocks every row built with `Hold` but the sphere shot (`VetoMarkedWalk`), so a tank row that must run on
  the kiter needs another maker.
- No two nodes share a relevance: a tie falls to insertion order.
- A walk must be one latched decision. Every pair of nodes here that both walk a bot has a hold multiplier on one of
  them (`... hold`, `... guard`); add one with any new walk, by the action's reported name (`tree of life`, not
  `tree form`).
- A blanket `MovementAction` veto also zeroes `AttackAction` and kills targeting
  ([action-selection.md](../../engine/action-selection.md)): the kite veto keeps attack actions.
- Emerge: the pickup tank taunts only off another non-tank. He keeps his threat and a taunt hands back to top threat
  after 3 s, so one on every emerge only spends the cooldown.
- No landing or regroup node: every bot landed in the pit in the 2026-10-16 kill.

### Relevance order, where it matters

- Kiter immunity, Hand of Freedom, the kite, the Hand on the kiter and the dodge outrank everything.
- **Tank rescue** (Lay on Hands, Pain Suppression, Guardian Spirit) goes over the class nodes: `protect party
  member` waits for a tank at 10%. No Hand of Sacrifice: the swarm holds the paladin at 5-20% and it killed the
  caster 4 of 4 times.
- **Lust** goes over the stand walks and swarm heals, on the bot itself: the class trigger wants the boss selected,
  and it once went 18 s late.
- **Bear form** goes over the hold walk, which outranks the class form node. **Dropping Cat Form after a kite**
  goes ahead of the battle res and every heal that won't cast from it.
- **Innervate** goes over the class `cat form`: below it a cat shifted back before every cast and never cast it.
- **Burrower lead** goes over the target pick: a side tank taunts only within 30 yd.
- The melee burrower stand goes under the target pick, so a new focus is taken before the walk to the old one's stand.
- The healer stand's row is above urgent heals (60.45 over 42), so its walk stops while a tank is under 50% (Tree
  walked 7 s through a crash).

### Tank jobs

- **Sides**: the first two living tanks after the main tank, bots before humans, so a human takes only a side no bot
  can. A dead one is remembered for the battle res.
- **In heroic the class picks the jobs** (user call: the bear takes the most burrower damage, 6.1k a contact second
  against warrior 5.1k, blood DK 4.5k, paladin 3.5k). Bots rank paladin, death knight, warrior, druid; the third has
  him. A flagged human tank keeps him; the flag on a bot decides nothing.
- **A human side tank's side is the patch he stands at**, since no bot can tell him one. Never swap between two
  humans; walking past must not swap.
- **Pickup tank**: the main tank while alive, else the side tank he is on (no bot taunts him back off a human), else
  the first bot side tank.
- **Heroic phase 2 stand-in** (user call): with exactly one side tank dead or marked the main tank holds that side,
  since four burrowers in one frenzy swing 8 times a held pair. Normal doesn't: its main tank picks up scarabs then
  and a wave has one burrower a side.
- `anubarak taunt guard` includes Righteous Defense: the paladin's `lose aggro` taunt traded him with the human tank 7
  and 15 times a phase 1. `tank snare taunt guard` blocks the warrior's snare-target taunts, which took him off a
  warlock onto a side tank under burrowers.
- Righteous Defense is also reserved from the class chain on side tanks: off the main tank it took him twice.
- No tank casts Hand of Sacrifice all fight, nobody casts it in phase 3, and the class Hand of Protection is blocked
  for the kiter's sake. No ghouls: Army of the Dead taunted burrowers off the patches.

### Tank patches and grips

- **Two patches, 24 yd apart, the boss on the midpoint** (guide: "perfectly in-between two frost patches"). 24 keeps
  each side's burrowers past Spider Frenzy's 12 yd and lets the spike's restart after a fail on one clear the other.
- **Heroic uses the east pair** (user call) so the other four spheres are left for the kites. Pre-pull stands are
  stepped out of his 23 yd aggro: walking onto the pickup point pulled him before the player did.
- **Heroic refills follow the spheres left**, since heroic never respawns one; normal keeps the fixed spots.
- **Until one patch has landed he is held where he was picked up**: a room-centre fallback dragged him twice. With one
  down he goes to the anchor all the same, or he stands 14-31 yd off the burrowers.
- **A gripped sphere's patch is the side's it was gripped for, wherever it lands**: gripped spheres drift back, and by
  position 3 of 5 north patches latched south.
- A sphere within 12 yd of a side's spot is shot first; gripping first, one side took the other's sphere.
- **The grip is recorded at the cast, never by re-reading the duty**: a recompute sees Death Grip on cooldown and
  drops the DK, and a landed sphere had nobody to kill it. Judge a landing against the spot at the cast, not the DK's
  live position.
- **The other side's patch-to-be counts as its patch** (a gripped or falling sphere): cast against the empty spot, two
  grips landed 18-20 yd off the other patch, never latched, and a side stood bare 35 s.
- **No side waits on a cooldown**: with no DK ready it shoots. A failed grip fails for its side only; a pull-wide fail
  left sides bare 114 s.
- **A far grip and its relay** exist because the last spheres hover 44-70 yd off and one grip gains 0-24 yd. Until the
  last link lands nobody hits the sphere.
- **A grip can pull nothing**: Death Grip 49576 can miss (11 of 121). A sphere not 3 yd nearer 0.6 s after the cast
  took no pull; a relay link's miss lets the landing before it stand.
- Death Grip is kept off the DK rotation while a grip is owed, and off a side tank's all pull: it yanked a burrower
  that had just been taunted.
- **Shooting** latches its sphere: re-picked by distance, two shooters split and both spheres landed past the latch.

### Leading him

- **The main tank never stands in Permafrost**: slowed 80%, a submerge leg crawled at 0.9 yd/s.
- **The drag is one latched leg, planned on a still boss.** He starts past 17 yd and stops at a 400 ms recheck, so
  re-planning every tick overshot and turned him back (17 legs and 9 reversals in one phase 1). `isMoving` can miss a
  short step, so still also means drifted under 0.3 yd. The tank backs up, keeping its front to him.
- The action returns true only on the tick it issues the walk, so threat abilities get the ticks between. While a leg
  is in flight every other walk is blocked: he stops wherever the tank stops.
- Only `HoldAnubarak` may call `DragPoints` (it times the stall) and `NextDragLeg` (it latches); everything else
  reads `IsAnubarakDragInFlight`.
- The line between the patches is all Permafrost, so off the anchor the hold tries detour points round it. **On the
  anchor only the anchor is offered**: with the detours offered there too he was sent 14-26 yd off and back all phase,
  in 8 of the 11 pulls that came to a third submerge against 7 of the other 177.
- **The submerge spot** keeps him off every patch (a submerge next to a patch spends it, [spike](#pursuing-spike-34660))
  and 25+ yd off the raid point. **Heroic drags him farther** (user calls), searched from 40 s left but left as late as
  the walk allows, 3 s spare for a Freezing Slash stun (user call): leaving at 40 s he went down 68-70 yd off the
  gather with the side tanks out of heals.
- **The push** (user call): phase 3 starts only while he is up, so ending a phase 1 just above 30% costs a whole
  submerge cycle. Latched, every DPS bot takes him; the submerge drag waits while the push still gets there, read live,
  since dragging into phase 3 walked him 19-32 yd off the anchor.

### Threat

- **DPS hold off him from 90% of the tank's threat until under 80%**, off his threat list, never the `threat` AI value:
  that is a uint8 share that wraps past 255%. No bot has a threat brake of its own
  ([pitfalls.md](../../engine/pitfalls.md)). White swings go on, since `Attack()` starts them itself.
- The same latch runs per bot and burrower. A capped bot drops the burrower from its pick, or its Auto Shot and pet
  still pull it off the patch.
- **Side tanks spend area threat**: the class "medium aoe" wants 3 enemies and a side holds 2, so it never fired. A
  spell goes only if its hit set holds both own burrowers, none of the other side's, and him only under the cap. His
  combat reach is 15, so he is inside any area centred within 23-25 yd of him.
- A ground area goes only within 3 yd of the hold: cast at the pickup, 10 of 22 sat empty as the tank walked off.
- `CanCastSpell` skips power, so the spell's runes are checked too (Blood Boil failed 20-42 times a pull). A Cleave
  queued for the next swing isn't picked again: re-picked each tick it left a warrior 17 global cooldowns a minute.
- **Redirects go to the tank that needs the threat**: every Misdirection used to go to the main tank while 22-26
  burrowers a pull opened on a non-tank. In the first 10 s one hunter and one rogue redirect to the main tank (user call). Tricks
  moves only the threat of what the rogue hits.

### Burrowers

- **Held on Permafrost in every difficulty**: the submerge rule isn't heroic-gated ([Adds](#adds)). Each belongs to one
  side; three on one patch frenzy, but none eats a healer, so a human's loose one goes to the bot past two.
- **A wave's exits go to whichever side makes the shorter walk** (user call): a side re-latched the other way round and
  10 burrowers crossed the raid.
- **Taunt arrival**: Righteous Defense and the class taunt wait until the burrower is within 40 yd, since a taunt lasts
  3 s and from farther it runs out on the way (kept 21 of 26 within, 7 of 38 beyond). A player under 50% outside phase 3
  overrides that.
- Righteous Defense takes all three attackers, so it goes only if it leaves the tank at two or fewer, the other side's
  counted; with the member under 50% outside the swarm only its own count (user call).
- **The tank walks to its hold only once its pick is on it**, and waits while a taunted one is out of its melee reach:
  walking off lost 5 of 9 taunts with no hit inside them.
- **The tank doesn't run out to meet a wave** in phase 3 or at its meet: the taunt went no earlier (at 32 yd either
  way), and the walk took it 13-33 yd out of heals. Blocking only `reach melee` wasn't enough, `reach spell` walked it
  too.
- **The hold is the patch's rim toward him**: burrowers stop 5 yd short, on frost, with melee room outside the slow.
  Held at the centre melee crossed the patch and stood slowed 216-462 s a pull. Rims of close patches turn toward the
  raid point's side, never toward him: judged by him they swapped each time he crossed the line. The holds decide
  Spider Frenzy, not a burrower point on the rim line: 14 yd apart leaves opposite burrowers within 12 yd in 5 of
  20,663 samples, 8-10 yd in 11%.
- **Patches 27-34.5 yd apart bring the two pairs together** (user call), about 17 yd, so one 8 yd area spell reaches all
  four and him. Under 27 opposite burrowers frenzy, past 34.5 the ice ends first. Rejected: standing still at the meet
  (settles no sooner, the tanks 13 yd apart); backing up to 4 yd or to the centre for one still off the ice.
- **It backs up to the hold** so burrowers stay in its front: only there does a player dodge, parry or block. A flip to
  backwards doesn't re-issue a walk the move gates hold; left so (user call).
- **A focus must be settled**: held 4 s in a tank's melee range (`IsWithinMeleeRange`, not a 5 yd cut), 6+ Expose
  Weakness (user call) and on Permafrost. Picked at the spawn the raid ran across the patches after it; picked as the
  tank arrived it turned on the melee. The clock runs on across a swap between tanks.
- **Phase 1's late wave stays on its side tanks** (user call) and dies in the submerge.
- The test pools' side tanks avoid as well as the user's (0.55 of frontal swings land on both): their extra hits come
  from burrowers behind them.
- **Demoralizing Shout** has its own node, since the class one never got a global cooldown. Not with a burrower no tank
  holds in its 10 yd: the shout's threat pulls it.
- DPS targets are direct, no raid icon; a player's skull wins, but never on a sphere.
- **DPS are split by side** (user call), re-split each wave: one raid-wide focus switched sides 13-25 times a phase 1 and
  melee walked 1,500 yd each.
- **Melee need a stand**: near the burrower, outside the slow, in his reach when possible, held while the burrower stays
  within 1.5 yd. Heroic phase 3 allows a closer ring, or all melee stay on him while a wave kills the tank.
- **Burrower guard**: a non-tank's action at any burrower but its pick is zeroed, with area damage near an unsettled or
  capped one; Blade Flurry and Sweeping Strikes are cancelled. Bladestorm outlives a changed pick and spins into the
  other pack, so it waits for every burrower within 25 yd. Affliction multidots killed the warlock every pull.
- **Non-tanks leave Permafrost by their own node**: `AvoidAoeAction` never flees it. `set behind` is blocked while its
  spot is on a patch: about 25 times a phase 1 it walked a melee bot back onto one.

### Shadow Strike and Submerge

- **The stop waits for the cast's last 2 s** (user call, kept): a casting burrower never swings, and stops at the start
  gave about 46 s of casting a pull back to swings.
- **An area stun goes first** (guide), counted at 8 yd for Holy Wrath: it ended 120 of 132 casts inside 8 yd, 41 of 99
  beyond. A stun also stops the swings after it (0.4 hits in the next 4 s against 1.05 after a kick).
- **Reach and cost decide who stops**: by lowest guid 55 of 61 landed strikes were held by someone out of reach, and
  16 by a warlock with no mana. Side tanks and the pickup tank stop only a burrower on them, never walking in: the pools'
  lowest guids are tanks, and they walked up to 28 yd with burrowers in tow.
- Heroic warriors keep Shockwave for it; Holy Wrath goes on cooldown (kept for strikes the burrowers landed more).
- **Submerge duty**: Submerge can't be kicked (67322 has no silence prevention type), only stunned, and only from where the bot stands,
  since the cast is 2 s (user call).

### Phase 3

- **Its limit is tank survival, then healer mana, not damage** ([Known gaps](#known-gaps)). Every heal on a healthy
  non-tank goes back to him through the swarm.
- **Long defensives are kept** (user calls): from the pull, a side tank at 50%+ (35%+ before a phase 1's late wave)
  and the main tank at 50%+ before the swarm don't spend a button with a 120 s+ cooldown; side tanks keep theirs through
  the swarm too. Before it 67 of 85 went at 50%+ on a phase 1's first wave and every first side tank death came with all
  of them cooling. **Not at 35% in the swarm until its second wave lands**: tried, it only moved the casts under 35%.
  One at a time on the tank he hits: Shield Wall on top of Last Stand left it dead at +36 s.
- Side tanks use physical defensives only before the swarm: burrowers melee, so Anti-Magic Shell is wasted.
- **Waves are killed like phase 1's** (user call; guide) unless he would die within 10 s, re-read every 2 s: left by an
  older one-off rule, a wave killed both side tanks with 44 s of damage on him.
- **Ranged leave the split** (user calls): each takes the focus of the side holding more burrowers, on a tie the weaker
  tank's, and leaves a side holding fewer than two to its melee. A tank dies under one never, under two 0.4% a second,
  under three 5.6%.
- **From his 22% waves are sent under** (user call): killing one is 41% of the raid's damage; off Permafrost under 80%
  it burrows 35 s for free. One at a time, only when its tank would otherwise hold more than two: sent at once they come
  back as the next wave lands, four on a tank (replayed, 7 kills of 100 against 57-67; killing waves 2). The tank picks a
  wave up near its rim and backs up to the hold: led from the rim round its own patch it took hits in the back, 17 of 40
  first tank deaths. Where a burrower stands decides, not who holds it, so a human side tank is only told where to hold.
  Nothing may pin one sent: stuns, knock backs, Holy Wrath.
- **Melee keep him over their focus on a pace that beats the Berserk by 30 s**, read over the whole phase so 8 melee
  don't swap on each dip; a burrower left from phase 1 goes first (user call), since the next wave lands on it.
- **Burst** waits for the swarm's leftover burrowers, and from his 50% before it (user call), released when he is behind
  schedule. Lust waits for phase 3 even then (user call).
- **At risk** means the carrier's next Penetrating Cold tick kills it after the swarm's ticks, absorbs first. A shield
  survives the swarm, a heal mostly drains.
- **Healing order**: itself at risk or on its floor, its duty (priests and druids carriers, paladins and shamans tanks,
  the guide's split; with no carrier assigned the carriers' healers help on tanks, user call), then the rest. Non-tanks otherwise live on passive healing (user call); one with too little gets
  one HoT under 1.2k health (user call), four of the swarm's 250 minimum ticks. The floor's shield goes first (user
  call): an absorb feeds him nothing. A carrier or tank another cast is heading for ranks behind one with none. No Wild
  Growth, Chain Heal, Prayer of Healing, Circle, Hymn or Tranquility: they heal bystanders, and so him.
- **Heals timed to the next hits** (user call; [predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh)):
  a tank is kept off the floor at 20%, not topped; 10% and 40% outlived fewer. Paladin, shaman, druid, a priest only
  without them. The forecast leaves the swarm out: with it in, no tank more lived for twice the casts.
- **Own saves only for Penetrating Cold** (user call): the swarm holds everyone at `critical health`, so every class
  save and healthstone went at its start on bots without it. The save cancels its bubble, since the immunity has already
  removed the debuff; no tank gets a bubble, it halves threat and loses the creatures.
- **Tank saves stay for tanks** (user call), the class nodes fire on anyone at 10-25%.
- **Aura Mastery** is kept for a Penetrating Cold round with 2+ carriers under the tick (user call, guide); Frost
  Resistance goes to that paladin only in phase 3, Concentration Aura matters before (user call).
- **Healers and ranged stand behind the tank patches** (user call), so a burrower heading for them crosses the slow.
  Healers walk one at a time from his 35% in a phase 1, since they can't cast moving. Reaches are measured from his
  anchor, not from him: live, all four stands dropped as a tank chased a burrower. A bot without a stand asks again each
  second, or an empty assignment stays latched for the pull.
- **A burrower's victim leads it to its side tank** (user call), ranged and healers only.
- **The bear main tank stays in form all fight** but for its own battle res: shifted out in a submerge it had no mana to
  shift back and came up in caster form at 32 of 42 emerges. A bear side tank leaves form between waves by design.
- **Mana** (user calls): Divine Plea under 80% before the swarm, never with a tank or carrier under 50%; Innervate on the
  healer with the least; Shadowfiend and Mana Tide at 70%, so a second fits in phase 3; healers don't top what is
  nearly full, but a lasting heal on a tank or carrier still goes; warlocks tap and mages evocate from his 40%, and
  warlocks tap in the swarm, where the class tap never fires.
- **One paladin keeps Judgement of Light on him** (user call): it doesn't stack, a later one replaces it, and a paladin's
  judgements replace each other. It misses about a quarter of the time when the holder's cooldown is spent; left so
  (user call).
- **Healing Stream from every shaman** unless its Mana Tide is out, which stays (user calls).
- **Passive healing stays** (user call, final): dropping Judgement of Light and Vampiric Embrace would take 4.5k/s
  off what the swarm gives him, but melee live on them. The guide's cancel of Fortitude and Commanding Shout is skipped (user calls).
- No global cooldown for nothing: Water Shield, and Hand of Freedom on a standing tank, are blocked in the swarm.
- **Party layout** for this roster (user call): (1) Elemena, Stormweaver, Holylight, Prayer, Tree, both streams at the
  healers' stand; (2) Malediction, Totemist, Druidica, Power, Smartface; (3) the three tanks, Agony, Obliteration;
  (4) Trueshot, Nightwarrior, Fel, Hellflame, Justice; (5) Assasin, Shadow, Deathsong, Angry, Mighty. Healing Stream
  reaches 30 yd from the totem, Vampiric Embrace 100; one of them alone is under the minimum tick.

### Spheres

- **A lost tank patch comes ahead of any kite sphere.**
- **Shooters** are ranged bots in the pit, no warlock (its pet follows it onto the sphere), none walking a dodge. A
  player never reads an assignment, and a bot that never landed can't reach a sphere: either would hold a need nobody
  else gets. The duty latches: by guid each tick, one shooter spent 23 s dodging 55-72 yd off.
- **Heroic keeps two kite patches down and spends two spheres a submerge** (user calls), so two submerges are the limit
  and he must reach 30% before the third. The first pair is shot over phase 1's last 30 s, off the submerge spot and its
  line to the raid point. No chase gate on the next: it landed patches 9-15 s into the chase.
- Normal stocks only in phase 2: a phase 1 stock would crowd the submerge spot.
- **Sphere guard**: nobody hits a sphere but its shooter (guide), no crowd control, DoT, channel or area spell even on
  that one, since a sphere that dies late lands wherever it drifted. Heroic zeroes Starfall all pull.
- `drop target` is blocked for a shooter: [an untouched sphere is no valid target](#frost-spheres-and-permafrost).
- Both guards read the action's `GetTarget()`, the bot itself for an action that picks its target in `Execute`, so the
  encounter's own picks pass.

### Phase 2: gather, dodge, scarabs

- **Heroic gathers everyone** but the kiter, side tanks with burrowers and two melee a side at the raid point; melee hit
  him until he is down (user: the damage is vital). Side tanks with nothing to hold gather too: one standing on its patch
  walks a spike that marks it into the patch.
- **Two melee a side stay on the late wave's burrowers** (user call); the rest keep the scarabs.
- A gathered melee bot takes only a scarab near the raid point: its side's focus walked it 20 yd out and back every 6 s.
- **Dodge spots are held until the spike has passed**, read off its predicted track over 3 s, never off its place now:
  that put dodges ahead of it and swapped gather and dodge 1,555 times in a pull. Letting go on arrival handed bots back
  to `reach spell`, and one died to it. 1.5-4 s horizons scored alike, 5 s worse.
- The clearance lies past the trigger radius ([pitfalls.md](../../engine/pitfalls.md)); Impale is a 6 yd cone.
- Kite and dodge break a channel that pins the feet, clear the last-move booking after 500 ms standing still and lower
  their own `FORCED` booking for a new point: `MoveTo` refuses a repeat for up to 5 s and a point at no higher priority.
- **Scarabs** (user call: spread the stacks): DPS take them while he is down and leftovers ahead of him. Outside heroic
  phase 2 the victim walks away (user call), stopping for Determination, which outruns everyone. **In heroic phase 2 it
  stands with the melee** (user call): the kite dragged each scarab off them and doubled the deaths. Heroic's pickup tank
  takes none off others, so it surfaces with no stacks.

### The kite planner

**One planner picks the kite's path and how it ends**, for every difficulty (user call). It judges each candidate by the
pursuit model up to the spike's despawn. The lane step and ring commit before it judged only tank patches, and 13 of 39
kites ended within 9 s on a patch nobody turned to. Over 49 traces on disk (`--kitesim`) its patch ends come 13.2 s in or
later, with 2 tank patch passes against 46 real ones.

What it must see, each learned from a pull:

- **Tank patches never stop the kite** (user call): they are kept for the burrowers. A kite patch within 16.75 yd of one
  isn't usable either, since the spike's first test after a fail reaches that far.
- A kiter in Permafrost is read at base run speed: it runs that once off the patch.
- The gather at 20 yd and every living player off it at 10: a kiter walked the spike over a side tank, 6 Impales.
- **A Hand or immunity goes only on a spike faster than the kiter** at the catch (user call): never waste one on a 3.5
  yd/s spike. A speed boost goes only then too, timed by the plan (user call).
- **Hands are spent, one 5 min Hand kept back** (user call); never planned from a side tank with a burrower to hold,
  whose walk to the kite lost two burrowers and the kiter.
- **A kept kite patch** (user call): in the first two submerges a second patch costs more than a Hand and an immunity
  together, so the third submerge gets the kept ones.
- **The spike's next leg counts**: after an ending it runs on toward the gather, so one that crosses another patch or the
  raid is a hazard, a late immunity's too (user call), but only up to the kite's end: counted from its start,
  immunities went out 1.5 s in.
- **After an uncovered catch a planned patch ends the kite only before the second Impale** (user call): a druid turned
  back through a top-speed spike for the patch behind it and died to 6.
- **The warlock's teleport is planned** (user call), from a circle at the room centre put down before the pull (user
  call), since it reaches every point of a 38 yd ring there. Not gated on being parked: the walk unparks the bot, so the
  stand walk undid every trip.
- A spike inside a patch's reach fails only on its next test (1.5, 0.8, 0.4 s by speed), so it can be led out, and a
  base-speed spike beside a boosted kiter is no catch before it.

**Order of preference**, seconds in 1 s bands: no tank patch lost; no kite patch spent unplanned or before 12 s (user
call: rather pass the raid); the raid never in reach; no pass within 1.5 yd of a tank patch's reach, since the real path
drifts off the plan; no uncovered catch and enough left for the rest of the submerge; heroic, the later patch end, then
the lower cost (user calls: a boost and the teleport are free, a late immunity cheap); the later end; keep boost and
teleport; end far from the gather; the wider margin.

- **The held plan stays** unless another wins on the first six or ends 1+ s later: re-picked freely, two headings swapped
  every tick and the kiter stood still to its death.
- **The move point is at most 8.4 yd and 1.2 s ahead**: farther, a boosted kiter cut the ring and ran the spike onto a
  tank patch.
- Boosts cast under a Hand wait until its last 0.5-2 s. The generic `feign death` is blocked for a marked bot, and heroic
  phase 2 keeps the class immunities, Sprint and Dash for the kites.
- A druid needs Cat Form for Dash, and is put back after: one sat 62 s in it, its heals failing.
- A bot marked mid-cast stops the cast: the AI waits one out before any action.
- No shaman takes Ghost Wolf: it is outdoors only and the floor is an indoor group.
- **A human kiter** gets no candidates, only a read of its catch for the Hand, the escort and the dodge.
- **The Hand goes out 1 s before the catch**, after a boost the plan fires first (user call: boosts went out during
  the Hand and were lost), but not after every tool the kiter has: that claim came 0.4 s late. Its paladin's GCD, interrupts and stuns are blocked from 2.5 s before: one
  cast under way delayed it past the catch. `ReadyInstant`, not `CanCastSpell`, picks it, since that fails on the GCD.
  One claim per mark; one not cast in 1.5 s passes on. Protector order: neither tank nor healer, a free side tank, a
  healer, any other tank.
- Only Hand of Protection keeps the mark, so a paladin takes Divine Shield only as the plan's ending: at the gather it
  handed an 11.4 yd/s spike over, 5 dead in 0.8 s.
- **A paladin escorts every bot kite** (user calls): shadowing 20 yd short of the kiter, posted round the catch from 4 s
  before it, and at the kiter's patch when it has a boost, since it outruns the escort. Posted earlier it is worse, the
  catch point swings 30-60 yd. Its spots stay outside the dodge's radius, or walk and dodge swap.
- **Hand of Freedom frees a kiter marked in Permafrost**, never from the paladin due to protect it.

## Known gaps

- **Phase 3's limit is tank survival, then healer mana, not damage** (151 pulls, windows 87 and 89, 11
  kills). Kills and wipes deal the same 168k/s from its start to the first tank death; waves need 67k/s of
  it and the swarm gives him 52-54k/s, so he takes about 200 s (kills 157-236 s). The first tank dies a
  median 169 s in in kills, 102 in wipes: under the first wave to land in it in 28% of pulls, the second
  68%, the third 71%, a median 23-26 s after the landing with both of its burrowers alive, its first wave
  dying in 37 s in kills against 47, the second in 43 against over 60. Side 1's tank (blood DK, B's warrior)
  died first in 51 of window 89's 72, the main tank in 17, side 0's paladin in 4: its burrowers
  hit it for 2.7-3.0k/s against 4.0-4.7k/s, 70% of it at 7+ Expose Weakness, and the swarm takes 6-9k/s more
  from every tank, more than his melee does. The five healers start it at 63% mana and stand at 33% 60 s in, 21% at 90 s, 10% at 120 s,
  kills and wipes alike, their heals on tanks with the overheal falling 45k/s (+20 s), 31k/s (+80-120 s), 24k/s
  (+120 s). Not it: melee on the Berserk pace (`berserk`: the second wave kills a tank in 67% of pulls under
  5% of their time, 72% at 30% or more), Heroism (+15 s in both), the raid's health (24 against 27%), deaths
  before phase 3 (none in both).
- With the cat druids casting Innervate, mana cooldowns from 70% and the warriors' shout (window 91: 13 kills
  in 61 pulls, 4 in 108 before) phase 3's second wave kills a tank in 45% of pulls (69%), and the healers
  stand at 17% mana 120 s in (11%): A and C, with a cat druid, at 18% (10), B at 14% (13), one kill in 20.
  B's side 1 is a warrior, first tank dead in 16 of 19 phase 3s (A's and C's DK 19 of 40), its median death
  +112 s (+152, +151), on two long defensives against the DK's Vampiric Blood, Anti-Magic Shell, Rune Tap
  and Icebound Fortitude. None of B's 19 outlived a third new wave with all tanks (A 5, C 3): the warrior died
  under it in all five pulls that got there. Its wipes end with him at 11%, as A's and C's do.
- **Phase 3's budget** (`--p3budget`; windows 96-97, A / B / C, k/s to the first tank death, a median +131-135 s):
  the raid deals 161 / 162 / 167, him 94 / 98 / 101, burrowers 66; the swarm gives back 51 / 54 / 53 (tanks 21 / 23 /
  22, carriers 7, the rest 23-24), so he keeps 43 / 44 / 49 and a kill takes 163-249 s, the Berserk at 250. Half the
  pulls fall 14 / 24 / 16 short of a kill before half the raid is dead, 8 of 10 37 / 33 / 29 (his health is the
  server's, 1.3 times the DB's: 16 of it). The rest's 23-24 need about 5 (they stand at 3-3.5k health, the 250
  minimum is 0-4% of their ticks): HoTs 4.3, Judgement of Light 3.5, their health at its start 3.6, Healing Stream
  2.1, Vampiric Embrace 1.4, Improved Leader of the Pack 1.3, Glyph of Holy Light 1.1, Ancestral Awakening 1.0,
  Siphon Life 0.9, Spirit Hunt 0.8; without Light every melee still gets 0.5-1.4 each. Replayed with no HoTs 6-7
  of them die a pull. A side tank takes 9-11k/s, 64% of it the swarm, the main tank 11-12.7, his melee 2.7-3.4.
  Paladin, shaman and druid stand at 4-6% mana at +150 s, priests at 13-35%.
- What separates the 16 kills of windows 96-97 from the 42 wipes under 6%: the raid's damage (183 to 179k/s over
  the first 60 s), burrower melee on tanks (5.1 to 5.9k/s; 8.5 in wipes over 10%) and so the first tank death (+177
  to +153 s); not the healers' mana at its start (322 to 323% across the five), deaths before it or the swarm.
  Side tanks die with two or more burrowers on them (90 of 91), three or four in a third.
- Ranged area channels on a pair beat single targets (9-11k/s each; a mage 10.5 to 7). Over a wave a ranged deals 8-10
  on pairs, 6 on a side's last one, 8 on him; melee 10-11 on either.
- Hymn of Hope went out in 33 of 151 pulls: the class wants the caster under 40% mana and nobody at critical
  health, which phase 3 never gives. Its three targets are the raid's lowest, before phase 3 casters, not
  healers. Fire and frost mages run dry and wand from about +85 s, 5-11 wands a pull.
- A side tank under the push's wave can die at the phase 3 edge before any phase 3 rule acts (CB
  Felesta +4.3 s, saves spent on wave 5).
- Phase 3's next wave lands on the push's wave (`--p3open`): the wave timer runs on from phase 1, so the
  later phase 3 starts after that wave, the sooner the next lands. CT, CU and CV latched the push at
  30-36% and reached phase 3 0-12 s after that wave; the next landed +33-45 s with 0-1 of it alive. The
  2026-11-26 test pools latched at 36-44% and came 11-27 s after it; the next landed +16-33 s with 0-6
  alive, though the wave died no slower (its last +24-51 s against +31-57). The new burrowers open on
  healers, a side tank holding two taunts a third off them, and after 45 of 51 such taunts it was dead
  within 20 s (CT, CU, CV: 0 of 2). Melee spent about half that opener on him; with `left` on it (the
  2026-11-26 evening pools) it died before the landing in 12 of 29 (6 of 28), after 27 of 41 such
  taunts the side tank was dead within 20 s, and B's and C's first phase 3 side tank deaths came 17-20 s
  later (medians from phase 3).
- Heroic phase 3's second wave outlives the 45 s timer. With the settle read in melee range (2026-11-28
  pools; a 5 yd cut before) the first dies inside 45 s in 12 of 15 two-submerge pulls, 34-42 s like CT,
  CU and CV (49-69 s before), its side's focus empty a median 29-38% of its held time (`--p3waves`; 57-60%
  before). The next outlives the pull in 12 of 15, its first tank death a side tank's in 34 of 52 (the
  main tank's 11), a median 12-20 s after its landing. It lands with him at a median 19% (CT, CU and
  CV 9.4-15.4%) on side tanks that cast every long defensive they used in the 120 s before, as CT, CU
  and CV's did (one cast under it: A 14 of 36, B 2 of 30, C 5 of 30; CT, CU and CV 3 of 6). Side tanks
  alive at its landing die under it in A 18 of 36, B 28 of 30, C 29 of 30, CT and CU none (CU's through
  its whole 41.6 s at 15.4%), CV both 23-26 s in; 35 of 41 in three-submerge pulls, him at a median
  15-16%, against 40 of 55 in two-submerge ones. So his health there sets how long they must last, not
  whether they die. Its focus sits empty 46-55% (the kill CU's 28-35%, dead in 42 s), though the 4 s
  hold runs no longer than under the first wave: a side's first pick comes a median 4.0-4.2 s after its
  first burrower reaches the tank in A and B (CT, CU and CV 8-10 s on the 5 yd cut). Each side holds
  only 8-25 s before the first tank death, so the walk-in and that hold fill 34-82% of it, and after it
  the picks drop with each dead side tank and settle again.
- Heroic phase 3 main tank: C's bear, with one `tank` healer, died first of the tanks in 6 of C's 10
  phase 3s (A 3, B 2), Survival Instincts and Frenzied Regeneration gone in the first 25 s, then
  Barkskin alone. CT and CU's bear spent them the same way and lived 104-142 s, healed 13-15k/s plus
  2k/s absorbed over phase 3's first 40 s against C's 12k/s and 1k/s.
- A dead side tank's burrowers walk off the patches onto non-tanks, and under 80% there they burrow back
  to full, so no focus takes them (CB #2 79 → 97%); a lone side tank can't take four.
- A side tank under 50% in the last phase 1 (35% before its late wave) still spends its long defensive
  there; no Rune Tap in `NextTankDefensive`.
- Heroic side tanks die under phase 1's late wave, held from its landing into the submerge, whatever
  the side melee do: windows 72-73 16 to burrowers, 8 while he was up, 8 in the submerge, 9 of them
  C's blood DK (A's 2), and 8 again in the submerge after a soulstone or battle res. 15 had their long
  defensives cooling, the last spent on that phase 1's early wave in 9, the late wave in 4, a submerge
  in 2 (`--tanks`); one fell from 100% in under 6 s with Icebound Fortitude kept.
- Heroic side tanks die under phase 3's second wave after `Swarm` with their long defensives spent
  on its first, most 50-100 s before: window 78 32 of 50 first phase 3 side tank deaths there (20 of
  31 in the 17 pulls in phase 3 before the 5:37.5 wave, 12 of 19 in the 10 after), and 36 of the 47
  long casts before the second landing at 35-50%. The kills CT and CU reached phase 3 after the
  5:37.5 wave and spent Bulwark's Divine Protection under their first, the 6:22.5 (6:51.2 at 51%,
  6:39.8 at 72%), and he lived; his health at the 7:07.5 wave matched theirs (pools 2-19%, CT 9.4, CU
  15.4, CV 10.9), so the gap is tank survival under that second wave, not damage. Keeping them to
  35% until it lands only moved the casts under 35%.
- Phase 3 tank survival splits by roster. With four healers (window 80) the
  first 50 s of healer bot heals ran 177k per 5 s in C (no holy paladin)
  against A's 222k and B's 211k, tanks 109k against 135k and 145k; the tank
  on him spent its long defensives 5:20-6:00 and died a median 6:33 in C and
  6:52 in B (bear), 7:29 in A (warrior), first of the raid's tanks in 7 of
  C's 10; B's warrior side tank died first in 6 of its 10. A fifth healer for
  a DPS (window 81: A holy priest, B resto druid, C holy paladin) put all
  three at 234k (tanks 139k, 159k, 144k): the tank on him died a median 99 /
  112 / 138 s into phase 3 in A / B / C (119 / 78 / 65 s), first of the
  tanks in 2 / 2 / 3 of 10, and all three tanks outlived the second phase 3
  wave in 3 / 1 / 4 pulls (2 / 1 / 0). A side tank now dies first: B's
  warrior in 8 of 10, C's blood DK in 7. It costs damage: P1c ran a median
  11-14 s longer, he lost 5.7-6.6% in phase 3's first 50 s (9.5-11.6%) and
  stood at 19.5-21% at the 7:07.5 wave (9-13%), above CT, CU and CV, so the
  tanks must last a wave longer. Kills per 10 went A 1 to 2, B 0 to 1, C 0
  to 3.
- The paladin class node's Divine Shield at critical health still fires on a side tank (CJ 7:28.4 Bulwark
  at 23%; his taunts kept both burrowers on him through most of it).
- Battle res (user call, 2026-11-02: left): a walk to the corpse that a cast interrupts is refused as
  `dup` (BT 6:38 Tree never cast), and the class `rebirth` spends a druid's on anyone (BT 6:03
  Druidica on Mighty).
- A ready boost fires at the first tick within 15 yd of a faster spike; later can outlast more of a
  short life (nativetest: a 10 s life, a top speed spike 25 yd off, caught at 9.4 s boosted at 1.8 s,
  free boosted at 2.5).
- The next leg assumes the spike's next target is at the gather; one off it, or a restart the next
  kiter steers, takes another path.
- A mid-life immunity (3) still beats patch+Hand (2+2): from BI's 1:22 start, whose one clean patch
  ending sends the restart over the other kite patch, an immunity kiter ends at 8.9 s.
- Next-leg hazards rank like the kite's own, above a raid pass and a catch: replayed over the 53 25H
  traces, 2 fresh kites that ended on a patch end caught instead, BM 3:44 among them (its patch's
  restart crossed side 1's tank patch, which the real pull lost at 4:02).
- A standby paladin is off the gather: a healer one heals the scarab targets less, a DPS one hits less.
- A shaman kites on foot ([Ghost Wolf](#the-kite-planner) is outdoors only); Totemist's boots carry
  Icewalker, not Nitro Boosts, so his CI 3:44.8 kite had no speed tool.
- Phase 3: once the first side tank dies its burrowers go to a healer and the other side tank takes four
  (CK Bulwark 16 s after Felesta), and the healers go next. CJ Felesta, in reach, went 92% to dead in 3 s
  at Expose Weakness 5 under the swarm.
- Phase 3: a burrower stopped on a stray 40+ yd from the hold stays on it.
- Phase 3: the layout fits this roster only (`--swarm` `bare` and `gap` recheck it); Fel Armor's ticks (`SPELL_AURA_OBS_MOD_HEALTH`, which skips `ProcSkillsAndAuras`)
  are not in the trace, so a warlock reads ~0.1k/s low.
- Phase 3: a side tank under two burrowers at Expose Weakness 9 dies in reach when both tank healers are
  on the other side tank (CM Felesta 6:43.0: 17.9k, 12.3k, 13.6k in 2.1 s, Icebound Fortitude spent at
  her 33% in the last phase 1).
- A rescue Righteous Defense (member under 50%) from 40+ yd buys only its 3 s: Bulwark lost 9 of 9 in
  CE, 15 of 15 in CH.
- Deathsong, the human, took 3 of Felesta's 9 lost CI taunts.
- Untargeted raid AoE still pops spheres, all of it in normal (Starfall made every patch in the
  2026-10-16 kill), all but Starfall in heroic.
- A melee bot capped on him, or on a burrower other than its side's focus, keeps white-swinging, so it
  can still climb past that tank.
- A side tank's area spell outside the hit-tested list holds only near the other side's burrowers,
  never for him.
- A human kiter or tank reads none of this: no protection claim waits on a human paladin, a human
  kiter gets no boost stage, and the drag waits while a human holds him.
- A human's Divine Shield, Ice Block, Feign Death or Vanish hands the spike on at its current speed,
  wherever the human stands.
- A third submerge's kites have only the patches the first two kept back (one each at best), and the
  boss stood at 31-47% at the third submerge of the 2026-10-29, -30 and 11-03 wipes; the push only
  fires within reach. **No pull survives one** (windows 91-93: 11 of 188, no kill): phase 3 then starts
  at 7:08-7:37 and has 143-172 s to the Berserk where a kill takes 157-236 s. Its kites met 2 kite
  spheres or patches in 3 pulls, 1 in 6, none in 2 and lost a kiter in 5; the tank patches outlast it in
  9. In the two before it kites spent 1 or 2 a submerge, and one lost a tank patch in 10 of 376. He stood at
  50.2-55.9% at the second emerge in the 11, 40.7-53.7% in the rest, and no pull under 50.8% at the second
  submerge came to a third. Besides the idle drag legs (8 of 11) two DPS were lost to the spike and
  scarabs by 2:33 in two more and by 4:05 in one. The other 177 reach phase 3 a median 15 s (p10 7 s)
  before it was due, 5% of him at their pace.
- Bot-only rosters came to a third submerge in about half their pulls on the old core (2026-11-28
  pools 14-19 of 30, 7 on the 5 yd settle cut, P1c ending at a median 36-37%), in 6 of 30 on core
  `36aa5ea3b` (31.9-36.2%). A phase 1 gives him the raid's damage less the burrowers and scarabs taken
  while he is up (`--p1budget`, the rest a median 0.03M a P1b). On the old core per P1b the pools'
  burrowers (4.4-4.8M) and scarabs (0.8-0.9M) matched CT, CU and CV's (4.5-5.0M, 0.8-1.2M); the raid's
  damage did not: 12.8-13.0M against 14.8-15.0M, of which their human DK dealt 1.1-1.3M, nearly all on
  him, beside Horde racials. On the new core a phase 1 takes no scarabs (1.1-3.6M come in the
  submerge) and he loses a median 25.6-26.4% in P1, 21.6-23.2% in P1b. Each million of the late wave
  taken while he is up costs him 2.8-3.2%: 1.6M a phase 1 on the old core (landing 30 s before the
  submerge), a median 1.17M in P1 and 1.04M in P1b on the new (24-24.5 s). The submerge kills the
  rest (0.5-3.0M) on the old core, most of it (1.3-2.4M) on the new, where some lives into the next
  phase 1 in 9 of 30 P1b (up to 1.4M) and 3 of 28 P1c. The settle read in melee range took 0.3M more of wave 4 before the submerge
  (1.39 to 1.65-1.73M), and P1b fell from 21.7 to 19.8-20.6%. Left for the submerge (user call
  2026-11-28), the whole wave (3.0M) falls there to the ranged and the side melee, the other gathered
  heroic melee taking only scarabs near R; before that the wave's last burrower died a median 30 s into its submerge,
  and some lived into the next phase 1 in 3 of 30 P1b and 11 of 29 P1c (2026-11-28 pools).
- Scarabs on a lone kiter, and a hunter opening on a kite sphere with Hunter's Mark, are unhandled.
- Heroic submerge scarabs: with the late wave there the ranged stay on burrowers, so the gathered
  melee kill them (`--scarabs`), and a victim standing at R takes the hits until they do. Before it
  stood (windows 64-68): 41% of the melee's scarab-target time out of reach; the kite stepped away from
  its scarab, so one arriving from the rim took its victim off the gather, and at the rim the gather
  walk took it back through the scarab (toc30 Tcrgai 8.4 → 1.4 yd in 0.8 s); scarabs under a quarter of
  their life near R lived a median 16.2 → 24.4 s (a quarter to three quarters 15.0-17.6). A kite begun
  in reach gains 0.4 yd/s, a hit every 2 s.
- With 4 healers (Z) a side tank holding a burrower goes uncovered while two follow the main tank.
- A bear tank kiting in Cat Form has cat armour against scarabs, and a Feral Charge can land among bugs
  that turn on it.
- A burrower lead walks only into the side tank's taunt reach: with its taunts down the burrower stays
  on the bot.
- The behind stands read his anchor, not where he is held: BS 5:55 the main tank walked him 20 yd off
  it, unexplained, and the stands stayed.
- The east tank patches sit on the 40-45 yd kite ring, so runs arc through the west and centre and
  turn back; heroic's long drag moves him through much of each phase 1's second half.
- The gather slots sit 18-21 yd off the kite ring's centre, where a base-speed spike settles in pure
  pursuit (20 yd), so it crosses the gather each lap and the raid steps aside.
- Replayed, the first tank patch still goes about 11 s into phase 2 (6 of 34 first marks at 25+ s),
  and about 12 run spends in 105 marks remain: marks starting next to a patch, and pure pursuit
  settling inside the ring (20 yd at base speed, 35 at the second step) and cutting across one.
- 10H with one side tank puts both burrowers of a wave on one patch, inside Spider Frenzy's 12 yd.
- A grip stepped out 16 yd, or a far grip, can leave the patches 40+ yd apart; past about 36 a melee
  stand between him and a rim burrower no longer reaches both.
- A human's generic Divine Shield, Ice Block, Vanish or Feign Death in phase 2 is not held back.
- The kite planner reads bystanders where they stand, not where their dodge takes them; its coverage
  counts every spare Hand at 10 s whatever its paladin's reach; normal's raid is all bystanders.
- After a fail on one tank patch, a spike re-marking the other side's tank, still holding burrowers
  on its patch, spends that one too (about 1 in 24 per spent patch).
- A spent tank patch stays bare until he emerges, then waits on a sphere in reach; a lost one that
  re-latches a kite patch leaves one for the submerge (CR #1419). In heroic's last submerge one sphere
  is left: two DK grips moved CU's 44 yd, and it landed 71 yd off the spot. With none flying (by phase 3
  in 42 of window 108's 59 pulls) the side stays bare, since only a patch within 30 yd of its spot (24
  yd off the other side's patch) latches: its burrowers are never a focus, its tank holds every wave and
  dies, then the raid (toc15, toc28, toc30, each with a kite patch unspent 42-64 yd off the spot).
  Not answered by latching a farther patch or sending that side's burrowers under, which never die
  and add two a wave: the user's call (2026-12-05) is to keep the kite off the side patches instead.
- Windows 107-110 lost 15 tank patches in 12 of 180 pulls (9 wipes; window 109 one, 110 none), each
  begun with the spike within 12.5 yd of the patch: one before any mark (toc22, he went under 10 yd
  off it); 7-8 marked under 11 yd, gone at its first test (a top-speed re-mark after a death, Vanish
  or immunity; the submerge's first mark on a side tank in its patch, mostly a DK, a warrior or a
  paladin under Forbearance); about 6 mid-kite (a planned Hand whose escort stood 38-49 yd off, or a
  pass the plan read clear). Unstoppable without a side patch: 6 of 1,008 kites (5 pulls) foresaw
  `tank` at the mark, 5 spending it 1.1-4.4 s in. With no kite patch down (154 kites) the kiter runs
  on Hands, immunities, boosts or the teleport: 143 ran to the emerge, 5 died (4 in P2c), 2 Impaled,
  4 ended on a patch.
- The submerge drag landed 2 of 4 within 6 yd of its spot (CT P1 7.4, CU P1b 9.3).
- Heroic's behind stands can sit at their 32 yd limit off him: CV's healers walked ~50 yd from R, the
  last one starting 10 s into the swarm at 11.7% (walks go one at a time).
- A battle rez onto a healer can land into a Penetrating Cold round: CV Prayer, back 6:11.8, cold
  6:14.4, dead 6:26.
- The far-spot search's 36 yd reach finds no 25+ yd spot when the tank patches flank the anchor ~13 yd
  either side (CR r21); about half the submerges on disk sat at r17-r25.
- A spike re-marking after a death keeps its speed: the next kiter gets ~2 s (CR Bulwark, Hellflame).
- A side tank's spike dodge leaves its patch (CR Bulwark 18.8 yd at 1:25.5), and its burrowers, off
  Permafrost under 80%, submerge back to full; with its rescue walks and the kites, window 66 had 81
  such submerges in phase 3 giving back 26.3M, 27 in P2b (10.4M) and 24 in P1c (9.0M), most 9-26 yd
  off their patch. Only a stun in reach stops one (**Submerge duty**), and a DK side tank carries none.
- Outside the **stand-in** a dead side tank's pair goes to the other side tank, four in one frenzy,
  which in phase 3 has no free tank to take it.
- A late wave's burrower that went under in the submerge comes back at full as the next phase 1's first
  wave lands: five for four slots, one side tank holds three (window 67 P1c: toc7, toc24, toc25 and
  toc27, a DK side tank gripping the third, dead 4-15 s later).
- In the fight the Demonic Circle goes down where the warlock stands, not at the centre.
- Why CQ's 7:59.995 at-risk order put Shadow (21%) before Nightwarrior (13%) is not traced; a cold
  healer carrying Penetrating Cold itself reaches its assigned carrier late (CQ Angry 7:26.8).
- CQ Stormweaver's P1c scarab death and CO's impaled kiters: not looked into.
- A side tank still in its patch at the submerge, marked with the other side's patch between it and
  the submerge spot, spends that patch on the spike's first run (CG Bulwark 2.5 s into phase 2).
- CD's main tank died at 0:29 (82k in 12 s, 25k healed) with healers in range; not looked into.
- An escort or kiter collects scarabs while it runs (V Justice, 11 Mandibles stacks).
- Phase 1 immunities, Avenging Wrath (no Divine Shield for 30 s) and Divine Protection's Forbearance
  aren't held for the next submerge; a burrower held 7+ yd off its patch in phase 2 submerges back to
  full (U #472 at 42%).
- Phase 3 tank healing: in V the healers came in at 8-59% mana and the main tank, cooldowns spent in
  P1d, went 82 → 27% in 3 s at 15.7%.
- A gathered ranged bot whose burrower is out of spell range idles: the gather blocks `reach spell`.
- `anubarak heal penetrating cold` walks its own direct-heal list, not the shared
  `CastRaidThroughputHeal`, so the two can drift apart.
- A heroic dodge with no spot clear of Permafrost lands in its 80% slow.
- A side tank's rim (7 yd) is inside the 7.5 yd slow, so on heroic it carries the 80% slow most of the
  time it's up (AA 329 s): Bulwark crawled as AA's wave 7 landed.
- The 40% burst hold kept 7 of AA's 42 last-phase-1 casts: the cluster (Icy Veins, Arcane Power, Death
  Wish, Bestial Wrath, Killing Spree, Force of Nature) went at 40.0-42.6% as wave 6 landed; 45% keeps 19.
- Sphere duty is memoised for one group per instance per ms, Shadow Strike duty per 50 ms, kiter protection per
  instance per ms; two groups in one instance recompute the duties on every switch and share the
  first ticking bot's protection claim. Side tanks are latched per instance.
- While he is down, a DPS bot with no scarab within 30 yd falls back to `dps assist`, which can take
  a burrower off Permafrost.
- A human marked by his own tank patch spends it (H 1:22 Deathsong); nothing steers a human kiter.
- The human main tank's submerge spot sets where the spike starts: BJ's put a kite patch on the first
  spike's line, spent 4.6 s in.
- Justice holds frost in phase 3, so Holylight's Aura Mastery never covered BH's second deadly
  Penetrating Cold round.
- BA's phase 3 opened 7 s after wave 7 landed: those burrowers took 41 s with him at 30%, lust at +50 s
  (the rule kept by user call).
- A human main tank off the anchor: in BA P1c 17 yd off, ranged put 54-61% on burrowers and he lost
  19.5%, so a third submerge; in BB he went down 9.6 yd from tank patch 1, in BG 17.8 yd.
- A rogue's Tricks waits until it hits a loose burrower, which its DPS pick rarely is.
- Side tanks die to two frenzied burrowers at 9 Expose Weakness stacks (+225%, 5+ stacks 17-34 s of
  each 2026-10-26 wave), and most burrower submerges followed a side tank's death; no healer is
  assigned to a side tank. The 2026-11-25 test-pool side tanks took the CT/CU kills' hit size per stack but
  0.34-0.69 landed hits a second of burrower contact against Bulwark's and Felesta's 0.29-0.37, so took
  6.9-11.6k/s of burrower damage in phase 1 against 4.5-6.2k/s, and died from 80-100% in under 6 s.
- A running defensive holds back the next (`NextTankDefensive`, shared): a Last Stand, Barkskin or Vampiric
  Blood up kept a ready Shield Wall, Frenzied Regeneration or Icebound Fortitude in hand at 3 of 36 test-pool
  side tank deaths.
- The kite ring (40 yd round the centre) runs past the west refill pair at 36-43 yd.
- A human's Army of the Dead ghouls still taunt burrowers off the patches (one submerged at 0:39 in a
  2026-10-26 wipe); only bots are blocked.
- Healer threat still pulls held burrowers off a side tank later in a wave (BU-BY side 1: 16, most +8-15 s;
  CA's new waves Elemena 7, Prayer 4, Tree 2), and Righteous Defense still loses them (CA within 40 yd
  kept 2 of 7, beyond 4 of 11). Pets pull them too (CA Shadowfiend 4, Felguard 3; BY Imp 8): the
  cap reads only the owner's threat.
- No second side tank when the main tank dies in phase 3: CA's died at 8:31 (174k in 12 s, 128k
  healed) with the tank saves spent, Felesta took him, and side 0's wave 9 found no side tank.
- A balance druid comes into phase 3 dry (CA Druidica 2%): her Innervate goes to the healers.
- Phase 3 is a race the raid loses by about half (user call, 2026-11-03: keep killing waves): his pool
  10.6M, a 3.0M wave every 45 s, so killing every wave needs about 100 s at the raid's damage, all on him
  about 65 s; BW and BY lasted about 55 s.
- The class lust trigger still wants the boss selected in every other fight (user call: Anub'arak only).
- Acid-Drenched Mandibles stacks from the last submerge keep ticking into phase 3 (BY: three dead
  +15-21 s, no scarab alive).
- Heroic boss health runs at 1.3× through the server's override; the real log's 37k healing on him is
  unexplained.
- A carrier further than 40 yd from the frost holder gets no Frost Resistance Aura, and Aura Mastery
  counts it anyway.
- A far grip with one DK bot, or with the side's DK tank's grip spent, has no relay.
- Not handled, with what the guide asks:
  - The phase 3 heal hold and stamina-buff cancel: the guide keeps the raid low (no healing for melee,
    hunters and affliction warlocks, fast heals only for Penetrating Cold carriers, stamina buffs
    cancelled at phase 3), since the swarm takes a share of current health and heals him by what
    lands. The hold must not starve a real emergency. 2026-10-16 25N: phase 3 55.4 s, 66240 landed
    1.96M over 1259 ticks (about 9% of his health), no deaths, carriers at 46-67%.
  - Freezing Slash defensives, one per slash: instant and untelegraphed, so only a timer model on the
    engage and emerge edges (21-28 s or 6-18 s, then every 21-28 s) can place one.
  - External cooldowns on side tanks.
  - Scarab threat: no DPS threat brake against a scarab's 20000. Acid-Drenched Mandibles is
    65775/67861/67862/67863; the guide limits stacks going into phase 3. 2026-10-16 25N: 123k
    Mandibles damage in all, 5 stacks at most.
  - Normal's phase 2 raid positioning (guide: a corner for the first spike, then stacked where he
    should emerge).

## Test runs

Scenario `totc-anubarak` ([raid test runs](../../systems/raid-test-runs.md)), 25H: the four
earlier bosses set done ([README.md](README.md#test-runs)), an aggro start that waits for him to turn attackable and engages him on
DC's main tank flag. The raid drops in his chamber at (745, 135, 142.6), inside areatrigger 5475
([the pull](#the-room-and-the-pull)) and within 60 yd of his spawn, since once he is up only a member
that close makes him attackable. A wipe's `InstanceCleanup` despawns him and only `OnPlayerEnter`
summons him again, so DC replays that hook before each pull; a heroic wipe spends one of the
instance's 50 attempts. 3 tanks at both sizes, healers 5 at 25 (user call, 2026-11-29, replacing
four) and 2 at 10; the pick needs a hunter and a mage. The roster designs, all Alliance:

| Design | On him | Side 0 | Side 1 | DC's flag | Healers, the fifth last | Cat druid |
|---|---|---|---|---|---|---|
| A | prot warrior | prot paladin | blood DK | side 0 | holy paladin, disc, resto shaman, resto druid, holy priest | yes |
| B | bear | prot paladin | prot warrior | side 1 | holy paladin, disc, resto shaman, holy priest, resto druid | no |
| C | bear | prot paladin | blood DK | side 0 | disc, resto shaman, holy priest, resto druid, holy paladin | yes |

**Done** (user call, 2026-12-05: "Anubarak is good enough") with A two short of the rule he was held
to: 8 of 10 kills per design on one build, whatever the deaths (user call, 2026-11-28). Baseline on
build `3aa1dd053`, 20 pulls a design at 25H: kills A / B / C 14 / 16 / 17, clean 14 / 13 / 16, A's
six misses all wipes, Nerubian Burrower melee 342 deaths in 31 pulls. Build `59a710cf1` met the rule:
9 / 10 / 8 of 10, clean 8 / 9 / 7. The loop pulled no 10H.
Pools toc5, toc10, toc14 and toc18 were mis-geared (damage dealer death knights in tank gear) until
2026-11-30, so figures from windows up to 95 compare with later ones only without them.

**What still wipes it** (60 pulls read one by one on the code before the done build's planner
change: 17 wipes, 10 kills over 5 deaths), by each wipe's first tank death:

1. The main tank, 6: on his melee under the swarm 17-41 s after wave 7, 8 or 9 landed, the healers
   dry, its long defensives (back 120 s later, 2.7 waves) spent by +30 s. A reordered defensive
   chain was rejected; keeping them to 50% in `Swarm` is untried. To the first tank death
   the raid deals 171-176k/s, the swarm gives back 54-57, burrowers take 51-55, he keeps 67-77
   (82-92 from his 22%).
2. A side tank on the hold under a pair, 4, 10-28 s after a landing (a DK loses 0.9% a second, a
   paladin 0.35); healers' mana 64 / 38 / 20% at +0 / +60 / +120 s. Untried: the tank keeping its
   patch between itself and its burrowers (a crossing takes them 11 s), sends from 30% instead of
   22%, a top-off line by what a tank holds (90% with two, 70% with one or none).
3. A third submerge, 4, all A: phase 3 from 7:15-8:07 ([Known gaps](#known-gaps)), where the
   user wants it after two submerges (user call, 2026-11-30). Not looked into.
4. The opener, 3: a side tank dead 0.7-18 s in, phase 1's leftovers alive as wave 7 lands
   ([Known gaps](#known-gaps)).
5. A tank patch lost in phase 2, 1 ([Known gaps](#known-gaps)).

**Tanks lost in the swarm** (`--ahead --window`, the 58 pulls at 25H of `9aed8c1b4` and `59a710cf1` that reached it):
17 lost one with 70% of the raid up, 16 deaths with him on it and 27 under burrowers, only 12 of the 43 from 60% health
or more within 4 s: the rest were ground down. 49 of the 58 were won. Up to the first tank death a cast heal was under
way at 61% of their hits, the swarm took 23.3k a second off the tanks and 55.3k off everyone, the raid lost 0.52 a
minute, and healers had 40% mana at +60 s and 22% at +120 s. The heals timed to those hits are judged against this.

**The pairs brought together are safe but no faster** ([how](#burrowers)): 30 pulls at 25H on build
`59a710cf1` against 30 on `9aed8c1b4`: median kill 7:47 (7:44), 27 kills (22, inside the noise), 2 pulls losing a side
tank to a burrower before phase 3 (4), opposite burrowers within 12 yd in 0.3% of `--pairs` samples. He lost no more
health to the next wave with every burrower and him in one spell's reach than without (15.3 and 15.6% in the first
wave), though at patches 27-31 yd apart Volley and Blizzard hit 3.6 and 3.3 targets a tick there (2.9 before). So
aiming the patches that far apart in every pull is not worth building.

**Also open:** kiters dead to the spike before phase 3, 67 in 188 pulls (shaman 18, druid 15, warlock
14), each costing 1.9% of him a phase 1, most on a `patch+hand` plan whose Hand never went; both
sides' burrowers merged on one tank; Penetrating Cold 1.3 deaths a pull; Shadow Strike 0.2, from
2 s pile-ups.

## What a trace answers

`postmortem.py <file> --notes anub.` prints the rows:

| Key | Says |
|---|---|
| `intro` | `sent`: the bot sent his chamber areatrigger 5475 before the pull, change-only per bot. None when a player's client sent it first, he came back after a wipe or it went before the trace's 30 s pre-roll |
| `phase` | 1 up, 2 submerged, 3 swarm; no row before the pull, the last value stands to the end. Per instance |
| `patches`, `flying` | Patches alive and flying spheres, as the tick's sweep saw them. Per instance |
| `patch0`, `patch1` | Each side's latched tank patch, 0 when none. Per instance |
| `side0`, `side1` | Each side's tank, human included, 0 when none. Per instance |
| `wave` | Burrower waves seen this pull. Per instance |
| `bside` | A burrower's side, keyed on the burrower |
| `lateleft` | 1 while phase 1's late wave leaves a burrower to its side tank, 0 once it doesn't; keyed on the burrower |
| `dside` | A DPS bot's burrower side, 0 or 1, keyed on the bot: living DPS bots per role by guid, the sides in turn, re-split at each wave; heroic phase 3's ranged use it only on a tie with no weaker side tank |
| `near0`, `near1` | Each side tank's hold with the pairs brought together: 1 its meet, 2 backed up, 0 the rim. Per instance |
| `together` | 1 while one 8 yd spell reaches every fought burrower of both sides. Per instance |
| `area` | Each ground spell put on the wave's shared point, `<spell>:<targets in reach>` |
| `sending` | 1 once heroic phase 3 sends its waves under, 0 before. Per instance |
| `sent` | 1 for a burrower to be sent under, keyed on the burrower |
| `send0`, `send1` | The burrower the ranged send for each side, 0 when none. Per instance |
| `sendhold0`, `sendhold1` | Where each side's tank holds them off Permafrost, `x,y,z`; `0,0,0` none found. Per instance |
| `sendmeet0`, `sendmeet1` | Where it picks a landing wave up, `x,y,z`; `0,0,0` the rim. Per instance |
| `sendfrost` | 1 for a sent one that stands on Permafrost with its tank, so it is killed; keyed on the burrower |
| `sendtold` | The human side tank a bot told where to hold |
| `grip` | 1 a grip went out this pull, 2 while a side waits on a failed one. Per instance |
| `spot0`, `spot1` | Each side's tank spot, `x,y,z`: its latched patch, else the open spot. Per instance |
| `allow` | Traces before 2026-10-29: heroic tank patches the submerge's kites could spend, 0-2. Per instance |
| `sphere` | Sphere duty: `kite` and `stock` (normal), `0` or `1` (a side), `grip0`/`grip1` (a DK's grip for a side), `none` |
| `gripstep` | The DK's grip: `walk`, `hold`, `cast`, `wait` (sphere in the air, or a relay link still to grip it), `kill`, `post` (a relay link to or on its post), `none` |
| `relay` | A relay link DK: `wait` (posted), `cast` (gripped), `miss` (its grip pulled nothing), `drop` (relay dropped), `none` (no grip duty) |
| `sidetank` | `hold`, `pickup`, `ready`, `gather` (heroic phase 2, nothing to hold), `far` (a taunt waits for reach) |
| `backup` | A side tank's hold walk: `back` (backing up), `fore`, `none` (no burrower on it within 8 yd), `frost` (one on it off Permafrost) |
| `saoe` | A side tank's area threat: the spell, else `cap` (it would hit him over the cap), `other` (the other side's burrowers), `queued` (Cleave waits for the next swing), `none` |
| `leave` | `walk` while a non-tank steps out of Permafrost, `none` |
| `mstand` | `walk` while a melee bot walks to its burrower stand, `wait` (the way crosses the spike's track), `none` |
| `kitestage` | Heroic kiter: `run`, `boost:<spell>` (Nitro Boosts as 55004), `immune`, `patch`, `none` |
| `kiteplan` | Bot kiter's planned ending: `patch`, `patch+hand`, `hand`, `own`, `none`; can change within a mark |
| `kitemove` | Bot kiter's patch move: `in`, `edge0` (patch on its left), `edge1`, `none` |
| `kitepath` | Bot kiter at each new pick (a held plan writes none): `ring:<deg>:<ccw\|cw>:<40\|45>`, `arc:<deg>:<deg/s>`; then `>patch:<sphere guid>@<turn s>:<move>`, `+hand`, `+own`, `+boost@<s>`; `none` once the mark moves |
| `kitepred` | Bot kiter at each new pick: the first of `tank`, `kite`, `raid` (hazards), `near` (order row 4), `catch`, else the ending, `:<s from the pick>`; `none` once the mark moves |
| `p3wave` | Heroic phase 3 wave read: `kill:<ttd s>` or `leave:<ttd s>` (his time to die, -1 while he isn't losing health) |
| `hands` | Bot kiter at the mark and each change of planned ending: every paladin bot as `guid:Hand cooldown s:yd to the kiter`, `none` |
| `second` | Traces before 2026-10-29: heroic kiter `grant` (a second tank patch), `none` once the mark moves |
| `lane`, `bridge` | Older traces: the heroic lane step (`flags:degrees`, `ring:<way>`/`ring:<exit>`) and a `patch+hand` kite's Hand (`hand`, `turn`, `ask`) |
| `gather` | Heroic phase 2: `walk`, `hold`, `wait` (the way to the slot crosses the spike's path), `reach` (a melee bot walking into a scarab's reach), `scarab` (in it, off its slot), `stand` (a scarab's victim within 10 yd of R, off its slot), `side` (a side melee bot off to its focus) |
| `hstand` | A healer bot's stand while he is up: `walk`, `hold`, `lead` (a burrower on it, its side tank's), `heal` (a tank under 50%), `none` |
| `lead` | A ranged DPS or healer bot a burrower is on: `walk` (its side tank over 25 yd off), `wait`, `none` |
| `hbehind` | Heroic healer bot from his 35% in a phase 1: `go` (to its stand behind the tank patches), `wait` (an earlier healer still walking, or a tank under 50%), `none` (no stand) |
| `rbehind`, `rstand` | Heroic phase 3 ranged DPS bot: `go`/`none` (a stand behind the tank patches); `walk`, `hold`, `lead`, `none` |
| `kite` | The kiter's branch: `ring` (running the plan), `patch` (its patch walk), `hold` (at its end); older traces `detour`; `none` when there's no spike or the mark moved on (it changes only while the kite runs, so the next window would open on the last branch) |
| `dodge` | A new dodge spot's reason: `spike` (within 10 yd of it), `lane` (on its predicted path), `none` (no clear spot) |
| `protect` | `hop` while this paladin holds the kiter's claim, `self` while the marked bot needs its own immunity, `none` |
| `escort` | Heroic escort paladin: `walk`, `hold` (shadowing), `post` (at or to its post by the catch), `patch` (waiting by a boosted kiter's patch), `standby` (shadowing a kite with no other paladin's Hand), `none` |
| `freedom` | `cast` while this paladin owes the kiter Hand of Freedom, `none` |
| `interrupter` | `1` while the bot holds Shadow Strike duty, `walk` while it must walk in for it, `0` once the cast ends |
| `stopfail` | A stop of that duty or a Submerge's whose cast attempt failed, the spell |
| `areastun` | That duty's area stun, `holy wrath`, `shockwave` or `shadowfury`; `0` for a kick or no duty |
| `stunner` | `1` while the bot holds a burrower's Submerge duty, `0` once the cast ends |
| `standin` | Heroic phase 2: the side the main tank holds for a dead or marked side tank, `-1` none. Per instance |
| `sidemelee` | Heroic phase 2: `1` while the bot is one of its side's [side melee](#phase-2-gather-dodge-scarabs), `0` once it isn't |
| `pickup` | The pickup tank's step: `taunt` (off a non-tank or a bot side tank), `attack`, `stepout` (out of Permafrost), `hold` (no leg), `drag` (a leg to the anchor), `submerge` (a leg to the submerge spot), `prestep` (the step round him before a leg), `subhold` (submerge window, no leg to the spot or round a patch) |
| `subspot` | The pickup tank at each submerge-spot search: `x,y,z rN` (N the patch clearance found with) or `none` |
| `defensive` | What a side tank or the Swarm tank cast, `covered` (one running), `none`, `kept` (a 120 s+ one held at 50%+ health) or `kept early` (held at 35-50% before a phase 1's late wave) |
| `coldself` | Phase 3 Penetrating Cold carrier's own save: the spell's name, `none` |
| `burst` | Heroic burst gate: `hold` (40% or under), `behind` (released), `wait` (phase 3, its burrowers up), `open` |
| `swarmheal` | Heroic phase 3 healer's pick: `self`, `risk` (a carrier at risk), `tank`, `spread` (a tank over a lower one with a heal on the way), `low`, `bare` (a carrier it can cover), `hot`, `cold`, `none` |
| `healduty` | Heroic phase 3 healer bot's duty: 1 `cold`, 2 `tank` |
| `coldheal` | Heroic phase 3 healer bot's carrier at risk, its own guid when itself, 0 when none |
| `ahead`, `spike` | Phase 3 healer: a heal cast ahead of the next hit on a tank and how it ended; an instant or fast heal on a tank the next hits would kill |
| `mastery` | Heroic phase 3 paladin bot: `cast`, `hold N` (a fresh round, N carriers under the tick), `none` |
| `focus0`, `focus1` | Each side's focus burrower, 0 when none; kept current under a skull. Per instance. Traces before 2026-10-27 carry one raid-wide `focus` and `focusdue` |
| `dps` | A DPS bot's pick: `skull`, `loose`, `push` (him, the push latched), `berserk` (him, heroic phase 3 melee behind the Berserk), `left` (heroic phase 3 melee on its side's phase 1 burrower that the pace or no usable focus would put on him), `side` (heroic phase 2 side melee on its focus), `burrower`, `more`, `weak` and `rest` (heroic phase 3 ranged: the focus of the side holding more, on a tie the weaker side tank's, else the other's), `last` (heroic phase 3 melee on its side's last one), `send` (heroic phase 3 ranged on a burrower to send under), `boss`, `capped` (him, the bot capped on its focus; a ranged one on the other side's too), `scarab`, `none` (a sphere shooter and a gathered melee bot too) |
| `push` | Written once per phase 1 by the bot whose read latched it: `on:<s needed>:<s left>`; then `drag:<s needed>:<s left>` once heroic's submerge drag leaves though it holds |
| `kitespent` | Heroic: kite patches the spike took this submerge, written by the bot whose read saw one go |
| `scarabkite` | A bot a scarab within 15 yd is on, only then: `walk`, `hold` (Determination), `stand` (gathered, within 10 yd of R), `gather` (gathered, farther), `none` |
| `topup` | A warlock or mage bot from his 40% on: `tap`, `evocation`, `none` |
| `judge` | Phase 3, at each Judgement of Light hand-over: `<name>:<mana%>` |

The marked player is the 67574 `aura` stream, so no key repeats it.

The per-bot keys are change only: a bot that takes the same branch twice writes one row.

`tools/botobs/bosses/anub_arak.py` reads the rest, keying him on entry 34564 since the spike shares
his name and boss flag, and checking map 649 since Azjol-Nerub's boss shares the `anub-arak` slug.
Its banner names declared probes the pull never wrote, each side's tanks in order when short of 2
(25-man) or 1 (10-man) or a human holds one, and a side with a tank but no tank patch for 15+ s while
he was up with burrowers out. `--summary` is the banner, `--p3open` and `--p3waves`.
`--help` says what each flag prints.
