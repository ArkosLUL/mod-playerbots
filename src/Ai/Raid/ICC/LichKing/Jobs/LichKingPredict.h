/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGPREDICT_H
#define PLAYERBOTS_ICCLICHKINGPREDICT_H

#include "LichKingState.h"

namespace IccLichKing
{
bool PredictsHits(IccLichKingPhaseId phase);
bool PredictsSaves(IccLichKingPhaseId phase);
bool BooksSaves(IccLichKingPhaseId phase);
bool HealsWithInstantsOnly(LkState const& st, Player* healer);
bool StandsToHeal(LkState const& st, Player* healer, bool stood);
void UpdatePrediction(LkState& st, Player* bot, Creature* boss, uint32 now);

Player* GetLkHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold);
Player* GetLkSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer);
}

#endif
