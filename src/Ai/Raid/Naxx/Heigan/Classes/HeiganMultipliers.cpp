/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganMultipliers.h"

#include "GenericSpellActions.h"
#include "HeiganActions.h"
#include "HunterActions.h"
#include "MageActions.h"
#include "MovementActions.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

float HeiganDanceMultiplier::GetValue(Action* action)
{
    if (!helper.UpdateBossAI())
    {
        return 1.0f;
    }
    if (dynamic_cast<CombatFormationMoveAction*>(action) ||
        dynamic_cast<CastDisengageAction*>(action) ||
        dynamic_cast<CastBlinkBackAction*>(action) )
    {
        return 0.0f;
    }

    // Speed boost for Phase 2 only. In Phase 1, Aspect of the Pack can daze the tank
    // if anyone gets hit, which is a common wipe cause on Heigan.
    if (dynamic_cast<CastAspectOfThePackAction*>(action))
    {
        return helper.IsFastDance() ? 1.0f : 0.0f;
    }

    // Out of sync we cannot say where the safe zone is, so leave the rest of the engine alone.
    if (!helper.IsSynced())
    {
        return 1.0f;
    }

    // Bots parked on the ledge are not stepping anywhere this phase, so the cutoff below would cost
    // them a quarter of their cast windows for a move they never make.
    if (helper.ShouldHoldLedge() && helper.IsOnPlatform())
    {
        return 1.0f;
    }

    // Phase 1 leaves 10s between steps - only clamp down on the run-up to an eruption. The fast
    // dance never leaves enough room for a cast.
    if (!helper.IsFastDance() && helper.MsUntilNextEruption() > EruptionCastCutoffMs)
    {
        return 1.0f;
    }
    if (dynamic_cast<HeiganDanceAction*>(action) || dynamic_cast<HeiganDispelDecrepitFeverAction*>(action) ||
        dynamic_cast<CurePartyMemberAction*>(action))
    {
        return 1.0f;
    }
    if (dynamic_cast<CastSpellAction*>(action) && !dynamic_cast<CastMeleeSpellAction*>(action))
    {
        CastSpellAction* spellAction = dynamic_cast<CastSpellAction*>(action);
        uint32 spellId = AI_VALUE2(uint32, "spell id", spellAction->getSpell());
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (!spellInfo)
        {
            return 0.0f;
        }
        uint32 castTime = spellInfo->CalcCastTime();
        if (castTime == 0 && !spellInfo->IsChanneled())
        {
            return 1.0f;
        }
    }
    return 0.0f;
}
