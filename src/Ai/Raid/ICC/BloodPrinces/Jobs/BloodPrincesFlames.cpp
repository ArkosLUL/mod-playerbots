/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesFlames.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "LastMovementValue.h"
#include "MotionMaster.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellMgr.h"

using namespace EncounterHelpers;

namespace IccBloodPrinces
{
namespace
{
constexpr float BALL_STEP = 15.0f;
constexpr float BALL_SEARCH = 22.0f;
constexpr float FLARE_REACH = 8.0f;
constexpr uint8 SOAKERS = 3;
constexpr float SOAK_MAX_WALK = 20.0f;
constexpr float BALL_CROWD_WALK = 28.0f;

Player* ChasedPlayer(Unit* chased) { return chased ? chased->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr; }
}

Creature* InfernoBall(BpcState const& st, Player* bot, Unit*& chased)
{
    chased = nullptr;
    for (Creature* ball : Resolve(bot, st.balls))
    {
        if (ball->GetEntry() != NPC_BPC_BALL_OF_INFERNO_FLAME || !ChasedPlayer(ball->GetVictim()) ||
            !ball->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_BALL_OF_FLAMES_PROC, ball)))
            continue;

        chased = ball->GetVictim();
        return ball;
    }

    return nullptr;
}

namespace
{
float DistanceToSegment(Position const& from, Position const& to, Position const& pos)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const px = pos.GetPositionX() - from.GetPositionX();
    float const py = pos.GetPositionY() - from.GetPositionY();
    float const length2 = dx * dx + dy * dy;
    float const t = length2 > 0.001f ? std::clamp((px * dx + py * dy) / length2, 0.0f, 1.0f) : 0.0f;
    return std::hypot(t * dx - px, t * dy - py);
}

void ReleaseSoakers(BpcState& st)
{
    std::vector<ObjectGuid> const soakers(st.soak.begin(), st.soak.end());
    for (ObjectGuid const& guid : soakers)
        st.soak.erase(guid);
}

enum class SoakPlace : uint8
{
    None,
    OnPath,
    Walk
};

SoakPlace PlaceOnPath(Creature* ball, Unit* chased, Player* member, Position& spot)
{
    Position const from = ball->GetPosition();
    Position const to = chased->GetPosition();
    if (DistanceToSegment(from, to, member->GetPosition()) <= FLARE_REACH - 2.0f &&
        member->GetExactDist2d(chased) >= BALL_CLEAR)
        return SoakPlace::OnPath;

    float const length = from.GetExactDist2d(to);
    float const dx = (to.GetPositionX() - from.GetPositionX()) / std::max(length, 0.001f);
    float const dy = (to.GetPositionY() - from.GetPositionY()) / std::max(length, 0.001f);
    for (float along = 0.0f; along <= length - BALL_CLEAR; along += 1.0f)
    {
        Position const point(from.GetPositionX() + dx * along, from.GetPositionY() + dy * along,
                             member->GetPositionZ());
        float const walk = member->GetExactDist2d(point);
        if (walk <= SOAK_MAX_WALK && walk / BOT_SPEED <= along / BALL_SPEED &&
            OnRoomFloor(member, point.GetPositionX(), point.GetPositionY(), spot))
            return SoakPlace::Walk;
    }

    return SoakPlace::None;
}

SoakPlace FindSoakPlace(BpcState const& st, Player* bot, Position& spot)
{
    if (!st.soak.count(bot->GetGUID()))
        return SoakPlace::None;

    Unit* chased = nullptr;
    Creature* ball = InfernoBall(st, bot, chased);
    if (!ball || ball->GetGUID() != st.soakBall)
        return SoakPlace::None;

    return PlaceOnPath(ball, chased, bot, spot);
}
}

void AssignSoak(BpcState& st, Player* bot, std::vector<Player*> const& members)
{
    Unit* chased = nullptr;
    Creature* ball = InfernoBall(st, bot, chased);
    if (!ball)
    {
        ReleaseSoakers(st);
        st.soakBall = ObjectGuid::Empty;
        st.soakVictim = ObjectGuid::Empty;
        return;
    }

    if (st.soakBall == ball->GetGUID() && st.soakVictim == chased->GetGUID())
        return;

    ReleaseSoakers(st);
    st.soakBall = ball->GetGUID();
    st.soakVictim = chased->GetGUID();
    Player* victim = ChasedPlayer(chased);
    std::vector<std::pair<float, Player*>> ranked;
    for (Player* member : members)
    {
        if (member == victim || !IsDutyBot(member) || IsTankPlayer(member) || OwnedBy(st, member) ||
            st.bomb.count(member->GetGUID()))
            continue;

        Position spot;
        SoakPlace const place = PlaceOnPath(ball, chased, member, spot);
        if (place == SoakPlace::None)
            continue;

        float const walk = place == SoakPlace::OnPath ? 0.0f : member->GetExactDist2d(spot);
        ranked.emplace_back(walk + (PlayerbotAI::IsRanged(member) ? 1000.0f : 0.0f), member);
    }

    std::sort(ranked.begin(), ranked.end(),
              [](auto const& a, auto const& b)
              { return a.first != b.first ? a.first < b.first : a.second->GetGUID() < b.second->GetGUID(); });
    for (size_t i = 0; i < ranked.size() && i < SOAKERS; ++i)
        st.soak.insert(ranked[i].second->GetGUID());
}

Creature* BallChasing(BpcState const& st, Player* bot)
{
    for (Creature* ball : Resolve(bot, st.balls))
        if (ChasedPlayer(ball->GetVictim()) == bot)
            return ball;

    return nullptr;
}

bool IsBpcBallChased(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    return st && BallChasing(*st, botAI->GetBot());
}

namespace
{
Creature* BallToWaitFor(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || st->soak.count(bot->GetGUID()) || BallChasing(*st, bot))
        return nullptr;

    for (Creature* ball : Resolve(bot, st->balls))
        if (ball->GetEntry() == NPC_BPC_BALL_OF_INFERNO_FLAME && !ball->IsInCombat() && !ball->GetVictim() &&
            bot->GetExactDist2d(ball) >= BALL_CLEAR)
            return ball;

    return nullptr;
}
}

bool IsBpcBallWaitHeld(PlayerbotAI* botAI) { return BallToWaitFor(botAI) != nullptr; }

Creature* GetBpcBallWaitStop(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    bool const ownWalk =
        bot->isMoving() && bot->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_CONTROLLED) != EFFECT_MOTION_TYPE;
    Creature* ball = ownWalk ? BallToWaitFor(botAI) : nullptr;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    if (!ball || !bot->GetMotionMaster()->GetDestination(x, y, z) || ball->GetExactDist2d(x, y) >= BALL_CLEAR)
        return nullptr;

    LastMovement const& last = botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
    return last.priority != MovementPriority::MOVEMENT_FORCED ? ball : nullptr;
}

bool GetBpcBallWalk(PlayerbotAI* botAI, Position& spot)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* ball = st ? BallChasing(*st, bot) : nullptr;
    Unit* chased = ball ? ball->GetVictim() : nullptr;
    if (!chased)
    {
        if (st && RaidObs::Active())
            NoteDerived(bot, "bpc.ball", "none");

        return false;
    }

    std::string const kind = std::string(ball->GetEntry() == NPC_BPC_BALL_OF_INFERNO_FLAME ? "inferno" : "plain") +
                             (chased != bot ? " minion" : "");
    std::vector<Position> others;
    for (Player* member : MembersOnMap(bot))
        if (member != bot)
            others.push_back(member->GetPosition());
    if (chased != bot && chased->IsTotem())
        others.push_back(chased->GetPosition());

    std::vector<HazardCircle> hazards;
    for (Position const& other : others)
        hazards.emplace_back(other, BALL_CLEAR);
    for (Position const& vortex : st->vortices)
        hazards.emplace_back(vortex, VORTEX_CLEAR);

    bool const clear = std::none_of(hazards.begin(), hazards.end(), [bot](HazardCircle const& hazard)
                                    { return hazard.first.GetExactDist2d(bot) < hazard.second; });
    if (clear)
    {
        if (RaidObs::Active())
            NoteDerived(bot, "bpc.ball", kind + " clear");

        return false;
    }

    auto const isSpot = [](Position const& pos) { return pos.GetPositionX() != 0.0f || pos.GetPositionY() != 0.0f; };
    Position found;
    bool away = false;
    if (ball->GetEntry() == NPC_BPC_BALL_OF_INFERNO_FLAME && chased == bot)
    {
        float const angle = ball->GetAngle(bot);
        float const from = ball->GetExactDist2d(bot);
        Position const straight(bot->GetPositionX() + BALL_STEP * std::cos(angle),
                                bot->GetPositionY() + BALL_STEP * std::sin(angle), bot->GetPositionZ());
        found = FindNearestPositionClearOfHazards(bot, hazards, BALL_SEARCH, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  &straight, [ball, from](float x, float y)
                                                  { return ball->GetExactDist2d(x, y) > from; });
        away = isSpot(found);
    }

    if (!away)
        found = FindNearestPositionClearOfHazards(bot, hazards, BALL_SEARCH, nullptr);

    if (isSpot(found))
    {
        if (RaidObs::Active())
            NoteDerived(bot, "bpc.ball", kind + (away ? " away" : " step"));

        spot = found;
        return true;
    }

    auto const crowd = [&](Position const& pos)
    {
        return std::count_if(others.begin(), others.end(),
                             [&](Position const& other) { return other.GetExactDist2d(pos) < BALL_CLEAR; });
    };
    auto bestCrowd = crowd(bot->GetPosition());
    uint8 best = 0;
    float bestDistance = 0.0f;
    for (uint8 node = 1; node <= BPC_NODE_COUNT; ++node)
    {
        float const distance = bot->GetExactDist2d(NodeSpot(node));
        if (distance > BALL_CROWD_WALK || InVortex(*st, NodeSpot(node), VORTEX_CLEAR))
            continue;

        auto const here = crowd(NodeSpot(node));
        if (here < bestCrowd || (best && here == bestCrowd && distance < bestDistance))
        {
            best = node;
            bestCrowd = here;
            bestDistance = distance;
        }
    }

    if (!best)
    {
        if (RaidObs::Active())
            NoteDerived(bot, "bpc.ball", kind + " none");

        return false;
    }

    if (RaidObs::Active())
        NoteDerived(bot, "bpc.ball", kind + " fewest");

    spot = NodeSpot(best);
    return true;
}

bool GetBpcSoakWalk(PlayerbotAI* botAI, Position& spot)
{
    BpcState const* st = LiveState(botAI);
    return st && FindSoakPlace(*st, botAI->GetBot(), spot) == SoakPlace::Walk;
}

bool IsBpcSoakHeld(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Position spot;
    return st && FindSoakPlace(*st, botAI->GetBot(), spot) == SoakPlace::OnPath;
}
}
