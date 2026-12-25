/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenWindows.h"

#include <initializer_list>

#include "NaxxFindTarget.h"

namespace NaxxFourHorsemen
{
bool HoldsRedirect(PlayerbotAI* botAI)
{
    for (char const* name :
         {"sir zeliek", "lady blaumeux", "thane korth'azz", "baron rivendare", "highlord mograine"})
    {
        if (NaxxFindTarget(botAI, name))
        {
            return true;
        }
    }
    return false;
}
}  // namespace NaxxFourHorsemen
