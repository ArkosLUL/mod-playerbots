/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaActions.h"

#include <cmath>
#include <string>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "Pet.h"
#include "RaidCombatHelpers.h"
#include "SindragosaBuffet.h"
#include "SindragosaCommon.h"
#include "SindragosaHeals.h"
#include "SindragosaPredict.h"
#include "SindragosaState.h"
#include "SindragosaSupport.h"
#include "SindragosaTanks.h"
#include "SindragosaUnchained.h"
#include "SindragosaWalks.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccSindragosa;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
}

bool IccSindragosaBossWalkAction::WalkFor(bool (*getter)(PlayerbotAI*, Position&), MovementPriority priority,
                                          bool interrupt, bool nitro)
{
    Position spot;
    if (!getter(botAI, spot))
    {
        walking = false;
        return false;
    }

    auto const boost = [&]()
    {
        if (nitro && IsSgNitroDue(botAI) && EncounterHelpers::NitroBoostsReady(bot))
            EncounterHelpers::UseNitroBoosts(bot);
    };

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
        {
            boost();
            return true;
        }

    // boots after the walk, they refuse a bot mid-cast and the walk is what drops the cast
    bool const walked = WalkTo(spot, priority, interrupt);
    if (walked)
        boost();

    return walked;
}

Position const* IccSindragosaBossWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccSindragosaBossWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool interrupt)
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
    bool const redirect = ours && walkSpot.GetExactDist2d(spot) > WALK_SPOT_TOLERANCE;
    Position booked;
    bool const taken = !ours && GetSgWalkBooked(botAI, booked) &&
                       std::fabs(last.lastMoveShort.GetPositionX() - booked.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
                       std::fabs(last.lastMoveShort.GetPositionY() - booked.GetPositionY()) <= WALK_SPOT_TOLERANCE;
    if (taken || (ours && (redirect || (!bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS))))
        last.clear();

    bool const lowered = ours && bot->isMoving() && last.priority == MovementPriority::MOVEMENT_FORCED;
    if (lowered)
        last.priority = MovementPriority::MOVEMENT_COMBAT;

    walkSpot = spot;
    walking = true;
    if (MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
               false, priority))
    {
        walkIssuedMs = now;
        SetSgWalkBooked(botAI, spot);
        return true;
    }

    if (lowered)
        last.priority = MovementPriority::MOVEMENT_FORCED;

    return false;
}

bool IccSindragosaBossWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccSindragosaColdAction::Execute(Event /*event*/)
{
    return WalkFor(&GetSgColdWalk, MovementPriority::MOVEMENT_FORCED, true, true);
}

bool IccSindragosaSplashAction::Execute(Event /*event*/)
{
    return WalkFor(&GetSgSplashWalk, MovementPriority::MOVEMENT_FORCED, true, false);
}

bool IccSindragosaBombHideAction::Execute(Event /*event*/)
{
    return WalkFor(&GetSgBombHideWalk, MovementPriority::MOVEMENT_FORCED, true, true);
}

bool IccSindragosaBeaconAction::Execute(Event /*event*/)
{
    return WalkFor(&GetSgBeaconWalk, MovementPriority::MOVEMENT_FORCED, true, true);
}

bool IccSindragosaCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetSgTankDefensive(botAI, "sg.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccSindragosaTauntAction::Execute(Event /*event*/)
{
    bool swap = false;
    Unit* boss = GetSgTauntTarget(botAI, swap);
    if (!boss || !IccCastClassTaunt(bot, botAI, boss))
        return false;

    if (swap)
        NoteSgSwapTaunt(botAI);

    AttackDirect(boss);
    return true;
}

bool IccSindragosaTankStanceAction::Execute(Event /*event*/)
{
    char const* stance = GetSgTankStance(botAI);
    return stance && botAI->CastSpell(stance, bot);
}

bool IccSindragosaBuffetHideAction::Execute(Event /*event*/)
{
    return WalkFor(&GetSgBuffetHideWalk, MovementPriority::MOVEMENT_COMBAT, false, false);
}

bool IccSindragosaUnchainedAction::Execute(Event /*event*/)
{
    return WalkFor(&GetSgUnchainedWalk, MovementPriority::MOVEMENT_COMBAT, true, false);
}

bool IccSindragosaPurgeAction::Execute(Event /*event*/)
{
    bool drop = false;
    uint32 const spellId = GetSgPurge(botAI, drop);
    if (!spellId)
        return false;

    if (drop)
    {
        bot->RemoveAurasDueToSpell(spellId);
        return true;
    }

    if (bot->HasAura(spellId))
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell(spellId, bot);
}

bool IccSindragosaFreedomAction::Execute(Event /*event*/)
{
    Unit* target = GetSgFreedomTarget(botAI);
    return target && botAI->CastSpell("hand of freedom", target);
}

bool IccSindragosaCoverAction::Execute(Event /*event*/)
{
    std::string spell;
    Unit* holder = GetSgCoverTarget(botAI, spell);
    return holder && botAI->CastSpell(spell, holder);
}

bool IccSindragosaRaidCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetSgRaidCover(botAI);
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

bool IccSindragosaBeaconHealAction::Execute(Event /*event*/)
{
    std::string spell;
    Unit* target = GetSgBeaconHealTarget(botAI, spell);
    return target && botAI->CastSpell(spell, target);
}

bool IccSindragosaLightBeaconAction::Execute(Event /*event*/)
{
    Player* tank = GetSgLightBeaconTarget(botAI);
    return tank && botAI->CastSpell("beacon of light", tank);
}

bool IccSindragosaFlyInShieldAction::Execute(Event /*event*/)
{
    std::string spell;
    Unit* target = GetSgFlyInShieldTarget(botAI, spell);
    return target && botAI->CastSpell(spell, target);
}

bool IccSindragosaCircleSummonAction::Execute(Event /*event*/)
{
    return IsSgCircleSummonDue(botAI) && botAI->CastSpell("demonic circle: summon", bot);
}

bool IccSindragosaCircleTeleportAction::Execute(Event /*event*/)
{
    if (!IsSgCircleTeleportDue(botAI))
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell("demonic circle: teleport", bot);
}

bool IccSindragosaColdLeapAction::Execute(Event /*event*/)
{
    float facing = 0.0f;
    uint32 const spellId = GetSgColdLeap(botAI, facing);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    // end the walk first, a running one overrides the facing and the leap goes the wrong way
    bot->GetMotionMaster()->Clear();
    bot->StopMoving();
    AI_VALUE(LastMovement&, "last movement").clear();
    bot->SetOrientation(facing);
    bool const cast = botAI->CastSpell(spellId, bot);
    if (!cast)
        NoteSgLeapFailed(botAI);
    else if (RaidObs::Active())
        NoteDerived(bot, "sg.leap", std::to_string(spellId));

    return cast;
}

bool IccSindragosaSpikeHealAction::Execute(Event /*event*/)
{
    PredictiveHealing::SpikeAnswer answer;
    Player* tank = GetSgSpikeHeal(botAI, answer);
    if (!tank || !CastSgSpikeHeal(botAI, answer, tank))
        return false;

    NoteSgSpikeHeal(botAI, answer);
    return true;
}

bool IccSindragosaHealAheadAction::Execute(Event /*event*/)
{
    PredictiveHealing::HealAhead plan;
    bool hold = false;
    Player* target = GetSgHealAhead(botAI, plan, hold);
    if (!target || hold)
        return target != nullptr;

    if (!PredictiveHealing::CastAhead(botAI, plan, target))
        return false;

    NoteSgHealAhead(botAI, plan);
    return true;
}

bool IccSindragosaHealAction::Execute(Event /*event*/)
{
    Player* target = GetSgHealTarget(botAI);
    auto const late = [this](std::string const& heal)
    {
        uint32 const spellId = AI_VALUE2(uint32, "spell id", heal);
        return spellId && IsSgCastLate(botAI, sSpellMgr->GetSpellInfo(spellId));
    };

    return target && CastRaidThroughputHeal(botAI, target, late);
}

bool IccSindragosaHoldAction::Execute(Event /*event*/)
{
    uint8 const due = GetSgHoldDue(botAI);
    if (!due)
        return false;

    Creature* boss = GetSgBoss(botAI);
    auto const [victim, target, autoRepeat, shot] = GetSgHoldUnits(botAI);
    auto const stops = [&](Unit* unit, SgTombAim aim)
    {
        if (!unit)
            return false;

        bool const tomb = unit->GetEntry() == NPC_SG_ICE_TOMB;
        return ((due & SG_HOLD_ALL) && !tomb) || ((due & SG_HOLD_HER) && unit == boss) ||
               ((due & SG_HOLD_TOMB) && tomb && IsSgTombStop(botAI, unit, aim));
    };

    bool acted = false;
    if (autoRepeat && (stops(shot, SgTombAim::Shot) || (!shot && (due & SG_HOLD_ALL))))
    {
        bot->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);
        acted = true;
    }

    if (stops(victim, SgTombAim::Swing))
    {
        bot->AttackStop();
        acted = true;
    }

    if (stops(target, SgTombAim::Target))
    {
        context->GetValue<Unit*>("current target")->Set(nullptr);
        acted = true;
    }

    Guardian* pet = bot->GetGuardianPet();
    if ((due & SG_HOLD_TOMB) && IsSgPetTombStop(botAI, pet))
    {
        EncounterHelpers::StopPet(botAI);
        acted = true;
    }

    if (due & SG_HOLD_CAST)
    {
        bot->InterruptNonMeleeSpells(false);
        acted = true;
    }

    return acted;
}

bool IccSindragosaTombAoeAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Position at;
    if (!GetSgTombAoe(botAI, spellId, at))
        return false;

    bool const cast = botAI->CastSpell(spellId, at.GetPositionX(), at.GetPositionY(), at.GetPositionZ());
    if (cast && RaidObs::Active())
        NoteDerived(bot, "sg.aoe", std::to_string(spellId));

    return cast;
}

bool IccSindragosaStandAction::Execute(Event /*event*/)
{
    if (IsSgStandHalted(botAI))
    {
        if (!bot->isMoving())
            return false;

        bot->StopMoving();
        AI_VALUE(LastMovement&, "last movement").clear();
        return true;
    }

    return WalkFor(&GetSgStandWalk, MovementPriority::MOVEMENT_COMBAT, IsSgTailDodge(botAI), false);
}
