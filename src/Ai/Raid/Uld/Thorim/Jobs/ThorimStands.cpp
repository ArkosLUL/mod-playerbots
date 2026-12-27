/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimStands.h"

#include <cmath>
#include <string>

#include "AiObjectContext.h"
#include "EncounterHelpers.h"
#include "LastMovementValue.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "ThorimBlizzard.h"
#include "ThorimCamp.h"
#include "ThorimFrostNova.h"
#include "ThorimLightning.h"
#include "ThorimOpening.h"
#include "ThorimRing.h"
#include "ThorimState.h"
#include "ThorimTanks.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace UldThorim
{
static char const* ThorimRoleName(ThorimPhase2Role role)
{
    switch (role)
    {
        case ThorimPhase2Role::MainTank:
            return "maintank";
        case ThorimPhase2Role::OffTank:
            return "offtank";
        case ThorimPhase2Role::Ranged:
            return "ranged";
        case ThorimPhase2Role::MeleeRing:
            return "melee";
        default:
            return "none";
    }
}

ThorimPhase2Role ResolveThorimPhase2Role(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot)
        return ThorimPhase2Role::None;

    if (PlayerbotAI::IsTank(bot))
        return IsThorimAnchorTank(bot) ? ThorimPhase2Role::MainTank : ThorimPhase2Role::OffTank;

    if (TakesRangedSpot(bot))
        return ThorimPhase2Role::Ranged;

    return ThorimPhase2Role::MeleeRing;
}

ThorimPhase2Role GetThorimPhase2Role(PlayerbotAI* botAI, Player* bot)
{
    ThorimPhase2Role const role = ResolveThorimPhase2Role(botAI, bot);

    RaidObs::NoteDerived(bot, "thorim.p2role", ThorimRoleName(role));
    return role;
}

bool TryGetThorimPhase2Spot(PlayerbotAI* botAI, Player* bot, ThorimPhase2Role role, Position& position)
{
    if (!botAI || !bot)
        return false;

    if (bot->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD)
        return false;

    Unit* boss = GetThorim(botAI);

    if (role == ThorimPhase2Role::Ranged)
    {
        uint8 slot = 0;
        if (!RangedSlotOf(bot, slot))
            return false;

        position = CampSpot(bot, slot);

        if (!boss)
            return true;

        Position opening;
        if (ThorimOpeningSpot(botAI, bot, opening))
        {
            position = opening;
            ThorimFrostNovaStep(botAI, bot, boss, position);
            return true;
        }

        uint8 orbIndex = 0;
        bool stepped = false;
        bool exited = false;
        bool waiting = false;
        bool const sheltered =
            ThorimRangedSpot(botAI, bot, boss, slot, position, orbIndex, stepped, exited, waiting);

        Position const camp = CampSpot(bot, slot);
        RaidObs::NoteDerived(bot, "thorim.campspot",
                             "slot " + std::to_string(uint32(slot)) + " " +
                                 std::to_string(int32(std::lround(camp.GetPositionX()))) + " " +
                                 std::to_string(int32(std::lround(camp.GetPositionY()))));
        RaidObs::NoteDerived(bot, "thorim.shelter",
                             "slot " + std::to_string(uint32(slot)) +
                                 (sheltered ? " orb " + std::to_string(uint32(orbIndex)) +
                                                  (waiting ? " wait" : (exited ? " exit" : (stepped ? " step" : "")))
                                            : " home"));
        bool const novaStep = ThorimFrostNovaStep(botAI, bot, boss, position);
        bool const stays = !bot->isMoving() && ThorimCampWalkEntersLitCone(botAI, bot, position) &&
                           !(novaStep && ThorimWalkBeatsCone(bot, position, getMSTime()));
        RaidObs::NoteDerived(bot, "thorim.conestay", stays ? "stay" : "none");
        if (stays || ThorimFrostNovaWalkHeld(botAI, bot, position))
            position = bot->GetPosition();

        return true;
    }

    if (role == ThorimPhase2Role::OffTank || role == ThorimPhase2Role::MainTank)
    {
        Unit* const victim = boss ? boss->GetVictim() : nullptr;
        Player* const holder = victim ? victim->ToPlayer() : nullptr;
        bool const tankHolds = holder && PlayerbotAI::IsTank(holder);
        if (role == ThorimPhase2Role::MainTank && boss && victim != bot && !tankHolds && !ClassTauntReady(botAI) &&
            !bot->HasAura(SPELL_UNBALANCING_STRIKE))
            return false;

        position = (victim == bot || (role == ThorimPhase2Role::MainTank && !tankHolds))
                       ? ULDUAR_THORIM_PHASE2_TANK_SPOT
                       : ULDUAR_THORIM_PHASE2_OFFTANK_SPOT;
        return true;
    }

    if (!boss)
        return false;

    if (role != ThorimPhase2Role::MeleeRing)
        return false;

    uint8 slot = 0;
    if (!MeleeSlotOf(bot, slot))
        return false;

    float const bearing = RingSlotBearing(bot, boss, slot);

    ThorimEncounterState const* ringState = ThorimStateOf(bot);
    float const latched = ringState ? ringState->ringSlots[slot].latched : bearing;
    RaidObs::NoteDerived(bot, "thorim.ringspot",
                         "slot " + std::to_string(uint32(slot)) + " bearing " +
                             std::to_string(int32(latched * 180.0f / float(M_PI))) + " solved " +
                             std::to_string(int32(bearing * 180.0f / float(M_PI))));

    if (RingPoint(bot, boss, bearing, position))
        return true;

    return StaticMeleeSpot(boss, slot, position);
}

void ThorimReleaseStalledWalk(PlayerbotAI* botAI, Player* bot)
{
    LastMovement& last = botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > ULDUAR_THORIM_WALK_STALL_MS)
        last.clear();
}

void ThorimReleaseRetargetedWalk(PlayerbotAI* botAI, Position const& target)
{
    LastMovement& last = botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
    if (last.msTime && last.priority <= MovementPriority::MOVEMENT_COMBAT &&
        target.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) > ULDUAR_THORIM_PHASE2_SPOT_TOLERANCE)
        last.clear();
}

void ThorimReleaseRetargetedCampWalk(PlayerbotAI* botAI, Position const& target)
{
    if (!ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL) && !ThorimFrostNovaPending(botAI->GetBot()))
        return;

    ThorimReleaseRetargetedWalk(botAI, target);
}

bool IsThorimPhase2WalkDue(PlayerbotAI* botAI, Player* bot)
{
    if (!ThorimPhase2Active(botAI))
        return false;

    ThorimPhase2Role const role = GetThorimPhase2Role(botAI, bot);
    if (role == ThorimPhase2Role::None)
        return false;

    if (role != ThorimPhase2Role::MeleeRing)
    {
        if (IsThorimSifBlizzardDue(botAI, bot))
            return false;
    }

    Position spot;
    if (!TryGetThorimPhase2Spot(botAI, bot, role, spot))
        return false;

    if (role == ThorimPhase2Role::MainTank || role == ThorimPhase2Role::OffTank)
        return ThorimTankSpotNeedsMove(botAI, bot, spot);

    if (role == ThorimPhase2Role::Ranged)
    {
        if (bot->GetDistance(spot) <= ULDUAR_THORIM_PHASE2_SPOT_TOLERANCE && !ThorimFrostNovaStepShort(bot, spot))
            return false;

        return !ThorimWalkUnderBlizzard(bot, *bot, spot) || ThorimCampSpotInLitCone(botAI, *bot);
    }

    if (ThorimRingBlizzardCovered(bot, spot))
        return false;

    if (!ThorimRingWantsMove(botAI, bot, spot))
    {
        ThorimRingMarkArrived(bot);
        return false;
    }

    return !ThorimRingChainWait(botAI, bot, spot, false);
}

bool IsThorimSifBlizzardDue(PlayerbotAI* botAI, Player* bot)
{
    Unit* boss = GetThorim(botAI);
    if (boss && boss->GetVictim() == bot)
        return false;

    if (ThorimPhase2Active(botAI))
    {
        ThorimPhase2Role const role = GetThorimPhase2Role(botAI, bot);
        if (role == ThorimPhase2Role::MainTank || role == ThorimPhase2Role::OffTank)
            return false;

        if (role == ThorimPhase2Role::MeleeRing)
        {
            Position step;
            return ThorimRingBlizzardStep(botAI, bot, step) && !ThorimRingChainWait(botAI, bot, step, true);
        }

        if (role == ThorimPhase2Role::Ranged)
            return bot->GetPositionZ() <= ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD && ThorimSpotUnderBlizzard(bot, *bot) &&
                   !ThorimCampSpotInLitCone(botAI, *bot);
    }

    return botAI->GetBot()->FindNearestCreature(NPC_SIF_BLIZZARD, ULDUAR_THORIM_SIF_BLIZZARD_RADIUS, true) != nullptr;
}
}
