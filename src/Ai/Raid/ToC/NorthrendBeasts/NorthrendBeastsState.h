/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCNORTHRENDBEASTSSTATE_H
#define PLAYERBOTS_TOCNORTHRENDBEASTSSTATE_H

#include <array>

#include "NorthrendBeastsCommon.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace ToCNorthrendBeasts
{
constexpr size_t BEAST_COUNT = 4;
constexpr size_t DUTY_COUNT = 6;

struct BeastsState
{
    RaidObs::ObsValue<uint32> stage{"nb.stage"};

    uint32 memoMs = 0;
    bool memoValid = false;
    uint32 icehowlSearchMs = 0;
    bool icehowlSearched = false;

    std::array<ObjectGuid, BEAST_COUNT> beasts;
    std::array<ObjectGuid, DUTY_COUNT> dutyBeast;
    std::array<ObjectGuid, DUTY_COUNT> holder;
    bool meleeOnAcidmaw = false;
};

extern RaidInstanceState<BeastsState> beastsStates;
BeastsState* ReadBeasts(PlayerbotAI* botAI, Map*& map);

Unit* GetEngagedBeast(PlayerbotAI* botAI, NorthrendBeast beast);

uint32 GetBeastsStageMask(PlayerbotAI* botAI);
}

#endif
