/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_MAEXXNASTATE_H
#define _PLAYERBOT_MAEXXNASTATE_H

#include "NaxxLead.h"
#include "ObjectGuid.h"
#include "RaidObs.h"

#include <optional>

class Player;
class PlayerbotAI;

namespace NaxxMaexxna
{
enum class MaexxnaPhase : uint8
{
    Calm = 1,
    Frenzy = 2
};

struct MaexxnaEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<MaexxnaPhase> phase{"maexxna.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"maexxna.holder"};
    Naxxramas::TankLead lead{"maexxna.opened", "maexxna.braked"};

    RaidObs::ObsValue<uint32> sprays{"maexxna.sprays"};
    uint32 sprayMs = 0;

    RaidObs::ObsGuidMap<ObjectGuid> crew{"maexxna.crew"};
};

MaexxnaEncounterState const& MaexxnaStateOf(Player* bot);
std::optional<uint32> SprayInMs(Player* bot);

void TickMaexxna(PlayerbotAI* botAI);
void ResetMaexxna(PlayerbotAI* botAI);
}

#endif
