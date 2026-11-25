/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ToCJaraxxusState.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "RaidInstanceState.h"
#include "Timer.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCJaraxxus
{
namespace
{
constexpr float JARAXXUS_ARENA_REACH = 80.0f;

std::vector<uint32> const JARAXXUS_SCAN_ENTRIES = {
    static_cast<uint32>(ToCNpcs::NPC_JARAXXUS),        static_cast<uint32>(ToCNpcs::NPC_NETHER_PORTAL),
    static_cast<uint32>(ToCNpcs::NPC_INFERNAL_VOLCANO), static_cast<uint32>(ToCNpcs::NPC_MISTRESS_OF_PAIN),
    static_cast<uint32>(ToCNpcs::NPC_FEL_INFERNAL),     static_cast<uint32>(ToCNpcs::NPC_LEGION_FLAME),
};

RaidInstanceState<JaraxxusState> jaraxxusStates;
}

JaraxxusState* StateFor(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !bot->GetInstanceId())
        return nullptr;

    return &jaraxxusStates.For(bot->GetInstanceId());
}

JaraxxusScan const& ScanOf(Player* bot, JaraxxusState& state)
{
    JaraxxusScan& scan = state.scan;
    uint32 const now = getMSTime();
    if (scan.valid && getMSTimeDiff(scan.stampMs, now) < JARAXXUS_SCAN_MS)
        return scan;

    if (bot->GetExactDist(ARENA_CENTER) > JARAXXUS_SCAN_RADIUS - JARAXXUS_ARENA_REACH)
        return scan;

    scan.stampMs = now;
    scan.valid = true;
    scan.bosses.clear();
    scan.portals.clear();
    scan.volcanoes.clear();
    scan.mistresses.clear();
    scan.infernals.clear();
    scan.flames.clear();

    static ToCEntrySet const scanSet(JARAXXUS_SCAN_ENTRIES);
    std::vector<Creature*> creatures;
    GetCreatureListWithEntriesInGrid(bot, creatures, scanSet, JARAXXUS_SCAN_RADIUS);
    for (Creature* creature : creatures)
    {
        if (!creature || !creature->IsAlive())
            continue;

        switch (static_cast<ToCNpcs>(creature->GetEntry()))
        {
            case ToCNpcs::NPC_JARAXXUS:
                scan.bosses.push_back(creature->GetGUID());
                break;
            case ToCNpcs::NPC_NETHER_PORTAL:
                scan.portals.push_back(creature->GetGUID());
                break;
            case ToCNpcs::NPC_INFERNAL_VOLCANO:
                scan.volcanoes.push_back(creature->GetGUID());
                break;
            case ToCNpcs::NPC_MISTRESS_OF_PAIN:
                scan.mistresses.push_back(creature->GetGUID());
                break;
            case ToCNpcs::NPC_FEL_INFERNAL:
                scan.infernals.push_back(creature->GetGUID());
                break;
            case ToCNpcs::NPC_LEGION_FLAME:
                scan.flames.push_back(creature->GetPosition());
                break;
            default:
                break;
        }
    }

    for (std::vector<ObjectGuid>* guids :
         {&scan.bosses, &scan.portals, &scan.volcanoes, &scan.mistresses, &scan.infernals})
        std::sort(guids->begin(), guids->end());

    return scan;
}

JaraxxusScan const* ScanFor(Player* bot)
{
    JaraxxusState* state = StateFor(bot);
    return state ? &ScanOf(bot, *state) : nullptr;
}
}
