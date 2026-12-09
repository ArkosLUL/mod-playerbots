/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIAPUSH_H
#define PLAYERBOTS_ICCVALITHRIAPUSH_H

class Creature;
class PlayerbotAI;

namespace IccValithria
{
bool IsVdPushWindow(PlayerbotAI* botAI);
char const* GetVdLust(PlayerbotAI* botAI);
Creature* GetVdGuardianSpiritTarget(PlayerbotAI* botAI);
Creature* GetVdAmplifyTarget(PlayerbotAI* botAI);
}

#endif
