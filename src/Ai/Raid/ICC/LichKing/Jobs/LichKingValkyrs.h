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
constexpr uint32 SPELL_LK_DISENGAGE = 781;
constexpr uint32 SPELL_LK_BLINK = 1953;
constexpr float HEROIC_DROP_PCT = 50.0f;
constexpr float DEALER_DPS = 10000.0f;
constexpr int32 PUSH_PCT = 41;
constexpr uint32 CARRIERS_25 = 3;
constexpr uint32 CARRIERS_10 = 1;

Creature* CarrierOf(LateState const& st, Player* bot, ObjectGuid const& guid);
Creature* FocusFor(LateState const& st, Player* bot);
Creature* EarlyFor(LateState const& st, Player* bot);
bool IsWaveToFree(LateState const& st);
void UpdateValkyrs(LateState& st, Player* bot, Creature* boss, std::vector<Player*> const& members,
                   IccLichKingPhaseId phase, uint32 now);
void UpdateChase(LateState const& st, LateBot& bs, Player* bot, IccLichKingPhaseId phase);
void ValkyrDuty(LateState const& st, LateBot& bs, Player* bot, IccLichKingPhaseId phase, std::string& note);
void EdgeDuty(LateState const& st, LateBot& bs, Player* bot, Position const* home, IccLichKingPhaseId phase,
              uint32 now);

bool IsLkWaveStunHeld(PlayerbotAI* botAI);
Unit* GetLkSiphonTauntTarget(PlayerbotAI* botAI);
Unit* GetLkValkyrControl(PlayerbotAI* botAI, uint32& spellId, bool& stun);
uint32 GetLkEdgeCast(PlayerbotAI* botAI, Position& home);
}

#endif
