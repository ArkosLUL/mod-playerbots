/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIATARGETS_H
#define PLAYERBOTS_ICCVALITHRIATARGETS_H

class PlayerbotAI;
class Unit;

namespace IccValithria
{
Unit* GetVdTarget(PlayerbotAI* botAI);
Unit* GetVdHiddenSuppresser(PlayerbotAI* botAI);
bool IsVdSplashHeld(PlayerbotAI* botAI);
}

#endif
