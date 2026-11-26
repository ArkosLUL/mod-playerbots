/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsState.h"

#include "Creature.h"
#include "DogsGuard.h"
#include "DogsStateWrite.h"
#include "DogsTanks.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidEncounter.h"
#include "Timer.h"

namespace IccDogs
{
void TickDogsEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* dog = UnitGateLiveUnit<NPC_STINKY, NPC_PRECIOUS>(botAI);
    if (!dog)
    {
        if (dogsStates.Find(bot->GetInstanceId()))
            dogsStates.Reset(bot->GetInstanceId());
        return;
    }

    IccMarkPull(bot, dog, "stinky-and-precious");

    DogsState& state = dogsStates.For(bot->GetInstanceId());
    UpdateBrake(state, bot, dog);
    if (!bot->IsAlive())
        return;

    uint32 const now = getMSTime();
    UpdateGuard(state, bot, dog, now);
    CallHumanTank(state, bot, dog, now);
}
}
