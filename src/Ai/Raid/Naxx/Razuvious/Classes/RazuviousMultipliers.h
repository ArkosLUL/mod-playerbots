/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAZUVIOUSMULTIPLIERS_H
#define PLAYERBOTS_RAZUVIOUSMULTIPLIERS_H

#include "Multiplier.h"
#include "RazuviousBossHelper.h"

class InstructorRazuviousGenericMultiplier : public Multiplier
{
public:
    InstructorRazuviousGenericMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "instructor razuvious generic"), helper(botAI) {}
    float GetValue(Action* action) override;

private:
    RazuviousBossHelper helper;
};

#endif
