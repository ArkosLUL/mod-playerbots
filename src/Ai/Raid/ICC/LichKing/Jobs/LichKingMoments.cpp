/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingMoments.h"
#include "Creature.h"
#include "LichKingSaves.h"
#include "LichKingTanks.h"
#include "LichKingVile.h"
#include "Player.h"
#include "SpellAuras.h"
#include <algorithm>
#include <vector>

namespace IccLichKing
{
namespace
{
constexpr float TANK_DYING_PCT = 25.0f;

Player* TankHeHits(Creature* boss)
{
    Unit* victim = boss->GetVictim();
    Player* tank = victim ? victim->ToPlayer() : nullptr;
    return IsLkTankPlayer(tank) && tank->IsAlive() ? tank : nullptr;
}

bool ReaperRuns(std::vector<Player*> const& members, Creature* boss, uint32& endsInMs)
{
    for (Player* member : members)
        if (Aura const* reaper = ReaperOn(member, boss))
        {
            endsInMs = static_cast<uint32>(std::max(0, reaper->GetDuration()));
            return true;
        }

    return false;
}

Player* StrikeVictim(LkState const& st, std::vector<Player*> const& members, Creature* boss, uint32 now,
                     uint32 leadMs, uint32& inMs)
{
    int32 dueInMs = 0;
    uint32 endsInMs = 0;
    if (!boss->IsInCombat() || boss->HasReactState(REACT_PASSIVE) || !LkReaperDueIn(st, now, dueInMs) ||
        dueInMs > static_cast<int32>(leadMs) || ReaperRuns(members, boss, endsInMs))
        return nullptr;

    inMs = static_cast<uint32>(std::max(0, dueInMs));
    return TankHeHits(boss);
}
}

char const* LkMomentName(LkMoment kind)
{
    switch (kind)
    {
        case LkMoment::Strike:
            return "strike";
        case LkMoment::Haste:
            return "haste";
        case LkMoment::Landing:
            return "landing";
        case LkMoment::Low:
            return "low";
        case LkMoment::Weak:
            return "weak";
        default:
            return "none";
    }
}

std::vector<TankMoment> LkTankMoments(LkState const& st, std::vector<Player*> const& members, Creature* boss,
                                      uint32 now, uint32 leadMs)
{
    std::vector<TankMoment> moments;
    uint32 inMs = 0;
    if (Player* struck = StrikeVictim(st, members, boss, now, leadMs, inMs))
        moments.push_back({LkMoment::Strike, struck, inMs, true});

    bool const hasted = boss->HasAura(SPELL_LK_SOUL_REAPER_HASTE);
    if (hasted || ReaperRuns(members, boss, inMs))
        if (Player* tank = hasted || inMs <= leadMs ? TankHeHits(boss) : nullptr)
            moments.push_back({LkMoment::Haste, tank, hasted ? 0 : inMs, false});

    for (Player* member : members)
    {
        if (!IsLkTankPlayer(member) || UnableToAct(member))
            continue;

        if (LkLandingInMs(st, member, inMs) && inMs <= leadMs)
            moments.push_back({LkMoment::Landing, member, inMs, true});

        if (member->GetHealthPct() < TANK_DYING_PCT)
            moments.push_back({LkMoment::Low, member, 0, false});
    }

    std::stable_sort(moments.begin(), moments.end(),
                     [](TankMoment const& a, TankMoment const& b) { return a.inMs < b.inMs; });
    return moments;
}
}
