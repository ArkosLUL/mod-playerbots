/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusState.h"

#include "BaltharusStateWrite.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "Timer.h"

namespace RsBaltharus
{
RaidInstanceState<BaltharusState> baltharusStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;

BaltharusState* FindState(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    return baltharusStates.Find(bot->GetInstanceId());
}
}

BaltharusState const* StateOf(Player* bot)
{
    BaltharusState const* state = FindState(bot);
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? state : nullptr;
}

void ResetBaltharus(PlayerbotAI* botAI) { baltharusStates.Reset(botAI->GetBot()->GetInstanceId()); }

std::unordered_map<ObjectGuid, MarkInfo> const& BrandMarks(Player* bot)
{
    static std::unordered_map<ObjectGuid, MarkInfo> const none;
    BaltharusState const* state = StateOf(bot);
    return state ? state->marks : none;
}

MarkInfo const* BrandMarkOf(Player* bot, ObjectGuid guid)
{
    std::unordered_map<ObjectGuid, MarkInfo> const& marks = BrandMarks(bot);
    auto it = marks.find(guid);
    return it != marks.end() ? &it->second : nullptr;
}

void OpenBrandMark(Player* self)
{
    BaltharusState* state = FindState(self);
    if (!state)
        return;

    for (auto it = state->marks.begin(); it != state->marks.end();)
    {
        Player* owner = ObjectAccessor::FindPlayer(it->first);
        if (!owner || !owner->HasAura(SPELL_ENERVATING_BRAND))
            it = state->marks.erase(it);
        else
            ++it;
    }

    if (self->HasAura(SPELL_ENERVATING_BRAND))
        state->marks.try_emplace(self->GetGUID());
}

void SetBrandDest(Player* self, float x, float y, float z)
{
    if (BaltharusState* state = FindState(self))
        state->marks[self->GetGUID()] = {x, y, z, true, false};
}

void BrandDestReached(Player* self)
{
    if (BaltharusState* state = FindState(self))
        state->marks[self->GetGUID()].reached = true;
}
}
