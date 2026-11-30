/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionRealm.h"

#include "GameObject.h"
#include "Group.h"
#include "GroupReference.h"
#include "OSShared.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SartharionDrakes.h"
#include "SartharionHealing.h"
#include "SartharionState.h"
#include "SartharionTsunami.h"
#include "SartharionWindows.h"

namespace OsSartharion
{
namespace
{
constexpr std::size_t PLATFORM_HEALERS = 2;
constexpr float REALM_RETREAT_PCT = 30.0f;
constexpr float REALM_FINISH_PCT = 15.0f;
constexpr float REALM_ENTER_PCT = 60.0f;

void NoteRealmCall(Player* bot, char const* call)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "sartharion.realm", call);
}

bool TooHurtForRealm(Player* bot)
{
    float const enterPct = PlayerbotAI::IsHeal(bot) ? REALM_RETREAT_PCT : REALM_ENTER_PCT;
    return LoneOffTankRaid(bot) && bot->GetHealthPct() < enterPct;
}
}

bool TwilightRealmWorthEntering(Player* bot)
{
    return bot && (SartharionDamageImmune(bot) || UnderTwilightTorment(bot));
}

GameObject* TwilightPortalFor(Player* bot)
{
    if (!SartharionEncounterActive(bot) || HasTwilightShift(bot) || !PortalSquadMember(bot))
        return nullptr;

    if (!TwilightRealmWorthEntering(bot))
    {
        NoteRealmCall(bot, "notworth");
        return nullptr;
    }

    if (LastPlatformHealer(bot))
    {
        NoteRealmCall(bot, "lasthealer");
        return nullptr;
    }

    if (TooHurtForRealm(bot))
    {
        NoteRealmCall(bot, "hurt");
        return nullptr;
    }

    GameObject* portal = bot->FindNearestGameObject(GoId::TwilightPortal, 100.0f);
    NoteRealmCall(bot, portal ? "enter" : "noportal");
    return portal;
}

bool RetreatsFromRealm(Player* bot)
{
    if (!HasTwilightShift(bot) || !LoneOffTankRaid(bot) || bot->GetHealthPct() >= REALM_RETREAT_PCT)
        return false;

    Unit* focus = NearestDeathInRealm(bot);
    if (focus && focus->GetHealthPct() <= REALM_FINISH_PCT)
        return false;

    NoteRealmCall(bot, "retreat");
    return true;
}

std::vector<uint32> const& RealmAddsWorthKilling(Player* bot)
{
    static std::vector<uint32> const shadronAdds = {NpcId::AcolyteOfShadron, NpcId::DiscipleOfShadron};
    static std::vector<uint32> const vesperonAdds = {NpcId::AcolyteOfVesperon, NpcId::DiscipleOfVesperon};
    static std::vector<uint32> const none;

    if (!LoneOffTankRaid(bot))
        return TWILIGHT_ADD_ENTRIES;

    bool const shadron = !ShadronGone(bot);
    bool const vesperon = !VesperonGone(bot);
    if (shadron && vesperon)
        return TWILIGHT_ADD_ENTRIES;

    if (shadron)
        return shadronAdds;

    return vesperon ? vesperonAdds : none;
}

Unit* NearestDeathInRealm(Player* bot)
{
    Unit* focus = nullptr;
    for (uint32 const entry : RealmAddsWorthKilling(bot))
    {
        Unit* add = FindUnitByEntries(bot, {entry}, ROOM_SEARCH_RADIUS);
        if (add && (!focus || add->GetHealthPct() < focus->GetHealthPct()))
            focus = add;
    }
    return focus;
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
    std::vector<uint32> const& adds = RealmAddsWorthKilling(bot);
    return !adds.empty() && FindUnitByEntries(bot, adds, ROOM_SEARCH_RADIUS) != nullptr;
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
