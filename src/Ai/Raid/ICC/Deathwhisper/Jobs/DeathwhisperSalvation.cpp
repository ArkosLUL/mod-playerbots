/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperSalvation.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "DeathwhisperBrake.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "DeathwhisperThreatDrop.h"
#include "RaidCombatHelpers.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ThreatManager.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 LDW_SALVATION_UPDATE_MS = 200;
constexpr uint32 LDW_SALVATION_TIMEOUT_MS = 3000;
constexpr uint32 SPELL_LDW_HAND_OF_SALVATION = 1038;
constexpr char const* LDW_SALVATION = "hand of salvation";
constexpr float LDW_SALVATION_STOP_SHARE = 0.9f;

using IcecrownHelpers::PlayerOf;

float CapShare(Player* member, std::vector<ObjectGuid> const& adds)
{
    float top = 0.0f;
    for (ObjectGuid const& guid : adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*member, guid);
        if (!add || !add->IsAlive() || !LdwCappedOnAdd(member, add, true))
            continue;

        float const held = add->GetThreatMgr().GetThreat(add->GetVictim());
        if (held > 0.0f)
            top = std::max(top, add->GetThreatMgr().GetThreat(member) / held);
    }

    return top;
}

float HeldShare(Player* member, Creature* boss, LdwState const& state)
{
    if (!member->IsAlive() || !IsRaidDpsBot(member) || IsDominated(member) ||
        member->HasAura(SPELL_LDW_HAND_OF_SALVATION))
        return 0.0f;

    float share = CapShare(member, state.adds);
    if (boss->HasAura(SPELL_LDW_MANA_BARRIER))
        return share;

    float const stop = LdwHerStopShare(member, boss);
    return stop >= LDW_SALVATION_STOP_SHARE && !LdwDropReady(member) ? std::max(share, stop) : share;
}

bool ReadySalvation(Player* paladin, Player* target)
{
    PlayerbotAI* paladinAI = GET_PLAYERBOT_AI(paladin);
    if (!paladinAI || paladin->HasUnitState(UNIT_STATE_CASTING))
        return false;

    uint32 const spellId = paladinAI->GetAiObjectContext()->GetValue<uint32>("spell id", LDW_SALVATION)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !CanPayFor(paladin, info))
        return false;

    float const range = paladin->GetSpellMaxRangeForTarget(target, info);
    return paladin->IsWithinDistInMap(target, range) && paladin->IsWithinLOSInMap(target) &&
           paladinAI->CanCastSpell(spellId, target);
}

bool DutyOn(LdwState const& state, ObjectGuid target)
{
    return std::any_of(state.salvationDuty.begin(), state.salvationDuty.end(),
                       [target](auto const& duty) { return duty.second == target; });
}

bool Busy(Player* member, LdwState const& state)
{
    ObjectGuid const guid = member->GetGUID();
    return state.salvationDuty.count(guid) || state.kickDuty.count(guid) || state.ccDuty.count(guid) ||
           state.purgeDuty.count(guid) || state.stunDuty.count(guid) || state.freeDuty.count(guid);
}
}

void LdwUpdateSalvations(PlayerbotAI* botAI, Creature* boss, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.salvationUpdatedMs && getMSTimeDiff(state.salvationUpdatedMs, now) < LDW_SALVATION_UPDATE_MS)
        return;
    state.salvationUpdatedMs = now;

    Player* bot = botAI->GetBot();
    std::vector<ObjectGuid> done;
    std::vector<ObjectGuid> timedOut;
    for (auto const& [holderGuid, targetGuid] : state.salvationDuty)
    {
        Player* holder = PlayerOf(bot, holderGuid);
        Player* target = PlayerOf(bot, targetGuid);
        auto const since = state.salvationSince.find(holderGuid);
        bool const stale =
            since == state.salvationSince.end() || getMSTimeDiff(since->second, now) > LDW_SALVATION_TIMEOUT_MS;
        if (!holder || !holder->IsAlive() || IsDominated(holder) || !target ||
            HeldShare(target, boss, state) <= 0.0f || stale ||
            LdwShadeLeadMs(holder, state).has_value())
            done.push_back(holderGuid);
        if (stale)
            timedOut.push_back(holderGuid);
    }

    for (ObjectGuid const& holder : done)
    {
        state.salvationDuty.erase(holder);
        state.salvationSince.erase(holder);
    }

    std::vector<Player*> const members = MembersOnMap(bot);
    std::vector<std::pair<float, Player*>> held;
    for (Player* member : members)
    {
        float const share = HeldShare(member, boss, state);
        if (share > 0.0f && !DutyOn(state, member->GetGUID()))
            held.emplace_back(share, member);
    }

    std::sort(held.begin(), held.end(), [](auto const& a, auto const& b) { return a.first > b.first; });
    for (auto const& entry : held)
    {
        Player* target = entry.second;
        Player* best = nullptr;
        for (Player* member : members)
        {
            if (member->getClass() != CLASS_PALADIN || !IsDutyBot(member) || IsDominated(member) ||
                Busy(member, state) ||
                std::find(timedOut.begin(), timedOut.end(), member->GetGUID()) != timedOut.end() ||
                LdwShadeLeadMs(member, state).has_value() || !ReadySalvation(member, target))
                continue;

            auto const rank = [target](Player* paladin)
            { return std::make_pair(IsTankPlayer(paladin), paladin->GetExactDist2d(target)); };
            if (!best || rank(member) < rank(best))
                best = member;
        }

        if (best)
        {
            state.salvationDuty[best->GetGUID()] = target->GetGUID();
            state.salvationSince[best->GetGUID()] = now;
        }
    }
}

Player* LdwSalvationDuty(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->salvationDuty.find(bot->GetGUID());
    if (duty == state->salvationDuty.end())
        return nullptr;

    Player* target = PlayerOf(bot, duty->second);
    Creature* boss = LdwBoss(botAI);
    return target && boss && HeldShare(target, boss, *state) > 0.0f && ReadySalvation(bot, target) ? target : nullptr;
}
}
