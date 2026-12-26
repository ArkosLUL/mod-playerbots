/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPREDICT_H
#define PLAYERBOTS_RSHALIONPREDICT_H

#include "HalionState.h"
#include "RaidPredictiveHealing.h"

class Player;
class PlayerbotAI;

namespace RsHalion
{
void PredictHits(HalionState& state, Player* bot, uint32 now);

bool IsHalionDeathDue(HalionState const& state, Player* tank);

Player* GetHalionHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold);
Player* GetHalionSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer);
bool CastHalionSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer, Player* tank);
}

#endif
