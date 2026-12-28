/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionHeals.h"
#include "AiFactory.h"
#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidPredictiveHealing.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <cstddef>
#include <tuple>
#include <vector>

namespace RsHalion
{
namespace
{
constexpr uint32 HEAL_AFTER_TANK_MS = 1500;
constexpr uint32 WAKE_QUIET_MS = 2500;
constexpr float GROUP_HEAL_UNDER_PCT = 85.0f;
constexpr std::size_t GROUP_HEAL_FROM = 3;
constexpr float GROUP_HEAL_REACH = 15.0f;
constexpr float CHAIN_HEAL_REACH = 12.5f;
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;

Player* HurtCarrierOf(HalionState const& state, Player* healer)
{
    for (auto const& [guid, carrier] : state.carriers)
    {
        Player* player = PlayerOf(healer, guid);
        if (player && player != healer && player->InSamePhase(healer) && AwaitsHealth(carrier, player) &&
            NearestHealerTo(player, true) == healer &&
            healer->GetExactDist(player) <= sPlayerbotAIConfig.HealDistance && healer->IsWithinLOSInMap(player))
            return player;
    }

    return nullptr;
}

std::vector<Player*> HurtRaiders(Player* healer)
{
    std::vector<Player*> hurt;
    for (Player* member : LivingIn(MembersOf(healer), RealmOf(healer)))
        if (!IsTankPlayer(member) && member->GetHealthPct() < GROUP_HEAL_UNDER_PCT &&
            PredictiveHealing::InHealReach(healer, member))
            hurt.push_back(member);

    return hurt;
}

Player* GroupHealCentre(PlayerbotAI* botAI, float reach)
{
    Player* bot = botAI->GetBot();
    HalionState const* state = LiveState(botAI);
    if (!state || state->stage != HalionStage::Both || !IsDutyBot(bot) || !IsHealer(bot) ||
        RealmOf(bot) != HalionRealm::Twilight || HurtCarrierOf(*state, bot))
        return nullptr;

    std::vector<Player*> const hurt = HurtRaiders(bot);
    if (hurt.size() < GROUP_HEAL_FROM)
        return nullptr;

    auto const worth = [&hurt, reach](Player* centre)
    {
        auto const reached = std::count_if(hurt.begin(), hurt.end(),
                                           [&](Player* member) { return member->GetExactDist(centre) <= reach; });
        return std::make_tuple(reached, -centre->GetHealthPct());
    };
    return *std::max_element(hurt.begin(), hurt.end(),
                             [&worth](Player* a, Player* b) { return worth(a) < worth(b); });
}

bool ManaTideDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->GetPowerPct(POWER_MANA) < static_cast<float>(sPlayerbotAIConfig.MediumMana) &&
           botAI->CanCastSpell("mana tide totem", bot);
}

std::vector<char const*> SelfHeals(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PRIEST:
            return {"power word: shield", "flash heal", "renew"};
        case CLASS_DRUID:
            return {"swiftmend", "rejuvenation", "nourish", "lifebloom"};
        case CLASS_SHAMAN:
            return {"riptide", "lesser healing wave"};
        case CLASS_PALADIN:
            return {"holy shock", "flash of light"};
        default:
            return {};
    }
}

bool HelpsHimself(PlayerbotAI* botAI, std::string const& name)
{
    Player* bot = botAI->GetBot();
    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || (bot->isMoving() && info->CalcCastTime(bot) > 0))
        return false;

    if (name == "power word: shield" && bot->HasAura(SPELL_WEAKENED_SOUL))
        return false;

    bool const lasts = name == "renew" || name == "rejuvenation" || name == "lifebloom";
    return !(lasts && botAI->HasAura(name, bot, false, true)) && botAI->CanCastSpell(name, bot);
}
}

Player* NearestHealerTo(Player* player, bool paladins)
{
    Player* nearest = nullptr;
    for (Player* member : LivingIn(MembersOf(player), RealmOf(player)))
        if (member != player && IsDutyBot(member) && IsHealer(member) &&
            (paladins || member->getClass() != CLASS_PALADIN) &&
            (!nearest || member->GetExactDist(player) < nearest->GetExactDist(player)))
            nearest = member;

    return nearest;
}

Player* GetHalionRealmHealTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    HalionState const* state = LiveState(botAI);
    if (!state || !IsDutyBot(bot) || !IsHealer(bot))
        return nullptr;

    if (Player* carrier = HurtCarrierOf(*state, bot))
        return carrier;

    Unit* pick = botAI->GetAiObjectContext()->GetValue<Unit*>("party member to heal")->Get();
    if (!pick || pick->InSamePhase(bot))
        return nullptr;

    Player* lowest = nullptr;
    for (Player* member : LivingIn(MembersOf(bot), RealmOf(bot)))
        if (member->GetHealthPct() < static_cast<float>(sPlayerbotAIConfig.AlmostFullHealth) &&
            (!lowest || member->GetHealthPct() < lowest->GetHealthPct()) &&
            bot->GetExactDist(member) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(member))
            lowest = member;

    return lowest;
}

Player* GetHalionGroupHeal(PlayerbotAI* botAI, std::string& spell)
{
    Player* bot = botAI->GetBot();
    std::vector<char const*> heals;
    if (bot->getClass() == CLASS_DRUID)
        heals = {"wild growth"};
    else if (bot->getClass() == CLASS_PRIEST && AiFactory::GetPlayerSpecTab(bot) != PRIEST_TAB_DISCIPLINE)
        heals = {"circle of healing", "prayer of mending"};

    Player* centre = heals.empty() ? nullptr : GroupHealCentre(botAI, GROUP_HEAL_REACH);
    if (!centre)
        return nullptr;

    for (char const* heal : heals)
        if (botAI->CanCastSpell(heal, centre))
        {
            spell = heal;
            return centre;
        }

    return nullptr;
}

Player* GetHalionChainHeal(PlayerbotAI* botAI, std::string& spell)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_SHAMAN || bot->isMoving())
        return nullptr;

    Player* centre = GroupHealCentre(botAI, CHAIN_HEAL_REACH);
    if (!centre)
        return nullptr;

    if (ManaTideDue(botAI))
    {
        spell = "mana tide totem";
        return bot;
    }

    spell = "chain heal";
    return botAI->CanCastSpell(spell, centre) ? centre : nullptr;
}

bool GetHalionSelfHeal(PlayerbotAI* botAI, std::string& spell)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot) || !HealsHimself(*state, bot))
        return false;

    for (char const* name : SelfHeals(bot))
        if (HelpsHimself(botAI, name))
        {
            spell = name;
            return true;
        }

    return false;
}

bool IsHalionHealEarly(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || state->stage == HalionStage::Twilight || !IsDutyBot(bot) || !IsHealer(bot))
        return false;

    HalionDragon const& dragon = state->physical;
    if (state->stage == HalionStage::Both)
        return RealmOf(bot) == HalionRealm::Physical && getMSTimeDiff(dragon.activeMs, getMSTime()) < WAKE_QUIET_MS;

    bool const tanked = dragon.heldMs && getMSTimeDiff(dragon.heldMs, getMSTime()) >= HEAL_AFTER_TANK_MS;
    return !dragon.released && !tanked;
}
}
