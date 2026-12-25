/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothMultipliers.h"

#include "AttackAction.h"
#include "ChooseTargetActions.h"
#include "GenericSpellActions.h"
#include "HunterActions.h"
#include "MovementActions.h"
#include "NothActions.h"
#include "Playerbots.h"
#include "RogueActions.h"

float NothGenericMultiplier::GetValue(Action* action)
{
    if (!helper.UpdateBossAI())
    {
        return 1.0f;
    }

    if (dynamic_cast<CombatFormationMoveAction*>(action))
    {
        return 0.0f;
    }

    // Targeting belongs to "noth choose target". The generic assists rank by attack range and
    // remaining lifetime, so a fresh Plagued Warrior always outranks the boss and the bot flips
    // between the two every tick instead of committing to either.
    if (dynamic_cast<DpsAssistAction*>(action) || dynamic_cast<TankAssistAction*>(action))
    {
        return 0.0f;
    }

    // Nothing else in the encounter warrants holding the raid back; the curse is handled by giving
    // the dispel its own high-priority node rather than by muting three classes for 40% of the fight.
    // Blink's threat wipe only empties Noth's own table, so only the bots hitting him have to hold -
    // anyone on an add keeps going.
    Unit* boss = helper.GetBoss();
    if (!helper.IsBlinkWindow() || PlayerbotAI::IsTank(bot) || (boss && AI_VALUE(Unit*, "current target") != boss))
    {
        return 1.0f;
    }

    if (dynamic_cast<NothDispelCurseAction*>(action) || dynamic_cast<NothPositionAction*>(action) ||
        dynamic_cast<CurePartyMemberAction*>(action) || dynamic_cast<CastHealingSpellAction*>(action))
    {
        return 1.0f;
    }

    // A redirect during the window is the fastest way back to a tank holding the boss.
    if (dynamic_cast<CastMisdirectionOnMainTankAction*>(action) ||
        dynamic_cast<CastTricksOfTheTradeOnMainTankAction*>(action))
    {
        return 1.0f;
    }

    if (dynamic_cast<MeleeAction*>(action) || dynamic_cast<CastDebuffSpellOnAttackerAction*>(action))
    {
        return 0.0f;
    }

    if (dynamic_cast<CastSpellAction*>(action))
    {
        return 0.0f;
    }
    return 1.0f;
}
