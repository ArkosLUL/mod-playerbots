/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDTHORIMPREDICT_H
#define PLAYERBOTS_ULDTHORIMPREDICT_H

#include "RaidPredictiveHealing.h"

class Player;
class PlayerbotAI;

namespace UldThorim
{
struct ThorimEncounterState;

void ThorimTickPrediction(ThorimEncounterState& state, PlayerbotAI* botAI);
Player* ThorimHealAheadTarget(PlayerbotAI* botAI, Player* bot, PredictiveHealing::HealAhead& plan, bool& hold);
Player* ThorimSpikeHealTarget(PlayerbotAI* botAI, Player* bot, PredictiveHealing::SpikeAnswer& answer);
}

#endif
