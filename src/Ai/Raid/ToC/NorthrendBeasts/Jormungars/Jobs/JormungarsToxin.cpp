/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsToxin.h"

#include <utility>

#include "NorthrendBeastsState.h"
#include "ObjectAccessor.h"
#include "RaidCombatHelpers.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr float WORM_TOXIN_HEAL_PCT = 80.0f;

Player* CarrierOf(Player* bot)
{
    ToxinHealState const* state = bot->IsAlive() ? FreshPart(bot, &BeastsFight::toxinHeals) : nullptr;
    if (!state)
        return nullptr;

    auto const duty = state->carrierOf.find(bot->GetGUID());
    return duty != state->carrierOf.end() ? ObjectAccessor::GetPlayer(*bot, duty->second) : nullptr;
}

char const* PurgeOf(Player* bot)
{
    ToxinHealState const* state =
        bot->IsAlive() && !ViewOf(bot).tank ? FreshPart(bot, &BeastsFight::toxinHeals) : nullptr;
    if (!state || state->cureRuns)
        return nullptr;

    Aura* toxin = bot->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PARALYTIC_TOXIN, bot));
    AuraEffect* slow = toxin ? toxin->GetEffect(EFFECT_0) : nullptr;
    if (!slow || slow->GetAmount() > WORM_TOXIN_STUCK_SLOW)
        return nullptr;

    return bot->getClass() == CLASS_PALADIN ? "divine shield" : bot->getClass() == CLASS_MAGE ? "ice block" : nullptr;
}
}

void RefreshToxinHeals(Player* bot, ToxinHealState& state)
{
    std::vector<Player*> carriers;
    std::vector<Player*> healers;
    bool bile = false;
    uint32 const toxinId = sSpellMgr->GetSpellIdForDifficulty(SPELL_PARALYTIC_TOXIN, bot);
    for (Player* raider : LivingRaiders(bot))
    {
        bile = bile || raider->HasAura(SPELL_BURNING_BILE);
        if (raider->HasAura(toxinId))
            carriers.push_back(raider);
        else if (PlayerbotAI::IsHeal(raider) && AiOf(raider))
            healers.push_back(raider);
    }

    JormungarsState const* worms = WormsOf(bot);
    state.cureRuns = bile && worms && worms->engaged;
    if (state.cureRuns)
        carriers.clear();

    GuidVector ended;
    for (auto const& [healer, carrier] : state.carrierOf)
        if (!Among(healers, healer) || !Among(carriers, carrier))
            ended.push_back(healer);
    for (ObjectGuid const& healer : ended)
        state.carrierOf.erase(healer);

    std::ranges::sort(carriers, {}, [](Player* carrier) { return carrier->GetGUID().GetRawValue(); });
    for (Player* carrier : carriers)
    {
        if (std::ranges::any_of(state.carrierOf, [carrier](auto const& duty)
                                { return duty.second == carrier->GetGUID(); }))
            continue;

        auto const free = [&state](Player* healer) { return !state.carrierOf.count(healer->GetGUID()); };
        auto const reach = [carrier](Player* healer)
        { return std::pair(healer->GetExactDist(carrier), healer->GetGUID().GetRawValue()); };
        if (Player* nearest = Lowest(healers, free, reach))
            state.carrierOf.Set(nearest->GetGUID(), carrier->GetGUID());
    }
}

bool ToxinCarrierHurt(Player* bot)
{
    Player* carrier = ViewOf(bot).heal ? CarrierOf(bot) : nullptr;
    return carrier && carrier->GetHealthPct() < WORM_TOXIN_HEAL_PCT &&
           bot->GetDistance(carrier) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(carrier);
}

bool HealToxinCarrier(Player* bot)
{
    Player* carrier = CarrierOf(bot);
    return carrier && CastRaidThroughputHeal(AiOf(bot), carrier);
}

bool ToxinPurgeDue(Player* bot)
{
    char const* purge = PurgeOf(bot);
    return purge && AiOf(bot)->CanCastSpell(purge, bot);
}

bool PurgeToxin(Player* bot)
{
    char const* purge = PurgeOf(bot);
    return purge && AiOf(bot)->CastSpell(purge, bot);
}
}
