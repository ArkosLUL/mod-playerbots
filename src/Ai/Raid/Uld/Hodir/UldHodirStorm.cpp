/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "UldHodirStorm.h"

#include <algorithm>
#include <limits>
#include <string>
#include <utility>
#include <vector>

#include "Group.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "UldHodirCommon.h"
#include "UldHodirState.h"

using namespace EncounterHelpers;

namespace UldHodir
{
static Aura* HodirStormCloudOn(Unit* unit)
{
    return unit->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_HODIR_STORM_CLOUD, unit));
}

static bool HoldsHodirStormPower(Unit* unit)
{
    return unit->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_HODIR_STORM_POWER, unit));
}

static bool IsHodirStormDealer(Player* member) { return !PlayerbotAI::IsTank(member) && !PlayerbotAI::IsHeal(member); }

bool GetHodirStormCloudRally(Player* bot, Player* carrier, Position& out)
{
    if (!bot || !carrier)
        return false;

    Aura* cloud = HodirStormCloudOn(carrier);
    if (!cloud)
        return false;

    std::unordered_map<ObjectGuid, HodirStormRally>& latched = HodirLatchesFor(bot).stormRally;
    HodirStormRally& entry = latched[carrier->GetGUID()];

    time_t const applied = cloud->GetApplyTime();
    if (entry.applied != applied)
    {
        entry.applied = applied;

        entry.rally = ValidateStaticFloorPoint(bot, carrier->GetPosition());
    }

    out = entry.rally;
    return true;
}

static Player* GetHodirStormReceiverCarrier(HodirBotLatches& latches, Player* member)
{
    auto const latch = latches.stormReceiver.find(member->GetGUID());
    if (latch == latches.stormReceiver.end())
        return nullptr;

    Player* carrier = ObjectAccessor::GetPlayer(*member, latch->second.carrier);
    Aura const* cloud = carrier && carrier->IsAlive() ? HodirStormCloudOn(carrier) : nullptr;
    if (cloud && cloud->GetApplyTime() == latch->second.applied)
        return carrier;

    latches.stormReceiver.erase(latch);
    return nullptr;
}

static void LatchHodirStormReceivers(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return;

    HodirBotLatches& latches = HodirLatchesFor(bot);

    std::vector<std::pair<Player*, Position>> landed;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || member->GetMapId() != bot->GetMapId())
            continue;

        Aura const* cloud = HodirStormCloudOn(member);
        if (!cloud)
            continue;

        time_t& taken = latches.stormLanding[member->GetGUID()];
        if (taken == cloud->GetApplyTime())
            continue;

        taken = cloud->GetApplyTime();

        Position rally;
        if (GetHodirStormCloudRally(bot, member, rally))
            landed.emplace_back(member, rally);
    }

    if (landed.empty())
        return;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || member->GetMapId() != bot->GetMapId() ||
            !IsHodirStormDealer(member) || HodirStormCloudOn(member))
            continue;

        if (!HoldsHodirStormPower(member) && GetHodirStormReceiverCarrier(latches, member))
            continue;

        Player* nearest = nullptr;
        float nearestDist = ULDUAR_HODIR_STORM_CLOUD_COLLECT_LEASH;
        for (auto const& [carrier, rally] : landed)
        {
            float const dist = member->GetExactDist2d(&rally);
            if (dist <= nearestDist)
            {
                nearest = carrier;
                nearestDist = dist;
            }
        }

        if (nearest)
            latches.stormReceiver[member->GetGUID()] =
                HodirStormReceiver{nearest->GetGUID(), HodirStormCloudOn(nearest)->GetApplyTime()};
    }
}

bool GetHodirStormGather(PlayerbotAI* botAI, Player* bot, HodirStormGather& out)
{
    if (!bot || !GetHodir(botAI))
        return false;

    LatchHodirStormReceivers(bot);

    if (!IsHodirStormDealer(bot) || HoldsHodirStormPower(bot) || HodirStormCloudOn(bot))
        return false;

    Player* carrier = GetHodirStormReceiverCarrier(HodirLatchesFor(bot), bot);
    if (!carrier || !GetHodirStormCloudRally(bot, carrier, out.rally))
        return false;

    out.carrier = carrier->GetGUID();
    out.dist = bot->GetExactDist2d(&out.rally);

    Aura const* cloud = HodirStormCloudOn(carrier);
    AuraEffect const* pulse = cloud ? cloud->GetEffect(EFFECT_0) : nullptr;
    if (!pulse || pulse->GetAmplitude() <= 0)
        return false;

    int32 const period = pulse->GetAmplitude();
    out.msToPulse = (static_cast<int32>(ULDUAR_HODIR_STORM_GATHER_TICK) - static_cast<int32>(pulse->GetTickNumber()) - 1) *
                        period +
                    std::clamp(pulse->GetPeriodicTimer(), 0, period);

    float const speed = std::max(bot->GetSpeed(MOVE_RUN), 1.0f);
    float const walk = std::max(0.0f, out.dist - ULDUAR_HODIR_STORM_CLOUD_COLLECT_PARK);
    out.msToWalk = out.msToPulse - static_cast<int32>(walk / speed * IN_MILLISECONDS) - ULDUAR_HODIR_STORM_GATHER_LEAD_MS;
    return true;
}

bool IsHodirStormGatherHeld(PlayerbotAI* botAI)
{
    HodirStormGather gather;
    return IsHodirEngaged(botAI) && GetHodirStormGather(botAI, botAI->GetBot(), gather) && gather.msToWalk <= 0 &&
           gather.msToPulse > -ULDUAR_HODIR_STORM_GATHER_HOLD_MS &&
           gather.dist <= ULDUAR_HODIR_STORM_CLOUD_COLLECT_RELEASE;
}

int32 GetHodirStormGatherCastSlackMs(PlayerbotAI* botAI, Player* bot)
{
    HodirStormGather gather;
    if (!GetHodirStormGather(botAI, bot, gather) || gather.dist <= ULDUAR_HODIR_STORM_CLOUD_COLLECT_RELEASE ||
        gather.msToPulse <= -ULDUAR_HODIR_STORM_GATHER_HOLD_MS || bot->HasUnitState(UNIT_STATE_ROOT) ||
        IsHodirFlashFreezeIncoming(botAI))
        return std::numeric_limits<int32>::max();

    return std::max(gather.msToWalk, 0);
}

bool IsHodirStormCloudSpreadDue(PlayerbotAI* botAI, Player* bot)
{
    if (!GetHodir(botAI))
        return false;

    if (PlayerbotAI::IsTank(bot))
        return false;

    return bot->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_HODIR_STORM_CLOUD, bot));
}

bool IsHodirStormCollectDue(PlayerbotAI* botAI, Player* bot)
{
    HodirStormGather gather;
    bool const receiver = GetHodirStormGather(botAI, bot, gather);
    bool const in = receiver && gather.dist <= ULDUAR_HODIR_STORM_CLOUD_COLLECT_RELEASE;

    if (RaidObs::Active())
    {
        RaidObs::NoteDerived(bot, "hodir.gather",
                             !receiver ? "none" : in ? "in" : gather.msToWalk > 0 ? "wait" : "walk");
        RaidObs::NoteDerived(bot, "hodir.receiver",
                             receiver ? RaidObs::DescribeAssignment(gather.carrier) : std::string("none"));
    }

    if (!receiver || in || gather.msToWalk > 0)
        return false;

    return !IsHodirWalkThroughLiveIcicle(bot, gather.rally,
                                         ULDUAR_HODIR_ICE_SHARDS_RADIUS + ULDUAR_HODIR_DODGE_TRIGGER_MARGIN,
                                         ULDUAR_HODIR_BIG_SHARDS_RADIUS + ULDUAR_HODIR_DODGE_TRIGGER_MARGIN);
}
}
