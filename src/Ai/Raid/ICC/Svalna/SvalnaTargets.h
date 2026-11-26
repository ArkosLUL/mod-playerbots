/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNATARGETS_H
#define PLAYERBOTS_ICCSVALNATARGETS_H

#include <vector>

#include "SvalnaState.h"

namespace IccSvalna
{
void AssignCaptainTanks(SsState& st, Player* bot, std::vector<Player*> const& members);
Unit* GetSsTarget(PlayerbotAI* botAI);
Unit* GetSsCaptainToTaunt(PlayerbotAI* botAI);
}

#endif
