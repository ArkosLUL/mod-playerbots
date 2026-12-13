/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangTraps.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SaurfangStands.h"
#include "SaurfangState.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr uint32 TRAP_AFTER_NOVA_MS = 29000;
constexpr uint32 TRAP_NOVA_GRACE_MS = 15000;
constexpr uint32 TRAP_LAST_MS = 2000;
constexpr uint32 TRAP_LIFE_MS = 30000;
static_assert(TRAP_AFTER_NOVA_MS < TRAP_LIFE_MS, "a trap laid after the Nova must still stand when the wave comes");
constexpr char const* FROST_TRAP = "frost trap";

uint8 TrapVariant(Creature* boss)
{
    Unit* victim = boss->GetVictim();
    uint8 best = 0;
    for (uint8 i = 1; victim && i < DBS_TANK_SPOTS; ++i)
        if (victim->GetExactDist2d(ICC_DBS_TANK_SPOTS[i]) < victim->GetExactDist2d(ICC_DBS_TANK_SPOTS[best]))
            best = i;

    return best;
}

bool TrapWindowOpen(DbsState const& state, uint32 now)
{
    if (!state.novaLanded)
        return false;

    uint32 const elapsed = getMSTimeDiff(state.pullMs, now);
    uint32 const nova = getMSTimeDiff(state.pullMs, state.novaMs);
    uint32 const due =
        state.wave ? getMSTimeDiff(state.pullMs, state.waveStartMs) + DBS_WAVE_PERIOD_MS : DBS_FIRST_WAVE_MS;
    return nova < due && nova + TRAP_AFTER_NOVA_MS >= due && elapsed <= nova + TRAP_NOVA_GRACE_MS &&
           elapsed + TRAP_LAST_MS <= due;
}
}

void UpdateTraps(DbsState& state, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    auto const memberOf = [&members](ObjectGuid guid) -> Player*
    {
        auto const found =
            std::find_if(members.begin(), members.end(), [guid](Player* p) { return p->GetGUID() == guid; });
        return found == members.end() ? nullptr : *found;
    };

    uint32 const upcoming = state.wave + 1;
    bool const open = TrapWindowOpen(state, now);
    state.trapVariant = TrapVariant(boss);

    std::vector<ObjectGuid> released;
    for (auto const& [hunter, side] : state.trap.Raw())
    {
        Player* member = memberOf(hunter);
        bool const sided = side >= 1 && side <= DBS_TRAP_SIDES;
        if (member && sided && !ReadyDbsSpell(member, FROST_TRAP))
            state.trapWave[side - 1] = upcoming;

        if (!open || !sided || !member || !member->IsAlive() || state.kite.count(hunter) ||
            state.trapWave[side - 1] == upcoming)
            released.push_back(hunter);
    }
    for (ObjectGuid const& hunter : released)
        state.trap.erase(hunter);

    if (!open)
        return;

    for (uint8 side = 1; side <= DBS_TRAP_SIDES; ++side)
    {
        bool const held = std::any_of(state.trap.begin(), state.trap.end(),
                                      [side](auto const& entry) { return entry.second == side; });
        if (held || state.trapWave[side - 1] == upcoming)
            continue;

        Position const& stand = ICC_DBS_TRAP_STANDS[state.trapVariant][side - 1];
        Player* best = nullptr;
        for (Player* member : members)
            if (member->getClass() == CLASS_HUNTER && IsDutyBot(member) && member->IsAlive() &&
                HoldsDbsSlot(state, member) && !state.trap.count(member->GetGUID()) &&
                !state.kite.count(member->GetGUID()) && ReadyDbsSpell(member, FROST_TRAP) &&
                (!best || member->GetExactDist2d(stand) < best->GetExactDist2d(stand)))
                best = member;

        if (best)
            state.trap.Set(best->GetGUID(), side);
    }
}

bool IsDbsFrostTrapDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    if (!state || !state->trap.count(bot->GetGUID()) || !ReadyDbsSpell(bot, FROST_TRAP))
        return false;

    Stand const* stand = GetDbsHeldStand(botAI);
    return stand && stand->kind == StandKind::Trap && stand->parked;
}
}
