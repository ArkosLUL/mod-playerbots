/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_PATCHWERKSTATE_H
#define _PLAYERBOT_PATCHWERKSTATE_H

#include "ObjectGuid.h"
#include "Position.h"
#include "RaidGeometry.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"
#include <optional>
#include <vector>

class Player;
class PlayerbotAI;

namespace NaxxPatchwerk
{
struct Layout
{
    RaidRows::Point boss;
    float facing = 0.0f;
    float floorZ = 0.0f;
    std::optional<RaidRows::Point> camp;
};

struct PatchwerkEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<ObjectGuid> holder{"patchwerk.holder"};
    ObjectGuid mainTank;
    std::vector<ObjectGuid> soakers;
    RaidObs::ObsGuidSet braked{"patchwerk.brake"};

    uint32 tanksOnMs = 0;
    RaidObs::ObsValue<bool> opened{"patchwerk.opened"};
    RaidObs::ObsValue<bool> burst{"patchwerk.burst"};

    std::optional<Layout> layout;
    RaidObs::ObsValue<Position> camp{"patchwerk.camp"};

    PredictiveHealing::Prediction prediction{"patchwerk.ahead", "patchwerk.spike"};
};

PatchwerkEncounterState const& PatchwerkStateOf(Player* bot);
uint32 FightMs(Player* bot);
void PatchwerkNoteHealAhead(Player* healer, PredictiveHealing::HealAhead const& plan);
void PatchwerkNoteSpikeHeal(Player* healer, PredictiveHealing::SpikeAnswer const& answer);

void TickPatchwerk(PlayerbotAI* botAI);
void ResetPatchwerk(PlayerbotAI* botAI);
}

#endif
