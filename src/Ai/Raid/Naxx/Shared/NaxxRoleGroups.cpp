/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxRoleGroups.h"

#include <algorithm>
#include <iterator>

#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"

NaxxRoleGroups NaxxGetRoleGroups(PlayerbotAI* /*botAI*/, Player* bot)
{
    NaxxRoleGroups result;
    Group* group = bot ? bot->GetGroup() : nullptr;
    if (!group)
    {
        return result;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        // Dead members keep their slot: dropping them would renumber everyone else mid-fight.
        if (!member || PlayerbotAI::IsTank(member))
        {
            continue;
        }
        if (PlayerbotAI::IsHeal(member))
        {
            result.healers.push_back(member);
        }
        else if (PlayerbotAI::IsRanged(member))
        {
            result.rangedDps.push_back(member);
        }
        else
        {
            result.meleeDps.push_back(member);
        }
    }
    return result;
}

std::pair<size_t, size_t> NaxxGetSlotIndexAndCount(PlayerbotAI* /*botAI*/, Player* bot,
                                                   NaxxRoleGroups const& groups)
{
    std::vector<Player*> const& slots =
        PlayerbotAI::IsHeal(bot) ? groups.healers : (PlayerbotAI::IsRanged(bot) ? groups.rangedDps : groups.meleeDps);

    auto it = std::find(slots.begin(), slots.end(), bot);
    if (it == slots.end())
    {
        return {0, 1};
    }
    return {static_cast<size_t>(std::distance(slots.begin(), it)), slots.size()};
}
