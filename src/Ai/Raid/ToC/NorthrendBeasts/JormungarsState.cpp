/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsState.h"

#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace ToCNorthrendBeasts
{
RaidInstanceState<JormungarsState> jormungarsStates;

RaidInstanceState<ToxinHealState> toxinHealStates;

bool IsUp(WormRead const& worm) { return !worm.guid.IsEmpty() && !worm.submerged; }

WormRole RoleOf(Player* bot)
{
    if (IsBeastsTank(bot))
        return WormRole::Tank;
    if (PlayerbotAI::IsHeal(bot))
        return WormRole::Heal;
    return PlayerbotAI::IsRangedDps(bot) ? WormRole::Ranged : WormRole::Melee;
}

bool IsCaster(WormRole role) { return role == WormRole::Ranged || role == WormRole::Heal; }

WormMember const* FindMember(JormungarsState const& state, ObjectGuid const& guid)
{
    for (WormMember const& member : state.roster)
        if (member.guid == guid)
            return &member;

    return nullptr;
}

JormungarsState* FindState(Player* bot)
{
    Map* map = bot ? bot->FindMap() : nullptr;
    if (!map || map->GetId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !bot->GetInstanceId())
        return nullptr;

    return jormungarsStates.Find(bot->GetInstanceId());
}

WormRead const* FindWorm(JormungarsState const& state, ObjectGuid const& guid)
{
    if (guid.IsEmpty())
        return nullptr;

    for (WormRead const& worm : state.worms)
        if (worm.guid == guid)
            return &worm;

    return nullptr;
}

WormRead const* UpWorm(JormungarsState const& state, bool mobile)
{
    for (WormRead const& worm : state.worms)
        if (IsUp(worm) && worm.mobile == mobile)
            return &worm;

    return nullptr;
}

WormRead const* AnchorWorm(JormungarsState const& state)
{
    WormRead const* mobile = UpWorm(state, true);
    return mobile ? mobile : UpWorm(state, false);
}

bool IsFresh(WormHold const& hold, uint32 now) { return getMSTimeDiff(hold.checkedMs, now) < WORM_HOLD_FRESH_MS; }

Position HeldSpotOf(JormungarsState const& state, WormMember const& member, uint32 now)
{
    auto const scatter = state.bileScatter.find(member.guid);
    if (scatter != state.bileScatter.end())
        return scatter->second.spot;

    auto const hold = state.holds.find(member.guid);
    return hold != state.holds.end() && IsFresh(hold->second, now) ? hold->second.view.spot : member.pos;
}
}
