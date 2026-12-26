/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSWALK_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSWALK_H

#include <optional>
#include <utility>

#include "FactionChampionsCommon.h"
#include "NorthrendBeastsActions.h"

namespace ToCFactionChampionsFight
{
class ChampionsWalk : public NorthrendBeastsWalkAction
{
public:
    using Go = bool (*)(ChampionsWalk&, Player*);

    ChampionsWalk(PlayerbotAI* botAI, std::string const& name, Go go)
        : NorthrendBeastsWalkAction(botAI, name), _go(go) {}
    bool Execute(Event /*event*/) override { return _go(*this, bot); }

    using NorthrendBeastsWalkAction::WalkTo;
    bool Stop()
    {
        DropWalk();
        return false;
    }
    bool HeadsFor(Position const& spot, float within = 0.5f)
    {
        Position const* walking = WalkInFlight();
        return walking && walking->GetExactDist2d(&spot) < within;
    }

    bool Take(std::optional<Position> const& spot)
    {
        return spot ? HeadsFor(*spot) || WalkTo(*spot) : Stop();
    }
    LastMovement& Booked() { return AI_VALUE(LastMovement&, "last movement"); }
    bool Rebook(Position const& spot, MovementPriority lowered, MovementPriority priority)
    {
        MovementPriority const held = std::exchange(Booked().priority, lowered);
        if (WalkTo(spot, priority))
            return true;

        Booked().priority = held;
        return false;
    }

    Position hop;

private:
    Go _go;
};

inline RowAction Walks(ChampionsWalk::Go go) { return MakeRow<ChampionsWalk>(go); }
}

#endif
