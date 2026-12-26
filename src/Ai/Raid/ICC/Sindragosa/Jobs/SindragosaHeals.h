/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAHEALS_H
#define PLAYERBOTS_ICCSINDRAGOSAHEALS_H

#include <vector>

#include "SindragosaState.h"

namespace IccSindragosa
{
void AssignHealers(SgState& st, std::vector<Player*> const& members, Creature* boss);
Player* GetSgHealTarget(PlayerbotAI* botAI);
Player* GetSgLowHolder(PlayerbotAI* botAI);
Player* GetSgHealFirst(PlayerbotAI* botAI);

Player* LightBeaconFeed(std::vector<Player*> const& members, Player* healer, Player* holder);
Player* GetSgLightBeaconTarget(PlayerbotAI* botAI);
bool IsSgLightBeaconHeld(PlayerbotAI* botAI);
Creature* GetSgLightJudgeTarget(PlayerbotAI* botAI);
bool IsSgWisdomHeld(PlayerbotAI* botAI);
bool CastSgLightJudge(PlayerbotAI* botAI);
bool CastSgHeal(PlayerbotAI* botAI);
void CastSgInStride(PlayerbotAI* botAI);
}

#endif
