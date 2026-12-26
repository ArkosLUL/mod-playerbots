/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceBattleRes.h"

#include <array>
#include <utility>

#include "FactionChampionsTargets.h"
#include "Spell.h"
#include "SpellInfo.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr std::array<uint32, 7> REBIRTH_RANKS = {48477, 26994, 20748, 20747, 20742, 20739, 20484};
constexpr float REBIRTH_RANGE = 30.0f;
constexpr float CORPSE_PACK_RADIUS = 8.0f;
constexpr std::ptrdiff_t CORPSE_PACK_MAX = 1;

bool WaitsForRes(Player* bot, Player* corpse)
{
    return corpse->IsInMap(bot) && !corpse->IsAlive() && corpse->getDeathState() == DeathState::Corpse &&
           !corpse->isResurrectRequested() &&
           (corpse->HasPlayerFlag(PLAYER_FLAGS_GHOST) || !corpse->GetUInt32Value(PLAYER_SELF_RES_SPELL)) &&
           (PlayerbotAI::IsHeal(corpse) || IsTankMember(corpse));
}

bool BeingResurrected(std::vector<Member> const& members, ObjectGuid corpse)
{
    return std::ranges::any_of(members,
                               [corpse](Member const& member)
                               {
                                   Spell const* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
                                   return spell && spell->m_targets.GetUnitTargetGUID() == corpse &&
                                          (spell->GetSpellInfo()->HasEffect(SPELL_EFFECT_RESURRECT) ||
                                           spell->GetSpellInfo()->HasEffect(SPELL_EFFECT_RESURRECT_NEW));
                               });
}

bool PackCrowded(std::vector<Unit*> const& champions, Unit* spot)
{
    return std::ranges::count_if(champions, [spot](Unit* champion)
                                 { return champion->GetExactDist2d(spot) <= CORPSE_PACK_RADIUS; }) > CORPSE_PACK_MAX;
}
}

void UpdateBattleRes(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                     std::vector<Unit*> const& champions)
{
    state.battleRes.clear();

    std::vector<Player*> corpses = Raiders(bot);
    std::erase_if(corpses, [&](Player* corpse)
                  { return !WaitsForRes(bot, corpse) || BeingResurrected(members, corpse->GetGUID()); });
    if (corpses.empty())
        return;

    std::ranges::sort(corpses, {}, [](Player* corpse)
                      { return std::pair(!PlayerbotAI::IsHeal(corpse), corpse->GetGUID().GetRawValue()); });

    std::vector<Player*> druids;
    for (Member const& member : members)
        if (member->getClass() == CLASS_DRUID && AiOf(member.player) && !IsTankMember(member.player) &&
            FreeToAct(member.player) && !PackCrowded(champions, member.player) &&
            SpellReady(member.player, FirstKnownRank(member.player, REBIRTH_RANKS)))
            druids.push_back(member.player);

    for (Player* corpse : corpses)
    {
        Player* druid = Lowest(
            druids,
            [corpse](Player* player)
            { return player->IsWithinDistInMap(corpse, REBIRTH_RANGE) && player->IsWithinLOSInMap(corpse); },
            [corpse](Player* player) { return player->GetExactDist(corpse); });
        if (!druid)
            continue;

        state.battleRes[druid->GetGUID()] = {corpse->GetGUID(), FirstKnownRank(druid, REBIRTH_RANKS)};
        std::erase(druids, druid);
    }
}

SpellAt<uint32> BattleResOrder(Player* bot)
{
    return bot->getClass() == CLASS_DRUID ? LiveDuty(bot, &FactionChampionsDefenceState::battleRes, false)
                                          : SpellAt<uint32>{};
}

bool CastBattleRes(Player* bot)
{
    SpellAt<uint32> const res = BattleResOrder(bot);
    return res && StandForCast(bot, res.spell) && AiOf(bot)->CastSpell(res.spell, res.target);
}

bool FactionChampionsCorpseCrowded(PlayerbotAI* botAI)
{
    return botAI && PackCrowded(ChampionsInCombat(botAI->GetBot()), botAI->GetBot());
}
}
