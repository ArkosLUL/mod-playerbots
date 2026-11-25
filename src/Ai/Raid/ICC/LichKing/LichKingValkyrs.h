/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGVALKYRS_H
#define PLAYERBOTS_ICCLICHKINGVALKYRS_H

#include <string>
#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
Creature* CarrierOf(LateState const& st, Player* bot, ObjectGuid const& guid);
void UpdateValkyrs(LateState& st, Player* bot, std::vector<Player*> const& members, IccLichKingPhaseId phase,
                   uint32 now);
void UpdateChase(LateState const& st, LateBot& bs, Player* bot, IccLichKingPhaseId phase);
void ValkyrDuty(LateState const& st, LateBot& bs, Player* bot, IccLichKingPhaseId phase, std::string& note);

Unit* GetLkSiphonTauntTarget(PlayerbotAI* botAI);
void NoteLkSiphonTaunt(PlayerbotAI* botAI, Unit* valkyr);

Unit* GetLkValkyrControl(PlayerbotAI* botAI, uint32& spellId, bool& stun);
void NoteLkValkyrControl(PlayerbotAI* botAI, Unit* valkyr, bool stun);
}

#endif
