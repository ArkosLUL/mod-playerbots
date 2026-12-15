# Lady Deathwhisper: fight-model facts

Generated 2026-12-15 by `tools/botobs/fightmodel.py`: `static` on
`boss_lady_deathwhisper.cpp` with that day's world DB and server DBCs;
`measure` on the 10 newest 25N and 25H traces of window 156 (build
`50b75b0cb`). Regenerate: `fightmodel.py static <script> --out <file>`,
`fightmodel.py measure --boss lady-deathwhisper --diff 1 --diff 3`.

## Gaps

Checked against the State in [the polish log](../polish/lady-deathwhisper.md)
and [the raid doc](../../../raids/icecrown-citadel/lady-deathwhisper.md); a
fact either already holds is left out. Contradictions were settled from the
core source.

**Contradicts**

1. **Polymorph lands on Cult Fanatics and Adherents.** The raid doc says the
   generic `polymorph` never lands on her adds (Dominate Mind section), and
   its decisions row "The generic `polymorph` is blocked all fight" that 1430
   casts on `5d8570dba` 25H landed none; that count read `aura` rows, which
   never record a creature aura (observability.md, What a trace cannot tell
   you). Both entries are Humanoid (`creature_template` type 7, inside
   Polymorph's TargetCreatureType 193), and their immunity row -202 lacks
   POLYMORPH, which the Reanimated, Deformed and Empowered row -204 has
   (Creatures, Immunities). Scratch scan of the 8 older 25H traces with the
   most generic casts: 900 of 1421 Polymorph cast starts on a Cult add found
   their target at moveGen 4 (confused) 1.2-4 s later; window 156's 20 traces,
   block on, show no moveGen 4 on 713 Cult adds. The confusion lasted p50
   0.5 s, p90 1.5 s (snapshots ~240 ms apart, so a floor): the block stands on
   that, only its stated reason is wrong.
2. **No player spell can reach a shade.** The raid doc's Vengeful Shade row
   gives it "no immunity to snare, stun or root (fear and horror only)". True
   of its immunity row, but its template flags are NON_ATTACKABLE and
   NOT_SELECTABLE (Creatures: 38222), which `Unit::_IsValidAttackTarget`
   rejects for every spell a player casts, area ones included. No stun, root
   or slow lands on it; only the victim's own movement and state (items 3 and
   4) answer a shade.
3. **A volley-slowed shade victim can be freed.** The raid doc's known gap
   says a volley-slowed victim (4.9 yd/s) is slower than its shade, "so only
   a long leg or Nitro Boosts saves it". The slow is Frostbolt Volley's effect
   2, mechanic SNARE, on a spell with dispel MAGIC (Spells: FROSTBOLT_VOLLEY
   72905 e2): a Magic dispel or Hand of Freedom takes it off, and the victim
   runs 7 yd/s again against the shade's 5.25. Bots already strip most slows
   (scratch scan, 25H: 2222 of 3356 ended inside 3.8 s of their 4 s; 345 Hand
   of Freedom auras), yet 140 of 697 25H shade victims still carried it at
   the shade's unroot, and 2 of the 3 blasts in 10 pulls hit slowed victims
   (25N: 23 of 124, no blast). Decisions 66, 99 and 114. Interview question.
4. **A shade whose victim leaves its threat list despawns without a blast.**
   After its 2 s root the shade despawns at once whenever its victim is not
   its target (`boss_lady_deathwhisper.cpp` L980-984). The victim stops being
   its target on death, on turning friendly (Dominate Mind), on going offline
   to it (Feign Death's `UNIT_STATE_DIED`, Vanish) or on immunity to its
   physical melee (Divine Shield, Ice Block, Hand of Protection), which
   suppresses the reference (`ThreatManager.cpp` L112-134); the unroot's zone
   combat leaves it other players to switch to. Inside the root the check
   waits for the unroot. Scratch scan, 25H: 85 of 697 shades ended inside 6 s
   with no blast, 15 on a Feign Death of their victim, 3 on a Vanish, 1 on a
   Dominate Mind, 8 on the victim's death, 57 with no cause found; a Feign
   Death ended its shade 0.04-1.96 s later, the longest inside the root. No
   immunity case occurred, so those rest on the core alone. The known gap's
   "only a long leg or Nitro Boosts" and the shade escape miss all of these.
   Decisions 66, 99 and 114. Interview question.

**Missing**

5. **Reanimated and Empowered adds swing for about a tenth.** Every Reanimated
   Fanatic, Reanimated Adherent and Empowered Adherent entry has damage
   modifier 7.5 at every difficulty, against 80.5 and 36.7 for the 25H Cult
   Fanatic and Adherent (Creatures); the State gives only the Cult and
   Deformed modifiers (polish log L30-31). Scratch scan, swings on tanks
   counted from 9.5 s after the add's Dark Martyrdom cast: 25H reanimated
   fanatic p50 1,090 (n=16) against Cult Fanatic 11,126 (n=860), reanimated
   adherent 1,093 (n=25) against 4,193; 25N reanimated fanatic 1,194 (n=14)
   against 8,620. Empowered Adherents were not split out. Shadow Cleave stays
   a flat 19-21k at 25H; only Necrotic Strike, 70% of a swing, shrinks. No
   reanimated fanatic landed a killing blow in the 20 traces (25H: Cult
   Fanatic 27, Deformed 2). The tank pick taunts loose fanatics Cult, Deformed,
   then Reanimated (raid doc, Add pickup), and decisions 42 and 152 send melee
   to a Reanimated Adherent first. Interview question.
6. **The Deformed Fanatic can be stunned and slowed.** Its immunity row -204
   adds fear and polymorph to the Cult row, not stun or snare (root it does
   cover), and Dark Transformation grants no immunity (Creatures, Immunities;
   Spells: DARK_TRANSFORMATION 70900; `ApplyMechanicImmune` runs only around
   Dark Martyrdom, script L704-715). The State calls Cult Fanatics stunnable
   (polish log L31-32); the stun rotation takes Cult Fanatics only (raid doc,
   Fanatic control; decision 213), and the kite answers its 4 yd/s with hops
   alone (raid doc, Deformed kite; decisions 65 and 179). The kite failed no
   pull on `490b0daf0` (polish log L99); these 20 traces hold 2 Deformed kills
   at 25H, none at 25N (scratch scan). Interview question.

## Fact sheet: boss_lady_deathwhisper

Script `src/server/scripts/Northrend/IcecrownCitadel/boss_lady_deathwhisper.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

### Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

#### boss_lady_deathwhisper

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 10min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 284-366 |
| SPELL_DEATH_AND_DECAY | 10s (JustEngagedWith) | 22s .. 30s | DEATH_AND_DECAY 71001 (Death and Decay) | Random | 285-372 |
| SPELL_DOMINATE_MIND_25 | 30s [if (GetDifficulty() != RAID_DIFFICULTY_10MAN_NORMAL)] (JustEngagedWith) | 40s .. 45s | DOMINATE_MIND_25 71289 (Dominate Mind) | - | 287-409 |
| SPELL_SHADOW_BOLT | 2s (JustEngagedWith) | 2100ms | SHADOW_BOLT 71254 (Shadow Bolt) | Random | 288-415 |
| SUMMON_WAVE_P1 | 5s (JustEngagedWith) | IsHeroic() ? 45s : 60s | - | - | 289-419 |
| EMPOWER_CULTIST | 20s .. 30s (JustEngagedWith) | 18s .. 25s | - | - | 290-423 |
| SPELL_FROSTBOLT | 10s .. 12s (DamageTaken) | 12s | FROSTBOLT 71420 (Frostbolt) | - | 320-427 |
| SPELL_FROSTBOLT_VOLLEY | 19s .. 21s (DamageTaken) | 13s .. 15s | FROSTBOLT_VOLLEY 72905 (Frostbolt Volley) | - | 321-431 |
| SPELL_TOUCH_OF_INSIGNIFICANCE | 6s .. 9s (DamageTaken) | 6s .. 9s | TOUCH_OF_INSIGNIFICANCE 71204 (Touch of Insignificance) | - | 322-435 |
| SPELL_SUMMON_SHADE | 12s .. 15s (DamageTaken) | 12s | SUMMON_SHADE 71363 (Summon Spirit) | Random, NonTankTargetSelector | 323-455 |
| SUMMON_WAVE_P2 | 45s [if (IsHeroic())] (DamageTaken) | 45s | - | - | 328-439 |
| INTRO_2 | 11s (DoAction) | - | - | - | 561 |
| INTRO_3 | 21s (DoAction) | - | - | - | 562 |
| INTRO_4 | 31s + 500ms (DoAction) | - | - | - | 563 |
| INTRO_5 | 39s + 500ms (DoAction) | - | - | - | 564 |
| INTRO_6 | 48s + 500ms (DoAction) | - | - | - | 565 |
| INTRO_7 | 58s (DoAction) | - | - | - | 566 |

#### npc_cult_fanatic

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| SPELL_FANATIC_NECROTIC_STRIKE | 10s .. 12s (Reset) | 11s .. 13s | NECROTIC_STRIKE 70659 (Necrotic Strike) | - | 685-737 |
| SPELL_FANATIC_SHADOW_CLEAVE | 14s .. 16s (Reset) | 9500ms .. 11s | SHADOW_CLEAVE 70670 (Shadow Cleave) | - | 686-741 |
| SPELL_FANATIC_VAMPIRIC_MIGHT | 20s .. 27s (Reset) | 20s .. 27s | VAMPIRIC_MIGHT 70674 (Vampiric Might) | - | 687-745 |
| SPELL_CULTIST_DARK_MARTYRDOM | 5ms (SpellHit / SPELL_DARK_MARTYRDOM_FANATIC/SPELL_DARK_MARTYRDOM_FANATIC_10H/SPELL_DARK_MARTYRDOM_FANATIC_25N/SPELL_DARK_MARTYRDOM_FANATIC_25H) | - | PERMANENT_FEIGN_DEATH 70628 (Permanent Feign Death), CLEAR_ALL_DEBUFFS 34098 (ClearAllDebuffs), FULL_HEAL 17683 (Full Heal) | - | 716-764 |
| CULTIST_DARK_MARTYRDOM_REVIVE | 6s (UpdateAI / EVENT_SPELL_CULTIST_DARK_MARTYRDOM) | - | FANATIC_S_DETERMINATION 71235 (Fanatic's Determination) | - | 755-769 |

#### npc_cult_adherent

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| SPELL_ADHERENT_FROST_FEVER | 10s .. 12s (Reset) | 9s .. 13s | FROST_FEVER 67767 (Frost Fever) | - | 798-851 |
| SPELL_ADHERENT_DEATHCHILL | 14s .. 16s (Reset) | 9s .. 13s | DEATHCHILL_BLAST 70906 (Deathchill Blast), DEATHCHILL_BOLT 70594 (Deathchill Bolt) | - | 799-858 |
| SPELL_ADHERENT_CURSE_OF_TORPOR | 14s .. 16s (Reset) | 9s .. 13s | CURSE_OF_TORPOR 71237 (Curse of Torpor) | Random | 800-863 |
| SPELL_ADHERENT_SHROUD_OF_THE_OCCULT | 32s .. 39s (Reset) | 27s .. 32s | SHORUD_OF_THE_OCCULT 70768 (Shroud of the Occult) | - | 801-867 |
| SPELL_CULTIST_DARK_MARTYRDOM | 5ms (SpellHit / SPELL_DARK_MARTYRDOM_ADHERENT/SPELL_DARK_MARTYRDOM_ADHERENT_10H/SPELL_DARK_MARTYRDOM_ADHERENT_25N/SPELL_DARK_MARTYRDOM_ADHERENT_25H) | - | PERMANENT_FEIGN_DEATH 70628 (Permanent Feign Death), CLEAR_ALL_DEBUFFS 34098 (ClearAllDebuffs), FULL_HEAL 17683 (Full Heal) | - | 830-886 |
| CULTIST_DARK_MARTYRDOM_REVIVE | 6s (UpdateAI / EVENT_SPELL_CULTIST_DARK_MARTYRDOM) | - | ADHERENT_S_DETERMINATION 71234 (Adherent's Determination) | - | 877-891 |

#### npc_darnavan

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| DARNAVAN_BLADESTORM | 10s (Reset) | 90s .. 100s | BLADESTORM 65947 (Bladestorm) | - | 1015-1091 |
| DARNAVAN_INTIMIDATING_SHOUT | 20s .. 25s (Reset) | 90s .. 120s | INTIMIDATING_SHOUT 65930 (Intimidating Shout) | - | 1016-1098 |
| DARNAVAN_MORTAL_STRIKE | 25s .. 30s (Reset) | 15s .. 30s | MORTAL_STRIKE 65926 (Mortal Strike) | - | 1017-1102 |
| DARNAVAN_SUNDER_ARMOR | 5s .. 8s (Reset) | 3s .. 7s | SUNDER_ARMOR 65936 (Sunder Armor) | - | 1018-1109 |
| DARNAVAN_SHATTERING_THROW | 30s (UpdateAI) | - | - | - | 1075 |
| DARNAVAN_CHARGE | 20s (UpdateAI) | - | - | - | 1083 |

### Phase changes

- boss_lady_deathwhisper / Reset: events.SetPhase(PHASE_ONE); (L258)
- boss_lady_deathwhisper / JustEngagedWith: events.SetPhase(PHASE_ONE); (L283)
- boss_lady_deathwhisper / DamageTaken: events.SetPhase(PHASE_TWO); (L319)
- boss_lady_deathwhisper / DoAction: events.SetPhase(PHASE_INTRO); (L560)

### Summons in the script

- boss_lady_deathwhisper / Summon: if (me->SummonCreature(entry, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000)) (L612)
- boss_lady_deathwhisper / Summon: if (TempSummon* trigger = me->SummonCreature(WORLD_TRIGGER, pos, TEMPSUMMON_TIMED_DESPAWN, 2000)) (L613)

### Casts outside the timers

- boss_lady_deathwhisper / Reset: SHADOW_CHANNELING 43897 (Shadow Channeling) (L259)
- boss_lady_deathwhisper / JustEngagedWith: instance->DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT); (L275)
- boss_lady_deathwhisper / JustEngagedWith: MANA_BARRIER 70842 (Mana Barrier) (L294)
- boss_lady_deathwhisper / Summon: TELEPORT_VISUAL 52096 (Cosmetic Teleport Effect) (L616)
- boss_lady_deathwhisper / EmpowerCultist: DARK_MARTYRDOM_T 70897 (Dark Martyrdom) (L641)
- boss_lady_deathwhisper / EmpowerCultist: DARK_TRANSFORMATION_T 70895 (Dark Transformation), DARK_EMPOWERMENT_T 70896 (Dark Empowerment) (L644)
- boss_lady_deathwhisper / SpellHitTarget: 73261 (Scale Aura) (L654)
- npc_cult_fanatic / SpellHit / SPELL_DARK_TRANSFORMATION_T: DARK_TRANSFORMATION 70900 (Dark Transformation) (L699)
- npc_cult_fanatic / SpellHit / SPELL_DARK_MARTYRDOM_T: DARK_MARTYRDOM_FANATIC 71236 (Dark Martyrdom) (L709)
- npc_cult_adherent / SpellHit / SPELL_DARK_EMPOWERMENT_T: DARK_EMPOWERMENT 70901 (Dark Empowerment) (L813)
- npc_cult_adherent / SpellHit / SPELL_DARK_MARTYRDOM_T: DARK_MARTYRDOM_ADHERENT 70903 (Dark Martyrdom) (L823)
- npc_darnavan / UpdateAI: SHATTERING_THROW 65940 (Shattering Throw) (L1073)
- npc_darnavan / UpdateAI: CHARGE 65927 (Charge) (L1081)
- spell_deathwhisper_dark_reckoning / OnPeriodic: caster->CastSpell(GetTarget(), spellId, aurEff); (L1162)

### Target picks outside the timers

- boss_lady_deathwhisper / JustSummoned: target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true); (L489)

### Unit states set in the script (aura states, immunities, flags)

- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_FEAR, apply); (L228)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, apply); (L229)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_KNOCKOUT, apply); (L230)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SILENCE, apply); (L231)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, apply); (L232)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_DISORIENTED, apply); (L233)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_POLYMORPH, apply); (L234)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SLEEP, apply); (L235)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_FREEZE, apply); (L236)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_HORROR, apply); (L237)
- (file) / ApplyMechanicImmune: c->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_CHARM, apply); (L238)
- boss_lady_deathwhisper / Reset: me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false); (L260)
- boss_lady_deathwhisper / Reset: me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false); (L261)
- boss_lady_deathwhisper / DamageTaken: me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true); [if (IsHeroic())] (L326)
- boss_lady_deathwhisper / DamageTaken: me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true); [if (IsHeroic())] (L327)
- boss_lady_deathwhisper / Summon: trigger->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE); (L615)
- npc_cult_fanatic / UpdateAI / EVENT_CULTIST_DARK_MARTYRDOM_REVIVE: me->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L750)
- npc_cult_fanatic / UpdateAI / EVENT_CULTIST_DARK_MARTYRDOM_REVIVE: me->RemoveUnitFlag(UNIT_FLAG_STUNNED | UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT | UNIT_FLAG_NOT_SELECTABLE); (L752)
- npc_cult_fanatic / UpdateAI / EVENT_SPELL_CULTIST_DARK_MARTYRDOM: me->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L766)
- npc_cult_fanatic / UpdateAI / EVENT_SPELL_CULTIST_DARK_MARTYRDOM: me->SetUnitFlag(UNIT_FLAG_STUNNED | UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT | UNIT_FLAG_NOT_SELECTABLE); (L767)
- npc_cult_adherent / UpdateAI / EVENT_CULTIST_DARK_MARTYRDOM_REVIVE: me->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L872)
- npc_cult_adherent / UpdateAI / EVENT_CULTIST_DARK_MARTYRDOM_REVIVE: me->RemoveUnitFlag(UNIT_FLAG_STUNNED | UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT | UNIT_FLAG_NOT_SELECTABLE); (L874)
- npc_cult_adherent / UpdateAI / EVENT_SPELL_CULTIST_DARK_MARTYRDOM: me->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L888)
- npc_cult_adherent / UpdateAI / EVENT_SPELL_CULTIST_DARK_MARTYRDOM: me->SetUnitFlag(UNIT_FLAG_STUNNED | UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT | UNIT_FLAG_NOT_SELECTABLE); (L889)
- npc_vengeful_shade / npc_vengeful_shadeAI: me->SetControlled(true, UNIT_STATE_ROOT); (L916)
- npc_vengeful_shade / SpellHitTarget / SPELL_VENGEFUL_BLAST_10N/SPELL_VENGEFUL_BLAST_25N/SPELL_VENGEFUL_BLAST_10H/SPELL_VENGEFUL_BLAST_25H: me->SetControlled(true, UNIT_STATE_STUNNED); (L953)
- npc_vengeful_shade / UpdateAI: me->SetControlled(false, UNIT_STATE_ROOT); (L967)

### Delayed events (no cast to observe)

- boss_lady_deathwhisper / JustDied: darnavan->m_Events.AddEventAtOffset(new DaranavanMoveEvent(*darnavan), 10s); (L525)

### Raid-mode constants

- (file) / -: #define NPC_DARNAVAN RAID_MODE<uint32>(NPC_DARNAVAN_10, NPC_DARNAVAN_25, NPC_DARNAVAN_10, NPC_DARNAVAN_25) (L195)
- (file) / -: #define NPC_DARNAVAN_CREDIT RAID_MODE<uint32>(NPC_DARNAVAN_CREDIT_10, NPC_DARNAVAN_CREDIT_25, NPC_DARNAVAN_CREDIT_10, NPC_DARNAVAN_CREDIT_25) (L196)
- (file) / -: #define QUEST_DEPROGRAMMING RAID_MODE<uint32>(QUEST_DEPROGRAMMING_10, QUEST_DEPROGRAMMING_25, QUEST_DEPROGRAMMING_10, QUEST_DEPROGRAMMING_25) (L197)
- boss_lady_deathwhisper / UpdateAI / EVENT_SPELL_DOMINATE_MIND_25: for (uint8 i = 0; i < RAID_MODE<uint8>(0, 1, 1, 3) && i < validPlayers.size(); i++) (L403)

### Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

#### ADHERENT_S_DETERMINATION 71234 Adherent's Determination
- school physical, cast 0 ms, duration until removed
- attributes 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:NO_CAST_LOG, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 6:NO_AURA_LOG
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value -99, tgt UNIT_CASTER, misc 126

#### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

#### BLADESTORM 65947 Bladestorm
- school physical, cast 0 ms, duration 8 s
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 1:NO_SKILL_INCREASE, 3:REQUIRES_MAIN_HAND_WEAPON, 5:EXTRA_INITIAL_PERIOD
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 65946
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 477
  - e3 APPLY_AURA, MOD_DECREASE_SPEED, value -30, tgt UNIT_CASTER

#### CHARGE 65927 Charge
Ids: 10N 65927, 25N 68762, 10H 68763, 25H 68764
- school physical, cast 0 ms, range 25 yd
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_THREAT, 6:TAPS_IMMEDIATELY, 7:ATTACK_ON_CHARGE_TO_UNIT
  - e1 CHARGE, tgt UNIT_TARGET_ENEMY
  - e2 DUMMY, value 150, tgt UNIT_CASTER, r 0 yd
  - e3 TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, triggers 65929

#### CLEAR_ALL_DEBUFFS 34098 ClearAllDebuffs
- school physical, cast 0 ms, duration 100 ms, range 100 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:ALLOW_WHILE_STEALTHED, 1:NO_REFLECTION, 1:IMMUNITY_PURGES_EFFECT, 1:NO_AURA_ICON, 1:CAST_WHEN_LEARNED, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED
  - e1 SCRIPT_EFFECT, tgt UNIT_CASTER
  - e2 APPLY_AURA, MECHANIC_IMMUNITY, tgt UNIT_CASTER, misc 12
- script spell_gen_clear_debuffs

#### CURSE_OF_TORPOR 71237 Curse of Torpor
- school shadow, cast 1 s, duration 15 s, range 100 yd, dispel CURSE
- attributes 1:AURA_UNIQUE, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 7:REFLECTION_ONLY_DEFENDS
  - e1 APPLY_AURA, MOD_COOLDOWN, value 15, tgt UNIT_TARGET_ENEMY

#### DARK_EMPOWERMENT 70901 Dark Empowerment
- school physical, cast 2 s, duration until removed, range 200 yd
- attributes 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1794

#### DARK_EMPOWERMENT_T 70896 Dark Empowerment
- school physical, cast 0 ms, range 200 yd, speed 25 yd/s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_TARGET_ANY

#### DARK_MARTYRDOM_ADHERENT 70903 Dark Martyrdom
Ids: 10N 70903, 25N 72498, 10H 72499, 25H 72500
- school nature/shadow, cast 4 s, duration until removed, range 200 yd
- attributes 1:NO_AURA_ICON
  - e1 SCHOOL_DAMAGE, value 10N 12000 / 25N 12000 / 10H 25000 / 25H 25000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd
  - e2 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 38010
  - e3 FORCE_DESELECT, tgt UNIT_CASTER

#### DARK_MARTYRDOM_FANATIC 71236 Dark Martyrdom
Ids: 10N 71236, 25N 72495, 10H 72496, 25H 72497
- school nature/shadow, cast 4 s, duration until removed, range 200 yd
- attributes 1:NO_AURA_ICON
  - e1 SCHOOL_DAMAGE, value 10N 12000 / 25N 12000 / 10H 25000 / 25H 25000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd
  - e2 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 38009
  - e3 FORCE_DESELECT, tgt UNIT_CASTER

#### DARK_MARTYRDOM_T 70897 Dark Martyrdom
- school physical, cast 0 ms, range 200 yd, speed 25 yd/s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_TARGET_ANY
- core src/server/game/Spells/SpellInfoCorrections.cpp:2815 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx2 |= SPELL_ATTR2_ALLOW_DEAD_TARGET;`

#### DARK_TRANSFORMATION 70900 Dark Transformation
- school physical, cast 2.5 s, duration until removed
- attributes 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 100, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_SCALE, value 50, tgt UNIT_CASTER
  - e3 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 38135

#### DARK_TRANSFORMATION_T 70895 Dark Transformation
- school physical, cast 0 ms, range 200 yd, speed 25 yd/s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_TARGET_ANY

#### DEATHCHILL_BLAST 70906 Deathchill Blast
Ids: 10N 70906, 25N 72485, 10H 72486, 25H 72487
- school frost/shadow, cast 2 s, range 45 yd, speed 50 yd/s
- attributes 6:AI_PRIMARY_RANGED_ATTACK
  - e1 SCHOOL_DAMAGE, value 10N 9250..10750 / 25N 11563..13437 / 10H 11563..13437 / 25H 14800..17200, tgt DEST_TARGET_ENEMY/UNIT_DEST_AREA_ENEMY, r 10 yd
  - e2 TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, triggers 70905

#### DEATHCHILL_BOLT 70594 Deathchill Bolt
Ids: 10N 70594, 25N 72005, 10H 72488, 25H 72489
- school frost/shadow, cast 2 s, range 45 yd, speed 24 yd/s
- attributes 3:ALWAYS_HIT, 6:AI_PRIMARY_RANGED_ATTACK
  - e1 SCHOOL_DAMAGE, value 10N 6938..8062 / 25N 8788..10212 / 10H 8788..10212 / 25H 11563..13437, tgt UNIT_TARGET_ENEMY
  - e2 TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, triggers 70599

#### DEATH_AND_DECAY 71001 Death and Decay
Ids: 10N 71001, 25N 72108, 10H 72109, 25H 72110
- school shadow, cast 0 ms, duration 10 s, range 200 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:AURA_STAYS_AFTER_COMBAT, 2:IGNORE_LINE_OF_SIGHT, 5:EXTRA_INITIAL_PERIOD
  - e1 PERSISTENT_AREA_AURA, PERIODIC_DAMAGE, value 10N 4500 / 25N 4500 / 10H 6000 / 25H 6000, tgt DEST_TARGET_ENEMY/DEST_DYNOBJ_ENEMY, r 8 yd, every 1 s

#### DOMINATE_MIND_25 71289 Dominate Mind
- school shadow, cast 0 ms, duration 12 s, range 50000 yd, speed 30 yd/s
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, AOE_CHARM, value 99, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 200, tgt UNIT_TARGET_ENEMY, misc 127
  - e3 APPLY_AURA, MOD_HEALING_PCT, value 500, tgt UNIT_TARGET_ENEMY, misc 127
- core src/server/game/Spells/SpellInfoCorrections.cpp:2894 SpellMgr::LoadSpellInfoCorrections: `71289 // Dominate Mind (Lady Deathwhisper)`

#### FANATIC_S_DETERMINATION 71235 Fanatic's Determination
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:NO_CAST_LOG, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 6:NO_AURA_LOG
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value -99, tgt UNIT_CASTER, misc 1

#### FROSTBOLT 71420 Frostbolt
Ids: 10N 71420, 25N 72007, 10H 72501, 25H 72502
- school frost, cast 2 s, duration 4 s, range 40 yd, speed 24 yd/s, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 40950..43050 / 25N 44850..47150 / 10H 50700..53300 / 25H 58500..61500, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_DECREASE_SPEED, value -50, tgt UNIT_TARGET_ENEMY, mechanic SNARE

#### FROSTBOLT_VOLLEY 72905 Frostbolt Volley
Ids: 10N 72905, 25N 72906, 10H 72907, 25H 72908
- school frost, cast 0 ms, duration 4 s, speed 24 yd/s, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 8550..10450 / 25N 10800..13200 / 10H 10800..13200 / 25H 14400..17600, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd
  - e2 APPLY_AURA, MOD_DECREASE_SPEED, value -30, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd, mechanic SNARE

#### FROST_FEVER 67767 Frost Fever
Ids: 10N 67767, 25N 67932, 10H 67933, 25H 67934
- school frost, cast 0 ms, duration 15 s, range 50000 yd, mechanic INFECTED, dispel DISEASE
- attributes 0:IS_ABILITY, 4:AURA_NEVER_BOUNCES
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 1388..1612 / 25N 1850..2150 / 10H 1850..2150 / 25H 2775..3225, tgt UNIT_TARGET_ENEMY, every 3 s, misc 127, mechanic INFECTED
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value -14, tgt UNIT_TARGET_ENEMY, mechanic SLOW_ATTACK
  - e3 APPLY_AURA, MOD_RANGED_HASTE, value -14, tgt UNIT_TARGET_ENEMY, mechanic SLOW_ATTACK

#### FULL_HEAL 17683 Full Heal
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:ALLOW_DEAD_TARGET, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:ALLOW_WHILE_STUNNED, 6:IGNORE_HEALTH_MODIFIERS
  - e1 HEAL_MAX_HEALTH, value 1, tgt UNIT_CASTER

#### FULL_HOUSE 72827 Achievement Credit
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING
- spell_dbc row replaces the DBC

#### INTIMIDATING_SHOUT 65930 Intimidating Shout
- school physical, cast 0 ms, duration 8 s, range 8 yd, mechanic FEAR, proc mask 0xa22a8 chance 100 charges 0
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION, 6:TAPS_IMMEDIATELY
  - e1 TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, triggers 65931
  - e2 APPLY_AURA, MOD_FEAR, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 8 yd
  - e3 APPLY_AURA, MOD_INCREASE_SPEED, value 25, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 8 yd

#### MANA_BARRIER 70842 Mana Barrier
- school shadow, cast 0 ms, duration until removed
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s
- script spell_deathwhisper_mana_barrier_aura

#### MORTAL_STRIKE 65926 Mortal Strike
Ids: 10N 65926, 25N 68782, 10H 68783, 25H 68784
- school physical, cast 0 ms, duration 10 s, range 5 yd
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 1:INITIATE_COMBAT, 1:DISCOUNT_POWER_ON_MISS, 3:REQUIRES_MAIN_HAND_WEAPON
  - e1 APPLY_AURA, MOD_HEALING_PCT, value -50, tgt UNIT_TARGET_ENEMY, misc 127
  - e2 NORMALIZED_WEAPON_DMG, value 10N 380 / 25N 380 / 10H 380 / 25H 1000, tgt UNIT_TARGET_ENEMY

#### NECROTIC_STRIKE 70659 Necrotic Strike
Ids: 10N 70659, 25N 72490, 10H 72491, 25H 72492
- school physical, cast 0 ms, duration 20 s, range 5 yd
- attributes 1:AURA_UNIQUE
  - e1 WEAPON_PERCENT_DAMAGE, value 70, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, SCHOOL_HEAL_ABSORB, value 10N 9000 / 25N 14000 / 10H 14000 / 25H 20000, tgt UNIT_TARGET_ENEMY, misc 127

#### PERMANENT_FEIGN_DEATH 70628 Permanent Feign Death
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NO_THREAT, 1:NO_AUTOCAST_AI, 1:PREVENTS_ANIM, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
  - e2 APPLY_AURA, MOD_STUN, tgt UNIT_CASTER
- script spell_gen_feign_death_all_flags

#### SHADOW_BOLT 71254 Shadow Bolt
Ids: 10N 71254, 25N 72008, 10H 72503, 25H 72504
- school shadow, cast 2 s, range 200 yd, speed 24 yd/s, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 6:AI_PRIMARY_RANGED_ATTACK
  - e1 SCHOOL_DAMAGE, value 10N 7438..9562 / 25N 9188..11812 / 10H 9188..11812 / 25H 11375..14625, tgt UNIT_TARGET_ENEMY

#### SHADOW_CHANNELING 43897 Shadow Channeling
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_WHILE_SITTING, 0:NOT_IN_COMBAT_ONLY_PEACEFUL, 1:IS_CHANNELED, 1:IS_SELF_CHANNELED, 1:NO_AURA_ICON, 3:DO_NOT_DISPLAY_RANGE, 4:DO_NOT_LOG_CASTER, 5:DO_NOT_DISPLAY_DURATION
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### SHADOW_CLEAVE 70670 Shadow Cleave
Ids: 10N 70670, 25N 72006, 10H 72493, 25H 72494
- school shadow, cast 0 ms, range 5 yd
- attributes 0:ON_NEXT_SWING_NO_DAMAGE, 0:IS_ABILITY, 0:DO_NOT_SHEATH, 5:MELEE_CHAIN_TARGETING, 5:TREAT_AS_AREA_EFFECT
  - e1 SCHOOL_DAMAGE, value 10N 14250..15750 / 25N 15913..17587 / 10H 19000..21000 / 25H 19000..21000, tgt UNIT_CONE_ENEMY_104, r 8 yd, cone 60° (spell_cone) in 10N, cone 104° in 25N/10H/25H

#### SHATTERING_THROW 65940 Shattering Throw
- school physical, cast 1.5 s, duration 10 s, range 30 yd, speed 50 yd/s
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 0:NO_ACTIVE_DEFENSE, 0:NO_IMMUNITIES, 1:INITIATE_COMBAT, 2:NO_SCHOOL_IMMUNITIES, 3:REQUIRES_MAIN_HAND_WEAPON
  - e1 WEAPON_DAMAGE, value 1, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_RESISTANCE_PCT, value -20, tgt UNIT_TARGET_ENEMY, misc 1

#### SHORUD_OF_THE_OCCULT 70768 Shroud of the Occult
- school shadow, cast 0 ms, duration until removed
  - e1 APPLY_AURA, REFLECT_SPELLS, value 100, tgt UNIT_CASTER
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1799
  - e3 APPLY_AURA, SCHOOL_ABSORB, value 50000, tgt UNIT_CASTER, misc 127

#### SUMMON_SHADE 71363 Summon Spirit
- school physical, cast 0 ms, duration 6 s, range 200 yd, speed 12 yd/s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER, 6:NO_AURA_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ENEMY
  - e2 TRIGGER_MISSILE, tgt UNIT_TARGET_ENEMY/DEST_TARGET_RADIUS, r 12 yd, triggers 71426

#### SUNDER_ARMOR 65936 Sunder Armor
- school physical, cast 0 ms, duration 30 s, range 5 yd, stacks 5
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 0:NO_ACTIVE_DEFENSE, 1:INITIATE_COMBAT, 1:DISCOUNT_POWER_ON_MISS, 2:CHAIN_FROM_CASTER, 3:REQUIRES_MAIN_HAND_WEAPON, 3:ALWAYS_HIT
  - e1 APPLY_AURA, MOD_RESISTANCE_PCT, value -4, tgt UNIT_TARGET_ENEMY, misc 1
  - e2 THREAT, tgt UNIT_TARGET_ENEMY

#### TELEPORT_VISUAL 52096 Cosmetic Teleport Effect
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_CASTER

#### TOUCH_OF_INSIGNIFICANCE 71204 Touch of Insignificance
- school shadow, cast 0 ms, duration 30 s, range 50000 yd, stacks 5
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ALWAYS_HIT
  - e1 APPLY_AURA, MOD_THREAT, value -20, tgt UNIT_TARGET_ENEMY, misc 127
- spell_custom_attr NEGATIVE_EFF0

#### VAMPIRIC_MIGHT 70674 Vampiric Might
- school shadow, cast 0 ms, duration 15 s, dispel MAGIC, proc mask 0x51154 chance 101 charges 0
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 25, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, DUMMY, value 300, tgt UNIT_CASTER
- script spell_gen_vampiric_might

#### VENGEFUL_BLAST_10H 72011 Vengeful Blast
Ids: 10N 71544, 25N 72010, 10H 72011, 25H 72012
- school frost/shadow, cast 0 ms, range 5 yd
  - e1 SCHOOL_DAMAGE, value 10N 17853..19147 / 25N 19300..20700 / 10H 17370..18630 / 25H 23160..24840, tgt UNIT_TARGET_ENEMY, r 15 yd in 10H, r 20 yd in 25H

#### VENGEFUL_BLAST_PASSIVE 71494 Vengeful Blast
- school physical, cast 0 ms, proc mask 0x4 chance 101 charges 0
- attributes 0:PASSIVE, 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 71544

#### 73261 Scale Aura
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 1:NO_AURA_ICON, 2:NOT_AN_ACTION, 3:ALLOW_AURA_WHILE_DEAD, 6:NO_AURA_LOG
  - e1 APPLY_AURA, MOD_SCALE, value 1, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfoCorrections.cpp:3280 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP;`

#### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

#### 65946 Bladestorm
From 65947 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 1:NO_SKILL_INCREASE, 3:NOT_A_PROC, 3:REQUIRES_MAIN_HAND_WEAPON, 4:ALLOW_CAST_WHILE_CASTING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_PERCENT_DAMAGE, value 50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 8 yd

#### 65929 Charge Stun
From 65927 effect 3 trigger.
- school physical, cast 0 ms, duration 1.5 s, range 25 yd, mechanic STUN
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:INITIATE_COMBAT, 2:ACTIVE_THREAT, 6:TAPS_IMMEDIATELY
  - e1 APPLY_AURA, MOD_STUN, tgt UNIT_TARGET_ENEMY

#### 70905 Deathchill Blast
From 70906 effect 2 trigger.
- school frost, cast 0 ms, range 100 yd, speed 50 yd/s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG
  - e1 DUMMY, tgt DEST_TARGET_ENEMY

#### 70599 Deathchill Bolt
From 70594 effect 2 trigger.
- school frost, cast 0 ms, range 100 yd, speed 24 yd/s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 3:ALWAYS_HIT
  - e1 DUMMY, tgt UNIT_TARGET_ENEMY

#### 65931 Intimidating Shout
From 65930 effect 1 trigger.
- school physical, cast 0 ms, duration 8 s, range 15 yd, mechanic FEAR
  - e1 APPLY_AURA, MOD_STUN, tgt UNIT_TARGET_ENEMY

#### 65941 Shattering Throw
From 65940 linked on cast.
- school physical, cast 1.5 s, range 30 yd, speed 50 yd/s
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 0:NO_ACTIVE_DEFENSE, 0:NO_IMMUNITIES, 1:INITIATE_COMBAT, 2:NO_SCHOOL_IMMUNITIES, 3:REQUIRES_MAIN_HAND_WEAPON, 3:ALWAYS_HIT
  - e1 SCRIPT_EFFECT, tgt UNIT_TARGET_ENEMY
- script spell_warr_shattering_throw

#### 71426 Summon Spirit
From 71363 effect 2 trigger.
- school physical, cast 0 ms, duration 7 s, range 200 yd
  - e1 SUMMON, tgt DEST_DEST, summons 38222

### Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 37890 | Cult Fanatic | 10N | 134,810 | 2.50 | 8.00 | 2 s | 25.4 | - | - | npc_cult_fanatic |
| 38393 | Cult Fanatic | 25N | 202,215 | 2.50 | 8.00 | 2 s | 56.3 | - | - | - |
| 38628 | Cult Fanatic | 10H | 202,215 | 2.50 | 8.00 | 2 s | 53.8 | - | - | - |
| 38629 | Cult Fanatic | 25H | 404,430 | 2.50 | 8.00 | 2 s | 80.5 | - | - | - |
| 37949 | Cult Adherent | 10N | 107,840 | 2.50 | 8.00 | 2 s | 10.1 | - | - | npc_cult_adherent |
| 38394 | Cult Adherent | 25N | 161,760 | 2.50 | 8.00 | 2 s | 18.4 | - | - | - |
| 38625 | Cult Adherent | 10H | 150,976 | 2.50 | 8.00 | 2 s | 24.8 | - | - | - |
| 38626 | Cult Adherent | 25H | 323,520 | 2.50 | 8.00 | 2 s | 36.7 | - | - | - |
| 38009 | Reanimated Fanatic | 10N | 134,810 | 2.50 | 8.00 | 2 s | 7.5 | - | - | npc_cult_fanatic |
| 38398 | Reanimated Fanatic | 25N | 202,215 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 38630 | Reanimated Fanatic | 10H | 202,215 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 38631 | Reanimated Fanatic | 25H | 404,430 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 38010 | Reanimated Adherent | 10N | 134,810 | 2.50 | 8.00 | 2 s | 7.5 | - | - | npc_cult_adherent |
| 38397 | Reanimated Adherent | 25N | 202,215 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 39000 | Reanimated Adherent | 10H | 188,734 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 39001 | Reanimated Adherent | 25H | 404,430 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 38135 | Deformed Fanatic | 10N | 134,810 | 1.25 | 4.00 | 2 s | 76.2 | - | - | npc_cult_fanatic |
| 38395 | Deformed Fanatic | 25N | 202,215 | 1.25 | 4.00 | 2 s | 168.9 | - | - | - |
| 38634 | Deformed Fanatic | 10H | 202,215 | 1.25 | 4.00 | 2 s | 161.4 | - | - | - |
| 38635 | Deformed Fanatic | 25H | 404,430 | 1.25 | 4.00 | 2 s | 241.5 | - | - | - |
| 38136 | Empowered Adherent | 10N | 134,810 | 2.50 | 8.00 | 2 s | 7.5 | - | - | npc_cult_adherent |
| 38396 | Empowered Adherent | 25N | 202,215 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 38632 | Empowered Adherent | 10H | 188,734 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 38633 | Empowered Adherent | 25H | 404,430 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 38222 | Vengeful Shade | 10N | 3,000 | 1.88 | 5.25 | 2 s | 1 | NON_ATTACKABLE, NOT_SELECTABLE | - | npc_vengeful_shade |
| 38472 | Darnavan | 10N | 65,904 | 2.50 | 8.00 | 2 s | 1 | - | - | npc_darnavan |
| 38485 | Darnavan | 10N | 137,300 | 2.50 | 8.00 | 2 s | 1 | - | - | npc_darnavan |
| 39091 | Darnavan Kill Credit 10 | 10N | 156,396 | 2.50 | 8.00 | 2 s | 1 | - | - | - |
| 39092 | Darnavan Kill Credit 25 | 10N | 156,396 | 2.50 | 8.00 | 2 s | 1 | - | - | - |

Immunities (`creature_immunities`):

- Cult Fanatic 37890, Cult Fanatic 38393, Cult Fanatic 38628, Cult Fanatic 38629, Cult Adherent 37949, Cult Adherent 38394, Cult Adherent 38625, Cult Adherent 38626: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,ROOT,SLEEP,BANISH,SHACKLE,TURN,HORROR,SAPPED
- Reanimated Fanatic 38009, Reanimated Fanatic 38398, Reanimated Fanatic 38630, Reanimated Fanatic 38631, Reanimated Adherent 38010, Reanimated Adherent 38397, Reanimated Adherent 39000, Reanimated Adherent 39001, Deformed Fanatic 38135, Deformed Fanatic 38395, Deformed Fanatic 38634, Deformed Fanatic 38635, Empowered Adherent 38136, Empowered Adherent 38396, Empowered Adherent 38632, Empowered Adherent 38633: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,ROOT,SLEEP,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,SAPPED
- Vengeful Shade 38222: mechanics FEAR,HORROR
- Darnavan 38472, Darnavan 38485: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,SLEEP,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,SAPPED

## Measured: lady-deathwhisper

A trace cannot show creature auras, add deaths, or the target of an untargeted triggered instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to centre from the snapshot before the hit, so they run up to a snapshot's movement wide.

### 25N: 10 pulls, length p50 4:16 (max 4:23)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Death and Decay 72108 | Lady Deathwhisper 36855 | 143.0 | 0:10 | 0.9 s/1.0 s/25.0 s | 4/21 | 4,365/4,365 | 8.3/28.8 / 4.3 | Death and Decay 72108: 1.2/4.6 / 2.2 |
| Frostbolt Volley 72906 | Lady Deathwhisper 36855 | 103.6 | 3:05 | 0.4 s/0.6 s/13.6 s | 7/14 | 11,169/12,448 | 19.0/36.4 / 4.1 | - |
| Shadow Bolt 72008 | Lady Deathwhisper 36855 | 54.2 | 0:06 | 1.8 s/2.2 s/5.0 s | 1/2 | 9,863/11,053 | 28.6/68.5 / 4.2 | - |
| Chaos Bolt 71108 | Risen Deathspeaker Servant 36844 | 12.2 | 0:13 | 0.9 s/3.1 s/6.1 s | 1/2 | 6,070/6,846 | - | - |
| Bladestorm 65946 | Darnavan 38485 | 10.4 | 0:15 | 0.9 s/1.0 s/1.1 s | 5/6 | 54/75 | 2.7/6.2 / 9.0 | - |
| Shadow Cleave 72006 | Cult Fanatic 37890 | 5.6 | 0:21 | 0.8 s/52.6 s/118.9 s | 1/6 | 13,922/16,194 | 6.7/9.6 / 6.5 | - |
| Necrotic Strike 72490 | Cult Fanatic 37890 | 5.0 | 0:16 | 0.8 s/15.7 s/60.6 s | 1/2 | 6,168/7,590 | - | - |
| Fire Shield 13376 | Greater Fire Elemental 15438 | 3.8 | 2:01 | 1.6 s/3.0 s/44.9 s | 1/1 | 156/234 | - | - |
| Cleave 47994 | Jhuuthun 17252 | 1.6 | 2:05 | 6.1 s/36.4 s/167.5 s | 1/1 | 1,878/4,444 | - | - |
| Magma Totem 58735 | Magma Totem VII 31167 | 1.5 | 2:42 | 1.9 s/4.1 s/41.9 s | 1/1 | 1,545/2,458 | - | - |
| Thunderstomp 63900 | Worm 25454 | 1.2 | 2:42 | 44.0 s/74.9 s/217.7 s | 1/1 | 1,577/1,750 | - | - |
| Dark Martyrdom 72495 | Cult Fanatic 37890 | 0.9 | 0:31 | 46.3 s/46.3 s/70.3 s | 2/3 | 11,640/11,640 | 14.5/16.9 / 14.7 | - |
| Fire Nova 12470 | Greater Fire Elemental 15438 | 0.8 | 1:25 | 4.6 s/4.6 s/44.9 s | 1/1 | 2,045/3,175 | - | - |
| Deathchill Bolt 72005 | Cult Adherent 37949 | 0.6 | 0:24 | 0.9 s/0.9 s/0.9 s | 1/1 | 8,180/9,273 | - | - |
| Curse of Agony 71112 | Risen Deathspeaker Servant 36844 | 0.5 | 0:31 | 1.1 s/1.1 s/2.0 s | 1/1 | 1,212/1,212 | - | - |
| Dark Martyrdom 72498 | Cult Adherent 37949 | 0.4 | 0:32 | -/-/- | 1/3 | 9,312/11,640 | 15.5/16.0 / 13.8 | - |
| Mortal Strike 68782 | Darnavan 38485 | 0.2 | 0:33 | -/-/- | 1/1 | 279/401 | - | - |
| Firebolt 47964 | Chotip 416 | 0.1 | 0:37 | -/-/- | 1/1 | 1,162/1,162 | - | Death and Decay 72108: 0.7/0.7 / 4.5 |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Shadow Bolt 72008 | Lady Deathwhisper 36855 | 55.5 | 0:01 | 2.1 s/2.2 s/4.4 s |
| Chaos Bolt 71108 | Risen Deathspeaker Servant 36844 | 21.7 | 0:06 | 0.3 s/2.3 s/4.4 s |
| Frost Fever 67932 | Cult Adherent 37949 | 13.4 | 0:16 | 0.2 s/1.2 s/47.6 s |
| Summon Spirit 71363 | Lady Deathwhisper 36855 | 13.4 | 2:58 | 0.0 s/0.0 s/12.1 s |
| Summon Spirit 71426 | Lady Deathwhisper 36855 | 12.6 | 3:01 | 0.3 s/3.4 s/12.2 s |
| Touch of Insignificance 71204 | Lady Deathwhisper 36855 | 11.5 | 2:54 | 6.5 s/7.5 s/8.7 s |
| Death and Decay 72108 | Lady Deathwhisper 36855 | 9.9 | 0:10 | 23.6 s/26.1 s/30.0 s |
| Deathchill Bolt 72005 | Cult Adherent 37949 | 9.2 | 0:19 | 0.1 s/1.5 s/58.6 s |
| Shadow Cleave 72006 | Cult Fanatic 37890 | 7.2 | 0:20 | 0.1 s/9.0 s/59.0 s |
| Frostbolt 72007 | Lady Deathwhisper 36855 | 7.0 | 2:57 | 12.0 s/12.0 s/12.1 s |
| Dominate Mind 71289 | Lady Deathwhisper 36855 | 6.0 | 0:29 | 40.7 s/42.9 s/44.9 s |
| Frostbolt Volley 72906 | Lady Deathwhisper 36855 | 5.5 | 3:05 | 13.3 s/14.2 s/14.9 s |
| Necrotic Strike 72490 | Cult Fanatic 37890 | 5.4 | 0:16 | 0.3 s/12.5 s/60.1 s |
| Consuming Shadows 69405 | Risen Deathspeaker Servant 36844 | 5.1 | 0:08 | 1.6 s/8.3 s/19.9 s |
| Curse of Agony 71112 | Risen Deathspeaker Servant 36844 | 5.0 | 0:06 | 0.8 s/7.2 s/19.0 s |
| Curse of Torpor 71237 | Cult Adherent 37949 | 3.7 | 0:20 | 0.1 s/12.8 s/62.1 s |
| Bladestorm 65946 | Darnavan 38485 | 2.7 | 0:15 | 0.9 s/1.0 s/1.1 s |
| Dark Martyrdom 70897 | Lady Deathwhisper 36855 | 2.0 | 0:27 | 21.7 s/47.9 s/108.2 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Risen Deathspeaker Servant 36844 | 2.0 | 0:00 | - | 2 | 51.9/53.0 | 808,800 |
| Darnavan 38485 | 0.3 | 0:04 | - | 1 | 80.0/80.0 | 188,760 |
| Cult Fanatic 37890 | 10.5 | 0:04 | 60.3 s | 4 | 68.0/110.4 | 271,928 |
| Cult Adherent 37949 | 10.2 | 0:04 | 60.3 s | 3 | 66.8/109.3 | 217,542 |
| Kor'kron Vanquisher 37035 | 4.0 | 0:27 | 60.7 s | 1 | 66.0/67.1 | 1,213,290 |
| Kor'kron Primalist 37030 | 2.3 | 0:43 | 50.7 s | 1 | 81.5/81.5 | 808,800 |
| Kor'kron Battle Standard 37044 | 2.4 | 1:33 | 74.3 s | 1 | 61.8/72.3 | 67,405 |
| Kor'kron Invoker 37033 | 1.6 | 1:49 | 80.8 s | 1 | 59.7/61.0 | 808,800 |
| Vengeful Shade 38222 | 12.4 | 3:01 | 11.9 s | 2 | 21.9/43.2 | 4,317 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Risen Deathspeaker Servant 36844 | 968 | 11.86 | 12.13 | 13.45 |
| Lady Deathwhisper 36855 | 229 | 7.92 | 8.11 | 8.27 |
| Kor'kron Vanquisher 37035 | 61 | 8.00 | 8.11 | 8.50 |
| Kor'kron Invoker 37033 | 104 | 7.99 | 8.10 | 8.20 |
| Cult Fanatic 37890 | 4042 | 7.89 | 8.08 | 9.77 |
| Cult Adherent 37949 | 4834 | 7.88 | 8.08 | 9.75 |
| Darnavan 38485 | 185 | 7.49 | 8.05 | 31.80 |
| Vengeful Shade 38222 | 1991 | 5.24 | 5.35 | 5.78 |
| Kor'kron Primalist 37030 | 7 | 2.51 | 2.56 | 2.56 |

#### Hostile hazards (recorded radius)

| Spell | Instances/pull | Radius p10/p50/max |
|---|---|---|
| Death and Decay 72108 | 9.8 | 8.0/8.0/8.0 |
| Consecration 71122 | 3.9 | 8.0/8.0/8.0 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Lady Deathwhisper 36855 (boss) | 22.5 | 9,085/12,279 | 2.48 s |
| Cult Adherent 37949 | 31.9 | 2,575/5,352 | 2.16 s |
| Cult Fanatic 37890 | 23.5 | 9,062/15,200 | 2.41 s |
| Risen Deathspeaker Servant 36844 | 7.0 | 2,652/4,324 | 2.41 s |
| Darnavan 38485 | 3.5 | 104/184 | 2.10 s |

Traces: 631_499_lady-deathwhisper_1797202037.ndjson, 631_442_lady-deathwhisper_1797201713.ndjson, 631_441_lady-deathwhisper_1797201706.ndjson, 631_433_lady-deathwhisper_1797201685.ndjson, 631_426_lady-deathwhisper_1797201660.ndjson, 631_425_lady-deathwhisper_1797201660.ndjson, 631_429_lady-deathwhisper_1797201662.ndjson, 631_423_lady-deathwhisper_1797201636.ndjson, 631_421_lady-deathwhisper_1797201614.ndjson, 631_419_lady-deathwhisper_1797201595.ndjson

### 25H: 10 pulls, length p50 8:09 (max 10:15)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Frostbolt Volley 72908 | Lady Deathwhisper 36855 | 344.0 | 3:30 | 0.4 s/0.5 s/13.1 s | 4/17 | 14,963/16,644 | 20.1/36.4 / 4.5 | - |
| Death and Decay 72110 | Lady Deathwhisper 36855 | 195.4 | 0:10 | 0.9 s/1.0 s/25.5 s | 2/20 | 5,820/5,820 | 9.9/32.0 / 4.6 | Death and Decay 72110: 1.2/4.8 / 2.3 |
| Shadow Bolt 72504 | Lady Deathwhisper 36855 | 69.2 | 0:06 | 1.6 s/2.3 s/4.6 s | 1/2 | 12,049/13,642 | 12.1/67.7 / 3.3 | - |
| Shadow Cleave 72494 | Cult Fanatic 37890 | 41.3 | 0:21 | 0.7 s/7.9 s/45.5 s | 1/9 | 17,168/20,073 | 5.0/9.0 / 4.7 | - |
| Necrotic Strike 72492 | Cult Fanatic 37890 | 28.7 | 0:16 | 0.6 s/11.2 s/45.4 s | 1/3 | 7,879/10,429 | - | - |
| Magma Totem 58735 | Magma Totem VII 31167 | 17.7 | 1:14 | 2.0 s/2.0 s/82.2 s | 1/3 | 1,282/2,364 | 6.3/7.8 / 5.1 | - |
| Chaos Bolt 71108 | Risen Deathspeaker Servant 36844 | 16.1 | 0:14 | 0.8 s/2.7 s/5.4 s | 1/2 | 6,064/6,833 | - | - |
| Bladestorm 65946 | Darnavan 38485 | 8.0 | 0:15 | 0.9 s/1.0 s/1.0 s | 4/5 | 65/77 | 3.5/4.8 / 8.6 | - |
| Thunderstomp 63900 | Worm 25454 | 6.0 | 0:37 | 9.2 s/44.1 s/127.9 s | 1/3 | 1,731/2,305 | 7.2/13.0 / 3.9 | - |
| Cleave 47994 | Thooroon 17252 | 5.4 | 1:23 | 6.0 s/42.7 s/130.0 s | 1/1 | 2,393/5,812 | - | - |
| Fire Shield 13376 | Greater Fire Elemental 15438 | 5.0 | 4:01 | 1.5 s/2.9 s/39.8 s | 1/2 | 192/229 | 3.1/7.9 / 3.2 | - |
| Deathchill Bolt 72489 | Cult Adherent 37949 | 1.8 | 1:08 | 1.9 s/25.3 s/101.4 s | 1/1 | 10,924/12,776 | - | - |
| Fire Nova 12470 | Greater Fire Elemental 15438 | 1.7 | 4:09 | 3.3 s/3.8 s/89.8 s | 2/3 | 3,150/3,893 | 10.3/13.0 / 4.0 | - |
| Frost Fever 67934 | Cult Adherent 37949 | 1.5 | 2:01 | 3.0 s/3.0 s/18.0 s | 1/1 | 2,924/3,100 | - | - |
| Dark Martyrdom 72500 | Cult Adherent 37949 | 0.9 | 0:35 | 42.7 s/42.7 s/105.6 s | 1/2 | 21,980/24,250 | 13.0/14.0 / 14.5 | - |
| Shadow Bite 54053 | Luudrom 417 | 0.5 | 4:14 | 2.1 s/2.1 s/2.1 s | 1/1 | 1,001/1,257 | - | - |
| Curse of Agony 71112 | Risen Deathspeaker Servant 36844 | 0.4 | 0:33 | 20.2 s/20.2 s/20.2 s | 1/1 | 1,164/1,212 | - | - |
| Vengeful Blast 72012 | Vengeful Shade 38222 | 0.4 | 6:00 | -/-/- | 1/2 | 20,864/23,486 | 8.1/8.5 / 16.4 | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Summon Spirit 71363 | Lady Deathwhisper 36855 | 72.1 | 3:24 | 0.0 s/0.0 s/12.1 s |
| Shadow Bolt 72504 | Lady Deathwhisper 36855 | 71.1 | 0:02 | 2.1 s/2.2 s/4.4 s |
| Summon Spirit 71426 | Lady Deathwhisper 36855 | 69.7 | 3:26 | 0.2 s/1.3 s/11.1 s |
| Frost Fever 67934 | Cult Adherent 37949 | 46.3 | 0:16 | 0.2 s/1.8 s/23.6 s |
| Touch of Insignificance 71204 | Lady Deathwhisper 36855 | 39.9 | 3:16 | 6.4 s/7.4 s/8.7 s |
| Shadow Cleave 72494 | Cult Fanatic 37890 | 36.5 | 0:20 | 0.2 s/3.1 s/44.5 s |
| Dominate Mind 71289 | Lady Deathwhisper 36855 | 34.4 | 0:30 | 0.0 s/0.0 s/43.5 s |
| Deathchill Bolt 72489 | Cult Adherent 37949 | 32.5 | 0:20 | 0.1 s/2.5 s/31.4 s |
| Necrotic Strike 72492 | Cult Fanatic 37890 | 29.7 | 0:16 | 0.2 s/10.5 s/45.1 s |
| Frostbolt 72502 | Lady Deathwhisper 36855 | 25.0 | 3:21 | 12.0 s/12.1 s/12.1 s |
| Chaos Bolt 71108 | Risen Deathspeaker Servant 36844 | 22.7 | 0:06 | 0.5 s/2.2 s/4.1 s |
| Frostbolt Volley 72908 | Lady Deathwhisper 36855 | 20.7 | 3:29 | 13.3 s/13.9 s/14.8 s |
| Death and Decay 72110 | Lady Deathwhisper 36855 | 19.3 | 0:10 | 23.5 s/26.1 s/29.2 s |
| Curse of Torpor 71237 | Cult Adherent 37949 | 14.4 | 0:20 | 0.5 s/10.4 s/45.6 s |
| Vampiric Might 70674 | Cult Fanatic 37890 | 13.4 | 0:26 | 0.4 s/3.5 s/46.3 s |
| Consuming Shadows 69405 | Risen Deathspeaker Servant 36844 | 6.1 | 0:09 | 1.0 s/6.6 s/21.1 s |
| Curse of Agony 71112 | Risen Deathspeaker Servant 36844 | 5.2 | 0:08 | 2.3 s/5.7 s/19.7 s |
| Dazed 1604 | Risen Deathspeaker Servant 36844, Lady Deathwhisper 36855, C | 3.8 | 1:02 | 2.7 s/30.9 s/167.3 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Risen Deathspeaker Servant 36844 | 2.0 | 0:00 | - | 2 | 51.9/53.0 | 808,800 |
| Darnavan 38485 | 0.2 | 0:05 | - | 1 | 80.0/80.0 | 188,760 |
| Cult Adherent 37949 | 24.9 | 0:06 | 45.1 s | 2 | 63.8/81.0 | 435,084 |
| Cult Fanatic 37890 | 25.7 | 0:06 | 45.1 s | 2 | 63.6/104.4 | 543,855 |
| Kor'kron Vanquisher 37035 | 8.5 | 0:28 | 55.7 s | 1 | 36.2/67.1 | 1,213,290 |
| Kor'kron Primalist 37030 | 1.6 | 0:53 | 51.0 s | 1 | 80.4/81.5 | 808,800 |
| Kor'kron Invoker 37033 | 4.1 | 1:32 | 106.2 s | 1 | 33.4/60.3 | 808,800 |
| Kor'kron Battle Standard 37044 | 5.0 | 1:39 | 97.3 s | 1 | 36.8/70.6 | 67,405 |
| Vengeful Shade 38222 | 69.7 | 3:26 | 11.8 s | 3 | 20.6/43.2 | 4,317 |
| Kor'kron Oracle 37031 | 0.1 | 6:31 | - | 1 | 96.0/96.0 | 1,011,075 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Risen Deathspeaker Servant 36844 | 1077 | 11.60 | 12.07 | 13.27 |
| Lady Deathwhisper 36855 | 1460 | 7.95 | 8.15 | 20.87 |
| Kor'kron Invoker 37033 | 286 | 7.99 | 8.14 | 8.98 |
| Kor'kron Vanquisher 37035 | 113 | 7.94 | 8.10 | 8.56 |
| Cult Adherent 37949 | 10404 | 7.85 | 8.08 | 11.52 |
| Darnavan 38485 | 127 | 7.97 | 8.08 | 28.53 |
| Cult Fanatic 37890 | 11784 | 7.80 | 8.07 | 10.89 |
| Vengeful Shade 38222 | 11008 | 5.24 | 5.36 | 7.56 |

#### Hostile hazards (recorded radius)

| Spell | Instances/pull | Radius p10/p50/max |
|---|---|---|
| Death and Decay 72110 | 19.0 | 8.0/8.0/8.0 |
| Consecration 71122 | 5.6 | 8.0/8.0/8.0 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Lady Deathwhisper 36855 (boss) | 80.1 | 18,322/23,195 | 2.45 s |
| Cult Adherent 37949 | 144.9 | 4,875/9,976 | 2.41 s |
| Cult Fanatic 37890 | 104.5 | 11,470/19,333 | 2.43 s |
| Risen Deathspeaker Servant 36844 | 13.8 | 3,140/4,651 | 2.42 s |
| Darnavan 38485 | 3.1 | 142/174 | 2.05 s |
| Vengeful Shade 38222 | 0.3 | 411/413 | - |

Traces: 631_446_lady-deathwhisper_1797201758.ndjson, 631_422_lady-deathwhisper_1797201637.ndjson, 631_403_lady-deathwhisper_1797201454.ndjson, 631_406_lady-deathwhisper_1797201491.ndjson, 631_385_lady-deathwhisper_1797201348.ndjson, 631_402_lady-deathwhisper_1797201436.ndjson, 631_408_lady-deathwhisper_1797201492.ndjson, 631_387_lady-deathwhisper_1797201347.ndjson, 631_398_lady-deathwhisper_1797201402.ndjson, 631_394_lady-deathwhisper_1797201364.ndjson
