/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionAdds.h"

#include <algorithm>
#include <cstddef>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "HalionBall.h"
#include "HalionCommon.h"
#include "HalionThreat.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Distance;

constexpr uint32 INFERNO_WAKES_MS = 3000;
constexpr uint32 TANK_HIT_FIRST_MS = 2000;
constexpr uint32 INFERNO_FREE_MS = 14000;
constexpr uint32 INFERNO_COMES_MS = 10000;
constexpr uint32 INFERNO_LOOSE_MS = 2000;
constexpr uint32 INFERNO_SPARED_MS = 8000;
constexpr float INFERNO_SPLASHED = 14.0f;
constexpr float INFERNO_AT_TANK = 15.0f;
constexpr float INFERNO_BRAKE = 0.9f;
constexpr uint32 EMBER_WAKES_MS = 4000;
constexpr float SHOT_NEAREST = 12.0f;
constexpr float MELEE_EMBER_REACH = 8.0f;
constexpr float RANGED_EMBER_REACH = 34.0f;
constexpr float COLLECT_REACH = 30.0f;
constexpr float PILE_REACH = 8.0f;
constexpr std::size_t PILE_FROM = 3;
constexpr uint32 LEFT_FROM_MS = 375000;
constexpr float AREA_TAUNT_REACH = 9.0f;
constexpr uint32 AREA_TAUNT_FROM = 3;
constexpr float AREA_TAUNT_TURNS_DRAGON = 30.0f;
constexpr float NO_WAVE = 600.0f;

bool IsAwake(HalionSighting const& add, uint32 wakesMs, uint32 now)
{
    return getMSTimeDiff(add.firstMs, now) >= wakesMs;
}

template <class Visit>
void EachAdd(HalionState const& state, uint32 entry, Visit&& visit)
{
    for (auto const& [guid, sighting] : state.sightings)
        if (sighting.entry == entry)
            visit(guid, sighting);
}

ObjectGuid TankOf(HalionState const& state, Duty job)
{
    for (auto const& [guid, duty] : state.duty)
        if (duty == job)
            return guid;

    return ObjectGuid::Empty;
}

bool HeldByCollector(HalionState const& state, ObjectGuid victim)
{
    auto const itr = state.duty.find(victim);
    return itr != state.duty.end() &&
           (itr->second == Duty::EmberTank ||
            (itr->second == Duty::TwilightTank && state.stage == HalionStage::Physical));
}

bool RunsLoose(HalionState const& state, HalionSighting const& inferno, Player* bot, uint32 now)
{
    if (state.stage != HalionStage::Both || !inferno.looseMs || getMSTimeDiff(inferno.looseMs, now) < INFERNO_LOOSE_MS)
        return false;

    Player* tank = HolderOf(state, bot, Duty::PhysicalTank);
    return !tank || Distance(At(tank), inferno.at) > INFERNO_AT_TANK;
}

bool InfernoOpen(HalionState const& state, HalionSighting const& inferno, Player* bot, uint32 now)
{
    if (DutyOf(state, bot) == Duty::PhysicalTank || (bot->getClass() == CLASS_HUNTER && RedirectRuns(bot)))
        return true;

    return (inferno.tankedMs && getMSTimeDiff(inferno.tankedMs, now) >= TANK_HIT_FIRST_MS) ||
           IsAwake(inferno, INFERNO_FREE_MS, now) || RunsLoose(state, inferno, bot, now);
}

bool WouldPullInferno(HalionState const& state, Creature* inferno, Player* bot)
{
    Player* tank = HolderOf(state, bot, Duty::PhysicalTank);
    ThreatManager const& threat = inferno->GetThreatMgr();
    bool const tankReaches =
        tank && Distance(At(tank), At(inferno)) <= INFERNO_AT_TANK && threat.GetThreat(tank) > 0.0f;
    Unit* holder = tankReaches ? tank : inferno->GetVictim();
    if (!holder || holder == bot)
        return false;

    float const top = threat.GetThreat(holder);
    return top > 0.0f && threat.GetThreat(bot) >= INFERNO_BRAKE * top;
}

Creature* PickInferno(HalionState const& state, Player* bot, uint32 now)
{
    Creature* best = nullptr;
    float bestPct = 0.0f;
    EachAdd(state, NPC_LIVING_INFERNO,
            [&](ObjectGuid guid, HalionSighting const& inferno)
            {
                Creature* unit = InfernoOpen(state, inferno, bot, now) ? UnitOf(bot, guid) : nullptr;
                bool const unbraked =
                    DutyOf(state, bot) == Duty::PhysicalTank || RunsLoose(state, inferno, bot, now);
                if (!unit || !bot->IsValidAttackTarget(unit) || (!unbraked && WouldPullInferno(state, unit, bot)) ||
                    (best && unit->GetHealthPct() >= bestPct))
                    return;

                best = unit;
                bestPct = unit->GetHealthPct();
            });
    return best;
}

bool IsEmber(Unit* unit) { return unit->GetEntry() == NPC_LIVING_EMBER; }

bool IsLeft(HalionState const& state, HalionSighting const& ember)
{
    return state.stage == HalionStage::Both && TankOf(state, Duty::EmberTank) &&
           getMSTimeDiff(state.startedMs, ember.firstMs) >= LEFT_FROM_MS;
}

Creature* PickEmber(HalionState const& state, Player* bot, float reach, uint32 now)
{
    bool const collects = CollectsEmbers(state, bot);
    Creature* best = nullptr;
    std::tuple<int32, bool, float> bestKey;
    ObjectGuid const current = bot->GetTarget();
    EachAdd(state, NPC_LIVING_EMBER,
            [&](ObjectGuid guid, HalionSighting const& ember)
            {
                float const out = Distance(At(bot), ember.at);
                bool const wanted = out <= reach && IsAwake(ember, EMBER_WAKES_MS, now) &&
                                    (collects || !IsLeft(state, ember));
                Creature* unit = wanted ? UnitOf(bot, guid) : nullptr;
                if (!unit || !bot->IsValidAttackTarget(unit))
                    return;

                std::tuple<int32, bool, float> const key(-static_cast<int32>(ember.stacks), guid != current,
                                                         unit->GetHealthPct());
                if (!best || key < bestKey)
                {
                    best = unit;
                    bestKey = key;
                }
            });
    return best;
}

bool IsHeldBack(HalionState const& state, Player* bot)
{
    auto const mine = state.mine.find(bot->GetGUID());
    return mine != state.mine.end() && mine->second.hold != HalionHold::None;
}

bool TurnsToDragon(HalionState const& state, Player* bot)
{
    return state.stage == HalionStage::Both && state.physicalStep >= RsHalionPlan::STEP_AHEAD &&
           DutyOf(state, bot) == Duty::OutsideDamage && !IsHeldBack(state, bot);
}

bool StaysOnDragon(HalionState const& state, Player* bot)
{
    bool const behind = state.stage == HalionStage::Both && state.physicalStep <= RsHalionPlan::STEP_BEHIND;
    return !PlayerbotAI::IsRanged(bot) && state.physical.active && !behind && !IsHeldBack(state, bot);
}

bool LeavesInferno(HalionState const& state, Creature* inferno, Player* bot, uint32 now)
{
    auto const sighting = state.sightings.find(inferno->GetGUID());
    return !state.burn && state.physicalStep >= RsHalionPlan::STEP_FAR_AHEAD && !RedirectRuns(bot) &&
           sighting != state.sightings.end() && !RunsLoose(state, sighting->second, bot, now) &&
           IsSecondDealer(state, bot, true);
}

bool DragonNeedsTank(HalionState const& state, Player* tank, uint32 now)
{
    Creature* dragon = tank && state.physical.active ? UnitOf(tank, state.physical.guid) : nullptr;
    if (!dragon)
        return false;

    float const own = dragon->GetThreatMgr().GetThreat(tank);
    float next = 0.0f;
    for (ThreatReference const* ref : dragon->GetThreatMgr().GetUnsortedThreatList())
        if (ref->GetVictim() != tank)
            next = std::max(next, ref->GetThreat());

    HalionBrake const brake = BrakeOf(state.physical, now);
    return dragon->GetVictim() != tank || next >= (state.dragonFirst ? brake.until : brake.from) * own;
}
}

void UpdateAdds(HalionState& state, Player* bot, uint32 now)
{
    uint32 embers = 0;
    uint32 left = 0;
    uint32 infernos = 0;
    ObjectGuid const tank = TankOf(state, Duty::PhysicalTank);
    for (auto& [guid, sighting] : state.sightings)
    {
        embers += sighting.entry == NPC_LIVING_EMBER ? 1 : 0;
        left += sighting.entry == NPC_LIVING_EMBER && IsLeft(state, sighting) ? 1 : 0;
        if (sighting.entry != NPC_LIVING_INFERNO)
            continue;

        ++infernos;
        if (!sighting.victim || sighting.victim == tank || !IsAwake(sighting, INFERNO_WAKES_MS, now))
            sighting.looseMs = 0;
        else if (!sighting.looseMs)
            sighting.looseMs = now;

        if (!tank || sighting.victim != tank)
            sighting.tankedMs = 0;
        else if (!sighting.tankedMs)
            sighting.tankedMs = now;
    }

    state.embers = embers;
    state.embersLeft = left;
    state.infernos = infernos;
    state.infernosCome = state.infernosCome || infernos;
    state.dragonFirst = infernos && DragonNeedsTank(state, PlayerOf(bot, tank), now);
    if (embers + infernos == 0)
        return;

    RaidObs::LogHitsOn(bot, NPC_LIVING_INFERNO);
    RaidObs::LogHitsOn(bot, NPC_LIVING_EMBER);
}

bool CollectsEmbers(HalionState const& state, Player const* player)
{
    Duty const duty = DutyOf(state, player);
    return duty == Duty::EmberTank || (duty == Duty::TwilightTank && state.stage == HalionStage::Physical);
}

bool IsStrayEmber(HalionState const& state, HalionSighting const& ember)
{
    return ember.victim && !HeldByCollector(state, ember.victim);
}

bool InfernoComes(HalionState const& state, Player const* tank, uint32 now)
{
    bool comes = false;
    EachAdd(state, NPC_LIVING_INFERNO,
            [&](ObjectGuid /*guid*/, HalionSighting const& inferno)
            {
                comes = comes || (inferno.victim == tank->GetGUID() && inferno.tankedMs &&
                                  getMSTimeDiff(inferno.tankedMs, now) < INFERNO_COMES_MS &&
                                  Distance(inferno.at, At(tank)) <= INFERNO_AT_TANK);
            });
    return comes;
}

Creature* LooseInferno(HalionState const& state, Player* bot, uint32 now)
{
    Creature* loose = nullptr;
    ObjectGuid const tank = TankOf(state, Duty::PhysicalTank);
    EachAdd(state, NPC_LIVING_INFERNO,
            [&](ObjectGuid guid, HalionSighting const& inferno)
            {
                bool const held = tank && inferno.victim == tank;
                if (!held || !IsAwake(inferno, INFERNO_WAKES_MS + TANK_HIT_FIRST_MS, now))
                    loose = loose ? loose : UnitOf(bot, guid);
            });
    return loose;
}

float InfernoLandsIn(HalionState const& state, uint32 now)
{
    if (!state.infernosCome || !WaveFalls(state, now))
        return NO_WAVE;

    uint32 const since = getMSTimeDiff(state.meteor.seenMs, now);
    bool landed = false;
    EachAdd(state, NPC_LIVING_INFERNO,
            [&](ObjectGuid /*guid*/, HalionSighting const& inferno)
            { landed = landed || getMSTimeDiff(state.meteor.seenMs, inferno.firstMs) <= since; });
    return landed ? NO_WAVE : MeteorLandsIn(state, now);
}

Creature* PickAdd(HalionState const& state, Player* bot, uint32 now)
{
    if (state.embers + state.infernos == 0 || AimsAtLanding(state, bot))
        return nullptr;

    if (DutyOf(state, bot) == Duty::PhysicalTank)
    {
        Creature* inferno = state.dragonFirst ? nullptr : PickInferno(state, bot, now);
        if (inferno && bot->IsWithinMeleeRange(inferno))
            return inferno;

        return state.physical.active ? nullptr : PickEmber(state, bot, MELEE_EMBER_REACH, now);
    }

    if (CollectsEmbers(state, bot))
    {
        Creature* stray = PickStrayEmber(state, bot);
        return stray ? stray : PickEmber(state, bot, MELEE_EMBER_REACH, now);
    }

    bool const ranged = PlayerbotAI::IsRanged(bot);
    bool const turns = TurnsToDragon(state, bot);
    Creature* inferno = ranged ? PickInferno(state, bot, now) : nullptr;
    if (inferno && turns && LeavesInferno(state, inferno, bot, now))
        return nullptr;

    if (inferno || state.burn || turns || StaysOnDragon(state, bot))
        return inferno;

    return PickEmber(state, bot, ranged ? RANGED_EMBER_REACH : MELEE_EMBER_REACH, now);
}

Creature* PickStrayEmber(HalionState const& state, Player* bot)
{
    bool const nearest = DutyOf(state, bot) == Duty::EmberTank;
    ObjectGuid const gripped = nearest || state.grip.empty() ? ObjectGuid::Empty : state.grip.begin()->second;
    Creature* best = nullptr;
    float bestOut = 0.0f;
    EachAdd(state, NPC_LIVING_EMBER,
            [&](ObjectGuid guid, HalionSighting const& ember)
            {
                float const out = Distance(At(bot), ember.at);
                if (guid == gripped || !IsStrayEmber(state, ember) || out > COLLECT_REACH ||
                    (best && (out < bestOut) != nearest))
                    return;

                Creature* unit = UnitOf(bot, guid);
                if (!unit || !bot->IsValidAttackTarget(unit))
                    return;

                best = unit;
                bestOut = out;
            });
    return best;
}

std::vector<Point> HalionPileAt(PlayerbotAI* botAI)
{
    std::vector<Point> pile;
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !state->embers || !IsDutyBot(bot) || !PlayerbotAI::IsMelee(bot) || PlayerbotAI::IsTank(bot) ||
        IsHealer(bot) || RealmOf(bot) != HalionRealm::Physical)
        return pile;

    Duty const duty = DutyOf(*state, bot);
    if (duty != Duty::OutsideDamage && duty != Duty::InsideDamage)
        return pile;

    uint32 const now = getMSTime();
    EachAdd(*state, NPC_LIVING_EMBER,
            [&](ObjectGuid /*guid*/, HalionSighting const& ember)
            {
                if (IsAwake(ember, EMBER_WAKES_MS, now) && !IsLeft(*state, ember) &&
                    Distance(At(bot), ember.at) <= PILE_REACH)
                    pile.push_back(ember.at);
            });
    if (pile.size() < PILE_FROM)
        pile.clear();

    return pile;
}

bool GetHalionDecay(PlayerbotAI* botAI, uint32& spellId, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_DEATH_KNIGHT || GetHalionHeldDragon(botAI))
        return false;

    std::vector<Point> const pile = HalionPileAt(botAI);
    if (pile.empty())
        return false;

    spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", "death and decay")->Get();
    if (!spellId || bot->GetSpellHistory()->HasCooldown(spellId))
        return false;

    Point middle;
    for (Point const& at : pile)
    {
        middle.x += at.x / static_cast<float>(pile.size());
        middle.y += at.y / static_cast<float>(pile.size());
    }

    spot = Spot(middle);
    return true;
}

bool FeedsLeftEmbers(PlayerbotAI* botAI, Unit* target, bool several, bool atSelf)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !state->embersLeft || !target || !IsDutyBot(bot) || DutyOf(*state, bot) != Duty::OutsideDamage ||
        RealmOf(bot) != HalionRealm::Physical)
        return false;

    auto const aimed = state->sightings.find(target->GetGUID());
    if (aimed != state->sightings.end() && aimed->second.entry == NPC_LIVING_EMBER && IsLeft(*state, aimed->second))
        return GetRaidHumanSkull(botAI, &IsEmber) != target;

    if (!several)
        return false;

    Unit* centre = atSelf ? bot : target;
    Creature* dragon = DragonUnit(*state, bot);
    std::size_t others = dragon && centre->IsWithinCombatRange(dragon, PILE_REACH) ? 1 : 0;
    for (auto const& [guid, add] : state->sightings)
        others += (add.entry == NPC_LIVING_INFERNO || (add.entry == NPC_LIVING_EMBER && !IsLeft(*state, add))) &&
                          Distance(At(centre), add.at) <= PILE_REACH
                      ? 1
                      : 0;
    return others < PILE_FROM;
}

bool HalionAreaTauntDue(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot) || !CollectsEmbers(*state, bot) || !EncounterHelpers::ReadyAreaShout(bot))
        return false;

    if (state->physical.active && Distance(At(bot), state->physical.at) <= AREA_TAUNT_TURNS_DRAGON)
        return false;

    uint32 strays = 0;
    EachAdd(*state, NPC_LIVING_EMBER,
            [&](ObjectGuid /*guid*/, HalionSighting const& ember)
            {
                strays += IsStrayEmber(*state, ember) && Distance(At(bot), ember.at) <= AREA_TAUNT_REACH ? 1 : 0;
            });
    return strays >= AREA_TAUNT_FROM;
}

std::vector<Circle> InfernosTooNear(HalionState const& state, Player* shooter, uint32 now)
{
    std::vector<Circle> crowders;
    EachAdd(state, NPC_LIVING_INFERNO,
            [&](ObjectGuid /*guid*/, HalionSighting const& inferno)
            {
                if (!inferno.tankedMs && !IsAwake(inferno, INFERNO_FREE_MS, now) &&
                    inferno.victim != shooter->GetGUID())
                    crowders.push_back({inferno.at, SHOT_NEAREST});
            });
    return crowders;
}

bool SparesHalionInferno(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || state->stage != HalionStage::Both || !state->infernos || !IsDutyBot(bot) ||
        DutyOf(*state, bot) != Duty::EmberTank)
        return false;

    uint32 const now = getMSTime();
    bool spared = false;
    EachAdd(*state, NPC_LIVING_INFERNO,
            [&](ObjectGuid /*guid*/, HalionSighting const& inferno)
            {
                bool const unclaimed = !inferno.tankedMs && !IsAwake(inferno, INFERNO_SPARED_MS, now);
                bool const inReach =
                    !IsAwake(inferno, INFERNO_FREE_MS, now) && Distance(At(bot), inferno.at) <= INFERNO_SPLASHED;
                spared = spared || unclaimed || inReach;
            });
    return spared;
}
}
