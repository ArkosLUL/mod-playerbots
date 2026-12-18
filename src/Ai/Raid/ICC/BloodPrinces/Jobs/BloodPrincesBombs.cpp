/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesBombs.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "BloodPrincesFlames.h"
#include "BloodPrincesTargets.h"
#include "Creature.h"
#include "Map.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float BOMB_DUTY_RANGE = 60.0f;
constexpr float NODE_SHOT_REACH = 30.0f;
constexpr float HUNTER_SHOT_REACH = 35.0f;
constexpr float BOMB_SHOOT_LEAD_S = 5.0f;
constexpr float BOMB_TARGET_MATCH = 1.5f;
constexpr float APPROACH_MARGIN = 2.0f;
constexpr float APPROACH_FLOOR_SEARCH = 2.0f;
constexpr uint8 BOMB_OUT_OF_REACH_TIERS = 4;
constexpr float BOMB_NITRO_LEAD_S = 2.0f;
constexpr float BOMB_NITRO_GAP = 10.0f;

float BombGround(BpcState const& st, Creature* bomb)
{
    for (Position const& target : st.bombTargets)
        if (target.GetExactDist2d(bomb) <= BOMB_TARGET_MATCH)
            return target.GetPositionZ();

    return ICC_BPC_ROOM_CENTER.GetPositionZ();
}

float WindowHeight(Creature* bomb) { return bomb->GetSpeed(MOVE_WALK) * BOMB_SHOOT_LEAD_S; }

bool BombLow(BpcState const& st, Creature* bomb, float leadSeconds)
{
    return bomb->GetPositionZ() - BombGround(st, bomb) <= bomb->GetSpeed(MOVE_WALK) * leadSeconds;
}

float ShotReach(Player* bot) { return bot->getClass() == CLASS_HUNTER ? HUNTER_SHOT_REACH : NODE_SHOT_REACH; }

float WindowAcross(BpcState const& st, Player* bot, Creature* bomb, Position const& from, float margin)
{
    float const reach = ShotReach(bot) - margin;
    float const rise = std::fabs(BombGround(st, bomb) + WindowHeight(bomb) - from.GetPositionZ());
    return rise < reach ? std::sqrt(reach * reach - rise * rise) : 0.0f;
}

uint8 BombTier(Player* member)
{
    if (!PlayerbotAI::IsRanged(member))
        return 3;

    switch (member->getClass())
    {
        case CLASS_HUNTER:
            return 0;
        case CLASS_MAGE:
            return 1;
        default:
            return 2;
    }
}

bool IsBombShooter(BpcState const& st, Player* member)
{
    return IsDutyBot(member) && !IsTankPlayer(member) && !OwnedBy(st, member) && IsRaidDpsBot(member);
}

Creature* DutyBomb(BpcState const& st, Player* bot, uint8& node)
{
    auto const duty = st.bomb.find(bot->GetGUID());
    auto const held = st.slot.find(bot->GetGUID());
    node = held != st.slot.end() && held->second >= 1 && held->second <= BPC_NODE_COUNT ? held->second : 0;
    Creature* bomb = duty != st.bomb.end() ? bot->GetMap()->GetCreature(duty->second) : nullptr;
    return bomb && bomb->IsAlive() ? bomb : nullptr;
}
}

float BombRise(BpcState const& st, Creature* bomb) { return bomb->GetPositionZ() - BombGround(st, bomb); }

void AssignPetBombs(BpcState& st, Player* bot, std::vector<Player*> const& members)
{
    std::vector<Creature*> const bombs = Resolve(bot, st.bombs);
    std::unordered_set<ObjectGuid> live;
    for (Creature* bomb : bombs)
        live.insert(bomb->GetGUID());

    auto const petOf = [](Player* member) -> Guardian*
    {
        Guardian* pet = member->GetGuardianPet();
        return pet && pet->IsAlive() && pet->GetReactState() != REACT_PASSIVE ? pet : nullptr;
    };

    std::unordered_map<ObjectGuid, Player*> keepers;
    for (Player* member : members)
        if (IsDutyBot(member) && !IsTankPlayer(member) && petOf(member))
            keepers[member->GetGUID()] = member;

    std::unordered_set<ObjectGuid> covered;
    std::vector<ObjectGuid> ended;
    for (auto const& [owner, bomb] : st.petBomb)
    {
        if (!keepers.count(owner) || !live.count(bomb))
            ended.push_back(owner);
        else
            covered.insert(bomb);
    }

    for (ObjectGuid const& owner : ended)
        st.petBomb.erase(owner);

    auto const tier = [](Player* member) -> uint8
    {
        switch (member->getClass())
        {
            case CLASS_HUNTER:
                return 0;
            case CLASS_WARLOCK:
                return 1;
            case CLASS_DEATH_KNIGHT:
                return 2;
            default:
                return 3;
        }
    };

    for (Creature* bomb : bombs)
    {
        if (covered.count(bomb->GetGUID()))
            continue;

        Player* best = nullptr;
        uint8 bestTier = 0;
        float bestDistance = 0.0f;
        for (auto const& [guid, member] : keepers)
        {
            if (st.petBomb.count(guid))
                continue;

            float const distance = petOf(member)->GetExactDist2d(bomb);
            if (distance > BOMB_DUTY_RANGE)
                continue;

            uint8 const rank = tier(member);
            if (!best || rank < bestTier || (rank == bestTier && distance < bestDistance) ||
                (rank == bestTier && distance == bestDistance && guid < best->GetGUID()))
            {
                best = member;
                bestTier = rank;
                bestDistance = distance;
            }
        }

        if (best)
            st.petBomb[best->GetGUID()] = bomb->GetGUID();
    }
}

void AssignBombs(BpcState& st, Player* bot, std::vector<Player*> const& members)
{
    std::vector<Creature*> const bombs = Resolve(bot, st.bombs);
    std::unordered_set<ObjectGuid> live;
    for (Creature* bomb : bombs)
        live.insert(bomb->GetGUID());

    std::unordered_set<ObjectGuid> roster;
    std::vector<Player*> shooters;
    for (Player* member : members)
        if (IsBombShooter(st, member))
        {
            shooters.push_back(member);
            roster.insert(member->GetGUID());
        }

    std::unordered_set<ObjectGuid> covered;
    std::vector<ObjectGuid> ended;
    for (auto const& [shooter, bomb] : st.bomb)
    {
        if (!roster.count(shooter) || !live.count(bomb))
            ended.push_back(shooter);
        else
            covered.insert(bomb);
    }

    for (ObjectGuid const& shooter : ended)
        st.bomb.erase(shooter);

    for (Creature* bomb : bombs)
    {
        if (covered.count(bomb->GetGUID()))
            continue;

        Player* best = nullptr;
        uint8 bestTier = 0;
        float bestDistance = 0.0f;
        for (Player* member : shooters)
        {
            if (st.bomb.count(member->GetGUID()))
                continue;

            float const distance = member->GetExactDist2d(bomb);
            if (distance > BOMB_DUTY_RANGE)
                continue;

            uint8 tier = BombTier(member);
            if (!PlayerbotAI::IsRanged(member) ||
                distance > WindowAcross(st, member, bomb, member->GetPosition(), APPROACH_MARGIN))
                tier += BOMB_OUT_OF_REACH_TIERS;

            if (!best || tier < bestTier || (tier == bestTier && distance < bestDistance))
            {
                best = member;
                bestTier = tier;
                bestDistance = distance;
            }
        }

        if (best)
            st.bomb[best->GetGUID()] = bomb->GetGUID();
    }
}

Creature* ShotFor(BpcState const& st, Player* bot)
{
    auto const itr = st.bomb.find(bot->GetGUID());
    Creature* bomb = itr != st.bomb.end() ? bot->GetMap()->GetCreature(itr->second) : nullptr;
    if (!bomb || !bomb->IsAlive() || bomb->HasAura(SPELL_BPC_KINETIC_BOMB_KNOCKBACK))
        return nullptr;

    float lead = BOMB_SHOOT_LEAD_S;
    if (!PlayerbotAI::IsRanged(bot))
        lead += bot->GetExactDist2d(bomb) / BOT_SPEED;

    return BombLow(st, bomb, lead) ? bomb : nullptr;
}

Creature* PetShotFor(BpcState const& st, Player* bot)
{
    auto const duty = st.petBomb.find(bot->GetGUID());
    Creature* bomb = duty != st.petBomb.end() ? bot->GetMap()->GetCreature(duty->second) : nullptr;
    return bomb && bomb->IsAlive() && BombLow(st, bomb, BOMB_SHOOT_LEAD_S) ? bomb : nullptr;
}

bool BombApproach(BpcState const& st, Player* bot, Position& spot)
{
    uint8 node = 0;
    Creature* bomb = DutyBomb(st, bot, node);
    if (!bomb || !PlayerbotAI::IsRanged(bot) || st.scatterUntilMs || st.soak.count(bot->GetGUID()) ||
        ShotFor(st, bot) || BallChasing(st, bot))
        return false;

    Position const from = node ? NodeSpot(node) : bot->GetPosition();
    float const across = WindowAcross(st, bot, bomb, from, APPROACH_MARGIN);
    if (across <= 0.0f || from.GetExactDist2d(bomb) <= WindowAcross(st, bot, bomb, from, 0.0f))
        return false;

    if (bot->GetExactDist2d(bomb) <= across)
        spot = bot->GetPosition();
    else
    {
        float const angle = bomb->GetAngle(bot);
        float const x = bomb->GetPositionX() + across * std::cos(angle);
        float const y = bomb->GetPositionY() + across * std::sin(angle);
        float const searchZ = std::max(BombGround(st, bomb), bot->GetPositionZ()) + APPROACH_FLOOR_SEARCH;
        float const z = bot->GetMapHeight(x, y, searchZ);
        spot.Relocate(x, y, z > INVALID_HEIGHT ? z : bot->GetPositionZ());
    }

    return !InVortex(st, spot, VORTEX_CLEAR);
}

bool BombWalkFar(BpcState const& st, Player* bot)
{
    uint8 node = 0;
    Creature* bomb = DutyBomb(st, bot, node);
    if (!bomb || !PlayerbotAI::IsRanged(bot) || st.soak.count(bot->GetGUID()) || BallChasing(st, bot) ||
        bomb->HasAura(SPELL_BPC_KINETIC_BOMB_KNOCKBACK) || !BombLow(st, bomb, BOMB_SHOOT_LEAD_S + BOMB_NITRO_LEAD_S))
        return false;

    return bot->GetExactDist2d(bomb) > WindowAcross(st, bot, bomb, bot->GetPosition(), 0.0f) + BOMB_NITRO_GAP;
}

bool NodeReachesBomb(BpcState const& st, Player* bot)
{
    uint8 node = 0;
    Creature* bomb = DutyBomb(st, bot, node);
    return bomb && node && PlayerbotAI::IsRanged(bot) && NodeSpot(node).GetExactDist(bomb) <= ShotReach(bot);
}

Unit* GetBpcPetTarget(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    if (Creature* bomb = PetShotFor(*st, botAI->GetBot()))
        return bomb;

    Unit* pick = GetBpcTarget(botAI);
    uint32 const entry = pick ? pick->GetEntry() : 0;
    if (entry == NPC_BPC_DARK_NUCLEUS || entry == NPC_BPC_KINETIC_BOMB)
        return nullptr;

    Creature* empowered = EmpoweredPrince(botAI->GetBot());
    return PrinceBit(pick) && pick != empowered ? empowered : pick;
}
}
