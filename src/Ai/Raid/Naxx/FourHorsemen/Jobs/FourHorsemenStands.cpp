/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenStands.h"
#include "Creature.h"
#include "FourHorsemenBaiters.h"
#include "FourHorsemenSpread.h"
#include "FourHorsemenTanks.h"
#include "FourHorsemenTargets.h"
#include "FourHorsemenZones.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RaidWaitingPlaces.h"
#include <algorithm>
#include <tuple>

namespace NaxxFourHorsemen
{
namespace
{
constexpr Point FRONT_HEALER_PLACE = {2563.5f, -2994.5f};
constexpr Point LADY_HEALER_PLACE = {2490.0f, -2960.0f};
constexpr float HEALER_TOLERANCE = 4.0f;
constexpr Point SIR_IN_SIGHT = {2518.0f, -2914.0f};

constexpr float STACK_BEHIND = 2.5f;
constexpr float HUNTER_AHEAD = 9.0f;
constexpr float STACK_TOLERANCE = 1.5f;

enum class HealerJob : uint8
{
    Front,
    Stack,
    Middle
};

bool Rests(Player* bot) { return HorsemenStateOf(bot).resting.count(bot->GetGUID()); }

HealerJob JobOf(Player* bot)
{
    HorsemenState const& state = HorsemenStateOf(bot);
    std::vector<Player*> healers = LivingRaiders(bot);
    std::erase_if(healers, [&state](Player* member)
                  { return !IsDutyBot(member) || !PlayerbotAI::IsHeal(member) || SeatOf(state, member); });
    std::sort(healers.begin(), healers.end(),
              [](Player* lhs, Player* rhs)
              {
                  return std::make_tuple(lhs->getClass() != CLASS_PALADIN, lhs->GetGUID()) <
                         std::make_tuple(rhs->getClass() != CLASS_PALADIN, rhs->GetGUID());
              });
    std::size_t const index = std::find(healers.begin(), healers.end(), bot) - healers.begin();
    std::size_t const inTheMiddle = IsRaid25Man(bot) ? 2 : 0;
    if (!index)
        return HealerJob::Front;

    return index + inTheMiddle >= healers.size() ? HealerJob::Middle : HealerJob::Stack;
}

Stand StackPlace(Player* bot)
{
    Stance const& thane = HorsemenStateOf(bot).stack;
    bool const shootsFromAfar = bot->getClass() == CLASS_HUNTER;
    return OnFloor(Ahead(thane.at, thane.facing, shootsFromAfar ? HUNTER_AHEAD : -STACK_BEHIND), STACK_TOLERANCE);
}

Stand HealerPlace(Player* bot)
{
    HealerJob const job = JobOf(bot);
    if (job == HealerJob::Middle)
        return InTheMiddle();

    if (InStage(bot, Stage::Lady))
        return OnFloor(LADY_HEALER_PLACE, HEALER_TOLERANCE);

    return job == HealerJob::Stack && ViewOf(bot).thane ? StackPlace(bot)
                                                        : OnFloor(FRONT_HEALER_PLACE, HEALER_TOLERANCE);
}

std::optional<Stand> TankDutyPlace(Player* bot)
{
    if (InStage(bot, Stage::Front))
        return TankPlace(bot);

    bool const isFirst = Lowest(ViewOf(bot).tanks, &IsDutyBot, [](Player*) { return 0; }) == bot;
    return isFirst ? std::optional<Stand>(NearestToHim(bot, ViewOf(bot).lady)) : std::nullopt;
}

std::optional<Stand> DutyPlace(Player* bot)
{
    if (Rests(bot))
        return InTheMiddle();

    if (InStage(bot, Stage::Zeliek))
        return SpreadPlace(bot);

    if (PlayerbotAI::IsTank(bot))
        return TankDutyPlace(bot);

    if (PlayerbotAI::IsHeal(bot))
        return HealerPlace(bot);

    return ViewOf(bot).thane ? std::optional<Stand>(StackPlace(bot)) : std::nullopt;
}

std::optional<Stand> PlaceInSight(Player* bot)
{
    Unit* target = HorsemenTarget(bot);
    if (!target || bot->IsWithinLOSInMap(target))
        return std::nullopt;

    if (target == ViewOf(bot).sir)
        return OnFloor(SIR_IN_SIGHT);

    return OnFloor(target == ViewOf(bot).lady ? LADY_HEALER_PLACE : FRONT_HEALER_PLACE, HEALER_TOLERANCE);
}

bool HealsFromTheMiddle(Player* bot)
{
    return PlayerbotAI::IsHeal(bot) && !SeatOf(HorsemenStateOf(bot), bot) && JobOf(bot) == HealerJob::Middle;
}

bool WaitsBeforeSir(Player* bot)
{
    if (!InStage(bot, Stage::Zeliek) || Rests(bot) || !StillWalks(bot))
        return false;

    if (!HorsemenStateOf(bot).toSir)
        return true;

    std::vector<Player*> const raid = LivingRaiders(bot);
    return HealsFromTheMiddle(bot) &&
           std::any_of(raid.begin(), raid.end(),
                       [](Player* member)
                       {
                           return PlayerbotAI::IsHeal(member) && !HealsFromTheMiddle(member) && !Rests(member) &&
                                  StillWalks(member);
                       });
}

char const* DutyOf(Player* bot)
{
    if (Rests(bot))
        return "rest";
    if (Creature* bait = BaitOf(bot))
        return bait == ViewOf(bot).lady ? "bait lady" : "bait sir";
    if (InStage(bot, Stage::Zeliek))
        return StandsOff(bot) ? "slot" : HorsemenStateOf(bot).heap.count(bot->GetGUID()) ? "heap" : "reserve";
    if (Creature* own = OwnBoss(bot))
        return own == ViewOf(bot).thane ? "thane" : "baron";
    if (!PlayerbotAI::IsHeal(bot))
        return "damage";

    HealerJob const job = JobOf(bot);
    return job == HealerJob::Front ? "front healer" : job == HealerJob::Middle ? "rear healer" : "stack healer";
}
}

std::optional<Stand> HomeOf(Player* bot)
{
    if (!Fighting(bot))
        return std::nullopt;

    return Once(ViewOf(bot).place,
                [bot]
                {
                    if (std::optional<Stand> const bait = BaitPlace(bot))
                        return bait;

                    std::optional<Stand> const duty = DutyPlace(bot);
                    return duty ? duty : PlaceInSight(bot);
                });
}

std::optional<Stand> BaitStand(Player* bot) { return ZoneStep(bot) ? std::nullopt : BaitPlace(bot); }

std::optional<Stand> Place(Player* bot)
{
    return ZoneStep(bot) || BaitPlace(bot) || WaitsBeforeSir(bot) ? std::nullopt : HomeOf(bot);
}

bool HoldsPlace(Player* bot) { return ZoneStep(bot) || HomeOf(bot) || WaitsBeforeSir(bot); }

std::optional<Position> HorsemenWaitingSpot(PlayerbotAI* botAI, Creature* /*thane*/)
{
    Player* bot = botAI->GetBot();
    std::optional<Stand> stand = StagePlace(bot);
    if (!stand && (PlayerbotAI::IsTank(bot) || RaidWaitsWithArmy(bot)))
        return std::nullopt;

    if (!stand)
        stand = PlayerbotAI::IsHeal(bot) && JobOf(bot) == HealerJob::Front ? OnFloor(FRONT_HEALER_PLACE)
                                                                           : StackPlace(bot);

    return Position(stand->at.x, stand->at.y, FLOOR_Z);
}

void NoteDuty(Player* bot)
{
    if (RaidObs::Active())
        NoteDerived(bot, "horsemen.duty", DutyOf(bot));
}
}
