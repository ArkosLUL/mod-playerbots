/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDEPREDICT_H
#define PLAYERBOTS_ICCPUTRICIDEPREDICT_H

#include "PutricideState.h"

namespace IccPutricide
{
void UpdatePpPrediction(PpState& st, Player* bot, Creature* boss, uint32 now);

Player* GetPpHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold);
Player* GetPpSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer);
}

#endif
