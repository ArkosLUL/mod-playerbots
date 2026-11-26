/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNAGAUNTLETTARGETS_H
#define PLAYERBOTS_ICCSVALNAGAUNTLETTARGETS_H

class PlayerbotAI;
class Unit;

namespace IccSvalna
{
Unit* GetSsGauntletTarget(PlayerbotAI* botAI);
Unit* GetSsGauntletTauntTarget(PlayerbotAI* botAI);
}

#endif
