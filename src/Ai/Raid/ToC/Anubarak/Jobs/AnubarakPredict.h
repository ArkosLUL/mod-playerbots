/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKPREDICT_H
#define PLAYERBOTS_TOCANUBARAKPREDICT_H

#include "RaidPredictiveHealing.h"

class Player;
class PlayerbotAI;

namespace ToCAnubarak
{
struct AnubarakState;

void RefreshTankPrediction(PlayerbotAI* botAI, AnubarakState* state);
Player* GetAnubarakHealAheadTarget(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold);
Player* GetAnubarakSpikeHealTarget(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer);
}

#endif
