/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceDispels.h"

#include <array>

#include "FactionChampionsTargets.h"
#include "SharedDefines.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float DISPEL_RANGE = 30.0f;

constexpr float MASS_DISPEL_RANGE = 30.0f;
constexpr float MASS_DISPEL_ALLY_RADIUS = 15.0f;

constexpr float PURGE_RANGE = 30.0f;

constexpr int32 CC_MIN_LEFT_MS = 2000;
constexpr int32 SHIELD_MIN_LEFT_MS = 3000;

constexpr std::array<uint32, 2> DISPEL_MAGIC_RANKS = {988, 527};
constexpr std::array<uint32, 2> PURGE_RANKS = {8012, 370};

struct CcCure
{
    uint8 cls;
    DispelType type;
    char const* name;
    uint32 rank;
    bool removesMagic;
};

constexpr CcCure CC_CURES[] = {
    {CLASS_PRIEST, DISPEL_MAGIC, "dispel magic", DISPEL_MAGIC_RANKS[0], true},
    {CLASS_PRIEST, DISPEL_MAGIC, "dispel magic", DISPEL_MAGIC_RANKS[1], true},
    {CLASS_PALADIN, DISPEL_MAGIC, "cleanse", 4987, true},
    {CLASS_PALADIN, DISPEL_POISON, "cleanse", 4987, true},
    {CLASS_MAGE, DISPEL_CURSE, "remove curse", 475, false},
    {CLASS_DRUID, DISPEL_CURSE, "remove curse", 2782, false},
    {CLASS_DRUID, DISPEL_POISON, "abolish poison", 2893, false},
    {CLASS_DRUID, DISPEL_POISON, "cure poison", 8946, false},
    {CLASS_SHAMAN, DISPEL_CURSE, "cleanse spirit", 51886, false},
    {CLASS_SHAMAN, DISPEL_POISON, "cleanse spirit", 51886, false},
    {CLASS_SHAMAN, DISPEL_POISON, "cure toxins", 526, false},
};

struct CountedCc
{
    uint32 spellId;
    DispelType type;
    bool healersOnly;
};

constexpr CountedCc COUNTED_CC[] = {
    {SPELL_POLYMORPH, DISPEL_MAGIC, false},
    {SPELL_FEAR, DISPEL_MAGIC, false},
    {SPELL_PSYCHIC_SCREAM, DISPEL_MAGIC, false},
    {SPELL_REPENTANCE, DISPEL_MAGIC, false},
    {SPELL_HAMMER_OF_JUSTICE_HOLY, DISPEL_MAGIC, false},
    {SPELL_HAMMER_OF_JUSTICE_RET, DISPEL_MAGIC, false},
    {SPELL_SILENCE, DISPEL_MAGIC, true},
    {SPELL_STRANGULATE, DISPEL_MAGIC, true},
    {SPELL_HEX, DISPEL_CURSE, false},
    {SPELL_WYVERN_STING, DISPEL_POISON, false},
};

constexpr DispelType CC_DISPEL_ORDER[] = {DISPEL_MAGIC, DISPEL_CURSE, DISPEL_POISON};

constexpr uint32 PURGED_BUFFS[] = {SPELL_HAND_OF_PROTECTION, SPELL_EARTH_SHIELD,    SPELL_HEROISM,
                                   SPELL_BLOODLUST,          SPELL_AVENGING_WRATH, SPELL_BARKSKIN};
constexpr uint32 PURGED_SCALED_BUFFS[] = {SPELL_HAND_OF_FREEDOM, SPELL_POWER_WORD_SHIELD, SPELL_RENEW,
                                          SPELL_RIPTIDE,         SPELL_REJUVENATION,      SPELL_LIFEBLOOM,
                                          SPELL_REGROWTH};
constexpr uint32 PACK_BUFFS[] = {SPELL_HEROISM, SPELL_BLOODLUST, SPELL_AVENGING_WRATH};
constexpr uint32 PACK_SCALED_BUFFS[] = {SPELL_HAND_OF_FREEDOM};

CcCure const* CureFor(Player* dispeller, Player* held, DispelType type, bool backfires)
{
    uint8 const cls = dispeller->getClass();
    auto const cure = std::ranges::find_if(CC_CURES, [dispeller, cls, type](CcCure const& option)
                                           { return option.cls == cls && option.type == type &&
                                                    dispeller->HasSpell(option.rank); });
    bool const fits = cure != std::end(CC_CURES) && dispeller != held && !(cure->removesMagic && backfires) &&
                      SpellReady(dispeller, cure->rank) && dispeller->IsWithinDistInMap(held, DISPEL_RANGE) &&
                      dispeller->IsWithinLOSInMap(held);
    return fits ? &*cure : nullptr;
}

uint32 CountedCcTypes(Member const& member)
{
    uint32 types = 0;
    for (CountedCc const& cc : COUNTED_CC)
        if ((!cc.healersOnly || member.healer) && LastsAtLeast(member->GetAura(cc.spellId), CC_MIN_LEFT_MS))
            types |= 1u << cc.type;

    return types;
}

bool Shielded(Unit* champion, uint32 shield)
{
    return champion && LastsAtLeast(champion->GetAura(shield), SHIELD_MIN_LEFT_MS);
}

Unit* ShieldedTarget(Player* bot, Unit* killTarget)
{
    if (Shielded(killTarget, SPELL_HAND_OF_PROTECTION) || Shielded(killTarget, SPELL_DIVINE_SHIELD))
        return killTarget;

    Unit* suspended = SuspendedTarget(bot);
    return Shielded(suspended, SPELL_DIVINE_SHIELD) ? suspended : nullptr;
}

bool Carries(Unit* champion, std::span<uint32 const> buffs, std::span<uint32 const> scaledBuffs)
{
    return std::ranges::any_of(buffs, [champion](uint32 buff) { return champion->HasAura(buff); }) ||
           std::ranges::any_of(scaledBuffs, [champion](uint32 buff)
                               { return champion->HasAura(sSpellMgr->GetSpellIdForDifficulty(buff, champion)); });
}

char const* ReadyPurge(Member const& member)
{
    bool const shaman = member->getClass() == CLASS_SHAMAN;
    if (member.healer || (!shaman && member->getClass() != CLASS_PRIEST) || !AiOf(member.player) ||
        !SpellReady(member.player, FirstKnownRank(member.player, shaman ? PURGE_RANKS : DISPEL_MAGIC_RANKS)))
        return nullptr;

    return shaman ? "purge" : "dispel magic";
}
}

void UpdateCcDispels(FactionChampionsDefenceState& state, std::vector<Member> const& members)
{
    state.ccDispels.clear();

    std::vector<Member> held = members;
    std::erase_if(held, [](Member const& member) { return !CountedCcTypes(member); });
    if (held.empty())
        return;

    std::vector<Member> dispellers = members;
    std::erase_if(dispellers,
                  [](Member const& member) { return !FreeToAct(member.player) || !AiOf(member.player); });
    SortByRole(held, true);
    SortByRole(dispellers, false);
    for (Member const& member : held)
    {
        uint32 const types = CountedCcTypes(member);
        bool const backfires = CarriesUnstableAffliction(member.player);
        for (DispelType type : CC_DISPEL_ORDER)
        {
            CcCure const* cure = nullptr;
            auto const dispeller = std::ranges::find_if(
                dispellers,
                [&](Member const& candidate)
                {
                    cure = types & (1u << type) ? CureFor(candidate.player, member.player, type, backfires) : nullptr;
                    return cure != nullptr;
                });
            if (dispeller == dispellers.end())
                continue;

            state.ccDispels[(*dispeller)->GetGUID()] = {member->GetGUID(), cure->name};
            dispellers.erase(dispeller);
            break;
        }
    }
}

void UpdateMassDispel(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                      Unit* killTarget)
{
    state.massDispels.clear();

    Unit* target = ShieldedTarget(bot, killTarget);
    if (!target || std::ranges::any_of(members,
                                       [target](Member const& member)
                                       {
                                           return member->GetExactDist(target) <= MASS_DISPEL_ALLY_RADIUS &&
                                                  CarriesUnstableAffliction(member.player);
                                       }))
        return;

    std::vector<Member> priests = members;
    std::erase_if(priests,
                  [](Member const& member)
                  {
                      return member->getClass() != CLASS_PRIEST || !AiOf(member.player) ||
                             !SpellReady(member.player, SPELL_MASS_DISPEL) || !InControl(member.player);
                  });
    SortByRole(priests, false);
    for (Member const& priest : priests)
    {
        if (priest->IsWithinDist3d(target, MASS_DISPEL_RANGE) && priest->IsWithinLOSInMap(target))
        {
            state.massDispels[priest->GetGUID()] = {target->GetGUID(), "mass dispel"};
            return;
        }
    }
}

void UpdatePurge(FactionChampionsDefenceState& state, std::vector<Member> const& members,
                 std::vector<Unit*> const& champions, Unit* killTarget)
{
    state.purges.clear();

    std::vector<Member> purgers = members;
    std::erase_if(purgers, [](Member const& member) { return !ReadyPurge(member); });
    auto const nextPurger = [&purgers](Unit* champion)
    {
        return Lowest(
            purgers,
            [champion](Member const& member)
            {
                return InControl(member.player) && member->IsWithinDistInMap(champion, PURGE_RANGE) &&
                       member->IsWithinLOSInMap(champion);
            },
            [](Member const& member) { return member->GetGUID().GetRawValue(); });
    };

    bool const strips = killTarget && Carries(killTarget, PURGED_BUFFS, PURGED_SCALED_BUFFS);
    if (Member const purger = strips ? nextPurger(killTarget) : Member())
    {
        state.purges[purger->GetGUID()] = {killTarget->GetGUID(), ReadyPurge(purger)};
        std::erase_if(purgers, [&purger](Member const& member) { return member.player == purger.player; });
    }

    std::vector<Unit*> buffed;
    for (Unit* champion : champions)
        if (champion != killTarget && Carries(champion, PACK_BUFFS, PACK_SCALED_BUFFS))
            buffed.push_back(champion);

    std::ranges::stable_sort(buffed, {}, [&members](Unit* champion) { return !IceAssigned(members, champion); });
    for (Unit* champion : buffed)
    {
        if (Member const purger = nextPurger(champion))
        {
            state.purges[purger->GetGUID()] = {champion->GetGUID(), ReadyPurge(purger)};
            return;
        }
    }
}

SpellAt<char const*> CcDispelOrder(Player* bot) { return LiveDuty(bot, &FactionChampionsDefenceState::ccDispels); }

SpellAt<char const*> MassDispelOrder(Player* bot)
{
    return bot->getClass() == CLASS_PRIEST ? LiveDuty(bot, &FactionChampionsDefenceState::massDispels)
                                           : SpellAt<char const*>{};
}

bool CastMassDispel(Player* bot)
{
    SpellAt<char const*> const dispel = MassDispelOrder(bot);
    return dispel && StandForCast(bot, SPELL_MASS_DISPEL) && AiOf(bot)->CastSpell(dispel.spell, dispel.target);
}

SpellAt<char const*> PurgeOrder(Player* bot) { return LiveDuty(bot, &FactionChampionsDefenceState::purges); }

bool CarriesUnstableAffliction(Unit* unit)
{
    return unit && unit->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_UNSTABLE_AFFLICTION, unit));
}
}
