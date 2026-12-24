/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionCarriers.h"

#include <algorithm>
#include <array>
#include <limits>
#include <tuple>

#include "HalionBall.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Clear;
using RsHalionPlan::DEG;
using RsHalionPlan::Distance;
using RsHalionPlan::Polar;

constexpr Point MIDDLE{3156.04f, 533.27f};
constexpr float SLOT_OUT = 40.0f;
constexpr std::array<float, 3> SLOT_ANGLES = {112.5f, 67.5f, 135.0f};
constexpr float SLOT_REACHED = 3.0f;
constexpr float SLOT_APART = 12.0f;
constexpr float PATCH_APART = 5.0f;
constexpr float ALONE_WITHIN = 13.0f;
constexpr float HUMAN_OUT = 30.0f;
constexpr uint32 LATE_MS = 8000;
constexpr uint32 LAST_MS = 12500;
constexpr float DISPEL_RANGE = 39.0f;
constexpr std::array<Point, 4> GATES = {Point{3191.04f, 533.27f}, Point{3121.04f, 533.27f}, Point{3156.04f, 568.27f},
                                        Point{3156.04f, 498.27f}};

bool Carries(Player* player, HalionRealm realm)
{
    return realm == HalionRealm::Physical ? HasCombustion(player) : HasConsumption(player);
}

std::vector<Circle> SlotHazards(HalionState const& state, Player* player, uint32 now)
{
    std::vector<Circle> hazards = FiresIn(state, RealmOf(player), now);
    for (Circle& hazard : hazards)
        hazard.radius += PATCH_APART;

    for (auto const& [guid, carrier] : state.carriers)
        if (guid != player->GetGUID())
            hazards.push_back({carrier.slot, SLOT_APART});

    if (state.stage == HalionStage::Both)
        for (Point const& gate : GATES)
            hazards.push_back({gate, SLOT_APART});

    return hazards;
}

Point RimSlot(HalionState const& state, Player* player, uint32 now)
{
    Point const from = At(player);
    std::vector<Circle> const hazards = SlotHazards(state, player, now);
    float const side = RsHalionPlan::Signed(RsHalionPlan::Bearing(state.ballDragon, from) - state.ballFacing) < 0.0f
                           ? -1.0f
                           : 1.0f;
    auto const nearest = [&](std::vector<float> const& angles, Point& slot)
    {
        float best = std::numeric_limits<float>::max();
        for (float const angle : angles)
        {
            Point const point = Polar(MIDDLE, state.ballFacing + angle * DEG, SLOT_OUT);
            if (Clear(point, hazards) && Distance(from, point) < best)
            {
                best = Distance(from, point);
                slot = point;
            }
        }

        return best < std::numeric_limits<float>::max();
    };

    std::vector<float> own;
    std::vector<float> ring;
    for (float const angle : SLOT_ANGLES)
        own.push_back(side * angle);

    for (float angle = 45.0f; angle <= 315.0f; angle += 7.5f)
        ring.push_back(angle);

    Point slot = Polar(MIDDLE, state.ballFacing + side * SLOT_ANGLES.front() * DEG, SLOT_OUT);
    if (!nearest(own, slot))
        nearest(ring, slot);

    return slot;
}

bool Alone(Player* player, std::vector<Player*> const& members)
{
    return std::none_of(members.begin(), members.end(),
                        [player](Player* member)
                        {
                            return member != player && member->IsAlive() && member->InSamePhase(player) &&
                                   Distance(At(member), At(player)) < ALONE_WITHIN;
                        });
}

bool CanDispel(Player* player, Player* carrier)
{
    char const* name = IsDutyBot(player) ? HalionDispelName(player) : nullptr;
    PlayerbotAI* ai = name ? GET_PLAYERBOT_AI(player) : nullptr;
    uint32 const spellId = ai ? ai->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && player->InSamePhase(carrier) && !player->GetSpellHistory()->HasCooldown(spellId) &&
           info->CheckShapeshift(player->GetShapeshiftForm()) == SPELL_CAST_OK &&
           static_cast<int32>(player->GetPower(POWER_MANA)) >= info->CalcPowerCost(player, info->GetSchoolMask()) &&
           player->GetExactDist(carrier) <= DISPEL_RANGE && player->IsWithinLOSInMap(carrier);
}

Player* PickDispeller(HalionState const& state, Player* carrier, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    std::tuple<bool, bool, bool, bool, float> bestKey;
    for (Player* member : members)
    {
        auto const busy = state.dispel.find(member->GetGUID());
        if (!CanDispel(member, carrier) || (busy != state.dispel.end() && busy->second != carrier->GetGUID()))
            continue;

        std::tuple<bool, bool, bool, bool, float> const key(
            member != carrier, member->IsNonMeleeSpellCast(false), !IsHealer(member),
            CarrierOf(state, member) != nullptr, member->GetExactDist(carrier));
        if (!best || key < bestKey)
        {
            best = member;
            bestKey = key;
        }
    }

    return best;
}

void DropClean(HalionState& state, Player* bot)
{
    for (auto itr = state.carriers.begin(); itr != state.carriers.end();)
    {
        Player* player = PlayerOf(bot, itr->first);
        if (player && RealmOf(player) == itr->second.realm && Carries(player, itr->second.realm))
        {
            ++itr;
            continue;
        }

        state.slot.erase(itr->first);
        itr = state.carriers.erase(itr);
    }

    std::vector<ObjectGuid> done;
    for (auto const& [dispeller, carrier] : state.dispel)
        if (!state.carriers.count(carrier) || !PlayerOf(bot, dispeller))
            done.push_back(dispeller);

    for (ObjectGuid const& guid : done)
        state.dispel.erase(guid);
}

bool IsReady(HalionCarrier const& carrier, Player* player, std::vector<Player*> const& members, uint32 now)
{
    uint32 const since = getMSTimeDiff(carrier.sinceMs, now);
    if (since >= LAST_MS)
        return true;

    bool const alone = Alone(player, members);
    if (!IsDutyBot(player))
        return alone && (since >= LATE_MS || Distance(At(player), MIDDLE) >= HUMAN_OUT);

    return Distance(At(player), carrier.slot) <= SLOT_REACHED || (alone && since >= LATE_MS);
}
}

void UpdateCarriers(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    DropClean(state, bot);
    for (Player* member : members)
    {
        HalionRealm const realm = RealmOf(member);
        if (realm != HalionRealm::Physical || !Carries(member, realm) || state.carriers.count(member->GetGUID()))
            continue;

        HalionCarrier carrier;
        carrier.realm = realm;
        carrier.sinceMs = now;
        carrier.slot = RimSlot(state, member, now);
        state.carriers[member->GetGUID()] = carrier;
        state.slot.Set(member->GetGUID(), Spot(carrier.slot));
    }

    for (auto& [guid, carrier] : state.carriers)
    {
        Player* player = PlayerOf(bot, guid);
        if (!player)
            continue;

        if (!carrier.ready && !Clear(carrier.slot, FiresIn(state, carrier.realm, now)))
        {
            carrier.slot = RimSlot(state, player, now);
            state.slot.Set(guid, Spot(carrier.slot));
        }

        carrier.ready = carrier.ready || IsReady(carrier, player, members, now);
        if (!carrier.ready)
            continue;

        Player* dispeller = PlayerOf(bot, carrier.dispeller);
        if (dispeller && CanDispel(dispeller, player))
            continue;

        if (carrier.dispeller)
            state.dispel.erase(carrier.dispeller);

        dispeller = PickDispeller(state, player, members);
        carrier.dispeller = dispeller ? dispeller->GetGUID() : ObjectGuid::Empty;
        if (dispeller)
            state.dispel.Set(dispeller->GetGUID(), guid);
    }
}

HalionCarrier const* CarrierOf(HalionState const& state, Player const* player)
{
    auto const itr = state.carriers.find(player->GetGUID());
    return itr != state.carriers.end() ? &itr->second : nullptr;
}

bool IsLateCarrier(HalionCarrier const& carrier, uint32 now)
{
    return !carrier.ready && getMSTimeDiff(carrier.sinceMs, now) >= LATE_MS;
}

Player* GetHalionDispelTarget(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot))
        return nullptr;

    auto const itr = state->dispel.find(bot->GetGUID());
    Player* carrier = itr != state->dispel.end() ? PlayerOf(bot, itr->second) : nullptr;
    return carrier && Carries(carrier, RealmOf(carrier)) ? carrier : nullptr;
}

char const* HalionDispelName(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_PRIEST:
            return "dispel magic";
        case CLASS_PALADIN:
            return "cleanse";
        case CLASS_SHAMAN:
            return "cleanse spirit";
        case CLASS_MAGE:
        case CLASS_DRUID:
            return "remove curse";
        default:
            return nullptr;
    }
}

bool IsHalionCureEarly(PlayerbotAI* botAI, Unit* target)
{
    HalionState const* state = LiveState(botAI);
    Player* player = target ? target->ToPlayer() : nullptr;
    if (!state || !player || (!HasCombustion(player) && !HasConsumption(player)))
        return false;

    HalionCarrier const* carrier = CarrierOf(*state, player);
    return !carrier || !carrier->ready;
}
}
