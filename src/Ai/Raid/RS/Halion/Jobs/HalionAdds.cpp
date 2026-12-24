/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionAdds.h"

#include "Group.h"
#include "HalionCommon.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RSShared.h"

namespace RsHalion
{
namespace
{
bool RsHalionIsAdd(Unit* unit)
{
    return unit->GetEntry() == NPC_LIVING_INFERNO || unit->GetEntry() == NPC_LIVING_EMBER;
}

Player* RsHalionAddTank(PlayerbotAI* botAI)
{
    Group* group = botAI->GetBot()->GetGroup();
    if (!group)
        return nullptr;

    return RsHalionPickTank(group, [](Player* member) { return !RsHalionInTwilight(member); });
}
}

void RsHalionCollectAdds(PlayerbotAI* botAI, std::vector<Unit*>& adds)
{
    RsCollectTargets(botAI, adds, RsHalionIsAdd);
}

bool RsHalionAnyAddAlive(PlayerbotAI* botAI)
{
    return RsFindTarget(botAI, RsHalionIsAdd) != nullptr;
}

bool RsHalionTanksAdds(PlayerbotAI* botAI, Player* bot)
{
    return RsHalionAnyAddAlive(botAI) && RsHalionAddTank(botAI) == bot;
}

bool RsHalionAssistTankAsMelee(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!PlayerbotAI::IsTank(bot))
        return false;

    if (!RsHalionAnyPhysicalBoss(botAI))
        return false;

    if (RsHalionBossTank(botAI) == bot)
        return false;

    return !RsHalionTanksAdds(botAI, bot);
}
}
