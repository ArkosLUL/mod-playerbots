/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashPlaces.h"

#include <algorithm>
#include <cmath>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "Timer.h"
#include "TrashPack.h"
#include "TrashTanks.h"

using namespace RsMiniboss;

namespace RsTrash
{
namespace
{
constexpr uint8 STAND_PACK = 1;
constexpr uint8 STAND_COMMANDER = 2;
constexpr uint8 STAND_STEP = 3;

constexpr float RAID_RANGE = 80.0f;
constexpr float PACK_TANK_DEPTH = 6.0f;
constexpr float COMMANDER_DISTANCE = 33.0f;
constexpr float COMMANDER_SIDES[] = {70.0f, 90.0f, 50.0f, 110.0f, 130.0f};
constexpr float SLEEPER_CLEAR = 30.0f;
constexpr float SLEEPER_SCAN = 80.0f;
constexpr float BOSS_CLEAR = 35.0f;
constexpr float EYE_HEIGHT = 2.0f;

constexpr float BACKLINE_HOT = 17.0f;
constexpr float BACKLINE_CLEAR = 22.0f;
constexpr float BACKLINE_STEP = 26.0f;
constexpr float WAVE_HOT = 12.5f;
constexpr float WAVE_CLEAR = 13.0f;
constexpr float WAVE_STEP = 16.0f;
constexpr uint32 WAVE_ANSWER_MS = 700;
constexpr float STEP_ARRIVED = 1.5f;
constexpr float SHOCKWAVE_REACH = 16.0f;

Position const BOSS_SPAWNS[] = {
    Position(3153.1f, 389.5f, 86.3f), Position(3151.4f, 636.9f, 78.7f), Position(3049.7f, 528.1f, 89.5f)};

Position Centre(std::vector<Position> const& points)
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    for (Position const& point : points)
    {
        x += point.GetPositionX();
        y += point.GetPositionY();
        z += point.GetPositionZ();
    }

    float const count = static_cast<float>(points.size());
    return Position(x / count, y / count, z / count);
}

bool IsQuiet(Creature* commander, Position const& spot)
{
    if (std::any_of(std::begin(BOSS_SPAWNS), std::end(BOSS_SPAWNS),
                    [&spot](Position const& boss) { return boss.GetExactDist2d(spot) < BOSS_CLEAR; }))
        return false;

    for (Creature* mob : CreaturesNear(
             commander,
             {NPC_CHARSCALE_INVOKER, NPC_CHARSCALE_ASSAULTER, NPC_CHARSCALE_ELITE, NPC_CHARSCALE_COMMANDER},
             SLEEPER_SCAN))
        if (!mob->IsInCombat() && mob->GetExactDist2d(spot) < SLEEPER_CLEAR)
            return false;

    return commander->IsWithinLOS(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ() + EYE_HEIGHT);
}

void PickPackSpot(TrashState& state, Player* bot, Position const& centre, float away)
{
    for (float const turn : {0.0f, 45.0f, -45.0f})
    {
        if (!FloorWay(bot, centre, Around(centre, away + turn, PACK_TANK_DEPTH), state.packSpot.spot))
            continue;

        state.packSpot.known = true;
        return;
    }
}

void PickCommanderSpot(TrashState& state, Player* bot, Creature* commander, Position const& centre, float toRaid)
{
    Position const hub = state.packSpot.known ? state.packSpot.spot : centre;
    for (float const side : COMMANDER_SIDES)
    {
        for (float const turn : {side, -side})
        {
            Position spot;
            if (!FloorWay(bot, hub, Around(hub, toRaid + turn, COMMANDER_DISTANCE), spot) ||
                !IsQuiet(commander, spot))
                continue;

            if (!state.commanderSpot.known ||
                commander->GetExactDist2d(spot) < commander->GetExactDist2d(state.commanderSpot.spot))
                state.commanderSpot.spot = spot;

            state.commanderSpot.known = true;
        }

        if (state.commanderSpot.known)
            return;
    }
}

bool TankStand(TrashState const& state, Player* bot, uint8& id, Position& spot)
{
    ObjectGuid const guid = bot->GetGUID();
    std::vector<Creature*> const mobs = TrashMobs(state, bot);
    if (state.packSeat.tank == guid)
    {
        id = STAND_PACK;
        spot = state.packSpot.spot;
        return state.packSpot.known &&
               std::any_of(mobs.begin(), mobs.end(), [bot](Creature* mob) { return mob->GetVictim() == bot; });
    }

    Creature* second = CreatureOf(bot, state.second);
    if (!second || !IsCommander(second) || state.secondSeat.tank != guid)
        return false;

    id = STAND_COMMANDER;
    spot = state.commanderSpot.spot;
    return state.commanderSpot.known && second->GetVictim() == bot;
}

Stand const* StandOf(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    TrashState const* state = StateOf(bot);
    if (!state)
        return nullptr;

    auto const stand = state->stands.find(bot->GetGUID());
    return stand != state->stands.end() && stand->second.held ? &stand->second : nullptr;
}

bool IsHot(std::vector<EncounterHelpers::HazardCircle> const& hazards, Position const& spot)
{
    return std::any_of(hazards.begin(), hazards.end(), [&spot](EncounterHelpers::HazardCircle const& hazard)
                       { return hazard.first.GetExactDist2d(spot) < hazard.second; });
}
}

void PlaceTrashTanks(TrashState& state, Player* bot, std::vector<Player*> const& members)
{
    if (state.packPlaced && state.commanderPlaced)
        return;

    std::vector<Position> pack;
    Creature* commander = nullptr;
    bool turns = false;
    for (Creature* mob : TrashMobs(state, bot))
    {
        if (IsCommander(mob))
        {
            commander = mob;
            continue;
        }

        pack.push_back(mob->GetPosition());
        turns = turns || IsAssaulter(mob);
    }

    bool const placesPack = turns && !state.packPlaced;
    bool const placesCommander = commander && !state.commanderPlaced;
    if (pack.empty() || (!placesPack && !placesCommander))
        return;

    Position const centre = Centre(pack);
    std::vector<Position> raid;
    for (Player* member : members)
        if (!IsTankPlayer(member) && member->GetExactDist2d(centre) <= RAID_RANGE)
            raid.push_back(member->GetPosition());

    Position const from = raid.empty() ? bot->GetPosition() : Centre(raid);
    float const toRaid = centre.GetAbsoluteAngle(from) * 180.0f / static_cast<float>(M_PI);
    if (placesPack)
    {
        state.packPlaced = true;
        PickPackSpot(state, bot, centre, toRaid + 180.0f);
    }

    if (placesCommander)
    {
        state.commanderPlaced = true;
        PickCommanderSpot(state, bot, commander, centre, toRaid);
    }
}

void UpdateTrashStep(TrashState& state, Player* bot, uint32 now)
{
    ObjectGuid const guid = bot->GetGUID();
    std::vector<EncounterHelpers::HazardCircle> hazards;
    bool urgent = false;
    bool hot = false;
    if (bot->IsAlive() && IsDutyBot(bot) && !IsTankPlayer(bot))
    {
        for (Creature* mob : TrashMobs(state, bot))
        {
            float const distance = bot->GetExactDist2d(mob);
            auto const wave = state.waves.find(mob->GetGUID());
            if (wave != state.waves.end() &&
                (!wave->second.answered || getMSTimeDiff(wave->second.startMs, now) >= WAVE_ANSWER_MS))
            {
                hazards.emplace_back(mob->GetPosition(), WAVE_CLEAR);
                urgent = urgent || distance < WAVE_HOT;
            }

            if (IsBackline(bot) && (IsInvoker(mob) || IsAssaulter(mob)) && mob->GetVictim() != bot)
            {
                hazards.emplace_back(mob->GetPosition(), BACKLINE_CLEAR);
                hot = hot || distance < BACKLINE_HOT;
            }
        }
    }

    auto const step = state.steps.find(guid);
    if (step != state.steps.end() && bot->GetExactDist2d(step->second.spot) > STEP_ARRIVED &&
        !IsHot(hazards, step->second.spot) && !hazards.empty())
        return;

    if (!hot && !urgent)
    {
        if (step != state.steps.end())
            state.steps.erase(step);

        NoteDerived(bot, "rs.step", "none");
        return;
    }

    EncounterHelpers::HazardSweepCache sweep;
    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(bot, hazards,
                                                                              hot ? BACKLINE_STEP : WAVE_STEP, &sweep);
    if (spot == Position())
    {
        state.steps.erase(guid);
        NoteDerived(bot, "rs.step", "stuck");
        return;
    }

    state.steps[guid] = {spot, urgent};
    NoteDerived(bot, "rs.step", urgent ? "wave" : "back");
}

void UpdateTrashStand(TrashState& state, Player* bot)
{
    uint8 id = 0;
    Position spot;
    bool urgent = false;
    bool wanted = false;
    if (bot->IsAlive() && IsDutyTank(bot))
        wanted = TankStand(state, bot, id, spot);
    else if (auto const step = state.steps.find(bot->GetGUID()); step != state.steps.end())
    {
        id = STAND_STEP;
        spot = step->second.spot;
        urgent = step->second.urgent;
        wanted = true;
    }

    Stand& stand = state.stands[bot->GetGUID()];
    HoldStand(stand, bot, wanted, id, spot, urgent);
    if (IsTankPlayer(bot))
        NoteDerived(bot, "rs.stand", !wanted ? "none" : stand.parked ? "held" : "walk");
}

bool HoldsTrashStand(PlayerbotAI* botAI) { return StandOf(botAI) != nullptr; }

bool GetTrashStep(PlayerbotAI* botAI, Walk& walk)
{
    Stand const* stand = StandOf(botAI);
    return stand && stand->id == STAND_STEP && StandWalk(stand, walk);
}

bool GetTrashStand(PlayerbotAI* botAI, Walk& walk)
{
    Stand const* stand = StandOf(botAI);
    return stand && stand->id != STAND_STEP && StandWalk(stand, walk);
}

bool IsTrashFrontMelee(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsTrashLive(botAI) || IsTankPlayer(bot) || !PlayerbotAI::IsMelee(bot))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Creature* mob = target ? target->ToCreature() : nullptr;
    return mob && mob->IsAlive() && IsAssaulter(mob) && mob->GetVictim() != bot &&
           bot->GetExactDist2d(mob) <= SHOCKWAVE_REACH && mob->HasInArc(static_cast<float>(M_PI), bot);
}
}
