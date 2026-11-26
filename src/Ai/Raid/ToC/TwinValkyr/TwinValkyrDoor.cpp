/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrDoor.h"

#include <algorithm>
#include <cstdio>
#include <utility>
#include <vector>

#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"
#include "TwinValkyrEssence.h"
#include "TwinValkyrState.h"
#include "TwinValkyrTanks.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCTwinValkyr
{
namespace
{
constexpr float TWIN_DOOR_Z = 395.2f;

struct DoorPoint
{
    float x;
    float y;
};

constexpr DoorPoint FJOLA_DOOR{560.5f, 88.2f};
constexpr DoorPoint EYDIS_DOOR{565.5f, 88.2f};
constexpr DoorPoint LONE_DOOR{563.5f, 88.2f};
constexpr DoorPoint MELEE_SLOTS[] = {{563.25f, 87.0f}, {561.5f, 87.0f}, {565.0f, 87.0f},
                                     {563.25f, 85.5f}, {561.5f, 85.5f}, {565.0f, 85.5f}};
constexpr DoorPoint HEAL_SLOTS[] = {{563.25f, 84.0f}, {561.5f, 84.0f}, {565.0f, 84.0f},
                                    {563.25f, 82.5f}, {561.5f, 82.5f}, {565.0f, 82.5f}};
constexpr DoorPoint RANGED_SLOTS[] = {{563.25f, 81.0f}, {561.5f, 81.0f}, {565.0f, 81.0f},
                                      {563.25f, 79.8f}, {561.5f, 79.8f}, {565.0f, 79.8f}};
constexpr DoorPoint HUNTER_SLOTS[] = {{565.0f, 79.8f}, {563.25f, 79.8f}, {561.5f, 79.8f}};
constexpr uint32 TWIN_DOOR_DEAL_MS = 1000;

Position DoorPosition(DoorPoint point) { return Position(point.x, point.y, TWIN_DOOR_Z); }

template <size_t N>
Position SlotOf(DoorPoint const (&slots)[N], uint32& next)
{
    return DoorPosition(slots[next++ % N]);
}

std::vector<Player*> DoorBots(Player* bot, Group* group)
{
    std::vector<Player*> bots;
    if (!group)
    {
        bots.push_back(bot);
        return bots;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsInWorld() && member->GetMapId() == bot->GetMapId() &&
            member->GetInstanceId() == bot->GetInstanceId() && GET_PLAYERBOT_AI(member))
            bots.push_back(member);
    }

    auto const key = [](Player* member)
    { return std::make_pair(PlayerbotAI::IsTank(member, true), member->GetGUID()); };
    std::sort(bots.begin(), bots.end(), [&key](Player* lhs, Player* rhs) { return key(lhs) < key(rhs); });
    return bots;
}

void DealDoorStands(TwinValkyrState& state, Player* bot, uint32 now)
{
    Group* group = bot->GetGroup();
    ObjectGuid const groupGuid = group ? group->GetGUID() : ObjectGuid::Empty;
    if (state.doorDealValid && state.doorGroup == groupGuid && getMSTimeDiff(state.doorDealMs, now) < TWIN_DOOR_DEAL_MS)
        return;

    state.doorDealValid = true;
    state.doorDealMs = now;
    state.doorGroup = groupGuid;
    state.doorStands.clear();

    std::vector<ObjectGuid> const tanks = TwinTankGuids(bot);
    uint32 melee = 0;
    uint32 heal = 0;
    uint32 ranged = 0;
    uint32 hunter = 0;
    for (Player* member : DoorBots(bot, group))
    {
        TwinDoorStand stand;
        auto const tank = std::find(tanks.begin(), tanks.end(), member->GetGUID());
        if (tank != tanks.end())
        {
            stand.role = TwinDoorRole::Tank;
            if (tanks.size() == 1)
            {
                stand.label = "both";
                stand.spot = DoorPosition(LONE_DOOR);
            }
            else if (tank == tanks.begin())
            {
                stand.label = "fjola";
                stand.spot = DoorPosition(FJOLA_DOOR);
            }
            else
            {
                stand.label = "eydis";
                stand.spot = DoorPosition(EYDIS_DOOR);
            }
        }
        else if (PlayerbotAI::IsHeal(member))
        {
            stand.role = TwinDoorRole::Heal;
            stand.label = "healer";
            stand.spot = SlotOf(HEAL_SLOTS, heal);
        }
        else if (PlayerbotAI::IsRangedDps(member))
        {
            stand.role = TwinDoorRole::Ranged;
            stand.label = "ranged";
            stand.spot = member->getClass() == CLASS_HUNTER ? SlotOf(HUNTER_SLOTS, hunter)
                                                            : SlotOf(RANGED_SLOTS, ranged);
        }
        else
        {
            stand.role = TwinDoorRole::Melee;
            stand.label = "melee";
            stand.spot = SlotOf(MELEE_SLOTS, melee);
        }

        state.doorStands[member->GetGUID()] = stand;
    }
}

char const* DoorRoleName(TwinDoorRole role)
{
    switch (role)
    {
        case TwinDoorRole::Tank:
            return "tank";
        case TwinDoorRole::Melee:
            return "melee";
        case TwinDoorRole::Ranged:
            return "ranged";
        case TwinDoorRole::Heal:
            return "heal";
        default:
            return "none";
    }
}
}

Position DoorOf(TwinColour colour, size_t tankCount)
{
    if (tankCount == 1)
        return DoorPosition(LONE_DOOR);

    return DoorPosition(colour == TwinColour::Light ? FJOLA_DOOR : EYDIS_DOOR);
}

TwinDoorStand GetTwinDoorStand(Player* bot)
{
    PlayerbotAI* botAI = bot ? GET_PLAYERBOT_AI(bot) : nullptr;
    TwinValkyrState* state = botAI ? ReadTwins(botAI) : nullptr;
    if (!state)
        return {};

    DealDoorStands(*state, bot, getMSTime());
    auto const dealt = state->doorStands.find(bot->GetGUID());
    TwinDoorStand const stand = dealt != state->doorStands.end() ? dealt->second : TwinDoorStand();
    if (RaidObs::Active())
    {
        char note[48];
        std::snprintf(note, sizeof(note), "%s:%.1f,%.1f", DoorRoleName(stand.role), stand.spot.GetPositionX(),
                      stand.spot.GetPositionY());
        RaidObs::NoteDerived(bot, "tv.door", stand.role == TwinDoorRole::None ? "none" : note);
    }

    return stand;
}

Position GetTwinDoorSpot(Player* bot, Unit* twin)
{
    return DoorOf(TwinColourOf(twin), bot ? TwinTankGuids(bot).size() : 0);
}

bool TwinValkyrDoorHold(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    TwinValkyrState const* state = bot ? ReadTwins(botAI) : nullptr;
    if (!state || GetTwinDoorStand(bot).role == TwinDoorRole::None)
        return false;

    if (!state->pull.engaged && (TankRoleOf(bot) == TwinTankRole::None ||
                                 (!IsTwinAttackable(GetFjola(botAI)) && !IsTwinAttackable(GetEydis(botAI)))))
        return false;

    for (Unit* twin : {GetFjola(botAI), GetEydis(botAI)})
        if (twin && IsTwinTank(bot, twin) && TwinValkyrFetchDue(botAI, twin))
            return false;

    return true;
}

bool ParkedWalkDue(bool& parked, float distance)
{
    if (distance <= TWIN_DOOR_PARK)
    {
        parked = true;
        return false;
    }

    if (parked && distance <= TWIN_DOOR_UNPARK)
        return false;

    parked = false;
    return true;
}

bool TwinValkyrDoorWalkDue(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    TwinValkyrState* state = bot ? ReadTwins(botAI) : nullptr;
    if (!state || !state->pull.engaged || !bot->IsAlive() || TankRoleOf(bot) != TwinTankRole::None)
        return false;

    TwinDoorStand const stand = GetTwinDoorStand(bot);
    if (stand.role == TwinDoorRole::None || MustSwap(bot, WantedEssence(botAI), false))
        return false;

    TwinColour const held = EssenceOf(bot);
    if (state->vortex != TwinColour::None && held == state->vortex && held != BaseColourOf(bot))
        return false;

    Position nextSpot;
    TwinEssenceReason nextReason = TwinEssenceReason::None;
    if (NextPortal(botAI, *state, nextSpot, nextReason))
        return false;

    return ParkedWalkDue(state->doorParked[bot->GetGUID()], bot->GetExactDist2d(stand.spot));
}
}
