/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionState.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "Group.h"
#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionPhaseThree.h"
#include "HalionStateWrite.h"
#include "InstanceScript.h"
#include "Player.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RSEncounterGate.h"
#include "RSShared.h"
#include "Timer.h"
#include "Vehicle.h"

namespace RsHalion
{
namespace
{
constexpr uint32 PORTAL_SEARCH_MS = 250;
constexpr uint32 PHASE_PHYSICAL = 1;
constexpr uint32 PHASE_TWILIGHT = 2;
constexpr uint32 PHASE_BOTH = 3;

constexpr uint32 HALION_CORPOREALITY_AURAS[11] =
{
    74836, 74835, 74834, 74833, 74832, 74826, 74827, 74828, 74829, 74830, 74831
};

uint8 RsHalionReadCorporealityIndex(Creature* creature)
{
    for (uint8 i = 0; i <= 10; ++i)
        if (creature->HasAura(HALION_CORPOREALITY_AURAS[i]))
            return i;
    return 5;
}

ObjectGuid HolderOf(Creature* dragon)
{
    return dragon->GetVictim() ? dragon->GetVictim()->GetGUID() : ObjectGuid::Empty;
}

void ReadCutter(HalionState& state, Creature* carrier, uint32 now)
{
    CutterTiming& timing = state.cutterTiming;

    bool firing = false;
    Unit* tracked = nullptr;
    if (Vehicle* vehicle = carrier->GetVehicleKit())
    {
        tracked = vehicle->GetPassenger(0);
        for (int8 seat = 0; seat < 4; ++seat)
        {
            if (Unit* orb = vehicle->GetPassenger(seat); orb && orb->HasAura(SPELL_TWILIGHT_PULSE_PERIODIC))
            {
                firing = true;
                break;
            }
        }
    }

    if (firing && !timing.active)
        timing.lastShootTime = now;

    timing.active = firing;
    state.cutterFiring = firing;

    if (tracked)
    {
        float const angle = std::atan2(tracked->GetPositionY() - carrier->GetPositionY(),
                                       tracked->GetPositionX() - carrier->GetPositionX());
        if (timing.hasOrbAngle)
        {
            float const delta = RsAngleDiff(angle, timing.lastOrbAngle);
            if (std::fabs(delta) > 0.0005f)
                timing.spinSign = delta > 0.0f ? 1.0f : -1.0f;
        }
        timing.lastOrbAngle = angle;
        timing.hasOrbAngle = true;
    }
    else
    {
        timing.hasOrbAngle = false;
    }
}

void ReadTwilightHalion(HalionState& state, Creature* twilight, uint32 now)
{
    if (twilight->IsAlive() && twilight->IsInCombat())
    {
        state.corporeality.twilightIndex = RsHalionReadCorporealityIndex(twilight);
        state.corporeality.twilightStamp = now;
        state.bossHealth = {uint8(twilight->GetHealthPct()), now};
    }

    CutterTiming& timing = state.cutterTiming;
    if (timing.bossGuid != twilight->GetGUID())
    {
        timing = CutterTiming{};
        timing.bossGuid = twilight->GetGUID();
    }
    if (timing.encounterStart == 0 && twilight->IsInCombat())
        timing.encounterStart = now;

    state.twilightHolder = HolderOf(twilight);
}

void ReadDragons(HalionState& state, InstanceScript* instance, Creature* halion, uint32 now)
{
    state.corporeality.physicalIndex = RsHalionReadCorporealityIndex(halion);
    state.corporeality.physicalStamp = now;
    state.corporeality.physicalGuid = halion->GetGUID();
    state.bossHealth = {uint8(halion->GetHealthPct()), now};
    state.physicalHolder = HolderOf(halion);

    Creature* twilight = instance->GetCreature(RS_DATA_TWILIGHT_HALION);
    if (twilight)
        ReadTwilightHalion(state, twilight, now);

    if (Creature* carrier = instance->GetCreature(RS_DATA_ORB_CARRIER))
        ReadCutter(state, carrier, now);

    bool const physicalActive = halion->GetDisplayId() == halion->GetNativeDisplayId();
    bool const bothUp = physicalActive && twilight && twilight->IsAlive();
    state.phase = !physicalActive ? PHASE_TWILIGHT : bothUp ? PHASE_BOTH : PHASE_PHYSICAL;
    if (!bothUp)
        return;

    state.physicalStep = state.corporeality.physicalIndex;
    state.twilightStep = state.corporeality.twilightIndex;
}

void ElectSides(HalionState& state, Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        state.side.Set(bot->GetGUID(), HalionRealm::Physical);
        return;
    }

    std::vector<ObjectGuid> melee, ranged, heals;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || PlayerbotAI::IsTank(member))
            continue;
        ObjectGuid const guid = member->GetGUID();
        if (PlayerbotAI::IsHeal(member))
            heals.push_back(guid);
        else if (PlayerbotAI::IsRanged(member))
            ranged.push_back(guid);
        else
            melee.push_back(guid);
    }

    auto assignHalf = [&](std::vector<ObjectGuid>& guids)
    {
        std::sort(guids.begin(), guids.end());
        int const half = static_cast<int>(guids.size()) / 2;
        for (int i = 0; i < static_cast<int>(guids.size()); ++i)
            state.side.Set(guids[i], i >= half ? HalionRealm::Twilight : HalionRealm::Physical);
    };

    for (ObjectGuid const& guid : ranged)
        state.side.Set(guid, HalionRealm::Physical);
    for (ObjectGuid const& guid : melee)
        state.side.Set(guid, HalionRealm::Twilight);

    assignHalf(heals);
}

bool SideDue(HalionState const& state, Player* bot, InstanceScript* instance, Creature* halion)
{
    if (state.side.count(bot->GetGUID()))
        return false;

    Creature* dragon = RsHalionInTwilight(bot) ? instance->GetCreature(RS_DATA_TWILIGHT_HALION) : halion;
    return dragon && dragon->IsAlive() && !dragon->HealthAbovePct(50) && !PlayerbotAI::IsMainTank(bot) &&
           !PlayerbotAI::IsTank(bot);
}

void ArmPortalHold(HalionState& state, PlayerbotAI* botAI, Player* bot, uint32 now)
{
    PortalAddGate& gate = state.portalAddGate;
    if (gate.armTime != 0 || !RsHalionPortalHoldApplies(state) ||
        (gate.searchedMs != 0 && getMSTimeDiff(gate.searchedMs, now) < PORTAL_SEARCH_MS))
        return;

    if (RsHalionInTwilight(bot) || PlayerbotAI::IsMainTank(bot))
        return;

    gate.searchedMs = now;
    if (RsHalionFindPortal(botAI) && !RsHalionAnyAddAlive(botAI))
        gate.armTime = now;
}
}

void TickHalion(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return;

    InstanceScript* instance = bot->GetInstanceScript();
    Creature* halion = instance ? instance->GetCreature(RS_BOSS_HALION) : nullptr;
    if (!halion || !halion->IsAlive() || !halion->IsInCombat())
    {
        halionStates.Reset(bot->GetInstanceId());
        return;
    }

    HalionState& state = halionStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (state.refreshedMs != now)
    {
        state.refreshedMs = now;
        ReadDragons(state, instance, halion, now);
    }

    RaidObs::NoteDerived(bot, "hal.realm", RsHalionInTwilight(bot) ? "twilight" : "physical");

    if (SideDue(state, bot, instance, halion))
        ElectSides(state, bot);

    ArmPortalHold(state, botAI, bot, now);
}
}
