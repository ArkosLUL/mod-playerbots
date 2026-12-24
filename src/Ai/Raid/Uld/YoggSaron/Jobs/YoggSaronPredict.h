/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_YOGGSARONPREDICT_H
#define PLAYERBOTS_YOGGSARONPREDICT_H

#include "RaidPredictiveHealing.h"

class Player;
class PlayerbotAI;

namespace UldYoggSaron
{
struct YoggSaronEncounterState;

void YoggSaronTickPrediction(YoggSaronEncounterState& state, PlayerbotAI* botAI);
bool YoggSaronHealSpellHeld(PlayerbotAI* botAI, uint32 spellId);
Player* YoggSaronHealAheadTarget(PlayerbotAI* botAI, Player* bot, PredictiveHealing::HealAhead& plan, bool& hold);
Player* YoggSaronSpikeHealTarget(PlayerbotAI* botAI, Player* bot, PredictiveHealing::SpikeAnswer& answer);
}

#endif
