/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCNORTHRENDBEASTSTANKS_H
#define PLAYERBOTS_TOCNORTHRENDBEASTSTANKS_H

#include "NorthrendBeastsCommon.h"

namespace ToCNorthrendBeasts
{
struct BeastsState;

std::vector<Player*> GetBeastsTankRoster(Player* bot);
void DealDuties(Player* bot, BeastsState& state, std::array<Creature*, DUTY_COUNT> const& beasts);

BeastsTankDuty DutyOf(Player* bot);
Player* HolderOf(Player* bot, BeastsTankDuty duty);
Creature* BeastOf(Player* bot, BeastsTankDuty duty);
BeastsTankDuty DutyOfBeast(Player* bot, Unit* beast);
template <BeastsTankDuty Duty>
bool HasDuty(Player* bot)
{
    return DutyOf(bot) == Duty;
}
}

#endif
