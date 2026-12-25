# Fact sheet: boss_razuvious

Script `src/server/scripts/Northrend/Naxxramas/boss_razuvious.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_razuvious

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| task L124 | same (ScheduleInteractWithDeathKnight) | - | - | - | 124 |
| task L130 | 4s (task L124) | - | - | - | 130 |
| task L142 | same (task L124) | - | - | - | 142 |
| task L154 | 4s (task L124) | - | - | - | 154 |
| task L159 | 10s (task L154) | - | - | - | 159 |
| task L164 | 13s (task L159) | - | - | - | 164 |
| task L167 | 16s (task L164) | - | - | - | 167 |
| task L187 | same (ScheduleRP) | 2s | - | - | 187-206 |
| task L196 | 500ms (task L187) | - | - | - | 196 |
| UNBALANCING_STRIKE | 20s (JustEngagedWith) | 20s | UNBALANCING_STRIKE 55470 (Unbalancing Strike) | - | 247-269 |
| DISRUPTING_SHOUT | 15s (JustEngagedWith) | 15s | DISRUPTING_SHOUT 55543 (Disrupting Shout) | - | 248-273 |
| JAGGED_KNIFE | 10s (JustEngagedWith) | 10s | JAGGED_KNIFE 55550 (Jagged Knife) | Random | 249-280 |

### boss_razuvious_minion

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| task L318 | 6s .. 9s (ScheduleAttackDummy) | 6s .. 9s | - | - | 318-321 |

## Summons in the script

- boss_razuvious / SpawnHelpers: me->SummonCreature(NPC_DEATH_KNIGHT_UNDERSTUDY, 2762.23f, -3085.07f, 267.685f, 1.95f); (L95)
- boss_razuvious / SpawnHelpers: me->SummonCreature(NPC_DEATH_KNIGHT_UNDERSTUDY, 2758.24f, -3110.97f, 267.685f, 3.94f); (L96)
- boss_razuvious / SpawnHelpers: me->SummonCreature(NPC_DEATH_KNIGHT_UNDERSTUDY, 2782.45f, -3088.03f, 267.685f, 0.75f); [if (Is25ManRaid())] (L99)
- boss_razuvious / SpawnHelpers: me->SummonCreature(NPC_DEATH_KNIGHT_UNDERSTUDY, 2778.56f, -3113.74f, 267.685f, 5.28f); [if (Is25ManRaid())] (L100)

## Casts outside the timers

- boss_razuvious / JustDied: HOPELESS 29125 (Hopeless) (L231)
- spell_razuvious_force_obedience_aura / AfterApply: OBEDIENCE_CHAINS 55520 (Obedience Chains) (L433)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### DISRUPTING_SHOUT 55543 Disrupting Shout
Ids: 10N 55543, 25N 29107, 10H 55543, 25H 29107
- school physical, cast 0 ms
- attributes 0:IS_ABILITY, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:TREAT_AS_PERIODIC
  - e1 SCHOOL_DAMAGE, value 10N 4275..4725 / 25N 7125..7875 / 10H 4275..4725 / 25H 7125..7875, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 60 yd

### HOPELESS 29125 Hopeless
- school physical, cast 0 ms, duration until removed
- attributes 0:AURA_IS_DEBUFF
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value 5000, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 100 yd, misc 127
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16803 0
- conditions implicit target effect mask 1, else group 0: ALIVE 0 0 0
- core src/server/game/Spells/SpellInfoCorrections.cpp:1687 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);`

### JAGGED_KNIFE 55550 Jagged Knife
- school physical, cast 0 ms, duration 5 s, range 45 yd, speed 10 yd/s
- attributes 0:IS_ABILITY, 0:TRACK_TARGET_IN_CAST_PLAYER_ONLY, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 5088..5912, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 2000, tgt UNIT_TARGET_ENEMY, every 1 s, mechanic BLEED
- spell_custom_attr NEEDS_AMMO_DATA
- core src/server/game/Spells/SpellInfoCorrections.cpp:1693 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Attributes |= SPELL_ATTR0_USES_RANGED_SLOT;`

### OBEDIENCE_CHAINS 55520 Obedience Chains
- school physical, cast 0 ms, duration 60 s, range 100 yd
- attributes 0:DO_NOT_LOG, 1:IS_CHANNELED, 1:NO_AURA_ICON, 4:AURA_IS_BUFF
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ANY

### TAUNT 29060 Taunt
- school physical, cast 0 ms, duration 20 s, range 5 yd
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 2:NO_SCHOOL_IMMUNITIES, 3:ALWAYS_HIT
  - e1 ATTACK_ME, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_TAUNT, tgt UNIT_TARGET_ENEMY

### UNBALANCING_STRIKE 55470 Unbalancing Strike
- school physical, cast 0 ms, duration 6 s, range 5 yd
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 2:CANT_CRIT
  - e1 WEAPON_PERCENT_DAMAGE, value 350, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_SKILL, value -100, tgt UNIT_TARGET_ENEMY, misc 95

### 61696 Blood Strike
From creature 16803 template spell.
- school physical, cast 0 ms, range 5 yd
  - e1 WEAPON_PERCENT_DAMAGE, value 50, tgt UNIT_TARGET_ENEMY

### 29061 Bone Barrier
From creature 16803 template spell.
- school physical, cast 0 ms, duration 20 s
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value -75, tgt UNIT_CASTER, misc 127

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16211 | Naxxramas Combat Dummy | 10N | 42 | 2.50 | 7.00 | 2 s | 1.3 | PACIFIED, NOT_SELECTABLE | - | - |
| 16803 | Death Knight Understudy | 10N | 404,430 | 2.50 | 10.00 | 2 s | 7.5 | - | - | boss_razuvious_minion |
| 29941 | Death Knight Understudy | 25N | 404,430 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16803 | Death Knight Understudy | 10H | 404,430 | 2.50 | 10.00 | 2 s | 7.5 | - | - | boss_razuvious_minion |
| 29941 | Death Knight Understudy | 25H | 404,430 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 29912 | Obedience Crystal | 10N | 12,600 | 2.50 | 7.00 | 2 s | 1 | - | - | - |

Immunities (`creature_immunities`):

- Naxxramas Combat Dummy 16211: mechanics FEAR,BLEED,HORROR
- Death Knight Understudy 16803: mechanics DISORIENTED,DISARM,FEAR,ROOT,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,INFECTED,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
