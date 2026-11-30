/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionDrakes.h"

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SartharionState.h"
#include "SartharionTsunami.h"
#include "Timer.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <list>
#include <string>

namespace OsSartharion
{
namespace
{
constexpr float DRAKE_LANDING_SPEED = 21.0f;
constexpr float DRAKE_LANDING_SPEED_RATE = 2.0f;
constexpr float LANDING_WALK_SECONDS = 3.0f;

std::array<uint32, 3> const DRAKES_NEWEST_FIRST = {OS_DATA_VESPERON, OS_DATA_SHADRON, OS_DATA_TENEBRON};

Creature* DrakeOf(Player* bot, uint32 dataId)
{
    InstanceScript* instance = bot && bot->GetMapId() == OS_MAP_ID ? bot->GetInstanceScript() : nullptr;
    if (!instance)
        return nullptr;

    Creature* drake = bot->GetMap()->GetCreature(instance->GetGuidData(dataId));
    if (!drake || !drake->IsAlive() || !bot->InSamePhase(drake) || !bot->IsWithinDist(drake, ROOM_SEARCH_RADIUS))
        return nullptr;

    return drake;
}

bool Landed(Creature const* drake) { return !drake->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) && InsideRoom(drake); }

bool DrakeGone(Player* bot, uint32 dataId)
{
    InstanceScript* instance = bot && bot->GetMapId() == OS_MAP_ID ? bot->GetInstanceScript() : nullptr;
    if (!instance)
        return false;

    Creature* drake = bot->GetMap()->GetCreature(instance->GetGuidData(dataId));
    return !drake || !drake->IsAlive();
}

bool RaidHasSecondOffTank(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && PlayerbotAI::IsAssistTankOfIndex(member, 1))
            return true;
    }
    return false;
}

bool HoldsEveryDrake(Player* bot)
{
    std::vector<Unit*> const drakes = LandedDrakes(bot);
    return !drakes.empty() && std::all_of(drakes.begin(), drakes.end(),
                                          [bot](Unit const* drake) { return drake->GetVictim() == bot; });
}

bool ChaseStand(Player* bot, Unit* drake, Position& stand)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    if (!state || !state->offTankChase || state->offTankDrake != drake->GetGUID() || HoldsDrakeBesides(bot, drake))
        return false;

    float x = bot->GetPositionX();
    float y = bot->GetPositionY();
    if (!bot->IsWithinMeleeRange(drake))
    {
        float const bearing = drake->GetAngle(&stand);
        float const reach = std::max(bot->GetMeleeRange(drake) - FLANK_STAND_BACK, 1.0f);
        x = drake->GetPositionX() + reach * std::cos(bearing);
        y = drake->GetPositionY() + reach * std::sin(bearing);
        if (!WaveClearsY(y, ClassifyTsunamiWave(bot)))
            y = SafeCorridorY(bot);
    }
    ClampDestination(x, y);

    Position const point(x, y, bot->GetPositionZ(), 0.0f);
    if (InSartharionCone(GetSartharion(bot), point))
        return false;

    stand = point;
    return true;
}
}

Position const* LandingPositionFor(uint32 entry)
{
    switch (entry)
    {
        case NpcId::Tenebron:
            return &TENEBRON_LANDING;
        case NpcId::Shadron:
            return &SHADRON_LANDING;
        case NpcId::Vesperon:
            return &VESPERON_LANDING;
        default:
            return nullptr;
    }
}

Position const* DrakeTankSpotFor(uint32 entry)
{
    switch (entry)
    {
        case NpcId::Tenebron:
            return &TENEBRON_TANK_SPOT;
        case NpcId::Shadron:
            return &SHADRON_TANK_SPOT;
        case NpcId::Vesperon:
            return &VESPERON_TANK_SPOT;
        default:
            return nullptr;
    }
}

Unit* FindInboundDrake(Player* bot)
{
    Unit* soonest = nullptr;
    float bestEta = 0.0f;
    for (uint32 const dataId : DRAKES_NEWEST_FIRST)
    {
        Creature* drake = DrakeOf(bot, dataId);
        if (!drake || !drake->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
            drake->GetSpeedRate(MOVE_FLIGHT) < DRAKE_LANDING_SPEED_RATE)
            continue;

        float const eta = SecondsUntilLanding(drake);
        if (eta < 0.0f)
            continue;

        if (!soonest || eta < bestEta)
        {
            soonest = drake;
            bestEta = eta;
        }
    }
    return soonest;
}

Unit* LandingDrake(Player* bot)
{
    Unit* drake = FindInboundDrake(bot);
    return drake && SecondsUntilLanding(drake) <= LANDING_WALK_SECONDS ? drake : nullptr;
}

float SecondsUntilLanding(Unit* drake)
{
    if (!drake)
        return -1.0f;

    Position const* landing = LandingPositionFor(drake->GetEntry());
    if (!landing)
        return -1.0f;

    return drake->GetExactDist(landing) / DRAKE_LANDING_SPEED;
}

std::vector<Unit*> LandedDrakes(Player* bot)
{
    std::vector<Unit*> landed;
    for (uint32 const dataId : DRAKES_NEWEST_FIRST)
    {
        Creature* drake = DrakeOf(bot, dataId);
        if (drake && Landed(drake))
            landed.push_back(drake);
    }
    return landed;
}

Unit* NewestLandedDrake(Player* bot)
{
    std::vector<Unit*> const landed = LandedDrakes(bot);
    return landed.empty() ? nullptr : landed.front();
}

Unit* LandedShadron(Player* bot)
{
    Creature* shadron = DrakeOf(bot, OS_DATA_SHADRON);
    return shadron && Landed(shadron) ? shadron : nullptr;
}

bool ShadronGone(Player* bot) { return DrakeGone(bot, OS_DATA_SHADRON); }

bool VesperonGone(Player* bot) { return DrakeGone(bot, OS_DATA_VESPERON); }

bool HoldsDrakeBesides(Player* tank, Unit const* except)
{
    for (Unit* drake : LandedDrakes(tank))
        if (drake != except && drake->GetVictim() == tank)
            return true;

    return false;
}

Unit* OffTankChargeFor(Player* bot)
{
    if (Unit* drake = NewestLandedDrake(bot))
        return drake;

    return FindUnitByEntries(bot, OFFTANK_PICKUP_ENTRIES, LAVA_BLAZE_TAUNT_RANGE);
}

Unit* OffTankTauntTarget(Player* bot)
{
    if (!bot)
        return nullptr;

    Unit* nearest = nullptr;
    float best = 0.0f;
    for (Unit* drake : LandedDrakes(bot))
    {
        if (drake->GetVictim() == bot)
            continue;

        float const distance = bot->GetExactDist2d(drake);
        if (distance > LAVA_BLAZE_TAUNT_RANGE)
            continue;

        if (!nearest || distance < best)
        {
            nearest = drake;
            best = distance;
        }
    }
    return nearest;
}

Unit* OffTankAddTauntTarget(Player* bot)
{
    if (!bot || FindInboundDrake(bot) || !HoldsEveryDrake(bot) || RaidHasSecondOffTank(bot))
        return nullptr;

    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, OFFTANK_PICKUP_ENTRIES, LAVA_BLAZE_TAUNT_RANGE);

    Unit* nearest = nullptr;
    float best = 0.0f;
    for (Creature* add : found)
    {
        if (!add || !add->IsAlive() || add->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) || !InsideRoom(add))
            continue;

        Player* victim = add->GetVictim() ? add->GetVictim()->ToPlayer() : nullptr;
        if (!victim || !PlayerbotAI::IsHeal(victim))
            continue;

        float const distance = bot->GetExactDist2d(add);
        if (distance > LAVA_BLAZE_TAUNT_RANGE)
            continue;

        if (!nearest || distance < best)
        {
            nearest = add;
            best = distance;
        }
    }
    return nearest;
}

Position OffTankAnchor(Player* bot)
{
    if (!bot)
        return Position();

    Unit* inbound = LandingDrake(bot);
    Unit* drake = inbound ? inbound : NewestLandedDrake(bot);
    Position const* spot = drake ? DrakeTankSpotFor(drake->GetEntry()) : &OFFTANK_IDLE_SPOT;

    bool const onSpot = WaveClearsY(spot->GetPositionY(), ClassifyTsunamiWave(bot));
    float const y = onSpot ? spot->GetPositionY() : SafeCorridorY(bot);

    Position anchor(spot->GetPositionX(), y, bot->GetPositionZ(), 0.0f);
    bool const chase = drake && !inbound && ChaseStand(bot, drake, anchor);

    if (RaidObs::Active())
    {
        char const* place = onSpot ? " spot" : " corridor";
        if (inbound)
            place = " landing";
        else if (chase)
            place = " chase";

        RaidObs::NoteDerived(bot, "sartharion.offtank", std::string(drake ? drake->GetName() : "none") + place);
    }

    return anchor;
}

void UpdateOffTankChase(SartharionEncounterState& state, Player* bot)
{
    if (!IsOffTank(bot))
        return;

    Unit* drake = OnThePlatform(bot) ? NewestLandedDrake(bot) : nullptr;
    ObjectGuid const guid = drake ? drake->GetGUID() : ObjectGuid::Empty;
    if (guid != state.offTankDrake)
    {
        state.offTankDrake = guid;
        state.offTankChaseFlipMs = 0;
        state.offTankChase = false;
    }

    Unit* victim = drake ? drake->GetVictim() : nullptr;
    bool const loose = victim && victim != bot;
    if (loose == state.offTankChase)
    {
        state.offTankChaseFlipMs = 0;
        state.offTankChase = loose;
        return;
    }

    uint32 const now = getMSTime();
    if (!state.offTankChaseFlipMs)
        state.offTankChaseFlipMs = now;

    if (getMSTimeDiff(state.offTankChaseFlipMs, now) < (loose ? LOOSE_DRAKE_MS : REGAINED_DRAKE_MS))
        return;

    state.offTankChaseFlipMs = 0;
    state.offTankChase = loose;
}

bool BehindDrake(Unit* drake, Position const& point)
{
    if (!drake)
        return false;

    float const front = 2.0f * DRAKE_REAR_GATE_DEGREES * static_cast<float>(M_PI) / 180.0f;
    return !drake->HasInArc(front, &point);
}

bool InDrakeBreath(Unit* drake, Position const& point)
{
    if (!drake || drake->GetExactDist2d(point.GetPositionX(), point.GetPositionY()) > DRAKE_BREATH_RANGE)
        return false;

    return drake->HasInArc((DRAKE_BREATH_DEGREES + DRAKE_BREATH_MARGIN_DEGREES) * static_cast<float>(M_PI) / 180.0f,
                           &point);
}
}
