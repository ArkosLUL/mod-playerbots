/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNAGAUNTLETHAZARDS_H
#define PLAYERBOTS_ICCSVALNAGAUNTLETHAZARDS_H

#include "Define.h"
#include "Position.h"
#include "SvalnaGauntletState.h"

namespace IccSvalna
{
void TrackOrbs(GauntletState& st, Player* bot, uint32 now);
bool IsSsGauntletInDanger(PlayerbotAI* botAI);
bool FindSsGauntletDodgeSpot(PlayerbotAI* botAI, Position& spot);
bool IsSsGauntletReachHeld(PlayerbotAI* botAI);
}

#endif
