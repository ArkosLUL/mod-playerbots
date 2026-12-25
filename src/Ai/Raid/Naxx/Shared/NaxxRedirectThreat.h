/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NAXXREDIRECTTHREAT_H
#define PLAYERBOTS_NAXXREDIRECTTHREAT_H

class Player;

// Cheap gate in front of every redirect trigger: only these two classes have anything to redirect.
bool NaxxCanRedirectThreat(Player* bot);

#endif
