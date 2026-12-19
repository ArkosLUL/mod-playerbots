/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingPlague.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

#include "Creature.h"
#include "LichKingTanks.h"
#include "LichKingTraps.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float PLAGUE_JUMP = 10.0f;
constexpr float PLAGUE_SIDE = 2.0f;
constexpr float PLAGUE_ISOLATE = 12.0f;
constexpr float PLAGUE_SWEEP = 30.0f;
constexpr float PLAGUE_FAR = 20.0f;
constexpr float DELIVER_CLEAR = 1.5f;
constexpr float DELIVER_KEEP = 0.5f;
constexpr float DELIVER_TURNS_DEG[] = {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f};
constexpr uint8 PILE_PLAGUES = 2;

bool InPile(LkState const& st, AddInfo const& add)
{
    return !add.victim.IsEmpty() && (add.victim == st.freeTank || add.victim == st.standIn);
}

float AddReach(Player* bot, AddInfo const& add)
{
    Creature* unit = CreatureOf(bot, add.guid);
    return unit ? unit->GetCombatReach() : 0.0f;
}

bool Crowded(Player* bot, std::vector<Player*> const& members, Position const& spot, float radius)
{
    return std::any_of(members.begin(), members.end(), [&](Player* member)
                       { return member != bot && member->IsAlive() && member->GetExactDist2d(spot) < radius; });
}

bool PileUp(LkState const& st)
{
    return std::any_of(st.adds.begin(), st.adds.end(), [&](AddInfo const& add) { return InPile(st, add); });
}

bool FarFromPile(LkState const& st, Player* bot)
{
    bool const pileUp = PileUp(st);
    return std::none_of(st.adds.begin(), st.adds.end(), [&](AddInfo const& add)
                        { return (!pileUp || InPile(st, add)) && bot->GetExactDist2d(add.pos) <= PLAGUE_FAR; });
}

bool PlagueWalkSpot(LkState const& st, Player* bot, std::vector<Player*> const& members, ObjectGuid& add,
                    Position& basis, Position& spot)
{
    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
    Position const addTank = PolarSpot(ADD_TANK_SPOT);
    bool const pileUp = PileUp(st);
    std::vector<AddInfo const*> adds;
    for (AddInfo const& info : st.adds)
        if (!pileUp || InPile(st, info))
            adds.push_back(&info);

    std::sort(adds.begin(), adds.end(), [&](AddInfo const* a, AddInfo const* b)
              { return bot->GetExactDist2d(a->pos) < bot->GetExactDist2d(b->pos); });

    bool found = false;
    float const pi = static_cast<float>(M_PI);
    for (AddInfo const* info : adds)
    {
        Position const side = info->pos.GetExactDist2d(addTank) > 0.5f ? Toward(info->pos, addTank, -PLAGUE_SIDE)
                                                                         : Toward(info->pos, LK_CENTER, PLAGUE_SIDE);
        float const base = info->pos.GetAbsoluteAngle(side);
        for (float const turn : DELIVER_TURNS_DEG)
        {
            float const angle = base + turn * pi / 180.0f;
            Position const away(info->pos.GetPositionX() + PLAGUE_SIDE * std::cos(angle),
                                info->pos.GetPositionY() + PLAGUE_SIDE * std::sin(angle), FLOOR_Z);
            if (!FloorAccepts(bot, away.GetPositionX(), away.GetPositionY(), ctx) ||
                NearestTrap(st, away) < TRAP_CLEAR || !SegmentClearOfTraps(st, from, away))
                continue;

            bool const clear = !Crowded(bot, members, away, PLAGUE_SIDE + DELIVER_CLEAR);
            if (!found || clear)
            {
                found = true;
                add = info->guid;
                basis = info->pos;
                spot = away;
            }

            if (clear)
                return true;
        }
    }

    return found;
}
}

JumpPick NearestJumpUnit(LkState const& st, Player* carrier, std::vector<Player*> const& members, float slack)
{
    JumpPick pick;
    float best = 0.0f;
    auto const consider = [&](float distance, float reach, JumpPick const& unit)
    {
        if (distance > reach || (pick.found && distance > best))
            return;

        best = distance;
        pick = unit;
    };

    for (Player* member : members)
        if (member != carrier && member->IsAlive())
            consider(carrier->GetExactDist(member), PLAGUE_JUMP + slack, {true, false, false, member->GetGUID()});

    bool const pileUp = PileUp(st);
    for (AddInfo const& add : st.adds)
    {
        Creature* unit = CreatureOf(carrier, add.guid);
        if (unit && !unit->IsAlive())
            continue;

        Position const at = unit ? unit->GetPosition() : add.pos;
        consider(carrier->GetExactDist2d(at), PLAGUE_JUMP + slack + (unit ? unit->GetCombatReach() : 0.0f),
                 {true, true, !pileUp || InPile(st, add), add.guid});
    }

    return pick;
}

bool PileBound(LkState const& st, Player* carrier, JumpPick const& jump)
{
    if (st.phase != IccLichKingPhaseId::One || st.adds.empty())
        return false;

    ObjectGuid const guid = carrier->GetGUID();
    if (guid == st.freeTank || guid == st.standIn)
        return true;

    LkBotState const* bs = BotOf(st, carrier);
    if (bs && bs->plagueNoPile)
        return false;

    auto const cast = st.plagueCast.find(guid);
    if (cast != st.plagueCast.end())
        return cast->second <= PILE_PLAGUES;

    return jump.found && jump.add;
}

void UpdatePlagueCasts(LkState& st, std::vector<Player*> const& members)
{
    std::unordered_map<ObjectGuid, uint8> casts;
    for (Player* member : members)
    {
        if (!HasFreshPlague(member))
            continue;

        auto const known = st.plagueCast.find(member->GetGUID());
        if (known != st.plagueCast.end())
            casts[member->GetGUID()] = known->second;
        else if (st.phase == IccLichKingPhaseId::One)
            casts[member->GetGUID()] = st.plagueCasts = static_cast<uint8>(std::min(st.plagueCasts + 1, 255));
    }

    st.plagueCast.swap(casts);
}

void UpdatePlague(LkState const& st, LkBotState& bs, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    if (!HasPlague(bot) || IsLkTankPlayer(bot) || bot->GetGUID() == st.standIn)
    {
        bs.plague = PlagueMode::None;
        bs.plagueValid = false;
        bs.plagueNoPile = false;
        bs.plagueFar = false;
        bs.plagueCrowdMs = 0;
        bs.plagueAdd.Clear();
        bs.plagueJump.Clear();
        return;
    }

    JumpPick const jump = NearestJumpUnit(st, bot, members);
    bool const walking = bs.plague == PlagueMode::Walk || bs.plague == PlagueMode::Delivered;
    bool pile = PileBound(st, bot, jump);
    if (pile && !walking && FarFromPile(st, bot))
    {
        bs.plagueFar = bs.plagueNoPile = true;
        pile = false;
    }

    if (pile)
    {
        if (!walking)
        {
            bs.plagueValid = false;
            bs.plagueBlockedMs = 0;
        }

        bs.plague = jump.found && jump.pile ? PlagueMode::Delivered : PlagueMode::Walk;
        bs.plagueJump = jump.found && jump.pile ? jump.guid : ObjectGuid::Empty;

        AddInfo const* add = nullptr;
        for (AddInfo const& info : st.adds)
            if (info.guid == bs.plagueAdd)
                add = &info;

        bool const moved = !add || add->pos.GetExactDist2d(bs.plagueBasis) > RELATCH;
        bool const crowded = bs.plagueValid && !moved &&
                             (!bs.plagueCrowdMs || getMSTimeDiff(bs.plagueCrowdMs, now) >= SWEEP_RETRY_MS) &&
                             Crowded(bot, members, bs.plagueSpot, PLAGUE_SIDE + DELIVER_KEEP);
        if (bs.plagueValid && !moved && !crowded)
            return;

        if (!bs.plagueValid && bs.plagueBlockedMs && getMSTimeDiff(bs.plagueBlockedMs, now) < SWEEP_RETRY_MS)
            return;

        bs.plagueCrowdMs = crowded ? now : 0;
        bs.plagueValid = PlagueWalkSpot(st, bot, members, bs.plagueAdd, bs.plagueBasis, bs.plagueSpot);
        bs.plagueBlockedMs = bs.plagueValid ? 0 : now;
        if (bs.plagueValid || bs.plague == PlagueMode::Delivered)
            return;

        bs.plagueNoPile = true;
    }

    std::vector<HazardCircle> circles;
    for (Player* member : members)
        if (member != bot)
            circles.emplace_back(member->GetPosition(), PLAGUE_ISOLATE + PARK);

    for (AddInfo const& add : st.adds)
        circles.emplace_back(add.pos, PLAGUE_ISOLATE + PARK + AddReach(bot, add));

    if (bs.plague != PlagueMode::Isolate)
    {
        bs.plague = PlagueMode::Isolate;
        bs.plagueValid = false;
        bs.plagueBlockedMs = 0;
        bs.plagueAdd.Clear();
        bs.plagueJump.Clear();
    }
    else if (bs.plagueValid &&
             std::none_of(circles.begin(), circles.end(), [&](HazardCircle const& circle)
                          {
                              return circle.first.GetExactDist2d(bs.plagueSpot) <
                                     circle.second - (PLAGUE_ISOLATE - PLAGUE_JUMP - ISOLATE_CURE_SLACK);
                          }))
        return;

    if (circles.empty())
    {
        bs.plagueValid = false;
        return;
    }

    if (bs.plagueBlockedMs && getMSTimeDiff(bs.plagueBlockedMs, now) < SWEEP_RETRY_MS)
        return;

    FloorContext const ctx = FloorContextOf(bot);
    Position const from = bot->GetPosition();
    bool const winter = IsWinter(st.phase);
    auto const accept = [&](float x, float y)
    {
        if (winter && LK_CENTER.GetExactDist2d(x, y) < RING_INNER)
            return false;

        return FloorAccepts(bot, x, y, ctx) && SegmentClearOfTraps(st, from, Position(x, y, FLOOR_Z));
    };

    Position const found = FindNearestPositionClearOfHazards(bot, circles, PLAGUE_SWEEP, 2.0f,
                                                             static_cast<float>(M_PI) / 8.0f, nullptr, accept);
    bs.plagueValid = !(found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f);
    bs.plagueBlockedMs = bs.plagueValid ? 0 : now;
    if (bs.plagueValid)
        bs.plagueSpot = found;
}

std::string PlagueNote(LkBotState const& bs)
{
    switch (bs.plague)
    {
        case PlagueMode::Walk:
            return Tag("walk", bs.plagueAdd);
        case PlagueMode::Delivered:
            return Tag("delivered", bs.plagueJump);
        case PlagueMode::Isolate:
            return bs.plagueFar ? "far" : bs.plagueNoPile ? "stranded" : "isolate";
        default:
            return "none";
    }
}

void GetLkSplashAdds(PlayerbotAI* botAI, std::vector<Position>& out)
{
    out.clear();
    LkState const* st = LiveStateOf(botAI);
    if (!st || st->phase != IccLichKingPhaseId::One)
        return;

    Player* bot = botAI->GetBot();
    if (IsLkTankPlayer(bot))
    {
        if (bot->GetGUID() == st->holder && st->freeTank)
            for (AddInfo const& add : st->adds)
                if (HolderMayFlip(bot, add))
                    out.push_back(add.pos);

        return;
    }

    LkBotState const* bs = BotOf(*st, bot);
    for (AddInfo const& add : st->adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR &&
            (!KillableShambling(add) || (bs && bs->brakedAdds.count(add.guid))))
            out.push_back(add.pos);
}
}
