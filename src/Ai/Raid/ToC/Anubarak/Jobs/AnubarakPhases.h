/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKPHASES_H
#define PLAYERBOTS_TOCANUBARAKPHASES_H

#include "AnubarakCommon.h"

namespace ToCAnubarak
{
AnubarakPhase GetAnubarakPhase(PlayerbotAI* botAI);
bool AnubarakSwarmHealing(PlayerbotAI* botAI);
bool AnubarakLeechingSwarmActive(Player* bot);
bool SwarmHealing(Player* bot);
bool AnubarakBurstHeld(Player* bot);
bool AnubarakLustOpen(Player* bot);

int32 AnubarakMsUntilWave(AnubarakState const& state, uint32 now);
bool AnubarakWaveImminent(Player* bot);

bool AnubarakChamberTriggerDue(Player* bot);
bool SendAnubarakChamberTrigger(Player* bot);
}

#endif
