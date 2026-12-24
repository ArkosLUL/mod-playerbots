/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenState.h"

#include <algorithm>

#include "BloodQueenStateWrite.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 STATE_STALE_MS = 1000;
}

RaidInstanceState<BqlState> bqlStates;

bool InShadow(BqlState const& st, Position const& pos, float reach)
{
    return std::any_of(st.shadows.begin(), st.shadows.end(),
                       [&](Position const& shadow) { return shadow.GetExactDist2d(pos) < reach; });
}

bool IsWalkOpen(BqlState const& st, Position const& from, Position const& to)
{
    return std::none_of(st.shadows.begin(), st.shadows.end(),
                        [&](Position const& shadow)
                        {
                            return shadow.GetExactDist2d(from) >= SHADOW_TRIGGER &&
                                   shadow.GetExactDist2d(to) >= SHADOW_TRIGGER &&
                                   EncounterHelpers::SegmentCrossesCircle(from, to, {shadow, SHADOW_TRIGGER});
                        });
}

bool IsAirSpread(BqlState const& st) { return st.phase != IccBqlPhase::Ground && !st.whirlDone; }

bool IsWhirlAhead(BqlState const& st)
{
    return IsAirSpread(st) || !st.nextWhirlMs || getMSTimeDiff(st.pullMs, st.nextWhirlMs) < BQL_BERSERK_MS;
}

bool IsBiteHeld(Player* member)
{
    BqlState const* st = member->GetInstanceId() ? bqlStates.Find(member->GetInstanceId()) : nullptr;
    return st && st->biteHold.count(member->GetGUID());
}

TankRole RoleOf(BqlState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    return itr != st.tank.end() ? static_cast<TankRole>(itr->second) : TankRole::None;
}

BqlState const* LiveState(PlayerbotAI* botAI, Creature** queen)
{
    Creature* boss = GetBqlQueen(botAI);
    if (queen)
        *queen = boss;

    BqlState const* st = boss ? bqlStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
    return st && st->scanned && getMSTimeDiff(st->scanMs, getMSTime()) <= STATE_STALE_MS ? st : nullptr;
}

Player* MainTank(BqlState const& st, Player* bot)
{
    Player* main = st.mainTank ? ObjectAccessor::GetPlayer(*bot, st.mainTank) : nullptr;
    return main && main->IsAlive() && IccSameInstance(bot, main) ? main : nullptr;
}

Player* MirrorTank(BqlState const& st, Player* bot)
{
    for (auto const& [guid, role] : st.tank)
    {
        if (static_cast<TankRole>(role) != TankRole::Mirror)
            continue;

        Player* mirror = ObjectAccessor::GetPlayer(*bot, guid);
        if (mirror && mirror->IsAlive() && IccSameInstance(bot, mirror))
            return mirror;
    }

    return nullptr;
}

void AddBqlDamage(uint32 instanceId, ObjectGuid player, uint32 damage)
{
    if (BqlState* st = bqlStates.Find(instanceId))
        st->damage[player] += damage;
}
}
