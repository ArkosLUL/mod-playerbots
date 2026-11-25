/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "UldHodirState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "UldData.h"
#include "UldHodirCommon.h"
#include "UldHodirStateWrite.h"
#include "UldHodirStorm.h"
#include "UldHodirTanks.h"
#include "UldHodirTargets.h"

namespace UldHodir
{
void TickHodirEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID || !bot->GetInstanceId() || !GetHodir(botAI))
        return;

    HodirState& state = hodirStates.For(bot->GetInstanceId());
    LatchHodirStormReceivers(state, bot);
    if (!PlayerbotAI::IsTank(bot))
        SeedHodirStormRally(state, bot, bot);

    if (!IsHodirEngaged(botAI))
        return;

    if (PlayerbotAI::IsMainTank(bot) || PlayerbotAI::IsAssistTankOfIndex(bot, 0, true))
        UpdateHodirHold(state, botAI, bot);

    if (!PlayerbotAI::IsHeal(bot) && !PlayerbotAI::IsTank(bot))
        RankHodirBreakers(state, botAI, bot);
}
}
