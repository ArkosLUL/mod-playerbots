/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceCommon.h"

#include <cmath>
#include <tuple>

#include "FactionChampionsIce.h"
#include "SpellAuras.h"

namespace ToCFactionChampionsFight
{
std::vector<Member> Members(Player* bot)
{
    std::vector<Member> members;
    for (Player* player : Fighters(bot))
        members.push_back({player, PlayerbotAI::IsHeal(player)});

    return members;
}

void SortByRole(std::vector<Member>& members, bool healersFirst)
{
    std::ranges::sort(members, {}, [healersFirst](Member const& member)
                      { return std::pair(member.healer != healersFirst, member->GetGUID().GetRawValue()); });
}

void SortByNeed(std::vector<Member>& members)
{
    std::ranges::sort(members, {}, [](Member const& member)
                      { return std::tuple(!member.healer, member->GetHealthPct(), member->GetGUID().GetRawValue()); });
}

Member const* FindMember(std::vector<Member> const& members, ObjectGuid guid)
{
    auto const found =
        std::ranges::find_if(members, [guid](Member const& member) { return member->GetGUID() == guid; });
    return found != members.end() ? &*found : nullptr;
}

Member const* VictimIn(std::vector<Member> const& members, Unit* champion)
{
    Unit* victim = champion->GetVictim();
    return victim ? FindMember(members, victim->GetGUID()) : nullptr;
}

bool LastsAtLeast(Aura const* aura, int32 ms) { return aura && (aura->GetDuration() < 0 || aura->GetDuration() >= ms); }

bool MidCast(Player* player) { return player->IsNonMeleeSpellCast(false, false, true); }

bool FreeToAct(Player* player) { return InControl(player) && !MidCast(player); }

bool IsTankMember(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

bool HasIceDuty(Player* player) { return !IceDutyOf(player).IsEmpty(); }

bool IceAssigned(std::vector<Member> const& members, Unit* champion)
{
    return std::ranges::any_of(members, [champion](Member const& member)
                               { return IceDutyOf(member.player) == champion->GetGUID(); });
}

Position RingSpot(Unit* centre, float distance, uint32 bearing)
{
    float const angle = 2.0f * static_cast<float>(M_PI) * bearing / GRIP_BEARINGS;
    return Position(centre->GetPositionX() + distance * std::cos(angle),
                    centre->GetPositionY() + distance * std::sin(angle), centre->GetPositionZ());
}

bool ClearOfHazards(FactionChampionsDefenceState const& state, Position const& spot)
{
    return std::ranges::none_of(state.hazards, [&spot](HazardSource const& source)
                                { return spot.GetExactDist2d(source.pos) < source.clearance; });
}

bool Guarded(FactionChampionsDefenceState const& state, Unit* champion)
{
    return std::ranges::find(state.guarded, champion->GetGUID()) != state.guarded.end();
}

bool GripLands(Unit* target) { return target->IsInCombat() && Lands(SPELL_DEATH_GRIP, target); }

bool GripReadyIn(Player* dk, uint32 walkMs)
{
    return dk->GetSpellHistory()->GetRemainingCooldown(SPELL_DEATH_GRIP) <= GRIP_READY_SLACK_MS + walkMs;
}

bool SnareImmune(Unit* champion)
{
    return champion->HasAuraTypeWithMiscvalue(SPELL_AURA_MECHANIC_IMMUNITY, MECHANIC_SNARE) ||
           (champion->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL) &&
            champion->IsImmunedToDamage(SPELL_SCHOOL_MASK_MAGIC));
}

bool OwnChainsHold(Player* dk, Unit* champion, uint32 spareMs)
{
    Aura const* chains = champion->GetAura(SPELL_CHAINS_OF_ICE, dk->GetGUID());
    return chains && (chains->GetDuration() < 0 ||
                      chains->GetDuration() > ICE_RECAST_LEFT_MS + static_cast<int32>(spareMs));
}

bool FrostRuneReady(Player* dk)
{
    for (uint8 index = 0; index < MAX_RUNES; ++index)
        if (!dk->GetRuneCooldown(index) &&
            (dk->GetCurrentRune(index) == RUNE_FROST || dk->GetCurrentRune(index) == RUNE_DEATH))
            return true;

    return false;
}

bool ChainsReach(Player* dk, Unit* champion)
{
    return dk->IsWithinCombatRange(champion, CHAINS_OF_ICE_RANGE) && dk->IsWithinLOSInMap(champion);
}

bool CanChain(Player* dk, Unit* champion)
{
    return SpellReady(dk, SPELL_CHAINS_OF_ICE) && FrostRuneReady(dk) && ChainsReach(dk, champion);
}
}
