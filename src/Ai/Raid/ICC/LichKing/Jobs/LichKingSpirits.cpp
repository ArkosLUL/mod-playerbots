/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingSpirits.h"

#include <algorithm>
#include <iterator>
#include <unordered_set>

#include "LichKingRound.h"
#include "LichKingTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr Polar SPIRIT_SPOTS[] = {{-7.0f, 62.0f}, {7.0f, 62.0f}};
constexpr float LEFTOVER_DEG = 20.0f;
constexpr size_t SPIRIT_TANKS = 2;
constexpr float SPIRIT_HELD_NEAR = 8.0f;
constexpr float SPIRIT_INNER = 3.0f;
constexpr float PICKUP_FROM = 28.0f;
constexpr float PICKUP_REACH = 22.0f;

Position SpiritSpot(LkState const& st, size_t index)
{
    Polar polar = SPIRIT_SPOTS[index < SPIRIT_TANKS ? index : 0];
    if (st.phase == IccLichKingPhaseId::Winter1 && !st.tenNormal && index < st.spiritTanks.size() &&
        st.spiritTanks[index] == st.freeTank)
        polar.deg = LEFTOVER_DEG;

    Position const spot = PolarSpot({WinterDeg(st, polar.deg), polar.r});
    return st.ringStandable ? spot : AtRadius(spot, SPUR_HOLD);
}
}

int SpiritTankIndex(LkState const& st, ObjectGuid const& guid)
{
    for (size_t i = 0; i < st.spiritTanks.size() && i < SPIRIT_TANKS; ++i)
        if (st.spiritTanks[i] == guid)
            return static_cast<int>(i);

    return -1;
}

SpiritInfo const* HeldSpirit(LkState const& st)
{
    SpiritInfo const* best = nullptr;
    for (SpiritInfo const& spirit : st.spirits)
    {
        auto const itr = st.spiritTank.find(spirit.guid);
        if (!spirit.inCombat || spirit.passive || itr == st.spiritTank.end() || spirit.victim != itr->second)
            continue;

        int const index = SpiritTankIndex(st, itr->second);
        if (index < 0 ||
            spirit.pos.GetExactDist2d(SpiritSpot(st, static_cast<size_t>(index))) > SPIRIT_HELD_NEAR)
            continue;

        if (!best || spirit.healthPct < best->healthPct)
            best = &spirit;
    }

    return best;
}

bool IsLeftoverBetter(AddInfo const& add, AddInfo const* than)
{
    if (!than)
        return true;

    bool const shambling = add.entry == NPC_LK_SHAMBLING_HORROR;
    return shambling != (than->entry == NPC_LK_SHAMBLING_HORROR) ? shambling : add.healthPct < than->healthPct;
}

AddInfo const* HeldLeftover(LkState const& st)
{
    int const index = SpiritTankIndex(st, st.freeTank);
    if (index < 0)
        return nullptr;

    Position const spot = SpiritSpot(st, static_cast<size_t>(index));
    AddInfo const* best = nullptr;
    for (AddInfo const& add : st.adds)
        if (add.inCombat && add.victim == st.freeTank && add.pos.GetExactDist2d(spot) <= SPIRIT_HELD_NEAR &&
            IsLeftoverBetter(add, best))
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

    std::unordered_set<ObjectGuid> alive;
    for (SpiritInfo const& spirit : st.spirits)
        alive.insert(spirit.guid);

    bool const winter = IsWinter(st.phase);
    for (auto itr = st.spiritTank.begin(); itr != st.spiritTank.end();)
    {
        bool const keep = alive.count(itr->first) && SpiritTankIndex(st, itr->second) >= 0 &&
                          (winter || itr->second == st.freeTank);
        itr = keep ? std::next(itr) : st.spiritTank.erase(itr);
    }

    for (SpiritInfo const& spirit : st.spirits)
    {
        if (st.spiritTank.count(spirit.guid))
            continue;

        ObjectGuid tank;
        if (winter)
        {
            size_t fewest = 0;
            for (ObjectGuid const& candidate : st.spiritTanks)
            {
                size_t held = 0;
                for (auto const& entry : st.spiritTank)
                    held += entry.second == candidate ? 1 : 0;

                if (!tank || held < fewest || (held == fewest && candidate < tank))
                {
                    tank = candidate;
                    fewest = held;
                }
            }
        }
        else
            tank = st.freeTank;

        if (tank)
            st.spiritTank[spirit.guid] = tank;
    }
}

Position SpiritTankStand(LkState const& st, Player* bot, size_t index)
{
    Position const spot = SpiritSpot(st, index);
    if (!st.ringStandable)
        return spot;

    SpiritInfo const* closest = nullptr;
    for (SpiritInfo const& spirit : st.spirits)
    {
        auto const itr = st.spiritTank.find(spirit.guid);
        if (itr == st.spiritTank.end() || itr->second != bot->GetGUID() || spirit.victim == bot->GetGUID() ||
            spirit.pos.GetExactDist2d(spot) <= PICKUP_FROM)
            continue;

        if (!closest || spirit.pos.GetExactDist2d(spot) < closest->pos.GetExactDist2d(spot))
            closest = &spirit;
    }

    if (!closest)
        return spot;

    Position pickup = Toward(closest->pos, spot, PICKUP_REACH);
    float const r = LK_CENTER.GetExactDist2d(pickup);
    pickup = AtRadius(pickup, std::clamp(r, RING_INNER + 1.0f, RING_OUTER - 1.0f));
    return LkFloorAccepts(bot, pickup.GetPositionX(), pickup.GetPositionY()) ? pickup : spot;
}

bool MeleeSpiritStand(LkState const& st, Position& out)
{
    Position held;
    if (SpiritInfo const* spirit = HeldSpirit(st))
        held = spirit->pos;
    else if (AddInfo const* add = HeldLeftover(st))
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
