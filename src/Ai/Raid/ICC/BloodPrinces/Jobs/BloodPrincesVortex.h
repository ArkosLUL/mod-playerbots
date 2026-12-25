/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESVORTEX_H
#define PLAYERBOTS_ICCBLOODPRINCESVORTEX_H

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
enum class BpcDodge : uint8
{
    None,
    Inside,
    Rejoin
};

enum class BpcDetour : uint8
{
    Straight,
    Via,
    Wait
};

bool InVortexWithoutPlace(BpcState const& st, Player* bot);
BpcDodge GetBpcDodge(PlayerbotAI* botAI);
bool FindBpcDodgeSpot(PlayerbotAI* botAI, BpcDodge dodge, Position& spot);
bool IsBpcMeleeNearVortex(PlayerbotAI* botAI);
BpcDetour FindBpcVortexDetour(PlayerbotAI* botAI, Position const& dest, Position& waypoint, bool canWait);
}

#endif
