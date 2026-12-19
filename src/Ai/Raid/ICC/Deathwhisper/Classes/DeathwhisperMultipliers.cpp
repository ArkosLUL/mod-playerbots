/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperMultipliers.h"

#include <set>
#include <string>

#include "DeathwhisperBrake.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperDominateMind.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperInterrupts.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperState.h"
#include "DeathwhisperTanks.h"
#include "GenericSpellActions.h"
#include "PetsAction.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccDeathwhisper;

namespace
{
constexpr float LDW_SPLASH_HOLD_RANGE = 15.0f;
constexpr float LDW_STARFALL_REACH = 35.0f;
constexpr uint32 LDW_CYCLONE_MARGIN_MS = 500;

std::set<std::string> const LDW_TRIGGERED_SPLASHES = {"starfall", "hammer of the righteous", "avenger's shield",
                                                      "living bomb"};

uint32 AreaLastsMs(SpellInfo const* info)
{
    bool lasting = info->IsChanneled();
    for (SpellEffectInfo const& effect : info->GetEffects())
    {
        switch (effect.Effect)
        {
            case SPELL_EFFECT_PERSISTENT_AREA_AURA:
            case SPELL_EFFECT_SUMMON:
            case SPELL_EFFECT_TRANS_DOOR:
            case SPELL_EFFECT_SUMMON_OBJECT_SLOT1:
            case SPELL_EFFECT_SUMMON_OBJECT_SLOT2:
            case SPELL_EFFECT_SUMMON_OBJECT_SLOT3:
            case SPELL_EFFECT_SUMMON_OBJECT_SLOT4:
                lasting = true;
                break;
            case SPELL_EFFECT_APPLY_AURA:
                lasting = lasting || effect.ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE ||
                          effect.ApplyAuraName == SPELL_AURA_PERIODIC_TRIGGER_SPELL;
                break;
            default:
                break;
        }
    }

    int32 const duration = info->GetMaxDuration();
    return lasting && duration > 0 ? static_cast<uint32>(duration) : 0;
}

bool OutlastsLead(PlayerbotAI* botAI, CastSpellAction* cast, uint32 leadMs)
{
    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", cast->getSpell())->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || info->IsChanneled() || info->IsAutoRepeatRangedSpell())
        return false;

    uint32 const castMs = info->CalcCastTime(botAI->GetBot());
    return castMs && castMs >= leadMs;
}
}

float IccLadyDeathwhisperMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    Facts& facts = _facts.Get(action,
                              [action]
                              {
                                  Facts made;
                                  made.cast = dynamic_cast<CastSpellAction*>(action);
                                  std::string const spell = made.cast ? made.cast->getSpell() : std::string();
                                  made.named = LDW_TRIGGERED_SPLASHES.count(spell) != 0;
                                  made.reach = spell == "starfall" ? LDW_STARFALL_REACH : LDW_SPLASH_HOLD_RANGE;
                                  return made;
                              });
    if (!facts.named && !IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        _due = LdwDominateDue(botAI);
        _victims = LdwSplashVictims(botAI);
    }

    if (_due)
        return 0.0f;

    if (_victims.empty())
        return 1.0f;

    SpellInfo const* info = nullptr;
    if (facts.cast)
    {
        uint32 const spellId = facts.spellId.Get(botAI, facts.cast);
        info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    }

    uint32 const lasts = info ? info->CalcCastTime(bot) + AreaLastsMs(info) + LDW_CYCLONE_MARGIN_MS
                              : LDW_CYCLONE_MARGIN_MS;
    Unit* target = CurrentTarget(botAI);
    for (LdwSplashVictim const& victim : _victims)
    {
        if (victim.cycloneMs > lasts)
            continue;

        if (bot->GetExactDist2d(victim.pos) <= facts.reach ||
            (target && target->GetExactDist2d(victim.pos) <= LDW_SPLASH_HOLD_RANGE))
            return 0.0f;
    }

    return 1.0f;
}

float IccLadyDeathwhisperBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    if (dynamic_cast<PetAttackAction*>(action))
        return (LdwPushHeld(botAI) || LdwOpenHeld(botAI)) && AI_VALUE(Unit*, "current target") == LdwBoss(botAI)
                   ? 0.0f
                   : 1.0f;

    Unit* target = action->GetTarget();
    Unit* aimed = target ? target : AI_VALUE(Unit*, "current target");
    if (aimed && IsRaidDpsBot(bot))
    {
        if (LdwCappedOnAdd(bot, aimed, true))
            return 0.0f;

        LdwState const* state = aimed->GetEntry() == NPC_LDW_CULT_FANATIC ? LiveState(botAI) : nullptr;
        Player* mdTank = nullptr;
        if (state && LdwFreshFanatic(*state, aimed) && LdwMisdirectDuty(botAI, mdTank) != aimed)
            return 0.0f;
    }

    bool const braked = LdwThreatBraked(botAI) || LdwPushHeld(botAI);
    bool const area = IsRaidAreaDamage(botAI, action, _splash);
    if (!braked && !area)
        return 1.0f;

    Creature* boss = LdwBoss(botAI);
    if (!boss)
        return 1.0f;

    if (braked && aimed == boss)
        return 0.0f;

    if (!area)
        return 1.0f;

    if (braked && bot->GetExactDist2d(boss) <= LDW_BRAKE_AREA_REACH)
        return 0.0f;

    return LdwCappedAddNear(botAI, target) ? 0.0f : 1.0f;
}

float IccLadyDeathwhisperKickHoldMultiplier::GetValue(Action* action)
{
    CastSpellAction* cast = dynamic_cast<CastSpellAction*>(action);
    if (!cast)
        return 1.0f;

    std::string const spell = cast->getSpell();
    if (!LdwIsClassInterrupt(spell))
        return 1.0f;

    Unit* target = action->GetTarget();
    return target && LdwKickWasted(botAI, target, spell) ? 0.0f : 1.0f;
}

float IccLadyDeathwhisperShadeCastMultiplier::GetValue(Action* action)
{
    CastSpellAction* cast = dynamic_cast<CastSpellAction*>(action);
    if (!cast)
        return 1.0f;

    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        LdwState const* state = LiveState(botAI);
        _leadMs = state ? LdwShadeLeadMs(bot, *state) : std::nullopt;
    }

    return _leadMs && OutlastsLead(botAI, cast, *_leadMs) ? 0.0f : 1.0f;
}

float IccLadyDeathwhisperKiteCastMultiplier::GetValue(Action* action)
{
    CastSpellAction* cast = dynamic_cast<CastSpellAction*>(action);
    if (!cast)
        return 1.0f;

    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        _leadMs = LdwKiteLeadMs(botAI);
    }

    return _leadMs && OutlastsLead(botAI, cast, *_leadMs) ? 0.0f : 1.0f;
}
