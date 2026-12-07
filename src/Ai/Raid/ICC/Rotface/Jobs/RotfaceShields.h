/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACESHIELDS_H
#define PLAYERBOTS_ICCROTFACESHIELDS_H

#include <vector>

#include "RotfaceState.h"

namespace IccRotface
{
bool LittleMergePartner(RfState const& st, Player* carrier, Creature* boss, ObjectGuid& partner);
void UpdateShields(RfState& st, std::vector<Player*> const& members, Creature* boss, uint32 now);
bool CureWaitsForShield(RfState const& st, Player* carrier, uint32 now);
Player* GetRfShieldTarget(PlayerbotAI* botAI, uint32& spellId);
}

#endif
