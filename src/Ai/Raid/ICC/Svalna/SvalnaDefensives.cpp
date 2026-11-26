/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaDefensives.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidTankDefensive.h"
#include "SvalnaState.h"

namespace IccSvalna
{
uint32 GetSsTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    SsState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    if (bot->GetHealthPct() >= SS_TANK_DEFENSIVE_PCT || !CaptainHits(bot, bot))
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsSsTankDefensiveHeld(PlayerbotAI* botAI)
{
    return LiveState(botAI) && botAI->GetBot()->GetHealthPct() >= SS_TANK_LAST_RESORT_PCT;
}
}
