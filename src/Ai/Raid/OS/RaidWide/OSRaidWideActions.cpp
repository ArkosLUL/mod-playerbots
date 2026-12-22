/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "OSRaidWideActions.h"

#include "OSData.h"
#include "Player.h"

bool OsDropRedirectAction::Execute(Event /*event*/)
{
    bot->RemoveAurasDueToSpell(ObsidianSanctum::SpellId::Misdirection);
    bot->RemoveAurasDueToSpell(ObsidianSanctum::SpellId::TricksOfTheTrade);
    return true;
}
