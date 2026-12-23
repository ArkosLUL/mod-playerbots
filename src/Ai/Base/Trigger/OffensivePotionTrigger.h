/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_OFFENSIVEPOTIONTRIGGER_H
#define PLAYERBOTS_OFFENSIVEPOTIONTRIGGER_H

#include "EncounterHelpers.h"
#include "Trigger.h"

class PlayerbotAI;

class OffensivePotionTrigger : public Trigger
{
public:
    OffensivePotionTrigger(PlayerbotAI* botAI) : Trigger(botAI, "offensive potion") {}

    bool IsActive() override;

private:
    // keep equal to BURST_DWELL_MS, this is the only hold once the "burst" strategy is off
    static constexpr uint32 POTION_HOLD_MS = 5000;

    EncounterHelpers::BurstHoldState holdState;
};

#endif
