/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGCONTROL_H
#define PLAYERBOTS_ICCLICHKINGCONTROL_H

#include <vector>

#include "LichKingState.h"

class Spell;

namespace IccLichKing
{
void AssignTranquilize(LkState& st, std::vector<Player*> const& members);
void AssignAddHunters(LkState& st, Creature* boss, std::vector<Player*> const& members);
Spell* LkStunnableCast(Unit* add);
bool Shockwaving(Unit* shambling);
void AssignStunKeeper(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
void AssignStuns(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now);
void BreakForWinter(LkState const& st, Creature* boss, std::vector<Player*> const& members, uint32 now);
bool IsLkEnrageAnswered(LkState const& st, Unit* add);
bool IsLkStunKept(PlayerbotAI* botAI);
bool IsLkFuryHeld(PlayerbotAI* botAI);
bool IsLkShockwaveStunDue(PlayerbotAI* botAI);

uint32 LkReadyStun(Player* member, Unit* target, bool now = true);
uint32 LkReadySingleStun(Player* member, Unit* target);
uint32 LkReadyAreaStun(Player* member, Unit* target);
bool LkAreaStunReaches(Player* member, Unit* target, Unit* other, uint32 spellId);
uint32 LkReadyHammer(Player* member, Unit* target, bool now);
uint32 LkReadySlow(Player* member, Unit* target);
uint32 LkReadyInferno(Player* member, Unit* target);
bool LkCastControl(PlayerbotAI* botAI, Unit* target, uint32 spellId);
Unit* GetLkTranquilizeTarget(PlayerbotAI* botAI);
Unit* GetLkStunTarget(PlayerbotAI* botAI, uint32& spellId);
}

#endif
