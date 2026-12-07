/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutStands.h"

#include <cmath>
#include <vector>

#include "Creature.h"
#include "FestergutGoo.h"
#include "ICCSharedHelpers.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"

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
    spot = Position(ICC_FG_BOSS_SPOT.GetPositionX() + dx / length * reach,
                    ICC_FG_BOSS_SPOT.GetPositionY() + dy / length * reach, ICC_FG_BOSS_SPOT.GetPositionZ());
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

bool HolderParked(FgState const& state, Player* holder)
{
    auto const itr = state.stands.find(holder->GetGUID());
    return itr != state.stands.end() && itr->second.held && itr->second.id == STAND_DRAG && itr->second.parked;
}

bool SporeStand(FgState const& state, Player* bot, uint8& id, Position& spot, char const*& kind)
{
    if (state.wave.empty() || (!state.closeCarried && !state.farCarried))
        return false;

    auto const carried = state.carrier.find(bot->GetGUID());
    uint8 group = carried != state.carrier.end() ? carried->second : (IsCloseRole(bot) ? GROUP_CLOSE : GROUP_FAR);
    if (group == GROUP_CLOSE && !state.closeCarried)
        group = GROUP_FAR;
    else if (group == GROUP_FAR && !state.farCarried)
        group = GROUP_CLOSE;

    kind = group == GROUP_CLOSE ? "close" : "far";
    Shift const& shift = group == GROUP_CLOSE ? state.closeShift : state.farShift;
    if (shift.on)
    {
        id = STAND_SPORE_SHIFT;
        spot = shift.spot;
        return true;
    }

    ObjectGuid const on = group == GROUP_CLOSE ? state.closeOn : state.farOn;
    Player* anchorPlayer = on.IsEmpty() ? nullptr : ObjectAccessor::GetPlayer(*bot, on);
    if (anchorPlayer && (anchorPlayer == bot || !anchorPlayer->IsAlive() || !IccSameInstance(bot, anchorPlayer)))
        anchorPlayer = nullptr;

    Position const anchor = anchorPlayer ? anchorPlayer->GetPosition()
                                         : (group == GROUP_CLOSE ? ICC_FG_CLOSE_ANCHOR : ActiveFarAnchor(state));
    bool const centre = carried != state.carrier.end() && !anchorPlayer;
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
        return false;

    if (holder == bot && state.drag.Get())
    {
        id = STAND_DRAG;
        spot = state.dragSpot;
        kind = "drag";
        return true;
    }

    if (holder != bot && SporeStand(state, bot, id, spot, kind))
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

    if (id < 1 || id > FG_SLOT_COUNT || boss->GetExactDist2d(ICC_FG_BOSS_SPOT) > SLOT_DRIFT)
        return false;

    spot = ICC_FG_SLOTS[id - 1];
    kind = "slot";
    return true;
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
        dragging = !boss->movespline->Finalized() || (drift > FG_BOSS_SETTLED && !HolderParked(state, holder));
    else
        dragging = drift > FG_BOSS_DRIFT && DragSpot(boss, holder, state.dragSpot);

    state.drag = dragging ? 1 : 0;
}

void UpdateStand(FgState& state, Player* bot, Creature* boss)
{
    uint8 id = 0;
    Position spot;
    char const* kind = "none";
    bool const wanted = bot->IsAlive() && DesiredStand(state, bot, boss, id, spot, kind);
    NoteDerived(bot, "fg.stand", wanted ? kind : "none");

    Stand& stand = state.stands[bot->GetGUID()];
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

Stand const* HeldStand(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const itr = state->stands.find(botAI->GetBot()->GetGUID());
    return itr != state->stands.end() && itr->second.held ? &itr->second : nullptr;
}

bool IsFgHoldingStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool GetFgStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = HeldStand(botAI);
    if (!stand || stand->parked)
        return false;

    std::vector<Position> impacts;
    if (GetFgGoo(botAI, impacts) && !ClearOf(stand->spot, impacts, FG_GOO_CLEARANCE))
        return false;

    spot = stand->spot;
    return true;
}
}
