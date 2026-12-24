# Saviana Ragefire: settled facts and audit

Hand-written sections first; the generated sheet follows untouched from `# Fact sheet`. `S:n` =
`boss_saviana_ragefire.cpp`, `I:n` = `instance_ruby_sanctum.cpp`, `core` = `src/server/game`, `SAV:n` =
`src/Ai/Raid/RS/Action/RSActions_SAV.cpp`. Distances are centre to centre unless "edge" is written: her
combat reach is 6.3 yd (5.25 x scale 1.2), 7.6 while Enraged, a player's 1.5. Nothing here was seen in a
trace: no trace of map 724 exists. Compass: +x is north, +y is west.

## How the fight works here

**Sizes.** Heroic is the same fight as normal: 10H runs entry 39747 and 25H entry 39823
(`difficulty_entry_2/3` = 0), and the only `RAID_MODE` (S:150) repeats its values.

| | 10N, 10H | 25N, 25H |
|---|---|---|
| Entry | 39747 | 39823 (`GetEntry()` still returns 39747) |
| Health | 4,183,500 | 13,945,000 |
| Swing, damage modifier | 2 s, 90.5 | 2 s, 141.7 |
| Flame Breath | 74403: 24.5-31.5k, 60 degree cone | 74404: 33.7-43.3k, **24 degree** cone |
| Fire Nova, each | 78723: 7.6k | 78724: 9.5-10.5k |
| Flame Beacons | 3 | 6 |

Health is before mod-dungeon-scale (`configurationOverrides/DungeonScale.env`: raid boss health x1.3, so
5.44 M / 18.13 M; the orchestrator confirmed it on the running server). No berserk. She runs and flies at 15 yd/s.
Spawn (3151.39, 636.85, 78.74) o 0.

**Ground phase** (S:84-86, 152-161), one event per update, deferred while she casts.

- **Flame Breath**: first at 10 s, then every 20-30 s. 2 s cast at her victim, fire, everyone in the cone
  within 30 yd. Only `spell_cone` 74403 widens the cone to 60 degrees; 74404 keeps the DBC's 24. She is
  immune to interrupts, so the tank always takes it: about 28k on 10-man and 38k on 25-man before
  resistance.
- **Enrage 78722**: first at 15 s, then every 15-20 s, lasts 10 s. +150% melee haste, +20% size, and every
  2 s a Fire Nova to **everyone within 100 yd, line of sight ignored**: 5 novas, 38k (10) or about 50k (25)
  per player and per Enrage if it runs out. Its dispel type is ENRAGE (9): **Tranquilizing Shot or
  Anesthetic Poison removes it and stops the novas and the haste together.** The first nova comes 2 s in, so
  a removal within 2 s saves all five.
- No cleave and no tail swipe in the script.

**Air phase** (S:140-172). First at 30 s, then every **65 s**: the repeat is 50 s, and `DelayEvents(15s)` on
the next line pushes every queued event, the new flight included
(`src/common/Utilities/EventMap.cpp:108-120`). So about 30, 95,
160, 225 s. The same call holds breath and Enrage for 15 s after takeoff; an Enrage cast just before takeoff
still ticks in the air.

| After takeoff | What |
|---|---|
| 0 s | `REACT_PASSIVE`, `AttackStop`, rises 6 yd where she stands |
| 2 s | Flies to the fixed point (3155.51, 683.84, 95.00): 47 yd from her spawn, 65 yd from the current tank spot |
| about 5.5-6.5 s | Arrives. 1 s later **Conflagration** 74452, cast triggered: no cast bar |
| about 6.5-7.5 s | **Flame Beacon 74453**, 5 s, on 3 (25-man: 6) random players: any role, tanks too, any range, no sight needed |
| about 11.5-12.5 s | Every beacon blows up, below |
| about 12.5-13.5 s | Flies to (3151.07, 636.44, 80.00) |
| about 16-17 s | Lands, 0.5 s later `REACT_AGGRESSIVE` and picks the top of her kept threat list |

- **The blast.** At the end of the beacon she casts 74456 on the beaconed player: 8.3-9.7k fire to him and
  everyone within **10 yd**, 5 s of confusion, and for those 5 s each player hit deals 2.3-2.7k fire a second
  to everyone within **8 yd of himself** (74457; ignores sight, as the aura that fires it does, core
  `Spell.cpp:8484`). Every bystander caught becomes another source, so n
  players caught in one clump take about n x 2.5k a second each. Confused players wander about 2 yd
  (`ConfusedMovementGenerator.cpp:29`). A beaconed player alone takes 9k and 5 x 2.5k of his own: about 21k.
- The beacon 74453 can't be dispelled, immuned or outranged (`NO_IMMUNITIES`, 50,000 yd). **The blast can be
  immuned:** 74456 and 74457 lack that attribute, so by their data an immunity to fire up at the 5 s mark
  (Divine Shield, Ice Block, Cloak of Shadows) saves the marked player the hit and the confusion. The blast
  still goes off on his place for everyone within 10 yd. Not seen in a trace.
- **A tank with a beacon** may still be confused when she lands. A confused player is suppressed on the
  threat list (`ThreatManager.cpp:129`), so she goes for the next one: the second on threat has to be a tank,
  or a taunt has to be ready.
- **Phase signal.** `GetReactState() == REACT_PASSIVE` is set at takeoff and cleared as she turns aggressive
  (S:141, 166): exact. `IsLevitating()`, the current code's signal, is rewritten by
  `Creature::UpdateMovementFlags` (core `Creature.cpp:3416-3460`) and her movement template hovers on the
  ground, so it is not a phase flag; whether it lies in play needs a trace.
- **Hitting her in the air.** She hovers at z 95 for about 7 s. A 30 yd spell reaches 37.8 yd from her centre,
  a 35 yd shot 42.8. From her landing point the distance is 50 yd, so nobody there reaches her; from about
  y 650 westwards (+y) casters do. The floor there is the shoreline (z 76.4) and then the lake bed
  (z about 63, `probes-minibosses.md`).

**Taunt and CC.** Takes taunts, no diminishing returns. Immune to all other control, silence and interrupt
included (`creature_immunities` -361).

**Threat.** Engage and a 5 s pulse put the zone in combat, so everyone is on her threat list from the pull.

**Instance.** Open from the start, independent of Baltharus. No boundary, no leash (I:28-32). IN_PROGRESS at
engage, NOT_STARTED on evade, DONE at death. Her death with Baltharus DONE makes Zarithrian attackable. Pack D
patrols to (3191.59, 629.54, 79.01), 40 yd from her: uncleared, it can walk into the fight (`trash.md`).

**What a tactic choice rests on**

- Enrage is the raid damage of this fight: 10 of every 15-20 s on the ground, about 3 per 65 s cycle, so
  114k (10) or 150k (25) per player and cycle if nobody removes it. No hunter and no rogue in the raid means healing 38-50k per Enrage and
  a tank under +150% swings.
- Beacons land with no warning beyond the takeoff 6.5 s earlier. A beaconed player has 5 s and runs about
  35 yd in them, minus reaction. Spreading 10 yd before the beacons land asks nobody to react; a loose clump
  asks the 3 or 6 marked ones to leave, and everyone else to stay out of their way.
- The confusion takes 3 or 6 players (healers included) out for 5 s, ending about as she lands.
- Breath is the tank's only big hit and comes in a known window: a tank cooldown answers it. Everyone else
  only has to be out of a 60 (25-man 24) degree cone.
- Four or five seconds of the flight are dead time for everyone near the tank spot; standing west (+y) of
  y 650 at takeoff gives ranged about 7 s on her.

## Contradictions with the generated sheet

- **No creature row for her at all**, health, speed and hover included. Values above.
- **FLIGHT repeat 50 s** is 65 s in play, and every other timer slips 15 s with it (S:145-146).
- **CONFLAGRATION "cast 1 s"**: the script casts it triggered (S:150), so there is no cast to see. The first
  sign is the beacon aura.
- **74456 and 74457 are missing** (the blast, the confusion, the 8 yd pulse): 74455 names 74456 only as a
  value, and the script throws it back at the player (S:216).
- **FLAME_BREATH "range 20 yd"** is the cast range; the cone reaches 30.

## Audit of the current strategy

Nothing sits behind a gate, a definition or a probe (conventions 1, 2, 38). Three nodes share
`ACTION_RAID + 7` (20): beacon, tank position, melee spread. "find target" by name is safe here: the pull puts
everyone on her threat list and no other unit has her name.

| Node | What it does | Against the server | Broken |
|---|---|---|---|
| `rs saviana conflagration` +7 | A beaconed bot takes the nearest free of 8 slots on an 18 yd ring round the tank spot (SAV:62-133) | Right idea, 5 s is enough to get there | Neighbouring slots are 13.8 yd apart and "arrived" is 3 yd, so two can end up 7.8 yd apart, inside the 10 yd blast. The slot is not checked against unmarked players. Fixed ring on unprobed floor; an unreachable slot is walked to anyway (`exact = false`). No cast interrupt first (18). Unlocked file-static map (26). A beaconed main tank leaves too, with nobody told to take her at landing |
| `rs saviana tank position` +7 | Main tank only: stand within 3 yd of the spot, 20 yd while `IsLevitating()` (SAV:135-161) | A fixed spot 17 yd east (-y) of the landing point: harmless | Hard-coded. Does not taunt or attack, and no other tank has any node. No cooldown for the breath, no facing rule: the breath goes wherever the tank stands (43) |
| `rs saviana avoid front` +6 | Everyone but tanks leaves her front half within 30 yd, in 5 yd hops (SAV:163-229) | Leave the cone: right | Front half (180 degrees) for a 60 or 24 degree cone: twice to seven times the ground, so casters walk whenever she turns. Hop by hop with no hysteresis (17). Melee search is centred on the bot and may step out of melee |
| `rs saviana melee spread` +7 | In the air, unmarked melee and healers take 8 slots at 12 yd and 12 at 20 yd, 12 yd clear of beacons (SAV:231-353) | Right for 10 yd blasts | **Ranged damage dealers have no answer**: they stay where they stand beside a beacon. Slots 12 yd out are 9.2 yd apart, less 3 yd each. Reservations race on the same tick. Phase read off `IsLevitating()` |
| `RsSavianaBeaconMultiplier` | A beaconed bot loses every `MovementAction` but its own | Hold until the blast: right | Blanket veto, `AttackAction` included (11). Lifts with the aura, i.e. at the blast |
| `RsSavianaMeleeSpreadMultiplier` | The same for unmarked melee and healers in the air | | Blanket veto for about 17 s, `AttackAction` included: a healer can't walk into range of anyone, nobody can switch or start an attack |

**Cheats.** None in her code, and `RSScripts.cpp` has none for her. `RsCastClassTaunt` is not used here.

**Nothing answers:** Enrage in any RS node. The generic hunter strategy does have `tranquilizing shot enrage`
at `ACTION_RAID + 1` (`GenericHunterStrategy.cpp:84`), under every RS node, so it can work but was never seen
to; no bot code uses Anesthetic Poison (searched all of `src`). Also unanswered: the breath (tank cooldown),
ranged beside beacons, a tank out of play at landing, attacking her in the air, raid damage cooldowns.

## Points to probe

| # | Point (x, y, z) | Question |
|---|---|---|
| 1 | (3151.39, 636.85, 78.74) | Spawn: floor, settled z |
| 2 | (3152.36, 619.44, 78.65) | Current tank spot: floor, path and sight to 1 |
| 3 | Round 2 at 18 yd, every 45 degrees from 0 | The 8 beacon slots: floor and path from 2 |
| 4 | Round 2 at 12 yd every 45 degrees from 0, at 20 yd every 30 from 15 | The melee slots: the same |
| 5 | (3155.51, 683.84), ground below z 95 | Is there floor under the hover point, at which z |
| 6 | (3155.51, 683.84, 95.00) | Sight from (3152, 650), (3152, 660) and (3152, 670) at floor height |
| 7 | (3152, y) for y 600 to 690, every 10 yd; (x, 645) for x 3110 to 3195, every 10 | Where the shelf ends: room to spread 10-25 players 10 yd apart, and to stand west (+y) for the flight |
| 8 | (3151.07, 636.44, 80.00) | Landing point: floor; path from 5's surroundings |
| 9 | (3191.59, 629.54, 79.01) | Nearest point of pack D's patrol: path and sight to 1 |

---

# Fact sheet: boss_saviana_ragefire

Script `src/server/scripts/Northrend/ChamberOfAspects/RubySanctum/boss_saviana_ragefire.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_saviana_ragefire

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| ENRAGE | 15s (JustEngagedWith) | 15s .. 20s | ENRAGE 78722 (Enrage) | - | 84-155 |
| FLAME_BREATH | 10s (JustEngagedWith) | 20s .. 30s | FLAME_BREATH 74403 (Flame Breath) | - | 85-159 |
| FLIGHT | 30s (JustEngagedWith) | 50s | - | - | 86-145 |
| CONFLAGRATION | 1s (MovementInform / POINT_FLIGHT) | - | CONFLAGRATION 74452 (Conflagration) | - | 104-150 |
| LAND_BACK | 7s (MovementInform / POINT_FLIGHT) | - | - | - | 105 |
| LAND_GROUND | 500ms (MovementInform / POINT_LAND) | - | - | - | 110 |
| AIR_MOVEMENT | 2s (UpdateAI / EVENT_FLIGHT) | - | - | - | 147 |

## Casts outside the timers

- spell_saviana_conflagration_init / HandleDummy: FLAME_BEACON 74453 (Flame Beacon) (L199)
- spell_saviana_conflagration_init / HandleDummy: CONFLAGRATION_MISSILE 74454 (Conflagration) (L200)
- spell_saviana_conflagration_throwback / HandleScript: GetHitUnit()->CastSpell(GetCaster(), uint32(GetEffectValue()), true); (L216)

## Unit states set in the script (aura states, immunities, flags)

- boss_saviana_ragefire / MovementInform / POINT_LAND: me->SetDisableGravity(false); (L109)
- boss_saviana_ragefire / JustReachedHome: me->SetDisableGravity(false); (L120)
- boss_saviana_ragefire / JustReachedHome: me->SetHover(false); (L121)
- boss_saviana_ragefire / UpdateAI / EVENT_FLIGHT: me->SetDisableGravity(true); (L143)

## Raid-mode constants

- boss_saviana_ragefire / UpdateAI / EVENT_CONFLAGRATION: me->CastCustomSpell(SPELL_CONFLAGRATION, SPELLVALUE_MAX_TARGETS, RAID_MODE(3, 6, 3, 6), me, true); (L150)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### CONFLAGRATION 74452 Conflagration
- school fire, cast 1 s
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_saviana_conflagration_init

### CONFLAGRATION_MISSILE 74454 Conflagration
- school fire, cast 1 s, range 50000 yd, speed 15 yd/s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_TARGET_ENEMY

### ENRAGE 78722 Enrage
- school physical, cast 0 ms, duration 10 s, dispel ENRAGE
  - e1 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e2 APPLY_AURA, MOD_SCALE, value 20, tgt UNIT_CASTER
  - e3 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 78723

### FLAME_BEACON 74453 Flame Beacon
- school physical, cast 0 ms, duration 5 s, range 50000 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, every 5 s, triggers 74455

### FLAME_BREATH 74403 Flame Breath
Ids: 10N 74403, 25N 74404, 10H 74403, 25H 74404
- school fire, cast 2 s, range 20 yd
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 DUMMY, tgt UNIT_TARGET_ENEMY
  - e2 SCHOOL_DAMAGE, value 10N 24500..31500 / 25N 33687..43312 / 10H 24500..31500 / 25H 33687..43312, tgt UNIT_CONE_ENEMY_24, r 30 yd, cone 60° (spell_cone) in 10N/10H, cone 24° in 25N/25H

### 78723 Fire Nova
From 78722 effect 3 trigger.
Ids: 10N 78723, 25N 78724, 10H 78723, 25H 78724
- school fire, cast 0 ms
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 7600 / 25N 9500..10500 / 10H 7600 / 25H 9500..10500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd

### 74455 Conflagration
From 74453 effect 1 trigger.
- school fire, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 SCRIPT_EFFECT, value 74456, tgt UNIT_NEARBY_ENTRY
- script spell_saviana_conflagration_throwback
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 39747 0 (Spell 74455 targets only Saviana Ragefire)

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
