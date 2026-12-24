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
#include "HunterActions.h"
#include "MageActions.h"
#include "PriestActions.h"
#include "RogueActions.h"
#include "WarriorActions.h"

float RsAngleDiff(float a, float b)
{
    float diff = a - b;
    while (diff > static_cast<float>(M_PI))
        diff -= 2.0f * static_cast<float>(M_PI);
    while (diff < -static_cast<float>(M_PI))
        diff += 2.0f * static_cast<float>(M_PI);
    return diff;
}

bool RsIsAoeDamageAction(Action* action)
{
    return dynamic_cast<DpsAoeAction*>(action) || dynamic_cast<CastHurricaneAction*>(action) ||
           dynamic_cast<CastVolleyAction*>(action) || dynamic_cast<CastBlizzardAction*>(action) ||
           dynamic_cast<CastStarfallAction*>(action) || dynamic_cast<FanOfKnivesAction*>(action) ||
           dynamic_cast<CastWhirlwindAction*>(action) || dynamic_cast<CastMindSearAction*>(action) ||
           dynamic_cast<CastArmyOfTheDeadAction*>(action);
}
