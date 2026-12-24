/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashCommon.h"

#include <limits>

#include "Playerbots.h"
#include "RSData.h"
#include "RSShared.h"

namespace RsTrash
{
bool RsTrashIsCommander(uint32 entry)
{
    return entry == NPC_CHARSCALE_COMMANDER || entry == NPC_CHARSCALE_COMMANDER_H;
}

bool RsTrashIsInvoker(uint32 entry)
{
    return entry == NPC_CHARSCALE_INVOKER || entry == NPC_CHARSCALE_INVOKER_H;
}

bool RsTrashIsCharscale(uint32 entry)
{
    switch (entry)
    {
        case NPC_CHARSCALE_INVOKER:
        case NPC_CHARSCALE_INVOKER_H:
        case NPC_CHARSCALE_ASSAULTER:
        case NPC_CHARSCALE_ASSAULTER_H:
        case NPC_CHARSCALE_ELITE:
        case NPC_CHARSCALE_ELITE_H:
        case NPC_CHARSCALE_COMMANDER:
        case NPC_CHARSCALE_COMMANDER_H:
            return true;
        default:
            return false;
    }
}

bool RsTrashIsTrashEntry(uint32 entry)
{
    return RsTrashIsCharscale(entry) || entry == NPC_ONYX_FLAMECALLER;
}

int RsTrashPriorityRank(uint32 entry)
{
    switch (entry)
    {
        case NPC_CHARSCALE_COMMANDER:
        case NPC_CHARSCALE_COMMANDER_H:
            return 0;
        case NPC_CHARSCALE_INVOKER:
        case NPC_CHARSCALE_INVOKER_H:
            return 1;
        case NPC_ONYX_FLAMECALLER:
            return 2;
        case NPC_CHARSCALE_ASSAULTER:
        case NPC_CHARSCALE_ASSAULTER_H:
        case NPC_CHARSCALE_ELITE:
        case NPC_CHARSCALE_ELITE_H:
            return 3;
        default:
            return std::numeric_limits<int>::max();
    }
}

void RsTrashCollect(PlayerbotAI* botAI, std::vector<Unit*>& out)
{
    RsCollectTargets(botAI, out, [](Unit* unit) { return RsTrashIsTrashEntry(unit->GetEntry()); });
}

bool RsTrashActive(PlayerbotAI* botAI, Player* bot)
{
    if (!bot || !bot->IsInCombat())
        return false;

    return RsFindTarget(botAI, [bot](Unit* unit)
    {
        return RsTrashIsCharscale(unit->GetEntry()) && bot->GetExactDist2d(unit) <= RS_TRASH_DETECT_RANGE;
    }) != nullptr;
}
}
