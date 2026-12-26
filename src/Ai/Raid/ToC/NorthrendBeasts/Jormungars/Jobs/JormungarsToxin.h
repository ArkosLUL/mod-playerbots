/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSTOXIN_H
#define PLAYERBOTS_TOCJORMUNGARSTOXIN_H

#include "JormungarsState.h"

namespace ToCNorthrendBeasts
{
void RefreshToxinHeals(Player* bot, ToxinHealState& state);
bool ToxinCarrierHurt(Player* bot);
bool HealToxinCarrier(Player* bot);
bool ToxinPurgeDue(Player* bot);
bool PurgeToxin(Player* bot);
}

#endif
