/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSSTATE_H
#define PLAYERBOTS_RSBALTHARUSSTATE_H

#include <unordered_map>

#include "ObjectGuid.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace RsBaltharus
{
struct MarkInfo
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    bool hasDest = false;
    bool reached = false;
};

struct BaltharusState
{
    uint32 refreshedMs = 0;
    std::unordered_map<ObjectGuid, MarkInfo> marks;
    RaidObs::ObsValue<uint32> phase{"bal.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"bal.holder"};
};

BaltharusState const* StateOf(Player* bot);
std::unordered_map<ObjectGuid, MarkInfo> const& BrandMarks(Player* bot);
MarkInfo const* BrandMarkOf(Player* bot, ObjectGuid guid);

void OpenBrandMark(Player* self);
void SetBrandDest(Player* self, float x, float y, float z);
void BrandDestReached(Player* self);

void TickBaltharus(PlayerbotAI* botAI);
void ResetBaltharus(PlayerbotAI* botAI);
}

#endif
