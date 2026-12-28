/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideActions.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "Creature.h"
#include "CreatureAI.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "PutricideAbomination.h"
#include "PutricideCommon.h"
#include "PutricideCovers.h"
#include "PutricideDodge.h"
#include "PutricideHeals.h"
#include "PutricideKite.h"
#include "PutricidePlague.h"
#include "PutricidePredict.h"
#include "PutricideRound.h"
#include "PutricideStack.h"
#include "PutricideStands.h"
#include "PutricideState.h"
#include "PutricideTanks.h"
#include "PutricideTargets.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "Vehicle.h"

using namespace IccPutricide;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr float KITE_REPLAN = 3.0f;
constexpr float KITE_HOLD_YD = 0.5f;
constexpr float STACK_HOLD_YD = 0.1f;
constexpr float FOLLOW_REAIM = 1.0f;
constexpr float CIRCLE_CAST_REACH = 1.5f;
constexpr float DRIVE_REAIM = 2.0f;
constexpr uint32 DRINK_RETRY_MS = 2000;
constexpr uint32 VEHICLE_SPELL_RECOVERY_MS = 1000;

uint32 SpitRecoveryMs(Unit* abo, Unit* target, uint32 spitId)
{
    return std::max(VEHICLE_SPELL_RECOVERY_MS, PpSpitFlightMs(abo, target, sSpellMgr->GetSpellInfo(spitId)));
}

MovementPriority Below(MovementPriority priority)
{
    return priority == MovementPriority::MOVEMENT_IDLE ? priority
                                                      : static_cast<MovementPriority>(static_cast<int>(priority) - 1);
}
}

Position const* IccPutricideWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccPutricideWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool takeOver, bool backwards)
{
    if (bot->IsMovementPreventedByCasting())
        return false;

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    uint32 const now = getMSTime();
    if (walking && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS && BookedOnWalkSpot())
        last.clear();

    MovementPriority const booked = last.priority;
    bool const ours = walking && BookedOnWalkSpot();
    bool const lowered = ours ? booked >= priority && spot.GetExactDist2d(walkSpot) > WALK_SPOT_TOLERANCE
                              : takeOver && booked == priority;
    if (lowered)
        last.priority = Below(priority);

    walkSpot = spot;
    walking = true;
    bool const moved = MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false,
                              false, false, false, priority, false, backwards);
    if (moved)
        walkIssuedMs = now;
    else if (lowered)
        last.priority = booked;

    return moved;
}

bool IccPutricideWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccPutricideDodgeAction::Execute(Event /*event*/)
{
    char const* kind = GetPpHazardKind(botAI);
    if (!kind)
    {
        DropWalk();
        return false;
    }

    if (!botAI->CanMove())
    {
        NoteDerived(bot, "pp.dodge", "pinned");
        return false;
    }

    Position const* inFlight = WalkInFlight();
    if (inFlight && IsPpDodgeSpotClear(botAI, *inFlight))
    {
        NoteDerived(bot, "pp.dodge", "hold");
        return true;
    }

    Position spot;
    bool interrupt = false;
    std::string branch;
    if (!FindPpDodgeSpot(botAI, spot, interrupt, branch))
    {
        if (RaidObs::Active())
            NoteDerived(bot, "pp.dodge", std::string(kind) + " none");

        return false;
    }

    if (interrupt && bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    float const travel = bot->GetExactDist2d(spot);
    if (!WalkTo(spot, MovementPriority::MOVEMENT_FORCED, true))
    {
        if (RaidObs::Active())
            NoteDerived(bot, "pp.dodge", std::string(kind) + " locked");

        return false;
    }

    if (RaidObs::Active())
    {
        std::string const yards = std::to_string(static_cast<int32>(std::lround(travel)));
        NoteDerived(bot, "pp.dodge", std::string(kind) + " " + branch + " " + yards);
    }

    return true;
}

bool IccPutricideSwapAction::Execute(Event /*event*/)
{
    uint32 defensive = 0;
    bool taunt = false;
    Creature* boss = GetPpBoss(botAI);
    if (!boss || !IsPpSwapTaunter(botAI, defensive, taunt))
        return false;

    if (defensive && botAI->CastSpell(defensive, bot))
        return true;

    if (!taunt || !IccCastClassTaunt(bot, botAI, boss))
        return false;

    AttackDirect(boss);
    return true;
}

bool IccPutricideFeignAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetPpFeignSpell(botAI);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell(spellId, bot);
}

bool IccPutricideVictimBlinkAction::Execute(Event /*event*/)
{
    Position toward;
    uint32 const spellId = GetPpVictimBlink(botAI, toward);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    bot->SetOrientation(bot->GetAngle(toward.GetPositionX(), toward.GetPositionY()));
    return botAI->CastSpell(spellId, bot);
}

bool IccPutricideHandAction::Execute(Event /*event*/)
{
    Player* sharer = GetPpHandTarget(botAI);
    uint32 const spellId = sharer ? AI_VALUE2(uint32, "spell id", "hand of protection") : 0;
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell(spellId, sharer);
}

bool IccPutricidePainSuppressionAction::Execute(Event /*event*/)
{
    Player* sharer = GetPpPainTarget(botAI);
    uint32 const spellId = sharer ? AI_VALUE2(uint32, "spell id", "pain suppression") : 0;
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell(spellId, sharer);
}

bool IccPutricideCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetPpTankDefensive(botAI, "pp.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccPutricideKiteAction::Execute(Event /*event*/)
{
    if (!IsPpKiter(botAI))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (bot->GetExactDist2d(*inFlight) > KITE_REPLAN && IsPpKiteLegSafe(botAI, *inFlight))
            return true;

    Position spot;
    char const* branch = nullptr;
    KiteRoute route;
    if (!GetPpKiteLeg(botAI, spot, branch, route))
    {
        NoteDerived(bot, "pp.kite", "none");
        return false;
    }

    CommitPpKiteRoute(botAI, route);
    if (spot.GetExactDist2d(bot) < KITE_HOLD_YD)
    {
        if (WalkInFlight())
            bot->StopMoving();

        DropWalk();
        NoteDerived(bot, "pp.kite", branch);
        return false;
    }

    Position const* inFlight = WalkInFlight();
    if (inFlight && inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
    {
        NoteDerived(bot, "pp.kite", branch);
        return true;
    }

    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    if (!WalkTo(spot, MovementPriority::MOVEMENT_FORCED, true))
    {
        NoteDerived(bot, "pp.kite", "locked");
        return false;
    }

    NoteDerived(bot, "pp.kite", branch);
    return true;
}

bool IccPutricidePlagueAction::Execute(Event /*event*/)
{
    Position spot;
    char const* branch = nullptr;
    if (!GetPpPlagueWalk(botAI, spot, branch))
    {
        DropWalk();
        return false;
    }

    spot = PpRoundPoint(botAI, spot, round, false);
    Position const* inFlight = WalkInFlight();
    bool const walks = (inFlight && inFlight->GetExactDist2d(spot) <= FOLLOW_REAIM) ||
                       WalkTo(spot, MovementPriority::MOVEMENT_COMBAT, true);
    NotePpWade(botAI, walks && round.wading);
    return walks;
}

bool IccPutricideStackAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetPpStackWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (spot.GetExactDist2d(bot) < STACK_HOLD_YD)
    {
        if (bot->isMoving() && !bot->IsOnParabolicSpline())
            bot->StopMoving();

        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= FOLLOW_REAIM)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT, true);
}

bool IccPutricideAbominationAction::Execute(Event /*event*/)
{
    PpAbomPlan plan;
    if (!GetPpAbomPlan(botAI, plan))
    {
        DropWalk();
        return false;
    }

    if (plan.duty == PpAbomDuty::Drink)
    {
        if (plan.walk)
        {
            if (Position const* inFlight = WalkInFlight())
                if (inFlight->GetExactDist2d(plan.spot) <= WALK_SPOT_TOLERANCE)
                    return true;

            if (bot->IsMovementPreventedByCasting())
                bot->InterruptNonMeleeSpells(true);

            return WalkTo(plan.spot, MovementPriority::MOVEMENT_COMBAT);
        }

        uint32 const now = getMSTime();
        if (!plan.cast || (lastDrinkMs && getMSTimeDiff(lastDrinkMs, now) < DRINK_RETRY_MS))
            return true;

        lastDrinkMs = now;
        bot->StopMoving();
        plan.table->Use(bot);
        return true;
    }

    Unit* base = bot->GetVehicleBase();
    Creature* abo = base ? base->ToCreature() : nullptr;
    if (!abo)
        return false;

    if (plan.duty == PpAbomDuty::Exit)
    {
        driving = false;
        bot->ExitVehicle();
        return true;
    }

    AiObjectContext* aiContext = botAI->GetAiObjectContext();
    if (plan.duty == PpAbomDuty::Spit)
    {
        uint32 const spitId = aiContext->GetValue<uint32>("vehicle spell id", "Regurgitated Ooze")->Get();
        uint32 const before = abo->GetPower(POWER_ENERGY);
        if (!botAI->CastVehicleSpell(spitId, plan.target))
            return false;

        if (abo->GetPower(POWER_ENERGY) < before)
            abo->GetSpellHistory()->AddCooldown(spitId, 0, Milliseconds(SpitRecoveryMs(abo, plan.target, spitId)));

        return true;
    }

    Unit* swing = plan.duty == PpAbomDuty::Slash ? plan.target : plan.slash;
    if (swing && abo->GetVictim() != swing && abo->IsAIEnabled)
        abo->AI()->AttackStart(swing);
    else if (!swing && IsPpAbomBarred(botAI, abo->GetVictim()))
        abo->AttackStop();

    if (plan.walk)
    {
        bool const reaimed = !driving || driveSpot.GetExactDist2d(plan.spot) > DRIVE_REAIM || !abo->isMoving();
        if (reaimed)
        {
            LastMovement& last = AI_VALUE(LastMovement&, "last movement");
            if (driving && last.priority >= MovementPriority::MOVEMENT_COMBAT)
                last.priority = MovementPriority::MOVEMENT_NORMAL;

            driving = true;
            driveSpot = plan.spot;
            MoveTo(bot->GetMapId(), plan.spot.GetPositionX(), plan.spot.GetPositionY(), plan.spot.GetPositionZ(), false,
                   false, false, false, MovementPriority::MOVEMENT_COMBAT);
        }
    }
    else
        driving = false;

    if ((plan.duty == PpAbomDuty::Eat || plan.duty == PpAbomDuty::Trim) && plan.cast)
    {
        uint32 const eatId = aiContext->GetValue<uint32>("vehicle spell id", "Eat Ooze")->Get();
        uint32 const before = abo->GetPower(POWER_ENERGY);
        if (botAI->CanCastVehicleSpell(eatId, abo) && botAI->CastVehicleSpell(eatId, abo) &&
            abo->GetPower(POWER_ENERGY) > before)
            abo->GetSpellHistory()->AddCooldown(eatId, 0, Milliseconds(VEHICLE_SPELL_RECOVERY_MS));
    }

    Unit* slash = plan.duty == PpAbomDuty::Slash && plan.cast ? plan.target : plan.slash;
    if (!slash)
        return true;

    uint32 const slashId = aiContext->GetValue<uint32>("vehicle spell id", "Mutated Slash")->Get();
    if (botAI->CanCastVehicleSpell(slashId, slash) && botAI->CastVehicleSpell(slashId, slash))
        abo->GetSpellHistory()->AddCooldown(slashId, 0, Milliseconds(VEHICLE_SPELL_RECOVERY_MS));

    return true;
}

bool IccPutricideBrakeStopAction::Execute(Event /*event*/)
{
    Creature* boss = GetPpBoss(botAI);
    if (!boss || !IsPpBraked(botAI))
        return false;

    bool stopped = StopPpMinionsOnHeldBoss(botAI);
    if (bot->GetVictim() == boss)
    {
        bot->AttackStop();
        stopped = true;
    }

    if (AI_VALUE(Unit*, "current target") == boss)
    {
        context->GetValue<Unit*>("current target")->Set(nullptr);
        stopped = true;
    }

    return stopped;
}

bool IccPutricideTargetAction::Execute(Event event)
{
    Creature* ooze = GetPpPetShare(botAI);
    if (!ooze)
        return IccDirectAttackAction::Execute(event);

    EncounterHelpers::CommandPetAttack(botAI, ooze);
    Unit* pick = GetPpTarget(botAI);
    if (!pick || AI_VALUE(Unit*, "current target") == pick)
        return false;

    return Attack(pick);
}

bool IccPutricideCastCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetPpCover(botAI);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (!botAI->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(botAI, cover);
    return true;
}

bool IccPutricideHolderHealAction::Execute(Event /*event*/)
{
    Player* target = GetPpHealFirst(botAI);
    return target && CastRaidThroughputHeal(botAI, target);
}

bool IccPutricideSpikeHealAction::Execute(Event /*event*/)
{
    PredictiveHealing::SpikeAnswer answer;
    Player* tank = GetPpSpikeHeal(botAI, answer);
    if (!tank || !PredictiveHealing::CastSpike(botAI, answer, tank, false))
        return false;

    NotePpSpikeCast(botAI, answer);
    return true;
}

bool IccPutricideHealAheadAction::Execute(Event /*event*/)
{
    PredictiveHealing::HealAhead plan;
    bool hold = false;
    Player* target = GetPpHealAhead(botAI, plan, hold);
    if (!target || hold)
        return target != nullptr;

    if (!PredictiveHealing::CastAhead(botAI, plan, target))
        return false;

    NotePpAheadCast(botAI, plan);
    return true;
}

bool IccPutricideSoulstoneAction::Execute(Event /*event*/)
{
    Player* carrier = GetPpSoulstoneTarget(botAI);
    std::vector<Item*> const items = AI_VALUE2(std::vector<Item*>, "inventory items", "soulstone");
    if (!carrier || items.empty())
        return false;

    bot->SetSelection(carrier->GetGUID());
    return UseItem(items.front(), ObjectGuid::Empty, nullptr, carrier);
}

bool IccPutricideStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetPpStandWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    spot = PpRoundPoint(botAI, spot, round, !IsPpReachingTank(botAI));
    if (round.waiting)
    {
        if (WalkInFlight())
            bot->StopMoving();

        DropWalk();
        NotePpWade(botAI, false);
        return false;
    }

    Position const* inFlight = WalkInFlight();
    bool const underway = inFlight && inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE;
    bool const walks = underway || WalkTo(spot, MovementPriority::MOVEMENT_COMBAT, false,
                                          IsPpDragBackwards(botAI, spot));
    NotePpWade(botAI, walks && round.wading);
    return walks && !(underway && IsPpDealerStride(botAI));
}

bool IccPutricideKiteBoostAction::Execute(Event /*event*/) { return UsePpKiteBoost(botAI); }

bool IccPutricideRejuvAction::Execute(Event /*event*/)
{
    Unit* abo = GetPpRejuvTarget(botAI);
    return abo && botAI->CastSpell("rejuvenation", abo);
}

bool IccPutricideCircleAction::Execute(Event /*event*/)
{
    return IsPpCircleDue(botAI) && botAI->CastSpell("demonic circle: summon", bot);
}

bool IccPutricideOpeningAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetPpOpeningWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
        bot->InterruptNonMeleeSpells(true);

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_NORMAL);
}

bool IccPutricidePetHoldAction::Execute(Event /*event*/)
{
    bool const held = IsPpPetHeld(botAI);
    bool const stances = EncounterHelpers::SetMinionStancesForHold(bot, held, heldStances);
    return HoldPpPetBuffs(bot, held, heldBuffs) || stances;
}

bool IccPutricideCirclePrepullAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetPpCirclePrepull(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
        bot->InterruptNonMeleeSpells(true);

    if (bot->GetExactDist2d(spot) > CIRCLE_CAST_REACH)
    {
        if (Position const* inFlight = WalkInFlight())
            if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
                return true;

        return WalkTo(spot, MovementPriority::MOVEMENT_NORMAL);
    }

    DropWalk();
    if (bot->isMoving())
        bot->StopMoving();

    return botAI->CastSpell("demonic circle: summon", bot);
}
