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
0x80000 ([pitfalls.md](../../engine/pitfalls.md)).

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
  Submerge (67322, 2 s), broken by moving or a stun, never a kick (**Submerge duty**, [How the bots play
  it](#how-the-bots-play-it)), then, unselectable, Submerge Burrower (68394, 2 s), which full heals it; 31 s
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

**Every node waits for the pull** (`AnubarakEngaged`, the encounter live), but the chamber trigger
and the warlock's circle. The stage gate opens at the floor break and he can turn attackable before
anyone engages, so a stage-gated node would have the main tank pull on sight.

**Resolve him through guid slot 11 and the spike by a grid search.** `GetFirstAliveUnitByEntry`
reads `possible targets`, which drop `UNIT_FLAG_NOT_SELECTABLE`, and both are unselectable in phase
2: through it the submerged phase never read true and the sphere node was dead on every difficulty.
NPC entries are the base entry on every difficulty. Spheres, spike, burrowers and scarabs come from
one 120 yd grid sweep the tick takes per instance per ms (the whole room from anywhere in it), from
him, so a bot that never landed can't blank it; a sweep over 1 s old reads as none.
Once per group per ms ([`ToCGroupMemo`](README.md#code-layout), per thread): the marked kiter, the
battle res druid and corpse, the Penetrating Cold carriers, the tanks, heals on the way, the members a
phase 3 heal can rank, the healer bots, and the hunters and first rogue for redirects.

**Phase**, per instance, read by the tick once per ms: `Submerged` while he is unselectable or
carries 65981; `Swarm`, latched, once he is up and a group member carries the remapped Leeching
Swarm, he casts it, or he is below 30%; else `Surface`; `None` while he is not engaged or the last read
is over 1 s old. The tick runs only while he is engaged, so a read 5 s after the last starts a new pull
and resets every latch. Heroic is the map's difficulty, as the script reads it.

**Side tanks are latched per pull**, each while it lives: the first two living tanks after the main
tank, bots before humans, assistants first as in `IsAssistTankOfIndex`, so a human takes only a side
no bot can (two bots and a human off-tank, or three bots, both work). A tank is `IsTank` or tank by
spec, the main tank the explicit one, else the first living tank: `IsTank` can read false for a tick,
and a re-read index swaps the sides. A side tank that dies is remembered for the battle res.

**In heroic the class picks the jobs** (user call, 2026-11-25: the bear takes the most burrower
damage, the class read below). Bots rank paladin, death knight, warrior, druid, assistants first
within a class; for a side, tank-strategy bots go before tank-by-spec ones (a cat with Thick Hide).
A flagged human tank keeps him; else the tank-strategy bot ranked third takes him (second of two,
the only one), latched for the pull, and the flag on a bot, or none, decides nothing. The sides then
rank as above, the class after bots first, so an unflagged human still takes only a side no bot
can. DC's aggro start engages him on the flag holder, by then a side tank, so the pickup tank also
taunts him off a bot side tank.

**A human side tank's side is the tank spot he stands at**, since no bot can tell him one: standing
within 8 yd of the other side's spot and 4 yd nearer it than his own, he swaps sides with the bot side
tank, at once when a side just took a new tank (and pre-pull, on the side points), else after 3 s
there, so walking past doesn't swap. Never between two humans.

**Waves**, per pull: a burrower first seen more than 10 s after the last opens a wave
(`anub.wave`), and its exit fixes its side: the north pair (y above the room centre) feeds whichever side the two pairs
reach in fewer yards summed, side 0 on the usual spots (user call 2026-11-17: CU's
side 1 re-latched north-west, and 10 burrowers went back and forth between the side tanks in
P1c-P3, Elemena dead to a loose one). The
next is due 11 s after the pull or 5 s after an emerge, then 45 s after each; one that would fall
after the submerge (80 s after the pull, 74.5 s after an emerge; `SurfacedSpanMs`) comes 5 s after the
emerge instead.

No ties, since a tie falls to insertion order:

| Relevance | Trigger → action | Who, when | Does |
|---|---|---|---|
| EMERGENCY+9 | `anubarak kiter needs immunity` → `anubarak kiter immunity` | a marked bot, as the [kite planner](#the-kite-planner) says | paladin `hand of protection` while it has a patch to end on, the emerge is 10 s off or the plan ends on its own hand, else (always for an `own` plan) `divine shield`, the other as fallback; mage `ice block`; rogue `vanish`; hunter stops, then `feign death` |
| EMERGENCY+8.5 | `anubarak kiter needs freedom` → `anubarak free kiter` | the paladin bot picked for a kiter carrying Permafrost | `hand of freedom` on it before the kite walks it out at 20% speed ([below](#how-the-bots-play-it)) |
| EMERGENCY+8 | `anubarak pursued by spike` → `anubarak kite spike to permafrost` | carries 67574 | heroic: a boost due, at any stage; else walks the plan's track, `MOVEMENT_FORCED` |
| EMERGENCY+7 | `anubarak kiter needs protection` → `anubarak protect kiter` | the paladin holding the kiter's claim | `hand of protection` on the kiter |
| EMERGENCY+6 | `anubarak spike nearby` → `anubarak avoid spike` | unmarked, within 10 yd of the spike or 7 yd of its predicted path (16 and 10 while it outruns the bot), or not yet at its held dodge spot | walks to its held dodge spot, `MOVEMENT_FORCED` |
| EMERGENCY+5 | `anubarak on permafrost` → `anubarak leave permafrost` | no tank, unmarked, no dodge held, no grip duty but `kill`, within 7.5 yd of a patch | walks out ([non-tanks](#how-the-bots-play-it)) |
| EMERGENCY+4 | `anubarak tank needs rescue` → `anubarak tank rescue` | heroic phase 3, a paladin or priest bot; the lowest tank in sight under 35% with no Pain Suppression or Guardian Spirit on it | the first it can cast of `lay on hands` (a full heal; the others only cut what lands), `pain suppression`, `guardian spirit`, over the class ones (`protect party member` waits for a tank at 10%: BT 5:54.5-5:55.7 Felesta under 35% with three ready). No Hand of Sacrifice: the swarm holds the paladin at 5-20%, and BW and BY's four killed their casters 2.5-7.6 s later, Holylight both times |
| EMERGENCY+3.1 | `anubarak burrower casting submerge` → `anubarak stun burrower submerge` | a Submerge caster's stunner | a stun already in reach |
| EMERGENCY+3 | `anubarak burrower casting shadow strike` → `anubarak interrupt shadow strike` | a caster's interrupter | in the cast's last 2 s (a cast of 2 s or less at once) its area stun, else interrupt or stun; out of range, walks in before |
| EMERGENCY+2 | `anubarak penetrating cold self save` → `anubarak penetrating cold self save` | `Swarm`, a non-healer bot carrying Penetrating Cold with a tick due and none of these up; or a bubble up | the first of Cloak of Shadows, Ice Block, Divine Shield, Anti-Magic Shell, Dispersion, Divine Protection, Shamanistic Rage, Barkskin (a tank: Anti-Magic Shell, Divine Protection, a side tank none RAID+6.5 keeps; Forbearance and Hypothermia checked, which `CanCastSpell`'s probe misses), `anub.coldself`; a bubble it cast cancelled within 3 s |
| EMERGENCY+1 | `anubarak lust due` → `anubarak lust` | phase 3, `AnubarakLustOpen`, a living unmarked shaman bot, not Sated or Exhausted | `heroism` or `bloodlust` on itself, whatever it has selected, over the stand walks and swarm heals since it is instant and castable on the move: the class trigger wants the boss selected (BY +33 s, 18 s after the burst opened, the DPS shamans on burrowers and Elemena with nothing) |
| RAID+8 | `anubarak chamber trigger due` → `anubarak send chamber trigger` | before the pull, a living bot inside areatrigger 5475 while he is out of combat, unselectable and carrying 65981 | sends `CMSG_AREATRIGGER` 5475 through its session, one bot per instance a second (`ClaimAnubarakChamberTrigger`), `anub.intro` `sent` ([the pull](#the-room-and-the-pull)) |
| RAID+7.5 | `anubarak kite cat drop` → `anubarak kite cat drop` | a tank (by strategy: a cat DPS with Thick Hide reads as a tank by spec), healer or ranged DPS druid bot in Cat Form, not [held there](#the-kite-planner) | drops the form, past caster form's mana gate; off the GCD, so ahead of the battle res and every heal that won't cast from Cat Form |
| RAID+7 | `anubarak side tank dead` → `anubarak battle res side tank` | the lowest-guid bot druid with Rebirth known and off cooldown (`CanCastSpell` says no in cat or bear form, which the action leaves first), a tank only when no other can, never the pickup tank while he is up or a burrower is on it; a dead side tank's corpse with no self-res pending, else the lowest-guid dead healer bot's (BS: Tree died at 2:14 and stayed dead), so one spent on a healer isn't there for a later side tank | caster form, walks to 26 yd, Rebirth |
| RAID+6.8 | `anubarak main tank bear form` → `anubarak main tank bear form` | the druid main tank bot, alive and unmarked, out of Bear and Dire Bear Form, no battle res of its own due ([bear form](#how-the-bots-play-it)) | `dire bear form`, else `bear form`, over the hold walk, which outranks the class form node (28) |
| RAID+6.5 | `anubarak side tank needs defensive` → `anubarak side tank defensive` | a side tank at Expose Weakness 5+ (67721 remapped: 25-man carries 67847) or under 50%, a physical defensive ready (any in `Swarm`), not one kept | `NextTankDefensive` on self, physical only outside `Swarm`: burrowers melee, so no Anti-Magic Shell (Felesta cast it 5× against them, 2026-10-26), but the swarm was 99k of Felesta's last 117k (CK). **Kept** (`anub.defensive` `kept`): heroic, a pick with a 120 s+ cooldown (Icebound Fortitude, Divine Protection, Survival Instincts, Frenzied Regeneration, Last Stand, Shield Wall; not Vampiric Blood, Barkskin) while the tank is at 50%+, or 35%+ in a phase 1 before its late wave lands (`kept early` under 50%); `anubarak side tank defensive keep` blocks its class nodes of those on the same lines (Icebound Fortitude and Shield Wall fire under 45%), and EMERGENCY+2's Penetrating Cold save skips them (window 78's side tanks spent 16 Divine Protections there at 50%+ in phase 3, 13 before its second wave; with the skip window 80's cast none). From his 50% (user call, 2026-11-04): CJ and CK Felesta spent Icebound Fortitude at his 42.9% and 36.0% at 86-100% and died in phase 3 with it down. From the pull (2026-11-25 test pools): 67 of 85 went at 50%+, mostly on a phase 1's first wave, and all 12 first side tank deaths came with every one still cooling, 11 on a phase 1's second wave. With the keep 4 of 79 went at 50%+, no side tank died with one kept, and the first deaths moved to the first wave after a submerge, the ones spent under 50% on the wave before still cooling. Through `Swarm` too (user call, 2026-11-29): kept only to it, window 70's side tanks spent 25 of 55 there at 50%+, 17 under the first wave, and 20 of 53 first phase 3 side tank deaths came after one; with it (window 73) 7 of 52, the first phase 3 side tank death a median 108 / 79 / 62 s in for A / B / C (window 72 85 / 66 / 71), kills unchanged. At 35% before the late wave (user call, 2026-11-29): windows 73 and 75 spent 93 and 92 on a phase 1's early wave, 70 and 72 at 35-50%, and 8 of 12 and 9 of 13 side tank deaths under the late wave or in the submerge (5 of 8 tanks each, by first death) came with the last spent there; with it (window 78) 27 went there, none at 35%+, and 10 died under the late wave or in the submerge, none with the last spent there. Of its 10 early wave deaths (window 75 3) 9 came with 5+ burrowers on the tank (both sides merged, a late wave carried into the next phase 1), the 10th with Icebound Fortitude spent on the late wave before, none kept; phase 3's first side tank deaths moved from its first wave or before (24 of 52) to its second (32 of 50), the first a median 79 / 82 / 78 s in where one died (46 / 66 / 70). Not at 35% in `Swarm` until its second wave lands (tried one build, 2026-11-29): window 78's 69 pulls cast 99 phase 3 long ones before that landing, 73 at 35-50%; with it window 80's 30 cast 1 of 45 there, but under 35% moments later, 45 of 57 still before that landing, and first phase 3 side tank deaths under that wave went from 63 of 114 to 34 of 55 |
| RAID+6 | `anubarak leeching swarm on tank` → `anubarak tank defensive` | his victim in `Swarm`, a defensive ready | `NextTankDefensive` on self, one at a time: `anubarak swarm tank defensive chain` blocks the pickup tank's class nodes of the [kept](#how-the-bots-play-it) 120 s+ buttons at 50%+ health while one of its own runs (window 52: Shield Wall on Last Stand 5 s into phase 3, both gone by +20 s, dead at +36 s) |
| RAID+5.5 | `anubarak grip frost sphere` → `anubarak grip frost sphere` | a DK with a grip duty | `walk` to its stand, stops and `cast`s Death Grip on the duty sphere, `kill`s it once landed |
| RAID+5 | `anubarak ranged should seed permafrost` → `anubarak destroy frost sphere` | a sphere duty | attacks the sphere, out of reach walks in first |
| RAID+4.5 | `anubarak hop escort` → `anubarak hop escort` | heroic, the escort paladin over 4 yd off its spot (`anub.escort` `walk`/`hold`) | walks there |
| RAID+4.4 | `anubarak burrower lead` → `anubarak burrower lead` | a ranged DPS or healer bot a burrower is on, its side tank over 25 yd off ([lead](#how-the-bots-play-it)) | walks to 20 yd off the side tank, over the target pick: the side tank taunts only within 30 yd |
| RAID+4.3 | `anubarak scarab kite` → `anubarak kite scarab` | every difficulty, a non-tank bot a selectable scarab within 15 yd is on, unmarked, not the escort, off sphere and grip duty, no dodge held, the scarab without Determination, not gathered ([scarabs](#how-the-bots-play-it)) | walks a 10 yd step away from it (`anub.scarabkite` `walk`), over the target pick: every hit adds a minute of Acid-Drenched Mandibles |
| RAID+4.2 | `anubarak cleave buff near burrower` → `anubarak drop cleave buff` | a melee DPS bot with Blade Flurry or Sweeping Strikes on and a burrower in melee reach at its area share ([burrower guard](#how-the-bots-play-it)) | cancels the buff, off the GCD, before the next swing carries it onto the burrower |
| RAID+4 | `anubarak dps target` → `anubarak dps target` | DPS whose `GetAnubarakDpsTarget` pick isn't its current target or its pet's | attacks the pick, pet too |
| RAID+3.8 | `anubarak melee burrower stand` → `anubarak melee burrower stand` | a melee DPS bot on a burrower near a patch, out of reach, within 8 yd of a patch (heroic phase 3 7.9) or 1.5 off its held stand, not dodge-held | walks to its stand, waiting (a walk in flight stopped) while the way crosses the spike's track; under the target pick, so a new focus is taken before the walk to the old one's stand |
| RAID+3 | `anubarak burrower needs assist tank` → `anubarak assist tank hold burrower` | a side tank with a burrower to take, not the pickup tank while he is up | picks up, holds it from its rim |
| RAID+2.5 | `anubarak side tank area threat` → `anubarak side tank area threat` | an unmarked side tank while he is up, a spell passing the [area hit test](#how-the-bots-play-it) | casts it |
| RAID+2 | `anubarak scarab on raid` → `anubarak tank pick up scarab` | the pickup tank while he is down; an unmarked side tank, not the escort, with no burrower to take and no wave due within 8 s, while he is up (heroic also down); a scarab within 30 yd on a non-tank: heroic side tanks only one on a healer, heroic phase 2's pickup tank only one on itself | taunt (not one on itself), attack |
| RAID+1.5 | `anubarak side tank ready` → `anubarak side tank ready` | an unmarked side tank with nothing to take, not the pickup tank while he is up, not gathered, not the escort | attacks a scarab on itself, walks to its rim (else spot); `anubarak side tank follow hold` blocks follow for a side tank the whole pull (it traded 3 yd steps with follow every 1-2 s) |
| RAID+1.2 | `anubarak redirect threat` → `anubarak redirect threat` | a hunter or rogue bot with a [redirect duty](#how-the-bots-play-it), its redirect ready or Misdirection's charges left | Misdirection or Tricks on the tank, then Steady Shot into the dump target |
| RAID+1 | `anubarak engaged by main tank` → `anubarak main tank hold boss` | the pickup tank while he is up | steps out of Permafrost, else leads him in latched legs onto the anchor (round a patch in the way), or from 65 s onto the submerge spot |
| RAID+0.5 | `anubarak raid gathers` → `anubarak gather` | heroic phase 2, not the kiter or a side tank with a burrower to hold or take, no dodge held | walks to its gather slot, round any patch; while the way there crosses the spike's path waits, stopping a walk (`wait`); a melee DPS bot on a scarab within 10 yd of R walks into its reach instead (`reach`) and stays there (`scarab`); a scarab's victim within 10 yd of R takes no walk (`stand`) |
| RAID+0.45 | `anubarak healer stand` → `anubarak healer stand` | a healer bot while he is up, unmarked, no dodge held, off Permafrost, over 6 yd off its stand, no burrower on it (`lead`) | walks there, round any patch |
| RAID+0.4 | `anubarak demonic circle due` → `anubarak demonic circle` | heroic, a warlock bot: before the pull, parked on its stand or not, circle missing, 2+ yd off the room centre or under 290 s, walked there first; while he is up, still, circle missing or under 100 s | Demonic Circle: Summon |
| RAID-0.5 | `anubarak healing stream due` → `healing stream totem` | every difficulty, phase 3, a living unmarked shaman bot with neither its Healing Stream nor its Mana Tide Totem out | the class totem |
| RAID-1 | `anubarak mana top up` → `anubarak top up mana` | every difficulty, an unmarked bot off escort and sphere duty: from his 40% until `Swarm` a warlock under 95% mana and over 50% health, a mage under 60% while he is down; in `Swarm` a warlock under 60% mana with no Penetrating Cold and 1.2k health left after the tap (`anub.topup` `tap`/`evocation`/`none`) | Life Tap, Evocation |
| HIGH+9.5 | `anubarak wave decay` → `anubarak wave area` | every difficulty, a death knight DPS bot while he is up, before the push and the sends | Death and Decay on the wave's [shared point](#how-the-bots-play-it) |
| HIGH+8.5 | `anubarak innervate healer` → `anubarak innervate healer` | heroic, see **Mana** [below](#how-the-bots-play-it) | Innervate, out of a feral form first |
| HIGH+6 | `anubarak shadowfiend due` → `shadowfiend`, `anubarak mana tide due` → `mana tide totem`, `anubarak divine plea` → `divine plea` | heroic, see **Mana** | the class action |
| HIGH+5.5 | `anubarak demoralize due` → `anubarak demoralize` | every difficulty, an unmarked warrior tank bot holding a burrower or him in melee reach with no attack power debuff on it, and within 10 yd plus reach no burrower but its own side's that no tank holds in melee (the shout's threat would pull it; A's main tank had one on a non-tank there in 18% of its window 89 phase 3 samples) | Demoralizing Shout: -410 attack power takes 10.8% off a burrower's hit and 10.5% off his (neither immunity set blocks it). The class shout is the last default action and never got a global cooldown: none cast in window 89's 64 minutes of phase 3 up to the first tank death with a warrior tank |
| HIGH+5 | `anubarak light judge due` → `anubarak judge light` | every difficulty, phase 3, the [light judge](#how-the-bots-play-it) with his Judgement of Light missing or under 3 s | Judgement of Light on him, whatever it targets |
| HIGH+4.5 | `anubarak wave area` → `anubarak wave area` | the same, a ranged mage, hunter or druid on the `aoe` strategy; over its class's own ground spell | Flamestrike (none of its own lying), else Blizzard; Volley; Hurricane, on that point |
| MEDIUM_HEAL+5 | `anubarak penetrating cold on raid` → `anubarak heal penetrating cold` | healer outside heroic phase 3, a carrier below 90% (heroic 70% unless marked, and no heal on the way) or one it can [cover](#how-the-bots-play-it) | on the lowest, the cover, else under that line the first direct heal `CanCastSpell` allows |

No shaman takes Ghost Wolf on the mark: it is outdoors only (Attributes 0x18000 in the server's Spell.dbc,
no `spell_dbc` row), and the floor is an indoor group of `Nd_Argentcrusadecoliseum_Instance.wmo` (group
26336, mogp 0x2805 with no 0x8, WMOAreaTable flags 2), checked unconditionally in `Spell::CheckCast`:
`vmap.enableIndoorCheck` is only logged.

The **pickup tank** is the main tank while alive, else the side tank he is on (a human who taunted
him keeps him, no bot taunts him back), else the first bot side tank; while he is up its burrowers go
to the other side. Target guards zero `TankAssist`
and `DpsAssist` for it while he is up (`anubarak pickup tank target guard`) and for a side tank all
pull (`anubarak side tank target guard`): in the 2026-10-25 wipes a side tank was on him when a wave
landed. `DpsAssist` is zeroed for a sphere shooter and a gripping DK not just waiting on its spot
(`anubarak sphere shooter target guard`): a flying sphere is out of combat, never the dps target, so
assist would swap the shooter off it every tick. Heroic phase 2 zeroes `TankAssist` and blocks
`Taunt` for the pickup tank (`anubarak main tank scarab guard`, `... scarab taunt guard`), so it hits
only scarabs on itself; a **stand-in**'s burrower taunts go out inside the side tank pickup action, which
neither covers. A side tank with nothing to take falls through to
the scarab node, else the ready node. `anubarak control tank movement multiplier` zeroes formation
moves for a tank on him or a burrower.

**Every taunt** (boss, burrower, scarab) first checks `CanCastSpell` and the spell's range:
`CastSpell` selects and faces the target before failing, so a taunt on cooldown would do that every
tick.

**No landing or regroup node**: in the 2026-10-16 kill every bot landed in the pit ([the
pull](#the-room-and-the-pull)). `--pull` reports anyone locked out or never landed.

**Emerge: the pickup tank taunts only off another non-tank, no redirect.** He keeps his threat and
teleports to the spike, so a taunt on every emerge only spends the cooldown, and a taunt hands back
to top threat after 3 s anyway ([thorim.md](../ulduar/thorim.md)).

**Tank patches and the anchor.** Each side has a **spot**, 12 yd either side of the room centre,
(745, 135 ± 12), 24 yd apart (navprobe-clean, bot filter, and so are 16 yd rings round both): side
tanks holding 7 yd inside each patch toward him turn 45° to stand 14 yd apart, their burrowers past
Spider Frenzy's 12 (66129, radius index 32; [below](#how-the-bots-play-it)); home 4 hovers 8.6 yd off
the north spot (17.7 3D) and home 1 13.1 off the south one (20.2), inside Death Grip's 28 (the homes
before core `587eaae63` put the nearest north sphere 26 yd 3D off at ± 12, 33-38 at ± 7, and the north patch came at 0:31 and 1:14
in the 2026-10-26 late wipes); and after a fail on one the spike's restart lane to the gather clears the other
by about 22 yd (13.6 at ± 7). Once one side has a patch, the other's spot is that patch moved 24 yd
toward its own side, so a patch off its spot drags the pair along. Each side latches the patch nearest
its spot within 30 yd and nearer its spot than the other's, never the other side's, re-latching once
it is gone. A gripped sphere's patch is the side's it was gripped for wherever it lands, within 30 yd
of the spot (any distance for a [far grip](#how-the-bots-play-it)) and 20 of the other side's patch: a
gripped sphere drifts back toward its route while it dies, and in 3 of 5 2026-10-26 wipes the north
grip's patch latched south. The anchor is the midpoint of the two spots. Guide: two spheres "one on
Anub'arak's left and one on his right", the boss "perfectly in-between two frost patches". **Until
one has landed he is held where the tank picks him up**: a room-centre fallback dragged him twice
before the patches landed at 9-12 s. With one down he goes to the anchor all the same: held where
picked up, he stood 14-31 yd off the burrowers in the 2026-10-26 wipes. The pre-pull pickup stand is 10 yd west of the
anchor (`GetAnubarakPickupStand`, (735, 135), navprobe-clean), off both spots; he runs in from the
east and stops 17 yd off the tank, about 7 yd east of the anchor, inside the 8 yd that starts a drag.

**Heroic's tank pair is the east one** (user call, 2026-10-29), homes 0 (north, side 0) and 5
(south): pulled in like a refill pair (`PairSpots`, pure, nativetest) to (779.6, 150.1) / (769.8, 121.7),
anchor (774.7, 135.9), R (757.7, 141.7), from the engage. Its grips and shots take only spheres homed
there while one flies, so the other four are left for the kites; the pre-pull side points
are those spots (`GetAnubarakPrepullSideStand`) and the pickup point 10 yd west of that anchor, (764.7,
135.9), not west of the centre, where he was run across the room and dragged back. All three lie 18-21 yd
from his wait point, inside his 23 yd aggro: walking onto his, Bulwark pulled
him at 21-23 yd in Z and AA (2026-10-30), before the player. So `LayoutAnubarak` steps each toward the
centre to 23 + `STAGING_UNPARK` yd off `Locs[17]`: pickup (760.2, 135.7), side 0 (761.7, 142.3), side 1
(761.0, 126.4), not yet navprobed (the old homes' (760.3, 132.4), (760.4, 137.1), (760.7, 128.4) were
clean, bot filter, 16/16 at 3 yd). Normal's are already clear. Heroic's raid waits on the line
from `Locs[17]` to the room centre instead of round it: melee 31 yd off it at 0/±25° ((754.9, 134.6),
(757.3, 121.4), (758.3, 147.6)), just past the tanks and `STAGING_RELEASE_MARGIN`; healers then ranged on
34 yd at 0/±20/±40/±60° and 40 yd at ±10/±30/±50°, all 16 navprobe-clean (bot filter, z 142.1-142.2, plain
paths to the anchor). On the room-centre layout CB/CC melee stood 46-48 yd off him at the engage (first
in reach a median 10.8-15.5 s), ranged 63 yd (15-16 s), healers 61. Burrowers walk 64-105 yd from the west exits to
them (41-63 to the old centre spots). **Heroic refills follow the spheres left** (`anub.spot0`/`anub.spot1`), from once both sides have
held a patch: each sphere's home is its nearest spawn (AnubLocs 4-9) at its first sample, and heroic
never respawns one. After the first pair the four left hover 20-44 yd from the centre, the first
pair's spots 32-82 yd from them (2026-10-26 refills, on the old homes, waited 25-38 s on drift). One
side held: the open spot is on the line from the held patch to the nearest home past it on the open
side (north +y) and 20+ yd off, 20-30 yd out. Both open: the nearest north/south pair of homes 20+
apart, each pulled in until 30 apart. Spots are pulled in to 45 yd from the centre and floor-checked;
no candidate, the rule above. A falling sphere's home still counts and the spots rebuild after the
latches, so the spot it falls for holds until its patch latches. After the east pair, not yet
navprobed: both open homes 2/4, (715.5, 160.5) / (745.0, 155.6), 2.9 yd pulled in each; side 0 open,
side 1 held on its spot, (753.4, 146.8); side 1 open, side 0 held, (756.6, 130.8). Normal keeps the
fixed rule.

**The raid point** (R) is 18 yd off the anchor at right angles to the spot line, on the room centre's
side, west on a tie: (727, 135) for normal's first pair, 21.6 yd from both patches, 8 behind the
pickup stand; (757.7, 141.7) for heroic's, 23.4 yd from both. Rebuilt as the anchor moves while he is up and at the emerge; held from a submerge to the emerge,
except heroic steps it 12 yd straight off a tank patch spent while he is down (within 45 yd of the
centre, on the floor), since the spike restarts from there. It is the healer stand and heroic's phase 2 gather, and the
submerge spot keeps off it ([below](#how-the-bots-play-it)). R for the refill cases above, not yet
navprobed: (727.3, 140.3), (746.6, 124.4), (756.5, 154.2).

**Healer stand**, every difficulty, while he is up: each healer bot (by guid) has a slot on a 3 yd
ring round R, turned until 8.5 yd clear of every patch, else R; over 6 yd off it walks back
(`anub.hstand` `walk`/`hold`). With the tank spots 40+ yd apart (far grips) the healers split by guid
into two groups, each ring 17.5 yd off its side's spot toward R (not toward the anchor, which keeps
them off him), when that centre clears the patches and lies within 36 yd of the main tank: from R a
side tank 30+ yd out is past a heal once the slots spread. A living main tank over 36 yd from the
centre slides it toward him to 36, when that clears the patches and lies on the floor: in 2026-10-28 T
the human took him 45 yd off the healers at R and died 10 s in. With no split and a living side tank in
reach of the centre, as in heroic's submerge drag, only the odd healers by guid slide; the rest stay for
the side tanks. Heroic, from his 35% in a phase 1, it is behind the tank patches ([phase
3](#how-the-bots-play-it)). `anubarak healer stand hold` blocks formation, follow and flee (CC P3: flee
ran Tree and Prayer 35-45 yd off it 4-7 times each); reach spell, reach heal and the burrower lead stay. In the 2026-10-26 wipes healers stood 13-19 yd from the main tank and trailed the
human ([healer engine](../README.md)); side tanks went 15-17 s with no healer in 40 yd.

**A sphere within 12 yd of a side's spot is shot first**, no grip spent. At the pull home 4 hovers
8.6 yd off normal's north spot and home 1 13.1 off the south one; the other four drift within 20 yd of
homes 24.7-43.7 yd from the spots. Gripping first, the north side took the south sphere (old homes).

A side still open is **gripped** while it can be (`anub.grip` 1): a bot DK with Death Grip back within
3 s, the side's own tank if it is one, else the lowest guid holding no tank duty, else, before any
burrower is up, the other side's DK tank; never the pickup tank. It Death Grips (49576, 28 yd 3D) the
nearest flying sphere in reach of the spot, never one within 12 yd of the other side's spot, in
flight to another grip or picked by the other side's DK (two DKs once pulled the same sphere). With
none, it steps up to 16 yd toward the nearest within 44 yd, never nearer the other side's spot, just
far enough to put it 3 yd inside reach (at 1 yd drift broke the cast twice), floor-checked; it casts as soon as the sphere is in reach from anywhere in
that area, stopping first. **The other side's patch-to-be** stands in for its spot throughout: its
latched patch, else its landed grip or its gripped sphere falling (`PatchToBe`; a sphere falling for it
too, for the grip): a side with no such sphere of its own has its spot moved by that sphere's offset as
by a latched patch (heroic's refill spots stay), the stand is pushed out to 25 yd off it while the
sphere stays in reach, and the cast needs the DK 23 yd off it (the 20 yd gap plus the 3 yd landing).
2026-11-04 CF and CG: Obliteration cast 10 yd off side 0's spot 1.5 s after side 1's grip landed,
read against side 1's spot, and landed 18.4 and 19.8 yd off side 1's patch, which never latched; side 0
stood bare 35 s and the sphere stayed a stray between the tank patches. The core lets the grip through (sphere rank 0, no dungeon-boss flag), and
the sphere comes down where the DK stood at the cast, which kills it there. The cast is recorded
against the side read before it, never by re-reading the duty: a recompute after it sees Death Grip on
cooldown and drops the DK, and a 2026-10-26 grip landed with nobody to kill it. **It has landed** once
within 4 yd above that spot and within 3 yd of it, or anywhere within 20 yd of the side's spot and 20
of the other side's patch; the side's shooters join then, unless it sits under 20 yd off the other
side's patch-to-be, where it never latches: that grip failed. Both 2026-10-26 grip failures were casts
mid-walk judged against the DK's live position: the spheres had landed 4.7-5.3 yd behind her.
**No side waits on a cooldown**: with no DK ready it shoots (a 40 s wait left sides bare to
0:40-0:43). **A grip not landed 3 s after the cast fails for its side only** (`anub.grip` 2 while
one waits): the side shoots and grips again once a DK's Death Grip is back. A pull-wide fail left
side 0 bare all of one wipe and side 1 bare 114 s of another. **A far grip** takes the nearest sphere
when every one left hovers past the 44 yd search: a DK with no tank duty first, the side's own tank
only without one since the walk takes it well off its side, walks to a floor point just inside reach (28 yd 3D less 3) on the sphere's side
nearest the spot, turned ±20°/40° off the spike's 16 yd and its lane's 12, and grips as above, or
earlier once the sphere is in reach from a point no farther from the spot than the stand; the patch
serves the side wherever it lands, and the spot and anchor follow it. In 2026-10-27 pull I the last
sphere hovered 60-70 yd off side 1's spot (789-815, 136-165, z 157-165) and the side stood bare 101 s.
From 13-17 yd up one grip gains 0-20 yd: in the evening pulls M and N it landed 46-49 yd off side 1's
spot, about 70 from side 0, and side 1 lost its tank in both (N: then side 0's, then the raid); in N
the stand, read off a sphere rising past z 165, walked Obliteration 53 yd out to 8 yd under it.

**A relay grips it again** (`PlanRelay`; `RelayPosts`, pure, nativetest): a landing over 20 yd off the
spot gets a next link, the side's own DK tank first (its burrowers walk with it, its pickup keeps
Death Grip), else the lowest-guid DK bot with no tank duty, never the pickup or the other side's tank,
Death Grip back within 3 s. It posts 25 yd from the landing toward the spot (the spot when nearer;
turned ±20°/40°; on the floor, 8.5 yd off every patch, off the spike's 16 and its lane's 12) while the
link before walks out, and grips once that one has landed and the sphere is in reach from a point no
farther from the spot than the post; low, it is about 24 yd more. Until the last link lands the DKs
before it hold and nobody hits the sphere. A link that dies, is marked, loses its grip or hasn't
gripped 3 s after the landing (the sphere rises back out of reach in about 4) drops the relay, and the
sphere is killed where it is. A side tank linked in holds where it grips from.
**A grip can pull nothing**: Death Grip 49576 is magic-class and can miss the hit roll (sphere level
80, burrower 82). Over 29 instance-39 traces a 49576 with no triggered 49560: Felesta 11 of 121,
Obliteration 1 of 46, Deathsong 1 of 8. A grip whose sphere is not 3 yd nearer the DK 0.6 s on took
no pull (one that takes jumps it 20 yd in 120 ms): a relay link's lets the landing before it stand
(`anub.relay` `miss`), so the next link grips from there or the side kills it there; a first grip's
goes back to picking a DK at once. In 2026-10-27 night Q P1c Felesta's link pulled nothing, the relay
waited, its shooters only take spheres within 20 yd of the spot, and side 1 had no patch for 54 s. Without even that the DK keeps its duty and the side's shooters take any they can; a 12 s idle
hand-off to the shooters alone left the north side bare 40 s. Refills come only while he is up: nobody leaves the gather. Until the kill,
`anubarak grip spot hold` blocks `reach melee`, set behind, flank, formation, follow and charges, so
the DK stays where the patch belongs; one waiting on its spot hits him from there. A DK owed a grip
keeps Death Grip out of its burrower pickup, and `anubarak grip reserve` blocks the DK rotation's
`death grip`, which spent it on burrowers at 0:09 and 0:56 in a 2026-10-26 wipe. `anubarak side tank
grip reserve` blocks it for a side tank all pull too: the pickup casts its grip directly, and the
rotation's yanked a burrower Felesta had just Dark Commanded (2026-10-26, 0:08.7). `anubarak side
tank righteous defense reserve` likewise blocks the class chain's `righteous defense`: it taunts
everything on its friend, and off the main tank it took him twice in a 2026-10-26 wipe, the side tank
dying to him at 3:32.

**Shooting** a tank patch otherwise takes a sphere within 12 yd of the spot at once, else after 10 s
the nearest within 20 yd, never one within 20 yd of the other side's patch, its gripped spot or its
shot sphere; the pick is latched while it qualifies. In the 2026-10-25 wipes the nearest sphere
swapped every tick, the two shooters split, and both shot spheres landed 31.5 yd out, past the latch.

**The main tank never stands in Permafrost.** Within 7.5 yd of a patch it first steps to the nearest
spot 8.5 yd clear of every patch, inside both combat reaches (16.5 yd) when one is (`stepout`): slowed 80%, a
2026-10-25 submerge leg crawled at 0.9 yd/s and he went down 0.7 yd from a tank patch. `anubarak pickup tank stand
guard` blocks tank face while a tank patch is latched: it walks the tank round him through whichever patch lies
on the way.

**The drag is one latched leg, planned on a still boss** (`GetAnubarakDragLeg`). He starts only past
17 yd and stops at his next recheck wherever he is ([how he follows](#timeline)), so re-planning
every tick against a 2 yd arrive overshot and turned him back: 17 legs, 163 yd and 9 reversals in
phase 1 of the 2026-10-16 kill, 11, 113 and 8 after the emerge, and 216 `reach melee` ↔ `set behind`
flips. A leg is planned once he has stood still 500 ms, past that recheck, more than 8 yd from the
point (4 yd in the submerge window). Still means not `isMoving` and drifted under 0.3 yd: `isMoving`
can miss a short step between two reads. The tank spot lies on his ray to the point, C + max(D − E, 0) / k
out, all read live: C both combat reaches plus `CONTACT_DISTANCE`, k his run speed over the tank's
backward speed (backing up keeps its front to him for parries and blocks),
E his speed × 0.2 s (half his 400 ms recheck, on average), D his distance to the point; floor-checked; no leg if that pulls it inside
C or puts the tank's spot within 8.5 yd of a patch. A tank whose walk there passes within 7.5 of one
first steps round him (`prestep`; `DragPreSteps`, pure, nativetest): the nearest floor point 3, 2 or
1 yd inside his 17 yd chase start, so he stays put, 8.5 off every patch, with the walk there
and on to the spot clear; dropped if he moves meanwhile or after 6 s. In 2026-10-27 N P1b the
step-out left the tank 7.6 yd from side 1's patch on its far side from the anchor, every leg crossed
it, and he was held 56.3 s, 27.4 yd off the anchor (12.3% of him that phase 1). The line between the
patches is all Permafrost, so with him over 8 yd off the anchor the hold tries it, then points 4 and
7.5 yd off it toward his side, then for each patch within 11.5 yd of his line to the anchor points 12
yd either side of it, square to the line, the nearer first, 8.5 clear of every patch (`DragDetours`,
pure, nativetest); and once he has stood there 5 s with no leg, an 8 yd ring round the anchor at 45°.
**On the anchor only the anchor is offered, so no leg**: with the detours offered there too, a patch
within 11.5 yd of it (tank patches under 23 yd apart, or him a step toward one) sent him 14-26 yd off
and back all phase. Windows 91-93 had such a leg before phase 3 in 66 of 188 pulls, and six or more in
15: 8 of the 11 pulls with a third submerge and 7 of the other 177 (one P1: four, and he walked 196 yd
in 14 legs, 41 s off the anchor, 21.5% of him against 26-28%). He surfaces where the spike was (66170):
at 4:44 of 2026-10-27 pull J it ended past side 1's patch on
the line through both, every leg crossed that patch, and he was held there 65 s, 38.9 yd off (4% of
him that phase 1, melee 154 s in Permafrost). A latched leg comes back whatever the point. A leg ends once he is within 4 yd of the point;
else it stands until he has followed and stood still 500 ms, or for 6 s, and is then judged like a
new one. A moved point (the submerge window opening, a patch re-latched) is judged only then, never mid-walk. The action returns true only on the tick it
issues the walk, so threat abilities get the ticks while he follows, and `anubarak boss drag hold`
blocks `reach melee`, set behind, tank face, formation, follow and charges while the leg is in
flight: any other walk replaces the leg's, and he stops wherever the tank stops. Only the hold action
calls `GetAnubarakDragPoints` (it times the stall) and `GetAnubarakDragLeg` (it latches the leg); the
block reads `IsAnubarakDragInFlight`, a pure read.

**From 15 s before he submerges** (`ANUBARAK_SUBMERGE_PREP_LEFT_MS`) the point is the spot nearest the
tank, within 40 yd of it and 40 of the room centre (navprobe-clean to 45, 16/16), 30 yd from every
patch, else 25, 20.75 (11.5 + 5.25 + the 4 yd done radius), 16.75; within the nearest clear ring, the
one toward a point 40 yd past the tank, away from the tank patches. Every difficulty, first 25+ yd from
R with its line to R passing every patch by 14.5, so the spike starts away from the raid and its run
there spends none, about (712, 156) or (712, 114) for the first pair; dropped when nothing passes. At
the 2026-10-26 heroic submerges 10-13 players stood within 20 yd of where he went down, and 3 of 4
first kites started with the spike within 12 yd. **Heroic drags him farther** (user calls, 2026-10-29
and -30; `FarSubmergeSpot`): searched from 40 s left, the point every 15° on the 45, 40 and 35 yd rings
within the drag's 36 yd of him ((18 - 3 - 3 s) × 3 yd/s), farthest from R in 5 yd bands, nearest the tank
on a tie, 50+ yd off R first, the same patch clearances and line to R, on the floor; none, the rule
above. The drag leaves the anchor with under 18 s left, later once the walk there (distance / 3 yd/s
+ 3 s + 3 s for one Freezing Slash stun, every 21-28 s, user call 2026-11-10) takes less: CR 1:05.97
pre-stepped round him, a stun 1:07.4-1:10.4 and a 2 s `subhold` left the leg 6.2 s before, and he went
down 15.4 yd off its r21 spot, 13.1 yd from side 0's patch (40 heroic submerges on disk: 0.4-6.3 yd but
CR and one 11.3); expected 28-35 yd off R, about (762, 165) or (762, 105). In 2026-10-30 Z it left
at 40 s (84 yd / 2 + 3 = 45 s), the backpedal legs made 3.0-3.6 yd/s net, he went down 68-70 yd off
the gather 10-17 s early, and 3 of 4 side-tank deaths came in the drag, 2 of 4 healers 35+ yd off the
side tanks. The pickup tank's tick searches it, latched for the window, redone
once a patch lands closer than the clearance it was found with; each search writes `anub.subspot`. With no patch alive or no spot clear,
the anchor rule applies. The drag there also tries points 12 yd either side of each patch within
11.5 yd of his line to the spot, nearer the spot than he is (`anub.pickup` `subhold` when none gives
a leg): in 2026-10-28 S P1b the tank's walk crossed a patch, no leg went out for 15 s, and he went
down 41 yd off the spot, 9 yd from side 1's patch, which the first kite spent 3 s in. At 20.75 he went down 18.9-25.5 yd from the patches in the 2026-10-26 wipes,
the spike starting close enough to spend them.

**DPS bots hold off him near the tank's threat** (`anubarak threat cap`, Onyxia's hold): while he is
up and his victim is a tank, a DPS bot from 90% of that tank's threat until under 80% loses its
spells and melee on him and its area damage within 30 yd of him; heals pass. Threat is read off his
threat list, never the `threat` AI value, a uint8 share that wraps past 255%. No bot has a threat
brake ([pitfalls.md](../../engine/pitfalls.md)), and in both 2026-10-16 kills Angry pulled him and
died to one hit (5.6 s, the tank still walking, 32.6k; 13.7 s, 33.1k). White swings go on:
`Attack()` starts auto-attack itself, so the hold zeroes only actions. The same 90/80 latch runs per
DPS bot and burrower whose victim is a tank (`anubarak burrower threat cap`, every phase): its actions
on that burrower and its area damage within 10 yd of it or its target with one there. A bot capped
on its side's focus drops it from its pick until freed, a ranged one the other side's too
(`anub.dps` `capped` once it falls to him): a melee bot's white swings and procs, and a ranged bot's
Auto Shot (it keeps firing at the old target until the pick moves) and pet, still pulled burrowers
off. BZ's reset: Trueshot's Auto Shot took side 0's #131 22 yd off its patch, it burrowed at its 30 s
check and came back full onto Felesta with wave 2 (CA cap verdicts: Trueshot 61, Obliteration and
Smartface 15, Justice 12).

**Taunt guard.** `anubarak taunt guard` blocks `Taunt`, Righteous Defense included, while the bot's
current target is him and his victim is another tank, a human included; the pickup tank's own taunt
off a non-tank or a bot side tank is direct and unaffected. He obeys taunt DR, and in phase 1 of the 2026-10-16 kills
the bot main tank taunted him 7 and 15 times (2 and 6 Righteous Defense) through the paladin's
generic `lose aggro` taunt, trading him with the human tank. `anubarak tank snare taunt guard` blocks
a warrior's `taunt on snare target` and `heroic throw on snare target` for a side tank or the pickup
tank, every difficulty: they taunt anything chasing a non-tank, so in window 52 toc5's re-pull warrior
side tank, under burrowers, took him off a warlock and died to two hits of 43-56k, and A's main tank
took a burrower.

**Burrowers are held on Permafrost in every difficulty**, since the script's submerge rule is not
heroic-gated (guide: "bring burrowers to your designated frost patch"). **Each belongs to a side**
(`anub.bside`), once per instance per ms: up to two on a living unmarked side tank stay with it, so a
side tank never taunts those off the other, and a third goes to the other side while it has fewer;
the rest go by exit, at most two a side while both side tanks
are usable, and a dead or marked side tank's to the other (a marked one only exists in phase 2) or to
the heroic phase 2 **stand-in** (below). A
human side tank's still loose 5 s after it came out goes to the bot side tank, past two: three on one
patch frenzy (3 times a pair's swings), but none eats a healer. `anubarak no ghouls` blocks `army of
the dead` all fight: its ghouls taunted burrowers off the side tanks and the patches, where one submerged to full. `anubarak tank
sacrifice hold` blocks a tank's `hand of sacrifice on party` all fight (BT 5:58 Bulwark, under two
burrowers, took Mighty's hits), and `anubarak swarm sacrifice hold` everyone's in phase 3 (see EMERGENCY+4).
`anubarak hand of protection reserve` blocks the class `hand of protection on party` all fight, keeping
the hand for the kiter. A side tank attacks the burrower on it, else its side's loose one, one hitting a healer first, then the
nearest its patch, and picks a loose one up even while holding one: Righteous Defense on whoever most
of them hit, unless he is on them, they are a side tank, or it would leave the tank past two, the other side's on
them counted (it taunts all three attackers: in 2026-10-28 R and S it put three on the tank four times,
three fatal; CR 4:55.891 it took two of side 1's off Elemena at 100%, Felesta's taunts were down, and
Bulwark died under four 5 s later). Under 50% outside the swarm only its own count (user call,
2026-11-10: 2026-10-30 BD 6:25, held back for the other side's, it reached Elemena 0.3 s after she
died). Then Challenging Roar or Shout with
two within 10 yd, none of the other side's and him past 10 yd plus his reach, the class taunt, then Feral Charge,
Intercept, Avenger's Shield or Death Grip, each gated on `CanCastSpell` and reach; else it walks in,
except, in phase 3 or waiting at its **meet** (below), to one on it or still running (its victim out of its melee reach),
in phase 3 also to one over 40 yd from its hold:
`anubarak side tank swarm leash` blocks `reach melee`, `reach spell`, set behind, flank, formation and charges (its
own Feral Charge and Intercept wait too), since the raid stands behind the patches and the burrower comes in anyway;
with none on it the tank walks to its hold. Running out let no taunt go earlier (window 104: the first one taken at 32
yd, the tank 1-3 yd off its stand), but the walk, booked to its end, took it 16-17 yd off (median of 300 pick-ups) and
back with both behind it. At the first phase 3 wave of CI, CJ and CK that walk left a side tank 2.7-5.1 s with under 2
healers within 40 yd (CK Felesta 27 yd west under Penetrating Cold and the swarm, no heal for her last 4.5 s; CI
Bulwark, dead 3 s after), and from the hold the taunt went at the same moment. With only `reach melee` blocked and
only before the taunt, CL and CM Bulwark still walked 13-18 yd on `reach spell`, then ~16 yd more on `reach melee`
once his taunt landed, to ~33 yd off his hold and 40-59 yd off all four healers (CL 8.4 s under 2, at 8% at 7:17.9; CM
1.3 s).
Righteous Defense and the class taunt wait until the burrowers they take are within 40 yd
(`ANUBARAK_TAUNT_ARRIVE`, `anub.sidetank` `far`), unless the player hit is under 50% outside phase 3 (the
swarm holds everyone under it: CK 6:20.9 Righteous Defense from 64 and 87 yd sent side 1's wave to
Holylight): a taunt lasts 3 s and
they close about 13 yd/s, so from farther they arrive as it ends and go to the healer with the most threat.
BV, BW and BY: Righteous Defense within 40 yd kept 21 of 26, beyond 7 of 38 (cast as the wave came up,
58-105 yd off); side 0 lost 55 burrowers within 15 s of coming up across BU-BY, side 1 16. In
the 2026-10-25 wipes burrowers were on a tank 18-41% of their life and two warlocks died to them in
every pull. It walks to its **hold** only once its pick is on it; an untaunted
one is attacked in place, since walking off leaves it on its victim and the patch walk and reach
melee trade the tank back and forth. A held one still on its taunt (any `SPELL_AURA_MOD_TAUNT` it cast)
is its target first, and the walk waits while that one is out of melee reach: a taunt holds 3 s, and in
CI walking off left Felesta 5 of 9 lost taunts with no hit inside them (0:10.4 Dark Command from 32 yd,
it went to Mighty and killed him and Assasin). It skips the walk (and the ready node's) only while the spike
could reach the hold within the walk plus 2 s (distances over speeds), where the dodge would walk it
straight back out; a veto on the spike's lane crossing the hold, however far the spike, kept side
tanks 7-18 yd off at three phase 2 starts of the 2026-10-26 late wipes, each losing a burrower to a
submerge. With nothing to take it stands on its hold (`anub.sidetank` `ready`), hitting any scarab
on itself, which Permafrost slows there, and in normal phase 2 the scarab node is the main tank's only.

**The hold is the patch's rim toward him** (`GetAnubarakSideTankHold`): 7 yd from the centre toward the anchor
once every burrower on the tank carries Permafrost, the centre while one doesn't, so it trails in; no patch
latched, the spot. Burrowers stop about 5 yd short of their tank (median 4.7, p95 5.5), on frost (9.4 yd reach)
from every exit, with melee room outside the 7.5 yd slow. Held at the centre they sat on the exit side, the far
side from him, and melee crossed the patch: 216 and 462 s slowed in the 2026-10-26 late wipes. The rim is not
floor-checked (read every tick; it lies between patch and anchor). Patches under 28 yd apart turn both rims
toward R's side of the line between them, his while R is unset, by the smallest 15° step that puts the two holds
14 yd apart, at most straight apart (`SideHoldDirs`, pure, nativetest). Not toward him: held on the anchor he
stands on that line, and judged by him the holds swap sides each time he crosses it, 61 times in window 66's
phase 1s with patches under 28 yd apart (toc18's side 0 walked between its two at 3:08 and 3:16), and in their
phase 2s he sat on R's side. A turned rim is floor-checked, else the centre. A burrower stands up to 3.5 yd off
its tank on any side, so the holds decide Spider Frenzy, not a burrower point on the rim line: window 66, with a
burrower within 7 yd of each side tank, one of each side's sat within 12 yd of the other's in 11.4% of samples
with the tanks 8-10 yd apart, 2.5% at 10-12, 0.7% at 12-14 and 5 of 20,663 past 14 (`--frenzy`). The old test,
those burrowers 4 yd in 14 apart, left patches 22-28 yd apart facing each other: toc24 P2's holds stood 8.4 yd
apart, the sides' burrowers within 12 yd in 106 of 116 samples, Toctaz dead at 1:36. In 2026-10-28 S P1b a
refill fell 17.7 yd from the other side's patch (the shot's 20 yd floor holds on the flying sphere, which drifts
as it falls), the rims faced each other 3.7 yd apart, the two sides' burrowers were within 12 yd in 99 of 200
samples and the side tank died twice. **Heroic phase 2:** a side tank with no burrower of its side to hold or
take gathers with the raid and walks back at the emerge, since one standing on its patch walks a spike that
marks it into the patch.

**Patches 27-34.5 yd apart bring the two pairs together** (user call, 2026-12-22, every difficulty; `NearHoldsOf`,
pure, nativetest; `anub.near0`/`near1`), about 17 yd apart, so one 8 yd area spell (11 yd to a burrower, 23 to him)
reaches all four and him. A side tank waits for its wave at the **meet**, (gap - 17) / 2 + 3.2 yd from its patch's
centre toward the other's, at most 11.2. Once every burrower of its side is within 6 yd, one of those is off the
ice, or 4 s after the first, it backs up to 3 yd from the centre. A burrower follows only a tank over 5 yd off and
stops 5 yd short, so the pair stays about where it met the tank, on the ice (8.83 yd at most) and on his side, and
the tanks part to 25 yd. One off the ice within 6 yd still draws the tank to the centre until it is on it. The rims stay for the late
wave and a side without a usable tank; the sends keep their own hold.

The core's chase rule replayed on 140 real pick-ups (30 pulls at 25H, patches 20-42 yd apart, 10 pulls in the range;
it gives today's rims back within 1.5 yd), the 52 in the range against the rims: pairs 18.9 yd apart (26.2), all four
in one 8 yd spell's reach in 88% of waves (6), no opposite two within 12 yd, a pair settled 18.8 s after it landed
(14.7). Live, all four were in reach in 10 of 16 waves at 27-31 yd and none of 14 past 31. Under 27 yd opposite
burrowers come within 12 yd (26 yd: 4% of the time) and the rims already hold the pairs 20-25 apart; past 34.5 the
ice ends first (35 yd: 26% of waves, 37: none). Rejected: standing still at the meet (settles no sooner, the tanks
13 yd apart); backing up to 4 yd and to the centre for a burrower still walking in off the ice (31% of waves).

**Heroic phase 2's stand-in** (`anub.standin`, user call 2026-11-29): while he is down and exactly one
side tank is dead or marked, the main tank, alive and unmarked, holds that side. `UsableSideTank` and
`GetAnubarakBurrowerTankSide` read it as that side's tank, so the side's burrowers go to it, held on that
side's hold, not to the other side tank: four in one frenzy swing 8 times a held pair, and in window 66
the other side tank died 5.1 and 5.6 s after the second submerge's first mark (toc7, toc26) and 3.1 s
after the first side tank death (toc5). It ends at the emerge, once that side tank is usable again, or
with the main tank dead or marked; its burrowers are then loose, for their side's tank or else the
other. While any is on it the main tank neither gathers, walking them into the raid, nor battle-reses,
a bear leaving its form under them. Normal keeps the old hand-off: its main tank picks up the raid's
scarabs while he is down, and a wave has one burrower a side.

**It backs up to its hold** (`AnubarakSideTankBacksUp`, `anub.backup`) while every burrower on it
carries Permafrost and more of those within 8 yd lie behind the walk than ahead (`BackUpKeepsFront`,
pure, nativetest): `MoveTo` `backwards = true` keeps them in its front 180°, the only arc a player
dodges, parries or blocks from (`Unit::RollMeleeOutcomeAgainst`; none while it casts either). A walk
to the centre (one off Permafrost) runs forward: frost first; once waves are sent under (`AnubarakLeadsBurrowers`)
it backs up off Permafrost too. Before it, in 12 pulls of the 2026-11-25
test pools a burrower stood behind a side tank 29% of their contact, 95% of that on a hold walk and
about half on the 7 yd crawl to the rim under the patch's 80% slow, landing 0.61 hits a second against
0.34 walking and 0.29 standing with it in front (CT, CU, CV: 21%, 0.51, 0.36, 0.23). Backing up runs at
`MOVE_RUN_BACK` (4.5 against 7), so a walk takes 1.56 times as long; `AnubarakSpikeReachesFirst` times it
at that speed. In the 12 pulls after it a backed-up walk landed 0.28 hits a second, as standing does,
but behind time only fell to 22% and the landed rate held (0.36 against 0.38): a `back` decision
doesn't reach a forward walk the move gates hold (`IsWaitingForLastMove` at the same `MOVEMENT_COMBAT`
priority, `IsDuplicateMove` for the same hold, neither comparing `backwards`), so 38% of the walking
under it went forward at 0.69 a second; centre walks added 9.6% of contact at 0.64. Left so (user
call, 2026-11-25): a flip re-issues no hold walk.

**The test pools' side tanks avoid as well as the user's.** Standing with a burrower in front, 0.55 of
its swings landed in those pulls and in CT, CU and CV alike (read off the gaps between one burrower's
landed hits, 1.22 s a swing): pool paladins 0.51-0.54 against Bulwark's 0.57, blood DKs 0.45-0.56
against Felesta's 0.50, bears 0.51-0.63, warriors 0.59-0.62. A hit at equal Expose Weakness is within
13% of theirs, and no tank's hits cluster at twice the median, which a tank under the defense cap
would show: burrowers are level 83. The pools' extra landed hits are time with a burrower behind
(above) and more swings a second in front (0.29 landed a second against 0.24 at the same 0.55). By
class the bear takes the most: burrower damage a contact second before phase 3, over 30 pulls of
2026-11-25, bear 6.1k, warrior 5.1k, blood DK 4.5k, paladin 3.5k (Felesta 3.7k, Bulwark 3.0k), and a
bear side tank died first in 17 of the 20 pulls with one; CT, CU and CV had their bear, Ecoterrorist, on
him.

**Side tanks spend their area threat** (`anubarak side tank area threat`, `anub.saoe`). Taunts took
burrowers back in a median 0.4-0.9 s of 24-33 pull-offs a pull (2026-10-30 BA-BE); "medium aoe" needs
3 enemies within 8 yd and a side tank holds 2, so it cast Blood Boil never and Death and Decay 4-8
times a pull. While he is up an unmarked side tank with both its own burrowers (`anub.bside`) within
15 yd casts the first known, ready spell whose hit set holds both and none of the other side's, and
him only under the cap (ground areas first, the most threat):

- round a point: death and decay at the pair's midpoint shifted 0-6 yd away from him, within 30 yd;
- round the caster: consecration, blood boil, thunder clap, swipe (bear), holy wrath;
- round its diseased target: pestilence;
- bouncing chains, 3 targets, each jump to the closest to the last hit within the jump plus both
  reaches: hammer of the righteous (10 yd), avenger's shield (7.5; `SPELL_ATTR4_BOUNCY_CHAIN_MISSILES`);
- caster chains, 2 targets, the closest to the caster in its front 180° within 10 yd plus both
  reaches: heart strike, cleave.

The core takes a creature into a player's area within the radius plus its combat reach
(`Spell.cpp`), his 15 (`creature_model_info` 29268), so he is inside any area centred within 23-25 yd
of him: in BD side tanks stood a median 7.8-9.8 yd from him, 3 from their own burrowers and 14.6 from
the other side's. Radii come off the spell, so glyphs count; an 8-10 s ground area counts the others
3 yd farther out. A ground area (Death and Decay, Consecration) goes, in the boss action and the class
rotation alike, every phase, only with the side tank within 3 yd of `GetAnubarakSideTankHold`
(`anub.saoe` `walk` while that holds it): in CD, CE and CH 10 of Felesta's 22 Death and Decays, cast
with both burrowers on her at the pickup, sat empty half their 10 s or more as she walked 17-23 yd to
her patch. A spell goes only with its runes ready (its `SpellRuneCost`, death runes covering any type;
`anub.saoe` `runes`), since `CanCastSpell` skips power: in CI Felesta reached her hold 15-18 s into each
wave, her rotation spending each rune as it came back, and picked Death and Decay 27 times there, cast 4,
failed 21; Blood Boil failed 20-42 a pull in CD-CI. A Cleave queued for the next swing isn't picked again
(`queued`), and `anubarak side tank area guard` keeps `heroic strike` from replacing it: re-picked each tick
it went out 196 times a contact minute (window 91) and left B's side 1 warrior 17 global cooldowns a minute,
Shield Slam 1.9 and Revenge 1.2 of them (A's warrior, on him: 33, 9.9 and 6.7). Burrowers, scarabs and he are undead. **The cap** (`AnubarakSideTankBossCapped`)
runs from 70% of his victim's threat on him until under 60%. `anubarak side tank area guard` zeroes
the class rotation's spell from that list failing the same test (one own burrower is enough: Heart
Strike on a lone one is still its best threat), and any
other area spell with one of the other side's within 10 yd plus its reach of the bot or its target.

**DPS target directly, no raid icon** (`GetAnubarakDpsTarget`, DPS by `IsToCDpsBot`, only while
he is engaged).

**DPS split by side** (user call), every difficulty: the living DPS bots of each role by guid serve
side 0 and 1 in turn (`anub.dside`), split again at each wave so a death rebalances. Each side has its
own focus over the burrowers `anub.bside` gives it (`anub.focus0`/`anub.focus1`). In the 2026-10-27
wipes one raid-wide focus switched sides 24-30 yd apart 13-25 times a phase 1, and the 7 melee walked
1,466-1,497 yd each a phase 1 (`melee burrower stand` 763-1,010), moving 24-58% of it; he lost
13.7-24.8% a phase 1 across five pulls, and a kill needs about 20 by Berserk.

**Heroic phase 3's ranged leave the split** (user calls 2026-11-30, `GetAnubarakRangedSide`): each takes the
focus of the side whose usable tank holds more burrowers within 12 yd (`anub.dps` `more`), on a tie the weaker
tank's (paladin strongest, then death knight, warrior, druid; `weak`), else the other side's (`rest`), all ahead
of a scarab; a tie of one class or with a side tank dead or marked: the split. **A side whose tank holds fewer
than two** is left to its melee and the ranged go to him, unless none of its melee has a stand on the focus or
waves bring one a side (10-man). Its melee take that last one (`last`, over the Berserk pace) once nothing else
of the side is up, or under 50%. A held pair swings 4 times as much as one ([Adds](#adds)), a tank dies under
one never (6,591 s in window 97 up to the first tank death), under two 0.4% a second (38 in 9,249 s; paladin
0.14, death knight and warrior 0.73), under three 5.6% (11 in 198); each burrower death idles the 8 ranged on it
about 2 s, so the last one costs more than it saves. With all ranged on the side holding more and no such limit
(window 97 against windows 91 and 92's split): tanks lived 8-14 s longer in A and C, 33 in B, the raid dealt 3%
less, kills no better.

**The ranged leave the split in every phase while one 8 yd spell reaches every fought burrower** (`anub.together`),
picking a side as above without the fewer-than-two rule. Melee keep their side: all four are never in their reach.

**Ground spells go on the wave's shared point** (`GetAnubarakWaveArea`, `anub.area`), at any patch distance: of the
circles over the settled burrowers the one with the most of them and him, at least three and more than any on one
side alone. Not with a burrower the burrower guard protects (unsettled, or this bot capped on it) in its reach, nor
while capped on him, on a sphere or grip duty, under the push or once waves are sent. The class's own cast lands on
its target, one pair and him.

**From his 22% heroic phase 3 sends its waves under** (user call 2026-11-30; `AnubarakSends`, latched at the
first read of 22% or less, `anub.sending`). Killing a wave is 3.0M, 41% of the raid's damage; off Permafrost
under 80% it burrows for 35 s and comes back full. A burrower up since the latch, or one gone under since, is
**sent** (`anub.sent`): no one's focus, the melee stay on him. One up before it dies on its patch as before;
once its tank leaves the patch under new ones it goes under for free.

- **Hold** (`anub.sendhold0`/`1`; `AnubarakSendPlanner.h`, pure, nativetest): the tank picks a landing wave up
  at its **meet** (`anub.sendmeet0`/`1`, `PickMeet`), near its usual rim, where its taunts arrive (a taunt over 32 yd
  off is lost as it runs out, at 3 s, in 30%), and once each has stood within 8 yd of it, or 14 s on, leads them,
  backing up, to a point 16-22 yd off its patch, 16 off every patch, 19 off him and his anchor (his melee's area, a
  chain from him reaches 23), 34 from every healer's stand, the two 24 apart (Spider Frenzy), off the raid's stands,
  the shortest walk: 23 yd at most in window 97's layouts, which had one at 136 of 141 landings (looser limits took
  the rest). The meet is 9 yd off the patch's centre (clear of its slow), on the rim's bearing turned towards the hold
  just until the straight walk between them stays 8.4 off every patch (window 104's layouts: 10 degrees median, p90
  89); with none, or an older burrower still to die on the patch, the rim. From the rim and from further out it led
  them round or through its own patch with its back to them: 17 of window 104's 40 first tank deaths after 22% (a DK
  under two 3.4% a second walking, 0.9 standing; a burrower behind a walking tank landed 0.4-0.7 hits a second, 0.23
  in front of one standing). A walk the patch cuts goes by the meet. On the hold it waits for them, back on the meet 8
  s before a landing unless it holds one of an older wave. Picked again when the side's patch moves 3 yd, a patch lies
  within 14 of it or on the walk; with none, the side is killed as before.
- **When** (`Need`): the ranged send one only while its tank would otherwise have more than two: those up, plus
  those back within 8 s (33 s after it went under), plus the next wave's when it lands within 12 s. So a pair is
  held until the next wave is due, both go, and they are back 23-35 s into it, as that one's go. Sent at once
  (contact +6 s, four sends of about 4 s each) a wave is back as the next lands: four on a tank. Replayed with
  the death rates above from 19.7%, kills of 100: killing waves 2, sending at once 7, so 57-67. Nothing is sent
  at 4.5% or less or while the wave is left (`p3wave`). A side with no usable tank sends everything it has.
- **Where they stand decides, not who holds them** (the same with or without a player): one on Permafrost within 8 yd of its
  tank, the tank due at the hold and no 3 yd nearer it for 12 s, standing or moving about (`anub.sendfrost`), is killed
  as before until off it; off Permafrost it goes under. A human side tank is only told where to hold: a raid line with
  the yards and bearing off his patch and a minimap ping, as he is due there and every 10 s while he holds one over 8 yd
  from it (`anub.sendtold`). A bot's walk always gains on it; standing, a bot waited 10.5 s at most in window 104.
- **Who**: per side one job (`anub.send0`/`send1`), settled and at 80% or more, the lowest, kept until under
  80%; the side with more up first, on a tie the weaker tank's. By guid one ranged bot per 11k left to 80%
  (`send`), the rest on the other side's job, else him, so the last shots aren't wasted. DPS area damage stays
  off one not due (`AnubarakSendKept`).
- **Nothing pins one up**: for 4.5 s after it drops under 80% off Permafrost and while it casts, the burrower
  guard holds every bot's stun and knock back at it and area ones within 10 yd of it, Submerge duty and Shadow
  Strike's area stuns leave it, a side tank neither picks it up nor casts its own Holy Wrath by it. A broken
  cast comes again 16 s on: of window 97's 121 stopped in phase 3, 72 had a listed stun, the rest mostly
  Shadowfury, Holy Wrath, Kidney Shot or the raid's end.

First match:

1. a player's skull on him, a burrower or a scarab, alive, in combat, selectable and attackable;
   never a sphere, which heroic has six of for the pull;
2. heroic phase 2, a gathered melee bot: the nearest scarab in its reach or within 10 yd of R;
3. a melee bot: a burrower within 10 yd on a non-tank, any side, whose side has no usable side tank
   to taunt it back (`loose`; with one, BK and BN melee spent 14-35 s each on burrowers no tank held,
   the whole group after one on a healer, the side tank's taunt back in 0.4-0.9 s);
4. its side's **focus** whenever one qualifies (below), he up or down: no rate test, since a cycle's
   8 burrowers × 753k and 14 scarabs × 212k are fixed; what dies in the submerge costs him nothing,
   so phase 1's late wave waits for it (below, [Known gaps](#known-gaps));
5. once he is up, the nearest leftover scarab, within 10 yd for melee, 30 for ranged ([Adds](#adds):
   their stacks last a minute and every hit refreshes them);
6. a ranged bot: the other side's focus, reached from where it stands; a melee bot never walks over;
7. him while selectable;
8. while he is down, the nearest scarab within 30 yd that is selectable, attackable and in combat.
   Each puts 20000 threat on a random player, so no tank gathers them; 30 yd is the tank pickup
   reach.

**The push** (every difficulty, user call 2026-11-04; `anub.push` `on:<s needed>:<s left>`): phase 3
starts only while he is up, so a phase 1 ending a little short of 30% costs a whole submerge cycle. While
he is up his health and the share of living DPS bots with him selected are sampled once a second; once
15 s of samples exist and the submerge is 30 s off or less, the push latches when his health less 29.5%
fits in the time left at his loss rate since he came up ÷ that share (floor 0.25) × 0.75
(`ANUBARAK_PUSH_*`), until the submerge or `Swarm`. Latched, after rows 1-3 every DPS bot not
[capped](#how-the-bots-play-it) on him takes him (`anub.dps` `push`): 30 s, so only the wave landing
in it stays on its side tank into phase 3. CA P1c went 53.8 → 31.0% in 80 s with 44% of the DPS bots'
148.5k/s on him; all of it adds 0.52%/s, so it latches at +50 s (39.5%) and crosses about 18 s later,
phase 3 starting about 6:00 against 7:16.6. At CA's phase 3 pace (0.147%/s) 30% → 0 needs about 204 s,
so phase 3 has to start by about 6:36 for the 10 min Berserk. Heroic's submerge drag waits while the push
holds and his loss since the latch (the latch's estimate for its first 3 s) still gets him under 29.5% with
2 s to spare (`PushHoldsDrag`, `ANUBARAK_PUSH_DRAG_MARGIN_S`, `ANUBARAK_PUSH_LIVE_MS`), read every tick, so a
stalling push drags late (`anub.push` `drag:<s needed>:<s left>`, needed `-` with no loss). In CB and CC
the drag left 7 and 10 s before phase 3 and walked him 19-32 yd off the anchor into it; the loss since the
latch (0.54, 0.59%/s) would have held both.

A bot outside the split (a human, one joined since) takes side 0's focus, else side 1's. A side's
focus (per instance): selectable and under 10%; else **settled**: tanks in its melee range
(`IsWithinMeleeRange`; a 2D 5 yd cut missed the 9-20% parked at 5.0-5.83 yd) have held it 4 s, the
clock running on across a swap between tanks and reset by a non-tank victim or none in range
(restarted per tank, BH wave 6 passed side 1 → 0 → 1 and went 14 s unfocused, Felesta dead at 9
Expose Weakness stacks), its tank in range carries 6+ Expose Weakness stacks (67721/67847, user
call; BH's 6th came 1 s before the late pick; with no distance, BK 5:49 #330 was picked 14.7 yd off
its tank, still walking in), or its side has no usable side tank; and then on Permafrost: off it, one
below 80% starts its submerge within a 1.6 s check from its spawn ([Adds](#adds)). Unsettled, it is still
walking in from its exit: every wave's first pick in the 2026-10-26 late wipes came at the spawn,
51-61 yd from any tank, and the raid ran across the patches after it. Picked the moment a tank stood
within 5 yd, it lost Mighty in 2026-10-27 L 2:28: Felesta held both south burrowers from +0.7 s,
Mighty hit one from +2.3 s and had both by +4.7 s. The lowest health goes first, guid breaking a tie;
the pick is kept while it qualifies and stays on the side. One under 10% dies before it submerges (one
was left at 0.1% in a 2026-10-26 wipe). Shooting only patched ones, side 0's wave 1 lived 39-45 s in a
2026-10-26 pull, when a 25 s free time off Permafrost still held (the old core's first check at 30 s).

**Phase 1's late wave** (user call 2026-11-28, every difficulty): while a phase 1 lasts and both side
tanks are usable, a burrower first seen in it with his submerge 35 s off or less (the second wave,
24-24.5 s before it) is no focus, loose or other-side pick and stays on its side tank (`LeftToSideTank`,
`anub.lateleft`), so it dies in the submerge. A side tank dead, marked or holding him ends the leave;
one living into the next phase 1 is picked there like any other.

A **melee** bot takes its focus only with a **stand**: a floor point within 4.5 yd of it and 8 from
every patch centre, out from its nearest patch, turned up to 100°; one in his melee reach (less 1 yd)
behind him first, then one in his reach, nearest the bot, so the switch to him needs no walk; else the
one nearest him. Else him, or a scarab while he is down. Heroic phase 3's ring is the burrower's melee
range less 0.25 (5.58 yd) and 7.9 off every centre (`ANUBARAK_SWARM_MELEE_*`, `MeleeBurrowerRing`), past
the leave rule's 7.5: CC's wave 6 sat 2.6-3.3 yd in, so all 8 melee stayed on him 6:01-6:23 while it
killed Felesta; melee never settle nearer a centre than their goal (CB/CC closest 8.01). Phases 1 and 2
keep 4.5/8, melee on him there decide the push. The stand is held per bot while the burrower stays within
1.5 yd of where it stood at the pick and in melee range of it: the walk happens once per burrower. Heroic
phase 3 melee keep him over their focus while his loss since the swarm (from 10 s in) leaves him alive 30 s
before the Berserk (`anub.dps` `berserk`): a whole-phase pace, so 8 melee don't swap on each 10 s dip. A
burrower of its side left from phase 1 beats that pace and him (`left`, user call 2026-11-26): its focus if
one, else the lowest health that qualifies as a focus, has a stand and isn't capped; the next wave lands on
what is left ([Known gaps](#known-gaps)). With a burrower
within 12.5 yd of a patch as its target, `anubarak melee burrower stand` walks it there, round any
patch it would cut, and `anubarak melee burrower stand hold` blocks `reach melee`, set behind and flank
(behind a rim burrower is its patch). Held burrowers sit a median 12.7-16.8 yd from him, so one stand
reaching both exists only part of the time.

**Non-tanks leave Permafrost** (`anubarak leave permafrost`, `anub.leave`): within 7.5 yd of a patch
(players carry the slow to 7.47 yd, p99), no tank, unmarked, no grip duty but `kill`, no dodge held
(a dodge with no clear spot stays in the slow), a bot walks to the nearest floor point 8.5 yd clear of
every patch, in reach of its current target (melee range less 0.5, else `spell` range less 2) and off
the spike's danger and lane, else just off the spike, else anywhere clear. `AvoidAoeAction` never
moves anyone off Permafrost: a 2026-10-26 grip came down on 7 ranged and a healer, who stood in it
55-57 s. The gather walk detours round a patch its leg would cut, and a shooter's sphere stand is
never inside the slow. A walk cuts a patch when it goes deeper into the slow than either end already
is; `GetAnubarakPatchSafeLeg` then takes the next corner of a square 0.5 yd outside the slow, so a leg
along a side never clips it (a point straight out to the side left a leg to the stand cutting to 6 yd
of the patch), and with no clean corner steps straight out first.

**Burrower guard** (`anubarak burrower guard`, spells and attacks): while he is engaged, a non-tank's
action aimed at a burrower other than its own pick is zeroed, and a taunt or Death Grip on any
burrower always, and its area damage (`IsRaidAreaDamage`, Blade Flurry and Sweeping Strikes included)
while a burrower within 10 yd of it or its target is still settling, or, for a melee DPS bot, holds
60% of its tank's threat from that bot until under 50% (`AnubarakBurrowerAreaCapped`, plus the
burrower's reach); with one of those within melee reach a running Blade Flurry or Sweeping Strikes is
cancelled. In 2026-10-30 BA-BE melee pulled burrowers off with Divine Storm (8 yd round him, plus Holy
Vengeance), Blade Flurry, Sweeping Strikes, Death and Decay ticks and procs. An interrupt or stun on a
casting one passes, on one casting Shadow Strike only in that cast's last 2 s, for tanks and silences too (**Shadow
Strike** below). Bladestorm, which spins 6 s at run speed, waits
while any burrower is within 25 yd, or one not yet settled could reach its 8 yd in the 6 s at its run speed
(CI 0:08.4: #133, 30.6 yd off at the cast, passed 3.5 yd from Mighty and took him): the guard reads only the cast, and in 2026-10-27 N Mighty's at
0:14.5 outlived his pick, which moved to a burrower, the stand walked him spinning into side 1's
pack, and one turned on him (dead 0:21.8). Affliction multidots
put Corruption, Unstable Affliction and Curse of Agony on all four wave-1 burrowers at 8-15 s while
the pick was him, and Agony died to a loose one every 2026-10-26 pull. A tank holding no side holds
its area damage with any burrower within 10 yd, and `anubarak main tank shout guard` blocks its
`challenging roar` and `challenging shout`: in L 3:32 a burrower walked to 3 yd of the bear main
tank, his Swipe and Challenging Roar took four, and he died at Expose Weakness 5.

A sphere shooter and a gripping DK not
waiting on its spot get no pick, or the sphere node (+5) and this one swap the target every tick.
`anubarak dps target guard` zeroes `DpsAssist` exactly while there is a pick, so a bot without one
keeps assist.

**Sphere duty.** Shooters are the alive unmarked ranged DPS bots in the pit (within 60 yd of the
room centre, below z 200), no warlock (its pet follows it onto the sphere), none walking a dodge
(held, over 2.5 yd off its spot); one parked on its dodge spot takes only a sphere in reach from
there and never walks for one. A player never reads the assignment, and a bot locked out or never
landed can't reach a sphere: either would hold a need nobody else gets. Needs, in order:

- each side, while he is up, whose patch is missing with no sphere falling for it: the grip, else
  shooting ([tank patches](#how-the-bots-play-it)), `0` or `1`, the DK's `grip0`/`grip1`. 10H shoots
  one per bot side tank. A lost tank patch comes ahead of any kite.
- `kite`, normal: while the kiter has no usable patch and no sphere is falling within 30 yd of it,
  the flying sphere whose stand puts the kiter ahead of the spike, else the nearest.
- `stock`, normal phase 2 only, one at a time, while non-tank patches plus falling spheres number
  under 2: the flying sphere nearest the room centre, over 16.75 yd from the spike (from him before
  it spawns) and 9 yd off its line to the kiter, kept while it qualifies since spheres drift. Kites
  start every 5.5 s and phase 1's four patches were gone at 1:43 in the 2026-10-16 kill; normal
  refills a slot within 4 s, and the ring kite circles the centre. A phase 1 stock would crowd the
  submerge spot.
- `stock`, heroic (user calls, 2026-10-29 and -30: two kite spheres a submerge, so two submerges is the
  limit and the boss must reach 30% before the third): two usable kite patches down (falling ones
  count, one within 16.75 yd of a tank patch doesn't), each tick naming as many apart as are missing;
  at most two spheres a submerge, counted off those flying as its budget opens 30 s before he goes down
  (else as he does), each kite patch down then counting as one. A flying sphere hovers past the spike's
  test, so the rest wait flying. With one down at a time, kiters spent tank patches with none down:
  2026-10-30 BC P2b's last sphere drew no cast for 28 s, and BD P2's second landed 17 s after the first
  went.
  - Over phase 1's last 30 s, the first pair latched (`PreSubmergeKiteSphere`), time for two kills and
    the fall below with 4 shooters on two: nearest the centre within 50 yd, off the latched submerge
    spot (him while none) by its search clearance, at least 16.75, so the spot isn't searched again
    mid-drag; 14.5 off the spot's line to R, 16.75 off the tank patches. Both picks prefer a sphere
    30.75 yd off them (the 14 yd walk after a fail added), the held one kept unless another is and it
    isn't; heroic has four kite spheres, so never a hard limit.
  - Once he is down, the next as soon as a kite spends one, with no chase gate: in Z a 4 s gate, 2.9-8.6 s kills and
    the 1.5 s fall landed patches 9-15 s into their chase at best, and P2b's second only 50.6 s in
    (Hunter's Mark first, the sphere past 50 yd, shooters idle 4 s). The pick is `kite`'s (with no
    kiter, nearest the centre), within 50 yd of the centre, 16.75 yd off the spike (where he went down
    before it spawns), 9 off its lane to the kiter and 16.75 off the tank patches, never a tank-pair
    one before the first pair latches.

Each need gets up to two shooters, a `stock` while he is up one (its window opens as burrower wave 2
lands; 4-5 ranged left the burrowers for it in BK-BN), latched while its sphere and their eligibility hold; a vacancy
takes the eligible unassigned shooter nearest the sphere, the lower guid on a tie. One shooter per
need by guid spent 1:46-2:09 of the 2026-10-16 kill dodging, 55-72 yd off its sphere. A shooter
fires from where it stands once the sphere is in reach, 3D within its `spell` range less 2 yd and in
sight; else it walks toward the sphere's ground point until 1 yd inside reach, so a drifting sphere
doesn't walk it every tick (the sphere flies about 13.5 yd up; in reach but out of sight, half way),
floor-checked, never within 10 yd of the spike or across its lane, and never while casting
([pitfalls.md](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)).

**Guards on spheres.** `anubarak sphere shooter drop guard` blocks `drop target` while a shooter's
current target is its flying duty sphere: [an untouched sphere is no valid
target](#frost-spheres-and-permafrost). `anubarak sphere guard` zeroes any spell or attack aimed at
a sphere but the bot's own duty sphere, and crowd control even on that one (`polymorph`, `hex`,
`repentance`, `freezing trap`, `shackle undead`, `fear`, `banish`, `hibernate`, `entangling roots`,
`cyclone`, `sap`, `blind`, `seduction`, also as a name's leading word): guide "Do not attack Frost
Spheres unless explicitly told to", and heroic has six. On the duty sphere it also zeroes any DoT,
hit of its own or not (Flame Shock's ticks downed two spheres late), a channel and an area spell: a
sphere that dies late lands wherever it drifted, and a splash downs a second one. Heroic zeroes `starfall` for every bot all pull: its stars found a
second sphere in every 2026-10-25 wipe, so the pull made three patches. Other area spells have no
target and stay unguarded. This guard and the burrower guard read the action's `GetTarget()`, the bot
itself for an action that picks its target in `Execute`, so the encounter's own picks pass.

#### The kite planner

**One planner picks the kite's path and how it ends** (every difficulty, user call 2026-10-31;
`AnubarakKitePlanner.h`, pure, nativetest; `PlanKite`), re-planned by the tick every 250 ms per kiter,
held per instance. Each candidate is judged by the pursuit model (`AnubarakPursuit.h`: 100 ms steps of
[pure pursuit](#pursuing-spike-34660), the speed steps off its auras) up to the spike's despawn when
that is within 30 s, else 25 s; a run still going at 25 s counts as caught there (the spike runs at
top speed by then). What it sees (`KiteWorldFor`):

- the kiter at its pace, a running boost counted for what is left of it, and a bot's ready Sprint, Dash
  or Nitro (speed and seconds) for the plan to time (user call, 2026-11-01); a kiter carrying
  Permafrost at base run speed, since it runs that once off the patch (read at 1.4 yd/s, Bulwark
  marked in his own tank patch spent the allowance 0.1 s in, F 1:22, H 6:06);
- patches: a latched tank patch; usable (`KitePatchUsable`): never a tank patch, kept for its
  burrowers (user call, 2026-12-05: the side patches never stop the kite; 2026-10-29: heroic sides
  bare 81-87 s, phase 3 one side unpatched), heroic only a kite patch 16.75+ yd off every tank patch,
  the spike's first test after a fail reaching 11.5 plus its 5.25 yd first walk; falling (fail reach
  10.5, never an ending); the slow inside 7.5 yd
  (heroic 80%, normal 30%, none under Hand of Freedom);
- heroic phase 2's gather at 20 yd (3 yd slots, up to 6 off them, Impale's 7.5, 3.5 margin) and every
  living player off it at 10 (Impale's 7.5 plus 2.5): K 6:57 Assasin under a hand walked the spike
  over side tank Felesta, 6 Impales;
- the floor, a 45 yd disc round the centre (navprobe, bot filter `0x09`, 3 yd grid: on the mesh to 50,
  z 141.7-142.7, the low edge a slope at 290-310°);
- each ready Hand (`ReadyHands`, the held plan's paladin first so the escort doesn't swap), landing
  once its paladin can reach 30 yd of the catch point at 7 yd/s, a bot warlock's too; heroic, the
  **spare** ones first (`HandSpare`, user call 2026-11-04: spend them, keep one 5 min Hand back):
  every Hand from the second submerge on; in the first, one whose real cooldown (3-5 min by Guardian's
  Favor, through the core's spell mods) ends before the second submerge's last 10 s, or one that
  doesn't while another bot paladin's that doesn't is still ready, so the last of those waits (CD-CH
  cast 0-1 Hands a pull, a Hand-ready paladin within 30 yd at 8 of 12 patch-ending turns);
- a bot warlock's Demonic Circle with Teleport ready, wherever the circle is;
- heroic's **patch reserve**: in the first two submerges, once a kite patch has gone this submerge
  (`anub.kitespent`, a non-tank patch gone from the sweep while he is down: Permafrost stays until the
  spike takes it), another costs 8 (user call 2026-11-04: CA's four went in the first two submerges,
  P2c ran on Feign Death, Ice Block and a Hand; BU lost three to Impale there). Heroic shoots two kite
  spheres a submerge counting those left on the floor, so the third gets the kept ones;
- the own immunity (Divine Shield, Ice Block, Vanish, Feign Death; bots only), never after a Hand for
  a paladin (Forbearance);
- the patch budget, normal adding its flying spheres, which its kite duty shoots.

**Candidates:** at 16 headings, straight to the 40 yd ring or the 45 yd rim and round it either way,
and arcs: 1.5 s straight, then turning −40, −24, −12, 0, 12, 24 or 40°/s, sliding along the rim the
way they turn (0 runs the wall, the guide's run). Each ends `none`, `own` 0.6 s before the catch,
`hand` 1 s before it (no catch counting under the Hand), or Hand then own; a Hand or own (`patch+hand`
too) only on a spike faster than the kiter's planned pace at the catch, else it stays a catch (user
call, 2026-11-01: the claim never lands one on a slower spike, BO 4:05 Fel walked into a 6.1 yd/s
spike for a planned `patch+hand` and died). The 6 best shapes, and per
usable patch the 3 passing within 15 yd of it latest, also turn into a patch at each second: `in`,
`edge0`, `edge1` (the tangent of the 8.5 yd ring, the patch on the left or right, then 15 yd on) in
the last 6 s before the shape's catch or fail, `in` every 2 s back to 15 s; and `patch+hand`, the
Hand at the catch, then `in` at each second under it (only `in`: the spike sits on the kiter under the
Hand, so it has to be walked into its test). With a boost ready, those same shapes run again
boosted from the first tick of their own run with the spike faster than the kiter's run and within
15 yd, with all their endings (`+boost@<s>` in `anub.kitepath`). **With the teleport ready** (heroic;
user call 2026-11-04: planned, not only at the catch) a 36 yd ring joins the shapes, so a run stays in
the circle's reach; each of those shapes and the ones given endings, caught by a spike faster than the
kiter, jumps 0.6 s before the catch when the kiter is within 38 yd of the circle (62388's 40 less a
margin) and the circle 15+ yd farther from the spike, then runs on from the circle on ring, rim and
arc (−24, 0, 24°/s) members headed off the spike or turned 45° or 90° off that, chased from the base
run's state at the jump; the best 2 per shape get endings, patch walks only after the jump (`+tp@<s>`;
`Candidate::teleportTick`, kept by the held plan until it passes). The held plan's remainder, from its
point nearest the kiter, joins them, a ready boost past its tick firing at once. About 450-1,300
candidates, 1.2-3.5 ms at `-O2`, the boost adding up to 0.7, the teleport up to 2.5.

**The spike's next leg** (heroic, gather up): after an own ending or a catch it runs on at its speed,
after a patch it stands at the fail through the 4 s idle and restarts there at base speed after the
1.6 s start (`holdS`), its first step 5.4 s from the mark, toward the gather either way, as far as its
life lets it. A tank patch or another usable kite patch within 11.5 yd of that leg is a tank or kite
hazard at the kite's end (2026-10-31 BM: two Vanishes handed a top speed spike over side 1's tank
patch, then its kite patch; BL: a restart from #577 spent #576 3.1 s in).
An own ending or a catch (a run still going at the horizon included, a patch fail excepted) whose leg
reaches the gather's clearance passes the raid at once, row 3 at 0 s, a late immunity too (user call,
2026-11-01: the spike marks someone next, mostly at the gather). Counted only up to the kite's end,
BO and BP's immunities went out 1.5-3.6 s in on 3.5 yd/s spikes 25-35 yd off, and BP 2:04 Felesta
walked into one, 6 Impales; replayed over 169 kites of 24 25H traces, fresh catches 50 → 43, patch
ends 28 → 35.

**Order**, the first difference wins, seconds in 1 s bands:

1. no tank patch failed on, else the later;
2. no kite patch spent unplanned or, heroic, before the spike has chased 12 s since its restart, a reset
   that early buying little (user call: a raid pass ranks above it, the patch budget kept), else the later;
3. the spike never inside the gather's or a player's clearance (one it starts inside only has to get
   no closer than 0.5 yd past that), else the later;
4. the spike never within 1.5 yd past a tank patch's fail reach (starting inside that, no closer than
   0.5 yd past its start), else the later: the kiter's path drifts off the plan's (windows 107-110,
   spike passes by a tank patch: 11 under 11.5 yd, 41 at 11.5-12.5, 56 at 12.5-13.5);
5. no uncovered catch, then the smaller uncovered remainder: the life left after this kite (after a
   patch's 4 s idle and 1.6 s start the next kite starts fresh, else fast) against 15 s for the next
   kite (6 if fast) plus 20.6 s per patch and 10 s per spare Hand left (a Hand not spare leaves the count as it is);
6. heroic, between two endings on a planned kite patch, neither spending the Hand kept back, the later
   end (user call, 2026-11-04: CD-CH spent both kite patches every submerge, 13-22 s into each kite,
   since a plain patch at 2 beat Hand-then-patch at 4), so a spare Hand or the teleport that carries
   the kite on to its patch wins; then the lower cost: own 1 with 6 s of the spike's life left or less after it, else 3 (user call,
   2026-11-01: it hands the spike on at its speed), kite patch 2 (normal 0.5; heroic's reserved
   one 8, over a Hand and an own together, so only a catch or a hazard loses to it), Hand 2, 3 for
   one not spare, a boost or the teleport free (user call, 2026-11-01: at 0.5 BQ's Nitro kite took Hand only and the
   Nitro at the Hand's end, and both druids skipped Dash for a patch end);
7. the later end; then the boost kept, then the teleport, so one ending in the same 1 s band stays for
   the next submerge;
8. an own or caught end farther from the gather, 5 yd bands, so the spike's next random target
   starts farther off;
9. the wider spike margin past the patches' reach and the gather's clearance, capped at 20 yd.

Plans count a Hand as ending 1 s early and Impale as reaching 8.5 yd, so a walk planned to the tick
still makes it; replayed without, a BJ walk ending 0.1 s after the Hand was caught. Impale doesn't hand
the spike on, so a patch it fails on within 3 s of an uncovered catch still counts: replayed without,
4 of 5 tank ends followed a predicted catch by a tank patch. The planned patch ends it only before
the second Impale, one test interval (below) after the catch; later the run ends at the catch and
hands the spike on (user call, 2026-11-02: BS 2:11 Tree on Dash turned back through a top-speed spike
for the kite patch behind it, read raid-free, and died to 6 Impales 0.4 s apart beside it; the probe
now picks Bulwark's Hand). A spike restarted
inside a patch's reach fails only after its test interval there (1.5, 0.8, 0.4 s by speed step:
65920/65922/65923's periods) or on coming back in, so it can be led out. A base-speed spike inside
Impale's reach of a kiter outrunning it counts no catch before its first 1.5 s test
(`BaseTestGraceS`): 2026-10-30 BA Druidica, marked 1.9 yd from it on Dash, read the walk due and spent
the only patch.

**The held plan stays** unless another beats it on rows 1-6, or matches it there and ends 1+ s later;
a turn past 90° waits until it is 1 s old. Re-picked freely, the two headings left at the rim swapped every tick (G 2:09
Mighty and H 6:16 Prayer stalled 5-6 s, Prayer to death; O 1:22 Hellflame reversed 10 times).

**A human kiter** gets no candidates: its motion between plans 0.1-1 s apart (else its facing while
it moves), held, judged once with a Hand,
so the claim, the escort and the dodge still read its catch.

Why (2026-10-31 BH, BI, BJ): the lane step and ring commit before it judged the spike's pass only
against tank patches, so over BF-BJ 13 of 39 kites ended 1-9 s in on a patch nobody turned to (9 kite,
4 tank), the kite patches 8-22 yd off the centre, where a base-speed spike cuts inside the 40 yd ring.
Replayed closed loop at 0.3 s (nativetest, the plan's paladin walking to the catch as the escort does),
BH, BI and BJ 1:22 end on a kite patch 13.7, 14.0 and
14.8 s in, BJ passing the raid at 7.2 s (its raid-free way needs a Hand on the base-speed spike); they
spent one at 7.9, 8.7 and 4.6. Over the 49
25H traces on disk (`--kitesim`, no Hands or own immunities), of 161 fresh-spike kites the real ones
ended on a patch under 10 s 29 times and passed a tank patch 46 and the raid 95; the replay 2, 2
(both from starts where every path passed a tank patch) and 15, its patch ends 13.2 s or later
(median 14.7), 114 ending caught for want of a Hand.

**The move** (`anub.kite`): the plan's track 8.4 yd past its point nearest the kiter, at most 1.2 s
on, floor-checked (1.2 s on Nitro reached 21 yd: CU 4:41.7 Stormweaver cut the ring 0.7 s ahead of
his plan and ran the spike onto side 1's patch 9.6 yd off, 0.47 s before its despawn, where the plan
kept it 15 yd off): `ring` running, `patch` once the patch walk began, `hold` within 2 yd of its end, which
returns false so a healer or caster keeps working. Normal's `kite` duty drops a sphere while no non-tank
patch is down.

**Heroic stages** (`anub.kitestage`), read by the kiter's tick:

- `patch` once the plan's walk began, latched while the plan still ends on a patch;
- `immune`: Hand of Protection up, still running; the generic `feign death` is zeroed for a marked
  bot;
- `run` otherwise;
- `boost:<spell>` over `run`: Sprint, Dash and Nitro at the plan's boost tick, or at the catch of a plan
  caught anyway, never on a spike no faster than the kiter (2026-10-31 BL Mighty, BL Agony, BM Angry
  spent Nitro on 2.8-3.4 yd/s spikes under the old 10 yd rule); the plan's teleport at its tick,
  ahead of any boost due then; Blink, the teleport and Feral Charge
  once the spike is within 15 yd and faster, or within 10. One
  that comes ready under a Hand: Sprint, Dash and Nitro (spike faster only) go once its time left is at most what puts
  the kiter 9 yd off as it ends (`BoostLeadS`, pure, nativetest, 0.5-2 s; Nitro at 2.5 yd about
  1.1 s), Blink and the teleport at 0.5 s (O 1:50 Stormweaver's Nitro went early): cast at any stage,
  the walk to a patch included; Sprint, Dash (heroic; Dash gives no speed outside Cat Form, which won't
  cast from another form, so a druid out of it takes Cat Form first in the
  same tick, its form dropped by aura since `RemoveShapeshift` leaves Tree of Life on, and `anubarak
  kite cat hold` blocks the class form actions (by reported name: `tree of life`, not `tree form`)
  while marked and Dash runs or is ready; then `anubarak kite cat drop` takes a non-cat druid out and
  its form trigger takes over: BR 2:34 Tree sat 62 s in Cat Form, its heals' caster form prerequisite
  gated on mana and Tree of Life failing from Cat Form), Nitro Boosts (none while one of those
  runs, one speed aura type), Blink 20 yd the way it faces when that lands farther from the spike and
  the spike's lane to it clears (the triangle spike, kiter, landing, which its pursuit stays inside; no
  trail leg, since a Blink leaves none to cut along), then, with no teleport planned, Demonic Circle:
  Teleport last: the circle in reach and 15+ yd farther from the spike, the spike's lane to it clearing
  the tank patches (14.5 yd), no speed boost running, and the catch due (Impale's reach plus 0.6 s of
  closing); then, under the same gates, heroic druids' Feral Charge for the form onto
  the burrower or scarab 8-25 yd off and in sight gaining most, 15+ yd, on the spike, within 45 yd of
  the centre, off the tank patches, its lane clear. Teleported as soon as the circle lay behind, V
  Agony and 2026-10-29 X Hellflame ran Nitro across their own circle and landed 18-21 yd from the
  spike. A near teleport in combat no longer idles a bot 1-2 s (`PlayerbotAI::HandleTeleportAck`):
  both stood on the circle 1.3-2.0 s and died. Sprint's +70% outruns the spike's 11.4, so the chain
  moves on as each runs out. The kite casts them itself, so the kite veto never holds them.

**The teleport and the Hands are both the planner's** (user call 2026-11-04, replacing 2026-11-02's
circle before a Hand): a warlock is offered Hands with its teleport ready, the free teleport winning a
tie and a Hand only where it ends the kite later; no Hand claim off the plan goes while the plan still
teleports. Unplanned, no teleport went in 15 pulls up to CH: patches and Hands ended every warlock kite
before the catch was due, and the circle sat on the warlock's phase 1 stand, in reach of 23-32 of 72
points of the 40 yd ring (CH Agony 1:22 out of reach 13 s of a 21 s kite).

**The circle at the room centre** (heroic, before the pull only; user call 2026-11-04): `anubarak
demonic circle due` fires while a warlock bot's circle is missing, over 2 yd off (745, 135) or under
290 s left, so it lasts to the second emerge 284 s in, and the action walks there first (41 yd off his
wait, past his 23 yd aggro; staging takes it back). It doesn't wait to be parked on its stand: the walk unparks it,
so gated on that the stand walk undid every trip and in CN-CQ each warlock went back and forth, then
summoned at 0.2 s 4.7-21 yd off. From the centre the teleport reaches every point
of a 38 yd ring. In the fight the 100 s refresh casts where the warlock stands, for a third submerge.

`anubarak hand reserve` blocks the Spell family (off-GCD too), `anubarak heal penetrating cold`,
`anubarak interrupt shadow strike` and `anubarak stun burrower submerge` for the planned or claimed
paladin from 2.5 s before the catch, since a
GCD or cast under way when the Hand comes due delays it past the catch: P 1:22 Power's, claimed +24.1, went
out at +25.2. The Hand goes through `anubarak protect kiter`, which no Spell family block covers.

**Heroic phase 2 gathers** everyone but the kiter, a side tank with a burrower to hold or take and a
side melee bot (below) at R, each on its slot 3 yd round it (`anub.gather`), walking once 6 yd off; the main tank's slot is 6 yd
off R away from where he went down, the spike's summon 3.2 s in, and it picks up scarabs from there.
The melee hit him to the submerge (user: the damage is vital) and walk once he is down. `anubarak gather hold` blocks `reach melee`, `reach
spell`, `reach party member to heal`, `anubarak melee burrower stand`, set behind, flank, formation,
follow, flee and charges meanwhile; the dodge and the burrower lead still outrank it. A bot holding a dodge still
counts as gathered for that block, so no other walk takes it; only the gather walk waits. A
gathered melee bot's pick is only a scarab (in its reach or within 10 yd of R) or a loose burrower
within 10 yd, else none (`anub.dps` `none`), so the ranged take the burrowers on the patches: its
side's focus walked CC's melee 20 yd out and back every ~6 s (P2 1,322 yd), and the class flee stepped
gathered casters off every scarab (CC 268 yd). A gathered melee bot on a scarab within 10 yd of R walks
to 1.5 yd inside its melee reach (`anub.gather` `reach`; never onto the spike's path or within 8.5 yd
of a patch) and stays there off its slot (`scarab`); the scarab dead or off, it walks back.

**Side melee** (heroic phase 2, user call 2026-11-29; `anub.sidemelee`): a side latches once its holder
(its side tank, or the main tank standing in) holds one of its burrowers, until it has none, mostly
phase 1's late wave. The first two living melee bots by guid of its `anub.dside` group, unmarked, then
leave R for its focus, given a [stand](#how-the-bots-play-it) and no [cap](#how-the-bots-play-it) on it
(`anub.dps` `side`, `anub.gather` `side`); without one, or with a scarab on the bot within 15 yd, the bot
gathers, so a victim still walks to R. The rest keep the scarabs. Before it (window 70) those melee spent
1-3% of the held span within 6 yd of a side burrower and 85-91% of their damage on scarabs, the late
wave's last burrower died a median 39-43 s into its submerge, 10 lived into the next phase 1 and 9 side
tank deaths came in submerges; with it (window 73) 39-51%, 66-93% on burrowers (medians per composition),
33-36 s, 8 and 10 (`--sidemelee`): the late wave dies sooner, its side tanks no less. A focus within
3.5 yd of its patch's centre has no stand (4.5 yd off it, 8 off the centre), so that side's two stay at
R: 7 of window 73's 120 side rows under 5%.

Kite and dodge break a channel that pins the feet (a pinned move is a no-op, and Impale does
14-20k), and clear the last-move booking after 500 ms standing still: `MoveTo` refuses a repeat
point for up to 5 s, so a potion or knockback would stall the bot. For a new point both also drop a
`FORCED` booking still in flight to `COMBAT`, restored if nothing went out: `MoveTo` refuses a point
at no higher priority, so a re-aimed stand, or the first leg after the bot's own dodge, would walk
the stale leg out first.

**The kite veto keeps attack actions.** `anubarak protect spike kite multiplier` zeroes reach-spell,
Blink and Disengage (spell movers, which a scarab on the kiter would fire in a direction the kite
never chose) and every movement action for the kiter but attack actions and the kite itself, and
zeroes both tank holds, which move. A blanket `MovementAction` veto also zeroes `AttackAction` and
kills targeting ([action-selection.md](../../engine/action-selection.md)).

**Non-kiters dodge the spike's path and hold the spot until it has passed.** The path is its
predicted track over 3 s, a point every 0.2 s, per instance per ms (`DodgeTrack`): chased along the
kite plan's track (a human's: its motion); no plan yet, straight on toward its victim or spline end
(`MotionTrack`); nobody marked (the 4 s after a fail), toward its spline end only, since it keeps its
last victim but stands still.
Inside 10 yd of the spike or 7 yd of the track, a bot takes the nearest spot within 30 yd 13 yd off
every track point (16 and 10 while the spike outruns the bot, to 19 and 12; 10 yd is 0.9 s at 11.4
yd/s, and 2026-10-26 dodges started 0.3-1.3 s before the hit), its gather slot's side on a tie;
heroic also keeps it 7.5 yd off every patch when it can,
since the 80% slow still beats the path. Impale is a 6 yd cone, and clearance has to sit past the
trigger radius ([pitfalls.md](../../engine/pitfalls.md)). The spot is held per bot, walked for up to
3 s (the trigger stays on until it first arrives) then parked within 2.5 yd, while the spike lives
and the mark stays as set (nobody between kites included), until the spot comes into danger or its
home (gather slot, else healer stand, else where it stood) and the walk back clear the track, for at
most 8 s. The Permafrost step-out takes no spot in danger. Read off the spike and its line to the
kiter now, dodges went ahead of the spike, let go 20 yd on, and the gather walked bots back into the
lane: 2026-10-28 R 1,555 and S 427 swaps between the two within 1.5 s, Hellflame (R 4:15-4:22)
flipping every 0.5 s to a scarab death. Replayed open loop on R and S, swaps 2,580/690 → 17/23, no
more seconds within 7.5 yd; 1.5-4 s horizons scored alike, 5 s worse. A walk in flight is left alone, since every `MoveTo` clears the
spline. While held, `anubarak spike dodge hold` blocks `reach melee` and `reach spell` by name, so a
battle res walk still runs, plus set behind, flank, formation, follow, flee, run away, random moves,
charges, Blink and Disengage. Letting go on arrival handed bots back to reach: 130 `reach spell` and
107 `reach melee` flips in the 2026-10-16 kill, and Trueshot died while `reach spell` walked him
back.

**Hand of Protection covers a kiter the spike closes on**, every difficulty, with no Hand, Divine
Shield, Ice Block or Forbearance on it: 1 s before the plan's catch ([above](#the-kite-planner)), the
spike within Impale's reach plus 1.5 s of its closing speed, a base-speed spike inside Impale's reach
of a boosted kiter counting only once it outlasts its next 1.5 s test (S 3:50: the submerge's last
Hand went 0.6 s into a kite with Nitro running; a plan with no catch is read as 20 s off), never while the kiter outruns the spike (2026-10-30
Hands landed on BD Ecoterrorist on Dash at 19.0 yd/s against 11.4, BA Deathsong on Nitro), and on a
heroic bot not while its speed boost is still ready and the plan fires it before the Hand lands (user
call, 2026-10-30: BD Angry's and BC Power's Nitro went 9.1 s after their Hands, BC Agony's 0.5 s after
and she died as it ran out; waiting for every boost and jump, BL 2:12 Stormweaver's claim came after
her Nitro and she was caught 0.4 s later). For a plan landing a Hand (not the kiter's own), the plan's paladin first, then the
standby escort; and once the plan has failed (no patch ending ahead, or
the spike inside 9 yd anyway, and no own immunity or own hand planned) any. The claimer is an alive unmarked paladin bot within 30 yd and in sight with the hand
ready (`ReadyInstant`, like the planner's `HandReady`, not `CanCastSpell`, which fails on the GCD and
would flip the pick; the cast waits out the GCD), in the **protector order**: neither tank nor
healer, a side tank with no burrower to hold or take, a healer, any other tank, by guid within each.
The planner's Hands (`ReadyHands`) skip a side tank with a burrower to hold or take, as the standby
does; only the in-reach claim can take its Hand where it stands. CR P2b planned Bulwark's (the only one
ready): the escort (RAID+4.5) walked him off his patch over his burrower hold (RAID+3) to 44-63 yd off
the kiters, no Hand landed, Malediction died, and #1577 (63%) and #1576 (6%) submerged to full.
One claim per mark, kept until the mark moves; one 1.5 s old with no immunity on the kiter passes to
the next paladin, and one lapses, for the same paladin to retake, when the need goes. Two 2026-10-26
hands went out 0.2 s into a kite on a 3.5 yd/s spike. **The kiter's own**: its planned hand 1 s
before the catch, its planned immunity 0.6 s before or at once at 50% health (V Justice died 8.6 s
into an `own` kite to 11 Mandibles stacks from escorting, 17.3k a tick), a non-paladin's behind its
Hand with 0.8 s of the hand left (cast after, Impale's next tick can land first: P Nightwarrior), or
0.6 s before the catch as the failed plan's last resort with no claim, that one only on a spike at
least as fast as the kiter or at 50% health or lower (BP 1:58 Justice's Divine Shield after one Impale
from a 3.5 yd/s spike). Only Hand of Protection keeps the mark ([spike](#pursuing-spike-34660)),
so a paladin takes Divine Shield only with no patch ending ahead and the emerge over 10 s off, or for
an `own` plan.

**Immunities wait for the kites** (`anubarak kite immunity reserve`): heroic phase 2 blocks the
class `divine shield`, `ice block`, `vanish` and `feign death` for an unmarked bot; the kite casts
its own directly. `anubarak kite sprint reserve` blocks, heroic, the class `sprint` and `dash` for an
unmarked bot from the pull to phase 3: their cooldowns outlast a phase 1, and the rogues spent Sprint every phase
(V 6:26 in P2c). In 2026-10-27 I Holylight's generic Divine Shield at 6:07 left her Forbearance and
no shield for her kite at 6:26, dead in 21.9 s; Justice's at 8:28, Smartface's Ice Block and
Bulwark's Divine Shield were spent the same way. A bot marked mid-cast stops it: the AI waits out a
cast before any action, and Prayer stood 2 s at I 6:06. Holylight's
Divine Shield 7 yd from the gather in a 2026-10-26 wipe handed an 11.4 yd/s spike into it: 12
Impales, 5 dead in 0.8 s. Impale is physical, and 5 of the 6 kites after the patches ran out took
Impales in the 2026-10-16 kill.

**A paladin escorts a kite whose plan lands its Hand** (heroic, user call). In the 2026-10-26 late
wipes the paladins stood at the gather while such kiters ran the far side of the 40 yd ring, 31-43 yd
off, and died with no hand; in 2026-10-27 a ready paladin was within 30 yd at the 12 yd mark in only
7 of 14 (J) and 10 of 19 (I) kites. The **escort** is the plan's paladin while its Hand hasn't landed
(the held plan's kept first), none for the kiter's own hand, so it is the one the claim picks. Until
the plan's catch is 4 s off it **shadows** the kiter: on the line from the room centre to the kiter, 20 yd
short of it (25 lagged past 30 in 2026-10-28 U Trueshot 34, Felesta 35-38) (the centre when nearer), turned 15° and 30° either way round the centre until 15 yd off
the spike (19 while the spike outruns the paladin: 15 sits inside the dodge's 16, and Q Holylight
swapped walk and dodge every 0.2-0.6 s to 35 yd off), the dodge lane
clearance off its line to the kiter, 29 yd of the kiter, 8.5 yd off every patch and on the floor
(inside the centre's navprobe-clean 50 yd); none clear, as with the spike crossing the centre (L 8:29),
points 15, 20 and 25 yd round the kiter at 30° steps, the nearest the paladin first, on the same
tests; none of those, no escort. From 4 s it waits at a **post** (`anub.escort` `post`;
`EscortPosts`, pure, nativetest): 15, 20 or 25 yd round the plan's catch point at 30° steps,
within 45 yd of the centre, 8.5 off every patch, 15 (19) off the spike's simulated track and 9 off its
lane to the catch, on the paladin's side of the spike's line to the kiter, the nearest the paladin
first, on the floor; kept until the catch point drifts 6 yd or the spike closes on it; none, the
shadow. It walks round any patch (`GetAnubarakPatchSafeLeg`): straight, U Justice crossed side 1's,
crawled 7 s at 80% slow with his step-out and escort moves refusing each other, and Angry died 44 yd off
with two Hands ready. Read earlier, the catch point swings 30-60 yd with each heading: replayed, posts alone had
the escort in reach at the hand 83% of the time, committing at 4 s 90% (3-6 s tried). Over 4 yd off
it walks there, a
walk headed within 3 yd left running. The gather and the side tank nodes skip it, and `anubarak hop
escort hold` blocks `reach melee`, `reach spell`, `reach party member to heal`, `anubarak melee
burrower stand`, set behind, flank, formation, follow and charges. It ends with the hand, the mark, the emerge or the plan's re-pick.
**A standby shadows every other bot kite** (user call, 2026-11-01; `anub.escort` `standby`): while the
plan lands no Hand but the kiter's own, the nearest Hand-ready, alive, unmarked paladin bot other than
the kiter, not a side tank holding a burrower, kept for the kite while it qualifies, walks the shadow;
none on a kiter with Forbearance. The planner offers its Hand first and the claim takes it first; once
the plan lands a Hand, that paladin escorts as above. With the escort only for Hand plans, the Hand
flickered in and out of the plan (BN Felesta 1:22 9 flips) and escorts stood 34-71 yd off at the claim:
13 kites planned one in BK-BN, 2 landed.
**A boosted kiter is met at its patch** (user call, 2026-10-30; `anub.escort` `patch`, `PatchPost`),
since it outruns the escort (V Agony 23 → 62 yd in 2 s, U Mighty 29 → 37). While a bot kiter with a
kite patch has a speed boost ready or running, the escort waits 15, 17.5 or 20 yd round the patch at
30° steps, off the spike by the shadow's clearance and the spike's and kiter's lines to the patch by
the dodge lane's, within 45 yd of the centre, 8.5 off every patch, the nearest the paladin first, on
the floor; latched to the kite's end, boosts spent or not, while the spike stays off it. None clear,
the shadow and post above.

**Hand of Freedom frees a kiter marked in Permafrost**, every difficulty: itself when a paladin bot,
else the first paladin bot within 30 yd and in sight in the protector order, never one with a Hand of
its own on the kiter, holding the protection claim, or the plan's paladin within 3 s of its hand,
whose GCD it would spend (`anub.freedom` `cast`). The generic `hand of
freedom on party` already skips a target with the caster's Hand on it; `HasAnyPaladinHandFromCaster`
checked only Hand of Protection rank 1, so it now lists all three.

**Scarabs** (user call: spread the stacks). DPS take them while he is down (branches 2 and 8 of the
DPS target above), and leftovers ahead of him once he is up (branch 5). Heroic phase 2's pickup tank
takes none off others, so it surfaces clean, and holds its gather edge hitting any on itself; a free
side tank, unmarked and not the escort, peels one only off a healer, as heroic side tanks do while he
is up. Normal phase 2 keeps the pickup tank on them. **The victim walks away** (`anubarak scarab kite`,
every difficulty, everyone but tanks, healers too, user call 2026-11-04): a scarab runs 6.3 yd/s
(`speed_run` 0.9) to a player's 7, and every hit adds a minute of Acid-Drenched Mandibles (25H 67863,
1800 every 3 s). The step is a floor point 10 yd on (within the 45 yd floor), farther from it, whose
walk, replayed in 0.1 s steps with the scarab heading for the bot at its speed, never brings it within
its 7.7 yd melee reach or 0.5 yd inside the gap it starts at, clear of every patch by
`ANUBARAK_TANK_KEEPOUT`, 8 yd off the burrowers and off the spike; nearest the gather while he is down,
else his tank, so the melee kill it on the way. With Determination (66092: +100% speed, an enrage)
it outruns everyone, so the victim stands (`hold`). CA: Trueshot walking from 6:34 opened the gap 5.5
→ 9.3 yd and the hits stopped, stood from 6:41.5 and took stacks 4-6 by 6:47.3; dead 14.7 s into
phase 3 to them (phase 3 Mandibles 110k; BY lost three to them +15-21 s).

**Heroic phase 2 brings the scarab to the melee instead** (user call 2026-11-29; phase 1, phase 3 and
normal kite): a gathered victim never kites; within 10 yd of R it stands (`stand`, and no gather
walk), else the gather walk takes it to its slot (`gather`). The kite had dragged each scarab off the
gathered melee, who hit only those in reach: windows 64-68 submerge stacks 10+ yd off R 330 → 1,040 a
window, Mandibles 0.69 → 1.42M a pull, deaths 14 → 29.

**Redirects go to the tanks that need the threat** (`GetAnubarakRedirect`). In the 2026-10-26 late
wipes every Misdirection went to the main tank (most cast with the hunter on a burrower) and 12-19 of
each pull's 18-27 Tricks to a melee DPS, nothing to a side tank, while 22-26 burrowers a pull opened
on a non-tank (the nearest at the spawn is ranged or a pet, 28-46 yd off the exits). `anubarak
redirect guard` blocks the class `misdirection on main tank`, `tricks of the trade` and `tricks of the
trade on main tank` all fight. In the pull's first 10 s the first hunter and the first rogue bot in
group order redirect to the main tank (user call), Misdirection's shots dumped into him; the others
keep theirs for wave 1. Otherwise each selectable burrower not on the usable bot side tank owning it
(`anub.bside`), by guid, takes one hunter in group order (the pull's aside) whose Misdirection goes
to that tank and Steady Shots into it; a rogue Tricks that tank only while hitting that burrower and
within 20 yd, since Tricks moves only the threat of what the rogue hits.

**Shadow Strike** gets its interrupters derived by the tick once per group per 50 ms, from 2 s before the stop is
due, since every burrower casts at once (25H's four a wave). **An area stun goes first** (guide: "use AoE stuns such
as Shockwave or Holy Wrath"; `anub.areastun`): the casters on one victim go together to the victim,
else to the lowest-guid alive unmarked group member within 30 yd but a side tank or the pickup tank,
whose ready Holy Wrath (8 yd round it: in windows 87 to 90 the duty's ended 120 of 132 casts inside 8 yd, 41 of 99
at 8-12.6 yd, though radius plus combat reach is 13), Shockwave (10 yd, its front 90°) or Shadowfury (8 yd round
the first caster, in range) reaches all of them from where it stands and no other burrower but the
victim's. A stun also stops the burrower's swings, which resume after a kick: in window 81 a burrower
landed 1.05 hits (11.1k) on a tank in the 4 s after a kick, 0.38-0.44 (3.7-4.6k) after a stun.
Otherwise each caster goes to its victim if unmarked with a stop ready in reach, else to such a member's
area stun over what is left, else to the member whose stop comes soonest: one in reach, its own cast done by the due
moment, then one whose cast ends later, then one that must walk in, nearest first; a healer counts 0.25 s later. The
caster with the fewest in reach picks first; side tanks and the pickup tank stop only a burrower on them,
never walking in; nobody holds two. A stop 0.5 s overdue
goes to the next member in reach every 0.5 s, and a member whose cast attempt fails (`anub.stopfail`) is passed
over 0.5 s. **Reach and cost decide**: windows 89 and 90 gave each caster its victim, else the lowest guid with a kick
off cooldown, and of their 61 landed 4 and 8 s strikes 55 were held by someone out of reach (30 by a tank walking its
hold out of melee range, 46 by a walker), 16 by a warlock with no mana for Shadowfury (`CanCastSpell` skips the
cost), 16 had a stop miss or come late; in 32 a bot stood idle in reach 1 s before the end. A miss: 0-3% for a DPS
kick, Hammer of Justice, Counterspell and Shield Bash, 4% for a DK tank's Mind Freeze, 7% for a resto shaman's
Wind Shear. The test pools' lowest guids are tanks, so before job tanks were left out
they took most open casts: in window 54 they walked
up to 28 yd to 78, 49 with burrowers in tow; 25 of those burrowers submerged to full off Permafrost
within 20 s, some at 9-38%, and in the 11 phase 3s with one the walker died 18-35 s later under two
to four burrowers. First in reach, else first castable, of kick, pummel, shield bash, counterspell, wind shear, mind
freeze, hammer of justice, holy wrath (burrowers are undead on every difficulty), shockwave,
concussion blow, bash, war stomp, shadowfury; Spell Lock (its effect 68 interrupts) and Silencing Shot stop it too, left
to the class actions. Out of reach, it walks to the spell's DBC range less 2 yd with line of sight, or to melee
for a melee or self-range one (War Stomp, Shockwave, Holy Wrath). **A casting burrower never swings**
(its `UpdateAI` returns while `UNIT_STATE_CASTING`), **so the stop waits for the cast's last 2 s**, a
cast of 2 s or less stopped at once (user call, kept 2026-11-30): a holder out of reach walks in meanwhile, and the
[burrower guard](#how-the-bots-play-it) holds every bot's other kick, stun or silence at that burrower until
then. Stops at the start (window 87: a median
0.11 s into 4 s casts) gave about 46 s of casting a pull back to swings. Kicks are off the GCD, the
stuns on it, and a member on its GCD reads not ready (`CanCastSpell` checks strict), so the duty
passes to a ready one. Window 89 (late) against 87 (early): the side tanks' burrowers landed 0.347-0.373 hits a
contact second before phase 3 (0.340-0.375), burrower melee killed 21.3 a pull (21.0), 0.88 strikes landed a pull
(0.59) and 0.71 killed (0.52), the 4 and 8 s ones 0.53 (0.15); with stoppers picked by reach 0.13 and 0.03
(windows 92 and 93). Of window 89's 145 4 s casts with no kick or stun
from that list, 60 ended with the burrower dead and only 21 landed.

**Heroic side tanks keep Shockwave for it while he is up** (`anubarak side tank shockwave reserve`
blocks the class `shockwave` and `shockwave on snare target`); B's warrior cast 39 of its 41 on a
strike in window 85. Holy Wrath they spend on cooldown, as area threat too, and on a strike only when
it is ready: kept for strikes (r29) it went out 2.8 times a pull against 8.7 on cooldown, and its 3 s
stun of both burrowers between strikes is worth more: window 81's off-strike
Holy Wraths cut the burrowers' landed melee on the paladin in the next 3 s from 268 to 129 over 240
casts, and with it kept window 85's paladin side burrowers landed 0.374-0.392 hits a contact second
before phase 3 against window 81's 0.335-0.371. Neither keep cost threat: before the first tank
death burrowers were loose on the raid 345 s in 30 pulls (window 81) and 364 s (window 85, `--loose`).

**Submerge duty** (user call, 2026-11-29): a burrower casting Submerge (67322) takes a duty on the same list,
through `anubarak stun burrower submerge` (`anub.stunner`), but only a stun from that list already in reach,
with no walk, since the cast is 2 s. A kick can't stop it: `Spell::EffectInterruptCast` needs PreventionType
silence and 67322 has 0, with no `SpellInfoCorrections` entry; a stun does (`Unit::SetStunned` calls `CastStop`,
and -207 has no stun). A stopped one tries again 16 s after its cast began (`EVENT_SUBMERGE` repeats on a cast
that started). None for one phase 3 sends under. Window 67 had 147 Submerge casts, 137 of them under, giving
back 57.5 burrower lives, 38.3 in phase 3 (`--subcasts`).

**Phase 3.** The main tank chains `NextTankDefensive`. It needs its 120 s+ buttons there (Last Stand,
Shield Wall, Divine Protection, Frenzied Regeneration, Survival Instincts, Icebound Fortitude), so in
heroic `anubarak main tank defensive keep` blocks the pickup tank's class nodes of those from the pull
to `Swarm` at 50%+ health, as side tanks keep theirs (theirs through `Swarm` too). In window 52 the class nodes spent them in phase 1
(bears' Frenzied Regeneration at 96-100% just before a submerge, A's warrior Shield Wall at 71-100%),
and the main tank died first in 5 of 9 phase 3s, 31-72 s in, once its chain ran dry; CT and CU's bear
spent only Barkskin before phase 3. Leeching Swarm heals him by what lands, after
resists and absorbs, so every heal on a healthy non-tank goes back to him: in 2026-10-30 AA healers put
1.98M into non-tanks and 0.96M into the three tanks, who all died. Heroic (user calls, 2026-10-30, guide):

- **DPS** kill a wave up since `Swarm` like phase 1's (user call, 2026-10-31; guide: phase 3 "is identical to
  Phase 1") until his 22% (sent under instead, above) and unless he would die within 10 s (`LeftToSideTank`,
  `anub.p3wave`): his health over its net loss a second across the last 10 s, sampled once a second, read as a
  wave comes up and every 2 s while it lives, so a wave left alone becomes the focus once his loss stalls. Left,
  it is no focus, loose or other-side pick and stays on its side tank. In BH wave 7, left by the old rule,
  killed both side tanks 8-12 s in with 8.3M (about 44 s of damage) on him; a wave of four is 3.0M, about 15 s.
  In AA 35-48% of phase 3 damage went on burrowers.
- **Burst** (`ToCAnubarakBurstWindow`): in `Swarm` lust and the rest open once those burrowers are dead,
  15 s at most (AA's Heroism spent 21 of its 40 s on wave 6). Before it the rest wait from his 50%
  (user call, 2026-11-04: a 2-min one spent at 45% comes back 60-90 s into phase 3; CK 11 went 48-40%),
  released while he is behind: at his health loss since he came up (`surfacedHpPct`), 30% falls later
  than 5 s before the submerge. Heroism waits for phase 3 even then (user call, 2026-11-01): reaching
  phase 3 before the third submerge needs about 70% in three phase 1s, a coin flip decided by P1b's
  boss damage (BK 90k/s, BN 79, BP 72, BO 66; BN made it by 0.1 s, BP missed by 0.4%, about 1.4 s).
- **At risk** (`NextColdTick`): a Penetrating Cold carrier whose health plus frost absorbs at its next
  tick, after the swarm ticks before it (30% of current health each, 250 minimum, absorbs first),
  leaves 250 or less after that tick (`GetAmount()` × its frost damage taken, 0 when immune). No tick
  left before the aura ends is no risk. Non-tanks sit at 1-4k, so a fresh carrier dies at its first
  tick (3 s after landing) unless lifted; a shield survives the swarm, a heal mostly drains. Anti-Magic
  Shell counts as its 75% of each hit up to what it has left, and not past its end.
- **Own save** (user calls, 2026-11-05: phase 3 only, bubbles cancelled; `anubarak penetrating cold self
  save`): 68510 is magic-class frost with no dispel type, 6000 every 3 s for 18 s. Cloak of Shadows' 35729
  removes it (`SpellEffects.cpp:882`), Ice Block and Divine Shield too (`SPELL_ATTR1_IMMUNITY_PURGES_EFFECT`,
  `SpellAuraEffects.cpp:4057`), so the save cancels them once up (kept up, the mage can't cast and the
  paladin hits for half); Anti-Magic Shell takes 75% of every magic
  hit, the swarm's too, up to 50% of max health for 5 s (`spell_dk.cpp:1099`). No tank gets a bubble: it
  halves threat and an immune victim loses its creatures unless it taunts them (`ThreatManager.cpp:123`).
  Healers keep their rescue. In CJ 5 of 33 and CK 3 of 23 phase 3 carriers used their own; Anti-Magic
  Shell never went out (no DK class trigger), Felesta carried it 13.4 s in CK and died.
- **Saves wait for Penetrating Cold** (every difficulty, user call 2026-11-05): `anubarak swarm self save
  hold` blocks, in `Swarm` for a living non-tank bot with no Penetrating Cold and no burrower on it, the
  class `cloak of shadows`, `evasion`, `feint`, `ice block`, `divine shield`, `divine protection`,
  `dispersion`, `barkskin`, `shamanistic rage`, `icebound fortitude`, `anti magic shell`, `deterrence`,
  `enraged regeneration`, `mana shield`, `power word: shield` (on itself: a buff, so the heal multiplier
  misses it), `healthstone`, `healing potion`, `lifeblood`, `gift of the naaru` and `death pact` (40% health the
  swarm gives him, for a ghoul: 150 of the 181 lost in window 97's phase 3s). The swarm holds
  everyone at `critical health`, so in CL and CM ~12 class saves and 16-19 each of Healthstone and
  Lifeblood went at phase 3's start on bots carrying neither, and `coldself` then found nothing (rogue
  carriers 0 of 9 with a Cloak); Mana Shield soaked the swarm with mana and left both mages at 0% 40-50 s
  in. A carrier, always at `critical health`, gets them at once, but `deterrence`
  (`anubarak swarm deterrence hold`, 5 s without an attack, no ticks stopped) only with a burrower on it. Ice
  Barrier stays.
- **No global cooldown for nothing in `Swarm`**: `anubarak swarm water shield hold` blocks an elemental shaman's
  `water shield` from 30% mana (the swarm's ticks take its charges in 10 s: 4.3 casts a minute, 9% of its time),
  `anubarak swarm freedom hold` a paladin's `hand of freedom on party` for a tank standing still (a side tank
  snared on its patch, 17 casts a phase 3, 62-69% of them on one that walked under a yard in its 6 s).
- **Duty** (`anub.healduty`, latched as `Swarm` starts): priests and druids `cold`, paladins and
  shamans `tank` (the guide's split); with 2+ healers all on one side, the lowest guid goes over. A
  healer back from a res takes its class duty.
- **Assignment** (`anub.coldheal`, healer → carrier, by a healer's tick once per instance per ms):
  each carrier at risk, earliest tick, then one no cast or channel is heading for, then least left first, to the nearest free `cold` healer in heal range and sight; a
  healer at risk to itself. Kept until the carrier is safe, the aura ends or either dies.
- **Healing** (`GetAnubarakSwarmHealPick`), every healer bot, the first row with someone in heal reach
  and sight:
  1. itself at risk (`self`); else, under 1.2k health plus its Nature shields (four of the swarm's
     250 ticks) with no HoT on it, or under 750 with one (`floor`, user call 2026-11-18): its own
     power word: shield first, since an absorb feeds him nothing (no Weakened Soul), at 750+ its own riptide, renew or rejuvenation, holy shock
     or riptide, swiftmend, then the fastest rescue heal landing before 250 a second runs it out. Its
     saves stay held. CV 6:05 Prayer died 0.15 s before Tree's Rejuvenation ticked, Tree 6:48 with
     none;
  2. `cold`: its assigned carrier (`risk`), then a tank under 35% (50% with no `tank` healer alive),
     then with no carrier assigned a tank under 90% when no carrier is bare (user call, 2026-11-01: two tank healers fell behind three tanks, 7.6-13.3k/s taken
     against 6.5-11.7k/s healed, Prayer and Tree giving the tanks 52-153k a phase);
     `tank`: a tank under 50%, then the most urgent carrier at risk no assigned healer reaches, one nobody else is casting
     on first (`risk`): CQ 8:00.0 Holylight and Elemena both healed Shadow (21%), Tree was then assigned him
     with both casts in flight, and Nightwarrior (13%, in reach of all three) died;
  3. the lowest in the first of: a carrier this healer can cover (`bare`), another non-tank under
     1.2k health with no HoT on it, given riptide, renew or rejuvenation and nothing bigger (`hot`,
     not paladins), tank under 90%, carrier under 50%. No other non-tank, the healer itself included bar `floor`
     (user call, 2026-11-05: replaces the 2026-10-30 small heal under 10%); they live on their own,
     party and raid-wide heals (Sustain). `hot` is the exception for one whose passive healing
     falls short (user calls, 2026-11-08): health settles at ~3.3 × the healing a second, so CQ's
     phase 3 time under 1.2k (carriers included) read it, Trueshot 23%, Tree 21%, Elemena 18%, Power
     12%, Prayer, Justice, Nightwarrior 10-11%, Smartface, Hellflame 9%, the rest 0-4%, where a
     party heal check would also cover the ~11 in groups with none that don't need it. 1.2k is four
     of the swarm's 250 ticks, so the HoT's first tick 3 s on still lands; under 833 health each tick
     takes the flat 250 whatever the heal, so it feeds him little.

  Among tanks, one another player's cast or channel is heading for ranks behind one with none
  (`spread`): BT 5:55 a Healing Wave, Holy Light and Greater Heal landed on Bulwark within 0.75 s, the
  last overhealing, while Felesta died at 15%.

  Rows 1-2 at `ACTION_CRITICAL_HEAL + 12`, over every class heal, the rest at `ACTION_MEDIUM_HEAL +
  0.75`, under the mana tools. A carrier at risk gets the **rescue** (`CastAnubarakColdRescue`), the
  first `CanCastSpell` allows: on itself divine shield, divine protection, barkskin, pain suppression
  only under Weakened Soul; power word: shield (no Weakened Soul); holy shock, riptide, swiftmend (on
  Rejuvenation or Regrowth); the first of flash of light, flash heal, lesser healing wave, nourish,
  regrowth, holy light, greater heal, healing wave whose cast time + 0.3 s lands before the tick; else
  the cover. Otherwise a priest shields a tank first (an absorb never heals him); a bare carrier gets the **cover**, the first of
  power word: shield (no Weakened Soul), renew, rejuvenation, lifebloom and riptide, none from a paladin
  (Sacred Shield stays on the tank). Then `CastRaidThroughputHeal`, never Wild Growth: it heals five
  round the target, and the swarm hands the other four back to him. `anubarak
  swarm group heal guard` blocks Chain Heal, Prayer of Healing, Circle of Healing, Wild Growth (both
  nodes), Divine Hymn and Tranquility (only Tranquility is a `CastAoeHealSpellAction`), and
  `AnubarakSwarmHealMultiplier` zeroes, for every bot, an area heal and a heal on any non-tank without
  Penetrating Cold, the caster itself too. In 2026-10-30 BD Tree carried Penetrating Cold 12.4 of 15 s bare,
  cast 14 of 16 Nourishes on others and died, and Prayer died with no Renew and no shield on itself:
  `CastRaidThroughputHeal` tries HoTs last, and a carrier at 30-50% ranked under every tank under 90%.
  In BG (below) the old pick killed the healers: all four herded on one carrier, tanks under 50%
  outranked carriers at 4k, and Holylight (4.3k) never healed herself before her first tick.
- **Heals timed to the next hits on a tank** (user call, 2026-12-24: the main tank too, no raider): the shared
  [predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh), fed by
  `Jobs/AnubarakPredict.cpp`, every difficulty; `anubarak spike heal` at `ACTION_CRITICAL_HEAL + 12.8`,
  `anubarak heal ahead` at `+ 12.6`. Only for a tank he or a burrower is on, a Beacon's other target included;
  a burrower casting Submerge or going under doesn't count: it keeps its victim but swings at nobody.
  - **Who heals ahead**: paladin, shaman and druid, in that order (`AheadRank`), a priest only with none of
    them; one with two or three healers, none with one. Every healer answers spikes. One with a carrier in
    `coldheal`, on its `floor` or walking does neither: the stand's row is above both and takes every tick. In a
    replay of the 58 pulls below 38 of the 43 tanks lost with the raid up were outlived (11 of 13 with him on
    them), 33 without the druid, 21 on spikes alone.
  - **A tank is kept off the floor, not topped: 20%.** The hits landing within one heal's cast (1.7 s) take 25%
    of its health in the median and 53% at p95 with him on it, 25 and 82% under burrowers, and the forecast has
    them off already, each at its maximum. The 20% is what no swing timer shows: Freezing Slash (11.5k) or a
    burrower's second swing (11-13k at 9 stacks of Expose Weakness). 10% outlived 37, 30% 38 for 38 casts a minute
    instead of 24, 40% 36 for 54.
  - **What it feeds him**: 22.4k a second off the tanks in the replay against 22.2k, since a heal ahead takes the
    place of one the healer gave a tank anyway. The swarm takes a share of what is left and can't kill a tank, so
    the forecast leaves it out: with it in, no tank more was outlived for twice the casts.
- **Aura Mastery** (user call, guide): `anubarak aura mastery reserve` blocks the class node all
  heroic pull (it fired on any group damage, BG +4.5 s on Concentration). `anubarak aura mastery`
  (`ACTION_CRITICAL_HEAL + 13`, off the GCD) casts it for a paladin in phase 3 holding its own Frost
  Resistance Aura, when a Penetrating Cold round landed under 1.5 s ago and 2+ of its carriers are
  under the tick (`anub.mastery`); its 6 s cover the first two ticks. Frost goes to that paladin only
  in phase 3 (`frostWantsMastery`, [README](README.md)): before, Concentration Aura matters (user call),
  and in phase 3 nothing pushes casts back (66240,
  [raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md#reading-a-boss-script)).
  A swap only for Aura Mastery would cost two 1.5 s aura GCDs.
- **Healers stand behind the tank patches** (user call; `anub.hbehind`): heroic keeps spawning
  burrowers in phase 3 (`boss_anubarak_trial.cpp:263-264`), and they go for the healers. Each healer
  bot by guid takes a stand 10-32 yd behind the tank patches' midpoint, away from the centroid of the
  four tunnel exits ((740.2, 193.4), (694.5, 185.4), (732.0, 83.4), (694.9, 102.5), off the traces), up
  to 12 yd sideways: the most exit lines through a patch's 7.5 yd slow first, where a burrower crawls
  at 20% and its side tank takes it, then the deepest (user call: the longest walk for a pulled
  burrower); 3 yd apart, 8.5 off every patch, within 36 yd of the main and both side tanks and 32 of
  him (so it still heals melee carriers), measured from his drag anchor (him and the main tank) and each side tank's hold (backed up, with the pairs together), live only
  without an anchor (BR 6:24 all 4 stands dropped as Felesta chased a burrower 35 yd), on the floor (navprobe 2026-11-01: flat to 32 yd east of the midpoint (786.8, 130.6), rising in
  the south-east past it, x 824.8 off the mesh). From his 35% in a phase 1 they walk one at a time,
  healers being unable to cast on the move: the next once every earlier one stands within 6 yd of its
  own, none while a tank is under 50% (`wait`). Then too (and while it is on its `floor`) a walk to its stand, or to the usual one
  meanwhile, stops and waits (`hstand` `heal`): the walk outranks the urgent heals (60.45 over 42), and
  BT 5:52 Tree walked 7 s through the crash. Held stands stay until 3 yd past those reaches (else
  each tank step moves a healer); that one alone is dropped, and a bot without one has its tick ask
  again once a second, else keeps its usual stand (`none`): in BQ and BP a submerge drag left an empty
  assignment latched for the rest of the pull. All clear when he goes under.
- **Ranged behind the tank patches** (user call; `anub.rbehind` `go`/`none`, `anub.rstand`
  `walk`/`hold`/`none`): in heroic phase 3, all at once, each ranged DPS bot by guid takes a stand from
  the same slots after the healers, within 28 yd of his anchor and 36 of every healer stand, 3 yd off
  every other; none on sphere or battle res duty. `anubarak ranged stand` at `ACTION_RAID + 0.45` (dodge held
  and Permafrost aside) walks it there; `anubarak ranged stand hold` blocks formation, follow and flee,
  reach spell stays. In BN's P3 the ranged stood 35-48 yd west of the healers and burrowers killed two.
- **Ranged and healers bring a burrower to its side tank** (user call, 2026-11-02; `anub.lead`
  `walk`/`wait`/`none`): every difficulty, a ranged DPS or healer bot a selectable burrower is on,
  its owner's side tank usable, walks once that tank is over 25 yd off (its 30 yd taunt less 5) to
  20 yd short of it, round any patch, not while the walk crosses the spike's path; melee don't. None
  for a tank, a marked bot, the escort, sphere or battle res duty, or while the raid gathers (a bot
  off the gather is a kite bystander). While one is on it, its healer or ranged stand waits
  (`hstand`/`rstand` `lead`). BR 1:01 Trueshot stood under one 12 s, Felesta 51-58 yd off.
- **The druid main tank stays in bear form all fight**, but for a battle res of its own:
  `anubarak main tank bear hold` blocks its `caster form`, `anubarak main tank bear form` shifts it
  back. Out of combat in a submerge it went caster 1-8 s in for Rejuvenation and Mark of the Wild,
  came up with 0.8-6.7% mana, too little to shift, and blocking only a submerge's last 10 s left it
  there: window 64's B and C bears came up in caster form at 32 of 42 emerges, his hits landed at
  16 (mostly one of 33-57k) and killed it at 5, two of them wiping the raid in P1b (window 63, the
  old core: 37 of 49, 3 dead).
- **A bear side tank leaves form between waves, by design**: once its burrowers die it casts Rejuvenation or
  Mark of the Wild from caster form and shifts back 0.2-1.5 s after the next wave spawns, its rage refilling
  from the first hit (2026-11-25, 8 test pulls: 100 Rejuvenations, one burrower hit out of form).
- **Mana before phase 3** (user call, 2026-11-01): Holylight came in at 46-62% and was at 6-23% 45 s
  later, Elemena 55% to 3-11%, the class Divine Plea firing twice in 7 min. **Mana**, heroic, unmarked:
  `anubarak divine plea` for a healer paladin bot under 80% mana, not in `Swarm`, no
  tank or carrier under 50% (it halves healing 15 s); `anubarak innervate healer` (every phase) for a
  druid bot but a tank, Innervate ready, on the healer in reach and sight with the least mana but
  itself, at 70% or less and under its own, from caster form unless in Tree or Moonkin Form, which allow it
  (BO 5:22.4: the bot bear main tank dropped
  Dire Bear Form for it, took 57.6k and died 5 s later). It must outrank the class `cat form` (28): below it
  a cat shifted back before every cast, window 89's two cat druids trying 60 times a phase 3 minute with
  none cast, 11 Cat Form casts a minute, in cat 70% of it and 11-16% under their phase 1 damage. A healer
  priest's Shadowfiend and shaman's Mana Tide go at 70% mana or less in every phase
  (`anubarak shadowfiend due`, `anubarak mana tide due`): their 5 min cooldowns allow a second in phase 3 only if the
  first goes by about 2:00, and the class lines (50% and 40%) put it at a median 3:19 and 5:35.
  **`anubarak mana hold`** (heroic, before `Swarm`, healer bots) zeroes the class heal, blankets and party
  shields included, on a tank at 90%+, a Penetrating Cold carrier at 70%+ and anyone else at 85%+, the marked
  kiter never; on a tank or a carrier a lasting heal (HoT, shield, Prayer of Mending, no area one) still goes.
  In windows 91-93 a healer spent 35-60% of its mana a minute there, half of it on those, 58-69% of all healing
  overheal: the class `save mana` rule starts at 60% mana, and 62% is what healers brought to phase 3. Held
  (window 95), they bring 67%: direct heals on full carriers stop, and the casts go to the lasting heals it
  lets through (a priest's 33 > 37% a minute on the full) and to tanks at 70-90%.
  `anubarak self innervate guard` blocks the
  class `innervate` for a druid tank always, else while another healer has less mana: it blocks the
  class `innervate on healer` too, which casts under that name. **Warlocks and mages top up**
  (`anubarak mana top up`, every difficulty, user call 2026-11-04): from his 40% until `Swarm`, a
  warlock bot Life Taps to 95% while over 50% health, and a mage bot under 60% Evocates while he is
  down; the spike dodge still breaks the channel. In `Swarm` the class tap waits for 45% health
  (`CastLifeTapAction::isUseful`), which the swarm never leaves, so warlocks went 88% mana to 51% at +30 s, 22%
  at +60, 10% at +120 and wanded 11-28% of the time, 8k/s of the raid's damage; a tap costs 1.7-2.3k and gives
  16-18%, and they stand at 3.3k median (1.2k kept is where `hot` starts): replayed, 2.2 taps a minute and none
  run dry.
- **Tank saves stay for the tanks** (heroic, user call 2026-11-04): `anubarak swarm save hold` blocks
  the class `lay on hands`, `lay on hands on party`, `pain suppression`, `pain suppression on party`
  and `guardian spirit on party` in `Swarm`, which fire on anyone the swarm holds at 10-25%; the tank
  rescue casts them directly and the carrier rescue keeps a priest's own Pain Suppression. CA's three
  went on non-tanks in phase 3's first 18 s, then the tanks dipped under 35% 38 times with none left.
- **One paladin keeps Judgement of Light on him** (every difficulty, user call 2026-11-04). It doesn't
  stack: 20185 lacks `SPELL_ATTR3_DOT_STACKING_RULE`, so the later replaces the earlier
  (`Aura::CanStackWith`), and a paladin's judgements are single target and replace each other. Each
  time his is missing or under 3 s, the turn goes to the living unmarked paladin bot with the most mana
  that can judge him now (known, off cooldown, affordable, in reach with talents and in sight, not
  capped on him), a healer counted 20 under, held until it is due again or the holder no longer can
  (`RefreshLightJudge`, `anub.judge` `<name>:<mana%>`); a rotation since the holder loses its own
  Wisdom's mana return. `anubarak swarm light hold` blocks every paladin bot's class `judgement of
  light`, which goes on the current target, often a burrower; `anubarak swarm judgement hold` blocks
  `judgement`, `judgement of wisdom` and `judgement of justice` for one whose Light is on him. In CA only
  Holylight judged Light (2 casts, about 40 of 118 s), Justice and Bulwark Wisdom. CL 86.9 of 113 s, CM
  79.6 of 112: Justice, always in melee, judged Wisdom every 8-11 s, so his judgement was on cooldown as
  Light came due and the others out of its 10 yd; left as is (user call, 2026-11-05).
- **Healing Stream in phase 3** (every difficulty, user call 2026-11-04): every shaman bot puts down its
  own Healing Stream unless its Mana Tide is out, and `anubarak swarm mana spring hold` blocks
  `mana spring totem`, which the water totem strategy would put back. In CA only Totemist's was out.
  Mana Tide shares the water slot and stays (user call, 2026-11-08: phase 3 is mana-hungry): CQ
  Elemena's at 6:25.6 left her group with no stream for 13.7 s and Prayer died 7 s in; `hot` covers
  the gap.
- **Sustain** (guides: Warcraft Tavern 25, Tentonhammer, Engadget; no real-raid log was reachable): the
  raid stays low, healers on the tanks and Penetrating Cold; melee, hunters and affliction warlocks live
  on passive healing, Judgement of Light above all, out-healing the 250 minimum tick; mages, moonkins and
  healers go in a Shadow Priest's or Shaman's party for Vampiric Embrace or Healing Stream, which heal
  only that party. CA per non-tank, k/s alive: Judgement of Light 0.1-0.5 to melee, 0.02-0.05 to
  hunters; Vampiric Embrace 0.18-0.22 and Healing Stream 0.12-0.14, each under the minimum tick alone,
  about 0.34 together. Its phase 3 non-tank deaths before the collapse: 5 Penetrating Cold mid-debuff
  (carriers 11-15 s of 18 with no HoT or shield), 2 the minimum tick, 1 Mandibles. Party layout is the
  raid's. Health settles where the 30% drain meets what comes in, about 3.3 × the heal a second; the
  250 minimum lands at 170-260 after resists, so with no healer cast a non-tank needs ~0.3k/s. Healing
  Stream reaches its party within 30 yd of the totem (52042-58759), Vampiric Embrace within 100 (15290).
  CL/CM per non-tank, k/s from outside the healers, items left out: own + raid-wide Totemist 1.88 (Feral
  Spirit once), Agony 1.56 (Siphon Life), Obliteration 1.54, Malediction 1.45, Assasin 1.00, Shadow 0.76,
  Deathsong 0.71, Angry 0.58, Mighty 0.43, Hellflame 0.37, Justice 0.34, Fel 0.21, Trueshot 0.24,
  Nightwarrior 0.24, Stormweaver 0.09, Druidica 0.07, Holylight, Prayer, Tree, Elemena ~0 (Mana Shield
  aside, both mages ~0.1); Elemena's Healing Stream 0.22, Stormweaver's 0.15, Totemist's 0.14 (melee,
  Fel, Druidica, Power; not the healers or hunters), Vampiric Embrace 0.20. Four sources, two at most to
  a group, against nine near zero: the layout for this roster (user call, 2026-11-05) is (1) Elemena,
  Stormweaver, Holylight, Prayer, Tree, both streams at the healers' stand, 0.37-0.46; (2) Malediction,
  Totemist, Druidica, Power, Smartface, 0.30-0.46; (3) the three tanks, Agony, Obliteration; (4) Trueshot,
  Nightwarrior (~0.24, short; `hot`), Fel, Hellflame, Justice; (5) Assasin, Shadow, Deathsong, Angry, Mighty.
  CQ swapped Totemist in for Stormweaver and Bulwark for Tree: Totemist's stream (5:05.4 at (781,
  134), never moved) sat 38 yd off the healers' stand ~(819, 131), out of its 30 yd, and Tree had
  0.01k/s.
- The guide's Fortitude and Commanding Shout cancel is skipped (user calls, again 2026-11-08): ~2.4k
  and ~2.8k a non-tank save 50-115k of the 6.45M the swarm gave him in CQ (his max 35.35M), once,
  while Judgement of Light, Improved Leader of the Pack and Fel Armor heal a share of max health;
  the three tanks gave him 2.73M of it.
- **Passive healing stays** (user call, 2026-11-30, final): paladins keep judging Light and the shadow
  priest keeps Vampiric Embrace, though dropping both would take about 4.5k/s off the swarm's food
  (Light 3.5k/s to non-tanks, whose melee keep 0.5-1.4k/s of other healing).

Otherwise healers lead with Penetrating Cold carriers below 90% (heroic 70%, none another healer's cast is
heading for), or bare at any health with the cover first, in heal range and line of sight (guide: "1-3 healers assigned solely to" it), lust waits for `Swarm`, latched per instance, and
personal burst is unrestricted.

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
  35% until it lands only moved the casts under 35% (RAID+6.5).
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
- A shaman kites on foot ([Ghost Wolf](#how-the-bots-play-it) is outdoors only); Totemist's boots carry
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

**The pairs brought together are safe but no faster** ([how](#how-the-bots-play-it)): 30 pulls at 25H on build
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
| `sidemelee` | Heroic phase 2: `1` while the bot is one of its side's [side melee](#how-the-bots-play-it), `0` once it isn't |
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
he was up with burrowers out. `--summary` is the banner, `--p3open` and `--p3waves`. Per flag:

- `--phases`: spans, his health at each edge, deaths per phase.
- `--pull`: who stood west of the Web Door or above z 200 at the pull and when each got in, stage 9 to
  the pull, the first `intro` send with its bot and seconds before the pull, the player nearest his wait point and each bot tank's yards at the engage, one inside 23 yd
  flagged, and the healers' mana; per role the bots' median yards from him at the engage and seconds to a
  target in reach, and per warlock bot its Demonic Circle: Summon casts in the first 10 s with yards off the
  centre.
- `--spike`:
  - each 67574 window: kiter, `kite` branches, seconds, outcome, when the spike first came within 12 yd,
    Hand of Protection on the kiter, its own Divine Shield, Ice Block, Feign Death or Vanish, `protect`
    rows; Impale on anyone else; `dodge`, `protect`.
  - seconds per `kitestage`, the boosts and immunities cast, an own immunity with no `protect` `self` in
    the 2 s before flagged `unasked`, the spike's distance from the gather (the living bots holding
    `gather` since he went under, the kiter left out) at each mark's end and the kite patch alive, an end
    by death or own immunity within 20 yd of it flagged, the spike's closest approach to each latched
    tank patch, under 11.5 yd flagged (a spent patch's last read is about 11), a window that spent a tank
    patch, and a kiter marked within 7.5 yd of a Permafrost centre.
  - the spike's and kiter's speeds at each immunity, one on a spike no faster flagged (speeds are medians
    of moving 250 ms snapshot steps, 0.2 yd/s slack), seconds stalled per window (under 1.5 yd in 1 s), a
    tank patch spent in `run` or `boost` flagged, per submerge the living players within 8/12/20 yd of
    where he went down by role and the first kiter's distance from the spike.
  - per kite a walk flip-flop (move targets 5+ yd apart reversing 3+ times in 2 s), the nearest Hand of
    Protection-ready paladin when the spike first came within 12 yd (ready: a bot, alive, unmarked, its
    Hand cooldown off `anub.hands`, else 300 s since its last, no Forbearance on the kiter; past 30 yd
    flagged), Feign Death dropped within 100 ms.
  - per kite its `kiteplan` terminals and `used` (a tank patch spent for `patch`, the hand on the kiter
    for `hand`, both for `patch+hand`, its own immunity for `own`), a value carried from the last kiter
    counting only with no row of its own within 1 s of the mark; tallies and a kiter dead with its
    terminal unused.
  - per patch kite its turn (the first `bridge` row, else the first `patch` stage, `immune` for
    `patch+hand`), the `kitemove` then, the patch, and whether the spike failed on it; per `patch+hand`
    the Hand at the turn, turned without, or asked and never landed (older traces: Hand of Protection
    casts within 1.5 s of the turn); the spike's first pass within 14.5 of a patch before the turn, a
    patch it spawned inside counting once it leaves; Impale on a side tank.
  - per `patch+hand` kite its Hand against the catch the reader predicts (the kiter on its heading at its
    measured speed, then the ring; spike steps from its last restart), the spike's speed and distance
    then, whether the patch followed under it; a `hand` row with no `ask` before it is the Hand at the
    catch, its turn the first `patch` stage after; after a `turn` the nearest ready paladin; per submerge
    the seconds into phase 2 when its first tank patch went (its `patchN` latch let go).
  - per kite the escort's distance at the claim, at the kiter's boost before any Hand and at the end, its
    seconds in Permafrost, its walk and dodge swaps within 1 s, a kiter dead to anything but the spike
    with its own unused, claim to cast; then a kiter within 15.5 yd of a tank patch under a hand, an own
    after a hand ran out, a boost in a hand's first 8 s, `second` grants, and per submerge the seconds
    kited and idle, the terminals, the seconds after its first tank patch and kiter deaths; heroic, kite
    tools (Sprint, Dash, Nitro, Divine Shield, Ice Block, Vanish, Feign Death) a bot spent off its mark
    before phase 3 and still on its base cooldown as a submerge's spike came up, per phase; each Demonic
    Circle teleport with the spike off the kiter and the circle (where it landed when the summon came
    before the trace), the boost before it and its pass by the circle, and the seconds stood on landing;
    each Hand of Protection on a bot warlock kiter, its circle in reach flagged; per submerge his
    distance from the gather; Cat Form and Feral Charge among the boosts; per kite `kitepred` at the mark
    against the real end, the `kitepath` picks with seconds held, a turn past 90° within 1 s of the last
    flagged `reversal`, and the first predicted hazard against the first real one (the planner's rules: a
    tank patch, a kite patch other than the pick's or under 12 s of spike age, the gather, Impale or
    death); a pick carried from an earlier mark counts only with no row within 1 s of it.
  - per kite the kiter closing 2+ s on a spike no faster than itself (its speed within 1 s), ending
    within 12 yd, with the gap, summed per pull.
  - per side tank and phase the seconds on escort duty with a living burrower on it (CR Bulwark P2b
    35.3).
  - the kite move points' yards ahead of a kiter running over 9 yd/s against one running (CU median 15.6
    vs 9.4).
  - per submerge the bystanders' gather/dodge swaps within 1.5 s and dodge walks.
  - a Hand of Protection with a boost the kiter cast later in its kite, patch kites turned within 3 s of
    a boost going out, and each `escort` `patch` wait: where, its yards to the kite patch and the kiter
    at the Hand or the kite's end.
  - each `+tp@` plan with its cast or `never cast`; per patch fail with the next mark 3-5 s on, the
    spike's walk over the idle (range, median) and its yards then to a tank patch, under 16.75 flagged;
    per patch kite's turn the Hand-ready paladins within 30 yd and a warlock's circle in reach.
  - per kite each Sprint, Dash or Nitro with the spike's speed (-0.5 to +1 s) against the kiter's run
    over the 1.5 s before, one no faster flagged; the first against its pick's `+boost@` (on time within
    0.5 s; only on traces carrying one); the `standby` escort's yards to the kiter at the first `protect`
    `hop`, past 30 flagged; after an own ending or a patch end, the next mark's leg until the spike is
    within 12 yd of its kiter or its spot at the mark, any patch it passes within 11.5 yd (BM 1:22 Vanish
    spent side 1's tank patch +1.1 s in, BM 3:44 #1118 +4.1 s, BL 1:39 #576 +2.6 s); summed per pull.
  - per submerge the most `kitespent`, over 1 before the third flagged, and each Hand of Protection with
    its caster's cooldown off `hands` (CA: Holylight 4:00.7 180 s, Bulwark 6:57.2 300 s).
  - the spike's 3D yards from each patch it spent as the mark came off, median and max: a max past
    11.5 means a patch bigger than 2.0.
- `--pursuit`: pure pursuit replayed per kite at 3 and 6 s, end and patch-pass error, flagged past a 1.5
  yd p90.
- `--kitesim` (25H): the planner ported (its `Rules` read from the header, a missing one refused)
  replayed from each bot kite's start (spike step off its measured speed, patches by kind off the
  latches, the gather as formed 10 s into the submerge, life from the submerge, 7 yd/s, the world frozen
  at the start; no Hands, own immunities, speed boosts or bystanders; the next leg and the hand-on raid
  pass ported, the own immunity's faster-spike rule only in its tests), closed loop as the native test's:
  per kite the first pick as `kitepred`, the replay's end and the real one, raid and tank passes; for
  fresh-spike kites patch ends under 10 s, tank passes (also inside the planner's margin) and raid passes.
- `--spheres`:
  - flying above z 150 and patches below 146 from the 34606 rows, a low one with no Permafrost `hz`
    centre on it falling; patches gone within 3 s of a mark ending, heroic spheres left, `sphere` and
    casts at a sphere; per mark, tank and other patches, flying and falling spheres and the `sphere`
    holders in the window; per duty span, the holder's casts at any sphere, since the note names the duty
    and not the sphere, and its `drop target` rows.
  - what downed each sphere (hit rows on spheres, logged from the pull and asked again at every phase
    edge for a trace opened later, else the last cast at it; pet to owner, DoT or area flagged), where a
    tank patch landed against its spot, each grip, whether it landed (from the DK's spot at the cast) and
    the side that latched it against the side it served, each side's first patch (grip or shots, killer,
    off-spot distance), and per submerge the tank patches spent against `allow` (`over` past it, heroic):
    side, when it went (its sphere's last sample), the mark that ended within 3 s of it or ran then,
    seconds in, its last `kitestage`, and when the side's patch came back after the emerge.
  - each grip's `gripstep` reaching `kill` or dropping to `none`, a gripped sphere back above z 150,
    `spot0`/`spot1` changes (off-spot read from them once written).
  - per far grip each link (DK, cast, landing, distance to the spot before and after) and `relay` rows; a
    Death Grip whose 49576 triggered no 49560 from its caster within 5 ms flagged `no pull`, tallied per
    caster.
  - heroic, per submerge each kite sphere downed from 30 s before he went down, its spend and the kite it
    ended, under 15 s in flagged, a spike that came up with no kite patch down flagged, the kite patches
    on the floor as he went down, under 2 flagged, and allowance 0 with no `allow` rows.
  - each grip landing's yards to the other side's patch, or to a sphere its earlier grip landed that it
    latched later, under 20 flagged `never latches`, and each heroic kite sphere's yards to the nearest
    tank patch as it came down, under 30.75 `near`.
- `--burrowers`:
  - life, submerges, share of samples within 9.4 yd of a Permafrost centre, Shadow Strike casts and
    whether 66134 damage followed, `interrupter`; each burrower's time holding `focus` and the share of
    living DPS bot samples on it meanwhile; `dps`.
  - each `anubarak interrupt shadow strike` walk of a tank holding a side or him: `own` (to a caster on
    it) or `open`, yards, burrowers on it, those under within 20 s.
  - each burrower's exit, side at the spawn then each owner after (a dead side tank moves them all, so
    the last says little), seconds to the first tank and to its owning side's tank, the spawn side tank's
    distance from its spot, per wave the focus start against the next wave, DPS bot casts at a burrower
    other than the held `focus` (by caster and spell; triggered ones, humans and casts during the
    target's Shadow Strike left out) and each `focusdue` drop with the focus still sampled.
  - per burrower when it came up and whether it died inside 30 s, counted per wave, per `focus` pick its
    seconds since it came up and distance to the nearest side tank and patch (flagged `before its tank`
    unless a tank within 5.8 yd has it or it is under 10%), per burrower held on a side tank its median
    distance from that side's patch centre, `sidetank` `gather` and `mstand` rows.
  - per submerge where it went under, the nearest patch, patches alive, its side tank alive and how far,
    its target (pets and ghouls as "Name (Owner)") and why it could go under.
  - each opener (the encounter's own creatures skipped) and the three players nearest its exit at the
    spawn.
  - `focus0`/`focus1` with a side column (older traces `focus`, side `-`), the share on a focus
    over its side's group, a cast off focus only when neither side's focus held it, and says when
    `focusdue` is absent.
  - each burrower pulled off its side tank by a non-tank within 15 s of coming up, with the seconds it
    had held and the puller's casts on it in the 3 s before, triggered ones marked `*`.
  - per wave and side the seconds from coming up to its first `focus0`/`focus1` pick and the side tank's
    peak Expose Weakness to the next wave; in phase 3 the `p3wave` rows (merged over bots), when the wave
    died and each side tank's fate.
  - each side tank Righteous Defense that took the other side's burrowers, with the member's health (CR
    Elemena 100%).
  - side changes after a burrower's first owner with both side tanks alive, per phase (CU P1c 4, P3 6).
  - Bladestorm casts with a burrower within 25 yd, `anubarak burrower guard` vetoes on it, `anubarak
    burrower threat cap` vetoes per bot.
  - each run of 3+ burrowers on one side tank with its taunts in the second before (Righteous Defense
    once per burrower) and, per phase, the samples with the two sides' burrowers within 12 yd.
  - each tank taunt onto a burrower kept or lost 1.5 s after its 3 s, by its yards at the cast, within 40
    and beyond, and the lost ones with no hit from the tank inside them (a cast at it, or a side tank
    area spell with it within 11.5 yd); each Bladestorm's burrower closest over the spin, inside 9.5 yd
    flagged.
  - each pulled-off burrower's seconds until a tank had it back and the taunt that did it.
  - per melee bot the seconds on a burrower no tank within 5.8 yd held, by `anub.dps` (BK-BN at 5 yd
    14-36 s, about 70% `loose`).
  - per heroic phase 3 focus pick its depth from the nearest centre, the phase 3 ring's reach and its
    side's melee on it.
  - `anub.dps` `capped` rows per ranged bot.
- `--frenzy`: the gaps between one burrower's landed melee hits on a tank by the other living burrowers
  within 12 yd of it at the first (3 and up together); the two latched side tanks' yards apart, in
  bands, while each has a burrower on it within 7 yd, against the samples with one of each side's
  within 12 yd of the other's; per tank death the most burrowers within 12 yd of one on it and the mean
  swing load (each on it 2 to the power of those near, a held pair 4) over the 10 s before, and its
  burrower melee then.
- `--pairs`: per wave landed while he was up the tank patches' yards apart; over the snapshots 14-44 s after it
  with a burrower within 7 yd of each side tank the two pairs' yards apart, the share with every burrower and him
  inside one 8 yd spell, with opposite ones within 12 yd and of held ones off the ice; his health lost until the
  next wave or the phase's end, the `near0`/`near1` seconds, `together` and the `area` casts; the side tanks a
  burrower killed before phase 3.
- `--subcasts`: each burrower Submerge cast (67322) by phase, under (its 68394 inside 2.5 s) or stopped,
  the duty's stuns cast at it inside its 2 s and the stun action's OK acts, the burrower lives the ones
  under took back, and who held `stunner`.
- `--strikes`: each burrower Shadow Strike by phase, landed and killed by cast time, and how it ended by cast time
  (landed; stopped; the burrower died; cut short by no listed stop, a pet's stun say; ran out on nobody); the
  first stop per
  cast by its caster's role and kind (kick, Spell Lock and Silencing Shot included; stun; an area stun reaching
  it) with the burrower's landed
  melee on a tank in the 4 s after (a Shadowfury logs no target, so one reaches burrowers within its 30
  yd range plus its radius), and its seconds into the cast by cast time with the cast left, split by the
  stopper's last OK act into the duty's stops and the others', with those over 2 s before the end
  (early) and under 0.5 s (close); per spell and role the stops that left it casting 0.2 s later; each landed one of
  2 s or more with its victim's yards when the stop was due and at the end, the stops tried, the `interrupter`
  holders then and the bots idle in reach 1 s before the end with a kick or Hammer of Justice ready; `stopfail`
  counts; the tanks' Holy Wrath and Shockwave while he was up, on a strike or
  not, with the burrowers' landed melee on the tank 3 s either side of those off a strike; who held
  `areastun`.
- `--loose`: per side (`bside`) and phase, burrowers come up, those pulled off the side tank by a
  non-tank within 15 s, and once on a tank, up to the pull's first tank death, the seconds on a non-tank,
  its landed melee on non-tanks and the non-tanks it killed.
- `--standin`: each `standin` span with how it ended (`emerge`, `released`, `main dead`), the most
  burrowers on the main tank and on the other side's tank, the main tank's lowest health and death inside
  or 10 s after; runs of 3+ burrowers on one side tank while he was down.
- `--sidemelee`: heroic, per submerge and side: its holder's first hold of a side burrower, the last one's
  death or those carried into phase 1, and over that span the `sidemelee` bots (older traces: the first
  two melee of the `dside` group) within 6 yd of a side burrower, at the gather (10 yd) or away, their
  walks between the two and damage by target kind; the side's tank deaths in the submerge.
- `--threat`:
  - per surfaced window: his target by role, time from each emerge to a tank; his legs, runs of samples
    flagged moving of 2 yd or more start to stop, their yards and reversals past 120°; his median
    distance from the drag anchor over samples with both tank patches latched, before the window's first
    `submerge` row; taunts on him, Righteous Defense counted when its friend was his victim, split bot
    and human; `pickup` and `anubarak threat cap` veto rows per bot.
  - the main tank's share of samples inside 7.5 yd of a patch and his distance to each tank patch at
    every submerge, under 25 yd flagged.
  - per window the longest stretch 10+ yd off the anchor with no drag leg, cut at the first submerge leg,
    10 s or more listed.
  - per window, up to the submerge drag, the drag legs that set out with him within 8 yd of the anchor
    (the midpoint of `spot0` and `spot1`, else of both latched patches) with his yards, and his seconds
    over 8 yd off it.
  - when the submerge drag left, and each Freezing Slash on its tank from 3 s before it set out (pre-step
    or `subhold` included; CR +1.5 s, CS -0.4).
  - drag pre-steps (counted as legs) and `subspot` rows per window with how far he went down from the
    last spot, `no submerge leg` (no `submerge` or `prestep` row after its first search) with its
    `subhold` rows.
- `--dps`: per phase and role (bots) the share by target kind, moving, yards a bot split by the `by` of
  the last `move` row within 4 s (steps under 0.3 or over 30 yd left out), damage per second by target
  kind; his health lost per phase 1, under 20% flagged; `dps` rows per role; each `dside` group per wave;
  melee walks across the midline between `spot0` and `spot1` (5 yd either side counts as neither), into
  the other group's half flagged `astray`; per phase 1 its first `push` with his health and seconds left,
  the submerge drag after it with its `drag` row, and whether phase 3 or a submerge ended it.
- `--p1budget`: per phase 1 and the submerge after it, in hit points: the raid's damage dealt (the
  `dealt` column, humans' part apart), his loss, burrower health taken per wave (`*` on one that came
  up 35 s or less before its phase 1 ended), scarab health taken, and the rest. A fall counts at the
  sample before it, a death at its last sample, so health a burrower's submerge gave back still counts.
  Per late wave: the longest `lateleft` hold and the focus latches' time on it while its phase 1
  lasted, then each burrower's death by phase and seconds into it.
- `--submerges`: per phase 1 his health at its edges, the dead at its end, `--threat`'s two reads and how
  it ended: the percent over 30 at a submerge, or phase 3 with the seconds left to the submerge and the
  health that is at the pace of his last 20 s; per submerge and as phase 3 starts the spheres flying and
  the kite and tank patches down; per submerge its kites, kiters dead and patches spent.
- `--swings`: per phase, role and move pair the walks to one goal, 8+ yd off to another and back within 5
  yd inside 15 s, with yards (CC P2 melee gather/stand 47, P1b side tank ready/follow 42).
- `--frost`: seconds carrying Permafrost (the 67857 `aura` stream) per group (main, side and other tanks,
  melee, ranged, heal; humans left out) and bot, he up and down, every stint over 3 s with its target at
  the start, `leave` counts.
- `--tanks`:
  - per wave and side tank the Expose Weakness peak and seconds at 5+, each `defensive` with its stack
    and health (a magic-only one on a side tank flagged), each tank death with damage by source, heals
    and absorbs in the 12 s before, its last `defensive` and highest health in the 6 s before, each
    tank's defensives from its cast rows (`anub.defensive` writes only on a change); the long ones
    (120 s+) a side tank or the main tank cast outside phase 3 at 50%+ health and a side tank's in phase
    3, a side tank's before phase 3 by where they fell (a phase 1 before its second wave, from it, or a
    submerge), the early ones at 35%+, each side tank death then by where its last fell and by where
    it fell, a side tank's phase 3 ones by the wave they fell under (before the first landing after
    `Swarm`, the first, the second, later), all and at 35-50%, with each side tank's first phase 3
    death by that wave, per side tank death its last cast of each, the main tank's phase 3 casts made
    with another of its own still up (each button's buff read from its cast), and the vetoes of the main
    and side tank keeps, swarm chain and snare taunt guard by action. A cast's health is after the last
    `dmg` or `heal` row on it when that is newer than its snapshot (max health from back-to-back melee
    hits): a 300 ms snapshot read 55% for a 38% Last Stand.
  - per side tank before phase 3 and its first death, the seconds a burrower on it stood within 6 yd and
    its landed burrower hits a second of that; both split by the tank standing or walking (`snap` column
    8) and the burrower in its front 180° by its `snap` facing or behind, a hit from beyond 6 yd at its
    snapshot counted apart, as its time is not contact; standing with it in front, the
    hits landed a swing off the gaps up to 6 s between one burrower's landed hits at 1.22 s a swing; the
    `backup` rows.
  - each run of the main tank's Expose Weakness: its peak, the burrowers on him at a stack (the shared
    aura's row names only the first caster), his area casts from 5 s before.
  - a tank form or stance (Dire Bear, Bear, Defensive Stance, Righteous Fury, Frost Presence) lost while
    he is up and not at a death, with the `act` row and prerequisite that dropped it and when it came
    back.
  - each emerge with a living tank out of the form or stance it held before: when and by which `act`
    row it came back, else its death, and his landed hits on it meanwhile.
  - side tank area casts per surfaced phase by spell (triggered ones left out) and `saoe` rows, and per
    side tank ground area the burrowers on it at the cast inside each second (Death and Decay on their
    midpoint within 15 yd), empty half its duration flagged.
  - per side tank and area spell its `anub.saoe` picks, its casts, and the area threat or rotation cast
    `FAILED` under that pick.
- `--healers`:
  - per healer and phase the median distance to the main and each side tank, seconds over 35 yd from a
    side tank a burrower is on, `follow` rows, each engine's pass count (no row names the engine per
    tick, so a total), `raid healer engine` in the coverage, `hstand` rows, per side tank and the main
    tank the seconds with no healer within 40 yd.
  - each bot paladin's `toc.aura` seconds per resistance, a tank on one flagged.
  - each healer's first `hbehind` `go` and the seconds until it stood at its stand (`hstand` `hold`,
    under 1.5 yd in 1 s), and each burrower within 5.8 yd of a healer in phase 3 with no step from its
    exit or emerge within 7.5 yd of a Permafrost centre.
  - per side tank its phase 3 seconds with under 2 living healers within 40 yd, each stretch of 0.5 s+
    with its move rows' `by` from 6 s before.
  - a healing table per phase on Warcraft Logs' rules (effective plus absorbs to the shield's caster,
    overheal over gross, HPS, share; pets and totems to their owner); the trace has no heals onto pets
    and no swarm heal on him.
  - each healer's mana at phase 3's start and 30 s in, its Divine Plea, Innervate (with target), Hymn of
    Hope, Shadowfiend and Mana Tide casts by phase, and the druids' `anubarak innervate healer` acts that
    cast it and that didn't.
  - per warlock and mage bot its mana at phase 3's start and 30 s in, and its Life Taps and Evocations
    from his 40%.
- `--swarm`:
  - phase 3 length, 66240 per bot, lust against the phase 3 start; per 5 s his health, the median tank
    and non-tank health, the swarm and the healers' heals onto tanks, carriers and others; bot heals cast
    onto a non-tank with no Penetrating Cold, a healer itself included, items left out; DPS samples on
    him and on burrowers up at its start or newer; those burrowers' last death against lust and `burst`
    `open`; bot burst cast from his 50% (the code's `ANUBARAK_BURST_HOLD_PCT`) to phase 3, flagged unless
    `behind`; Penetrating Cold windows and heals onto the carriers, `defensive`, deaths.
  - each healer's phase 3 seconds under 5% health and its lowest, a death to a swarm tick of 250 or less
    flagged (CV Prayer, Tree, Holylight).
  - per Penetrating Cold carrier in phase 3 its seconds with no HoT or shield of those carried, a death
    flagged.
  - the `swarmheal` counts per healer, `healduty` and `coldheal` spans, and per phase 3 Penetrating Cold
    wave its first ticks survived, the frost holder, Aura Mastery up at ticks 1-2, `mastery` rows, the
    resisted share per tick and per carrier its health at the landing, its margin at the first tick (the
    reader's own risk model: health × (1 − drain)³ against the tick, no absorbs or timers; a survived
    tick's margin clamped to 0, the pool read at first sight), fate, heals and absorbs before it by
    source and its `coldheal` healer; a herd is 2+ healers' heals on one carrier within 1.5 s while
    another at risk got none; each phase 3 Lay on Hands, Pain Suppression, Guardian Spirit and Hand of
    Sacrifice with its target's health and its caster dead within 10 s, and the tank dips under 35% with
    the first of them onto it, else whether it died.
  - per class the phase 3 Penetrating Cold windows with the carrier's own save inside, and `coldself`;
    per class save and heal item of the self save hold its phase 3 casts by non-tank bots carrying
    Penetrating Cold, a burrower on it, or neither, and the hold's vetoes per bot.
  - per non-tank its effective heals received a second alive by kind (healers, own, Judgement of Light,
    Vampiric Embrace, Healing Stream, other, items), the swarm's drain, `bare` (less the healers, the
    items and a healer's own; under 0.3 flagged `short`), `gap` (the longest stretch alive with no
    Healing Stream or Vampiric Embrace tick, 5 s+ flagged `long`, - with none; CQ Holylight 16.0, Elemena
    12.6, Prayer 7.5) and the party heals that reached it, the HoTs cast onto a non-tank under 1.2k with
    no Penetrating Cold (their ticks left out of the breach line), Judgement of Light's uptime on him
    read off the casts (a creature aura, never recorded: 20 s each, cut at that paladin's next
    judgement), each paladin's judgements, `judge` rows, and each shaman's water totem at phase 3's start
    and 10 s in.
- `--race`: phase 3 up to its first tank death: his loss and the swarm's healing; per 20 s the living
  healers' mean mana and casts a minute, their heals on tanks (with the overheal) and the rest, the swarm
  and other damage on tanks, the tanks' health and the damage by role; the tanks' Demoralizing Shouts and
  Roars before phase 3 and in it.
- `--ahead`: phase 3's heals ahead: cast a minute, through, let go or broken, by healer, the health the hit would
  have left; the spike answers by spell; the tanks dead within 4 s from 60% or more and all lost with 70% of the raid
  up, by who swung at them last; and to the first tank death the share of hits of 8k or more with a cast heal under
  way, healer mana, raid deaths and what the swarm took. `--ahead --window <window reports or traces>` sets a set of
  pulls beside their values before these heals and their aims.
- `--p3budget`: phase 3 up to its first tank death in k/s: the damage by role, on him, what he kept, on burrowers;
  how much more on him a kill needed before half the raid was dead (0 a kill); the swarm off tanks, carriers and
  the rest by what had healed its victim (each tick takes the victim's heals since phase 3's start in
  proportion, the start's own health last in); the healers' heals by whom and their mana; each tank's damage by
  source; the ranged's wands and Life Taps.
- `--p3open`: phase 3's opener against the next wave's landing: the burrowers left from phase 1 with
  their health then and their deaths, those alive at the landing, the DPS bots' `dps` seconds per value
  until the last died or the landing, each side tank taunt onto a burrower while holding two with the
  other side tank alive (the player it was on, the tank dead within 20 s), and the first side tank
  death against the landing.
- `--p3waves`: heroic, per phase 3 wave its landing, his health then, its life and its first `p3wave`
  `leave`; over that life the DPS bots' samples on him and on it by role; per side the share of the
  samples its side tank held a burrower with the side's focus empty, by the best reason a held one
  gave: `left` (up after the swarm began, under a `leave` verdict), `walking` (out of the core's melee
  range of the tank, the leeway while both move), `settling` (in it short of the 4 s hold under 6 Expose
  Weakness stacks), `unfrosted` (settled, off Permafrost) or `due`, and that share up
  to the wave's first tank death; per side the hold itself, from the first of the wave's burrowers in
  its tank's reach to the focus first taking one; the tank deaths to the next landing, main or side.
- `--p3sides`: heroic, per phase 3 wave up to its last death, else the next landing: the ranged bots' seconds
  per `dps` value, up to the sends their samples on the side the ranged rule gives, of all on a burrower while a
  tank held two, those while neither did, and its changes (those no burrower death explains); per side its tank,
  its burrowers' deaths after the landing (by their `bside` 10 s in, or at an earlier tank death), the melee and
  ranged samples on them, the burrower damage on the tank, the seconds two or more were on it and its death.
- `--p3sends`: heroic phase 3 from `sending` to its first tank death: his health and what he kept, the holds and
  their yards off the nearest patch, each Submerge cast with the seconds its tank had held the burrower, whether
  it was a side's job in the 6 s before, under or stopped, and once back whether on the same tank; the health a
  send cost, the ranged bots' seconds per `dps` value, each side tank's seconds by the burrowers up on it within
  8 yd.
- `--p3leads`: heroic, per phase 3 wave and living side tank: when its first and second burrower came within 8 yd
  of it, its most yards off its landing stand up to 4 s after the first, when it stood on its send hold; from the
  first to there (else 30 s, the next landing or its death) the seconds it walked with one of the wave's in contact,
  those with its back to one, the hits landed meanwhile; its death; the means of waves sent and those before.
- `--healmana`: per phase before phase 3 the healers' mean mana at its edges, effective healing and overheal, and
  per healer class the mana a minute by spell, the share of it on a target the mana hold takes as full, and the
  `anubarak mana hold` vetoes.
- `--scarabs`: scarabs alive at each emerge +0/10/20/30 s with targets, the main tank's Mandibles stacks
  then, lives per phase, Mandibles damage and peak stacks per player per phase; per victim its Mandibles
  stacks gained moving or standing with the median gap to the scarab, and the seconds one within 15 yd
  was on it by `scarabkite` (CA Trueshot 5 moving, 4 standing, median 5.8 yd); while he is down the
  stacks by the victim's yards from the gather (the `anub.gather` holders' mean spot) and how it moved,
  gathered melee seconds on a scarab target in and out of its 7.7 yd reach (`anub.gather` `hold`,
  `reach` or `scarab`) and walking into it (`reach`), and submerge scarabs' lives by their share within
  10 yd of the gather.
- `--redirects`: each Misdirection and Tricks with caster, recipient, the caster's target and a
  burrower's target 1-8 s on.

Caveats:

- **A `patch` outcome is an inference:** the mark came off with no Impale and no death. A patch seen
  going within 3 s confirms it; an immunity reads the same without one. `emerge` is a mark that
  ended within 3 s of the phase 2 edge with no patch seen going.
- **A leg starts on his first sample flagged moving**, so it misses up to one snapshot of walk.
- **Creature auras are never recorded**, so a burrower's submerge is read as its health going back to
  full, after 5 s unsampled or as a 15-point jump; that heal now lands as it goes under, so one within
  6 s of a sampled Submerge cast (67322, 68394) reads its emerge 31 s on. Its Permafrost is its
  distance from a Permafrost centre: 6 yd plus 0.389 and its combat reach 3 ([Adds](#adds)).

Baselines:

- 2026-10-26 25H wipes C, D, E: Hand of Protection on a slower spike C 1:22, E 1:22 and 1:47; patches
  spent in `run` C 1:57, 4:13, D 2:03, E 1:44; 10-13 players within 20 yd at each first submerge; `raid
  healer engine` absent, healers 13-19 yd from the main tank with 7-45% of passes on the non-combat
  engine; Anti-Magic Shell on a side tank 5 times.
- 2026-10-26 late 25H wipes F, G, H: Misdirection 18/17/28 all to the main tank, Tricks 22/18/27 with 19/12/19
  to melee DPS; openers on a non-tank 23/24, 22/24, 26/32; main tank Mandibles stacks at the emerges 11,
  4 / 9, 13 / 0, 10, 7; raid Mandibles a phase 1 443-829k; pursuit patch-pass p90 0.3-0.4; flip-flops G
  Mighty 2:09, H Prayer 6:16 (and four short ones); paladin past 30 yd at 3 of 5, 2 of 3, 1 of 5 kites.
- 2026-10-27 25H wipes I, J (`1496982cf`): his health a phase 1 I 24.8/13.7/14.3/14.8%, J 19.6/16.1/4.0%;
  melee 142-255 yd a bot a phase 1, moving 24-59%, 17-55 midline crossings; ranged 27-43 yd; held off J
  P1c 64.8 s.
- 2026-10-27 afternoon 25H wipes K, L (`8145d288f`): his health a phase 1 K 22.0/19.1/17.7/9.2%, L
  20.8/21.5/11.7/11.6/3.4%; melee 105-218 yd a bot a phase 1; kites K 10, L 13, L's four deaths with a
  patch unused (Prayer 1:22 and 8:51, Druidica 3:44, Stormweaver 8:29); K 1:22 Power's spike 14.2 yd from
  a tank patch 8.7 s in, never turned; Impale ×6 on Felesta K 6:57; the main tank at Expose Weakness 5 L
  3:31.
- 2026-10-27 evening 25H wipes M, N (`5d6963920`): his health a phase 1 M 25.1/17.3/3.9/0.4%, N
  25.6/12.3/4.1%; the first tank patch of each submerge M 11.9/7.1/15.2 s, N 15.2/10.2 s into phase 2;
  patch walks taken M 3/3, N 2/2; kite deaths M 7 of 15 (a human's first, then 5 in the gather), N 3 of
  9; far grips 46-49 yd off side 1's spot; N P1b drag held 56.3 s.
- 2026-10-27 night 25H wipes O 4:17 (59.8%), P 8:08 in phase 3 (28.4%), Q 6:54 (43.1%) (`fdb3a950f`): his
  health a phase 1 O 23.6/16.4, P 23.9/19.1/17.8/8.9, Q 24.2/20.9/11.8%; tank patches spent a submerge O
  1/1, P 2/1/2, Q 2/1/1, 5 of the 14 in `run`; the first of each submerge O 13.7/11.9, P 37.9/15.9/18.6,
  Q 14.4/15.2/14.4 s into phase 2; kite deaths O 2, P 2, Q 5; flip-flops O 2, P 2, Q 3; Death Grip with
  no pull Q Felesta 2 of 7, Obliteration 1 of 4, Deathsong 1 of 2.
- 2026-10-28 morning 25H wipes R 8:13 in P1d (36.1%), S 6:01 (43.9%) (`4cad7660b`): the first tank patch
  R 33.9/27.9/10.3, S 33.9/5.7 s into phase 2; kiter deaths R 0, S 4; gather/dodge swaps within 1.5 s R
  1,555, S 427; Impales on bystanders R 7, S 5; runs of 3+ burrowers on one side tank R 8, S 7; the two
  sides' burrowers within 12 yd S P1b 99 of 200 samples.
- 2026-10-28 evening 25H wipes T 0:48 in P1, U 5:23 in P1c (56.8%), V 9:03 in P3 (15.7%) (`076b7ce55`;
  main tank human in T and U): tank patches spent a submerge U 1/2, V 2/2/0 (no sphere left for V P2c, 3
  kiters dead there); kiter deaths U 1, V 4; hand kites with the escort within 30 yd at the claim U 1 of
  3, V 2 of 4; main tank with no healer in 40 yd T 8.8 s.
- 2026-10-29 25H wipes W 6:53 in P2c, X 8:27 and Y 8:33 in P3 (`32ba6602d`; main tank and Deathsong
  human): boss at the third submerge W 35.5, X 42.2, Y 35.3%; tank patches spent a submerge W 2/2/1, X
  2/1/1, Y 2/2/1, every sphere; a side bare with burrowers out W 81, X 87, Y 84 s; kiter deaths W 1, X 1,
  Y 0, all in P2c; Hand within 1.1 s of the catch in 9 of 9 patch+hand kites.
- 2026-10-30 25H wipe Z 6:55 in P2c (`e131b1990`; Ecoterrorist the bot main tank, Deathsong human, 4
  healers): boss at the third submerge 47.3% (phases 1 -23.2/-17.3/-12.1); side-tank deaths 4, 3 in the
  40 s drag; no tank patch spent by a kite; no kite patch down as P2's and P2c's spikes came up;
  flip-flops Justice 6:06.9, Tree 6:34.3; Hellflame's teleport at 4:25.8 landed 25.6 yd off the spike.
- 2026-10-30 25H wipe AA 7:05.6 in P3 at 15.7% (`f87f49475`; as Z): two submerges, phases 1
  -26.0/-22.1/-21.9, phase 3 at 5:56.5; Bulwark pulled him at 21.2 yd; in phase 3 his net loss 0.14%/s
  for 25 s, then 0.42%/s, swarm 3.61M (non-tanks 2.89M), healer heals onto non-tanks 1.98M against 0.96M
  onto tanks, DPS on burrowers 35% melee / 48% ranged, 42 burst casts in P1c, the three tanks dead
  6:35-6:43, 31 deaths.
- 2026-10-30 evening 25H wipes BA 8:29 in P3 at 26.8% (three submerges, P1c -19.5%) and BD 7:15 in P3 at
  7.0% (`06fd22497`; Ecoterrorist and Deathsong human): BD phases 1 -27.3/-20.4/-22.1, phase 3 30 → 7.0%
  in 78.8 s, Heroism at +15.3 s; one kite patch down as he went under in each of BD's submerges.
- 2026-10-30 night 25H wipes BF 6:51 at 15.2% (`06fd22497`) and BG 6:55.8 at 14.3% (refine-17 without the
  10 yd step; as BA): BG no death before phase 3, six kites, no kiter death, side tanks' area casts every
  phase, phases 1 -30.9/-20.4/-18.5; its first kite spent tank patch 1 (he went down 17.8 yd off it under
  the human main tank). Phase 3 from the Chronicle logs (`log_file` d242a72b BG, fd225ee8 BF): BG 66.4 s,
  7.48M to him (113k/s), the swarm healing him 1.94M (29k/s); BF 54.1 s, 7.45M (138k/s), 2.20M (41k/s);
  his phase 3 pool is 10.6M (35.35M = DB 27.19M ×
  `AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_HEROIC_BOSS_HEALTH` 1.3), so about 110-125 s at that damage. Raid
  healing the first 30 s 70k HPS (Holylight 22-24k, other healers 7-10k, non-healers 18-21k). BG's
  healers died to Penetrating Cold from +29 s (Holylight, Prayer, Elemena), then the tanks; carriers
  surviving their first tick 9 of 20 (5/2/2/0 a wave). BF's healers died to burrowers (6:30.8-6:34.8,
  refine-16's healer stand). A real 25H kill's healing table (Warcraft Logs, 90.8 s): five healers
  24.0/9.9/9.0/7.2/5.8k HPS at 1-16% overheal, non-healers 19.5k, 75.5k in all, so throughput matched;
  the gap was who got healed in the 3 s before a first tick.
- 2026-10-31 evening 25H pulls BH (wipe 7:05.5 in phase 3 at 11.5%), BI (reset in P2b at 4:51.8, 49.1%,
  every patch spent) and BJ (reset in P1c at 5:01.5, 55.7%) (`a27289245`; Ecoterrorist and Deathsong
  human): first kites spent a kite patch BH 7.9, BI 8.7, BJ 4.6 s in; BI P2b both tank patches (Angry 4.5
  s, Assasin 13.7 s); BJ Obliteration 4.1 s in side 1's slow, Assasin's Vanish 19 yd from the gather
  handing the spike to two Ice Blocks, Druidica dead with no Hand within 39 yd, Elemena's spike restarted
  11 yd off a tank patch and spent it in 0.9 s. BH phase 3: 11 of 15 carriers through their first tick,
  no healer dead to Penetrating Cold, Aura Mastery at 6:12.959; Felesta dead 5:54.2 at 9 stacks, wave 6's
  focus 14 s late, 41.5k in her last second; wave 7 (6:22.2) left to the side tanks, who died 6:30.7 and
  6:34.8.
- 2026-10-31 late 25H on the new [kite planner](#the-kite-planner) (BK 649_2_anub-arak_1793481371 wipe P3 6:58 18.7%, BL
  …481941 wipe P3 8:39 14.6% after a third submerge, BM …482612 reset P1c 6:00 46.3% with both side 1
  tank patches lost, BN …483135 wipe P3 7:35 15.4%): fresh kites ended on a kite patch 13.5-17.3 s in,
  `--kitesim` matching (BK median 14.5 against 14.3), no bot kite passing a tank patch, patch ends under
  10 s 1, 2, 0, 0. Own immunities ended 8 kites at 13-18 s, 6 with 15+ s of life left; speed boosts went
  3 times on base-speed spikes; 13 kites planned a Hand, 2 landed; main tanks died 26-51 s into phase 3.
- 2026-11-01 25H on refine-20 (`ce5fdfc39`; Ecoterrorist a bot; BO …524813 wipe P1c 6:04
  35.7%, side tank Felesta dead 2:54 to burrowers at 9 Expose Weakness, main tank 5:23; BP …525315 P1c
  ended at 30.4%, wipe P3 7:44 25.9%, P2c with no kite patch): fresh kites ended on a kite patch
  13.5-17.3 s in or `patch+hand` 18.6-21.3, no tank patch spent, no next leg past a patch, 5 Hands cast
  0.0 s after the claim; 4 of 5 own immunities 1.5-3.6 s in on base-speed spikes, BP Felesta's walk-in,
  BO Fel's refused Hand.
- 2026-11-01 25H on refine-21 (`297f14857`; BQ 649_2_anub-arak_1793557563, P1c ended at
  33.7%, third submerge, wipe P3 9:35 7.5%): 7 kites, 0 Impales, 4 patch ends 13.5-24.9 s, 3 runs to
  the emerge 20.2-28.9 s; the behind stands latched empty at 6:00 (as BP) so no healer walked behind in
  P3; Holylight died to a wave 9 burrower, then both side tanks.
- 2026-11-02 25H on refine-22 (`5ed464d7f`; BR 649_2_anub-arak_1793574219 P3 from 30.0% at
  5:49, wipe 6:53 19.7%; BS …574963 P3 from 30.1% at 5:51, wipe 6:38 21.4%): 6 kites each, every
  Nitro and Dash on its pick's second, BR 0 Impales; BS Tree's flinch the only kite death. Phase 3 is
  the open race: BR held him at 27.5% 5:59-6:14 while DPS spent 48% of samples on the 4 burrowers
  carried in, BS lost both side tanks 10-12 s in.
- 2026-11-02 25H on refine-23 (`8772f7e75` and the upstream merge; BT
  649_2_anub-arak_1793641400 P3 from 30.0% at 5:49, wipe 7:23 17.8%): 6 kites, 0 Impales on kiters, no
  death before P3. P3 opened on wave 6's burrowers, both side tanks at Expose Weakness 6-8, their
  defensives spent in P1c: Felesta 100% to dead 5:51.5-5:55.7 (73k, only her own Death Strike healing
  her), Bulwark at 22% meanwhile.
- 2026-11-03 25H on refine-24 (`9b42ae717`), `649_…`: BU `2_…1793655469` (third submerge at 31.1%,
  no kite sphere left, 3 kiters dead to Impale), BV `54_…1793659375` and BX `54_…1793660225` (reset after wave
  1-2 burrowers killed Bulwark, Trueshot, Tree, Assasin), BW `54_…1793659605` (P3 from 30.1% at 5:52.9, wipe
  7:03.7 at 18.6%), BY `54_…1793660401` (P3 from 30.0% at 7:23.4 after P2c, wipe 8:36.9 at 21.4%). Both P3s
  opened on a wave up 11-16 s, killed in 25.5 and 36.9 s while he went 30.0 → 29.5% and → 30.8%; the next
  landed +29 and +34 s; the main tank died +34.5 and +49.6 s, the raid within 25 s more. Roster damage
  155-195k/s, about 166k/s net on him once a wave is dead; healers 10-19k/s each while alive.
- 2026-11-03 25H pulls on `9f9731e30`: BZ reset at 1:24.1 (Elemena and Felesta dead to burrowers); CA
  phase 1s 25.3/20.7/22.8% (P1c to 31.0%), phase 3 from 30.1% at 7:16.6 for 118 s, wipe 9:14.7 at 12.7%;
  warlocks Life Tap 8 each from his 40% at 5:40.8.
- 2026-11-04 25H pulls on `45e2f6963`, `649_54_anub-arak_…`: CB `1793794923` push `on:21:29` at 42.4%,
  phase 3 from 30.1% at 5:58.5, wipe 7:40.0 at 21.1%; CC `1793795524` `on:28:29` at 43.7%, phase 3 at
  5:59.9, wipe 7:33.6 at 12.8%; both wipes burrowers after a side tank fell, phase 3 pace 0.089 and
  0.184%/s against the 0.125 the Berserk needs.
- 2026-11-04 25H on refine-27 (`fa41b0760`), `649_54_anub-arak_…`: CD `1793813520` (main tank dead
  0:29, wipe 6:05 at 30.2%), CE `1793814021` (P3 from 5:51, wipe 7:43 at 6.2%), CF `1793814928` and CG
  `1793815172` (reset 1:59 and 1:44, side 1's tank patch spent in P2), CH `1793815405` (P3 from 5:47.8, wipe
  8:25 at 9.4%). Every submerge of CD, CE, CH spent both kite patches, the first 19.5-26.6 s and the second
  38.5-47.3 s into phase 2, each kite 13-22 s in; Hands cast 1, 1, 0; no Demonic Circle teleport; shot kite
  patches 19.1-84.9 yd off the nearest tank patch, three under 30.
- 2026-11-04 25H on refine-29 (`391288e51`), `649_3_anub-arak_…`: CJ `1793826735` (P3 from 5:50.5,
  wipe 7:49.8 at 4.8%), CK `1793827587` (P3 from 5:40.4, wipe 7:10.9 at 8.9%), no death in phases 1-2. Felesta
  first dead in both (CJ 7:16.7, CK 6:27.1); side tanks under 2 healers within 40 yd at the first phase 3
  wave CJ 3.5 s, CK 3.8 + 3.1 s (CI 5.3); Death and Decay 6/6 and 6/7 cast, 0 `FAILED`; burst from his 50%
  to phase 3 CJ 35 (13 not `behind`), CK 15 (11).
- 2026-11-04 25H on refine-30 (`63ade6a51`): CL `1793831836` (Ecoterrorist dead 0:29.3 to a
  first-wave burrower and his 37.7k swing, rezzed; P3 from 5:55.8, wipe 7:48.8 at 5.9%), CM `1793832446`
  (P3 from 5:45.6, wipe 7:37.8 at 9.1%). First phase 3 deaths CL Mighty 6:31.8, Elemena 6:54.8, Prayer
  7:03.8; CM Felesta 6:43.0, her burrowers then four more; burst released `behind` at his 50% in both;
  phase 3 Righteous Defense all within 40 yd; carriers' own saves CL 5, CM 2.
- 25H on refine-31 (`cb42837b9`): CN `1793918278` (wipe 7:30.2 at 11.6%, Felesta dead to
  her burrowers 6:40.6 and again 7:10.4), CO `1793918863` (wipe in P1c at 50.3%: Stormweaver and
  Malediction impaled kiting, Ecoterrorist dead 4:53.8 to Freezing Slash and a 21.4k swing), CP
  `1794147150` (Holylight and Prayer with no party heal dead to the swarm 6:27.8-7:18.8, wipe 7:52.3 at
  4.2%), CQ `1794147772` (kill 8:03.2; Trueshot and Prayer dead to the swarm, Angry, Prayer and
  Nightwarrior to Penetrating Cold, Stormweaver to a scarab at Mandibles 9 in P1c). Phase 3 side tank
  under 2 healers CQ Felesta 0.2 s; F-list saves on bots carrying neither 1; mages 74-76% mana 30 s in;
  first Penetrating Cold ticks survived 31 of 35; herd rows 6.
- 25H on refine-32 (`44b6dcaa0`): CR `1794263639` (wipe in P1c at 48.4%: he went down by
  side 0's patch, spent 1.6 s into the first kite; Obliteration, Bulwark, Hellflame and Malediction
  impaled; 5 burrower submerges with their tank alive; Bulwark dead 5:01.2 under four, the main tank
  5:07.96 to Expose Weakness from a loose one), CS `1794264114` (kill 7:19.3, no deaths). CS: no circle
  summon in the first 10 s, 15 `hot` casts, herd rows 2, the two sides' burrowers never within 12 yd.
- 25H on refine-33 (`0ff058cb1`): CT `1794829976` (kill 7:27.4, one death), CU `1794938939`
  (kill 8:10.1: side 1's patch spent at 4:41.7 ([the move](#the-kite-planner)), re-latched 71 yd off its spot; phase 3 healers
  40-47 yd from one side tank for 90-104 s, Elemena and Felesta dead to burrowers, four to the swarm
  and Penetrating Cold; phase 3 142.3 s against CT's 104.0). Both: no escort under a burrower, no
  Righteous Defense take, no burrower submerge.
- CV `1795027085` (2026-11-18, the upstream-PR cleanup's clear; refine-34 live): wipe in phase 3, `.die`
  at 4.7%. The cleanup kept behaviour: renames and `inline` constants only, c5's group memos fill what
  the old walks tested, the same 82 nodes as CT, the other four bosses killed. Phases 1-2b clean, boosted
  kite move points 10.7 yd ahead (median). Phase 3: Prayer, Tree and Holylight died to the swarm's
  minimum tick (see `floor`), then their cold carriers; healers under 5% in phase 3: CT 3-15 s each
  (down to 1.25%), CU 7-29 s (Prayer dead to a 190 tick at 7:31).
