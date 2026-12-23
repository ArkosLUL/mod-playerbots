/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingLateActions.h"

#include <string>

#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "LichKingControl.h"
#include "LichKingFrostmourne.h"
#include "LichKingState.h"
#include "LichKingValkyrs.h"
#include "LichKingVile.h"
#include "LichKingWalks.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"

using namespace IccLichKing;

bool IccLichKingDefileAction::Execute(Event /*event*/)
{
    return WalkFor(&GetLkDefileWalk, MovementPriority::MOVEMENT_FORCED, true, &IsLkDefileRunTight);
}

bool IccLichKingVileSpiritsAction::Execute(Event /*event*/)
{
    if (uint32 const guard = GetLkSoakGuard(botAI))
        return botAI->CastSpell(guard, bot);

    if (IsLkTrapDue(botAI))
    {
        if (!botAI->CastSpell("frost trap", bot))
            return false;

        NoteLkTrapDropped(botAI);
        return true;
    }

    return WalkFor(&GetLkVileWalk, MovementPriority::MOVEMENT_FORCED, true);
}

bool IccLichKingFrostmourneAction::Execute(Event /*event*/)
{
    bool const urgent = IsLkFrostmourneUrgent(botAI);
    MovementPriority const priority = urgent ? MovementPriority::MOVEMENT_FORCED : MovementPriority::MOVEMENT_COMBAT;
    return WalkFor(&GetLkFrostmourneWalk, priority, urgent);
}

bool IccLichKingSiphonTauntAction::Execute(Event /*event*/)
{
    Unit* valkyr = GetLkSiphonTauntTarget(botAI);
    if (!valkyr || !IccCastClassTaunt(bot, botAI, valkyr))
        return false;

    NoteLkSiphonTaunt(botAI, valkyr);
    return true;
}

bool IccLichKingValkyrControlAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    bool stun = false;
    Unit* valkyr = GetLkValkyrControl(botAI, spellId, stun);
    if (!valkyr || !LkCastControl(botAI, valkyr, spellId))
        return false;

    NoteLkValkyrControl(botAI, valkyr, stun, spellId);
    return true;
}

bool IccLichKingHarvestSoulAction::Execute(Event /*event*/)
{
    Unit* target = nullptr;
    std::string spell;
    switch (GetLkHarvestDuty(botAI, target, spell))
    {
        case LkHarvestDuty::Kick:
        case LkHarvestDuty::Dispel:
            return target && botAI->CastSpell(spell, target);
        case LkHarvestDuty::Heal:
            return target && CastRaidThroughputHeal(botAI, target);
        default:
            return false;
    }
}

bool IccLichKingEdgeCastAction::Execute(Event /*event*/)
{
    Position home;
    uint32 const spellId = GetLkEdgeCast(botAI, home);
    if (!spellId)
        return false;

    if (bot->isMoving())
        bot->StopMoving();

    // not SetFacingTo, that turns the bot on its next update and the leap would still go the old way
    if (spellId == SPELL_LK_DISENGAGE)
        bot->SetOrientation(home.GetAbsoluteAngle(bot));

    if (!botAI->CastSpell(spellId, bot))
        return false;

    NoteLkEdgeCast(botAI);
    return true;
}

bool IccLichKingVileSacrificeAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetLkVileSacrifice(botAI);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (!botAI->CastSpell(spellId, bot))
        return false;

    NoteLkSacrificed(botAI);
    FinishRaidCover(botAI, RaidCover::DivineSacrifice);
    return true;
}

bool IccLichKingStackAction::Execute(Event /*event*/)
{
    return WalkFor(&GetLkStackWalk, MovementPriority::MOVEMENT_COMBAT, false);
}
