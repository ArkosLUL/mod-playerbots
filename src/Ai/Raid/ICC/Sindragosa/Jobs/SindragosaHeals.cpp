/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaHeals.h"

#include <algorithm>
#include <unordered_map>
#include <utility>
#include <vector>

#include "AiFactory.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"

namespace IccSindragosa
{
namespace
{
uint8 HealerRank(Player* member)
{
    switch (member->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_PRIEST:
            return AiFactory::GetPlayerSpecTab(member) == PRIEST_TAB_DISCIPLINE ? 1 : 4;
        case CLASS_DRUID:
            return 2;
        case CLASS_SHAMAN:
            return 3;
        default:
            return 5;
    }
}

bool CanHeal(SgState const& st, Player* member)
{
    if (!IsDutyBot(member) || !IsHealer(member) || !member->IsAlive() || IsTombed(member))
        return false;

    auto const bs = st.bots.find(member->GetGUID());
    return bs == st.bots.end() || !bs->second.unchainedHeld;
}

size_t RaidHealerCount(size_t healers) { return healers < 2 ? 0 : std::max<size_t>(1, (healers * 2 + 2) / 5); }

bool HealablePrisoner(Player* member)
{
    return IsTombed(member) && member->HasAura(SPELL_SG_ASPHYXIATION) &&
           !member->HasAura(SPELL_SG_ICE_TOMB_UNTARGETABLE);
}

Player* BlockPrisoner(SgState const& st, SgBotState const* bs, Player* bot)
{
    TombInfo const* tomb = bs && bs->walk == WalkKind::Block ? FindTomb(st, bs->blockTomb) : nullptr;
    Player* prisoner = tomb ? PlayerOf(bot, tomb->prisoner) : nullptr;
    if (!prisoner || !prisoner->IsAlive() || !HealablePrisoner(prisoner) ||
        prisoner->GetHealthPct() >= static_cast<float>(sPlayerbotAIConfig.AlmostFullHealth) ||
        bot->GetExactDist(prisoner) > sPlayerbotAIConfig.HealDistance || !bot->IsWithinLOSInMap(prisoner))
        return nullptr;

    return prisoner;
}
}

void AssignHealers(SgState& st, std::vector<Player*> const& members, Creature* boss)
{
    std::vector<Player*> healers;
    if (boss->IsInCombat())
        for (Player* member : members)
            if (CanHeal(st, member))
                healers.push_back(member);

    std::sort(healers.begin(), healers.end(),
              [](Player* a, Player* b)
              { return std::make_pair(HealerRank(a), a->GetGUID()) < std::make_pair(HealerRank(b), b->GetGUID()); });

    size_t const raid = RaidHealerCount(healers.size());
    std::unordered_map<ObjectGuid, uint8> wanted;
    for (size_t i = 0; raid && i < healers.size(); ++i)
        wanted[healers[i]->GetGUID()] =
            static_cast<uint8>(i < healers.size() - raid ? HealDuty::Tanks : HealDuty::Raid);

    std::vector<ObjectGuid> gone;
    for (auto const& entry : st.healer)
        if (!wanted.count(entry.first))
            gone.push_back(entry.first);

    for (ObjectGuid const& guid : gone)
        st.healer.erase(guid);

    for (auto const& [guid, duty] : wanted)
        st.healer.Set(guid, duty);
}

Player* GetSgHealTarget(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !CanHeal(*st, bot))
        return nullptr;

    SgBotState const* bs = BotOf(*st, bot);
    if (bs && bs->tankHeal)
        if (Player* tank = PlayerOf(bot, bs->tankHeal); tank && tank->IsAlive() && !IsTombed(tank))
            return tank;

    if (Player* prisoner = BlockPrisoner(*st, bs, bot))
        return prisoner;

    auto const duty = st->healer.find(bot->GetGUID());
    if (duty == st->healer.end())
        return nullptr;

    bool const tanks = static_cast<HealDuty>(duty->second) == HealDuty::Tanks;
    float const almostFull = static_cast<float>(sPlayerbotAIConfig.AlmostFullHealth);
    float const below = tanks ? almostFull : static_cast<float>(sPlayerbotAIConfig.MediumHealth);
    Player* best = nullptr;
    std::pair<bool, float> bestKey;
    for (Player* member : MembersOnMap(bot))
    {
        bool const tank = IsTankPlayer(member) || RoleOf(*st, member) != TankRole::None;
        bool const prisoner = HealablePrisoner(member);
        bool const first = prisoner || (!tanks && IsBeaconed(member));
        float const health = member->GetHealthPct();
        std::pair<bool, float> const key(!first, health);
        if (tank != tanks || !member->IsAlive() || (IsTombed(member) && !prisoner) ||
            health >= (first ? almostFull : below) ||
            (best && key >= bestKey) || bot->GetExactDist(member) > sPlayerbotAIConfig.HealDistance ||
            !bot->IsWithinLOSInMap(member))
            continue;

        best = member;
        bestKey = key;
    }

    return best;
}
}
