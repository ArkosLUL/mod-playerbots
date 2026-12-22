/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaUnchained.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <tuple>
#include <unordered_set>
#include <vector>

#include "ICCSharedHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr uint32 UNCHAINED_HOLD_STACKS = 3;
constexpr uint32 UNCHAINED_LAST_STACKS = 2;
constexpr float UNCHAINED_FREE_PCT = 8.0f;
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

struct CarrierPlace
{
    float dx;
    float dy;
    bool healer;
};

constexpr CarrierPlace CARRIER_PLACES[] = {{25.0f, -30.0f, true},  {53.75f, 0.0f, true},  {25.0f, -30.0f, true},
                                           {23.75f, 25.0f, false}, {45.5f, -20.5f, false}, {45.0f, 20.0f, false}};
constexpr uint16 CARRIER_SLOTS = static_cast<uint16>(sizeof(CARRIER_PLACES) / sizeof(CARRIER_PLACES[0]));

bool FreeCasting(Unit const* boss)
{
    return PhaseOf(boss) == IccSindragosaPhaseId::Last && boss->GetHealthPct() < UNCHAINED_FREE_PCT;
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

bool Crowded(SgState const& st, Player* bot)
{
    return std::any_of(st.nonCarriers.begin(), st.nonCarriers.end(),
                       [&](Position const& pos) { return bot->GetExactDist2d(pos) <= BACKLASH_KEEP; });
}

bool CarrierPlaceOf(uint16 slot, Position& out)
{
    if (!slot || slot > CARRIER_SLOTS)
        return false;

    CarrierPlace const& place = CARRIER_PLACES[slot - 1];
    out = Position(ICC_SG_LAND.GetPositionX() + place.dx, ICC_SG_LAND.GetPositionY() + place.dy, CARRIER_PLACE_Z);
    return true;
}

std::vector<Position> LastTombSpots(SgState const& st)
{
    SgStands const& stands = st.stands;
    return {HideFrom(st.anchor, stands.tomb, MELEE_HIDE), HideFrom(st.anchor, stands.tomb, RANGED_HIDE),
            HideFrom(st.anchor, stands.tomb, HOLDER_HEALER_HIDE), stands.holderHealer};
}

std::vector<Position> UnchainedRaidSpots(SgState const& st)
{
    std::vector<Position> spots = {st.stands.tank, PolarSpot(st.anchor, COLD_HOLDER), st.stands.melee,
                                   st.stands.ranged, st.stands.healer,
                                   PolarSpot(st.anchor, {STAND_MELEE.deg, COLD_STEP})};
    if (st.phase == IccSindragosaPhaseId::Ground || st.phase == IccSindragosaPhaseId::Last)
        spots.push_back(st.stands.flank);

    if (st.phase == IccSindragosaPhaseId::Last)
    {
        std::vector<Position> const hides = LastTombSpots(st);
        spots.push_back(st.stands.tomb);
        spots.insert(spots.end(), hides.begin(), hides.end());
    }

    return spots;
}

int PickCarrierSlot(SgState const& st, std::vector<Position> const& raid, bool healer, Position const* unstableAt)
{
    std::unordered_set<uint16> taken;
    for (auto const& entry : st.unchained)
        taken.insert(entry.second);

    bool const last = st.phase == IccSindragosaPhaseId::Last;
    std::vector<Position> walkedPast;
    std::vector<Position> keepOff;
    if (unstableAt)
    {
        walkedPast = raid;
        walkedPast.insert(walkedPast.end(), st.nonCarriers.begin(), st.nonCarriers.end());
        if (last)
            keepOff = LastTombSpots(st);
    }

    std::vector<std::tuple<uint8, float, uint16>> ranked;
    for (uint16 slot = 1; slot <= CARRIER_SLOTS; ++slot)
    {
        Position place;
        bool const shared = taken.count(slot) != 0;
        if ((shared && !(unstableAt && last)) || !CarrierPlaceOf(slot, place))
            continue;

        if (unstableAt)
        {
            if (std::any_of(keepOff.begin(), keepOff.end(),
                            [&](Position const& spot) { return place.GetExactDist2d(spot) < BACKLASH_KEEP; }))
                continue;

            uint8 const crosses = SegmentClear(walkedPast, *unstableAt, place, BACKLASH_KEEP) ? 0 : 1;
            ranked.emplace_back(static_cast<uint8>((shared ? 2 : 0) + crosses), place.GetExactDist2d(*unstableAt), slot);
            continue;
        }

        uint8 const pass = CARRIER_PLACES[slot - 1].healer == healer ? 0 : 1;
        bool const reaches = healer || place.GetExactDist2d(st.anchor) <= UNCHAINED_CAST_REACH;
        ranked.emplace_back(pass, static_cast<float>((reaches ? 0 : CARRIER_SLOTS) + slot), slot);
    }

    std::sort(ranked.begin(), ranked.end());
    return ranked.empty() ? -1 : std::get<2>(ranked.front());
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
}

void AssignUnchained(SgState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    st.nonCarriers.clear();
    st.unstable.clear();
    for (Player* member : members)
        if (!CarriesUnchained(member))
            st.nonCarriers.push_back(member->GetPosition());

    if (!IsHeroic(bot))
    {
        st.unchained.clear();
        st.unchainedNear.clear();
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
    std::vector<Position> const raid = UnchainedRaidSpots(st);
    for (auto itr = st.unchained.begin(); itr != st.unchained.end();)
    {
        ObjectGuid const guid = itr->first;
        bool const steady = (unstable.count(guid) != 0) == (st.unchainedNear.count(guid) != 0);
        bool const waits = !air && waiting.count(guid) != 0;
        bool const keep = waits || (air ? unstable.count(guid) != 0 : roster.count(guid) && steady);
        if (!keep || waits)
            st.unchainedNear.erase(guid);

        itr = keep ? std::next(itr) : st.unchained.erase(itr);
    }

    if (air)
        return;

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(others.begin(), others.end(), IccGuidLess());
    auto const assign = [&](Player* member, bool healer)
    {
        if (st.unchained.count(member->GetGUID()))
            return;

        Position const here = member->GetPosition();
        bool const shaky = unstable.count(member->GetGUID()) != 0;
        int const slot = PickCarrierSlot(st, raid, healer, shaky ? &here : nullptr);
        if (slot < 0)
            return;

        st.unchained[member->GetGUID()] = static_cast<uint16>(slot);
        if (shaky)
            st.unchainedNear.insert(member->GetGUID());
    };

    for (Player* member : healers)
        assign(member, true);

    for (Player* member : others)
        assign(member, false);
}

void CutStoppedCasts(SgState const& st, std::vector<Player*> const& members, Creature* boss)
{
    if (!boss->IsInCombat() || FreeCasting(boss))
        return;

    bool const last = PhaseOf(boss) == IccSindragosaPhaseId::Last;
    bool const air = st.phase == IccSindragosaPhaseId::Air;
    for (Player* member : members)
    {
        SgBotState const* bs = BotOf(st, member);
        bool const waits = bs && bs->unchainedWait;
        bool const latched = bs && bs->unchainedLatch;
        bool const stops = IsHeroic(member) ? last || st.gripStop || air || waits || Crowded(st, member)
                                            : last && latched;
        if (!IsDutyBot(member) || !member->HasAura(SPELL_SG_UNCHAINED_MAGIC) || !stops)
            continue;

        Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        PlayerbotAI* ai = GET_PLAYERBOT_AI(member);
        if (ai && spell && spell->getState() == SPELL_STATE_PREPARING)
            ai->RequestSpellInterrupt();
    }
}

void UpdateHolds(SgState& st, SgBotState& bs, Player* bot, Creature* boss)
{
    bool const live = boss->IsInCombat();
    bool const last = PhaseOf(boss) == IccSindragosaPhaseId::Last;
    bool const heroic = IsHeroic(bot);
    bool const carrier = bot->HasAura(SPELL_SG_UNCHAINED_MAGIC);
    Aura const* instability = bot->GetAura(SPELL_SG_INSTABILITY);
    if (!instability)
        bs.unchainedLatch = false;
    else if (carrier && instability->GetStackAmount() >= (last ? UNCHAINED_LAST_STACKS : UNCHAINED_HOLD_STACKS))
        bs.unchainedLatch = true;

    bool const crowded = heroic && (carrier || instability) && Crowded(st, bot);
    bool const stop = heroic && (last || st.gripStop || st.phase == IccSindragosaPhaseId::Air);
    bs.unchainedHeld = live && !FreeCasting(boss) &&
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
    bs.unchainedValid = itr != st.unchained.end() && !IsTombed(bot) && CarrierPlaceOf(itr->second, bs.unchainedSpot);
    bs.unchainedFor = bs.unchainedValid ? itr->second : 0;
}

void NoteUnchained(SgState const& st, SgBotState const& bs, Player* bot)
{
    if (!RaidObs::Active())
        return;

    if (!CarriesUnchained(bot))
    {
        NoteDerived(bot, "sg.unchained",
                    bs.unchainedValid ? "stay " + std::to_string(bs.unchainedFor) : std::string("none"));
        return;
    }

    std::string value = st.unchained.count(bot->GetGUID()) && bs.unchainedValid
                            ? "spot " + std::to_string(bs.unchainedFor)
                            : std::string("carrier");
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
