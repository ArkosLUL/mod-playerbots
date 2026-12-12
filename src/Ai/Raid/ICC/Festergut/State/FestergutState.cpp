/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutState.h"

#include "Creature.h"
#include "FestergutStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccFestergut
{
RaidInstanceState<FgState> fgStates;

FgState const* LiveState(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->GetInstanceId() && GetFgBoss(botAI) ? fgStates.Find(bot->GetInstanceId()) : nullptr;
}

FgState const* OpeningState(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->GetInstanceId() && GetFgIdleBoss(botAI) ? fgStates.Find(bot->GetInstanceId()) : nullptr;
}

Position const* FarAnchors(FgState const& state, uint8 group)
{
    if (group == GROUP_FAR2)
        return ICC_FG_SPLIT_ANCHORS[1];

    return state.split ? ICC_FG_SPLIT_ANCHORS[0] : ICC_FG_FAR_ANCHORS;
}

Position const& SporeAnchor(FgState const& state, uint8 group)
{
    if (group == GROUP_CLOSE)
        return ICC_FG_CLOSE_ANCHOR;

    uint8 const flip = group == GROUP_FAR2 ? state.farAnchor2.Get() : state.farAnchor.Get();
    return FarAnchors(state, group)[flip == 2 ? 1 : 0];
}

uint8 SporeGroupOf(FgState const& state, Player* member)
{
    if (IsCloseRole(member))
        return GROUP_CLOSE;

    if (!state.split)
        return GROUP_FAR;

    auto const held = state.slot.find(member->GetGUID());
    bool const slotted = held != state.slot.end() && held->second >= 1 && held->second <= FG_SLOT_COUNT;
    if (slotted && held->second == FG_SOUTH_AXIS_SLOT)
        return GROUP_FAR;

    Position const at = slotted ? ICC_FG_SLOTS[held->second - 1] : member->GetPosition();
    return at.GetPositionX() < ICC_FG_BOSS_SPOT.GetPositionX() ? GROUP_FAR : GROUP_FAR2;
}

uint8 StackGroup(FgState const& state, uint8 group)
{
    static constexpr uint8 order[FG_SPORE_GROUPS][FG_SPORE_GROUPS] = {
        {GROUP_CLOSE, GROUP_FAR, GROUP_FAR2},
        {GROUP_FAR, GROUP_FAR2, GROUP_CLOSE},
        {GROUP_FAR2, GROUP_FAR, GROUP_CLOSE},
    };

    if (group < GROUP_CLOSE || group > FG_SPORE_GROUPS)
        return 0;

    for (uint8 pick : order[group - 1])
        if (state.stacks[pick - 1].carried)
            return pick;

    return 0;
}

bool SeatedOn(FgState const& state, Player* member, Position const& anchor)
{
    auto const held = state.slot.find(member->GetGUID());
    return held != state.slot.end() && held->second >= 1 && held->second <= FG_SLOT_COUNT &&
           ICC_FG_SLOTS[held->second - 1].GetExactDist2d(anchor) < FG_STAND_PARK;
}

void NoteFgTankDefensive(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    FgState* state = boss && bot->GetInstanceId() ? fgStates.Find(bot->GetInstanceId()) : nullptr;
    if (state && boss->GetVictim() == bot && BlightStacks(boss) >= FG_BLIGHT_MINOR)
        state->minorSpent[bot->GetGUID()] = state->blightCycle;
}
}
