/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxFight.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace Naxxramas
{
namespace
{
constexpr uint8 MAX_ASSIST_TANKS = 4;
constexpr float RANGE_KEEP_MARGIN = 3.0f;
}

std::vector<Player*> TanksOf(Player* bot, Unit* boss)
{
    std::vector<Player*> tanks;
    auto const add = [&tanks](Player* tank)
    {
        if (tank && std::find(tanks.begin(), tanks.end(), tank) == tanks.end())
            tanks.push_back(tank);
    };

    Player* holder = boss ? HeldBy(boss) : nullptr;
    if (holder && PlayerbotAI::IsTank(holder) && !IsDutyBot(holder))
        add(holder);

    add(EncounterHelpers::GetGroupMainTank(bot));
    for (uint8 index = 0; index < MAX_ASSIST_TANKS; ++index)
        add(EncounterHelpers::GetGroupAssistTank(bot, index));

    return tanks;
}

Player* TankAt(std::vector<Player*> const& tanks, std::size_t place)
{
    return place < tanks.size() ? tanks[place] : nullptr;
}

bool TenPlayers(Player* bot) { return bot->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL; }

bool StandsOff(Player* player)
{
    return !PlayerbotAI::IsTank(player) && (PlayerbotAI::IsRanged(player) || PlayerbotAI::IsHeal(player));
}

bool InSpellRange(Player* bot, Unit* target)
{
    float const margin = CurrentTargetOf(bot) == target ? RANGE_KEEP_MARGIN : 0.0f;
    return bot->IsWithinCombatRange(target, AiOf(bot)->GetRange("spell") + margin);
}
}
