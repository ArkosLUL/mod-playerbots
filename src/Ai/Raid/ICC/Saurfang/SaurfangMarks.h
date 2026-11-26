/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGMARKS_H
#define PLAYERBOTS_ICCSAURFANGMARKS_H

#include <vector>

class Player;
class PlayerbotAI;

namespace IccSaurfang
{
struct DbsState;

void UpdateMarks(DbsState& state, std::vector<Player*> const& members);
Player* GetDbsMarkWork(PlayerbotAI* botAI, bool& beacon);
bool IsDbsBeaconDutyHeld(PlayerbotAI* botAI);
}

#endif
