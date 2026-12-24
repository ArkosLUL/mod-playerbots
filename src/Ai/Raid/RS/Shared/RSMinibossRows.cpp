/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSMinibossRows.h"

#include <cmath>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GenericSpellActions.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "Timer.h"

using namespace RsMiniboss;

namespace
{
constexpr float WALK_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr float YIELD_AREA_REACH = 15.0f;
}

bool RsWalkTrigger::IsActive()
{
    Walk walk;
    return _walk(botAI, walk);
}

bool RsWalkAction::Booked()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - _spot.GetPositionX()) <= WALK_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - _spot.GetPositionY()) <= WALK_TOLERANCE;
}

bool RsWalkAction::Execute(Event /*event*/)
{
    Walk walk;
    if (!_walk(botAI, walk) || !botAI->CanMove())
    {
        _walking = false;
        return false;
    }

    bool const ours = _walking && Booked();
    bool const same = _spot.GetExactDist2d(walk.spot) <= WALK_TOLERANCE;
    if (ours && same && bot->isMoving())
        return true;

    if (bot->IsMovementPreventedByCasting())
    {
        if (!walk.urgent)
            return false;

        bot->InterruptNonMeleeSpells(true);
    }

    uint32 const now = getMSTime();
    if (ours && (bot->isMoving() ? !same : getMSTimeDiff(_issuedMs, now) > WALK_STALL_MS))
        AI_VALUE(LastMovement&, "last movement").clear();

    _spot = walk.spot;
    _walking = true;
    if (!MoveTo(bot->GetMapId(), walk.spot.GetPositionX(), walk.spot.GetPositionY(), walk.spot.GetPositionZ(), false,
                false, false, false,
                walk.urgent ? MovementPriority::MOVEMENT_FORCED : MovementPriority::MOVEMENT_COMBAT))
        return false;

    _issuedMs = now;
    return true;
}

bool RsTargetTrigger::IsActive()
{
    Unit* pick = _resolve(botAI);
    return pick && (AI_VALUE(Unit*, "current target") != pick || RaidPetOffPick(botAI, pick));
}

bool RsTargetAction::Execute(Event /*event*/) { return AttackDirect(_resolve(botAI)); }

bool RsTauntTrigger::IsActive() { return _taunt(botAI) != nullptr; }

bool RsTauntAction::Execute(Event /*event*/)
{
    Creature* unit = _taunt(botAI);
    if (!unit)
        return false;

    bool const single = TauntUsable(bot) && bot->IsWithinCombatRange(unit, RS_TAUNT_RANGE);
    if (!(single ? EncounterHelpers::CastClassTaunt(botAI, unit) : CastAreaTaunt(botAI, unit)))
        return false;

    AttackDirect(unit);
    return true;
}

bool RsCastTrigger::IsActive()
{
    RsCast cast;
    return _cast(botAI, cast);
}

bool RsCastAction::Execute(Event /*event*/)
{
    RsCast cast;
    if (!_cast(botAI, cast) || !cast.target)
        return false;

    if (cast.cutsCast && bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return cast.spellId ? botAI->CastSpell(cast.spellId, cast.target) : botAI->CastSpell(cast.spell, cast.target);
}

bool RsCoverTrigger::IsActive() { return _cover(botAI) != RaidCover::None; }

bool RsCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = _cover(botAI);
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

bool RsRedirectTrigger::IsActive()
{
    if (bot->getClass() != CLASS_HUNTER && bot->getClass() != CLASS_ROGUE)
        return false;

    RsRedirect redirect;
    if (!_redirect(botAI, redirect) || !redirect.tank || redirect.tank == bot)
        return false;

    if (bot->getClass() == CLASS_ROGUE)
        return botAI->CanCastSpell("tricks of the trade", redirect.tank);

    return bot->HasAura(SPELL_MISDIRECTION_PROC) ? redirect.dump != nullptr
                                                 : botAI->CanCastSpell("misdirection", redirect.tank);
}

Player* RsRedirectAction::GetRedirectTank()
{
    RsRedirect redirect;
    return _redirect(botAI, redirect) ? redirect.tank : nullptr;
}

Unit* RsRedirectAction::GetThreatDumpTarget()
{
    RsRedirect redirect;
    return _redirect(botAI, redirect) ? redirect.dump : nullptr;
}

bool RsYieldTrigger::IsActive()
{
    RsYield yield;
    if (!_yield(botAI, yield) || !yield.unit)
        return false;

    Unit* current = AI_VALUE(Unit*, "current target");
    return EncounterHelpers::IsAttackingTarget(bot, yield.unit) || !current || !current->IsAlive();
}

bool RsYieldAction::Execute(Event /*event*/)
{
    RsYield yield;
    if (!_yield(botAI, yield) || !yield.unit)
        return false;

    bool const stopped = EncounterHelpers::StopAttackingTarget(bot, yield.unit);
    Unit* current = AI_VALUE(Unit*, "current target");
    return ((!current || !current->IsAlive()) && EncounterHelpers::SelectTarget(botAI, yield.unit)) || stopped;
}

float RsYieldMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    RsYield yield;
    if (!_yield(botAI, yield) || !yield.unit)
        return 1.0f;

    if (yield.area && IsRaidAreaDamage(botAI, action, _splash) && bot->GetExactDist2d(yield.unit) <= YIELD_AREA_REACH)
        return 0.0f;

    Unit* target = action->GetTarget();
    return target == yield.unit || (!target && AI_VALUE(Unit*, "current target") == yield.unit) ? 0.0f : 1.0f;
}
