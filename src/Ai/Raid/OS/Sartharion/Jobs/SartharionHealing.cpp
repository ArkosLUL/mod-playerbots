/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionHealing.h"

#include "EncounterHelpers.h"
#include "Group.h"
#include "GroupReference.h"
#include "OSShared.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SartharionState.h"
#include "SpellAuras.h"

namespace OsSartharion
{
namespace
{
constexpr int32 BEACON_REFRESH_MS = 15000;

bool HolyPaladin(Player* player)
{
    return player->getClass() == CLASS_PALADIN && player->HasSpell(SPELL_BEACON_OF_LIGHT) &&
           PlayerbotAI::IsHeal(player);
}

bool HoldsBeaconDuty(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group || !HolyPaladin(bot) || !IsOsDutyBot(bot))
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->GetGUID() < bot->GetGUID() && member->IsAlive() && member->GetMapId() == OS_MAP_ID &&
            IsOsDutyBot(member) && HolyPaladin(member))
            return false;
    }
    return true;
}

Player* BeaconTank(Player* bot)
{
    if (!SartharionStateOf(bot))
        return nullptr;

    Player* tank = EncounterHelpers::GetGroupMainTank(bot);
    return tank && tank != bot && tank->IsInMap(bot) ? tank : nullptr;
}
}

bool BeaconOnMainTank(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return HoldsBeaconDuty(bot) && BeaconTank(bot);
}

Player* BeaconDueOn(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!HoldsBeaconDuty(bot))
        return nullptr;

    Player* due = nullptr;
    char const* note = "free";
    if (Player* tank = BeaconTank(bot))
    {
        Aura const* beacon = tank->GetAura(SPELL_BEACON_OF_LIGHT, bot->GetGUID());
        if (beacon && beacon->GetDuration() >= BEACON_REFRESH_MS)
            note = "held";
        else if (!OnThePlatform(bot))
            note = "realm";
        else if (!botAI->CanCastSpell(SPELL_BEACON_OF_LIGHT, tank))
            note = beacon ? "held" : "unable";
        else
        {
            due = tank;
            note = "due";
        }
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "sartharion.beacon", note);

    return due;
}
}
