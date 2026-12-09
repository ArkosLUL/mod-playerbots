/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangActions.h"

#include <cmath>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ICCSeams.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"
#include "SaurfangCommon.h"
#include "SaurfangControl.h"
#include "SaurfangCovers.h"
#include "SaurfangDefensives.h"
#include "SaurfangMarks.h"
#include "SaurfangProtect.h"
#include "SaurfangStands.h"
#include "SaurfangState.h"
#include "SaurfangTanks.h"
#include "ServerFacade.h"
#include "Timer.h"

using namespace IccSaurfang;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
}

bool IccDbsRuneSwapAction::Execute(Event /*event*/)
{
    Creature* boss = GetDbsBoss(botAI);
    if (!boss || !IsDbsSwapTaunter(botAI) || !IccCastClassTaunt(bot, botAI, boss))
        return false;

    AttackDirect(boss);
    return true;
}

bool IccDbsRuneYieldAction::Execute(Event /*event*/)
{
    Creature* boss = GetDbsBoss(botAI);
    if (!boss)
        return false;

    if (bot->GetVictim() == boss)
        bot->AttackStop();

    if (AI_VALUE(Unit*, "current target") == boss)
        context->GetValue<Unit*>("current target")->Set(nullptr);

    return true;
}

bool IccDbsBeastTauntAction::Execute(Event /*event*/)
{
    Unit* beast = GetDbsBeastToTaunt(botAI);
    if (!beast || !IccCastClassTaunt(bot, botAI, beast))
        return false;

    AttackDirect(beast);
    return true;
}

bool IccDbsBeastControlAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Unit* beast = GetDbsControlDuty(botAI, spell);
    if (!beast || !spell)
        return false;

    // Typhoon's cone has no facing flag, CastSpell won't turn the bot for it
    if (!bot->HasInArc(CAST_ANGLE_IN_FRONT, beast))
        ServerFacade::instance().SetFacingTo(bot, beast);

    return botAI->CastSpell(spell, beast);
}

bool IccDbsShadowfuryAction::Execute(Event /*event*/)
{
    Unit* center = GetDbsShadowfuryDuty(botAI);
    return center && botAI->CastSpell("shadowfury", center);
}

bool IccDbsRaidCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetDbsCover(botAI);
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

bool IccDbsRighteousFuryAction::Execute(Event /*event*/) { return botAI->CastSpell("righteous fury", bot); }

bool IccDbsMarkHealAction::Execute(Event /*event*/)
{
    bool beacon = false;
    Player* mark = GetDbsMarkWork(botAI, beacon);
    if (!mark)
        return false;

    if (beacon)
        return botAI->CastSpell("beacon of light", mark);

    return CastRaidThroughputHeal(botAI, mark);
}

bool IccDbsProtectAction::Execute(Event /*event*/)
{
    Player* target = GetDbsProtectTarget(botAI);
    return target && botAI->CastSpell("hand of protection", target);
}

bool IccDbsCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetDbsTankDefensive(botAI, "dbs.defensive");
    if (!spellId || !botAI->CastSpell(spellId, bot))
        return false;

    NoteDbsTankDefensive(botAI);
    return true;
}

bool IccDbsCastMarkDefensiveAction::Execute(Event /*event*/)
{
    RaidPredictedHit hit;
    if (!GetDbsMarkHit(botAI, hit))
        return false;

    RaidPersonalPick const pick = GetRaidPersonalDefensive(botAI, ICC_DEFENSIVE_SCOPE, &hit);
    if (!pick)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

bool IccDbsStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetDbsStandWalk(botAI, spot))
    {
        walking = false;
        return false;
    }

    if (walking && bot->isMoving() && walkSpot.GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE && BookedOn(spot))
        return true;

    if (bot->IsMovementPreventedByCasting())
        return false;

    uint32 const now = getMSTime();
    if (walking && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS && BookedOn(spot))
        AI_VALUE(LastMovement&, "last movement").clear();

    walkSpot = spot;
    walking = true;
    walkIssuedMs = now;
    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}

bool IccDbsStandAction::BookedOn(Position const& spot)
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveToX - spot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveToY - spot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}
