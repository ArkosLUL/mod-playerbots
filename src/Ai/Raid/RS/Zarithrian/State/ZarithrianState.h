/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANSTATE_H
#define PLAYERBOTS_RSZARITHRIANSTATE_H

#include "ObjectGuid.h"
#include "RaidObs.h"

class PlayerbotAI;

namespace RsZarithrian
{
struct ZarithrianState
{
    uint32 probedMs = 0;
    RaidObs::ObsValue<uint32> phase{"zar.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"zar.holder"};
};

void TickZarithrian(PlayerbotAI* botAI);
void ResetZarithrian(PlayerbotAI* botAI);
}

#endif
