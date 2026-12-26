/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FOURHORSEMENSTATE_H
#define _PLAYERBOT_FOURHORSEMENSTATE_H

#include "ObjectGuid.h"
#include "RaidObs.h"
#include "RaidRows.h"
#include <unordered_map>

class Player;
class PlayerbotAI;

namespace NaxxFourHorsemen
{
inline constexpr RaidRows::Point MIDDLE = {2520.0f, -2950.0f};
inline constexpr RaidRows::Point THANE_CORNER = {2542.9f, -3015.0f};
inline constexpr RaidRows::Point THANE_TANK_PLACE = {2538.0f, -3021.0f};

inline constexpr std::size_t BAITERS = 2;

struct HorsemenState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<ObjectGuid> zeliek{"horsemen.zeliek"};
    RaidObs::ObsValue<ObjectGuid> blaumeux{"horsemen.blaumeux"};

    RaidObs::ObsValue<ObjectGuid> first{"horsemen.first"};
    RaidObs::ObsValue<ObjectGuid> second{"horsemen.second"};
    RaidObs::ObsValue<ObjectGuid> filler{"horsemen.filler"};
    RaidObs::ObsValue<uint32> turn{"horsemen.turn"};
    bool baitLady = false;
    bool baitSir = false;

    RaidObs::ObsValue<ObjectGuid> thaneTank{"horsemen.thanetank"};
    RaidObs::ObsValue<ObjectGuid> baronTank{"horsemen.barontank"};
    bool baronHandedOver = false;
    RaidObs::ObsValue<bool> tanksHold{"horsemen.tankshold"};
    RaidRows::Stance stack{THANE_CORNER, RaidRows::Bearing(THANE_CORNER, THANE_TANK_PLACE)};

    RaidObs::ObsGuidSet resting{"horsemen.resting"};
    RaidObs::ObsGuidMap<uint32> slots{"horsemen.slot"};
    RaidObs::ObsGuidSet heap{"horsemen.heap"};
    uint32 wrathMs = 0;
    RaidObs::ObsValue<bool> toSir{"horsemen.tosir"};

    std::unordered_map<ObjectGuid, RaidRows::Stand> steps;

    RaidObs::ObsValue<ObjectGuid>& Baiter(std::size_t seat) { return seat ? second : first; }
    RaidObs::ObsValue<ObjectGuid> const& Baiter(std::size_t seat) const { return seat ? second : first; }
};

HorsemenState const& HorsemenStateOf(Player* bot);

void NoteHolyWrath(uint32 instanceId);
void TickHorsemen(PlayerbotAI* botAI);
void ResetHorsemen(PlayerbotAI* botAI);
}

#endif
