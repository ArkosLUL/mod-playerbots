/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJARAXXUSDEFENSIVES_H
#define PLAYERBOTS_TOCJARAXXUSDEFENSIVES_H

#include "JaraxxusCommon.h"
#include "RaidDefensive.h"

namespace ToCJaraxxus
{
RaidCover DueRaidCover(Player* bot);
bool CastRaidCover(Player* bot);
RaidPersonalPick DuePersonal(Player* bot);
bool CastPersonal(Player* bot);
bool AnyPinnedCaster(Player* bot);
bool ReleasePinnedCasters(Player* bot);

bool SavesRaidCover(Player* bot);
bool TakesMagicHit(Player* bot);
}

#endif
