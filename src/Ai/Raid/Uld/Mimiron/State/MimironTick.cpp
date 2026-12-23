/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MimironState.h"

#include <cstdio>
#include <cstdlib>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "MimironCommon.h"
#include "MimironCore.h"
#include "MimironHandover.h"
#include "MimironHazards.h"
#include "MimironSpread.h"
#include "MimironStateWrite.h"
#include "MimironTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidEncounter.h"
#include "RaidObs.h"
#include "Timer.h"
#include "UldData.h"
#include "UldEncounterGate.h"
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

void UpdateFirstBarrageEnd(MimironFightState& state, Unit* vx001)
{
    int32 const left = GetMimironBarrageLeftMs(vx001);
    if (left <= 0)
        return;

    uint32 const endsMs = getMSTime() + left;
    if (!state.barrageEndsMs ||
        std::abs(static_cast<int32>(endsMs - state.barrageEndsMs)) <= ULDUAR_MIMIRON_SAME_BARRAGE_MS)
        state.barrageEndsMs = endsMs;
}

void TickMimironObs(MimironState& state, PlayerbotAI* botAI, Player* bot)
{
    MimironObsState& obs = state.obs;
    if (obs.scanMs && GetMSTimeDiffToNow(obs.scanMs) < ULDUAR_MIMIRON_OBS_SCAN_INTERVAL_MS)
        return;

    obs.scanMs = getMSTime();
    UpdateMimironSeedClock(state.handover, botAI, bot);

    Unit* leviathanMkII = GetUldUnitByEntry(botAI, NPC_LEVIATHAN_MKII);
    Unit* vx001 = GetUldUnitByEntry(botAI, NPC_VX001);
    Unit* aerialCommandUnit = GetUldUnitByEntry(botAI, NPC_AERIAL_COMMAND_UNIT);

    if (!leviathanMkII && !vx001 && !aerialCommandUnit)
    {
        obs.phase = GetMimironStagingFocus(bot) ? MIMIRON_TRACE_HANDOVER : MIMIRON_TRACE_NONE;
        obs.acuGrounded = false;
        obs.coreCarrier = ObjectGuid::Empty;
        obs.unreachable = ObjectGuid::Empty;
        state.fight = MimironFightState();
        UpdateMimironHandover(state.handover, botAI, bot);
        return;
    }

    ResetMimironHandover(state.handover);

    if (leviathanMkII && vx001 && aerialCommandUnit)
        obs.phase = MIMIRON_TRACE_ALL;
    else if (aerialCommandUnit)
        obs.phase = MIMIRON_TRACE_ACU;
    else if (vx001)
        obs.phase = MIMIRON_TRACE_VX001;
    else
        obs.phase = MIMIRON_TRACE_MKII;

    obs.acuGrounded = IsMimironAcuGrounded(botAI);
    UpdateFirstBarrageEnd(state.fight, vx001);

    if (!RaidObs::Active())
        return;

    Player* carrier = GetMimironCoreCarrier(botAI);
    obs.coreCarrier = carrier ? carrier->GetGUID() : ObjectGuid::Empty;

    Creature* chaser = leviathanMkII ? leviathanMkII->ToCreature() : nullptr;
    obs.unreachable = chaser ? chaser->GetCannotReachTarget() : ObjectGuid::Empty;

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

void TickMimironFight(MimironFightState& state, PlayerbotAI* botAI, Player* bot)
{
    LatchMimironCoreCarrier(state, bot);
    UpdateMimironFireBots(state, botAI, bot);
    UpdateMimironSpread(state, botAI, bot);
}
}

bool MimironTick(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID)
        return false;

    UldTargetReadScope const share(botAI);
    MimironState& state = mimironStates.For(bot->GetInstanceId());
    uint32 const lastScanMs = state.obs.scanMs;
    TickMimironObs(state, botAI, bot);

    if (BossStateGateLive(botAI, ULD_BOSS_MIMIRON))
        TickMimironFight(state.fight, botAI, bot);

    return state.obs.scanMs != lastScanMs;
}
}
