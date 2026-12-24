/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSShared.h"

#include <cmath>

#include "ChooseTargetActions.h"
#include "DKActions.h"
#include "DruidActions.h"
#include "Group.h"
#include "HunterActions.h"
#include "MageActions.h"
#include "MotionMaster.h"
#include "PriestActions.h"
#include "RSCheats.h"
#include "RSData.h"
#include "RogueActions.h"
#include "RtiTargetValue.h"
#include "WarriorActions.h"

bool RsReleaseIfFollowing(Player* bot)
{
    if (bot->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
        return false;

    bot->AttackStop();
    bot->CastStop();
    if (bot->GetTarget())
        bot->SetTarget(ObjectGuid::Empty);
    return true;
}

bool RsIsDesignatedMarker(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return true;

    ObjectGuid lowest = bot->GetGUID();
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive())
            continue;

        PlayerbotAI* memberAI = sPlayerbotsMgr.GetPlayerbotAI(member);
        if (!memberAI)
            continue;

        if (PlayerbotAI::IsTank(member) || PlayerbotAI::IsHeal(member))
            continue;

        if (member->GetMapId() != bot->GetMapId() || member->GetInstanceId() != bot->GetInstanceId())
            continue;

        if (member->GetGUID() < lowest)
            lowest = member->GetGUID();
    }

    return bot->GetGUID() == lowest;
}

void RsUpdateSkullMarker(Player* bot, Unit* priorityAdd)
{
    if (!priorityAdd)
        return;

    Group* group = bot->GetGroup();
    if (!group)
        return;

    if (group->GetTargetIcon(RtiTargetValue::skullIndex) != priorityAdd->GetGUID())
        group->SetTargetIcon(RtiTargetValue::skullIndex, bot->GetGUID(), priorityAdd->GetGUID());
}

float RsAngleDiff(float a, float b)
{
    float diff = a - b;
    while (diff > static_cast<float>(M_PI))
        diff -= 2.0f * static_cast<float>(M_PI);
    while (diff < -static_cast<float>(M_PI))
        diff += 2.0f * static_cast<float>(M_PI);
    return diff;
}

bool RsSpotInFrontArc(Unit* caster, float x, float y, float range)
{
    if (!caster || !caster->IsAlive())
        return false;

    float const dx = x - caster->GetPositionX();
    float const dy = y - caster->GetPositionY();
    if (std::sqrt(dx * dx + dy * dy) > range)
        return false;

    float const diff = RsAngleDiff(std::atan2(dy, dx), caster->GetOrientation());
    return std::fabs(diff) <= static_cast<float>(M_PI) / 2.0f;
}

bool RsCastClassTaunt(PlayerbotAI* botAI, Player* bot, Unit* target, char const* threatKey, char const* tauntKey)
{
    if (!target || !target->IsAlive())
        return false;

    RsCheatForceThreat(botAI, threatKey, target);

    switch (bot->getClass())
    {
        case CLASS_PALADIN:
            RsCheatResetTaunt(botAI, tauntKey, RS_SPELL_TAUNT_PALADIN);
            if (botAI->CastSpell("hand of reckoning", target))
                return true;
            break;
        case CLASS_DEATH_KNIGHT:
            RsCheatResetTaunt(botAI, tauntKey, RS_SPELL_TAUNT_DK);
            if (botAI->CastSpell("dark command", target))
                return true;
            break;
        case CLASS_DRUID:
            RsCheatResetTaunt(botAI, tauntKey, RS_SPELL_TAUNT_DRUID);
            if (botAI->CastSpell("growl", target))
                return true;
            break;
        case CLASS_WARRIOR:
            RsCheatResetTaunt(botAI, tauntKey, RS_SPELL_TAUNT_WARRIOR);
            if (botAI->CastSpell("taunt", target))
                return true;
            break;
        default:
            break;
    }

    if (botAI->CastSpell("shoot", target) || botAI->CastSpell("throw", target))
        return true;

    return false;
}

bool RsIsAoeDamageAction(Action* action)
{
    return dynamic_cast<DpsAoeAction*>(action) || dynamic_cast<CastHurricaneAction*>(action) ||
           dynamic_cast<CastVolleyAction*>(action) || dynamic_cast<CastBlizzardAction*>(action) ||
           dynamic_cast<CastStarfallAction*>(action) || dynamic_cast<FanOfKnivesAction*>(action) ||
           dynamic_cast<CastWhirlwindAction*>(action) || dynamic_cast<CastMindSearAction*>(action) ||
           dynamic_cast<CastArmyOfTheDeadAction*>(action);
}
