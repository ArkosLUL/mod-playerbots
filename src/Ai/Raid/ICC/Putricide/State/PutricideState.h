/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDESTATE_H
#define PLAYERBOTS_ICCPUTRICIDESTATE_H

#include <deque>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "PutricideCommon.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"

class Aura;

namespace IccPutricide
{
struct Puddle
{
    ObjectGuid guid;
    Position at;
    float radius = 0.0f;
    uint32 bornMs = 0;
};

struct Bomb
{
    Position at;
    uint32 ageMs = 0;
};

struct Goo
{
    Position at;
    uint32 landsMs = 0;
};

struct KiteRoute
{
    ObjectGuid cloud;
    std::vector<Position> legs;
    float minGap = 0.0f;
    float cost = 0.0f;
    uint32 plannedMs = 0;
    bool holding = false;
};

struct GooOrigin
{
    uint32 castMs = 0;
    Position at;
    Position from;
};

struct Add
{
    ObjectGuid guid;
    ObjectGuid victim;
    uint8 stacks = 0;
    int32 hitLeftMs = 0;
    uint32 bornMs = 0;
};

struct StackCall
{
    ObjectGuid victim;
    std::unordered_set<ObjectGuid> called;
};

struct Hazard
{
    Position at;
    float radius = 0.0f;
    char const* kind = "";
    bool urgent = false;
};

struct Stand
{
    uint8 id = 0;
    Position spot;
    bool held = false;
    bool parked = false;
    bool stacked = false;
    bool walks = false;
    uint32 placeTriedMs = 0;
    uint32 placePicks = 0;
};

struct Spacer
{
    ObjectGuid guid;
    Position at;
    bool place = false;
};

enum class PpGate : uint8
{
    Off,
    HoldAdd,
    HoldExperiment,
    Push,
    HoldEnergy,
    Open
};

enum class PpFloor : uint8
{
    Wet,
    Open,
    Closing,
    Shut
};

struct HealthLoss
{
    uint32 ms = 0;
    uint32 lost = 0;
};

struct PpState
{
    uint32 scanMs = 0;
    bool scanned = false;
    bool heroic = false;
    uint8 phase = 1;
    bool passive = false;
    uint32 resumedMs = 0;
    bool drank = false;
    uint32 backInMeleeMs = 0;
    float healthPct = 100.0f;
    uint32 engageMs = 0;
    uint32 experimentMs = 0;
    uint32 gateSinceMs = 0;
    uint32 bossMaxHealth = 0;
    uint32 bossHealth = 0;
    uint32 bossHealthMs = 0;
    bool raidOnHim = false;
    std::deque<HealthLoss> bossLoss;
    uint32 bossLossMs = 0;
    uint64 bossLossHp = 0;
    std::vector<Add> oozes;
    std::vector<Add> clouds;
    std::unordered_map<ObjectGuid, uint32> addBornMs;
    std::unordered_set<ObjectGuid> pickedClouds;
    std::vector<Puddle> puddles;
    std::vector<PpFloor> floor;
    uint32 floorMs = 0;
    std::unordered_map<ObjectGuid, uint32> puddleBornMs;
    uint32 pairLandedMs = 0;
    uint32 firstPairMs = 0;
    std::vector<Bomb> bombs;
    std::vector<Goo> goo;
    std::vector<GooOrigin> gooOrigins;
    ObjectGuid abomination;
    uint32 abomEnergy = 0;
    std::vector<ObjectGuid> carriers;
    std::unordered_set<ObjectGuid> sick;
    std::unordered_map<ObjectGuid, uint8> mutated;
    int32 sinceAppMs = -1;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsValue<uint8> spot{"pp.spot"};
    Position spotPos;
    Position tankStand;
    RaidObs::ObsValue<Position> hold{"pp.hold"};
    bool holdArrived = false;
    RaidObs::ObsValue<bool> wall{"pp.wall"};
    bool wallLeft = false;
    RaidObs::ObsValue<PpGate> gate{"pp.gate"};
    RaidObs::ObsValue<ObjectGuid> driver{"pp.driver"};
    std::unordered_map<ObjectGuid, uint32> risingSinceMs;
    ObjectGuid eating;
    RaidObs::ObsValue<ObjectGuid> reserve{"pp.reserve"};
    bool reserveEating = false;
    ObjectGuid lastTank;
    RaidObs::ObsValue<ObjectGuid> waiter{"pp.waiter"};
    RaidObs::ObsGuidMap<RaidCover> cover{"pp.cover"};
    ObjectGuid coverOoze;
    ObjectGuid coverVictim;
    ObjectGuid coveredOoze;
    ObjectGuid coveredVictim;
    uint8 p3Covers = 0;
    RaidObs::ObsGuidMap<ObjectGuid> stoner{"pp.stoner"};
    RaidObs::ObsGuidMap<ObjectGuid> receiver{"pp.receiver"};
    RaidObs::ObsGuidSet brake{"pp.brake"};
    ObjectGuid holder;
    uint8 holderStart = 0;
    uint32 holderSinceMs = 0;
    uint32 phase2Ms = 0;
    uint32 phase3Ms = 0;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    RaidObs::ObsValue<uint8> petsFree{"pp.petsfree", 0};
    bool tankHeld = false;
    uint32 tankSinceMs = 0;
    bool openingNoted = false;
    RaidObs::ObsValue<uint32> openingLead{"pp.openlead", 0};
    RaidObs::ObsValue<uint8> openingHeld{"pp.openheld", 0};

    std::unordered_map<ObjectGuid, Stand> stands;
    std::vector<Spacer> spacers;
    RaidObs::ObsGuidMap<ObjectGuid> stay{"pp.stay"};
    std::unordered_map<ObjectGuid, StackCall> calls;
    RaidObs::ObsGuidSet slotHealers{"pp.slotheal"};
    RaidObs::ObsValue<ObjectGuid> rejuver{"pp.rejuv"};
    std::unordered_map<ObjectGuid, KiteRoute> kiteRoutes;
    std::unordered_map<ObjectGuid, uint32> wadeMs;
    std::unordered_map<ObjectGuid, uint32> spitLandsMs;
    PredictiveHealing::Prediction prediction{"pp.ahead", "pp.spike"};
};

struct PpOpening
{
    bool ready = false;
    uint32 readyMs = 0;
    uint8 wait = 0;
    uint8 lastWait = 0;
    bool checked = false;
    uint32 checkedMs = 0;
    bool ritualSeen = false;
    uint32 ritualMs = 0;
    std::unordered_map<ObjectGuid, Stand> stands;
};

PpState const* LiveState(PlayerbotAI* botAI, Creature** boss = nullptr);
PpOpening const* OpeningState(PlayerbotAI* botAI);
void CommitPpKiteRoute(PlayerbotAI* botAI, KiteRoute const& route);
void NotePpWade(PlayerbotAI* botAI, bool wading);
bool IsPpWading(PpState const& st, Player* bot);
void NotePpSpit(Unit* abo, Unit* cloud, SpellInfo const* spit);
void NotePpAheadCast(PlayerbotAI* botAI, PredictiveHealing::HealAhead const& plan);
void NotePpSpikeCast(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer);
std::vector<Creature*> Resolve(Player* bot, std::vector<Add> const& adds);
Creature* KillPick(Player* bot, std::vector<Add> const& adds);
bool IsVictimOf(std::vector<Add> const& adds, ObjectGuid guid);
bool IsHolder(Player* bot, PpState const& st);
bool IsTankHolder(Player* bot, PpState const& st);
bool CloudRepicking(Add const& cloud);
bool CloudFresh(PpState const& st, Add const& cloud);
bool CloudHittable(PpState const& st, Add const& cloud);
Creature* FreshCloud(PpState const& st, Player* bot);
bool CloudSlowCovers(Add const& cloud, Aura const* slow);
Creature* KiteCloud(PpState const& st, Player* bot);
bool IsCarrier(PpState const& st, Player* bot);
bool PuddlesEaten(PpState const& st);
bool InHeroicTransition(PpState const& st);
bool AtPpTable(PpState const& st);
bool NoAdd(PpState const& st);
Puddle const* PuddleOf(PpState const& st, ObjectGuid guid);

void TickPpEncounter(PlayerbotAI* botAI);
void TickPpOpening(PlayerbotAI* botAI);
void ResetPpEncounter(PlayerbotAI* botAI);
}

#endif
