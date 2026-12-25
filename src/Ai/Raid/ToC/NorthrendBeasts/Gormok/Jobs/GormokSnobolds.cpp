/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GormokSnobolds.h"

#include <algorithm>
#include <utility>

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 SPELL_SNOBOLLED = 66406;
constexpr float SNOBOLD_SEARCH_RADIUS = 200.0f;
constexpr float SNOBOLD_PICK_REACH_MARGIN = 2.0f;
constexpr std::size_t GORMOK_SNOBOLDS_LEFT = 2;
constexpr float CARRIER_AIM_INSET = 3.0f;
constexpr float CARRIER_KEEP_INSET = 1.0f;

enum SnoboldRider : uint8
{
    RIDER_HEAL,
    RIDER_RANGED,
    RIDER_MELEE,
    RIDER_TANK,
    RIDER_NONE
};
constexpr std::array<char const*, 5> RIDER_NAMES = {"heal", "ranged", "melee", "tank", "free"};

std::vector<Creature*> const& SnoboldsOf(Player* bot)
{
    static uint32 const vassal = static_cast<uint32>(ToCNpcs::NPC_SNOBOLD_VASSAL);
    static RaidCreatureList list(ARENA_CENTER, SNOBOLD_SEARCH_RADIUS, {vassal});
    return Once(ViewOf(bot).snobolds, [bot] { return list.All(bot, {vassal}); });
}

Player* RiderOf(Creature* snobold)
{
    Unit* base = snobold->GetVehicleBase();
    Player* rider = base ? base->ToPlayer() : nullptr;
    return rider && rider->IsAlive() ? rider : nullptr;
}

SnoboldRider KindOf(Player* rider)
{
    if (!rider)
        return RIDER_NONE;

    if (IsBeastsTank(rider))
        return RIDER_TANK;

    return PlayerbotAI::IsHeal(rider) ? RIDER_HEAL : PlayerbotAI::IsRanged(rider) ? RIDER_RANGED : RIDER_MELEE;
}

bool CarriesSnobold(Player* bot)
{
    auto const rides = [bot](Creature* snobold) { return RiderOf(snobold) == bot; };
    return Once(ViewOf(bot).carriesSnobold,
                [&] { return bot->HasAura(SPELL_SNOBOLLED) || std::ranges::any_of(SnoboldsOf(bot), rides); });
}

bool LeavesLastSnobolds(Player* bot, Unit* gormok)
{
    return gormok->GetHealthPct() <= GORMOK_SNOBOLD_LEAVE_HEALTH_PCT && !ViewOf(bot).dreadscaleCame &&
           SnoboldsOf(bot).size() <= GORMOK_SNOBOLDS_LEFT;
}

Creature* GormokForBackline(Player* bot)
{
    BeastsView const& view = ViewOf(bot);
    return !view.tank && (view.heal || view.ranged) ? view.engaged[GORMOK] : nullptr;
}
}

bool BringsSnoboldToMelee(Player* bot, Unit* gormok)
{
    return CarriesSnobold(bot) &&
           (KindOf(bot) != RIDER_RANGED || gormok->GetHealthPct() <= GORMOK_SNOBOLD_CALL_IN_HEALTH_PCT ||
            !LeavesLastSnobolds(bot, gormok));
}

Unit* SnoboldPick(Player* bot)
{
    BeastsView const& view = ViewOf(bot);
    if (view.tank || view.heal)
        return nullptr;

    Creature* gormok = view.engaged[GORMOK];
    bool const leaveLast = gormok && LeavesLastSnobolds(bot, gormok);
    bool const meleeOnLast =
        leaveLast && !view.ranged && gormok->GetHealthPct() <= GORMOK_SNOBOLD_MELEE_HEALTH_PCT;
    bool const reachGated = gormok && view.ranged;
    float const range = AiOf(bot)->GetRange("spell");
    Unit* current = reachGated ? CurrentTargetOf(bot) : nullptr;
    bool left = false;
    bool outOfReach = false;
    auto const takes = [&](Creature* snobold)
    {
        Player* rider = RiderOf(snobold);
        if (!rider && (gormok || snobold->GetVehicleBase() || !snobold->IsInCombat()))
            return false;

        SnoboldRider const kind = KindOf(rider);
        if (leaveLast && kind != RIDER_HEAL &&
            !(meleeOnLast && rider->GetExactDist2d(gormok) <= PlayerMeleeRange(GORMOK_COMBAT_REACH)))
        {
            left = true;
            return false;
        }

        if (!reachGated)
            return true;

        if (kind == RIDER_MELEE || kind == RIDER_TANK)
            return false;

        bool const inReach =
            bot->IsWithinCombatRange(snobold, snobold == current ? range : range - SNOBOLD_PICK_REACH_MARGIN);
        outOfReach = outOfReach || !inReach;
        return inReach;
    };
    Creature* pick = Lowest(SnoboldsOf(bot), takes, [](Creature* snobold)
                            { return std::pair(KindOf(RiderOf(snobold)), snobold->GetGUID().GetRawValue()); });
    if (RaidObs::Active())
    {
        Player* rider = pick ? RiderOf(pick) : nullptr;
        std::string note = left ? "left" : outOfReach ? "far" : "none";
        if (pick)
            note = RaidObs::DescribeAssignment(rider ? rider->GetGUID() : pick->GetGUID()) + " " +
                   RIDER_NAMES[KindOf(rider)];
        NoteDerived(bot, "nb.snobold", note);
    }
    return pick;
}

Creature* GormokForCarrier(Player* bot)
{
    Creature* gormok = GormokForBackline(bot);
    return gormok && BringsSnoboldToMelee(bot, gormok) ? gormok : nullptr;
}

Creature* GormokForStompCaster(Player* bot)
{
    Creature* gormok = GormokForBackline(bot);
    return gormok && !BringsSnoboldToMelee(bot, gormok) ? gormok : nullptr;
}

bool BringSnoboldToMelee(BeastsWalkAction& walk, Player* bot)
{
    Creature* gormok = GormokForCarrier(bot);
    if (!gormok || bot->GetExactDist2d(gormok) <= GORMOK_CARRIER_MELEE_RANGE)
        return walk.Stop();

    Position const* spot = walk.WalkInFlight();
    if (spot && gormok->GetExactDist2d(spot) <= GORMOK_CARRIER_MELEE_RANGE - CARRIER_KEEP_INSET)
        return true;

    return walk.WalkTo(Offset(*gormok, gormok->GetAngle(bot), GORMOK_CARRIER_MELEE_RANGE - CARRIER_AIM_INSET));
}
}
