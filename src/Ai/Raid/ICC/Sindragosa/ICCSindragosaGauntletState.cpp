/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSindragosaGauntletState.h"

#include "Creature.h"
#include "ICCEncounterGate.h"
#include "ICCSindragosaGauntletStateWrite.h"
#include "InstanceScript.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccSindragosa
{
RaidInstanceState<GauntletState> gauntletStates;

bool GauntletInProgress(Player* bot)
{
    InstanceScript* instance = IccInstance(bot);
    return instance && instance->GetBossState(ICC_BOSS_SINDRAGOSA_GAUNTLET) == IN_PROGRESS;
}

Creature* GauntletController(Player* bot) { return SlotCreature(bot, NPC_SG_GAUNTLET_CONTROLLER); }

GauntletState const* LiveGauntlet(PlayerbotAI* botAI)
{
    return IsSgGauntletLive(botAI) ? gauntletStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

bool IsSgGauntletLive(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsAlive() || !GauntletInProgress(bot))
        return false;

    Creature* controller = GauntletController(bot);
    return controller && bot->GetExactDist2d(controller) <= GAUNTLET_RANGE;
}
}
