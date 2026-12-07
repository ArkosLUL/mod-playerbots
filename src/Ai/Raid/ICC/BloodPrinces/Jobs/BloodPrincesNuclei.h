/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESNUCLEI_H
#define PLAYERBOTS_ICCBLOODPRINCESNUCLEI_H

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
bool IsNucleusOwner(BpcState const& st, Player* bot);
Creature* NucleusGrab(BpcState const& st, Player* bot);
Creature* NucleusToWalkTo(BpcState const& st, PlayerbotAI* botAI);
Unit* GetBpcNucleusToHit(PlayerbotAI* botAI, char const*& spell);
bool GetBpcNucleusWalk(PlayerbotAI* botAI, Position& spot);
bool IsBpcStandIn(PlayerbotAI* botAI);
}

#endif
