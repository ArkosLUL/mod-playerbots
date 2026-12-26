/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJARAXXUSCOMMON_H
#define PLAYERBOTS_TOCJARAXXUSCOMMON_H

#include <array>
#include <optional>
#include <string>
#include <vector>

#include "Creature.h"
#include "RaidFight.h"
#include "RaidRows.h"
#include "ToCSharedHelpers.h"

namespace ToCJaraxxus
{
using namespace TrialOfTheCrusaderHelpers;
using namespace RaidRows;

enum JaraxxusUnit : uint8
{
    JARAXXUS,
    PORTAL,
    VOLCANO,
    MISTRESS,
    INFERNAL,
    LEGION_FLAME,
    UNIT_KINDS
};

inline constexpr std::array<uint32, UNIT_KINDS> UNIT_ENTRIES = {
    static_cast<uint32>(ToCNpcs::NPC_JARAXXUS),         static_cast<uint32>(ToCNpcs::NPC_NETHER_PORTAL),
    static_cast<uint32>(ToCNpcs::NPC_INFERNAL_VOLCANO), static_cast<uint32>(ToCNpcs::NPC_MISTRESS_OF_PAIN),
    static_cast<uint32>(ToCNpcs::NPC_FEL_INFERNAL),     static_cast<uint32>(ToCNpcs::NPC_LEGION_FLAME)};

inline constexpr uint32 SPELL_LEGION_FLAME_TRAIL = 66199;
inline constexpr uint32 SPELL_MISTRESS_KISS = 66334;

inline constexpr float JARAXXUS_COMBAT_REACH = 5.0f;

struct JaraxxusScan
{
    uint32 stampMs = 0;
    bool valid = false;
    std::array<GuidVector, UNIT_KINDS> units;
    std::vector<Position> flames;
};

inline JaraxxusScan const NO_SCAN{};

struct AssistDuty
{
    int32 index = -1;
    Unit* add = nullptr;
};

struct JaraxxusView
{
    JaraxxusScan const* scan = &NO_SCAN;
    Creature* boss = nullptr;
    std::array<std::optional<std::vector<Creature*>>, UNIT_KINDS> units;
    std::optional<Creature*> heldPortal;
    std::optional<AssistDuty> assist;
    std::optional<Unit*> dpsPick;
    std::optional<bool> threatCapped;
};

JaraxxusView& ViewOf(Player* bot);
void ForgetView(Player* bot);
inline JaraxxusScan const& ScanOf(Player* bot) { return *ViewOf(bot).scan; }
inline Unit* JaraxxusOf(Player* bot) { return ViewOf(bot).boss; }
inline Unit* GetJaraxxus(PlayerbotAI* botAI) { return JaraxxusOf(botAI->GetBot()); }
std::vector<Creature*> const& UnitsOf(Player* bot, JaraxxusUnit kind);

JaraxxusUnit KindOf(Unit const* unit);
bool IsJaraxxusAdd(Unit const* unit);
bool IsKissed(Player* player);
bool IsFlameCarrier(Player* player);
bool HasCastTime(Player* bot, std::string const& spell);
}

#endif
