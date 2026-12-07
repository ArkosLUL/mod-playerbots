/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceShields.h"

#include <algorithm>
#include <iterator>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccRotface
{
namespace
{
constexpr uint32 SHIELD_WAIT_MS = 2000;
constexpr float HAND_RANGE = 30.0f;

using IcecrownHelpers::CanPayFor;

uint32 ReadySpell(Player* member, char const* name)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    uint32 const spellId = memberAI ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !member->HasSpell(spellId) || member->GetSpellHistory()->HasCooldown(spellId) ||
        !CanPayFor(member, info))
        return 0;

    return spellId;
}

bool CanAct(Player* member)
{
    return member->IsAlive() && IsDutyBot(member) && !member->HasUnitState(UNIT_STATE_LOST_CONTROL) &&
           !member->HasUnitFlag(UNIT_FLAG_SILENCED);
}

uint32 OwnShield(Player* member)
{
    if (!CanAct(member))
        return 0;

    switch (member->getClass())
    {
        case CLASS_PALADIN:
            return member->HasAura(SPELL_RF_FORBEARANCE) ? 0 : ReadySpell(member, "divine shield");
        case CLASS_MAGE:
            return member->HasAura(SPELL_RF_HYPOTHERMIA) ? 0 : ReadySpell(member, "ice block");
        case CLASS_HUNTER:
            return ReadySpell(member, "deterrence");
        default:
            return 0;
    }
}

bool PurgesInfection(uint32 spellId) { return spellId == SPELL_RF_DIVINE_SHIELD || spellId == SPELL_RF_ICE_BLOCK; }

uint32 HandFor(Player* paladin, Player* target)
{
    if (paladin->getClass() != CLASS_PALADIN || !CanAct(paladin) || target->HasAura(SPELL_RF_FORBEARANCE) ||
        paladin->GetExactDist(target) > HAND_RANGE || !paladin->IsWithinLOSInMap(target))
        return 0;

    return ReadySpell(paladin, "hand of protection");
}

uint32 ShieldSpell(Player* protector, Player* target)
{
    uint32 const own = protector == target ? OwnShield(target) : 0;
    return own ? own : HandFor(protector, target);
}

bool Shielded(Player* member)
{
    return member->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL) || member->HasAura(SPELL_RF_DETERRENCE);
}

bool NeedsShield(RfState const& st, Player* member)
{
    return member && member->IsAlive() && !IsTankPlayer(member) && !IsKiterBot(member, st) && !Shielded(member);
}

Player* FindIn(std::vector<Player*> const& members, ObjectGuid guid)
{
    auto const found =
        std::find_if(members.begin(), members.end(), [guid](Player* member) { return member->GetGUID() == guid; });
    return found == members.end() ? nullptr : *found;
}

bool Listed(std::vector<Player*> const& list, Player* member)
{
    return std::find(list.begin(), list.end(), member) != list.end();
}

void SortUnique(std::vector<Player*>& list)
{
    std::sort(list.begin(), list.end(), IccGuidLess());
    list.erase(std::unique(list.begin(), list.end()), list.end());
}

bool Live(Birth const& birth, uint32 now) { return getMSTimeDiff(birth.sinceMs, now) < SHIELD_WAIT_MS; }

void Release(RfState& st, std::vector<Player*> const& members, std::vector<Player*> const& keep)
{
    std::vector<ObjectGuid> released;
    for (auto const& [targetGuid, protectorGuid] : st.shield.Raw())
    {
        Player* target = FindIn(members, targetGuid);
        Player* protector = FindIn(members, protectorGuid);
        if (!target || !protector || !Listed(keep, target) || !ShieldSpell(protector, target))
            released.push_back(targetGuid);
    }

    for (ObjectGuid const& guid : released)
        st.shield.erase(guid);
}

Player* PickProtector(RfState const& st, std::vector<Player*> const& members, Player* target,
                      std::unordered_set<ObjectGuid> const& busy)
{
    if (!busy.count(target->GetGUID()) && OwnShield(target))
        return target;

    Player* best = nullptr;
    for (Player* paladin : members)
        if (!busy.count(paladin->GetGUID()) && !IsKiterBot(paladin, st) && HandFor(paladin, target) &&
            (!best || paladin->GetExactDist(target) < best->GetExactDist(target)))
            best = paladin;

    return best;
}

void Assign(RfState& st, std::vector<Player*> const& members, std::vector<Player*> const& wanted)
{
    std::unordered_set<ObjectGuid> busy;
    for (auto const& [target, protector] : st.shield.Raw())
        busy.insert(protector);

    for (Player* target : wanted)
    {
        if (st.shield.count(target->GetGUID()))
            continue;

        if (Player* protector = PickProtector(st, members, target, busy))
        {
            st.shield.Set(target->GetGUID(), protector->GetGUID());
            busy.insert(protector->GetGUID());
        }
    }
}

bool CarrierCoverPending(RfState const& st, std::vector<Player*> const& members, ObjectGuid carrierGuid)
{
    auto const duty = st.shield.find(carrierGuid);
    Player* carrier = duty != st.shield.end() ? FindIn(members, carrierGuid) : nullptr;
    Player* protector = carrier ? FindIn(members, duty->second) : nullptr;
    return protector && !PurgesInfection(ShieldSpell(protector, carrier));
}
}

bool LittleMergePartner(RfState const& st, Player* carrier, Creature* boss, ObjectGuid& partner)
{
    for (Creature* ooze : Resolve(carrier, st.littleOozes))
    {
        Player* victim = LittleOozeVictim(ooze);
        if (victim != carrier && ooze->GetExactDist2d(carrier) <= RF_MERGE_TOUCH)
        {
            partner = victim ? victim->GetGUID() : ObjectGuid::Empty;
            return true;
        }
    }

    for (Player* member : MembersOnMap(carrier))
        if (member != carrier && Infected(member, boss) && member->GetExactDist2d(carrier) <= RF_MERGE_TOUCH)
        {
            partner = member->GetGUID();
            return true;
        }

    return false;
}

void UpdateShields(RfState& st, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    for (auto itr = st.births.begin(); itr != st.births.end();)
    {
        Player* carrier = FindIn(members, itr->first);
        bool const keep = carrier && carrier->IsAlive() && (Infected(carrier, boss) || Live(itr->second, now));
        itr = keep ? std::next(itr) : st.births.erase(itr);
    }

    for (Player* carrier : members)
    {
        ObjectGuid partner;
        if (carrier->IsAlive() && Infected(carrier, boss) && !st.births.count(carrier->GetGUID()) &&
            MergeableOozes(carrier, st).empty() && LittleMergePartner(st, carrier, boss, partner))
            st.births[carrier->GetGUID()] = {partner, now, false};
    }

    std::vector<Player*> carriers;
    std::vector<Player*> keep;
    for (auto const& [carrierGuid, birth] : st.births)
    {
        if (!Live(birth, now))
            continue;

        Player* carrier = FindIn(members, carrierGuid);
        if (NeedsShield(st, carrier))
            carriers.push_back(carrier);

        Player* partner = birth.partner.IsEmpty() ? nullptr : FindIn(members, birth.partner);
        if (NeedsShield(st, partner))
            keep.push_back(partner);
    }

    SortUnique(carriers);
    keep.insert(keep.end(), carriers.begin(), carriers.end());
    Release(st, members, keep);
    Assign(st, members, carriers);

    std::vector<Player*> partners;
    for (auto const& [carrierGuid, birth] : st.births)
    {
        Player* partner = birth.partner.IsEmpty() ? nullptr : FindIn(members, birth.partner);
        if (Live(birth, now) && NeedsShield(st, partner) && !CarrierCoverPending(st, members, carrierGuid))
            partners.push_back(partner);
    }

    SortUnique(partners);
    keep = carriers;
    keep.insert(keep.end(), partners.begin(), partners.end());
    Release(st, members, keep);
    Assign(st, members, partners);

    for (auto& [carrierGuid, birth] : st.births)
        birth.waiting = Live(birth, now) && st.shield.count(carrierGuid);
}

bool CureWaitsForShield(RfState const& st, Player* carrier, uint32 now)
{
    auto const birth = st.births.find(carrier->GetGUID());
    return birth != st.births.end() && birth->second.waiting && Live(birth->second, now);
}

Player* GetRfShieldTarget(PlayerbotAI* botAI, uint32& spellId)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive())
        return nullptr;

    for (auto const& [targetGuid, protector] : st->shield.Raw())
    {
        if (protector != bot->GetGUID())
            continue;

        Player* target = targetGuid == bot->GetGUID() ? bot : ObjectAccessor::FindPlayer(targetGuid);
        if (!target || !IccSameInstance(bot, target) || !target->IsAlive() || Shielded(target))
            continue;

        spellId = ShieldSpell(bot, target);
        if (spellId)
            return target;
    }

    return nullptr;
}
}
