/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingMultipliers.h"

#include "Creature.h"
#include "GenericSpellActions.h"
#include "HunterActions.h"
#include "LichKingActions.h"
#include "LichKingCommon.h"
#include "LichKingDispels.h"
#include "LichKingPlague.h"
#include "LichKingTanks.h"
#include "LichKingTargets.h"
#include "PaladinActions.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "PriestActions.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"
#include "RogueActions.h"
#include "ShamanActions.h"
#include "Timer.h"

using namespace IccLichKing;

namespace
{
constexpr float BRAKE_AREA_REACH = 15.0f;
constexpr float SPLASH_RANGE = 12.0f;

constexpr uint8 CURE_DISEASE = 1;
constexpr uint8 CURE_ALSO_DISEASE = 2;
}

float IccLichKingBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action) || dynamic_cast<RaidRedirectThreatAction*>(action) ||
        action->getName() == IccLichKingTauntAction::Name)
        return 1.0f;

    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        _boss = IsLkBraked(botAI) ? GetLkBoss(botAI) : nullptr;
        _adds = IsLkAddBraked(botAI);
    }

    Creature* boss = _boss;
    if (!boss && !_adds)
        return 1.0f;

    Unit* target = action->GetTarget();
    if (!target)
        target = AI_VALUE(Unit*, "current target");

    if (target && (target == boss || (_adds && IsLkBrakedOn(botAI, target))))
        return 0.0f;

    return boss && IsRaidAreaDamage(botAI, action, _splash) && bot->GetExactDist2d(boss) <= BRAKE_AREA_REACH ? 0.0f
                                                                                                             : 1.0f;
}

bool IccLichKingSplashMultiplier::Splashes(Action* action)
{
    auto const cached = _splashes.find(action);
    if (cached != _splashes.end())
        return cached->second;

    CastSpellAction* cast = dynamic_cast<CastSpellAction*>(action);
    bool const splashes =
        SpellSplashes(botAI, action) || SummonSplashes(action) || MULTI_TARGET_ACTIONS.count(action->getName()) ||
        (cast && IsLkTriggeredArea(AI_VALUE2(uint32, "spell id", cast->getSpell())));
    _splashes.emplace(action, splashes);
    return splashes;
}

float IccLichKingSplashMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action) || !Splashes(action))
        return 1.0f;

    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        GetLkSplashAdds(botAI, _adds);
    }

    if (_adds.empty())
        return 1.0f;

    Unit* target = action->GetTarget();
    if (!target)
        target = AI_VALUE(Unit*, "current target");

    for (Position const& add : _adds)
        if (bot->GetExactDist2d(add) <= SPLASH_RANGE || (target && target->GetExactDist2d(add) <= SPLASH_RANGE))
            return 0.0f;

    return 1.0f;
}

uint8 IccLichKingCureHoldMultiplier::CureKind(Action* action)
{
    auto const cached = _kinds.find(action);
    if (cached != _kinds.end())
        return cached->second;

    uint8 kind = 0;
    if (dynamic_cast<CastCureDiseaseAction*>(action) || dynamic_cast<CastCureDiseaseOnPartyAction*>(action) ||
        dynamic_cast<CastAbolishDiseaseAction*>(action) || dynamic_cast<CastAbolishDiseaseOnPartyAction*>(action) ||
        dynamic_cast<CastPurifyDiseaseAction*>(action) || dynamic_cast<CastPurifyDiseaseOnPartyAction*>(action) ||
        dynamic_cast<CastCleanseDiseaseAction*>(action) || dynamic_cast<CastCleanseDiseaseOnPartyAction*>(action) ||
        dynamic_cast<CastCleanseSpiritDiseaseOnPartyAction*>(action) ||
        dynamic_cast<CastCureToxinsDiseaseOnPartyActionSham*>(action) ||
        dynamic_cast<CastCleansingTotemAction*>(action))
        kind = CURE_DISEASE;
    else if (dynamic_cast<CastPurifyPoisonAction*>(action) || dynamic_cast<CastPurifyPoisonOnPartyAction*>(action) ||
             dynamic_cast<CastCleansePoisonAction*>(action) || dynamic_cast<CastCleansePoisonOnPartyAction*>(action) ||
             dynamic_cast<CastCleanseMagicAction*>(action) || dynamic_cast<CastCleanseMagicOnPartyAction*>(action) ||
             dynamic_cast<CastCleanseSpiritAction*>(action) ||
             dynamic_cast<CastCleanseSpiritPoisonOnPartyAction*>(action) ||
             dynamic_cast<CastCleanseSpiritCurseOnPartyAction*>(action) ||
             dynamic_cast<CastCureToxinsActionSham*>(action) ||
             dynamic_cast<CastCureToxinsPoisonOnPartyActionSham*>(action) ||
             dynamic_cast<CastStoneformAction*>(action))
        kind = CURE_ALSO_DISEASE;

    _kinds.emplace(action, kind);
    return kind;
}

float IccLichKingCureHoldMultiplier::GetValue(Action* action)
{
    uint8 const kind = action ? CureKind(action) : 0;
    if (!kind)
        return 1.0f;

    return kind == CURE_DISEASE || IsLkPlagueCarrier(action->GetTarget()) ? 0.0f : 1.0f;
}

bool IccLichKingRedirectMultiplier::Redirects(Action* action)
{
    auto const cached = _redirects.find(action);
    if (cached != _redirects.end())
        return cached->second;

    bool const redirects = dynamic_cast<CastMisdirectionOnMainTankAction*>(action) ||
                           dynamic_cast<CastTricksOfTheTradeOnMainTankAction*>(action) ||
                           dynamic_cast<CastTricksOfTheTradeAction*>(action);
    _redirects.emplace(action, redirects);
    return redirects;
}

float IccLichKingRedirectMultiplier::GetValue(Action* action)
{
    if (!action || !Redirects(action))
        return 1.0f;

    Creature* boss = GetLkBoss(botAI);
    Player* holder = GetLkHolder(botAI);
    return boss && holder && action->GetTarget() == holder && GetLkTarget(botAI) == boss ? 1.0f : 0.0f;
}
