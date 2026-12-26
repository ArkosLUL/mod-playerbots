/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSCROWDCONTROL_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSCROWDCONTROL_H

#include <vector>

#include "FactionChampionsState.h"
#include "FactionChampionsWalk.h"

class Player;
class SpellInfo;
class Unit;

namespace ToCFactionChampionsFight
{
uint32 PlayerCcAura(Unit* unit, int32* leftMs = nullptr);
void UpdateCcAuras(FactionChampionsState& state);
void UpdateCcDuties(FactionChampionsState& state, Player* bot, std::vector<Player*> const& members, uint32 now);

SpellAt<uint32> CcOrder(Player* bot);
bool WalkToCrowdControl(ChampionsWalk& walk, Player* bot);
bool HasCcDuty(Player* member);
bool IsCcProtected(Player* bot, Unit* unit);

SpellInfo const* CastAt(Player* member, ObjectGuid target);
bool HeldByBreakableCc(Unit* unit);
bool BreaksOnDamage(uint32 spellId);
bool CarriesGroupDot(Unit* unit);
bool CycloneBot(Player* player);
bool RangedDruid(Player* player);
bool CatCaster(Player* player, bool rangedDruid, uint32 spellId);
}

#endif
