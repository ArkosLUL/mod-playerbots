/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingLateActions.h"

#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "LichKingControl.h"
#include "LichKingCooldowns.h"
#include "LichKingFrostmourne.h"
#include "LichKingLust.h"
#include "LichKingState.h"
#include "LichKingSword.h"
#include "LichKingValkyrs.h"
#include "LichKingVile.h"
#include "LichKingWalks.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "SpellAuraDefines.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccLichKing;

namespace
{
constexpr uint32 BURST_RETRY_MS = 15000;
}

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
    LateBot const* bs = GetLkHarvestDuty(botAI, target);
    if (!bs || !target)
        return false;

    switch (bs->harvest)
    {
        case LkHarvestDuty::Kick:
        case LkHarvestDuty::Dispel:
            return botAI->CastSpell(bs->harvestSpell, target);
        case LkHarvestDuty::Stun:
            return LkCastControl(botAI, target, bs->harvestStun);
        case LkHarvestDuty::Form:
        {
            SpellInfo const* form =
                bs->harvestSpell.empty() ? nullptr
                                         : sSpellMgr->GetSpellInfo(SpellIdOf(botAI, bs->harvestSpell.c_str()));
            if (form && bot->GetSpellHistory()->HasGlobalCooldown(form))
                return false;

            if (!form || (bot->getClass() == CLASS_DRUID && form->HasAura(SPELL_AURA_MOD_SHAPESHIFT)))
            {
                bot->RemoveAurasDueToSpell(SPELL_LK_TREE_OF_LIFE);
                botAI->RemoveShapeshift();
            }

            return !form || botAI->CastSpell(form->Id, target);
        }
        case LkHarvestDuty::Heal:
            return CastRaidThroughputHeal(botAI, target);
        case LkHarvestDuty::Nuke:
            return CastLkWardenNuke(botAI, target);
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

bool IccLichKingLateLustAction::Execute(Event /*event*/)
{
    char const* name = GetLkLateLust(botAI);
    return name && botAI->CastSpell(name, bot);
}

bool IccLichKingValkyrBurstAction::Execute(Event /*event*/)
{
    if (!IsLkValkyrBurstOpen(botAI))
        return false;

    uint32 const now = getMSTime();
    for (char const* cooldown : LkValkyrCooldowns(bot))
    {
        auto const used = _usedMs.find(cooldown);
        if (used != _usedMs.end() && getMSTimeDiff(used->second, now) < BURST_RETRY_MS)
            continue;

        if (IsLkValkyrCooldownHeld(botAI, cooldown) || !botAI->DoSpecificAction(cooldown, Event(), true))
            continue;

        _usedMs[cooldown] = now;
        if (RaidObs::Active())
            RaidObs::Note(bot, "lk.burst", cooldown);

        return true;
    }

    return false;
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

bool IccLichKingRaiseAction::Execute(Event /*event*/)
{
    Player* dead = GetLkRaise(botAI);
    if (!dead)
        return false;

    if (bot->IsNonMeleeSpellCast(false, false, true))
        bot->InterruptNonMeleeSpells(false);

    bot->StopMoving();
    AI_VALUE(LastMovement&, "last movement").clear();
    bot->RemoveAurasDueToSpell(SPELL_LK_TREE_OF_LIFE);
    botAI->RemoveShapeshift();
    return botAI->CastSpell("rebirth", dead);
}

bool IccLichKingSwordHealAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Player* target = GetLkSwordHeal(botAI, spellId);
    if (!target)
        return false;

    return spellId ? botAI->CastSpell(spellId, target) : CastRaidThroughputHeal(botAI, target);
}

bool IccLichKingStackAction::Execute(Event /*event*/)
{
    return WalkFor(&GetLkStackWalk, MovementPriority::MOVEMENT_COMBAT, false);
}
