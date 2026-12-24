/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "EoEActions_SpeedKill.h"
#include "EoEData.h"
#include "EoEEncounter_Malygos.h"
#include "EoEEncounter_SpeedKill.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"

namespace
{
void NoteCooldown(Player* bot, char const* name)
{
    if (RaidObs::Active())
        RaidObs::Note(bot, "malygos.sk.cd", name);
}
}

bool MalygosSpeedKillBurstAction::Execute(Event /*event*/)
{
    if (char const* lust = GetMalygosSpeedKillLust(botAI))
    {
        if (botAI->CastSpell(lust, bot))
            NoteCooldown(bot, lust);
    }

    if (!MalygosSpeedKillBurstOpen(botAI))
        return false;

    uint32 const now = getMSTime();
    bool const onMalygos = AI_VALUE(Unit*, "current target") == GetMalygos(bot);
    for (MalygosBurstCooldown const& cooldown : MalygosBurstCooldowns(bot))
    {
        if (cooldown.needsMalygos && !onMalygos)
            continue;

        uint32& tried = _triedMs[cooldown.name];
        if (tried && getMSTimeDiff(tried, now) < SPEED_KILL_BURST_RETRY_MS)
            continue;

        tried = now;
        if (botAI->DoSpecificAction(cooldown.name, Event(), true))
            NoteCooldown(bot, cooldown.name);
    }
    return false;
}
