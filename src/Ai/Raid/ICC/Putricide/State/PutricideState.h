/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDESTATE_H
#define PLAYERBOTS_ICCPUTRICIDESTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "PutricideCommon.h"
#include "RaidDefensive.h"
#include "RaidObs.h"

class Aura;

namespace IccPutricide
{
struct Puddle
{
    ObjectGuid guid;
    Position at;
    float radius = 0.0f;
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
};

struct AddSeen
{
    uint32 sinceMs = 0;
    uint32 maxHealth = 0;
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
};

enum class PpGate : uint8
{
    Off,
    HoldAdd,
    HoldExperiment,
    Push
};

enum class PuddleRole : uint8
{
    Held,
    Store,
    Old
};

struct PpState
{
    uint32 scanMs = 0;
    bool scanned = false;
    bool heroic = false;
    uint8 phase = 1;
    bool passive = false;
    uint32 resumedMs = 0;
    float healthPct = 100.0f;
    uint32 engageMs = 0;
    uint32 experimentMs = 0;
    uint32 gateSinceMs = 0;
    uint32 bossMaxHealth = 0;
    std::unordered_map<ObjectGuid, AddSeen> addSeen;
    float addKillPerMs = 0.0f;
    std::vector<Add> oozes;
    std::vector<Add> clouds;
    std::unordered_set<ObjectGuid> pickedClouds;
    std::vector<Puddle> puddles;
    std::unordered_map<ObjectGuid, uint32> puddleBornMs;
    uint32 pairMs = 0;
    uint32 prevPairMs = 0;
    std::vector<Bomb> bombs;
    std::vector<Goo> goo;
    std::vector<GooOrigin> gooOrigins;
    ObjectGuid abomination;
    std::vector<ObjectGuid> carriers;
    std::unordered_set<ObjectGuid> sick;
    std::unordered_map<ObjectGuid, uint8> mutated;
    int32 sinceAppMs = -1;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsValue<uint8> spot{"pp.spot"};
    Position spotPos;
    Position tankStand;
    RaidObs::ObsValue<uint8> group{"pp.group"};
    uint8 groupSpot = 0;
    bool groupPacked = false;
    RaidObs::ObsGuidMap<uint8> slot{"pp.slot"};
    bool arrived = false;
    RaidObs::ObsValue<bool> rings{"pp.rings"};
    uint32 openingEndMs = 0;
    RaidObs::ObsValue<PpGate> gate{"pp.gate"};
    RaidObs::ObsValue<ObjectGuid> driver{"pp.driver"};
    std::unordered_map<ObjectGuid, uint32> risingSinceMs;
    ObjectGuid eating;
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

    std::unordered_map<ObjectGuid, Stand> stands;
    RaidObs::ObsGuidMap<ObjectGuid> stay{"pp.stay"};
    RaidObs::ObsGuidSet slotHealers{"pp.slotheal"};
    std::unordered_map<ObjectGuid, Position> kiteDir;
    std::unordered_map<ObjectGuid, uint32> spitLandsMs;
};

PpState const* LiveState(PlayerbotAI* botAI, Creature** boss = nullptr);
void CommitPpKiteLeg(PlayerbotAI* botAI, Position const& to);
void NotePpSpit(Unit* abo, Unit* cloud, SpellInfo const* spit);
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
PuddleRole RoleOf(PpState const& st, Puddle const& puddle, uint32 now);
bool IsEatenPuddle(PpState const& st, Puddle const& puddle, uint32 now);
bool InHeroicTransition(PpState const& st);
bool PlagueBounces(PpState const& st);

void TickPpEncounter(PlayerbotAI* botAI);
void ResetPpEncounter(PlayerbotAI* botAI);
}

#endif
