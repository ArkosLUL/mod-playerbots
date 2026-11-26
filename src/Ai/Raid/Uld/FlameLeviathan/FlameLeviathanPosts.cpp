/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FlameLeviathanPosts.h"

#include <algorithm>
#include <iterator>

#include "FlameLeviathanState.h"
#include "FlameLeviathanVents.h"
#include "Group.h"
#include "Player.h"
#include "UldScripts.h"
#include "Unit.h"

namespace UldFlameLeviathan
{
static int32 FlameLeviathanSiegeRank(Player* bot)
{
    if (!bot || !FlameLeviathanIsDriver(bot))
        return -1;

    Unit* base = bot->GetVehicleBase();
    if (!base || base->GetEntry() != NPC_SALVAGED_SIEGE_ENGINE)
        return -1;

    FlameLeviathanState& state = FlameLeviathanStateFor(bot);
    ObjectGuid const myGuid = base->GetGUID();

    if (state.siegeOrder.empty())
    {
        if (Group* group = bot->GetGroup())
        {
            for (GroupReference* gref = group->GetFirstMember(); gref; gref = gref->next())
            {
                Player* member = gref->GetSource();
                if (!member || !FlameLeviathanIsDriver(member))
                    continue;

                Unit* memberBase = member->GetVehicleBase();
                if (!memberBase || memberBase->GetEntry() != NPC_SALVAGED_SIEGE_ENGINE)
                    continue;

                state.siegeOrder.push_back(memberBase->GetGUID());
            }
        }

        std::sort(state.siegeOrder.begin(), state.siegeOrder.end());
    }

    auto const it = std::find(state.siegeOrder.begin(), state.siegeOrder.end(), myGuid);
    if (it == state.siegeOrder.end())
    {
        state.siegeOrder.push_back(myGuid);
        return static_cast<int32>(state.siegeOrder.size()) - 1;
    }

    return static_cast<int32>(std::distance(state.siegeOrder.begin(), it));
}

int8 FlameLeviathanCornerPost(PlayerbotAI* botAI, Player* bot)
{
    Unit* boss = FlameLeviathanBoss(botAI);
    if (!bot || !boss || !boss->HasAura(SPELL_FL_TOWER_OF_LIFE))
        return -1;

    if (FlameLeviathanIsPursued(bot) || !FlameLeviathanCrewUsable(bot))
        return -1;

    if (FlameLeviathanIsVentReserve(bot))
        return -1;

    int32 rank = FlameLeviathanSiegeRank(bot);
    if (rank < 0)
        return -1;

    if (rank == 0)
    {
        FlameLeviathanState const& state = FlameLeviathanStateFor(bot);
        auto const it = std::find(state.siegeOrder.begin(), state.siegeOrder.end(), state.ventReserve.Get());
        if (it == state.siegeOrder.end())
            return -1;

        rank = static_cast<int32>(std::distance(state.siegeOrder.begin(), it));
    }

    if (rank <= 0 || rank > static_cast<int32>(ULDUAR_FL_ARENA_CORNERS.size()))
        return -1;

    return static_cast<int8>(rank - 1);
}

int8 FlameLeviathanHullCornerPost(PlayerbotAI* botAI, Player* bot, Unit* hull)
{
    Group* group = bot ? bot->GetGroup() : nullptr;
    if (!group || !hull)
        return -1;

    for (GroupReference* gref = group->GetFirstMember(); gref; gref = gref->next())
    {
        Player* member = gref->GetSource();
        if (member && member->GetVehicleBase() == hull && FlameLeviathanIsDriver(member))
            return FlameLeviathanCornerPost(botAI, member);
    }

    return -1;
}
}
