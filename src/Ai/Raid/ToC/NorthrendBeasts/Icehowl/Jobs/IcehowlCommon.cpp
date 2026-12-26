/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IcehowlCommon.h"

#include "SpellMgr.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 SPELL_FROTHING_RAGE = 66759;
}

bool IsIcehowlStaggered(Unit* icehowl) { return icehowl && icehowl->HasAura(SPELL_STAGGERED_DAZE); }

bool HasIcehowlFrothingRage(Unit* icehowl)
{
    return icehowl && icehowl->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_FROTHING_RAGE, icehowl));
}

bool HoldsRagingIcehowl(Player* bot)
{
    Creature* icehowl = EngagedBeast(bot, ICEHOWL);
    return icehowl && icehowl->GetVictim() == bot && HasIcehowlFrothingRage(icehowl);
}

bool HoldIcehowl(BeastsTankAction& tank, Player* bot)
{
    Creature* icehowl = EngagedBeast(bot, ICEHOWL);
    if (!icehowl)
        return false;

    if (icehowl->GetReactState() != REACT_PASSIVE && !IsBeastsTank(HeldBy(icehowl)) &&
        EncounterHelpers::CastClassTaunt(AiOf(bot), icehowl))
        return true;

    return CurrentTargetOf(bot) != icehowl && tank.Attack(icehowl);
}
}
