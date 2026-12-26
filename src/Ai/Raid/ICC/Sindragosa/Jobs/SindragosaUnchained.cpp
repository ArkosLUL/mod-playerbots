/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaUnchained.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "ICCSharedHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SindragosaBeacons.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr uint32 UNCHAINED_HOLD_STACKS = 3;
constexpr uint32 UNCHAINED_LAST_STACKS = 2;
constexpr uint32 UNCHAINED_LAST_HEALER_STACKS = 4;
constexpr uint32 UNCHAINED_LAST_SHARED_STACKS = 2;
constexpr float UNCHAINED_FREE_PCT = 5.0f;
constexpr float UNCHAINED_OUT_PCT = 7.0f;
static_assert(UNCHAINED_OUT_PCT > UNCHAINED_FREE_PCT, "a damage dealer has to be out before it casts freely");
constexpr float UNCHAINED_STOP_PCT = 37.0f;
constexpr float UNCHAINED_CAST_REACH = 50.0f;
constexpr uint32 CHILLED_STOP_STACKS = 6;
constexpr uint32 CHILLED_STOP_LAST = 4;
constexpr uint32 CHILLED_STOP_RESET = 1;
constexpr float CHILLED_RESET_PCT = 38.0f;
constexpr uint32 CLOAK_SLACK_STACKS = 2;
constexpr uint32 SPELL_SG_CLOAK_OF_SHADOWS = 31224;
constexpr uint32 SPELL_SG_DIVINE_SHIELD = 642;
constexpr uint32 SPELL_SG_ICE_BLOCK = 45438;
constexpr uint32 SPELL_SG_FORBEARANCE = 25771;
constexpr uint32 SPELL_SG_HYPOTHERMIA = 41425;

constexpr uint32 NEXT_CAST_FROM_MS = 29000;
constexpr uint32 NEXT_CAST_LATEST_MS = 42000;
constexpr float CARRIER_PLACE_Z = 203.38f;
constexpr float CARRIER_SHIFT_MAX = 5.0f;
constexpr uint8 CARRIER_SHIFT_TRIES = 4;
constexpr float CARRIER_KEEP_SLACK = 0.25f;
constexpr float CARRIER_PARK_BIAS = 2.0f;
constexpr int32 INSTABILITY_REACT_MS = 500;

constexpr Polar LAST_HEAL_SPOTS[] = {{286.0f, 41.0f}, {286.0f, 39.0f}, {284.0f, 40.0f}};
constexpr uint16 LAST_HEAL_SLOT = 1;
constexpr uint16 LAST_RAID_SLOT = 2;
constexpr uint16 LAST_SPARE_SLOT = 3;
constexpr uint16 LAST_MOVED_SLOT = 5;
constexpr uint16 LAST_DPS_SLOT = 6;
constexpr uint32 LAST_SHED_STACKS = 3;
constexpr int32 LAST_SHED_LEAD_MS = 5000;
constexpr int32 LAST_OUT_LEAST_MS = 8000;
constexpr uint32 LAST_GRIP_FROM_MS = 36000;
constexpr uint32 LAST_GRIP_AGAIN_MS = 60000;
constexpr uint32 LAST_GRIP_LEAD_MS = 5500;
constexpr uint32 LAST_GRIP_SPREAD_MS = 19000;
constexpr uint32 LAST_WALK_OUT_MS = 5000;
constexpr float HOLDER_PLACE_PCT = 70.0f;

struct CarrierPlace
{
    float dx;
    float dy;
    bool healer;
};

constexpr CarrierPlace CARRIER_PLACES[] = {{25.0f, -30.0f, true},  {53.75f, 0.0f, true},  {25.0f, -30.0f, true},
                                           {23.75f, 25.0f, false}, {45.5f, -20.5f, false}, {45.0f, 20.0f, false}};
constexpr uint16 CARRIER_SLOTS = static_cast<uint16>(sizeof(CARRIER_PLACES) / sizeof(CARRIER_PLACES[0]));
constexpr uint16 CARRIER_PARK = CARRIER_SLOTS + 1;

bool FreeCasting(Unit const* boss)
{
    return PhaseOf(boss) == IccSindragosaPhaseId::Last && boss->GetHealthPct() < UNCHAINED_FREE_PCT;
}

bool LastPhaseNear(SgState const& st, Unit const* boss)
{
    return st.phase == IccSindragosaPhaseId::Ground && boss->GetHealthPct() <= UNCHAINED_STOP_PCT;
}

bool SpellReady(Player* bot, uint32 spellId)
{
    return bot->HasSpell(spellId) && !bot->GetSpellHistory()->HasCooldown(spellId);
}

uint32 LastPhasePurge(SgBotState const& bs, Player* bot, Unit* boss)
{
    if (bs.purgedLast || PhaseOf(boss) != IccSindragosaPhaseId::Last || FreeCasting(boss) || ColdCast(boss) ||
        !bot->HasAura(SPELL_SG_UNCHAINED_MAGIC) || IsBeaconed(bot) || IsTombed(bot))
        return 0;

    switch (bot->getClass())
    {
        case CLASS_PALADIN:
            return IsHealer(bot) && !bot->HasAura(SPELL_SG_FORBEARANCE) && SpellReady(bot, SPELL_SG_DIVINE_SHIELD)
                       ? SPELL_SG_DIVINE_SHIELD
                       : 0;
        case CLASS_MAGE:
            return !bot->HasAura(SPELL_SG_HYPOTHERMIA) && !bot->HasAura(SPELL_SG_ICE_BLOCK) &&
                           SpellReady(bot, SPELL_SG_ICE_BLOCK)
                       ? SPELL_SG_ICE_BLOCK
                       : 0;
        default:
            return 0;
    }
}

void UpdatePurge(SgBotState& bs, Player* bot, Unit* boss, bool cloak)
{
    bool const blocked = bot->HasAura(SPELL_SG_ICE_BLOCK);
    if (blocked && bs.purge == SPELL_SG_ICE_BLOCK)
        bs.dropBlock = true;
    else if (!blocked)
        bs.dropBlock = false;

    if (bs.dropBlock || (bs.purge == SPELL_SG_DIVINE_SHIELD && bot->HasAura(SPELL_SG_DIVINE_SHIELD)))
        bs.purgedLast = true;

    bs.purge = cloak ? SPELL_SG_CLOAK_OF_SHADOWS : LastPhasePurge(bs, bot, boss);
}

bool FarShadowStands(SgState const& st) { return st.phase == IccSindragosaPhaseId::Last && st.stands.farValid; }
bool InFarShadow(SgState const& st, uint16 slot) { return slot == LAST_RAID_SLOT && FarShadowStands(st); }
bool FarHides(SgState const& st, uint16 slot) { return InFarShadow(st, slot) && !st.stands.farSeen; }

float CrowdReach(SgState const& st, Player* bot)
{
    if (!HealsFromPlace(st, bot))
        return BACKLASH_KEEP;

    return InFarShadow(st, st.unchained.at(bot->GetGUID())) ? FAR_CROWD : CARRIER_CROWD;
}

bool Crowded(SgState const& st, Player* bot)
{
    float const keep = CrowdReach(st, bot);
    return std::any_of(st.nonCarriers.begin(), st.nonCarriers.end(),
                       [&](Position const& pos) { return bot->GetExactDist2d(pos) <= keep; });
}

bool NearCarrier(SgState const& st, Player* bot)
{
    return std::any_of(st.carriers.begin(), st.carriers.end(),
                       [&](auto const& carrier)
                       {
                           return carrier.first != bot->GetGUID() &&
                                  bot->GetExactDist2d(carrier.second) <= CARRIER_CROWD;
                       });
}

bool CarrierSpotOf(SgState const& st, ObjectGuid const& guid, uint16 slot, Position& out)
{
    if (slot == CARRIER_PARK)
    {
        auto const park = st.unchainedParks.find(guid);
        if (park == st.unchainedParks.end())
            return false;

        out = park->second;
        return true;
    }

    if (!slot || slot > st.carrierSpots.spots.size())
        return false;

    out = st.carrierSpots.spots[slot - 1];
    return true;
}

bool HealPlace(SgState const& st, uint16 slot)
{
    return slot == LAST_HEAL_SLOT || slot == LAST_RAID_SLOT || (slot == LAST_SPARE_SLOT && FarShadowStands(st));
}

bool ShutSlot(SgState const& st, uint16 slot, bool healer)
{
    if (st.phase != IccSindragosaPhaseId::Last)
        return false;

    if (slot == LAST_SPARE_SLOT)
        return !healer || !FarShadowStands(st);

    return !healer && (slot == LAST_HEAL_SLOT || InFarShadow(st, slot));
}

bool Relays(SgState const& st, Player* member)
{
    return st.phase == IccSindragosaPhaseId::Last && IsHeroic(member) && IsDutyBot(member) && IsHealer(member);
}

bool ShedDue(SgState const& st, Player* member, Creature* boss)
{
    return st.beaconed.empty() && FindTomb(st, st.newestTomb) && BuffetStacks(member, boss) >= LAST_SHED_STACKS;
}

bool ShedNear(SgState const& st, Player* member, Creature* boss)
{
    int32 const landing = BeaconMs(st, member);
    return ShedDue(st, member, boss) ||
           (landing >= 0 && landing <= LAST_SHED_LEAD_MS && BuffetStacks(member, boss) >= LAST_SHED_STACKS);
}

bool LastGripNear(SgState const& st, Creature* boss, uint32 now)
{
    if (!st.lastMs)
        return false;

    if (ColdCast(boss))
        return true;

    bool const again =
        st.coldEndMs && static_cast<int32>(st.coldEndMs - st.lastMs) > static_cast<int32>(LAST_GRIP_FROM_MS);
    uint32 const due = again ? st.coldEndMs + LAST_GRIP_AGAIN_MS : st.lastMs + LAST_GRIP_FROM_MS;
    int32 const past = static_cast<int32>(now - due);
    return past >= -static_cast<int32>(LAST_GRIP_LEAD_MS) && past <= static_cast<int32>(LAST_GRIP_SPREAD_MS);
}

bool CastsFreely(SgState const& st, Player* member, Creature* boss, uint32 now)
{
    return FreeCasting(boss) && !(IsHeroic(member) && LastGripNear(st, boss, now));
}

bool RelayStops(SgState const& st, Player* member, Creature* boss, uint32 now)
{
    return !HealsFromPlace(st, member) || IsBeaconed(member) || LastGripNear(st, boss, now) ||
           (!FarHides(st, st.unchained.at(member->GetGUID())) && ShedNear(st, member, boss));
}

std::vector<Position> LastTombSpots(SgState const& st)
{
    SgStands const& stands = st.stands;
    return {HideFrom(st.anchor, stands.tomb, MELEE_HIDE), HideFrom(st.anchor, stands.tomb, RANGED_HIDE),
            HideFrom(st.anchor, stands.tomb, HOLDER_HEALER_HIDE), HolderHealerStand(st)};
}

std::vector<Position> UnchainedRaidSpots(SgState const& st)
{
    if (st.phase == IccSindragosaPhaseId::Air)
        return {ICC_SG_STAGE};

    bool const last = st.phase == IccSindragosaPhaseId::Last;
    std::vector<Position> spots = {st.stands.tank, last ? st.stands.lastMelee : st.stands.melee, st.stands.flank,
                                   RangedStand(st), HealerStand(st)};
    if (last)
    {
        if (st.stands.cleaveValid)
            spots.push_back(st.stands.lastCleave);

        std::vector<Position> const hides = LastTombSpots(st);
        spots.push_back(st.stands.tomb);
        spots.insert(spots.end(), hides.begin(), hides.end());
    }

    return spots;
}

bool ShiftOff(std::vector<Position> const& raid, Position const& base, Position& out)
{
    out = base;
    for (uint8 step = 0; step <= CARRIER_SHIFT_TRIES; ++step)
    {
        Position const& closest =
            *std::min_element(raid.begin(), raid.end(), [&](Position const& a, Position const& b)
                              { return out.GetExactDist2d(a) < out.GetExactDist2d(b); });
        if (closest.GetExactDist2d(out) >= BACKLASH_KEEP - CARRIER_KEEP_SLACK)
            return true;

        Position const pushed = PolarSpot(closest, {BearingDeg(closest, out), BACKLASH_KEEP});
        if (pushed.GetExactDist2d(base) > CARRIER_SHIFT_MAX)
            return false;

        out = Position(pushed.GetPositionX(), pushed.GetPositionY(), CARRIER_PLACE_Z);
    }

    return false;
}

bool LastHealSpot(SgState const& st, Player* bot, std::vector<Position> const& raid, Position& out)
{
    for (Polar const& polar : LAST_HEAL_SPOTS)
    {
        Position const wanted = PolarSpot(st.stands.anchor, polar);
        if (std::all_of(raid.begin(), raid.end(),
                        [&](Position const& pos) { return pos.GetExactDist2d(wanted) >= BACKLASH_KEEP; }) &&
            FloorSpotFrom(bot, st.stands.tank, wanted, FLOOR_LEVEL_SLACK, out))
            return true;
    }

    return false;
}

uint16 PlaceOf(SgState const& st, uint16 slot)
{
    if (!FarShadowStands(st))
        return slot;

    return slot == LAST_SPARE_SLOT ? LAST_RAID_SLOT : slot == LAST_MOVED_SLOT ? LAST_DPS_SLOT : slot;
}

void UpdateCarrierSpots(SgState& st, Player* bot, std::vector<Position> const& raid)
{
    CarrierSpots& spots = st.carrierSpots;
    if (spots.valid && spots.phase == st.phase && spots.anchor.GetExactDist2d(st.stands.anchor) < 0.1f &&
        spots.ground.GetExactDist2d(st.stands.ground) < 0.1f)
        return;

    spots = CarrierSpots();
    spots.valid = true;
    spots.phase = st.phase;
    spots.anchor = st.stands.anchor;
    spots.ground = st.stands.ground;
    std::vector<Position> taken = raid;
    if (FarShadowStands(st))
        taken.push_back(st.stands.farShadow);

    for (uint16 slot = 1; slot <= CARRIER_SLOTS; ++slot)
    {
        if (InFarShadow(st, slot))
        {
            spots.spots.push_back(st.stands.farShadow);
            spots.fouled.push_back(false);
            continue;
        }

        CarrierPlace const& place = CARRIER_PLACES[PlaceOf(st, slot) - 1];
        Position const base(ICC_SG_LAND.GetPositionX() + place.dx, ICC_SG_LAND.GetPositionY() + place.dy,
                            CARRIER_PLACE_Z);
        Position spot;
        bool const lastHeal = st.phase == IccSindragosaPhaseId::Last && slot == LAST_HEAL_SLOT;
        bool const clear = lastHeal ? LastHealSpot(st, bot, taken, spot)
                                    : ShiftOff(taken, base, spot) &&
                                          (spot.GetExactDist2d(base) < 0.1f ||
                                           FloorSpotFrom(bot, base, spot, FLOOR_LEVEL_SLACK, spot));
        spots.spots.push_back(clear ? spot : base);
        spots.fouled.push_back(!clear);
        if (clear && slot == LAST_SPARE_SLOT && FarShadowStands(st))
            taken.push_back(spot);
    }
}

bool SuitsCarrier(SgState const& st, uint16 slot, bool healer)
{
    return CARRIER_PLACES[slot - 1].healer == healer &&
           (healer || st.carrierSpots.spots[slot - 1].GetExactDist2d(st.anchor) <= UNCHAINED_CAST_REACH);
}

bool KeepsSlot(SgState const& st, ObjectGuid const& guid, uint16 slot, bool healer)
{
    if (slot == CARRIER_PARK || (st.phase == IccSindragosaPhaseId::Ground &&
                                 (st.carrierSpots.fouled[slot - 1] || !SuitsCarrier(st, slot, healer))))
        return false;

    return std::none_of(st.unchained.begin(), st.unchained.end(),
                        [&](auto const& entry) { return entry.first != guid && entry.second == slot; });
}

int PickCarrierSlot(SgState const& st, bool healer)
{
    std::unordered_set<uint16> taken;
    for (auto const& entry : st.unchained)
        taken.insert(entry.second);

    bool const ground = st.phase == IccSindragosaPhaseId::Ground;
    std::vector<std::pair<uint8, uint16>> ranked;
    for (uint16 slot = 1; slot <= CARRIER_SLOTS; ++slot)
    {
        if (taken.count(slot) || ShutSlot(st, slot, healer))
            continue;

        bool const reaches =
            healer || st.carrierSpots.spots[slot - 1].GetExactDist2d(st.anchor) <= UNCHAINED_CAST_REACH;
        uint8 const pass = static_cast<uint8>((ground && st.carrierSpots.fouled[slot - 1] ? 4 : 0) +
                                              (CARRIER_PLACES[slot - 1].healer == healer ? 0 : 2) + (reaches ? 0 : 1));
        ranked.emplace_back(pass, slot);
    }

    return ranked.empty() ? -1 : std::min_element(ranked.begin(), ranked.end())->second;
}

std::vector<Position> MembersBeside(SgState const& st, Player* carrier, std::vector<Player*> const& members)
{
    std::vector<Position> beside;
    for (Player* member : members)
    {
        if (member == carrier)
            continue;

        auto const itr = st.unchained.find(member->GetGUID());
        Position at = member->GetPosition();
        if (itr != st.unchained.end())
            CarrierSpotOf(st, itr->first, itr->second, at);

        beside.push_back(at);
    }

    return beside;
}

uint32 BacklashVictims(std::vector<Position> const& beside, std::vector<Position> const& raid, Position const& at)
{
    auto const caught = [&](Position const& pos)
    { return pos.GetExactDist2d(at) < BACKLASH_KEEP - CARRIER_KEEP_SLACK; };

    return static_cast<uint32>(std::count_if(beside.begin(), beside.end(), caught)) +
           (std::any_of(raid.begin(), raid.end(), caught) ? 1 : 0);
}

uint16 PickUnstableSlot(SgState const& st, Player* member, bool healer, std::vector<Position> const& raid,
                        std::vector<Player*> const& members)
{
    std::vector<Position> const beside = MembersBeside(st, member, members);
    ObjectGuid const guid = member->GetGUID();
    Position const here = member->GetPosition();
    Aura const* instability = member->GetAura(SPELL_SG_INSTABILITY);
    int32 const left = instability ? std::max(instability->GetDuration() - INSTABILITY_REACT_MS, 0) : 0;
    float const run = static_cast<float>(left) / 1000.0f * member->GetSpeed(MOVE_RUN);

    uint16 pick = CARRIER_PARK;
    std::tuple<uint32, uint8, float> best(BacklashVictims(beside, raid, here), 0, CARRIER_PARK_BIAS);
    for (uint16 slot = 1; slot <= CARRIER_SLOTS; ++slot)
    {
        Position place;
        if (ShutSlot(st, slot, healer) || !CarrierSpotOf(st, guid, slot, place))
            continue;

        float const off = here.GetExactDist2d(place);
        Position const drop = off <= run ? place : PolarSpot(here, {BearingDeg(here, place), run});
        uint8 const strays = st.phase == IccSindragosaPhaseId::Ground && !SuitsCarrier(st, slot, healer) ? 1 : 0;
        std::tuple<uint32, uint8, float> const key(BacklashVictims(beside, raid, drop), strays, off);
        if (key < best)
        {
            best = key;
            pick = slot;
        }
    }

    return pick;
}

void UpdateUnchainedCast(SgState& st, std::vector<Player*> const& members, uint32 now)
{
    for (Player* member : members)
        if (Aura const* magic = member->GetAura(SPELL_SG_UNCHAINED_MAGIC))
        {
            uint32 const castMs = now - static_cast<uint32>(std::max(magic->GetMaxDuration() - magic->GetDuration(), 0));
            if (!st.unchainedCastMs || static_cast<int32>(castMs - st.unchainedCastMs) > 0)
                st.unchainedCastMs = castMs;
        }
}

bool NextUnchainedDue(SgState const& st, uint32 now)
{
    uint32 const since = st.unchainedCastMs ? getMSTimeDiff(st.unchainedCastMs, now) : 0;
    return since >= NEXT_CAST_FROM_MS && since <= NEXT_CAST_LATEST_MS;
}

bool KeepsHealPlace(SgState& st, Player* member, uint16 slot, Creature* boss, uint32 now)
{
    if (!HealPlace(st, slot) || st.carrierSpots.fouled[slot - 1] || IsBeaconed(member))
        return false;

    if (FarHides(st, slot) || !ShedDue(st, member, boss))
        return slot != LAST_HEAL_SLOT || CastsFreely(st, member, boss, now) || !RelayStops(st, member, boss, now);

    st.shedding.insert(member->GetGUID());
    return false;
}

bool HeldByOther(SgState const& st, ObjectGuid const& guid, uint16 slot)
{
    return std::any_of(st.unchained.begin(), st.unchained.end(),
                       [&](auto const& entry) { return entry.first != guid && entry.second == slot; });
}

uint16 PickHealPlace(SgState const& st, ObjectGuid const& guid, bool sheds, bool hurt)
{
    std::array<uint16, 3> slots = {LAST_HEAL_SLOT, LAST_RAID_SLOT, LAST_SPARE_SLOT};
    if (hurt)
        std::rotate(slots.begin(), slots.begin() + 1, slots.end());

    for (uint16 slot : slots)
        if (HealPlace(st, slot) && (FarHides(st, slot) || (!sheds && !st.carrierSpots.fouled[slot - 1])) &&
            !HeldByOther(st, guid, slot))
            return slot;

    return 0;
}

void RelayHealers(SgState& st, std::vector<Player*> healers, Creature* boss, uint32 now)
{
    bool const tomb = FindTomb(st, st.newestTomb) != nullptr;
    std::unordered_set<ObjectGuid> shedding;
    for (Player* member : healers)
        if (tomb && st.shedding.count(member->GetGUID()) && BuffetStacks(member, boss))
            shedding.insert(member->GetGUID());

    st.shedding = shedding;
    std::sort(healers.begin(), healers.end(),
              [&](Player* a, Player* b)
              {
                  return std::make_pair(BuffetStacks(a, boss), a->GetGUID()) <
                         std::make_pair(BuffetStacks(b, boss), b->GetGUID());
              });
    bool const cold = LastGripNear(st, boss, now) || LastGripNear(st, boss, now + LAST_WALK_OUT_MS);
    for (Player* member : healers)
    {
        Aura const* magic = member->GetAura(SPELL_SG_UNCHAINED_MAGIC);
        bool const stacked = BuffetStacks(member, boss) >= LAST_SHED_STACKS && (tomb || !st.beaconed.empty());
        if (!magic || magic->GetDuration() < LAST_OUT_LEAST_MS || member->HasAura(SPELL_SG_INSTABILITY) ||
            IsBeaconed(member) || cold)
            continue;

        ObjectGuid const guid = member->GetGUID();
        auto const held = st.unchained.find(guid);
        bool const placed = held != st.unchained.end();
        bool const sheds = stacked || shedding.count(guid);
        if (placed && (sheds || !HeldByOther(st, guid, held->second)))
            continue;

        uint16 slot = PickHealPlace(st, guid, sheds, member->GetHealthPct() < HOLDER_PLACE_PCT);
        if (!slot && !placed && (sheds ? FarHides(st, LAST_RAID_SLOT) : FarShadowStands(st)))
            slot = LAST_RAID_SLOT;

        if (slot)
            st.unchained[guid] = slot;
    }
}

uint32 MostInstability(SgState const& st, Player* member, bool last)
{
    if (!last)
        return UNCHAINED_HOLD_STACKS;

    if (!IsHealer(member))
        return UNCHAINED_LAST_STACKS;

    return IsHeroic(member) && NearCarrier(st, member) ? UNCHAINED_LAST_SHARED_STACKS : UNCHAINED_LAST_HEALER_STACKS;
}

bool AtMostInstability(SgState const& st, Player* member, bool last)
{
    Aura const* instability = member->GetAura(SPELL_SG_INSTABILITY);
    return instability && member->HasAura(SPELL_SG_UNCHAINED_MAGIC) &&
           instability->GetStackAmount() >= MostInstability(st, member, last);
}
}

void AssignUnchained(SgState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    st.nonCarriers.clear();
    st.carriers.clear();
    st.unstable.clear();
    for (Player* member : members)
        if (!CarriesUnchained(member))
            st.nonCarriers.push_back(member->GetPosition());
        else if (member->IsAlive() && !IsTombed(member))
            st.carriers.emplace_back(member->GetGUID(), member->GetPosition());

    if (!IsHeroic(bot))
    {
        st.unchained.clear();
        st.unchainedNear.clear();
        st.unchainedParks.clear();
        st.shedding.clear();
        return;
    }

    for (Player* member : members)
        if (member->IsAlive() && !IsTombed(member) && member->HasAura(SPELL_SG_INSTABILITY))
            st.unstable.push_back(member->GetGUID());

    UpdateUnchainedCast(st, members, now);
    bool const nextDue = NextUnchainedDue(st, now);
    std::vector<Player*> healers;
    std::vector<Player*> others;
    std::unordered_set<ObjectGuid> roster;
    std::unordered_set<ObjectGuid> unstable;
    std::unordered_set<ObjectGuid> waiting;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || IsTombed(member))
            continue;

        if (!CarriesUnchained(member))
        {
            if (nextDue && member->IsAlive())
                waiting.insert(member->GetGUID());

            continue;
        }

        roster.insert(member->GetGUID());
        if (member->HasAura(SPELL_SG_INSTABILITY))
            unstable.insert(member->GetGUID());

        if (IsHealer(member))
            healers.push_back(member);
        else
            others.push_back(member);
    }

    bool const air = st.phase == IccSindragosaPhaseId::Air;
    bool const last = st.phase == IccSindragosaPhaseId::Last;
    bool const dealersStay = last && boss->GetHealthPct() >= UNCHAINED_OUT_PCT;
    std::vector<Position> const raid = UnchainedRaidSpots(st);
    UpdateCarrierSpots(st, bot, raid);

    std::unordered_set<ObjectGuid> healing;
    for (Player* member : healers)
        healing.insert(member->GetGUID());

    std::unordered_map<ObjectGuid, Player*> relaying;
    for (Player* member : members)
        if (Relays(st, member))
            relaying[member->GetGUID()] = member;

    for (auto itr = st.unchained.begin(); itr != st.unchained.end();)
    {
        ObjectGuid const guid = itr->first;
        auto const relay = relaying.find(guid);
        bool const shaky = unstable.count(guid) != 0;
        bool const settled = !shaky && st.unchainedNear.erase(guid) != 0;
        bool const idle = relay == relaying.end() && (dealersStay || ShutSlot(st, itr->second, false));
        bool const waits =
            !air && !idle && relay == relaying.end() && itr->second != CARRIER_PARK && waiting.count(guid) != 0;
        bool const keeps = relay != relaying.end()
                               ? !shaky && KeepsHealPlace(st, relay->second, itr->second, boss, now)
                               : !idle && (!settled || KeepsSlot(st, guid, itr->second, healing.count(guid) != 0));
        bool const carries = !air && roster.count(guid) && keeps;
        if (shaky || waits || carries)
        {
            ++itr;
            continue;
        }

        st.unchainedParks.erase(guid);
        itr = st.unchained.erase(itr);
    }

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(others.begin(), others.end(), IccGuidLess());
    auto const steer = [&](Player* member, bool healer)
    {
        ObjectGuid const guid = member->GetGUID();
        if (!unstable.count(guid) || HealsFromPlace(st, member) || !st.unchainedNear.insert(guid).second)
            return;

        uint16 const slot = PickUnstableSlot(st, member, healer, raid, members);
        st.unchained[guid] = slot;
        if (slot == CARRIER_PARK)
            st.unchainedParks[guid] = member->GetPosition();
    };

    for (Player* member : healers)
        steer(member, true);

    for (Player* member : others)
        steer(member, false);

    if (air)
        return;

    auto const assign = [&](Player* member, bool healer)
    {
        if (st.unchained.count(member->GetGUID()))
            return;

        int const slot = PickCarrierSlot(st, healer);
        if (slot > 0)
            st.unchained[member->GetGUID()] = static_cast<uint16>(slot);
    };

    if (last)
        RelayHealers(st, healers, boss, now);
    else
        for (Player* member : healers)
            assign(member, true);

    if (dealersStay)
        return;

    for (Player* member : others)
        assign(member, false);
}

void CutStoppedCasts(SgState const& st, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    if (!boss->IsInCombat())
        return;

    bool const last = PhaseOf(boss) == IccSindragosaPhaseId::Last;
    bool const air = st.phase == IccSindragosaPhaseId::Air;
    for (Player* member : members)
    {
        SgBotState const* bs = BotOf(st, member);
        bool const waits = bs && bs->unchainedWait;
        bool const latched = (bs && bs->unchainedLatch) || AtMostInstability(st, member, last);
        bool const silent = Relays(st, member) ? latched || RelayStops(st, member, boss, now) : last;
        bool const stops = IsHeroic(member)
                               ? silent || st.gripStop || air || waits || LastPhaseNear(st, boss) || Crowded(st, member)
                               : last && latched;
        if (!IsDutyBot(member) || !member->HasAura(SPELL_SG_UNCHAINED_MAGIC) || !stops ||
            CastsFreely(st, member, boss, now))
            continue;

        Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        PlayerbotAI* ai = GET_PLAYERBOT_AI(member);
        if (ai && spell && spell->getState() == SPELL_STATE_PREPARING)
            ai->RequestSpellInterrupt();
    }
}

void UpdateHolds(SgState& st, SgBotState& bs, Player* bot, Creature* boss, uint32 now)
{
    bool const live = boss->IsInCombat();
    bool const last = PhaseOf(boss) == IccSindragosaPhaseId::Last;
    bool const heroic = IsHeroic(bot);
    bool const carrier = bot->HasAura(SPELL_SG_UNCHAINED_MAGIC);
    Aura const* instability = bot->GetAura(SPELL_SG_INSTABILITY);
    if (!instability)
        bs.unchainedLatch = false;
    else if (AtMostInstability(st, bot, last))
        bs.unchainedLatch = true;

    bool const crowded = heroic && (carrier || instability) && Crowded(st, bot);
    bool const relays = Relays(st, bot);
    bool const stop = heroic && ((last && !relays) || st.gripStop || st.phase == IccSindragosaPhaseId::Air ||
                                 LastPhaseNear(st, boss) || (relays && carrier && RelayStops(st, bot, boss, now)));
    bs.unchainedHeld = live && !CastsFreely(st, bot, boss, now) &&
                       (bs.unchainedLatch || crowded || bs.unchainedWait || (stop && (carrier || instability)));

    uint32 stopAt = CHILLED_STOP_STACKS;
    if (st.phase == IccSindragosaPhaseId::Last)
        stopAt = CHILLED_STOP_LAST;
    else if (st.phase == IccSindragosaPhaseId::Ground && boss->GetHealthPct() <= CHILLED_RESET_PCT)
        stopAt = CHILLED_STOP_RESET;

    uint32 const chill = bot->GetAuraCount(SPELL_SG_CHILLED_TO_THE_BONE);
    bool const holder = st.holder == bot->GetGUID();
    bool const cloak = live && !holder && bot->getClass() == CLASS_ROGUE && chill >= stopAt &&
                       chill < stopAt + CLOAK_SLACK_STACKS && SpellReady(bot, SPELL_SG_CLOAK_OF_SHADOWS);
    if (!chill || holder || cloak)
        bs.chilled = false;
    else if (chill >= stopAt)
        bs.chilled = true;

    bs.chilled = bs.chilled && live;
    UpdatePurge(bs, bot, boss, cloak);
}

void UpdateUnchainedSpot(SgState& st, SgBotState& bs, Player* bot)
{
    auto const itr = st.unchained.find(bot->GetGUID());
    bs.unchainedValid = itr != st.unchained.end() && !IsTombed(bot) &&
                        CarrierSpotOf(st, bot->GetGUID(), itr->second, bs.unchainedSpot);
    bs.unchainedFor = bs.unchainedValid ? itr->second : 0;
}

bool HealsFromPlace(SgState const& st, Player* bot)
{
    auto const itr = st.unchained.find(bot->GetGUID());
    return Relays(st, bot) && CarriesUnchained(bot) && itr != st.unchained.end() && HealPlace(st, itr->second);
}

HealDuty HealPlaceDuty(SgState const& st, Player* bot)
{
    if (!HealsFromPlace(st, bot))
        return HealDuty::None;

    return st.unchained.at(bot->GetGUID()) == LAST_HEAL_SLOT ? HealDuty::Tanks : HealDuty::Raid;
}

float HealthPctAfterBacklash(Player* member, uint32 moreStacks)
{
    float const health = member->GetHealthPct();
    uint32 const stacks = member->GetAuraCount(SPELL_SG_INSTABILITY) + moreStacks;
    SpellInfo const* info = stacks ? sSpellMgr->GetSpellInfo(SPELL_SG_INSTABILITY) : nullptr;
    if (!info)
        return health;

    float const hit =
        static_cast<float>(info->Effects[EFFECT_0].CalcValue()) * static_cast<float>(stacks) *
        member->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, SPELL_SCHOOL_MASK_ARCANE);
    return health - 100.0f * hit / static_cast<float>(std::max<uint32>(member->GetMaxHealth(), 1));
}

std::string CarrierSlotName(uint16 slot) { return slot == CARRIER_PARK ? "park" : std::to_string(slot); }

void NoteUnchained(SgState const& st, SgBotState const& bs, Player* bot)
{
    if (!RaidObs::Active())
        return;

    if (!CarriesUnchained(bot))
    {
        NoteDerived(bot, "sg.unchained",
                    bs.unchainedValid ? "stay " + CarrierSlotName(bs.unchainedFor) : std::string("none"));
        return;
    }

    std::string value = "carrier";
    if (st.unchained.count(bot->GetGUID()) && bs.unchainedValid)
        value = "spot " + (InFarShadow(st, bs.unchainedFor) ? "far" : CarrierSlotName(bs.unchainedFor));

    if (bs.unchainedWait)
        value += " wait";

    if (bs.unchainedHeld)
        value += " hold";

    NoteDerived(bot, "sg.unchained", value);
}

std::vector<Position> BacklashHazards(SgState const& st, Player* bot)
{
    std::vector<Position> hazards;
    for (ObjectGuid const& guid : st.unstable)
        if (guid != bot->GetGUID())
            if (Player* member = PlayerOf(bot, guid))
                hazards.push_back(member->GetPosition());

    return hazards;
}

bool IsSgUnchainedHeld(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->unchainedHeld;
}

bool IsSgWrathHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PALADIN || !IsHealer(bot))
        return false;

    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    SgBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    return bs && !bs->purgedLast && boss->GetHealthPct() <= LAST_PHASE_SAVE_PCT && !FreeCasting(boss) &&
           SpellReady(bot, SPELL_SG_DIVINE_SHIELD);
}

bool IsSgCarrierSparing(PlayerbotAI* botAI, bool totem)
{
    Player* bot = botAI->GetBot();
    if (!IsHealer(bot))
        return false;

    SgState const* st = LiveStateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    bool const walks = bs && bs->walk != WalkKind::None && !bs->walkParked;
    return st && (CarriesUnchained(bot) || (totem && walks));
}

uint32 GetSgPurge(PlayerbotAI* botAI, bool& drop)
{
    SgState const* st = LiveStateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    drop = bs && bs->dropBlock;
    if (!bs)
        return 0;

    return drop ? SPELL_SG_ICE_BLOCK : bs->purge;
}
}
