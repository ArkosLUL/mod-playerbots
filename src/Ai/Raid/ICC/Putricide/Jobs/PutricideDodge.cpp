/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideDodge.h"

#include <algorithm>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "PutricideStack.h"
#include "PutricideStands.h"
#include "RaidCombatHelpers.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccPutricide
{
namespace
{
constexpr uint32 GOO_URGENT_MS = 2000;
constexpr float MELEE_INSIDE = 1.5f;
constexpr float CLOUD_CLEAR = 15.0f;
constexpr float ERUPTION_LEAD = 4.0f;
constexpr float ERUPTION_CLEAR = 12.0f;
constexpr float STRAIGHT_SLACK = 4.0f;

struct HazardMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, std::vector<Hazard>> hazards;
};

bool IsMeleeDps(Player* bot) { return IsRaidDpsBot(bot) && !PlayerbotAI::IsRanged(bot); }

bool Dodges(PpState const& st, Player* bot)
{
    return bot->IsAlive() && !IsTankHolder(bot, st) && !RiddenAbomination(bot) && !KiteCloud(st, bot) &&
           !StackDuty(st, bot) && !IsVictimOf(st.oozes, bot->GetGUID());
}

void EruptionHazards(PpState const& st, Player* bot, std::vector<Hazard>& out)
{
    for (Add const& add : st.oozes)
    {
        bool const picking = add.victim.IsEmpty();
        Player* victim = picking || add.victim == bot->GetGUID() ? nullptr : MemberOf(bot, add.victim);
        Creature* ooze = picking || victim ? bot->GetMap()->GetCreature(add.guid) : nullptr;
        if (!ooze || !ooze->IsAlive())
            continue;

        if (picking)
        {
            out.push_back({ooze->GetPosition(), ERUPTION_CLEAR, "eruption", true});
            continue;
        }

        float const gap = victim->GetExactDist2d(ooze);
        float const lead = gap > 0.1f ? std::min(ERUPTION_LEAD, gap) / gap : 0.0f;
        Position const at(victim->GetPositionX() + (ooze->GetPositionX() - victim->GetPositionX()) * lead,
                          victim->GetPositionY() + (ooze->GetPositionY() - victim->GetPositionY()) * lead,
                          victim->GetPositionZ());
        out.push_back({at, ERUPTION_CLEAR, "eruption", true});
    }
}

bool LeavesStraight(std::vector<Hazard> const& hazards, Position const& from, Position const& to)
{
    float const length = from.GetExactDist2d(to);
    return !Covered(hazards, to, DODGE_TIGHT) &&
           std::none_of(hazards.begin(), hazards.end(),
                        [&](Hazard const& hazard)
                        {
                            float const depth = hazard.radius + DODGE_TRIGGER - hazard.at.GetExactDist2d(from);
                            if (depth <= 0.0f)
                                return SegmentCrossesCircle(from, to, {hazard.at, hazard.radius});

                            float const share = std::min(1.0f, (depth + STRAIGHT_SLACK) / std::max(length, 0.1f));
                            Position const out(
                                from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * share,
                                from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * share,
                                from.GetPositionZ());
                            return hazard.at.GetExactDist2d(out) < hazard.radius + DODGE_TRIGGER;
                        });
}
}

void FloorHazards(PpState const& st, uint32 now, std::vector<Hazard>& out)
{
    for (Puddle const& puddle : st.puddles)
        out.push_back({puddle.at, puddle.radius + PUDDLE_GROWTH, "puddle", true});

    for (Bomb const& bomb : st.bombs)
    {
        out.push_back({bomb.at, PP_GAS_RADIUS, "gas", true});
        if (bomb.ageMs >= BLAST_ARMED_MS)
            out.push_back({bomb.at, PP_BLAST_RADIUS, "blast", true});
    }

    for (Goo const& goo : st.goo)
    {
        int32 const left = static_cast<int32>(goo.landsMs - now);
        if (left > 0)
            out.push_back({goo.at, PP_GOO_RADIUS, "goo", left < static_cast<int32>(GOO_URGENT_MS)});
    }
}

std::vector<Hazard> const& HazardsFor(PlayerbotAI* botAI, PpState const& st)
{
    Player* bot = botAI->GetBot();
    thread_local HazardMemo memo;
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.hazards.clear();
    }

    auto const cached = memo.hazards.find(bot->GetGUID());
    if (cached != memo.hazards.end())
        return cached->second;

    std::vector<Hazard>& hazards = memo.hazards[bot->GetGUID()];
    FloorHazards(st, now, hazards);

    bool const melee = !PlayerbotAI::IsRanged(bot);
    for (Add const& cloud : st.clouds)
        if (CloudRepicking(cloud) && cloud.victim != bot->GetGUID() && !(melee && CloudHittable(st, cloud)))
            if (Creature* unit = bot->GetMap()->GetCreature(cloud.guid))
                hazards.push_back({unit->GetPosition(), CLOUD_CLEAR, "cloud", cloud.victim.IsEmpty()});

    for (ObjectGuid const& guid : st.carriers)
    {
        auto const receiver = st.receiver.find(guid);
        if (guid == bot->GetGUID() || (receiver != st.receiver.end() && receiver->second == bot->GetGUID()))
            continue;

        if (Player* carrier = MemberOf(bot, guid))
            hazards.push_back({carrier->GetPosition(), PP_CARRIER_CLEAR, "carrier", false});
    }

    if (IsSlotHealer(st, bot))
        EruptionHazards(st, bot, hazards);

    return hazards;
}

bool Covered(std::vector<Hazard> const& hazards, Position const& at, float margin)
{
    return std::any_of(hazards.begin(), hazards.end(),
                       [&](Hazard const& hazard) { return hazard.at.GetExactDist2d(at) < hazard.radius + margin; });
}

bool InEruptionReach(PpState const& st, Player* bot)
{
    std::vector<Hazard> eruptions;
    EruptionHazards(st, bot, eruptions);
    return Covered(eruptions, bot->GetPosition(), DODGE_TRIGGER);
}

char const* GetPpHazardKind(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !Dodges(*st, bot))
        return nullptr;

    bool const wading = IsPpReachingTank(botAI) || IsPpWading(*st, bot);
    for (Hazard const& hazard : HazardsFor(botAI, *st))
        if (!(wading && std::strcmp(hazard.kind, "puddle") == 0) &&
            hazard.at.GetExactDist2d(bot) < hazard.radius + DODGE_TRIGGER)
            return hazard.kind;

    return nullptr;
}

bool FindPpDodgeSpot(PlayerbotAI* botAI, Position& spot, bool& interrupt, std::string& branch)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    Position const from = bot->GetPosition();
    interrupt = false;
    std::vector<HazardCircle> crossing;
    for (Hazard const& hazard : hazards)
    {
        bool const inside = hazard.at.GetExactDist2d(from) < hazard.radius + DODGE_TRIGGER;
        interrupt = interrupt || (inside && hazard.urgent);
        if (!inside)
            crossing.emplace_back(hazard.at, hazard.radius);
    }

    Stand const* stand = HeldStand(botAI);
    if (stand && LeavesStraight(hazards, from, stand->spot))
    {
        spot = stand->spot;
        branch = "stand";
        return true;
    }

    bool const melee = IsMeleeDps(bot) || IsTankPlayer(bot);
    float const meleeKeep = MeleeRange(boss) - MELEE_INSIDE;
    Position anchor;
    Position const* preferNear = nullptr;
    if (stand || melee)
    {
        anchor = stand ? stand->spot : boss->GetPosition();
        preferNear = &anchor;
    }

    HazardSweepCache sweep;
    auto const findSpot = [&](float margin, bool keepMelee, bool checkWalk)
    {
        std::vector<HazardCircle> circles;
        circles.reserve(hazards.size() + 1);
        for (Hazard const& hazard : hazards)
            circles.emplace_back(hazard.at, hazard.radius + margin);

        if (circles.empty())
            circles.emplace_back(from, 1.0f);

        auto const accept = [&](float x, float y)
        {
            Position const to(x, y, from.GetPositionZ());
            if (!OnPpFloor(to))
                return false;

            if (keepMelee && boss->GetExactDist2d(x, y) > meleeKeep)
                return false;

            return !checkWalk || std::none_of(crossing.begin(), crossing.end(), [&](HazardCircle const& circle)
                                              { return SegmentCrossesCircle(from, to, circle); });
        };

        return FindNearestPositionClearOfHazards(bot, circles, DODGE_SWEEP_RADIUS, 2.0f, PI_F / 8.0f, preferNear,
                                                 accept, &sweep);
    };

    struct Attempt
    {
        float margin;
        bool keepMelee;
        bool checkWalk;
        char const* branch;
    };
    Attempt const attempts[] = {
        {DODGE_MARGIN, true, true, "move"},  {DODGE_MARGIN, false, true, "move"},
        {DODGE_TIGHT, false, true, "tight"}, {DODGE_TIGHT, false, false, "cross"},
    };

    for (Attempt const& attempt : attempts)
    {
        if (attempt.keepMelee && !melee)
            continue;

        spot = findSpot(attempt.margin, attempt.keepMelee, attempt.checkWalk);
        if (spot != Position())
        {
            branch = attempt.branch;
            return true;
        }
    }

    branch = "none";
    return false;
}

bool IsPpDodgeSpotClear(PlayerbotAI* botAI, Position const& spot)
{
    PpState const* st = LiveState(botAI);
    return st && !Covered(HazardsFor(botAI, *st), spot, DODGE_TIGHT);
}
}
