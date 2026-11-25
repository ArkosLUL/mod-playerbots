/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MimironState.h"

#include <cstdio>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "MimironCore.h"
#include "MimironHandover.h"
#include "MimironHazards.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"
#include "UldData.h"
#include "UldTargets.h"
#include "Unit.h"

using namespace EncounterHelpers;

namespace UldMimiron
{
namespace
{
enum MimironTracedPhase : uint32
{
    MIMIRON_TRACE_NONE = 0,
    MIMIRON_TRACE_MKII = 1,
    MIMIRON_TRACE_VX001 = 2,
    MIMIRON_TRACE_ACU = 3,
    MIMIRON_TRACE_ALL = 4,
    MIMIRON_TRACE_HANDOVER = 5,
};

void TickMimironObs(PlayerbotAI* botAI, Player* bot)
{
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID)
        return;

    MimironObsState& state = MimironObsStateFor(bot);
    if (state.scanMs && GetMSTimeDiffToNow(state.scanMs) < ULDUAR_MIMIRON_OBS_SCAN_INTERVAL_MS)
        return;

    state.scanMs = getMSTime();

    Unit* leviathanMkII = GetUldUnitByEntry(botAI, NPC_LEVIATHAN_MKII);
    Unit* vx001 = GetUldUnitByEntry(botAI, NPC_VX001);
    Unit* aerialCommandUnit = GetUldUnitByEntry(botAI, NPC_AERIAL_COMMAND_UNIT);

    if (!leviathanMkII && !vx001 && !aerialCommandUnit)
    {
        state.phase = GetMimironStagingFocus(bot) ? MIMIRON_TRACE_HANDOVER : MIMIRON_TRACE_NONE;
        state.acuGrounded = false;
        state.coreCarrier = ObjectGuid::Empty;
        state.unreachable = ObjectGuid::Empty;
        ResetMimironFightState(bot);
        UpdateMimironHandover(botAI, bot);
        return;
    }

    ResetMimironHandover(bot);

    if (leviathanMkII && vx001 && aerialCommandUnit)
        state.phase = MIMIRON_TRACE_ALL;
    else if (aerialCommandUnit)
        state.phase = MIMIRON_TRACE_ACU;
    else if (vx001)
        state.phase = MIMIRON_TRACE_VX001;
    else
        state.phase = MIMIRON_TRACE_MKII;

    state.acuGrounded = IsMimironAcuGrounded(botAI);

    if (!RaidObs::Active())
        return;

    Player* carrier = GetMimironCoreCarrier(botAI);
    state.coreCarrier = carrier ? carrier->GetGUID() : ObjectGuid::Empty;

    Creature* chaser = leviathanMkII ? leviathanMkII->ToCreature() : nullptr;
    state.unreachable = chaser ? chaser->GetCannotReachTarget() : ObjectGuid::Empty;

    if (!vx001)
        return;

    MimironBarrageWindow const window = GetMimironBarrageWindow(bot, vx001);
    if (!window.valid)
        return;

    char params[96];
    snprintf(params, sizeof(params), "\"lead\":%.2f,\"sweep\":%.2f,\"rate\":%.2f,\"live\":%.1f",
             window.lead, window.sweep, window.rate, window.untilLive);

    RaidObs::NoteHazard(bot->GetMap(),
                        window.untilLive > 0.0f ? SPELL_SPINNING_UP : SPELL_P3WX2_LASER_BARRAGE_AURA_1,
                        vx001->GetPosition(), "sweep", params, ULDUAR_MIMIRON_OBS_SCAN_INTERVAL_MS);
}
}

bool MimironTick(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID)
        return false;

    uint32 const lastScanMs = MimironObsStateFor(bot).scanMs;
    TickMimironObs(botAI, bot);
    return MimironObsStateFor(bot).scanMs != lastScanMs;
}

void ResetMimironFightState(Player* bot)
{
    if (!bot)
        return;

    MimironFightState& state = MimironFightStateFor(bot);
    state = MimironFightState();
}
}
