/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPHASETHREE_H
#define PLAYERBOTS_RSHALIONPHASETHREE_H

#include "Define.h"

class GameObject;
class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
struct HalionState;

inline constexpr uint32 RS_HALION_CORP_FRESH_MS = 3000;

bool RsHalionRealmThrottled(PlayerbotAI* botAI, Player* bot);
bool RsHalionLeadingTooMuch(PlayerbotAI* botAI, Player* bot);
bool RsHalionInThrottledHalf(Player* bot);
bool RsHalionP3TwilightAssigned(Player* bot);

GameObject* RsHalionFindPortal(PlayerbotAI* botAI);
GameObject* RsHalionPortalTarget(PlayerbotAI* botAI);
bool RsHalionDropPortalTarget(Player* bot);
bool RsHalionPortalSeenLongEnough(Player* bot);
bool RsHalionPortalHoldApplies(HalionState const& state);
bool RsHalionPortalHeldForAdds(PlayerbotAI* botAI);
uint32 RsHalionPortalAddHoldRemainingMs(PlayerbotAI* botAI);
bool RsHalionEnteringTwilight(PlayerbotAI* botAI, Player* bot);
bool RsHalionPortalCommit(PlayerbotAI* botAI, Player* bot);
Player* RsHalionFirstCrosser(PlayerbotAI* botAI);
}

#endif
