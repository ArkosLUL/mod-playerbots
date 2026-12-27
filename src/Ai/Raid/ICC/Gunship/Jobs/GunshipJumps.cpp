/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipJumps.h"
#include "Group.h"
#include "GunshipBoarding.h"
#include "GunshipCannons.h"
#include "GunshipHazards.h"
#include "ICCEncounterGate.h"
#include "InstanceScript.h"
#include "Item.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "Transport.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace IccGunship
{
namespace
{
constexpr uint32 GSB_TANK_LAST_MS = 10000;
constexpr uint32 GSB_LAUNCH_MS = 600;
constexpr uint32 GSB_JUMP_LOST_MS = 12000;
constexpr float GSB_JUMP_REACH = 39.5f;
constexpr float GSB_JUMP_PLANNED = 39.2f;
constexpr float GSB_OFF_DECK = 3.5f;
constexpr float GSB_LANDING_CLEAR = 12.0f;
constexpr float GSB_BEHIND_CAPTAIN = 6.0f;
constexpr float GSB_PLACE_SPACING = 1.25f;
constexpr float GSB_MELEE_WALK_END = 5.0f;
constexpr float GSB_WALK_AFTER_WEIGHT = 1.05f;
constexpr float GSB_FLIGHT_WEIGHT = 0.01f;

struct GsbGoal
{
    Position spot;
    float within = 0.0f;
    bool set = false;
};

struct GsbCrossing
{
    Position launch;
    Position landing;
    bool here = false;
};

bool CanRocket(Player* bot) { return GsbHasRocketPack(bot) && bot->HasAura(SPELL_ROCKET_PACK_USEABLE); }

GsbDeck WantedDeck(GsbState const& state, GsbSide const& side, Player* bot, GsbBoard board)
{
    if (board == GsbBoard::Go)
        return GsbDeck::Enemy;

    if ((board == GsbBoard::Back || board == GsbBoard::Retreat) && DutyIn(state, bot) == GsbDuty::BoardTank &&
        GsbDeckOf(side, bot) == GsbDeck::Enemy && OthersOnEnemyDeck(bot, side) &&
        getMSTimeDiff(state.releasedMs, getMSTime()) < GSB_TANK_LAST_MS)
        return GsbDeck::Enemy;

    return GsbDeck::Home;
}

GsbFlight const* FlightOf(GsbState const& state, Player* bot)
{
    auto const found = state.flights.find(bot->GetGUID());
    return found != state.flights.end() ? &found->second : nullptr;
}

bool OffDeck(Player* bot, GsbSide const& side)
{
    float const y = bot->GetPositionY();
    return bot->GetPositionZ() > side.deckZ + GSB_OFF_DECK ||
           (y > std::min(side.homeBoundY, side.enemyBoundY) && y < std::max(side.homeBoundY, side.enemyBoundY));
}

bool Airborne(GsbState const& state, GsbSide const& side, Player* bot)
{
    if (bot->HasAura(SPELL_GSB_ROCKET_PACK_FLIGHT) || GsbDeckOf(side, bot) == GsbDeck::Gap || GsbOverGap(bot, side))
        return true;

    GsbFlight const* flight = FlightOf(state, bot);
    return flight && (!flight->flew || OffDeck(bot, side));
}

bool StoppedInAir(GsbState const& state, GsbSide const& side, Player* bot)
{
    if (bot->HasAura(SPELL_GSB_ROCKET_PACK_FLIGHT) || bot->isMoving() || bot->GetVehicle() ||
        GsbDeckOf(side, bot) == GsbDeck::Falling)
        return false;

    GsbFlight const* flight = FlightOf(state, bot);
    return GsbOverGap(bot, side) || (flight && flight->flew && OffDeck(bot, side));
}

bool KillsMage(GsbState const& state, Player* bot)
{
    GsbDuty const duty = DutyIn(state, bot);
    return (duty == GsbDuty::Boarder || duty == GsbDuty::Cannon) && !IsRangedDpsPlayer(bot);
}

bool ClearOfCaptain(Creature* captain, Position const& place)
{
    if (!captain)
        return true;

    Unit* victim = captain->GetVictim();
    if (victim && victim->GetExactDist2d(place) < GSB_LANDING_CLEAR)
        return false;

    float const gap = captain->GetExactDist2d(place);
    return gap >= GSB_LANDING_CLEAR ||
           (victim && gap >= GSB_BEHIND_CAPTAIN && !captain->HasInArc(static_cast<float>(M_PI), &place));
}

std::vector<Position> LandingsOn(GsbState const& state, GsbSide const& side, Player* bot, GsbDeck to)
{
    if (to == GsbDeck::Home)
        return side.homePlaces;

    if (DutyIn(state, bot) == GsbDuty::BoardTank)
    {
        Position spot;
        if (GsbShipSpot(Ship(bot, state.enemyShip), side.tankSpot, spot))
            return {spot, side.landing};
    }

    if (IsRangedDpsPlayer(bot))
        return side.rangedPlaces;

    return KillsMage(state, bot) ? side.enemyPlaces : std::vector<Position>{side.landing};
}

bool Taken(GsbState const& state, Player* bot, Position const& place)
{
    uint32 const now = getMSTime();
    for (auto const& [guid, flight] : state.flights)
        if (guid != bot->GetGUID() && getMSTimeDiff(flight.startMs, now) < GSB_JUMP_LOST_MS &&
            flight.landing.GetExactDist2d(place) < GSB_PLACE_SPACING)
            return true;

    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member != bot && member->IsAlive() && member->IsInWorld() &&
            member->GetMap() == bot->GetMap() && !member->GetVehicle() &&
            member->GetExactDist2d(place) < GSB_PLACE_SPACING)
            return true;
    }

    return false;
}

std::vector<Position> OpenLandings(PlayerbotAI* botAI, GsbState const& state, GsbSide const& side, GsbDeck to)
{
    Player* bot = botAI->GetBot();
    std::vector<Position> dry;
    for (Position const& place : LandingsOn(state, side, bot, to))
        if (!SpotUnderRocket(botAI, place))
            dry.push_back(place);

    std::vector<Position> safe = dry;
    if (to == GsbDeck::Enemy && DutyIn(state, bot) != GsbDuty::BoardTank)
    {
        Creature* captain = AliveCreature(bot, state.captain);
        safe.erase(std::remove_if(safe.begin(), safe.end(), [captain](Position const& place)
                                  { return !ClearOfCaptain(captain, place); }), safe.end());
        if (safe.empty() && !GsbLandingClear(state, side, bot))
            safe = dry;
    }

    std::vector<Position> open;
    for (Position const& place : safe)
        if (!Taken(state, bot, place))
            open.push_back(place);

    return open.empty() ? safe : open;
}

std::vector<Position> OpenLaunches(PlayerbotAI* botAI, GsbState const& state, GsbSide const& side, GsbDeck from)
{
    Player* bot = botAI->GetBot();
    std::vector<Position> places = from == GsbDeck::Home ? side.homePlaces : side.enemyPlaces;
    if (from == GsbDeck::Enemy)
        places.push_back(side.landing);

    std::vector<Position> dry;
    std::vector<Position> open;
    for (Position const& place : places)
    {
        if (SpotUnderRocket(botAI, place))
            continue;

        dry.push_back(place);
        bool const reserved = std::any_of(state.stands.begin(), state.stands.end(), [bot, &place](auto const& entry)
                                          { return entry.first != bot->GetGUID() &&
                                                   entry.second.kind == GsbStandKind::Launch &&
                                                   entry.second.spot.GetExactDist2d(place) < GSB_PLACE_SPACING; });
        if (!reserved)
            open.push_back(place);
    }

    return open.empty() ? dry : open;
}

GsbGoal GoalOn(GsbState const& state, GsbSide const& side, Player* bot, GsbDeck to)
{
    GsbGoal goal;
    bool const melee = KillsMage(state, bot);
    bool const tank = DutyIn(state, bot) == GsbDuty::BoardTank;
    if (to == GsbDeck::Enemy)
    {
        if (!melee && !tank)
            return goal;

        goal.set = GsbShipSpot(Ship(bot, state.enemyShip), tank ? side.tankSpot : side.freezeSlot, goal.spot);
        goal.within = tank ? 0.0f : GSB_MELEE_WALK_END;
        return goal;
    }

    if (Creature* cannon = GsbOwnCannon(state, bot))
        return GsbGoal{cannon->GetPosition(), GSB_MELEE_WALK_END, true};

    if (!melee && !tank)
        return goal;

    Creature* nearest = nullptr;
    for (ObjectGuid const& guid : state.boarders)
    {
        Creature* boarder = AliveCreature(bot, guid);
        if (boarder && GsbDeckOf(side, boarder) == GsbDeck::Home &&
            (!nearest || side.launch.GetExactDist2d(boarder) < side.launch.GetExactDist2d(nearest)))
            nearest = boarder;
    }

    return nearest ? GsbGoal{nearest->GetPosition(), GSB_MELEE_WALK_END, true} : goal;
}

bool BestCrossing(PlayerbotAI* botAI, GsbState const& state, GsbSide const& side, GsbDeck from, GsbCrossing& best)
{
    Player* bot = botAI->GetBot();
    Position const here = bot->GetPosition();
    if (state.jumpRefused.count(bot->GetGUID()))
    {
        best.launch = from == GsbDeck::Home ? side.launch : side.landing;
        best.landing = from == GsbDeck::Home ? side.landing : side.launch;
        best.here = here.GetExactDist2d(best.launch) <= GSB_JUMP_READY;
        return best.here || bot->isMoving() || !SpotUnderRocket(botAI, best.launch);
    }

    GsbDeck const to = from == GsbDeck::Home ? GsbDeck::Enemy : GsbDeck::Home;
    GsbGoal const goal = GoalOn(state, side, bot, to);
    std::vector<Position> const launches = OpenLaunches(botAI, state, side, from);
    bool found = false;
    float bestCost = 0.0f;
    auto const consider = [&](Position const& launch, Position const& landing, bool isHere)
    {
        float const flight = launch.GetExactDist(landing);
        if (flight > (isHere ? GSB_JUMP_REACH : GSB_JUMP_PLANNED))
            return;

        float const walk = isHere ? 0.0f : here.GetExactDist2d(launch);
        float const after = goal.set ? std::max(0.0f, landing.GetExactDist2d(goal.spot) - goal.within) : 0.0f;
        float const cost = walk + GSB_WALK_AFTER_WEIGHT * after + GSB_FLIGHT_WEIGHT * flight;
        if (found && cost >= bestCost)
            return;

        found = true;
        bestCost = cost;
        best = GsbCrossing{launch, landing, isHere};
    };

    for (Position const& landing : OpenLandings(botAI, state, side, to))
    {
        consider(here, landing, true);
        float const length = here.GetExactDist(landing);
        if (length > GSB_JUMP_REACH)
        {
            float const share = (GSB_JUMP_PLANNED - 0.2f) / length;
            Position const edge(landing.GetPositionX() + share * (here.GetPositionX() - landing.GetPositionX()),
                                landing.GetPositionY() + share * (here.GetPositionY() - landing.GetPositionY()),
                                here.GetPositionZ());
            if (GsbOnDeck(bot, from, edge.GetPositionX(), edge.GetPositionY(), edge.GetPositionZ()) &&
                !SpotUnderRocket(botAI, edge))
                consider(edge, landing, false);
        }

        for (Position const& launch : launches)
            consider(launch, landing, false);
    }

    return found;
}

GsbJump ResolveJump(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || !bot->IsAlive() || !GsbLive(botAI))
        return GsbJump::None;

    if (StoppedInAir(*state, *side, bot))
    {
        GsbFlight const* flight = FlightOf(*state, bot);
        if (flight)
            spot = flight->landing;
        else
            spot = GsbBoardOf(botAI) == GsbBoard::Go ? side->landing : side->launch;

        return GsbJump::Glide;
    }

    if (Airborne(*state, *side, bot))
        return GsbJump::InFlight;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    if (deck != GsbDeck::Home && deck != GsbDeck::Enemy)
        return GsbJump::None;

    GsbDeck const wanted = WantedDeck(*state, *side, bot, GsbBoardOf(botAI));
    if (wanted == deck || !CanRocket(bot))
        return GsbJump::None;

    GsbCrossing best;
    if (!BestCrossing(botAI, *state, *side, deck, best))
        return GsbJump::None;

    spot = best.here ? best.landing : best.launch;
    return best.here ? GsbJump::Fire : GsbJump::Walk;
}

void ReleaseShip(PlayerbotAI* botAI, GsbState const& state)
{
    LastMovement& last = botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
    Transport* ship = botAI->GetBot()->GetTransport();
    if (ship && (ship->GetGUID() == state.homeShip || ship->GetGUID() == state.enemyShip) &&
        last.lastTransportEntry == ship->GetEntry())
        last.lastTransportEntry = 0;
}

void JoinShipBelow(GsbState const& state, GsbSide const& side, Player* bot)
{
    GsbDeck const deck = GsbDeckOf(side, bot);
    if (deck != GsbDeck::Home && deck != GsbDeck::Enemy)
        return;

    Transport* ship = Ship(bot, deck == GsbDeck::Home ? state.homeShip : state.enemyShip);
    if (!ship || bot->GetTransport() == ship)
        return;

    if (Transport* old = bot->GetTransport())
        old->RemovePassenger(bot, true);

    ship->AddPassenger(bot, true);
}
}

bool GsbHasRocketPack(Player* bot)
{
    Item* pack = bot->GetItemByEntry(ITEM_GOBLIN_ROCKET_PACK);
    return pack && pack->IsEquipped();
}

bool GsbNeedsRocketPack(Player* bot)
{
    Transport* transport = bot->GetTransport();
    if (!transport || bot->GetVehicle() || GsbHasRocketPack(bot))
        return false;

    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance || transport->GetGUID() != instance->GetGuidData(ICC_BOSS_GUNSHIP_BATTLE))
        return false;

    return bot->FindNearestCreature(NPC_ZAFOD_BOOMBOX, GSB_ZAFOD_RANGE) != nullptr;
}

GsbJump GsbJumpPlan(PlayerbotAI* botAI, Position& spot)
{
    struct Memo
    {
        ObjectGuid bot;
        uint32 ms = 0;
        GsbJump jump = GsbJump::None;
        Position spot;
    };
    thread_local Memo memo;
    ObjectGuid const guid = botAI->GetBot()->GetGUID();
    uint32 const now = getMSTime();
    if (memo.bot != guid || memo.ms != now)
    {
        memo.bot = guid;
        memo.ms = now;
        memo.spot = Position();
        memo.jump = ResolveJump(botAI, memo.spot);
    }

    spot = memo.spot;
    return memo.jump;
}

bool GsbInFlight(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    return side && state && bot->IsAlive() && GsbLive(botAI) && Airborne(*state, *side, bot);
}

bool GsbLandingClear(GsbState const& state, GsbSide const& side, Player* bot)
{
    Creature* captain = AliveCreature(bot, state.captain);
    std::vector<Position> const places = state.jumpRefused.count(bot->GetGUID())
                                             ? std::vector<Position>{side.landing}
                                             : LandingsOn(state, side, bot, GsbDeck::Enemy);
    return std::any_of(places.begin(), places.end(),
                       [captain](Position const& place) { return ClearOfCaptain(captain, place); });
}

bool GsbLaunchSpot(PlayerbotAI* botAI, GsbState const& state, GsbSide const& side, Position& spot)
{
    Player* bot = botAI->GetBot();
    auto const held = state.stands.find(bot->GetGUID());
    if (held != state.stands.end() && held->second.kind == GsbStandKind::Launch &&
        (!held->second.parked || bot->GetExactDist2d(held->second.spot) <= GSB_STAND_UNPARK) &&
        !SpotUnderRocket(botAI, held->second.spot))
    {
        spot = held->second.spot;
        return true;
    }

    GsbCrossing best;
    if (!BestCrossing(botAI, state, side, GsbDeck::Home, best))
        return false;

    spot = best.here ? bot->GetPosition() : best.launch;
    return true;
}

void UpdateFlight(PlayerbotAI* botAI, GsbState& state, GsbSide const& side, uint32 now, bool live)
{
    Player* bot = botAI->GetBot();
    ObjectGuid const guid = bot->GetGUID();
    auto const found = state.flights.find(guid);
    if (found == state.flights.end())
    {
        ReleaseShip(botAI, state);
        return;
    }

    GsbFlight& flight = found->second;
    uint32 const age = getMSTimeDiff(flight.startMs, now);
    bool const flying = bot->HasAura(SPELL_GSB_ROCKET_PACK_FLIGHT);
    flight.flew = flight.flew || flying;
    if (live && bot->IsAlive() && age < GSB_JUMP_LOST_MS && GsbDeckOf(side, bot) != GsbDeck::Falling &&
        (flying || (flight.flew ? bot->isMoving() || OffDeck(bot, side) : age < GSB_LAUNCH_MS)))
    {
        HoldGsbShip(botAI);
        RaidObs::NoteDerived(bot, "gsb.jump", flying ? "flight" : flight.flew ? "stopped" : "launch");
        return;
    }

    bool const flew = flight.flew;
    state.flights.erase(found);
    ReleaseShip(botAI, state);
    if (!flew)
    {
        state.jumpRefused.insert(guid);
        RaidObs::NoteDerived(bot, "gsb.jump", "refused");
        return;
    }

    state.jumpRefused.erase(guid);
    RaidObs::NoteDerived(bot, "gsb.jump", "none");
    if (live && bot->IsAlive())
        JoinShipBelow(state, side, bot);
}
}
