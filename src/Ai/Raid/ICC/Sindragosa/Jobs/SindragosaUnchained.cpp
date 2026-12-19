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

namespace IccSindragosa
{
namespace
{
constexpr uint32 UNCHAINED_HOLD_STACKS = 3;
constexpr uint32 UNCHAINED_LAST_STACKS = 2;
constexpr float UNCHAINED_FREE_PCT = 8.0f;
constexpr float UNCHAINED_RAID_KEEP = 24.0f;
constexpr float UNCHAINED_CARRIER_APART = 25.0f;
constexpr float UNCHAINED_HER_KEEP = 28.0f;
constexpr float UNCHAINED_CAST_REACH = 46.0f;
constexpr float BREATH_REACH = 62.0f;
constexpr float BREATH_KEEP_DEG = 22.0f;
constexpr float SIGHT_EYE = 2.0f;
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

constexpr int UNCHAINED_GRID_I0 = -13;
constexpr int UNCHAINED_GRID_J0 = -11;
constexpr int UNCHAINED_GRID_COLS = 25;
constexpr float UNCHAINED_GRID_STEP = 5.0f;
constexpr float UNCHAINED_GRID_Z = 203.38f;
constexpr uint32 UNCHAINED_GRID[] = {
    0x01F80FC, 0x01FFFFC, 0x01FFFFC, 0x03FFFFE, 0x07FFFFF, 0x0FFFFFF, 0x1FFFFFF, 0x1FFFFFF, 0x1FFFFFF,
    0x0FFFFFF, 0x07FFFFF, 0x07FFFFF, 0x1FFFFFF, 0x1FFFFFF, 0x0FFFFFF, 0x07FFFFF, 0x003FFE0, 0x001FFC0,
    0x001FFE0, 0x001FFE0, 0x001FFE0, 0x001FFC0, 0x000FF80, 0x0007F00, 0x0001C00};
constexpr int UNCHAINED_GRID_ROWS = static_cast<int>(sizeof(UNCHAINED_GRID) / sizeof(UNCHAINED_GRID[0]));
constexpr uint8 HOLDER_SIGHT_TRIES = 8;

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

bool StaticSight(Player* bot, Position const& from, Position const& to)
{
    return bot->GetMap()->isInLineOfSight(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ() + SIGHT_EYE,
                                          to.GetPositionX(), to.GetPositionY(), to.GetPositionZ() + SIGHT_EYE,
                                          bot->GetPhaseMask(), LINEOFSIGHT_CHECK_VMAP,
                                          VMAP::ModelIgnoreFlags::Nothing);
}

bool UnchainedNode(uint16 index, Position& out)
{
    int const row = index / UNCHAINED_GRID_COLS;
    int const col = index % UNCHAINED_GRID_COLS;
    if (row >= UNCHAINED_GRID_ROWS || !((UNCHAINED_GRID[row] >> col) & 1u))
        return false;

    out = Position(ICC_SG_LAND.GetPositionX() + static_cast<float>(row + UNCHAINED_GRID_I0) * UNCHAINED_GRID_STEP,
                   ICC_SG_LAND.GetPositionY() + static_cast<float>(col + UNCHAINED_GRID_J0) * UNCHAINED_GRID_STEP,
                   UNCHAINED_GRID_Z);
    return true;
}

std::vector<Position> UnchainedRaidSpots(SgState const& st)
{
    std::vector<Position> spots = {st.stands.tank, PolarSpot(st.anchor, COLD_HOLDER), st.stands.melee,
                                   st.stands.ranged};
    for (Polar const& escape : COLD_ESCAPES)
        spots.push_back(PolarSpot(st.anchor, escape));

    if (st.phase == IccSindragosaPhaseId::Ground || st.phase == IccSindragosaPhaseId::Last)
        spots.push_back(st.stands.flank);

    if (st.phase == IccSindragosaPhaseId::Last)
        for (Position const& tomb : st.stands.tombs)
        {
            float const dx = tomb.GetPositionX() - st.anchor.GetPositionX();
            float const dy = tomb.GetPositionY() - st.anchor.GetPositionY();
            float const scale = BUFFET_HIDE_BEHIND / std::max(std::hypot(dx, dy), 0.001f);
            spots.push_back(tomb);
            spots.emplace_back(tomb.GetPositionX() + dx * scale, tomb.GetPositionY() + dy * scale,
                               tomb.GetPositionZ());
        }

    return spots;
}

bool UnchainedNodeClear(Position const& anchor, std::vector<Position> const& raid, Position const& node)
{
    float const her = node.GetExactDist2d(anchor);
    if (her < UNCHAINED_HER_KEEP)
        return false;

    float const dx = node.GetPositionX() - anchor.GetPositionX();
    float const dy = node.GetPositionY() - anchor.GetPositionY();
    float const deg = std::atan2(dy, dx) * 180.0f / static_cast<float>(M_PI);
    if (her <= BREATH_REACH && std::fabs(std::remainder(deg - STAND_HOLDER.deg, 360.0f)) < BREATH_KEEP_DEG)
        return false;

    if (node.GetExactDist2d(PolarSpot(anchor, TAIL_SMASH)) < TAIL_KEEP)
        return false;

    return std::none_of(raid.begin(), raid.end(),
                        [&](Position const& spot) { return spot.GetExactDist2d(node) < UNCHAINED_RAID_KEEP; });
}

int PickUnchainedNode(SgState const& st, Player* bot, std::vector<Position> const& raid, bool healer,
                      Position const* unstableAt)
{
    std::vector<Position> taken;
    for (auto const& entry : st.unchained)
        if (Position node; UnchainedNode(entry.second, node))
            taken.push_back(node);

    auto const crowded = [&](Position const& node)
    {
        return std::any_of(taken.begin(), taken.end(),
                           [&](Position const& other) { return other.GetExactDist2d(node) < UNCHAINED_CARRIER_APART; });
    };

    std::vector<Position> walkedPast;
    if (unstableAt)
    {
        walkedPast = raid;
        walkedPast.insert(walkedPast.end(), st.nonCarriers.begin(), st.nonCarriers.end());
    }

    Position const& holder = st.stands.tank;
    Position const& ranged = st.stands.ranged;
    std::vector<std::tuple<uint8, float, uint16>> ranked;
    for (int row = 0; row < UNCHAINED_GRID_ROWS; ++row)
        for (int col = 0; col < UNCHAINED_GRID_COLS; ++col)
        {
            uint16 const index = static_cast<uint16>(row * UNCHAINED_GRID_COLS + col);
            Position node;
            if (!UnchainedNode(index, node) || !UnchainedNodeClear(st.anchor, raid, node) || crowded(node) ||
                (healer && !OnRangedSide(st.anchor, node)))
                continue;

            float const toRanged = node.GetExactDist2d(ranged);
            if (unstableAt)
            {
                uint8 const closesIn = SegmentClear(walkedPast, *unstableAt, node, BACKLASH_KEEP) ? 0 : 1;
                ranked.emplace_back(closesIn, node.GetExactDist2d(*unstableAt), index);
                continue;
            }

            if (!healer)
            {
                if (node.GetExactDist2d(st.anchor) <= UNCHAINED_CAST_REACH)
                    ranked.emplace_back(0, toRanged, index);
                continue;
            }

            uint8 const tier = node.GetExactDist2d(holder) <= HEAL_REACH ? 0 : toRanged <= HEAL_REACH ? 1 : 2;
            ranked.emplace_back(tier, toRanged, index);
        }

    std::sort(ranked.begin(), ranked.end());
    if (unstableAt)
        return ranked.empty() ? -1 : std::get<2>(ranked.front());

    uint8 tries = 0;
    for (auto& entry : ranked)
    {
        if (std::get<0>(entry) != 0)
            break;

        Position node;
        UnchainedNode(std::get<2>(entry), node);
        if (tries++ < HOLDER_SIGHT_TRIES && StaticSight(bot, node, holder))
            return std::get<2>(entry);

        std::get<0>(entry) = std::get<1>(entry) <= HEAL_REACH ? 1 : 2;
    }

    std::sort(ranked.begin(), ranked.end());
    return ranked.empty() ? -1 : std::get<2>(ranked.front());
}
}

void AssignUnchained(SgState& st, Player* bot, std::vector<Player*> const& members)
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

    std::vector<Player*> healers;
    std::vector<Player*> others;
    std::unordered_set<ObjectGuid> roster;
    std::unordered_set<ObjectGuid> unstable;
    std::unordered_set<ObjectGuid> healing;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !CarriesUnchained(member) || IsTombed(member))
            continue;

        roster.insert(member->GetGUID());
        if (member->HasAura(SPELL_SG_INSTABILITY))
            unstable.insert(member->GetGUID());

        if (IsHealer(member))
        {
            healers.push_back(member);
            healing.insert(member->GetGUID());
        }
        else
            others.push_back(member);
    }

    bool const air = st.phase == IccSindragosaPhaseId::Air;
    std::vector<Position> const raid = UnchainedRaidSpots(st);
    for (auto itr = st.unchained.begin(); itr != st.unchained.end();)
    {
        ObjectGuid const guid = itr->first;
        bool const steady = (unstable.count(guid) != 0) == (st.unchainedNear.count(guid) != 0);
        Position node;
        bool const keep = air ? unstable.count(guid) != 0
                              : roster.count(guid) && steady && UnchainedNode(itr->second, node) &&
                                    UnchainedNodeClear(st.anchor, raid, node) &&
                                    (!healing.count(guid) || OnRangedSide(st.anchor, node));
        if (!keep)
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
        int const node = PickUnchainedNode(st, bot, raid, healer, shaky ? &here : nullptr);
        if (node < 0)
            return;

        st.unchained[member->GetGUID()] = static_cast<uint16>(node);
        if (shaky)
            st.unchainedNear.insert(member->GetGUID());
    };

    for (Player* member : healers)
        assign(member, true);

    for (Player* member : others)
        assign(member, false);
}

std::vector<Position> ProbedNodesWithin(Position const& center, float within)
{
    std::vector<Position> nodes;
    for (int row = 0; row < UNCHAINED_GRID_ROWS; ++row)
        for (int col = 0; col < UNCHAINED_GRID_COLS; ++col)
            if (Position node; UnchainedNode(static_cast<uint16>(row * UNCHAINED_GRID_COLS + col), node) &&
                               node.GetExactDist2d(center) <= within)
                nodes.push_back(node);

    return nodes;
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
    bs.unchainedValid = itr != st.unchained.end() && !IsTombed(bot) && UnchainedNode(itr->second, bs.unchainedSpot);
    bs.unchainedFor = bs.unchainedValid ? itr->second : 0;
}

void NoteUnchained(SgState const& st, SgBotState const& bs, Player* bot)
{
    if (!RaidObs::Active())
        return;

    if (!CarriesUnchained(bot))
    {
        NoteDerived(bot, "sg.unchained", "none");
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
