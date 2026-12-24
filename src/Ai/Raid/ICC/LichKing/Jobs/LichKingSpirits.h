/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSPIRITS_H
#define PLAYERBOTS_ICCLICHKINGSPIRITS_H

#include <string>

#include "LichKingState.h"

namespace IccLichKing
{
struct ShamblingWork
{
    AddInfo const* loose = nullptr;
    AddInfo const* rising = nullptr;
    AddInfo const* own = nullptr;
    AddInfo const* coming = nullptr;
    size_t alive = 0;
    bool held = false;
};

bool HumanTankHolds(Player* bot, ObjectGuid const& victim);
bool IsSpiritTank(LkState const& st, ObjectGuid const& guid);
ObjectGuid ShamblingTank(LkState const& st);
ShamblingWork ShamblingsFor(LkState const& st, Player* tank);
SpiritInfo const* HeldSpirit(LkState const& st, Player* bot);
AddInfo const* HeldLeftover(LkState const& st, Player* bot);
void AssignSpirits(LkState& st, Player* bot);
Position GapStand(LkState const& st, LkBotState& bs, Player* bot, std::string& note);
bool MeleeSpiritStand(LkState const& st, Player* bot, Position& out);
Player* GetLkSpiritRedirectTank(PlayerbotAI* botAI);
bool IsLkSpiritRedirectDue(PlayerbotAI* botAI);
}

#endif
