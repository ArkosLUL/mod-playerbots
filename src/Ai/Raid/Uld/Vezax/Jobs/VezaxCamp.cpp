/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "VezaxCamp.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

#include "VezaxAnimus.h"
#include "VezaxCrash.h"
#include "VezaxState.h"

namespace UldVezax
{
namespace
{
enum class Formation : uint8
{
    Outside,
    NoBoss,
    Idle,
    On,
    Kept
};

constexpr char const* FORMATION_NAMES[] = {"outside", "noboss", "idle", "on", "kept"};

Formation FormationOf(Player* bot)
{
    VezaxView const& view = ViewOf(bot);
    if (!view.vezax)
        return Formation::NoBoss;

    if (std::fabs(bot->GetPositionZ() - view.vezax->GetPositionZ()) > ULDUAR_VEZAX_ARENA_HEIGHT)
        return Formation::Outside;

    if (bot->GetExactDist2d(view.vezax) <= ULDUAR_VEZAX_ARENA_RADIUS)
        return view.engaged ? Formation::On : Formation::Idle;

    return StateOf(bot).formationJoined.count(bot->GetGUID()) ? Formation::Kept : Formation::Outside;
}

bool TakesSlot(Player* member) { return PlayerbotAI::IsRanged(member) && !PlayerbotAI::IsMainTank(member); }

float RowRadius(uint8 row)
{
    return ULDUAR_VEZAX_CAMP_RADIUS + (row - (ULDUAR_VEZAX_CAMP_ROWS - 1) * 0.5f) * ULDUAR_VEZAX_CAMP_ROW_SPACING;
}

void AssignSlots(VezaxState& state, Player* bot)
{
    if (!bot->GetGroup() || bot->GetMapId() != ULDUAR_MAP_ID)
        return;

    std::vector<Player*> campers = Raiders(bot);
    std::erase_if(campers,
                  [](Player* member) { return member->GetMapId() != ULDUAR_MAP_ID || !TakesSlot(member); });

    std::array<bool, ULDUAR_VEZAX_TOTAL_SLOTS> used{};
    std::vector<ObjectGuid> stale;
    for (auto const& [guid, slot] : state.slotAssignments)
    {
        if (std::ranges::find(campers, guid, [](Player* member) { return member->GetGUID(); }) == campers.end())
            stale.push_back(guid);
        else
            used[slot] = true;
    }

    for (ObjectGuid const& guid : stale)
        state.slotAssignments.erase(guid);

    std::stable_partition(campers.begin(), campers.end(), [](Player* member) { return PlayerbotAI::IsHeal(member); });
    for (Player* camper : campers)
    {
        if (state.slotAssignments.count(camper->GetGUID()))
            continue;

        for (uint8 turn = 0; turn < ULDUAR_VEZAX_TOTAL_SLOTS; ++turn)
        {
            uint8 const slot = turn / 2 + (turn % 2) * ULDUAR_VEZAX_GROUP_SLOTS;
            if (used[slot])
                continue;

            state.slotAssignments[camper->GetGUID()] = slot;
            used[slot] = true;
            break;
        }
    }
}

std::optional<Position> CampSpot(Player* bot)
{
    VezaxView const& view = ViewOf(bot);
    if (view.mainTank)
    {
        NoteDerived(bot, "vezax.block", "tank");
        return ULDUAR_VEZAX_ANCHOR;
    }

    if (!view.engaged || !view.ranged)
        return std::nullopt;

    std::optional<uint8> const slot = SlotOf(bot);
    NoteDerived(bot, "vezax.block", !slot ? "unslotted" : InRightBlock(*slot) ? "R" : "L");
    if (!slot)
        return std::nullopt;

    Position spot = SlotSpot(view.vezax, *slot);
    PullSlotIntoAnimusReach(bot, spot);
    return spot;
}
}

bool InFormation(Player* bot)
{
    Formation const formation = FormationOf(bot);
    return formation == Formation::On || formation == Formation::Kept;
}

void NoteFormation(Player* bot)
{
    NoteDerived(bot, "vezax.formation", FORMATION_NAMES[static_cast<uint8>(FormationOf(bot))]);
}

void JoinCamp(VezaxState& state, Player* bot)
{
    if (FormationOf(bot) == Formation::On)
        state.formationJoined.insert(bot->GetGUID());

    VezaxView const& view = ViewOf(bot);
    if (view.ranged && !view.mainTank && CampWalkDue(bot))
        AssignSlots(state, bot);
}

std::optional<uint8> SlotOf(Player* bot)
{
    VezaxState const& state = StateOf(bot);
    auto const held = state.slotAssignments.find(bot->GetGUID());
    return held != state.slotAssignments.end() ? std::optional(held->second) : std::nullopt;
}

bool InRightBlock(uint8 slot) { return slot >= ULDUAR_VEZAX_GROUP_SLOTS; }

Position SlotSpot(Unit* vezax, uint8 slot)
{
    float const file = slot % ULDUAR_VEZAX_CAMP_FILES - 0.5f;
    float const across = ULDUAR_VEZAX_CAMP_GROUP_OFFSET + file * ULDUAR_VEZAX_CAMP_FILE_SPACING;
    uint8 const row = slot % ULDUAR_VEZAX_GROUP_SLOTS / ULDUAR_VEZAX_CAMP_FILES;
    return StrafeFrom(SpotAt(vezax->GetPosition(), ULDUAR_VEZAX_ARC_ORIENTATION, RowRadius(row)),
                      InRightBlock(slot) ? across : -across);
}

Position StrafeFrom(Position const& slot, float yards)
{
    return SpotAt(slot, ULDUAR_VEZAX_ARC_ORIENTATION + static_cast<float>(M_PI) / 2.0f, yards);
}

bool PullIntoAnimusReach(Player* bot, Unit* animus, Position& spot)
{
    float const reach = AiOf(bot)->GetRange("spell") + bot->GetCombatReach() + animus->GetCombatReach() -
                        2.0f * ULDUAR_VEZAX_SLOT_TOLERANCE;
    float const apart = spot.GetExactDist2d(animus);
    if (apart <= reach)
        return false;

    spot = SpotAt(spot, spot.GetAngle(animus), apart - reach);
    return true;
}

void PullSlotIntoAnimusReach(Player* bot, Position& slot)
{
    VezaxView const& view = ViewOf(bot);
    if (view.heal)
        return;

    char const* reach = "off";
    if (Unit* animus = AnimusTarget(bot))
    {
        bool const pulled = PullIntoAnimusReach(bot, animus, slot);
        reach = !pulled ? "in" : slot.GetExactDist2d(view.vezax) < RowRadius(0) ? "cross" : "pulled";
    }

    NoteDerived(bot, "vezax.reach", reach);
}

bool CampWalkDue(Player* bot) { return (ViewOf(bot).tank || !AnimusIsOn(bot)) && InFormation(bot); }

bool WalkToCamp(RaidWalkAction& walker, Player* bot)
{
    bool& inSlot = Mine(bot).inSlot;
    std::optional<Position> spot = CampSpot(bot);
    if (!spot || CrashOnWalkTo(bot, *spot))
    {
        inSlot = false;
        return false;
    }

    float const tolerance = ViewOf(bot).mainTank ? ULDUAR_VEZAX_TANK_SLOT_TOLERANCE : ULDUAR_VEZAX_SLOT_TOLERANCE;
    inSlot = bot->GetExactDist2d(*spot) <= (inSlot ? tolerance * 2.0f : tolerance);
    return !inSlot && PutOnFloor(bot, *spot) && bot->GetExactDist2d(*spot) > tolerance &&
           GoTo(walker, bot, *spot, MovementPriority::MOVEMENT_COMBAT);
}
}
