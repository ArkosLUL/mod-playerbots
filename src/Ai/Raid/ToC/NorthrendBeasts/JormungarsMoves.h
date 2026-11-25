/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSMOVES_H
#define PLAYERBOTS_TOCJORMUNGARSMOVES_H

#include <functional>
#include <vector>

#include "JormungarsState.h"

namespace ToCNorthrendBeasts
{
bool IsWormBileCarrierHeldOut(PlayerbotAI* botAI);

char const* WormMoveReasonName(WormMoveReason reason);

char const* WormSpotTierName(WormSpotTier tier);
bool WormTierParks(WormSpotTier tier);
bool WormHoldParks(WormMoveReason reason, WormSpotTier tier);
bool IsWormCureReason(WormMoveReason reason);

struct WormMovePlan
{
    WormMoveReason reason = WormMoveReason::None;
    bool urgent = false;
    bool held = false;
    WormHoldView hold;
    bool escapeFirst = false;
    bool hasStand = false;
    Position stand;
    Position preferNear;
    ObjectGuid partner;
    Position partnerPos;
    float partnerReach = WORM_CURE_REACH;
    std::vector<EncounterHelpers::HazardCircle> circles;
    std::vector<EncounterHelpers::HazardCircle> spreadCircles;
    std::vector<EncounterHelpers::HazardCircle> pairCircles;
    bool pairable = false;
    bool spreadStrict = false;
    std::vector<EncounterHelpers::HazardCircle> urgentCircles;
    std::vector<EncounterHelpers::HazardCircle> escapeCircles;
    std::vector<EncounterHelpers::HazardCircle> looseCircles;
    std::function<bool(float, float)> accept;
    std::function<bool(Position const& via, float, float)> acceptVia;
    std::function<bool(float, float)> escapeAccept;
    std::function<bool(float, float)> crossAccept;
    std::function<bool(float, float)> roleAccept;
};
bool GetWormMovePlan(PlayerbotAI* botAI, WormMovePlan& plan);
bool WormSpotStillSafe(WormMovePlan const& plan, Position const& spot);

void SetWormHold(PlayerbotAI* botAI, Position const& spot, WormMoveReason reason, WormSpotTier tier, bool parked);
bool IsWormSpotHeld(PlayerbotAI* botAI);
bool IsWormWalkInFlight(PlayerbotAI* botAI);
void BackOffWormSearch(PlayerbotAI* botAI);
bool WormReachCrossesPool(PlayerbotAI* botAI);
bool WormReachIntoSpew(PlayerbotAI* botAI);

bool UrgentAt(JormungarsState const& state, ObjectGuid const& self, float x, float y, bool toxin,
              bool sweepHolder, bool sprayDodge, float halfArc, uint32 castRemainingMs);
}

#endif
