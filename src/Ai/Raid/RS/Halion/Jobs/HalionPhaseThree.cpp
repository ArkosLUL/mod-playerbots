/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPhaseThree.h"

#include <algorithm>

#include "GameObject.h"
#include "Group.h"
#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionState.h"
#include "HalionTwilight.h"
#include "ObjectAccessor.h"
#include "Playerbots.h"
#include "RSData.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
constexpr uint8 RS_HALION_CORP_BALANCED = 5;
constexpr uint8 RS_HALION_CORP_STOP_AT = 4;
constexpr uint8 RS_HALION_CORP_STOP_ALL_AT = 2;
constexpr uint32 RS_HALION_PORTAL_ADD_CLEAR_MS = 5000;
constexpr float RS_HALION_PORTAL_FINISH_DIST = 15.0f;
constexpr uint32 RS_HALION_PORTAL_COMMIT_MARGIN_MS = 1200;

bool RsHalionOwnCorpIndex(PlayerbotAI* botAI, Player* bot, uint8& outIndex)
{
    if (!RsHalionIsPhase3(botAI))
        return false;

    HalionState const* state = StateOf(bot);
    if (!state)
        return false;

    HalionCorporeality const& corp = state->corporeality;
    bool const inTwilight = RsHalionInTwilight(bot);
    uint32 const ownStamp = inTwilight ? corp.twilightStamp : corp.physicalStamp;
    if (ownStamp == 0 || getMSTimeDiff(ownStamp, getMSTime()) > RS_HALION_CORP_FRESH_MS)
        return false;

    outIndex = inTwilight ? corp.twilightIndex : corp.physicalIndex;
    return true;
}
}

bool RsHalionRealmThrottled(PlayerbotAI* botAI, Player* bot)
{
    uint8 ownIndex = RS_HALION_CORP_BALANCED;
    if (!RsHalionOwnCorpIndex(botAI, bot, ownIndex))
        return false;

    return ownIndex <= RS_HALION_CORP_STOP_AT;
}

bool RsHalionLeadingTooMuch(PlayerbotAI* botAI, Player* bot)
{
    uint8 ownIndex = RS_HALION_CORP_BALANCED;
    if (!RsHalionOwnCorpIndex(botAI, bot, ownIndex))
        return false;

    return ownIndex <= RS_HALION_CORP_STOP_ALL_AT;
}

bool RsHalionInThrottledHalf(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return true;

    uint32 const instanceId = bot->GetInstanceId();
    bool const inTwilight = RsHalionInTwilight(bot);
    ObjectGuid const selfGuid = bot->GetGUID();

    uint32 total = 0;
    uint32 rank = 0;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || member->GetInstanceId() != instanceId)
            continue;
        if (!GET_PLAYERBOT_AI(member))
            continue;
        if (PlayerbotAI::IsTank(member) || PlayerbotAI::IsHeal(member))
            continue;
        if (RsHalionInTwilight(member) != inTwilight)
            continue;

        ++total;
        if (member->GetGUID() < selfGuid)
            ++rank;
    }

    return rank < total / 2;
}

bool RsHalionP3TwilightAssigned(Player* bot)
{
    if (PlayerbotAI::IsMainTank(bot))
        return false;
    if (PlayerbotAI::IsTank(bot))
        return true;

    HalionState const* state = StateOf(bot);
    if (!state)
        return false;

    auto it = state->side.find(bot->GetGUID());
    return it != state->side.end() && it->second == HalionRealm::Twilight;
}

GameObject* RsHalionFindPortal(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    constexpr float SEARCH_RANGE = 200.0f;

    if (RsHalionInTwilight(bot))
        return bot->FindNearestGameObject(GO_HALION_PORTAL_4, SEARCH_RANGE, true);

    if (GameObject* go = bot->FindNearestGameObject(GO_HALION_PORTAL_1, SEARCH_RANGE, true))
        return go;
    if (GameObject* go = bot->FindNearestGameObject(GO_HALION_PORTAL_2, SEARCH_RANGE, true))
        return go;
    if (GameObject* go = bot->FindNearestGameObject(GO_HALION_PORTAL_3, SEARCH_RANGE, true))
        return go;
    return bot->FindNearestGameObject(GO_HALION_PORTAL_4, SEARCH_RANGE, true);
}

GameObject* RsHalionPortalTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    HalionMine* mine = Mine(bot);
    if (!mine)
        return RsHalionFindPortal(botAI);

    if (!mine->portalTarget.IsEmpty())
        if (GameObject* portal = ObjectAccessor::GetGameObject(*bot, mine->portalTarget))
            return portal;

    GameObject* portal = RsHalionFindPortal(botAI);
    mine->portalTarget = portal ? portal->GetGUID() : ObjectGuid::Empty;
    return portal;
}

bool RsHalionDropPortalTarget(Player* bot)
{
    HalionMine* mine = Mine(bot);
    if (!mine || mine->portalTarget.IsEmpty())
        return false;

    mine->portalTarget.Clear();
    return true;
}

bool RsHalionPortalSeenLongEnough(Player* bot)
{
    HalionMine* mine = Mine(bot);
    if (!mine)
        return false;

    if (!mine->portalSeenMs)
        mine->portalSeenMs = getMSTime();

    return GetMSTimeDiffToNow(mine->portalSeenMs) >= 1000;
}

bool RsHalionPortalHoldApplies(HalionState const& state)
{
    return state.bossHealth.stamp != 0 && GetMSTimeDiffToNow(state.bossHealth.stamp) <= RS_HALION_CORP_FRESH_MS &&
           state.bossHealth.pct >= 65;
}

bool RsHalionPortalHeldForAdds(PlayerbotAI* botAI)
{
    if (!RsHalionFindPortal(botAI))
        return false;

    HalionState const* state = StateOf(botAI->GetBot());
    if (!state || !RsHalionPortalHoldApplies(*state))
        return false;

    if (RsHalionAnyAddAlive(botAI))
        return true;

    PortalAddGate const& gate = state->portalAddGate;
    if (gate.armTime == 0)
        return true;

    uint32 const now = getMSTime();
    uint32 const since = std::max(gate.armTime, gate.lastAddAliveTime);
    return getMSTimeDiff(since, now) < RS_HALION_PORTAL_ADD_CLEAR_MS;
}

uint32 RsHalionPortalAddHoldRemainingMs(PlayerbotAI* botAI)
{
    if (RsHalionAnyAddAlive(botAI))
        return RS_HALION_PORTAL_ADD_CLEAR_MS;

    HalionState const* state = StateOf(botAI->GetBot());
    if (!state || state->portalAddGate.armTime == 0)
        return RS_HALION_PORTAL_ADD_CLEAR_MS;

    PortalAddGate const& gate = state->portalAddGate;
    uint32 const since = std::max(gate.armTime, gate.lastAddAliveTime);
    uint32 const elapsed = getMSTimeDiff(since, getMSTime());
    return elapsed >= RS_HALION_PORTAL_ADD_CLEAR_MS ? 0 : RS_HALION_PORTAL_ADD_CLEAR_MS - elapsed;
}

bool RsHalionEnteringTwilight(PlayerbotAI* botAI, Player* bot)
{
    if (PlayerbotAI::IsMainTank(bot) || RsHalionInTwilight(bot))
        return false;

    Unit* physBoss = RsHalionAnyPhysicalBoss(botAI);
    bool const phase3 = physBoss != nullptr && !physBoss->HealthAbovePct(50);
    if (phase3 && !RsHalionP3TwilightAssigned(bot))
        return false;

    if (RsHalionPortalHeldForAdds(botAI))
        return false;

    if (RsHalionCutterShouldMove(bot))
        return false;

    return RsHalionFindPortal(botAI) != nullptr;
}

Player* RsHalionFirstCrosser(PlayerbotAI* botAI)
{
    Group* group = botAI->GetBot()->GetGroup();
    if (!group)
    {
        Player* bot = botAI->GetBot();
        return (PlayerbotAI::IsTank(bot) && bot->IsAlive() && !PlayerbotAI::IsMainTank(bot)) ? bot : nullptr;
    }

    return RsHalionPickTank(group, [](Player* member) { return !PlayerbotAI::IsMainTank(member); });
}

bool RsHalionPortalCommit(PlayerbotAI* botAI, Player* bot)
{
    if (!RsHalionInTwilight(bot))
        return false;

    Unit* twilightBoss = RsHalionTwilightBoss(botAI);
    if (!twilightBoss || twilightBoss->HealthAbovePct(50))
        return false;
    if (RsHalionP3TwilightAssigned(bot))
        return false;
    if (RsHalionHasConsumption(bot))
        return false;

    GameObject* portal = RsHalionFindPortal(botAI);
    if (!portal)
        return false;

    float const dist = bot->GetExactDist2d(portal->GetPositionX(), portal->GetPositionY());
    if (dist <= RS_HALION_PORTAL_FINISH_DIST)
        return true;

    if (RsHalionCutterActive(bot))
        return false;

    float speed = bot->GetSpeed(MOVE_RUN);
    if (speed < 1.0f)
        speed = 7.0f;
    uint32 const reachMs = static_cast<uint32>((dist / speed) * IN_MILLISECONDS);
    return reachMs + RS_HALION_PORTAL_COMMIT_MARGIN_MS <= RsHalionCutterMsUntilShoot(bot);
}
}
