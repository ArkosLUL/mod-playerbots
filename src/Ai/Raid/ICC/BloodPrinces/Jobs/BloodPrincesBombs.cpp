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
#include <utility>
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
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "Timer.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float BOMB_DUTY_RANGE = 60.0f;
constexpr float NODE_SHOT_REACH = 30.0f;
constexpr float HUNTER_SHOT_REACH = 35.0f;
constexpr float BOMB_SHOOT_LEAD_S = 5.0f;
constexpr float BOMB_SHOT_LEAD_S = 7.0f;
constexpr float BOMB_LIFT_S = 3.0f;
constexpr float BOMB_PEAK_MAX = 18.0f;
constexpr float BOMB_FIRST_CAST_S = 1.5f;
constexpr uint32 SHOT_END_SLACK_MS = 150;
constexpr uint32 SHOT_LAND_SLACK_MS = 200;
constexpr float BOMB_TARGET_MATCH = 1.5f;
constexpr float APPROACH_MARGIN = 2.0f;
constexpr float APPROACH_TURN = static_cast<float>(M_PI) / 9.0f;
constexpr int8 APPROACH_TURNS = 5;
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

float LiftLeft(Creature* bomb)
{
    Aura* lift = bomb->GetAura(SPELL_BPC_KINETIC_BOMB_KNOCKBACK);
    return lift ? std::clamp(static_cast<float>(lift->GetDuration()) / IN_MILLISECONDS, 0.0f, BOMB_LIFT_S) : 0.0f;
}

float BombPeak(BpcState const& st, Creature* bomb)
{
    return BombRise(st, bomb) + bomb->GetSpeed(MOVE_RUN) * LiftLeft(bomb);
}

float BombLandsIn(BpcState const& st, Creature* bomb)
{
    return LiftLeft(bomb) + BombPeak(st, bomb) / bomb->GetSpeed(MOVE_WALK);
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

Creature* DutyBomb(BpcState const& st, Player* bot)
{
    auto const duty = st.bomb.find(bot->GetGUID());
    Creature* bomb = duty != st.bomb.end() ? bot->GetMap()->GetCreature(duty->second) : nullptr;
    return bomb && bomb->IsAlive() ? bomb : nullptr;
}

bool ApproachSpot(BpcState const& st, Player* bot, Creature* bomb, float clear, Position& spot)
{
    float const across = WindowAcross(st, bot, bomb, bot->GetPosition(), APPROACH_MARGIN);
    if (across <= 0.0f)
        return false;

    float const straight = bomb->GetAngle(bot);
    for (int8 turn = 0; turn < APPROACH_TURNS; ++turn)
        for (float const side : {1.0f, -1.0f})
        {
            float const angle = straight + side * APPROACH_TURN * turn;
            Position candidate;
            if (OnRoomFloor(bot, bomb->GetPositionX() + across * std::cos(angle),
                            bomb->GetPositionY() + across * std::sin(angle), candidate) &&
                !InVortex(st, candidate, clear) &&
                (!turn || bot->IsWithinLOS(candidate.GetPositionX(), candidate.GetPositionY(),
                                           candidate.GetPositionZ())))
            {
                spot = candidate;
                return true;
            }
        }

    return false;
}

float CastLeft(Player* member)
{
    int32 left = 0;
    for (CurrentSpellTypes const type : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
        if (Spell* cast = member->GetCurrentSpell(type))
            left = std::max(left, cast->GetCastTimeRemaining());

    return static_cast<float>(left) / IN_MILLISECONDS;
}

Player* PickShooter(BpcState const& st, std::vector<Player*> const& shooters, Creature* bomb)
{
    Player* inReach = nullptr;
    uint8 bestTier = 0;
    float nearest = 0.0f;
    Player* first = nullptr;
    float earliest = 0.0f;
    Player* melee = nullptr;
    float meleeGap = 0.0f;
    for (Player* member : shooters)
    {
        float const distance = member->GetExactDist2d(bomb);
        if (st.bomb.count(member->GetGUID()) || distance > BOMB_DUTY_RANGE)
            continue;

        if (!PlayerbotAI::IsRanged(member))
        {
            if (!melee || distance < meleeGap)
            {
                melee = member;
                meleeGap = distance;
            }

            continue;
        }

        if (distance <= WindowAcross(st, member, bomb, member->GetPosition(), APPROACH_MARGIN))
        {
            uint8 const tier = BombTier(member);
            if (!inReach || tier < bestTier || (tier == bestTier && distance < nearest))
            {
                inReach = member;
                bestTier = tier;
                nearest = distance;
            }

            continue;
        }

        Position spot;
        if (inReach || st.soak.count(member->GetGUID()) || BallChasing(st, member) ||
            !ApproachSpot(st, member, bomb, VORTEX_CLEAR, spot))
            continue;

        float const arrival = CastLeft(member) + member->GetExactDist2d(spot) / BOT_SPEED +
                              (member->getClass() == CLASS_HUNTER ? 0.0f : BOMB_FIRST_CAST_S);
        if (!first || arrival < earliest)
        {
            first = member;
            earliest = arrival;
        }
    }

    return inReach ? inReach : first ? first : melee;
}

bool ShotFlying(BpcState const& st, Player* bot, Creature* bomb)
{
    auto const itr = st.bombShots.find(bot->GetGUID());
    if (itr == st.bombShots.end() || itr->second.bomb != bomb->GetGUID())
        return false;

    uint32 const now = getMSTime();
    return static_cast<int32>(now + SHOT_END_SLACK_MS - itr->second.castEndMs) >= 0 &&
           static_cast<int32>(itr->second.landMs - now) > 0;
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
        if (!covered.count(bomb->GetGUID()))
            if (Player* shooter = PickShooter(st, shooters, bomb))
                st.bomb[shooter->GetGUID()] = bomb->GetGUID();
}

void TrackBombShots(BpcState& st, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_map<ObjectGuid, BombShot> shots;
    for (Player* member : members)
    {
        Creature* bomb = DutyBomb(st, member);
        if (!bomb)
            continue;

        Spell* cast = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (cast && cast->getState() == SPELL_STATE_PREPARING &&
            cast->m_targets.GetUnitTargetGUID() == bomb->GetGUID())
        {
            float const speed = cast->GetSpellInfo()->Speed;
            float const flight = speed > 0.0f ? member->GetExactDist(bomb) / speed * IN_MILLISECONDS : 0.0f;
            uint32 const end = now + static_cast<uint32>(std::max(0, cast->GetCastTimeRemaining()));
            shots[member->GetGUID()] = {bomb->GetGUID(), end, end + static_cast<uint32>(flight) + SHOT_LAND_SLACK_MS};
        }
        else if (ShotFlying(st, member, bomb))
            shots[member->GetGUID()] = st.bombShots[member->GetGUID()];
    }

    st.bombShots = std::move(shots);
}

Creature* ShotFor(BpcState const& st, Player* bot)
{
    Creature* bomb = DutyBomb(st, bot);
    if (!bomb)
        return nullptr;

    float lead = ShotReaches(bot, bomb) ? BOMB_SHOT_LEAD_S : BOMB_SHOOT_LEAD_S;
    if (!PlayerbotAI::IsRanged(bot))
        lead += bot->GetExactDist2d(bomb) / BOT_SPEED;

    return BombLandsIn(st, bomb) <= lead && BombPeak(st, bomb) <= BOMB_PEAK_MAX && !ShotFlying(st, bot, bomb)
               ? bomb
               : nullptr;
}

Creature* PetShotFor(BpcState const& st, Player* bot)
{
    auto const duty = st.petBomb.find(bot->GetGUID());
    Creature* bomb = duty != st.petBomb.end() ? bot->GetMap()->GetCreature(duty->second) : nullptr;
    return bomb && bomb->IsAlive() && BombLow(st, bomb, BOMB_SHOOT_LEAD_S) && BombPeak(st, bomb) <= BOMB_PEAK_MAX
               ? bomb
               : nullptr;
}

bool ShotReaches(Player* bot, Creature* bomb)
{
    return PlayerbotAI::IsRanged(bot) && bot->GetExactDist(bomb) <= ShotReach(bot);
}

bool ShotOutOfReach(BpcState const& st, Player* bot)
{
    Creature* shot = ShotFor(st, bot);
    return shot && !ShotReaches(bot, shot);
}

bool BombPlace(BpcState const& st, Player* bot, Position const* held, float clear, Position& spot)
{
    Creature* bomb = DutyBomb(st, bot);
    if (!bomb || !PlayerbotAI::IsRanged(bot) || (ShotReaches(bot, bomb) && ShotFor(st, bot)))
        return false;

    Position const from = bot->GetPosition();
    if (from.GetExactDist2d(bomb) <= WindowAcross(st, bot, bomb, from, held ? APPROACH_MARGIN : 0.0f))
        return false;

    if (held && held->GetExactDist2d(bomb) <= WindowAcross(st, bot, bomb, *held, 0.0f))
    {
        spot = *held;
        return true;
    }

    return ApproachSpot(st, bot, bomb, clear, spot);
}

bool ReachesDutyBomb(BpcState const& st, Player* bot, Position const& pos)
{
    Creature* bomb = DutyBomb(st, bot);
    return !bomb || !PlayerbotAI::IsRanged(bot) ||
           pos.GetExactDist2d(bomb) <= WindowAcross(st, bot, bomb, pos, 0.0f);
}

bool BombWalkFar(BpcState const& st, Player* bot)
{
    Creature* bomb = DutyBomb(st, bot);
    if (!bomb || !PlayerbotAI::IsRanged(bot) || st.soak.count(bot->GetGUID()) || BallChasing(st, bot) ||
        bomb->HasAura(SPELL_BPC_KINETIC_BOMB_KNOCKBACK) || !BombLow(st, bomb, BOMB_SHOOT_LEAD_S + BOMB_NITRO_LEAD_S))
        return false;

    return bot->GetExactDist2d(bomb) > WindowAcross(st, bot, bomb, bot->GetPosition(), 0.0f) + BOMB_NITRO_GAP;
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
