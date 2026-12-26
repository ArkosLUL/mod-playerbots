/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GormokBombs.h"

#include <algorithm>

#include "GormokSnobolds.h"
#include "NorthrendBeastsState.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 SPELL_FIRE_BOMB_IMPACT = 66317;
constexpr uint32 NPC_FIRE_BOMB = 34854;
constexpr uint32 FIRE_BOMB_LIFETIME_MS = 60000;
constexpr uint32 FIRE_BOMB_CAST_MS = 1000;
constexpr uint32 FIRE_BOMB_IMPACT_SLACK_MS = 500;
constexpr uint32 FIRE_BOMB_FALLBACK_IMPACT_MS = 5000;
constexpr float FIRE_BOMB_MISSILE_SPEED = 14.0f;
constexpr uint32 FIRE_BOMB_SCAN_MS = 200;
constexpr float FIRE_BOMB_SEARCH_RADIUS = 200.0f;
constexpr float FIRE_BOMB_SWEEP_RADIUS = 20.0f;
constexpr float STOMP_SWEEP_RADIUS = 30.0f;

uint32 MsToImpact(Creature* bomb, FireBomb const& known)
{
    TempSummon* summon = bomb->ToTempSummon();
    uint32 const age = summon ? FIRE_BOMB_LIFETIME_MS - std::min(summon->GetTimer(), FIRE_BOMB_LIFETIME_MS)
                              : MsSince(known.firstSeenMs);
    return known.impactAgeMs - std::min(age, known.impactAgeMs);
}

uint32 ModelImpactAge(Player* bot, Creature* bomb)
{
    TempSummon* summon = bomb->ToTempSummon();
    Unit* source = summon ? ObjectAccessor::GetUnit(*bomb, summon->GetSummonerGUID()) : nullptr;
    BeastsState const* state = FreshPart(bot, &BeastsFight::beasts);
    if (!source && state)
        source = bot->GetMap()->GetCreature(state->beasts[GORMOK]);

    if (!source)
        return FIRE_BOMB_FALLBACK_IMPACT_MS;

    float const flightMs = 1000.0f * source->GetExactDist2d(bomb) / FIRE_BOMB_MISSILE_SPEED;
    return FIRE_BOMB_CAST_MS + static_cast<uint32>(std::lround(flightMs)) + FIRE_BOMB_IMPACT_SLACK_MS;
}

BombSpots const& BombsOf(Player* bot)
{
    auto const read = [bot]
    {
        BombSpots spots;
        if (FireBombState const* state = FreshPart(bot, &BeastsFight::bombs))
            for (FireBomb const& known : state->bombs)
                if (Creature* bomb = bot->GetMap()->GetCreature(known.guid))
                    (MsToImpact(bomb, known) ? spots.young : spots.old).push_back(bomb->GetPosition());

        return spots;
    };
    return Once(ViewOf(bot).bombs, read);
}

Unit* DodgeAnchor(Player* bot)
{
    BeastsView const& view = ViewOf(bot);
    Creature* gormok = view.engaged[GORMOK];
    bool const meleeDps = !view.tank && !view.heal && !view.ranged;
    return gormok && !meleeDps && !BringsSnoboldToMelee(bot, gormok) ? gormok->GetVictim() : gormok;
}
}

void ScanFireBombs(Player* bot, FireBombState& state)
{
    Map* map = bot->GetMap();
    std::vector<FireBomb>& bombs = state.bombs;
    std::erase_if(bombs, [map](FireBomb const& known) { return !map->GetCreature(known.guid); });
    auto const young = [map](FireBomb const& known) { return MsToImpact(map->GetCreature(known.guid), known) != 0; };
    if ((!state.scanMs || getMSTimeDiff(*state.scanMs, state.readMs) >= FIRE_BOMB_SCAN_MS) &&
        (EngagedBeast(bot, GORMOK) || std::ranges::any_of(bombs, young)))
    {
        state.scanMs = state.readMs;
        for (ObjectGuid const& guid :
             EncounterHelpers::FindCreatureGuidsAround(bot, *bot, FIRE_BOMB_SEARCH_RADIUS, {NPC_FIRE_BOMB}, true))
            if (std::ranges::find(bombs, guid, &FireBomb::guid) == bombs.end())
                bombs.push_back({guid, ModelImpactAge(bot, map->GetCreature(guid)), state.readMs});
    }

    for (FireBomb& known : bombs)
    {
        if (known.noted)
            continue;

        Creature* bomb = map->GetCreature(known.guid);
        uint32 const left = MsToImpact(bomb, known);
        if (left && RaidObs::Active())
            RaidObs::NoteHazardCircle(map, SPELL_FIRE_BOMB_IMPACT, bomb->GetPosition(), FIRE_BOMB_IMPACT_RADIUS, left);

        known.noted = !left || RaidObs::Active();
    }
}

bool BombDodgeDue(Player* bot)
{
    if (!bot->IsAlive())
        return false;

    bool const inside = std::ranges::any_of(BombsOf(bot).young, [bot](Position const& bomb)
                                            { return bot->GetExactDist2d(bomb) <= FIRE_BOMB_TRIGGER; });
    if (inside && !HoldsAnyBeast(bot, bot))
        return true;

    NoteDerived(bot, "nb.bomb", "clear");
    return false;
}

bool DodgeFireBomb(BeastsWalkAction& walk, Player* bot)
{
    if (!BombDodgeDue(bot))
        return walk.Stop();

    auto const end = [bot](std::string const& branch, bool acted)
    {
        NoteDerived(bot, "nb.bomb", branch);
        return acted;
    };
    if (!AiOf(bot)->CanMove())
        return end("stunned", false);

    BombSpots const& bombs = BombsOf(bot);
    std::vector<Circles> rounds(2);
    AddCircles(rounds[0], bombs.young, FIRE_BOMB_TIGHT_CLEARANCE);
    AddCircles(rounds[1], bombs.young, FIRE_BOMB_CLEARANCE);
    Position const* inFlight = walk.WalkInFlight();
    if (inFlight && ClearOf(rounds[0], *inFlight))
        return end("hold", true);

    if (bot->IsMovementPreventedByCasting())
        return end("pinned", false);

    if (!bombs.old.empty())
    {
        rounds.push_back(rounds.back());
        AddCircles(rounds.back(), bombs.old, FIRE_BOMB_PULSE_CLEARANCE);
    }
    if (Creature* gormok = GormokForStompCaster(bot))
    {
        rounds.push_back(rounds.back());
        rounds.back().emplace_back(gormok->GetPosition(), GORMOK_STOMP_CLEARANCE);
    }

    Unit* anchor = DodgeAnchor(bot);
    HazardSweepCache sweep;
    std::optional<Position> spot;
    for (; !spot && !rounds.empty(); rounds.pop_back())
        spot = ClearSpot(bot, rounds.back(), FIRE_BOMB_SWEEP_RADIUS, anchor, {}, sweep);

    if (!spot)
        return end("none", false);

    LastMovement& last = Booked(bot);
    bool const lowered = inFlight && last.priority == MovementPriority::MOVEMENT_FORCED;
    if (lowered)
        last.priority = MovementPriority::MOVEMENT_COMBAT;

    std::string const travel = "move " + Yards(bot->GetExactDist2d(*spot));
    if (walk.WalkTo(*spot, MovementPriority::MOVEMENT_FORCED))
        return end(rounds.empty() ? "tight" : travel, true);

    if (lowered)
        last.priority = MovementPriority::MOVEMENT_FORCED;

    return end("locked", false);
}

Creature* StompThreat(Player* bot)
{
    Creature* gormok = GormokForStompCaster(bot);
    return gormok && bot->GetExactDist2d(gormok) < GORMOK_STOMP_TRIGGER ? gormok : nullptr;
}

bool LeaveStompRange(BeastsWalkAction& walk, Player* bot)
{
    Creature* gormok = StompThreat(bot);
    if (!gormok)
        return walk.Stop();

    Circles hazards;
    AddCircles(hazards, BombsOf(bot).young, FIRE_BOMB_CLEARANCE);
    bool& clearsBombs = MineOf(bot).stompSpotClearsBombs;
    if (Position const* spot = walk.WalkInFlight();
        spot && gormok->GetExactDist2d(spot) >= GORMOK_STOMP_TRIGGER && (!clearsBombs || ClearOf(hazards, *spot)))
        return true;

    HazardSweepCache sweep;
    auto const find = [&](Circles const& circles)
    { return ClearSpot(bot, circles, STOMP_SWEEP_RADIUS, gormok->GetVictim(), {}, sweep); };
    Circles const stomp = {{gormok->GetPosition(), GORMOK_STOMP_CLEARANCE}};
    bool const bombs = !hazards.empty();
    hazards.push_back(stomp.front());
    std::optional<Position> spot = find(hazards);
    clearsBombs = spot.has_value();
    if (!spot && bombs)
        spot = find(stomp);

    return spot && walk.WalkTo(*spot);
}
}
