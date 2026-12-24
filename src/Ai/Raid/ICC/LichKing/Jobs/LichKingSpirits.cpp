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

#include "LichKingTanks.h"
#include "LichKingTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr uint8 FREE_GAP = 0;
constexpr uint8 HOLDER_GAP = 1;
constexpr float GAP_DEG[][2] = {{227.75f, 253.25f}, {12.75f, -12.75f}};
constexpr float PILE_RADIUS = 57.0f;
constexpr float PILE_NEAR = 8.0f;
constexpr float PILE_HOME = 2.0f;
constexpr float PILE_LOST = 5.0f;
constexpr float TANK_PAST = 5.0f;
constexpr float TANK_LEAD = 6.5f;
constexpr float TANK_FACE = 4.0f;
constexpr float FETCH_GAP = 3.0f;
constexpr float TAUNT_FROM = TAUNT_RANGE - 3.0f;
constexpr size_t SHAMBLING_LOAD = 2;
constexpr float SPIRIT_INNER = 3.0f;

float GapDeg(LkState const& st, ObjectGuid const& tank)
{
    auto const itr = st.winterGap.find(tank);
    uint8 const gap = itr != st.winterGap.end() ? itr->second : FREE_GAP;
    return GAP_DEG[st.phase == IccLichKingPhaseId::Winter1 ? 0 : 1][gap];
}

Position PileSpot(LkState const& st, ObjectGuid const& tank)
{
    return PolarSpot({GapDeg(st, tank), st.ringStandable ? PILE_RADIUS : SPUR_HOLD});
}

Position OnRing(Position const& pos)
{
    return AtRadius(pos, std::clamp(pos.GetExactDist2d(LK_CENTER), RING_INNER + 1.0f, RING_OUTER));
}

void AssignGaps(LkState& st)
{
    for (ObjectGuid const& tank : st.spiritTanks)
    {
        if (st.winterGap.count(tank))
            continue;

        uint8 const wanted = tank == st.freeTank ? FREE_GAP : HOLDER_GAP;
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
    size_t fewest = 0;
    float nearest = 0.0f;
    for (ObjectGuid const& candidate : st.spiritTanks)
    {
        Player* tank = PlayerOf(bot, candidate);
        if (!tank)
            continue;

        size_t load = std::count_if(st.spiritTank.begin(), st.spiritTank.end(),
                                    [&](auto const& entry) { return entry.second == candidate; });
        if (candidate == ShamblingTank(st))
            load += SHAMBLING_LOAD * ShamblingsFor(st, tank).alive;

        float const gap = tank->GetExactDist2d(spirit.pos);
        if (!best || load < fewest || (load == fewest && gap < nearest))
        {
            best = candidate;
            fewest = load;
            nearest = gap;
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
}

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

    bool const winter = IsWinter(st.phase);
    for (auto itr = st.spiritTank.begin(); itr != st.spiritTank.end();)
    {
        bool const keep = ours.count(itr->first) && IsSpiritTank(st, itr->second) &&
                          (winter || itr->second == st.freeTank);
        itr = keep ? std::next(itr) : st.spiritTank.erase(itr);
    }

    if (winter)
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
    if (SpiritInfo const* spirit = HeldSpirit(st, bot))
        held = spirit->pos;
    else if (AddInfo const* add = HeldLeftover(st, bot))
        held = add->pos;
    else
        return false;

    Position const inner = Toward(held, LK_CENTER, SPIRIT_INNER);
    out = AtRadius(inner, std::max(LK_CENTER.GetExactDist2d(inner), RING_INNER + 0.5f));
    return true;
}

Player* GetLkSpiritRedirectTank(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    uint8 const cls = bot->getClass();
    if (!st || !IsWinter(st->phase) || (cls != CLASS_HUNTER && cls != CLASS_ROGUE) || !IsLkDutyBot(bot) ||
        UnableToAct(bot))
        return nullptr;

    Unit* pick = GetLkTarget(botAI);
    if (!pick || pick->GetEntry() != NPC_LK_RAGING_SPIRIT)
        return nullptr;

    auto const itr = st->spiritTank.find(pick->GetGUID());
    Unit* victim = pick->GetVictim();
    if (itr == st->spiritTank.end() || !victim || victim->GetGUID() != itr->second)
        return nullptr;

    Player* tank = victim->ToPlayer();
    if (!tank || tank == bot || (cls == CLASS_ROGUE && !bot->IsWithinDistInMap(tank, TRICKS_RANGE)))
        return nullptr;

    return tank;
}

bool IsLkSpiritRedirectDue(PlayerbotAI* botAI)
{
    Player* tank = GetLkSpiritRedirectTank(botAI);
    char const* spell = botAI->GetBot()->getClass() == CLASS_ROGUE ? "tricks of the trade" : "misdirection";
    return tank && botAI->CanCastSpell(spell, tank);
}
}
