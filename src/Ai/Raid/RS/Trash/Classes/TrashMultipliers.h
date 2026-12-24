/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHMULTIPLIERS_H
#define PLAYERBOTS_RSTRASHMULTIPLIERS_H

#include "Multiplier.h"
#include "RSMiniboss.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"
#include "TrashPack.h"

class RsTrashAreaHoldMultiplier : public Multiplier
{
public:
    RsTrashAreaHoldMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "rs trash area hold") {}

    float GetValue(Action* action) override
    {
        return action && !RsMiniboss::IsTankPlayer(bot) && RsTrash::IsTrashAreaHeld(botAI) &&
                       IsRaidAreaDamage(botAI, action, _splash)
                   ? 0.0f
                   : 1.0f;
    }

private:
    RaidSplashCache _splash;
};

#endif
