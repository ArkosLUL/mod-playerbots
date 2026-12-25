/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarActions.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <vector>

#include "Creature.h"
#include "MarrowgarColdflame.h"
#include "MarrowgarDefensives.h"
#include "MarrowgarState.h"
#include "MarrowgarStands.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "ServerFacade.h"
#include "Spell.h"
#include "Timer.h"

using namespace IccMarrowgar;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;

void NoteDodge(Player* bot, std::string const& branch)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "lm.dodge", branch);
}

void NoteDodge(Player* bot, char const* branch)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "lm.dodge", branch);
}
}

bool IccLmBrakeStopAction::Execute(Event /*event*/)
{
    Creature* boss = IsLmBraked(botAI) ? GetLmBoss(botAI) : nullptr;
    if (!boss)
        return false;

    bool stopped = false;
    if (bot->GetVictim() == boss)
    {
        bot->AttackStop();
        stopped = true;
    }

    Spell* autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    if (autoRepeat && autoRepeat->m_targets.GetUnitTarget() == boss)
    {
        bot->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);
        stopped = true;
    }

    if (AI_VALUE(Unit*, "current target") == boss)
    {
        context->GetValue<Unit*>("current target")->Set(nullptr);
        stopped = true;
    }

    if (char const* buff = GetLmBrakeCleaveBuff(botAI))
    {
        botAI->RemoveAura(buff);
        stopped = true;
    }

    return stopped;
}

Position const* IccLmWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccLmWalkAction::WalkTo(Position const& spot, MovementPriority priority)
{
    if (bot->IsMovementPreventedByCasting())
        return false;

    uint32 const now = getMSTime();
    if (walking && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS && BookedOnWalkSpot())
        AI_VALUE(LastMovement&, "last movement").clear();

    walkSpot = spot;
    walking = true;
    if (!MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                false, priority))
        return false;

    walkIssuedMs = now;
    return true;
}

bool IccLmWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccLmMoveToStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetLmStandWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (IccLmTankWaits(botAI))
    {
        LastMovement& last = AI_VALUE(LastMovement&, "last movement");
        if (last.priority == MovementPriority::MOVEMENT_FORCED)
            return false;

        DropWalk();
        bot->StopMoving();
        last.clear();
        return true;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    if (bot->IsMovementPreventedByCasting() && IccLmHoldsTankStand(botAI))
        bot->InterruptNonMeleeSpells(true);

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccLmDodgeColdflameAction::TankWalkClear(std::vector<Position> const& circles)
{
    if (!bot->isMoving() || !IccLmHoldsTankStand(botAI))
        return false;

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    Position const to(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY(), last.lastMoveShort.GetPositionZ());
    return ClearOf(to, circles, LM_DODGE_TRIGGER);
}

bool IccLmDodgeColdflameAction::Execute(Event /*event*/)
{
    if (!IsLmInColdflame(botAI))
    {
        DropWalk();
        return false;
    }

    if (!botAI->CanMove())
    {
        NoteDodge(bot, "stunned");
        return false;
    }

    std::vector<Position> circles;
    GetLmColdflame(botAI, circles);

    Position const* inFlight = WalkInFlight();
    if ((inFlight && ClearOf(*inFlight, circles, LM_DODGE_TRIGGER)) || TankWalkClear(circles))
    {
        NoteDodge(bot, "hold");
        return true;
    }

    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    Position stand;
    Position const* preferNear = GetLmStandSpot(botAI, stand) ? &stand : nullptr;

    Creature* boss = GetLmBoss(botAI);
    Position leash;
    bool const leashed = boss && boss->GetVictim() == bot && !boss->isMoving() && IccLmHoldsTankStand(botAI);
    if (leashed)
        leash = boss->GetPosition();

    Position spot;
    char const* branch = leashed ? FindLmDodgeSpot(bot, circles, preferNear, &leash, nullptr, spot) : nullptr;
    DodgeRing ring;
    bool const ringed = !branch && GetLmStormRing(botAI, ring);
    if (!branch)
        branch = FindLmDodgeSpot(bot, circles, preferNear, nullptr, ringed ? &ring : nullptr, spot);
    if (!branch && ringed && ring.soak)
    {
        ring.farthest = std::numeric_limits<float>::max();
        branch = FindLmDodgeSpot(bot, circles, preferNear, nullptr, &ring, spot);
    }
    if (!branch)
    {
        NoteDodge(bot, "none");
        return false;
    }

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    bool const lowered = inFlight && last.priority == MovementPriority::MOVEMENT_FORCED;
    if (lowered)
        last.priority = MovementPriority::MOVEMENT_COMBAT;

    float const travel = bot->GetExactDist2d(spot);
    if (!WalkTo(spot, MovementPriority::MOVEMENT_FORCED))
    {
        if (lowered)
            last.priority = MovementPriority::MOVEMENT_FORCED;

        NoteDodge(bot, "locked");
        return false;
    }

    if (RaidObs::Active())
    {
        std::string note = branch;
        if (note == "move")
            note += " " + std::to_string(static_cast<int32>(std::lround(travel)));

        NoteDodge(bot, note);
    }

    return true;
}

bool IccLmTankStanceAction::Execute(Event /*event*/)
{
    return IsLmTankStanceDue(botAI) && botAI->CastSpell("defensive stance", bot);
}

bool IccLmCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetLmTankDefensive(botAI, "lm.defensive");
    if (!spellId || !botAI->CastSpell(spellId, bot))
        return false;

    NoteLmTankDefensive(botAI);
    return true;
}

bool IccLmCastStormCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetLmStormCover(botAI);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (IsRaidCoverChannel(cover) && bot->isMoving())
        bot->StopMoving();

    if (!botAI->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(botAI, cover);
    return true;
}

bool IccLmCastStormDefensiveAction::Execute(Event /*event*/)
{
    RaidPersonalPick const pick = GetLmStormPersonal(botAI);
    if (!pick)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

bool IccLmCastStormWrathAction::Execute(Event /*event*/)
{
    return IsLmStormWrathDue(botAI) && botAI->CastSpell("avenging wrath", bot);
}

bool IccLmDeterrenceAction::Execute(Event /*event*/)
{
    switch (GetLmDeterrence(botAI))
    {
        case LmDeterrence::Cast:
            return botAI->CastSpell("deterrence", bot);
        case LmDeterrence::Face:
            if (Creature* boss = GetLmBoss(botAI))
            {
                ServerFacade::instance().SetFacingTo(bot, boss);
                return true;
            }
            return false;
        default:
            return false;
    }
}
