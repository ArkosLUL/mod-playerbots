/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaKite.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ObjectDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include "ValithriaHazards.h"
#include "ValithriaHealers.h"
#include "ValithriaTanks.h"

using namespace EncounterHelpers;

namespace IccValithria
{
namespace
{
constexpr float CHASE_RANGE = 45.0f;
constexpr float KITE_START = 20.0f;
constexpr float KITE_STOP = 22.0f;
constexpr float KITE_END_CLEAR = 12.0f;
constexpr float KITE_CLOSING_SLACK = 0.1f;
constexpr float NITRO_MARGIN = 3.0f;
constexpr float NITRO_PACE = 0.9f;
constexpr float ESCAPE_HOLD_PAD = CLEAR_PAD / 2.0f;

struct OwnedMemo
{
    bool owned = false;
    bool kiting = false;
};

struct OwnedMemos
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, OwnedMemo> bots;
};

float ZombieReach(Creature* zombie, Player* bot, float pad = CLEAR_PAD)
{
    return zombie->GetMeleeRange(bot) + LEEWAY_BONUS_RANGE + pad;
}

bool InKiteRange(VdState const& st, Player* bot, Creature* zombie)
{
    return bot->GetExactDist2d(zombie) <= (st.kiteDir.count(bot->GetGUID()) ? KITE_STOP : KITE_START);
}

bool EscapesToPortal(VdState const& st, Player* bot, Creature* zombie)
{
    Creature* portal = ClaimedOpenPortal(st, bot);
    return portal && ReachesPortal(st, bot, zombie, portal);
}

Position RingPoint(Creature* valithria, int32 index)
{
    int32 const wrapped = ((index % VD_KITE_POINTS) + VD_KITE_POINTS) % VD_KITE_POINTS;
    float const angle = 2.0f * static_cast<float>(M_PI) * wrapped / VD_KITE_POINTS;
    return Position(valithria->GetPositionX() + VD_KITE_RADIUS * std::cos(angle),
                    valithria->GetPositionY() + VD_KITE_RADIUS * std::sin(angle), valithria->GetPositionZ());
}

int8 KiteDirection(Creature* valithria, Player* bot, Creature* zombie)
{
    float const bot_ = valithria->GetAngle(bot);
    float const zombie_ = valithria->GetAngle(zombie);
    float delta = bot_ - zombie_;
    while (delta > static_cast<float>(M_PI))
        delta -= 2.0f * static_cast<float>(M_PI);
    while (delta <= -static_cast<float>(M_PI))
        delta += 2.0f * static_cast<float>(M_PI);

    return delta >= 0.0f ? 1 : -1;
}
}

Creature* ChasingZombie(VdState const& st, Player* bot)
{
    Creature* nearest = nullptr;
    for (Creature* zombie : Resolve(bot, st.zombies))
        if (zombie->GetVictim() == bot && !zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
            bot->GetExactDist2d(zombie) <= CHASE_RANGE &&
            (!nearest || bot->GetExactDist2d(zombie) < bot->GetExactDist2d(nearest)))
            nearest = zombie;

    return nearest;
}

bool ReachesPortal(VdState const& st, Player* bot, Creature* zombie, Creature* portal)
{
    if (portal->IsWithinDistInMap(bot, INTERACTION_DISTANCE))
        return true;

    float const run = std::max(bot->GetSpeed(MOVE_RUN), 1.0f);
    float const closing = std::max(zombie->GetSpeed(MOVE_RUN) - run, 0.0f) * bot->GetExactDist2d(portal) / run;
    float const gap = bot->GetExactDist2d(zombie);
    float const reach = ZombieReach(zombie, bot, st.escaping.count(bot->GetGUID()) ? ESCAPE_HOLD_PAD : CLEAR_PAD);
    if (gap - closing <= reach)
        return false;

    HazardCircle const chaser(zombie->GetPosition(), reach);
    return !SegmentCrossesCircle(bot->GetPosition(), portal->GetPosition(), chaser);
}

bool Chased(VdState const& st, Player* bot)
{
    if (Dreaming(bot) || OwnedAbomination(st, bot))
        return false;

    Creature* zombie = ChasingZombie(st, bot);
    return zombie && !EscapesToPortal(st, bot, zombie);
}

bool Kiting(VdState const& st, Player* bot)
{
    Creature* zombie = Chased(st, bot) ? ChasingZombie(st, bot) : nullptr;
    return zombie && InKiteRange(st, bot, zombie);
}

void UpdateKites(VdState& st, Creature* valithria, std::vector<Player*> const& members)
{
    std::unordered_map<ObjectGuid, int8> kept;
    std::unordered_set<ObjectGuid> escaping;
    for (Player* member : members)
    {
        Creature* zombie = Dreaming(member) || OwnedAbomination(st, member) ? nullptr : ChasingZombie(st, member);
        if (!zombie)
            continue;

        if (EscapesToPortal(st, member, zombie))
        {
            escaping.insert(member->GetGUID());
            continue;
        }

        if (!InKiteRange(st, member, zombie))
            continue;

        auto const itr = st.kiteDir.find(member->GetGUID());
        kept[member->GetGUID()] = itr != st.kiteDir.end() ? itr->second : KiteDirection(valithria, member, zombie);
    }

    st.kiteDir.swap(kept);
    st.escaping.swap(escaping);
}

bool IsVdKiting(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    bool const kiting = Kiting(*st, bot);
    if (!kiting)
        NoteDerived(bot, "vd.kite", "none");

    return kiting;
}

bool GetVdKiteLeg(PlayerbotAI* botAI, Position& leg)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    Creature* zombie = st && Kiting(*st, bot) ? ChasingZombie(*st, bot) : nullptr;
    if (!zombie)
        return false;

    auto const latched = st->kiteDir.find(bot->GetGUID());
    int8 const dir = latched != st->kiteDir.end() ? latched->second : KiteDirection(valithria, bot, zombie);
    float const step = 2.0f * static_cast<float>(M_PI) / VD_KITE_POINTS;
    int32 const ringSlot = static_cast<int32>(std::lround(valithria->GetAngle(bot) / step));

    uint32 const now = getMSTime();
    Position const from = bot->GetPosition();
    float const reach = ZombieReach(zombie, bot);
    float const gap = std::max(bot->GetExactDist2d(zombie) - KITE_CLOSING_SLACK, 0.0f);
    HazardCircle const chaser(zombie->GetPosition(), std::min(reach, gap));
    std::vector<HazardCircle> bursts;
    for (Creature* other : Resolve(bot, st->zombies))
        if (other != zombie && ZombieDying(other))
            bursts.emplace_back(other->GetPosition(), BURST_RADIUS + CLEAR_PAD);

    auto const clear = [&](Position const& to)
    {
        if (SegmentCrossesCircle(from, to, chaser) || to.GetExactDist2d(zombie) < KITE_END_CLEAR)
            return false;

        for (auto const& [guid, column] : st->columns)
            if (ColumnLive(column, now) && SegmentCrossesCircle(from, to, {column.pos, COLUMN_RADIUS + CLEAR_PAD}))
                return false;

        for (HazardCircle const& burst : bursts)
            if (to.GetExactDist2d(burst.first) < burst.second ||
                (from.GetExactDist2d(burst.first) >= burst.second && SegmentCrossesCircle(from, to, burst)))
                return false;

        return true;
    };

    for (int32 hops : {2, 3, 1, -2, -3})
    {
        Position const to = RingPoint(valithria, ringSlot + hops * dir);
        if (!clear(to))
            continue;

        leg = to;
        NoteDerived(bot, "vd.kite", hops > 0 ? (dir > 0 ? "ring ccw" : "ring cw") : "reverse");
        return true;
    }

    Position farthest;
    for (int32 index = 0; index < VD_KITE_POINTS; ++index)
    {
        Position const to = RingPoint(valithria, index);
        if (index == 0 || to.GetExactDist2d(zombie) > farthest.GetExactDist2d(zombie))
            farthest = to;
    }

    leg = farthest;
    NoteDerived(bot, "vd.kite", "blocked");
    return true;
}

bool IsVdNitroDue(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* zombie = st && Kiting(*st, bot) ? ChasingZombie(*st, bot) : nullptr;
    if (!zombie || !NitroBoostsReady(bot))
        return false;

    float const reach = ZombieReach(zombie, bot) + NITRO_MARGIN;
    return bot->GetExactDist2d(zombie) <= reach && zombie->GetSpeed(MOVE_RUN) >= NITRO_PACE * bot->GetSpeed(MOVE_RUN);
}

namespace
{
OwnedMemo const* Owned(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return nullptr;

    thread_local OwnedMemos memos;
    uint32 const now = getMSTime();
    if (memos.instance != bot->GetInstanceId() || memos.ms != now)
    {
        memos.instance = bot->GetInstanceId();
        memos.ms = now;
        memos.bots.clear();
    }

    auto const [itr, fresh] = memos.bots.try_emplace(bot->GetGUID());
    OwnedMemo& memo = itr->second;
    if (fresh)
    {
        memo.kiting = Kiting(*st, bot);
        memo.owned = memo.kiting || Dreaming(bot) || st->claimSpot.count(bot->GetGUID()) || Danger(*st, bot) ||
                     InVoid(*st, bot);
    }

    return &memo;
}
}

bool IsVdMovementOwned(PlayerbotAI* botAI)
{
    OwnedMemo const* memo = Owned(botAI);
    return memo && memo->owned;
}

bool IsVdKiteHeld(PlayerbotAI* botAI)
{
    OwnedMemo const* memo = Owned(botAI);
    return memo && memo->kiting;
}
}
