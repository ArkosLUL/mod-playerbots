/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGOPENING_H
#define PLAYERBOTS_ICCSAURFANGOPENING_H

#include <vector>

#include "Define.h"

class Player;
class PlayerbotAI;

namespace IccSaurfang
{
struct DbsState;

void CaptureOpening(DbsState& state, std::vector<Player*> const& members, uint32 now);
void NoteOpening(DbsState const& state, std::vector<Player*> const& members, uint32 now);
bool IsDbsArmyDue(PlayerbotAI* botAI);
bool IsDbsCircleDue(PlayerbotAI* botAI);
}

#endif
