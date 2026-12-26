/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceTotems.h"

#include "Creature.h"
#include "Map.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float TOTEM_DUTY_RANGE = 30.0f;

bool CanKillTotem(Member const& member, Creature* totem)
{
    return !member.healer && !member->HasUnitState(UNIT_STATE_LOST_CONTROL) &&
           member->GetExactDist2d(totem) <= TOTEM_DUTY_RANGE && AiOf(member.player) && !HasIceDuty(member.player);
}
}

void UpdateTotemKillers(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members)
{
    Map* map = bot->FindMap();
    auto const& killers = state.totemKillers.Raw();
    Release(state.totemKillers,
            [&](ObjectGuid killer, ObjectGuid guid)
            {
                bool const counts = std::ranges::find(state.totems, guid) != state.totems.end();
                Creature* totem = counts && map ? map->GetCreature(guid) : nullptr;
                Member const* member = FindMember(members, killer);
                return !totem || !member || !CanKillTotem(*member, totem);
            });

    for (ObjectGuid const& guid : state.totems)
    {
        Creature* totem = map ? map->GetCreature(guid) : nullptr;
        if (!totem || std::ranges::any_of(killers, [guid](auto const& hold) { return hold.second == guid; }))
            continue;

        Member const killer = Lowest(
            members,
            [&](Member const& member) { return CanKillTotem(member, totem) && !killers.contains(member->GetGUID()); },
            [totem](Member const& member)
            { return std::pair(member->GetExactDist2d(totem), member->GetGUID().GetRawValue()); });
        if (killer)
            state.totemKillers.Set(killer->GetGUID(), guid);
    }
}

Unit* TotemTarget(Player* bot)
{
    FactionChampionsDefenceState const* state = DefenceOf(bot);
    if (!state)
        return nullptr;

    auto const hold = state->totemKillers.find(bot->GetGUID());
    return hold != state->totemKillers.end() ? AliveCreature(bot, hold->second) : nullptr;
}
}
