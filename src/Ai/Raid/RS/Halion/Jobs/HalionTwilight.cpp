/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTwilight.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <list>

#include "Creature.h"
#include "Group.h"
#include "HalionCommon.h"
#include "HalionState.h"
#include "Playerbots.h"
#include "RSData.h"
#include "Timer.h"
#include "Vehicle.h"

namespace RsHalion
{
namespace
{
constexpr uint32 RS_HALION_CUTTER_CYCLE_MS = 29000;
constexpr uint32 RS_HALION_CUTTER_LEAD_MS = 5000;
constexpr uint32 RS_HALION_FIRST_SHOOT_MS = 21000;

bool RsHalionConsumptionAtSpot(PlayerbotAI* botAI, Player* member)
{
    Unit* boss = RsHalionTwilightBoss(botAI);
    if (!boss || !member)
        return false;

    return member->GetExactDist2d(boss->GetPositionX(), boss->GetPositionY()) >=
           RS_HALION_CONSUMPTION_OUT_DIST - RS_HALION_CONSUMPTION_OUT_REACH;
}
}

bool RsHalionHasConsumption(Unit* u)
{
    return u && (u->HasAura(SPELL_MARK_OF_CONSUMPTION) || u->HasAura(SPELL_SOUL_CONSUMPTION));
}

bool RsHalionConsumptionNotClear(PlayerbotAI* botAI)
{
    Group* group = botAI->GetBot()->GetGroup();
    if (!group)
        return false;

    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (member && member->IsAlive() && RsHalionHasConsumption(member) &&
            !RsHalionConsumptionAtSpot(botAI, member))
            return true;
    }
    return false;
}

Player* RsHalionConsumptionHealTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    Player* worst = nullptr;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || !RsHalionHasConsumption(member))
            continue;
        if (RsHalionInTwilight(member) != RsHalionInTwilight(bot))
            continue;
        if (member->GetHealthPct() >= RS_HALION_CONSUMPTION_HEAL_PCT)
            continue;
        if (!worst || member->GetHealthPct() < worst->GetHealthPct())
            worst = member;
    }
    return worst;
}

bool RsHalionStartConsumptionRun(Player* bot)
{
    HalionMine* mine = Mine(bot);
    if (!mine || mine->consumptionRunning)
        return false;

    mine->consumptionRunning = true;
    return true;
}

void RsHalionEndConsumptionRun(Player* bot)
{
    if (HalionMine* mine = Mine(bot))
        mine->consumptionRunning = false;
}

void RsHalionCollectHazardPools(Unit* from, std::vector<Unit*>& pools)
{
    for (uint32 const entry : {NPC_CONSUMPTION, NPC_COMBUSTION})
    {
        std::list<Creature*> found;
        from->GetCreatureListWithEntryInGrid(found, entry, 100.0f);
        for (Creature* c : found)
            if (c && c->IsAlive())
                pools.push_back(c);
    }
}

bool RsHalionSpotClearOfPools(std::vector<Unit*> const& pools, float px, float py)
{
    for (Unit* pool : pools)
        if (pool->GetExactDist2d(px, py) <= RS_HALION_CONSUMPTION_POOL_CLEAR)
            return false;
    return true;
}

bool RsHalionPathClearOfPools(std::vector<Unit*> const& pools, float fromX, float fromY, float toX, float toY)
{
    float const dx = toX - fromX;
    float const dy = toY - fromY;
    float const lenSq = dx * dx + dy * dy;

    for (Unit* pool : pools)
    {
        float const px = pool->GetPositionX();
        float const py = pool->GetPositionY();

        float t = 0.0f;
        if (lenSq > 0.0001f)
            t = std::clamp(((px - fromX) * dx + (py - fromY) * dy) / lenSq, 0.0f, 1.0f);

        float const nearX = px - (fromX + dx * t);
        float const nearY = py - (fromY + dy * t);
        if (std::sqrt(nearX * nearX + nearY * nearY) <= RS_HALION_CONSUMPTION_POOL_CLEAR)
            return false;
    }
    return true;
}

bool RsHalionCutterShouldMove(Player* bot)
{
    HalionState const* encounter = StateOf(bot);
    if (!encounter)
        return false;

    CutterTiming const& state = encounter->cutterTiming;

    if (state.lastShootTime == 0)
    {
        if (state.active)
            return true;
        if (state.encounterStart == 0)
            return false;

        uint32 const sinceStart = GetMSTimeDiffToNow(state.encounterStart);
        if (sinceStart < RS_HALION_FIRST_SHOOT_MS)
            return sinceStart >= RS_HALION_FIRST_SHOOT_MS - RS_HALION_CUTTER_LEAD_MS;

        uint32 const intoCycle = (sinceStart - RS_HALION_FIRST_SHOOT_MS) % RS_HALION_CUTTER_CYCLE_MS;
        return intoCycle >= RS_HALION_CUTTER_CYCLE_MS - RS_HALION_CUTTER_LEAD_MS;
    }

    uint32 const since = GetMSTimeDiffToNow(state.lastShootTime);

    if (state.active)
        return true;

    uint32 const intoCycle = since % RS_HALION_CUTTER_CYCLE_MS;
    return intoCycle >= RS_HALION_CUTTER_CYCLE_MS - RS_HALION_CUTTER_LEAD_MS;
}

bool RsHalionCutterActive(Player* bot)
{
    HalionState const* state = StateOf(bot);
    return state && state->cutterTiming.active;
}

uint32 RsHalionCutterMsUntilShoot(Player* bot)
{
    HalionState const* encounter = StateOf(bot);
    if (!encounter)
        return RS_HALION_CUTTER_CYCLE_MS;

    CutterTiming const& state = encounter->cutterTiming;
    if (state.active)
        return 0;

    if (state.lastShootTime == 0)
    {
        if (state.encounterStart == 0)
            return RS_HALION_CUTTER_CYCLE_MS;
        uint32 const elapsed = GetMSTimeDiffToNow(state.encounterStart);
        return elapsed >= RS_HALION_FIRST_SHOOT_MS ? 0 : RS_HALION_FIRST_SHOOT_MS - elapsed;
    }

    uint32 const since = GetMSTimeDiffToNow(state.lastShootTime);
    uint32 const intoCycle = since % RS_HALION_CUTTER_CYCLE_MS;
    return RS_HALION_CUTTER_CYCLE_MS - intoCycle;
}

float RsHalionCutterSpinSign(Player* bot)
{
    HalionState const* state = StateOf(bot);
    return state && state->cutterTiming.spinSign != 0.0f ? state->cutterTiming.spinSign : 1.0f;
}

float RsHalionBeamSignedDist(float px, float py, Unit* a, Unit* b)
{
    float const ax = a->GetPositionX();
    float const ay = a->GetPositionY();
    float const ex = b->GetPositionX() - ax;
    float const ey = b->GetPositionY() - ay;
    float const len = std::sqrt(ex * ex + ey * ey);
    if (len < 0.01f)
        return std::numeric_limits<float>::max();

    return ((px - ax) * ey - (py - ay) * ex) / len;
}

bool RsHalionCollectOrbPairs(Unit* boss, std::vector<std::pair<Unit*, Unit*>>& pairs)
{
    Creature* carrier = boss->FindNearestCreature(NPC_ORB_CARRIER, 200.0f);
    if (!carrier)
        return false;

    Vehicle* vehicle = carrier->GetVehicleKit();
    if (!vehicle)
        return false;

    Unit* north = vehicle->GetPassenger(0);
    Unit* south = vehicle->GetPassenger(1);
    if (north && south)
        pairs.emplace_back(north, south);

    Unit* east = vehicle->GetPassenger(2);
    Unit* west = vehicle->GetPassenger(3);
    if (east && west)
        pairs.emplace_back(east, west);

    return !pairs.empty();
}

bool RsHalionCutterBeamDanger(PlayerbotAI* botAI, Player* bot)
{
    if (!RsHalionInTwilight(bot) || !RsHalionCutterShouldMove(bot))
        return false;

    HalionMine* mine = Mine(bot);
    if (!mine)
        return false;

    uint32 const now = getMSTime();
    if (mine->beamReadMs && getMSTimeDiff(mine->beamReadMs, now) < 250)
        return mine->beamDanger;

    bool danger = false;
    if (Unit* boss = RsHalionTwilightBoss(botAI))
    {
        std::vector<std::pair<Unit*, Unit*>> pairs;
        if (RsHalionCollectOrbPairs(boss, pairs))
        {
            for (auto const& pair : pairs)
            {
                if (std::fabs(RsHalionBeamSignedDist(bot->GetPositionX(), bot->GetPositionY(),
                                                     pair.first, pair.second)) <= RS_HALION_CUTTER_DANGER)
                {
                    danger = true;
                    break;
                }
            }
        }
    }

    mine->beamReadMs = now;
    mine->beamDanger = danger;
    return danger;
}
}
