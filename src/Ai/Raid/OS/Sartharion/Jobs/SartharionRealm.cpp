/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionRealm.h"

#include "Group.h"
#include "GroupReference.h"
#include "OSShared.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SartharionState.h"
#include "SartharionTsunami.h"
#include "SartharionWindows.h"

#include <algorithm>
#include <vector>

namespace OsSartharion
{
bool TwilightRealmWorthEntering(Player* bot)
{
    return bot && (SartharionDamageImmune(bot) || bot->HasAura(SpellId::TwilightTormentSartharion) ||
                   bot->HasAura(SpellId::TwilightTormentVesperon));
}

bool PortalSquadMember(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->portalSquad.count(bot->GetGUID()) != 0;
}

bool TwilightAddsAlive(Player* bot)
{
    return FindUnitByEntries(bot, TWILIGHT_ADD_ENTRIES, ROOM_SEARCH_RADIUS) != nullptr;
}

bool TwilightRealmWaveWait(Player* bot)
{
    if (!bot || bot->GetMapId() != OS_MAP_ID || !HasTwilightShift(bot))
        return false;

    return !TwilightAddsAlive(bot) && ClassifyTsunamiWave(bot) != TsunamiWave::None;
}

void ElectPortalSquad(SartharionEncounterState& state, Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return;

    std::vector<Player*> healers;
    std::vector<Player*> dps;
    Player* secondOffTank = nullptr;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || member->GetMapId() != OS_MAP_ID || !IsOsDutyBot(member))
            continue;

        if (PlayerbotAI::IsAssistTankOfIndex(member, 1, true))
        {
            secondOffTank = member;
            continue;
        }

        if (PlayerbotAI::IsTank(member))
            continue;

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else
            dps.push_back(member);
    }

    auto byGuid = [](Player const* lhs, Player const* rhs) { return lhs->GetGUID() < rhs->GetGUID(); };
    std::sort(healers.begin(), healers.end(), byGuid);
    std::sort(dps.begin(), dps.end(), byGuid);

    for (size_t i = 0; i < healers.size() && i < PORTAL_SQUAD_HEALERS; ++i)
        state.portalSquad.insert(healers[i]->GetGUID());

    for (Player const* member : dps)
        state.portalSquad.insert(member->GetGUID());

    if (secondOffTank)
        state.portalSquad.insert(secondOffTank->GetGUID());

    state.portalSquadElected = true;
}
}
