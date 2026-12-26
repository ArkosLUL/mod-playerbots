/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingState.h"

#include "Creature.h"
#include "LichKingStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccLichKing
{
namespace
{
constexpr uint32 STATE_STALE_MS = 1000;

bool Fresh(LkState const& st, uint32 now) { return st.scanned && getMSTimeDiff(st.scanMs, now) <= STATE_STALE_MS; }

bool Fresh(LateState const& st, uint32 now)
{
    return (st.platformScanned && getMSTimeDiff(st.platformScanMs, now) <= STATE_STALE_MS) ||
           (st.fmScanned && getMSTimeDiff(st.fmScanMs, now) <= STATE_STALE_MS);
}

LateState* LiveLateFind(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->GetInstanceId() || !GetLkBoss(botAI) || !IsLkLive(botAI))
        return nullptr;

    return lateStates.Find(bot->GetInstanceId());
}

LateBot* BotOf(LateState& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    return itr != st.bots.end() ? &itr->second : nullptr;
}
}

RaidInstanceState<LkState> lkStates;
RaidInstanceState<std::unordered_set<ObjectGuid>> lkRtiChecked;
RaidInstanceState<LateState> lateStates;

LkState const* LkStateOf(Player* bot)
{
    LkState const* st = bot && bot->GetInstanceId() ? lkStates.Find(bot->GetInstanceId()) : nullptr;
    return st && Fresh(*st, getMSTime()) ? st : nullptr;
}

LkState const* StateOf(PlayerbotAI* botAI, Creature** boss)
{
    Creature* unit = GetLkBoss(botAI);
    if (boss)
        *boss = unit;

    return unit ? LkStateOf(botAI->GetBot()) : nullptr;
}

LkState const* LiveStateOf(PlayerbotAI* botAI, Creature** boss)
{
    Creature* unit = nullptr;
    LkState const* st = StateOf(botAI, &unit);
    if (boss)
        *boss = unit;

    return st && IsLive(unit) ? st : nullptr;
}

LkBotState const* BotOf(LkState const& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    return itr != st.bots.end() ? &itr->second : nullptr;
}

LateState const* LateStateIn(uint32 instanceId)
{
    LateState const* st = instanceId ? lateStates.Find(instanceId) : nullptr;
    return st && Fresh(*st, getMSTime()) ? st : nullptr;
}

LateState const* LateStateOf(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->GetInstanceId() || !GetLkBoss(botAI))
        return nullptr;

    return LateStateIn(bot->GetInstanceId());
}

LateState const* LiveLateStateOf(PlayerbotAI* botAI, Creature** boss)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->GetInstanceId())
        return nullptr;

    Creature* unit = GetLkBoss(botAI);
    if (boss)
        *boss = unit;

    if (!unit || !IsLkLive(botAI))
        return nullptr;

    return LateStateIn(bot->GetInstanceId());
}

LateBot const* BotOf(LateState const& st, Player* bot)
{
    auto const itr = st.bots.find(bot->GetGUID());
    return itr != st.bots.end() ? &itr->second : nullptr;
}

void NoteLkAheadCast(PlayerbotAI* botAI, PredictiveHealing::HealAhead const& plan)
{
    Player* bot = botAI->GetBot();
    if (LkState* st = lkStates.Find(bot->GetInstanceId()))
        PredictiveHealing::NoteAheadCast(st->prediction, bot, plan);
}

void NoteLkSpikeCast(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer)
{
    Player* bot = botAI->GetBot();
    if (LkState* st = lkStates.Find(bot->GetInstanceId()))
        PredictiveHealing::NoteSpikeCast(st->prediction, bot, answer);
}

void NoteLkTrapDropped(PlayerbotAI* botAI)
{
    LateState* st = LiveLateFind(botAI);
    if (!st || st->trapper != botAI->GetBot()->GetGUID())
        return;

    st->trapDropped = true;
    if (LateBot* bs = BotOf(*st, botAI->GetBot()))
        bs->trapDue = false;
}

void NoteLkSacrificed(PlayerbotAI* botAI)
{
    LateState* st = LiveLateFind(botAI);
    if (!st || st->sacrificer != botAI->GetBot()->GetGUID())
        return;

    st->sacrificed = true;
}

void NoteLkEdgeCast(PlayerbotAI* botAI)
{
    LateState* st = LiveLateFind(botAI);
    LateBot* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    if (!bs)
        return;

    bs->edgeCast = 0;
    if (!bs->edge)
        bs->edgeBackMs = 0;
}

void NoteLkSiphonTaunt(PlayerbotAI* botAI, Unit* valkyr)
{
    LateState* st = LiveLateFind(botAI);
    if (!st || !valkyr)
        return;

    st->siphonTaunted[valkyr->GetGUID()] = getMSTime();
    NoteDerived(botAI->GetBot(), "lk.siphon", Counter(valkyr->GetGUID()));
}

void NoteLkValkyrControl(PlayerbotAI* botAI, Unit* valkyr, bool stun, uint32 spellId)
{
    LateState* st = LiveLateFind(botAI);
    if (!st || !valkyr)
        return;

    Player* bot = botAI->GetBot();
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    ControlCast const cast = {bot->GetGUID(), getMSTime(), info ? info->CalcCastTime(bot) : 0};
    (stun ? st->stunCast : st->slowCast)[valkyr->GetGUID()] = cast;
    if (auto const area = st->areaStun.find(bot->GetGUID()); stun && area != st->areaStun.end())
    {
        for (ObjectGuid const& guid : area->second)
            st->stunCast[guid] = cast;

        st->areaStun.erase(area);
    }

    (stun ? st->stunner : st->slower).erase(bot->GetGUID());
    st->hammerer.erase(bot->GetGUID());
    if (spellId == SPELL_HAMMER_OF_JUSTICE)
        st->hammered.insert(valkyr->GetGUID());
    if (spellId == SPELL_LK_INFERNO)
    {
        st->infernoWave = st->valkyrWave;
        st->inferno.erase(bot->GetGUID());
    }

    if (LateBot* bs = BotOf(*st, bot))
        bs->controlSpell = 0;
}
}
