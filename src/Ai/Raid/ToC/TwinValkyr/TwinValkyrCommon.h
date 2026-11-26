/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRCOMMON_H
#define PLAYERBOTS_TOCTWINVALKYRCOMMON_H

#include "ObjectGuid.h"
#include "PlayerbotAI.h"
#include "Position.h"
#include "ToCData.h"

class Creature;

namespace ToCTwinValkyr
{
inline constexpr uint32 SPELL_LIGHT_SHIELD = 65858;
inline constexpr uint32 SPELL_DARK_SHIELD = 65874;

inline constexpr uint32 NPC_CONCENTRATED_LIGHT = 34630;
inline constexpr uint32 NPC_CONCENTRATED_DARK = 34628;

enum class TwinColour : uint8
{
    None,
    Light,
    Dark
};

enum class TwinEssenceReason : uint8
{
    None,
    Base,
    Hold,
    Touch,
    Vortex
};

struct TwinEssenceWant
{
    TwinColour colour = TwinColour::None;
    TwinEssenceReason reason = TwinEssenceReason::None;
};

enum class TwinTankRole : uint8
{
    None,
    Fjola,
    Eydis,
    Both
};

enum class TwinDoorRole : uint8
{
    None,
    Tank,
    Melee,
    Ranged,
    Heal
};

struct TwinDoorStand
{
    TwinDoorRole role = TwinDoorRole::None;
    char const* label = "none";
    Position spot;
};

inline constexpr float TWIN_DOOR_PARK = 1.0f;
inline constexpr float TWIN_DOOR_UNPARK = 2.5f;
inline constexpr float TWIN_DOOR_MELEE_REACH = 12.0f;

Unit* GetFjola(PlayerbotAI* botAI);
Unit* GetEydis(PlayerbotAI* botAI);
bool IsTwinAttackable(Unit* twin);

TwinColour TwinColourOf(Unit* twin);
TwinColour EssenceOf(Unit* unit);

bool HasLightEssence(Unit* unit);
bool HasDarkEssence(Unit* unit);

bool HasLightTouch(Unit* unit);
bool HasDarkTouch(Unit* unit);

Unit* GetTwinCastingPact(PlayerbotAI* botAI);
Unit* GetShieldedTwin(PlayerbotAI* botAI);
Creature* ResolveAlive(PlayerbotAI* botAI, ObjectGuid guid);
char const* ColourName(TwinColour colour);
}

#endif
