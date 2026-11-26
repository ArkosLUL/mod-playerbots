/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaControl.h"

#include <algorithm>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ValithriaKite.h"

namespace IccValithria
{
namespace
{
constexpr float MELEE_INTERRUPT_RANGE = 5.0f;
constexpr float FREEDOM_RANGE = 30.0f;

constexpr char const* KICKS[] = {"kick", "pummel", "shield bash", "mind freeze", "counterspell", "wind shear"};

struct Freedom
{
    char const* spell;
    char const* label;
};
constexpr Freedom FREEDOMS[] = {{"hand of freedom", "hand"}, {"cleanse", "dispel"}, {"dispel magic", "dispel"}};

struct Snare
{
    char const* spell;
    float range;
};
constexpr Snare SNARES[] = {{"chains of ice", 20.0f}, {"concussive shot", 30.0f}, {"frost shock", 20.0f}};
constexpr float SNARE_MAX_RANGE = 30.0f;

char const* ReadySnare(Player* member, Unit* zombie)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->GetExactDist(zombie) > SNARE_MAX_RANGE || !member->IsWithinLOSInMap(zombie))
        return nullptr;

    for (Snare const& snare : SNARES)
        if (member->GetExactDist(zombie) <= snare.range && memberAI->CanCastSpell(snare.spell, zombie))
            return snare.spell;

    return nullptr;
}

bool CanPayFor(Player* bot, SpellInfo const* info)
{
    if (info->PowerType >= static_cast<uint32>(MAX_POWERS))
        return true;

    return static_cast<int32>(bot->GetPower(Powers(info->PowerType))) >=
           info->CalcPowerCost(bot, info->GetSchoolMask());
}

char const* ReadyKick(Player* member, Unit* caster)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING) || member->GetExactDist(caster) > SCAN_RANGE)
        return nullptr;

    for (char const* kick : KICKS)
    {
        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", kick)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(member, info) || info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        float const range = member->GetSpellMaxRangeForTarget(caster, info);
        bool const inReach = range <= MELEE_INTERRUPT_RANGE ? member->IsWithinMeleeRange(caster)
                                                            : member->IsWithinCombatRange(caster, range);
        if (inReach && memberAI->CanCastSpell(spellId, caster) && member->IsWithinLOSInMap(caster))
            return kick;
    }

    return nullptr;
}

bool CastingVolley(Creature* archmage)
{
    Spell* spell = archmage->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    return spell && spell->GetSpellInfo() &&
           spell->GetSpellInfo()->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_VD_FROSTBOLT_VOLLEY, archmage);
}

bool Slowed(Player* kiter)
{
    return kiter->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_VD_FROSTBOLT_VOLLEY, kiter));
}

Freedom const* ReadyFreedom(Player* member, Player* kiter)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING) ||
        (member != kiter && (member->GetExactDist(kiter) > FREEDOM_RANGE || !member->IsWithinLOSInMap(kiter))))
        return nullptr;

    for (Freedom const& freedom : FREEDOMS)
        if (memberAI->CanCastSpell(freedom.spell, kiter))
            return &freedom;

    return nullptr;
}
}

void AssignSnares(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    std::unordered_map<ObjectGuid, ObjectGuid> kept;
    for (Creature* zombie : Resolve(bot, st.zombies))
    {
        if (!zombie->GetVictim() || zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
            zombie->HasAuraType(SPELL_AURA_MOD_DECREASE_SPEED))
            continue;

        Player* best = nullptr;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || IsHealer(member) || Dreaming(member) || !ReadySnare(member, zombie))
                continue;

            if (!best || std::make_tuple(member->GetExactDist(zombie), member->GetGUID()) <
                             std::make_tuple(best->GetExactDist(zombie), best->GetGUID()))
                best = member;
        }

        if (best)
            kept[zombie->GetGUID()] = best->GetGUID();
    }

    st.snarer.swap(kept);
}

void AssignKicks(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    st.kicks.clear();
    std::vector<Creature*> casters;
    for (Creature* add : Resolve(bot, st.adds))
        if (add->GetEntry() == NPC_RISEN_ARCHMAGE && CastingVolley(add))
            casters.push_back(add);
    std::sort(casters.begin(), casters.end(), IccGuidLess());

    for (Creature* caster : casters)
    {
        Player* best = nullptr;
        std::tuple<float, ObjectGuid> bestKey;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || Dreaming(member) || Kiting(st, member) || st.kicks.count(member->GetGUID()) ||
                !ReadyKick(member, caster))
                continue;

            auto const key = std::make_tuple(member->GetExactDist(caster), member->GetGUID());
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
            st.kicks[best->GetGUID()] = caster->GetGUID();
    }
}

void AssignFreedom(VdState& st, std::vector<Player*> const& members)
{
    st.freers.clear();
    for (Player* kiter : members)
    {
        if (!Kiting(st, kiter) || !Slowed(kiter))
            continue;

        if (IsDutyBot(kiter) && ReadyFreedom(kiter, kiter))
        {
            st.freers[kiter->GetGUID()] = kiter->GetGUID();
            continue;
        }

        Player* best = nullptr;
        std::tuple<bool, float, ObjectGuid> bestKey;
        for (Player* member : members)
        {
            if (member == kiter || !IsDutyBot(member) || Dreaming(member) || Kiting(st, member) ||
                st.freers.count(member->GetGUID()))
                continue;

            Freedom const* freedom = ReadyFreedom(member, kiter);
            if (!freedom)
                continue;

            auto const key = std::make_tuple(freedom != &FREEDOMS[0], member->GetExactDist(kiter), member->GetGUID());
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
            st.freers[best->GetGUID()] = kiter->GetGUID();
    }
}

Unit* GetVdZombieToSnare(PlayerbotAI* botAI, char const*& spell)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot) || IsHealer(bot))
        return nullptr;

    for (auto const& [zombieGuid, snarer] : st->snarer)
    {
        if (snarer != bot->GetGUID())
            continue;

        Creature* zombie = bot->GetMap()->GetCreature(zombieGuid);
        if (!zombie || !zombie->IsAlive() || zombie->HasAuraType(SPELL_AURA_MOD_DECREASE_SPEED))
            continue;

        spell = ReadySnare(bot, zombie);
        if (spell)
        {
            NoteDerived(bot, "vd.snare", spell);
            return zombie;
        }
    }

    NoteDerived(bot, "vd.snare", "none");
    return nullptr;
}

Unit* GetVdInterrupt(PlayerbotAI* botAI, char const*& spell)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot))
        return nullptr;

    auto const itr = st->kicks.find(bot->GetGUID());
    Creature* archmage = itr != st->kicks.end() ? bot->GetMap()->GetCreature(itr->second) : nullptr;
    spell = archmage && archmage->IsAlive() && CastingVolley(archmage) ? ReadyKick(bot, archmage) : nullptr;
    NoteDerived(bot, "vd.interrupt", spell ? "volley" : "none");
    return spell ? archmage : nullptr;
}

Unit* GetVdFreedom(PlayerbotAI* botAI, char const*& spell)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot))
        return nullptr;

    auto const itr = st->freers.find(bot->GetGUID());
    Player* kiter = itr != st->freers.end() ? ObjectAccessor::GetPlayer(*bot, itr->second) : nullptr;
    Freedom const* freedom = kiter && kiter->IsAlive() && Slowed(kiter) ? ReadyFreedom(bot, kiter) : nullptr;
    NoteDerived(bot, "vd.freedom", freedom ? freedom->label : "none");
    if (!freedom)
        return nullptr;

    spell = freedom->spell;
    return kiter;
}
}
