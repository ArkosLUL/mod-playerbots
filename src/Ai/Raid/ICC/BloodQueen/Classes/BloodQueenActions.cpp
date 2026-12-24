/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenActions.h"

#include <cmath>

#include "BloodQueenBites.h"
#include "BloodQueenCommon.h"
#include "BloodQueenDefensives.h"
#include "BloodQueenFear.h"
#include "BloodQueenHeals.h"
#include "BloodQueenMana.h"
#include "BloodQueenMindControl.h"
#include "BloodQueenPact.h"
#include "BloodQueenShadows.h"
#include "BloodQueenStands.h"
#include "BloodQueenTanks.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccBloodQueen;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr uint32 DETOUR_KEEP_MS = 2000;
constexpr float PLAYER_REAIM = 1.5f;
constexpr float WALK_REAIM = 3.0f;
constexpr float BITE_REACH = 3.0f;
constexpr float PACT_NITRO_FROM = 10.0f;
constexpr float FEAR_WARD_REACH = 28.0f;

bool RushAfter(Player* bot, bool walked, bool rush)
{
    // boots after the walk, they refuse a bot mid-cast and the walk is what drops the cast
    if (walked && rush)
        EncounterHelpers::UseNitroBoosts(bot);

    return walked;
}
}

Position const* IccBqlWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccBqlWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool interrupt)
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
    if (ours && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS)
        last.clear();

    bool const lowered = ours && bot->isMoving() && last.priority == priority &&
                         (priority == MovementPriority::MOVEMENT_FORCED || walkSpot.GetExactDist2d(spot) > WALK_REAIM);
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

bool IccBqlWalkAction::WalkLeg(Position const& leg, Position const& goal, MovementPriority priority)
{
    float const reaim = leg.GetExactDist2d(goal) <= WALK_SPOT_TOLERANCE ? PLAYER_REAIM : WALK_SPOT_TOLERANCE;
    Position const* inFlight = WalkInFlight();
    return (inFlight && inFlight->GetExactDist2d(leg) <= reaim) || WalkTo(leg, priority, true);
}

bool IccBqlWalkAction::StopWalk()
{
    if (!WalkInFlight())
        return false;

    bot->StopMoving();
    AI_VALUE(LastMovement&, "last movement").clear();
    return true;
}

Position IccBqlWalkAction::NextLeg(Position const& goal, bool* blocked)
{
    uint32 const now = getMSTime();
    bool const held = detouring && getMSTimeDiff(legMs, now) <= DETOUR_KEEP_MS;
    legMs = now;
    Position const next = GetBqlWalkVia(botAI, goal, held ? &detour : nullptr, blocked);
    detouring = next.GetExactDist2d(goal) > WALK_SPOT_TOLERANCE;
    if (detouring)
        detour = next;

    return next;
}

bool IccBqlWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccBqlDodgeAction::Execute(Event /*event*/)
{
    if (!IsBqlInShadow(botAI))
    {
        DropWalk();
        return false;
    }

    if (WalkInFlight())
        return true;

    Position spot;
    if (!FindBqlDodgeSpot(botAI, spot))
        return false;

    return WalkTo(spot, MovementPriority::MOVEMENT_FORCED, true);
}

bool IccBqlBiteAction::Execute(Event /*event*/)
{
    Player* target = GetBqlBiteTarget(botAI);
    if (!target)
    {
        DropWalk();
        return false;
    }

    if (botAI->HasAura("ice block", bot))
        botAI->RemoveAura("ice block");

    if (bot->GetExactDist2d(target) > BITE_REACH)
    {
        Position const aim = GetBqlBiteAim(botAI, target);
        bool const walked = WalkLeg(NextLeg(aim), aim, MovementPriority::MOVEMENT_FORCED);
        return RushAfter(bot, walked, IsBqlBiteRush(bot, target));
    }

    DropWalk();
    uint32 const bite = sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_VAMPIRIC_BITE, bot);
    return botAI->CanCastSpell(bite, target, false) && botAI->CastSpell(bite, target);
}

bool IccBqlBiteMeetAction::Execute(Event /*event*/)
{
    Position spot;
    bool blocked = false;
    bool const meet = GetBqlBiteMeet(botAI, spot);
    Position const leg = meet ? NextLeg(spot, &blocked) : spot;
    if (!meet || blocked)
    {
        bool const stopped = StopWalk();
        DropWalk();
        return stopped;
    }

    return WalkLeg(leg, spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccBqlShadowsAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetBqlShadowsWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_FORCED, true);
}

bool IccBqlPactAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetBqlPactWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    bool const walked = WalkLeg(NextLeg(spot), spot, MovementPriority::MOVEMENT_FORCED);
    return RushAfter(bot, walked, bot->GetExactDist2d(spot) > PACT_NITRO_FROM);
}

bool IccBqlCastWhirlDefensiveAction::Execute(Event /*event*/)
{
    RaidPersonalPick const pick = GetBqlWhirlPersonal(botAI);
    if (!pick)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

bool IccBqlCastWhirlCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetBqlWhirlCover(botAI);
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

bool IccBqlCastPactCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetBqlPactCover(botAI);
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

bool IccBqlCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetBqlTankDefensive(botAI, "bql.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccBqlAntiFearAction::Execute(Event event)
{
    if (bot->getClass() != CLASS_PRIEST || IsBqlWardKeeper(botAI))
        return false;

    if (IsBqlSelfWardDue(botAI))
        return botAI->CastSpell("fear ward", bot);

    return RaidAntiFearAction::Execute(event);
}

bool IccBqlAntiFearAction::isUseful()
{
    return bot->getClass() == CLASS_PRIEST && !IsBqlWardKeeper(botAI) &&
           (IsBqlSelfWardDue(botAI) || RaidAntiFearAction::isUseful());
}

bool IccBqlAntiFearAction::FearWindowActive() { return IsBqlFearWindow(botAI); }

bool IccBqlCarrierFearGuardAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetBqlCarrierFearGuard(botAI);
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccBqlKeeperWardAction::Execute(Event /*event*/)
{
    Player* carrier = GetBqlKeeperWardTarget(botAI);
    if (!carrier)
    {
        DropWalk();
        return false;
    }

    if (bot->GetExactDist(carrier) > FEAR_WARD_REACH || !bot->IsWithinLOSInMap(carrier))
    {
        Position const goal = carrier->GetPosition();
        bool const walked = WalkLeg(NextLeg(goal), goal, MovementPriority::MOVEMENT_FORCED);
        return RushAfter(bot, walked, IsBqlKeeperRush(botAI, bot->GetExactDist(carrier) - FEAR_WARD_REACH));
    }

    DropWalk();
    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell("fear ward", carrier);
}

bool IccBqlTremorAction::Execute(Event /*event*/)
{
    if (!IsBqlTremorDue(botAI))
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return botAI->CastSpell("tremor totem", bot);
}

bool IccBqlMassDispelAction::Execute(Event /*event*/)
{
    Player* centre = GetBqlMassDispelTarget(botAI);
    if (!centre)
        return false;

    if (bot->isMoving())
        bot->StopMoving();

    return botAI->CastSpell("mass dispel", centre);
}

bool IccBqlFrenzyCcAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Unit* victim = GetBqlFrenzyCc(botAI, spellId);
    return victim && botAI->CastSpell(spellId, victim);
}

bool IccBqlTankStanceAction::Execute(Event /*event*/)
{
    char const* stance = GetBqlTankStance(botAI);
    return stance && botAI->CastSpell(stance, bot);
}

bool IccBqlInnervateAction::Execute(Event /*event*/)
{
    Player* healer = GetBqlInnervateTarget(botAI);
    return healer && botAI->CastSpell("innervate", healer);
}

std::vector<NextAction> IccBqlInnervateAction::getPrerequisites()
{
    ShapeshiftForm const form = bot->GetShapeshiftForm();
    if (form == FORM_NONE || form == FORM_TREE || form == FORM_MOONKIN)
        return {};

    return {NextAction("caster form")};
}

bool IccBqlHealSpreadAction::Execute(Event /*event*/)
{
    Player* target = GetBqlHealSpreadTarget(botAI);
    return target && CastBqlSpreadHeal(botAI, target);
}

bool IccBqlMirrorHealAction::Execute(Event /*event*/)
{
    bool beacon = false;
    Player* target = GetBqlMirrorHealWork(botAI, urgent, beacon);
    if (!target)
        return false;

    return beacon ? botAI->CastSpell("beacon of light", target) : CastBqlMirrorHeal(botAI, target, urgent);
}

bool IccBqlTauntAction::Execute(Event /*event*/)
{
    Unit* queen = GetBqlTauntTarget(botAI);
    if (!queen || !IccCastClassTaunt(bot, botAI, queen))
        return false;

    AttackDirect(queen);
    return true;
}

bool IccBqlBrakeStopAction::Execute(Event /*event*/)
{
    Creature* queen = GetBqlQueen(botAI);
    if (!queen || !IsBqlBraked(botAI))
        return false;

    bool stopped = false;
    if (bot->GetVictim() == queen)
    {
        bot->AttackStop();
        stopped = true;
    }

    if (AI_VALUE(Unit*, "current target") == queen)
    {
        context->GetValue<Unit*>("current target")->Set(nullptr);
        stopped = true;
    }

    return stopped;
}

bool IccBqlStandAction::Execute(Event /*event*/)
{
    Position spot;
    bool blocked = false;
    bool const walk = GetBqlStandWalk(botAI, spot);
    Position const leg = walk ? NextLeg(spot, &blocked) : spot;
    bool const hold = blocked && IsBqlHoldingStand(botAI);
    if (!walk || hold)
    {
        bool const stopped = (hold || IsBqlStandPaused(botAI)) && StopWalk();
        DropWalk();
        return stopped;
    }

    Position const* inFlight = WalkInFlight();
    bool const walked = (inFlight && inFlight->GetExactDist2d(leg) <= WALK_SPOT_TOLERANCE) ||
                        WalkTo(leg, MovementPriority::MOVEMENT_COMBAT);
    return RushAfter(bot, walked, IsBqlMirrorRush(botAI));
}
