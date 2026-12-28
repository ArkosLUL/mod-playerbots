/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPortals.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "Creature.h"
#include "GameObject.h"
#include "HalionBall.h"
#include "HalionCommon.h"
#include "HalionRoles.h"
#include "HalionTanks.h"
#include "HalionThreat.h"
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
using RsHalionPlan::Clear;
using RsHalionPlan::DEG;
using RsHalionPlan::Distance;
using RsHalionPlan::Polar;
using RsHalionPlan::Volley;

constexpr uint32 ADDS_FIRST_MS = 20000;
constexpr uint32 EMBERS_LEFT = 3;
constexpr uint32 EMBERS_LAST_MOMENT = 5;
constexpr uint32 EMBERS_ONE_WAVE = 7;
constexpr float INFERNO_LAST_MOMENT_PCT = 45.0f;
constexpr uint32 HEALERS_AFTER_TANK_MS = 1000;
constexpr uint32 RAID_AFTER_TANK_MS = 2000;
constexpr uint32 TANK_LATE_MS = 15000;
constexpr uint32 TANK_TRIES = 3;
constexpr uint32 PORTAL_RETRY_MS = 1000;
constexpr float PORTAL_SEARCH = 15.0f;
constexpr float PORTAL_STAND = 6.0f;
constexpr float PORTAL_WAIT = 11.0f;
constexpr float ARRIVE_NEAREST = 5.0f;
constexpr float ARRIVE_WITHIN = 20.0f * DEG;
constexpr float ENTER_CALM = 4.0f;
constexpr float LEAVE_CALM = 1.2f;
constexpr float ALL_ENTER_CALM = 9.5f;
constexpr float ALL_WAITING_CALM = 8.5f;
constexpr float LAST_MOMENT = 1.5f;
constexpr uint32 ENTRY_LATEST_MS = 35000;
constexpr uint32 RAID_LATEST_MS = 4500;
constexpr float DRAGON_AT_HOME = 5.0f;
constexpr float MOUTH_KEEP = 60.0f * DEG;
constexpr uint32 EXTERNAL_WAIT_MS = 1500;
constexpr float MELEE_REACH = 20.0f;
constexpr float RANGED_REACH = 45.0f;

constexpr std::array<float, 7> GATE_TURNS = {45.0f * DEG,  -45.0f * DEG,  90.0f * DEG, -90.0f * DEG,
                                               135.0f * DEG, -135.0f * DEG, 180.0f * DEG};
constexpr Point NORTH{3191.04f, 533.27f};
constexpr Point SOUTH{3121.04f, 533.27f};
constexpr Point WEST{3156.04f, 568.27f};
constexpr Point EAST{3156.04f, 498.27f};

struct PortalRun
{
    uint32 entry = 0;
    Point at;
    float bearing = 0.0f;
    bool aimed = false;
    bool open = true;
    bool waits = false;
    Point spot{};
};

bool AddsLeft(HalionState const& state, uint32 embersLeft = EMBERS_LEFT)
{
    uint32 embers = 0;
    for (auto const& [guid, sighting] : state.sightings)
    {
        if (sighting.entry == NPC_LIVING_INFERNO)
            return true;

        embers += sighting.entry == NPC_LIVING_EMBER ? 1 : 0;
    }

    return embers > embersLeft;
}

bool WaveNearlyDead(HalionState const& state, Player* bot)
{
    uint32 embers = 0;
    for (auto const& [guid, sighting] : state.sightings)
    {
        embers += sighting.entry == NPC_LIVING_EMBER ? 1 : 0;
        Creature* inferno = sighting.entry == NPC_LIVING_INFERNO ? UnitOf(bot, guid) : nullptr;
        if (inferno && inferno->GetHealthPct() > INFERNO_LAST_MOMENT_PCT)
            return false;
    }

    return embers <= EMBERS_ONE_WAVE;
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

float EntryNeeds(Player* bot, Player* tank, Point gate)
{
    return (tank ? WalkSeconds(tank, gate) : 0.0f) + (IsHeroicRaid(bot) ? ALL_WAITING_CALM : ALL_ENTER_CALM);
}

bool AllFitBeforeTheVolley(HalionState const& state, Player* bot, uint32 now)
{
    Player* tank = HolderOf(state, bot, Duty::TwilightTank);
    if (tank && RealmOf(tank) == HalionRealm::Twilight)
        return true;

    return Calm(VolleyOf(state, now), EntryNeeds(bot, tank, state.physical.at)) ||
           getMSTimeDiff(state.stageMs, now) >= ENTRY_LATEST_MS;
}

bool AddsKeepTankOut(HalionState const& state, Player* bot, uint32 now)
{
    if (WaveFalls(state, now))
        return true;

    if (getMSTimeDiff(state.stageMs, now) >= ADDS_FIRST_MS || !AddsLeft(state))
        return false;

    Player* tank = HolderOf(state, bot, Duty::TwilightTank);
    bool const lastMoment = !Calm(VolleyOf(state, now), EntryNeeds(bot, tank, state.physical.at) + LAST_MOMENT);
    return !lastMoment || !WaveNearlyDead(state, bot);
}

bool AddsKeepRaidOut(HalionState const& state, uint32 now)
{
    return getMSTimeDiff(state.stageMs, now) < ADDS_FIRST_MS && AddsLeft(state, EMBERS_LAST_MOMENT);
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

bool MouthOnArrivals(HalionState const& state, float bearing, uint32 now)
{
    if (!state.tankInsideMs || getMSTimeDiff(state.tankInsideMs, now) >= RAID_LATEST_MS)
        return false;

    HalionDragon const& dragon = state.twilight;
    return dragon.homing.leads || RsHalionPlan::OffAngle(dragon.facing, bearing) < MOUTH_KEEP;
}

bool AwaitsExternal(HalionState const& state, Player* bot, uint32 now)
{
    if (state.stage != HalionStage::Twilight || DutyOf(state, bot) != Duty::TwilightTank || HasExternal(bot) ||
        getMSTimeDiff(state.entryMs, now) >= EXTERNAL_WAIT_MS)
        return false;

    return std::any_of(state.external.begin(), state.external.end(),
                       [bot](auto const& dealt) { return dealt.second == bot->GetGUID(); });
}

bool WaitsAtPortal(HalionState const& state, Player* bot, PortalRun const& run, uint32 now)
{
    if (!run.aimed || state.entry == HalionEntry::Closed ||
        (DutyOf(state, bot) == Duty::OutsideHealer && AddsLeft(state)))
        return false;

    return Clear(Polar(run.at, run.bearing, PORTAL_WAIT), FiresIn(state, HalionRealm::Physical, now));
}

bool WaitsAtGate(HalionState const& state, Player* bot, PortalRun& run, uint32 now)
{
    std::vector<Circle> const fires = FiresIn(state, HalionRealm::Physical, now);
    Point const from = At(bot);
    float const bearing = Bearing(run.at, from);
    Point const direct = Polar(run.at, bearing, std::min(Distance(run.at, from), PORTAL_STAND));
    run.waits = Clear(direct, fires);
    run.spot = direct;
    for (float const turn : GATE_TURNS)
    {
        if (run.waits)
            return true;

        run.spot = Polar(run.at, bearing + turn, PORTAL_STAND);
        run.waits = Clear(run.spot, fires);
    }

    return run.waits;
}

bool ArrivesAside(PortalRun const& run, Player* bot)
{
    Point const from = At(bot);
    return !run.aimed ||
           (Distance(run.at, from) >= ARRIVE_NEAREST &&
            std::fabs(RsHalionPlan::Signed(Bearing(run.at, from) - run.bearing)) <= ARRIVE_WITHIN);
}

bool PlanEnter(HalionState const& state, Player* bot, Volley const& volley, uint32 now, PortalRun& run)
{
    if (state.stage == HalionStage::Physical || HasCombustion(bot))
        return false;

    bool const tank = DutyOf(state, bot) == Duty::TwilightTank;
    bool const heroic = IsHeroicRaid(bot);
    if (state.stage == HalionStage::Both)
        run = {GO_HALION_PORTAL_ENTER, Nearer(At(bot), NORTH, SOUTH)};
    else
        run = {GO_HALION_PORTAL_MIDDLE, state.physical.at, state.clump.bearing,
               heroic && !tank && state.clump.known};

    float const walk = run.aimed && ArrivesAside(run, bot) ? 0.0f : WalkSeconds(bot, run.at);
    bool const mayEnter = MayEnter(state, bot, now) && Calm(volley, walk + ENTER_CALM);
    run.open = mayEnter && (!heroic || tank || !state.twilight.breathing) &&
               (!run.aimed || !MouthOnArrivals(state, run.bearing, now));
    if (!mayEnter && tank && state.stage == HalionStage::Both)
        return WaitsAtGate(state, bot, run, now);

    return mayEnter || WaitsAtPortal(state, bot, run, now);
}

bool PlanLeave(HalionState const& state, Player* bot, Volley const& volley, uint32 now, PortalRun& run)
{
    if (state.stage != HalionStage::Both || HasConsumption(bot))
        return false;

    run = {GO_HALION_PORTAL_LEAVE, Nearer(At(bot), WEST, EAST)};
    float const needs = WalkSeconds(bot, run.at) + LEAVE_CALM;
    bool const mayWait = Calm(volley, needs + LAST_MOMENT);
    run.open = !mayWait || !WaitsForIgnite(state, bot, now);
    return Calm(volley, needs) && (!mayWait || !WaitsForOutsideTank(state, bot, now));
}

bool PlanRun(HalionState const& state, Player* bot, uint32 now, PortalRun& run)
{
    auto const side = state.side.find(bot->GetGUID());
    HalionRealm const realm = RealmOf(bot);
    if (side == state.side.end() || side->second == realm)
        return false;

    Volley const volley = VolleyOf(state, now);
    return realm == HalionRealm::Physical ? PlanEnter(state, bot, volley, now, run)
                                          : PlanLeave(state, bot, volley, now, run);
}
}

void UpdateEntry(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    if (state.stage != HalionStage::Twilight)
    {
        state.entry = state.stage == HalionStage::Both ? HalionEntry::Raid : HalionEntry::Closed;
        return;
    }

    if (state.entry == HalionEntry::Closed && !AddsKeepTankOut(state, bot, now) &&
        AllFitBeforeTheVolley(state, bot, now))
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

        if (RaidMayFollow(state, tank, now) && !AddsKeepRaidOut(state, now))
            state.entry = HalionEntry::Raid;
        return;
    }

    if (getMSTimeDiff(state.entryMs, now) < TANK_LATE_MS)
        return;

    state.entryMs = now;
    if (++state.entryTries >= TANK_TRIES || !PassTwilightJob(state, bot, members))
        state.entry = HalionEntry::Raid;
}

bool GetPortalWalk(HalionState const& state, Player* bot, uint32 now, Point& spot, bool& waits)
{
    PortalRun run;
    if (!PlanRun(state, bot, now, run))
        return false;

    waits = run.waits || (run.aimed && !run.open);
    if (run.waits)
    {
        spot = run.spot;
        return true;
    }

    if (run.aimed)
    {
        spot = Polar(run.at, run.bearing, waits ? PORTAL_WAIT : PORTAL_STAND);
        return true;
    }

    Point const from = At(bot);
    float const out = std::min(Distance(run.at, from), PORTAL_STAND);
    spot = Polar(run.at, Bearing(run.at, from), out);
    return true;
}

float SecondsAway(HalionState const& state, Player* bot, uint32 now)
{
    if (state.stage == HalionStage::Physical)
    {
        Player* tank = HolderOf(state, bot, Duty::TwilightTank);
        bool const wave = AddsLeft(state) || (IsBigHeroic(bot) && WaveFalls(state, now));
        float const adds = wave ? static_cast<float>(ADDS_FIRST_MS) / 1000.0f : 0.0f;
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
    if (!state || !PlanRun(*state, bot, now, run) || !run.open || !ArrivesAside(run, bot) ||
        AwaitsExternal(*state, bot, now))
        return nullptr;

    HalionMine const* mine = MineOf(bot);
    if (mine && mine->portalUseMs && getMSTimeDiff(mine->portalUseMs, now) < PORTAL_RETRY_MS)
        return nullptr;

    GameObject* portal = bot->FindNearestGameObject(run.entry, PORTAL_SEARCH);
    return portal && portal->IsWithinDistInMap(bot, portal->GetInteractionDistance()) ? portal : nullptr;
}
}
