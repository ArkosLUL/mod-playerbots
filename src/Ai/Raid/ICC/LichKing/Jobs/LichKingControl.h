/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGCONTROL_H
#define PLAYERBOTS_ICCLICHKINGCONTROL_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
void AssignTranquilize(LkState& st, std::vector<Player*> const& members);
void AssignAddHunters(LkState& st, Creature* boss, std::vector<Player*> const& members);
void AssignStuns(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
bool IsLkEnrageAnswered(LkState const& st, Unit* add);
void AssignDistract(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now);
bool LkDistractHolds(LkState const& st, Player* bot, AddInfo const& add, uint32 now);
bool DistractReach(LkState const& st, Player* bot, Position& stand);

uint32 LkReadyStun(Player* member, Unit* target);
uint32 LkReadySlow(Player* member, Unit* target);
uint32 LkReadyInferno(Player* member, Unit* target);
bool LkCastControl(PlayerbotAI* botAI, Unit* target, uint32 spellId);
Unit* GetLkTranquilizeTarget(PlayerbotAI* botAI);
Unit* GetLkStunTarget(PlayerbotAI* botAI, uint32& spellId);
Unit* GetLkDistractTarget(PlayerbotAI* botAI);
}

#endif
