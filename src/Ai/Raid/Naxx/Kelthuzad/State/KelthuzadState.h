/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_KELTHUZADSTATE_H
#define _PLAYERBOT_KELTHUZADSTATE_H

#include "ObjectGuid.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "RaidRows.h"
#include <unordered_map>
#include <unordered_set>

class Player;
class PlayerbotAI;

namespace NaxxKelthuzad
{
inline constexpr RaidRows::Point MIDDLE = {3716.19f, -5106.58f};
inline constexpr RaidRows::Point TANK_PLACE = {3709.19f, -5104.86f};
inline constexpr RaidRows::Point BOSS_PLACE = {3714.1f, -5106.1f};
inline constexpr RaidRows::Point GUARDIAN_PLACE = {3725.5f, -5122.0f};

enum class KelthuzadPhase : uint8
{
    Adds = 1,
    Fight = 2,
    Guardians = 3
};

enum class BurstHold : uint8
{
    Free = 0,
    Long = 1,
    All = 2
};

struct KelthuzadEncounterState
{
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<KelthuzadPhase> phase{"kel.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"kel.holder"};
    RaidObs::ObsValue<BurstHold> burstHold{"kel.bursthold"};
    RaidRows::Stance anchor{BOSS_PLACE, RaidRows::Bearing(BOSS_PLACE, TANK_PLACE)};
    std::unordered_map<ObjectGuid, RaidRows::Stand> steps;
    std::unordered_map<ObjectGuid, ObjectGuid> abominationTank;
    RaidObs::ObsValue<ObjectGuid> guardianTank{"kel.guardiantank"};

    bool boltUp = false;
    uint32 askedMs = 0;
    std::unordered_set<ObjectGuid> asked;
    RaidObs::ObsValue<uint32> bolts{"kel.bolts"};
    RaidObs::ObsValue<ObjectGuid> interrupter{"kel.interrupter"};
    RaidObs::ObsValue<bool> boltOpen{"kel.boltopen"};

    uint32 chainsDueMs = 0;
    bool chainsUp = false;
    RaidObs::ObsGuidMap<ObjectGuid> control{"kel.control"};
    std::unordered_map<ObjectGuid, uint32> controlSinceMs;

    RaidObs::ObsGuidMap<ObjectGuid> rescue{"kel.rescue"};

    uint32 volleyMs = 0;
    uint32 lateVolleys = 0;
    bool volleyAnswered = false;
    uint32 raidSaverMs = 0;
    uint32 raidSavedMs = 0;
    RaidCover raidSave = RaidCover::None;
    RaidObs::ObsValue<ObjectGuid> raidSaver{"kel.raidsaver"};
    std::unordered_set<ObjectGuid> missedSavers;
};

KelthuzadEncounterState const& KelthuzadStateOf(Player* bot);

void TickKelthuzad(PlayerbotAI* botAI);
void ResetKelthuzad(PlayerbotAI* botAI);
}

#endif
