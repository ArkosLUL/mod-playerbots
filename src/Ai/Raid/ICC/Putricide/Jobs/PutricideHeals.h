/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDEHEALS_H
#define PLAYERBOTS_ICCPUTRICIDEHEALS_H

class Player;
class PlayerbotAI;

namespace IccPutricide
{
Player* GetPpHolderHeal(PlayerbotAI* botAI);
}

#endif
