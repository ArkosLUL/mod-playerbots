/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAGAUNTLETBLADES_H
#define PLAYERBOTS_ICCSINDRAGOSAGAUNTLETBLADES_H

#include <string>

#include "Position.h"

class PlayerbotAI;
class Unit;

namespace IccSindragosa
{
bool IsSgGauntletInBlade(PlayerbotAI* botAI);
bool FindSgGauntletDodgeSpot(PlayerbotAI* botAI, Position& spot);
bool IsSgGauntletBladeReachHeld(PlayerbotAI* botAI);

Unit* GetSgGauntletFreeTarget(PlayerbotAI* botAI, std::string& spell);
}

#endif
