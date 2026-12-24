# General Zarithrian: settled facts and audit

Hand-written sections first; the generated sheet follows untouched from `# Fact sheet`. `Z:n` =
`boss_general_zarithrian.cpp`, `I:n` = `instance_ruby_sanctum.cpp`, `core` = `src/server/game`, `ZAR:n` =
`src/Ai/Raid/RS/Action/RSActions_ZAR.cpp`, `MUL:n` = `RSMultipliers.cpp`. Distances are centre to centre;
combat reach: Zarithrian 12.25 yd, Flamecaller 3, player 1.5. Nothing here was seen in a trace: no trace of
map 724 exists. Compass: +x is north, +y is west.

## How the fight works here

**Sizes.** Heroic is the same fight as normal (`difficulty_entry_2/3` = 0). 25-man adds a second pair of
Flamecallers per wave.

| | 10N, 10H | 25N, 25H |
|---|---|---|
| Entry, Flamecaller | 39746, 39814 | 39805, 39815 (`GetEntry()` still returns 39746, 39814) |
| Health | 4,141,665 | 14,098,395 |
| Swing, damage modifier | 1.5 s, 80.6 | 1.5 s, 160.4 |
| Flamecallers per wave, health each | 2, 202,215 | 4, 741,455 |
| Lava Gout / Blast Nova | 8.5-9.5k / 5.7-7.3k | 9.9-11.1k / 6.6-8.4k |

Health is before mod-dungeon-scale (`configurationOverrides/DungeonScale.env`: raid boss health x1.3, so
5.38 M / 18.33 M, confirmed by the orchestrator on the running server; whether a Flamecaller counts as a boss's
summon was not read, since a stalker casts the summon). No berserk. Spawn (3049.70, 528.13, 89.52) o 0. Run speed 10 yd/s.

**What opens him.** `IMMUNE_TO_PC` and `NOT_SELECTABLE` until Saviana **and** Baltharus are DONE, in any order
(I:57-67, and again in his `Reset`, Z:101-109). The Flame Walls 203006 at (3050.36, 526.10, 88.41) open at the
same moment and **shut again when he is pulled** (I:37-39; a door shuts while any of its rows is unmet,
`InstanceScript.cpp:268-296`): whoever is on the far side stays locked out for the pull. No pack has to die
for his script.

**The way in** (`probes-tactics.md`). His aggro range is 23 yd between centres, in sight: detection range 20 plus 3 for
his level (core `Creature.cpp:3371-3413`, compared without combat reach at `:1950`; `Rate.Creature.Aggro` 1, no override in the
files, the live value not read). At his x the platform is only y 512 to 546 wide, so **nobody can walk past him in the north
opening without pulling him**. The walls shut 7 yd north of him (x 3057 at y 528). The two add lanes are the other ways in:
52 yd (east, past elites G) and 48 yd (west, past elites H) from him at the nearest. A raid on video uses the east one
(`rs25-fullrun-mt-0432-sheet-pathmap`, `-0558`).
- **Shut walls don't stop a bot's walk**, only its sight and spells: `PathGenerator` uses the offline mesh without doors, and
  `MovementAction::MoveTo` tests no sight (`MovementActions.cpp:655-700`). Knockback, charge and fear runs do stop there (core
  `Map.cpp:3533`, `FleeingMovementGenerator.cpp:125`). Whether the walls also shut the two lanes is not known.

**Timers** (Z:116-121, 150-180), one event per update, deferred while he casts.

| Cast | First | Then |
|---|---|---|
| Cleave Armor 74367 | 9 s | 15 s |
| Intimidating Roar 74384 | 14 s | 30 s: 14, 44, 74, 104 s |
| Flamecallers, first pair | 18 s | 40 s |
| Flamecallers, second pair (25-man) | 20 s | 40 s |

- **Cleave Armor**: his victim only; can't be dodged, parried, blocked or missed; **no damage of its own**.
  -20% armor per stack, 5 stacks (-100%), 30 s refreshed by each cast, no dispel type. One tank alone has 5
  stacks at 69 s and never loses them. Two tanks who swap at any count from 2 up both drop to 0 between turns:
  at 2, one takes 9 and 24 s and is clean at 54, the other takes 39 and 54, and so on. At the 5 stacks the
  present code waits for, a tank stands bare from the fifth cast until the swap lands.
- **What clears the stacks: only a paladin's immunity (or a mage's Ice Block).** 74367 is physical, has no
  `NO_IMMUNITIES` and no dispel type.
  - **Divine Shield 642** (all schools) removes every stack at once: it has `IMMUNITY_PURGES_EFFECT`, and
    `HandleAuraModSchoolImmunity` then drops each harmful aura of its schools (core
    `Spells/Auras/SpellAuraEffects.cpp:4082-4101`, `SpellInfo::CanDispelAura`, `Spells/SpellInfo.cpp:1391-1402`).
    While it is up no new stack lands (`Unit::IsImmunedToSpell`, `Entities/Unit/Unit.cpp:9960-10028`).
  - **Hand of Protection 10278** (physical, 10 s, 30 yd) has the same attribute, so it clears any tank, of any class.
  - **Both make him leave the tank they cover.** The same handler re-checks the threat list (`:4052-4053`); a victim
    immune to melee is suppressed (`Combat/ThreatManager.cpp:127`) and sorts below everyone who is not (`:793-794`).
    The change comes at the next victim update, within 1 s (`:262-271`). Ending the shield early is not enough: he
    counts again only once he causes threat or taunts (`:510-515`, `:600`).
  - **A taunt keeps him:** a taunting victim is never suppressed (`:125`), and the taunt picks the victim anew at
    once (`:580-606`). It lasts 3 s, so: shield, taunt, end the shield inside those 3 s, hit him. Hand of Protection
    also pacifies, so it suits the tank who is not holding him.
  - One clear per tank every 2 min at most: Forbearance 25771 blocks the next (`spell_paladin.cpp:2064-2078`).
  - Not: Divine Protection 498 (no purge), Cloak of Shadows (magic only). A scan of every row of the server's Spell.dbc
    finds a purging immunity to physical only among paladin and mage spells, and the cast can't be dodged, parried,
    blocked or missed: warrior, druid and death knight tanks have the swap, or a paladin's Hand of Protection.
- **Intimidating Roar**: 1.5 s cast, everyone within **100 yd in his line of sight**: 4 s of stun and fear
  together. He can't be interrupted. The aura's mechanic is fear and it **breaks on any damage taken**
  (`AuraInterruptFlags` 2). Fear Ward, Berserker Rage and Tremor Totem answer it; a wall between a player and
  him does too.
  - **His tank matters most.** A stunned player whose stun breaks on damage is *suppressed* on the threat list
    (`ThreatManager.cpp:131`), and suppression sorts below everyone who is not (`:790`). With the whole raid
    feared, the tank stays on top and his next swing frees him. With one player free of the fear and the tank
    not, he turns on that player until the tank is out, up to 4 s. So the current tank gets the ward or the
    totem before anyone else.
- **Flamecallers** (Z:139-147, 200-266). A stalker at each side summons one per pair: E (3043.97, 419.88,
  87.04), W (3062.60, 637.00, 82.74). 1 s wait, then 12 fixed points at 10 yd/s, about 100 and 94 yd:

  | Side | Way | Ends |
  |---|---|---|
  | E | past elites 202819 and 202820 | **(3003.83, 501.25, 89.47)** |
  | W | past elites 202821 and 202822 | **(3014.97, 561.81, 88.84)** |

  They arrive about 10.5-11 s after the summon: **28.5-29 s, 68.5-69, 108.5-109** and so on (25-man second pair
  2 s later), and only there pull the zone (Z:225-229). Until then they fight only who comes within about
  22 yd. The two ends are 62 yd apart and **35-46 yd south (-x) of his spawn**, where the raid fights him today. They
  never evade (Z:222), and despawn when he dies or resets.
  - **Lava Gout 74394/74395**: 2 s cast at their victim, 40 yd. First 5 s after engaging, three in a row, then
    8 s off: about 3 casts per 14 s, near 1.9k (10) and 2.2k (25) damage a second on one tank per add.
  - **Blast Nova 74392/74393**: 2.5 s cast, everyone within 20 yd. First **20-30 s after engaging**, then every
    20-30 s. An add dead within 20 s never casts one.
  - Melee damage is negligible (modifier 1). Immune to interrupt, silence, stun, root, snare, grip and fear:
    neither cast can be stopped, no hunter trap or shackle holds them. They take taunts.
- **Taunt and CC on him**: takes taunts, no diminishing returns, immune to all other control.

**Threat.** Everyone in the zone is on his threat list from the pull (5 s pulse).

**Leash.** The boundary is an ellipse round (3013.41, 529.49), 45 yd north and south (x), 100 yd east and west (y)
(I:30), read on **him**, every 2.5 s (`Creature.cpp:819-829`): outside, he evades and the fight resets. At
y 528 the edge is **x 3058.4, 8.7 yd north (+x) of his spawn**. A second check, x > 3060
(`CheckEvadeIfOutOfCombatArea`, Z:183-186), is never called in this core. Players may stand outside.

**State.** IN_PROGRESS at the pull, NOT_STARTED on a wipe (adds gone, walls open), DONE at death, which starts
Halion's intro (I:68-73).

**What a tactic choice rests on**

- Two tanks: one on him, one picking up the wave. Swapping at 2 stacks puts the swaps
  at 24, 54 and 84 s, waves land at 29, 69 and 109: the tank coming off has 5 s or more to reach the next wave,
  and his missing armor hardly matters there, since the adds hit with magic.
- **Where he is held decides the add job.** At his spawn, both adds end up 40-50 yd away and spray whoever is
  first on threat, often a healer. Held near (3010, 531), he is about 31 yd from both ends: a caster
  beside him reaches both (30 yd spell: 34.5 yd), a taunt after a few steps does too, and the ellipse centre is
  3 yd away. Floor and sight allow it (`probes-minibosses.md`); the platform ends 10-20 yd south of it.
- Wave damage needed: both adds of a 10-man wave dead in 20 s after landing is 404k, about 20k damage a second;
  a 25-man wave 2.97 M, about 148k a second in 20 s or 74k by the next wave.
- Adds die where they stand while he takes splash if held beside him; a Nova there hits the melee (20 yd). Held
  20 yd or more from ranged and healers, it hits only melee and the add tank.
- Roar and waves repeat together every 120 s: Roar at 14, 44, 74 and 104 s, landings at 28.5, 68.5 and
  108.5. The Roar cast at 104 holds players to about 109.5, over the third landing: that wave is picked up by
  someone fear-proof or not at all. Both slip when he is casting.

## Contradictions with the generated sheet

- **No creature row for Zarithrian** (39746 / 39805, above).
- **Intimidating Roar radius** 8 yd or none in the spell rows is 100 yd for both effects after
  `SpellInfoCorrections.cpp:3311`; the breaking on damage and the line of sight are not in the sheet.
- **LAVA_GOUT "8s; 1500ms"** hides the pattern: three casts, then an 8 s pause (Z:254-263).
- **Flamecallers**: number per wave, stalkers, paths, arrival time, and that they fight only on arrival are
  missing. **BLAST_NOVA** and **LAVA_GOUT** count from their engage, not from the summon.
- **Boundary**: absent, with the never-called x > 3060 check beside it.

## Audit of the current strategy

Nothing sits behind a gate, a definition or a probe (conventions 1, 2, 38). The boss is resolved by name or
entry, safe here.

| Node | What it does | Against the server | Broken |
|---|---|---|---|
| `rs zarithrian adds` +5, `attack rti target` +4 | Damage dealers set their `rti` to skull; the lowest guid among them puts the skull on an add within 20 yd of the boss, else on the boss (ZAR:13-53) | Kill adds first: right | **Icon and `rti` writes**, never reset, and a player's skull is overwritten (5, 6, 10). An add is marked only once it stands within 20 yd of him: adds end 40-50 yd off, so nobody shoots them until the taunting tank has walked them in |
| `rs zarithrian tank` +6 | Holder: taunt and stand on his spawn point. Other tank: taunt every add from anywhere in sight, stand on the **same point**. Swap at 5 stacks (ZAR:55-217) | Two tanks and a swap: right | **Swap at 5 stacks**, i.e. at -100% armor (`RSActions.h:352`). Cheat, below. The spot is the boss's spawn, 8.7 yd from the evade edge, hard-coded; a boss pushed or turned past it resets. `SetTarget`, no attack. With only one tank alive: all adds and the boss, no fallback. No tank cooldown (43) |
| `RsZarithrianAddsMultiplier` | With an add alive, damage dealers lose formation moves and follow (MUL:103-119) | | Right classes, but a 100 yd target scan per action considered, ungated (32, 33) |
| `RsZarithrianTankSwapMultiplier` | A tank at 5 stacks may only move or run his own node (MUL:121-142) | Keep off the boss: right | **Zeroes everything**: no defensives, no self-heal, no damage, no threat on the adds he is given, until the stacks run out (30 s). His `rs zarithrian tank` still taunts adds |

**Cheat.** `RsCastClassTaunt` (`RSActions.h:67-111`; ZAR:79, 104, 180): +1,000,000 threat, `FixateTarget`
and taunt cooldown reset, on the boss and every add. Hides taunt range, cooldown and miss, add pickup at 40 yd,
the suppression after a Roar, and any threat problem at a swap (a fixated boss ignores the list). **Gated** by
the `raid` cheat setting, on by default (`Playerbots.BotCheats = "food,taxi,raid"`). `RSScripts.cpp` has nothing
for this fight.

**Side effect from trash.** While one of the elites 202819-202822 lives within 40 yd of a fighting bot, all
trash nodes run in this fight as well: `rs trash main tank` ties with `rs zarithrian tank` at +6.

**Nothing answers:** Intimidating Roar. No RS code uses `RaidAntiFear.h`; the generic priest strategy keeps Fear
Ward on the main tank only (`GenericPriestStrategy.cpp:28`), which is the wrong tank after a swap. Also: Lava
Gout on whoever has the adds' threat first; staying 20 yd from an add about to cast Nova; the walls shutting
stragglers out; the evade edge.

## Points to probe

| # | Point (x, y, z) | Question |
|---|---|---|
| 1 | (3049.70, 528.13, 89.52) | Spawn and current tank spot: floor, settled z |
| 2 | (3003.83, 501.25, 89.47) and (3014.97, 561.81, 88.84) | Where the adds end: floor, sight between them |
| 3 | From 1 to both of 2 | Path and sight over 40-50 yd |
| 4 | (3010.00, 531.00, about 89) | Candidate boss spot between the ends: floor, settled z, path from 1 |
| 5 | From 4 to both of 2, and to (2985, 531), (3010, 505), (3010, 557), (3035, 531) | Sight and floor for ranged at 25 yd round it |
| 6 | (x, 530) for x 2960 to 3060 every 10 yd; (3010, y) for y 430 to 630 every 10 | Extent of the platform inside the ellipse |
| 7 | (3043.97, 419.88, 87.04), (3062.60, 637.00, 82.74) and the turns (3045.66, 456.83, 85.96), (3059.21, 610.65, 85.40) | Add spawns and paths: from which boss spot can they be seen or shot before they arrive |
| 8 | (3050.36, 526.10, 88.41) o -0.13 | Flame Walls: which side is "inside"? Floor from (3075, 526) to 1; the shut door may not be in the offline mesh |
| 9 | (3058.40, 528.00), (3056.50, 501.00) | North edge (+x) of the evade ellipse against the floor: how much room a turning boss has at 1 |

---

# Fact sheet: boss_general_zarithrian

Script `src/server/scripts/Northrend/ChamberOfAspects/RubySanctum/boss_general_zarithrian.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_general_zarithrian

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| CLEAVE | 9s (JustEngagedWith) | 15s | CLEAVE_ARMOR 74367 (Cleave Armor) | - | 116-174 |
| INTIMIDATING_ROAR | 14s (JustEngagedWith) | 30s | INTIMIDATING_ROAR 74384 (Intimidating Roar) | - | 117-170 |
| SUMMON_ADDS1 | 18s (JustEngagedWith) | 40s | - | - | 118-162 |
| SUMMON_ADDS2 | 20s [if (Is25ManRaid())] (JustEngagedWith) | 40s | - | - | 120-166 |

### npc_onyx_flamecaller

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BLAST_NOVA | 20s .. 30s (JustEngagedWith) | 20s .. 30s | BLAST_NOVA 74392 (Blast Nova) | - | 218-251 |
| LAVA_GOUT | 5s (JustEngagedWith) | 8s; 1500ms | LAVA_GOUT 74394 (Lava Gout) | - | 219-263 |

## Casts outside the timers

- boss_general_zarithrian / SummonFlamecallers: SUMMON_FLAMECALLER 74398 (Summon Flamecaller) (L144)

## Unit states set in the script (aura states, immunities, flags)

- boss_general_zarithrian / Reset: me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L106)
- boss_general_zarithrian / Reset: me->SetImmuneToPC(false); (L107)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BLAST_NOVA 74392 Blast Nova
Ids: 10N 74392, 25N 74393, 10H 74392, 25H 74393
- school fire, cast 2.5 s, range 40 yd
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 10N 5688..7312 / 25N 6563..8437 / 10H 5688..7312 / 25H 6563..8437, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 20 yd

### CLEAVE_ARMOR 74367 Cleave Armor
- school physical, cast 0 ms, duration 30 s, range 5 yd, stacks 5
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_ACTIVE_DEFENSE, 3:ALWAYS_HIT
  - e1 APPLY_AURA, MOD_RESISTANCE_PCT, value -20, tgt UNIT_TARGET_ENEMY, misc 1

### INTIMIDATING_ROAR 74384 Intimidating Roar
- school physical, cast 1.5 s, duration 4 s, range 40 yd, mechanic FEAR
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH
  - e1 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
  - e2 APPLY_AURA, MOD_FEAR, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 8 yd
- core src/server/game/Spells/SpellInfoCorrections.cpp:3311 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS); // 100yd spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10...`

### LAVA_GOUT 74394 Lava Gout
Ids: 10N 74394, 25N 74395, 10H 74394, 25H 74395
- school fire, cast 2 s, range 40 yd
- attributes 0:NOT_SHAPESHIFTED, 6:AI_PRIMARY_RANGED_ATTACK
  - e1 SCHOOL_DAMAGE, value 10N 8483..9517 / 25N 9897..11103 / 10H 8483..9517 / 25H 9897..11103, tgt UNIT_TARGET_ENEMY

### SUMMON_FLAMECALLER 74398 Summon Flamecaller
- school physical, cast 0 ms, duration 300 s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG
  - e1 SUMMON, tgt DEST_CASTER, summons 39814

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 39814 | Onyx Flamecaller | 10N | 202,215 | 2.50 | 10.00 | 2 s | 1 | - | - | npc_onyx_flamecaller |
| 39815 | Onyx Flamecaller | 25N | 741,455 | 2.50 | 10.00 | 2 s | 1 | - | - | - |
| 39814 | Onyx Flamecaller | 10H | 202,215 | 2.50 | 10.00 | 2 s | 1 | - | - | npc_onyx_flamecaller |
| 39815 | Onyx Flamecaller | 25H | 741,455 | 2.50 | 10.00 | 2 s | 1 | - | - | - |

Immunities (`creature_immunities`):

- Onyx Flamecaller 39814, Onyx Flamecaller 39815: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
