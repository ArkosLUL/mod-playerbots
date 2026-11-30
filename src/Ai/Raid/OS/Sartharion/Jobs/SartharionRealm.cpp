/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionRealm.h"

#include "Group.h"
#include "GroupReference.h"
#include "OSShared.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SartharionHealing.h"
#include "SartharionState.h"
#include "SartharionTsunami.h"
#include "SartharionWindows.h"

namespace OsSartharion
{
namespace
{
constexpr std::size_t PLATFORM_HEALERS = 2;
}

bool TwilightRealmWorthEntering(Player* bot)
{
    return bot && (SartharionDamageImmune(bot) || UnderTwilightTorment(bot));
}

bool PortalSquadMember(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->portalSquad.count(bot->GetGUID()) != 0;
}

bool PlatformHealer(Player* member)
{
    return member && member->IsAlive() && OnThePlatform(member) && InsideRoom(member) && PlayerbotAI::IsHeal(member);
}

bool LastPlatformHealer(Player* bot)
{
    Group* group = bot && PlatformHealer(bot) ? bot->GetGroup() : nullptr;
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member != bot && PlatformHealer(member))
            return false;
    }
    return true;
}

bool TwilightAddsAlive(Player* bot)
{
    return FindUnitByEntries(bot, TWILIGHT_ADD_ENTRIES, ROOM_SEARCH_RADIUS) != nullptr;
}

bool TwilightRealmWaveWait(Player* bot)
{
    if (!bot || bot->GetMapId() != OS_MAP_ID || !HasTwilightShift(bot))
        return false;

    return !TwilightAddsAlive(bot) && ClassifyTsunamiWave(bot) != TsunamiWave::None;
}

void ElectPortalSquad(SartharionEncounterState& state, Player* bot)
{
    if (!bot->GetGroup())
        return;

    Player const* beacon = BeaconDutyBot(bot);
    ObjectGuid const beaconGuid = beacon ? beacon->GetGUID() : ObjectGuid::Empty;
    for (ObjectGuid const& member : OsPortalSquadOf(bot, beaconGuid, PLATFORM_HEALERS))
        state.portalSquad.insert(member);

    state.portalSquadElected = true;
}
}
