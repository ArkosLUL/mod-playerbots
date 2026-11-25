/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSADRAKESHAZARDS_H
#define PLAYERBOTS_ICCSINDRAGOSADRAKESHAZARDS_H

#include "ICCSindragosaDrakesState.h"

namespace IccSindragosa
{
enum class IcyKind : uint8
{
    None,
    Puddle,
    Blast
};

void ScanDrakes(DrakeState& st, Player* bot, uint32 now);
void UpdateRoarClock(DrakeState& st, Player* bot, uint32 now);
bool Fouled(DrakeState const& st, Position const& spot);
IcyKind StandingIn(DrakeState const& st, Player* bot);

bool IsSgDrakeInHazard(PlayerbotAI* botAI);
bool FindSgDrakeDodgeSpot(PlayerbotAI* botAI, Position& spot);

bool IsSgSpinestalkerFearWindow(PlayerbotAI* botAI);
}

#endif
