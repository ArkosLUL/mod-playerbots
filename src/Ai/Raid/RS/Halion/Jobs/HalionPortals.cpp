/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPortals.h"

#include <algorithm>

#include "GameObject.h"
#include "HalionCommon.h"
#include "HalionRoles.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Bearing;
using RsHalionPlan::Distance;
using RsHalionPlan::Polar;
using RsHalionPlan::Volley;

constexpr uint32 ADDS_FIRST_MS = 20000;
constexpr uint32 EMBERS_LEFT = 3;
constexpr uint32 RAID_AFTER_TANK_MS = 2000;
constexpr uint32 TANK_LATE_MS = 15000;
constexpr uint32 TANK_TRIES = 3;
constexpr uint32 PORTAL_RETRY_MS = 1000;
constexpr float PORTAL_SEARCH = 15.0f;
constexpr float PORTAL_STAND = 6.0f;
constexpr float ENTER_CALM = 4.0f;
constexpr float LEAVE_CALM = 1.2f;

constexpr Point NORTH{3191.04f, 533.27f};
constexpr Point SOUTH{3121.04f, 533.27f};
constexpr Point WEST{3156.04f, 568.27f};
constexpr Point EAST{3156.04f, 498.27f};

struct PortalRun
{
    uint32 entry = 0;
    Point at;
};

bool AddsKeepRaidOut(HalionState const& state, uint32 now)
{
    if (getMSTimeDiff(state.stageMs, now) >= ADDS_FIRST_MS)
        return false;

    uint32 embers = 0;
    for (auto const& [guid, sighting] : state.sightings)
    {
        if (sighting.entry == NPC_LIVING_INFERNO)
            return true;

        embers += sighting.entry == NPC_LIVING_EMBER ? 1 : 0;
    }

    return embers > EMBERS_LEFT;
}

Point Nearer(Point from, Point a, Point b) { return Distance(from, a) <= Distance(from, b) ? a : b; }

bool Calm(Volley const& volley, float seconds) { return volley.startsIn > seconds; }

bool MayEnter(HalionState const& state, Player* bot)
{
    if (state.stage == HalionStage::Both || state.entry == HalionEntry::Raid)
        return true;

    return state.entry == HalionEntry::Tank && DutyOf(state, bot) == Duty::TwilightTank;
}

bool PlanEnter(HalionState const& state, Player* bot, Volley const& volley, PortalRun& run)
{
    if (state.stage == HalionStage::Physical || HasCombustion(bot) || !MayEnter(state, bot))
        return false;

    Point const from = At(bot);
    if (state.stage == HalionStage::Both)
        run = {GO_HALION_PORTAL_ENTER, Nearer(from, NORTH, SOUTH)};
    else
        run = {GO_HALION_PORTAL_MIDDLE, state.physical.at};

    float const walk = std::max(Distance(from, run.at) - PORTAL_STAND, 0.0f) / RunSpeed(bot);
    return Calm(volley, walk + ENTER_CALM);
}

bool PlanLeave(HalionState const& state, Player* bot, Volley const& volley, PortalRun& run)
{
    if (state.stage != HalionStage::Both || HasConsumption(bot))
        return false;

    Point const from = At(bot);
    run = {GO_HALION_PORTAL_LEAVE, Nearer(from, WEST, EAST)};
    float const walk = std::max(Distance(from, run.at) - PORTAL_STAND, 0.0f) / RunSpeed(bot);
    return Calm(volley, walk + LEAVE_CALM);
}

bool PlanRun(PlayerbotAI* botAI, PortalRun& run)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot))
        return false;

    auto const side = state->side.find(bot->GetGUID());
    HalionRealm const realm = RealmOf(bot);
    if (side == state->side.end() || side->second == realm)
        return false;

    Volley const volley = VolleyOf(*state, getMSTime());
    return realm == HalionRealm::Physical ? PlanEnter(*state, bot, volley, run) : PlanLeave(*state, bot, volley, run);
}
}

void UpdateEntry(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    if (state.stage != HalionStage::Twilight)
    {
        state.entry = state.stage == HalionStage::Both ? HalionEntry::Raid : HalionEntry::Closed;
        return;
    }

    if (state.entry == HalionEntry::Closed && !AddsKeepRaidOut(state, now))
    {
        state.entry = HalionEntry::Tank;
        state.entryMs = now;
    }

    if (state.entry != HalionEntry::Tank)
        return;

    Player* tank = HolderOf(state, bot, Duty::TwilightTank);
    if (tank && RealmOf(tank) == HalionRealm::Twilight)
    {
        if (!state.tankInsideMs)
            state.tankInsideMs = now;

        if (getMSTimeDiff(state.tankInsideMs, now) >= RAID_AFTER_TANK_MS)
            state.entry = HalionEntry::Raid;
        return;
    }

    if (getMSTimeDiff(state.entryMs, now) < TANK_LATE_MS)
        return;

    state.entryMs = now;
    if (++state.entryTries >= TANK_TRIES || !PassTwilightJob(state, bot, members))
        state.entry = HalionEntry::Raid;
}

bool GetHalionPortalWalk(PlayerbotAI* botAI, Position& spot)
{
    PortalRun run;
    if (!PlanRun(botAI, run))
        return false;

    Point const from = At(botAI->GetBot());
    float const out = std::min(Distance(run.at, from), PORTAL_STAND);
    spot = Spot(Polar(run.at, Bearing(run.at, from), out));
    return true;
}

GameObject* GetHalionPortal(PlayerbotAI* botAI)
{
    PortalRun run;
    if (!PlanRun(botAI, run))
        return nullptr;

    Player* bot = botAI->GetBot();
    HalionMine const* mine = MineOf(bot);
    if (mine && mine->portalUseMs && getMSTimeDiff(mine->portalUseMs, getMSTime()) < PORTAL_RETRY_MS)
        return nullptr;

    GameObject* portal = bot->FindNearestGameObject(run.entry, PORTAL_SEARCH);
    return portal && portal->IsWithinDistInMap(bot, portal->GetInteractionDistance()) ? portal : nullptr;
}
}
