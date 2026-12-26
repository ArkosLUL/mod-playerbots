/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKTARGETS_H
#define PLAYERBOTS_TOCANUBARAKTARGETS_H

#include "AnubarakWalks.h"

namespace ToCAnubarak
{
void TrackWaveAims(Player* bot, AnubarakState& state, Creature* boss);
bool AnubarakWaveAreaDue(Player* bot);
bool CastAnubarakWaveArea(Player* bot);

Unit* GetAnubarakDpsTarget(Player* bot);
Creature* AnubarakSideMeleeFocus(Player* bot);

bool AnubarakMeleeBurrowerStandApplies(Player* bot);
bool AnubarakMeleeNeedsBurrowerStand(Player* bot);
bool WalkToAnubarakMeleeStand(RaidWalkAction& walk, Player* bot);
}

#endif
