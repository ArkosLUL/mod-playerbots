/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadStands.h"
#include "Creature.h"
#include "KelthuzadChains.h"
#include "KelthuzadHazards.h"
#include "KelthuzadTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include <algorithm>
#include <array>
#include <span>

namespace NaxxKelthuzad
{
namespace
{
constexpr uint32 SPELL_DETONATE_MANA = 27819;

struct Ring
{
    float yards;
    float degrees;
    std::span<uint8 const> order;
};

// keep the order: healers take the first places, and rings of 12 leave 5 and 8 out for the Guardians and the melee
constexpr std::array<uint8, 10> ORDER_OF_12 = {1, 9, 6, 3, 11, 2, 4, 7, 10, 12};
constexpr std::array<uint8, 16> ORDER_OF_16 = {1, 7, 12, 4, 9, 15, 2, 3, 5, 6, 8, 10, 11, 13, 14, 16};
constexpr std::array<uint8, 20> ORDER_OF_20 = {1, 8, 14, 5, 11, 18, 2,  3,  4,  6,
                                               7, 9, 10, 12, 13, 15, 16, 17, 19, 20};
constexpr Ring RING_OF_12 = {24.0f, 30.0f, ORDER_OF_12};
constexpr Ring RING_OF_16 = {28.0f, 22.5f, ORDER_OF_16};
constexpr Ring RING_OF_20 = {33.5f, 18.0f, ORDER_OF_20};

constexpr Point GUARDIAN_PLACE = {3725.5f, -5122.0f};
constexpr float PLACE_TOLERANCE = 1.0f;
constexpr float CAMP_TOLERANCE = 0.5f;
constexpr float ADDS_TOLERANCE = 1.5f;
constexpr float ADDS_MELEE_TOLERANCE = 3.0f;

constexpr float HEALER_YARDS = 5.0f;
constexpr std::array<float, 2> RANGED_YARDS = {9.0f, 14.0f};

constexpr float CAMP_YARDS = 8.2f;
constexpr std::array<float, 3> CAMPS = {104.0f, 256.0f, 180.0f};
constexpr std::size_t REAR_CAMP = 2;
constexpr float OUT_YARDS = 16.5f;
constexpr float OUT_GUARDIAN_SIDE = 142.5f;
constexpr float OUT_FREE_SIDE = 217.5f;

constexpr float DETONATE_STEP = 3.0f;
constexpr float DETONATE_CLEAR = 11.5f;

constexpr float ANCHOR_SHIFT = 0.4f;
constexpr float ANCHOR_TANK_AT_PLACE = 2.0f;
constexpr float ANCHOR_REACH = 8.8f;

bool IsHealer(Player* player) { return StandsOff(player) && PlayerbotAI::IsHeal(player); }
bool IsShooter(Player* player) { return StandsOff(player) && !PlayerbotAI::IsHeal(player); }
bool IsCampMelee(Player* player) { return !StandsOff(player) && !PlayerbotAI::IsTank(player); }
bool Detonating(Player* bot) { return bot->HasAura(SPELL_DETONATE_MANA); }

struct Turn
{
    std::size_t index = 0;
    std::size_t count = 0;
};

Turn TurnOf(Player* bot, bool (*counts)(Player*))
{
    Turn turn;
    for (Player* member : Raiders(bot))
    {
        if (!counts(member))
            continue;

        ++turn.count;
        turn.index += member->GetGUID() < bot->GetGUID() ? 1 : 0;
    }
    return turn;
}

Stand StandAt(Point at, float tolerance) { return Stand{at, tolerance, false, FloorZ(at)}; }

Point FromTankSide(float degrees, float yards)
{
    return Ahead(MIDDLE, Bearing(MIDDLE, TANK_PLACE) + Radians(degrees), yards);
}

Stand AddsPlace(Player* bot)
{
    if (!StandsOff(bot))
        return StandAt(PlayerbotAI::IsTank(bot) ? TANK_PLACE : MIDDLE, ADDS_MELEE_TOLERANCE);

    bool const heals = IsHealer(bot);
    Turn const turn = TurnOf(bot, heals ? &IsHealer : &IsShooter);
    float const yards = heals ? HEALER_YARDS : RANGED_YARDS[turn.index % RANGED_YARDS.size()];
    return StandAt(FromTankSide(360.0f * turn.index / turn.count, yards), ADDS_TOLERANCE);
}

Point RingPlace(Player* bot)
{
    Turn const healers = TurnOf(bot, &IsHealer);
    Turn const shooters = TurnOf(bot, &IsShooter);
    std::size_t const total = healers.count + shooters.count;
    std::size_t index = IsHealer(bot) ? healers.index : healers.count + shooters.index;

    Ring ring = total <= ORDER_OF_12.size() ? RING_OF_12 : total <= ORDER_OF_16.size() ? RING_OF_16 : RING_OF_20;
    if (index >= ring.order.size())
    {
        index -= ring.order.size();
        ring = RING_OF_12;
    }
    return FromTankSide((ring.order[index % ring.order.size()] - 0.5f) * ring.degrees, ring.yards);
}

bool CrowdedAt(Player* bot, Point place)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    return std::any_of(raid.begin(), raid.end(), [=](Player* other)
                       { return other != bot && Distance(At(other), place) < DETONATE_CLEAR; });
}

Stand RangedPlace(Player* bot)
{
    Point const place = RingPlace(bot);
    bool const stepsOut = Detonating(bot) && CrowdedAt(bot, place);
    Point const out = Ahead(MIDDLE, Bearing(MIDDLE, place), Distance(MIDDLE, place) + DETONATE_STEP);
    return StandAt(stepsOut ? out : place, PLACE_TOLERANCE);
}

Point AroundHim(Player* bot, float degrees, float yards)
{
    Stance const& him = KelthuzadStateOf(bot).anchor;
    return Ahead(him.at, him.facing + Radians(degrees), yards);
}

Stand CampPlace(Player* bot)
{
    std::size_t const camp = IsCampMelee(bot) ? TurnOf(bot, &IsCampMelee).index % CAMPS.size() : REAR_CAMP;
    if (!Detonating(bot))
        return StandAt(AroundHim(bot, CAMPS[camp], CAMP_YARDS), CAMP_TOLERANCE);

    bool const guardianSide = CAMPS[camp] < CAMPS[REAR_CAMP] && ViewOf(bot).guardians.empty();
    return StandAt(AroundHim(bot, guardianSide ? OUT_GUARDIAN_SIDE : OUT_FREE_SIDE, OUT_YARDS), PLACE_TOLERANCE);
}

Stand DutyPlace(Player* bot)
{
    if (InAddsPhase(bot))
        return AddsPlace(bot);

    if (HoldsGuardians(bot))
        return StandAt(GUARDIAN_PLACE, PLACE_TOLERANCE);

    if (IsBossTank(bot))
        return StandAt(TANK_PLACE, PLACE_TOLERANCE);

    return StandsOff(bot) ? RangedPlace(bot) : CampPlace(bot);
}

std::optional<Stand> FreePlace(Player* bot)
{
    if (!HoldsPlace(bot) || FissureStep(bot) || WeaverStep(bot) || Controls(bot))
        return std::nullopt;

    Stand const place = DutyPlace(bot);
    return WayBlocked(bot, place.at) ? std::nullopt : std::optional<Stand>(place);
}

char const* DutyOf(Player* bot)
{
    if (Chained(bot))
        return "chained";
    if (Frozen(bot))
        return "frozen";
    if (FissureStep(bot) || WeaverStep(bot))
        return "step";
    if (Controls(bot))
        return "control";
    if (Detonating(bot))
        return "detonate";
    if (HoldsGuardians(bot))
        return "guardians";
    if (IsBossTank(bot))
        return "boss";

    return IsHealer(bot) ? "healer" : StandsOff(bot) ? "ranged" : PlayerbotAI::IsTank(bot) ? "offtank" : "melee";
}
}

bool GoesToTarget(Player* bot)
{
    if (!Fighting(bot) || StandsOff(bot) || HoldsGuardians(bot))
        return false;

    Unit* target = KelthuzadTarget(bot);
    Creature* boss = ViewOf(bot).boss;
    return target && (target != boss || (IsBossTank(bot) && HeldBy(boss) != bot));
}

bool HoldsPlace(Player* bot) { return Fighting(bot) && !GoesToTarget(bot); }

std::optional<Stand> Place(Player* bot)
{
    return Once(ViewOf(bot).place, [bot] { return FreePlace(bot); });
}

void UpdateAnchor(KelthuzadEncounterState& state, Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    Player* tank = HeldBy(boss);
    if (!InFight(bot) || !tank || !PlayerbotAI::IsTank(tank) || boss->isMoving() ||
        Distance(At(boss), At(tank)) > ANCHOR_REACH || Distance(At(boss), state.anchor.at) <= ANCHOR_SHIFT ||
        (IsDutyBot(tank) && Distance(At(tank), TANK_PLACE) > ANCHOR_TANK_AT_PLACE))
        return;

    state.anchor = {At(boss), Bearing(At(boss), At(tank))};
}

void NoteDuty(Player* bot)
{
    if (RaidObs::Active())
        NoteDerived(bot, "kel.duty", DutyOf(bot));
}
}
