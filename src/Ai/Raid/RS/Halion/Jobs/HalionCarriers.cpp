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
using RsHalionPlan::RimRules;
using RsHalionPlan::Volley;

constexpr Point MIDDLE{3156.04f, 533.27f};
constexpr float SLOT_OUT = 40.0f;
constexpr std::array<float, 3> SLOT_ANGLES = {112.5f, 67.5f, 135.0f};
constexpr float SLOT_REACHED = 3.0f;
constexpr float SLOT_APART = 12.0f;
constexpr float PATCH_APART = 5.0f;
constexpr float BLAST_APART = 13.0f;
constexpr float CURE_REACH = 36.0f;
constexpr float ALONE_WITHIN = 13.0f;
constexpr float HUMAN_OUT = 30.0f;
constexpr uint32 LATE_MS = 8000;
constexpr uint32 LAST_MS = 12500;
constexpr float PATCH_FROM_PCT = 60.0f;
constexpr float PATCH_HEALER_FROM_PCT = 90.0f;
constexpr float PATCH_FREED_HEALER_FROM_PCT = 70.0f;
constexpr uint32 FREEDOM_WAIT_MS = 1500;
constexpr float DISPEL_RANGE = 39.0f;
constexpr float FREEDOM_RANGE = 29.0f;
constexpr uint32 SPELL_HAND_OF_FREEDOM = 1044;
constexpr std::array<Point, 2> GATES_IN = {Point{3191.04f, 533.27f}, Point{3121.04f, 533.27f}};
constexpr std::array<Point, 2> GATES_OUT = {Point{3156.04f, 568.27f}, Point{3156.04f, 498.27f}};

bool Carries(Player* player, HalionRealm realm)
{
    return HasConsumption(player) || (realm == HalionRealm::Physical && HasCombustion(player));
}

std::vector<Circle> GatesToSpare(HalionState const& state)
{
    std::vector<Circle> gates;
    if (state.stage == HalionStage::Physical)
        return gates;

    for (Point const& gate : GATES_OUT)
        gates.push_back({gate, SLOT_APART});

    if (state.stage == HalionStage::Both)
        for (Point const& gate : GATES_IN)
            gates.push_back({gate, SLOT_APART});

    return gates;
}

std::vector<Circle> SlotHazards(HalionState const& state, Player* player, std::vector<Player*> const& members,
                                uint32 now)
{
    std::vector<Circle> hazards = FiresIn(state, RealmOf(player), now);
    for (Circle& hazard : hazards)
        hazard.radius += PATCH_APART;

    for (Player* member : LivingIn(members, HalionRealm::Physical))
        if (member != player && !state.carriers.count(member->GetGUID()))
            hazards.push_back({At(member), BLAST_APART});

    for (auto const& [guid, carrier] : state.carriers)
        if (guid != player->GetGUID())
            hazards.push_back({carrier.slot, SLOT_APART});

    std::vector<Circle> const gates = GatesToSpare(state);
    hazards.insert(hazards.end(), gates.begin(), gates.end());
    return hazards;
}

bool CanDispel(Player* player, Player* carrier)
{
    char const* name = IsDutyBot(player) ? HalionDispelName(player) : nullptr;
    PlayerbotAI* ai = name ? GET_PLAYERBOT_AI(player) : nullptr;
    uint32 const spellId = ai ? ai->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && player->HasSpell(spellId) && player->InSamePhase(carrier) &&
           !player->GetSpellHistory()->HasCooldown(spellId) &&
           info->CheckShapeshift(player->GetShapeshiftForm()) == SPELL_CAST_OK &&
           static_cast<int32>(player->GetPower(POWER_MANA)) >= info->CalcPowerCost(player, info->GetSchoolMask()) &&
           player->GetExactDist(carrier) <= DISPEL_RANGE && player->IsWithinLOSInMap(carrier);
}

void AimInside(HalionState& state, HalionCarrier& carrier, Player* player, std::vector<Player*> const& members,
               uint32 now, bool fresh)
{
    std::vector<Point> others;
    for (Player* member : LivingIn(members, HalionRealm::Twilight))
        if (member != player)
        {
            auto const itr = state.carriers.find(member->GetGUID());
            others.push_back(itr != state.carriers.end() ? itr->second.slot : At(member));
        }

    std::vector<Circle> hazards = FiresIn(state, HalionRealm::Twilight, now);
    for (Circle& hazard : hazards)
        hazard.radius += PATCH_APART;

    Point const from = At(player);
    RimRules rules;
    rules.centre = MIDDLE;
    rules.flank = state.clump.known ? state.clump.bearing : RsHalionPlan::Bearing(MIDDLE, from);

    Cutter const cutter = CutterNow(state, now);
    Volley const volley = VolleyOf(state, now);
    float const speed = RunSpeed(player);
    if (!fresh && RsHalionPlan::RimPointServes(cutter, volley, from, carrier.slot, speed, rules, hazards, others))
        return;

    carrier.slot =
        RsHalionPlan::RimPointOffGates(cutter, volley, from, speed, rules, hazards, GatesToSpare(state), others);
    state.slot.Set(player->GetGUID(), Spot(carrier.slot));
}

Point RimSlot(HalionState const& state, Player* player, std::vector<Player*> const& members, uint32 now)
{
    Point const from = At(player);
    Point const ball = BallCentre(state);
    bool const curesHimself = CanDispel(player, player);
    std::vector<Circle> const hazards = SlotHazards(state, player, members, now);
    float const side = RsHalionPlan::Signed(RsHalionPlan::Bearing(state.ballDragon, from) - state.ballFacing) < 0.0f
                           ? -1.0f
                           : 1.0f;
    auto const nearest = [&](std::vector<float> const& angles, bool cured, Point& slot)
    {
        float best = std::numeric_limits<float>::max();
        for (float const angle : angles)
        {
            Point const point = Polar(MIDDLE, state.ballFacing + angle * DEG, SLOT_OUT);
            bool const reached = !cured || curesHimself || Distance(point, ball) <= CURE_REACH;
            if (reached && Clear(point, hazards) && Distance(from, point) < best)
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
    if (!nearest(own, true, slot) && !nearest(ring, true, slot))
        nearest(ring, false, slot);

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

bool CanFree(Player* player, Player* carrier)
{
    return IsDutyBot(player) && player != carrier && player->getClass() == CLASS_PALADIN &&
           player->HasSpell(SPELL_HAND_OF_FREEDOM) && !player->GetSpellHistory()->HasCooldown(SPELL_HAND_OF_FREEDOM) &&
           player->InSamePhase(carrier) && player->GetExactDist(carrier) <= FREEDOM_RANGE &&
           player->IsWithinLOSInMap(carrier);
}

bool PatchHurts(HalionCarrier const& carrier, Player* player)
{
    return carrier.realm == HalionRealm::Twilight && IsHeroicRaid(player);
}

bool FitForThePatch(Player* player, bool freed)
{
    float const healer = freed ? PATCH_FREED_HEALER_FROM_PCT : PATCH_HEALER_FROM_PCT;
    return player->GetHealthPct() >= (IsHealer(player) ? healer : PATCH_FROM_PCT);
}

bool FreedomComes(HalionState const& state, Player* player, std::vector<Player*> const& members)
{
    if (player->HasAura(SPELL_HAND_OF_FREEDOM))
        return false;

    return std::any_of(members.begin(), members.end(),
                       [&](Player* member)
                       {
                           auto const busy = state.freedom.find(member->GetGUID());
                           return CanFree(member, player) &&
                                  (busy == state.freedom.end() || busy->second == player->GetGUID());
                       });
}

bool WaitsForThePatch(HalionState const& state, HalionCarrier const& carrier, Player* player,
                      std::vector<Player*> const& members, uint32 now)
{
    if (player->HasAura(SPELL_HAND_OF_FREEDOM))
        return !FitForThePatch(player, true);

    bool const freedomDue = getMSTimeDiff(carrier.fitMs, now) < FREEDOM_WAIT_MS && FreedomComes(state, player, members);
    return !carrier.fitMs || freedomDue || !FitForThePatch(player, false);
}

bool IsReady(HalionState const& state, HalionCarrier const& carrier, Player* player,
             std::vector<Player*> const& members, uint32 now)
{
    uint32 const since = getMSTimeDiff(carrier.sinceMs, now);
    if (since >= LAST_MS)
        return true;

    bool const alone = Alone(player, members);
    if (alone && since < LATE_MS && PatchHurts(carrier, player) &&
        WaitsForThePatch(state, carrier, player, members, now))
        return false;

    if (!IsDutyBot(player) || carrier.realm == HalionRealm::Twilight)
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
        if (!Carries(member, realm) || state.carriers.count(member->GetGUID()))
            continue;

        HalionCarrier carrier;
        carrier.realm = realm;
        carrier.sinceMs = now;
        if (realm == HalionRealm::Twilight)
            AimInside(state, carrier, member, members, now, true);
        else
        {
            carrier.slot = RimSlot(state, member, members, now);
            carrier.flank = state.flank;
        }

        state.carriers[member->GetGUID()] = carrier;
        state.slot.Set(member->GetGUID(), Spot(carrier.slot));
    }

    for (auto& [guid, carrier] : state.carriers)
    {
        Player* player = PlayerOf(bot, guid);
        if (!player)
            continue;

        if (carrier.realm == HalionRealm::Twilight)
            AimInside(state, carrier, player, members, now, false);
        else if (!carrier.ready && (!Clear(carrier.slot, FiresIn(state, carrier.realm, now)) ||
                                    (carrier.flank != state.flank && !CanDispel(player, player))))
        {
            carrier.slot = RimSlot(state, player, members, now);
            carrier.flank = state.flank;
            state.slot.Set(guid, Spot(carrier.slot));
        }

        if (!carrier.fitMs && PatchHurts(carrier, player) && Alone(player, members) &&
            FitForThePatch(player, player->HasAura(SPELL_HAND_OF_FREEDOM) || FreedomComes(state, player, members)))
            carrier.fitMs = now;

        carrier.ready = carrier.ready || IsReady(state, carrier, player, members, now);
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

bool AwaitsHealth(HalionCarrier const& carrier, Player* player)
{
    return !carrier.ready && PatchHurts(carrier, player) && !FitForThePatch(player, false);
}

bool IsOverdueCarrier(HalionCarrier const& carrier, uint32 now)
{
    return getMSTimeDiff(carrier.sinceMs, now) >= LATE_MS;
}

bool IsLateCarrier(HalionCarrier const& carrier, uint32 now)
{
    return !carrier.ready && IsOverdueCarrier(carrier, now);
}

void UpdateFreedom(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<ObjectGuid> done;
    for (auto const& [helper, snared] : state.freedom)
    {
        Player* paladin = PlayerOf(bot, helper);
        Player* carrier = PlayerOf(bot, snared);
        bool const wanted = carrier && !carrier->HasAura(SPELL_HAND_OF_FREEDOM) &&
                            (state.carriers.count(snared) ||
                             !Clear(At(carrier), FiresIn(state, HalionRealm::Twilight, now)));
        if (!wanted || !paladin || !CanFree(paladin, carrier))
            done.push_back(helper);
    }

    for (ObjectGuid const& guid : done)
        state.freedom.erase(guid);

    if (!IsHeroicRaid(bot))
        return;

    std::vector<Player*> slowed;
    for (auto const& [guid, carrier] : state.carriers)
    {
        Player* player = carrier.realm == HalionRealm::Twilight ? PlayerOf(bot, guid) : nullptr;
        if (player && (carrier.ready || carrier.fitMs || getMSTimeDiff(carrier.sinceMs, now) >= LATE_MS))
            slowed.push_back(player);
    }

    std::stable_partition(slowed.begin(), slowed.end(), [](Player* player) { return IsHealer(player); });
    for (Player* snared : slowed)
    {
        ObjectGuid const guid = snared->GetGUID();
        bool const dealt = std::any_of(state.freedom.begin(), state.freedom.end(),
                                       [guid](auto const& entry) { return entry.second == guid; });
        if (dealt || snared->HasAura(SPELL_HAND_OF_FREEDOM))
            continue;

        Player* best = nullptr;
        for (Player* member : members)
            if (CanFree(member, snared) && !state.freedom.count(member->GetGUID()) &&
                (!best || member->GetExactDist(snared) < best->GetExactDist(snared)))
                best = member;

        if (best)
            state.freedom.Set(best->GetGUID(), guid);
    }
}

Player* GetHalionFreedomTarget(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state)
        return nullptr;

    auto const itr = state->freedom.find(bot->GetGUID());
    Player* snared = itr != state->freedom.end() ? PlayerOf(bot, itr->second) : nullptr;
    return snared && CanFree(bot, snared) ? snared : nullptr;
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
