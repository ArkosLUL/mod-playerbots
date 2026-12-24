/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionBalance.h"

#include <algorithm>

#include "HalionCommon.h"
#include "Player.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
constexpr uint32 EASE_FROM_STEP = 3;
constexpr uint32 EASE_UNTIL_STEP = 4;
constexpr float BURN_PCT = 4.0f;
constexpr uint32 BURN_FROM_MS = 440000;

void EaseRealm(HalionState& state, std::vector<Player*> const& members, HalionRealm realm)
{
    std::vector<ObjectGuid>& eased = realm == HalionRealm::Twilight ? state.easedInside : state.easedOutside;
    uint32 const step = realm == HalionRealm::Twilight ? state.twilightStep : state.physicalStep;
    if (state.burn || step >= EASE_UNTIL_STEP)
    {
        eased.clear();
        return;
    }

    if (!eased.empty() || step > EASE_FROM_STEP)
        return;

    std::vector<ObjectGuid> crew;
    Duty const job = realm == HalionRealm::Twilight ? Duty::InsideDamage : Duty::OutsideDamage;
    for (Player* member : LivingIn(members, realm))
        if (DutyOf(state, member) == job)
            crew.push_back(member->GetGUID());

    std::sort(crew.begin(), crew.end());
    for (std::size_t i = 1; i < crew.size(); i += 2)
        eased.push_back(crew[i]);
}

bool BurnNow(HalionState const& state, uint32 now)
{
    if (getMSTimeDiff(state.startedMs, now) >= BURN_FROM_MS)
        return true;

    return state.stage == HalionStage::Both &&
           std::min(state.physical.healthPct, state.twilight.healthPct) < BURN_PCT;
}
}

void UpdateBalance(HalionState& state, std::vector<Player*> const& members, uint32 now)
{
    state.burn = BurnNow(state, now);
    EaseRealm(state, members, HalionRealm::Physical);
    EaseRealm(state, members, HalionRealm::Twilight);
}

bool IsEased(HalionState const& state, Player const* player)
{
    for (std::vector<ObjectGuid> const* eased : {&state.easedOutside, &state.easedInside})
        if (std::find(eased->begin(), eased->end(), player->GetGUID()) != eased->end())
            return true;

    return false;
}
}
