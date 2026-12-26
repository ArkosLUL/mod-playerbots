/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTARGETS_H
#define PLAYERBOTS_RSHALIONTARGETS_H

class PlayerbotAI;
class Unit;

namespace RsHalion
{
Unit* GetHalionTarget(PlayerbotAI* botAI);
Unit* GetHalionSwing(PlayerbotAI* botAI, Unit* target);
bool IsHalionTargetOwned(PlayerbotAI* botAI);
bool IsHalionSwingApart(PlayerbotAI* botAI);
}

#endif
