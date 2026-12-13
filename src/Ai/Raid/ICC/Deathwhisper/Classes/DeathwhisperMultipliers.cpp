/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperMultipliers.h"

#include "DeathwhisperBrake.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperDominateMind.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperInterrupts.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperState.h"
#include "GenericSpellActions.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccDeathwhisper;

namespace
{
constexpr float LDW_SPLASH_HOLD_RANGE = 15.0f;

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
    if (dynamic_cast<CastHealingSpellAction*>(action) || !IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        _held = LdwDominateDue(botAI) || LdwVictimInSplash(botAI, LDW_SPLASH_HOLD_RANGE);
    }

    return _held ? 0.0f : 1.0f;
}

float IccLadyDeathwhisperBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    Unit* target = action->GetTarget();
    Unit* aimed = target ? target : AI_VALUE(Unit*, "current target");
    if (aimed && LdwCappedOnAdd(bot, aimed, true) && IsRaidDpsBot(bot))
        return 0.0f;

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
