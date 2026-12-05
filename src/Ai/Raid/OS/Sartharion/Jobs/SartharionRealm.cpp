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
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "SartharionDrakes.h"
#include "SartharionHealing.h"
#include "SartharionState.h"
#include "SartharionTsunami.h"
#include "SartharionWindows.h"
#include "SharedDefines.h"
#include "Timer.h"

namespace OsSartharion
{
namespace
{
constexpr std::size_t PLATFORM_HEALERS = 2;
constexpr float REALM_RETREAT_PCT = 30.0f;
constexpr float REALM_FINISH_PCT = 15.0f;
constexpr float REALM_ENTER_PCT = 60.0f;
constexpr float FRESH_VESPERON_LEAD_PCT = 10.0f;
constexpr float TENEBRON_WAIT_PCT = 15.0f;
constexpr uint32 TENEBRON_WAIT_MS = 15000;

void NoteRealmCall(Player* bot, char const* call)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "sartharion.realm", call);
}

bool AnyoneShifted(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsInMap(bot) && HasTwilightShift(member))
            return true;
    }
    return false;
}

bool TooHurtForRealm(Player* bot)
{
    float const enterPct = PlayerbotAI::IsHeal(bot) ? REALM_RETREAT_PCT : REALM_ENTER_PCT;
    return LoneOffTankRaid(bot) && bot->GetHealthPct() < enterPct;
}

ObjectGuid PlatformDealerOf(Player* bot)
{
    Player* pick = nullptr;
    for (GroupReference* ref = bot->GetGroup()->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || member->GetMapId() != OS_MAP_ID || !IsOsDutyBot(member) ||
            !IsRaidDpsBot(member) || !PlayerbotAI::IsCaster(member))
        {
            continue;
        }

        bool const mage = member->getClass() == CLASS_MAGE;
        bool const pickMage = pick && pick->getClass() == CLASS_MAGE;
        if (!pick || (mage != pickMage ? mage : member->GetGUID() < pick->GetGUID()))
            pick = member;
    }
    return pick ? pick->GetGUID() : ObjectGuid::Empty;
}
}

bool AcolyteUp(Player* bot) { return SartharionDamageImmune(bot) || UnderTwilightTorment(bot); }

bool TwilightRealmWorthEntering(Player* bot)
{
    return UnderTwilightTorment(bot) || (SartharionDamageImmune(bot) && !ShadronTripDone(bot));
}

GameObject* TwilightPortalFor(Player* bot)
{
    if (!SartharionEncounterActive(bot) || HasTwilightShift(bot) || !PortalSquadMember(bot))
        return nullptr;

    if (!TwilightRealmWorthEntering(bot))
    {
        NoteRealmCall(bot, SartharionDamageImmune(bot) ? "ignored" : "notworth");
        return nullptr;
    }

    if (SquadWaitsForTenebron(bot))
    {
        NoteRealmCall(bot, "tenebron");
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

    bool const shadron = !ShadronGone(bot) && !ShadronTripDone(bot);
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
    float best = 0.0f;
    for (uint32 const entry : RealmAddsWorthKilling(bot))
    {
        Unit* add = FindUnitByEntries(bot, {entry}, ROOM_SEARCH_RADIUS);
        if (!add)
            continue;

        float const left = add->GetHealthPct() - (entry == NpcId::AcolyteOfVesperon ? FRESH_VESPERON_LEAD_PCT : 0.0f);
        if (!focus || left < best)
        {
            focus = add;
            best = left;
        }
    }
    return focus;
}

bool PortalSquadMember(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->portalSquad.count(bot->GetGUID()) != 0;
}

bool PlatformDealer(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->platformDealer.count(bot->GetGUID()) != 0;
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

void UpdateTenebronWait(SartharionEncounterState& state, Player* bot)
{
    state.tenebronWait = bool(state.tenebronWait);
    if (!state.loneOffTank || state.tenebronWaitOver || !OnThePlatform(bot) || !SartharionDamageImmune(bot))
        return;

    uint32 const now = getMSTime();
    bool const timedOut = state.tenebronWait && getMSTimeDiff(state.tenebronWaitStartMs, now) >= TENEBRON_WAIT_MS;
    if (timedOut || TenebronGone(bot) || AnyoneShifted(bot))
    {
        state.tenebronWait = false;
        state.tenebronWaitOver = true;
        return;
    }

    Unit* tenebron = LandedTenebron(bot);
    if (state.tenebronWait || !tenebron || tenebron->GetHealthPct() > TENEBRON_WAIT_PCT)
        return;

    state.tenebronWait = true;
    state.tenebronWaitStartMs = now;
}

void UpdateShadronTrip(SartharionEncounterState& state, Player* bot)
{
    bool const wasUp = state.giftUp;
    state.giftUp = OnThePlatform(bot) && GetSartharion(bot) ? SartharionDamageImmune(bot) : wasUp;

    bool const fell = wasUp && !state.giftUp;
    state.shadronTripDone = state.shadronTripDone || (state.loneOffTank && fell);
}

void ElectPortalSquad(SartharionEncounterState& state, Player* bot)
{
    if (!bot->GetGroup())
        return;

    Player const* beacon = BeaconDutyBot(bot);
    ObjectGuid const beaconGuid = beacon ? beacon->GetGUID() : ObjectGuid::Empty;
    ObjectGuid const dealer = state.loneOffTank ? PlatformDealerOf(bot) : ObjectGuid::Empty;
    if (dealer)
        state.platformDealer.insert(dealer);

    for (ObjectGuid const& member : OsPortalSquadOf(bot, beaconGuid, PLATFORM_HEALERS))
        if (member != dealer)
            state.portalSquad.insert(member);

    state.portalSquadElected = true;
}
}
