/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingSpirits.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <unordered_set>
#include <vector>

#include "LichKingStack.h"
#include "LichKingTanks.h"
#include "LichKingTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float GAP_DEG[] = {12.75f, -12.75f};
constexpr float SECOND_PILE_DEG = 11.5f;
constexpr float PILE_RADIUS = 57.0f;
constexpr float PILE_NEAR = 8.0f;
constexpr float PILE_HOME = 2.0f;
constexpr float PILE_LOST = 5.0f;
constexpr float TANK_PAST = 5.0f;
constexpr float TANK_LEAD = 6.5f;
constexpr float TANK_FACE = 4.0f;
constexpr float FETCH_GAP = 3.0f;
constexpr float TAUNT_FROM = TAUNT_RANGE - 3.0f;
constexpr size_t SHAMBLING_LOAD = 4;
constexpr float SPIRIT_LOAD_YD = 10.0f;
constexpr float SPIRIT_INNER = 3.0f;
constexpr float INNER_STEP = 0.5f;
constexpr float SHAMBLING_CLEAR = 3.9f;
constexpr float INNER_INSET = 0.5f;

constexpr float ASIDE_R = 38.0f;
constexpr float ASIDE_TURN = 80.0f;
constexpr float ASIDE_HEALED = 36.0f;
constexpr float ASIDE_INNER = 28.0f;
constexpr float ASIDE_OUTER = 40.0f;
constexpr uint32 WALK_IN_MS = 15500;
constexpr uint32 FREE_STAY_MS = 1500;
constexpr uint32 HOLDER_STAY_MS = 2500;

Position PileSpot(LkState const& st, ObjectGuid const& tank)
{
    float const r = st.ringStandable ? PILE_RADIUS : SPUR_HOLD;
    if (st.phase == IccLichKingPhaseId::Winter2)
        return PolarSpot({st.winterDeg.Get() + PileTurn(st) * SECOND_PILE_DEG, r});

    auto const itr = st.winterGap.find(tank);
    return GapSpot(st.winterDeg.Get(), itr != st.winterGap.end() ? itr->second : FREE_GAP, r);
}

Position OnRing(Position const& pos)
{
    return AtRadius(pos, std::clamp(pos.GetExactDist2d(LK_CENTER), RING_INNER + 1.0f, RING_OUTER));
}

void AssignGaps(LkState& st)
{
    uint8 const freeGap = st.out.gap;
    uint8 const holderGap = freeGap == FREE_GAP ? HOLDER_GAP : FREE_GAP;
    for (ObjectGuid const& tank : st.spiritTanks)
    {
        if (st.winterGap.count(tank))
            continue;

        uint8 const wanted = tank == st.freeTank ? freeGap : holderGap;
        bool const taken = std::any_of(st.spiritTanks.begin(), st.spiritTanks.end(),
                                       [&](ObjectGuid const& other)
                                       {
                                           auto const itr = st.winterGap.find(other);
                                           return itr != st.winterGap.end() && itr->second == wanted;
                                       });
        st.winterGap[tank] = !taken ? wanted : wanted == FREE_GAP ? HOLDER_GAP : FREE_GAP;
    }
}

ObjectGuid WinterTankFor(LkState const& st, Player* bot, SpiritInfo const& spirit)
{
    ObjectGuid best;
    float least = 0.0f;
    for (ObjectGuid const& candidate : st.spiritTanks)
    {
        Player* tank = PlayerOf(bot, candidate);
        if (!tank)
            continue;

        size_t load = std::count_if(st.spiritTank.begin(), st.spiritTank.end(),
                                    [&](auto const& entry) { return entry.second == candidate; });
        if (candidate == ShamblingTank(st))
            load += SHAMBLING_LOAD * ShamblingsFor(st, tank).alive;

        float const cost = tank->GetExactDist2d(spirit.pos) + static_cast<float>(load) * SPIRIT_LOAD_YD;
        if (!best || cost < least)
        {
            best = candidate;
            least = cost;
        }
    }

    return best;
}

Position PileStand(LkState const& st, LkBotState& bs, Player* bot, Position const& pile, std::string& note)
{
    ObjectGuid const own = bot->GetGUID();
    std::vector<Position> held;
    Position const* coming = nullptr;
    auto const add = [&](Position const& pos, bool mine)
    {
        if (mine && pos.GetExactDist2d(pile) <= PILE_NEAR)
            held.push_back(pos);
        else if (!coming || pos.GetExactDist2d(pile) < coming->GetExactDist2d(pile))
            coming = &pos;
    };
    for (SpiritInfo const& spirit : st.spirits)
    {
        auto const itr = st.spiritTank.find(spirit.guid);
        if (spirit.victim == own || (itr != st.spiritTank.end() && itr->second == own))
            add(spirit.pos, spirit.victim == own && !spirit.rooted);
    }
    for (AddInfo const& shambling : st.adds)
        if (shambling.entry == NPC_LK_SHAMBLING_HORROR && shambling.emerged && shambling.victim == own)
            add(shambling.pos, true);

    auto const past = [&](Position const& from)
    { return OnRing(Toward(from, pile, from.GetExactDist2d(pile) + TANK_LEAD)); };
    if (held.empty())
    {
        bs.pileHome = false;
        if (!coming)
            return AtRadius(pile, PILE_RADIUS + TANK_PAST);

        note = "gap lead";
        return past(*coming);
    }

    float sumX = 0.0f;
    float sumY = 0.0f;
    for (Position const& pos : held)
    {
        sumX += pos.GetPositionX();
        sumY += pos.GetPositionY();
    }

    float const count = static_cast<float>(held.size());
    Position const centroid(sumX / count, sumY / count, FLOOR_Z);
    bs.pileHome = centroid.GetExactDist2d(pile) <= (bs.pileHome ? PILE_LOST : PILE_HOME);
    if (!bs.pileHome)
    {
        note = "gap lead";
        return past(centroid);
    }

    float const outward = LK_CENTER.GetAbsoluteAngle(pile);
    float const x = std::cos(outward);
    float const y = std::sin(outward);
    float lead = 0.0f;
    for (Position const& pos : held)
        lead = std::max(lead, (pos.GetPositionX() - centroid.GetPositionX()) * x +
                                  (pos.GetPositionY() - centroid.GetPositionY()) * y);

    float const face = lead + TANK_FACE;
    return OnRing(Position(centroid.GetPositionX() + face * x, centroid.GetPositionY() + face * y, FLOOR_Z));
}

bool QuakeRecent(LkState const& st, uint32 now)
{
    IccLichKingPhaseId const after = st.quakeSecond ? IccLichKingPhaseId::Three : IccLichKingPhaseId::Two;
    return st.quakeMs && (st.quake || st.phase == after) && getMSTimeDiff(st.quakeMs, now) < WALK_IN_MS;
}

bool SpiritsStayOut(LkState const& st, uint32 now)
{
    return st.quake && st.quakeSecond && !st.spiritTank.empty() && getMSTimeDiff(st.quakeMs, now) < FREE_STAY_MS;
}
}

Position GapSpot(float side, uint8 gap, float r) { return PolarSpot({side + GAP_DEG[gap], r}); }

bool HumanTankHolds(Player* bot, ObjectGuid const& victim)
{
    Player* held = PlayerOf(bot, victim);
    return held && IsLkTankPlayer(held) && !IsLkDutyBot(held);
}

bool IsSpiritTank(LkState const& st, ObjectGuid const& guid)
{
    return std::find(st.spiritTanks.begin(), st.spiritTanks.end(), guid) != st.spiritTanks.end();
}

ObjectGuid ShamblingTank(LkState const& st)
{
    if (st.freeTank)
        return st.freeTank;

    return st.spiritTanks.empty() ? ObjectGuid::Empty : st.spiritTanks.front();
}

ShamblingWork ShamblingsFor(LkState const& st, Player* tank)
{
    ShamblingWork work;
    auto const nearer = [&](AddInfo const& add, AddInfo const* than)
    { return !than || tank->GetExactDist2d(add.pos) < tank->GetExactDist2d(than->pos); };
    for (AddInfo const& add : st.adds)
    {
        if (add.entry != NPC_LK_SHAMBLING_HORROR || HumanTankHolds(tank, add.victim))
            continue;

        ++work.alive;
        if (!add.emerged)
        {
            if (nearer(add, work.rising))
                work.rising = &add;
        }
        else if (add.victim != tank->GetGUID())
        {
            if (add.inCombat && nearer(add, work.loose))
                work.loose = &add;
        }
        else
        {
            work.held = work.held || add.held;
            if (!work.own || add.healthPct < work.own->healthPct)
                work.own = &add;
            if (!add.held && nearer(add, work.coming))
                work.coming = &add;
        }
    }

    return work;
}

SpiritInfo const* HeldSpirit(LkState const& st, Player* bot)
{
    auto const held = [&](SpiritInfo const& spirit)
    {
        if (HumanTankHolds(bot, spirit.victim))
            return spirit.settled;

        auto const itr = st.spiritTank.find(spirit.guid);
        return itr != st.spiritTank.end() && spirit.victim == itr->second && IsSpiritTank(st, itr->second) &&
               spirit.pos.GetExactDist2d(PileSpot(st, itr->second)) <= PILE_NEAR;
    };

    SpiritInfo const* best = nullptr;
    for (SpiritInfo const& spirit : st.spirits)
        if (spirit.inCombat && !spirit.passive && held(spirit) && (!best || spirit.healthPct < best->healthPct))
            best = &spirit;

    return best;
}

bool IsLeftoverBetter(AddInfo const& add, AddInfo const* than)
{
    if (!than)
        return true;

    bool const shambling = add.entry == NPC_LK_SHAMBLING_HORROR;
    return shambling != (than->entry == NPC_LK_SHAMBLING_HORROR) ? shambling : add.healthPct < than->healthPct;
}

AddInfo const* HeldLeftover(LkState const& st, Player* bot)
{
    ObjectGuid const tank = ShamblingTank(st);
    Position const pile = PileSpot(st, tank);
    auto const held = [&](AddInfo const& add)
    {
        if (HumanTankHolds(bot, add.victim))
            return add.held;

        return tank && add.victim == tank && add.pos.GetExactDist2d(pile) <= PILE_NEAR;
    };

    AddInfo const* best = nullptr;
    for (AddInfo const& add : st.adds)
        if (add.inCombat && (add.entry != NPC_LK_SHAMBLING_HORROR || KillableShambling(add)) &&
            IsLeftoverBetter(add, best) && held(add))
            best = &add;

    return best;
}

bool WalksIn(LkState const& st, uint32 now)
{
    return !st.quakeSecond && QuakeRecent(st, now);
}

void NoteShrieks(LkState& st, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    for (auto itr = st.shriekMs.begin(); itr != st.shriekMs.end();)
        itr = st.spiritSeen.count(itr->first) ? std::next(itr) : st.shriekMs.erase(itr);

    uint32 const spellId = sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SOUL_SHRIEK, boss);
    for (SpiritInfo const& spirit : st.spirits)
        for (Player* member : members)
            if (Aura const* aura = member->GetAura(spellId, spirit.guid))
            {
                st.shriekMs[spirit.guid] =
                    now - static_cast<uint32>(std::max(0, aura->GetMaxDuration() - aura->GetDuration()));
                break;
            }
}

bool IsAside(LkState const& st, uint32 now)
{
    if (!st.freeTank || !QuakeRecent(st, now) || SpiritsStayOut(st, now))
        return false;

    if (st.quake)
        return std::any_of(st.spirits.begin(), st.spirits.end(), [&](SpiritInfo const& spirit)
                           { return st.spiritTank.count(spirit.guid); }) ||
               std::any_of(st.adds.begin(), st.adds.end(), [&](AddInfo const& add)
                           { return add.entry == NPC_LK_SHAMBLING_HORROR && add.victim == st.freeTank; });

    return std::any_of(st.spirits.begin(), st.spirits.end(), [&](SpiritInfo const& spirit)
                       {
                           auto const itr = st.shriekMs.find(spirit.guid);
                           return spirit.victim == st.freeTank &&
                                  (itr == st.shriekMs.end() || static_cast<int32>(itr->second - st.quakeMs) < 0);
                       });
}

bool KeepsSpiritsOut(LkState const& st, Player* tank, uint32 now)
{
    if (!st.quake || !st.quakeSecond)
        return false;

    ObjectGuid const own = tank->GetGUID();
    if (own == st.freeTank)
        return SpiritsStayOut(st, now);

    return own == st.holder && getMSTimeDiff(st.quakeMs, now) < HOLDER_STAY_MS &&
           std::any_of(st.spirits.begin(), st.spirits.end(),
                       [&own](SpiritInfo const& spirit) { return spirit.victim == own; });
}

uint8 SideAfterWinter(LkState const& st)
{
    return st.winterDeg.Get() > 0 && st.winterDeg.Get() < 180 ? SIDE_WEST : SIDE_EAST;
}

float PileTurn(LkState const& st)
{
    float const deg = st.winterDeg.Get();
    if (SideAfterWinter(st) == SIDE_WEST)
        return deg > SideDeg(SIDE_WEST) ? 1.0f : -1.0f;

    return deg > 0.0f && deg < SideDeg(SIDE_EAST) ? -1.0f : 1.0f;
}

Position AsideSpot(LkState const& st, Player* bot)
{
    bool const back = st.quakeSecond ? PileTurn(st) < 0.0f : st.out.gap != FREE_GAP;
    Position spot = PolarSpot({st.winterDeg.Get() + (back ? -ASIDE_TURN : ASIDE_TURN), ASIDE_R});
    if (!st.quakeSecond && spot.GetExactDist2d(FirstCamp()) > ASIDE_HEALED)
        spot = Toward(FirstCamp(), spot, ASIDE_HEALED);

    ObjectGuid const own = bot->GetGUID();
    Position const* due = nullptr;
    for (SpiritInfo const& spirit : st.spirits)
    {
        auto const itr = st.spiritTank.find(spirit.guid);
        if (itr != st.spiritTank.end() && itr->second == own && spirit.victim != own &&
            (!due || spot.GetExactDist2d(spirit.pos) < spot.GetExactDist2d(*due)))
            due = &spirit.pos;
    }

    if (!due || spot.GetExactDist2d(*due) <= TAUNT_FROM)
        return spot;

    Position const reach = Toward(*due, spot, TAUNT_FROM);
    return AtRadius(reach, std::clamp(reach.GetExactDist2d(LK_CENTER), ASIDE_INNER, ASIDE_OUTER));
}

void AssignSpirits(LkState& st, Player* bot)
{
    st.spiritTanks.clear();
    if (Player* holder = PlayerOf(bot, st.holder))
        if (IsLkDutyBot(holder))
            st.spiritTanks.push_back(st.holder);
    if (st.freeTank)
        st.spiritTanks.push_back(st.freeTank);

    std::unordered_set<ObjectGuid> ours;
    for (SpiritInfo const& spirit : st.spirits)
        if (!HumanTankHolds(bot, spirit.victim))
            ours.insert(spirit.guid);

    bool const winter = IsWinter(st.phase) && (!(st.freeTank && st.quake) || SpiritsStayOut(st, getMSTime()));
    for (auto itr = st.spiritTank.begin(); itr != st.spiritTank.end();)
    {
        bool const keep = ours.count(itr->first) && IsSpiritTank(st, itr->second) &&
                          (winter || itr->second == st.freeTank);
        itr = keep ? std::next(itr) : st.spiritTank.erase(itr);
    }

    if (st.phase == IccLichKingPhaseId::Winter1 || (st.phase == IccLichKingPhaseId::One && st.out.tank))
        AssignGaps(st);
    else
        st.winterGap.clear();

    for (SpiritInfo const& spirit : st.spirits)
    {
        if (!ours.count(spirit.guid) || st.spiritTank.count(spirit.guid))
            continue;

        ObjectGuid const tank = winter ? WinterTankFor(st, bot, spirit) : st.freeTank;
        if (tank)
            st.spiritTank[spirit.guid] = tank;
    }
}

Position GapStand(LkState const& st, LkBotState& bs, Player* bot, std::string& note)
{
    ObjectGuid const own = bot->GetGUID();
    Position const pile = PileSpot(st, own);
    note = "gap";
    if (!st.ringStandable)
        return pile;

    ShamblingWork const work = own == ShamblingTank(st) ? ShamblingsFor(st, bot) : ShamblingWork();
    if (AddInfo const* fetch = work.held ? nullptr : work.loose ? work.loose : work.coming)
    {
        note = "gap fetch";
        return OnRing(Toward(fetch->pos, bot->GetPosition(), FETCH_GAP));
    }

    Position const stand = PileStand(st, bs, bot, pile, note);
    Position const* due = work.loose ? &work.loose->pos : work.rising ? &work.rising->pos : nullptr;
    if (!due)
        for (SpiritInfo const& spirit : st.spirits)
        {
            auto const itr = st.spiritTank.find(spirit.guid);
            if (itr != st.spiritTank.end() && itr->second == own && spirit.victim != own &&
                (!due || stand.GetExactDist2d(spirit.pos) < stand.GetExactDist2d(*due)))
                due = &spirit.pos;
        }

    if (!due || stand.GetExactDist2d(*due) <= TAUNT_FROM)
        return stand;

    note = "gap reach";
    return OnRing(Toward(*due, stand, TAUNT_FROM));
}

bool MeleeSpiritStand(LkState const& st, Player* bot, Position& out)
{
    Position held;
    ObjectGuid guid;
    if (SpiritInfo const* spirit = HeldSpirit(st, bot))
    {
        held = spirit->pos;
        guid = spirit->guid;
    }
    else if (AddInfo const* add = HeldLeftover(st, bot))
    {
        held = add->pos;
        guid = add->guid;
    }
    else
        return false;

    auto const beside = [&](AddInfo const& add)
    { return add.entry == NPC_LK_SHAMBLING_HORROR && add.pos.GetExactDist2d(out) < SHAMBLING_CLEAR; };
    Creature* unit = CreatureOf(bot, guid);
    float const reach = unit ? bot->GetMeleeRange(unit) - INNER_INSET : SPIRIT_INNER;
    float gap = SPIRIT_INNER;
    auto const place = [&]()
    {
        Position const inner = Toward(held, LK_CENTER, gap);
        out = AtRadius(inner, std::max(LK_CENTER.GetExactDist2d(inner), RING_INNER + 0.5f));
    };
    place();
    while (gap + INNER_STEP <= reach && std::any_of(st.adds.begin(), st.adds.end(), beside))
    {
        gap += INNER_STEP;
        place();
    }

    return true;
}
}
