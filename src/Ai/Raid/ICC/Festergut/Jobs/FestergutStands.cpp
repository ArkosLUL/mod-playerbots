/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutStands.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "FestergutGoo.h"
#include "FestergutSpores.h"
#include "ICCSharedHelpers.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "PetDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccFestergut
{
namespace
{
constexpr float SLOT_DRIFT = 10.0f;

bool DragSpot(Creature* boss, Player* holder, Position& spot)
{
    float const dx = ICC_FG_BOSS_SPOT.GetPositionX() - boss->GetPositionX();
    float const dy = ICC_FG_BOSS_SPOT.GetPositionY() - boss->GetPositionY();
    float const length = std::sqrt(dx * dx + dy * dy);
    if (length < 0.1f)
        return false;

    float const reach = boss->GetCombatReach() + holder->GetCombatReach() + CONTACT_DISTANCE;
    float const aimed = reach - (FG_DRAG_CATCH_UP * length + FG_DRAG_OVERSHOOT) / (1.0f + FG_DRAG_CATCH_UP);
    float const lead = std::max({aimed, reach + FG_DRAG_PULL - length, 0.0f});
    spot = Position(ICC_FG_BOSS_SPOT.GetPositionX() + dx / length * lead,
                    ICC_FG_BOSS_SPOT.GetPositionY() + dy / length * lead, ICC_FG_BOSS_SPOT.GetPositionZ());
    return true;
}

Position RingSpot(Position const& anchor, ObjectGuid guid)
{
    float const angle = static_cast<float>(guid.GetCounter() % 16) * static_cast<float>(M_PI) / 8.0f;
    return Position(anchor.GetPositionX() + std::cos(angle) * FG_SPORE_RING,
                    anchor.GetPositionY() + std::sin(angle) * FG_SPORE_RING, anchor.GetPositionZ());
}

constexpr uint8 STAND_SPORE_CENTRE = 200;
constexpr uint8 STAND_SPORE_RING = 201;
constexpr uint8 STAND_SPORE_SHIFT = 202;
constexpr uint8 STAND_DRAG = 203;
constexpr uint8 STAND_OPENING = 204;
constexpr uint8 STAND_GAS = 205;
constexpr uint8 STAND_GASSED = 206;
constexpr uint8 STAND_VICTIM = 207;

constexpr float GAS_SWEEP = 8.0f;
constexpr int32 GAS_REJOIN_MS = 3000;
constexpr uint32 GAS_PENDING_MS = 2500;
constexpr int32 GAS_PENDING_LEFT_MS = 6000;

bool HolderParked(FgState const& state, Player* holder)
{
    auto const itr = state.stands.find(holder->GetGUID());
    return itr != state.stands.end() && itr->second.held && itr->second.id == STAND_DRAG && itr->second.parked;
}

bool SporeStand(FgState const& state, Player* bot, uint8& id, Position& spot, char const*& kind)
{
    static constexpr char const* KINDS[FG_SPORE_GROUPS] = {"close", "far", "far2"};

    if (state.wave.empty())
        return false;

    auto const carried = state.carrier.find(bot->GetGUID());
    uint8 const group = StackGroup(state, carried != state.carrier.end() ? carried->second : SporeGroupOf(state, bot));
    if (!group)
        return false;

    kind = KINDS[group - 1];
    SporeStack const& stack = state.stacks[group - 1];
    if (stack.shift.on)
    {
        id = STAND_SPORE_SHIFT;
        spot = stack.shift.spot;
        return true;
    }

    Player* anchorPlayer = stack.on.IsEmpty() ? nullptr : ObjectAccessor::GetPlayer(*bot, stack.on);
    if (anchorPlayer && (anchorPlayer == bot || !anchorPlayer->IsAlive() || !IccSameInstance(bot, anchorPlayer)))
        anchorPlayer = nullptr;

    Position const anchor = anchorPlayer ? anchorPlayer->GetPosition() : SporeAnchor(state, group);
    bool const centre = !anchorPlayer && (carried != state.carrier.end() || SeatedOn(state, bot, anchor));
    id = centre ? STAND_SPORE_CENTRE : STAND_SPORE_RING;
    spot = centre ? anchor : RingSpot(anchor, bot->GetGUID());
    return true;
}

bool DesiredStand(FgState const& state, Player* bot, Creature* boss, uint8& id, Position& spot, char const*& kind)
{
    if (!IsDutyBot(bot))
        return false;

    Unit* holder = boss->GetVictim();
    if (holder == bot && !IsTankPlayer(bot))
    {
        if (state.petsFree.Get())
            return false;

        auto const held = state.stands.find(bot->GetGUID());
        bool const latched = held != state.stands.end() && held->second.held && held->second.id == STAND_VICTIM;
        id = STAND_VICTIM;
        spot = latched ? held->second.spot : bot->GetPosition();
        kind = "victim";
        return true;
    }

    if (holder == bot && state.drag.Get())
    {
        id = STAND_DRAG;
        spot = state.dragSpot;
        kind = "drag";
        return true;
    }

    auto const gas = state.gasSteps.find(bot->GetGUID());
    if (holder != bot && gas != state.gasSteps.end())
    {
        id = STAND_GAS;
        spot = gas->second;
        kind = "gas";
        return true;
    }

    auto const cloud = state.gasClouds.find(bot->GetGUID());
    bool const gassed = cloud != state.gasClouds.end() && !state.carrier.count(bot->GetGUID());
    if (holder != bot && gassed && !IsCloseRole(bot))
    {
        id = STAND_GASSED;
        spot = cloud->second;
        kind = "gassed";
        return true;
    }

    if (holder != bot && !gassed && SporeStand(state, bot, id, spot, kind))
        return true;

    auto const held = state.slot.find(bot->GetGUID());
    if (held == state.slot.end())
        return false;

    id = held->second;
    if (id >= FG_STAND_TANK && id < FG_STAND_TANK + FG_TANK_SPOTS)
    {
        spot = ICC_FG_TANK_SPOTS[id - FG_STAND_TANK];
        kind = "tank";
        return true;
    }

    if (id == FG_STAND_LEG)
    {
        if (boss->GetExactDist2d(ICC_FG_BOSS_SPOT) > FG_BOSS_DRIFT)
            return false;

        spot = ICC_FG_LEGS[state.leg.Get() == 2 ? 1 : 0];
        kind = "leg";
        return true;
    }

    if (id < 1 || id > FG_SLOT_COUNT)
        return false;

    spot = ICC_FG_SLOTS[id - 1];
    if (boss->GetExactDist2d(ICC_FG_BOSS_SPOT) > SLOT_DRIFT && (state.petsFree.Get() || InFgReach(boss, bot, spot)))
        return false;

    kind = "slot";
    return true;
}

float OpeningClearance(Creature* boss, Player* bot)
{
    return boss->GetAggroRange(bot) + boss->m_CombatDistance + FG_OPENING_MARGIN;
}

float OpeningPathClearance(Creature* boss, Player* bot)
{
    float clearance = OpeningClearance(boss, bot);
    for (Unit* minion : bot->m_Controlled)
    {
        if (!minion || !minion->IsAlive() || !minion->IsCreature() || minion->IsTotem() ||
            minion->GetCreatureType() == CREATURE_TYPE_NON_COMBAT_PET)
            continue;

        clearance = std::max(clearance, boss->GetAggroRange(minion) + boss->m_CombatDistance +
                                            minion->GetCombatReach() + PET_FOLLOW_DIST + FG_OPENING_PET_MARGIN);
    }

    return clearance;
}

bool PathClear(Creature* boss, Position const& from, Position const& to, float clearance)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const lengthSq = dx * dx + dy * dy;
    float const along =
        lengthSq > 0.0f ? std::clamp(((boss->GetPositionX() - from.GetPositionX()) * dx +
                                      (boss->GetPositionY() - from.GetPositionY()) * dy) / lengthSq,
                                     0.0f, 1.0f)
                        : 0.0f;
    Position const nearest(from.GetPositionX() + dx * along, from.GetPositionY() + dy * along, from.GetPositionZ());
    return boss->GetExactDist2d(nearest) >= clearance;
}

bool OpeningStand(FgState const& state, PlayerbotAI* botAI, Creature* boss, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (!state.openingReady || !bot->IsAlive() || !IsDutyBot(bot) || !FgLeaderInRoom(botAI))
        return false;

    auto const held = state.slot.find(bot->GetGUID());
    if (held == state.slot.end() || held->second < 1 || held->second > FG_SLOT_COUNT)
        return false;

    Position const& slot = ICC_FG_SLOTS[held->second - 1];
    Position const from = bot->GetPosition();
    if (boss->GetExactDist2d(slot) < OpeningClearance(boss, bot))
        return false;

    float const clearance = OpeningPathClearance(boss, bot);
    if (PathClear(boss, from, slot, clearance))
    {
        spot = slot;
        return true;
    }

    float left = from.GetExactDist2d(slot);
    bool routed = false;
    for (Position const& via : ICC_FG_SLOTS)
    {
        float const rest = via.GetExactDist2d(slot);
        if (rest < left && PathClear(boss, from, via, clearance))
        {
            left = rest;
            spot = via;
            routed = true;
        }
    }

    return routed;
}

void UpdateGasStep(FgState& state, Player* bot, Creature* boss)
{
    ObjectGuid const guid = bot->GetGUID();
    std::vector<EncounterHelpers::HazardCircle> clouds;
    if (bot->IsAlive() && IsDutyBot(bot) && !IsTankPlayer(bot) && state.gasStepsOpen && boss->GetVictim() != bot &&
        !state.gasClouds.count(guid))
        for (auto const& cloud : state.gasClouds)
            clouds.emplace_back(cloud.second, FG_GAS_KEEPOUT);

    auto const clear = [&clouds](Position const& spot)
    {
        return std::none_of(clouds.begin(), clouds.end(), [&spot](EncounterHelpers::HazardCircle const& cloud)
                            { return cloud.first.GetExactDist2d(spot) < cloud.second; });
    };

    auto const step = state.gasSteps.find(guid);
    bool const stepping = step != state.gasSteps.end();
    if (clouds.empty() || (stepping && clear(step->second)) || (!stepping && clear(bot->GetPosition())))
    {
        if (clouds.empty() && stepping)
            state.gasSteps.erase(step);
        return;
    }

    Position const prefer = bot->GetPosition();
    EncounterHelpers::HazardSweepCache sweep;
    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(
        bot, clouds, GAS_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f, &prefer, {}, &sweep);
    if (spot == Position())
        state.gasSteps.erase(guid);
    else
        state.gasSteps[guid] = spot;
}

void HoldStand(Stand& stand, Player* bot, bool wanted, uint8 id, Position const& spot)
{
    if (!wanted)
    {
        stand.held = false;
        return;
    }

    if (!stand.held || stand.id != id)
    {
        stand.id = id;
        stand.held = true;
        stand.parked = false;
    }

    stand.spot = spot;
    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= FG_STAND_UNPARK : distance <= FG_STAND_PARK;
}
}

void UpdateDrag(FgState& state, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    float const drift = boss->GetExactDist2d(ICC_FG_BOSS_SPOT);
    bool dragging = state.drag.Get() != 0;
    if (!holder || !IsDutyBot(holder) || !IsTankPlayer(holder) || !state.wave.empty())
        dragging = false;
    else if (dragging)
        dragging = !boss->movespline->Finalized() ||
                   (drift > FG_BOSS_SETTLED && (!HolderParked(state, holder) || boss->IsMovementPreventedByCasting()));
    else
        dragging = drift > FG_BOSS_DRIFT && DragSpot(boss, holder, state.dragSpot);

    state.drag = dragging ? 1 : 0;
}

void UpdateGasClouds(FgState& state, Creature* boss, std::vector<Player*> const& members)
{
    uint32 const gas = sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_VILE_GAS, boss);
    std::unordered_map<ObjectGuid, Position> clouds;
    int32 gasLeft = 0;
    for (Player* member : members)
    {
        if (!member->IsAlive())
            continue;

        Aura const* cloud = member->GetAura(gas);
        if (!cloud)
            continue;

        gasLeft = std::max(gasLeft, cloud->GetDuration());
        auto const seen = state.gasClouds.find(member->GetGUID());
        clouds.emplace(member->GetGUID(), seen != state.gasClouds.end() ? seen->second : member->GetPosition());
    }

    if (!state.gasPending.IsEmpty() && !clouds.count(state.gasPending) &&
        getMSTimeDiff(state.gasPendingMs, getMSTime()) <= GAS_PENDING_MS)
    {
        clouds.emplace(state.gasPending, state.gasPendingAt);
        gasLeft = std::max(gasLeft, GAS_PENDING_LEFT_MS);
    }

    state.gasClouds = std::move(clouds);
    int32 const sporeLeft = SporeLeftMs(members);
    state.gasStepsOpen = sporeLeft < 0 || gasLeft + GAS_REJOIN_MS <= sporeLeft;
}

void UpdateStand(FgState& state, Player* bot, Creature* boss)
{
    UpdateGasStep(state, bot, boss);
    uint8 id = 0;
    Position spot;
    char const* kind = "none";
    bool const wanted = bot->IsAlive() && DesiredStand(state, bot, boss, id, spot, kind);
    NoteDerived(bot, "fg.stand", wanted ? kind : "none");
    HoldStand(state.stands[bot->GetGUID()], bot, wanted, id, spot);
}

void UpdateOpeningStand(FgState& state, PlayerbotAI* botAI, Creature* boss)
{
    Position spot;
    bool const wanted = OpeningStand(state, botAI, boss, spot);
    HoldStand(state.stands[botAI->GetBot()->GetGUID()], botAI->GetBot(), wanted, STAND_OPENING, spot);
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    if (!state)
        state = OpeningState(botAI);

    if (!state)
        return nullptr;

    auto const itr = state->stands.find(botAI->GetBot()->GetGUID());
    return itr != state->stands.end() && itr->second.held ? &itr->second : nullptr;
}

bool IsFgHoldingStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool IsFgInSporeStack(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand &&
           (stand->id == STAND_SPORE_CENTRE || stand->id == STAND_SPORE_RING || stand->id == STAND_SPORE_SHIFT);
}

bool IsFgVictimHalt(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && stand->id == STAND_VICTIM && stand->parked && botAI->GetBot()->isMoving();
}

bool GetFgStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = HeldStand(botAI);
    if (!stand || (stand->parked && !IsFgVictimHalt(botAI)) || IsFgGasHeld(botAI))
        return false;

    std::vector<Position> impacts;
    if (GetFgGoo(botAI, impacts) && !ClearOf(stand->spot, impacts, FG_GOO_CLEARANCE))
        return GetFgGooWait(botAI, spot);

    spot = stand->spot;
    return true;
}

bool IsFgOpeningReady(PlayerbotAI* botAI)
{
    FgState const* state = OpeningState(botAI);
    return state && state->openingReady;
}

bool IsFgOpeningStill(PlayerbotAI* botAI)
{
    FgState const* state = OpeningState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !state->openingReady || !IsDutyBot(bot) || !FgLeaderInRoom(botAI) || HeldStand(botAI))
        return false;

    Creature* boss = GetFgIdleBoss(botAI);
    return bot->GetVictim() != boss &&
           botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() != boss;
}

bool IsFgNitroWalk(PlayerbotAI* botAI, Position const& spot)
{
    Creature* boss = GetFgBoss(botAI);
    Player* bot = botAI->GetBot();
    return boss && boss->GetVictim() != bot && bot->GetExactDist2d(spot) > FG_NITRO_FROM;
}
}
