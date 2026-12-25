/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERBRAKE_H
#define PLAYERBOTS_ICCDEATHWHISPERBRAKE_H

#include "DeathwhisperState.h"

namespace IccDeathwhisper
{
void UpdateBrake(Player* bot, Creature* boss, LdwState& state);
float LdwHerThreatShare(Player* member, Creature* boss);
float LdwHerStopShare(Player* member, Creature* boss);
bool LdwThreatBraked(PlayerbotAI* botAI);
bool LdwPushHeld(PlayerbotAI* botAI);
bool LdwOpenHeld(PlayerbotAI* botAI);
bool LdwRedirectsOntoHerTank(Player* bot, LdwState const& state);
bool LdwPetHeld(PlayerbotAI* botAI, Unit* pick);
bool LdwPushStopDue(PlayerbotAI* botAI);
bool LdwStopPush(PlayerbotAI* botAI);
bool LdwDominateDue(PlayerbotAI* botAI);
bool LdwCappedOnAdd(Player* bot, Unit* add, bool onIt);
bool LdwFreshFanatic(LdwState const& state, Unit* add);
bool LdwCappedAddNear(PlayerbotAI* botAI, Unit* target);
float LdwPullShare(Unit* add, Player* tank);
}

#endif
