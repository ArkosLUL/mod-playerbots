/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceProtect.h"

#include <array>
#include <unordered_map>

#include "FactionChampionsBallKite.h"
#include "RaidDefensive.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr uint32 PROTECT_MIN_ATTACKERS = 2;
constexpr float PROTECT_HEALTH_PCT = 60.0f;
constexpr float MELEE_HAND_HEALTH_PCT = 50.0f;
constexpr uint32 SPELL_FORBEARANCE = 25771;
constexpr std::array<uint32, 3> HAND_OF_PROTECTION_RANKS = {10278, 5599, 1022};
constexpr uint32 SPELL_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_HAND_OF_SACRIFICE = 6940;
constexpr uint32 SPELL_DIVINE_SACRIFICE = 64205;
constexpr uint32 SPELL_DIVINE_GUARDIAN = 70940;
constexpr uint32 EXTERNALS[] = {HAND_OF_PROTECTION_RANKS[0], HAND_OF_PROTECTION_RANKS[1],
                                HAND_OF_PROTECTION_RANKS[2], SPELL_PAIN_SUPPRESSION,
                                SPELL_GUARDIAN_SPIRIT,       SPELL_HAND_OF_SACRIFICE};
constexpr float HAND_RANGE = 30.0f;
constexpr uint32 SPELL_HAND_OF_FREEDOM_PLAYER = 1044;
constexpr float FREEDOM_CHASER_REACH = 15.0f;
constexpr float PRIEST_EXTERNAL_RANGE = 40.0f;
constexpr float SACRIFICE_MIN_HEALTH_PCT = 50.0f;
constexpr std::array<uint32, 5> LAY_ON_HANDS_RANKS = {48788, 27154, 10310, 2800, 633};
constexpr float LAY_ON_HANDS_PCT = 20.0f;
constexpr uint32 LAY_ON_HANDS_GAP_MS = 15000;
constexpr uint32 LAY_ON_HANDS_HOLD_MS = 2000;
constexpr float LAY_ON_HANDS_RANGE = 40.0f;

struct Cover
{
    bool handOfProtection = false;
    bool others = false;
};

using AttackerCounts = std::unordered_map<ObjectGuid, uint32>;

bool ProtectCovered(Player* member)
{
    return member->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL) ||
           std::ranges::any_of(EXTERNALS, [member](uint32 spellId) { return member->HasAura(spellId); });
}

Cover CoverFor(AttackerCounts const& attackers, Member const& member)
{
    auto const found = attackers.find(member->GetGUID());
    if (found == attackers.end() || ProtectCovered(member.player))
        return {};

    uint32 const hits = found->second;
    float const health = member->GetHealthPct();
    bool const preempt = hits >= FOCUS_PREEMPT_CHAMPIONS && !IsTankMember(member.player);
    return {preempt && !member->HasAura(SPELL_FORBEARANCE) &&
                (member.healer || PlayerbotAI::IsRanged(member.player) || health <= MELEE_HAND_HEALTH_PCT),
            preempt || (hits >= PROTECT_MIN_ATTACKERS && health <= PROTECT_HEALTH_PCT)};
}

uint32 ReadyExternal(Player* caster, Player* member, Cover cover)
{
    bool const self = caster == member;
    float const distance = self ? 0.0f : caster->GetExactDist(member);
    if (caster->getClass() == CLASS_PRIEST && cover.others && distance <= PRIEST_EXTERNAL_RANGE)
        for (uint32 spellId : {SPELL_PAIN_SUPPRESSION, SPELL_GUARDIAN_SPIRIT})
            if (SpellReady(caster, spellId))
                return spellId;

    if (caster->getClass() != CLASS_PALADIN || distance > HAND_RANGE)
        return 0;

    uint32 const hand = FirstKnownRank(caster, HAND_OF_PROTECTION_RANKS);
    if (cover.handOfProtection && SpellReady(caster, hand))
        return hand;

    return cover.others && !self && caster->GetHealthPct() >= SACRIFICE_MIN_HEALTH_PCT &&
                   SpellReady(caster, SPELL_HAND_OF_SACRIFICE)
               ? SPELL_HAND_OF_SACRIFICE
               : 0;
}

uint32 ExternalRank(uint32 spellId)
{
    return spellId == SPELL_PAIN_SUPPRESSION    ? 1
           : spellId == SPELL_GUARDIAN_SPIRIT   ? 2
           : spellId == SPELL_HAND_OF_SACRIFICE ? 3
                                                : 0;
}

AttackerCounts CountAttackers(FactionChampionsDefenceState const& state, std::vector<Unit*> const& champions)
{
    AttackerCounts attackers;
    for (Unit* champion : champions)
    {
        Unit* victim = champion->HasUnitState(UNIT_STATE_LOST_CONTROL) ? nullptr : HeldBy(champion);
        if (victim &&
            (!IsMelee(champion) || champion->GetExactDist2d(victim) <= SwingReach(champion, victim)))
            ++attackers[victim->GetGUID()];
    }

    for (auto const& [guid, predicted] : state.predicted)
        attackers[guid] = std::max(attackers[guid], predicted);

    return attackers;
}

void KeepLayOnHands(FactionChampionsDefenceState& state, std::vector<Member> const& members,
                    std::vector<Member>& casters, uint32 now)
{
    std::erase_if(state.layOnHandsDuties,
                  [&](auto const& held)
                  {
                      LayOnHandsDuty const& duty = held.second;
                      Member const* caster = FindMember(members, held.first);
                      if (!caster || !FindMember(members, duty.member) ||
                          (*caster)->GetSpellHistory()->HasCooldown(duty.spellId) ||
                          getMSTimeDiff(duty.sinceMs, now) >= LAY_ON_HANDS_HOLD_MS)
                          return true;

                      state.protects[held.first] = {duty.member, duty.spellId};
                      std::erase_if(casters, [caster](Member const& each) { return each.player == caster->player; });
                      return false;
                  });
}

void DealDivineSacrifice(FactionChampionsDefenceState& state, std::vector<Member> const& members,
                         std::vector<Member> const& focused, AttackerCounts const& attackers,
                         std::vector<Member>& casters)
{
    SpellInfo const* guardian = sSpellMgr->GetSpellInfo(SPELL_DIVINE_GUARDIAN);
    float const reach = guardian ? guardian->Effects[EFFECT_0].CalcRadius() : 0.0f;
    if (reach <= 0.0f || std::ranges::any_of(members, [](Member const& member)
                                             { return member->HasAura(SPELL_DIVINE_GUARDIAN); }))
        return;

    for (Member const& member : focused)
    {
        if (attackers.at(member->GetGUID()) < FOCUS_PREEMPT_CHAMPIONS || IsTankMember(member.player) ||
            std::ranges::any_of(state.protects, [&member](auto const& duty)
                                { return duty.second.target == member->GetGUID(); }))
            continue;

        auto const caster = std::ranges::find_if(
            casters,
            [&member, reach](Member const& each)
            {
                return each->getClass() == CLASS_PALADIN && RaidHasDivineGuardian(each.player) &&
                       each->GetHealthPct() >= SACRIFICE_MIN_HEALTH_PCT &&
                       SpellReady(each.player, SPELL_DIVINE_SACRIFICE) && each->GetExactDist(member.player) <= reach;
            });
        if (caster == casters.end())
            continue;

        state.protects[(*caster)->GetGUID()] = {member->GetGUID(), SPELL_DIVINE_SACRIFICE};
        casters.erase(caster);
        return;
    }
}

void DealLayOnHands(FactionChampionsDefenceState& state, std::vector<Member> const& members,
                    std::vector<Unit*> const& champions, std::vector<Member>& casters, uint32 now)
{
    std::vector<Member> dying = members;
    std::erase_if(dying,
                  [&](Member const& member)
                  {
                      auto const last = state.layOnHands.find(member->GetGUID());
                      return member->GetHealthPct() > LAY_ON_HANDS_PCT || ProtectCovered(member.player) ||
                             (last != state.layOnHands.end() &&
                              getMSTimeDiff(last->second, now) < LAY_ON_HANDS_GAP_MS) ||
                             std::ranges::none_of(champions, [&member](Unit* champion)
                                                  { return champion->GetVictim() == member.player; });
                  });
    SortByNeed(dying);
    for (Member const& member : dying)
    {
        auto const caster = std::ranges::find_if(
            casters,
            [&member](Member const& each)
            {
                return each.player != member.player && each->getClass() == CLASS_PALADIN &&
                       SpellReady(each.player, FirstKnownRank(each.player, LAY_ON_HANDS_RANKS)) &&
                       each->GetExactDist(member.player) <= LAY_ON_HANDS_RANGE &&
                       each->IsWithinLOSInMap(member.player);
            });
        if (caster == casters.end())
            continue;

        uint32 const rank = FirstKnownRank(caster->player, LAY_ON_HANDS_RANKS);
        state.protects[(*caster)->GetGUID()] = {member->GetGUID(), rank};
        state.layOnHandsDuties[(*caster)->GetGUID()] = {member->GetGUID(), rank, now};
        state.layOnHands[member->GetGUID()] = now;
        casters.erase(caster);
    }
}

bool ChampionRootOrSnare(Player* member)
{
    uint64 const freed = (1ULL << MECHANIC_ROOT) | (1ULL << MECHANIC_SNARE);
    return std::ranges::any_of(member->GetAppliedAuras(),
                               [](auto const& applied)
                               {
                                   Aura const* aura = applied.second->GetBase();
                                   ObjectGuid const caster = aura->GetCasterGUID();
                                   return caster.IsCreature() && IsFactionChampion(caster.GetEntry()) &&
                                          (aura->GetSpellInfo()->GetAllEffectsMechanicMask() & freed);
                               });
}
}

void UpdateProtect(FactionChampionsDefenceState& state, std::vector<Member> const& members,
                   std::vector<Unit*> const& champions, uint32 now)
{
    state.protects.clear();

    AttackerCounts const attackers = CountAttackers(state, champions);
    std::vector<Member> focused = members;
    std::erase_if(focused,
                  [&attackers](Member const& member)
                  {
                      Cover const cover = CoverFor(attackers, member);
                      return !cover.others && !cover.handOfProtection;
                  });
    SortByNeed(focused);

    std::vector<Member> casters = members;
    std::erase_if(casters,
                  [](Member const& member)
                  {
                      return (member->getClass() != CLASS_PALADIN && member->getClass() != CLASS_PRIEST) ||
                             !AiOf(member.player) || !FreeToAct(member.player);
                  });
    SortByRole(casters, false);

    KeepLayOnHands(state, members, casters, now);
    for (Member const& member : focused)
    {
        Cover const cover = CoverFor(attackers, member);
        auto const external = [&member, cover](Member const& caster)
        { return ReadyExternal(caster.player, member.player, cover); };
        Member const caster = Lowest(
            casters,
            [&](Member const& each)
            { return external(each) && (each.player == member.player || each->IsWithinLOSInMap(member.player)); },
            [&](Member const& each) { return ExternalRank(external(each)); });
        if (!caster)
            continue;

        state.protects[caster->GetGUID()] = {member->GetGUID(), external(caster)};
        std::erase_if(casters, [&caster](Member const& each) { return each.player == caster.player; });
    }

    DealDivineSacrifice(state, members, focused, attackers, casters);
    DealLayOnHands(state, members, champions, casters, now);
}

void UpdateFreedom(FactionChampionsDefenceState& state, std::vector<Member> const& members,
                   std::vector<Unit*> const& champions)
{
    state.freedoms.clear();

    std::vector<Member> held = members;
    std::erase_if(held,
                  [&champions](Member const& member)
                  {
                      Player* player = member.player;
                      return player->HasAura(SPELL_HAND_OF_FREEDOM_PLAYER) || !ChampionRootOrSnare(player) ||
                             std::ranges::none_of(champions,
                                                  [player](Unit* champion)
                                                  {
                                                      return KitesFrom(player, champion) &&
                                                             player->GetExactDist2d(champion) <= FREEDOM_CHASER_REACH;
                                                  });
                  });
    if (held.empty())
        return;

    SortByNeed(held);
    std::vector<Player*> paladins;
    for (Member const& member : members)
        if (member->getClass() == CLASS_PALADIN && AiOf(member.player) && FreeToAct(member.player) &&
            !state.protects.contains(member->GetGUID()) && SpellReady(member.player, SPELL_HAND_OF_FREEDOM_PLAYER))
            paladins.push_back(member.player);

    for (Member const& member : held)
        NearestTakes(paladins, member.player,
                     [&state, player = member.player](Player* paladin)
                     {
                         if (!paladin->IsWithinDistInMap(player, HAND_RANGE) || !paladin->IsWithinLOSInMap(player))
                             return false;

                         state.freedoms[paladin->GetGUID()] = {player->GetGUID(), SPELL_HAND_OF_FREEDOM_PLAYER};
                         return true;
                     });
}

SpellAt<uint32> ProtectOrder(Player* bot) { return LiveDuty(bot, &FactionChampionsDefenceState::protects); }

bool CastProtect(Player* bot)
{
    SpellAt<uint32> const cover = ProtectOrder(bot);
    if (!cover || cover.spell != SPELL_DIVINE_SACRIFICE)
        return cover && AiOf(bot)->CastSpell(cover.spell, cover.target);

    if (!AiOf(bot)->CastSpell(cover.spell, bot))
        return false;

    FinishRaidCover(AiOf(bot), RaidCover::DivineSacrifice);
    return true;
}

SpellAt<uint32> FreedomOrder(Player* bot)
{
    return bot->getClass() == CLASS_PALADIN ? LiveDuty(bot, &FactionChampionsDefenceState::freedoms)
                                            : SpellAt<uint32>{};
}
}
