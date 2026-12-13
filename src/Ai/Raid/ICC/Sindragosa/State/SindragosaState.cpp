/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaState.h"

#include "Creature.h"
#include "SindragosaStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccSindragosa
{
RaidInstanceState<SgState> sgStates;
RaidInstanceState<std::unordered_set<ObjectGuid>> sgRtiChecked;

SgState const* StateOf(PlayerbotAI* botAI, Creature** boss)
{
    Creature* unit = GetSgBoss(botAI);
    if (boss)
        *boss = unit;

    return unit ? sgStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

SgState const* LiveStateOf(PlayerbotAI* botAI, Creature** boss)
{
    Creature* unit = nullptr;
    SgState const* st = StateOf(botAI, &unit);
    if (boss)
        *boss = unit;

    return st && unit->IsInCombat() ? st : nullptr;
}

SgBotState const* BotOf(SgState const& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    return itr != st.bots.end() ? &itr->second : nullptr;
}

TombInfo const* FindTomb(SgState const& st, ObjectGuid const& guid)
{
    for (TombInfo const& tomb : st.tombs)
        if (tomb.guid == guid)
            return &tomb;

    return nullptr;
}

TankRole RoleOf(SgState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    return itr != st.tank.end() ? static_cast<TankRole>(itr->second) : TankRole::None;
}

void NoteSgSwapTaunt(PlayerbotAI* botAI)
{
    Creature* boss = GetSgBoss(botAI);
    SgState* st = boss && boss->IsInCombat() ? sgStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
    if (!st || st->swapper != botAI->GetBot()->GetGUID())
        return;

    st->swapTaunted = true;
    st->swapTauntMs = getMSTime();
    st->swappedBreath = st->swapBreath;
}

void SetSgWalkBooked(PlayerbotAI* botAI, Position const& spot)
{
    Player* bot = botAI->GetBot();
    SgState* st = GetSgBoss(botAI) ? sgStates.Find(bot->GetInstanceId()) : nullptr;
    if (!st)
        return;

    auto const itr = st->bots.find(bot->GetGUID());
    if (itr != st->bots.end())
        itr->second.booked = spot;
}

bool GetSgWalkBooked(PlayerbotAI* botAI, Position& spot)
{
    SgState const* st = StateOf(botAI);
    SgBotState const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    if (!bs)
        return false;

    spot = bs->booked;
    return true;
}
}
