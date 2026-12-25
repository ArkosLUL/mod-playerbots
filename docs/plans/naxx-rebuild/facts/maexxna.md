# Fact sheet: boss_maexxna

Script `src/server/scripts/Northrend/Naxxramas/boss_maexxna.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_maexxna

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| WEB_WRAP | 20s (JustEngagedWith) | 40s | - | - | 123-245 |
| WEB_SPRAY | 40s (JustEngagedWith) | 40s | WEB_SPRAY 29484 (Web Spray) | - | 124-216 |
| POISON_SHOCK | 10s (JustEngagedWith) | 10s | POISON_SHOCK 28741 (Poison Shock) | - | 125-220 |
| NECROTIC_POISON | 5s (JustEngagedWith) | 30s | NECROTIC_POISON 54121 (Necrotic Poison) | - | 126-224 |
| HEALTH_CHECK | 1s (JustEngagedWith) | 1s | FRENZY 54123 (Frenzy) | - | 127-240 |
| SUMMON_SPIDERLINGS | 30s (JustEngagedWith) | 40s | - | - | 128-232 |
| WEB_WRAP_APPLY_STUN | 2s (DoCastWebWrap) | - | WEB_WRAP_STUN 28622 (Web Wrap) | - | 196-253 |

## Health checks

- boss_maexxna / UpdateAI / EVENT_HEALTH_CHECK: GetHealthPct < 30 (L235)

## Summons in the script

- boss_maexxna / UpdateAI / EVENT_SUMMON_SPIDERLINGS: me->SummonCreature(NPC_MAEXXNA_SPIDERLING, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation()); (L230)

## Casts outside the timers

- boss_maexxna / -: void DoCastWebWrap() (L150)
- boss_maexxna / DoCastWebWrap: WEB_WRAP_PACIFY_5 28618 (Web Wrap) (L192)
- boss_maexxna_webwrap / UpdateAI: WEB_WRAP_KILL_WEBS 52512 (Web Wrap - Kill Webs) (L311)
- spell_web_wrap_damage / OnPeriodic: WEB_WRAP_SUMMON 28627 (Summon Web Wrap) (L333)

## Target picks outside the timers

- boss_maexxna / JustSummoned: if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0)) (L136)
- boss_maexxna / DoCastWebWrap: SelectTargetList(candidates, RAID_MODE(1, 2), SelectTargetMethod::Random, 0, WebTargetSelector(me)); (L153)

## Room and boundary

- boss_maexxna / IsInRoom: if (me->GetExactDist(3486.6f, -3890.6f, 291.8f) > 100.0f) (L111)

## Raid-mode constants

- boss_maexxna / DoCastWebWrap: SelectTargetList(candidates, RAID_MODE(1, 2), SelectTargetMethod::Random, 0, WebTargetSelector(me)); (L153)
- boss_maexxna / DoCastWebWrap: for (int i = 0; i < RAID_MODE(1, 2) ; i++) (L161)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### FRENZY 54123 Frenzy
Ids: 10N 54123, 25N 54124, 10H 54123, 25H 54124
- school physical, cast 0 ms, duration 600 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10N 50 / 25N 75 / 10H 50 / 25H 75, tgt UNIT_CASTER, misc 1
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 50, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 15, tgt UNIT_CASTER

### NECROTIC_POISON 54121 Necrotic Poison
Ids: 10N 54121, 25N 28776, 10H 54121, 25H 28776
- school nature, cast 0 ms, duration 30 s, range 5 yd, dispel POISON
  - e1 APPLY_AURA, MOD_HEALING_PCT, value 10N -75 / 25N -90 / 10H -75 / 25H -90, tgt UNIT_TARGET_ENEMY, misc 127

### POISON_SHOCK 28741 Poison Shock
Ids: 10N 28741, 25N 54122, 10H 28741, 25H 54122
- school nature, cast 0 ms, range 15 yd
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 3500..4500 / 25N 4550..5850 / 10H 3500..4500 / 25H 4550..5850, tgt UNIT_CONE_ENEMY_24, r 30 yd, cone 90° (spell_cone)

### WEB_SPRAY 29484 Web Spray
Ids: 10N 29484, 25N 54125, 10H 29484, 25H 54125
- school nature, cast 0 ms, duration 10N 4 s / 25N 6 s / 10H 4 s / 25H 6 s, range 50000 yd, speed 40 yd/s
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:NOT_ON_AOE_IMMUNE
  - e1 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd
  - e2 SCHOOL_DAMAGE, value 10N 1750..2250 / 25N 5225..5775 / 10H 1750..2250 / 25H 5225..5775, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd

### WEB_WRAP_KILL_WEBS 52512 Web Wrap - Kill Webs
- school physical, cast 0 ms, range 2 yd
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 INSTAKILL, tgt UNIT_NEARBY_ENTRY

### WEB_WRAP_PACIFY_5 28618 Web Wrap
- school physical, cast 0 ms, duration 3 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:WEARER_CASTS_PROC_TRIGGER, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e3 APPLY_AURA, MOD_PACIFY_SILENCE, tgt UNIT_TARGET_ANY
- spell_dbc row replaces the DBC

### WEB_WRAP_STUN 28622 Web Wrap
- school nature, cast 0 ms, duration 60 s
- attributes 0:IS_ABILITY, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_MODIFIERS
  - e1 APPLY_AURA, FLY, tgt UNIT_CASTER
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 2925..3575, tgt UNIT_CASTER, every 2 s
  - e3 APPLY_AURA, MOD_STUN, tgt UNIT_CASTER
- script spell_web_wrap_damage

### WEB_WRAP_SUMMON 28627 Summon Web Wrap
- school physical, cast 0 ms, duration 55 s
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 SUMMON, value 1, tgt DEST_CASTER, summons 16486
  - e2 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 17286
- spell_dbc row replaces the DBC

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16486 | Web Wrap | 10N | 5,040 | 2.50 | 7.00 | 2 s | 1 | - | - | boss_maexxna_webwrap |
| 30183 | Web Wrap | 25N | 12,600 | 2.50 | 8.00 | 2 s | 1 | - | - | - |
| 16486 | Web Wrap | 10H | 5,040 | 2.50 | 7.00 | 2 s | 1 | - | - | boss_maexxna_webwrap |
| 30183 | Web Wrap | 25H | 12,600 | 2.50 | 8.00 | 2 s | 1 | - | - | - |
| 17055 | Maexxna Spiderling | 10N | 6,300 | 2.50 | 15.00 | 2 s | 1 | - | - | - |
| 29279 | Maexxna Spiderling | 25N | 12,600 | 2.50 | 8.00 | 2 s | 1 | - | - | - |
| 17055 | Maexxna Spiderling | 10H | 6,300 | 2.50 | 15.00 | 2 s | 1 | - | - | - |
| 29279 | Maexxna Spiderling | 25H | 12,600 | 2.50 | 8.00 | 2 s | 1 | - | - | - |

Immunities (`creature_immunities`):

- Web Wrap 16486, Web Wrap 30183: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,BLEED,BANDAGE,POLYMORPH,BANISH,SHIELD,SHACKLE,MOUNT,TURN,HORROR,INTERRUPT,DAZE,SAPPED
- Maexxna Spiderling 17055, Maexxna Spiderling 29279: mechanics CHARM,FEAR,SLEEP,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED

SmartAI rows (`smart_scripts`, event params 1-4 as stored):

- 17055 #0 UPDATE_IC (6000 9000 6000 9000) -> CAST 54121: Cast Spell IC
- 17055 #1 UPDATE_IC (6000 9000 6000 9000) -> CAST 28776: Cast Spell IC
- 17055 #2 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
