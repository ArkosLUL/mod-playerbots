/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDots.h"

#include <algorithm>
#include <string>

#include "AiFactory.h"
#include "Creature.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsState.h"
#include "FactionChampionsTargets.h"
#include "Player.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "WarlockValues.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float DOT_MIN_LIFE_SECONDS = 8.0f;

bool SpreadsDots(Player* bot)
{
    uint8 const cls = bot->getClass();
    if (cls != CLASS_WARLOCK && cls != CLASS_PRIEST && cls != CLASS_DRUID)
        return false;

    uint8 const tab = AiFactory::GetPlayerSpecTab(bot);
    return cls == CLASS_WARLOCK  ? tab == WARLOCK_TAB_AFFLICTION || tab == WARLOCK_TAB_DEMONOLOGY
           : cls == CLASS_PRIEST ? tab == PRIEST_TAB_SHADOW
                                 : tab == DRUID_TAB_BALANCE;
}

bool IceNamed(FactionChampionsState const& state, ObjectGuid guid)
{
    if (guid == state.killTarget.Get() ||
        std::none_of(state.ice.begin(), state.ice.end(), [guid](auto const& duty) { return duty.second == guid; }))
        return false;

    Champion const* champion = state.Fighting(guid);
    return champion && champion->touchable;
}

bool HoldBreaksOnDot(Player* bot, Unit* unit)
{
    if (IsCcProtected(bot, unit))
        return true;

    for (AuraType type : {SPELL_AURA_MOD_FEAR, SPELL_AURA_MOD_STUN, SPELL_AURA_MOD_CONFUSE, SPELL_AURA_MOD_ROOT,
                          SPELL_AURA_TRANSFORM})
        for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
            if (effect->GetCasterGUID().IsPlayer() && BreaksOnDamage(effect->GetId()))
                return true;

    return std::ranges::any_of(Raiders(bot),
                               [unit](Player* member)
                               {
                                   SpellInfo const* cast =
                                       member->IsInMap(unit) ? CastAt(member, unit->GetGUID()) : nullptr;
                                   return cast && BreaksOnDamage(cast->Id);
                               });
}

bool WarlockOwesKillTarget(PlayerbotAI* botAI, Player* bot, Unit* killTarget)
{
    if (!killTarget || bot->getClass() != CLASS_WARLOCK ||
        !bot->IsWithinCombatRange(killTarget, botAI->GetRange("spell")))
        return false;

    AiObjectContext* context = botAI->GetAiObjectContext();
    float const groupDps = AI_VALUE(float, "estimated group dps");
    if (groupDps > 0.0f && killTarget->GetHealth() / groupDps < DOT_MIN_LIFE_SECONDS)
        return false;

    auto const missing = [botAI, killTarget](std::string const& spell)
    { return !botAI->HasAura(spell, killTarget, false, true) && botAI->CanCastSpell(spell, killTarget); };

    if (missing("corruption"))
        return true;

    bool const agony = botAI->HasStrategy("curse of agony", BOT_STATE_COMBAT) ||
                       botAI->HasStrategy("curse of doom", BOT_STATE_COMBAT);
    if (agony && !HasOwnCurseOfDoom(botAI, killTarget) && missing("curse of agony"))
        return true;

    if (AiFactory::GetPlayerSpecTab(bot) == WARLOCK_TAB_DEMONOLOGY)
        return missing("immolate");

    return missing("unstable affliction") ||
           (AI_VALUE(Unit*, "current target") == killTarget && botAI->CanCastSpell("haunt", killTarget));
}
}

bool MayDot(Player* bot, Unit* unit)
{
    FactionChampionsState const* state = unit && SpreadsDots(bot) ? LiveChampions(bot) : nullptr;
    return state && IceNamed(*state, unit->GetGUID()) && !HoldBreaksOnDot(bot, unit);
}

bool CarriesSpreadDot(Unit* unit)
{
    for (AuraType type : {SPELL_AURA_PERIODIC_DAMAGE, SPELL_AURA_PERIODIC_LEECH})
        for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
            if (Player* caster = effect->GetCaster() ? effect->GetCaster()->ToPlayer() : nullptr)
                if (SpreadsDots(caster))
                    return true;

    return false;
}

bool SwarmDue(Player* bot)
{
    if (bot->getClass() != CLASS_DRUID || !SpreadsDots(bot) || !LiveChampions(bot))
        return false;

    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    return MayDot(bot, AI_VALUE2(Unit*, "attacker without aura", "insect swarm"));
}

void FactionChampionsDotExclusions(PlayerbotAI* botAI, GuidSet& exclusions, GuidVector const& candidates)
{
    Player* bot = botAI->GetBot();
    FactionChampionsState const* state = SpreadsDots(bot) ? LiveChampions(bot) : nullptr;
    if (!state)
        return;

    Unit* killTarget = AliveCreature(bot, state->killTarget.Get());
    bool const killTargetOnly =
        bot->GetPowerPct(POWER_MANA) < sPlayerbotAIConfig.LowMana || WarlockOwesKillTarget(botAI, bot, killTarget);
    for (ObjectGuid const guid : candidates)
    {
        if (killTarget && guid == killTarget->GetGUID())
            continue;

        Creature* champion = !killTargetOnly && IceNamed(*state, guid) ? AliveCreature(bot, guid) : nullptr;
        if (!champion || HoldBreaksOnDot(bot, champion))
            exclusions.insert(guid);
    }
}
}
