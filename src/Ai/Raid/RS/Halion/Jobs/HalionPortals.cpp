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
#include "HalionTanks.h"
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
constexpr uint32 HEALERS_AFTER_TANK_MS = 1000;
constexpr uint32 RAID_AFTER_TANK_MS = 2000;
constexpr uint32 TANK_LATE_MS = 15000;
constexpr uint32 TANK_TRIES = 3;
constexpr uint32 PORTAL_RETRY_MS = 1000;
constexpr float PORTAL_SEARCH = 15.0f;
constexpr float PORTAL_STAND = 6.0f;
constexpr float ENTER_CALM = 4.0f;
constexpr float LEAVE_CALM = 1.2f;
constexpr float ALL_ENTER_CALM = 9.5f;
constexpr uint32 ENTRY_LATEST_MS = 35000;
constexpr uint32 RAID_LATEST_MS = 4500;
constexpr float DRAGON_AT_HOME = 5.0f;
constexpr uint32 EXTERNAL_WAIT_MS = 1500;
constexpr float MELEE_REACH = 20.0f;
constexpr float RANGED_REACH = 45.0f;

constexpr Point NORTH{3191.04f, 533.27f};
constexpr Point SOUTH{3121.04f, 533.27f};
constexpr Point WEST{3156.04f, 568.27f};
constexpr Point EAST{3156.04f, 498.27f};

struct PortalRun
{
    uint32 entry = 0;
    Point at;
};

bool AddsLeft(HalionState const& state)
{
    uint32 embers = 0;
    for (auto const& [guid, sighting] : state.sightings)
    {
        if (sighting.entry == NPC_LIVING_INFERNO)
            return true;

        embers += sighting.entry == NPC_LIVING_EMBER ? 1 : 0;
    }

    return embers > EMBERS_LEFT;
}

bool AddsKeepRaidOut(HalionState const& state, uint32 now)
{
    return getMSTimeDiff(state.stageMs, now) < ADDS_FIRST_MS && AddsLeft(state);
}

float WalkSeconds(Player* player, Point gate)
{
    return std::max(Distance(At(player), gate) - PORTAL_STAND, 0.0f) / RunSpeed(player);
}

Point Nearer(Point from, Point a, Point b) { return Distance(from, a) <= Distance(from, b) ? a : b; }

bool Calm(Volley const& volley, float seconds) { return volley.startsIn > seconds; }

bool MayEnter(HalionState const& state, Player* bot, uint32 now)
{
    if (state.stage == HalionStage::Both || state.entry == HalionEntry::Raid)
        return true;

    if (state.entry != HalionEntry::Tank)
        return false;

    if (DutyOf(state, bot) == Duty::TwilightTank)
        return true;

    if (!IsHealer(bot) || (DutyOf(state, bot) == Duty::OutsideHealer && AddsLeft(state)))
        return false;

    return state.tankInsideMs && !state.twilight.breathing &&
           getMSTimeDiff(state.tankInsideMs, now) >= HEALERS_AFTER_TANK_MS;
}

bool AllFitBeforeTheVolley(HalionState const& state, Player* bot, uint32 now)
{
    Player* tank = HolderOf(state, bot, Duty::TwilightTank);
    if (tank && RealmOf(tank) == HalionRealm::Twilight)
        return true;

    float const walk = tank ? WalkSeconds(tank, state.physical.at) : 0.0f;
    return Calm(VolleyOf(state, now), walk + ALL_ENTER_CALM) || getMSTimeDiff(state.stageMs, now) >= ENTRY_LATEST_MS;
}

bool RaidMayFollow(HalionState const& state, Player* tank, uint32 now)
{
    uint32 const inside = getMSTimeDiff(state.tankInsideMs, now);
    HalionDragon const& dragon = state.twilight;
    if (inside < RAID_AFTER_TANK_MS || dragon.breathing)
        return false;

    bool const turns = dragon.homing.leads || Distance(dragon.at, HALION_HOME) > DRAGON_AT_HOME;
    return !IsDutyBot(tank) || !turns || inside >= RAID_LATEST_MS;
}

bool AwaitsExternal(HalionState const& state, Player* bot, uint32 now)
{
    if (state.stage != HalionStage::Twilight || DutyOf(state, bot) != Duty::TwilightTank || HasExternal(bot) ||
        getMSTimeDiff(state.entryMs, now) >= EXTERNAL_WAIT_MS)
        return false;

    return std::any_of(state.external.begin(), state.external.end(),
                       [bot](auto const& dealt) { return dealt.second == bot->GetGUID(); });
}

bool PlanEnter(HalionState const& state, Player* bot, Volley const& volley, uint32 now, PortalRun& run)
{
    if (state.stage == HalionStage::Physical || HasCombustion(bot) || !MayEnter(state, bot, now))
        return false;

    if (state.stage == HalionStage::Both)
        run = {GO_HALION_PORTAL_ENTER, Nearer(At(bot), NORTH, SOUTH)};
    else
        run = {GO_HALION_PORTAL_MIDDLE, state.physical.at};

    return Calm(volley, WalkSeconds(bot, run.at) + ENTER_CALM);
}

bool PlanLeave(HalionState const& state, Player* bot, Volley const& volley, PortalRun& run)
{
    if (state.stage != HalionStage::Both || HasConsumption(bot))
        return false;

    run = {GO_HALION_PORTAL_LEAVE, Nearer(At(bot), WEST, EAST)};
    return Calm(volley, WalkSeconds(bot, run.at) + LEAVE_CALM);
}

bool PlanRun(HalionState const& state, Player* bot, uint32 now, PortalRun& run)
{
    auto const side = state.side.find(bot->GetGUID());
    HalionRealm const realm = RealmOf(bot);
    if (side == state.side.end() || side->second == realm)
        return false;

    Volley const volley = VolleyOf(state, now);
    return realm == HalionRealm::Physical ? PlanEnter(state, bot, volley, now, run)
                                          : PlanLeave(state, bot, volley, run);
}
}

void UpdateEntry(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    if (state.stage != HalionStage::Twilight)
    {
        state.entry = state.stage == HalionStage::Both ? HalionEntry::Raid : HalionEntry::Closed;
        return;
    }

    if (state.entry == HalionEntry::Closed && !AddsKeepRaidOut(state, now) && AllFitBeforeTheVolley(state, bot, now))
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

        if (RaidMayFollow(state, tank, now))
            state.entry = HalionEntry::Raid;
        return;
    }

    if (getMSTimeDiff(state.entryMs, now) < TANK_LATE_MS)
        return;

    state.entryMs = now;
    if (++state.entryTries >= TANK_TRIES || !PassTwilightJob(state, bot, members))
        state.entry = HalionEntry::Raid;
}

bool GetPortalWalk(HalionState const& state, Player* bot, uint32 now, Point& spot)
{
    PortalRun run;
    if (!PlanRun(state, bot, now, run))
        return false;

    Point const from = At(bot);
    float const out = std::min(Distance(run.at, from), PORTAL_STAND);
    spot = Polar(run.at, Bearing(run.at, from), out);
    return true;
}

float SecondsAway(HalionState const& state, Player* bot)
{
    if (state.stage == HalionStage::Physical)
    {
        Player* tank = HolderOf(state, bot, Duty::TwilightTank);
        float const adds = AddsLeft(state) ? static_cast<float>(ADDS_FIRST_MS) / 1000.0f : 0.0f;
        float const lead = tank && tank != bot ? WalkSeconds(tank, state.physical.at) +
                                                     static_cast<float>(RAID_AFTER_TANK_MS) / 1000.0f
                                               : 0.0f;
        return adds + lead + WalkSeconds(bot, state.physical.at);
    }

    Point const gate = Nearer(At(bot), WEST, EAST);
    float const reach = PlayerbotAI::IsRanged(bot) ? RANGED_REACH : MELEE_REACH;
    float const back = std::max(Distance(gate, state.physical.at) - reach, 0.0f) / RunSpeed(bot);
    return WalkSeconds(bot, gate) + back;
}

GameObject* GetHalionPortal(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    PortalRun run;
    if (!state || !PlanRun(*state, bot, now, run) || AwaitsExternal(*state, bot, now))
        return nullptr;

    HalionMine const* mine = MineOf(bot);
    if (mine && mine->portalUseMs && getMSTimeDiff(mine->portalUseMs, now) < PORTAL_RETRY_MS)
        return nullptr;

    GameObject* portal = bot->FindNearestGameObject(run.entry, PORTAL_SEARCH);
    return portal && portal->IsWithinDistInMap(bot, portal->GetInteractionDistance()) ? portal : nullptr;
}
}
