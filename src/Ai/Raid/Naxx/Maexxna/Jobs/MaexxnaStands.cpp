/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaStands.h"

#include "Creature.h"
#include "MaexxnaCocoons.h"
#include "MaexxnaPoison.h"
#include "MaexxnaTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"

#include <algorithm>

namespace NaxxMaexxna
{
namespace
{
constexpr float BOSS_TANK_FLOOR_Z = 302.6f;
constexpr float RANGED_FLOOR_Z = 294.4f;
constexpr Point HEALER_PLACE = {3517.0f, -3897.0f};
constexpr float HEALER_FLOOR_Z = 294.6f;
constexpr Point SPIDERLING_PLACE = {3519.5f, -3887.0f};
constexpr float SPIDERLING_FLOOR_Z = 294.5f;

constexpr float GROUP_RING = 3.0f;
constexpr float SLOT_TOLERANCE = 1.0f;
constexpr float MELEE_TOLERANCE = 3.0f;

Point Slot(Player* bot)
{
    std::vector<Player*> group = Raiders(bot);
    bool const heals = PlayerbotAI::IsHeal(bot);
    std::erase_if(group, [heals](Player* member) { return !StandsOff(member) || PlayerbotAI::IsHeal(member) != heals; });
    std::sort(group.begin(), group.end(), [](Player* lhs, Player* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
    std::size_t const index = std::find(group.begin(), group.end(), bot) - group.begin();
    float const bearing = 2.0f * RAID_PI * static_cast<float>(index) / static_cast<float>(group.size());
    return Ahead(heals ? HEALER_PLACE : RANGED_PLACE, bearing, GROUP_RING);
}

std::optional<Stand> DutyPlace(Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    if (!boss)
        return std::nullopt;

    if (IsBossTank(bot))
        return HeldBy(boss) == bot
                   ? std::optional<Stand>({BOSS_TANK_PLACE, STAND_TOLERANCE, false, BOSS_TANK_FLOOR_Z})
                   : std::nullopt;

    if (IsSpiderTank(bot) && SpiderlingsDue(bot))
        return LooseSpiderling(bot)
                   ? std::nullopt
                   : std::optional<Stand>({SPIDERLING_PLACE, STAND_TOLERANCE, false, SPIDERLING_FLOOR_Z});

    if (StandsOff(bot))
        return Stand{Slot(bot), SLOT_TOLERANCE, false, PlayerbotAI::IsHeal(bot) ? HEALER_FLOOR_Z : RANGED_FLOOR_Z};

    return AtHerSpawn(boss) ? std::optional<Stand>({MELEE_PLACE, MELEE_TOLERANCE, false, MELEE_FLOOR_Z}) : std::nullopt;
}

bool WalksForDuty(Player* bot) { return IsCrew(bot) || TotemStand(bot); }
}

std::optional<Stand> Place(Player* bot) { return WalksForDuty(bot) ? std::nullopt : DutyPlace(bot); }

bool HoldsPlace(Player* bot) { return DutyPlace(bot) || WalksForDuty(bot); }

std::optional<Position> MaexxnaWaitingSpot(PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    if (!StandsOff(bot))
        return std::nullopt;

    Point const slot = Slot(bot);
    return Position(slot.x, slot.y, boss->GetPositionZ());
}

void NoteDuty(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* duty = "melee";
    if (IsBossTank(bot))
        duty = "boss";
    else if (IsSpiderTank(bot) && SpiderlingsDue(bot))
        duty = "spiderlings";
    else if (IsCrew(bot))
        duty = "cocoon";
    else if (StandsOff(bot))
        duty = PlayerbotAI::IsHeal(bot) ? "healer" : "ranged";

    NoteDerived(bot, "maexxna.duty", duty);
}
}
