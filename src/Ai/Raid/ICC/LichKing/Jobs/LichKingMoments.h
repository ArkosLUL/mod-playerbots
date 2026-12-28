/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGMOMENTS_H
#define PLAYERBOTS_ICCLICHKINGMOMENTS_H

#include "LichKingState.h"
#include <vector>

namespace IccLichKing
{
constexpr uint32 MOMENT_LEAD_MS = 1500;

struct TankMoment
{
    LkMoment kind = LkMoment::None;
    Player* tank = nullptr;
    uint32 inMs = 0;
    bool magic = false;
};

char const* LkMomentName(LkMoment kind);
std::vector<TankMoment> LkTankMoments(LkState const& st, std::vector<Player*> const& members, Creature* boss,
                                      uint32 now, uint32 leadMs);
}

#endif
