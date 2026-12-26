/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsBallOpener.h"

#include <span>

#include "Creature.h"
#include "FactionChampionsBallCommon.h"
#include "FactionChampionsDefenceGrip.h"
#include "FactionChampionsTargets.h"
#include "Map.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr uint32 OPENER_MIN_CHAMPIONS = 3;
constexpr float OPENER_MARGIN = 1.0f;

constexpr std::array<std::span<uint32 const>, 5> OPENER_SPELLS = {INTIMIDATING_SHOUT, PSYCHIC_SCREAM,
                                                                  HUNGERING_COLD, HOWL_OF_TERROR, FROST_NOVA};

bool IsHeroic(Player* bot)
{
    Map* map = bot->FindMap();
    return map && map->IsHeroic();
}

std::vector<Unit*> TrinketsInReach(Player* bot, Player* caster, SpellInfo const* info,
                                   std::vector<Unit*> const& champions)
{
    FactionChampionsDefenceState const* defence = DefenceOf(bot);
    float const radius = SpellRadius(info, caster);
    std::vector<Unit*> inReach;
    for (Unit* champion : champions)
    {
        float const distance = caster->GetExactDist2d(champion);
        if (distance <= radius + OPENER_MARGIN && defence && Guarded(*defence, champion))
            return {};

        if (distance <= radius - OPENER_MARGIN &&
            !champion->GetSpellHistory()->HasCooldown(SPELL_PVP_TRINKET) && !champion->IsImmunedToSpell(info))
            inReach.push_back(champion);
    }

    return inReach;
}
}

void UpdateOpener(BallState& state, Player* bot, std::vector<Player*> const& members,
                  std::vector<Unit*> const& champions)
{
    bool const due = IsHeroic(bot) && champions.size() >= OPENER_MIN_CHAMPIONS;
    Player* best = nullptr;
    uint32 bestSpell = 0;
    size_t bestCount = 0;
    for (Player* member : members)
    {
        if (!due || !AiOf(member) || PlayerbotAI::IsHeal(member) || !InControl(member) || DeathGripOrder(member))
            continue;

        for (std::span<uint32 const> ranks : OPENER_SPELLS)
        {
            uint32 const rank = FirstKnownRank(member, ranks);
            SpellInfo const* info = ReadyInstant(member, rank);
            size_t const count = info ? TrinketsInReach(bot, member, info, champions).size() : 0;
            if (count >= OPENER_MIN_CHAMPIONS &&
                (count > bestCount ||
                 (count == bestCount && state.opener.find(member->GetGUID()) != state.opener.end())))
            {
                best = member;
                bestSpell = rank;
                bestCount = count;
            }
        }
    }

    Release(state.opener, [best](ObjectGuid guid, uint32) { return !best || best->GetGUID() != guid; });
    if (best)
        state.opener.Set(best->GetGUID(), bestSpell);
}

SpellAt<uint32> OpenerOrder(Player* bot)
{
    BallState const* state = BallOf(bot);
    if (!state)
        return {};

    auto const held = state->opener.find(bot->GetGUID());
    SpellInfo const* info = held != state->opener.end() ? sSpellMgr->GetSpellInfo(held->second) : nullptr;
    if (!info)
        return {};

    if (!info->NeedsExplicitUnitTarget())
        return {bot, info->Id};

    return {NearestTo(bot, TrinketsInReach(bot, bot, info, ChampionsInCombat(bot)), [](Unit*) { return true; }),
            info->Id};
}
}
