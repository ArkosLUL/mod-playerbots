# Baltharus the Warborn: settled facts and audit

Hand-written sections first; the generated sheet follows untouched from `# Fact sheet`. `B:n` =
`boss_baltharus_the_warborn.cpp`, `I:n` = `instance_ruby_sanctum.cpp`, `core` = `src/server/game`,
`BAL:n` = `src/Ai/Raid/RS/Action/RSActions_BAL.cpp`. Distances are centre to centre unless "edge" is
written: Baltharus and his clones have a combat reach of 13.5 yd (9 x scale 1.5), a player 1.5.
Nothing here was seen in a trace: no trace of map 724 exists. Compass: +x is north, +y is west.

## How the fight works here

**Sizes.** 10H runs the 10N template and 25H the 25N one (`difficulty_entry_2/3` = 0 for every Ruby
Sanctum creature; `Creature::InitEntry`, core `Creature.cpp:479-509`, falls back two steps), and every
`RAID_MODE` in the script repeats the normal value. **Heroic is the same fight as normal**; only 10
against 25 matters.

| | 10N, 10H | 25N, 25H |
|---|---|---|
| Entry, clone | 39751, 39899 | 39920, 39922 (`GetEntry()` still returns 39751, 39899) |
| Health (boss = clone template) | 3,486,250 | 11,156,000 |
| Swing, damage modifier | 2 s, 101.6 | 2 s (clone 2.4 s), 129.3 |
| Splits at | 50% | 66% and 33% |
| Brands per cast, boss / clone | 2 / 4 | 4 / 10 |

Health is before mod-dungeon-scale, whose `configurationOverrides/DungeonScale.env` sets raid boss
health to x1.3 (4.53 M / 14.50 M); the orchestrator confirmed it on the running server. No berserk: `SPELL_BERSERK`
is in `ruby_sanctum.h` and unused in this script. Run speed 12 yd/s. Spawn (3153.06, 389.49, 86.26) o 5.64.

**Timers** (B:127-141, 182-207). One event per update, all deferred while he casts.

| Cast | Boss | Clone, from its own engage |
|---|---|---|
| Cleave | 11 s, then 24 s | 5-10 s, then 24 s |
| Enervating Brand | 13 s, then 26 s | 10-15 s, then 26 s |
| Blade Tempest | 15 s, then 24 s | 18-25 s, then 24 s |

- **Cleave 40504**: 110% weapon damage on the victim, then up to 2 more players in his front half
  within 10 yd of that victim (`Spell::SearchChainTargets`, core `Spell.cpp:2236`).
- **Blade Tempest 75125 -> 75126**: a 4 s channel on himself, a hit every 0.5 s for 70% weapon damage
  to everyone in a 60 degree cone (full arc) within **15 yd of his centre**, about 8 hits, so 560%
  weapon damage to whoever stays. No white swings meanwhile (B:178). He neither chases nor turns while
  casting (`Creature::IsMovementPreventedByCasting`, core `Creature.cpp:3606`; chase stops at
  `TargetedMovementGenerator.cpp:227-240`), so the cone keeps the facing it started with. He is immune
  to interrupt, silence and stun: it can only be left or mitigated.
  His melee reaches 13.5 + 1.5 + 1.33 = **16.3 yd**, so a tank standing 15.1-16.3 yd out is in melee
  and outside the cone. His own chase stops at 15.5 yd. Whether a bot tank settles there, or closer in
  as its own approach ends, needs a trace.
- **Enervating Brand 74502**: 10 s, arcane, no dispel type, players only. Each pick is
  `SelectTarget(Random, 0, 45, playerOnly, withTank = true, not already branded)` (B:193-197, 259-263):
  **tanks are picked too**, and the 45 yd is edge to edge (`IsWithinCombatRange`), about 60 yd between
  centres, so nobody stands out of it. Every 2 s (5 times) the branded player casts 74505:
  - **On the raid:** -2% damage done and -2% healing done for 10 s to every raid player within 12 yd
    of him, himself included, needs line of sight, stacks to 99 per branded player. One brand is -10%
    on its neighbours; four brands in one clump are -40% on all of them.
  - **On the boss:** if he is within 12 yd **edge to edge** of the unit that branded him
    (`GetDistance2d <= 12`, B:293-301), so within **about 27 yd between centres**, he gives that unit
    Siphoned Might 74507: +2% damage and +2% size, 10 s, one stack pool for all players, to 99. All
    brands of one cast fed by melee: +20% (10-man boss), +40% (25-man boss, 10-man clone), +100%
    (25-man clone), for most of the 26 s until the next.
  - Brands of the clone feed the clone only; distance to the other unit does not matter.
- **Split** (B:131-141, health checks deferred while he casts, core `ScriptedCreature.cpp:792-807`):
  Repelling Wave 74509, 1 s cast, 4,163-4,837 arcane, 3 s stun and a knockback to everyone within
  **20 yd** of him, line of sight ignored. The knock is 20 yd/s out and 15 up (core
  `SpellEffects.cpp:5254`), about 31 yd on level ground: where it lands is a floor question. He clears
  his own debuffs (every dot and sunder falls off, B:134), and 1 s later summons a clone 12 yd to his
  right.
- **The clone.** At its spawn it gets the boss's **current** health (B:161) and nothing links them
  afterwards: separate pools, separate threat. Passive for 2 s, then attacks and pulls the zone. It has
  the boss's melee, cleave and tempest, and brands more players than he does.
  **Every clone despawns when Baltharus dies** (`BossAI::JustDied` -> `summons.DespawnAll()`), so none
  has to be killed. 1 clone on 10-man; 2 on 25-man, the second at half the first one's health.

**Taunt and CC.** Boss and clones take taunts, with no diminishing returns (`creature_immunities`
-361 has neither taunt aura nor effect, `flags_extra` lacks 0x80000). Immune to all other control,
interrupt and silence included.

**Threat.** Engage and a 5 s pulse put the whole zone in combat, so every raid member is on the boss's
threat list from the pull; the clone does it once, 2 s after it appears.

**Instance.** Open from the start and independent of Saviana. No boundary and no leash (`I:28-32` lists
only Zarithrian and Halion). The Fire Field 203005 at (3153.27, 380.47, 86.36), 9 yd from his spawn, is
shut until he dies (passage door, I:36). State IN_PROGRESS at engage, NOT_STARTED on evade, DONE at
death; a wipe despawns the clones and resets timers and splits. With Saviana also DONE his death makes
Zarithrian attackable (I:57-67).

**What a tactic choice rests on**

- Nothing times the fight out, so tank damage and lost output decide it: the clone doubles the tank
  damage from the split on, 25-man triples it from 33%.
- Killing the boss ends the clones. A clone kill costs 50% (10-man) or 66% and 33% (25-man) extra boss
  health in damage; ignoring it costs a second tank and the clone's larger brand for the rest of the
  fight. Damage that hits both at once is free.
- A branded player can stop both halves of the brand by standing over 12 yd from everybody and over
  27 yd from the caster. A 30 yd spell reaches 45 yd between centres here, so ranged and healers can
  fight all of it from 28-44 yd. Branded melee must leave the boss for 10 s or feed him; a branded tank
  can only feed him.
- Melee stand behind or at the side against Cleave and Tempest, and lie inside the 20 yd wave unless
  they step out before 50% (66%, 33%). The wave's 3 s stun with a 31 yd throw also hits the tank.
- Boss and clone apart by 30 yd or more keep both cones off both melee groups; to keep a melee group on
  the boss out of the clone's 27 yd it takes about 43 yd, or melee on the far side.

## Contradictions with the generated sheet

- **No row for Baltharus himself**: the table lists the clone only. 39751 / 39920 as above.
- **SUMMON_CLONE "1s (JustEngagedWith)"** is wrong: it is scheduled 1 s after a health check, and the
  sheet has no thresholds (B:131-141).
- **Repelling Wave radius 150 yd** in the spell rows is 20 yd after `SpellInfoCorrections.cpp:3290`.
- **Brand's target rule** (45 yd edge to edge, tanks included, branded excluded) and **Siphoned Might's**
  12 yd edge check are missing (B:193-197, 293-301).
- **Clone lines**: the sheet's "Raid-mode constants" are right, but nothing says that the clone brands
  2-2.5 times as many players as the boss, or that it copies current health.
- "The real grab runs wider by both units' object size" does not hold for these creature spells: the
  area check is the exact centre distance (core `Spell.cpp:9632-9664`).

## Audit of the current strategy

Nothing sits behind a gate, a definition or a probe (conventions 1, 2, 38). Every trigger resolves the
boss with "find target" by **name**, and the clone carries the same name: the value returns the first
match in an unordered threat map (`TargetValue.cpp:182-207`), so after the split it can be a clone.

| Node | What it does | Against the server | Broken |
|---|---|---|---|
| `rs baltharus brand` +7 | Trigger: own brand and any "baltharus" on threat. A branded non-tank walks up to 30 yd in one of 8 directions to a spot 14 yd from everyone, then stays (BAL:66-322) | The 12 yd raid half: right | **Ignores the distance to the caster**, so Siphoned Might is never answered. Tanks return false. `myMark` always exists here, so every "non-marked ranged" branch (BAL:124-125, 139-144, 159-160, 182-189, 299-319) is dead: unbranded players never clear away. File-static map `gMarkedAnchors` shared by all raids, unlocked (convention 26). Latched spot never re-checked. No cast interrupt before the move (18) |
| `rs baltharus tank position` +6 | Main tank: skull on the boss, taunt, turn boss and clones, stand on the tank spot. Assist tank: the same for the clones nearer to him, 25 yd south (-x) of the tank spot (BAL:457-640) | Two tanks and a split of boss and clone: right | **Cheats, three**, below. Skull write (BAL:521-525) and "do nothing while I carry a raid icon" (BAL:499-512, 549, 617) (5). `SetTarget` instead of an attack. Assist tank idle until the first clone. On 25-man **every** assist tank takes the same nearest clones and they pull them off each other each tick; the second clone has no owner. No defensive for Tempest (43). Spots hard-coded; the assist spot is computed, and the tank spot can't be seen from it (`probes-minibosses.md`) |
| `rs baltharus avoid front` +5 | Everyone but tanks: melee to a point 4 yd behind the centre, others 7 yd out of the front half (BAL:343-435) | Stay out of the front: right | Treats 180 degrees and 16 yd as the cone (real: 60 degrees, 15 yd). The melee point lies 4 yd from the centre of a unit with 13.5 yd reach, inside the model and not where melee stop. Re-picks every tick around a turning boss, no hysteresis (15, 17) |
| `rs baltharus healer position` +4 | Healers walk to one point and stay within 5 yd (BAL:324-341) | No fact asks for it | **Stacks all healers within 5 yd**: one branded healer debuffs all of them. The point is about 32 yd from the boss, so it does not feed him |
| `RsBaltharusBrandSafeMultiplier` | Branded non-tank: zeroes AoE spells always, and every `MovementAction` but its own once 14 yd clear | The AoE veto answers nothing: the brand has no damage part | Blanket `MovementAction` veto: takes `AttackAction` and healers' reach with it (11, 12) |

**Cheats**

| Where | What | Hides | Gated by `raid`? |
|---|---|---|---|
| BAL:462-463 | Pain Suppression 69910 re-added whenever it is off: -40% damage taken on every bot tank for the whole fight | Boss and clone melee, Blade Tempest, Siphoned Might growing unanswered, tanks without defensives | **No** |
| BAL:542, 546, 608, 615 | `SetFacingTo(0)` on the boss and every clone, each tick. The tank stands south of the boss (14.4 yd towards -x, 8.2 towards -y), so facing 0 (north, +x) turns the boss's **back to his tank** | Cleave and Blade Tempest hit nobody; tank facing and melee placement never matter | **No** |
| BAL:528, 538, 605 through `RsCastClassTaunt` (`RSActions.h:67-111`) | +1,000,000 threat, `FixateTarget`, taunt cooldown reset | Range, cooldown and timing of the pickup, threat of the whole raid on the clone | Yes |

`RSScripts.cpp` has nothing for this fight (its hooks act on the two Halions only).

**Nothing answers:** Siphoned Might; brands on tanks; Repelling Wave (landing spot, melee stepping out,
dots cleared); damage choosing between boss and clone (no resolver); a second clone's tank; tank
cooldowns.

## Points to probe

| # | Point (x, y, z) | Question |
|---|---|---|
| 1 | (3153.06, 389.49, 86.26) | Spawn: floor, settled z |
| 2 | (3138.69, 381.29, 87.57) | Current tank spot: floor; path and sight to 1 |
| 3 | (3113.69, 381.29, 87.57) | Current assist spot (tank spot - 25 x): floor at all? settled z, path from 2 |
| 4 | (3133.50, 414.67, 85.51) | Current healer spot: floor; sight to 1, 2 and 3 |
| 5 | Rays from 1 every 30 degrees, at 16, 28, 35, 44 and 51 yd | Where the plateau ends: room to stand 28-44 yd out with a brand, and landing floor of a melee thrown 31 yd by the wave (16 + 31 = 47, 20 + 31 = 51) |
| 6 | (3153.27, 380.47, 86.36) | Fire Field: does the shut door block floor or sight 9 yd east (-y) of the spawn (a gameobject may not be in the offline mesh) |
| 7 | (3155.54, 342.39, 84.60) -> (3151.24, 379.87, 86.32) | Xerestrasza's walk behind that door: is the ground behind it reachable during the fight |
| 8 | (3152.08, 362.88, 85.50) | Area trigger 5867 centre (r 100, intro talk only): approach floor |
| 9 | (3108.70, 397.44, 85.05), (3151.12, 464.81, 72.15) | Ends of pack A's patrol (`trash.md`): how near it comes, sight to 1 |

---

# Fact sheet: boss_baltharus_the_warborn

Script `src/server/scripts/Northrend/ChamberOfAspects/RubySanctum/boss_baltharus_the_warborn.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_baltharus_the_warborn

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| CLEAVE | 11s (JustEngagedWith) | 24s | CLEAVE 40504 (Cleave) | - | 127-186 |
| ENERVATING_BRAND | 13s (JustEngagedWith) | 26s | ENERVATING_BRAND 74502 (Enervating Brand) | Random | 128-199 |
| BLADE_TEMPEST | 15s (JustEngagedWith) | 24s | BLADE_TEMPEST 75125 (Blade Tempest) | - | 129-190 |
| SUMMON_CLONE | 1s (JustEngagedWith) | - | CLONE 74511 (Summon Clone) | - | 135-202 |

### npc_baltharus_the_warborn_clone

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| CLEAVE | 5s .. 10s (JustEngagedWith) | 24s | CLEAVE 40504 (Cleave) | - | 234-252 |
| BLADE_TEMPEST | 18s .. 25s (JustEngagedWith) | 24s | BLADE_TEMPEST 75125 (Blade Tempest) | - | 235-256 |
| ENERVATING_BRAND | 10s .. 15s (JustEngagedWith) | 26s | ENERVATING_BRAND 74502 (Enervating Brand) | Random | 236-265 |

### npc_xerestrasza

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| XERESTRASZA_EVENT_0 | 6s (DoAction) | - | - | - | 335 |
| XERESTRASZA_EVENT_1 | 22s (DoAction) | - | - | - | 336 |
| XERESTRASZA_EVENT_2 | 31s (DoAction) | - | - | - | 337 |
| XERESTRASZA_EVENT_3 | 38s (DoAction) | - | - | - | 338 |
| XERESTRASZA_EVENT_4 | 48s (DoAction) | - | - | - | 339 |
| XERESTRASZA_EVENT_5 | 57s (DoAction) | - | - | - | 340 |
| XERESTRASZA_EVENT_6 | 67s (DoAction) | - | - | - | 341 |
| XERESTRASZA_EVENT_7 | 75s (DoAction) | - | - | - | 342 |

## Casts outside the timers

- boss_baltharus_the_warborn / InitializeAI: BARRIER_CHANNEL 76221 (Barrier Channel) (L99)
- boss_baltharus_the_warborn / JustReachedHome: BARRIER_CHANNEL 76221 (Barrier Channel) (L105)
- boss_baltharus_the_warborn / JustEngagedWith: REPELLING_WAVE 74509 (Repelling Wave) (L133)
- boss_baltharus_the_warborn / JustEngagedWith: CLEAR_DEBUFFS 34098 (ClearAllDebuffs) (L134)
- boss_baltharus_the_warborn / JustSummoned: SPAWN_EFFECT 64195 (Simple Teleport) (L162)
- spell_baltharus_enervating_brand_trigger / CheckDistance: SIPHONED_MIGHT 74507 (Siphoned Might) (L300)

## Delayed events (no cast to observe)

- boss_baltharus_the_warborn / DoAction: me->m_Events.AddEventAtOffset([owner] (L115)
- boss_baltharus_the_warborn / JustSummoned: summon->m_Events.AddEventAtOffset([summon] (L164)

## Raid-mode constants

- boss_baltharus_the_warborn / UpdateAI / EVENT_ENERVATING_BRAND: for (uint8 i = 0; i < RAID_MODE<uint8>(2, 4, 2, 4); ++i) (L193)
- npc_baltharus_the_warborn_clone / UpdateAI / EVENT_ENERVATING_BRAND: for (uint8 i = 0; i < RAID_MODE<uint8>(4, 10, 4, 10); ++i) (L259)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BARRIER_CHANNEL 76221 Barrier Channel
- school physical, cast 0 ms, duration until removed, range 100 yd
- attributes 0:DO_NOT_LOG, 0:TRACK_TARGET_IN_CAST_PLAYER_ONLY, 0:ALLOW_WHILE_SITTING, 0:NOT_IN_COMBAT_ONLY_PEACEFUL, 1:IS_CHANNELED, 1:TRACK_TARGET_IN_CHANNEL, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ANY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 26712 0 (Target Crystal Channel Target)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3304 SpellMgr::LoadSpellInfoCorrections: `spellInfo->ChannelInterruptFlags &= ~(AURA_INTERRUPT_FLAG_TURNING | AURA_INTERRUPT_FLAG_MOVE); spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_NEARBY_ENTRY);`

### BLADE_TEMPEST 75125 Blade Tempest
- school physical, cast 0 ms, duration 4 s
- attributes 1:IS_CHANNELED, 1:IS_SELF_CHANNELED
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms, triggers 75126

### CLEAR_DEBUFFS 34098 ClearAllDebuffs
- school physical, cast 0 ms, duration 100 ms, range 100 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:ALLOW_WHILE_STEALTHED, 1:NO_REFLECTION, 1:IMMUNITY_PURGES_EFFECT, 1:NO_AURA_ICON, 1:CAST_WHEN_LEARNED, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED
  - e1 SCRIPT_EFFECT, tgt UNIT_CASTER
  - e2 APPLY_AURA, MECHANIC_IMMUNITY, tgt UNIT_CASTER, misc 12
- script spell_gen_clear_debuffs

### CLEAVE 40504 Cleave
- school physical, cast 0 ms, range 5 yd
- attributes 0:ON_NEXT_SWING_NO_DAMAGE, 0:IS_ABILITY, 0:DO_NOT_SHEATH, 5:MELEE_CHAIN_TARGETING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_PERCENT_DAMAGE, value 110, tgt UNIT_TARGET_ENEMY, chain 3

### CLONE 74511 Summon Clone
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG
  - e1 SUMMON, tgt DEST_CASTER_RIGHT, r 12 yd, summons 39899

### ENERVATING_BRAND 74502 Enervating Brand
- school arcane, cast 0 ms, duration 10 s, range 45 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 1:AURA_UNIQUE, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, every 2 s, triggers 74505

### REPELLING_WAVE 74509 Repelling Wave
- school arcane, cast 1 s, duration 3 s
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 6:CAN_TARGET_UNTARGETABLE
  - e1 KNOCK_BACK, value 150, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 150 yd, misc 200
  - e2 SCHOOL_DAMAGE, value 4163..4837, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 150 yd
  - e3 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 150 yd
- core src/server/game/Spells/SpellInfoCorrections.cpp:3290 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20_YARDS); // 20yd spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20_Y...`

### SIPHONED_MIGHT 74507 Siphoned Might
- school arcane, cast 0 ms, duration 10 s, range 50000 yd, stacks 99
- attributes 0:NO_AURA_CANCEL, 4:AURA_IS_BUFF
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 2, tgt UNIT_TARGET_ANY, misc 127
  - e2 APPLY_AURA, MOD_SCALE, value 2, tgt UNIT_TARGET_ANY
- spell_custom_attr SINGLE_AURA_STACK

### SPAWN_EFFECT 64195 Simple Teleport
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED
  - e1 SPAWN, tgt UNIT_CASTER

### 75126 Blade Tempest
From 75125 effect 1 trigger.
- school physical, cast 0 ms, range 15 yd
  - e1 WEAPON_PERCENT_DAMAGE, value 70, tgt UNIT_CONE_ENEMY_104, r 15 yd, cone 60° (spell_cone)

### 74505 Enervating Brand
From 74502 effect 1 trigger.
- school arcane, cast 0 ms, duration 10 s, range 45 yd, stacks 99
- attributes 0:AURA_IS_DEBUFF, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value -2, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 12 yd, misc 127
  - e2 APPLY_AURA, MOD_HEALING_DONE_PERCENT, value -2, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 12 yd, misc 127
- script spell_baltharus_enervating_brand_trigger

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 39899 | Baltharus the Warborn | 10N | 3,486,250 | 7.00 | 12.00 | 2 s | 101.6 | - | - | npc_baltharus_the_warborn_clone |
| 39922 | Baltharus the Warborn | 25N | 11,156,000 | 7.00 | 12.00 | 2.4 s | 129.3 | - | - | - |
| 39899 | Baltharus the Warborn | 10H | 3,486,250 | 7.00 | 12.00 | 2 s | 101.6 | - | - | npc_baltharus_the_warborn_clone |
| 39922 | Baltharus the Warborn | 25H | 11,156,000 | 7.00 | 12.00 | 2.4 s | 129.3 | - | - | - |

Immunities (`creature_immunities`):

- Baltharus the Warborn 39899, Baltharus the Warborn 39922: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
