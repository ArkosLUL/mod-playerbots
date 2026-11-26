/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HodirState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "UldData.h"
#include "HodirCommon.h"
#include "HodirStateWrite.h"
#include "HodirStorm.h"
#include "HodirTanks.h"
#include "HodirTargets.h"

namespace UldHodir
{
void TickHodirEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID || !bot->GetInstanceId() || !GetHodir(botAI))
        return;

    bool const engaged = IsHodirEngaged(botAI);
    HodirState const* last = engaged ? nullptr : hodirStates.Find(bot->GetInstanceId());
    if (last && last->engagedSeen)
        hodirStates.Reset(bot->GetInstanceId());

    HodirState& state = hodirStates.For(bot->GetInstanceId());
    LatchHodirStormReceivers(state, bot);
    if (!PlayerbotAI::IsTank(bot))
        SeedHodirStormRally(state, bot, bot);

    if (!engaged)
        return;

    state.engagedSeen = true;

    if (PlayerbotAI::IsMainTank(bot) || PlayerbotAI::IsAssistTankOfIndex(bot, 0, true))
        UpdateHodirHold(state, botAI, bot);

    if (!PlayerbotAI::IsHeal(bot) && !PlayerbotAI::IsTank(bot))
        RankHodirBreakers(state, botAI, bot);
}
}
