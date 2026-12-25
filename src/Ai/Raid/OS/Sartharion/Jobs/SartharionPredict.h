/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONPREDICT_H
#define _PLAYERBOT_SARTHARIONPREDICT_H

#include "RaidPredictiveHealing.h"

class Player;
class PlayerbotAI;

namespace OsSartharion
{
struct SartharionEncounterState;

void UpdatePrediction(SartharionEncounterState& state, Player* bot);
Player* HealAheadTarget(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold);
Player* SpikeHealTarget(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer);
}

#endif
