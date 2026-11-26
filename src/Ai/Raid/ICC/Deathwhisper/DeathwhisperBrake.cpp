/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperBrake.h"

#include <algorithm>

#include "RaidCombatHelpers.h"

namespace IccDeathwhisper
{
void UpdateBrake(Player* bot, Creature* boss, LdwState& state)
{
    bool hold = false;
    if (IsDutyBot(bot) && IsRaidDpsBot(bot) && !boss->HasAura(SPELL_LDW_MANA_BARRIER))
    {
        float top = 0.0f;
        for (Player* member : MembersOnMap(bot))
            if (member != bot && IsTankPlayer(member))
                top = std::max(top, boss->GetThreatMgr().GetThreat(member));

        float const own = boss->GetThreatMgr().GetThreat(bot);
        float const share = state.braked.count(bot->GetGUID()) ? LDW_THREAT_RELEASE : LDW_THREAT_CAP;
        hold = top > 0.0f && own > 0.0f && own >= share * top;
    }

    if (hold)
        state.braked.insert(bot->GetGUID());
    else
        state.braked.erase(bot->GetGUID());
}

bool LdwThreatBraked(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState* state = sLdwState.Find(bot->GetInstanceId());
    return state && state->braked.count(bot->GetGUID());
}
}
