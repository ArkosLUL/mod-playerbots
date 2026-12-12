/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include "ValithriaStateWrite.h"

namespace IccValithria
{
namespace
{
constexpr uint32 STATE_STALE_MS = 1000;

bool Fresh(VdState const& st, uint32 now) { return st.scanned && getMSTimeDiff(st.scanMs, now) <= STATE_STALE_MS; }
}

RaidInstanceState<VdState> vdStates;
RaidInstanceState<std::unordered_set<ObjectGuid>> vdRtiChecked;

VdState const* LiveState(PlayerbotAI* botAI, Creature** valithria)
{
    Creature* her = IsVdLive(botAI) ? GetVdValithria(botAI) : nullptr;
    if (valithria)
        *valithria = her;

    return her ? VdStateOf(botAI->GetBot()) : nullptr;
}

VdState const* VdStateOf(Player* bot)
{
    VdState const* st = vdStates.Find(bot->GetInstanceId());
    return st && Fresh(*st, getMSTime()) ? st : nullptr;
}

void MarkVdSnareCast(Player* bot, ObjectGuid const& unit, bool cast)
{
    VdState* st = bot->GetInstanceId() ? vdStates.Find(bot->GetInstanceId()) : nullptr;
    if (!st)
        return;

    uint32 const now = getMSTime();
    if (cast)
        st->snaredMs[unit] = now;
    else
        st->snareFailMs[bot->GetGUID()] = now;
}

void MarkVdDistractCast(Player* bot, ObjectGuid const& zombie)
{
    if (VdState* st = bot->GetInstanceId() ? vdStates.Find(bot->GetInstanceId()) : nullptr)
        st->distractedMs[zombie] = getMSTime();
}
}
