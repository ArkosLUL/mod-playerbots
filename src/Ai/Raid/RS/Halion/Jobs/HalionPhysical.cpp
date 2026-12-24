/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPhysical.h"

#include "Group.h"
#include "HalionCommon.h"
#include "HalionState.h"
#include "Playerbots.h"
#include "RSData.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
uint32 MeteorCount(Player* bot)
{
    HalionState const* state = StateOf(bot);
    return state ? state->meteors.count : 0;
}
}

Unit* RsHalionPhase1Boss(PlayerbotAI* botAI)
{
    Unit* boss = botAI->GetAiObjectContext()->GetValue<Unit*>("find target", "halion")->Get();
    if (!boss || !boss->IsAlive() || boss->GetEntry() != NPC_HALION)
        return nullptr;

    if (!boss->HealthAbovePct(75))
        return nullptr;

    if (boss->GetDisplayId() != boss->GetNativeDisplayId())
        return nullptr;

    return boss;
}

bool RsHalionHasCombustion(Unit* u)
{
    return u && (u->HasAura(SPELL_FIERY_COMBUSTION) || u->HasAura(SPELL_MARK_OF_COMBUSTION));
}

Position const& RsHalionCombustionSpot(Player* bot)
{
    return (MeteorCount(bot) % 2u) == 0u ? RS_HALION_COMBUSTION_SPOT_A : RS_HALION_COMBUSTION_SPOT_B;
}

bool RsHalionCombustionAtSpot(Unit* u)
{
    if (!u)
        return false;

    Player* p = u->ToPlayer();
    if (!p)
        return false;

    Position const& spot = RsHalionCombustionSpot(p);
    return p->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) <= RS_HALION_COMBUSTION_REACH;
}

bool RsHalionCombustionPlayerSafe(Player* p)
{
    if (!p)
        return false;

    return p->GetExactDist2d(RS_HALION_CENTER_POSITION.GetPositionX(),
                             RS_HALION_CENTER_POSITION.GetPositionY()) >=
           RS_HALION_COMBUSTION_PLAYER_SAFE_DIST;
}

bool RsHalionCombustionNotClear(Player* bot)
{
    Group* group = bot ? bot->GetGroup() : nullptr;
    if (!group)
        return false;

    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (member && member->IsAlive() && RsHalionHasCombustion(member) && !RsHalionCombustionAtSpot(member))
            return true;
    }
    return false;
}

bool RsHalionIsCombustionDispeller(PlayerbotAI* botAI)
{
    return PlayerbotAI::IsHeal(botAI->GetBot()) && RsHalionCombustionNotClear(botAI->GetBot());
}

Position const& RsHalionMeteorSpot(Player* bot)
{
    return (MeteorCount(bot) % 2u) == 0u ? RS_HALION_METEOR_SPOT_A : RS_HALION_METEOR_SPOT_B;
}

bool RsHalionTankMeteorCommitted(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    HalionState const* state = StateOf(bot);
    HalionMine* mine = Mine(bot);
    if (!state || !mine)
        return false;

    bool& committed = mine->meteorCommitted;

    if (RsHalionBossTank(botAI) != bot)
    {
        committed = false;
        return false;
    }

    uint32 const homeTime = state->meteors.tankMeteorTime;
    uint32 const returnTime = state->meteors.tankReturnTime;

    bool const homeRecent = homeTime != 0 && GetMSTimeDiffToNow(homeTime) <= RS_HALION_METEOR_RECENT_MS;
    bool const returnRecent = returnTime != 0 && GetMSTimeDiffToNow(returnTime) <= RS_HALION_METEOR_RECENT_MS;

    if (returnRecent && returnTime >= homeTime)
    {
        committed = false;
        return false;
    }

    if (homeRecent)
        committed = true;

    return committed;
}

bool RsHalionMeteorShouldRally(Player* bot)
{
    HalionMine* mine = Mine(bot);
    if (!mine)
        return false;

    bool& committed = mine->rallyCommitted;

    if (RsHalionInTwilight(bot))
    {
        committed = false;
        return false;
    }

    float const dist = bot->GetExactDist2d(RsHalionMeteorSpot(bot));

    if (dist <= RS_HALION_METEOR_REACH)
    {
        committed = false;
        return false;
    }

    if (dist > RS_HALION_METEOR_LEASH)
        committed = true;

    return committed;
}

bool RsHalionCombustionReturning(Player* bot)
{
    HalionMine* mine = Mine(bot);
    if (!mine)
        return false;

    bool& returning = mine->combustionReturning;

    if (RsHalionHasCombustion(bot))
    {
        returning = true;
        return false;
    }

    if (!returning)
        return false;

    Position const& spot = RsHalionMeteorSpot(bot);
    if (bot->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) <= RS_HALION_METEOR_REACH)
    {
        returning = false;
        return false;
    }

    return true;
}

bool RsHalionStandsAtSpotA(Player* bot)
{
    float const dA = bot->GetExactDist2d(RS_HALION_METEOR_SPOT_A.GetPositionX(), RS_HALION_METEOR_SPOT_A.GetPositionY());
    float const dB = bot->GetExactDist2d(RS_HALION_METEOR_SPOT_B.GetPositionX(), RS_HALION_METEOR_SPOT_B.GetPositionY());

    HalionMine* mine = Mine(bot);
    if (!mine)
        return dA <= dB;

    bool usesA = mine->meteorSide == MeteorSide::None ? dA <= dB : mine->meteorSide == MeteorSide::A;
    if (usesA && dB + 8.0f < dA)
        usesA = false;
    else if (!usesA && dA + 8.0f < dB)
        usesA = true;

    mine->meteorSide = usesA ? MeteorSide::A : MeteorSide::B;
    return usesA;
}
}
