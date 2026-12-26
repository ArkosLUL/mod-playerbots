/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NOTHFIGHT_H
#define _PLAYERBOT_NOTHFIGHT_H

#include "NaxxFight.h"
#include <array>
#include <optional>
#include <vector>

namespace NaxxNoth
{
using namespace Naxxramas;

inline constexpr std::size_t GUARDIANS = 0;
inline constexpr std::size_t CHAMPIONS = 1;
inline constexpr std::size_t WARRIORS = 2;

struct FightView
{
    Creature* boss = nullptr;
    bool balcony = false;
    std::array<std::vector<Creature*>, 3> adds;
    std::vector<Player*> tanks;
    std::optional<Unit*> pick;
    std::optional<std::optional<Stand>> place;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool IsFightUnit(Unit* unit);
bool Is40PlayerBoss(Creature* boss);

Player* BossTank(Player* bot);
Player* AddTank(Player* bot);
bool OwnsAdds(Player* bot);
bool HeldByTank(Unit* unit);
}

#endif
