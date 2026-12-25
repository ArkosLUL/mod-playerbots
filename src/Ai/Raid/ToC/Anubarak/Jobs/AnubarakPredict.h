/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKPREDICT_H
#define PLAYERBOTS_TOCANUBARAKPREDICT_H

class Player;

namespace ToCAnubarak
{
struct AnubarakState;

void RefreshTankPrediction(Player* bot, AnubarakState* state);
bool AnubarakHealAheadDue(Player* bot);
bool CastAnubarakHealAhead(Player* bot);
bool AnubarakSpikeHealDue(Player* bot);
bool CastAnubarakSpikeHeal(Player* bot);
}

#endif
