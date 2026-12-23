/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGPETS_H
#define PLAYERBOTS_ICCLICHKINGPETS_H

class PlayerbotAI;

namespace IccLichKing
{
bool IsLkPetHeld(PlayerbotAI* botAI);
bool IsLkPetAstray(PlayerbotAI* botAI);
bool OrderLkPets(PlayerbotAI* botAI);
bool IsLkImageHeld(PlayerbotAI* botAI);
bool IsLkSummonHeld(PlayerbotAI* botAI);
}

#endif
