/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANDEFENSIVES_H
#define PLAYERBOTS_RSZARITHRIANDEFENSIVES_H

#include <vector>

#include "RaidBurstWindow.h"
#include "ZarithrianState.h"

class Creature;
class Player;
class PlayerbotAI;
struct RsCast;

namespace RsZarithrian
{
void TrackZarithrianRoar(ZarithrianState& state, Creature* boss, uint32 now);
void PickZarithrianFearKeepers(ZarithrianState& state, Player* bot, std::vector<Player*> const& members);
void CallZarithrianHumanTank(ZarithrianState const& state, Player* sender, Creature* boss);

bool GetZarithrianFearAnswer(PlayerbotAI* botAI, RsCast& cast);
bool KeepsZarithrianTotem(PlayerbotAI* botAI);
bool GetZarithrianDefensive(PlayerbotAI* botAI, RsCast& cast);
bool IsZarithrianDefensiveHeld(PlayerbotAI* botAI);
bool IsZarithrianShieldDue(PlayerbotAI* botAI);
bool WorkZarithrianShield(PlayerbotAI* botAI);
RaidBurstWindow ZarithrianBurst(PlayerbotAI* botAI);
}

#endif
