/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionHeals.h"

#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"

namespace RsHalion
{
Player* GetHalionRealmHealTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!LiveState(botAI) || !IsDutyBot(bot) || !IsHealer(bot))
        return nullptr;

    Unit* pick = botAI->GetAiObjectContext()->GetValue<Unit*>("party member to heal")->Get();
    if (!pick || pick->InSamePhase(bot))
        return nullptr;

    Player* lowest = nullptr;
    for (Player* member : LivingIn(MembersOf(bot), RealmOf(bot)))
        if (member->GetHealthPct() < static_cast<float>(sPlayerbotAIConfig.AlmostFullHealth) &&
            (!lowest || member->GetHealthPct() < lowest->GetHealthPct()) &&
            bot->GetExactDist(member) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(member))
            lowest = member;

    return lowest;
}
}
