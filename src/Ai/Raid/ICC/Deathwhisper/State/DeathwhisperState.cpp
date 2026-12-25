/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperState.h"

#include "DeathwhisperStateWrite.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 STATE_STALE_MS = 1000;
}

RaidInstanceState<LdwState> sLdwState;

LdwState const* LiveState(PlayerbotAI* botAI)
{
    LdwState const* state = sLdwState.Find(botAI->GetBot()->GetInstanceId());
    if (!state || !state->scanMs || getMSTimeDiff(state->scanMs, getMSTime()) > STATE_STALE_MS)
        return nullptr;

    return LdwBoss(botAI) ? state : nullptr;
}

void LdwNoteIceBlock(Player* bot) { sLdwState.For(bot->GetInstanceId()).iceBlocked.insert(bot->GetGUID()); }

void LdwNoteShadowCleave(Creature* fanatic)
{
    if (LdwState* state = sLdwState.Find(fanatic->GetInstanceId()))
        state->cleaveMs[fanatic->GetGUID()] = getMSTime();
}

void LdwNoteRedirect(Player* caster, Unit* tank)
{
    if (LdwState* state = sLdwState.Find(caster->GetInstanceId()))
        state->redirectTank[caster->GetGUID()] = tank->GetGUID();
}
}
