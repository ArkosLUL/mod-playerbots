/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionGrips.h"

#include <algorithm>
#include <tuple>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "HalionAdds.h"
#include "HalionBall.h"
#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Distance;

constexpr uint32 SPELL_DEATH_GRIP = 49576;
constexpr uint32 GRIP_CAST_MS = 2000;
constexpr uint32 GRIP_LASTS_MS = 5000;
constexpr uint32 GRIP_REST_MS = 5000;
constexpr float GRIP_NEAREST = 6.0f;
constexpr float GRIP_FARTHEST = 29.0f;
constexpr float IN_THE_BALL = 8.0f;
constexpr float TAUNT_REACH = 30.0f;
constexpr float TAKE_OVER_REACH = 20.0f;
constexpr float INFERNO_FEEDS = 16.0f;

bool GripReady(Player* player)
{
    return player->HasSpell(SPELL_DEATH_GRIP) && !player->GetSpellHistory()->HasCooldown(SPELL_DEATH_GRIP);
}

bool StandsInBall(HalionState const& state, Player* player)
{
    auto const mine = state.mine.find(player->GetGUID());
    bool const still = mine != state.mine.end() &&
                       (mine->second.step == HalionStep::None || mine->second.step == HalionStep::Stand);
    return still && !CarrierOf(state, player) && Distance(At(player), BallCentre(state)) <= IN_THE_BALL;
}

bool DealsDamage(HalionState const& state, Player* player)
{
    Duty const duty = DutyOf(state, player);
    return duty == Duty::OutsideDamage || duty == Duty::InsideDamage;
}

bool CanGrip(HalionState const& state, Player* player)
{
    return player->getClass() == CLASS_DEATH_KNIGHT && IsDutyBot(player) &&
           RealmOf(player) == HalionRealm::Physical && GripReady(player) && !player->IsNonMeleeSpellCast(false) &&
           !player->HasUnitState(UNIT_STATE_STUNNED) && StandsInBall(state, player);
}

bool TauntReady(Player* tank)
{
    return IsDutyBot(tank) && !tank->HasUnitState(UNIT_STATE_STUNNED) &&
           EncounterHelpers::ClassTauntReady(GET_PLAYERBOT_AI(tank));
}

bool CanTakeOver(HalionState const& state, Player* tank, Player* knight)
{
    return TauntReady(tank) && RealmOf(tank) == HalionRealm::Physical && !CarrierOf(state, tank) &&
           Distance(At(tank), At(knight)) <= TAKE_OVER_REACH;
}

std::vector<Point> InfernosUp(HalionState const& state)
{
    std::vector<Point> infernos;
    for (auto const& [guid, sighting] : state.sightings)
        if (sighting.entry == NPC_LIVING_INFERNO)
            infernos.push_back(sighting.at);

    return infernos;
}

ObjectGuid PickEmberFor(HalionState const& state, Player* knight, Player* tank)
{
    std::vector<Point> const infernos = InfernosUp(state);
    bool const own = knight == tank;
    bool const taunts = own && TauntReady(tank);
    Point const landing = At(knight);

    ObjectGuid best;
    std::tuple<bool, int32, float> bestKey;
    for (auto const& [guid, ember] : state.sightings)
    {
        if (ember.entry != NPC_LIVING_EMBER || !IsStrayEmber(state, ember))
            continue;

        float const out = Distance(landing, ember.at);
        if (out < GRIP_NEAREST || out > GRIP_FARTHEST || !RsHalionPlan::GripLeadsAway(ember.at, landing, infernos))
            continue;

        bool const fed = std::any_of(infernos.begin(), infernos.end(), [&at = ember.at](Point const& inferno)
                                     { return Distance(at, inferno) <= INFERNO_FEEDS; });
        bool const beyondTaunt = own ? !taunts : Distance(At(tank), ember.at) > TAUNT_REACH;
        if (!fed && !beyondTaunt)
            continue;

        std::tuple<bool, int32, float> const key(!fed, -static_cast<int32>(ember.stacks), out);
        if (!best.IsEmpty() && bestKey <= key)
            continue;

        Creature* unit = UnitOf(knight, guid);
        if (!unit || !knight->IsValidAttackTarget(unit) || !knight->IsWithinLOSInMap(unit))
            continue;

        best = guid;
        bestKey = key;
    }

    return best;
}

void DropGrip(HalionState& state, Player* bot, uint32 now)
{
    if (state.grip.empty())
        return;

    ObjectGuid const gripper = state.grip.begin()->first;
    ObjectGuid const ember = state.grip.begin()->second;
    Player* knight = PlayerOf(bot, gripper);
    auto const sighting = state.sightings.find(ember);
    bool const stray = sighting != state.sightings.end() && IsStrayEmber(state, sighting->second);
    bool const cast = knight && !GripReady(knight);
    uint32 const since = getMSTimeDiff(state.gripMs, now);
    if (knight && stray && UnitOf(bot, ember) && since < (cast ? GRIP_LASTS_MS : GRIP_CAST_MS))
        return;

    if (!cast && since >= GRIP_CAST_MS)
        state.gripRestMs = now;

    state.grip.erase(gripper);
}

void DealGrip(HalionState& state, Player* knight, Player* tank, uint32 now)
{
    ObjectGuid const ember = PickEmberFor(state, knight, tank);
    if (ember.IsEmpty())
        return;

    state.grip.Set(knight->GetGUID(), ember);
    state.gripMs = now;
}
}

void UpdateGrips(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    DropGrip(state, bot, now);
    bool const resting = state.gripRestMs && getMSTimeDiff(state.gripRestMs, now) < GRIP_REST_MS;
    Player* tank = state.embers && state.grip.empty() && !resting ? HolderOf(state, bot, Duty::EmberTank) : nullptr;
    if (!tank)
        return;

    if (CanGrip(state, tank))
        DealGrip(state, tank, tank, now);

    for (Player* member : members)
        if (state.grip.empty() && DealsDamage(state, member) && CanGrip(state, member) &&
            CanTakeOver(state, tank, member))
            DealGrip(state, member, tank, now);
}

Creature* GetHalionGripTarget(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state)
        return nullptr;

    auto const dealt = state->grip.find(bot->GetGUID());
    Creature* ember = dealt != state->grip.end() && GripReady(bot) ? UnitOf(bot, dealt->second) : nullptr;
    return ember && botAI->CanCastSpell(SPELL_DEATH_GRIP, ember) ? ember : nullptr;
}

Creature* GrippedEmber(HalionState const& state, Player* tank)
{
    if (state.grip.empty())
        return nullptr;

    Player* knight = PlayerOf(tank, state.grip.begin()->first);
    Creature* ember = knight && knight != tank && !GripReady(knight) ? UnitOf(tank, state.grip.begin()->second)
                                                                     : nullptr;
    return ember && ember->GetVictim() == knight ? ember : nullptr;
}
}
