/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperBrake.h"

#include <algorithm>
#include <limits>

#include "RaidCombatHelpers.h"
#include "ThreatManager.h"

namespace IccDeathwhisper
{
namespace
{
bool AreaCappedOn(Player* bot, Unit* add)
{
    if (!LdwHitsHard(add) || !HeldByTank(add))
        return false;

    Unit* holder = add->GetVictim();
    if (holder == bot)
        return false;

    float const held = add->GetThreatMgr().GetThreat(holder);
    float const own = add->GetThreatMgr().GetThreat(bot);
    float const cap = add->IsWithinMeleeRange(bot) ? LDW_AREA_CAP_MELEE : LDW_AREA_CAP_RANGED;
    return held > 0.0f && own > 0.0f && own >= cap * held;
}
}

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
    LdwState const* state = LiveState(botAI);
    return state && state->braked.count(bot->GetGUID());
}

bool LdwPushHeld(PlayerbotAI* botAI)
{
    LdwState const* state = LiveState(botAI);
    return state && state->push.Get();
}

bool LdwDominateDue(PlayerbotAI* botAI)
{
    LdwState const* state = LiveState(botAI);
    return state && state->dominateDue.Get();
}

bool LdwCappedOnAdd(Player* bot, Unit* add, bool onIt)
{
    if (!LdwHitsHard(add) || !HeldByTank(add))
        return false;

    Unit* holder = add->GetVictim();
    if (holder == bot)
        return false;

    float const held = add->GetThreatMgr().GetThreat(holder);
    float const own = add->GetThreatMgr().GetThreat(bot);
    return held > 0.0f && own > 0.0f && own >= (onIt ? LDW_THREAT_CAP : LDW_THREAT_RELEASE) * held;
}

bool LdwCappedAddNear(PlayerbotAI* botAI, Unit* target)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state || !IsRaidDpsBot(bot))
        return false;

    for (ObjectGuid const& guid : state->adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!add || !add->IsAlive())
            continue;

        bool const inReach = bot->GetExactDist2d(add) <= LDW_BRAKE_AREA_REACH ||
                             (target && target->GetExactDist2d(add) <= LDW_BRAKE_AREA_REACH);
        if (inReach && AreaCappedOn(bot, add))
            return true;
    }

    return false;
}

float LdwPullShare(Unit* add, Player* tank)
{
    if (!LdwHitsHard(add))
        return 0.0f;

    ThreatManager& threat = add->GetThreatMgr();
    float top = 0.0f;
    for (ThreatReference const* ref : threat.GetUnsortedThreatList())
    {
        Unit* rival = ref->GetVictim();
        Player* player = rival ? rival->ToPlayer() : nullptr;
        if (!rival || rival == tank || !ref->IsAvailable() || (player && IsTankPlayer(player)))
            continue;

        top = std::max(top, ref->GetThreat());
    }

    float const own = threat.GetThreat(tank);
    if (own > 0.0f)
        return top / own;

    return top > 0.0f ? std::numeric_limits<float>::max() : 0.0f;
}
}
