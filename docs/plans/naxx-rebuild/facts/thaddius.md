# Fact sheet: boss_thaddius

Script `src/server/scripts/Northrend/Naxxramas/boss_thaddius.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_thaddius

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| THADDIUS_INIT | 750ms (UpdateAI) | - | THADDIUS_VISUAL_LIGHTNING 28136 (Thadius Lightning Visual) | - | 259-297 |
| THADDIUS_ENTER_COMBAT | 1s (UpdateAI / EVENT_THADDIUS_INIT) | - | - | - | 298 |
| THADDIUS_CHAIN_LIGHTNING | 14s (UpdateAI / EVENT_THADDIUS_ENTER_COMBAT) | 1s; 15s | CHAIN_LIGHTNING 28167 (Chain Lightning) | - | 307-322 |
| THADDIUS_POLARITY_SHIFT | 20s (UpdateAI / EVENT_THADDIUS_ENTER_COMBAT) | 1s; 30s | POLARITY_SHIFT 28089 (Polarity Shift) | - | 308-334 |
| ALLOW_BALL_LIGHTNING | 5s (UpdateAI / EVENT_THADDIUS_ENTER_COMBAT); 1s (UpdateAI / EVENT_THADDIUS_CHAIN_LIGHTNING); 3s (UpdateAI / EVENT_THADDIUS_POLARITY_SHIFT) | - | - | - | 309-333 |

### boss_thaddius_summon

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| MINION_POWER_SURGE | 10s (JustEngagedWith) | 19s | POWER_SURGE 54529 (Power Surge) | - | 413-556 |
| MINION_STATIC_FIELD | 5s (JustEngagedWith) | 3s | STATIC_FIELD 28135 (Static Field) | - | 418-560 |
| MINION_CHECK_DISTANCE | 5s (JustEngagedWith) | 1500ms; 5s | TESLA_SHOCK 28099 (Shock), STALAGG_CHAIN 28096 (Stalagg Chain), FEUGEN_CHAIN 28111 (Feugen Chain) | Random | 421-613 |
| MINION_MAGNETIC_PULL | 20s (JustEngagedWith) | 20s | MAGNETIC_PULL 28337 (Magnetic Pull) | - | 425-582 |

## Summons in the script

- boss_thaddius / Reset: me->SummonCreature(NPC_STALAGG, 3450.45f, -2931.42f, 312.091f, 5.49779f); (L165)
- boss_thaddius / Reset: me->SummonCreature(NPC_FEUGEN, 3508.14f, -2988.65f, 312.092f, 2.37365f); (L166)
- boss_thaddius / Reset: if (Creature* cr = me->SummonCreature(NPC_TESLA_COIL, 3527.34f, -2951.56f, 318.75f, 0.0f)) (L167)
- boss_thaddius / Reset: if (Creature* cr = me->SummonCreature(NPC_TESLA_COIL, 3487.04f, -2911.68f, 318.75f, 0.0f)) (L176)

## Casts outside the timers

- boss_thaddius / Reset: FEUGEN_CHAIN 28111 (Feugen Chain) (L171)
- boss_thaddius / Reset: STALAGG_CHAIN 28096 (Stalagg Chain) (L180)
- boss_thaddius / UpdateAI: THADDIUS_SPAWN_STUN 28160 (Thadius Spawn) (L238)
- boss_thaddius / UpdateAI: SHOCK_VISUAL 28159 (Shock) (L252)
- boss_thaddius / UpdateAI: BALL_LIGHTNING 28299 (Ball Lightning) (L345)
- boss_thaddius_summon / Reset: STALAGG_CHAIN 28096 (Stalagg Chain), FEUGEN_CHAIN 28111 (Feugen Chain) (L387)
- boss_thaddius_summon / UpdateAI: STALAGG_CHAIN 28096 (Stalagg Chain), FEUGEN_CHAIN 28111 (Feugen Chain) (L529)
- spell_thaddius_polarity_shift / HandleDummy: POSITIVE_POLARITY 28059 (Positive Charge), NEGATIVE_POLARITY 28084 (Negative Charge) (L696)

## Target picks outside the timers

- boss_thaddius / UpdateAI: if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat)) (L344)

## Room and boundary

- boss_thaddius_summon / boss_thaddius_summonAI: SetBoundary(instance->GetBossBoundary(BOSS_THADDIUS)); (L366)

## Unit states set in the script (aura states, immunities, flags)

- boss_thaddius / Reset: me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L157)
- boss_thaddius / Reset: me->SetControlled(true, UNIT_STATE_ROOT); (L158)
- boss_thaddius / Reset: cr->SetDisableGravity(true); (L172, L181)
- boss_thaddius / Reset: cr->SetImmuneToPC(false); (L173, L182)
- boss_thaddius / Reset: cr->SetControlled(true, UNIT_STATE_ROOT); (L174, L183)
- boss_thaddius / UpdateAI / EVENT_THADDIUS_INIT: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L284)
- boss_thaddius / UpdateAI / EVENT_THADDIUS_ENTER_COMBAT: me->SetControlled(false, UNIT_STATE_STUNNED); (L304)
- boss_thaddius / UpdateAI / EVENT_THADDIUS_ENTER_COMBAT: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L305)
- boss_thaddius / UpdateAI / EVENT_THADDIUS_ENTER_COMBAT: me->SetControlled(false, UNIT_STATE_ROOT); (L306)
- boss_thaddius_summon / Reset: me->SetControlled(false, UNIT_STATE_STUNNED); (L384)
- boss_thaddius_summon / Reset: cr->SetImmuneToPC(false); (L388)
- boss_thaddius_summon / EnterEvadeMode: me->SetControlled(false, UNIT_STATE_STUNNED); (L395)
- boss_thaddius_summon / DoAction: me->SetControlled(true, UNIT_STATE_STUNNED); (L440)
- boss_thaddius_summon / DoAction: me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L450)
- boss_thaddius_summon / DoAction: me->SetControlled(false, UNIT_STATE_ROOT); (L451)
- boss_thaddius_summon / DamageTaken: me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L485)
- boss_thaddius_summon / DamageTaken: me->SetControlled(false, UNIT_STATE_STUNNED); (L491)
- boss_thaddius_summon / DamageTaken: me->SetControlled(true, UNIT_STATE_ROOT); (L492)
- boss_thaddius_summon / UpdateAI: me->SetControlled(false, UNIT_STATE_STUNNED); (L542)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BALL_LIGHTNING 28299 Ball Lightning
- school nature, cast 1 s, range 50000 yd, speed 50 yd/s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 17500..22500, tgt UNIT_TARGET_ENEMY

### BERSERK 27680 Berserk
- school physical, cast 0 ms, duration 600 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 30, tgt UNIT_CASTER

### CHAIN_LIGHTNING 28167 Chain Lightning
Ids: 10N 28167, 25N 54531, 10H 28167, 25H 54531
- school nature, cast 0 ms, range 50000 yd
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 10N 4163..4837 / 25N 7125..7875 / 10H 4163..4837 / 25H 7125..7875, tgt UNIT_TARGET_ENEMY, chain 5

### FEUGEN_CHAIN 28111 Feugen Chain
- school nature, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:IS_CHANNELED, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_NEARBY_ENTRY, every 1 s
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 15930 0 (Feugen Chain Visual - Target Feugen)

### MAGNETIC_PULL 28337 Magnetic Pull
- school physical, cast 0 ms, range 50000 yd
- attributes 2:IGNORE_LINE_OF_SIGHT
  - e1 PULL_TOWARDS, tgt UNIT_TARGET_ANY, misc 300

### NEGATIVE_CHARGE 28085 Negative Charge
- school nature, cast 0 ms
- attributes 0:IS_ABILITY, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:EXCLUDE_CASTER, 2:CANT_CRIT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 4500, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 13 yd
- script spell_thaddius_pos_neg_charge

### NEGATIVE_CHARGE_STACK 29660 Negative Charge
- school nature, cast 0 ms, duration until removed, stacks 99
- attributes 0:DO_NOT_LOG, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10, tgt UNIT_CASTER, misc 127

### NEGATIVE_POLARITY 28084 Negative Charge
- school nature, cast 0 ms, duration 60 s
- attributes 0:DO_NOT_LOG, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 5 s, triggers 28085

### POLARITY_SHIFT 28089 Polarity Shift
- school nature, cast 3 s
- attributes 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd
- script spell_thaddius_polarity_shift

### POSITIVE_CHARGE 28062 Positive Charge
- school nature, cast 0 ms
- attributes 0:IS_ABILITY, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 4500, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 13 yd
- script spell_thaddius_pos_neg_charge

### POSITIVE_CHARGE_STACK 29659 Positive Charge
- school nature, cast 0 ms, duration until removed, stacks 99
- attributes 0:DO_NOT_LOG, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10, tgt UNIT_CASTER, misc 127

### POSITIVE_POLARITY 28059 Positive Charge
- school nature, cast 0 ms, duration 60 s
- attributes 0:DO_NOT_LOG, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 5 s, triggers 28062

### POWER_SURGE 54529 Power Surge
Ids: 10N 54529, 25N 28134, 10H 54529, 25H 28134
- school physical, cast 0 ms, duration 10 s
  - e1 APPLY_AURA, MOD_MELEE_HASTE, value 10N 100 / 25N 200 / 10H 100 / 25H 200, tgt UNIT_CASTER
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10N 25 / 25N - / 10H 25 / 25H -, tgt UNIT_CASTER

### SHOCK_VISUAL 28159 Shock
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_NEARBY_ENTRY, r 100 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 15928 0 (Thaddius Shock Visual - Target Thaddius)

### STALAGG_CHAIN 28096 Stalagg Chain
- school nature, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:IS_CHANNELED, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_NEARBY_ENTRY, every 1 s
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 15929 0 (Stalagg Chain Visual - Target Stalagg)

### STATIC_FIELD 28135 Static Field
Ids: 10N 28135, 25N 54528, 10H 28135, 25H 54528
- school nature, cast 0 ms
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 2500 / 25N 3500 / 10H 2500 / 25H 3500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 60 yd
- script spell_feugen_static_field_40

### TESLA_SHOCK 28099 Shock
- school nature, cast 1 s, range 50000 yd
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 6563..8437, tgt UNIT_TARGET_ENEMY, chain 5

### THADDIUS_SPAWN_STUN 28160 Thadius Spawn
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_AURA_ICON
  - e1 APPLY_AURA, MOD_STUN, tgt UNIT_CASTER

### THADDIUS_VISUAL_LIGHTNING 28136 Thadius Lightning Visual
- school fire, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_CASTER

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 15928 | Thaddius | 10N | 3,834,875 | 2.50 | 10.00 | 2 s | 35 | - | - | boss_thaddius |
| 29448 | Thaddius | 25N | 30,400,100 | 2.50 | 11.76 | 2 s | 70 | - | - | - |
| 15928 | Thaddius | 10H | 3,834,875 | 2.50 | 10.00 | 2 s | 35 | - | - | boss_thaddius |
| 29448 | Thaddius | 25H | 30,400,100 | 2.50 | 11.76 | 2 s | 70 | - | - | - |
| 15929 | Stalagg | 10N | 836,700 | 2.00 | 8.00 | 2 s | 35 | - | - | boss_thaddius_summon |
| 29446 | Stalagg | 25N | 2,091,750 | 4.20 | 8.00 | 2 s | 70 | - | - | - |
| 15929 | Stalagg | 10H | 836,700 | 2.00 | 8.00 | 2 s | 35 | - | - | boss_thaddius_summon |
| 29446 | Stalagg | 25H | 2,091,750 | 4.20 | 8.00 | 2 s | 70 | - | - | - |
| 15930 | Feugen | 10N | 836,700 | 2.00 | 8.00 | 2 s | 35 | - | - | boss_thaddius_summon |
| 29447 | Feugen | 25N | 2,091,750 | 4.20 | 8.00 | 2 s | 70 | - | - | - |
| 15930 | Feugen | 10H | 836,700 | 2.00 | 8.00 | 2 s | 35 | - | - | boss_thaddius_summon |
| 29447 | Feugen | 25H | 2,091,750 | 4.20 | 8.00 | 2 s | 70 | - | - | - |
| 16218 | Tesla Coil | 10N | 2 | 2.50 | 8.00 | 2 s | 4.2 | IMMUNE_TO_PC, NOT_SELECTABLE | Flight 1 | npc_tesla |

Immunities (`creature_immunities`):

- Thaddius 15928, Thaddius 29448, Stalagg 15929, Stalagg 29446, Feugen 15930, Feugen 29447: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Tesla Coil 16218: mechanics CHARM
