/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironStands.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SapphironChill.h"
#include "SapphironFlight.h"
#include "SapphironState.h"
#include <algorithm>
#include <array>
#include <string>

namespace NaxxSapphiron
{
namespace
{
struct FloorPlace
{
    Point at;
    float z;
};

constexpr FloorPlace TANK_PLACE = {{3512.1f, -5274.1f}, 138.1f};
constexpr FloorPlace MELEE_PLACE = {{3510.7f, -5249.1f}, 137.8f};

// keep the order: healers fill it from the front to reach the tank, hunters from the back to clear their minimum range
constexpr std::array<FloorPlace, 17> RING = {{{{3493.0f, -5263.0f}, 138.1f},
                                              {{3491.3f, -5252.3f}, 138.1f},
                                              {{3484.3f, -5270.5f}, 138.0f},
                                              {{3480.9f, -5260.1f}, 137.9f},
                                              {{3493.9f, -5242.3f}, 137.6f},
                                              {{3480.5f, -5249.8f}, 137.9f},
                                              {{3500.6f, -5233.8f}, 137.3f},
                                              {{3496.6f, -5223.0f}, 137.6f},
                                              {{3488.5f, -5230.4f}, 138.0f},
                                              {{3483.2f, -5239.2f}, 138.0f},
                                              {{3473.4f, -5273.2f}, 137.7f},
                                              {{3470.1f, -5262.4f}, 137.7f},
                                              {{3469.3f, -5251.9f}, 137.7f},
                                              {{3470.9f, -5241.4f}, 137.8f},
                                              {{3474.8f, -5231.5f}, 137.9f},
                                              {{3480.7f, -5222.7f}, 137.9f},
                                              {{3488.4f, -5215.4f}, 138.0f}}};

constexpr std::array<FloorPlace, 8> FLIGHT_PLACES = {{{{3513.2f, -5228.8f}, 137.6f},
                                                      {{3510.4f, -5239.1f}, 137.6f},
                                                      {{3516.7f, -5247.6f}, 137.6f},
                                                      {{3527.2f, -5248.0f}, 137.6f},
                                                      {{3522.8f, -5224.6f}, 137.7f},
                                                      {{3503.9f, -5260.4f}, 137.6f},
                                                      {{3511.6f, -5267.6f}, 137.8f},
                                                      {{3499.1f, -5272.3f}, 138.1f}}};

constexpr float PLACE_TOLERANCE = 1.0f;
constexpr float MELEE_TOLERANCE = 3.0f;

template <class Keep>
std::vector<Player*> ByGuid(Player* bot, Keep const& keep)
{
    std::vector<Player*> group = Raiders(bot);
    std::erase_if(group, [&keep](Player* member) { return !keep(member); });
    std::sort(group.begin(), group.end(), [](Player* lhs, Player* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });
    return group;
}

void Append(std::vector<Player*>& line, std::vector<Player*> const& more)
{
    line.insert(line.end(), more.begin(), more.end());
}

std::size_t IndexIn(std::vector<Player*> const& line, Player* bot)
{
    return std::find(line.begin(), line.end(), bot) - line.begin();
}

bool IsHunter(Player* player) { return StandsOff(player) && player->getClass() == CLASS_HUNTER; }

std::vector<Player*> FrontOfRing(Player* bot)
{
    std::vector<Player*> line = ByGuid(bot, [](Player* member) { return PlayerbotAI::IsHeal(member) && StandsOff(member); });
    Append(line, ByGuid(bot, [](Player* member)
                        { return StandsOff(member) && !PlayerbotAI::IsHeal(member) && !IsHunter(member); }));
    return line;
}

FloorPlace const& RingPlace(Player* bot)
{
    if (IsHunter(bot))
        return RING[RING.size() - 1 - IndexIn(ByGuid(bot, &IsHunter), bot) % RING.size()];

    return RING[IndexIn(FrontOfRing(bot), bot) % RING.size()];
}

FloorPlace const& FlightPlace(Player* bot)
{
    std::vector<Player*> line =
        ByGuid(bot, [](Player* member) { return !StandsOff(member) && !PlayerbotAI::IsTank(member); });
    Append(line, ByGuid(bot, [](Player* member) { return PlayerbotAI::IsTank(member); }));
    std::size_t const index = IndexIn(line, bot);
    return index < FLIGHT_PLACES.size()
               ? FLIGHT_PLACES[index]
               : RING[(FrontOfRing(bot).size() + index - FLIGHT_PLACES.size()) % RING.size()];
}

bool OnGround(Player* bot)
{
    SapphironPhase const phase = SapphironStateOf(bot).phase;
    return phase != SapphironPhase::WalkHome && phase != SapphironPhase::Bolts && phase != SapphironPhase::Hide;
}

std::optional<Stand> DutyPlace(Player* bot)
{
    if (!Fighting(bot) || Hides(bot) || TakesHim(bot))
        return std::nullopt;

    bool const meleeStack = OnGround(bot) && !StandsOff(bot) && !IsBossTank(bot);
    FloorPlace const& place = StandsOff(bot)    ? RingPlace(bot)
                              : !OnGround(bot)  ? FlightPlace(bot)
                              : IsBossTank(bot) ? TANK_PLACE
                                                : MELEE_PLACE;
    return Stand{place.at, meleeStack ? MELEE_TOLERANCE : PLACE_TOLERANCE, false, place.z};
}
}

bool HoldsHim(Player* bot) { return IsBossTank(bot) && OnGround(bot) && !TakesHim(bot); }

bool TakesHim(Player* bot)
{
    if (!IsBossTank(bot) || !OnGround(bot))
        return false;

    Player* holder = HeldBy(ViewOf(bot).boss);
    return holder ? holder != bot : SapphironStateOf(bot).flights == 0u;
}

bool HoldsPlace(Player* bot) { return Fighting(bot) && !TakesHim(bot); }

std::optional<Stand> Place(Player* bot)
{
    std::optional<Stand> const place = DutyPlace(bot);
    bool const waits = place && !HoldsHim(bot) && (ChillStep(bot) || InChill(SapphironStateOf(bot), place->at));
    return waits ? std::nullopt : place;
}

void NoteDuty(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* duty = "melee";
    if (Hides(bot))
        duty = Frozen(bot) ? "frozen" : "hide";
    else if (ChillStep(bot))
        duty = "chill";
    else if (IsBossTank(bot))
        duty = "boss";
    else if (StandsOff(bot))
        duty = PlayerbotAI::IsHeal(bot) ? "healer" : "ranged";

    NoteDerived(bot, "sapphiron.duty", duty);
}
}
