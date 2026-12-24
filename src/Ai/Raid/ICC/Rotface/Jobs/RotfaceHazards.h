/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACEHAZARDS_H
#define PLAYERBOTS_ICCROTFACEHAZARDS_H

#include <vector>

#include "RotfaceState.h"

namespace IccRotface
{
struct Hazard
{
    Position at;
    float radius = 0.0f;
    char const* kind = "";
    bool urgent = false;
    int32 leftMs = 0;
};

struct Dodge
{
    Position spot;
    bool interrupt = false;
    bool stays = false;
    char const* branch = "none";
};

bool ClearOfSpray(RfState const& st, Creature* boss, float x, float y, float margin);
std::vector<Hazard> const& HazardsFor(PlayerbotAI* botAI, RfState const& st);
char const* GetRfHazardKind(PlayerbotAI* botAI);
bool FindRfDodgeSpot(PlayerbotAI* botAI, Dodge& dodge);
bool FindReachSpot(PlayerbotAI* botAI, RfState const& st, Creature* boss, Player* target, float reach, Position& spot);
bool IsRfDodgeSpotClear(PlayerbotAI* botAI, Position const& spot);
bool IsRfHazardHeld(PlayerbotAI* botAI);
}

#endif
