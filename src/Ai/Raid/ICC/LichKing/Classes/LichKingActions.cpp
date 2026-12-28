/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingActions.h"

#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "LichKingCommon.h"
#include "LichKingControl.h"
#include "LichKingDispels.h"
#include "LichKingHealers.h"
#include "LichKingHots.h"
#include "LichKingInfest.h"
#include "LichKingLift.h"
#include "LichKingPets.h"
#include "LichKingPredict.h"
#include "LichKingRedirects.h"
#include "LichKingRound.h"
#include "LichKingSaves.h"
#include "LichKingTanks.h"
#include "LichKingTraps.h"
#include "LichKingWalks.h"
#include "ObjectAccessor.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccLichKing;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr float NITRO_FROM = 8.0f;
constexpr float FM_FLOOR_REACH = 50.0f;
}

bool IccLkWalkAction::WalkFor(bool (*getter)(PlayerbotAI*, Position&), MovementPriority priority, bool interrupt,
                              NitroRule nitro, bool reaim, bool preempt, BackwardRule backward)
{
    Position spot;
    if (!getter(botAI, spot))
    {
        walking = false;
        return false;
    }

    Position const* inFlight = WalkInFlight();
    bool const back = backward && backward(botAI, spot, inFlight && walkBackward);
    if (inFlight && walkBackward == back && inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
        return true;

    // boots after the walk, they refuse a bot mid-cast and the walk is what drops the cast
    bool const walked = WalkTo(spot, priority, interrupt, reaim, preempt, back);
    if (walked && nitro && bot->GetExactDist2d(spot) > NITRO_FROM && EncounterHelpers::NitroBoostsReady(bot) &&
        nitro(botAI, spot))
        EncounterHelpers::UseNitroBoosts(bot);

    return walked;
}

Position const* IccLkWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccLkWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool interrupt, bool reaim,
                             bool preempt, bool backward)
{
    if (bot->IsMovementPreventedByCasting())
    {
        if (!interrupt)
            return false;

        bot->InterruptNonMeleeSpells(true);
    }

    uint32 const now = getMSTime();
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    bool const ours = walking && BookedOnWalkSpot();
    bool const stalled = !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS;
    if (ours && (stalled || walkBackward != backward))
        last.clear();

    MovementPriority const booked = last.priority;
    bool const lowered = booked >= priority &&
                         (preempt || (ours && bot->isMoving() &&
                                      (reaim || priority == MovementPriority::MOVEMENT_FORCED)));
    if (lowered)
        last.priority = static_cast<MovementPriority>(static_cast<int>(priority) - 1);

    walkSpot = spot;
    walking = true;
    walkBackward = backward;
    walkIssuedMs = now;
    float const z = spot.GetExactDist2d(LK_FROSTMOURNE) <= FM_FLOOR_REACH ? LK_FROSTMOURNE.GetPositionZ()
                                                                          : LK_CENTER.GetPositionZ();
    if (MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), z, false, false, false, true, priority, false,
               backward))
        return true;

    if (lowered)
        last.priority = booked;

    return false;
}

bool IccLkWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccLichKingQuakeAction::Execute(Event /*event*/)
{
    if (IsLkSphereStopDue(botAI))
    {
        bot->StopMoving();
        AI_VALUE(LastMovement&, "last movement").clear();
        return true;
    }

    return WalkFor(&GetLkQuakeWalk, MovementPriority::MOVEMENT_FORCED, true, &IsLkQuakeRunTight);
}

bool IccLichKingShadowTrapAction::Execute(Event /*event*/)
{
    return WalkFor(&GetLkTrapWalk, MovementPriority::MOVEMENT_FORCED, !IsLkCastBeforeTrap(botAI), nullptr, false,
                   true);
}

bool IccLichKingCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetLkTankDefensive(botAI, "lk.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccLichKingTankStanceAction::Execute(Event /*event*/)
{
    char const* stance = GetLkTankStance(botAI);
    return stance && botAI->CastSpell(stance, bot);
}

bool IccLichKingTauntAction::Execute(Event /*event*/)
{
    uint32 aoeSpell = 0;
    Unit* unit = GetLkTauntTarget(botAI, aoeSpell);
    if (!unit)
        return false;

    if (unit->GetEntry() == NPC_LK_VILE_SPIRIT)
        return botAI->CastSpell(IcecrownHelpers::TauntName(bot), unit);

    bool const cast = aoeSpell ? botAI->CastSpell(aoeSpell, bot) : IccCastClassTaunt(bot, botAI, unit);
    if (!cast)
        return false;

    AttackDirect(unit);
    return true;
}

bool IccLichKingGhoulPickupAction::Execute(Event /*event*/)
{
    PickupDuty duty;
    Unit* target = nullptr;
    if (!GetLkPickup(botAI, duty, target))
        return false;

    Position const& at = duty.spot;
    return duty.ground ? botAI->CastSpell(duty.spell, at.GetPositionX(), at.GetPositionY(), at.GetPositionZ())
                       : botAI->CastSpell(duty.spell, target);
}

bool IccLichKingSpiritThrowAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Unit* spirit = GetLkSpiritThrow(botAI, spellId);
    return spirit && botAI->CastSpell(spellId, spirit);
}

bool IccLichKingPlagueCureAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Unit* carrier = GetLkCureTarget(botAI, spellId);
    return carrier && botAI->CastSpell(spellId, carrier);
}

bool IccLichKingPlagueWalkAction::Execute(Event /*event*/)
{
    return WalkFor(&GetLkPlagueWalk, MovementPriority::MOVEMENT_FORCED, true, &IsLkPlagueRunTight);
}

bool IccLichKingReaperExternalAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Unit* target = GetLkReaperExternal(botAI, spellId);
    return target && botAI->CastSpell(spellId, target);
}

bool IccLichKingInfestCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetLkInfestCover(botAI);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (IsRaidCoverChannel(cover) && bot->isMoving())
        bot->StopMoving();

    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (bot->getClass() == CLASS_DRUID && info && info->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK)
        botAI->RemoveShapeshift();

    if (!botAI->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(botAI, cover);
    return true;
}

Player* IccLichKingSpiritRedirectAction::GetRedirectTank() { return GetLkSpiritRedirectTank(botAI); }

Player* IccLichKingShamblingRedirectAction::GetRedirectTank() { return GetLkShamblingRedirectTank(botAI); }

Unit* IccLichKingShamblingRedirectAction::GetThreatDumpTarget() { return GetLkShamblingDumpTarget(botAI); }

Unit* IccLichKingSpiritRedirectAction::GetThreatDumpTarget() { return nullptr; }

bool IccLichKingInfestShieldAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Unit* member = GetLkInfestShieldTarget(botAI, spellId);
    return member && botAI->CastSpell(spellId, member);
}

bool IccLichKingInfestLiftAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Player* member = GetLkInfestLiftTarget(botAI, spellId);
    return member && botAI->CastSpell(spellId, member);
}

bool IccLichKingInfestHotAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Player* member = GetLkInfestHotTarget(botAI, spellId);
    return member && botAI->CastSpell(spellId, member);
}

bool IccLichKingInfestWardAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetLkInfestWard(botAI);
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccLichKingTranquilizeAction::Execute(Event /*event*/)
{
    Unit* add = GetLkTranquilizeTarget(botAI);
    return add && botAI->CastSpell("tranquilizing shot", add);
}

bool IccLichKingStunAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Unit* add = GetLkStunTarget(botAI, spellId);
    return add && LkCastControl(botAI, add, spellId);
}

bool IccLichKingSilenceDispelAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Unit* member = GetLkSilenceDispelTarget(botAI, spellId);
    return member && botAI->CastSpell(spellId, member);
}

bool IccLichKingTotemAction::Execute(Event /*event*/)
{
    char const* totem = GetLkTotemSwap(botAI);
    return totem && botAI->CastSpell(totem, bot);
}

bool IccLichKingSplashStopAction::Execute(Event /*event*/)
{
    if (!bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
        return false;

    bot->InterruptSpell(CURRENT_CHANNELED_SPELL);
    return true;
}

bool IccLichKingPetHoldAction::Execute(Event /*event*/)
{
    bool const stances = EncounterHelpers::SetMinionStancesForHold(bot, IsLkPetHeld(botAI), heldStances);
    OrderLkPets(botAI);
    return stances;
}

bool IccLichKingBrakeStopAction::Execute(Event /*event*/)
{
    bool stopped = false;
    if (IsLkBrakedOn(botAI, bot->GetVictim()))
    {
        bot->AttackStop();
        stopped = true;
    }

    Spell* autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    if (autoRepeat &&
        IsLkBrakedOn(botAI, ObjectAccessor::GetUnit(*bot, autoRepeat->m_targets.GetUnitTargetGUID())))
    {
        bot->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);
        stopped = true;
    }

    if (IsLkBrakedOn(botAI, AI_VALUE(Unit*, "current target")))
    {
        context->GetValue<Unit*>("current target")->Set(nullptr);
        stopped = true;
    }

    Unit* pick = AI_VALUE(Unit*, "current target");
    bool recall = false;
    for (Unit* controlled : bot->m_Controlled)
    {
        if (!IsLkMinionBraked(botAI, controlled))
            continue;

        Creature* minion = controlled->ToCreature();
        minion->CastStop();
        if (!pick || !EncounterHelpers::CommandPetAttack(minion, pick))
            recall = true;

        stopped = true;
    }

    if (recall)
        EncounterHelpers::CallBackPets(bot);

    return stopped;
}

bool IccLkHealAction::StopToHeal()
{
    if (!bot->isMoving() || !IsLkStackHeldToHeal(botAI))
        return false;

    bot->StopMoving();
    AI_VALUE(LastMovement&, "last movement").clear();
    return true;
}

bool IccLichKingSplitHealAction::Execute(Event /*event*/)
{
    Player* target = GetLkSplitHealTarget(botAI);
    if (!target)
        return false;

    StopToHeal();
    if (!CastRaidThroughputHeal(botAI, target))
        return false;

    if (target == GetLkDrainHealTarget(botAI))
        botAI->MarkHealAhead();

    return true;
}

bool IccLichKingSpikeHealAction::Execute(Event /*event*/)
{
    PredictiveHealing::SpikeAnswer answer;
    Player* tank = GetLkSpikeHeal(botAI, answer);
    LkState const* st = LkStateOf(bot);
    if (!tank || !st || !PredictiveHealing::CastSpike(botAI, answer, tank, HealsWithInstantsOnly(*st, bot)))
        return false;

    NoteLkSpikeCast(botAI, answer);
    return true;
}

bool IccLichKingHealAheadAction::Execute(Event /*event*/)
{
    if (StopToHeal())
        return true;

    PredictiveHealing::HealAhead plan;
    bool hold = false;
    Player* target = GetLkHealAhead(botAI, plan, hold);
    if (!target || hold)
        return target != nullptr;

    if (!PredictiveHealing::CastAhead(botAI, plan, target))
        return false;

    NoteLkAheadCast(botAI, plan);
    return true;
}

bool IccLichKingBeaconAction::Execute(Event /*event*/)
{
    Player* holder = GetLkBeaconTarget(botAI);
    return holder && botAI->CastSpell("beacon of light", holder);
}

bool IccLichKingSoulstoneAction::Execute(Event /*event*/)
{
    Player* target = GetLkSoulstoneTarget(botAI);
    std::vector<Item*> const items = AI_VALUE2(std::vector<Item*>, "inventory items", "soulstone");
    if (!target || items.empty() || !items.front())
        return false;

    bot->SetSelection(target->GetGUID());
    return UseItem(items.front(), ObjectGuid::Empty, nullptr, target);
}

bool IccLichKingStandAction::Execute(Event /*event*/)
{
    bool const urgent = IsLkStandUrgent(botAI);
    return WalkFor(&GetLkStandWalk, urgent ? MovementPriority::MOVEMENT_FORCED : MovementPriority::MOVEMENT_COMBAT,
                   false, urgent ? &IsLkWinterRunTight : nullptr, true, false, &IsLkHolderBackward);
}
