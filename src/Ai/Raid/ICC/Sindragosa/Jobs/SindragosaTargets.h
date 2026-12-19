/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSATARGETS_H
#define PLAYERBOTS_ICCSINDRAGOSATARGETS_H

#include <vector>

#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"

class Map;
class Player;
class PlayerbotAI;
class Unit;

namespace IccSindragosa
{
struct SgState;
struct TombInfo;

float KeptTombFloorPct(Map const* map);
float HeldTombFloorPct(SgState const& st, Map const* map, TombInfo const& tomb);
void CutFlooredTombCasts(SgState const& st, std::vector<Player*> const& members);
bool IsSgRearTombPick(SgState const& st, Player* bot);
bool IsSgLastTombPick(SgState const& st, Player* bot);
Unit* GetSgTarget(PlayerbotAI* botAI);
bool IsSgTargetHeld(PlayerbotAI* botAI);

bool IsSgRestrained(PlayerbotAI* botAI);

constexpr uint8 SG_HOLD_HER = 1 << 0;
constexpr uint8 SG_HOLD_ALL = 1 << 1;
constexpr uint8 SG_HOLD_CAST = 1 << 2;
constexpr uint8 SG_HOLD_TOMB = 1 << 3;
uint8 GetSgHoldDue(PlayerbotAI* botAI);

bool IsSgHeldTombAtFloor(PlayerbotAI* botAI, Unit* unit);
bool IsSgBurstTomb(PlayerbotAI* botAI, Unit* unit);
bool IsSgOnHeldTomb(PlayerbotAI* botAI);

struct SgHeldTomb
{
    ObjectGuid guid;
    Position pos;
    float floorPct = 0.0f;
    bool worn = false;
};

void GetSgHeldTombs(PlayerbotAI* botAI, std::vector<SgHeldTomb>& out);
}

#endif
