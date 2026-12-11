/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaSides.h"

#include <algorithm>
#include <array>
#include <tuple>
#include <unordered_map>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"

namespace IccValithria
{
namespace
{
constexpr uint8 TRACED_WEST = 1;
constexpr uint8 TRACED_EAST = 2;

enum class Kind : uint8
{
    Tank,
    Melee,
    Ranged
};

Kind KindOf(Player* member)
{
    if (IsTankPlayer(member))
        return Kind::Tank;

    return PlayerbotAI::IsRanged(member) ? Kind::Ranged : Kind::Melee;
}

int8 Untraced(uint8 value) { return value == TRACED_WEST ? VD_WEST : value == TRACED_EAST ? VD_EAST : 0; }

size_t Slot(int8 side) { return side == VD_WEST ? 0 : 1; }

bool TakesSide(Player* member) { return IsDutyBot(member) && (IsTankPlayer(member) || IsRaidDpsBot(member)); }
}

void LatchAddSides(VdState& st, Player* bot, Creature* valithria)
{
    std::unordered_map<ObjectGuid, int8> kept;
    for (std::vector<ObjectGuid> const* list : {&st.adds, &st.zombies})
        for (Creature* add : Resolve(bot, *list))
        {
            auto const seen = st.addSide.find(add->GetGUID());
            kept[add->GetGUID()] = seen != st.addSide.end() ? seen->second : SideOfY(valithria, add->GetPositionY());
        }

    st.addSide.swap(kept);
}

void AssignSides(VdState& st, std::vector<Player*> const& members)
{
    std::unordered_map<uint8, std::array<int32, 2>> byKind;
    std::unordered_map<uint8, std::array<int32, 2>> byClass;
    std::vector<Player*> fresh;
    for (Player* member : members)
    {
        if (!TakesSide(member))
            continue;

        auto const held = st.side.find(member->GetGUID());
        int8 const side = held != st.side.end() ? Untraced(held->second) : 0;
        if (!side)
        {
            fresh.push_back(member);
            continue;
        }

        st.side.Set(member->GetGUID(), held->second);
        ++byKind[static_cast<uint8>(KindOf(member))][Slot(side)];
        ++byClass[member->getClass()][Slot(side)];
    }

    std::sort(fresh.begin(), fresh.end(),
              [](Player* a, Player* b)
              {
                  return std::make_tuple(KindOf(a), a->getClass(), a->GetGUID()) <
                         std::make_tuple(KindOf(b), b->getClass(), b->GetGUID());
              });

    for (Player* member : fresh)
    {
        std::array<int32, 2>& kind = byKind[static_cast<uint8>(KindOf(member))];
        std::array<int32, 2>& cls = byClass[member->getClass()];
        int8 const side = std::make_tuple(kind[1], cls[1]) < std::make_tuple(kind[0], cls[0]) ? VD_EAST : VD_WEST;
        ++kind[Slot(side)];
        ++cls[Slot(side)];
        st.side[member->GetGUID()] = side == VD_WEST ? TRACED_WEST : TRACED_EAST;
    }
}

int8 SideOf(VdState const& st, ObjectGuid const& member)
{
    auto const itr = st.side.find(member);
    return itr != st.side.end() ? Untraced(itr->second) : 0;
}

int8 AddSideOf(VdState const& st, ObjectGuid const& add)
{
    auto const itr = st.addSide.find(add);
    return itr != st.addSide.end() ? itr->second : 0;
}
}
