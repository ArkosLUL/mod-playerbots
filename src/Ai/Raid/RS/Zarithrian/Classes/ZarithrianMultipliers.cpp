/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianMultipliers.h"

#include "DKActions.h"
#include "DruidBearActions.h"
#include "FollowActions.h"
#include "MovementActions.h"
#include "PaladinActions.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RSShared.h"
#include "WarriorActions.h"
#include "ZarithrianActions.h"
#include "ZarithrianCommon.h"

using namespace RsZarithrian;

float RsZarithrianAddsMultiplier::GetValue(Action* action)
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return 1.0f;

    Unit* boss = AI_VALUE2(Unit*, "find target", "general zarithrian");
    if (!boss)
        return 1.0f;

    if (!RsFindTarget(botAI, [](Unit* unit) { return unit->GetEntry() == NPC_ONYX_FLAMECALLER; }))
        return 1.0f;

    if (dynamic_cast<CombatFormationMoveAction*>(action) || dynamic_cast<FollowAction*>(action))
        return 0.0f;

    return 1.0f;
}

float RsZarithrianTankSwapMultiplier::GetValue(Action* action)
{
    if (!PlayerbotAI::IsTank(bot))
        return 1.0f;

    Unit* boss = AI_VALUE2(Unit*, "find target", "general zarithrian");
    if (!boss)
        return 1.0f;

    Aura* aura = botAI->GetAura("cleave armor", bot, false, true);
    if (!aura || aura->GetStackAmount() < RS_ZARITHRIAN_CLEAVE_SWAP_STACKS)
        return 1.0f;

    if (dynamic_cast<CastTauntAction*>(action) || dynamic_cast<CastDarkCommandAction*>(action) ||
        dynamic_cast<CastHandOfReckoningAction*>(action) || dynamic_cast<CastGrowlAction*>(action))
        return 0.0f;

    if (dynamic_cast<MovementAction*>(action) || dynamic_cast<RsZarithrianTankAction*>(action))
        return 1.0f;

    return 0.0f;
}
