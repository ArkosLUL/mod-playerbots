/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSEncounterGate.h"

#include "InstanceScript.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSMiniboss.h"

bool RsTrashGateLive(PlayerbotAI* botAI, uint32 /*encounterId*/)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    InstanceScript* instance = bot ? bot->GetInstanceScript() : nullptr;
    return instance && !instance->IsEncounterInProgress() && RsMiniboss::EngagedCharscale(botAI);
}
