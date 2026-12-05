/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenMindControl.h"

#include <algorithm>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr float CC_RANGE_CAP = 30.0f;
constexpr uint32 KILL_GRACE_MS = 2000;

bool IsControlled(Unit* victim)
{
    return victim->HasAuraType(SPELL_AURA_MOD_STUN) || victim->HasAuraType(SPELL_AURA_MOD_CONFUSE) ||
           victim->HasAuraType(SPELL_AURA_MOD_FEAR) || victim->HasAuraType(SPELL_AURA_MOD_PACIFY_SILENCE);
}

uint32 CcSpellFor(PlayerbotAI* ai, Unit* victim)
{
    Player* caster = ai->GetBot();
    std::vector<char const*> names;
    switch (caster->getClass())
    {
        case CLASS_MAGE:
            names = {"polymorph"};
            break;
        case CLASS_DRUID:
            names = {"cyclone"};
            break;
        case CLASS_SHAMAN:
            names = {"hex"};
            break;
        case CLASS_PALADIN:
            names = {"repentance", "hammer of justice"};
            break;
        case CLASS_ROGUE:
            names = {"blind"};
            break;
        case CLASS_WARLOCK:
            names = {"death coil"};
            break;
        case CLASS_HUNTER:
            names = {"scatter shot"};
            break;
        default:
            return 0;
    }

    for (char const* name : names)
    {
        uint32 const spellId = ai->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || caster->GetSpellHistory()->HasCooldown(spellId) ||
            info->CheckShapeshift(caster->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        if (victim->GetDiminishing(GetDiminishingReturnsGroupForSpell(info, false)) >= DIMINISHING_LEVEL_IMMUNE ||
            victim->IsImmunedToSpell(info))
            continue;

        if (caster->GetDistance(victim) > std::min(info->GetMaxRange(false), CC_RANGE_CAP))
            continue;

        return spellId;
    }

    return 0;
}
}

void AssignCc(BqlState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<Player*> victims;
    std::unordered_set<ObjectGuid> victimGuids;
    for (Player* member : members)
        if (IsMindControlled(member))
        {
            victims.push_back(member);
            victimGuids.insert(member->GetGUID());
        }

    std::vector<ObjectGuid> gone;
    for (ObjectGuid const& victim : st.kill)
        if (!victimGuids.count(victim))
            gone.push_back(victim);

    for (ObjectGuid const& victim : gone)
        st.kill.erase(victim);

    for (auto itr = st.looseSince.begin(); itr != st.looseSince.end();)
        itr = victimGuids.count(itr->first) && !st.kill.count(itr->first) ? std::next(itr) : st.looseSince.erase(itr);

    auto const eligible = [&st](Player* member)
    {
        return IsDutyBot(member) && member->IsAlive() && !IsTankPlayer(member) && !IsVampire(member) &&
               !IsMindControlled(member) && !IsCarrier(member) && !member->HasAura(SPELL_BQL_PACT) &&
               RoleOf(st, member) != TankRole::Mirror;
    };

    std::unordered_set<ObjectGuid> covered;
    std::vector<ObjectGuid> ended;
    for (auto const& [holder, victim] : st.cc)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, holder);
        Player* target = ObjectAccessor::GetPlayer(*bot, victim);
        PlayerbotAI* ai = member ? GET_PLAYERBOT_AI(member) : nullptr;
        bool const spent = target && ai && !IsControlled(target) && !CcSpellFor(ai, target);
        if (!victimGuids.count(victim) || st.kill.count(victim) || !member || !IccSameInstance(bot, member) ||
            !eligible(member) || spent)
            ended.push_back(holder);
        else
            covered.insert(victim);
    }

    for (ObjectGuid const& holder : ended)
        st.cc.erase(holder);

    for (Player* victim : victims)
    {
        if (covered.count(victim->GetGUID()) || st.kill.count(victim->GetGUID()))
            continue;

        Player* best = nullptr;
        float bestDistance = 0.0f;
        for (Player* member : members)
        {
            if (member == victim || st.cc.count(member->GetGUID()) || !eligible(member))
                continue;

            PlayerbotAI* ai = GET_PLAYERBOT_AI(member);
            float const distance = member->GetExactDist2d(victim);
            if (ai && CcSpellFor(ai, victim) && (!best || distance < bestDistance))
            {
                best = member;
                bestDistance = distance;
            }
        }

        if (best)
        {
            st.cc[best->GetGUID()] = victim->GetGUID();
            covered.insert(victim->GetGUID());
        }
    }

    for (Player* victim : victims)
    {
        ObjectGuid const guid = victim->GetGUID();
        if (st.kill.count(guid))
            continue;

        if (covered.count(guid) || IsControlled(victim))
        {
            st.looseSince.erase(guid);
            continue;
        }

        uint32 const since = st.looseSince.emplace(guid, now).first->second;
        if (getMSTimeDiff(since, now) >= KILL_GRACE_MS)
        {
            st.looseSince.erase(guid);
            st.kill.insert(guid);
        }
    }
}

Player* KillTarget(BqlState const& st, Player* bot)
{
    if (st.kill.empty() || !IsRaidDpsBot(bot) || IsVampire(bot) || st.cc.count(bot->GetGUID()) ||
        RoleOf(st, bot) == TankRole::Mirror)
        return nullptr;

    Player* best = nullptr;
    float bestDistance = 0.0f;
    for (ObjectGuid const& guid : st.kill)
    {
        Player* victim = ObjectAccessor::GetPlayer(*bot, guid);
        if (!victim || victim == bot || !victim->IsAlive() || !victim->IsInCombat() || !IccSameInstance(bot, victim) ||
            !IsMindControlled(victim) || !bot->IsValidAttackTarget(victim))
            continue;

        float const distance = bot->GetExactDist2d(victim);
        if (!best || distance < bestDistance || (distance == bestDistance && victim->GetGUID() < best->GetGUID()))
        {
            best = victim;
            bestDistance = distance;
        }
    }

    return best;
}

Unit* GetBqlFrenzyCc(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    BqlState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    Player* bot = botAI->GetBot();
    auto const itr = st->cc.find(bot->GetGUID());
    if (itr == st->cc.end())
        return nullptr;

    Player* victim = ObjectAccessor::GetPlayer(*bot, itr->second);
    if (!victim || !victim->IsAlive() || !IccSameInstance(bot, victim) || !IsMindControlled(victim) ||
        IsControlled(victim) || !bot->IsWithinLOSInMap(victim))
        return nullptr;

    spellId = CcSpellFor(botAI, victim);
    return spellId && botAI->CanCastSpell(spellId, victim) ? victim : nullptr;
}

bool IsBqlVampireInSplash(PlayerbotAI* botAI, float range)
{
    BqlState const* st = LiveState(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    for (Player* member : MembersOnMap(bot))
        if (member != bot && IsMindControlled(member) && !st->kill.count(member->GetGUID()) &&
            (bot->GetExactDist2d(member) <= range || (target && target->GetExactDist2d(member) <= range)))
            return true;

    return false;
}
}
