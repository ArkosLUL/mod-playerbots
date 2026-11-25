/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingState.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
RaidInstanceState<LkState> lkStates;
RaidInstanceState<std::unordered_set<ObjectGuid>> lkRtiChecked;
RaidInstanceState<LateState> lateStates;

LkState* StateOf(PlayerbotAI* botAI, Creature** boss)
{
    Creature* unit = GetLkBoss(botAI);
    if (boss)
        *boss = unit;

    return unit ? lkStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

LkState* LiveStateOf(PlayerbotAI* botAI, Creature** boss)
{
    Creature* unit = nullptr;
    LkState* st = StateOf(botAI, &unit);
    if (boss)
        *boss = unit;

    return st && IsLive(unit) ? st : nullptr;
}

LkBotState const* BotOf(LkState const& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    return itr != st.bots.end() ? &itr->second : nullptr;
}

LateState* LateStateOf(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->GetInstanceId() || !GetLkBoss(botAI))
        return nullptr;

    return lateStates.Find(bot->GetInstanceId());
}

LateState* LiveLateStateOf(PlayerbotAI* botAI, Creature** boss)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->GetInstanceId())
        return nullptr;

    Creature* unit = GetLkBoss(botAI);
    if (boss)
        *boss = unit;

    if (!unit || !IsLkLive(botAI))
        return nullptr;

    return lateStates.Find(bot->GetInstanceId());
}

LateBot* BotOf(LateState& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    return itr != st.bots.end() ? &itr->second : nullptr;
}

LateBot const* BotOf(LateState const& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    return itr != st.bots.end() ? &itr->second : nullptr;
}
}
