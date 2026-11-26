/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaGauntletDefensives.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidTankDefensive.h"
#include "SvalnaGauntletCommon.h"

namespace IccSvalna
{
uint32 GetSsGauntletTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    GauntletState const* st = LiveGauntlet(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    std::vector<Creature*> const adds = EngagedAdds(*st, bot);
    bool const hit = std::any_of(adds.begin(), adds.end(), [bot](Creature* add) { return add->GetVictim() == bot; });
    if (bot->GetHealthPct() >= SS_TANK_DEFENSIVE_PCT || !hit)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsSsGauntletTankDefensiveHeld(PlayerbotAI* botAI)
{
    return LiveGauntlet(botAI) && botAI->GetBot()->GetHealthPct() >= SS_TANK_LAST_RESORT_PCT;
}
}
