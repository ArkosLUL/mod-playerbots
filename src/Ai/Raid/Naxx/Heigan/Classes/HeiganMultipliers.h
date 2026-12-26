/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_HEIGANMULTIPLIERS_H
#define PLAYERBOTS_HEIGANMULTIPLIERS_H

#include "HeiganBossHelper.h"
#include "Multiplier.h"

class HeiganDanceMultiplier : public Multiplier
{
public:
    HeiganDanceMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "heigan dance"), helper(botAI) {}

public:
    float GetValue(Action* action) override;

private:
    // How long before an eruption bots stop starting anything they cannot finish before the step.
    static constexpr uint32 EruptionCastCutoffMs = 2500;

    HeiganBossHelper helper;
};

#endif
