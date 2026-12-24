/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAPREDICT_H
#define PLAYERBOTS_ICCSINDRAGOSAPREDICT_H

#include "SindragosaState.h"

namespace IccSindragosa
{
void UpdatePrediction(SgState& st, Player* bot, Creature* boss, uint32 now);

Player* GetSgHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold);
Player* GetSgSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer);
bool CastSgSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer, Player* tank);
}

#endif
