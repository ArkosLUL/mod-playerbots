/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDALGALONPREDICT_H
#define PLAYERBOTS_ULDALGALONPREDICT_H

#include "RaidPredictiveHealing.h"

class Player;
class PlayerbotAI;

namespace UldAlgalon
{
struct AlgalonEncounterState;

void AlgalonTickPrediction(AlgalonEncounterState& state, PlayerbotAI* botAI);
Player* AlgalonHealAheadTarget(Player* bot, PredictiveHealing::HealAhead& plan, bool& hold);
Player* AlgalonSpikeHealTarget(Player* bot, PredictiveHealing::SpikeAnswer& answer);
}

#endif
