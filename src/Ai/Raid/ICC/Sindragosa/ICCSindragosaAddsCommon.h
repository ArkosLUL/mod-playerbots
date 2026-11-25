/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAADDSCOMMON_H
#define PLAYERBOTS_ICCSINDRAGOSAADDSCOMMON_H

#include <string>
#include <vector>

#include "Define.h"
#include "EncounterHelpers.h"
#include "ICCSindragosaCommon.h"
#include "Position.h"

class Creature;
class InstanceScript;
class Player;
class Spell;
class Unit;

namespace IccSindragosa
{
constexpr uint32 NPC_SG_DRAKE_RIMEFANG = 37533;
constexpr uint32 NPC_SG_DRAKE_SPINESTALKER = 37534;
constexpr uint32 NPC_SG_DRAKE_ICY_BLAST = 38223;
constexpr uint32 SG_DRAKE_DATA_SPINESTALKER = 24;
constexpr uint32 SG_DRAKE_DATA_RIMEFANG = 25;

constexpr uint32 SPELL_SG_DRAKE_FROST_BREATH = 71386;
constexpr uint32 SPELL_SG_DRAKE_ICY_BLAST = 71376;
constexpr uint32 SPELL_SG_DRAKE_BELLOWING_ROAR = 36922;

inline Position const ICC_SG_RIMEFANG_LAND(4413.309f, 2456.421f, 203.385f);
inline Position const ICC_SG_RIMEFANG_TANK(4413.31f, 2446.42f, 203.38f);
inline Position const ICC_SG_RIMEFANG_MELEE(4405.31f, 2456.42f, 203.38f);
inline Position const ICC_SG_RIMEFANG_RANGED(4391.31f, 2456.42f, 203.38f);
inline Position const ICC_SG_SPINESTALKER_LAND(4418.895f, 2514.233f, 203.385f);
inline Position const ICC_SG_SPINESTALKER_TANK(4418.90f, 2524.23f, 203.38f);
inline Position const ICC_SG_SPINESTALKER_MELEE(4410.90f, 2514.23f, 203.38f);
inline Position const ICC_SG_SPINESTALKER_RANGED(4384.13f, 2526.89f, 203.38f);

constexpr float SG_DRAKE_STAND_PARK = 1.0f;
constexpr float SG_DRAKE_STAND_UNPARK = 2.5f;
static_assert(SG_DRAKE_STAND_PARK < SG_DRAKE_STAND_UNPARK, "a walk has to end inside its own trigger");

constexpr float SG_DRAKE_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float SG_DRAKE_BREATH_DEFENSIVE_PCT = 60.0f;
constexpr float SG_DRAKE_TANK_LAST_RESORT_PCT = 25.0f;

constexpr uint32 NPC_SG_GAUNTLET_CONTROLLER = 37503;
constexpr uint32 NPC_SG_GAUNTLET_WARRIOR = 37228;
constexpr uint32 NPC_SG_GAUNTLET_SORCERESS = 37229;
constexpr uint32 NPC_SG_GAUNTLET_BROODLING = 37232;
constexpr uint32 NPC_SG_GAUNTLET_CHAMPION = 37501;
constexpr uint32 NPC_SG_GAUNTLET_WEBWEAVER = 37502;
constexpr uint32 NPC_SG_GAUNTLET_FROSTBLADE = 38199;
constexpr uint32 SPELL_SG_GAUNTLET_ICE_TOMB = 71330;
constexpr uint32 SPELL_SG_GAUNTLET_FROST_NOVA = 71320;
constexpr uint32 SPELL_SG_GAUNTLET_WEB = 71327;

constexpr uint32 SCAN_MS = 200;
constexpr float SCAN_RANGE = 100.0f;

void Note(Player* bot, char const* key, std::string const& value);
void Note(Player* bot, char const* key, char const* value);
InstanceScript* IccInstance(Player* bot);
Creature* SlotCreature(Player* bot, uint32 data);
bool InGroup(Player* bot, Unit* victim);
bool Casting(Unit* caster, uint32 spellId, Spell** out = nullptr);
Position StepClearOf(Player* bot, Unit* target, std::vector<EncounterHelpers::HazardCircle> const& hazards,
                     float sweep, bool& melee);
}

#endif
