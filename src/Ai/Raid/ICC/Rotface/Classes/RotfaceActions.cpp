/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceActions.h"

#include <cmath>
#include <string>

#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "RotfaceCarriers.h"
#include "RotfaceCures.h"
#include "RotfaceDefensives.h"
#include "RotfaceHazards.h"
#include "RotfaceKite.h"
#include "RotfaceRaidCooldowns.h"
#include "RotfaceShields.h"
#include "RotfaceStands.h"
#include "RotfaceTargets.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccRotface;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr float CARRIER_REAIM = 2.0f;

void NoteDodge(Player* bot, std::string const& branch)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "rf.dodge", branch);
}

void NoteDodge(Player* bot, char const* branch)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "rf.dodge", branch);
}

bool RushAfter(Player* bot, bool rush)
{
    if (rush)
        EncounterHelpers::UseNitroBoosts(bot);

    return true;
}
}

Position const* IccRotfaceWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccRotfaceWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool supersede)
{
    if (bot->IsMovementPreventedByCasting())
        return false;

    uint32 const now = getMSTime();
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    bool const ours = walking && BookedOnWalkSpot();
    if (ours && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS)
        last.clear();

    bool const lowered = supersede && ours && bot->isMoving() && last.priority == priority;
    if (lowered)
        last.priority = static_cast<MovementPriority>(static_cast<uint8>(priority) - 1);

    Position const bookedSpot = walkSpot;
    uint32 const bookedMs = walkIssuedMs;
    walkSpot = spot;
    walking = true;
    walkIssuedMs = now;
    if (MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
               false, priority))
        return true;

    if (lowered)
        last.priority = priority;

    if (ours)
    {
        walkSpot = bookedSpot;
        walkIssuedMs = bookedMs;
    }

    return false;
}

void IccRotfaceWalkAction::StopWalk()
{
    bot->StopMoving();
    AI_VALUE(LastMovement&, "last movement").clear();
    walking = false;
}

bool IccRotfaceWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccRotfaceDodgeAction::Execute(Event /*event*/)
{
    char const* kind = GetRfHazardKind(botAI);
    if (!kind)
    {
        DropWalk();
        return false;
    }

    if (!botAI->CanMove())
    {
        NoteDodge(bot, "pinned");
        return false;
    }

    Position const* inFlight = WalkInFlight();
    if (inFlight && IsRfDodgeSpotClear(botAI, *inFlight))
    {
        NoteDodge(bot, "hold");
        return true;
    }

    Dodge dodge;
    if (!FindRfDodgeSpot(botAI, dodge))
    {
        if (RaidObs::Active())
            NoteDodge(bot, std::string(kind) + " none");

        return false;
    }

    if (dodge.interrupt && bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    bool const lowered = inFlight && last.priority == MovementPriority::MOVEMENT_FORCED;
    if (lowered)
        last.priority = MovementPriority::MOVEMENT_COMBAT;

    float const travel = bot->GetExactDist2d(dodge.spot);
    if (!WalkTo(dodge.spot, MovementPriority::MOVEMENT_FORCED))
    {
        if (lowered)
            last.priority = MovementPriority::MOVEMENT_FORCED;

        if (RaidObs::Active())
            NoteDodge(bot, std::string(kind) + " locked");

        return false;
    }

    if (dodge.stays)
        CommitRfDodgePlace(botAI, dodge.spot);

    if (RaidObs::Active())
    {
        std::string const yards = std::to_string(static_cast<int32>(std::lround(travel)));
        NoteDodge(bot, std::string(kind) + " " + dodge.branch + " " + yards);
    }

    return true;
}

bool IccRotfaceLustAction::Execute(Event /*event*/)
{
    char const* lust = GetRfLust(botAI);
    return lust && botAI->CastSpell(lust, bot);
}

bool IccRotfaceSacrificeAction::Execute(Event /*event*/)
{
    uint32 const spellId = RaidCoverSpellId(botAI, RaidCover::DivineSacrifice);
    if (!spellId || !IsRfSacrificeDue(botAI) || !botAI->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(botAI, RaidCover::DivineSacrifice);
    return true;
}

bool IccRotfaceShieldAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Player* target = GetRfShieldTarget(botAI, spellId);
    if (!target)
        return false;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (info && bot->IsNonMeleeSpellCast(false) && !bot->GetSpellHistory()->HasGlobalCooldown(info))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell(spellId, target);
}

bool IccRotfaceFreedomAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Unit* target = GetRfFreedom(botAI, spellId);
    return target && botAI->CastSpell(spellId, target);
}

bool IccRotfaceTotemAction::Execute(Event /*event*/)
{
    char const* totem = GetRfTotemSwap(botAI);
    return totem && botAI->CastSpell(totem, bot);
}

bool IccRotfaceCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetRfTankDefensive(botAI, "rf.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccRotfaceCastInfectedDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetRfInfectedDefensive(botAI);
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccRotfaceDispelAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Player* carrier = GetRfDispelTarget(botAI, spell);
    return carrier && spell && botAI->CastSpell(spell, carrier);
}

bool IccRotfaceOozeTauntAction::Execute(Event /*event*/)
{
    Unit* ooze = GetRfOozeToTaunt(botAI);
    if (!ooze || !IccCastClassTaunt(bot, botAI, ooze))
        return false;

    AttackDirect(ooze);
    return true;
}

bool IccRotfaceKiteAction::Execute(Event /*event*/)
{
    if (Position const* inFlight = WalkInFlight())
        if (IsRfKiteSpotSafe(botAI, *inFlight))
            return RushAfter(bot, IsRfKiteRush(botAI));

    Position spot;
    int8 dir = 0;
    bool wade = false;
    if (!GetRfKiteWalk(botAI, spot, dir, wade))
    {
        DropWalk();
        return false;
    }

    if (bot->IsMovementPreventedByCasting() && IsRfKiteUrgent(botAI))
        bot->InterruptNonMeleeSpells(true);

    if (!WalkTo(spot, MovementPriority::MOVEMENT_COMBAT))
        return false;

    CommitRfKiteLeg(botAI, dir, wade);
    return RushAfter(bot, IsRfKiteRush(botAI));
}

bool IccRotfaceCureWalkAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetRfCureWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= CARRIER_REAIM)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccRotfaceFreerWalkAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetRfFreerWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= CARRIER_REAIM)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccRotfaceCarrierAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetRfCarrierWalk(botAI, spot))
    {
        bool const held = WalkInFlight() && IsRfCarrierCureHeld(botAI);
        if (held)
            StopWalk();
        else
            DropWalk();

        return held;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= CARRIER_REAIM)
            return RushAfter(bot, IsRfCarrierRush(botAI, spot));

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT, IsRfCarrierSpotBound(botAI)) &&
           RushAfter(bot, IsRfCarrierRush(botAI, spot));
}

bool IccRotfaceTargetAction::Execute(Event /*event*/)
{
    Unit* pick = GetRfTarget(botAI);
    if (!pick)
        return false;

    EncounterHelpers::CommandPetAttack(botAI, GetRfPetTarget(botAI));
    if (AI_VALUE(Unit*, "current target") == pick)
        return false;

    return Attack(pick);
}

bool IccRotfaceStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetRfStandWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}
