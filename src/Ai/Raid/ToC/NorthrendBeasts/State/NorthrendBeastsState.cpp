/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NorthrendBeastsState.h"

#include "NorthrendBeastsStateWrite.h"

namespace ToCNorthrendBeasts
{
RaidInstanceState<BeastsFight> beastsFights;

BeastsFight const* FightOf(Player* bot)
{
    return bot && bot->FindMap() && bot->GetInstanceId() ? beastsFights.Find(bot->GetInstanceId()) : nullptr;
}

BeastsMine& MineOf(Player* bot) { return beastsFights.For(bot->GetInstanceId()).mine[bot->GetGUID()]; }

JormungarsMine* WormMineOf(Player* bot)
{
    return WormsOf(bot) ? &beastsFights.For(bot->GetInstanceId()).worms.mine[bot->GetGUID()] : nullptr;
}

uint32 GetBeastsStageMask(PlayerbotAI* botAI)
{
    BeastsState const* state = botAI ? FreshPart(botAI->GetBot(), &BeastsFight::beasts) : nullptr;
    return state ? state->stage.Get() : 0;
}
}
