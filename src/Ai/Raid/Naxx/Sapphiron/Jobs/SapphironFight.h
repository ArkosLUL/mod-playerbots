/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SAPPHIRONFIGHT_H
#define _PLAYERBOT_SAPPHIRONFIGHT_H

#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxSapphiron
{
using namespace Naxxramas;

inline constexpr float FLOOR_TOP_Z = 138.1f;

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Player*> tanks;
    std::optional<std::optional<Stand>> hide;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool IsBossTank(Player* bot);
bool IsSmallRaid(Player* bot);
bool VictimsGiveCover(Player* bot);
bool Frozen(Player const* player);
}

#endif
