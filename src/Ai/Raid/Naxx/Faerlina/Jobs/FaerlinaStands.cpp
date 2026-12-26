/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaStands.h"

#include "Creature.h"
#include "FaerlinaEmbrace.h"
#include "FaerlinaRain.h"
#include "FaerlinaTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"

#include <algorithm>

namespace NaxxFaerlina
{
namespace
{
constexpr Point BOSS_TANK_PLACE = {3353.25f, -3612.5f};
constexpr Point WORSHIPPER_PLACE = {3341.5f, -3618.0f};
constexpr Point FOLLOWER_PLACE = {3361.0f, -3617.0f};

constexpr float RANGED_BEARING = 265.0f;
constexpr float RANGED_YARDS = 20.5f;
constexpr float ROW_YARDS = 4.0f;
constexpr float COLUMN_DEGREES = 11.5f;
constexpr std::size_t ROWS = 2;

Stand Slot(Player* bot)
{
    std::vector<Player*> group = Raiders(bot);
    std::erase_if(group, [](Player* member) { return !StandsOff(member); });
    std::sort(group.begin(), group.end(), [](Player* lhs, Player* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
    std::size_t const index = std::find(group.begin(), group.end(), bot) - group.begin();
    std::size_t const columns = (group.size() + ROWS - 1) / ROWS;

    float const column = static_cast<float>(index / ROWS) - static_cast<float>(columns - 1) / 2.0f;
    float const yards = RANGED_YARDS + ROW_YARDS * static_cast<float>(index % ROWS);
    return {Ahead(SPAWN, Radians(RANGED_BEARING + column * COLUMN_DEGREES), yards), STAND_TOLERANCE, false,
            RANGED_FLOOR_Z};
}

std::optional<Stand> DutyPlace(Player* bot)
{
    if (!Fighting(bot) || IsControlPriest(bot))
        return std::nullopt;

    if (StandsOff(bot))
        return Slot(bot);

    if (IsBossTank(bot))
        return HeldBy(ViewOf(bot).boss) == bot
                   ? std::optional<Stand>({BOSS_TANK_PLACE, STAND_TOLERANCE, false, FLOOR_Z})
                   : std::nullopt;

    if (!IsWorshipperTank(bot) && !IsFollowerTank(bot))
        return std::nullopt;

    Point const at = IsWorshipperTank(bot) ? WORSHIPPER_PLACE : FOLLOWER_PLACE;
    return LooseAdd(bot) ? std::nullopt : std::optional<Stand>({at, STAND_TOLERANCE, false, FLOOR_Z});
}
}

std::optional<Stand> Place(Player* bot)
{
    std::optional<Stand> const place = DutyPlace(bot);
    return place && !RainedOn(bot, place->at) ? place : std::nullopt;
}

bool HoldsPlace(Player* bot)
{
    return Fighting(bot) && !IsControlPriest(bot) && (StandsOff(bot) || DutyPlace(bot).has_value());
}

void NoteDuty(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* duty = "free";
    if (IsControlPriest(bot))
        duty = "control";
    else if (IsBossTank(bot))
        duty = "boss";
    else if (IsWorshipperTank(bot))
        duty = "worshippers";
    else if (IsFollowerTank(bot))
        duty = "followers";
    else if (StandsOff(bot))
        duty = "slot";

    NoteDerived(bot, "faerlina.duty", duty);
}
}
