/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDRAZORSCALETARGETS_H
#define PLAYERBOTS_ULDRAZORSCALETARGETS_H

#include "RazorscaleCommon.h"

namespace UldRazorscale
{
Unit* TargetToMark(Player* bot);
bool MarkKillTarget(Player* bot);
bool HasPetToSend(Player* bot);
bool SendPet(Player* bot);
}

#endif
