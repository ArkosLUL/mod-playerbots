/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingControl.h"

#include <algorithm>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr int32 STUN_NEXT_MS = 500;
constexpr uint32 STUN_STALE_MS = 1500;
constexpr uint32 STUN_RETRY_MS = 2000;
constexpr uint32 SPELL_GNAW = 47481;
constexpr uint32 SPELL_INTIMIDATION = 19577;
constexpr uint32 SPELL_INTIMIDATION_STUN = 24394;
constexpr float MELEE_SPELL_RANGE = 5.0f;

struct ControlSpell
{
    uint8 cls;
    char const* name;
    bool frontal;
};

constexpr ControlSpell STUN_SPELLS[] = {
    {CLASS_PALADIN, "hammer of justice", false}, {CLASS_WARRIOR, "concussion blow", false},
    {CLASS_DRUID, "bash", false},                {CLASS_ROGUE, "kidney shot", false},
    {CLASS_WARRIOR, "shockwave", true},          {CLASS_PALADIN, "holy wrath", false},
    {CLASS_WARLOCK, "shadowfury", false},        {0, "war stomp", false},
};

constexpr ControlSpell SLOW_SPELLS[] = {
    {CLASS_DEATH_KNIGHT, "chains of ice", false}, {CLASS_MAGE, "slow", false},
    {CLASS_HUNTER, "concussive shot", false},     {CLASS_SHAMAN, "frost shock", false},
    {CLASS_WARLOCK, "curse of exhaustion", false}, {CLASS_WARRIOR, "hamstring", false},
    {CLASS_HUNTER, "wing clip", false},           {CLASS_MAGE, "frostbolt", false},
    {CLASS_WARRIOR, "piercing howl", false},
};

bool InReach(Player* member, Unit* target, SpellInfo const* info, bool frontal)
{
    float const maxRange = member->GetSpellMaxRangeForTarget(target, info);
    if (maxRange <= 0.1f)
    {
        float const radius = info->Effects[EFFECT_0].CalcRadius(member);
        return radius > 0.0f && member->IsWithinDist(target, radius) &&
               (!frontal || member->HasInArc(static_cast<float>(M_PI) / 2.0f, target));
    }

    float const minRange = member->GetSpellMinRangeForTarget(target, info);
    bool const inReach = maxRange <= MELEE_SPELL_RANGE ? member->IsWithinMeleeRange(target)
                                                       : member->IsWithinCombatRange(target, maxRange);
    return inReach && !(minRange > 0.0f && member->IsWithinCombatRange(target, minRange));
}

bool StunLands(Unit* target, SpellInfo const* info)
{
    return !target->IsImmunedToSpell(info) &&
           target->GetDiminishing(GetDiminishingReturnsGroupForSpell(info, false)) < DIMINISHING_LEVEL_IMMUNE;
}

uint32 ReadyControl(PlayerbotAI* ai, Player* member, Unit* target, ControlSpell const& entry, bool stun)
{
    if (entry.cls && entry.cls != member->getClass())
        return 0;

    uint32 const spellId = SpellIdOf(ai, entry.name);
    SpellInfo const* info = KnownReady(member, spellId);
    if (!info || (stun && !StunLands(target, info)) || (!stun && target->IsImmunedToSpell(info)) ||
        (info->NeedsComboPoints() && !member->GetComboPoints(target)) ||
        !InReach(member, target, info, entry.frontal) || !member->IsWithinLOSInMap(target) ||
        !ai->CanCastSpell(spellId, target))
        return 0;

    return spellId;
}

uint32 ReadyIntimidation(PlayerbotAI* ai, Player* member, Unit* target)
{
    Pet* pet = member->GetPet();
    SpellInfo const* info = KnownReady(member, SPELL_INTIMIDATION);
    SpellInfo const* stun = sSpellMgr->GetSpellInfo(SPELL_INTIMIDATION_STUN);
    if (!pet || !pet->IsAlive() || !info || !stun || !pet->IsWithinMeleeRange(target) || !StunLands(target, stun) ||
        !ai->CanCastSpell(SPELL_INTIMIDATION, member))
        return 0;

    return SPELL_INTIMIDATION;
}

uint32 ReadyGnaw(Player* member, Unit* target)
{
    Guardian* ghoul = member->GetGuardianPet();
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_GNAW);
    if (!ghoul || !ghoul->IsAlive() || !info || !ghoul->HasSpell(SPELL_GNAW) || ghoul->GetSpellHistory()->HasCooldown(SPELL_GNAW) ||
        ghoul->HasUnitState(UNIT_STATE_CASTING) || !ghoul->IsWithinMeleeRange(target) || !StunLands(target, info))
        return 0;

    return SPELL_GNAW;
}

int32 StunRemainingMs(Unit* unit)
{
    int32 longest = 0;
    for (auto const& entry : unit->GetAppliedAuras())
    {
        Aura const* aura = entry.second->GetBase();
        if (aura->GetSpellInfo()->GetAllEffectsMechanicMask() & (1ull << MECHANIC_STUN))
            longest = std::max(longest, aura->GetDuration());
    }

    return longest;
}

uint32 TranquilizeFor(Player* hunter, Unit* add)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(hunter);
    if (!ai || hunter->getClass() != CLASS_HUNTER)
        return 0;

    uint32 const spellId = SpellIdOf(ai, "tranquilizing shot");
    SpellInfo const* info = KnownReady(hunter, spellId);
    if (!info || !InReach(hunter, add, info, false) || !hunter->IsWithinLOSInMap(add) ||
        !ai->CanCastSpell(spellId, add))
        return 0;

    return spellId;
}
}

void AssignTranquilize(LkState& st, std::vector<Player*> const& members)
{
    st.tranq.clear();
    std::vector<Player*> hunters;
    for (Player* member : members)
        if (IsLkDutyBot(member) && member->getClass() == CLASS_HUNTER && !UnableToAct(member))
            hunters.push_back(member);

    std::sort(hunters.begin(), hunters.end(), IccGuidLess());
    std::unordered_set<ObjectGuid> busy;
    for (AddInfo const& add : st.adds)
    {
        if (!add.enraged || !add.inCombat)
            continue;

        Creature* unit = hunters.empty() ? nullptr : ObjectAccessor::GetCreature(*hunters.front(), add.guid);
        if (!unit)
            continue;

        Player* best = nullptr;
        for (Player* hunter : hunters)
            if (!busy.count(hunter->GetGUID()) && TranquilizeFor(hunter, unit) &&
                (!best || hunter->GetExactDist(unit) < best->GetExactDist(unit)))
                best = hunter;

        if (best)
        {
            busy.insert(best->GetGUID());
            st.tranq[best->GetGUID()] = add.guid;
        }
    }
}

void AssignStuns(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_set<ObjectGuid> frenzied;
    if (st.heroic && st.phase == IccLichKingPhaseId::One)
        for (AddInfo const& add : st.adds)
            if (add.entry == NPC_LK_SHAMBLING_HORROR && add.frenzied && add.inCombat)
                frenzied.insert(add.guid);

    std::vector<ObjectGuid> dropped;
    for (auto const& [stunner, guid] : st.stun)
    {
        Player* member = PlayerOf(bot, stunner);
        Creature* unit = frenzied.count(guid) ? ObjectAccessor::GetCreature(*bot, guid) : nullptr;
        auto const since = st.stunSince.find(stunner);
        bool const stale = since == st.stunSince.end() || getMSTimeDiff(since->second, now) > STUN_STALE_MS;
        if (!member || !unit || StunRemainingMs(unit) >= STUN_NEXT_MS || stale || !LkReadyStun(member, unit))
        {
            dropped.push_back(stunner);
            if (stale)
                st.stunTried[stunner] = now;
        }
    }

    for (ObjectGuid const& guid : dropped)
    {
        st.stun.erase(guid);
        st.stunSince.erase(guid);
    }

    if (frenzied.empty())
        return;

    std::vector<Player*> stunners;
    for (Player* member : members)
        if (IsLkDutyBot(member) && !UnableToAct(member))
            stunners.push_back(member);

    std::sort(stunners.begin(), stunners.end(), IccGuidLess());
    std::vector<ObjectGuid> order(frenzied.begin(), frenzied.end());
    std::sort(order.begin(), order.end());
    for (ObjectGuid const& guid : order)
    {
        bool covered = false;
        for (auto const& entry : st.stun)
            covered = covered || entry.second == guid;

        Creature* unit = ObjectAccessor::GetCreature(*bot, guid);
        if (covered || !unit || StunRemainingMs(unit) >= STUN_NEXT_MS)
            continue;

        for (Player* member : stunners)
        {
            auto const tried = st.stunTried.find(member->GetGUID());
            if (st.stun.count(member->GetGUID()) ||
                (tried != st.stunTried.end() && getMSTimeDiff(tried->second, now) < STUN_RETRY_MS) ||
                !LkReadyStun(member, unit))
                continue;

            st.stun[member->GetGUID()] = guid;
            st.stunSince[member->GetGUID()] = now;
            break;
        }
    }
}

uint32 LkReadyStun(Player* member, Unit* target)
{
    PlayerbotAI* ai = member && target ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!ai || !member->IsAlive() || !target->IsAlive())
        return 0;

    for (ControlSpell const& entry : STUN_SPELLS)
        if (uint32 const spellId = ReadyControl(ai, member, target, entry, true))
            return spellId;

    if (member->getClass() == CLASS_HUNTER)
        return ReadyIntimidation(ai, member, target);

    if (member->getClass() == CLASS_DEATH_KNIGHT)
        return ReadyGnaw(member, target);

    return 0;
}

uint32 LkReadySlow(Player* member, Unit* target)
{
    PlayerbotAI* ai = member && target ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!ai || !member->IsAlive() || !target->IsAlive())
        return 0;

    for (ControlSpell const& entry : SLOW_SPELLS)
        if (uint32 const spellId = ReadyControl(ai, member, target, entry, false))
            return spellId;

    return 0;
}

bool LkCastControl(PlayerbotAI* botAI, Unit* target, uint32 spellId)
{
    Player* bot = botAI->GetBot();
    if (!target || !spellId)
        return false;

    if (spellId == SPELL_GNAW)
    {
        Guardian* ghoul = bot->GetGuardianPet();
        return ghoul && ghoul->CastSpell(target, SPELL_GNAW, false) == SPELL_CAST_OK;
    }

    if (spellId == SPELL_INTIMIDATION)
    {
        CommandPetAttack(botAI, target);
        return botAI->CastSpell(spellId, bot);
    }

    return botAI->CastSpell(spellId, target);
}

Unit* GetLkTranquilizeTarget(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot))
        return nullptr;

    auto const itr = st->tranq.find(bot->GetGUID());
    Unit* add = itr != st->tranq.end() ? FoeOf(bot, itr->second) : nullptr;
    return add && add->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SHAMBLING_ENRAGE, add)) &&
                   TranquilizeFor(bot, add)
               ? add
               : nullptr;
}

Unit* GetLkStunTarget(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot))
        return nullptr;

    auto const itr = st->stun.find(bot->GetGUID());
    Unit* add = itr != st->stun.end() ? FoeOf(bot, itr->second) : nullptr;
    if (!add)
        return nullptr;

    spellId = LkReadyStun(bot, add);
    return spellId ? add : nullptr;
}
}
