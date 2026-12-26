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
#include "SindragosaUnchained.h"
#include "SpellAuras.h"

namespace IccSindragosa
{
namespace
{
constexpr float HOLDER_FIRST_PCT = 60.0f;
constexpr float PLACE_SELF_HEAL_PCT = 60.0f;
constexpr uint32 SPELL_SG_BEACON_OF_LIGHT = 53563;
constexpr int32 LIGHT_BEACON_LOW_MS = 5000;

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

bool HealsFirst(SgState const& st, Player* bot, Player* holder)
{
    auto const duty = st.healer.find(bot->GetGUID());
    return duty != st.healer.end() && static_cast<HealDuty>(duty->second) == HealDuty::Tanks &&
           holder->GetHealthPct() < HOLDER_FIRST_PCT &&
           bot->GetExactDist(holder) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(holder);
}

Player* LowHolder(SgState const& st, Player* bot)
{
    Player* holder = st.phase == IccSindragosaPhaseId::Last ? PlayerOf(bot, st.holder) : nullptr;
    return holder && holder->IsAlive() && !IsTombed(holder) && HealsFirst(st, bot, holder) ? holder : nullptr;
}

bool TakesHeal(Player* member) { return member->GetHealthPct() < sPlayerbotAIConfig.AlmostFullHealth; }

float HealPickPct(Player* member)
{
    return TakesHeal(member) ? HealthPctAfterBacklash(member) : member->GetHealthPct();
}

bool HealsSelfFirst(SgState const& st, Player* bot)
{
    return HealPlaceDuty(st, bot) == HealDuty::Tanks && TakesHeal(bot) &&
           HealthPctAfterBacklash(bot, 1) < PLACE_SELF_HEAL_PCT;
}

Player* TankInDanger(SgState const& st, Player* bot)
{
    SgBotState const* bs = BotOf(st, bot);
    Player* tank = bs && bs->tankHeal ? PlayerOf(bot, bs->tankHeal) : nullptr;
    return tank && tank->IsAlive() && !IsTombed(tank) ? tank : nullptr;
}

bool KeepsLightBeacon(Player* bot)
{
    return bot->getClass() == CLASS_PALADIN && IsDutyBot(bot) && IsHealer(bot);
}

Player* LightBeaconTank(SgState const& st, Player* bot)
{
    if (st.phase == IccSindragosaPhaseId::Air)
        for (Player* member : MembersOnMap(bot))
            if (IsTankPlayer(member) && member->IsAlive() && PredictiveHealing::HoldsBeacon(bot, member))
                return member;

    return PlayerOf(bot, st.holder);
}
}

void AssignHealers(SgState& st, std::vector<Player*> const& members, Creature* boss)
{
    std::vector<Player*> healers;
    std::unordered_map<ObjectGuid, uint8> wanted;
    if (boss->IsInCombat())
        for (Player* member : members)
        {
            if (!CanHeal(st, member))
                continue;

            if (HealDuty const duty = HealPlaceDuty(st, member); duty != HealDuty::None)
                wanted[member->GetGUID()] = static_cast<uint8>(duty);
            else
                healers.push_back(member);
        }

    std::sort(healers.begin(), healers.end(),
              [](Player* a, Player* b)
              { return std::make_pair(HealerRank(a), a->GetGUID()) < std::make_pair(HealerRank(b), b->GetGUID()); });

    size_t const raid = RaidHealerCount(healers.size());
    for (size_t i = 0; i < healers.size(); ++i)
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

Player* GetSgLowHolder(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    return st && CanHeal(*st, bot) ? LowHolder(*st, bot) : nullptr;
}

Player* GetSgHealFirst(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !CanHeal(*st, bot))
        return nullptr;

    if (Player* holder = LowHolder(*st, bot))
        return holder;

    return !TankInDanger(*st, bot) && HealsSelfFirst(*st, bot) ? bot : nullptr;
}

Player* GetSgHealTarget(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !CanHeal(*st, bot))
        return nullptr;

    if (Player* holder = LowHolder(*st, bot))
        return holder;

    if (Player* tank = TankInDanger(*st, bot))
        return tank;

    if (HealsSelfFirst(*st, bot))
        return bot;

    auto const duty = st->healer.find(bot->GetGUID());
    if (duty == st->healer.end())
        return nullptr;

    bool const tanks = static_cast<HealDuty>(duty->second) == HealDuty::Tanks;
    float const almostFull = static_cast<float>(sPlayerbotAIConfig.AlmostFullHealth);
    float const below = tanks ? almostFull : static_cast<float>(sPlayerbotAIConfig.MediumHealth);
    Player* best = nullptr;
    std::pair<bool, float> bestKey;
    std::vector<Player*> const members = MembersOnMap(bot);
    for (Player* member : members)
    {
        bool const tank = IsTankPlayer(member) || RoleOf(*st, member) != TankRole::None;
        bool const prisoner = HealablePrisoner(member);
        bool const first = prisoner || (!tanks && IsBeaconed(member));
        float const health = HealPickPct(member);
        std::pair<bool, float> const key(!first, health);
        if (tank != tanks || !member->IsAlive() || (IsTombed(member) && !prisoner) ||
            health >= (first ? almostFull : below) ||
            (best && key >= bestKey) || bot->GetExactDist(member) > sPlayerbotAIConfig.HealDistance ||
            !bot->IsWithinLOSInMap(member))
            continue;

        best = member;
        bestKey = key;
    }

    Player* holder = tanks && (!best || best->GetGUID() == st->holder) ? PlayerOf(bot, st->holder) : nullptr;
    bool const hurt = holder && holder->IsAlive() && !IsTombed(holder) && holder->GetHealthPct() < below;
    Player* feed = hurt ? LightBeaconFeed(members, bot, holder) : nullptr;
    return feed ? feed : best;
}

Player* LightBeaconFeed(std::vector<Player*> const& members, Player* healer, Player* holder)
{
    if (!PredictiveHealing::HoldsBeacon(healer, holder))
        return nullptr;

    Player* lowest = nullptr;
    float below = sPlayerbotAIConfig.AlmostFullHealth;
    for (Player* member : members)
    {
        float const health = HealPickPct(member);
        if (member == holder || !member->IsAlive() || IsTombed(member) || health >= below ||
            !PredictiveHealing::InHealReach(healer, member) ||
            !PredictiveHealing::BeaconCopies(healer, member, holder))
            continue;

        lowest = member;
        below = health;
    }

    return lowest;
}

Player* GetSgLightBeaconTarget(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !KeepsLightBeacon(bot) || !CanHeal(*st, bot))
        return nullptr;

    Player* tank = LightBeaconTank(*st, bot);
    if (!tank || !tank->IsAlive() || IsTombed(tank) || HealsFirst(*st, bot, tank) || HealsSelfFirst(*st, bot))
        return nullptr;

    Aura const* held = tank->GetAura(SPELL_SG_BEACON_OF_LIGHT, bot->GetGUID());
    if ((held && held->GetDuration() >= LIGHT_BEACON_LOW_MS) ||
        !bot->IsWithinCombatRange(tank, PredictiveHealing::BEACON_RANGE) ||
        !botAI->CanCastSpell(SPELL_SG_BEACON_OF_LIGHT, tank))
        return nullptr;

    return tank;
}

bool IsSgLightBeaconHeld(PlayerbotAI* botAI) { return KeepsLightBeacon(botAI->GetBot()) && IsSgLive(botAI); }
}
