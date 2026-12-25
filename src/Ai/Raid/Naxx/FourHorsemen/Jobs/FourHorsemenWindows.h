/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_FOURHORSEMENWINDOWS_H
#define PLAYERBOTS_FOURHORSEMENWINDOWS_H

class PlayerbotAI;

namespace NaxxFourHorsemen
{
// "find target" only sees creatures that already have this bot on their threat list, so all four
// horsemen are asked for - a melee bot parked on Thane or the Baron never resolves Zeliek.
bool HoldsRedirect(PlayerbotAI* botAI);
}  // namespace NaxxFourHorsemen

#endif
