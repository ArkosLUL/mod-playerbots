/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MimironHandover.h"

#include <cmath>
#include <cstdio>
#include <limits>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "MimironHazards.h"
#include "MimironState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidEncounter.h"
#include "RaidObs.h"
#include "Timer.h"
#include "UldEncounterGate.h"
#include "UldHardMode.h"
#include "UldScripts.h"
#include "Unit.h"
#include "Vehicle.h"

using namespace EncounterHelpers;

namespace UldMimiron
{
namespace
{
MimironHandoverStep ReadMimironHandoverStep(PlayerbotAI* botAI, Player* bot)
{
    if (!IsMimironHardModeActive(botAI) || !BossStateGateLive(botAI, ULD_BOSS_MIMIRON))
        return MimironHandoverStep::None;

    if (bot->FindNearestCreature(NPC_AERIAL_COMMAND_UNIT, ULDUAR_MIMIRON_STAGING_SEARCH_RANGE))
        return MimironHandoverStep::None;

    Creature* leviathanMkII = bot->FindNearestCreature(NPC_LEVIATHAN_MKII, ULDUAR_MIMIRON_STAGING_SEARCH_RANGE);
    if (!leviathanMkII || !leviathanMkII->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
        leviathanMkII->GetHealthPct() >= ULDUAR_MIMIRON_SPENT_HEALTH_PCT)
        return MimironHandoverStep::None;

    Creature* vx001 = bot->FindNearestCreature(NPC_VX001, ULDUAR_MIMIRON_STAGING_SEARCH_RANGE);
    if (!vx001)
        return MimironHandoverStep::Hold;

    if (!vx001->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) || vx001->GetVehicleBase() ||
        vx001->GetHealthPct() < ULDUAR_MIMIRON_SPENT_HEALTH_PCT)
        return MimironHandoverStep::None;

    if (Vehicle* kit = vx001->GetVehicleKit())
    {
        for (int8 seat : {0, 1})
        {
            Unit* passenger = kit->GetPassenger(seat);
            if (passenger && passenger->GetEntry() == NPC_MIMIRON)
                return MimironHandoverStep::WalkIn;
        }
    }

    return MimironHandoverStep::Late;
}

float PickMimironHoldBearing(PlayerbotAI* botAI, Player* bot)
{
    MimironFirefighterHazards const hazards = GetMimironFirefighterHazards(botAI);
    float const middle = ULDUAR_MIMIRON_HOLD_OUTER_RADIUS -
                         0.5f * ULDUAR_MIMIRON_HOLD_ROW_STEP * static_cast<float>(ULDUAR_MIMIRON_HOLD_ROWS - 1);

    float bestBearing = 0.0f;
    uint32 bestFire = std::numeric_limits<uint32>::max();
    float bestReach = 0.0f;
    for (uint32 i = 0; i < ULDUAR_MIMIRON_HOLD_BEARINGS; ++i)
    {
        float const bearing = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) /
                              static_cast<float>(ULDUAR_MIMIRON_HOLD_BEARINGS);
        Position const centre(ULDUAR_MIMIRON_ROOM_CENTER.GetPositionX() + middle * std::cos(bearing),
                              ULDUAR_MIMIRON_ROOM_CENTER.GetPositionY() + middle * std::sin(bearing),
                              ULDUAR_MIMIRON_ROOM_CENTER.GetPositionZ());

        uint32 fire = 0;
        for (Position const& flame : hazards.flames)
            if (centre.GetExactDist2d(flame.GetPositionX(), flame.GetPositionY()) <= ULDUAR_MIMIRON_HOLD_CLEAR_RADIUS)
                ++fire;

        float const reach = centre.GetExactDist2d(ULDUAR_MIMIRON_PHASE1_TANK_SPOT);
        if (fire < bestFire || (fire == bestFire && reach < bestReach))
        {
            bestBearing = bearing;
            bestFire = fire;
            bestReach = reach;
        }
    }

    if (RaidObs::Active())
    {
        char line[32];
        snprintf(line, sizeof(line), "%.0f deg %u fire", bestBearing * 180.0f / static_cast<float>(M_PI), bestFire);
        RaidObs::NoteDerived(bot, "mimiron.hold", line);
    }

    return bestBearing;
}
}

MimironHandoverStep CachedMimironHandoverStep(Player* bot)
{
    MimironHandoverState& state = MimironHandoverStateFor(bot);
    if (!state.scanMs || GetMSTimeDiffToNow(state.scanMs) > ULDUAR_MIMIRON_HANDOVER_STALE_MS)
        return MimironHandoverStep::None;

    return state.step;
}

void UpdateMimironHandover(PlayerbotAI* botAI, Player* bot)
{
    MimironHandoverState& state = MimironHandoverStateFor(bot);
    state.scanMs = getMSTime();

    MimironHandoverStep const step = ReadMimironHandoverStep(botAI, bot);
    state.step = step;
    if (step == MimironHandoverStep::None)
    {
        state.picked = false;
        return;
    }

    if (!state.picked)
    {
        state.bearing = PickMimironHoldBearing(botAI, bot);
        state.picked = true;
    }
}

void ResetMimironHandover(Player* bot)
{
    MimironHandoverState& state = MimironHandoverStateFor(bot);
    state.step = MimironHandoverStep::None;
    state.picked = false;
}

MimironHandoverStep GetMimironHandoverStep(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || !IsNearMimironRoom(bot) || GetMimironRingFocus(botAI))
        return MimironHandoverStep::None;

    return CachedMimironHandoverStep(bot);
}

bool GetMimironHoldSlot(Player* bot, Group* group, Position& out, uint32& index, uint32& count)
{
    MimironHandoverState const& state = MimironHandoverStateFor(bot);
    if (!state.picked)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || !member->IsInMap(bot))
            continue;

        if (member == bot)
            index = count;

        ++count;
    }

    if (count == 0)
        return false;

    uint32 const perRow = (count + ULDUAR_MIMIRON_HOLD_ROWS - 1) / ULDUAR_MIMIRON_HOLD_ROWS;
    uint32 const row = index / perRow;
    uint32 const inRow = std::min(perRow, count - row * perRow);
    float const radius = ULDUAR_MIMIRON_HOLD_OUTER_RADIUS - static_cast<float>(row) * ULDUAR_MIMIRON_HOLD_ROW_STEP;
    float const offset = (static_cast<float>(index % perRow) - 0.5f * static_cast<float>(inRow - 1)) *
                         ULDUAR_MIMIRON_HOLD_SPACING / radius;
    float const bearing = Position::NormalizeOrientation(state.bearing + offset);

    out = Position(ULDUAR_MIMIRON_ROOM_CENTER.GetPositionX() + radius * std::cos(bearing),
                   ULDUAR_MIMIRON_ROOM_CENTER.GetPositionY() + radius * std::sin(bearing),
                   ULDUAR_MIMIRON_ROOM_CENTER.GetPositionZ());
    return true;
}
}
