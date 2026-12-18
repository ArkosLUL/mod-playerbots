/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperStuns.h"

#include <algorithm>
#include <string_view>
#include <vector>

#include "DeathwhisperBrake.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperDominateMind.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperState.h"
#include "Pet.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 LDW_STUN_UPDATE_MS = 200;
constexpr uint32 LDW_STUN_TIMEOUT_MS = 2000;
constexpr uint32 SPELL_LDW_INTIMIDATION = 19577;
constexpr uint32 SPELL_LDW_INTIMIDATION_STUN = 24394;
constexpr float LDW_AREA_STUN_HOLD = 15.0f;
constexpr uint32 LDW_AREA_STUN_CYCLONE_MS = 500;

using IcecrownHelpers::PlayerOf;

struct LdwStunSpell
{
    uint8 cls;
    char const* name;
    bool deformedOnly;
};

constexpr LdwStunSpell LDW_STUN_SPELLS[] = {
    {CLASS_PALADIN, "hammer of justice", false}, {CLASS_WARRIOR, "concussion blow", false},
    {CLASS_ROGUE, "kidney shot", false},         {CLASS_DRUID, "bash", false},
    {CLASS_DRUID, "maim", false},                {CLASS_WARLOCK, "shadowfury", true},
    {CLASS_HUNTER, LDW_INTIMIDATION, true},
};

bool IsDeformed(Creature* add) { return add->GetEntry() == NPC_LDW_DEFORMED_FANATIC; }

bool Stunnable(Creature* add)
{
    return add && add->IsAlive() && (add->GetEntry() == NPC_LDW_CULT_FANATIC || IsDeformed(add)) && HeldByTank(add) &&
           !add->HasUnitState(UNIT_STATE_STUNNED);
}

bool StunLands(Creature* add, SpellInfo const* stun)
{
    return stun && !add->IsImmunedToSpell(stun) &&
           add->GetDiminishing(GetDiminishingReturnsGroupForSpell(stun, false)) < DIMINISHING_LEVEL_IMMUNE;
}

bool IntimidationReady(PlayerbotAI* memberAI, Player* member, Creature* add, uint32 spellId)
{
    Pet* pet = member->GetPet();
    return pet && pet->IsAlive() && pet->IsWithinMeleeRange(add) &&
           StunLands(add, sSpellMgr->GetSpellInfo(SPELL_LDW_INTIMIDATION_STUN)) &&
           memberAI->CanCastSpell(spellId, member);
}

bool SplashesVictim(PlayerbotAI* memberAI, Creature* add)
{
    if (LdwDominateDue(memberAI))
        return true;

    std::vector<LdwSplashVictim> const victims = LdwSplashVictims(memberAI);
    return std::any_of(victims.begin(), victims.end(),
                       [add](LdwSplashVictim const& victim)
                       {
                           return victim.cycloneMs <= LDW_AREA_STUN_CYCLONE_MS &&
                                  add->GetExactDist2d(victim.pos) <= LDW_AREA_STUN_HOLD;
                       });
}

char const* ReadyStun(Player* member, Creature* add)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    for (LdwStunSpell const& spell : LDW_STUN_SPELLS)
    {
        if (spell.cls != member->getClass() || (spell.deformedOnly && !IsDeformed(add)))
            continue;

        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", spell.name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(member, info) || info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK ||
            (info->NeedsComboPoints() && !member->GetComboPoints(add)))
            continue;

        if (std::string_view(spell.name) == LDW_INTIMIDATION)
        {
            if (IntimidationReady(memberAI, member, add, spellId))
                return spell.name;
            continue;
        }

        if (info->IsAffectingArea() && SplashesVictim(memberAI, add))
            continue;

        float const range = member->GetSpellMaxRangeForTarget(add, info);
        if (StunLands(add, info) && member->IsWithinCombatRange(add, range) && member->IsWithinLOSInMap(add) &&
            memberAI->CanCastSpell(spellId, add))
            return spell.name;
    }

    return nullptr;
}

bool DutyOn(LdwState const& state, ObjectGuid add)
{
    return std::any_of(state.stunDuty.begin(), state.stunDuty.end(),
                       [add](auto const& duty) { return duty.second == add; });
}

bool Busy(Player* member, LdwState const& state)
{
    ObjectGuid const guid = member->GetGUID();
    return state.stunDuty.count(guid) || state.kickDuty.count(guid) || state.ccDuty.count(guid) ||
           state.purgeDuty.count(guid) || state.mdDuty.count(guid) || state.mdSide.count(guid) ||
           state.salvationDuty.count(guid) || state.freeDuty.count(guid) || state.snareDuty.count(guid) ||
           state.shroudKick.count(guid);
}

bool KitingOther(PlayerbotAI* memberAI, Creature* add)
{
    Creature* kited = LdwDeformedOn(memberAI);
    return kited && kited != add;
}
}

void LdwUpdateStuns(PlayerbotAI* botAI, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.stunUpdatedMs && getMSTimeDiff(state.stunUpdatedMs, now) < LDW_STUN_UPDATE_MS)
        return;
    state.stunUpdatedMs = now;

    Player* bot = botAI->GetBot();
    std::vector<ObjectGuid> done;
    std::vector<ObjectGuid> timedOut;
    for (auto const& [holderGuid, addGuid] : state.stunDuty)
    {
        Player* holder = PlayerOf(bot, holderGuid);
        auto const since = state.stunSince.find(holderGuid);
        bool const stale = since == state.stunSince.end() || getMSTimeDiff(since->second, now) > LDW_STUN_TIMEOUT_MS;
        if (!holder || !holder->IsAlive() || IsDominated(holder) ||
            !Stunnable(ObjectAccessor::GetCreature(*bot, addGuid)) || stale ||
            LdwShadeLeadMs(holder, state).has_value())
            done.push_back(holderGuid);
        if (stale)
            timedOut.push_back(holderGuid);
    }

    for (ObjectGuid const& holder : done)
    {
        state.stunDuty.erase(holder);
        state.stunSince.erase(holder);
    }

    std::vector<Player*> const members = MembersOnMap(bot);
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!Stunnable(add) || DutyOn(state, guid))
            continue;

        Player* best = nullptr;
        for (Player* member : members)
        {
            PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
            if (!memberAI || !IsDutyBot(member) || IsDominated(member) ||
                (!PlayerbotAI::IsMelee(member) && !IsDeformed(add)) || PlayerbotAI::IsHeal(member) ||
                Busy(member, state) || std::find(timedOut.begin(), timedOut.end(), member->GetGUID()) != timedOut.end() ||
                LdwShadeLeadMs(member, state).has_value() || KitingOther(memberAI, add) || !ReadyStun(member, add))
                continue;

            if (!best || member->GetExactDist2d(add) < best->GetExactDist2d(add))
                best = member;
        }

        if (best)
        {
            state.stunDuty[best->GetGUID()] = guid;
            state.stunSince[best->GetGUID()] = now;
        }
    }
}

Creature* LdwStunDuty(PlayerbotAI* botAI, char const*& spell)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->stunDuty.find(bot->GetGUID());
    if (duty == state->stunDuty.end())
        return nullptr;

    Creature* add = ObjectAccessor::GetCreature(*bot, duty->second);
    if (!Stunnable(add))
        return nullptr;

    spell = ReadyStun(bot, add);
    return spell ? add : nullptr;
}

bool LdwPetIntimidating(Player* bot)
{
    Pet* pet = bot->GetPet();
    Unit* victim = pet && pet->IsAlive() ? pet->GetVictim() : nullptr;
    return victim && victim->GetEntry() == NPC_LDW_DEFORMED_FANATIC && pet->HasAura(SPELL_LDW_INTIMIDATION);
}
}
