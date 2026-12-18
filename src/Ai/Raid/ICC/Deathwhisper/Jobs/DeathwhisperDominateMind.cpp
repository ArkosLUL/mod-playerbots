/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperDominateMind.h"

#include <algorithm>
#include <iterator>
#include <string_view>
#include <vector>

#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 LDW_CC_UPDATE_MS = 200;
constexpr uint32 LDW_CC_DUTY_TIMEOUT_MS = 4000;
constexpr int32 LDW_CC_HELD_MS = 1000;
constexpr float LDW_CC_WALK = 10.0f;

struct LdwCcSpell
{
    uint8 cls;
    char const* name;
};

constexpr LdwCcSpell LDW_CC_SPELLS[] = {
    {CLASS_DRUID, "cyclone"},     {CLASS_PALADIN, "hammer of justice"}, {CLASS_SHAMAN, "hex"},
    {CLASS_MAGE, "polymorph"},    {CLASS_PALADIN, "repentance"},        {CLASS_WARLOCK, "fear"},
    {CLASS_ROGUE, "blind"},
};

constexpr uint64 LDW_CC_MECHANICS = (1ull << MECHANIC_BANISH) | (1ull << MECHANIC_STUN) |
                                    (1ull << MECHANIC_POLYMORPH) | (1ull << MECHANIC_KNOCKOUT) |
                                    (1ull << MECHANIC_FEAR) | (1ull << MECHANIC_DISORIENTED) |
                                    (1ull << MECHANIC_HORROR) | (1ull << MECHANIC_SAPPED);

uint32 HeldForMs(Unit* victim)
{
    int32 longest = 0;
    for (auto const& [id, application] : victim->GetAppliedAuras())
    {
        Aura const* aura = application->GetBase();
        if (!(aura->GetSpellInfo()->GetAllEffectsMechanicMask() & LDW_CC_MECHANICS))
            continue;

        longest = std::max(longest, aura->GetDuration());
    }

    return static_cast<uint32>(longest);
}

bool NeedsCc(Unit* victim)
{
    return victim && victim->IsAlive() && IsDominated(victim) &&
           static_cast<int32>(HeldForMs(victim)) <= LDW_CC_HELD_MS;
}

float SpellRange(PlayerbotAI* memberAI, Player* member, Unit* victim, char const* spell)
{
    uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", spell)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info ? member->GetSpellMaxRangeForTarget(victim, info) : 0.0f;
}

SpellInfo const* CcSpellInfo(PlayerbotAI* memberAI, char const* spell)
{
    uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", spell)->Get();
    return spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
}

struct CcPick
{
    char const* spell = nullptr;
    size_t key = 0;
};

bool NeedsFormLeft(Player* member, SpellInfo const* info)
{
    return info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK;
}

bool LeavesFormToCast(Player* member, SpellInfo const* info)
{
    return (member->getClass() == CLASS_DRUID || member->getClass() == CLASS_SHAMAN) && NeedsFormLeft(member, info) &&
           info->CheckShapeshift(FORM_NONE) == SPELL_CAST_OK;
}

bool ReadyOnOwnTerms(Player* member, uint32 spellId)
{
    return member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) &&
           !member->HasUnitState(UNIT_STATE_LOST_CONTROL) && !member->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
}

bool ReadyCcSpell(Player* member, Unit* victim, bool followUp, CcPick& pick)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI)
        return false;

    bool const cycloned = victim->HasAura(SPELL_CYCLONE);
    for (size_t i = 0; i < std::size(LDW_CC_SPELLS); ++i)
    {
        if (LDW_CC_SPELLS[i].cls != member->getClass())
            continue;

        SpellInfo const* info = CcSpellInfo(memberAI, LDW_CC_SPELLS[i].name);
        if (!info || !CanPayFor(member, info))
            continue;

        bool const leavesForm = LeavesFormToCast(member, info);
        if (NeedsFormLeft(member, info) && !leavesForm)
            continue;

        if (cycloned ? !ReadyOnOwnTerms(member, info->Id) : !memberAI->CanCastSpell(info->Id, victim))
            continue;

        size_t const order = followUp && info->CalcCastTime(member) ? i + std::size(LDW_CC_SPELLS) : i;
        size_t const key = order * 2 + (leavesForm ? 1 : 0);
        if (!pick.spell || key < pick.key)
        {
            pick.spell = LDW_CC_SPELLS[i].name;
            pick.key = key;
        }
    }

    return pick.spell != nullptr;
}
}

void LdwUpdateCcDuties(PlayerbotAI* botAI, LdwState& state)
{
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (state.ccUpdatedMs && getMSTimeDiff(state.ccUpdatedMs, now) < LDW_CC_UPDATE_MS)
        return;
    state.ccUpdatedMs = now;

    std::vector<Player*> const members = MembersOnMap(bot);
    auto member = [&members](ObjectGuid guid) -> Player*
    {
        auto const found =
            std::find_if(members.begin(), members.end(), [guid](Player* p) { return p->GetGUID() == guid; });
        return found == members.end() ? nullptr : *found;
    };

    for (auto seen = state.ccSeen.begin(); seen != state.ccSeen.end();)
        seen = IsDominated(member(*seen)) ? std::next(seen) : state.ccSeen.erase(seen);

    for (Player* candidate : members)
        if (IsDominated(candidate) && HeldForMs(candidate) > 0)
            state.ccSeen.insert(candidate->GetGUID());

    std::vector<ObjectGuid> released;
    std::vector<ObjectGuid> timedOut;
    for (auto const& [caster, victimGuid] : state.ccDuty)
    {
        Player* holder = member(caster);
        auto const since = state.ccSince.find(caster);
        bool const stale = since == state.ccSince.end() || getMSTimeDiff(since->second, now) > LDW_CC_DUTY_TIMEOUT_MS;
        Player* victim = member(victimGuid);
        if (!holder || IsDominated(holder) || !NeedsCc(victim) || stale || LdwShadeLeadMs(holder, state).has_value())
            released.push_back(caster);
        if (stale && NeedsCc(victim))
            timedOut.push_back(caster);
    }

    for (ObjectGuid const& caster : released)
    {
        state.ccDuty.erase(caster);
        state.ccSince.erase(caster);
    }

    std::vector<Player*> victims;
    for (Player* candidate : members)
        if (NeedsCc(candidate))
            victims.push_back(candidate);

    std::sort(victims.begin(), victims.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });

    for (Player* victim : victims)
    {
        bool covered = false;
        for (auto const& duty : state.ccDuty)
            covered = covered || duty.second == victim->GetGUID();
        if (covered)
            continue;

        bool const followUp = state.ccSeen.count(victim->GetGUID()) > 0;
        Player* best = nullptr;
        size_t bestKey = 0;
        float bestDist = 0.0f;
        for (Player* caster : members)
        {
            if (caster == victim || !IsDutyBot(caster) || IsTankPlayer(caster) || IsDominated(caster) ||
                state.ccDuty.count(caster->GetGUID()) || LdwShadeLeadMs(caster, state).has_value() ||
                std::find(timedOut.begin(), timedOut.end(), caster->GetGUID()) != timedOut.end())
                continue;

            CcPick pick;
            if (!ReadyCcSpell(caster, victim, followUp, pick))
                continue;

            float const dist = caster->GetExactDist2d(victim);
            if (dist > SpellRange(GET_PLAYERBOT_AI(caster), caster, victim, pick.spell) + LDW_CC_WALK)
                continue;

            if (!best || pick.key < bestKey || (pick.key == bestKey && dist < bestDist))
            {
                best = caster;
                bestKey = pick.key;
                bestDist = dist;
            }
        }

        if (best)
        {
            state.ccDuty[best->GetGUID()] = victim->GetGUID();
            state.ccSince[best->GetGUID()] = now;
        }
    }
}

Unit* LdwCcDuty(PlayerbotAI* botAI, char const*& spell, bool& waiting)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->ccDuty.find(bot->GetGUID());
    if (duty == state->ccDuty.end())
        return nullptr;

    Player* victim = ObjectAccessor::GetPlayer(*bot, duty->second);
    if (!NeedsCc(victim) || !victim->IsInMap(bot))
        return nullptr;

    CcPick pick;
    if (!ReadyCcSpell(bot, victim, state->ccSeen.count(victim->GetGUID()) > 0, pick))
        return nullptr;

    spell = pick.spell;
    waiting = victim->HasAura(SPELL_CYCLONE);
    return victim;
}

void LdwLeaveFormFor(PlayerbotAI* botAI, char const* spell)
{
    SpellInfo const* info = CcSpellInfo(botAI, spell);
    if (!info || !NeedsFormLeft(botAI->GetBot(), info))
        return;

    botAI->RemoveShapeshift();
    botAI->RemoveAura("tree of life");
}

std::vector<LdwSplashVictim> LdwSplashVictims(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    std::vector<LdwSplashVictim> victims;
    for (Player* member : MembersOnMap(bot))
    {
        if (member == bot || !IsDominated(member))
            continue;

        Aura const* cyclone = member->GetAura(SPELL_CYCLONE);
        uint32 const cycloneMs = cyclone ? static_cast<uint32>(std::max(cyclone->GetDuration(), 0)) : 0;
        victims.push_back({member->GetPosition(), cycloneMs});
    }

    return victims;
}

namespace
{
constexpr float LDW_FLURRY_REACH = 8.0f;
constexpr float LDW_MAGMA_REACH = 10.5f;
constexpr uint32 LDW_SPLASH_STOP_CYCLONE_MS = 1000;
constexpr char const* LDW_BLADE_FLURRY = "blade flurry";
constexpr char const* LDW_MAGMA_TOTEM = "magma totem";

Creature* OwnMagmaTotem(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_SHAMAN)
        return nullptr;

    Creature* totem = bot->GetMap()->GetCreature(bot->m_SummonSlot[SUMMON_SLOT_TOTEM_FIRE]);
    if (!totem || !totem->IsAlive() || !totem->IsTotem())
        return nullptr;

    uint32 const magma = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", LDW_MAGMA_TOTEM)->Get();
    return magma && totem->GetUInt32Value(UNIT_CREATED_BY_SPELL) == magma ? totem : nullptr;
}
}

char const* LdwSplashStopDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsDutyBot(bot) || !bot->IsAlive() || IsDominated(bot))
        return nullptr;

    bool const flurry = bot->getClass() == CLASS_ROGUE && botAI->HasAura(LDW_BLADE_FLURRY, bot);
    Creature* totem = OwnMagmaTotem(botAI);
    if (!flurry && !totem)
        return nullptr;

    for (LdwSplashVictim const& victim : LdwSplashVictims(botAI))
    {
        if (victim.cycloneMs > LDW_SPLASH_STOP_CYCLONE_MS)
            continue;

        if (flurry && bot->GetExactDist2d(victim.pos) <= LDW_FLURRY_REACH)
            return LDW_BLADE_FLURRY;

        if (totem && totem->GetExactDist2d(victim.pos) <= LDW_MAGMA_REACH)
            return LDW_MAGMA_TOTEM;
    }

    return nullptr;
}

bool LdwStopSplash(PlayerbotAI* botAI)
{
    char const* splash = LdwSplashStopDue(botAI);
    if (!splash)
        return false;

    if (std::string_view(splash) == LDW_BLADE_FLURRY)
        botAI->RemoveAura(LDW_BLADE_FLURRY);
    else if (Creature* totem = OwnMagmaTotem(botAI))
        totem->DespawnOrUnsummon();

    RaidObs::Note(botAI->GetBot(), "ldw.splashstop", splash);
    return true;
}
}
