/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperShadeEscape.h"

#include <algorithm>
#include <iterator>
#include <tuple>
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
constexpr uint32 LDW_FREE_UPDATE_MS = 100;
constexpr uint32 LDW_FREE_TIMEOUT_MS = 1500;
constexpr float LDW_ESCAPE_REACH = 9.0f;
constexpr uint32 SPELL_LDW_FORBEARANCE = 25771;
constexpr uint32 SPELL_LDW_HYPOTHERMIA = 41425;
constexpr uint32 SPELL_LDW_ICE_BLOCK = 45438;

using IcecrownHelpers::PlayerOf;

struct LdwClassSpell
{
    uint8 cls;
    char const* name;
};

constexpr LdwClassSpell LDW_FREE_SPELLS[] = {
    {CLASS_PALADIN, "hand of freedom"}, {CLASS_PALADIN, "cleanse"}, {CLASS_PRIEST, "dispel magic"}};

constexpr LdwClassSpell LDW_UNROOTED_ESCAPES[] = {{CLASS_HUNTER, "feign death"}, {CLASS_ROGUE, "vanish"}};

uint32 VolleyId(Unit* boss) { return sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_FROSTBOLT_VOLLEY, boss); }

Player* SlowedVictim(Creature* shade, uint32 volleyId)
{
    if (!shade || !shade->IsAlive() || shade->HasUnitState(UNIT_STATE_STUNNED))
        return nullptr;

    Unit* victim = shade->GetVictim();
    Player* player = victim ? victim->ToPlayer() : nullptr;
    return player && player->IsAlive() && !IsDominated(player) && player->HasAura(volleyId) ? player : nullptr;
}

uint32 ReadySpell(PlayerbotAI* memberAI, Player* member, char const* name, Unit* target)
{
    uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !CanPayFor(member, info))
        return 0;

    float const range = member->GetSpellMaxRangeForTarget(target, info);
    if (target != member && (!member->IsWithinDistInMap(target, range) || !member->IsWithinLOSInMap(target)))
        return 0;

    return memberAI->CanCastSpell(spellId, target) ? spellId : 0;
}

char const* ReadyFree(Player* member, Player* target, size_t* order = nullptr)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    for (size_t i = 0; i < std::size(LDW_FREE_SPELLS); ++i)
    {
        LdwClassSpell const& free = LDW_FREE_SPELLS[i];
        if (free.cls != member->getClass() || !ReadySpell(memberAI, member, free.name, target))
            continue;

        if (order)
            *order = i;
        return free.name;
    }

    return nullptr;
}

bool FreeDutyOn(LdwState const& state, ObjectGuid target)
{
    return std::any_of(state.freeDuty.begin(), state.freeDuty.end(),
                       [target](auto const& duty) { return duty.second == target; });
}

bool FreeBusy(Player* member, LdwState const& state)
{
    ObjectGuid const guid = member->GetGUID();
    return state.freeDuty.count(guid) || state.kickDuty.count(guid) || state.ccDuty.count(guid) ||
           state.purgeDuty.count(guid) || state.salvationDuty.count(guid) || state.stunDuty.count(guid) ||
           state.snareDuty.count(guid);
}
}

void LdwUpdateShadeFrees(PlayerbotAI* botAI, Creature* boss, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.freeUpdatedMs && getMSTimeDiff(state.freeUpdatedMs, now) < LDW_FREE_UPDATE_MS)
        return;
    state.freeUpdatedMs = now;

    Player* bot = botAI->GetBot();
    uint32 const volleyId = VolleyId(boss);
    std::vector<Player*> victims;
    for (ObjectGuid const& guid : state.shades)
    {
        Player* victim = SlowedVictim(ObjectAccessor::GetCreature(*bot, guid), volleyId);
        if (victim && std::find(victims.begin(), victims.end(), victim) == victims.end())
            victims.push_back(victim);
    }

    std::vector<ObjectGuid> done;
    std::vector<ObjectGuid> timedOut;
    for (auto const& [holderGuid, targetGuid] : state.freeDuty)
    {
        Player* holder = PlayerOf(bot, holderGuid);
        Player* target = PlayerOf(bot, targetGuid);
        auto const since = state.freeSince.find(holderGuid);
        bool const stale = since == state.freeSince.end() || getMSTimeDiff(since->second, now) > LDW_FREE_TIMEOUT_MS;
        bool const wanted = target && std::find(victims.begin(), victims.end(), target) != victims.end();
        if (!holder || !holder->IsAlive() || IsDominated(holder) || !wanted || stale)
            done.push_back(holderGuid);
        if (stale)
            timedOut.push_back(holderGuid);
    }

    for (ObjectGuid const& holder : done)
    {
        state.freeDuty.erase(holder);
        state.freeSince.erase(holder);
    }

    if (victims.empty())
        return;

    std::vector<Player*> const members = MembersOnMap(bot);
    for (Player* victim : victims)
    {
        if (FreeDutyOn(state, victim->GetGUID()))
            continue;

        Player* best = nullptr;
        std::tuple<bool, bool, size_t, float> bestKey;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || IsDominated(member) || FreeBusy(member, state) ||
                std::find(timedOut.begin(), timedOut.end(), member->GetGUID()) != timedOut.end() ||
                (member != victim && LdwShadeLeadMs(member, state).has_value()))
                continue;

            size_t order = 0;
            if (!ReadyFree(member, victim, &order))
                continue;

            auto const key = std::make_tuple(member != victim, IsTankPlayer(member), order, member->GetExactDist2d(victim));
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
        {
            state.freeDuty[best->GetGUID()] = victim->GetGUID();
            state.freeSince[best->GetGUID()] = now;
        }
    }
}

Player* LdwShadeFreeDuty(PlayerbotAI* botAI, char const*& spell)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    LdwState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state)
        return nullptr;

    auto const duty = state->freeDuty.find(bot->GetGUID());
    if (duty == state->freeDuty.end())
        return nullptr;

    Player* target = PlayerOf(bot, duty->second);
    if (!target || !target->IsAlive() || !target->HasAura(VolleyId(boss)))
        return nullptr;

    spell = ReadyFree(bot, target);
    return spell ? target : nullptr;
}

char const* LdwShadeEscapeSpell(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsDutyBot(bot) || IsTankPlayer(bot) || IsDominated(bot))
        return nullptr;

    Creature* shade = LdwShadeChasing(botAI);
    if (!shade || shade->HasUnitState(UNIT_STATE_STUNNED) || bot->GetExactDist2d(shade) > LDW_ESCAPE_REACH)
        return nullptr;

    switch (bot->getClass())
    {
        case CLASS_PALADIN:
            return !bot->HasAura(SPELL_LDW_FORBEARANCE) && ReadySpell(botAI, bot, "divine shield", bot)
                       ? "divine shield"
                       : nullptr;
        case CLASS_MAGE:
            return !bot->HasAura(SPELL_LDW_HYPOTHERMIA) && ReadySpell(botAI, bot, "ice block", bot) ? "ice block"
                                                                                                    : nullptr;
        default:
            break;
    }

    if (shade->HasUnitState(UNIT_STATE_ROOT))
        return nullptr;

    for (LdwClassSpell const& escape : LDW_UNROOTED_ESCAPES)
        if (escape.cls == bot->getClass() && ReadySpell(botAI, bot, escape.name, bot))
            return escape.name;

    return nullptr;
}

void LdwEndIceBlock(Player* bot, LdwState& state)
{
    if (!state.iceBlocked.count(bot->GetGUID()))
        return;

    if (bot->HasAura(SPELL_LDW_ICE_BLOCK))
    {
        bool const chased = std::any_of(state.shades.begin(), state.shades.end(),
                                        [bot](ObjectGuid guid)
                                        {
                                            Creature* shade = ObjectAccessor::GetCreature(*bot, guid);
                                            return shade && shade->IsAlive() && shade->GetVictim() == bot;
                                        });
        if (chased)
            return;

        bot->RemoveAurasDueToSpell(SPELL_LDW_ICE_BLOCK);
    }

    state.iceBlocked.erase(bot->GetGUID());
}
}
