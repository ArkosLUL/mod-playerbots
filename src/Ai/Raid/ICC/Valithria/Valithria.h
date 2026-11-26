/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIA_H
#define PLAYERBOTS_ICCVALITHRIA_H

#include "Define.h"

class PlayerbotAI;

namespace IccValithria
{
uint8 IccValithriaResistSchools(PlayerbotAI* botAI, uint8 previous);
}

using IccValithria::IccValithriaResistSchools;

#endif
