/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGTARGETS_H
#define PLAYERBOTS_ICCLICHKINGTARGETS_H

class PlayerbotAI;
class Unit;

namespace IccLichKing
{
Unit* GetLkTarget(PlayerbotAI* botAI);
bool IsLkTargetHeld(PlayerbotAI* botAI);
bool IsLkAddDotHeld(PlayerbotAI* botAI);
bool IsLkHealerTargetHeld(PlayerbotAI* botAI);
bool IsLkArmyHeld(PlayerbotAI* botAI);
bool IsLkChannelHeld(PlayerbotAI* botAI);
bool IsLkAreaHeld(PlayerbotAI* botAI);
Unit* GetLkLateTarget(PlayerbotAI* botAI, char const*& rule);
bool IsLkLateTargetHeld(PlayerbotAI* botAI);
}

#endif
