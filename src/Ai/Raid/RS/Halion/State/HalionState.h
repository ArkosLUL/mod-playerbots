/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONSTATE_H
#define PLAYERBOTS_RSHALIONSTATE_H

#include <cstddef>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "Define.h"
#include "HalionPlan.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"

class Creature;
class Player;
class PlayerbotAI;

namespace RsHalion
{
using RsHalionPlan::Circle;
using RsHalionPlan::Cutter;
using RsHalionPlan::Duty;
using RsHalionPlan::Point;

enum class HalionStage : uint8
{
    None = 0,
    Physical = 1,
    Twilight = 2,
    Both = 3
};

enum class HalionRealm : uint8
{
    Physical = 1,
    Twilight = 2
};

enum class HalionEntry : uint8
{
    Closed = 0,
    Tank = 1,
    Raid = 2
};

enum class HalionFlank : uint8
{
    None = 0,
    Left = 1,
    Right = 2
};

enum class HalionMark : uint8
{
    None = 0,
    Ball = 1,
    Tank = 2,
    Elsewhere = 3
};

enum class HalionStep : uint8
{
    None,
    Stand,
    Cross,
    Carry,
    Escape,
    Portal,
    Beam,
    Halt,
    Lure
};

enum class HalionHold : uint8
{
    None,
    Opener,
    Threat,
    Balance,
    Aim
};

enum class HalionBurst : uint8
{
    Open,
    Before,
    Crossing
};

struct HalionDragon
{
    ObjectGuid guid;
    ObjectGuid victim;
    ObjectGuid lastTank;
    Point at;
    float facing = 0.0f;
    float healthPct = 100.0f;
    bool active = false;
    bool breathing = false;
    bool casting = false;
    bool released = false;
    uint32 castFromMs = 0;
    uint32 castToMs = 0;
    uint32 cleaveMs = 0;
    uint32 activeMs = 0;
    uint32 heldMs = 0;
    uint32 firstVictimMs = 0;
    uint32 victimSeenMs = 0;
    uint32 victimSinceMs = 0;
    float speed = 0.0f;
    uint32 movedMs = 0;
    RsHalionPlan::Homing homing;
    RsHalionPlan::Steer steer = RsHalionPlan::Steer::Stand;
};

struct HalionCutter
{
    Cutter beams;
    bool known = false;
    RaidObs::ObsValue<bool> firing{"hal.cutter"};
    RaidObs::ObsValue<uint32> shotAt{"hal.beam"};
    uint32 readMs = 0;
    uint32 shotMs = 0;
    uint32 dueMs = 0;
};

struct HalionSighting
{
    uint32 entry = 0;
    uint32 phaseMask = 0;
    Point at;
    float facing = 0.0f;
    ObjectGuid victim;
    uint8 stacks = 0;
    uint32 firstMs = 0;
    uint32 lastMs = 0;
    uint32 tankedMs = 0;
    uint32 looseMs = 0;
};

struct HalionMeteor
{
    ObjectGuid guid;
    RsHalionPlan::Arms arms;
    uint32 seenMs = 0;
    bool onTank = false;
    bool ballCrosses = false;
    bool healersDealt = false;
    ObjectGuid lastHealer;
    Point tankFar;
    Point tankNear;
};

struct HalionPlaces
{
    std::unordered_map<ObjectGuid, uint32> index;
    uint32 capacity = 0;
};

struct HalionClump
{
    bool known = false;
    Point dragon;
    float facing = RsHalionPlan::PI;
    float bearing = 0.0f;
    float tankBearing = RsHalionPlan::PI;
    std::vector<Circle> hazards;
    HalionPlaces melee;
    HalionPlaces ranged;
    HalionPlaces shooters;
};

struct HalionCarrier
{
    HalionRealm realm = HalionRealm::Physical;
    uint32 sinceMs = 0;
    uint32 fitMs = 0;
    Point slot;
    HalionFlank flank = HalionFlank::None;
    bool ready = false;
    bool avoided = false;
    ObjectGuid dispeller;
};

struct HalionPace
{
    HalionStage stage = HalionStage::None;
    std::vector<std::pair<uint32, float>> seen;
    bool known = false;
    bool changes = false;
    float perSecond = 0.0f;
    float changeIn = 0.0f;
    float left = 0.0f;
};

struct HalionMine
{
    HalionStep step = HalionStep::None;
    Point to;
    bool parked = false;
    HalionHold hold = HalionHold::None;
    HalionBurst burst = HalionBurst::Open;
    float burstDelay = 0.0f;

    Point slot;
    uint32 slotKey = 0;
    bool slotSet = false;
    HalionFlank shotFlank = HalionFlank::None;

    Point booked;
    bool walkBooked = false;
    uint32 portalUseMs = 0;
};

struct HalionState
{
    uint32 startedMs = 0;
    uint32 refreshedMs = 0;
    uint32 stageMs = 0;
    RaidObs::ObsValue<HalionStage> stage{"hal.phase"};

    HalionDragon physical;
    HalionDragon twilight;
    HalionCutter cutter;
    RaidObs::ObsValue<uint32> physicalStep{"hal.corpphys"};
    RaidObs::ObsValue<uint32> twilightStep{"hal.corptwi"};
    RaidObs::ObsValue<ObjectGuid> physicalHolder{"hal.tank"};
    RaidObs::ObsValue<ObjectGuid> twilightHolder{"hal.twitank"};

    HalionStage splitFor = HalionStage::None;
    RaidObs::ObsGuidMap<Duty> duty{"hal.duty"};
    RaidObs::ObsGuidMap<HalionRealm> side{"hal.side"};
    ObjectGuid stayHealer;
    std::size_t healersPlanned = 0;
    std::size_t damagePlanned = 0;

    RaidObs::ObsValue<HalionEntry> entry{"hal.entry"};
    uint32 entryMs = 0;
    uint32 tankInsideMs = 0;
    uint32 entryTries = 0;

    std::unordered_map<ObjectGuid, HalionSighting> sightings;
    HalionMeteor meteor;
    RaidObs::ObsValue<HalionMark> meteorOn{"hal.meteor"};
    RaidObs::ObsValue<uint32> embers{"hal.embers"};
    RaidObs::ObsValue<uint32> embersLeft{"hal.left"};
    RaidObs::ObsValue<uint32> infernos{"hal.infernos"};
    bool infernosCome = false;
    bool dragonFirst = false;
    RaidObs::ObsGuidMap<ObjectGuid> grip{"hal.grip"};
    uint32 gripMs = 0;
    uint32 gripRestMs = 0;

    RaidObs::ObsValue<HalionFlank> flank{"hal.ball"};
    Point ballDragon;
    float ballFacing = RsHalionPlan::PI;
    uint32 ballStamp = 0;
    uint32 ballOffMs = 0;
    HalionPlaces ballPlaces;

    HalionClump clump;
    RaidObs::ObsValue<uint32> clumpFlank{"hal.clump"};
    RaidObs::ObsValue<uint32> clumpFace{"hal.face"};
    RaidObs::ObsValue<HalionStage> led{"hal.lead"};
    RaidObs::ObsGuidMap<uint32> cover{"hal.cover"};
    uint32 coverMs = 0;
    bool coverLow = false;

    std::unordered_map<ObjectGuid, HalionCarrier> carriers;
    RaidObs::ObsGuidMap<Position> slot{"hal.slot"};
    RaidObs::ObsGuidMap<ObjectGuid> dispel{"hal.dispel"};
    RaidObs::ObsGuidMap<ObjectGuid> freedom{"hal.freedom"};
    RaidObs::ObsGuidMap<ObjectGuid> external{"hal.external"};
    RaidObs::ObsGuidMap<uint32> aura{"hal.aura"};
    uint32 humanCallMs = 0;

    RaidObs::ObsGuidMap<HalionRealm> lust{"hal.lust"};
    bool lustDone = false;
    RaidObs::ObsValue<bool> burn{"hal.burn"};
    HalionPace pace;
    std::unordered_set<ObjectGuid> eased;
    std::unordered_set<ObjectGuid> leavers;
    uint32 leaversMs = 0;

    PredictiveHealing::Prediction hitsOutside{"hal.ahead", "hal.spike"};
    PredictiveHealing::Prediction hitsInside{"hal.ahead", "hal.spike"};

    std::unordered_map<ObjectGuid, HalionMine> mine;
};

HalionState const* StateOf(Player* bot);
HalionMine const* MineOf(Player* self);

void SetWalkBooked(Player* self, Point spot);
void SetPortalUsed(Player* self, uint32 now);
void NoteHalionHealAhead(Player* self, PredictiveHealing::HealAhead const& plan);
void NoteHalionSpikeHeal(Player* self, PredictiveHealing::SpikeAnswer const& answer);
void OnHalionSighting(Creature* creature);
void OnHalionCleave(Creature* dragon);

void TickHalion(PlayerbotAI* botAI);
void ResetHalion(PlayerbotAI* botAI);
}

#endif
