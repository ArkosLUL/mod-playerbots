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
#include "Group.h"
#include "Player.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "ToCEncounterGate.h"
#include "WarlockValues.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float DOT_MIN_LIFE_SECONDS = 8.0f;

bool SpreadsDots(Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_WARLOCK:
        {
            uint8 const tab = AiFactory::GetPlayerSpecTab(bot);
            return tab == WARLOCK_TAB_AFFLICTION || tab == WARLOCK_TAB_DEMONOLOGY;
        }
        case CLASS_PRIEST:
            return AiFactory::GetPlayerSpecTab(bot) == PRIEST_TAB_SHADOW;
        case CLASS_DRUID:
            return AiFactory::GetPlayerSpecTab(bot) == DRUID_TAB_BALANCE;
        default:
            return false;
    }
}

FactionChampionsState const* LiveState(PlayerbotAI* botAI)
{
    if (!ToCEncounterIsLive(botAI, ToCEncounter::FactionChampions))
        return nullptr;

    FactionChampionsState const* state = ChampionsOf(botAI->GetBot());
    return state && state->live ? state : nullptr;
}

bool IceNamed(FactionChampionsState const& state, ObjectGuid guid)
{
    if (guid == state.killTarget.Get() ||
        std::none_of(state.ice.begin(), state.ice.end(), [guid](auto const& duty) { return duty.second == guid; }))
        return false;

    return std::any_of(state.champions.begin(), state.champions.end(), [guid](Champion const& champion)
                       { return champion.guid == guid && champion.inCombat && champion.touchable; });
}

bool HoldBreaksOnDot(PlayerbotAI* botAI, Unit* unit)
{
    if (FactionChampionsCcProtected(botAI, unit))
        return true;

    for (AuraType type : {SPELL_AURA_MOD_FEAR, SPELL_AURA_MOD_STUN, SPELL_AURA_MOD_CONFUSE, SPELL_AURA_MOD_ROOT,
                          SPELL_AURA_TRANSFORM})
        for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
            if (effect->GetCasterGUID().IsPlayer() && FactionChampionsBreaksOnDamage(effect->GetId()))
                return true;

    Group* group = botAI->GetBot()->GetGroup();
    for (GroupReference* ref = group ? group->GetFirstMember() : nullptr; ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        SpellInfo const* cast =
            member && member->IsInMap(unit) ? FactionChampionsCastAt(member, unit->GetGUID()) : nullptr;
        if (cast && FactionChampionsBreaksOnDamage(cast->Id))
            return true;
    }

    return false;
}

bool WarlockOwesKillTarget(PlayerbotAI* botAI, Unit* killTarget)
{
    Player* bot = botAI->GetBot();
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

bool FactionChampionsDotTarget(PlayerbotAI* botAI, Unit* unit)
{
    if (!unit || !SpreadsDots(botAI->GetBot()))
        return false;

    FactionChampionsState const* state = LiveState(botAI);
    return state && IceNamed(*state, unit->GetGUID()) && !HoldBreaksOnDot(botAI, unit);
}

bool FactionChampionsCarriesSpreadDot(Unit* unit)
{
    for (AuraType type : {SPELL_AURA_PERIODIC_DAMAGE, SPELL_AURA_PERIODIC_LEECH})
    {
        for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
        {
            Unit* caster = effect->GetCaster();
            if (caster && caster->IsPlayer() && SpreadsDots(caster->ToPlayer()))
                return true;
        }
    }

    return false;
}

bool FactionChampionsSwarmDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_DRUID || !SpreadsDots(bot) || !LiveState(botAI))
        return false;

    AiObjectContext* context = botAI->GetAiObjectContext();
    return FactionChampionsDotTarget(botAI, AI_VALUE2(Unit*, "attacker without aura", "insect swarm"));
}

void FactionChampionsDotExclusions(PlayerbotAI* botAI, GuidSet& exclusions, GuidVector const& candidates)
{
    Player* bot = botAI->GetBot();
    if (!SpreadsDots(bot))
        return;

    FactionChampionsState const* state = LiveState(botAI);
    if (!state)
        return;

    Unit* killTarget = AliveCreature(bot, state->killTarget.Get());
    bool const killTargetOnly =
        bot->GetPowerPct(POWER_MANA) < sPlayerbotAIConfig.LowMana || WarlockOwesKillTarget(botAI, killTarget);
    for (ObjectGuid const guid : candidates)
    {
        if (killTarget && guid == killTarget->GetGUID())
            continue;

        Creature* champion = !killTargetOnly && IceNamed(*state, guid) ? AliveCreature(bot, guid) : nullptr;
        if (!champion || HoldBreaksOnDot(botAI, champion))
            exclusions.insert(guid);
    }
}
}
