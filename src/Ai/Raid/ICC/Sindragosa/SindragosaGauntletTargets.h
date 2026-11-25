/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAGAUNTLETTARGETS_H
#define PLAYERBOTS_ICCSINDRAGOSAGAUNTLETTARGETS_H

class PlayerbotAI;
class Unit;

namespace IccSindragosa
{
int GauntletTier(Unit* unit);

Unit* GetSgGauntletTarget(PlayerbotAI* botAI);
Unit* GetSgGauntletTauntTarget(PlayerbotAI* botAI);
}

#endif
