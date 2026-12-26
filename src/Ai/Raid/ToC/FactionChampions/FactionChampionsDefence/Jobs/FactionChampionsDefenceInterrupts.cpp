/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceInterrupts.h"

#include <array>

#include "Creature.h"
#include "Pet.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr std::array MELEE_INTERRUPTS = {"kick", "pummel", "shield bash", "mind freeze"};
constexpr std::array RANGED_INTERRUPTS = {"counterspell", "wind shear", "silence", "strangulate", "silencing shot"};
constexpr std::array<uint32, 2> SPELL_LOCK_RANKS = {19647, 19244};
constexpr float SPELL_LOCK_RANGE = 30.0f;

char const* ReadyInterrupt(Player* player, Unit* warlock, bool melee)
{
    PlayerbotAI* botAI = AiOf(player);
    if (!botAI || !InControl(player) || (melee ? !player->IsWithinMeleeRange(warlock) : MidCast(player)))
        return nullptr;

    AiObjectContext* context = botAI->GetAiObjectContext();
    std::span<char const* const> const names =
        melee ? std::span<char const* const>(MELEE_INTERRUPTS) : std::span<char const* const>(RANGED_INTERRUPTS);
    for (char const* name : names)
    {
        uint32 const id = AI_VALUE2(uint32, "spell id", name);
        SpellInfo const* info = id ? sSpellMgr->GetSpellInfo(id) : nullptr;
        if (info && player->HasSpell(id) && !player->GetSpellHistory()->HasCooldown(id) &&
            (melee || (player->IsWithinCombatRange(warlock, info->GetMaxRange(false, player)) &&
                       player->IsWithinLOSInMap(warlock))))
            return name;
    }

    Pet* pet = melee ? nullptr : player->GetPet();
    if (!pet || !pet->IsAlive() || pet->HasUnitState(UNIT_STATE_LOST_CONTROL))
        return nullptr;

    return std::ranges::any_of(SPELL_LOCK_RANKS,
                               [pet, warlock](uint32 rank)
                               {
                                   return pet->HasSpell(rank) && !pet->GetSpellHistory()->HasCooldown(rank) &&
                                          pet->IsWithinCombatRange(warlock, SPELL_LOCK_RANGE);
                               })
               ? "spell lock"
               : nullptr;
}
}

KickDuty KeepOrElectKicker(FactionChampionsDefenceState const& state, std::vector<Member> const& members,
                           Unit* warlock)
{
    auto const held = state.kicks.find(warlock->GetGUID());
    if (held != state.kicks.end())
        if (Member const* holder = FindMember(members, held->second.bot))
            if (char const* spell = ReadyInterrupt(holder->player, warlock, held->second.melee))
                return {held->second.bot, spell, held->second.melee};

    for (bool melee : {false, true})
    {
        Member const kicker = Lowest(
            members, [&](Member const& member) { return ReadyInterrupt(member.player, warlock, melee); },
            [warlock](Member const& member) { return member->GetExactDist2d(warlock); });
        if (kicker)
            return {kicker->GetGUID(), ReadyInterrupt(kicker.player, warlock, melee), melee};
    }

    return {};
}

SpellAt<char const*> ChannelInterruptOrder(Player* bot)
{
    if (FactionChampionsDefenceState const* state = DefenceOf(bot))
        for (auto const& [warlock, kick] : state->kicks)
            if (kick.bot == bot->GetGUID())
                return {AliveCreature(bot, warlock), kick.spell};

    return {};
}
}
