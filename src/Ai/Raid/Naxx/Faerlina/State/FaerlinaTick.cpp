/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaState.h"

#include "EncounterHelpers.h"
#include "FaerlinaEmbrace.h"
#include "FaerlinaFight.h"
#include "FaerlinaRain.h"
#include "FaerlinaStands.h"
#include "FaerlinaStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxFaerlina
{
void TickFaerlina(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    FightView const& view = ViewOf(bot);
    if (!view.boss)
        return;

    FaerlinaEncounterState& state = faerlinaStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    if (EncounterHelpers::IsMechanicTrackerBot(bot, bot->GetMapId()))
    {
        Unit* victim = view.boss->GetVictim();
        state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
        state.phase = view.embracedForMs ? FrenzyPhase::Embrace
                      : view.frenzied    ? FrenzyPhase::Frenzy
                                         : FrenzyPhase::Calm;
        state.worshippers = static_cast<uint32>(view.worshippers.size());
        UpdateEmbrace(state, bot);
        UpdateRain(state, bot);
    }

    UpdateDodge(state, bot);
    NoteDuty(bot);
}
}
