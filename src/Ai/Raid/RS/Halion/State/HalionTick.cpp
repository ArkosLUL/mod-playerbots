/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionState.h"

#include <array>
#include <cmath>
#include <iterator>
#include <vector>

#include "Creature.h"
#include "HalionAdds.h"
#include "HalionAuras.h"
#include "HalionBalance.h"
#include "HalionBall.h"
#include "HalionBurst.h"
#include "HalionCarriers.h"
#include "HalionClump.h"
#include "HalionCommon.h"
#include "HalionCovers.h"
#include "HalionGrips.h"
#include "HalionLust.h"
#include "HalionPortals.h"
#include "HalionRoles.h"
#include "HalionStateWrite.h"
#include "HalionTanks.h"
#include "HalionThreat.h"
#include "HalionWalks.h"
#include "InstanceScript.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RSEncounterGate.h"
#include "RaidDirectTargeting.h"
#include "Spell.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "Vehicle.h"

namespace RsHalion
{
namespace
{
constexpr uint32 REFRESH_MS = 100;
constexpr uint32 SIGHTING_GONE_MS = 600;
constexpr uint32 RATE_SAMPLE_MS = 1000;
constexpr float RATE_MEAN = -0.143f;
constexpr float RATE_SLOWEST = 0.05f;
constexpr float RATE_FASTEST = 0.30f;
constexpr int8 ORB_SEATS = 4;
constexpr uint32 STEP_NEUTRAL = 5;
constexpr float MOVED_LEAST = 0.3f;

constexpr std::array<uint32, 11> CORPOREALITY = {74836, 74835, 74834, 74833, 74832, 74826,
                                                 74827, 74828, 74829, 74830, 74831};

uint32 StepOf(Creature* dragon)
{
    for (uint32 step = 0; step < CORPOREALITY.size(); ++step)
        if (dragon->HasAura(CORPOREALITY[step]))
            return step;

    return STEP_NEUTRAL;
}

bool Breathing(Creature* dragon)
{
    Spell* cast = dragon->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!cast)
        return false;

    for (uint32 const breath : {SPELL_FLAME_BREATH, SPELL_DARK_BREATH})
        if (cast->GetSpellInfo()->Id == sSpellMgr->GetSpellIdForDifficulty(breath, dragon))
            return true;

    return false;
}

void ReadCast(HalionDragon& dragon, Creature* unit, uint32 now)
{
    bool const casting = unit->HasUnitState(UNIT_STATE_CASTING);
    if (casting && !dragon.casting)
        dragon.castFromMs = now;

    if (casting)
        dragon.castToMs = now;

    dragon.casting = casting;
}

void ReadDragon(HalionDragon& dragon, Creature* unit, bool active, uint32 now)
{
    if (!unit || !active)
    {
        dragon.active = false;
        dragon.breathing = false;
        dragon.victim.Clear();
        return;
    }

    if (!dragon.active || dragon.guid != unit->GetGUID())
    {
        dragon = HalionDragon{};
        dragon.guid = unit->GetGUID();
        dragon.active = true;
        dragon.activeMs = now;
    }

    Point const at = At(unit);
    if (dragon.speed > 0.0f && RsHalionPlan::Distance(at, dragon.at) > MOVED_LEAST)
        dragon.movedMs = now;

    dragon.at = at;
    dragon.speed = unit->GetSpeed(MOVE_RUN);
    dragon.healthPct = unit->GetHealthPct();
    dragon.breathing = Breathing(unit);
    ReadCast(dragon, unit, now);
    Unit* victim = unit->GetVictim();
    dragon.facing = victim ? unit->GetAbsoluteAngle(victim) : unit->GetOrientation();
    ObjectGuid const guid = victim ? victim->GetGUID() : ObjectGuid::Empty;
    if (guid != dragon.victim)
        dragon.victimSinceMs = now;

    dragon.victim = guid;
    if (!guid)
        return;

    dragon.victimSeenMs = now;
    if (!dragon.firstVictimMs)
        dragon.firstVictimMs = now;
}

void ReadRate(HalionCutter& cutter, float bearing, uint32 now)
{
    uint32 const since = getMSTimeDiff(cutter.sampleMs, now);
    if (cutter.sampleMs && since < RATE_SAMPLE_MS)
        return;

    if (cutter.sampleMs)
    {
        float const rate = RsHalionPlan::Signed(bearing - cutter.sampleBearing) / (static_cast<float>(since) / 1000.0f);
        if (std::fabs(rate) >= RATE_SLOWEST && std::fabs(rate) <= RATE_FASTEST)
            cutter.beams.rate = (cutter.beams.rate + rate) / 2.0f;
    }

    cutter.sampleMs = now;
    cutter.sampleBearing = bearing;
}

void ReadCutter(HalionState& state, Creature* carrier, bool heroic, uint32 now)
{
    HalionCutter& cutter = state.cutter;
    Vehicle* vehicle = carrier ? carrier->GetVehicleKit() : nullptr;
    Unit* orb = nullptr;
    bool firing = false;
    for (int8 seat = 0; vehicle && seat < ORB_SEATS; ++seat)
        if (Unit* passenger = vehicle->GetPassenger(seat))
        {
            orb = orb ? orb : passenger;
            firing = firing || passenger->HasAura(SPELL_TWILIGHT_PULSE_PERIODIC);
        }

    if (!orb)
    {
        cutter.known = false;
        cutter.firing = false;
        cutter.sampleMs = 0;
        return;
    }

    if (!cutter.known)
        cutter.beams.rate = RATE_MEAN;

    cutter.beams.pivot = At(carrier);
    cutter.beams.bearing = RsHalionPlan::Bearing(cutter.beams.pivot, At(orb));
    cutter.beams.arms = heroic ? 4 : 2;
    ReadRate(cutter, cutter.beams.bearing, now);
    cutter.known = true;
    cutter.readMs = now;
    if (firing && !cutter.firing)
    {
        cutter.dueMs =
            RsHalionPlan::NextShot(now, NextVolleyMs(state), state.twilight.castFromMs, state.twilight.castToMs);
        cutter.shotMs = now;
    }

    cutter.firing = firing;
}

void ReadStage(HalionState& state, uint32 now)
{
    HalionStage const stage = !state.physical.active   ? HalionStage::Twilight
                              : state.twilight.active ? HalionStage::Both
                                                      : HalionStage::Physical;
    if (state.stage != stage)
        state.stageMs = now;

    state.stage = stage;
}

void ForgetGone(HalionState& state, Player* bot, uint32 now)
{
    for (auto itr = state.sightings.begin(); itr != state.sightings.end();)
    {
        bool const gone = getMSTimeDiff(itr->second.lastMs, now) > SIGHTING_GONE_MS && !UnitOf(bot, itr->first);
        itr = gone ? state.sightings.erase(itr) : std::next(itr);
    }
}

void ReadFight(HalionState& state, InstanceScript* instance, Player* bot, Creature* halion, uint32 now)
{
    Creature* twilight = instance->GetCreature(RS_DATA_TWILIGHT_HALION);
    bool const twilightUp = twilight && twilight->IsAlive();
    ReadDragon(state.physical, halion, halion->GetDisplayId() == halion->GetNativeDisplayId(), now);
    ReadDragon(state.twilight, twilight, twilightUp, now);
    ReadCutter(state, instance->GetCreature(RS_DATA_ORB_CARRIER), IsHeroicRaid(bot), now);
    ReadStage(state, now);
    ForgetGone(state, bot, now);

    state.physicalHolder = state.physical.victim;
    state.twilightHolder = state.twilight.victim;
    state.physicalStep = state.stage == HalionStage::Both ? StepOf(halion) : STEP_NEUTRAL;
    state.twilightStep = state.stage == HalionStage::Both ? StepOf(twilight) : STEP_NEUTRAL;
}

HalionStage LedIn(HalionState const& state)
{
    bool const outside = state.physical.homing.leads;
    if (state.twilight.homing.leads)
        return outside ? HalionStage::Both : HalionStage::Twilight;

    return outside ? HalionStage::Physical : HalionStage::None;
}

void Refresh(HalionState& state, InstanceScript* instance, Player* bot, Creature* halion, uint32 now)
{
    ReadFight(state, instance, bot, halion, now);

    std::vector<Player*> const members = MembersOf(bot);
    UpdateRoles(state, bot, members, now);
    UpdateEntry(state, bot, members, now);
    UpdateRelease(state, bot, now);
    UpdateBalance(state, members, now);
    UpdatePace(state, bot, members, now);
    UpdateAdds(state, bot, now);
    UpdateMeteor(state, bot, now);
    UpdateCarriers(state, bot, members, now);
    UpdateFreedom(state, bot, members, now);
    UpdateBall(state, bot, members, now);
    UpdateGrips(state, bot, members, now);
    UpdateClump(state, bot, members, now);
    state.led = LedIn(state);
    UpdateExternals(state, bot, members, now);
    UpdateAuras(state, bot, members);
    UpdateCovers(state, bot, members, now);
    UpdateLust(state, bot, members, now);
    CallHumanTanks(state, bot, members, now);
    HurryCasters(state, members, now);
}
}

void TickHalion(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return;

    InstanceScript* instance = bot->GetInstanceScript();
    Creature* halion = instance ? instance->GetCreature(RS_BOSS_HALION) : nullptr;
    if (!halion || !halion->IsAlive() || instance->GetBossState(RS_BOSS_HALION) != IN_PROGRESS)
        return;

    HalionState& state = halionStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.startedMs || getMSTimeDiff(state.refreshedMs, now) >= REFRESH_MS)
    {
        state.startedMs = state.startedMs ? state.startedMs : now;
        state.refreshedMs = now;
        Refresh(state, instance, bot, halion, now);
    }

    PlanWalk(state, bot, now);
    UpdateHold(state, bot);
    UpdateBurst(state, bot, now);
    RaidRestoreLegacyRti(botAI, MAP_THE_RUBY_SANCTUM);
    NoteDerived(bot, "hal.realm", RealmOf(bot) == HalionRealm::Twilight ? "twilight" : "physical");
}
}
