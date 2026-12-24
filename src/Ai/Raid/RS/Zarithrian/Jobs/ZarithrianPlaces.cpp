/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianPlaces.h"

#include <algorithm>
#include <array>
#include <iterator>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "ZarithrianCommon.h"

using namespace RsMiniboss;

namespace RsZarithrian
{
namespace
{
constexpr uint8 STAND_BOSS = 1;
constexpr uint8 STAND_ADDS = 2;
constexpr uint8 STAND_PLACE_BASE = 10;

constexpr uint32 PLACE_CAPACITY = 2;

struct Place
{
    float x;
    float y;
    float z;
};

constexpr Place PLACES[] = {
    {3018.5f, 509.0f, 89.4f}, {3018.5f, 551.0f, 89.3f}, {3037.0f, 530.0f, 89.2f}, {3036.2f, 524.0f, 89.4f},
    {3036.2f, 536.0f, 89.4f}, {3030.3f, 513.7f, 89.3f}, {3030.3f, 546.3f, 89.1f}, {3042.0f, 530.0f, 89.4f},
    {3041.0f, 522.8f, 89.6f}, {3041.0f, 537.2f, 89.1f}, {3033.8f, 510.2f, 89.1f}, {3033.8f, 549.8f, 89.6f},
    {3021.2f, 503.0f, 89.5f}, {3021.2f, 557.0f, 89.4f},
};
constexpr uint32 PLACE_COUNT = static_cast<uint32>(std::size(PLACES));

constexpr std::array<uint32, PLACE_COUNT> FEAR_ORDER = {1, 2, 6, 7, 4, 5, 3, 13, 14, 11, 12, 9, 10, 8};
constexpr std::array<uint32, PLACE_COUNT> HEALER_ORDER = {3, 4, 5, 6, 7, 1, 2, 11, 12, 9, 10, 8, 13, 14};
constexpr std::array<uint32, PLACE_COUNT> RANGED_ORDER = {8, 9, 10, 11, 12, 3, 4, 5, 6, 7, 13, 14, 1, 2};

bool AnswersFear(Player* player) { return player->getClass() == CLASS_PRIEST || player->getClass() == CLASS_SHAMAN; }

std::array<uint32, PLACE_COUNT> const& OrderFor(Player* player)
{
    return AnswersFear(player) ? FEAR_ORDER : IsHealer(player) ? HEALER_ORDER : RANGED_ORDER;
}

bool DesiredStand(ZarithrianState const& state, Player* bot, Creature* boss, uint8& id, Position& spot)
{
    if (!bot->IsAlive() || !IsDutyBot(bot))
        return false;

    if (state.seat.tank == bot->GetGUID())
    {
        id = STAND_BOSS;
        spot = ZAR_TANK_SPOT;
        return boss->GetVictim() == bot || TauntUsable(bot) || bot->GetExactDist2d(boss) <= ZAR_MELEE_REACH;
    }

    if (!IsZarithrianAtSpot(boss))
        return false;

    if (IsTankPlayer(bot))
    {
        id = STAND_ADDS;
        spot = ZAR_PLATFORM;
        return true;
    }

    auto const place = state.place.find(bot->GetGUID());
    if (place == state.place.end())
        return false;

    Place const& at = PLACES[place->second - 1];
    id = static_cast<uint8>(STAND_PLACE_BASE + place->second);
    spot = Position(at.x, at.y, at.z);
    return true;
}

Stand const* StandOf(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    ZarithrianState const* state = StateOf(bot);
    if (!state)
        return nullptr;

    auto const stand = state->stands.find(bot->GetGUID());
    return stand != state->stands.end() && stand->second.held ? &stand->second : nullptr;
}
}

void DealZarithrianPlaces(ZarithrianState& state, std::vector<Player*> const& members)
{
    std::array<uint32, PLACE_COUNT + 1> taken{};
    std::vector<Player*> open;
    std::vector<ObjectGuid> placed;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !IsBackline(member))
            continue;

        auto const held = state.place.find(member->GetGUID());
        if (held == state.place.end())
        {
            open.push_back(member);
            continue;
        }

        ++taken[held->second];
        placed.push_back(member->GetGUID());
    }

    std::stable_partition(open.begin(), open.end(), &IsHealer);
    std::stable_partition(open.begin(), open.end(), &AnswersFear);
    for (Player* member : open)
    {
        std::array<uint32, PLACE_COUNT> const& order = OrderFor(member);
        uint32 const allowed = AnswersFear(member) ? PLACE_CAPACITY : 1;
        auto at = std::find_if(order.begin(), order.end(), [&](uint32 place) { return taken[place] < allowed; });
        if (at == order.end())
            at = std::find_if(order.begin(), order.end(), [&](uint32 place) { return taken[place] < PLACE_CAPACITY; });
        if (at == order.end())
            continue;

        ++taken[*at];
        placed.push_back(member->GetGUID());
        state.place.Set(member->GetGUID(), *at);
    }

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, place] : state.place)
        if (std::find(placed.begin(), placed.end(), guid) == placed.end())
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.place.erase(guid);
}

void UpdateZarithrianStand(ZarithrianState& state, Player* bot, Creature* boss)
{
    uint8 id = 0;
    Position spot;
    bool const wanted = DesiredStand(state, bot, boss, id, spot);
    Stand& stand = state.stands[bot->GetGUID()];
    HoldStand(stand, bot, wanted, id, spot);
    NoteDerived(bot, "zar.stand", !wanted ? "none" : stand.parked ? "held" : "walk");
}

bool HoldsZarithrianStand(PlayerbotAI* botAI) { return StandOf(botAI) != nullptr; }

bool GetZarithrianStand(PlayerbotAI* botAI, Walk& walk) { return StandWalk(StandOf(botAI), walk); }
}
