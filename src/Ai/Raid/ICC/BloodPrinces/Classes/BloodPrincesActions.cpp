/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesActions.h"

#include <algorithm>
#include <cmath>

#include "BloodPrincesBombs.h"
#include "BloodPrincesDefensives.h"
#include "BloodPrincesDispels.h"
#include "BloodPrincesFlames.h"
#include "BloodPrincesNuclei.h"
#include "BloodPrincesPlaces.h"
#include "BloodPrincesStands.h"
#include "BloodPrincesTanks.h"
#include "BloodPrincesTargets.h"
#include "BloodPrincesVortex.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "ICCSeams.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "ServerFacade.h"
#include "Spell.h"
#include "Timer.h"

using namespace IccBloodPrinces;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr float REAIM = 2.0f;
constexpr float CLAIM_TURN = static_cast<float>(M_PI) / 4.0f;
}

Position const* IccBpcWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccBpcWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool interrupt)
{
    if (bot->IsMovementPreventedByCasting())
    {
        if (!interrupt)
            return false;

        bot->InterruptNonMeleeSpells(true);
    }

    uint32 const now = getMSTime();
    if (walking && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS && BookedOnWalkSpot())
        AI_VALUE(LastMovement&, "last movement").clear();

    walkSpot = spot;
    walking = true;
    walkIssuedMs = now;
    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, priority);
}

bool IccBpcWalkAction::StopWalk()
{
    if (!WalkInFlight())
    {
        DropWalk();
        return false;
    }

    bot->StopMoving();
    AI_VALUE(LastMovement&, "last movement").clear();
    DropWalk();
    return true;
}

void IccBpcWalkAction::ClaimWalk(Position const& spot)
{
    if (Position const* inFlight = WalkInFlight())
    {
        float const turn = Position::NormalizeOrientation(bot->GetAngle(&spot) - bot->GetAngle(inFlight));
        if (std::min(turn, 2.0f * static_cast<float>(M_PI) - turn) <= CLAIM_TURN)
            return;
    }

    AI_VALUE(LastMovement&, "last movement").clear();
}

bool IccBpcWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccBpcDodgeAction::Execute(Event /*event*/)
{
    BpcDodge const dodge = GetBpcDodge(botAI);
    if (dodge == BpcDodge::None)
    {
        DropWalk();
        return false;
    }

    if (WalkInFlight())
        return true;

    Position spot;
    if (!FindBpcDodgeSpot(botAI, dodge, spot))
        return false;

    return WalkTo(spot, MovementPriority::MOVEMENT_FORCED, dodge == BpcDodge::Inside);
}

bool IccBpcCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetBpcTankDefensive(botAI, "bpc.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccBpcCastLanceDefensiveAction::Execute(Event /*event*/)
{
    RaidPredictedHit hit;
    if (!GetBpcLanceHit(botAI, hit))
        return false;

    RaidPersonalPick const pick = GetRaidPersonalDefensive(botAI, ICC_DEFENSIVE_SCOPE, &hit);
    if (!pick)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

bool IccBpcLanceExternalAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Player* target = GetBpcLanceExternal(botAI, spell);
    if (!target || !spell)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell(spell, target);
}

bool IccBpcCastRaidCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetBpcRaidCover(botAI);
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

bool IccBpcCastPrisonDefensiveAction::Execute(Event /*event*/)
{
    RaidPersonalPick const pick = GetBpcPrisonDefensive(botAI);
    if (!pick)
        return false;

    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

bool IccBpcCastFlameDefensiveAction::Execute(Event /*event*/)
{
    RaidPersonalPick const pick = GetBpcFlameDefensive(botAI);
    if (!pick)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

bool IccBpcDispelAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Player* carrier = GetBpcDispelTarget(botAI, spell);
    if (!carrier || !spell)
        return false;

    if (IsBpcMassDispel(spell) && bot->isMoving())
        bot->StopMoving();

    return botAI->CastSpell(spell, carrier);
}

bool IccBpcBrakeStopAction::Execute(Event /*event*/)
{
    Creature* prince = GetBpcBrakeTarget(botAI);
    if (!prince)
        return false;

    bool stopped = false;
    if (bot->GetVictim() == prince)
    {
        bot->AttackStop();
        stopped = true;
    }

    Spell* autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    if (autoRepeat && autoRepeat->m_targets.GetUnitTarget() == prince)
    {
        bot->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);
        stopped = true;
    }

    if (AI_VALUE(Unit*, "current target") == prince)
    {
        context->GetValue<Unit*>("current target")->Set(nullptr);
        stopped = true;
    }

    return stopped;
}

bool IccBpcHandsOffAction::Execute(Event /*event*/) { return StopBpcHandsOff(botAI); }

bool IccBpcTargetAction::Execute(Event /*event*/)
{
    Unit* pick = GetBpcTarget(botAI);
    Unit* petPick = GetBpcPetTarget(botAI);
    if (petPick == pick)
        return AttackDirect(pick);

    EncounterHelpers::CommandPetAttack(botAI, petPick);
    return pick && AI_VALUE(Unit*, "current target") != pick && Attack(pick);
}

bool IccBpcBallAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetBpcBallWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= REAIM)
            return true;

    ClaimWalk(spot);
    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT, true);
}

bool IccBpcBallWaitAction::Execute(Event /*event*/)
{
    Creature* ball = GetBpcBallWaitStop(botAI);
    if (!ball)
        return false;

    bot->StopMoving();
    AI_VALUE(LastMovement&, "last movement").clear();
    if (RaidObs::Active())
        NoteDerived(bot, "bpc.wait", "stop " + std::to_string(ball->GetGUID().GetCounter()));

    return true;
}

bool IccBpcPrinceTauntAction::Execute(Event /*event*/)
{
    if (Unit* prince = GetBpcPrinceToTaunt(botAI))
    {
        if (!IccCastClassTaunt(bot, botAI, prince))
            return false;

        AttackDirect(prince);
        return true;
    }

    Player* member = GetBpcDefenseTarget(botAI);
    return member && botAI->CastSpell(SPELL_BPC_RIGHTEOUS_DEFENSE, member);
}

bool IccBpcNucleusAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    if (Unit* nucleus = GetBpcNucleusToHit(botAI, spell))
    {
        DropWalk();
        // Death Coil's script needs the nucleus in front, CastSpell won't turn for it
        ServerFacade::instance().SetFacingTo(bot, nucleus);
        return botAI->CastSpell(spell, nucleus);
    }

    Position spot;
    if (!GetBpcNucleusWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    Position waypoint;
    BpcDetour const detour = FindBpcVortexDetour(botAI, spot, waypoint, true);
    if (detour == BpcDetour::Wait)
        return StopWalk();

    if (detour == BpcDetour::Via)
        spot = waypoint;

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= REAIM)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccBpcSoakAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetBpcSoakWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= REAIM)
            return true;

    ClaimWalk(spot);
    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccBpcStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetBpcStandWalk(botAI, spot))
    {
        if (IsBpcPlaceWalkOver(botAI))
            return StopWalk();

        DropWalk();
        return false;
    }

    bool const urgent = IsBpcUrgentWalk(botAI);
    Position waypoint;
    BpcDetour const detour = FindBpcVortexDetour(botAI, spot, waypoint, !urgent);
    if (detour == BpcDetour::Wait)
        return StopWalk();

    if (detour == BpcDetour::Via)
        spot = waypoint;

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    return WalkTo(spot, urgent ? MovementPriority::MOVEMENT_FORCED : MovementPriority::MOVEMENT_COMBAT, urgent);
}

bool IccBpcNitroAction::Execute(Event /*event*/)
{
    char const* reason = GetBpcNitroWalk(botAI);
    if (!reason || !EncounterHelpers::UseNitroBoosts(bot))
        return false;

    if (RaidObs::Active())
        RaidObs::Note(bot, "bpc.nitro", reason);

    return true;
}

bool IccBpcKelesethHealAction::Execute(Event /*event*/)
{
    Player* owner = GetBpcKelesethHeal(botAI);
    return owner && CastRaidThroughputHeal(botAI, owner);
}

bool IccBpcFrostPresenceAction::Execute(Event /*event*/) { return botAI->CastSpell("frost presence", bot); }

bool IccBpcMisdirectAction::Execute(Event /*event*/)
{
    Player* holder = GetBpcMisdirectTarget(botAI);
    return holder && botAI->CastSpell("misdirection", holder);
}

bool IccBpcHolderBuffAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Player* holder = GetBpcHolderBuff(botAI, spell);
    return holder && botAI->CastSpell(spell, holder);
}
