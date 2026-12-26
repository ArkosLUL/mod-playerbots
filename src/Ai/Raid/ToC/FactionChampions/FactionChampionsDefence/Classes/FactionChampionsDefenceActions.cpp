#include "FactionChampionsDefenceActions.h"

#include "FactionChampionsDefenceBattleRes.h"
#include "FactionChampionsDefenceHazards.h"
#include "FactionChampionsState.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "Timer.h"

using namespace ToCFactionChampionsFight;

namespace
{
constexpr float AOE_ARRIVE = 1.5f;
constexpr uint32 AOE_LATCH_MS = 3000;
constexpr uint32 AOE_STALL_MS = 500;
}

bool FactionChampionsAvoidAoeAction::IssueLeg(Position const& spot, uint32 now)
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    bool const replacing =
        last.priority == MovementPriority::MOVEMENT_FORCED &&
        last.lastMoveShort.GetExactDist2d(_lastIssued.GetPositionX(), _lastIssued.GetPositionY()) < 1.0f;
    if (replacing)
        last.priority = MovementPriority::MOVEMENT_COMBAT;

    MoveOutcome const outcome =
        TryMoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false,
                  false, false, MovementPriority::MOVEMENT_FORCED);

    _hasSpot = outcome == MoveOutcome::Issued || outcome == MoveOutcome::Duplicate;
    if (outcome == MoveOutcome::Issued)
        _lastIssued = spot;
    else if (replacing)
        last.priority = MovementPriority::MOVEMENT_FORCED;

    if (_hasSpot)
    {
        _spot = spot;
        _issuedMs = now;
    }

    return _hasSpot;
}

bool FactionChampionsAvoidAoeAction::Execute(Event /*event*/)
{
    if (!InAoe(bot))
    {
        _hasSpot = false;
        return false;
    }

    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    uint32 const now = getMSTime();
    if (_hasSpot)
    {
        uint32 const age = getMSTimeDiff(_issuedMs, now);
        bool const arrived = bot->GetExactDist2d(&_spot) <= AOE_ARRIVE;
        bool const stalled = !arrived && !bot->isMoving() && age > AOE_STALL_MS;
        if (!arrived && !stalled && age < AOE_LATCH_MS &&
            std::ranges::none_of(AoeClearances(bot), [this](HazardCircle const& hazard)
                                 { return _spot.GetExactDist2d(hazard.first) < hazard.second; }))
            return true;

        _hasSpot = false;
        if (stalled)
            AI_VALUE(LastMovement&, "last movement").clear();
    }

    Position const spot = AoeDodgeSpot(bot);
    return (spot.GetPositionX() || spot.GetPositionY()) && IssueLeg(spot, now);
}

bool FactionChampionsBattleResAction::Execute(Event /*event*/) { return CastBattleRes(bot); }

bool FactionChampionsBattleResAction::isUseful() { return static_cast<bool>(BattleResOrder(bot)); }

bool FactionChampionsChainRequestAction::Execute(Event event)
{
    return RequestChain(bot, event.getOwner() ? event.getOwner() : GetMaster());
}
