/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRORBS_H
#define PLAYERBOTS_TOCTWINVALKYRORBS_H

#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
inline constexpr float TWIN_ORB_DODGE_CLEARANCE = 4.0f;
inline constexpr float TWIN_ORB_BLAST_RADIUS = 6.0f;
inline constexpr float TWIN_ORB_SAFE_PASS = TWIN_ORB_BLAST_RADIUS + 0.5f;

using TwinOrbs = std::vector<TwinOrb const*>;

TwinOrbs Threats(Player* bot, TwinColour held);
float ClosestPass(Player* bot, TwinOrbs const& orbs, Position const& to);
bool OrbStepClear(Player* bot, Position const& to);
bool OrbThreatens(Player* bot, float clearance = TWIN_ORB_DODGE_CLEARANCE);
bool OrbIncoming(Player* bot);
bool DodgeOrb(RaidWalkAction& walk, Player* bot);
}

#endif
