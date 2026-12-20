/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutActions.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "FestergutDefensives.h"
#include "FestergutGoo.h"
#include "FestergutStands.h"
#include "FestergutState.h"
#include "FestergutTanks.h"
#include "ICCSharedHelpers.h"
#include "ICCSeams.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"
#include "RitualOfSoulsValues.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Timer.h"

using namespace IccFestergut;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;

bool WalkBreaksChannel(Player* bot)
{
    Spell const* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    if (!channel)
        return false;

    SpellInfo const* spell = channel->GetSpellInfo();
    return spell->Id == SPELL_RITUAL_OF_SOULS_R1 || spell->Id == SPELL_RITUAL_OF_SOULS_R2 || !spell->IsPositive();
}
}

Position const* IccFestergutWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccFestergutWalkAction::WalkTo(Position const& spot, MovementPriority priority)
{
    if (bot->IsMovementPreventedByCasting())
    {
        if (!WalkBreaksChannel(bot))
            return false;

        bot->InterruptSpell(CURRENT_CHANNELED_SPELL);
    }

    uint32 const now = getMSTime();
    bool const ours = walking && BookedOnWalkSpot();
    bool const stalled = ours && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS;
    bool const redirected = ours && bot->isMoving() && walkSpot.GetExactDist2d(spot) > WALK_SPOT_TOLERANCE;
    if (stalled || redirected)
        AI_VALUE(LastMovement&, "last movement").clear();

    walkSpot = spot;
    walking = true;
    if (!MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                false, priority))
        return false;

    walkIssuedMs = now;
    return true;
}

bool IccFestergutWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccFestergutDodgeGooAction::Execute(Event /*event*/)
{
    std::vector<Position> impacts;
    if (!IsFgInGoo(botAI) || !GetFgGoo(botAI, impacts))
    {
        DropWalk();
        return false;
    }

    if (!botAI->CanMove())
        return false;

    Position const* inFlight = WalkInFlight();
    if (inFlight && std::none_of(impacts.begin(), impacts.end(), [inFlight](Position const& impact)
                                 { return impact.GetExactDist2d(*inFlight) < FG_GOO_CLEARANCE; }))
        return true;

    Position spot;
    if (!GetFgGooDodge(botAI, spot))
        return false;

    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    bool const lowered = inFlight && last.priority == MovementPriority::MOVEMENT_FORCED;
    if (lowered)
        last.priority = MovementPriority::MOVEMENT_COMBAT;

    if (WalkTo(spot, MovementPriority::MOVEMENT_FORCED))
        return true;

    if (lowered)
        last.priority = MovementPriority::MOVEMENT_FORCED;

    return false;
}

bool IccFestergutCastPungentDefensiveAction::Execute(Event /*event*/)
{
    RaidPredictedHit hit;
    if (!GetFgPungentHit(botAI, hit, true))
        return false;

    RaidPersonalPick const pick = GetRaidPersonalDefensive(botAI, ICC_DEFENSIVE_SCOPE, &hit);
    if (!pick)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

bool IccFestergutCastPungentCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetFgPungentCover(botAI);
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

bool IccFestergutCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetFgTankDefensive(botAI, "fg.defensive");
    if (!spellId || !botAI->CastSpell(spellId, bot))
        return false;

    NoteFgTankDefensive(botAI);
    return true;
}

bool IccFestergutTankExternalAction::Execute(Event /*event*/)
{
    std::string spell;
    Unit* holder = GetFgTankExternal(botAI, spell);
    return holder && botAI->CastSpell(spell, holder);
}

bool IccFestergutSacrificeHealAction::Execute(Event /*event*/)
{
    std::string spell;
    Unit* paladin = GetFgSacrificeHeal(botAI, spell);
    return paladin && botAI->CastSpell(spell, paladin);
}

bool IccFestergutHolderHealAction::Execute(Event /*event*/)
{
    Player* holder = GetFgHolderHeal(botAI);
    return holder && CastRaidThroughputHeal(botAI, holder);
}

bool IccFestergutTankStanceAction::Execute(Event /*event*/)
{
    char const* stance = GetFgTankStance(botAI);
    return stance && botAI->CastSpell(stance, bot);
}

bool IccFestergutPetHoldAction::Execute(Event /*event*/)
{
    bool const held = IsFgPetHeld(botAI);
    bool const stances = EncounterHelpers::SetMinionStancesForHold(bot, held, heldStances);
    return HoldFgPetBuffs(bot, held, heldBuffs) || stances;
}

bool IccFestergutBloatSwapAction::Execute(Event /*event*/)
{
    Creature* boss = GetFgBoss(botAI);
    if (!boss || !IsFgSwapTaunter(botAI) || !IccCastClassTaunt(bot, botAI, boss))
        return false;

    AttackDirect(boss);
    return true;
}

bool IccFestergutBloatClearAction::Execute(Event /*event*/)
{
    if (!IsFgBloatClear(botAI))
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (!botAI->CastSpell(SPELL_FG_DIVINE_SHIELD, bot))
        return false;

    bot->RemoveAurasDueToSpell(SPELL_FG_DIVINE_SHIELD);
    return true;
}

bool IccFestergutBrakeStopAction::Execute(Event /*event*/)
{
    Creature* boss = GetFgBoss(botAI);
    if (!boss || !IsFgBraked(botAI))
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

    return stopped;
}

bool IccFestergutStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetFgStandWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (IsFgVictimHalt(botAI))
    {
        DropWalk();
        bot->StopMoving();
        AI_VALUE(LastMovement&, "last movement").clear();
        return true;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    if (!WalkTo(spot, MovementPriority::MOVEMENT_COMBAT))
        return false;

    if (IsFgNitroWalk(botAI, spot) && EncounterHelpers::NitroBoostsReady(bot))
        EncounterHelpers::UseNitroBoosts(bot);

    return true;
}
