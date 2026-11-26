/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNAGAUNTLETCOMMON_H
#define PLAYERBOTS_ICCSVALNAGAUNTLETCOMMON_H

#include <vector>

#include "SvalnaGauntletState.h"

namespace IccSvalna
{
std::vector<Creature*> EngagedAdds(GauntletState const& st, Player* bot);
}

#endif
