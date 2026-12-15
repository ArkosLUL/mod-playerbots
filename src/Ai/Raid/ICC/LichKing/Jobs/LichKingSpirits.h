/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSPIRITS_H
#define PLAYERBOTS_ICCLICHKINGSPIRITS_H

#include "LichKingState.h"

namespace IccLichKing
{
int SpiritTankIndex(LkState const& st, ObjectGuid const& guid);
SpiritInfo const* HeldSpirit(LkState const& st);
AddInfo const* HeldLeftover(LkState const& st);
void AssignSpirits(LkState& st, Player* bot);
Position SpiritTankStand(LkState const& st, Player* bot, size_t index);
bool MeleeSpiritStand(LkState const& st, Position& out);
Player* GetLkSpiritRedirectTank(PlayerbotAI* botAI);
bool IsLkSpiritRedirectDue(PlayerbotAI* botAI);
}

#endif
