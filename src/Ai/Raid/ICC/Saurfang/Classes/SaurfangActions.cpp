/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangActions.h"

#include <cmath>

#include "Creature.h"
#include "EncounterHelpers.h"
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
#include "SaurfangKite.h"
#include "SaurfangMarks.h"
#include "SaurfangOpening.h"
#include "SaurfangProtect.h"
#include "SaurfangStands.h"
#include "SaurfangState.h"
#include "SaurfangTanks.h"
#include "SaurfangTraps.h"
#include "ServerFacade.h"
#include "Timer.h"

using namespace IccSaurfang;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr float KITE_NITRO_REACH = 8.0f;
constexpr float KITE_NITRO_WALK = 10.0f;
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
    DbsBeastTaunt taunt;
    if (!GetDbsBeastTaunt(botAI, taunt))
        return false;

    bool const cast = taunt.second ? botAI->CastSpell(taunt.second, taunt.target)
                                   : IccCastClassTaunt(bot, botAI, taunt.beast);
    if (!cast)
        return false;

    AttackDirect(taunt.beast);
    return true;
}

bool IccDbsTargetAction::Execute(Event event)
{
    Unit* pick = GetDbsTarget(botAI);
    if (pick && IsRaidOpenerHeld(botAI, ICC_OPENER, pick))
        return false;

    return IccDirectAttackAction::Execute(event);
}

bool IccDbsBeastControlAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Unit* beast = GetDbsControlDuty(botAI, spell);
    return beast && spell && botAI->CastSpell(spell, beast);
}

bool IccDbsKiteEscapeAction::Execute(Event /*event*/)
{
    Position toward;
    char const* spell = GetDbsKiteEscape(botAI, toward);
    if (!spell)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    bot->SetOrientation(bot->GetAngle(toward.GetPositionX(), toward.GetPositionY()));
    return botAI->CastSpell(spell, bot);
}

bool IccDbsTyphoonAction::Execute(Event /*event*/)
{
    Unit* beast = GetDbsTyphoonDuty(botAI);
    if (!beast)
        return false;

    // Typhoon's cone has no facing flag, CastSpell won't turn the bot for it
    if (!bot->HasInArc(CAST_ANGLE_IN_FRONT, beast))
        ServerFacade::instance().SetFacingTo(bot, beast);

    return botAI->CastSpell("typhoon", beast);
}

bool IccDbsFrostTrapAction::Execute(Event /*event*/)
{
    Creature* boss = GetDbsBoss(botAI);
    if (!boss || !IsDbsFrostTrapDue(botAI))
        return false;

    ServerFacade::instance().SetFacingTo(bot, boss);
    return botAI->CastSpell("frost trap", bot);
}

bool IccDbsOpeningArmyAction::Execute(Event /*event*/)
{
    if (!IsDbsArmyDue(botAI) || !botAI->CastSpell("army of the dead", bot))
        return false;

    NoteDbsArmyCast(botAI);
    return true;
}

bool IccDbsDemonicCircleAction::Execute(Event /*event*/)
{
    return IsDbsCircleDue(botAI) && botAI->CastSpell("demonic circle: summon", bot);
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

    Unit* chaser = GetDbsKiteChaser(botAI);
    bool const rush = chaser && bot->GetExactDist2d(chaser) <= KITE_NITRO_REACH &&
                      bot->GetExactDist2d(spot) >= KITE_NITRO_WALK;
    if (walking && bot->isMoving() && walkSpot.GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE && BookedOn(spot))
    {
        if (rush)
            EncounterHelpers::UseNitroBoosts(bot);
        return true;
    }

    if (chaser && bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (bot->IsMovementPreventedByCasting())
        return false;

    uint32 const now = getMSTime();
    if (walking && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS && BookedOn(spot))
        AI_VALUE(LastMovement&, "last movement").clear();

    walkSpot = spot;
    walking = true;
    walkIssuedMs = now;
    bool const walked = MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false,
                               false, false, false, MovementPriority::MOVEMENT_COMBAT);
    if (walked && rush)
        EncounterHelpers::UseNitroBoosts(bot);

    return walked;
}

bool IccDbsStandAction::BookedOn(Position const& spot)
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - spot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - spot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}
