/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIAKITE_H
#define PLAYERBOTS_ICCVALITHRIAKITE_H

#include <vector>

#include "ValithriaState.h"

namespace IccValithria
{
Creature* ChasingZombie(VdState const& st, Player* bot);
bool ReachesPortal(VdState const& st, Player* bot, Creature* zombie, Creature* portal);
bool Chased(VdState const& st, Player* bot);
bool Kiting(VdState const& st, Player* bot);
void UpdateKites(VdState& st, Creature* valithria, std::vector<Player*> const& members);
bool IsVdKiting(PlayerbotAI* botAI);
bool GetVdKiteLeg(PlayerbotAI* botAI, Position& leg);
bool IsVdNitroDue(PlayerbotAI* botAI);
bool IsVdMovementOwned(PlayerbotAI* botAI);
bool IsVdKiteHeld(PlayerbotAI* botAI);
}

#endif
