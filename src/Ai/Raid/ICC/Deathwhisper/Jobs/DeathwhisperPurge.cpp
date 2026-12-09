/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperPurge.h"

#include <algorithm>
#include <vector>

#include "DeathwhisperCommon.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 LDW_PURGE_UPDATE_MS = 200;
constexpr uint32 LDW_PURGE_TIMEOUT_MS = 3000;

using IcecrownHelpers::PlayerOf;

struct LdwPurgeSpell
{
    uint8 cls;
    char const* name;
};

constexpr LdwPurgeSpell LDW_PURGE_SPELLS[] = {
    {CLASS_SHAMAN, "purge"},
    {CLASS_MAGE, "spellsteal"},
    {CLASS_PRIEST, "dispel magic"},
    {CLASS_HUNTER, "tranquilizing shot"},
};

char const* ReadyPurge(Player* member, Unit* add)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    for (LdwPurgeSpell const& spell : LDW_PURGE_SPELLS)
    {
        if (spell.cls != member->getClass())
            continue;

        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", spell.name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(member, info) || info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        float const range = member->GetSpellMaxRangeForTarget(add, info);
        if (member->IsWithinCombatRange(add, range) && member->IsWithinLOSInMap(add) &&
            memberAI->CanCastSpell(spellId, add))
            return spell.name;
    }

    return nullptr;
}

bool Mighty(Creature* add) { return add && add->IsAlive() && add->HasAura(SPELL_LDW_VAMPIRIC_MIGHT); }

bool DutyOn(LdwState const& state, ObjectGuid add)
{
    return std::any_of(state.purgeDuty.begin(), state.purgeDuty.end(),
                       [add](auto const& duty) { return duty.second == add; });
}
}

void LdwUpdatePurges(PlayerbotAI* botAI, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.purgeUpdatedMs && getMSTimeDiff(state.purgeUpdatedMs, now) < LDW_PURGE_UPDATE_MS)
        return;
    state.purgeUpdatedMs = now;

    Player* bot = botAI->GetBot();
    std::vector<ObjectGuid> done;
    std::vector<ObjectGuid> timedOut;
    for (auto const& [holderGuid, addGuid] : state.purgeDuty)
    {
        Player* holder = PlayerOf(bot, holderGuid);
        Creature* add = ObjectAccessor::GetCreature(*bot, addGuid);
        auto const since = state.purgeSince.find(holderGuid);
        bool const stale = since == state.purgeSince.end() || getMSTimeDiff(since->second, now) > LDW_PURGE_TIMEOUT_MS;
        if (!holder || !holder->IsAlive() || IsDominated(holder) || !Mighty(add) || stale ||
            LdwShadeLeadMs(holder, state).has_value())
            done.push_back(holderGuid);
        if (stale)
            timedOut.push_back(holderGuid);
    }

    for (ObjectGuid const& holder : done)
    {
        state.purgeDuty.erase(holder);
        state.purgeSince.erase(holder);
    }

    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!Mighty(add) || DutyOn(state, guid))
            continue;

        Player* best = nullptr;
        for (Player* member : MembersOnMap(bot))
        {
            if (!IsDutyBot(member) || !member->IsAlive() || IsDominated(member) ||
                state.purgeDuty.count(member->GetGUID()) ||
                state.kickDuty.count(member->GetGUID()) || state.ccDuty.count(member->GetGUID()) ||
                state.mdDuty.count(member->GetGUID()) ||
                std::find(timedOut.begin(), timedOut.end(), member->GetGUID()) != timedOut.end() ||
                LdwShadeLeadMs(member, state).has_value() || !ReadyPurge(member, add))
                continue;

            auto const rank = [add](Player* player)
            { return std::make_pair(PlayerbotAI::IsHeal(player), player->GetExactDist2d(add)); };
            if (!best || rank(member) < rank(best))
                best = member;
        }

        if (best)
        {
            state.purgeDuty[best->GetGUID()] = guid;
            state.purgeSince[best->GetGUID()] = now;
        }
    }
}

Creature* LdwPurgeDuty(PlayerbotAI* botAI, char const*& spell)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->purgeDuty.find(bot->GetGUID());
    if (duty == state->purgeDuty.end())
        return nullptr;

    Creature* add = ObjectAccessor::GetCreature(*bot, duty->second);
    if (!Mighty(add))
        return nullptr;

    spell = ReadyPurge(bot, add);
    return spell ? add : nullptr;
}
}
