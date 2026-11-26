/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACETARGETS_H
#define PLAYERBOTS_ICCROTFACETARGETS_H

class PlayerbotAI;
class Unit;

namespace IccRotface
{
Unit* GetRfTarget(PlayerbotAI* botAI);
Unit* GetRfPetTarget(PlayerbotAI* botAI);
bool IsRfAreaDamageHeld(PlayerbotAI* botAI);
}

#endif
