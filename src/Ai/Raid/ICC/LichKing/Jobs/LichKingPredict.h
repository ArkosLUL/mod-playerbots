/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGPREDICT_H
#define PLAYERBOTS_ICCLICHKINGPREDICT_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
bool PredictsHits(IccLichKingPhaseId phase);
void UpdatePrediction(LkState& st, Player* bot, Creature* boss, uint32 now);

Player* GetLkHealAhead(PlayerbotAI* botAI, HealAhead& plan, bool& hold);
void NoteLkHealAhead(PlayerbotAI* botAI, HealAhead const& plan);
Player* GetLkSpikeHeal(PlayerbotAI* botAI, SpikeAnswer& answer);
void NoteLkSpikeHeal(PlayerbotAI* botAI, SpikeAnswer const& answer);
}

#endif
