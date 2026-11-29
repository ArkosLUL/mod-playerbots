/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionMultipliers.h"

#include "Action.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SartharionCommon.h"
#include "SartharionDodges.h"

using namespace OsSartharion;

float SartharionMainTankTargetMultiplier::GetValue(Action* action)
{
    SartharionSnapshot const& state = SartharionSnapshotFor(botAI);
    if (!state.encounterActive || !PlayerbotAI::IsMainTank(bot))
        return 1.0f;

    Unit* target = action->GetTarget();
    return target && target != state.boss ? 0.0f : 1.0f;
}

float SartharionOffTankBossMultiplier::GetValue(Action* action)
{
    SartharionSnapshot const& state = SartharionSnapshotFor(botAI);
    if (!state.encounterActive || !PlayerbotAI::IsAssistTank(bot))
        return 1.0f;

    Unit* target = action->GetTarget();
    return target && target == state.boss ? 0.0f : 1.0f;
}

float SartharionRearFlankMultiplier::GetValue(Action* action)
{
    SartharionSnapshot const& state = SartharionSnapshotFor(botAI);
    if (!state.encounterActive)
        return 1.0f;

    Unit* target = action->GetTarget();
    return target && (target == state.boss || IsDrakeEntry(target->GetEntry())) ? 0.0f : 1.0f;
}

float SartharionBossReachMultiplier::GetValue(Action* action)
{
    SartharionSnapshot const& state = SartharionSnapshotFor(botAI);
    if (!state.encounterActive || !state.boss)
        return 1.0f;

    if (!PlayerbotAI::IsRanged(bot) && !PlayerbotAI::IsHeal(bot) && !IsOffTank(bot))
        return 1.0f;

    return action->GetTarget() == state.boss ? 0.0f : 1.0f;
}
